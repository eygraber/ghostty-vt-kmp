package com.eygraber.ghostty.vt

import java.nio.ByteBuffer

@Suppress("LongParameterList", "TooManyFunctions") // each function mirrors one JNI entry point of the C core
internal object GhosttyVtNative {
  init {
    loadNativeLibrary()
  }

  @JvmStatic
  external fun init(): Boolean

  @JvmStatic
  external fun hasKittyGraphics(): Boolean

  @JvmStatic
  external fun create(
    columns: Int,
    rows: Int,
    cellWidthPx: Int,
    cellHeightPx: Int,
    scrollbackLines: Int,
  ): Long

  @JvmStatic
  external fun destroy(handle: Long)

  @JvmStatic
  external fun write(handle: Long, output: ByteArray)

  @JvmStatic
  external fun reset(handle: Long)

  @JvmStatic
  external fun takeReplies(handle: Long): ByteArray

  @JvmStatic
  external fun resize(
    handle: Long,
    columns: Int,
    rows: Int,
    cellWidthPx: Int,
    cellHeightPx: Int,
  ): Boolean

  @JvmStatic
  external fun setViewCellSize(
    handle: Long,
    cellWidthPx: Int,
    cellHeightPx: Int,
  )

  @JvmStatic
  external fun setImageLimit(handle: Long, bytes: Long): Boolean

  @JvmStatic
  external fun image(handle: Long, id: Int): ByteBuffer?

  @JvmStatic
  external fun setColors(
    handle: Long,
    foreground: Int,
    background: Int,
    cursor: Int,
    hasCursor: Boolean,
    paletteStart: IntArray,
  ): Boolean

  @JvmStatic
  external fun scroll(handle: Long, kind: Int, lines: Int): Boolean

  @JvmStatic
  external fun frame(handle: Long, allRows: Boolean): ByteBuffer

  @JvmStatic
  external fun historyRows(handle: Long): ByteBuffer

  @JvmStatic
  external fun encodeKey(
    handle: Long,
    action: Int,
    key: Int,
    modifiers: Int,
    consumedModifiers: Int,
    unshiftedCodepoint: Int,
    utf8: ByteArray,
  ): ByteArray

  @JvmStatic
  external fun encodePaste(handle: Long, utf8: ByteArray): ByteArray

  @JvmStatic
  external fun encodeMouse(
    handle: Long,
    action: Int,
    button: Int,
    modifiers: Int,
    xPx: Float,
    yPx: Float,
  ): ByteArray

  @JvmStatic
  external fun selectionPress(
    handle: Long,
    column: Int,
    row: Int,
    xPx: Float,
    timeNanos: Long,
    repeatIntervalNanos: Long,
    singlePress: Int,
  ): Boolean

  @JvmStatic
  external fun selectionDrag(
    handle: Long,
    column: Int,
    row: Int,
    xPx: Float,
    edge: Int,
  ): Boolean

  @JvmStatic
  external fun selectionRelease(handle: Long, column: Int, row: Int): Boolean

  @JvmStatic
  external fun selectionAutoscroll(
    handle: Long,
    column: Int,
    row: Int,
    xPx: Float,
    edge: Int,
  ): Boolean

  @JvmStatic
  external fun selectionCancel(handle: Long)

  @JvmStatic
  external fun clearSelection(handle: Long)

  @JvmStatic
  external fun selectedText(handle: Long): ByteArray?

  @JvmStatic
  external fun screenText(handle: Long): ByteArray

  @JvmStatic
  external fun commandOutput(handle: Long, id: Int): ByteArray?

  @JvmStatic
  external fun lastCommandOutput(handle: Long): ByteArray?

  @JvmStatic
  external fun snapshotFormat(): Int

  @JvmStatic
  external fun trackContinuation(handle: Long): Boolean

  @JvmStatic
  external fun snapshot(handle: Long): ByteArray?

  @JvmStatic
  external fun restore(
    handle: Long,
    piece: ByteArray,
    isReadyEnd: Boolean,
    isLast: Boolean,
  ): Int

  @JvmStatic
  external fun cancelRestore(handle: Long)

  @JvmStatic
  external fun gridSize(handle: Long): Int

  @JvmStatic
  external fun setSearch(handle: Long, needle: ByteArray): Boolean

  @JvmStatic
  external fun searchStep(handle: Long): Int

  @JvmStatic
  external fun searchSelect(handle: Long, isNext: Boolean): Int
}

internal expect fun loadNativeLibrary()
