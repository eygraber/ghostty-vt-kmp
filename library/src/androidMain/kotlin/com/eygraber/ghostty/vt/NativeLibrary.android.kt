package com.eygraber.ghostty.vt

internal actual fun loadNativeLibrary() {
  System.loadLibrary("ghostty_vt_jni")
}
