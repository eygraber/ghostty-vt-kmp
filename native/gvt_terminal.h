#ifndef GVT_TERMINAL_H
#define GVT_TERMINAL_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <ghostty/vt.h>

#include "gvt_abi.h"
#include "gvt_png.h"

#define GVT_UNUSED __attribute__((unused))

#define GVT_FRAME_ROW_COUNT_OFFSET 40
#define GVT_MAX_CELL_CODEPOINTS 32
#define GVT_PALETTE_SIZE 256

#define GVT_CURSOR_VISIBLE (1u << 0)
#define GVT_CURSOR_BLINKING (1u << 1)
#define GVT_CURSOR_IN_VIEWPORT (1u << 2)
#define GVT_CURSOR_PASSWORD_INPUT (1u << 3)
#define GVT_CURSOR_WIDE_TAIL (1u << 4)

#define GVT_MODE_APPLICATION_CURSOR_KEYS (1u << 0)
#define GVT_MODE_APPLICATION_KEYPAD (1u << 1)
#define GVT_MODE_BRACKETED_PASTE (1u << 2)
#define GVT_MODE_FOCUS_REPORTING (1u << 3)
#define GVT_MODE_MOUSE_TRACKING (1u << 4)
#define GVT_MODE_ALTERNATE_SCROLL (1u << 5)
#define GVT_MODE_SYNCHRONIZED_OUTPUT (1u << 6)
#define GVT_MODE_REVERSE_COLORS (1u << 7)

#define GVT_ROW_WRAPPED (1u << 0)
#define GVT_ROW_WRAP_CONTINUATION (1u << 1)
#define GVT_ROW_HAS_SELECTION (1u << 2)
#define GVT_ROW_PROMPT (1u << 3)
#define GVT_ROW_PROMPT_CONTINUATION (1u << 4)

#define GVT_FRAME_COMMAND_COUNT_OFFSET 48
#define GVT_ROW_CELL_COUNT_OFFSET 8
#define GVT_FRAME_ROW_HEADER_SIZE 12
#define GVT_FRAME_CELL_SIZE 20
#define GVT_ROW_LINK_COUNT_OFFSET 10
#define GVT_LINK_END_OFFSET 2
#define GVT_LINK_HEADER_SIZE 8
#define GVT_MAX_LINK_URI 8192
#define GVT_FRAME_HAS_PROMPT_MARKS (1u << 0)

#define GVT_CELL_SEARCH_MATCH (1u << 11)
#define GVT_CELL_SEARCH_SELECTED (1u << 12)
#define GVT_SEARCH_HAS_NEEDLE (1u << 0)
#define GVT_SEARCH_CAUGHT_UP (1u << 1)
#define GVT_SEARCH_NO_SELECTION UINT32_MAX
#define GVT_SEARCH_TICKS 64

#define GVT_MAX_COMMANDS 256
#define GVT_MAX_COMMAND_LINE 4096
#define GVT_MAX_COMMAND_OUTPUT (256 * 1024)
#define GVT_COMMAND_RUNNING 0
#define GVT_COMMAND_ENDED 1
#define GVT_COMMAND_OUTPUT_HAS_EXIT_CODE (1u << 0)

#define GVT_SCROLL_TOP 0
#define GVT_SCROLL_BOTTOM 1
#define GVT_SCROLL_LINES 2
#define GVT_SCROLL_PROMPTS 3

#define GVT_SELECTION_EDGE_NONE 0
#define GVT_SELECTION_EDGE_TOP 1
#define GVT_SELECTION_EDGE_BOTTOM 2

#define GVT_IMAGES_LISTED (1u << 0)
#define GVT_IMAGE_HEADER_SIZE 16
#define GVT_IMAGE_PLACEHOLDER 0x10EEEEu
#define GVT_NO_IMAGE (-2)

#define GVT_SNAPSHOT_ENVELOPE_SIZE 10
#define GVT_SNAPSHOT_VERSION_OFFSET 8
#define GVT_SNAPSHOT_HEADER_SIZE 10
#define GVT_SNAPSHOT_TAG_HISTORY 4
#define GVT_SNAPSHOT_TAG_READY 5
#define GVT_SNAPSHOT_TAG_FINISH 6
#define GVT_SNAPSHOT_TAG_CONTINUATION 7
#define GVT_SNAPSHOT_TAG_KITTY_PAYLOAD 9
#define GVT_SNAPSHOT_TAG_KITTY_PAGE_PLACEMENTS 10
#define GVT_SNAPSHOT_TAG_PAGE 3
#define GVT_CONTINUATION_MAX_BYTES ((size_t)16 * 1024 * 1024)

#define GVT_RESTORE_BUFFERED 0
#define GVT_RESTORE_RESTORED 1
#define GVT_RESTORE_COMPLETE 2
#define GVT_RESTORE_FAILED_FORMAT (-1)
#define GVT_RESTORE_FAILED_DATA (-2)
#define GVT_RESTORE_FAILED_MEMORY (-3)

typedef struct {
  uint8_t* data;
  size_t len;
  size_t cap;
} GvtBuffer;

typedef struct {
  uint32_t id;
  uint8_t* line;
  size_t line_len;
  GhosttyTrackedGridRef start;
  GhosttyTrackedGridRef end;
  bool has_exit_code;
  int32_t exit_code;
} GvtCommand;

typedef struct {
  uint16_t tag;
  size_t end;
} GvtSnapshotRecord;

typedef struct {
  uint32_t first_row;
  uint32_t last_row;
  uint16_t first_column;
  uint16_t last_column;
  uint16_t flag;
} GvtSearchSpan;

typedef struct {
  GhosttySnapshotDecoder decoder;
  GvtBuffer bytes;
  size_t base;
  size_t read;
  size_t received;
  size_t parsed;
  GvtBuffer records;
  size_t next_record;
  bool is_ready;
} GvtRestore;

typedef struct GvtTerminal {
  GhosttyTerminal terminal;
  GhosttyRenderState render_state;
  GhosttyRenderStateRowIterator row_iterator;
  GhosttyRenderStateRowCells row_cells;
  GhosttyKeyEncoder key_encoder;
  GhosttyKeyEvent key_event;
  GhosttyMouseEncoder mouse_encoder;
  GhosttyMouseEvent mouse_event;
  GhosttySelectionGesture selection_gesture;
  GhosttySelectionGestureEvent selection_press;
  GhosttySelectionGestureEvent selection_drag;
  GhosttySelectionGestureEvent selection_release;
  GhosttySelectionGestureEvent selection_tick;
  GvtBuffer replies;
  GvtBuffer output;
  GvtBuffer frame;
  GvtBuffer graphemes;
  GvtBuffer uri;
  uint16_t cols;
  uint16_t rows;
  uint32_t cell_width;
  uint32_t cell_height;
  uint32_t pressed_buttons;
  uint32_t bells;
  GvtCommand commands[GVT_MAX_COMMANDS];
  size_t command_count;
  uint32_t last_command_id;
  bool has_prompt_marks;
  GhosttyRenderStateImageIterator image_iterator;
  GvtBuffer placements;
  uint64_t placements_generation;
  bool has_placements_generation;
  uint32_t view_cell_width;
  uint32_t view_cell_height;
  uint32_t scrollback_lines;
  uint64_t image_limit;
  bool has_image_limit;
  bool tracks_continuation;
  bool has_colors;
  uint32_t foreground;
  uint32_t background;
  uint32_t cursor;
  bool has_cursor;
  uint32_t palette_start[GVT_PALETTE_SIZE];
  size_t palette_start_len;
  uint32_t title_changes;
  GvtRestore* restore;
  GhosttySearch search;
  GvtBuffer needle;
  GvtBuffer search_matches;
  GvtBuffer search_spans;
  GvtBuffer drawn_spans;
  GvtBuffer row_spans;
} GvtTerminal;

typedef struct {
  uint32_t image_id;
  uint32_t placement_id;
  uint64_t generation;
  int32_t layer;
  int32_t z;
  int32_t column;
  int32_t row;
  uint32_t columns;
  uint32_t rows;
  uint32_t offset_x;
  uint32_t offset_y;
  uint32_t width;
  uint32_t height;
  uint32_t source_x;
  uint32_t source_y;
  uint32_t source_width;
  uint32_t source_height;
} GvtImagePlacement;

static bool gvt_buffer_reserve(GvtBuffer* buffer, size_t extra) {
  if (extra > SIZE_MAX - buffer->len) return false;
  size_t needed = buffer->len + extra;
  if (needed <= buffer->cap) return true;
  size_t cap = buffer->cap == 0 ? 256 : buffer->cap;
  while (cap < needed) {
    if (cap > SIZE_MAX / 2) return false;
    cap *= 2;
  }
  uint8_t* data = (uint8_t*)realloc(buffer->data, cap);
  if (data == NULL) return false;
  buffer->data = data;
  buffer->cap = cap;
  return true;
}

static bool gvt_buffer_append(GvtBuffer* buffer, const void* data, size_t len) {
  if (len == 0) return true;
  if (!gvt_buffer_reserve(buffer, len)) return false;
  memcpy(buffer->data + buffer->len, data, len);
  buffer->len += len;
  return true;
}

static bool gvt_buffer_u8(GvtBuffer* buffer, uint8_t value) {
  return gvt_buffer_append(buffer, &value, sizeof(value));
}

static bool gvt_buffer_u16(GvtBuffer* buffer, uint16_t value) {
  return gvt_buffer_append(buffer, &value, sizeof(value));
}

static bool gvt_buffer_u32(GvtBuffer* buffer, uint32_t value) {
  return gvt_buffer_append(buffer, &value, sizeof(value));
}

static bool gvt_buffer_pad(GvtBuffer* buffer, size_t len) {
  static const uint8_t padding[4] = {0, 0, 0, 0};
  return gvt_buffer_append(buffer, padding, (4 - (len % 4)) % 4);
}

static void gvt_buffer_release(GvtBuffer* buffer) {
  free(buffer->data);
  buffer->data = NULL;
  buffer->len = 0;
  buffer->cap = 0;
}

static uint32_t gvt_color(GhosttyColorRgb rgb) {
  return 0xFF000000u | ((uint32_t)rgb.r << 16) | ((uint32_t)rgb.g << 8) | (uint32_t)rgb.b;
}

static uint32_t gvt_clamp_u32(uint64_t value) {
  return value > UINT32_MAX ? UINT32_MAX : (uint32_t)value;
}

static bool gvt_mode(GvtTerminal* t, GhosttyMode mode) {
  GhosttyTerminalModeConfig config = {.mode = mode, .value = false};
  if (ghostty_terminal_get(t->terminal, GHOSTTY_TERMINAL_DATA_MODE, &config) != GHOSTTY_SUCCESS) return false;
  return config.value;
}

static void gvt_on_write_pty(GhosttyTerminal terminal, void* userdata, const uint8_t* data, size_t len) {
  (void)terminal;
  GvtTerminal* t = (GvtTerminal*)userdata;
  if (t != NULL) gvt_buffer_append(&t->replies, data, len);
}

static void gvt_on_bell(GhosttyTerminal terminal, void* userdata) {
  (void)terminal;
  GvtTerminal* t = (GvtTerminal*)userdata;
  if (t != NULL && t->bells < UINT32_MAX) t->bells++;
}

static size_t gvt_utf8_prefix(const uint8_t* text, size_t len, size_t max) {
  if (len <= max) return len;
  size_t end = max;
  while (end > 0 && (text[end] & 0xC0) == 0x80) end--;
  return end;
}

static size_t gvt_utf8_suffix_start(const uint8_t* text, size_t len, size_t max) {
  if (len <= max) return 0;
  size_t start = len - max;
  while (start < len && (text[start] & 0xC0) == 0x80) start++;
  return start;
}

static bool gvt_alternate_screen(GvtTerminal* t) {
  GhosttyTerminalScreen screen = GHOSTTY_TERMINAL_SCREEN_PRIMARY;
  return ghostty_terminal_get(t->terminal, GHOSTTY_TERMINAL_DATA_ACTIVE_SCREEN, &screen) == GHOSTTY_SUCCESS &&
         screen == GHOSTTY_TERMINAL_SCREEN_ALTERNATE;
}

static bool gvt_cursor_point(GvtTerminal* t, GhosttyPoint* out) {
  uint16_t x = 0;
  uint16_t y = 0;
  if (ghostty_terminal_get(t->terminal, GHOSTTY_TERMINAL_DATA_CURSOR_X, &x) != GHOSTTY_SUCCESS ||
      ghostty_terminal_get(t->terminal, GHOSTTY_TERMINAL_DATA_CURSOR_Y, &y) != GHOSTTY_SUCCESS) {
    return false;
  }
  memset(out, 0, sizeof(*out));
  out->tag = GHOSTTY_POINT_TAG_ACTIVE;
  out->value.coordinate.x = x;
  out->value.coordinate.y = y;
  return true;
}

static GhosttyTrackedGridRef gvt_track_cursor(GvtTerminal* t) {
  GhosttyPoint point;
  GhosttyTrackedGridRef ref = NULL;
  if (!gvt_cursor_point(t, &point) ||
      ghostty_terminal_grid_ref_track(t->terminal, point, &ref) != GHOSTTY_SUCCESS) {
    return NULL;
  }
  return ref;
}

static void gvt_command_drop(GvtTerminal* t, size_t index) {
  GvtCommand* command = &t->commands[index];
  ghostty_tracked_grid_ref_free(command->start);
  ghostty_tracked_grid_ref_free(command->end);
  free(command->line);
  memmove(command, command + 1, (t->command_count - index - 1) * sizeof(GvtCommand));
  t->command_count--;
}

static void gvt_commands_clear(GvtTerminal* t) {
  while (t->command_count > 0) gvt_command_drop(t, t->command_count - 1);
  t->has_prompt_marks = false;
}

static void gvt_commands_prune(GvtTerminal* t) {
  for (size_t i = t->command_count; i > 0; i--) {
    if (!ghostty_tracked_grid_ref_has_value(t->commands[i - 1].start)) gvt_command_drop(t, i - 1);
  }
}

static GvtCommand* gvt_open_command(GvtTerminal* t) {
  if (t->command_count == 0) return NULL;
  GvtCommand* last = &t->commands[t->command_count - 1];
  return last->end == NULL ? last : NULL;
}

static void gvt_command_end(GvtTerminal* t, GvtCommand* command, bool has_exit_code, int32_t exit_code) {
  GhosttyTrackedGridRef end = gvt_track_cursor(t);
  if (end == NULL) {
    gvt_command_drop(t, (size_t)(command - t->commands));
    return;
  }
  command->end = end;
  command->has_exit_code = has_exit_code;
  command->exit_code = has_exit_code ? exit_code : 0;
}

