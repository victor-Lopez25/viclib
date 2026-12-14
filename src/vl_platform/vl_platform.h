#ifndef VL_PLATFORM_H
#define VL_PLATFORM_H

/*
file: vl_platform.h
date: 12 Dec. 2026
author: Víctor López Cortés
version: 1.0
licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
*/

#include <stdint.h>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

typedef HANDLE vl_proc;
# define VL_INVALID_PROC INVALID_HANDLE_VALUE

typedef HANDLE vl_fd;
# define VL_INVALID_FD INVALID_HANDLE_VALUE

#define WIN32_MAX_FILE_READ_WRITE 1<<30
#define VL_PATH_MAX MAX_PATH

// Base on https://stackoverflow.com/a/75644008
// > .NET Core uses 4096 * sizeof(WCHAR) buffer on stack for FormatMessageW call. And...thats it.
// >
// > https://github.com/dotnet/runtime/blob/3b63eb1346f1ddbc921374a5108d025662fb5ffd/src/coreclr/utilcode/posterror.cpp#L264-L265
#ifndef VL_WIN32_ERR_MSG_SIZE
#define VL_WIN32_ERR_MSG_SIZE (4 * 1024)
#endif // VL_WIN32_ERR_MSG_SIZE

#elif defined(__gnu_linux__) || defined(__APPLE__) && defined(__MACH__)

// NOTE: I think this works on all of unix (including macos)
typedef int vl_proc;
# define VL_INVALID_PROC (-1)
typedef int vl_fd;
# define VL_INVALID_FD (-1)

#define LINUX_MAX_FILE_READ_WRITE 1<<30
#define VL_PATH_MAX PATH_MAX

#else
#error Unsupported OS
#endif

VLIBPROC bool VL_SetCurrentDir(const char *path);
VLIBPROC bool VL_FileExists(const char *path);

#if !defined(_WIN32)
bool IsDebuggerPresent(void);
#else
VLIBPROC char *Win32_ErrorMessage(uint32_t err);
#endif

/* Open file for reading */
VLIBPROC vl_fd VL_FopenForRead(const char *path);

/* Open file for writing
 * '/dev/null' on windows will be automatically changed to 'NUL' and vice versa */
VLIBPROC vl_fd VL_FopenForWrite(const char *path);

/* Close file handle */
VLIBPROC void VL_FileClose(vl_fd fd);

/* Read maximum bytesSize from fd file, returns the amount of bytes read in bytesRead */
VLIBPROC bool VL_FileRead(vl_fd fd, void *bytes, uint32_t bytesSize, uint32_t *bytesRead);

// TODO: Errors on these
VLIBPROC bool VL_Pipe(vl_fd *fdRead, vl_fd *fdWrite);
VLIBPROC bool VL_PipeHasData(vl_fd read, bool *hasData);

typedef enum {
    VL_FILE_INVALID = -1,
    VL_FILE_REGULAR = 0,
    VL_FILE_DIRECTORY,
    VL_FILE_SYMLINK,
    VL_FILE_OTHER,
} file_type;
VLIBPROC bool VL_GetLastWriteTime(const char *file, uint64_t *WriteTime);
VLIBPROC file_type VL_GetFileType(const char *path);

#define VL_NANOS_PER_SEC 1000000000
// Gets nanoseconds since the time VL_Init() was called, 
// if it wasn't called, it will get nanoseconds since unspecified epoch
VLIBPROC uint64_t VL_GetNanos(void);

typedef struct {
#if defined(_WIN32)
    HANDLE File;
#elif OS_LINUX || OS_MAC
    int fd;
    bool didFirstIteration; // Need because fd could be 0 (stdin)
#endif
    uint32_t BufferSize;
    uint8_t *Buffer;
    size_t RemainingFileSize;
} vl_file_chunk;

typedef enum {
    VL_ERROR_NO_ERROR = 0,
    VL_ERROR_FILE_NOT_FOUND,
    VL_ERROR_FILE_ACCESS_DENIED,
    /* for unix's EOVERFLOW */
    VL_ERROR_FILE_TOO_BIG,
    /* unknown error when reading/writing file, try again */
    VL_ERROR_FILE_UNKNOWN,
    /* ReadFileChunk found EOF (no error) */
    VL_ERROR_FILE_EOF,
    /* not enough memory to store requested data */
    VL_ERROR_NO_MEM,
} vl_platform_error;

VLIBPROC vl_platform_error ReadFileChunk(vl_file_chunk *chunk, const char *file, uint32_t *chunkSize);
VLIBPROC vl_platform_error ReadEntireFile(memory_arena *arena, const char *file, char **result, size_t *resultSize);
VLIBPROC vl_platform_error WriteEntireFile(const char *file, const void *data, size_t size);
VLIBPROC vl_platform_error VL_DeleteFile(const char *path);

#endif // VL_PLATFORM_H