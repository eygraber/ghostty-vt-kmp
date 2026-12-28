package com.eygraber.ghostty.vt

import kotlin.time.Duration

/**
 * A terminal of libghostty-vt. [GhosttyVt.openTerminal] opens one.
 *
 * A terminal is not safe for use from more than one thread at a time. Each function throws an [IllegalStateException]
 * after [close], and when libghostty-vt reports a failure.
 */
@Suppress("TooManyFunctions") // one native terminal has one handle, so its operations stay together
public class GhosttyVtTerminal internal constructor(
  native: NativeTerminal,
) : AutoCloseable {
  private var openNative: NativeTerminal? = native

  private val native: NativeTerminal
    get() = checkNotNull(openNative) { "The terminal is closed" }

  /** The columns of the grid. A resize or a restore changes them. */
  public val columns: Int get() = native.gridSize() ushr GRID_SHIFT

  /** The rows of the grid. A resize or a restore changes them. */
  public val rows: Int get() = native.gridSize() and GRID_MASK

  /** Feeds the output of the program to the terminal. */
  public fun write(output: ByteArray) {
    val native = native
    if(output.isNotEmpty()) native.write(output)
  }

  public fun reset() {
    native.reset()
  }

  /** Takes the bytes that the terminal answers to the program, such as a cursor position report. */
  public fun takeReplies(): ByteArray = native.takeReplies()

  public fun resize(columns: Int, rows: Int, cellWidthPx: Int, cellHeightPx: Int) {
    requireGrid(columns = columns, rows = rows)
    check(
      native.resize(columns = columns, rows = rows, cellWidthPx = cellWidthPx, cellHeightPx = cellHeightPx),
    ) { "Could not resize the terminal to ${columns}x$rows" }
  }

  /** Sets the cell size of the view, for mouse and selection input. [resize] sets the size that the program sees. */
  public fun setViewCellSize(widthPx: Int, heightPx: Int) {
    native.setViewCellSize(widthPx = widthPx, heightPx = heightPx)
  }

  /** Sets the storage limit of images. A limit of 0 turns images off. */
  public fun setImageStorageLimit(bytes: Long) {
    require(bytes >= 0) { "bytes must not be negative" }
    check(native.setImageLimit(bytes)) { "Could not set the image storage limit to $bytes bytes" }
  }

  public fun image(id: Int): GhosttyVtImage? = native.image(id)

  /**
   * Sets the default colors as `0xRRGGBB`.
   *
   * @param cursor The color of the cursor, or null for the color of the text.
   * @param palette The first colors of the 256-color palette. The other colors keep their defaults.
   */
  public fun setColors(foreground: Int, background: Int, cursor: Int?, palette: IntArray) {
    require(palette.size in 1..PALETTE_SIZE) { "palette must have 1 to $PALETTE_SIZE colors" }
    check(
      native.setColors(foreground = foreground, background = background, cursor = cursor, palette = palette),
    ) { "Could not set the terminal colors" }
  }

  public fun scrollToTop() {
    scroll(kind = SCROLL_TOP, count = 0)
  }

  public fun scrollToBottom() {
    scroll(kind = SCROLL_BOTTOM, count = 0)
  }

  /** Scrolls the viewport by [count] rows. A negative count scrolls into the scrollback. */
  public fun scrollByLines(count: Int) {
    scroll(kind = SCROLL_LINES, count = count)
  }

  /** Scrolls the viewport by [count] shell prompts. A negative count scrolls into the scrollback. */
  public fun scrollByPrompts(count: Int) {
    scroll(kind = SCROLL_PROMPTS, count = count)
  }

  private fun scroll(kind: Int, count: Int) {
    check(native.scroll(kind = kind, count = count)) { "Could not scroll the terminal viewport" }
  }

  /**
   * Reads the viewport.
   *
   * @param allRows True for each row, or false for only the rows that changed after the last frame.
   */
  public fun <T> frame(allRows: Boolean, decode: (GhosttyVtFrameBytes) -> T): T =
    native.frame(allRows = allRows, decode = decode)

  /** Reads each row of the scrollback and the active screen, from the oldest, whatever the scroll of the viewport. */
  public fun <T> historyRows(decode: (GhosttyVtFrameBytes) -> T): T = native.historyRows(decode)

  /**
   * Encodes a key event in the mode that the program asked for.
   *
   * @param action A `GhosttyKeyAction`.
   * @param key A `GhosttyKey`.
   * @param modifiers The bits of `GhosttyMods`.
   * @param consumedModifiers The bits of `GhosttyMods` that the keyboard layout used for [text].
   */
  @Suppress("LongParameterList")
  public fun encodeKey(
    action: Int,
    key: Int,
    modifiers: Int,
    consumedModifiers: Int,
    unshiftedCodepoint: Int,
    text: String,
  ): ByteArray = native.encodeKey(
    action = action,
    key = key,
    modifiers = modifiers,
    consumedModifiers = consumedModifiers,
    unshiftedCodepoint = unshiftedCodepoint,
    utf8 = text.encodeToByteArray(),
  )

  public fun encodePaste(text: String): ByteArray = native.encodePaste(text.encodeToByteArray())

  /**
   * Encodes a mouse event in the mode that the program asked for. [setViewCellSize] must come first.
   *
   * @param action A `GhosttyMouseAction`.
   * @param button A `GhosttyMouseButton`, or null for a move without a button.
   * @param modifiers The bits of `GhosttyMods`.
   */
  public fun encodeMouse(action: Int, button: Int?, modifiers: Int, xPx: Float, yPx: Float): ByteArray =
    native.encodeMouse(
      action = action,
      button = button ?: NO_MOUSE_BUTTON,
      modifiers = modifiers,
      xPx = xPx,
      yPx = yPx,
    )

  /**
   * Starts a selection gesture. A press soon after another one selects a word, then a line.
   *
   * @param time The time of the press on any monotonic clock.
   * @param singlePress What the first press selects.
   */
  @Suppress("LongParameterList")
  public fun selectionPress(
    column: Int,
    row: Int,
    xPx: Float,
    time: Duration,
    repeatInterval: Duration,
    singlePress: GhosttyVtSelectionUnit,
  ) {
    checkSelection(
      native.selectionPress(
        column = column,
        row = row,
        xPx = xPx,
        timeNanos = time.inWholeNanoseconds,
        repeatIntervalNanos = repeatInterval.inWholeNanoseconds,
        singlePress = singlePress.ordinal,
      ),
    )
  }

  public fun selectionDrag(column: Int, row: Int, xPx: Float, edge: GhosttyVtSelectionEdge) {
    checkSelection(native.selectionDrag(column = column, row = row, xPx = xPx, edge = edge.ordinal))
  }

  public fun selectionRelease(column: Int, row: Int) {
    checkSelection(native.selectionRelease(column = column, row = row))
  }

  /** Scrolls one step while a drag stays past an edge of the viewport. */
  public fun selectionAutoscroll(column: Int, row: Int, xPx: Float, edge: GhosttyVtSelectionEdge) {
    checkSelection(native.selectionAutoscroll(column = column, row = row, xPx = xPx, edge = edge.ordinal))
  }

  public fun selectionCancel() {
    native.selectionCancel()
  }

  public fun clearSelection() {
    native.clearSelection()
  }

  private fun checkSelection(isApplied: Boolean) {
    check(isApplied) { "Could not apply the selection input" }
  }

  public fun selectedText(): String? = native.selectedText()?.decodeToString()

  /** The text of the active screen, whatever the scroll of the viewport, with wrapped lines joined. */
  public fun screenText(): String = native.screenText().decodeToString()

  /** The output of the command with the [id] from a frame, or null when the terminal does not have it anymore. */
  public fun commandOutput(id: Int): GhosttyVtCommandOutput? = native.commandOutput(id)?.let(::decodeCommandOutput)

  /** The output of the newest command, with no exit code while it runs, or null when there is none. */
  public fun lastCommandOutput(): GhosttyVtCommandOutput? = native.lastCommandOutput()?.let(::decodeCommandOutput)

  /** Keeps an escape sequence that is not complete, so that [snapshot] has it. */
  public fun trackContinuation() {
    check(native.trackContinuation()) { "Could not track the unfinished output" }
  }

  public fun snapshot(): GhosttyVtSnapshot =
    decodeSnapshot(checkNotNull(native.snapshot()) { "Could not encode the terminal snapshot" })

  /**
   * Restores a snapshot piece by piece. The first [GhosttyVtSnapshot.readyEnd] bytes must end at the end of a piece.
   *
   * @param isReadyEnd True for the piece that ends at [GhosttyVtSnapshot.readyEnd].
   * @param isLast True for the last piece.
   */
  public fun restore(piece: ByteArray, isReadyEnd: Boolean, isLast: Boolean): GhosttyVtRestoreResult =
    when(native.restore(piece = piece, isReadyEnd = isReadyEnd, isLast = isLast)) {
      RESTORE_BUFFERED -> GhosttyVtRestoreResult.Buffered
      RESTORE_RESTORED -> GhosttyVtRestoreResult.Restored
      RESTORE_COMPLETE -> GhosttyVtRestoreResult.Complete
      RESTORE_FAILED_FORMAT -> GhosttyVtRestoreResult.FailedFormat
      RESTORE_FAILED_MEMORY -> GhosttyVtRestoreResult.FailedMemory
      else -> GhosttyVtRestoreResult.FailedData
    }

  public fun cancelRestore() {
    native.cancelRestore()
  }

  /**
   * Searches the active screen and the scrollback for [needle], or ends the search when it is null or empty.
   * [searchStep] does the work, and each [frame] tells how far it got.
   */
  public fun setSearch(needle: String?) {
    check(native.setSearch(needle.orEmpty().encodeToByteArray())) { "Could not set the search of the terminal" }
  }

  /** Searches one part of the terminal. True means that the search has seen all of it. */
  public fun searchStep(): Boolean {
    val status = native.searchStep()
    check(status >= 0) { "Could not search the terminal" }
    return status == SEARCH_COMPLETE
  }

  /** Selects the next older match, and after the oldest the newest. False means that there is none. */
  public fun searchNext(): Boolean = searchSelect(isNext = true)

  /** Selects the next newer match, and after the newest the oldest. False means that there is none. */
  public fun searchPrevious(): Boolean = searchSelect(isNext = false)

  private fun searchSelect(isNext: Boolean): Boolean {
    val status = native.searchSelect(isNext)
    check(status >= 0) { "Could not select a match of the search" }
    return status == SEARCH_SELECTED
  }

  /** Frees the terminal. A second call does nothing. */
  override fun close() {
    openNative?.destroy()
    openNative = null
  }

  private companion object {
    const val GRID_SHIFT = 16
    const val GRID_MASK = 0xFFFF
    const val PALETTE_SIZE = 256
    const val NO_MOUSE_BUTTON = 0

    const val SCROLL_TOP = 0
    const val SCROLL_BOTTOM = 1
    const val SCROLL_LINES = 2
    const val SCROLL_PROMPTS = 3

    const val RESTORE_BUFFERED = 0
    const val RESTORE_RESTORED = 1
    const val RESTORE_COMPLETE = 2
    const val RESTORE_FAILED_FORMAT = -1
    const val RESTORE_FAILED_MEMORY = -3

    const val SEARCH_COMPLETE = 2
    const val SEARCH_SELECTED = 1
  }
}
