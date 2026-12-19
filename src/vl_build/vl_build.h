#ifndef VL_BUILD_H
#define VL_BUILD_H

/*
file: vl_build.h
date: 13 Dec. 2026
author: Víctor López Cortés
version: 1.5.8
licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
*/

#if !defined(_WIN32) && !defined(_GNU_SOURCE)
# define _GNU_SOURCE
#endif

// Huge TODO: Try to do this without stdlib.h?
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <stdio.h>
#include <errno.h>

#if defined(_WIN32)
# if !defined(_CRT_SECURE_NO_WARNINGS)
#  define _CRT_SECURE_NO_WARNINGS
# endif
#include <direct.h>
#include <io.h>
#else

#include <sys/types.h>
#include <sys/wait.h>
#endif

#ifndef VL_realloc
# define VL_realloc realloc
#endif
#ifndef VL_free
# define VL_free free
#endif

// Initial capacity of a dynamic array
#ifndef VL_DA_INIT_CAP
# define VL_DA_INIT_CAP 256
#endif

#if defined(_WIN32)
# define VL_EXE_EXTENSION ".exe"
# define VL_DLL_EXTENSION ".dll"
#else
# define VL_EXE_EXTENSION
# if defined(__APPLE__) && defined(__MACH__)
#  define VL_DLL_EXTENSION ".dynlib"
# else
#  define VL_DLL_EXTENSION ".so"
# endif
#endif

#if defined(_MSC_VER)
# define VL_OBJ_EXT ".obj"
#else
# define VL_OBJ_EXT ".o"
#endif

#ifndef VL_CMAKE_MSVC_GENERATOR
# define VL_CMAKE_MSVC_GENERATOR "Visual Studio 17 2022"
#endif

#ifndef VL_CMAKE_MINGW_GENERATOR
# define VL_CMAKE_MINGW_GENERATOR "MinGW Makefiles"
#endif

#ifndef VL_CMAKE_MSYS_GENERATOR
# define VL_CMAKE_MSYS_GENERATOR "MSYS Makefiles"
#endif

#ifndef VL_CMAKE_UNIX_GENERATOR
# define VL_CMAKE_UNIX_GENERATOR "Unix Makefiles"
#endif

#ifndef VL_CMAKE_GCC_GENERATOR
# if defined(_WIN32)
#  define VL_CMAKE_GCC_GENERATOR VL_CMAKE_MINGW_GENERATOR
# else
#  define VL_CMAKE_GCC_GENERATOR VL_CMAKE_UNIX_GENERATOR
# endif
#endif

#ifndef VL_CMAKE_CLANG_GENERATOR
# if defined(_WIN32)
#  define VL_CMAKE_CLANG_GENERATOR VL_CMAKE_MINGW_GENERATOR
# else
#  define VL_CMAKE_CLANG_GENERATOR VL_CMAKE_UNIX_GENERATOR
# endif
#endif

#ifndef PRINT_TIME_Fmt
# define PRINT_TIME_Fmt U64_Fmt"mins %02usecs %03u.%03u%03ums"
#endif

#ifndef PRINT_TIME_Arg
# define PRINT_TIME_Arg(time) (time/60000000000), (uint32_t)((time/1000000000)%60), \
    (uint32_t)((time/1000000)%1000), (uint32_t)((time/1000)%1000), (uint32_t)(time%1000)
#endif

/* Returns a struct initializer with items in the first element and count in the second */
#define VL_GetSlice(type, ...) \
    {(type[]){__VA_ARGS__}, sizeof((type[]){__VA_ARGS__})/sizeof(type)}
/* Returns a dynamic array initializer with items in the first element, count in the second and capacity at 0 in the third */
#define VL_GetDaSlice(type, ...) \
    {.items = (type[]){__VA_ARGS__}, \
     .count = sizeof((type[]){__VA_ARGS__})/sizeof(type), \
     .capacity = 0}

#define VL_GetStrSlice(...) VL_GetSlice(const char*, __VA_ARGS__)
#define VL_GetDaStrSlice(...) VL_GetDaSlice(const char*, __VA_ARGS__)

#ifdef __cplusplus
# define VL_DECLTYPE_CAST(T) (decltype(T))
#else
# define VL_DECLTYPE_CAST(T)
#endif

