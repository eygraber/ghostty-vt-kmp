package com.eygraber.ghostty.vt

/** One function for each function of `native/gvt_terminal.h` that the Kotlin API needs. */
@Suppress("ComplexInterface", "TooManyFunctions")
internal interface NativeTerminal {
  fun destroy()

  fun write(output: ByteArray)

  fun reset()

  fun takeReplies(): ByteArray

  fun resize(columns: Int, rows: Int, cellWidthPx: Int, cellHeightPx: Int): Boolean

  fun setViewCellSize(widthPx: Int, heightPx: Int)

  fun setImageLimit(bytes: Long): Boolean

  fun image(id: Int): GhosttyVtImage?

  fun setColors(foreground: Int, background: Int, cursor: Int?, palette: IntArray): Boolean

  fun scroll(kind: Int, count: Int): Boolean

  fun <T> frame(allRows: Boolean, decode: (GhosttyVtFrameBytes) -> T): T

  fun <T> historyRows(decode: (GhosttyVtFrameBytes) -> T): T

  @Suppress("LongParameterList")
  fun encodeKey(
    action: Int,
    key: Int,
    modifiers: Int,
    consumedModifiers: Int,
    unshiftedCodepoint: Int,
    utf8: ByteArray,
  ): ByteArray

  fun encodePaste(utf8: ByteArray): ByteArray

  fun encodeMouse(action: Int, button: Int, modifiers: Int, xPx: Float, yPx: Float): ByteArray

  @Suppress("LongParameterList")
  fun selectionPress(
    column: Int,
    row: Int,
    xPx: Float,
    timeNanos: Long,
    repeatIntervalNanos: Long,
    singlePress: Int,
  ): Boolean

  fun selectionDrag(column: Int, row: Int, xPx: Float, edge: Int): Boolean

  fun selectionRelease(column: Int, row: Int): Boolean

  fun selectionAutoscroll(column: Int, row: Int, xPx: Float, edge: Int): Boolean

  fun selectionCancel()

  fun clearSelection()

  fun selectedText(): ByteArray?

  fun screenText(): ByteArray

  fun commandOutput(id: Int): ByteArray?

  fun lastCommandOutput(): ByteArray?

  fun trackContinuation(): Boolean

  fun snapshot(): ByteArray?

  fun restore(piece: ByteArray, isReadyEnd: Boolean, isLast: Boolean): Int

  fun cancelRestore()

  /** The columns are in the high 16 bits, and the rows are in the low 16 bits. */
  fun gridSize(): Int

  fun setSearch(needle: ByteArray): Boolean

  fun searchStep(): Int

  fun searchSelect(isNext: Boolean): Int
}

internal expect fun initNativeSystem(): Boolean

internal expect fun nativeHasKittyGraphics(): Boolean

internal expect fun nativeSnapshotFormat(): Int

internal expect fun openNativeTerminal(
  columns: Int,
  rows: Int,
  cellWidthPx: Int,
  cellHeightPx: Int,
  scrollbackLines: Int,
): NativeTerminal