static void gvt_command_start(GvtTerminal* t, GhosttyString line) {
  gvt_commands_prune(t);
  GhosttyTrackedGridRef start = gvt_track_cursor(t);
  if (start == NULL) return;
  size_t len = line.ptr == NULL ? 0 : gvt_utf8_prefix(line.ptr, line.len, GVT_MAX_COMMAND_LINE);
  uint8_t* copy = NULL;
  if (len > 0) {
    copy = (uint8_t*)malloc(len);
    if (copy == NULL) {
      ghostty_tracked_grid_ref_free(start);
      return;
    }
    memcpy(copy, line.ptr, len);
  }
  if (t->command_count == GVT_MAX_COMMANDS) gvt_command_drop(t, 0);
  GvtCommand* command = &t->commands[t->command_count++];
  memset(command, 0, sizeof(*command));
  command->id = ++t->last_command_id;
  command->line = copy;
  command->line_len = len;
  command->start = start;
}

static void gvt_on_semantic_prompt(
    GhosttyTerminal terminal,
    void* userdata,
    const GhosttyTerminalSemanticPrompt* event) {
  (void)terminal;
  GvtTerminal* t = (GvtTerminal*)userdata;
  if (t == NULL || event == NULL) return;
  switch (event->kind) {
    case GHOSTTY_SEMANTIC_PROMPT_PROMPT_START:
    case GHOSTTY_SEMANTIC_PROMPT_INPUT_START:
    case GHOSTTY_SEMANTIC_PROMPT_OUTPUT_START:
    case GHOSTTY_SEMANTIC_PROMPT_COMMAND_END:
      break;
    default:
      return;
  }
  if (gvt_alternate_screen(t)) return;
  t->has_prompt_marks = true;

  GvtCommand* open = gvt_open_command(t);
  switch (event->kind) {
    case GHOSTTY_SEMANTIC_PROMPT_PROMPT_START:
      if (open != NULL && event->prompt_kind == GHOSTTY_SEMANTIC_PROMPT_PROMPT_PRIMARY) {
        gvt_command_end(t, open, false, 0);
      }
      break;
    case GHOSTTY_SEMANTIC_PROMPT_OUTPUT_START:
      if (open != NULL) gvt_command_end(t, open, false, 0);
      gvt_command_start(t, event->command);
      break;
    case GHOSTTY_SEMANTIC_PROMPT_COMMAND_END:
      if (open != NULL) gvt_command_end(t, open, event->has_exit_code, event->exit_code);
      break;
    default:
      break;
  }
}

static void gvt_on_reset(GhosttyTerminal terminal, void* userdata) {
  (void)terminal;
  GvtTerminal* t = (GvtTerminal*)userdata;
  if (t != NULL) gvt_commands_clear(t);
}

static void gvt_on_title_changed(GhosttyTerminal terminal, void* userdata) {
  (void)terminal;
  GvtTerminal* t = (GvtTerminal*)userdata;
  if (t != NULL) t->title_changes++;
}

static void gvt_restore_free(GvtTerminal* t) {
  GvtRestore* r = t->restore;
  if (r == NULL) return;
  ghostty_snapshot_decoder_free(r->decoder);
  gvt_buffer_release(&r->bytes);
  gvt_buffer_release(&r->records);
  free(r);
  t->restore = NULL;
}

static bool gvt_terminal_bind(GvtTerminal* t, GhosttyTerminal terminal) {
  size_t scrollback_bytes = SIZE_MAX;
  size_t scrollback_max_lines = t->scrollback_lines;
  size_t continuation_bytes = t->tracks_continuation ? GVT_CONTINUATION_MAX_BYTES : 0;
  return ghostty_terminal_set(terminal, GHOSTTY_TERMINAL_OPT_USERDATA, t) == GHOSTTY_SUCCESS &&
         ghostty_terminal_set(terminal, GHOSTTY_TERMINAL_OPT_WRITE_PTY, (const void*)gvt_on_write_pty) ==
             GHOSTTY_SUCCESS &&
         ghostty_terminal_set(terminal, GHOSTTY_TERMINAL_OPT_BELL, (const void*)gvt_on_bell) == GHOSTTY_SUCCESS &&
         ghostty_terminal_set(
             terminal, GHOSTTY_TERMINAL_OPT_SEMANTIC_PROMPT, (const void*)gvt_on_semantic_prompt) ==
             GHOSTTY_SUCCESS &&
         ghostty_terminal_set(terminal, GHOSTTY_TERMINAL_OPT_RESET, (const void*)gvt_on_reset) ==
             GHOSTTY_SUCCESS &&
         ghostty_terminal_set(terminal, GHOSTTY_TERMINAL_OPT_TITLE_CHANGED, (const void*)gvt_on_title_changed) ==
             GHOSTTY_SUCCESS &&
         ghostty_terminal_set(terminal, GHOSTTY_TERMINAL_OPT_SCROLLBACK_MAX_BYTES, &scrollback_bytes) ==
             GHOSTTY_SUCCESS &&
         ghostty_terminal_set(terminal, GHOSTTY_TERMINAL_OPT_SCROLLBACK_MAX_LINES, &scrollback_max_lines) ==
             GHOSTTY_SUCCESS &&
         ghostty_terminal_set(terminal, GHOSTTY_TERMINAL_OPT_CONTINUATION_MAX_BYTES, &continuation_bytes) ==
             GHOSTTY_SUCCESS;
}

static void gvt_search_free(GvtTerminal* t) {
  ghostty_search_free(t->search);
  t->search = NULL;
}

static bool gvt_search_start(GvtTerminal* t) {
  if (t->needle.len == 0) return true;
  if (t->search == NULL && ghostty_search_new(NULL, &t->search, t->terminal) != GHOSTTY_SUCCESS) {
    t->search = NULL;
    return false;
  }
  GhosttyString needle = {.ptr = t->needle.data, .len = t->needle.len};
  return ghostty_search_set(t->search, GHOSTTY_SEARCH_OPT_NEEDLE, &needle) == GHOSTTY_SUCCESS;
}

GVT_UNUSED static void gvt_terminal_free(GvtTerminal* t) {
  if (t == NULL) return;
  gvt_search_free(t);
  gvt_restore_free(t);
  gvt_commands_clear(t);
  ghostty_selection_gesture_event_free(t->selection_tick);
  ghostty_selection_gesture_event_free(t->selection_release);
  ghostty_selection_gesture_event_free(t->selection_drag);
  ghostty_selection_gesture_event_free(t->selection_press);
  ghostty_selection_gesture_free(t->selection_gesture, t->terminal);
  ghostty_mouse_event_free(t->mouse_event);
  ghostty_mouse_encoder_free(t->mouse_encoder);
  ghostty_key_event_free(t->key_event);
  ghostty_key_encoder_free(t->key_encoder);
  ghostty_render_state_image_iterator_free(t->image_iterator);
  ghostty_render_state_row_cells_free(t->row_cells);
  ghostty_render_state_row_iterator_free(t->row_iterator);
  ghostty_render_state_free(t->render_state);
  ghostty_terminal_free(t->terminal);
  gvt_buffer_release(&t->replies);
  gvt_buffer_release(&t->output);
  gvt_buffer_release(&t->frame);
  gvt_buffer_release(&t->graphemes);
  gvt_buffer_release(&t->uri);
  gvt_buffer_release(&t->placements);
  gvt_buffer_release(&t->needle);
  gvt_buffer_release(&t->search_matches);
  gvt_buffer_release(&t->search_spans);
  gvt_buffer_release(&t->drawn_spans);
  gvt_buffer_release(&t->row_spans);
  free(t);
}

GVT_UNUSED static GvtTerminal* gvt_terminal_new(
    uint16_t cols,
    uint16_t rows,
    uint32_t cell_width,
    uint32_t cell_height,
    uint32_t scrollback_lines) {
  GvtTerminal* t = (GvtTerminal*)calloc(1, sizeof(GvtTerminal));
  if (t == NULL) return NULL;
  t->cols = cols;
  t->rows = rows;
  t->cell_width = cell_width;
  t->cell_height = cell_height;
  t->view_cell_width = cell_width;
  t->view_cell_height = cell_height;
  t->scrollback_lines = scrollback_lines;

  bool created =
      ghostty_terminal_new(NULL, &t->terminal, cols, rows) == GHOSTTY_SUCCESS &&
      ghostty_render_state_new(NULL, &t->render_state) == GHOSTTY_SUCCESS &&
      ghostty_render_state_row_iterator_new(NULL, &t->row_iterator) == GHOSTTY_SUCCESS &&
      ghostty_render_state_row_cells_new(NULL, &t->row_cells) == GHOSTTY_SUCCESS &&
      ghostty_render_state_image_iterator_new(NULL, &t->image_iterator) == GHOSTTY_SUCCESS &&
      ghostty_key_encoder_new(NULL, &t->key_encoder) == GHOSTTY_SUCCESS &&
      ghostty_key_event_new(NULL, &t->key_event) == GHOSTTY_SUCCESS &&
      ghostty_mouse_encoder_new(NULL, &t->mouse_encoder) == GHOSTTY_SUCCESS &&
      ghostty_mouse_event_new(NULL, &t->mouse_event) == GHOSTTY_SUCCESS &&
      ghostty_selection_gesture_new(NULL, &t->selection_gesture) == GHOSTTY_SUCCESS &&
      ghostty_selection_gesture_event_new(NULL, &t->selection_press, GHOSTTY_SELECTION_GESTURE_EVENT_TYPE_PRESS) ==
          GHOSTTY_SUCCESS &&
      ghostty_selection_gesture_event_new(NULL, &t->selection_drag, GHOSTTY_SELECTION_GESTURE_EVENT_TYPE_DRAG) ==
          GHOSTTY_SUCCESS &&
      ghostty_selection_gesture_event_new(
          NULL, &t->selection_release, GHOSTTY_SELECTION_GESTURE_EVENT_TYPE_RELEASE) == GHOSTTY_SUCCESS &&
      ghostty_selection_gesture_event_new(
          NULL, &t->selection_tick, GHOSTTY_SELECTION_GESTURE_EVENT_TYPE_AUTOSCROLL_TICK) == GHOSTTY_SUCCESS &&
      ghostty_terminal_resize(t->terminal, cols, rows, cell_width, cell_height) == GHOSTTY_SUCCESS &&
      gvt_terminal_bind(t, t->terminal);
  if (!created) {
    gvt_terminal_free(t);
    return NULL;
  }
  return t;
}

GVT_UNUSED static bool gvt_terminal_init(void) {
  return ghostty_sys_set(GHOSTTY_SYS_OPT_DECODE_PNG, (const void*)gvt_decode_png) == GHOSTTY_SUCCESS;
}

GVT_UNUSED static bool gvt_terminal_has_kitty_graphics(void) {
  bool enabled = false;
  return ghostty_build_info(GHOSTTY_BUILD_INFO_KITTY_GRAPHICS, &enabled) == GHOSTTY_SUCCESS && enabled;
}

static bool gvt_apply_image_limit(GhosttyTerminal terminal, uint64_t bytes) {
  size_t apc_bytes = bytes > (uint64_t)SIZE_MAX ? SIZE_MAX : (size_t)bytes;
  return ghostty_terminal_set(terminal, GHOSTTY_TERMINAL_OPT_KITTY_IMAGE_STORAGE_LIMIT, &bytes) == GHOSTTY_SUCCESS &&
         ghostty_terminal_set(terminal, GHOSTTY_TERMINAL_OPT_APC_MAX_BYTES_KITTY, &apc_bytes) == GHOSTTY_SUCCESS;
}

GVT_UNUSED static bool gvt_terminal_set_image_limit(GvtTerminal* t, uint64_t bytes) {
  if (!gvt_apply_image_limit(t->terminal, bytes)) return false;
  t->image_limit = bytes;
  t->has_image_limit = true;
  return true;
}

GVT_UNUSED static void gvt_terminal_set_view_cell_size(
    GvtTerminal* t,
    uint32_t cell_width,
    uint32_t cell_height) {
  t->view_cell_width = cell_width;
  t->view_cell_height = cell_height;
}

GVT_UNUSED static void gvt_terminal_write(GvtTerminal* t, const uint8_t* data, size_t len) {
  ghostty_terminal_vt_write(t->terminal, data, len);
}

GVT_UNUSED static void gvt_terminal_reset(GvtTerminal* t) {
  ghostty_selection_gesture_reset(t->selection_gesture, t->terminal);
  gvt_commands_clear(t);
  ghostty_terminal_reset(t->terminal);
  t->replies.len = 0;
  t->pressed_buttons = 0;
  t->bells = 0;
}

GVT_UNUSED static const uint8_t* gvt_terminal_output(GvtTerminal* t) {
  return t->output.data;
}

GVT_UNUSED static int64_t gvt_terminal_take_replies(GvtTerminal* t) {
  t->output.len = 0;
  if (!gvt_buffer_append(&t->output, t->replies.data, t->replies.len)) return -1;
  t->replies.len = 0;
  return (int64_t)t->output.len;
}

GVT_UNUSED static bool gvt_terminal_resize(
    GvtTerminal* t,
    uint16_t cols,
    uint16_t rows,
    uint32_t cell_width,
    uint32_t cell_height) {
  if (ghostty_terminal_resize(t->terminal, cols, rows, cell_width, cell_height) != GHOSTTY_SUCCESS) return false;
  t->cols = cols;
  t->rows = rows;
  t->cell_width = cell_width;
  t->cell_height = cell_height;
  return true;
}

GVT_UNUSED static bool gvt_terminal_scroll(GvtTerminal* t, int32_t kind, int32_t lines) {
  GhosttyTerminalScrollViewport behavior;
  memset(&behavior, 0, sizeof(behavior));
  switch (kind) {
    case GVT_SCROLL_TOP:
      behavior.tag = GHOSTTY_TERMINAL_SCROLL_VIEWPORT_TOP;
      break;
    case GVT_SCROLL_BOTTOM:
      behavior.tag = GHOSTTY_TERMINAL_SCROLL_VIEWPORT_BOTTOM;
      break;
    case GVT_SCROLL_LINES:
      behavior.tag = GHOSTTY_TERMINAL_SCROLL_VIEWPORT_DELTA;
      behavior.value.delta = (intptr_t)lines;
      break;
    case GVT_SCROLL_PROMPTS:
      behavior.tag = GHOSTTY_TERMINAL_SCROLL_VIEWPORT_DELTA_PROMPT;
      behavior.value.delta_prompt = (intptr_t)lines;
      break;
    default:
      return false;
  }
  return ghostty_terminal_scroll_viewport(t->terminal, behavior) == GHOSTTY_SUCCESS;
}

static GhosttyColorRgb gvt_rgb(uint32_t color) {
  GhosttyColorRgb rgb = {.r = (uint8_t)(color >> 16), .g = (uint8_t)(color >> 8), .b = (uint8_t)color};
  return rgb;
}