#if defined(__GNUC__) || defined(__clang__)
//   https://gcc.gnu.org/onlinedocs/gcc-4.7.2/gcc/Function-Attributes.html
# ifdef __MINGW_PRINTF_FORMAT
#  define VL_PRINTF_FORMAT(STRING_INDEX, FIRST_TO_CHECK) __attribute__ ((format (__MINGW_PRINTF_FORMAT, STRING_INDEX, FIRST_TO_CHECK)))
# else
#  define VL_PRINTF_FORMAT(STRING_INDEX, FIRST_TO_CHECK) __attribute__ ((format (printf, STRING_INDEX, FIRST_TO_CHECK)))
# endif // __MINGW_PRINTF_FORMAT
#else
// MSVC can't do this iirc
# define VL_PRINTF_FORMAT(STRING_INDEX, FIRST_TO_CHECK)
#endif

#if defined(_WIN32) && defined(_MSC_VER)
# define VL_CC_DEBUG_INFO "-Zi"
#else
# define VL_CC_DEBUG_INFO "-g"
#endif

#if defined(_WIN32)
# if defined(_MSC_VER)
#  define VL_DEFAULT_REBUILD_URSELF(bin_path, src_path) "cl.exe", "-nologo", "-FC", "-GR-", "-EHa", temp_sprintf("/Fe:%s", bin_path), src_path, "-W4", "-D_CRT_SECURE_NO_WARNINGS"
# elif defined(__GNUC__) || defined(__GNUG__)
#  if defined(__cplusplus)
#   define VL_DEFAULT_REBUILD_URSELF(bin_path, src_path) "gcc", "-x", "c++", "-o", bin_path, src_path, "-Wall", "-Wextra"
#  else
#   define VL_DEFAULT_REBUILD_URSELF(bin_path, src_path) "gcc", "-x", "c", "-o", bin_path, src_path, "-Wall", "-Wextra"
#  endif
# elif defined(__clang__)
#  if defined(__cplusplus)
#   define VL_DEFAULT_REBUILD_URSELF(bin_path, src_path) "clang", "-x", "c++", "-o", bin_path, src_path, "-Wall", "-Wextra"
#  else
#   define VL_DEFAULT_REBUILD_URSELF(bin_path, src_path) "clang", "-x", "c", "-o", bin_path, src_path, "-Wall", "-Wextra"
#  endif
# elif defined(__TINYC__)
#  define VL_DEFAULT_REBUILD_URSELF(bin_path, src_path) "tcc", "-o", bin_path, src_path, "-Wall", "-Wextra"
# endif
#else
// not windows
# if defined(__cplusplus)
#  define VL_DEFAULT_REBUILD_URSELF(bin_path, src_path) "cc", "-x", "c++", "-o", bin_path, src_path, "-Wall", "-Wextra"
# else
#  define VL_DEFAULT_REBUILD_URSELF(bin_path, src_path) "cc", "-x", "c", "-o", bin_path, src_path, "-Wall", "-Wextra"
# endif
#endif

#ifndef VL_REBUILD_URSELF
// In case you just want to add something in, like a "-D" which works on every compiler the same
# define VL_REBUILD_URSELF(bin_path, src_path) VL_DEFAULT_REBUILD_URSELF(bin_path, src_path)
#endif

typedef enum {
    VL_ECHO,
    VL_INFO,
    VL_WARNING,
    VL_ERROR,
    VL_QUIET = 8, // in case you want to put something before
} vl_log_level;

// 0 is default so if none is chosen, use the current compiler
typedef enum {
#if COMPILER_GCC
    CCompiler_GCC = 0,
    CCompiler_Clang,
    CCompiler_MSVC,
    CCompiler_TCC,
#elif COMPILER_CLANG
    CCompiler_Clang = 0,
    CCompiler_GCC,
    CCompiler_MSVC,
    CCompiler_TCC,
#elif COMPILER_CL
    CCompiler_MSVC = 0,
    CCompiler_Clang,
    CCompiler_GCC,
    CCompiler_TCC,
#elif COMPILER_TCC
    CCompiler_TCC = 0,
    CCompiler_Clang,
    CCompiler_MSVC,
    CCompiler_GCC,
#endif
} vl_c_compiler;

