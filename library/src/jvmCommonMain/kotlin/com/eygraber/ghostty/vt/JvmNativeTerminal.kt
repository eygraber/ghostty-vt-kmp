package com.eygraber.ghostty.vt

import java.nio.ByteBuffer
import java.nio.ByteOrder

internal actual fun openNativeTerminal(
  columns: Int,
  rows: Int,
  cellWidthPx: Int,
  cellHeightPx: Int,
  scrollbackLines: Int,
): NativeTerminal {
  val handle = GhosttyVtNative.create(
    columns = columns,
    rows = rows,
    cellWidthPx = cellWidthPx,
    cellHeightPx = cellHeightPx,
    scrollbackLines = scrollbackLines,
  )
  check(handle != 0L) { "Could not create the terminal" }
  return JvmNativeTerminal(handle)
}

internal actual fun initNativeSystem(): Boolean = GhosttyVtNative.init()

internal actual fun nativeHasKittyGraphics(): Boolean = GhosttyVtNative.hasKittyGraphics()

internal actual fun nativeSnapshotFormat(): Int = GhosttyVtNative.snapshotFormat()

@Suppress("TooManyFunctions") // one native terminal has one handle, so its operations stay together
private class JvmNativeTerminal(private val handle: Long) : NativeTerminal {
  override fun write(output: ByteArray) {
    GhosttyVtNative.write(handle, output)
  }

  override fun reset() {
    GhosttyVtNative.reset(handle)
  }

  override fun takeReplies(): ByteArray = GhosttyVtNative.takeReplies(handle)

  override fun resize(columns: Int, rows: Int, cellWidthPx: Int, cellHeightPx: Int): Boolean = GhosttyVtNative.resize(
    handle = handle,
    columns = columns,
    rows = rows,
    cellWidthPx = cellWidthPx,
    cellHeightPx = cellHeightPx,
  )

  override fun setViewCellSize(widthPx: Int, heightPx: Int) {
    GhosttyVtNative.setViewCellSize(handle = handle, cellWidthPx = widthPx, cellHeightPx = heightPx)
  }

  override fun setImageLimit(bytes: Long): Boolean = GhosttyVtNative.setImageLimit(handle, bytes)

  override fun image(id: Int): GhosttyVtImage? {
    val buffer = GhosttyVtNative.image(handle, id)?.order(ByteOrder.nativeOrder()) ?: return null
    val pixels = ByteArray(buffer.capacity() - IMAGE_HEADER_SIZE)
    buffer.position(IMAGE_HEADER_SIZE)
    buffer.get(pixels)
    return GhosttyVtImage(
      generation = buffer.getLong(0),
      width = buffer.getInt(IMAGE_WIDTH_OFFSET),
      height = buffer.getInt(IMAGE_HEIGHT_OFFSET),
      premultipliedRgba = pixels,
    )
  }

  override fun setColors(foreground: Int, background: Int, cursor: Int?, palette: IntArray): Boolean =
    GhosttyVtNative.setColors(
      handle = handle,
      foreground = foreground,
      background = background,
      cursor = cursor ?: 0,
      hasCursor = cursor != null,
      paletteStart = palette,
    )

  override fun scroll(kind: Int, count: Int): Boolean =
    GhosttyVtNative.scroll(handle = handle, kind = kind, lines = count)

  override fun <T> frame(allRows: Boolean, decode: (GhosttyVtFrameBytes) -> T): T =
    decode(ByteBufferFrameBytes(GhosttyVtNative.frame(handle, allRows).order(ByteOrder.nativeOrder())))

  override fun <T> historyRows(decode: (GhosttyVtFrameBytes) -> T): T =
    decode(ByteBufferFrameBytes(GhosttyVtNative.historyRows(handle).order(ByteOrder.nativeOrder())))

  override fun encodeKey(
    action: Int,
    key: Int,
    modifiers: Int,
    consumedModifiers: Int,
    unshiftedCodepoint: Int,
    utf8: ByteArray,
  ): ByteArray = GhosttyVtNative.encodeKey(
    handle = handle,
    action = action,
    key = key,
    modifiers = modifiers,
    consumedModifiers = consumedModifiers,
    unshiftedCodepoint = unshiftedCodepoint,
    utf8 = utf8,
  )