static bool gvt_apply_colors(GvtTerminal* t, GhosttyTerminal terminal) {
  GhosttyColorRgb palette[GVT_PALETTE_SIZE];
  if (ghostty_terminal_set(terminal, GHOSTTY_TERMINAL_OPT_COLOR_PALETTE, NULL) != GHOSTTY_SUCCESS ||
      ghostty_terminal_get(terminal, GHOSTTY_TERMINAL_DATA_COLOR_PALETTE_DEFAULT, palette) != GHOSTTY_SUCCESS) {
    return false;
  }
  for (size_t i = 0; i < t->palette_start_len; i++) palette[i] = gvt_rgb(t->palette_start[i]);

  GhosttyColorRgb foreground_rgb = gvt_rgb(t->foreground);
  GhosttyColorRgb background_rgb = gvt_rgb(t->background);
  GhosttyColorRgb cursor_rgb = gvt_rgb(t->cursor);
  return ghostty_terminal_set(terminal, GHOSTTY_TERMINAL_OPT_COLOR_PALETTE, palette) == GHOSTTY_SUCCESS &&
         ghostty_terminal_set(terminal, GHOSTTY_TERMINAL_OPT_COLOR_FOREGROUND, &foreground_rgb) == GHOSTTY_SUCCESS &&
         ghostty_terminal_set(terminal, GHOSTTY_TERMINAL_OPT_COLOR_BACKGROUND, &background_rgb) == GHOSTTY_SUCCESS &&
         ghostty_terminal_set(terminal, GHOSTTY_TERMINAL_OPT_COLOR_CURSOR, t->has_cursor ? &cursor_rgb : NULL) ==
             GHOSTTY_SUCCESS;
}

GVT_UNUSED static bool gvt_terminal_set_colors(
    GvtTerminal* t,
    uint32_t foreground,
    uint32_t background,
    uint32_t cursor,
    bool has_cursor,
    const uint32_t* palette_start,
    size_t palette_start_len) {
  if (palette_start_len > GVT_PALETTE_SIZE) return false;
  t->foreground = foreground;
  t->background = background;
  t->cursor = cursor;
  t->has_cursor = has_cursor;
  if (palette_start_len > 0) memcpy(t->palette_start, palette_start, palette_start_len * sizeof(uint32_t));
  t->palette_start_len = palette_start_len;
  t->has_colors = true;
  return gvt_apply_colors(t, t->terminal);
}

static uint32_t gvt_modes(GvtTerminal* t) {
  uint32_t modes = 0;
  if (gvt_mode(t, GHOSTTY_MODE_CURSOR_KEYS)) modes |= GVT_MODE_APPLICATION_CURSOR_KEYS;
  if (gvt_mode(t, GHOSTTY_MODE_KEYPAD_KEYS)) modes |= GVT_MODE_APPLICATION_KEYPAD;
  if (gvt_mode(t, GHOSTTY_MODE_BRACKETED_PASTE)) modes |= GVT_MODE_BRACKETED_PASTE;
  if (gvt_mode(t, GHOSTTY_MODE_FOCUS_EVENT)) modes |= GVT_MODE_FOCUS_REPORTING;
  if (gvt_mode(t, GHOSTTY_MODE_MOUSE_ALTERNATE_SCROLL)) modes |= GVT_MODE_ALTERNATE_SCROLL;
  if (gvt_mode(t, GHOSTTY_MODE_SYNCHRONIZED_OUTPUT)) modes |= GVT_MODE_SYNCHRONIZED_OUTPUT;
  if (gvt_mode(t, GHOSTTY_MODE_REVERSE_COLORS)) modes |= GVT_MODE_REVERSE_COLORS;
  bool mouse_tracking = false;
  if (ghostty_terminal_get(t->terminal, GHOSTTY_TERMINAL_DATA_MOUSE_TRACKING, &mouse_tracking) == GHOSTTY_SUCCESS &&
      mouse_tracking) {
    modes |= GVT_MODE_MOUSE_TRACKING;
  }
  return modes;
}

static bool gvt_viewport_ref(GvtTerminal* t, uint16_t x, uint16_t y, GhosttyGridRef* out) {
  GhosttyPoint point;
  memset(&point, 0, sizeof(point));
  point.tag = GHOSTTY_POINT_TAG_VIEWPORT;
  point.value.coordinate.x = x;
  point.value.coordinate.y = y;
  return ghostty_terminal_grid_ref(t->terminal, point, out) == GHOSTTY_SUCCESS;
}

static bool gvt_screen_coordinate(GvtTerminal* t, GhosttyPoint point, GhosttyPointCoordinate* out) {
  GhosttyGridRef ref;
  memset(&ref, 0, sizeof(ref));
  return ghostty_terminal_grid_ref(t->terminal, point, &ref) == GHOSTTY_SUCCESS &&
         ghostty_terminal_point_from_grid_ref(t->terminal, &ref, GHOSTTY_POINT_TAG_SCREEN, out) == GHOSTTY_SUCCESS;
}

static bool gvt_command_screen_rows(
    const GvtCommand* command,
    const GhosttyPointCoordinate* cursor,
    uint32_t* first,
    uint32_t* last) {
  GhosttyPointCoordinate start = {0, 0};
  GhosttyPointCoordinate end = {0, 0};
  if (ghostty_tracked_grid_ref_point(command->start, GHOSTTY_POINT_TAG_SCREEN, &start) != GHOSTTY_SUCCESS) {
    return false;
  }
  if (command->end == NULL) {
    end = *cursor;
  } else if (ghostty_tracked_grid_ref_point(command->end, GHOSTTY_POINT_TAG_SCREEN, &end) != GHOSTTY_SUCCESS) {
    return false;
  }
  if (end.y < start.y || (end.y == start.y && end.x == 0)) return false;
  *first = start.y;
  *last = end.x == 0 ? end.y - 1 : end.y;
  return true;
}

static bool gvt_frame_commands(GvtTerminal* t, uint16_t rows, uint16_t* count) {
  *count = 0;
  gvt_commands_prune(t);
  if (t->command_count == 0 || rows == 0 || gvt_alternate_screen(t)) return true;

  GhosttyPoint top_point;
  memset(&top_point, 0, sizeof(top_point));
  top_point.tag = GHOSTTY_POINT_TAG_VIEWPORT;
  GhosttyPoint cursor_point;
  GhosttyPointCoordinate top = {0, 0};
  GhosttyPointCoordinate cursor = {0, 0};
  if (!gvt_screen_coordinate(t, top_point, &top) || !gvt_cursor_point(t, &cursor_point) ||
      !gvt_screen_coordinate(t, cursor_point, &cursor)) {
    return false;
  }
  uint32_t bottom = top.y + rows - 1;

  for (size_t i = 0; i < t->command_count; i++) {
    const GvtCommand* command = &t->commands[i];
    uint32_t first = 0;
    uint32_t last = 0;
    if (!gvt_command_screen_rows(command, &cursor, &first, &last)) continue;
    if (last < top.y || first > bottom) continue;
    uint16_t first_row = (uint16_t)((first < top.y ? top.y : first) - top.y);
    uint16_t last_row = (uint16_t)((last > bottom ? bottom : last) - top.y);
    if (!gvt_buffer_u32(&t->frame, command->id) ||
        !gvt_buffer_u16(&t->frame, first_row) ||
        !gvt_buffer_u16(&t->frame, last_row) ||
        !gvt_buffer_u8(&t->frame, command->end == NULL ? GVT_COMMAND_RUNNING : GVT_COMMAND_ENDED) ||
        !gvt_buffer_u8(&t->frame, command->has_exit_code ? 1 : 0) ||
        !gvt_buffer_u16(&t->frame, 0) ||
        !gvt_buffer_u32(&t->frame, (uint32_t)command->exit_code)) {
      return false;
    }
    (*count)++;
  }
  return true;
}

static uint16_t gvt_search_flags(GvtTerminal* t, uint32_t* match_count, uint32_t* selected_index) {
  if (t->search == NULL || t->needle.len == 0) return GVT_SEARCH_CAUGHT_UP;
  GhosttySearchStatus status = GHOSTTY_SEARCH_STATUS_FEED_REQUIRED;
  size_t total = 0;
  size_t selected = 0;
  ghostty_search_get(t->search, GHOSTTY_SEARCH_DATA_STATUS, &status);
  if (ghostty_search_get(t->search, GHOSTTY_SEARCH_DATA_TOTAL_MATCHES, &total) == GHOSTTY_SUCCESS) {
    *match_count = gvt_clamp_u32(total);
  }
  if (ghostty_search_get(t->search, GHOSTTY_SEARCH_DATA_SELECTED_INDEX, &selected) == GHOSTTY_SUCCESS &&
      selected < GVT_SEARCH_NO_SELECTION) {
    *selected_index = (uint32_t)selected;
  }
  uint16_t flags = GVT_SEARCH_HAS_NEEDLE;
  if (status == GHOSTTY_SEARCH_STATUS_COMPLETE) flags |= GVT_SEARCH_CAUGHT_UP;
  return flags;
}

static bool gvt_frame_header(GvtTerminal* t, const GhosttyRenderStateColors* colors) {
  GvtBuffer* frame = &t->frame;

  uint16_t cols = 0;
  uint16_t rows = 0;
  GhosttyRenderStateDirty dirty = GHOSTTY_RENDER_STATE_DIRTY_FALSE;
  GhosttyRenderStateCursor cursor = GHOSTTY_INIT_SIZED(GhosttyRenderStateCursor);
  if (ghostty_render_state_get(t->render_state, GHOSTTY_RENDER_STATE_DATA_COLS, &cols) != GHOSTTY_SUCCESS ||
      ghostty_render_state_get(t->render_state, GHOSTTY_RENDER_STATE_DATA_ROWS, &rows) != GHOSTTY_SUCCESS ||
      ghostty_render_state_get(t->render_state, GHOSTTY_RENDER_STATE_DATA_DIRTY, &dirty) != GHOSTTY_SUCCESS ||
      ghostty_render_state_get(t->render_state, GHOSTTY_RENDER_STATE_DATA_CURSOR, &cursor) != GHOSTTY_SUCCESS) {
    return false;
  }

  GhosttyTerminalScreen screen = GHOSTTY_TERMINAL_SCREEN_PRIMARY;
  GhosttyTerminalScrollbar scrollbar = {0, 0, 0};
  GhosttyString title = {NULL, 0};
  GhosttyString pwd = {NULL, 0};
  if (ghostty_terminal_get(t->terminal, GHOSTTY_TERMINAL_DATA_ACTIVE_SCREEN, &screen) != GHOSTTY_SUCCESS ||
      ghostty_terminal_get(t->terminal, GHOSTTY_TERMINAL_DATA_SCROLLBAR, &scrollbar) != GHOSTTY_SUCCESS ||
      ghostty_terminal_get(t->terminal, GHOSTTY_TERMINAL_DATA_TITLE, &title) != GHOSTTY_SUCCESS ||
      ghostty_terminal_get(t->terminal, GHOSTTY_TERMINAL_DATA_PWD, &pwd) != GHOSTTY_SUCCESS) {
    return false;
  }

  uint8_t cursor_flags = 0;
  if (cursor.visible) cursor_flags |= GVT_CURSOR_VISIBLE;
  if (cursor.blinking) cursor_flags |= GVT_CURSOR_BLINKING;
  if (cursor.viewport_has_value) cursor_flags |= GVT_CURSOR_IN_VIEWPORT;
  if (cursor.password_input) cursor_flags |= GVT_CURSOR_PASSWORD_INPUT;
  if (cursor.wide_tail) cursor_flags |= GVT_CURSOR_WIDE_TAIL;

  uint32_t match_count = 0;
  uint32_t selected_index = GVT_SEARCH_NO_SELECTION;
  uint16_t search_flags = gvt_search_flags(t, &match_count, &selected_index);

  size_t title_len = title.len > UINT16_MAX ? UINT16_MAX : title.len;
  size_t pwd_len = pwd.len > UINT16_MAX ? 0 : pwd.len;
  uint16_t frame_flags = t->has_prompt_marks ? GVT_FRAME_HAS_PROMPT_MARKS : 0;
  uint16_t command_count = 0;

  bool written = gvt_buffer_u16(frame, cols) &&
         gvt_buffer_u16(frame, rows) &&
         gvt_buffer_u8(frame, (uint8_t)dirty) &&
         gvt_buffer_u8(frame, (uint8_t)screen) &&
         gvt_buffer_u8(frame, (uint8_t)cursor.visual_style) &&
         gvt_buffer_u8(frame, cursor_flags) &&
         gvt_buffer_u16(frame, cursor.viewport_x) &&
         gvt_buffer_u16(frame, cursor.viewport_y) &&
         gvt_buffer_u32(frame, gvt_color(colors->foreground)) &&
         gvt_buffer_u32(frame, gvt_color(colors->background)) &&
         gvt_buffer_u32(frame, colors->cursor_has_value ? gvt_color(colors->cursor) : 0) &&
         gvt_buffer_u32(frame, gvt_modes(t)) &&
         gvt_buffer_u32(frame, gvt_clamp_u32(scrollbar.total)) &&
         gvt_buffer_u32(frame, gvt_clamp_u32(scrollbar.offset)) &&
         gvt_buffer_u32(frame, gvt_clamp_u32(scrollbar.len)) &&
         gvt_buffer_u16(frame, 0) &&
         gvt_buffer_u16(frame, (uint16_t)title_len) &&
         gvt_buffer_u32(frame, t->bells) &&
         gvt_buffer_u16(frame, 0) &&
         gvt_buffer_u16(frame, frame_flags) &&
         gvt_buffer_u16(frame, (uint16_t)pwd_len) &&
         gvt_buffer_u16(frame, 0) &&
         gvt_buffer_u32(frame, match_count) &&
         gvt_buffer_u32(frame, selected_index) &&
         gvt_buffer_u16(frame, search_flags) &&
         gvt_buffer_u16(frame, 0) &&
         gvt_buffer_append(frame, title.ptr, title_len) &&
         gvt_buffer_pad(frame, title_len) &&
         gvt_buffer_append(frame, pwd.ptr, pwd_len) &&
         gvt_buffer_pad(frame, pwd_len) &&
         gvt_frame_commands(t, rows, &command_count);
  if (written) memcpy(frame->data + GVT_FRAME_COMMAND_COUNT_OFFSET, &command_count, sizeof(command_count));
  return written;
}

static uint16_t gvt_row_search_flag(GvtTerminal* t, uint16_t x) {
  const GvtSearchSpan* spans = (const GvtSearchSpan*)t->row_spans.data;
  size_t count = t->row_spans.len / sizeof(GvtSearchSpan);
  uint16_t flag = 0;
  for (size_t i = 0; i < count; i++) {
    if (x >= spans[i].first_column && x <= spans[i].last_column) flag |= spans[i].flag;
  }
  return (flag & GVT_CELL_SEARCH_SELECTED) != 0 ? GVT_CELL_SEARCH_SELECTED : flag;
}

