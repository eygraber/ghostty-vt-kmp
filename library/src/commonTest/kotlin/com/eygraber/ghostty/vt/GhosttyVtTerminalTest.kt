package com.eygraber.ghostty.vt

import kotlin.test.Test
import kotlin.test.assertContentEquals
import kotlin.test.assertEquals
import kotlin.test.assertFailsWith
import kotlin.test.assertFalse
import kotlin.test.assertNotNull
import kotlin.test.assertNull
import kotlin.test.assertTrue
import kotlin.time.Duration.Companion.milliseconds
import kotlin.time.Duration.Companion.seconds

class GhosttyVtTerminalTest {
  @Test
  fun aFrameHasTheTextTheTitleAndTheGrid() {
    terminal().use { terminal ->
      terminal.write("$ESC]2;build${BEL}hello\r\nworld$BEL")

      val frame = terminal.readFrame()

      assertEquals(20, frame.columns)
      assertEquals(4, frame.rows)
      assertEquals("build", frame.title)
      assertEquals(1, frame.bells)
      assertEquals(listOf("hello", "world", "", ""), frame.changedRows.values.toList())
    }
  }

  @Test
  fun aFrameOfTheChangedRowsHasOnlyThose() {
    terminal().use { terminal ->
      terminal.write("one\r\ntwo\r\n")
      terminal.readFrame()

      terminal.write("$ESC[3;1Hthree")

      assertEquals("three", terminal.readFrame(allRows = false).changedRows[2])
      assertFalse(0 in terminal.apply { write("x") }.readFrame(allRows = false).changedRows)
    }
  }

  @Test
  fun aFrameHasTheHyperlinksAndTheCombiningMarksInTheirPlace() {
    terminal().use { terminal ->
      terminal.write("e\u0301 $ESC]8;;https://example.com$ESC\\link$ESC]8;;$ESC\\\r\nnext")

      val rows = terminal.readFrame().changedRows

      assertEquals("e link", rows[0])
      assertEquals("next", rows[1])
    }
  }

  @Test
  fun theTerminalAnswersACursorPositionReport() {
    terminal().use { terminal ->
      terminal.write("$ESC[2;3H$ESC[6n")

      assertEquals("$ESC[2;3R", terminal.takeReplies().decodeToString())
      assertEquals(0, terminal.takeReplies().size)
    }
  }

  @Test
  fun aResizeChangesTheGrid() {
    terminal().use { terminal ->
      terminal.resize(columns = 40, rows = 10, cellWidthPx = 8, cellHeightPx = 16)

      assertEquals(40, terminal.columns)
      assertEquals(10, terminal.rows)
      assertFailsWith<IllegalArgumentException> {
        terminal.resize(columns = 0, rows = 10, cellWidthPx = 8, cellHeightPx = 16)
      }
    }
  }

  @Test
  fun theColorsAreInTheFrame() {
    terminal().use { terminal ->
      terminal.setColors(foreground = 0x112233, background = 0, cursor = null, palette = intArrayOf(0x445566))

      assertEquals(0x112233, terminal.readFrame().foreground)
    }
  }

  @Test
  fun theViewportScrolls() {
    terminal().use { terminal ->
      terminal.write(scrollback(lines = 50))

      terminal.scrollToTop()
      assertEquals("line 0", terminal.readFrame().changedRows[0])
      terminal.scrollByLines(2)
      assertEquals("line 2", terminal.readFrame().changedRows[0])
      terminal.scrollToBottom()
      assertEquals("line 49", terminal.readFrame().changedRows[2])
      assertEquals(51, terminal.historyRows { it.i32(0) })
    }
  }

  @Test
  fun aKeyFollowsTheModeOfTheProgram() {
    terminal().use { terminal ->
      assertEquals("$ESC[A", terminal.encodeUp())
      terminal.write("$ESC[?1h")
      assertEquals("${ESC}OA", terminal.encodeUp())
    }
  }

  private fun GhosttyVtTerminal.encodeUp(): String = encodeKey(
    action = KEY_PRESS,
    key = KEY_ARROW_UP,
    modifiers = 0,
    consumedModifiers = 0,
    unshiftedCodepoint = 0,
    text = "",
  ).decodeToString()

  @Test
  fun aPasteFollowsTheModeOfTheProgram() {
    terminal().use { terminal ->
      terminal.write("$ESC[?2004h")

      assertEquals("$ESC[200~text$ESC[201~", terminal.encodePaste("text").decodeToString())
    }
  }

  @Test
  fun aMousePressIsEncoded() {
    terminal().use { terminal ->
      terminal.setViewCellSize(widthPx = 8, heightPx = 16)
      terminal.write("$ESC[?1000h$ESC[?1006h")

      val press = terminal.encodeMouse(action = 0, button = 1, modifiers = 0, xPx = 9F, yPx = 17F)

      assertEquals("$ESC[<0;2;2M", press.decodeToString())
    }
  }

