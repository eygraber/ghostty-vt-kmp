import com.android.SdkConstants
import org.jetbrains.kotlin.gradle.ExperimentalKotlinGradlePluginApi
import org.jetbrains.kotlin.gradle.plugin.mpp.KotlinNativeTarget
import org.jetbrains.kotlin.gradle.tasks.CInteropProcess
import org.jetbrains.kotlin.konan.target.KonanTarget

plugins {
  id("com.android.lint")
  id("com.eygraber.conventions-kotlin-multiplatform")
  id("com.eygraber.conventions-android-kmp-library")
  id("com.eygraber.conventions-detekt2")
  id("com.eygraber.conventions-publish-maven-central")
  id("ghostty-vt.library-natives")
}

// CI builds the natives of each platform on one runner, and tests them on a runner of that platform.
val hostNatives: Any = when(val prebuilt = providers.gradleProperty("ghostty.vt.prebuiltNatives").orNull) {
  null -> project(":natives:${libraryNatives.hostTarget}")
  else -> files(libraryNatives.prebuiltJar(isolated.rootProject.projectDirectory.dir(prebuilt)))
}

kotlin {
  defaultKmpTargets(
    project = project,
    androidNamespace = "com.eygraber.ghostty.vt",
    applyDefaultHierarchy = false,
  )

  android {
    withDeviceTestBuilder {
      sourceSetTreeName = "test"
    }.configure {
      instrumentationRunner = "androidx.test.runner.AndroidJUnitRunner"

      managedDevices {
        localDevices {
          create("pixel2Api35") {
            device = "Pixel 2"
            apiLevel = 35
            testedAbi = "x86_64"
            systemImageSource = "aosp-atd"
          }
        }
      }
    }
  }

  @OptIn(ExperimentalKotlinGradlePluginApi::class)
  applyDefaultHierarchyTemplate {
    common {
      group("jvmCommon") {
        withCompilations { it.target.targetName == "android" }
        withJvm()
      }
    }
  }

  targets.withType<KotlinNativeTarget>().configureEach {
    val slice = when(konanTarget) {
      KonanTarget.IOS_ARM64 -> "ios-arm64"
      KonanTarget.IOS_SIMULATOR_ARM64 -> "ios-arm64-simulator"
      else -> error("libghostty-vt has no XCFramework slice for $konanTarget")
    }
    val sliceDirectory = libraryNatives.xcframework
      .flatMap { it.outputDirectory.locationOnly }
      .get()
      .dir("ghostty-vt.xcframework/$slice")
    val wuffsDirectory = libraryNatives.wuffs.flatMap { it.outputDirectory.locationOnly }.get()
    compilations.named("main") {
      cinterops.register("ghostty") {
        definitionFile.set(layout.projectDirectory.file("src/nativeInterop/cinterop/ghostty.def"))
        includeDirs(libraryNatives.sources, sliceDirectory.dir("Headers"), wuffsDirectory)
        extraOpts("-libraryPath", sliceDirectory.asFile.absolutePath)
      }
    }
  }

  sourceSets {
    commonTest.dependencies {
      implementation(libs.test.kotlin)
    }

    jvmTest.dependencies {
      implementation(libs.test.kotlin.junit)
      runtimeOnly(hostNatives)
    }

    named("androidDeviceTest").dependencies {
      implementation(libs.test.androidx.runner)
      implementation(libs.test.kotlin.junit)
    }
  }
}

val androidJni = libraryNatives.registerAndroid(
  ndk = androidComponents.sdkComponents.ndkDirectory,
  minSdk = libs.versions.android.sdk.min.get().toInt(),
)

androidComponents {
  onVariants { variant ->
    androidJni.forEach { library ->
      variant.sources.jniLibs?.addGeneratedSourceDirectory(library) { it.outputDirectory }
    }
  }
}

tasks.withType<CInteropProcess>().configureEach {
  dependsOn(libraryNatives.xcframework, libraryNatives.wuffs)
  inputs.dir(libraryNatives.sources).withPathSensitivity(PathSensitivity.RELATIVE)
}

// CI installs this version, because the Android Gradle plugin installs the NDK only for its own native builds.
tasks.register("printNdkVersion") {
  val version = SdkConstants.NDK_DEFAULT_VERSION
  doLast {
    println(version)
  }
}
