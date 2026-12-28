package com.eygraber.ghostty.vt

import java.nio.file.Files
import java.nio.file.StandardCopyOption

internal actual fun loadNativeLibrary() {
  val fileName = System.mapLibraryName("ghostty_vt_jni")
  val bundled = checkNotNull(DesktopNatives.open(fileName)) {
    "Add the artifact com.eygraber:ghostty-vt-natives-${DesktopNatives.platform} to the runtime classpath"
  }
  val library = Files.createTempFile("ghostty-vt-", "-$fileName")
  library.toFile().deleteOnExit()
  bundled.use { Files.copy(it, library, StandardCopyOption.REPLACE_EXISTING) }
  @Suppress("UnsafeDynamicallyLoadedCode") // the library is not on a path that System.loadLibrary searches
  System.load(library.toAbsolutePath().toString())
}