  @Test
  fun aDragSelectsText() {
    terminal().use { terminal ->
      terminal.setViewCellSize(widthPx = 8, heightPx = 16)
      terminal.write("hello world")
      assertNull(terminal.selectedText())

      terminal.selectionPress(
        column = 0,
        row = 0,
        xPx = 1F,
        time = 1.seconds,
        repeatInterval = 500.milliseconds,
        singlePress = GhosttyVtSelectionUnit.Cell,
      )
      terminal.selectionDrag(column = 4, row = 0, xPx = 39F, edge = GhosttyVtSelectionEdge.None)
      terminal.selectionRelease(column = 4, row = 0)

      assertEquals("hello", terminal.selectedText())
      terminal.clearSelection()
      assertNull(terminal.selectedText())
    }
  }

  @Test
  fun aSearchFindsAndSelectsMatches() {
    terminal().use { terminal ->
      terminal.write(scrollback(lines = 100))

      terminal.setSearch("line 4")
      assertTrue(generateSequence(terminal::searchStep).any { isComplete -> isComplete })

      assertEquals(11, terminal.readFrame().matchCount)
      assertTrue(terminal.searchNext())
      assertEquals("line 49", terminal.selectedMatchRow())
      assertTrue(terminal.searchPrevious())
      terminal.setSearch(null)
      assertFalse(terminal.searchNext())
    }
  }

  private fun GhosttyVtTerminal.selectedMatchRow(): String? =
    readFrame().changedRows.values.firstOrNull { it.startsWith("line 4") }

  @Test
  fun theShellMarksGiveTheOutputOfACommand() {
    terminal(columns = 40).use { terminal ->
      assertNull(terminal.lastCommandOutput())

      terminal.write("$ESC]133;A$BEL$ $ESC]133;B${BEL}ls\r\n$ESC]133;C${BEL}file\r\n$ESC]133;D;3$BEL")

      val output = assertNotNull(terminal.lastCommandOutput())
      assertEquals(3, output.exitCode)
      assertEquals("file", output.text.trim())
      assertNull(terminal.commandOutput(id = -1))
    }
  }

  @Test
  fun aSnapshotRestoresTheSameScreenAndScrollback() {
    terminal(columns = 40, rows = 10).use { source ->
      source.trackContinuation()
      source.write(scrollback(lines = 2_500) + "$ESC]2;build$BEL$ESC[3;4Hend")
      val snapshot = source.snapshot()

      terminal().use { restored ->
        assertEquals(GhosttyVtRestoreResult.Complete, restored.restoreAll(snapshot))

        assertEquals(40, restored.columns)
        assertEquals(source.readFrame().changedRows, restored.readFrame().changedRows)
        assertEquals("build", restored.readFrame().title)
        assertEquals(source.historyRows { it.i32(0) }, restored.historyRows { it.i32(0) })
      }
    }
  }

  @Test
  fun aSnapshotOfAnotherFormatDoesNotRestore() {
    terminal().use { source ->
      val snapshot = source.snapshot()
      val version = snapshot.bytes[FORMAT_OFFSET].toInt() or (snapshot.bytes[FORMAT_OFFSET + 1].toInt() shl 8)
      assertEquals(GhosttyVt.snapshotFormat, version)

      val bytes = snapshot.bytes.copyOf()
      bytes[FORMAT_OFFSET + 1] = 0x7F
      terminal().use { restored ->
        assertEquals(
          GhosttyVtRestoreResult.FailedFormat,
          restored.restoreAll(GhosttyVtSnapshot(bytes = bytes, readyEnd = snapshot.readyEnd)),
        )
      }
    }
  }

  @Test
  fun aPngOfTheKittyGraphicsProtocolIsDecoded() {
    assertTrue(GhosttyVt.hasKittyGraphics)
    terminal().use { terminal ->
      terminal.setImageStorageLimit(1_000_000)

      terminal.write("${ESC}_Ga=T,f=100,i=7;$RED_PIXEL_PNG$ESC\\")

      val image = assertNotNull(terminal.image(id = 7))
      assertEquals(1, image.width)
      assertEquals(1, image.height)
      assertContentEquals(byteArrayOf(-1, 0, 0, -1), image.premultipliedRgba)
      assertNull(terminal.image(id = 8))
    }
  }

  @Test
  fun aClosedTerminalRefusesUse() {
    val terminal = terminal()
    terminal.close()
    terminal.close()

    assertFailsWith<IllegalStateException> { terminal.write("x") }
    assertFailsWith<IllegalStateException> { terminal.write(ByteArray(0)) }
  }

  private companion object {
    const val KEY_PRESS = 1
    const val KEY_ARROW_UP = 78
    const val FORMAT_OFFSET = 8
    const val RED_PIXEL_PNG =
      "iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAYAAAAfFcSJAAAADUlEQVR4nGP4" +
        "z8DwHwAFAAH/iZk9HQAAAABJRU5ErkJggg=="
  }
}