typedef enum {
    Compile_Executable = 0,
    Compile_Object,
    Compile_DynamicLibrary,
    Compile_StaticLibrary,
} vl_compile_type;

typedef enum {
    Optimize_Nothing = 0,
    Optimize_Speed = 1, /* -O3 for gcc, clang, -O2 for msvc */
    Optimize_Size = 2, /* -Os for gcc, clang, msvc */
} vl_optimization_option;

typedef enum {
    VL_INSTALL_MODE_RELEASE,
    VL_INSTALL_MODE_RELEASE_WITH_DEBUG,
    VL_INSTALL_MODE_DEBUG,
} vl_install_mode;

typedef struct {
    const char **items;
    size_t count;
    size_t capacity;
} vl_file_paths;

typedef struct {
    char *items;
    size_t count;
    size_t capacity;
} string_builder;

typedef struct {
    vl_proc *items;
    size_t count;
    size_t capacity;
} vl_procs;

typedef struct {
    const char **items;
    size_t count;
    size_t capacity;
#if defined(_WIN32)
    // to know if you specified /link at some point
    bool msvc_linkflags;
#endif
} vl_cmd;

typedef struct {
    vl_c_compiler cc;
    vl_compile_type type;
    vl_optimization_option optimize;

    bool debug; /* Adds "-g", "-Zi" or nothing */
    bool incremental; /* only for msvc */
    bool gcSections; /* adds "-Wl,--gc-sections", "-opt:ref" or nothing */
    bool warnings; /* adds "-Wall -Wextra", "-W4" or nothing */
    bool warningsAsErrors; /* adds "-Werror", "-WX" or nothing */
    vl_file_paths sourceFiles;
    const char *output;
    const char *outputDir;
    vl_file_paths includePaths;
    vl_file_paths extraCompilerFlags;

    /* One of these will get chosen, use for disabling specific warnings, etc. */
    vl_file_paths extraMsvcFlags; /* msvc specific flags */
    vl_file_paths extraGccClangFlags; /* common gcc/clang/tcc flags */
    vl_file_paths extraGccFlags; /* gcc specific flags */
    vl_file_paths extraClangFlags; /* clang specific flags */

    vl_file_paths libPaths;
    vl_file_paths libs;
} vl_compile_ctx;

typedef struct {
    vl_c_compiler cc;
    vl_install_mode mode;
    const char *installDir; // if not specified, won't do `cmake --install`
    vl_file_paths libs;
    vl_file_paths extraCompilerFlags;
} vl_install_info;

struct VL_CopyDirectoryRecursively_opts {
    const char *src;
    const char *dst;
    const char *ext;
};

typedef struct {
    vl_cmd *cmd;
    // Run the command asynchronously appending its vl_proc to the provided vl_procs array
    vl_procs *async;
    // Maximum processes in the .async list.
    size_t maxProcs;
    // redirect to file. 'NUL' and '/dev/null' will work on both windows and linux
    const char *stdinPath;
    const char *stdoutPath;
    const char *stderrPath;
} vl_cmd_opts;

struct compiler_info_opts {
    vl_cmd *cmd;
    vl_c_compiler cc;
};

extern vl_log_level VL_MinimalLogLevel;

VLIBPROC void VL_Log(vl_log_level lvl, const char *fmt, ...) VL_PRINTF_FORMAT(2, 3);

VLIBPROC bool MkdirIfNotExist(const char *path);
VLIBPROC bool VL_CopyFile(const char *src, const char *dst);
#ifdef __cplusplus
/* CopyDirectoryRecursively(src, dst, ext) or (src) or (src, dst) */
#define VL_CopyDirectoryRecursively(src_path, ...) \
    VL_CopyDirectoryRecursively_Opt(VL_CopyDirectoryRecursively_opts{(src_path, __VA_ARGS__)})
#else
#define VL_CopyDirectoryRecursively(src_path, ...) \
    VL_CopyDirectoryRecursively_Opt((struct VL_CopyDirectoryRecursively_opts){.src = (src_path), __VA_ARGS__})