static bool gvt_collect_row_spans(GvtTerminal* t, uint16_t y, uint16_t columns) {
  t->row_spans.len = 0;
  const GvtSearchSpan* spans = (const GvtSearchSpan*)t->search_spans.data;
  size_t count = t->search_spans.len / sizeof(GvtSearchSpan);
  for (size_t i = 0; i < count; i++) {
    const GvtSearchSpan* span = &spans[i];
    if (y < span->first_row || y > span->last_row) continue;
    GvtSearchSpan row = {
        .first_row = y,
        .last_row = y,
        .first_column = y == span->first_row ? span->first_column : 0,
        .last_column = y == span->last_row ? span->last_column : (uint16_t)(columns - 1),
        .flag = span->flag,
    };
    if (!gvt_buffer_append(&t->row_spans, &row, sizeof(row))) return false;
  }
  return true;
}

static bool gvt_frame_cell(
    GvtTerminal* t,
    const GhosttyRenderStateColors* colors,
    uint16_t x,
    uint16_t* search_flag) {
  GhosttyRenderStateRowCells cells = t->row_cells;

  GhosttyCell raw = 0;
  GhosttyCellWide wide = GHOSTTY_CELL_WIDE_NARROW;
  if (ghostty_render_state_row_cells_get(cells, GHOSTTY_RENDER_STATE_ROW_CELLS_DATA_RAW, &raw) != GHOSTTY_SUCCESS ||
      ghostty_cell_get(raw, GHOSTTY_CELL_DATA_WIDE, &wide) != GHOSTTY_SUCCESS) {
    return false;
  }

  uint32_t codepoints[GVT_MAX_CELL_CODEPOINTS];
  GhosttyCodepointBuffer graphemes = {.ptr = codepoints, .cap = GVT_MAX_CELL_CODEPOINTS, .len = 0};
  GhosttyResult graphemes_result =
      ghostty_render_state_row_cells_get(cells, GHOSTTY_RENDER_STATE_ROW_CELLS_DATA_GRAPHEMES_BUF, &graphemes);
  if (graphemes_result != GHOSTTY_SUCCESS && graphemes_result != GHOSTTY_OUT_OF_SPACE) return false;
  size_t count = graphemes.len < graphemes.cap ? graphemes.len : graphemes.cap;
  if (count > 0 && codepoints[0] == GVT_IMAGE_PLACEHOLDER) count = 0;

  uint32_t foreground = 0;
  uint32_t background = 0;
  uint32_t underline_color = 0;
  uint16_t flags = 0;
  GhosttyColorRgb rgb;
  if (ghostty_render_state_row_cells_get(cells, GHOSTTY_RENDER_STATE_ROW_CELLS_DATA_FG_COLOR, &rgb) ==
      GHOSTTY_SUCCESS) {
    foreground = gvt_color(rgb);
  }
  if (ghostty_render_state_row_cells_get(cells, GHOSTTY_RENDER_STATE_ROW_CELLS_DATA_BG_COLOR, &rgb) ==
      GHOSTTY_SUCCESS) {
    background = gvt_color(rgb);
  }

  bool has_styling = false;
  if (ghostty_render_state_row_cells_get(cells, GHOSTTY_RENDER_STATE_ROW_CELLS_DATA_HAS_STYLING, &has_styling) ==
          GHOSTTY_SUCCESS &&
      has_styling) {
    GhosttyStyle style;
    if (ghostty_render_state_row_cells_get(cells, GHOSTTY_RENDER_STATE_ROW_CELLS_DATA_STYLE, &style) !=
        GHOSTTY_SUCCESS) {
      return false;
    }
    flags = style.flags;
    if (style.underline_color.tag == GHOSTTY_STYLE_COLOR_RGB) {
      underline_color = gvt_color(style.underline_color.value.rgb);
    } else if (style.underline_color.tag == GHOSTTY_STYLE_COLOR_PALETTE) {
      underline_color = gvt_color(colors->palette[style.underline_color.value.palette]);
    }
  }

  uint8_t extra = count > 1 ? (uint8_t)(count - 1) : 0;
  if (extra > 0 && !gvt_buffer_append(&t->graphemes, &codepoints[1], extra * sizeof(uint32_t))) return false;
  if (wide != GHOSTTY_CELL_WIDE_SPACER_TAIL) *search_flag = gvt_row_search_flag(t, x);

  return gvt_buffer_u32(&t->frame, count > 0 ? codepoints[0] : 0) &&
         gvt_buffer_u32(&t->frame, foreground) &&
         gvt_buffer_u32(&t->frame, background) &&
         gvt_buffer_u32(&t->frame, underline_color) &&
         gvt_buffer_u16(&t->frame, flags | *search_flag) &&
         gvt_buffer_u8(&t->frame, (uint8_t)wide) &&
         gvt_buffer_u8(&t->frame, extra);
}

static bool gvt_link_uri(GvtTerminal* t, uint16_t x, uint16_t y, size_t* len) {
  *len = 0;
  GhosttyGridRef ref;
  memset(&ref, 0, sizeof(ref));
  GhosttyCell cell = 0;
  bool has_link = false;
  if (!gvt_viewport_ref(t, x, y, &ref) ||
      ghostty_grid_ref_cell(&ref, &cell) != GHOSTTY_SUCCESS ||
      ghostty_cell_get(cell, GHOSTTY_CELL_DATA_HAS_HYPERLINK, &has_link) != GHOSTTY_SUCCESS) {
    return false;
  }
  if (!has_link) return true;
  GhosttyResult result = ghostty_grid_ref_hyperlink_uri(&ref, t->uri.data, GVT_MAX_LINK_URI, len);
  if (result == GHOSTTY_OUT_OF_SPACE) {
    *len = 0;
    return true;
  }
  return result == GHOSTTY_SUCCESS;
}

static bool gvt_frame_links(GvtTerminal* t, uint16_t y, uint16_t columns, uint16_t* count) {
  *count = 0;
  if (!gvt_buffer_reserve(&t->uri, GVT_MAX_LINK_URI)) return false;
  GvtBuffer* frame = &t->frame;
  size_t run = SIZE_MAX;
  size_t run_len = 0;
  for (uint16_t x = 0; x < columns; x++) {
    size_t len = 0;
    if (!gvt_link_uri(t, x, y, &len)) return false;
    if (run != SIZE_MAX && len == run_len &&
        memcmp(frame->data + run + GVT_LINK_HEADER_SIZE, t->uri.data, len) == 0) {
      memcpy(frame->data + run + GVT_LINK_END_OFFSET, &x, sizeof(x));
      continue;
    }
    if (run != SIZE_MAX && !gvt_buffer_pad(frame, run_len)) return false;
    run = SIZE_MAX;
    if (len == 0) continue;
    run = frame->len;
    run_len = len;
    if (!gvt_buffer_u16(frame, x) ||
        !gvt_buffer_u16(frame, x) ||
        !gvt_buffer_u32(frame, (uint32_t)len) ||
        !gvt_buffer_append(frame, t->uri.data, len)) {
      return false;
    }
    (*count)++;
  }
  return run == SIZE_MAX || gvt_buffer_pad(frame, run_len);
}

static bool gvt_frame_row(GvtTerminal* t, const GhosttyRenderStateColors* colors, uint16_t y) {
  GvtBuffer* frame = &t->frame;

  GhosttyRow raw = 0;
  bool wrapped = false;
  bool wrap_continuation = false;
  bool has_links = false;
  GhosttyRowSemanticPrompt prompt = GHOSTTY_ROW_SEMANTIC_NONE;
  if (ghostty_render_state_row_get(t->row_iterator, GHOSTTY_RENDER_STATE_ROW_DATA_RAW, &raw) != GHOSTTY_SUCCESS ||
      ghostty_row_get(raw, GHOSTTY_ROW_DATA_WRAP, &wrapped) != GHOSTTY_SUCCESS ||
      ghostty_row_get(raw, GHOSTTY_ROW_DATA_WRAP_CONTINUATION, &wrap_continuation) != GHOSTTY_SUCCESS ||
      ghostty_row_get(raw, GHOSTTY_ROW_DATA_SEMANTIC_PROMPT, &prompt) != GHOSTTY_SUCCESS ||
      ghostty_row_get(raw, GHOSTTY_ROW_DATA_HYPERLINK, &has_links) != GHOSTTY_SUCCESS ||
      ghostty_render_state_row_get(t->row_iterator, GHOSTTY_RENDER_STATE_ROW_DATA_CELLS, &t->row_cells) !=
          GHOSTTY_SUCCESS) {
    return false;
  }

  uint16_t flags = 0;
  if (wrapped) flags |= GVT_ROW_WRAPPED;
  if (wrap_continuation) flags |= GVT_ROW_WRAP_CONTINUATION;
  if (prompt == GHOSTTY_ROW_SEMANTIC_PROMPT) flags |= GVT_ROW_PROMPT;
  if (prompt == GHOSTTY_ROW_SEMANTIC_PROMPT_CONTINUATION) flags |= GVT_ROW_PROMPT_CONTINUATION;
  GhosttyRenderStateRowSelection selection = GHOSTTY_INIT_SIZED(GhosttyRenderStateRowSelection);
  if (ghostty_render_state_row_get(t->row_iterator, GHOSTTY_RENDER_STATE_ROW_DATA_SELECTION, &selection) ==
      GHOSTTY_SUCCESS) {
    flags |= GVT_ROW_HAS_SELECTION;
  } else {
    selection.start_x = 0;
    selection.end_x = 0;
  }

  size_t row_offset = frame->len;
  if (!gvt_buffer_u16(frame, y) ||
      !gvt_buffer_u16(frame, flags) ||
      !gvt_buffer_u16(frame, selection.start_x) ||
      !gvt_buffer_u16(frame, selection.end_x) ||
      !gvt_buffer_u16(frame, 0) ||
      !gvt_buffer_u16(frame, 0)) {
    return false;
  }

  t->graphemes.len = 0;
  uint16_t cell_count = 0;
  uint16_t search_flag = 0;
  if (!gvt_collect_row_spans(t, y, t->cols)) return false;
  while (ghostty_render_state_row_cells_next(t->row_cells)) {
    if (!gvt_frame_cell(t, colors, cell_count, &search_flag)) return false;
    cell_count++;
  }
  memcpy(frame->data + row_offset + GVT_ROW_CELL_COUNT_OFFSET, &cell_count, sizeof(cell_count));
  if (!gvt_buffer_append(frame, t->graphemes.data, t->graphemes.len)) return false;
  if (!has_links) return true;

  uint16_t link_count = 0;
  if (!gvt_frame_links(t, y, cell_count, &link_count)) return false;
  memcpy(frame->data + row_offset + GVT_ROW_LINK_COUNT_OFFSET, &link_count, sizeof(link_count));
  return true;
}

static int gvt_compare_placements(const void* left, const void* right) {
  const GvtImagePlacement* a = (const GvtImagePlacement*)left;
  const GvtImagePlacement* b = (const GvtImagePlacement*)right;
  if (a->layer != b->layer) return a->layer < b->layer ? -1 : 1;
  if (a->z != b->z) return a->z < b->z ? -1 : 1;
  if (a->image_id != b->image_id) return a->image_id < b->image_id ? -1 : 1;
  if (a->placement_id != b->placement_id) return a->placement_id < b->placement_id ? -1 : 1;
  return 0;
}

static bool gvt_read_placement(GvtTerminal* t, GvtImagePlacement* out, bool* is_kitty) {
  GhosttyImageProtocol protocol = GHOSTTY_IMAGE_PROTOCOL_KITTY;
  if (ghostty_render_state_image_get(t->image_iterator, GHOSTTY_RENDER_STATE_IMAGE_DATA_PROTOCOL, &protocol) !=
      GHOSTTY_SUCCESS) {
    return false;
  }
  *is_kitty = protocol == GHOSTTY_IMAGE_PROTOCOL_KITTY;
  if (!*is_kitty) return true;

  GhosttyImageLayer layer = GHOSTTY_IMAGE_LAYER_ABOVE_TEXT;
  static const GhosttyRenderStateImageData keys[] = {
      GHOSTTY_RENDER_STATE_IMAGE_DATA_IMAGE_ID,
      GHOSTTY_RENDER_STATE_IMAGE_DATA_IMAGE_GENERATION,
      GHOSTTY_RENDER_STATE_IMAGE_DATA_LAYER,
      GHOSTTY_RENDER_STATE_IMAGE_DATA_Z,
      GHOSTTY_RENDER_STATE_IMAGE_DATA_VIEWPORT_COL,
      GHOSTTY_RENDER_STATE_IMAGE_DATA_VIEWPORT_ROW,
      GHOSTTY_RENDER_STATE_IMAGE_DATA_GRID_COLS,
      GHOSTTY_RENDER_STATE_IMAGE_DATA_GRID_ROWS,
      GHOSTTY_RENDER_STATE_IMAGE_DATA_CELL_OFFSET_X,
      GHOSTTY_RENDER_STATE_IMAGE_DATA_CELL_OFFSET_Y,
      GHOSTTY_RENDER_STATE_IMAGE_DATA_PIXEL_WIDTH,
      GHOSTTY_RENDER_STATE_IMAGE_DATA_PIXEL_HEIGHT,
      GHOSTTY_RENDER_STATE_IMAGE_DATA_SOURCE_X,
      GHOSTTY_RENDER_STATE_IMAGE_DATA_SOURCE_Y,
      GHOSTTY_RENDER_STATE_IMAGE_DATA_SOURCE_WIDTH,
      GHOSTTY_RENDER_STATE_IMAGE_DATA_SOURCE_HEIGHT,
      GHOSTTY_RENDER_STATE_IMAGE_DATA_KITTY_PLACEMENT_ID,
  };
  void* values[] = {
      &out->image_id,
      &out->generation,
      &layer,
      &out->z,
      &out->column,
      &out->row,
      &out->columns,
      &out->rows,
      &out->offset_x,
      &out->offset_y,
      &out->width,
      &out->height,
      &out->source_x,
      &out->source_y,
      &out->source_width,
      &out->source_height,
      &out->placement_id,
  };
  if (ghostty_render_state_image_get_multi(
          t->image_iterator, sizeof(keys) / sizeof(keys[0]), keys, values, NULL) != GHOSTTY_SUCCESS) {
    return false;
  }
  out->layer = (int32_t)layer;
  return true;
}

static bool gvt_frame_placement(GvtBuffer* frame, const GvtImagePlacement* p) {
  return gvt_buffer_u32(frame, p->image_id) &&
         gvt_buffer_u32(frame, p->placement_id) &&
         gvt_buffer_u32(frame, (uint32_t)p->generation) &&
         gvt_buffer_u32(frame, (uint32_t)(p->generation >> 32)) &&
         gvt_buffer_u32(frame, (uint32_t)p->layer) &&
         gvt_buffer_u32(frame, (uint32_t)p->z) &&
         gvt_buffer_u32(frame, (uint32_t)p->column) &&
         gvt_buffer_u32(frame, (uint32_t)p->row) &&
         gvt_buffer_u32(frame, p->columns) &&
         gvt_buffer_u32(frame, p->rows) &&
         gvt_buffer_u32(frame, p->offset_x) &&
         gvt_buffer_u32(frame, p->offset_y) &&
         gvt_buffer_u32(frame, p->width) &&
         gvt_buffer_u32(frame, p->height) &&
         gvt_buffer_u32(frame, p->source_x) &&
         gvt_buffer_u32(frame, p->source_y) &&
         gvt_buffer_u32(frame, p->source_width) &&
         gvt_buffer_u32(frame, p->source_height);
}

