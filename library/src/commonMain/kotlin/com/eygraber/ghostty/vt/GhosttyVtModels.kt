package com.eygraber.ghostty.vt

/**
 * The bytes of a frame, in the byte order of the platform. `docs/frame-format.md` describes the layout.
 *
 * The bytes are valid only in the call that gives them.
 */
public interface GhosttyVtFrameBytes {
  public fun u8(offset: Int): Int

  public fun u16(offset: Int): Int

  public fun i32(offset: Int): Int

  public fun utf8(offset: Int, length: Int): String
}

/** An image of the Kitty graphics protocol. A new [generation] means that the pixels changed. */
public class GhosttyVtImage(
  public val generation: Long,
  public val width: Int,
  public val height: Int,
  public val premultipliedRgba: ByteArray,
)

/** The output of a command that the shell integration marks (OSC 133) enclose. */
public class GhosttyVtCommandOutput(
  public val command: String,
  public val exitCode: Int?,
  public val text: String,
)

/**
 * The state of a terminal in the format of [GhosttyVt.snapshotFormat].
 *
 * The first [readyEnd] bytes restore the screen. The rest restores the scrollback.
 */
public class GhosttyVtSnapshot(
  public val bytes: ByteArray,
  public val readyEnd: Int,
)

public enum class GhosttyVtRestoreResult {
  /** The terminal needs more pieces before it can show the snapshot. */
  Buffered,

  /** The terminal shows the screen of the snapshot, and more scrollback can follow. */
  Restored,

  /** The terminal has the whole snapshot. */
  Complete,

  /** Another version of the snapshot format made the snapshot. */
  FailedFormat,
  FailedData,
  FailedMemory,
}

public enum class GhosttyVtSelectionUnit {
  Cell,
  Word,
}

/** The edge of the viewport that a selection drag is past. */
public enum class GhosttyVtSelectionEdge {
  None,
  Top,
  Bottom,
}
