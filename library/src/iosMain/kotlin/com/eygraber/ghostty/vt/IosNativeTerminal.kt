@file:OptIn(ExperimentalForeignApi::class)

package com.eygraber.ghostty.vt

import com.eygraber.ghostty.vt.cinterop.GvtTerminal
import com.eygraber.ghostty.vt.cinterop.gvt_snapshot_format
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_cancel_restore
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_clear_selection
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_command_output
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_encode_key
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_encode_mouse
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_encode_paste
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_frame
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_frame_data
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_free
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_grid_size
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_has_kitty_graphics
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_history_rows
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_image
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_init
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_last_command_output
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_new
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_output
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_reset
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_resize
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_restore
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_screen_text
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_scroll
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_search_select
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_search_step
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_selected_text
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_selection_autoscroll
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_selection_cancel
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_selection_drag
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_selection_press
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_selection_release
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_set_colors
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_set_image_limit
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_set_search
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_set_view_cell_size
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_snapshot
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_take_replies
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_track_continuation
import com.eygraber.ghostty.vt.cinterop.gvt_terminal_write
import kotlinx.cinterop.CPointer
import kotlinx.cinterop.ExperimentalForeignApi
import kotlinx.cinterop.UByteVar
import kotlinx.cinterop.addressOf
import kotlinx.cinterop.convert
import kotlinx.cinterop.get
import kotlinx.cinterop.plus
import kotlinx.cinterop.readBytes
import kotlinx.cinterop.reinterpret
import kotlinx.cinterop.usePinned

internal actual fun openNativeTerminal(
  columns: Int,
  rows: Int,
  cellWidthPx: Int,
  cellHeightPx: Int,
  scrollbackLines: Int,
): NativeTerminal {
  val terminal = gvt_terminal_new(
    cols = columns.toUShort(),
    rows = rows.toUShort(),
    cell_width = cellWidthPx.toUInt(),
    cell_height = cellHeightPx.toUInt(),
    scrollback_lines = scrollbackLines.toUInt(),
  )
  return IosNativeTerminal(checkNotNull(terminal) { "Could not create the terminal" })
}

internal actual fun initNativeSystem(): Boolean = gvt_terminal_init()

internal actual fun nativeHasKittyGraphics(): Boolean = gvt_terminal_has_kitty_graphics()

internal actual fun nativeSnapshotFormat(): Int = gvt_snapshot_format()