static bool gvt_frame_images(GvtTerminal* t, bool all_rows) {
  uint64_t generation = 0;
  if (ghostty_render_state_get(
          t->render_state, GHOSTTY_RENDER_STATE_DATA_IMAGE_PLACEMENTS_GENERATION, &generation) != GHOSTTY_SUCCESS) {
    return false;
  }
  bool listed = all_rows || !t->has_placements_generation || generation != t->placements_generation;
  if (!listed) return gvt_buffer_u16(&t->frame, 0) && gvt_buffer_u16(&t->frame, 0);

  t->placements.len = 0;
  if (ghostty_render_state_get(t->render_state, GHOSTTY_RENDER_STATE_DATA_IMAGE_ITERATOR, &t->image_iterator) !=
      GHOSTTY_SUCCESS) {
    return false;
  }
  size_t count = 0;
  while (ghostty_render_state_image_iterator_next(t->image_iterator) && count < UINT16_MAX) {
    GvtImagePlacement placement;
    memset(&placement, 0, sizeof(placement));
    bool is_kitty = false;
    if (!gvt_read_placement(t, &placement, &is_kitty)) return false;
    if (!is_kitty) continue;
    if (!gvt_buffer_append(&t->placements, &placement, sizeof(placement))) return false;
    count++;
  }
  GvtImagePlacement* placements = (GvtImagePlacement*)t->placements.data;
  if (count > 1) qsort(placements, count, sizeof(GvtImagePlacement), gvt_compare_placements);

  if (!gvt_buffer_u16(&t->frame, GVT_IMAGES_LISTED) || !gvt_buffer_u16(&t->frame, (uint16_t)count)) {
    return false;
  }
  for (size_t i = 0; i < count; i++) {
    if (!gvt_frame_placement(&t->frame, &placements[i])) return false;
  }
  t->placements_generation = generation;
  t->has_placements_generation = true;
  return true;
}

static void gvt_premultiply(uint8_t* out, uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
  out[0] = (uint8_t)(((uint32_t)r * a + 127) / 255);
  out[1] = (uint8_t)(((uint32_t)g * a + 127) / 255);
  out[2] = (uint8_t)(((uint32_t)b * a + 127) / 255);
  out[3] = a;
}

static bool gvt_convert_pixels(
    uint8_t* out,
    const uint8_t* in,
    size_t pixels,
    GhosttyKittyImageFormat format) {
  for (size_t i = 0; i < pixels; i++) {
    uint8_t* to = out + i * 4;
    switch (format) {
      case GHOSTTY_KITTY_IMAGE_FORMAT_RGBA: {
        const uint8_t* from = in + i * 4;
        gvt_premultiply(to, from[0], from[1], from[2], from[3]);
        break;
      }
      case GHOSTTY_KITTY_IMAGE_FORMAT_RGB: {
        const uint8_t* from = in + i * 3;
        gvt_premultiply(to, from[0], from[1], from[2], 255);
        break;
      }
      case GHOSTTY_KITTY_IMAGE_FORMAT_GRAY_ALPHA: {
        const uint8_t* from = in + i * 2;
        gvt_premultiply(to, from[0], from[0], from[0], from[1]);
        break;
      }
      case GHOSTTY_KITTY_IMAGE_FORMAT_GRAY:
        gvt_premultiply(to, in[i], in[i], in[i], 255);
        break;
      default:
        return false;
    }
  }
  return true;
}

static size_t gvt_format_bytes(GhosttyKittyImageFormat format) {
  switch (format) {
    case GHOSTTY_KITTY_IMAGE_FORMAT_RGBA:
      return 4;
    case GHOSTTY_KITTY_IMAGE_FORMAT_RGB:
      return 3;
    case GHOSTTY_KITTY_IMAGE_FORMAT_GRAY_ALPHA:
      return 2;
    case GHOSTTY_KITTY_IMAGE_FORMAT_GRAY:
      return 1;
    default:
      return 0;
  }
}

GVT_UNUSED static int64_t gvt_terminal_image(GvtTerminal* t, uint32_t id) {
  t->output.len = 0;
  GhosttyKittyGraphics graphics = NULL;
  if (ghostty_terminal_get(t->terminal, GHOSTTY_TERMINAL_DATA_KITTY_GRAPHICS, &graphics) != GHOSTTY_SUCCESS) {
    return -1;
  }
  GhosttyKittyGraphicsImage image = ghostty_kitty_graphics_image(graphics, id);
  if (image == NULL) return GVT_NO_IMAGE;

  uint32_t width = 0;
  uint32_t height = 0;
  uint64_t generation = 0;
  GhosttyKittyImageFormat format = GHOSTTY_KITTY_IMAGE_FORMAT_RGBA;
  GhosttyString pixels = {NULL, 0};
  if (ghostty_kitty_graphics_image_get(image, GHOSTTY_KITTY_GRAPHICS_IMAGE_DATA_WIDTH, &width) != GHOSTTY_SUCCESS ||
      ghostty_kitty_graphics_image_get(image, GHOSTTY_KITTY_GRAPHICS_IMAGE_DATA_HEIGHT, &height) != GHOSTTY_SUCCESS ||
      ghostty_kitty_graphics_image_get(image, GHOSTTY_KITTY_GRAPHICS_IMAGE_DATA_GENERATION, &generation) !=
          GHOSTTY_SUCCESS ||
      ghostty_kitty_graphics_image_get(image, GHOSTTY_KITTY_GRAPHICS_IMAGE_DATA_FORMAT, &format) != GHOSTTY_SUCCESS) {
    return -1;
  }
  GhosttyResult read = ghostty_kitty_graphics_image_get(image, GHOSTTY_KITTY_GRAPHICS_IMAGE_DATA_PIXELS, &pixels);
  if (read == GHOSTTY_NO_VALUE) return GVT_NO_IMAGE;
  if (read != GHOSTTY_SUCCESS) return -1;

  size_t bytes_per_pixel = gvt_format_bytes(format);
  uint64_t count = (uint64_t)width * height;
  if (bytes_per_pixel == 0 || count == 0 || count > (uint64_t)(SIZE_MAX - GVT_IMAGE_HEADER_SIZE) / 4 ||
      pixels.len != (size_t)count * bytes_per_pixel) {
    return -1;
  }
  size_t out_len = GVT_IMAGE_HEADER_SIZE + (size_t)count * 4;
  if (out_len > (size_t)INT64_MAX ||
      !gvt_buffer_reserve(&t->output, out_len) ||
      !gvt_buffer_u32(&t->output, (uint32_t)generation) ||
      !gvt_buffer_u32(&t->output, (uint32_t)(generation >> 32)) ||
      !gvt_buffer_u32(&t->output, width) ||
      !gvt_buffer_u32(&t->output, height) ||
      !gvt_convert_pixels(t->output.data + t->output.len, pixels.ptr, (size_t)count, format)) {
    t->output.len = 0;
    return -1;
  }
  t->output.len = out_len;
  return (int64_t)out_len;
}

GVT_UNUSED static const uint8_t* gvt_terminal_frame_data(GvtTerminal* t) {
  return t->frame.data;
}

static bool gvt_search_span(
    GvtTerminal* t,
    const GhosttySelection* match,
    uint16_t rows,
    uint16_t columns,
    uint16_t flag) {
  GhosttyPointCoordinate start = {0, 0};
  GhosttyPointCoordinate end = {0, 0};
  bool has_start =
      ghostty_terminal_point_from_grid_ref(t->terminal, &match->start, GHOSTTY_POINT_TAG_VIEWPORT, &start) ==
          GHOSTTY_SUCCESS &&
      start.y < rows;
  bool has_end =
      ghostty_terminal_point_from_grid_ref(t->terminal, &match->end, GHOSTTY_POINT_TAG_VIEWPORT, &end) ==
          GHOSTTY_SUCCESS &&
      end.y < rows;
  if (!has_start && !has_end) return true;
  if (!has_start) start = (GhosttyPointCoordinate){0, 0};
  if (!has_end) end = (GhosttyPointCoordinate){(uint16_t)(columns - 1), (uint32_t)(rows - 1)};
  GvtSearchSpan span;
  memset(&span, 0, sizeof(span));
  span.first_row = start.y;
  span.last_row = end.y;
  span.first_column = start.x;
  span.last_column = end.x;
  span.flag = flag;
  return gvt_buffer_append(&t->search_spans, &span, sizeof(span));
}

static bool gvt_search_viewport_matches(GvtTerminal* t, size_t* count) {
  GhosttySelectionBuffer matches = {
      .ptr = (GhosttySelection*)t->search_matches.data,
      .cap = t->search_matches.cap / sizeof(GhosttySelection),
      .len = 0,
  };
  GhosttyResult result = ghostty_search_get(t->search, GHOSTTY_SEARCH_DATA_VIEWPORT_MATCHES, &matches);
  if (result == GHOSTTY_OUT_OF_SPACE) {
    t->search_matches.len = 0;
    if (matches.len > SIZE_MAX / sizeof(GhosttySelection) ||
        !gvt_buffer_reserve(&t->search_matches, matches.len * sizeof(GhosttySelection))) {
      return false;
    }
    matches.ptr = (GhosttySelection*)t->search_matches.data;
    matches.cap = t->search_matches.cap / sizeof(GhosttySelection);
    matches.len = 0;
    result = ghostty_search_get(t->search, GHOSTTY_SEARCH_DATA_VIEWPORT_MATCHES, &matches);
  }
  *count = result == GHOSTTY_SUCCESS ? matches.len : 0;
  return result == GHOSTTY_SUCCESS || result == GHOSTTY_NO_VALUE;
}

static bool gvt_search_spans(GvtTerminal* t) {
  t->search_spans.len = 0;
  if (t->search == NULL || t->needle.len == 0 || t->rows == 0 || t->cols == 0) return true;
  if (ghostty_search_feed(t->search) != GHOSTTY_SUCCESS) return false;
  size_t count = 0;
  if (!gvt_search_viewport_matches(t, &count)) return false;
  const GhosttySelection* matches = (const GhosttySelection*)t->search_matches.data;
  for (size_t i = 0; i < count; i++) {
    if (!gvt_search_span(t, &matches[i], t->rows, t->cols, GVT_CELL_SEARCH_MATCH)) return false;
  }
  GhosttySelection selected;
  memset(&selected, 0, sizeof(selected));
  if (ghostty_search_get(t->search, GHOSTTY_SEARCH_DATA_SELECTED_MATCH, &selected) == GHOSTTY_SUCCESS) {
    return gvt_search_span(t, &selected, t->rows, t->cols, GVT_CELL_SEARCH_SELECTED);
  }
  return true;
}

static bool gvt_search_spans_changed(GvtTerminal* t, bool* changed) {
  *changed = t->search_spans.len != t->drawn_spans.len ||
             (t->search_spans.len > 0 &&
              memcmp(t->search_spans.data, t->drawn_spans.data, t->search_spans.len) != 0);
  if (!*changed) return true;
  t->drawn_spans.len = 0;
  return gvt_buffer_append(&t->drawn_spans, t->search_spans.data, t->search_spans.len);
}

GVT_UNUSED static int64_t gvt_terminal_frame(GvtTerminal* t, bool all_rows) {
  t->frame.len = 0;
  if (ghostty_render_state_update(t->render_state, t->terminal) != GHOSTTY_SUCCESS) return -1;
  bool search_changed = false;
  if (!gvt_search_spans(t) || !gvt_search_spans_changed(t, &search_changed)) return -1;
  if (all_rows || search_changed) {
    GhosttyRenderStateDirty full = GHOSTTY_RENDER_STATE_DIRTY_FULL;
    if (ghostty_render_state_set(t->render_state, GHOSTTY_RENDER_STATE_OPT_DIRTY, &full) != GHOSTTY_SUCCESS) {
      return -1;
    }
  }

  GhosttyRenderStateColors colors = GHOSTTY_INIT_SIZED(GhosttyRenderStateColors);
  if (ghostty_render_state_get(t->render_state, GHOSTTY_RENDER_STATE_DATA_COLORS, &colors) != GHOSTTY_SUCCESS ||
      !gvt_frame_header(t, &colors) ||
      ghostty_render_state_get(t->render_state, GHOSTTY_RENDER_STATE_DATA_ROW_ITERATOR, &t->row_iterator) !=
          GHOSTTY_SUCCESS) {
    return -1;
  }

  uint16_t row_count = 0;
  uint16_t y = 0;
  while (ghostty_render_state_row_iterator_next_dirty(t->row_iterator, &y)) {
    if (!gvt_frame_row(t, &colors, y)) return -1;
    row_count++;
  }
  memcpy(t->frame.data + GVT_FRAME_ROW_COUNT_OFFSET, &row_count, sizeof(row_count));
  if (!gvt_frame_images(t, all_rows)) return -1;

  if (ghostty_render_state_clean(t->render_state) != GHOSTTY_SUCCESS) return -1;
  t->bells = 0;
  return (int64_t)t->frame.len;
}

GVT_UNUSED static int64_t gvt_terminal_encode_key(
    GvtTerminal* t,
    int32_t action,
    int32_t key,
    int32_t mods,
    int32_t consumed_mods,
    uint32_t unshifted_codepoint,
    const uint8_t* utf8,
    size_t utf8_len) {
  t->output.len = 0;
  GhosttyString text = {.ptr = utf8_len > 0 ? utf8 : NULL, .len = utf8_len};
  GhosttyOptionAsAlt option_as_alt = GHOSTTY_OPTION_AS_ALT_TRUE;
  if (ghostty_key_encoder_set_from_terminal(t->key_encoder, t->terminal) != GHOSTTY_SUCCESS ||
      ghostty_key_encoder_set(t->key_encoder, GHOSTTY_KEY_ENCODER_OPT_MACOS_OPTION_AS_ALT, &option_as_alt) !=
          GHOSTTY_SUCCESS ||
      ghostty_key_event_set_action(t->key_event, (GhosttyKeyAction)action) != GHOSTTY_SUCCESS ||
      ghostty_key_event_set_key(t->key_event, (GhosttyKey)key) != GHOSTTY_SUCCESS ||
      ghostty_key_event_set_mods(t->key_event, (GhosttyMods)mods) != GHOSTTY_SUCCESS ||
      ghostty_key_event_set_consumed_mods(t->key_event, (GhosttyMods)consumed_mods) != GHOSTTY_SUCCESS ||
      ghostty_key_event_set_composing(t->key_event, false) != GHOSTTY_SUCCESS ||
      ghostty_key_event_set_unshifted_codepoint(t->key_event, unshifted_codepoint) != GHOSTTY_SUCCESS ||
      ghostty_key_event_set_utf8(t->key_event, text) != GHOSTTY_SUCCESS) {
    return -1;
  }

  if (!gvt_buffer_reserve(&t->output, 128)) return -1;
  size_t written = 0;
  GhosttyResult result =
      ghostty_key_encoder_encode(t->key_encoder, t->key_event, t->output.data, t->output.cap, &written);
  if (result == GHOSTTY_OUT_OF_SPACE) {
    if (!gvt_buffer_reserve(&t->output, written)) return -1;
    result = ghostty_key_encoder_encode(t->key_encoder, t->key_event, t->output.data, t->output.cap, &written);
  }
  ghostty_key_event_set_utf8(t->key_event, (GhosttyString){NULL, 0});
  if (result != GHOSTTY_SUCCESS) return -1;
  t->output.len = written;
  return (int64_t)written;
}

