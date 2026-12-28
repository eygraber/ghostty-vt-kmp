package com.eygraber.ghostty.vt.natives

import org.gradle.api.DefaultTask
import org.gradle.api.file.DirectoryProperty
import org.gradle.api.file.FileSystemOperations
import org.gradle.api.provider.Property
import org.gradle.api.services.ServiceReference
import org.gradle.api.tasks.CacheableTask
import org.gradle.api.tasks.Input
import org.gradle.api.tasks.Internal
import org.gradle.api.tasks.Optional
import org.gradle.api.tasks.OutputDirectory
import org.gradle.api.tasks.TaskAction
import org.gradle.process.ExecOperations
import javax.inject.Inject

/** Builds the static library and copies the headers of libghostty-vt for one Zig target. */
@CacheableTask
abstract class BuildGhosttyVtTask @Inject constructor(
  private val exec: ExecOperations,
  private val fileSystem: FileSystemOperations,
) : DefaultTask() {
  @get:ServiceReference(NativeToolchainService.NAME)
  internal abstract val toolchain: Property<NativeToolchainService>

  @get:Input
  abstract val zigTarget: Property<String>

  @get:Input
  abstract val ghosttyVersion: Property<String>

  @get:Input
  @get:Optional
  abstract val ndkVersion: Property<String>

  @get:Internal
  abstract val ndkDirectory: DirectoryProperty

  @get:OutputDirectory
  abstract val outputDirectory: DirectoryProperty

  @TaskAction
  fun build() {
    val service = toolchain.get()
    val installed = temporaryDir.resolve("installed")
    val output = outputDirectory.get().asFile
    fileSystem.delete { delete(temporaryDir, output) }
    temporaryDir.mkdirs()

    exec.exec {
      workingDir = service.ghosttySource().toFile()
      environment("ZIG_GLOBAL_CACHE_DIR", temporaryDir.resolve("zig-global-cache").absolutePath)
      environment("ZIG_LOCAL_CACHE_DIR", temporaryDir.resolve("zig-local-cache").absolutePath)
      if(ndkVersion.isPresent) {
        val ndk = ndkDirectory.get().asFile
        check(ndk.isDirectory) { "Install Android NDK ${ndkVersion.get()} at $ndk" }
        environment("ANDROID_NDK_HOME", ndk.absolutePath)
      }
      commandLine(
        service.zigExecutable().toString(),
        "build",
        "--system",
        service.ghosttyDependencies().toString(),
        "--prefix",
        installed.absolutePath,
        "-Doptimize=ReleaseFast",
        "-Dcpu=baseline",
        "-Dstrip=true",
        "-Dtarget=${zigTarget.get()}",
      )
    }

    fileSystem.copy {
      from(installed)
      include("include/**", "lib/libghostty-vt.a", "lib/ghostty-vt-static.lib")
      into(output)
    }
    fileSystem.delete { delete(temporaryDir) }
  }
}
