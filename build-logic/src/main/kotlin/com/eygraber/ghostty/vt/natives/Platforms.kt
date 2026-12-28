package com.eygraber.ghostty.vt.natives

enum class OperatingSystem(
  internal val zigName: String,
  internal val zigArchiveExtension: String,
  internal val ndkHostTag: String,
  internal val executableSuffix: String,
) {
  Linux(
    zigName = "linux",
    zigArchiveExtension = "tar.xz",
    ndkHostTag = "linux-x86_64",
    executableSuffix = "",
  ),
  MacOs(
    zigName = "macos",
    zigArchiveExtension = "tar.xz",
    ndkHostTag = "darwin-x86_64",
    executableSuffix = "",
  ),
  Windows(
    zigName = "windows",
    zigArchiveExtension = "zip",
    ndkHostTag = "windows-x86_64",
    executableSuffix = ".exe",
  ),
}

enum class Architecture(internal val zigName: String) {
  Arm64(zigName = "aarch64"),
  X64(zigName = "x86_64"),
}

/** The machine that runs the build. Zig cross-compiles, so any host can build any [DesktopTarget]. */
data class HostPlatform(
  val operatingSystem: OperatingSystem,
  val architecture: Architecture,
) {
  internal val zigArchiveName: String
    get() = "${architecture.zigName}-${operatingSystem.zigName}"

  companion object {
    fun of(operatingSystemName: String, architectureName: String): HostPlatform {
      val osName = operatingSystemName.lowercase()
      return HostPlatform(
        operatingSystem = when {
          "mac" in osName -> OperatingSystem.MacOs
          "linux" in osName -> OperatingSystem.Linux
          "win" in osName -> OperatingSystem.Windows
          else -> error("The natives do not build on $operatingSystemName")
        },
        architecture = when(architectureName.lowercase()) {
          "aarch64", "arm64" -> Architecture.Arm64
          "amd64", "x86_64" -> Architecture.X64
          else -> error("The natives do not build on $architectureName")
        },
      )
    }
  }
}

/** The [id] is the project name, the suffix of the artifact id, and the resource directory. */
enum class DesktopTarget(
  val id: String,
  val operatingSystem: OperatingSystem,
  val architecture: Architecture,
  internal val zigTarget: String,
  internal val libraryName: String,
) {
  LinuxArm64(
    id = "linux-arm64",
    operatingSystem = OperatingSystem.Linux,
    architecture = Architecture.Arm64,
    zigTarget = "aarch64-linux-gnu.$GLIBC_VERSION",
    libraryName = "libghostty_vt_jni.so",
  ),
  LinuxX64(
    id = "linux-x64",
    operatingSystem = OperatingSystem.Linux,
    architecture = Architecture.X64,
    zigTarget = "x86_64-linux-gnu.$GLIBC_VERSION",
    libraryName = "libghostty_vt_jni.so",
  ),
  MacOsArm64(
    id = "macos-arm64",
    operatingSystem = OperatingSystem.MacOs,
    architecture = Architecture.Arm64,
    zigTarget = "aarch64-macos",
    libraryName = "libghostty_vt_jni.dylib",
  ),
  MacOsX64(
    id = "macos-x64",
    operatingSystem = OperatingSystem.MacOs,
    architecture = Architecture.X64,
    zigTarget = "x86_64-macos",
    libraryName = "libghostty_vt_jni.dylib",
  ),
  WindowsArm64(
    id = "windows-arm64",
    operatingSystem = OperatingSystem.Windows,
    architecture = Architecture.Arm64,
    zigTarget = "aarch64-windows-gnu",
    libraryName = "ghostty_vt_jni.dll",
  ),
  WindowsX64(
    id = "windows-x64",
    operatingSystem = OperatingSystem.Windows,
    architecture = Architecture.X64,
    zigTarget = "x86_64-windows-gnu",
    libraryName = "ghostty_vt_jni.dll",
  ),
  ;

  internal val engineName: String
    get() = "ghostty-vt-engine${operatingSystem.executableSuffix}"

  companion object {
    fun of(id: String): DesktopTarget =
      entries.firstOrNull { it.id == id } ?: error("There is no desktop target $id")

    fun of(host: HostPlatform): DesktopTarget = entries.first {
      it.operatingSystem == host.operatingSystem && it.architecture == host.architecture
    }
  }
}

enum class AndroidAbi(
  val abiName: String,
  internal val zigTarget: String,
) {
  Arm64(abiName = "arm64-v8a", zigTarget = "aarch64-linux-android"),
  X64(abiName = "x86_64", zigTarget = "x86_64-linux-android"),
  ;

  internal companion object {
    fun of(abiName: String): AndroidAbi = entries.first { it.abiName == abiName }
  }
}

private const val GLIBC_VERSION = "2.17"
