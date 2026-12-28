package com.eygraber.ghostty.vt

import org.junit.Rule
import org.junit.rules.TemporaryFolder
import java.io.DataInputStream
import java.io.File
import java.nio.ByteBuffer
import java.nio.ByteOrder
import java.nio.file.Files
import java.util.concurrent.TimeUnit
import kotlin.test.Test
import kotlin.test.assertEquals
import kotlin.test.assertNotEquals
import kotlin.test.assertNotNull

class GhosttyVtEngineTest {
  @get:Rule
  val directory = TemporaryFolder()

  @Test
  fun `a snapshot of the engine process restores to the same screen`() {
    val output = scrollback(lines = 2_500) + "$ESC]2;build$BEL$ESC[?1049h$ESC[3;4H$ESC[1mtop$ESC[0m$ESC[6n"
    engine().use { engine ->
      val hello = engine.read()
      assertEquals(HELLO, hello.type)
      assertEquals(GhosttyVt.snapshotFormat, hello.payload.le().getShort(0).toInt())

      engine.send(
        START,
        buffer(12)
          .putShort(40)
          .putShort(10)
          .putShort(8)
          .putShort(16)
          .putInt(10_000),
      )
      output.encodeToByteArray().asList().chunked(4_096).forEach { engine.send(WRITE, it.toByteArray()) }
      val title = engine.read()
      assertEquals(TITLE, title.type)
      assertEquals("build", title.payload.decodeToString())

      engine.send(COMPRESS)
      engine.send(SNAPSHOT)
      val snapshot = engine.readSnapshot()

      terminal(columns = 40, rows = 10).use { expected ->
        expected.write(output)
        terminal().use { restored ->
          assertEquals(GhosttyVtRestoreResult.Complete, restored.restoreAll(snapshot))
          assertEquals(expected.readFrame().changedRows, restored.readFrame().changedRows)
          expected.write("$ESC[?1049l")
          restored.write("$ESC[?1049l")
          assertEquals(expected.readFrame().changedRows, restored.readFrame().changedRows)
        }
      }

      engine.closeInput()
      assertEquals(0, engine.exitCode())
    }
  }

  @Test
  fun `the engine process ends after a command that it does not know`() {
    engine().use { engine ->
      assertEquals(HELLO, engine.read().type)
      engine.send(UNKNOWN)
      assertNotEquals(illegal = 0, actual = engine.exitCode())
    }
  }

  private fun engine(): EngineProcess {
    val executable = directory.root.toPath().resolve(GhosttyVtEngine.executableName)
    assertNotNull(GhosttyVtEngine.open()).use { Files.copy(it, executable) }
    executable.toFile().setExecutable(true)
    return EngineProcess(executable.toFile())
  }

  private class Answer(val type: Int, val payload: ByteArray)

  private class EngineProcess(executable: File) : AutoCloseable {
    private val process = ProcessBuilder(executable.path).redirectError(ProcessBuilder.Redirect.INHERIT).start()
    private val answers = DataInputStream(process.inputStream)

    fun send(type: Int, payload: ByteBuffer) {
      send(type, payload.array())
    }

    fun send(type: Int, payload: ByteArray = ByteArray(0)) {
      process.outputStream.write(buffer(HEADER).put(type.toByte()).putInt(payload.size).array())
      process.outputStream.write(payload)
      process.outputStream.flush()
    }

    fun read(): Answer {
      val header = ByteArray(HEADER)
      answers.readFully(header)
      val payload = ByteArray(header.le().getInt(1))
      answers.readFully(payload)
      return Answer(type = header[0].toInt() and 0xFF, payload = payload)
    }

    fun readSnapshot(): GhosttyVtSnapshot {
      val taken = read()
      assertEquals(SNAPSHOT_TAKEN, taken.type)
      val id = taken.payload.le().getInt(0)
      val bytes = ByteArray(taken.payload.le().getLong(4).toInt())
      var offset = 0
      while(offset < bytes.size) {
        send(READ, buffer(16).putInt(id).putLong(offset.toLong()).putInt(10_000))
        val data = read()
        assertEquals(DATA, data.type)
        data.payload.copyInto(bytes, destinationOffset = offset, startIndex = DATA_HEADER)
        offset += data.payload.size - DATA_HEADER
      }
      send(FREE, buffer(4).putInt(id))
      return GhosttyVtSnapshot(bytes = bytes, readyEnd = taken.payload.le().getLong(12).toInt())
    }

    fun closeInput() {
      process.outputStream.close()
    }

    fun exitCode(): Int {
      check(process.waitFor(10, TimeUnit.SECONDS)) { "The engine process did not end" }
      return process.exitValue()
    }

    override fun close() {
      process.destroyForcibly().waitFor(10, TimeUnit.SECONDS)
    }
  }

  private companion object {
    const val HEADER = 5
    const val DATA_HEADER = 12

    const val START = 0x01
    const val WRITE = 0x02
    const val COMPRESS = 0x04
    const val SNAPSHOT = 0x05
    const val READ = 0x06
    const val FREE = 0x07
    const val UNKNOWN = 0x42

    const val HELLO = 0x81
    const val SNAPSHOT_TAKEN = 0x82
    const val DATA = 0x83
    const val TITLE = 0x84

    fun buffer(size: Int): ByteBuffer = ByteBuffer.allocate(size).order(ByteOrder.LITTLE_ENDIAN)

    fun ByteArray.le(): ByteBuffer = ByteBuffer.wrap(this).order(ByteOrder.LITTLE_ENDIAN)
  }
}
