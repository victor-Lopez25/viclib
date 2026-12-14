#ifndef VL_ARCHDETECT_H
#define VL_ARCHDETECT_H

/*
file: vl_archdetect.h
date: 12 Dec. 2026
author: Víctor López Cortés
version: 1.0
licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
*/

#if defined(_WIN32)
# define OS_WINDOWS 1
#endif

#if defined(__gnu_linux__)
# define OS_LINUX 1
#endif

#if defined(__APPLE__) && defined(__MACH__)
# define OS_MAC 1
#endif

#if defined(__clang__)
# define COMPILER_CLANG 1
#elif defined(__GNUC__) || defined(__GNUG__)
# define COMPILER_GCC 1
#elif defined(__TINYC__)
# define COMPILER_TCC 1
#elif defined(_MSC_VER)
# define COMPILER_CL 1
// msvc doesn't support riscv
# if defined(_M_AMD64)
#  define ARCH_X64 1
# elif defined(_M_IX86)
#  define ARCH_X86 1
# elif defined(_M_ARM64)
#  define ARCH_ARM64 1
# elif defined(_M_ARM)
#  define ARCH_ARM32 1
# else
#  error architecture not supported yet
# endif
#else
# error compiler not supported yet
#endif

#if defined(COMPILER_CLANG) || defined(COMPILER_GCC)
# if defined(__amd64__) || defined(__amd64) || defined(__x86_64__) || defined(__x86_64)
#  define ARCH_X64 1
# elif defined(i386) || defined(__i386) || defined(__i386__)
#  define ARCH_X86 1
# elif defined(__aarch64__)
#  define ARCH_ARM64 1
# elif defined(__arm__)
#  define ARCH_ARM32 1
# elif defined(__riscv)
#  if defined(__riscv32)
#   define ARCH_RISCV32 1
#  else
#   define ARCH_RISCV64 1
#  endif
# elif defined(__loongarch__)
#  if __loongarch_grlen == 64
#   define ARCH_LOONG64
#  else
#   define ARCH_LOONG32
#  endif
# else
#  error architecture not supported yet
# endif
#endif

#if defined(ARCH_X64) || defined(ARCH_RISCV64) || defined(ARCH_ARM64)
# define ARCH_64BIT 1
#elif defined(ARCH_X86) || defined(ARCH_RISCV32) || defined(ARCH_ARM32)
# define ARCH_32BIT 1
#endif

// zeroify
#if !defined(ARCH_32BIT)
#define ARCH_32BIT 0
#endif
#if !defined(ARCH_64BIT)
#define ARCH_64BIT 0
#endif
#if !defined(ARCH_X64)
#define ARCH_X64 0
#endif
#if !defined(ARCH_X86)
#define ARCH_X86 0
#endif
#if !defined(ARCH_ARM32)
#define ARCH_ARM32 0
#endif
#if !defined(ARCH_ARM64)
#define ARCH_ARM64 0
#endif
#if !defined(ARCH_RISCV32)
#define ARCH_RISCV32 0
#endif
#if !defined(ARCH_RISCV64)
#define ARCH_RISCV64 0
#endif
#if !defined(ARCH_LOONG32)
#define ARCH_LOONG32 0
#endif
#if !defined(ARCH_LOONG64)
#define ARCH_LOONG64 0
#endif

#if !defined(COMPILER_CL)
#define COMPILER_CL 0
#endif
#if !defined(COMPILER_GCC)
#define COMPILER_GCC 0
#endif
#if !defined(COMPILER_CLANG)
#define COMPILER_CLANG 0
#endif

#if !defined(OS_WINDOWS)
#define OS_WINDOWS 0
#endif
#if !defined(OS_LINUX)
#define OS_LINUX 0
#endif
#if !defined(OS_MAC)
#define OS_MAC 0
#endif

// names
#if ARCH_X86
# define ARCH_NAME "x86"
#elif ARCH_X64
# define ARCH_NAME "x64"
#elif ARCH_ARM64
# define ARCH_NAME "arm64"
#elif ARCH_ARM32
# define ARCH_NAME "arm32"
#elif ARCH_RISCV64
# define ARCH_NAME "rv64"
#elif ARCH_RISCV32
# define ARCH_NAME "rv32"
#elif ARCH_LOONG32
# define ARCH_NAME "la432"
#elif ARCH_LOONG64
# define ARCH_NAME "la464"
#else
# error no name for this architecture
#endif

#if COMPILER_CL
# define COMPILER_NAME "cl"
#elif COMPILER_CLANG
# define COMPILER_NAME "clang"
#elif COMPILER_GCC
# define COMPILER_NAME "gcc"
#else
# error no name for this compiler
#endif

#if OS_WINDOWS
# define OS_NAME "win32"
#elif OS_LINUX
# define OS_NAME "linux"
#elif OS_MAC
# define OS_NAME "macos"
#else
# define OS_NAME "no_os"
#endif

#endif // VL_ARCHDETECT_H