#ifndef GVT_JNI_MD_H
#define GVT_JNI_MD_H

/* The machine-dependent part of jni.h for each desktop target. The JDK of the build has it only for its own platform. */

/* The jni.h of JDK 25 has the same empty definition. No 64-bit Windows target has a calling convention to name. */
#define JNICALL

#ifdef _WIN32
#define JNIEXPORT __declspec(dllexport)
#define JNIIMPORT __declspec(dllimport)
typedef int jint;
typedef long long jlong;
#else
#define JNIEXPORT __attribute__((visibility("default")))
#define JNIIMPORT __attribute__((visibility("default")))
typedef int jint;
#ifdef _LP64
typedef long jlong;
#else
typedef long long jlong;
#endif
#endif

typedef signed char jbyte;

#endif
