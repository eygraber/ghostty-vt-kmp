package com.eygraber.ghostty.vt.natives

import org.gradle.api.JavaVersion
import org.gradle.api.Plugin
import org.gradle.api.Project
import org.gradle.api.artifacts.VersionCatalogsExtension
import org.gradle.api.file.Directory
import org.gradle.api.file.FileTree
import org.gradle.api.plugins.JavaPluginExtension
import org.gradle.api.provider.Provider
import org.gradle.api.tasks.TaskProvider
import org.gradle.kotlin.dsl.configure
import org.gradle.kotlin.dsl.getByType
import org.gradle.kotlin.dsl.register
import org.gradle.kotlin.dsl.registerIfAbsent
import org.gradle.language.jvm.tasks.ProcessResources

private class NativesSetup(private val project: Project) {
  private val catalog = project.extensions.getByType<VersionCatalogsExtension>().named("libs")
  val ghosttyVersion: String = catalog.findVersion("ghosttyVt").get().requiredVersion
  val osName: Provider<String> = project.providers.systemProperty("os.name")
  val osArch: Provider<String> = project.providers.systemProperty("os.arch")
  val sources: Directory = project.isolated.rootProject.projectDirectory.dir("native")

  init {
    project.gradle.sharedServices.registerIfAbsent(NativeToolchainService.NAME, NativeToolchainService::class) {
      // One build of libghostty-vt uses each core already.
      maxParallelUsages.set(1)
      parameters.cacheDirectory.set(project.gradle.gradleUserHomeDir.resolve("caches/ghostty-vt-toolchain"))
      parameters.ghosttyVersion.set(ghosttyVersion)
      parameters.operatingSystem.set(osName)
      parameters.architecture.set(osArch)
    }
  }

  val wuffs: TaskProvider<PrepareWuffsTask> = project.tasks.register<PrepareWuffsTask>("prepareWuffs") {
    ghosttyVersion.set(this@NativesSetup.ghosttyVersion)
    outputDirectory.set(project.layout.buildDirectory.dir("natives/wuffs"))
  }

  fun ghostty(name: String, zigTarget: String, ndk: Provider<Directory>? = null): TaskProvider<BuildGhosttyVtTask> =
    project.tasks.register<BuildGhosttyVtTask>("buildGhosttyVt$name") {
      this.zigTarget.set(zigTarget)
      ghosttyVersion.set(this@NativesSetup.ghosttyVersion)
      if(ndk != null) {
        ndkVersion.set(ndk.map { it.asFile.name })
        ndkDirectory.set(ndk)
      }
      outputDirectory.set(project.layout.buildDirectory.dir("natives/ghostty/$name"))
    }
}

/** Builds the [DesktopTarget] whose id is the name of the project, and puts the files in the jar. */
class DesktopNativesPlugin : Plugin<Project> {
  override fun apply(target: Project) {
    with(target) {
      pluginManager.apply("java-library")
      // The jar has no classes, but its metadata names the Java version, which must not come from the JDK of the build.
      extensions.configure<JavaPluginExtension> {
        sourceCompatibility = JavaVersion.VERSION_11
        targetCompatibility = JavaVersion.VERSION_11
      }
      val desktop = DesktopTarget.of(name)
      val setup = NativesSetup(this)
      val ghostty = setup.ghostty(name = desktop.name, zigTarget = desktop.zigTarget)
      val natives = tasks.register<LinkDesktopNativesTask>("linkNatives") {
        this.target.set(desktop)
        ghosttyVersion.set(setup.ghosttyVersion)
        sourceDirectory.set(setup.sources)
        ghosttyDirectory.set(ghostty.flatMap { it.outputDirectory })
        wuffsDirectory.set(setup.wuffs.flatMap { it.outputDirectory })
        javaHome.set(providers.systemProperty("java.home"))
        outputDirectory.set(layout.buildDirectory.dir("natives/linked"))
      }
      tasks.named("processResources", ProcessResources::class.java) {
        from(natives) {
          into("com/eygraber/ghostty/vt/natives/${desktop.id}")
        }
        from(isolated.rootProject.projectDirectory.dir("licenses")) {
          into("META-INF/licenses/ghostty-vt")
        }
      }
    }
  }
}

/** Gives the build script of the library the tasks for Android and iOS. */
class LibraryNativesPlugin : Plugin<Project> {
  override fun apply(target: Project) {
    target.extensions.create("libraryNatives", LibraryNatives::class.java, target)
  }
}

abstract class LibraryNatives(private val project: Project) {
  private val setup = NativesSetup(project)

  val sources: Directory = setup.sources

  val wuffs: TaskProvider<PrepareWuffsTask> = setup.wuffs

  val xcframework: TaskProvider<PrepareXcframeworkTask> =
    project.tasks.register<PrepareXcframeworkTask>("prepareXcframework") {
      ghosttyVersion.set(setup.ghosttyVersion)
      outputDirectory.set(project.layout.buildDirectory.dir("natives/xcframework"))
    }

  /** The id of the [DesktopTarget] of the machine that runs the build. */
  val hostTarget: String
    get() = DesktopTarget.of(
      HostPlatform.of(operatingSystemName = setup.osName.get(), architectureName = setup.osArch.get()),
    ).id

  /** The jar with the natives of the host in a [directory] that has the layout of `natives`. */
  fun prebuiltJar(directory: Directory): FileTree = directory.dir("$hostTarget/build/libs").asFileTree.matching {
    include("*.jar")
    exclude("*-javadoc.jar", "*-sources.jar")
  }

  fun registerAndroid(ndk: Provider<Directory>, minSdk: Int): List<TaskProvider<LinkAndroidJniTask>> =
    AndroidAbi.entries.map { abi ->
      val ghostty = setup.ghostty(name = "Android${abi.name}", zigTarget = "${abi.zigTarget}.$minSdk", ndk = ndk)
      project.tasks.register<LinkAndroidJniTask>("linkAndroidJni${abi.name}") {
        this.abi.set(abi)
        this.minSdk.set(minSdk)
        ndkVersion.set(ndk.map { it.asFile.name })
        ndkDirectory.set(ndk)
        operatingSystem.set(setup.osName)
        architecture.set(setup.osArch)
        sourceDirectory.set(setup.sources)
        ghosttyDirectory.set(ghostty.flatMap { it.outputDirectory })
        wuffsDirectory.set(setup.wuffs.flatMap { it.outputDirectory })
        outputDirectory.set(project.layout.buildDirectory.dir("natives/android/${abi.name}"))
      }
    }
}