GVT_UNUSED static int64_t gvt_terminal_encode_paste(GvtTerminal* t, uint8_t* text, size_t len) {
  t->output.len = 0;
  bool bracketed = gvt_mode(t, GHOSTTY_MODE_BRACKETED_PASTE);
  size_t written = 0;
  GhosttyResult result = ghostty_paste_encode((char*)text, len, bracketed, NULL, 0, &written);
  if (result == GHOSTTY_OUT_OF_SPACE) {
    if (!gvt_buffer_reserve(&t->output, written)) return -1;
    result = ghostty_paste_encode((char*)text, len, bracketed, t->output.data, t->output.cap, &written);
  }
  if (result != GHOSTTY_SUCCESS) return -1;
  t->output.len = written;
  return (int64_t)written;
}

GVT_UNUSED static int64_t gvt_terminal_encode_mouse(
    GvtTerminal* t,
    int32_t action,
    int32_t button,
    int32_t mods,
    float x,
    float y) {
  t->output.len = 0;
  if (t->view_cell_width == 0 || t->view_cell_height == 0) return 0;

  if (button > 0 && button < 32) {
    if (action == GHOSTTY_MOUSE_ACTION_PRESS) t->pressed_buttons |= 1u << button;
    if (action == GHOSTTY_MOUSE_ACTION_RELEASE) t->pressed_buttons &= ~(1u << button);
  }
  bool any_button_pressed = t->pressed_buttons != 0;

  GhosttyMouseEncoderSize size = GHOSTTY_INIT_SIZED(GhosttyMouseEncoderSize);
  size.screen_width = (uint32_t)t->cols * t->view_cell_width;
  size.screen_height = (uint32_t)t->rows * t->view_cell_height;
  size.cell_width = t->view_cell_width;
  size.cell_height = t->view_cell_height;

  if (ghostty_mouse_encoder_set_from_terminal(t->mouse_encoder, t->terminal) != GHOSTTY_SUCCESS ||
      ghostty_mouse_encoder_set(t->mouse_encoder, GHOSTTY_MOUSE_ENCODER_OPT_SIZE, &size) != GHOSTTY_SUCCESS ||
      ghostty_mouse_encoder_set(
          t->mouse_encoder, GHOSTTY_MOUSE_ENCODER_OPT_ANY_BUTTON_PRESSED, &any_button_pressed) != GHOSTTY_SUCCESS ||
      ghostty_mouse_event_set_action(t->mouse_event, (GhosttyMouseAction)action) != GHOSTTY_SUCCESS ||
      ghostty_mouse_event_set_mods(t->mouse_event, (GhosttyMods)mods) != GHOSTTY_SUCCESS ||
      ghostty_mouse_event_set_position(t->mouse_event, (GhosttyMousePosition){.x = x, .y = y}) != GHOSTTY_SUCCESS) {
    return -1;
  }
  GhosttyResult button_result = button > 0
      ? ghostty_mouse_event_set_button(t->mouse_event, (GhosttyMouseButton)button)
      : ghostty_mouse_event_clear_button(t->mouse_event);
  if (button_result != GHOSTTY_SUCCESS) return -1;

  if (!gvt_buffer_reserve(&t->output, 128)) return -1;
  size_t written = 0;
  GhosttyResult result =
      ghostty_mouse_encoder_encode(t->mouse_encoder, t->mouse_event, t->output.data, t->output.cap, &written);
  if (result == GHOSTTY_OUT_OF_SPACE) {
    if (!gvt_buffer_reserve(&t->output, written)) return -1;
    result = ghostty_mouse_encoder_encode(t->mouse_encoder, t->mouse_event, t->output.data, t->output.cap, &written);
  }
  if (result != GHOSTTY_SUCCESS) return -1;
  t->output.len = written;
  return (int64_t)written;
}

GVT_UNUSED static void gvt_terminal_clear_selection(GvtTerminal* t) {
  ghostty_terminal_set(t->terminal, GHOSTTY_TERMINAL_OPT_SELECTION, NULL);
}

static GhosttySelectionGestureGeometry gvt_selection_geometry(GvtTerminal* t) {
  GhosttySelectionGestureGeometry geometry = {
      .columns = t->cols,
      .cell_width = t->view_cell_width,
      .padding_left = 0,
      .screen_height = (uint32_t)t->rows * t->view_cell_height,
  };
  return geometry;
}

static GhosttySurfacePosition gvt_selection_position(GvtTerminal* t, uint16_t y, float x_px, int32_t edge) {
  GhosttySurfacePosition position = {.x = x_px, .y = ((double)y + 0.5) * t->view_cell_height};
  if (edge == GVT_SELECTION_EDGE_TOP) position.y = 0;
  if (edge == GVT_SELECTION_EDGE_BOTTOM) position.y = (double)t->rows * t->view_cell_height;
  return position;
}

static bool gvt_selection_has_anchor(GvtTerminal* t) {
  GhosttyGridRef anchor;
  memset(&anchor, 0, sizeof(anchor));
  return ghostty_selection_gesture_get(
             t->selection_gesture, t->terminal, GHOSTTY_SELECTION_GESTURE_DATA_ANCHOR, &anchor) == GHOSTTY_SUCCESS;
}

static bool gvt_selection_install(GvtTerminal* t, GhosttyResult result, const GhosttySelection* selection) {
  if (result != GHOSTTY_SUCCESS && result != GHOSTTY_NO_VALUE) return false;
  const GhosttySelection* installed = result == GHOSTTY_SUCCESS ? selection : NULL;
  return ghostty_terminal_set(t->terminal, GHOSTTY_TERMINAL_OPT_SELECTION, installed) == GHOSTTY_SUCCESS;
}

static bool gvt_selection_set_motion(
    GvtTerminal* t,
    GhosttySelectionGestureEvent event,
    uint16_t y,
    float x_px,
    int32_t edge) {
  GhosttySurfacePosition position = gvt_selection_position(t, y, x_px, edge);
  GhosttySelectionGestureGeometry geometry = gvt_selection_geometry(t);
  return ghostty_selection_gesture_event_set(event, GHOSTTY_SELECTION_GESTURE_EVENT_OPT_POSITION, &position) ==
             GHOSTTY_SUCCESS &&
         ghostty_selection_gesture_event_set(event, GHOSTTY_SELECTION_GESTURE_EVENT_OPT_GEOMETRY, &geometry) ==
             GHOSTTY_SUCCESS;
}

GVT_UNUSED static bool gvt_terminal_selection_press(
    GvtTerminal* t,
    uint16_t x,
    uint16_t y,
    float x_px,
    uint64_t time_ns,
    uint64_t repeat_interval_ns,
    int32_t single_press) {
  GhosttyGridRef ref;
  if (!gvt_viewport_ref(t, x, y, &ref)) return false;
  GhosttySelectionGestureEvent event = t->selection_press;
  GhosttySurfacePosition position = gvt_selection_position(t, y, x_px, GVT_SELECTION_EDGE_NONE);
  double repeat_distance = (double)t->view_cell_width;
  GhosttySelectionGestureBehaviors behaviors = {
      .single_click = (GhosttySelectionGestureBehavior)single_press,
      .double_click = GHOSTTY_SELECTION_GESTURE_BEHAVIOR_WORD,
      .triple_click = GHOSTTY_SELECTION_GESTURE_BEHAVIOR_LINE,
  };
  if (ghostty_selection_gesture_event_set(event, GHOSTTY_SELECTION_GESTURE_EVENT_OPT_REF, &ref) != GHOSTTY_SUCCESS ||
      ghostty_selection_gesture_event_set(event, GHOSTTY_SELECTION_GESTURE_EVENT_OPT_POSITION, &position) !=
          GHOSTTY_SUCCESS ||
      ghostty_selection_gesture_event_set(
          event, GHOSTTY_SELECTION_GESTURE_EVENT_OPT_REPEAT_DISTANCE, &repeat_distance) != GHOSTTY_SUCCESS ||
      ghostty_selection_gesture_event_set(event, GHOSTTY_SELECTION_GESTURE_EVENT_OPT_TIME_NS, &time_ns) !=
          GHOSTTY_SUCCESS ||
      ghostty_selection_gesture_event_set(
          event, GHOSTTY_SELECTION_GESTURE_EVENT_OPT_REPEAT_INTERVAL_NS, &repeat_interval_ns) != GHOSTTY_SUCCESS ||
      ghostty_selection_gesture_event_set(event, GHOSTTY_SELECTION_GESTURE_EVENT_OPT_BEHAVIORS, &behaviors) !=
          GHOSTTY_SUCCESS) {
    return false;
  }
  GhosttySelection selection;
  memset(&selection, 0, sizeof(selection));
  GhosttyResult result = ghostty_selection_gesture_event(t->selection_gesture, t->terminal, event, &selection);
  return gvt_selection_install(t, result, &selection);
}

GVT_UNUSED static bool gvt_terminal_selection_drag(
    GvtTerminal* t,
    uint16_t x,
    uint16_t y,
    float x_px,
    int32_t edge) {
  if (!gvt_selection_has_anchor(t)) return true;
  GhosttyGridRef ref;
  if (!gvt_viewport_ref(t, x, y, &ref)) return false;
  GhosttySelectionGestureEvent event = t->selection_drag;
  if (ghostty_selection_gesture_event_set(event, GHOSTTY_SELECTION_GESTURE_EVENT_OPT_REF, &ref) != GHOSTTY_SUCCESS ||
      !gvt_selection_set_motion(t, event, y, x_px, edge)) {
    return false;
  }
  GhosttySelection selection;
  memset(&selection, 0, sizeof(selection));
  GhosttyResult result = ghostty_selection_gesture_event(t->selection_gesture, t->terminal, event, &selection);
  return gvt_selection_install(t, result, &selection);
}

GVT_UNUSED static bool gvt_terminal_selection_release(GvtTerminal* t, uint16_t x, uint16_t y) {
  GhosttyGridRef ref;
  bool mapped = gvt_viewport_ref(t, x, y, &ref);
  GhosttySelectionGestureEvent event = t->selection_release;
  if (ghostty_selection_gesture_event_set(event, GHOSTTY_SELECTION_GESTURE_EVENT_OPT_REF, mapped ? &ref : NULL) !=
      GHOSTTY_SUCCESS) {
    return false;
  }
  GhosttyResult result = ghostty_selection_gesture_event(t->selection_gesture, t->terminal, event, NULL);
  return result == GHOSTTY_SUCCESS || result == GHOSTTY_NO_VALUE;
}

GVT_UNUSED static bool gvt_terminal_selection_autoscroll(
    GvtTerminal* t,
    uint16_t x,
    uint16_t y,
    float x_px,
    int32_t edge) {
  if (edge == GVT_SELECTION_EDGE_NONE) return true;
  GhosttySelectionGestureAutoscroll autoscroll = GHOSTTY_SELECTION_GESTURE_AUTOSCROLL_NONE;
  if (ghostty_selection_gesture_get(
          t->selection_gesture, t->terminal, GHOSTTY_SELECTION_GESTURE_DATA_AUTOSCROLL, &autoscroll) !=
      GHOSTTY_SUCCESS) {
    return false;
  }
  if (autoscroll == GHOSTTY_SELECTION_GESTURE_AUTOSCROLL_NONE) return true;
  GhosttySelectionGestureEvent event = t->selection_tick;
  GhosttyPointCoordinate viewport = {.x = x, .y = y};
  if (ghostty_selection_gesture_event_set(event, GHOSTTY_SELECTION_GESTURE_EVENT_OPT_VIEWPORT, &viewport) !=
          GHOSTTY_SUCCESS ||
      !gvt_selection_set_motion(t, event, y, x_px, edge)) {
    return false;
  }
  GhosttySelection selection;
  memset(&selection, 0, sizeof(selection));
  GhosttyResult result = ghostty_selection_gesture_event(t->selection_gesture, t->terminal, event, &selection);
  if (result == GHOSTTY_NO_VALUE && !gvt_selection_has_anchor(t)) return true;
  return gvt_selection_install(t, result, &selection);
}

GVT_UNUSED static void gvt_terminal_selection_cancel(GvtTerminal* t) {
  ghostty_selection_gesture_reset(t->selection_gesture, t->terminal);
}

static bool gvt_append_selection_text(GvtTerminal* t, const GhosttySelection* selection, size_t max) {
  GhosttyFormatter formatter = NULL;
  if (ghostty_formatter_terminal_new(NULL, &formatter, t->terminal) != GHOSTTY_SUCCESS) return false;

  bool enabled = true;
  uint8_t* text = NULL;
  size_t len = 0;
  bool formatted =
      ghostty_formatter_set(formatter, GHOSTTY_FORMATTER_OPT_UNWRAP, &enabled) == GHOSTTY_SUCCESS &&
      ghostty_formatter_set(formatter, GHOSTTY_FORMATTER_OPT_TRIM, &enabled) == GHOSTTY_SUCCESS &&
      ghostty_formatter_set(formatter, GHOSTTY_FORMATTER_OPT_SELECTION, selection) == GHOSTTY_SUCCESS &&
      ghostty_formatter_format_alloc(formatter, NULL, &text, &len) == GHOSTTY_SUCCESS;
  size_t start = formatted && text != NULL ? gvt_utf8_suffix_start(text, len, max) : 0;
  bool copied = formatted && gvt_buffer_append(&t->output, text + start, len - start);
  ghostty_free(NULL, text, len);
  ghostty_formatter_free(formatter);
  return copied;
}

GVT_UNUSED static int64_t gvt_terminal_selected_text(GvtTerminal* t) {
  t->output.len = 0;
  GhosttySelection selection;
  memset(&selection, 0, sizeof(selection));
  GhosttyResult selected = ghostty_terminal_get(t->terminal, GHOSTTY_TERMINAL_DATA_SELECTION, &selection);
  if (selected == GHOSTTY_NO_VALUE) return -2;
  if (selected != GHOSTTY_SUCCESS) return -1;
  return gvt_append_selection_text(t, &selection, SIZE_MAX) ? (int64_t)t->output.len : -1;
}

