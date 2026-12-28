#include <jni.h>

#include "gvt_terminal.h"

#define GVT_JNI(name) Java_com_eygraber_ghostty_vt_GhosttyVtNative_##name

static GvtTerminal* gvt_handle(jlong handle) {
  return (GvtTerminal*)(intptr_t)handle;
}

static void gvt_throw(JNIEnv* env, const char* message) {
  jclass exception = (*env)->FindClass(env, "java/lang/IllegalStateException");
  if (exception != NULL) (*env)->ThrowNew(env, exception, message);
}

static jbyteArray gvt_output_array(JNIEnv* env, GvtTerminal* t, int64_t len, const char* failure) {
  if (len < 0) {
    gvt_throw(env, failure);
    return NULL;
  }
  jbyteArray result = (*env)->NewByteArray(env, (jsize)len);
  if (result != NULL && len > 0) {
    (*env)->SetByteArrayRegion(env, result, 0, (jsize)len, (const jbyte*)gvt_terminal_output(t));
  }
  return result;
}

JNIEXPORT jlong JNICALL GVT_JNI(create)(
    JNIEnv* env,
    jclass type,
    jint cols,
    jint rows,
    jint cell_width,
    jint cell_height,
    jint scrollback_lines) {
  (void)env;
  (void)type;
  return (jlong)(intptr_t)gvt_terminal_new(
      (uint16_t)cols, (uint16_t)rows, (uint32_t)cell_width, (uint32_t)cell_height, (uint32_t)scrollback_lines);
}

JNIEXPORT void JNICALL GVT_JNI(destroy)(JNIEnv* env, jclass type, jlong handle) {
  (void)env;
  (void)type;
  gvt_terminal_free(gvt_handle(handle));
}

JNIEXPORT void JNICALL GVT_JNI(write)(JNIEnv* env, jclass type, jlong handle, jbyteArray data) {
  (void)type;
  jsize len = (*env)->GetArrayLength(env, data);
  if (len == 0) return;
  jbyte* bytes = (jbyte*)(*env)->GetPrimitiveArrayCritical(env, data, NULL);
  if (bytes == NULL) return;
  gvt_terminal_write(gvt_handle(handle), (const uint8_t*)bytes, (size_t)len);
  (*env)->ReleasePrimitiveArrayCritical(env, data, bytes, JNI_ABORT);
}

JNIEXPORT void JNICALL GVT_JNI(reset)(JNIEnv* env, jclass type, jlong handle) {
  (void)env;
  (void)type;
  gvt_terminal_reset(gvt_handle(handle));
}

JNIEXPORT jbyteArray JNICALL GVT_JNI(takeReplies)(JNIEnv* env, jclass type, jlong handle) {
  (void)type;
  GvtTerminal* t = gvt_handle(handle);
  return gvt_output_array(env, t, gvt_terminal_take_replies(t), "Could not read the terminal replies");
}

JNIEXPORT jboolean JNICALL GVT_JNI(resize)(
    JNIEnv* env,
    jclass type,
    jlong handle,
    jint cols,
    jint rows,
    jint cell_width,
    jint cell_height) {
  (void)env;
  (void)type;
  return gvt_terminal_resize(
      gvt_handle(handle), (uint16_t)cols, (uint16_t)rows, (uint32_t)cell_width, (uint32_t)cell_height);
}

JNIEXPORT jboolean JNICALL GVT_JNI(scroll)(JNIEnv* env, jclass type, jlong handle, jint kind, jint lines) {
  (void)env;
  (void)type;
  return gvt_terminal_scroll(gvt_handle(handle), kind, lines);
}

JNIEXPORT jboolean JNICALL GVT_JNI(setColors)(
    JNIEnv* env,
    jclass type,
    jlong handle,
    jint foreground,
    jint background,
    jint cursor,
    jboolean has_cursor,
    jintArray palette_start) {
  (void)type;
  jsize len = (*env)->GetArrayLength(env, palette_start);
  jint* colors = (*env)->GetIntArrayElements(env, palette_start, NULL);
  if (colors == NULL) return JNI_FALSE;
  bool changed = gvt_terminal_set_colors(
      gvt_handle(handle),
      (uint32_t)foreground,
      (uint32_t)background,
      (uint32_t)cursor,
      has_cursor,
      (const uint32_t*)colors,
      (size_t)len);
  (*env)->ReleaseIntArrayElements(env, palette_start, colors, JNI_ABORT);
  return changed;
}

