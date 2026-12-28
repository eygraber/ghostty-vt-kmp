package com.eygraber.ghostty.vt.natives

import java.net.URI
import java.net.URLConnection
import java.nio.file.Files
import java.nio.file.Path

/** A release file that its publisher signs. No checksum is in this repository, so an update changes only a version. */
internal class SignedDownload(
  private val url: String,
  private val publicKey: MinisignPublicKey,
) {
  val fileName: String get() = url.substringAfterLast('/')

  fun downloadTo(destination: Path) {
    Files.createDirectories(destination.parent)
    open(url).getInputStream().use { input ->
      Files.newOutputStream(destination).use(input::copyTo)
    }
    val signature = open("$url.minisig").getInputStream().use { it.readBytes().decodeToString() }
    publicKey.verify(file = destination, signature = signature, expectedName = fileName)
  }

  private fun open(url: String): URLConnection = URI(url).toURL().openConnection().apply {
    connectTimeout = CONNECT_TIMEOUT_MILLIS
    readTimeout = READ_TIMEOUT_MILLIS
  }

  companion object {
    private const val CONNECT_TIMEOUT_MILLIS = 15_000
    private const val READ_TIMEOUT_MILLIS = 60_000

    // https://github.com/ghostty-org/ghostty/blob/main/PACKAGING.md
    private val ghosttyKey = MinisignPublicKey("RWQlAjJC23149WL2sEpT/l0QKy7hMIFhYdQOFy0Z7z7PbneUgvlsnYcV")

    // https://ziglang.org/download/
    private val zigKey = MinisignPublicKey("RWSGOq2NVecA2UPNdBUZykf1CCb147pkmdtYxgb3Ti+JO/wCYvhbAb/U")

    fun ghosttySource(version: String) = ghostty(version = version, fileName = "libghostty-vt-$version.tar.gz")

    fun ghosttyDependencies(version: String) =
      ghostty(version = version, fileName = "libghostty-vt-$version-deps.tar.gz")

    fun ghosttyXcframework(version: String) =
      ghostty(version = version, fileName = "ghostty-vt-$version.xcframework.zip")

    fun zig(version: String, host: HostPlatform): SignedDownload {
      val fileName = "zig-${host.zigArchiveName}-$version.${host.operatingSystem.zigArchiveExtension}"
      return SignedDownload(url = "https://ziglang.org/download/$version/$fileName", publicKey = zigKey)
    }

    private fun ghostty(version: String, fileName: String) = SignedDownload(
      url = "https://release.files.ghostty.org/libghostty-vt/$version/$fileName",
      publicKey = ghosttyKey,
    )
  }
}