GVT_UNUSED static int64_t gvt_terminal_screen_text(GvtTerminal* t) {
  t->output.len = 0;
  GhosttyPoint first;
  memset(&first, 0, sizeof(first));
  first.tag = GHOSTTY_POINT_TAG_ACTIVE;
  GhosttyPoint last = first;
  last.value.coordinate.x = t->cols - 1;
  last.value.coordinate.y = t->rows - 1;
  GhosttySelection screen;
  memset(&screen, 0, sizeof(screen));
  if (ghostty_terminal_grid_ref(t->terminal, first, &screen.start) != GHOSTTY_SUCCESS ||
      ghostty_terminal_grid_ref(t->terminal, last, &screen.end) != GHOSTTY_SUCCESS) {
    return -1;
  }
  return gvt_append_selection_text(t, &screen, SIZE_MAX) ? (int64_t)t->output.len : -1;
}

static uint32_t gvt_style_color(const GhosttyStyleColor* color, const GhosttyColorRgb* palette) {
  switch (color->tag) {
    case GHOSTTY_STYLE_COLOR_PALETTE:
      return gvt_color(palette[color->value.palette]);
    case GHOSTTY_STYLE_COLOR_RGB:
      return gvt_color(color->value.rgb);
    default:
      return 0;
  }
}

static bool gvt_history_cell(
    GvtTerminal* t,
    const GhosttyGridRef* ref,
    const GhosttyColorRgb* palette,
    bool* has_text) {
  GhosttyCell cell = 0;
  GhosttyCellWide wide = GHOSTTY_CELL_WIDE_NARROW;
  GhosttyCellContentTag content = GHOSTTY_CELL_CONTENT_CODEPOINT;
  GhosttyStyle style;
  memset(&style, 0, sizeof(style));
  if (ghostty_grid_ref_cell(ref, &cell) != GHOSTTY_SUCCESS ||
      ghostty_cell_get(cell, GHOSTTY_CELL_DATA_WIDE, &wide) != GHOSTTY_SUCCESS ||
      ghostty_cell_get(cell, GHOSTTY_CELL_DATA_CONTENT_TAG, &content) != GHOSTTY_SUCCESS ||
      ghostty_grid_ref_style(ref, &style) != GHOSTTY_SUCCESS) {
    return false;
  }

  uint32_t codepoints[GVT_MAX_CELL_CODEPOINTS];
  size_t count = 0;
  GhosttyResult graphemes = ghostty_grid_ref_graphemes(ref, codepoints, GVT_MAX_CELL_CODEPOINTS, &count);
  if (graphemes == GHOSTTY_OUT_OF_SPACE) {
    count = 1;
    if (ghostty_cell_get(cell, GHOSTTY_CELL_DATA_CODEPOINT, &codepoints[0]) != GHOSTTY_SUCCESS) return false;
  } else if (graphemes != GHOSTTY_SUCCESS) {
    return false;
  }

  if (count > 0 && codepoints[0] == GVT_IMAGE_PLACEHOLDER) count = 0;
  uint32_t background = gvt_style_color(&style.bg_color, palette);
  if (content == GHOSTTY_CELL_CONTENT_BG_COLOR_PALETTE) {
    GhosttyColorPaletteIndex index = 0;
    if (ghostty_cell_get(cell, GHOSTTY_CELL_DATA_COLOR_PALETTE, &index) != GHOSTTY_SUCCESS) return false;
    background = gvt_color(palette[index]);
    count = 0;
  } else if (content == GHOSTTY_CELL_CONTENT_BG_COLOR_RGB) {
    GhosttyColorRgb rgb;
    if (ghostty_cell_get(cell, GHOSTTY_CELL_DATA_COLOR_RGB, &rgb) != GHOSTTY_SUCCESS) return false;
    background = gvt_color(rgb);
    count = 0;
  }

  *has_text = count > 0 && codepoints[0] != 0;
  uint8_t extra = count > 1 ? (uint8_t)(count - 1) : 0;
  if (extra > 0 && !gvt_buffer_append(&t->graphemes, &codepoints[1], extra * sizeof(uint32_t))) return false;
  return gvt_buffer_u32(&t->frame, count > 0 ? codepoints[0] : 0) &&
         gvt_buffer_u32(&t->frame, gvt_style_color(&style.fg_color, palette)) &&
         gvt_buffer_u32(&t->frame, background) &&
         gvt_buffer_u32(&t->frame, gvt_style_color(&style.underline_color, palette)) &&
         gvt_buffer_u16(&t->frame, style.flags) &&
         gvt_buffer_u8(&t->frame, (uint8_t)wide) &&
         gvt_buffer_u8(&t->frame, extra);
}

static bool gvt_history_row(GvtTerminal* t, uint32_t y, const GhosttyColorRgb* palette, bool* exists) {
  GhosttyPoint point;
  memset(&point, 0, sizeof(point));
  point.tag = GHOSTTY_POINT_TAG_SCREEN;
  point.value.coordinate.y = y;
  GhosttyGridRef ref;
  memset(&ref, 0, sizeof(ref));
  *exists = ghostty_terminal_grid_ref(t->terminal, point, &ref) == GHOSTTY_SUCCESS;
  if (!*exists) return true;

  GhosttyRow raw = 0;
  bool wrapped = false;
  bool wrap_continuation = false;
  if (ghostty_grid_ref_row(&ref, &raw) != GHOSTTY_SUCCESS ||
      ghostty_row_get(raw, GHOSTTY_ROW_DATA_WRAP, &wrapped) != GHOSTTY_SUCCESS ||
      ghostty_row_get(raw, GHOSTTY_ROW_DATA_WRAP_CONTINUATION, &wrap_continuation) != GHOSTTY_SUCCESS) {
    return false;
  }
  uint16_t flags = 0;
  if (wrapped) flags |= GVT_ROW_WRAPPED;
  if (wrap_continuation) flags |= GVT_ROW_WRAP_CONTINUATION;

  size_t row_offset = t->frame.len;
  if (!gvt_buffer_u16(&t->frame, (uint16_t)y) ||
      !gvt_buffer_u16(&t->frame, flags) ||
      !gvt_buffer_u16(&t->frame, 0) ||
      !gvt_buffer_u16(&t->frame, 0) ||
      !gvt_buffer_u16(&t->frame, 0) ||
      !gvt_buffer_u16(&t->frame, 0)) {
    return false;
  }

  t->graphemes.len = 0;
  uint16_t cell_count = 0;
  for (uint16_t x = 0; x < t->cols; x++) {
    point.value.coordinate.x = x;
    if (ghostty_terminal_grid_ref(t->terminal, point, &ref) != GHOSTTY_SUCCESS) return false;
    bool has_text = false;
    if (!gvt_history_cell(t, &ref, palette, &has_text)) return false;
    if (has_text || wrapped) cell_count = x + 1;
  }
  t->frame.len = row_offset + GVT_FRAME_ROW_HEADER_SIZE + (size_t)cell_count * GVT_FRAME_CELL_SIZE;
  memcpy(t->frame.data + row_offset + GVT_ROW_CELL_COUNT_OFFSET, &cell_count, sizeof(cell_count));
  return gvt_buffer_append(&t->frame, t->graphemes.data, t->graphemes.len);
}

GVT_UNUSED static int64_t gvt_terminal_history_rows(GvtTerminal* t) {
  t->frame.len = 0;
  GhosttyColorRgb palette[GVT_PALETTE_SIZE];
  if (ghostty_terminal_get(t->terminal, GHOSTTY_TERMINAL_DATA_COLOR_PALETTE, palette) != GHOSTTY_SUCCESS ||
      !gvt_buffer_u32(&t->frame, 0)) {
    return -1;
  }
  uint32_t row_count = 0;
  for (;;) {
    bool exists = false;
    if (!gvt_history_row(t, row_count, palette, &exists)) return -1;
    if (!exists) break;
    row_count++;
  }
  memcpy(t->frame.data, &row_count, sizeof(row_count));
  return (int64_t)t->frame.len;
}

static int64_t gvt_write_command_output(GvtTerminal* t, const GvtCommand* command) {
  uint32_t flags = command->has_exit_code ? GVT_COMMAND_OUTPUT_HAS_EXIT_CODE : 0;
  if (!gvt_buffer_u32(&t->output, flags) ||
      !gvt_buffer_u32(&t->output, (uint32_t)command->exit_code) ||
      !gvt_buffer_u32(&t->output, (uint32_t)command->line_len) ||
      !gvt_buffer_append(&t->output, command->line, command->line_len)) {
    return -1;
  }

  GhosttyGridRef ref;
  memset(&ref, 0, sizeof(ref));
  if (ghostty_tracked_grid_ref_snapshot(command->start, &ref) != GHOSTTY_SUCCESS) return -1;
  GhosttySelection selection;
  memset(&selection, 0, sizeof(selection));
  GhosttyResult selected = ghostty_terminal_select_output(t->terminal, &ref, &selection);
  if (selected == GHOSTTY_NO_VALUE) return (int64_t)t->output.len;
  if (selected != GHOSTTY_SUCCESS) return -1;
  return gvt_append_selection_text(t, &selection, GVT_MAX_COMMAND_OUTPUT) ? (int64_t)t->output.len : -1;
}

GVT_UNUSED static int64_t gvt_terminal_command_output(GvtTerminal* t, uint32_t id) {
  t->output.len = 0;
  gvt_commands_prune(t);
  const GvtCommand* command = NULL;
  for (size_t i = 0; i < t->command_count; i++) {
    if (t->commands[i].id == id) command = &t->commands[i];
  }
  if (command == NULL) return -2;
  return gvt_write_command_output(t, command);
}

GVT_UNUSED static int64_t gvt_terminal_last_command_output(GvtTerminal* t) {
  t->output.len = 0;
  gvt_commands_prune(t);
  if (t->command_count == 0) return -2;
  return gvt_write_command_output(t, &t->commands[t->command_count - 1]);
}

typedef struct {
  uint8_t* data;
  size_t len;
  size_t ready_end;
} GvtSnapshot;

