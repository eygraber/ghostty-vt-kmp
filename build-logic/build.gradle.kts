plugins {
  `kotlin-dsl`
}

dependencies {
  implementation(libs.buildscript.bouncycastle)

  testImplementation(kotlin("test"))
}

tasks.test {
  useJUnitPlatform()
}

gradlePlugin {
  plugins {
    register("desktopNatives") {
      id = "ghostty-vt.desktop-natives"
      implementationClass = "com.eygraber.ghostty.vt.natives.DesktopNativesPlugin"
    }
    register("libraryNatives") {
      id = "ghostty-vt.library-natives"
      implementationClass = "com.eygraber.ghostty.vt.natives.LibraryNativesPlugin"
    }
  }
}
