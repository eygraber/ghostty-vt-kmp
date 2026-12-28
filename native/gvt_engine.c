#include <stdio.h>

#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif

#include "gvt_terminal.h"

#define ENGINE_START 0x01
#define ENGINE_WRITE 0x02
#define ENGINE_RESIZE 0x03
#define ENGINE_COMPRESS 0x04
#define ENGINE_SNAPSHOT 0x05
#define ENGINE_READ 0x06
#define ENGINE_FREE 0x07

#define ENGINE_HELLO 0x81
#define ENGINE_SNAPSHOT_TAKEN 0x82
#define ENGINE_DATA 0x83
#define ENGINE_TITLE 0x84
#define ENGINE_ERROR 0x85

#define ENGINE_HEADER_SIZE 5
#define ENGINE_MAX_COMMAND ((uint32_t)16 * 1024 * 1024)
#define ENGINE_MAX_READ ((uint32_t)1024 * 1024)
#define ENGINE_MAX_SNAPSHOTS 4

#define ENGINE_EXIT_PROTOCOL 2
#define ENGINE_EXIT_OUTPUT 3
#define ENGINE_EXIT_MEMORY 4

typedef struct {
  uint32_t id;
  GvtSnapshot snapshot;
} EngineSnapshot;

typedef struct {
  GvtTerminal* terminal;
  EngineSnapshot snapshots[ENGINE_MAX_SNAPSHOTS];
  uint32_t next_snapshot_id;
  uint32_t seen_title_changes;
  GvtBuffer title;
  GvtBuffer command;
} Engine;

static void engine_put_u16(uint8_t* out, uint16_t value) {
  out[0] = (uint8_t)value;
  out[1] = (uint8_t)(value >> 8);
}

static void engine_put_u32(uint8_t* out, uint32_t value) {
  for (int i = 0; i < 4; i++) out[i] = (uint8_t)(value >> (8 * i));
}

static void engine_put_u64(uint8_t* out, uint64_t value) {
  for (int i = 0; i < 8; i++) out[i] = (uint8_t)(value >> (8 * i));
}

static uint64_t engine_u64(const uint8_t* in) {
  uint64_t value = 0;
  for (int i = 7; i >= 0; i--) value = (value << 8) | in[i];
  return value;
}

static void engine_exit(Engine* engine, int status) {
  for (size_t i = 0; i < ENGINE_MAX_SNAPSHOTS; i++) gvt_snapshot_free(&engine->snapshots[i].snapshot);
  gvt_terminal_free(engine->terminal);
  gvt_buffer_release(&engine->title);
  gvt_buffer_release(&engine->command);
  exit(status);
}

static void engine_send(Engine* engine, uint8_t type, const uint8_t* head, size_t head_len, const uint8_t* body,
                        size_t body_len) {
  uint8_t header[ENGINE_HEADER_SIZE];
  header[0] = type;
  engine_put_u32(header + 1, (uint32_t)(head_len + body_len));
  if (fwrite(header, 1, sizeof(header), stdout) != sizeof(header) ||
      (head_len > 0 && fwrite(head, 1, head_len, stdout) != head_len) ||
      (body_len > 0 && fwrite(body, 1, body_len, stdout) != body_len) || fflush(stdout) != 0) {
    engine_exit(engine, ENGINE_EXIT_OUTPUT);
  }
}

static void engine_error(Engine* engine, uint8_t command) {
  engine_send(engine, ENGINE_ERROR, &command, 1, NULL, 0);
}

static void engine_hello(Engine* engine) {
  GhosttyString version = {.ptr = NULL, .len = 0};
  if (ghostty_build_info(GHOSTTY_BUILD_INFO_VERSION_STRING, &version) != GHOSTTY_SUCCESS) version.len = 0;
  uint8_t format[2];
  engine_put_u16(format, (uint16_t)gvt_snapshot_format());
  engine_send(engine, ENGINE_HELLO, format, sizeof(format), version.ptr, version.len);
}

static void engine_report_title(Engine* engine) {
  GvtTerminal* t = engine->terminal;
  uint32_t changes = gvt_terminal_title_changes(t);
  if (changes == engine->seen_title_changes) return;
  engine->seen_title_changes = changes;
  int64_t len = gvt_terminal_title(t);
  if (len < 0) engine_exit(engine, ENGINE_EXIT_MEMORY);
  const uint8_t* title = gvt_terminal_output(t);
  if (engine->title.len == (size_t)len && (len == 0 || memcmp(engine->title.data, title, (size_t)len) == 0)) return;
  engine->title.len = 0;
  if (!gvt_buffer_append(&engine->title, title, (size_t)len)) engine_exit(engine, ENGINE_EXIT_MEMORY);
  engine_send(engine, ENGINE_TITLE, NULL, 0, engine->title.data, engine->title.len);
}

static uint32_t engine_cell(uint16_t value) {
  return value == 0 ? 1 : value;
}

static void engine_start(Engine* engine, const uint8_t* payload, uint32_t len) {
  if (engine->terminal != NULL || len != 12) engine_exit(engine, ENGINE_EXIT_PROTOCOL);
  uint16_t cols = gvt_le16(payload);
  uint16_t rows = gvt_le16(payload + 2);
  if (cols == 0 || rows == 0) engine_exit(engine, ENGINE_EXIT_PROTOCOL);
  engine->terminal = gvt_terminal_new(cols, rows, engine_cell(gvt_le16(payload + 4)),
                                          engine_cell(gvt_le16(payload + 6)), gvt_le32(payload + 8));
  if (engine->terminal == NULL || !gvt_terminal_set_image_limit(engine->terminal, 0) ||
      !gvt_terminal_track_continuation(engine->terminal)) {
    engine_exit(engine, ENGINE_EXIT_MEMORY);
  }
}

