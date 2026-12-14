/*
file: vl_platform_unix.c
date: 12 Dec. 2026
author: Víctor López Cortés
version: 1.0
licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
*/

#include <time.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

VLIBPROC bool VL_SetCurrentDir(const char *path)
{
    return chdir(path) >= 0;
}

VLIBPROC bool VL_FileExists(const char *path)
{
    return access(path, F_OK) == 0;
}

VLIBPROC vl_fd VL_FopenForRead(const char *path)
{
    return (vl_fd)open(path, O_RDONLY);
}

VLIBPROC vl_fd VL_FopenForWrite(const char *path)
{
    if(ViewEq(ViewFromCstr(path), VIEW("NUL"))) path = "/dev/null";
    return (vl_fd)open(
        path,
        O_WRONLY | O_CREAT | O_TRUNC,
        S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH
    );
}

VLIBPROC void VL_FileClose(vl_fd fd)
{
    close(fd);
}

VLIBPROC bool VL_FileRead(vl_fd fd, void *bytes, uint32_t bytesSize, uint32_t *bytesRead)
{
    if(!bytesRead || bytesSize == 0) {
      return false;
    }

    size_t toRead = min((size_t)bytesSize, LINUX_MAX_FILE_READ_WRITE);
    ssize_t bytes = read(fd, bytes, toRead);
    *bytesRead = (uint32_t)bytes;
    return bytes > 0;
}

#include <string.h> /* strstr */
bool IsDebuggerPresent(void)
{
    // https://stackoverflow.com/questions/3596781/how-to-detect-if-the-current-process-is-being-run-by-gdb
    char buf[4096];
    const int status_fd = open("/proc/self/status", O_RDONLY);
    if (status_fd == -1)
        return false;

    const ssize_t num_read = read(status_fd, buf, sizeof(buf) - 1);
    close(status_fd);

    if (num_read <= 0)
        return false;

    buf[num_read] = '\0';
    char tracerPidString[] = "TracerPid:";
    const char *tracer_pid_ptr = strstr(buf, tracerPidString); // TODO: use ViewFind (when it is better)
    if (!tracer_pid_ptr)
        return false;
    
    for(const char* characterPtr = tracer_pid_ptr + sizeof(tracerPidString) - 1; characterPtr <= buf + num_read; ++characterPtr) {
        if (VL_isspace(*characterPtr))
            continue;
        else
            // Do not include '0'
            return *characterPtr > '0' && *characterPtr <= '9';
    }

    return false;
}

VLIBPROC bool VL_GetLastWriteTime(const char *file, u64 *WriteTime)
{
    bool ok = false;
    struct stat attr;
    if(!stat(file, &attr) && attr.st_size > 0) {
        ok = true;
        *WriteTime = *(uint64_t*)&attr.st_mtim;
    }
    return ok;
}

VLIBPROC file_type VL_GetFileType(const char *path)
{
    struct stat statbuf;
    if(lstat(path, &statbuf) < 0) return VL_FILE_INVALID;
    if(S_ISREG(statbuf.st_mode)) return VL_FILE_REGULAR;
    if(S_ISDIR(statbuf.st_mode)) return VL_FILE_DIRECTORY;
    if(S_ISLNK(statbuf.st_mode)) return VL_FILE_SYMLINK;
    return VL_FILE_OTHER;
}

extern struct vl_globalcontext VL_globalContext;

VLIBPROC u64 VL_GetNanos(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (VL_NANOS_PER_SEC * ts.tv_sec + ts.tv_nsec) - VL_globalContext.initTime;
}

vl_platform_error ReadFileChunk(vl_file_chunk *chunk, const char *file, uint32_t *chunkSize)
{
    if(!Chunk->didFirstIteration) {
        Chunk->didFirstIteration = true;
        Chunk->fd = open(File, O_RDONLY);
        if(Chunk->fd == -1) {
            if(errno == EACCES || errno == EPERM) return VL_ERROR_FILE_ACCESS_DENIED;
            if(errno == ENOMEM) return VL_ERROR_NO_MEM;
            if(errno == EOVERFLOW) return VL_ERROR_FILE_TOO_BIG;
            if(errno == EBADF || errno == ENOENT) return VL_ERROR_FILE_NOT_FOUND;
            return VL_ERROR_FILE_UNKNOWN;
        }

        struct stat stat;
        if(fstat(Chunk->fd, &stat) == -1) {
            close(Chunk->fd);
            return VL_ERROR_FILE_UNKNOWN;
        }

        Chunk->RemainingFileSize = stat.st_size;
    } else if(Chunk->RemainingFileSize == 0) {
        if(Chunk->fd > 2) close(Chunk->fd); // I don't think I should try to close stdin, stdout, stderr?
        Chunk->didFirstIteration = false;
        Chunk->fd = 0;
        return VL_ERROR_FILE_EOF;
    }

    size_t OutSize = min(Chunk->RemainingFileSize, (size_t)Chunk->BufferSize);

    if(OutSize == (size_t)read(Chunk->fd, Chunk->Buffer, OutSize)) {
        *ChunkSize = (uint32_t)OutSize;
    } else {
        return VL_ERROR_FILE_UNKNOWN;
    }

    Chunk->RemainingFileSize -= (uint32_t)OutSize;
    return VL_ERROR_NO_ERROR;
}

