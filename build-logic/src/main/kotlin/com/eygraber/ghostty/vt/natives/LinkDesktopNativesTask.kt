package com.eygraber.ghostty.vt.natives

import org.gradle.api.DefaultTask
import org.gradle.api.file.DirectoryProperty
import org.gradle.api.file.FileSystemOperations
import org.gradle.api.provider.Property
import org.gradle.api.services.ServiceReference
import org.gradle.api.tasks.CacheableTask
import org.gradle.api.tasks.Input
import org.gradle.api.tasks.InputDirectory
import org.gradle.api.tasks.Internal
import org.gradle.api.tasks.OutputDirectory
import org.gradle.api.tasks.PathSensitive
import org.gradle.api.tasks.PathSensitivity
import org.gradle.api.tasks.TaskAction
import org.gradle.process.ExecOperations
import java.io.File
import javax.inject.Inject

/** Links the JNI library and the engine executable of one [DesktopTarget]. */
@CacheableTask
abstract class LinkDesktopNativesTask @Inject constructor(
  private val exec: ExecOperations,
  private val fileSystem: FileSystemOperations,
) : DefaultTask() {
  @get:ServiceReference(NativeToolchainService.NAME)
  internal abstract val toolchain: Property<NativeToolchainService>

  @get:Input
  abstract val target: Property<DesktopTarget>

  @get:Input
  abstract val ghosttyVersion: Property<String>

  @get:InputDirectory
  @get:PathSensitive(PathSensitivity.RELATIVE)
  abstract val sourceDirectory: DirectoryProperty

  @get:InputDirectory
  @get:PathSensitive(PathSensitivity.RELATIVE)
  abstract val ghosttyDirectory: DirectoryProperty

  @get:InputDirectory
  @get:PathSensitive(PathSensitivity.RELATIVE)
  abstract val wuffsDirectory: DirectoryProperty

  @get:Internal
  abstract val javaHome: Property<String>

  @get:OutputDirectory
  abstract val outputDirectory: DirectoryProperty

  @TaskAction
  fun link() {
    val target = target.get()
    val output = outputDirectory.get().asFile
    fileSystem.delete { delete(temporaryDir, output) }
    temporaryDir.mkdirs()

    val jniFlags = buildList {
      add("-shared")
      if(target.operatingSystem == OperatingSystem.Linux) {
        add("-fPIC")
        add("-Wl,--no-undefined")
      }
      // The jni_md.h of this repository comes first, because the one of the JDK is only for the host.
      add("-I${source("jni").absolutePath}")
      add("-I${File(javaHome.get(), "include").absolutePath}")
    }
    val library = link(source = "gvt_jni.c", outputName = target.libraryName, flags = jniFlags)
    val engine = link(source = "gvt_engine.c", outputName = target.engineName, flags = emptyList())

    // Zig puts import libraries and debug files next to a Windows output, so the copy names each file.
    fileSystem.copy {
      from(library, engine)
      into(output)
    }
    fileSystem.delete { delete(temporaryDir) }
  }

  private fun link(source: String, outputName: String, flags: List<String>): File {
    val target = target.get()
    val ghostty = ghosttyDirectory.get().asFile
    val linked = temporaryDir.resolve(outputName)
    val platformFlags = when(target.operatingSystem) {
      OperatingSystem.Linux -> listOf(ghostty.resolve("lib/libghostty-vt.a").absolutePath, "-s")

      OperatingSystem.MacOs -> listOf(ghostty.resolve("lib/libghostty-vt.a").absolutePath)

      OperatingSystem.Windows ->
        listOf(ghostty.resolve("lib/ghostty-vt-static.lib").absolutePath, "-lntdll", "-lkernel32", "-s")
    }
    exec.exec {
      environment("ZIG_GLOBAL_CACHE_DIR", temporaryDir.resolve("zig-global-cache").absolutePath)
      environment("ZIG_LOCAL_CACHE_DIR", temporaryDir.resolve("zig-local-cache").absolutePath)
      commandLine(
        listOf(toolchain.get().zigExecutable().toString(), "cc", "-target", target.zigTarget) +
          CORE_FLAGS +
          flags +
          listOf(
            "-I${ghostty.resolve("include").absolutePath}",
            "-I${wuffsDirectory.get().asFile.absolutePath}",
            source(source).absolutePath,
          ) +
          platformFlags +
          listOf("-o", linked.absolutePath),
      )
    }
    return linked
  }

  private fun source(name: String): File = sourceDirectory.get().asFile.resolve(name)
}

internal val CORE_FLAGS = listOf("-O2", "-fvisibility=hidden", "-Wall", "-Wextra", "-Werror", "-DGHOSTTY_STATIC")
