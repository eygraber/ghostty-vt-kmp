package com.eygraber.ghostty.vt

import java.io.InputStream

/**
 * An executable that runs one terminal in its own process. It reads commands from its input and writes answers to its
 * output. `docs/engine-protocol.md` describes the protocol.
 *
 * It is in the `ghostty-vt-natives-<platform>` artifact.
 */
public object GhosttyVtEngine {
  public val executableName: String = if(DesktopNatives.isWindows) "ghostty-vt-engine.exe" else "ghostty-vt-engine"

  /** Opens the bytes of the executable, or null when the artifact of this platform is not on the classpath. */
  public fun open(): InputStream? = DesktopNatives.open(executableName)
}