#endif
VLIBPROC bool VL_CopyDirectoryRecursively_Impl(const char *src_path, const char *dst_path, const char *ext);
VLIBPROC bool VL_CopyDirectoryRecursively_Opt(struct VL_CopyDirectoryRecursively_opts opt);
VLIBPROC bool VL_ReadDirectoryFilesRecursively(const char *parent, vl_file_paths *children);
VLIBPROC bool VL_ReadEntireDir(const char *parent, vl_file_paths *children);

VLIBPROC bool SbReadEntireFile(const char *path, string_builder *sb);
// Does not append null terminator to sb
VLIBPROC int SbAppendf(string_builder *sb, const char *fmt, ...) VL_PRINTF_FORMAT(2, 3);
VLIBPROC bool SbPadAlign(string_builder *sb, size_t size);

// Wait until the process has finished
VLIBPROC bool VL_ProcWait(vl_proc proc);

// Pretty hard to understand, so it's marked as private
VLIBPROC int VL__ProcWaitAsync(vl_proc proc, int ms);

// Wait until all the processes have finished
VLIBPROC bool VL_ProcsWait(vl_procs procs);

// Wait until all the processes have finished and empty the procs array.
VLIBPROC bool VL_ProcsFlush(vl_procs *procs);

// Render a string representation of a command into a string builder. Keep in mind the the
// string builder is not NULL-terminated by default. Use SbAppendNull if you plan to
// use it as a C string.
VLIBPROC void VL_CmdRender(vl_cmd cmd, string_builder *render);

VLIBPROC bool CmdRun_Opt(vl_cmd_opts opt);

VLIBPROC int VL_GetCountProcs(void);

VLIBPROC vl_proc VL_CmdStartProcess(vl_cmd cmd, vl_fd *fdin, vl_fd *fdout, vl_fd *fderr, bool render);

VLIBPROC char *temp_sprintf(const char *fmt, ...) VL_PRINTF_FORMAT(1, 2);

// Given any path returns the last part of that path.
// "/path/to/a/file.c" -> "file.c"; "/path/to/a/directory" -> "directory"
VLIBPROC const char *VL_PathName(const char *path);

// same as VL_MoveFile
#define VL_Rename(old, New) VL_MoveFile(old, New)

// Changes the filename of `old` to `New`
VLIBPROC bool VL_MoveFile(const char *old, const char *New);

VLIBPROC const char *VL_temp_GetCurrentDir(void);
VLIBPROC bool VL_SetCurrentDir(const char *path);
// Returns you the directory part of the path allocated on the temporary storage.
VLIBPROC char *VL_temp_DirName(const char *path);
VLIBPROC char *VL_temp_FileName(const char *path);
VLIBPROC char *VL_temp_FileExt(const char *path);
VLIBPROC char *VL_temp_RunningExecutablePath(void);

// Only checks the filetime of all the input files vs output file
#define VL_NeedsRebuild(out, in, ...) VL_NeedsRebuild_Impl(out, ((const char*[]){in, __VA_ARGS__}), sizeof((const char*[]){in, __VA_ARGS__})/sizeof(const char*))
VLIBPROC int VL_NeedsRebuild_Impl(const char *output_path, const char **input_paths, size_t input_paths_count);

VLIBPROC void VL_cc_Opt(struct compiler_info_opts opt);
#define VL_cc(Cmd, ...) VL_cc_Opt((struct compiler_info_opts){.cmd = (Cmd), __VA_ARGS__})

VLIBPROC void VL_ccWarnings_Opt(struct compiler_info_opts opt);
#define VL_ccWarnings(Cmd, ...) VL_ccWarnings_Opt((struct compiler_info_opts){.cmd = (Cmd), __VA_ARGS__})

VLIBPROC void VL_ccWarningsAsErrors_Opt(struct compiler_info_opts opt);
#define VL_ccWarningsAsErrors(Cmd, ...) VL_ccWarningsAsErrors_Opt((struct compiler_info_opts){.cmd = (Cmd), __VA_ARGS__})

VLIBPROC void VL_ccOutput_Opt(struct compiler_info_opts opt, const char *output);
#define VL_ccOutput(Cmd, out, ...) VL_ccOutput_Opt((struct compiler_info_opts){.cmd = (Cmd), __VA_ARGS__}, out)

VLIBPROC void VL_ccDebug_Opt(struct compiler_info_opts opt);
#define VL_ccDebug(Cmd, ...) VL_ccDebug_Opt((struct compiler_info_opts){.cmd = (Cmd), __VA_ARGS__})