static void engine_resize(Engine* engine, const uint8_t* payload, uint32_t len) {
  if (len != 8) engine_exit(engine, ENGINE_EXIT_PROTOCOL);
  uint16_t cols = gvt_le16(payload);
  uint16_t rows = gvt_le16(payload + 2);
  if (cols == 0 || rows == 0) engine_exit(engine, ENGINE_EXIT_PROTOCOL);
  if (!gvt_terminal_resize(engine->terminal, cols, rows, engine_cell(gvt_le16(payload + 4)),
                               engine_cell(gvt_le16(payload + 6)))) {
    engine_error(engine, ENGINE_RESIZE);
  }
  gvt_terminal_drop_replies(engine->terminal);
  engine_report_title(engine);
}

static EngineSnapshot* engine_find_snapshot(Engine* engine, uint32_t id) {
  for (size_t i = 0; i < ENGINE_MAX_SNAPSHOTS; i++) {
    if (engine->snapshots[i].snapshot.data != NULL && engine->snapshots[i].id == id) return &engine->snapshots[i];
  }
  return NULL;
}

static void engine_snapshot(Engine* engine, uint32_t len) {
  if (len != 0) engine_exit(engine, ENGINE_EXIT_PROTOCOL);
  EngineSnapshot* slot = NULL;
  for (size_t i = 0; i < ENGINE_MAX_SNAPSHOTS && slot == NULL; i++) {
    if (engine->snapshots[i].snapshot.data == NULL) slot = &engine->snapshots[i];
  }
  if (slot == NULL || !gvt_terminal_encode_snapshot(engine->terminal, &slot->snapshot)) {
    engine_error(engine, ENGINE_SNAPSHOT);
    return;
  }
  slot->id = ++engine->next_snapshot_id;
  uint8_t answer[20];
  engine_put_u32(answer, slot->id);
  engine_put_u64(answer + 4, slot->snapshot.len);
  engine_put_u64(answer + 12, slot->snapshot.ready_end);
  engine_send(engine, ENGINE_SNAPSHOT_TAKEN, answer, sizeof(answer), NULL, 0);
}

static void engine_read(Engine* engine, const uint8_t* payload, uint32_t len) {
  if (len != 16) engine_exit(engine, ENGINE_EXIT_PROTOCOL);
  uint32_t id = gvt_le32(payload);
  uint64_t offset = engine_u64(payload + 4);
  uint32_t length = gvt_le32(payload + 12);
  EngineSnapshot* found = engine_find_snapshot(engine, id);
  if (found == NULL || length > ENGINE_MAX_READ || offset > found->snapshot.len) {
    engine_error(engine, ENGINE_READ);
    return;
  }
  size_t available = found->snapshot.len - (size_t)offset;
  size_t count = length < available ? length : available;
  uint8_t head[12];
  engine_put_u32(head, id);
  engine_put_u64(head + 4, offset);
  engine_send(engine, ENGINE_DATA, head, sizeof(head), found->snapshot.data + offset, count);
}

static void engine_free_snapshot(Engine* engine, const uint8_t* payload, uint32_t len) {
  if (len != 4) engine_exit(engine, ENGINE_EXIT_PROTOCOL);
  EngineSnapshot* found = engine_find_snapshot(engine, gvt_le32(payload));
  if (found != NULL) gvt_snapshot_free(&found->snapshot);
}

static void engine_run(Engine* engine, uint8_t type, const uint8_t* payload, uint32_t len) {
  if (type == ENGINE_START) {
    engine_start(engine, payload, len);
    return;
  }
  if (engine->terminal == NULL) engine_exit(engine, ENGINE_EXIT_PROTOCOL);
  switch (type) {
    case ENGINE_WRITE:
      gvt_terminal_write(engine->terminal, payload, len);
      gvt_terminal_drop_replies(engine->terminal);
      engine_report_title(engine);
      break;
    case ENGINE_RESIZE:
      engine_resize(engine, payload, len);
      break;
    case ENGINE_COMPRESS:
      if (len != 0) engine_exit(engine, ENGINE_EXIT_PROTOCOL);
      if (!gvt_terminal_compress(engine->terminal)) engine_error(engine, ENGINE_COMPRESS);
      break;
    case ENGINE_SNAPSHOT:
      engine_snapshot(engine, len);
      break;
    case ENGINE_READ:
      engine_read(engine, payload, len);
      break;
    case ENGINE_FREE:
      engine_free_snapshot(engine, payload, len);
      break;
    default:
      engine_exit(engine, ENGINE_EXIT_PROTOCOL);
  }
}

int main(void) {
#ifdef _WIN32
  _setmode(_fileno(stdin), _O_BINARY);
  _setmode(_fileno(stdout), _O_BINARY);
#endif
  Engine engine;
  memset(&engine, 0, sizeof(engine));
  engine_hello(&engine);

  uint8_t header[ENGINE_HEADER_SIZE];
  for (;;) {
    size_t got = fread(header, 1, sizeof(header), stdin);
    if (got == 0) engine_exit(&engine, 0);
    if (got != sizeof(header)) engine_exit(&engine, ENGINE_EXIT_PROTOCOL);
    uint32_t len = gvt_le32(header + 1);
    if (len > ENGINE_MAX_COMMAND) engine_exit(&engine, ENGINE_EXIT_PROTOCOL);
    engine.command.len = 0;
    if (!gvt_buffer_reserve(&engine.command, len)) engine_exit(&engine, ENGINE_EXIT_MEMORY);
    if (len > 0 && fread(engine.command.data, 1, len, stdin) != len) engine_exit(&engine, ENGINE_EXIT_PROTOCOL);
    engine_run(&engine, header[0], engine.command.data, len);
  }
}