JNIEXPORT jobject JNICALL GVT_JNI(frame)(JNIEnv* env, jclass type, jlong handle, jboolean all_rows) {
  (void)type;
  GvtTerminal* t = gvt_handle(handle);
  int64_t len = gvt_terminal_frame(t, all_rows);
  if (len < 0) {
    gvt_throw(env, "Could not read the terminal frame");
    return NULL;
  }
  return (*env)->NewDirectByteBuffer(env, (void*)gvt_terminal_frame_data(t), (jlong)len);
}

JNIEXPORT jobject JNICALL GVT_JNI(historyRows)(JNIEnv* env, jclass type, jlong handle) {
  (void)type;
  GvtTerminal* t = gvt_handle(handle);
  int64_t len = gvt_terminal_history_rows(t);
  if (len < 0) {
    gvt_throw(env, "Could not read the terminal history");
    return NULL;
  }
  return (*env)->NewDirectByteBuffer(env, (void*)gvt_terminal_frame_data(t), (jlong)len);
}

JNIEXPORT jbyteArray JNICALL GVT_JNI(encodeKey)(
    JNIEnv* env,
    jclass type,
    jlong handle,
    jint action,
    jint key,
    jint mods,
    jint consumed_mods,
    jint unshifted_codepoint,
    jbyteArray utf8) {
  (void)type;
  GvtTerminal* t = gvt_handle(handle);
  jsize utf8_len = (*env)->GetArrayLength(env, utf8);
  jbyte* text = (*env)->GetByteArrayElements(env, utf8, NULL);
  if (text == NULL) return NULL;
  int64_t len = gvt_terminal_encode_key(
      t, action, key, mods, consumed_mods, (uint32_t)unshifted_codepoint, (const uint8_t*)text, (size_t)utf8_len);
  (*env)->ReleaseByteArrayElements(env, utf8, text, JNI_ABORT);
  return gvt_output_array(env, t, len, "Could not encode the key");
}

JNIEXPORT jbyteArray JNICALL GVT_JNI(encodePaste)(JNIEnv* env, jclass type, jlong handle, jbyteArray text) {
  (void)type;
  GvtTerminal* t = gvt_handle(handle);
  jsize text_len = (*env)->GetArrayLength(env, text);
  jbyte* bytes = (*env)->GetByteArrayElements(env, text, NULL);
  if (bytes == NULL) return NULL;
  int64_t len = gvt_terminal_encode_paste(t, (uint8_t*)bytes, (size_t)text_len);
  (*env)->ReleaseByteArrayElements(env, text, bytes, JNI_ABORT);
  return gvt_output_array(env, t, len, "Could not encode the paste");
}

JNIEXPORT jbyteArray JNICALL GVT_JNI(encodeMouse)(
    JNIEnv* env,
    jclass type,
    jlong handle,
    jint action,
    jint button,
    jint mods,
    jfloat x,
    jfloat y) {
  (void)type;
  GvtTerminal* t = gvt_handle(handle);
  return gvt_output_array(
      env, t, gvt_terminal_encode_mouse(t, action, button, mods, x, y), "Could not encode the mouse event");
}

JNIEXPORT void JNICALL GVT_JNI(clearSelection)(JNIEnv* env, jclass type, jlong handle) {
  (void)env;
  (void)type;
  gvt_terminal_clear_selection(gvt_handle(handle));
}

