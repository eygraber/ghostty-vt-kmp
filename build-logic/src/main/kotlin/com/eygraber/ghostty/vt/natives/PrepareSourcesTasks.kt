package com.eygraber.ghostty.vt.natives

import org.gradle.api.DefaultTask
import org.gradle.api.file.ArchiveOperations
import org.gradle.api.file.DirectoryProperty
import org.gradle.api.file.FileSystemOperations
import org.gradle.api.provider.Property
import org.gradle.api.services.ServiceReference
import org.gradle.api.tasks.CacheableTask
import org.gradle.api.tasks.Input
import org.gradle.api.tasks.OutputDirectory
import org.gradle.api.tasks.TaskAction
import java.nio.file.Files
import javax.inject.Inject
import kotlin.io.path.isRegularFile
import kotlin.streams.asSequence

/** Copies the Wuffs source of the libghostty-vt dependencies. The C core decodes PNG images with it. */
@CacheableTask
abstract class PrepareWuffsTask @Inject constructor(
  private val fileSystem: FileSystemOperations,
) : DefaultTask() {
  @get:ServiceReference(NativeToolchainService.NAME)
  internal abstract val toolchain: Property<NativeToolchainService>

  @get:Input
  abstract val ghosttyVersion: Property<String>

  @get:OutputDirectory
  abstract val outputDirectory: DirectoryProperty

  @TaskAction
  fun prepare() {
    val source = Files.walk(toolchain.get().ghosttyDependencies()).use { paths ->
      paths.asSequence().filter { it.endsWith(WUFFS_SOURCE) && it.isRegularFile() }.toList()
    }.singleOrNull() ?: error("The libghostty-vt dependencies have no single $WUFFS_SOURCE")
    fileSystem.delete { delete(outputDirectory) }
    fileSystem.copy {
      from(source.toFile())
      into(outputDirectory)
    }
  }

  private companion object {
    const val WUFFS_SOURCE = "release/c/wuffs-v0.4.c"
  }
}

/** Downloads the static libraries for iOS that Ghostty publishes. */
@CacheableTask
abstract class PrepareXcframeworkTask @Inject constructor(
  private val archives: ArchiveOperations,
  private val fileSystem: FileSystemOperations,
) : DefaultTask() {
  @get:Input
  abstract val ghosttyVersion: Property<String>

  @get:OutputDirectory
  abstract val outputDirectory: DirectoryProperty

  @TaskAction
  fun prepare() {
    val download = SignedDownload.ghosttyXcframework(ghosttyVersion.get())
    val archive = temporaryDir.toPath().resolve(download.fileName)
    fileSystem.delete { delete(temporaryDir, outputDirectory) }
    download.downloadTo(archive)
    fileSystem.copy {
      from(archives.zipTree(archive.toFile()))
      include("ghostty-vt.xcframework/ios-*/**")
      includeEmptyDirs = false
      into(outputDirectory)
    }
    fileSystem.delete { delete(temporaryDir) }
  }
}