VLIBPROC void VL_ccLib_Opt(struct compiler_info_opts opt, const char *lib);
#define VL_ccLib(Cmd, lib, ...) VL_ccLib_Opt((struct compiler_info_opts){.cmd = (Cmd), __VA_ARGS__}, lib)

VLIBPROC void VL_ccIncludepath_Opt(struct compiler_info_opts opt, const char *includepath);
#define VL_ccIncludePath(Cmd, includepath, ...) VL_ccLibpath_Opt((struct compiler_info_opts){.cmd = (Cmd), __VA_ARGS__}, includepath)

VLIBPROC void VL_ccLibpath_Opt(struct compiler_info_opts opt, const char *libpath);
#define VL_ccLibpath(Cmd, libpath, ...) VL_ccLibpath_Opt((struct compiler_info_opts){.cmd = (Cmd), __VA_ARGS__}, libpath)

/* Example usage:
```c
vl_cmd cmd = {0};
vl_compile_ctx ctx = {
    .debug = true,
    .warnings = true,
    .sourceFiles = VL_GetDaStrSlice("main.c"),
    .output = "example", // extension is added in VL_CCompile()
};
// default output is executable
if(!VL_CCompile(&cmd, &ctx)) {
    fprintf(stderr, "Failed to compile main.c\n");
}
```
 */
VLIBPROC bool VL_CCompile_Opt(vl_compile_ctx *ctx, vl_cmd_opts opt);
#define VL_CCompile(Cmd, ctx, ...) \
    VL_CCompile_Opt((ctx), (vl_cmd_opts){.cmd = (Cmd), __VA_ARGS__})

// Checks the filetime of all input files and all files #included by them
VLIBPROC int VL_Needs_C_Rebuild(vl_cmd *cmd, vl_compile_ctx *ctx);

/* Used internally in VL_CCompile */
VLIBPROC char *VL_GetFilePathFromCompileCtx(vl_compile_ctx *ctx);

/* Dependencies:
· git: used to clone SDL repo
> On linux - make sure you have installed: https://wiki.libsdl.org/SDL3/README-linux#build-dependencies
> On windows - cmake: used to build & install SDL

> Directory structure made by this function:
 dynamic_libs
 include
 └───SDL3
 lib
 vendor
 ├───SDL
 ├───SDL-build-clang
 ├───SDL-build-gcc
 └───SDL-build-msvc
 *depending on what compiler was chosen it will use vendor/SDL-build-[clang|gcc|msvc]

Usage:
```c
vl_cmd cmd = {0};
vl_install_info sdlInfo = {
    .mode = VL_INSTALL_MODE_RELEASE, // default to RELEASE
    .cc = CCompiler_MSVC, // default to current compiler
};
if(!Install_SDL3(&cmd, &sdlInfo)) {
    VL_Log(VL_ERROR, "Could not install SDL3");
    return -1;
}

vl_compile_ctx ctx = {
    .cc = CCompiler_MSVC,
    .debug = true,
    .warnings = true,
    .sourceFiles = VL_GetDaStrSlice("main.c"),
    .output = "example",
    .includePaths = VL_GetDaStrSlice("include"),
    .extraCompilerFlags = sdlInfo.extraCompilerFlags, // used for rpath
    .libs = sdlInfo.libs,
    .libPaths = VL_GetDaStrSlice("lib"),
};
if(!VL_CCompile(&cmd, &ctx)) {
    VL_Log(VL_ERROR, "Failed to compile main.c");
    return -1;
}

VL_InstallInfoFree(sdlInfo); // remember to free!
```
**/
bool Install_SDL3(vl_cmd *cmd, vl_install_info *info);

VLIBPROC void VL__GoRebuildUrself(int argc, char **argv, const char **src_paths, size_t path_count);

#ifdef __cplusplus
template<typename... Args>
static inline void VL_CppWrapper_GoRebuildUrself(int argc, char **argv, Args... sourceFiles)
{
    const char *src[] = { sourceFiles... };
    VL__GoRebuildUrself(argc, argv, src, sizeof(src)/sizeof(src[0]));
}
#define VL_GO_REBUILD_URSELF(argc, argv, ...) VL_CppWrapper_GoRebuildUrself(argc, argv, __FILE__, __VA_ARGS__)
#else
#define VL_GO_REBUILD_URSELF(argc, argv, ...) VL__GoRebuildUrself(argc, argv, ((const char*[]){__FILE__, __VA_ARGS__}), sizeof((const char*[]){__FILE__, __VA_ARGS__})/sizeof(const char*))
#endif