JNIEXPORT jboolean JNICALL GVT_JNI(selectionPress)(
    JNIEnv* env,
    jclass type,
    jlong handle,
    jint x,
    jint y,
    jfloat x_px,
    jlong time_ns,
    jlong repeat_interval_ns,
    jint single_press) {
  (void)env;
  (void)type;
  return gvt_terminal_selection_press(
      gvt_handle(handle),
      (uint16_t)x,
      (uint16_t)y,
      x_px,
      (uint64_t)time_ns,
      (uint64_t)repeat_interval_ns,
      single_press);
}

JNIEXPORT jboolean JNICALL GVT_JNI(selectionDrag)(
    JNIEnv* env,
    jclass type,
    jlong handle,
    jint x,
    jint y,
    jfloat x_px,
    jint edge) {
  (void)env;
  (void)type;
  return gvt_terminal_selection_drag(gvt_handle(handle), (uint16_t)x, (uint16_t)y, x_px, edge);
}

JNIEXPORT jboolean JNICALL GVT_JNI(selectionRelease)(JNIEnv* env, jclass type, jlong handle, jint x, jint y) {
  (void)env;
  (void)type;
  return gvt_terminal_selection_release(gvt_handle(handle), (uint16_t)x, (uint16_t)y);
}

JNIEXPORT jboolean JNICALL GVT_JNI(selectionAutoscroll)(
    JNIEnv* env,
    jclass type,
    jlong handle,
    jint x,
    jint y,
    jfloat x_px,
    jint edge) {
  (void)env;
  (void)type;
  return gvt_terminal_selection_autoscroll(gvt_handle(handle), (uint16_t)x, (uint16_t)y, x_px, edge);
}

JNIEXPORT void JNICALL GVT_JNI(selectionCancel)(JNIEnv* env, jclass type, jlong handle) {
  (void)env;
  (void)type;
  gvt_terminal_selection_cancel(gvt_handle(handle));
}

JNIEXPORT jbyteArray JNICALL GVT_JNI(selectedText)(JNIEnv* env, jclass type, jlong handle) {
  (void)type;
  GvtTerminal* t = gvt_handle(handle);
  int64_t len = gvt_terminal_selected_text(t);
  if (len == -2) return NULL;
  return gvt_output_array(env, t, len, "Could not read the selected text");
}

JNIEXPORT jbyteArray JNICALL GVT_JNI(screenText)(JNIEnv* env, jclass type, jlong handle) {
  (void)type;
  GvtTerminal* t = gvt_handle(handle);
  return gvt_output_array(env, t, gvt_terminal_screen_text(t), "Could not read the screen text");
}

JNIEXPORT jbyteArray JNICALL GVT_JNI(commandOutput)(JNIEnv* env, jclass type, jlong handle, jint id) {
  (void)type;
  GvtTerminal* t = gvt_handle(handle);
  int64_t len = gvt_terminal_command_output(t, (uint32_t)id);
  if (len == -2) return NULL;
  return gvt_output_array(env, t, len, "Could not read the command output");
}

JNIEXPORT jbyteArray JNICALL GVT_JNI(lastCommandOutput)(JNIEnv* env, jclass type, jlong handle) {
  (void)type;
  GvtTerminal* t = gvt_handle(handle);
  int64_t len = gvt_terminal_last_command_output(t);
  if (len == -2) return NULL;
  return gvt_output_array(env, t, len, "Could not read the command output");
}

JNIEXPORT jboolean JNICALL GVT_JNI(init)(JNIEnv* env, jclass type) {
  (void)env;
  (void)type;
  return gvt_terminal_init();
}

JNIEXPORT jboolean JNICALL GVT_JNI(hasKittyGraphics)(JNIEnv* env, jclass type) {
  (void)env;
  (void)type;
  return gvt_terminal_has_kitty_graphics();
}

JNIEXPORT jboolean JNICALL GVT_JNI(setImageLimit)(JNIEnv* env, jclass type, jlong handle, jlong bytes) {
  (void)env;
  (void)type;
  return gvt_terminal_set_image_limit(gvt_handle(handle), bytes < 0 ? 0 : (uint64_t)bytes);
}