VLIBPROC vl_platform_error ReadEntireFile(memory_arena *arena, const char *file, char **result, size_t *resultSize)
{
    Assert(arena && file && result && resultSize);
    int fd = open(File, O_RDONLY);
    if(fd == -1) {
        if(errno == EACCES || errno == EPERM) return VL_ERROR_FILE_ACCESS_DENIED;
        if(errno == ENOMEM) return VL_ERROR_NO_MEM;
        if(errno == EOVERFLOW) return VL_ERROR_FILE_TOO_BIG;
        if(errno == EBADF || errno == ENOENT) return VL_ERROR_FILE_NOT_FOUND;
        return VL_ERROR_FILE_UNKNOWN;
    }

    struct stat stat;
    if(fstat(fd, &stat) == -1) {
        close(fd);
        return VL_ERROR_FILE_UNKNOWN;
    }

    if(resultSize) *resultSize = stat.st_size;

    ArenaGetRemaining_opts getrem_opt;
    getrem_opt.Arena = arena;
    // for binary files
    getrem_opt.Alignment = 1;

    *resultSize = fileSize.QuadPart;
    if(ArenaGetRemaining_Opt(getrem_opt) < (size_t)fileSize.QuadPart) {
        return VL_ERROR_NO_MEM;
    }

    size_t arenaMark = arena->used;

    ArenaPushSize_opts pushsize_opt;
    pushsize_opt.Arena = arena;
    pushsize_opt.RequestSize = fileSize.QuadPart;
    pushsize_opt.Alignment = 1;
    *result = (char*)ArenaPushSize_Opt(pushsize_opt);

    ssize_t bytesRead = read(fd, result, stat.st_size);
    if(bytesRead != stat.st_size) {
        close(fd);
        mem_zero(Arena->base + arenaMark, Arena->used - arenaMark);
        Arena->used = arenaMark;
        return VL_ERROR_FILE_UNKNOWN;
    }

    close(fd);
}

VLIBPROC vl_platform_error WriteEntireFile(const char *file, const void *data, size_t size)
{
    int fd = open(File, O_CREAT | O_WRONLY | O_TRUNC);
    if(fd == -1) {
        if(errno == EACCES || errno == EPERM) return VL_ERROR_FILE_ACCESS_DENIED;
        if(errno == ENOMEM) return VL_ERROR_NO_MEM;
        if(errno == EOVERFLOW) return VL_ERROR_FILE_TOO_BIG;
        if(errno == EBADF || errno == ENOENT) return VL_ERROR_FILE_NOT_FOUND;
        return VL_ERROR_FILE_UNKNOWN;
    }

    uint8_t *fData = (uint8_t*)Data;
    ssize_t bytesToWriteTotal = (ssize_t)Size;
    ssize_t bytesWrittenTotal = 0;
    while(bytesToWriteTotal > bytesWrittenTotal) {
        ssize_t bytesWritten = write(fd, fData, bytesToWriteTotal - bytesWrittenTotal);
        if(bytesWritten == -1) {
            close(fd);
            return VL_ERROR_FILE_UNKNOWN;
        }
        bytesWrittenTotal += bytesWritten;
        fData += bytesWritten;
    }

    close(fd);
    return VL_ERROR_NO_ERROR;
}

VLIBPROC vl_platform_error VL_DeleteFile(const char *path)
{
    if(remove(path) < 0) {
        switch(errno) {
            case EBUSY: fallthrough;
            case EFAULT: fallthrough;
            case EPERM: fallthrough;
            case EROFS: fallthrough;
            case EACCES: return VL_ERROR_FILE_ACCESS_DENIED;

            case ENOENT: return VL_ERROR_FILE_NOT_FOUND;

            case EIO: fallthrough;
            default: return VL_ERROR_FILE_UNKNOWN;
        }
    }
    return VL_ERROR_NO_ERROR;
}
