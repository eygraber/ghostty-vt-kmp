package com.eygraber.ghostty.vt.natives

import org.gradle.api.DefaultTask
import org.gradle.api.file.DirectoryProperty
import org.gradle.api.file.FileSystemOperations
import org.gradle.api.provider.Property
import org.gradle.api.tasks.CacheableTask
import org.gradle.api.tasks.Input
import org.gradle.api.tasks.InputDirectory
import org.gradle.api.tasks.Internal
import org.gradle.api.tasks.OutputDirectory
import org.gradle.api.tasks.PathSensitive
import org.gradle.api.tasks.PathSensitivity
import org.gradle.api.tasks.TaskAction
import org.gradle.process.ExecOperations
import javax.inject.Inject

/** Links the JNI library of one [AndroidAbi] with the clang of the NDK, because Zig has no Android libc. */
@CacheableTask
abstract class LinkAndroidJniTask @Inject constructor(
  private val exec: ExecOperations,
  private val fileSystem: FileSystemOperations,
) : DefaultTask() {
  @get:Input
  abstract val abi: Property<AndroidAbi>

  @get:Input
  abstract val minSdk: Property<Int>

  @get:Input
  abstract val ndkVersion: Property<String>

  @get:Internal
  abstract val ndkDirectory: DirectoryProperty

  @get:Internal
  abstract val operatingSystem: Property<String>

  @get:Internal
  abstract val architecture: Property<String>

  @get:InputDirectory
  @get:PathSensitive(PathSensitivity.RELATIVE)
  abstract val sourceDirectory: DirectoryProperty

  @get:InputDirectory
  @get:PathSensitive(PathSensitivity.RELATIVE)
  abstract val ghosttyDirectory: DirectoryProperty

  @get:InputDirectory
  @get:PathSensitive(PathSensitivity.RELATIVE)
  abstract val wuffsDirectory: DirectoryProperty

  @get:OutputDirectory
  abstract val outputDirectory: DirectoryProperty

  @TaskAction
  fun link() {
    val host = HostPlatform.of(operatingSystemName = operatingSystem.get(), architectureName = architecture.get())
    val ndk = ndkDirectory.get().asFile
    val clang = ndk.resolve(
      "toolchains/llvm/prebuilt/${host.operatingSystem.ndkHostTag}/bin/clang${host.operatingSystem.executableSuffix}",
    )
    check(clang.isFile) { "Install Android NDK ${ndkVersion.get()} at $ndk" }

    val output = outputDirectory.get().asFile
    fileSystem.delete { delete(output) }
    val library = output.resolve("${abi.get().abiName}/libghostty_vt_jni.so")
    library.parentFile.mkdirs()
    val ghostty = ghosttyDirectory.get().asFile
    exec.exec {
      commandLine(
        listOf(clang.absolutePath, "--target=${abi.get().zigTarget}${minSdk.get()}", "-shared", "-fPIC") +
          CORE_FLAGS +
          listOf(
            "-I${ghostty.resolve("include").absolutePath}",
            "-I${wuffsDirectory.get().asFile.absolutePath}",
            sourceDirectory.get().asFile.resolve("gvt_jni.c").absolutePath,
            ghostty.resolve("lib/libghostty-vt.a").absolutePath,
            "-Wl,-z,max-page-size=$PAGE_SIZE",
            "-Wl,--no-undefined",
            "-Wl,--exclude-libs,ALL",
            "-Wl,--gc-sections",
            "-s",
            "-o",
            library.absolutePath,
          ),
      )
    }
  }

  private companion object {
    const val PAGE_SIZE = 16_384
  }
}