  override fun encodePaste(utf8: ByteArray): ByteArray = GhosttyVtNative.encodePaste(handle, utf8)

  override fun encodeMouse(action: Int, button: Int, modifiers: Int, xPx: Float, yPx: Float): ByteArray =
    GhosttyVtNative.encodeMouse(
      handle = handle,
      action = action,
      button = button,
      modifiers = modifiers,
      xPx = xPx,
      yPx = yPx,
    )

  override fun selectionPress(
    column: Int,
    row: Int,
    xPx: Float,
    timeNanos: Long,
    repeatIntervalNanos: Long,
    singlePress: Int,
  ): Boolean = GhosttyVtNative.selectionPress(
    handle = handle,
    column = column,
    row = row,
    xPx = xPx,
    timeNanos = timeNanos,
    repeatIntervalNanos = repeatIntervalNanos,
    singlePress = singlePress,
  )

  override fun selectionDrag(column: Int, row: Int, xPx: Float, edge: Int): Boolean = GhosttyVtNative.selectionDrag(
    handle = handle,
    column = column,
    row = row,
    xPx = xPx,
    edge = edge,
  )

  override fun selectionRelease(column: Int, row: Int): Boolean =
    GhosttyVtNative.selectionRelease(handle = handle, column = column, row = row)

  override fun selectionAutoscroll(column: Int, row: Int, xPx: Float, edge: Int): Boolean =
    GhosttyVtNative.selectionAutoscroll(
      handle = handle,
      column = column,
      row = row,
      xPx = xPx,
      edge = edge,
    )

  override fun selectionCancel() {
    GhosttyVtNative.selectionCancel(handle)
  }

  override fun clearSelection() {
    GhosttyVtNative.clearSelection(handle)
  }

  override fun selectedText(): ByteArray? = GhosttyVtNative.selectedText(handle)

  override fun screenText(): ByteArray = GhosttyVtNative.screenText(handle)

  override fun commandOutput(id: Int): ByteArray? = GhosttyVtNative.commandOutput(handle, id)

  override fun lastCommandOutput(): ByteArray? = GhosttyVtNative.lastCommandOutput(handle)

  override fun trackContinuation(): Boolean = GhosttyVtNative.trackContinuation(handle)

  override fun snapshot(): ByteArray? = GhosttyVtNative.snapshot(handle)

  override fun restore(piece: ByteArray, isReadyEnd: Boolean, isLast: Boolean): Int =
    GhosttyVtNative.restore(handle = handle, piece = piece, isReadyEnd = isReadyEnd, isLast = isLast)

  override fun cancelRestore() {
    GhosttyVtNative.cancelRestore(handle)
  }

  override fun gridSize(): Int = GhosttyVtNative.gridSize(handle)

  override fun setSearch(needle: ByteArray): Boolean = GhosttyVtNative.setSearch(handle, needle)

  override fun searchStep(): Int = GhosttyVtNative.searchStep(handle)

  override fun searchSelect(isNext: Boolean): Int = GhosttyVtNative.searchSelect(handle, isNext)

  override fun destroy() {
    GhosttyVtNative.destroy(handle)
  }

  private companion object {
    const val IMAGE_WIDTH_OFFSET = 8
    const val IMAGE_HEIGHT_OFFSET = 12
    const val IMAGE_HEADER_SIZE = 16
  }
}

private class ByteBufferFrameBytes(private val buffer: ByteBuffer) : GhosttyVtFrameBytes {
  override fun u8(offset: Int): Int = buffer.get(offset).toInt() and BYTE_MASK

  override fun u16(offset: Int): Int = buffer.getShort(offset).toInt() and SHORT_MASK

  override fun i32(offset: Int): Int = buffer.getInt(offset)

  override fun utf8(offset: Int, length: Int): String =
    ByteArray(length) { index -> buffer.get(offset + index) }.decodeToString()

  private companion object {
    const val BYTE_MASK = 0xFF
    const val SHORT_MASK = 0xFFFF
  }
}
