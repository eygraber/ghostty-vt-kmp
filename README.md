# ghostty-vt-kmp

[![Maven Central](https://img.shields.io/maven-central/v/com.eygraber/ghostty-vt-kmp)](https://central.sonatype.com/artifact/com.eygraber/ghostty-vt-kmp)

Kotlin Multiplatform bindings for [libghostty-vt], the terminal emulator core of [Ghostty]. The artifacts have the
compiled library in them, so a build needs no Zig and no NDK.

This project is not affiliated with Ghostty.

| Target                                | Native code                                       |
|---------------------------------------|---------------------------------------------------|
| Android 10+ (`arm64-v8a`, `x86_64`)   | In the AAR                                        |
| iOS (`iosArm64`, `iosSimulatorArm64`) | In the klib                                       |
| JVM on Linux, macOS, Windows          | In one `ghostty-vt-natives` artifact per platform |

## Setup

```kotlin
commonMain.dependencies {
  implementation("com.eygraber:ghostty-vt-kmp:0.1.0")
}
```

An app for the JVM also needs the natives of each platform that it runs on:

```kotlin
dependencies {
  runtimeOnly("com.eygraber:ghostty-vt-natives-linux-arm64:0.1.0")
  runtimeOnly("com.eygraber:ghostty-vt-natives-linux-x64:0.1.0")
  runtimeOnly("com.eygraber:ghostty-vt-natives-macos-arm64:0.1.0")
  runtimeOnly("com.eygraber:ghostty-vt-natives-macos-x64:0.1.0")
  runtimeOnly("com.eygraber:ghostty-vt-natives-windows-arm64:0.1.0")
  runtimeOnly("com.eygraber:ghostty-vt-natives-windows-x64:0.1.0")
}
```

The Linux natives need glibc 2.17 or newer.

## Usage

```kotlin
GhosttyVt.openTerminal(
  columns = 80,
  rows = 24,
  cellWidthPx = 8,
  cellHeightPx = 16,
  scrollbackLines = 10_000,
).use { terminal ->
  terminal.write("\u001B[1mhello\u001B[0m".encodeToByteArray())
  println(terminal.screenText())
}
```

- `GhosttyVtTerminal` has the input encoders, selection, search, scrollback, shell integration commands, Kitty images,
  and snapshots.
- `frame` gives the cells to draw. See the [frame format].
- `GhosttyVtEngine` gives an executable that runs a terminal in its own process. See the [engine protocol].

## Releases

[Renovate] updates libghostty-vt, and a merged update of it starts a release. The build checks the signature of each
file that it downloads from Ghostty and Zig.

## Development

The build downloads Ghostty and Zig, so it needs neither on the machine. It needs the Android SDK, and macOS for iOS.

| Command                                  | What it checks                                         |
|------------------------------------------|--------------------------------------------------------|
| `./gradlew :library:jvmTest`             | The API and the engine with the natives of the machine |
| `./gradlew iosSimulatorArm64Test`        | The API on an iOS simulator                            |
| `./gradlew pixel2Api35AndroidDeviceTest` | The API on an Android emulator that Gradle manages     |

`assemble` builds the natives of each desktop platform on one machine. The checks of a pull request then run the tests
with them on Linux, macOS, and Windows, on arm64 and x64.

## License

This project has the MIT license. The compiled library contains code with other licenses, which are in [licenses]. An
app that ships it must include their notices.

[engine protocol]: docs/engine-protocol.md
[frame format]: docs/frame-format.md
[Ghostty]: https://ghostty.org
[libghostty-vt]: https://github.com/ghostty-org/ghostty
[licenses]: licenses
[Renovate]: https://docs.renovatebot.com