@Suppress("TooManyFunctions") // one native terminal has one handle, so its operations stay together
private class IosNativeTerminal(
  private val terminal: CPointer<GvtTerminal>,
) : NativeTerminal {
  override fun write(output: ByteArray) {
    output.usePinned { pinned ->
      gvt_terminal_write(terminal, pinned.addressOf(0).reinterpret(), output.size.convert())
    }
  }

  override fun reset() {
    gvt_terminal_reset(terminal)
  }

  override fun takeReplies(): ByteArray =
    output(length = gvt_terminal_take_replies(terminal), failure = "Could not read the terminal replies")

  override fun resize(columns: Int, rows: Int, cellWidthPx: Int, cellHeightPx: Int): Boolean = gvt_terminal_resize(
    t = terminal,
    cols = columns.toUShort(),
    rows = rows.toUShort(),
    cell_width = cellWidthPx.toUInt(),
    cell_height = cellHeightPx.toUInt(),
  )

  override fun setViewCellSize(widthPx: Int, heightPx: Int) {
    gvt_terminal_set_view_cell_size(
      t = terminal,
      cell_width = widthPx.toUInt(),
      cell_height = heightPx.toUInt(),
    )
  }

  override fun setImageLimit(bytes: Long): Boolean = gvt_terminal_set_image_limit(terminal, bytes.toULong())

  override fun image(id: Int): GhosttyVtImage? {
    val length = gvt_terminal_image(terminal, id.toUInt())
    if(length == NO_IMAGE) return null
    check(length >= IMAGE_HEADER_SIZE) { "Could not read the terminal image" }
    val data = checkNotNull(gvt_terminal_output(terminal)) { "Could not read the terminal image" }
    val header = PointerFrameBytes(data)
    val generation = header.i32(IMAGE_GENERATION_HIGH_OFFSET).toLong() shl WORD_BITS or
      (header.i32(0).toLong() and LOW_WORD_MASK)
    return GhosttyVtImage(
      generation = generation,
      width = header.i32(IMAGE_WIDTH_OFFSET),
      height = header.i32(IMAGE_HEIGHT_OFFSET),
      premultipliedRgba = checkNotNull(data + IMAGE_HEADER_SIZE).readBytes((length - IMAGE_HEADER_SIZE).toInt()),
    )
  }

  override fun setColors(foreground: Int, background: Int, cursor: Int?, palette: IntArray): Boolean {
    val paletteStart = palette.toUIntArray()
    return paletteStart.usePinned { pinned ->
      gvt_terminal_set_colors(
        t = terminal,
        foreground = foreground.toUInt(),
        background = background.toUInt(),
        cursor = (cursor ?: 0).toUInt(),
        has_cursor = cursor != null,
        palette_start = pinned.addressOf(0),
        palette_start_len = paletteStart.size.convert(),
      )
    }
  }

  override fun scroll(kind: Int, count: Int): Boolean =
    gvt_terminal_scroll(t = terminal, kind = kind, lines = count)

  override fun <T> frame(allRows: Boolean, decode: (GhosttyVtFrameBytes) -> T): T {
    check(gvt_terminal_frame(terminal, allRows) >= 0) { "Could not read the terminal frame" }
    val data = checkNotNull(gvt_terminal_frame_data(terminal)) { "The terminal frame is empty" }
    return decode(PointerFrameBytes(data))
  }

  override fun <T> historyRows(decode: (GhosttyVtFrameBytes) -> T): T {
    check(gvt_terminal_history_rows(terminal) >= 0) { "Could not read the terminal history" }
    val data = checkNotNull(gvt_terminal_frame_data(terminal)) { "The terminal history is empty" }
    return decode(PointerFrameBytes(data))
  }

  override fun encodeKey(
    action: Int,
    key: Int,
    modifiers: Int,
    consumedModifiers: Int,
    unshiftedCodepoint: Int,
    utf8: ByteArray,
  ): ByteArray {
    val length = utf8.withPointer { pointer ->
      gvt_terminal_encode_key(
        t = terminal,
        action = action,
        key = key,
        mods = modifiers,
        consumed_mods = consumedModifiers,
        unshifted_codepoint = unshiftedCodepoint.toUInt(),
        utf8 = pointer,
        utf8_len = utf8.size.convert(),
      )
    }
    return output(length = length, failure = "Could not encode the key")
  }

  override fun encodePaste(utf8: ByteArray): ByteArray {
    val length = utf8.withPointer { pointer ->
      gvt_terminal_encode_paste(t = terminal, text = pointer, len = utf8.size.convert())
    }
    return output(length = length, failure = "Could not encode the paste")
  }

  override fun encodeMouse(action: Int, button: Int, modifiers: Int, xPx: Float, yPx: Float): ByteArray = output(
    length = gvt_terminal_encode_mouse(
      t = terminal,
      action = action,
      button = button,
      mods = modifiers,
      x = xPx,
      y = yPx,
    ),
    failure = "Could not encode the mouse event",
  )

  override fun selectionPress(
    column: Int,
    row: Int,
    xPx: Float,
    timeNanos: Long,
    repeatIntervalNanos: Long,
    singlePress: Int,
  ): Boolean = gvt_terminal_selection_press(
    t = terminal,
    x = column.toUShort(),
    y = row.toUShort(),
    x_px = xPx,
    time_ns = timeNanos.toULong(),
    repeat_interval_ns = repeatIntervalNanos.toULong(),
    single_press = singlePress,
  )

  override fun selectionDrag(column: Int, row: Int, xPx: Float, edge: Int): Boolean = gvt_terminal_selection_drag(
    t = terminal,
    x = column.toUShort(),
    y = row.toUShort(),
    x_px = xPx,
    edge = edge,
  )

  override fun selectionRelease(column: Int, row: Int): Boolean = gvt_terminal_selection_release(
    t = terminal,
    x = column.toUShort(),
    y = row.toUShort(),
  )

  override fun selectionAutoscroll(column: Int, row: Int, xPx: Float, edge: Int): Boolean =
    gvt_terminal_selection_autoscroll(
      t = terminal,
      x = column.toUShort(),
      y = row.toUShort(),
      x_px = xPx,
      edge = edge,
    )

  override fun selectionCancel() {
    gvt_terminal_selection_cancel(terminal)
  }

  override fun clearSelection() {
    gvt_terminal_clear_selection(terminal)
  }

  override fun selectedText(): ByteArray? {
    val length = gvt_terminal_selected_text(terminal)
    if(length == NO_SELECTION) return null
    return output(length = length, failure = "Could not read the selected text")
  }

  override fun screenText(): ByteArray =
    output(length = gvt_terminal_screen_text(terminal), failure = "Could not read the screen text")

  override fun commandOutput(id: Int): ByteArray? {
    val length = gvt_terminal_command_output(terminal, id.toUInt())
    if(length == NO_COMMAND) return null
    return output(length = length, failure = "Could not read the command output")
  }

  override fun lastCommandOutput(): ByteArray? {
    val length = gvt_terminal_last_command_output(terminal)
    if(length == NO_COMMAND) return null
    return output(length = length, failure = "Could not read the command output")
  }

  override fun trackContinuation(): Boolean = gvt_terminal_track_continuation(terminal)

  override fun snapshot(): ByteArray? {
    val length = gvt_terminal_snapshot(terminal)
    if(length < 0) return null
    return output(length = length, failure = "Could not read the terminal snapshot")
  }

  override fun restore(piece: ByteArray, isReadyEnd: Boolean, isLast: Boolean): Int = piece.withPointer { pointer ->
    gvt_terminal_restore(
      t = terminal,
      data = pointer,
      len = piece.size.convert(),
      is_ready = isReadyEnd,
      is_last = isLast,
    )
  }

  override fun cancelRestore() {
    gvt_terminal_cancel_restore(terminal)
  }

  override fun gridSize(): Int = gvt_terminal_grid_size(terminal).toInt()

  override fun setSearch(needle: ByteArray): Boolean = needle.withPointer { pointer ->
    gvt_terminal_set_search(t = terminal, needle = pointer, len = needle.size.convert())
  }

  override fun searchStep(): Int = gvt_terminal_search_step(terminal)

  override fun searchSelect(isNext: Boolean): Int = gvt_terminal_search_select(t = terminal, is_next = isNext)

  override fun destroy() {
    gvt_terminal_free(terminal)
  }

  private fun output(length: Long, failure: String): ByteArray {
    check(length >= 0) { failure }
    if(length == 0L) return ByteArray(0)
    return checkNotNull(gvt_terminal_output(terminal)) { failure }.readBytes(length.toInt())
  }

  private inline fun <T> ByteArray.withPointer(block: (CPointer<UByteVar>?) -> T): T =
    if(isEmpty()) block(null) else usePinned { pinned -> block(pinned.addressOf(0).reinterpret()) }

  private companion object {
    const val NO_SELECTION = -2L
    const val NO_COMMAND = -2L
    const val NO_IMAGE = -2L
    const val IMAGE_HEADER_SIZE = 16
    const val IMAGE_GENERATION_HIGH_OFFSET = 4
    const val IMAGE_WIDTH_OFFSET = 8
    const val IMAGE_HEIGHT_OFFSET = 12
    const val WORD_BITS = 32
    const val LOW_WORD_MASK = 0xFFFFFFFFL
  }
}

private class PointerFrameBytes(private val data: CPointer<UByteVar>) : GhosttyVtFrameBytes {
  override fun u8(offset: Int): Int = data[offset].toInt()

  override fun u16(offset: Int): Int = u8(offset) or (u8(offset + 1) shl BYTE_BITS)

  override fun i32(offset: Int): Int = u16(offset) or (u16(offset + 2) shl SHORT_BITS)

  override fun utf8(offset: Int, length: Int): String =
    if(length == 0) "" else checkNotNull(data + offset).readBytes(length).decodeToString()

  private companion object {
    const val BYTE_BITS = 8
    const val SHORT_BITS = 16
  }
}