static uint32_t gvt_le32(const uint8_t* p) {
  return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static uint16_t gvt_le16(const uint8_t* p) {
  return (uint16_t)(p[0] | (p[1] << 8));
}

GVT_UNUSED static int64_t gvt_snapshot_record_end(const uint8_t* data, size_t len, size_t offset) {
  if (offset > len || len - offset < GVT_SNAPSHOT_HEADER_SIZE) return -1;
  uint64_t end = (uint64_t)offset + GVT_SNAPSHOT_HEADER_SIZE + gvt_le32(data + offset + 2);
  return end > len ? -1 : (int64_t)end;
}

GVT_UNUSED static int64_t gvt_snapshot_ready_end(const uint8_t* data, size_t len) {
  size_t offset = GVT_SNAPSHOT_ENVELOPE_SIZE;
  while (offset < len) {
    int64_t end = gvt_snapshot_record_end(data, len, offset);
    if (end < 0) return -1;
    if (gvt_le16(data + offset) == GVT_SNAPSHOT_TAG_READY) return end;
    offset = (size_t)end;
  }
  return -1;
}

GVT_UNUSED static void gvt_snapshot_free(GvtSnapshot* snapshot) {
  if (snapshot->data != NULL) ghostty_free(NULL, snapshot->data, snapshot->len);
  snapshot->data = NULL;
  snapshot->len = 0;
  snapshot->ready_end = 0;
}

GVT_UNUSED static bool gvt_terminal_track_continuation(GvtTerminal* t) {
  size_t bytes = GVT_CONTINUATION_MAX_BYTES;
  if (ghostty_terminal_set(t->terminal, GHOSTTY_TERMINAL_OPT_CONTINUATION_MAX_BYTES, &bytes) != GHOSTTY_SUCCESS) {
    return false;
  }
  t->tracks_continuation = true;
  return true;
}

GVT_UNUSED static bool gvt_terminal_encode_snapshot(GvtTerminal* t, GvtSnapshot* out) {
  memset(out, 0, sizeof(*out));
  if (ghostty_snapshot_encode_alloc(t->terminal, NULL, &out->data, &out->len) != GHOSTTY_SUCCESS) {
    out->data = NULL;
    out->len = 0;
    return false;
  }
  int64_t ready_end = gvt_snapshot_ready_end(out->data, out->len);
  if (ready_end < 0) {
    gvt_snapshot_free(out);
    return false;
  }
  out->ready_end = (size_t)ready_end;
  return true;
}

GVT_UNUSED static bool gvt_snapshot_supported(void) {
  bool enabled = false;
  return ghostty_build_info(GHOSTTY_BUILD_INFO_FEATURE_SNAPSHOT, &enabled) == GHOSTTY_SUCCESS && enabled;
}

GVT_UNUSED static int32_t gvt_snapshot_format(void) {
  static int32_t format = -1;
  if (format >= 0) return format;
  int32_t found = 0;
  GhosttyTerminal terminal = NULL;
  uint8_t* data = NULL;
  size_t len = 0;
  if (gvt_snapshot_supported() && ghostty_terminal_new(NULL, &terminal, 1, 1) == GHOSTTY_SUCCESS &&
      ghostty_snapshot_encode_alloc(terminal, NULL, &data, &len) == GHOSTTY_SUCCESS &&
      len >= GVT_SNAPSHOT_ENVELOPE_SIZE) {
    found = gvt_le16(data + GVT_SNAPSHOT_VERSION_OFFSET);
  }
  if (data != NULL) ghostty_free(NULL, data, len);
  ghostty_terminal_free(terminal);
  format = found;
  return format;
}

GVT_UNUSED static int64_t gvt_terminal_snapshot(GvtTerminal* t) {
  t->output.len = 0;
  GvtSnapshot snapshot;
  if (!gvt_terminal_encode_snapshot(t, &snapshot)) return -1;
  uint64_t ready_end = snapshot.ready_end;
  bool copied = gvt_buffer_append(&t->output, &ready_end, sizeof(ready_end)) &&
                gvt_buffer_append(&t->output, snapshot.data, snapshot.len);
  gvt_snapshot_free(&snapshot);
  return copied ? (int64_t)t->output.len : -1;
}

GVT_UNUSED static bool gvt_terminal_compress(GvtTerminal* t) {
  GhosttyTerminalCompressionResult result;
  return ghostty_terminal_compress(t->terminal, GHOSTTY_TERMINAL_COMPRESSION_MODE_FULL, &result) == GHOSTTY_SUCCESS;
}

GVT_UNUSED static void gvt_terminal_drop_replies(GvtTerminal* t) {
  t->replies.len = 0;
}

GVT_UNUSED static uint32_t gvt_terminal_title_changes(GvtTerminal* t) {
  return t->title_changes;
}

GVT_UNUSED static int64_t gvt_terminal_title(GvtTerminal* t) {
  t->output.len = 0;
  GhosttyString title = {.ptr = NULL, .len = 0};
  if (ghostty_terminal_get(t->terminal, GHOSTTY_TERMINAL_DATA_TITLE, &title) != GHOSTTY_SUCCESS) return -1;
  return gvt_buffer_append(&t->output, title.ptr, title.len) ? (int64_t)t->output.len : -1;
}

GVT_UNUSED static uint32_t gvt_terminal_grid_size(GvtTerminal* t) {
  return ((uint32_t)t->cols << 16) | (uint32_t)t->rows;
}

static bool gvt_restore_read(void* userdata, uint8_t* buffer, size_t capacity, size_t* out_read) {
  GvtRestore* r = (GvtRestore*)userdata;
  size_t available = r->received - r->read;
  size_t len = available < capacity ? available : capacity;
  if (len > 0) memcpy(buffer, r->bytes.data + (r->read - r->base), len);
  r->read += len;
  *out_read = len;
  return true;
}

static bool gvt_restore_known_tag(uint16_t tag) {
  if (tag >= 1 && tag <= GVT_SNAPSHOT_TAG_CONTINUATION) return true;
  if (tag >= 8 && tag <= GVT_SNAPSHOT_TAG_KITTY_PAGE_PLACEMENTS) return gvt_terminal_has_kitty_graphics();
  return false;
}

static const GvtSnapshotRecord* gvt_restore_record(const GvtRestore* r, size_t index) {
  size_t count = r->records.len / sizeof(GvtSnapshotRecord);
  return index < count ? (const GvtSnapshotRecord*)r->records.data + index : NULL;
}

static bool gvt_restore_parse(GvtRestore* r) {
  while (r->received - r->parsed >= GVT_SNAPSHOT_HEADER_SIZE) {
    const uint8_t* header = r->bytes.data + (r->parsed - r->base);
    uint64_t end = (uint64_t)r->parsed + GVT_SNAPSHOT_HEADER_SIZE + gvt_le32(header + 2);
    if (end > r->received) break;
    GvtSnapshotRecord record = {.tag = gvt_le16(header), .end = (size_t)end};
    if (!gvt_buffer_append(&r->records, &record, sizeof(record))) return false;
    r->parsed = (size_t)end;
  }
  return true;
}

static void gvt_restore_compact(GvtRestore* r) {
  size_t keep = r->read < r->parsed ? r->read : r->parsed;
  size_t dead = keep - r->base;
  if (dead == 0 || dead < r->bytes.len / 2) return;
  memmove(r->bytes.data, r->bytes.data + dead, r->bytes.len - dead);
  r->bytes.len -= dead;
  r->base = keep;
}

static bool gvt_restore_next_known(const GvtRestore* r, size_t* index) {
  for (const GvtSnapshotRecord* record = gvt_restore_record(r, *index); record != NULL;
       record = gvt_restore_record(r, *index)) {
    if (gvt_restore_known_tag(record->tag)) return true;
    (*index)++;
  }
  return false;
}

static bool gvt_restore_can_step(const GvtRestore* r, size_t* consumed) {
  size_t index = r->next_record;
  for (;;) {
    if (!gvt_restore_next_known(r, &index)) return false;
    uint16_t tag = gvt_restore_record(r, index)->tag;
    if (tag == GVT_SNAPSHOT_TAG_HISTORY) {
      index++;
      continue;
    }
    if (tag != GVT_SNAPSHOT_TAG_PAGE) {
      *consumed = index + 1;
      return true;
    }
    size_t following = index + 1;
    if (!gvt_restore_next_known(r, &following)) return false;
    bool placements = gvt_restore_record(r, following)->tag == GVT_SNAPSHOT_TAG_KITTY_PAGE_PLACEMENTS;
    *consumed = placements ? following + 1 : following;
    return true;
  }
}

static bool gvt_screen_has_prompt_rows(GvtTerminal* t) {
  size_t total = 0;
  if (gvt_alternate_screen(t) ||
      ghostty_terminal_get(t->terminal, GHOSTTY_TERMINAL_DATA_TOTAL_ROWS, &total) != GHOSTTY_SUCCESS) {
    return false;
  }
  GhosttyPoint point;
  memset(&point, 0, sizeof(point));
  point.tag = GHOSTTY_POINT_TAG_SCREEN;
  for (size_t y = total; y > 0; y--) {
    point.value.coordinate.y = (uint32_t)(y - 1);
    GhosttyGridRef ref;
    memset(&ref, 0, sizeof(ref));
    GhosttyRow raw = 0;
    GhosttyRowSemanticPrompt prompt = GHOSTTY_ROW_SEMANTIC_NONE;
    if (ghostty_terminal_grid_ref(t->terminal, point, &ref) == GHOSTTY_SUCCESS &&
        ghostty_grid_ref_row(&ref, &raw) == GHOSTTY_SUCCESS &&
        ghostty_row_get(raw, GHOSTTY_ROW_DATA_SEMANTIC_PROMPT, &prompt) == GHOSTTY_SUCCESS &&
        prompt != GHOSTTY_ROW_SEMANTIC_NONE) {
      return true;
    }
  }
  return false;
}

static bool gvt_terminal_adopt(GvtTerminal* t, GhosttyTerminal restored) {
  uint16_t cols = 0;
  uint16_t rows = 0;
  GhosttyRenderState render_state = NULL;
  GhosttyRenderStateRowIterator row_iterator = NULL;
  GhosttyRenderStateRowCells row_cells = NULL;
  GhosttyRenderStateImageIterator image_iterator = NULL;
  bool bound = ghostty_terminal_get(restored, GHOSTTY_TERMINAL_DATA_COLS, &cols) == GHOSTTY_SUCCESS &&
               ghostty_terminal_get(restored, GHOSTTY_TERMINAL_DATA_ROWS, &rows) == GHOSTTY_SUCCESS &&
               ghostty_terminal_resize(restored, cols, rows, t->cell_width, t->cell_height) == GHOSTTY_SUCCESS &&
               gvt_terminal_bind(t, restored) &&
               (!t->has_image_limit || gvt_apply_image_limit(restored, t->image_limit)) &&
               (!t->has_colors || gvt_apply_colors(t, restored)) &&
               ghostty_render_state_new(NULL, &render_state) == GHOSTTY_SUCCESS &&
               ghostty_render_state_row_iterator_new(NULL, &row_iterator) == GHOSTTY_SUCCESS &&
               ghostty_render_state_row_cells_new(NULL, &row_cells) == GHOSTTY_SUCCESS &&
               ghostty_render_state_image_iterator_new(NULL, &image_iterator) == GHOSTTY_SUCCESS;
  if (!bound) {
    ghostty_render_state_image_iterator_free(image_iterator);
    ghostty_render_state_row_cells_free(row_cells);
    ghostty_render_state_row_iterator_free(row_iterator);
    ghostty_render_state_free(render_state);
    return false;
  }

  ghostty_selection_gesture_reset(t->selection_gesture, t->terminal);
  gvt_commands_clear(t);
  gvt_search_free(t);
  ghostty_render_state_image_iterator_free(t->image_iterator);
  ghostty_render_state_row_cells_free(t->row_cells);
  ghostty_render_state_row_iterator_free(t->row_iterator);
  ghostty_render_state_free(t->render_state);
  ghostty_terminal_free(t->terminal);

  t->terminal = restored;
  t->render_state = render_state;
  t->row_iterator = row_iterator;
  t->row_cells = row_cells;
  t->image_iterator = image_iterator;
  t->cols = cols;
  t->rows = rows;
  t->replies.len = 0;
  t->pressed_buttons = 0;
  t->has_placements_generation = false;
  t->placements.len = 0;
  t->drawn_spans.len = 0;
  t->has_prompt_marks = gvt_screen_has_prompt_rows(t);
  gvt_search_start(t);
  return true;
}

static int32_t gvt_restore_fail(GvtTerminal* t, int32_t failure) {
  gvt_restore_free(t);
  return failure;
}

static int32_t gvt_restore_begin(GvtTerminal* t) {
  GvtRestore* r = (GvtRestore*)calloc(1, sizeof(GvtRestore));
  if (r == NULL) return GVT_RESTORE_FAILED_MEMORY;
  t->restore = r;
  bool compress = true;
  uint64_t image_limit = t->image_limit;
  GhosttyReader reader = {.read = gvt_restore_read, .userdata = r};
  if (ghostty_snapshot_decoder_new(NULL, &r->decoder, reader) != GHOSTTY_SUCCESS ||
      ghostty_snapshot_decoder_set(r->decoder, GHOSTTY_SNAPSHOT_DECODER_OPT_COMPRESS_HISTORY, &compress) !=
          GHOSTTY_SUCCESS ||
      (t->has_image_limit &&
       ghostty_snapshot_decoder_set(r->decoder, GHOSTTY_SNAPSHOT_DECODER_OPT_KITTY_IMAGE_STORAGE_LIMIT, &image_limit) !=
           GHOSTTY_SUCCESS)) {
    return gvt_restore_fail(t, GVT_RESTORE_FAILED_MEMORY);
  }
  return GVT_RESTORE_BUFFERED;
}

static bool gvt_restore_has_envelope(GvtRestore* r, bool* valid) {
  if (r->received < GVT_SNAPSHOT_ENVELOPE_SIZE) return false;
  const uint8_t* envelope = r->bytes.data;
  *valid = memcmp(envelope, "GHOSTSNP", 8) == 0 &&
           (int32_t)gvt_le16(envelope + GVT_SNAPSHOT_VERSION_OFFSET) == gvt_snapshot_format();
  return true;
}

static int32_t gvt_restore_ready(GvtTerminal* t) {
  GvtRestore* r = t->restore;
  size_t count = r->records.len / sizeof(GvtSnapshotRecord);
  size_t ready = count;
  for (size_t i = 0; i < count; i++) {
    if (gvt_restore_record(r, i)->tag == GVT_SNAPSHOT_TAG_READY) {
      ready = i;
      break;
    }
  }
  if (ready == count) return GVT_RESTORE_BUFFERED;

  GhosttyTerminal restored = NULL;
  GhosttyResult result = ghostty_snapshot_decoder_ready(r->decoder, &restored);
  if (result == GHOSTTY_OUT_OF_MEMORY) return GVT_RESTORE_FAILED_MEMORY;
  if (result != GHOSTTY_SUCCESS) return GVT_RESTORE_FAILED_DATA;
  if (!gvt_terminal_adopt(t, restored)) {
    ghostty_terminal_free(restored);
    return GVT_RESTORE_FAILED_MEMORY;
  }
  r->is_ready = true;
  r->next_record = ready + 1;
  return GVT_RESTORE_RESTORED;
}

static int32_t gvt_restore_step(GvtRestore* r, size_t consumed) {
  GhosttyResult result = ghostty_snapshot_decoder_next(r->decoder);
  if (result == GHOSTTY_NO_VALUE) return GVT_RESTORE_COMPLETE;
  if (result == GHOSTTY_OUT_OF_MEMORY) return GVT_RESTORE_FAILED_MEMORY;
  if (result != GHOSTTY_SUCCESS) return GVT_RESTORE_FAILED_DATA;
  r->next_record = consumed;
  return GVT_RESTORE_RESTORED;
}

GVT_UNUSED static int32_t gvt_terminal_restore(
    GvtTerminal* t,
    const uint8_t* data,
    size_t len,
    bool is_ready,
    bool is_last) {
  if (t->restore == NULL) {
    int32_t begun = gvt_restore_begin(t);
    if (begun < 0) return begun;
  }
  GvtRestore* r = t->restore;
  if (!gvt_buffer_append(&r->bytes, data, len)) return gvt_restore_fail(t, GVT_RESTORE_FAILED_MEMORY);
  r->received += len;

  bool valid = false;
  if (r->parsed == 0 && gvt_restore_has_envelope(r, &valid)) {
    if (!valid) return gvt_restore_fail(t, GVT_RESTORE_FAILED_FORMAT);
    r->parsed = GVT_SNAPSHOT_ENVELOPE_SIZE;
  }
  if (r->parsed > 0 && !gvt_restore_parse(r)) return gvt_restore_fail(t, GVT_RESTORE_FAILED_MEMORY);

  int32_t status = GVT_RESTORE_BUFFERED;
  if (!r->is_ready) {
    status = gvt_restore_ready(t);
    if (status < 0) return gvt_restore_fail(t, status);
    if (!r->is_ready && (is_ready || is_last)) return gvt_restore_fail(t, GVT_RESTORE_FAILED_DATA);
  }

  if (r->is_ready) {
    status = GVT_RESTORE_RESTORED;
    size_t consumed = 0;
    while (status == GVT_RESTORE_RESTORED && (is_last || gvt_restore_can_step(r, &consumed))) {
      status = gvt_restore_step(r, consumed);
    }
    if (status == GVT_RESTORE_COMPLETE && !t->has_prompt_marks) {
      t->has_prompt_marks = gvt_screen_has_prompt_rows(t);
    }
    if (status != GVT_RESTORE_RESTORED) {
      gvt_restore_free(t);
      return status;
    }
  }
  gvt_restore_compact(r);
  return status;
}

GVT_UNUSED static void gvt_terminal_cancel_restore(GvtTerminal* t) {
  gvt_restore_free(t);
}

GVT_UNUSED static bool gvt_terminal_set_search(GvtTerminal* t, const uint8_t* needle, size_t len) {
  t->needle.len = 0;
  if (len == 0) {
    gvt_search_free(t);
    return true;
  }
  return gvt_buffer_append(&t->needle, needle, len) && gvt_search_start(t);
}

GVT_UNUSED static int32_t gvt_terminal_search_step(GvtTerminal* t) {
  if (t->search == NULL || t->needle.len == 0) return GHOSTTY_SEARCH_STATUS_COMPLETE;
  GhosttySearchStatus status = GHOSTTY_SEARCH_STATUS_RUNNING;
  if (ghostty_search_feed(t->search) != GHOSTTY_SUCCESS ||
      ghostty_search_get(t->search, GHOSTTY_SEARCH_DATA_STATUS, &status) != GHOSTTY_SUCCESS) {
    return -1;
  }
  for (int i = 0; i < GVT_SEARCH_TICKS && status == GHOSTTY_SEARCH_STATUS_RUNNING; i++) {
    if (ghostty_search_tick(t->search, &status) != GHOSTTY_SUCCESS) return -1;
  }
  return (int32_t)status;
}

GVT_UNUSED static int32_t gvt_terminal_search_select(GvtTerminal* t, bool is_next) {
  if (t->search == NULL || t->needle.len == 0) return 0;
  GhosttySearchScroll scroll = GHOSTTY_SEARCH_SCROLL_IF_NEEDED;
  if (ghostty_search_set(t->search, GHOSTTY_SEARCH_OPT_SELECT_SCROLL, &scroll) != GHOSTTY_SUCCESS) return -1;
  GhosttyResult result = is_next ? ghostty_search_select_next(t->search) : ghostty_search_select_prev(t->search);
  if (result == GHOSTTY_NO_VALUE) return 0;
  return result == GHOSTTY_SUCCESS ? 1 : -1;
}

#endif
