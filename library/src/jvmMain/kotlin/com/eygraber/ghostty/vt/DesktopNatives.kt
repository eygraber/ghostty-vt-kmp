package com.eygraber.ghostty.vt

import java.io.InputStream

/** The files of the `ghostty-vt-natives-<platform>` artifact of the current platform. */
internal object DesktopNatives {
  val isWindows: Boolean = System.getProperty("os.name").startsWith("Windows")

  val platform: String
    get() {
      val name = System.getProperty("os.name")
      val os = when {
        isWindows -> "windows"
        name.startsWith("Mac") -> "macos"
        else -> name.lowercase()
      }
      val arch = when(val arch = System.getProperty("os.arch").lowercase()) {
        "aarch64", "arm64" -> "arm64"
        "amd64", "x86_64" -> "x64"
        else -> arch
      }
      return "$os-$arch"
    }

  fun open(fileName: String): InputStream? =
    DesktopNatives::class.java.classLoader.getResourceAsStream("com/eygraber/ghostty/vt/natives/$platform/$fileName")
}
