package com.eygraber.ghostty.vt

private const val SNAPSHOT_HEADER_SIZE = 8

private const val COMMAND_FLAGS_OFFSET = 0
private const val COMMAND_EXIT_CODE_OFFSET = 4
private const val COMMAND_LENGTH_OFFSET = 8
private const val COMMAND_HEADER_SIZE = 12
private const val COMMAND_HAS_EXIT_CODE = 1

private const val BYTE_MASK = 0xFFL

/** The C core puts the end of the ready part in front of the snapshot. */
internal fun decodeSnapshot(output: ByteArray): GhosttyVtSnapshot = GhosttyVtSnapshot(
  bytes = output.copyOfRange(fromIndex = SNAPSHOT_HEADER_SIZE, toIndex = output.size),
  readyEnd = output.littleEndian(offset = 0, size = Long.SIZE_BYTES).toInt(),
)

internal fun decodeCommandOutput(output: ByteArray): GhosttyVtCommandOutput {
  val textStart = COMMAND_HEADER_SIZE + output.i32(COMMAND_LENGTH_OFFSET)
  val hasExitCode = output.i32(COMMAND_FLAGS_OFFSET) and COMMAND_HAS_EXIT_CODE != 0
  return GhosttyVtCommandOutput(
    command = output.decodeToString(startIndex = COMMAND_HEADER_SIZE, endIndex = textStart),
    exitCode = if(hasExitCode) output.i32(COMMAND_EXIT_CODE_OFFSET) else null,
    text = output.decodeToString(startIndex = textStart, endIndex = output.size),
  )
}

private fun ByteArray.i32(offset: Int): Int = littleEndian(offset = offset, size = Int.SIZE_BYTES).toInt()

private fun ByteArray.littleEndian(offset: Int, size: Int): Long {
  var value = 0L
  for(index in size - 1 downTo 0) {
    value = (value shl Byte.SIZE_BITS) or (this[offset + index].toLong() and BYTE_MASK)
  }
  return value
}