JNIEXPORT void JNICALL GVT_JNI(setViewCellSize)(
    JNIEnv* env,
    jclass type,
    jlong handle,
    jint cell_width,
    jint cell_height) {
  (void)env;
  (void)type;
  gvt_terminal_set_view_cell_size(gvt_handle(handle), (uint32_t)cell_width, (uint32_t)cell_height);
}

JNIEXPORT jobject JNICALL GVT_JNI(image)(JNIEnv* env, jclass type, jlong handle, jint id) {
  (void)type;
  GvtTerminal* t = gvt_handle(handle);
  int64_t len = gvt_terminal_image(t, (uint32_t)id);
  if (len == GVT_NO_IMAGE) return NULL;
  if (len < 0) {
    gvt_throw(env, "Could not read the terminal image");
    return NULL;
  }
  return (*env)->NewDirectByteBuffer(env, (void*)gvt_terminal_output(t), (jlong)len);
}

JNIEXPORT jint JNICALL GVT_JNI(snapshotFormat)(JNIEnv* env, jclass type) {
  (void)env;
  (void)type;
  return gvt_snapshot_format();
}

JNIEXPORT jboolean JNICALL GVT_JNI(trackContinuation)(JNIEnv* env, jclass type, jlong handle) {
  (void)env;
  (void)type;
  return gvt_terminal_track_continuation(gvt_handle(handle));
}

JNIEXPORT jbyteArray JNICALL GVT_JNI(snapshot)(JNIEnv* env, jclass type, jlong handle) {
  (void)type;
  GvtTerminal* t = gvt_handle(handle);
  int64_t len = gvt_terminal_snapshot(t);
  if (len < 0) return NULL;
  return gvt_output_array(env, t, len, "Could not read the terminal snapshot");
}

JNIEXPORT jint JNICALL GVT_JNI(restore)(
    JNIEnv* env,
    jclass type,
    jlong handle,
    jbyteArray piece,
    jboolean is_ready_end,
    jboolean is_last) {
  (void)type;
  jsize len = (*env)->GetArrayLength(env, piece);
  jbyte* bytes = (*env)->GetByteArrayElements(env, piece, NULL);
  if (bytes == NULL) return GVT_RESTORE_FAILED_MEMORY;
  int32_t status = gvt_terminal_restore(
      gvt_handle(handle), (const uint8_t*)bytes, (size_t)len, is_ready_end, is_last);
  (*env)->ReleaseByteArrayElements(env, piece, bytes, JNI_ABORT);
  return status;
}

JNIEXPORT void JNICALL GVT_JNI(cancelRestore)(JNIEnv* env, jclass type, jlong handle) {
  (void)env;
  (void)type;
  gvt_terminal_cancel_restore(gvt_handle(handle));
}

JNIEXPORT jint JNICALL GVT_JNI(gridSize)(JNIEnv* env, jclass type, jlong handle) {
  (void)env;
  (void)type;
  return (jint)gvt_terminal_grid_size(gvt_handle(handle));
}

JNIEXPORT jboolean JNICALL GVT_JNI(setSearch)(JNIEnv* env, jclass type, jlong handle, jbyteArray needle) {
  (void)type;
  jsize len = (*env)->GetArrayLength(env, needle);
  if (len == 0) return gvt_terminal_set_search(gvt_handle(handle), NULL, 0);
  jbyte* bytes = (*env)->GetByteArrayElements(env, needle, NULL);
  if (bytes == NULL) return JNI_FALSE;
  bool set = gvt_terminal_set_search(gvt_handle(handle), (const uint8_t*)bytes, (size_t)len);
  (*env)->ReleaseByteArrayElements(env, needle, bytes, JNI_ABORT);
  return set;
}

JNIEXPORT jint JNICALL GVT_JNI(searchStep)(JNIEnv* env, jclass type, jlong handle) {
  (void)env;
  (void)type;
  return gvt_terminal_search_step(gvt_handle(handle));
}

JNIEXPORT jint JNICALL GVT_JNI(searchSelect)(JNIEnv* env, jclass type, jlong handle, jboolean is_next) {
  (void)env;
  (void)type;
  return gvt_terminal_search_select(gvt_handle(handle), is_next);
}
