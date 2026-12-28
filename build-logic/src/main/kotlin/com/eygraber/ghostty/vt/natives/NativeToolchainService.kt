package com.eygraber.ghostty.vt.natives

import org.gradle.api.file.DirectoryProperty
import org.gradle.api.provider.Property
import org.gradle.api.services.BuildService
import org.gradle.api.services.BuildServiceParameters
import org.gradle.process.ExecOperations
import java.io.IOException
import java.nio.file.AtomicMoveNotSupportedException
import java.nio.file.Files
import java.nio.file.Path
import java.nio.file.StandardCopyOption
import java.util.UUID
import javax.inject.Inject

abstract class NativeToolchainService @Inject constructor(
  private val exec: ExecOperations,
) : BuildService<NativeToolchainService.Parameters> {
  interface Parameters : BuildServiceParameters {
    val cacheDirectory: DirectoryProperty
    val ghosttyVersion: Property<String>
    val operatingSystem: Property<String>
    val architecture: Property<String>
  }

  internal val host: HostPlatform
    get() = HostPlatform.of(
      operatingSystemName = parameters.operatingSystem.get(),
      architectureName = parameters.architecture.get(),
    )

  private val ghosttyVersion: String get() = parameters.ghosttyVersion.get()

  @Synchronized
  internal fun zigExecutable(): Path {
    val version = zigVersion()
    return installed(
      download = SignedDownload.zig(version = version, host = host),
      name = "zig-${host.zigArchiveName}-$version",
    ).resolve("zig${host.operatingSystem.executableSuffix}")
  }

  /** Ghostty needs one version of Zig, and its source names it. So an update of Ghostty brings the right one. */
  private fun zigVersion(): String {
    val manifest = Files.readString(ghosttySource().resolve("build.zig.zon"))
    val version = Regex("""\.minimum_zig_version\s*=\s*"([^"]+)"""").find(manifest)
    return checkNotNull(version) { "The source of libghostty-vt $ghosttyVersion names no Zig version" }.groupValues[1]
  }

  @Synchronized
  internal fun ghosttySource(): Path = installed(
    download = SignedDownload.ghosttySource(ghosttyVersion),
    name = "libghostty-vt-$ghosttyVersion",
  )

  @Synchronized
  internal fun ghosttyDependencies(): Path = installed(
    download = SignedDownload.ghosttyDependencies(ghosttyVersion),
    name = "libghostty-vt-$ghosttyVersion-deps",
  )

  private fun installed(download: SignedDownload, name: String): Path {
    val cache = parameters.cacheDirectory.get().asFile.toPath()
    val target = cache.resolve(name)
    if(Files.isDirectory(target)) return target

    val staging = cache.resolve("$name.${UUID.randomUUID()}.tmp")
    val archive = staging.resolve(download.fileName)
    val extracted = staging.resolve("extracted")
    try {
      Files.createDirectories(extracted)
      download.downloadTo(archive)
      exec.exec {
        commandLine("tar", "-xf", archive.toString(), "-C", extracted.toString(), "--strip-components", "1")
      }
      moveIntoPlace(source = extracted, target = target)
    }
    finally {
      staging.toFile().deleteRecursively()
    }
    return target
  }

  private fun moveIntoPlace(source: Path, target: Path) {
    try {
      Files.move(source, target, StandardCopyOption.ATOMIC_MOVE)
    }
    catch(_: AtomicMoveNotSupportedException) {
      Files.move(source, target)
    }
    catch(failure: IOException) {
      if(!Files.isDirectory(target)) throw failure
    }
  }

  internal companion object {
    const val NAME = "ghosttyVtToolchain"
  }
}