#if defined(_WIN32)
VLIBPROC char *Win32_ErrorMessage(uint32_t err);
#endif

#define DaReserve(da, ExpectedCapacity)                                                  \
    do {                                                                                 \
        if((ExpectedCapacity) > (da)->capacity) {                                        \
            if((da)->capacity == 0) {                                                    \
                VL_AssertMsg((da)->count == 0,                                           \
                  "Error: the dyn array has a count > 0 but a 0 capacity\n"              \
                  "A possible cause is VL_GetSlice. It should only be used when not resizing"); \
                (da)->capacity = VL_DA_INIT_CAP;                                         \
            }                                                                            \
            while((ExpectedCapacity) > (da)->capacity) {                                 \
                (da)->capacity *= 2;                                                     \
            }                                                                            \
            (da)->items = VL_DECLTYPE_CAST((da)->items)VL_realloc((da)->items, (da)->capacity * sizeof(*(da)->items)); \
            VL_Assert((da)->items != NULL && "Buy more RAM lol");                        \
        }                                                                                \
    } while(0)

#define DaAppendMany(da, NewItems, NewItemCount)                                        \
    do {                                                                                \
        DaReserve((da), (da)->count + (NewItemCount));                                  \
        memcpy((da)->items + (da)->count, (NewItems), (NewItemCount)*sizeof(*(da)->items)); \
        (da)->count += (NewItemCount);                                                  \
    } while(0)

#define DaAppend(da, item)                   \
    do {                                     \
        DaReserve((da), (da)->count + 1);    \
        (da)->items[(da)->count++] = (item); \
    } while(0)

#define DaFree(da) VL_free((da).items)
#define DaRemoveUnordered(da, i)                     \
    do {                                             \
        size_t j = (i);                              \
        VL_Assert(j < (da)->count);                  \
        (da)->items[j] = (da)->items[--(da)->count]; \
    } while(0)

#define DaForeach(Type, it, da) for(Type *it = (da)->items; it < (da)->items + (da)->count; ++it)

#define SbAppendBuf(sb, buf, size) DaAppendMany(sb, buf, size)
// does not include null character
#define SbAppendCstr(sb, cstr) do { \
        const char *s = (cstr);     \
        size_t n##_##__LINE__ = strlen(s);   \
        DaAppendMany(sb, s, n##_##__LINE__); \
    } while (0)

#define SbAppendNull(sb) DaAppend(sb, 0)
#define SbFree(sb) VL_free((sb).items)

#ifdef __cplusplus
/* '/dev/null' on windows will be automatically changed to 'NUL' and vice versa */
#define CmdRun(Cmd, ...) CmdRun_Opt(vl_cmd_opts{(Cmd), __VA_ARGS__})

template<typename... Args>
static inline void VL_CppWrapper_CmdAppend(vl_cmd *cmd, Args... strs)
{
    const char *args[] = { strs... };
    DaAppendMany(cmd, args, sizeof(args)/sizeof(args[0]));
}
#define CmdAppend(cmd, ...) VL_CppWrapper_CmdAppend(cmd, __VA_ARGS__)
#else
/* '/dev/null' on windows will be automatically changed to 'NUL' and vice versa */
#define CmdRun(Cmd, ...) CmdRun_Opt((vl_cmd_opts){.cmd = (Cmd), __VA_ARGS__})

#define CmdAppend(cmd, ...) \
    DaAppendMany(cmd, \
                  ((const char*[]){__VA_ARGS__}), \
                  (sizeof((const char*[]){__VA_ARGS__})/sizeof(const char*)))
#endif

#define CmdExtend(cmd, other_cmd) \
    DaAppendMany(cmd, (other_cmd)->items, (other_cmd)->count)

#define CmdFree(cmd) VL_free(cmd.items)

#define VL_InstallInfoFree(info) DaFree(info.libs); DaFree(info.extraCompilerFlags)

#endif // VL_BUILD_H