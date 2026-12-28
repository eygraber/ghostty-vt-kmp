package com.eygraber.ghostty.vt

internal const val ESC = "\u001B"
internal const val BEL = "\u0007"

internal fun terminal(columns: Int = 20, rows: Int = 4): GhosttyVtTerminal = GhosttyVt.openTerminal(
  columns = columns,
  rows = rows,
  cellWidthPx = 8,
  cellHeightPx = 16,
  scrollbackLines = 10_000,
)

internal fun GhosttyVtTerminal.write(text: String) {
  write(text.encodeToByteArray())
}

internal fun scrollback(lines: Int): String = buildString {
  repeat(lines) { line -> append("$ESC[3${line % 8}mline $line$ESC[0m\r\n") }
}

internal fun GhosttyVtTerminal.restoreAll(
  snapshot: GhosttyVtSnapshot,
  pieceSize: Int = 32 * 1024,
): GhosttyVtRestoreResult {
  var result = GhosttyVtRestoreResult.Buffered
  var start = 0
  while(start < snapshot.bytes.size) {
    var end = minOf(start + pieceSize, snapshot.bytes.size)
    if(start < snapshot.readyEnd && end > snapshot.readyEnd) end = snapshot.readyEnd
    result = restore(
      piece = snapshot.bytes.copyOfRange(fromIndex = start, toIndex = end),
      isReadyEnd = end == snapshot.readyEnd,
      isLast = end == snapshot.bytes.size,
    )
    if(result >= GhosttyVtRestoreResult.FailedFormat) return result
    start = end
  }
  return result
}

/** The parts of a frame that the tests read, at the offsets of `docs/frame-format.md`. */
internal class Frame(
  val columns: Int,
  val rows: Int,
  val changedRows: Map<Int, String>,
  val title: String,
  val foreground: Int,
  val bells: Int,
  val matchCount: Int,
)

internal fun GhosttyVtTerminal.readFrame(allRows: Boolean = true): Frame = frame(allRows) { bytes ->
  val titleLength = bytes.u16(42)
  var offset = 68 + titleLength.aligned() + bytes.u16(52).aligned() + bytes.u16(48) * 16
  val rows = mutableMapOf<Int, String>()
  repeat(bytes.u16(40)) {
    val cells = bytes.u16(offset + 8)
    val links = bytes.u16(offset + 10)
    var extras = 0
    val text = buildString {
      repeat(cells) { cell ->
        val start = offset + 12 + cell * 20
        val codepoint = bytes.i32(start)
        append(if(codepoint == 0) ' ' else codepoint.toChar())
        extras += bytes.u8(start + 19)
      }
    }
    rows[bytes.u16(offset)] = text.trimEnd()
    offset += 12 + cells * 20 + extras * 4
    repeat(links) { offset += 8 + bytes.i32(offset + 4).aligned() }
  }
  Frame(
    columns = bytes.u16(0),
    rows = bytes.u16(2),
    changedRows = rows,
    title = bytes.utf8(offset = 68, length = titleLength),
    foreground = bytes.i32(12) and 0xFFFFFF,
    bells = bytes.i32(44),
    matchCount = bytes.i32(56),
  )
}

private fun Int.aligned(): Int = (this + 3) / 4 * 4
