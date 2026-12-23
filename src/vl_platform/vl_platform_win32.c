/*
file: vl_platform_win32.c
date: 12 Dec. 2026
author: Víctor López Cortés
version: 1.0
licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
*/

VLIBPROC char *Win32_ErrorMessage(uint32_t err)
{
    static char win32ErrMsg[VL_WIN32_ERR_MSG_SIZE] = {0};
    DWORD errMsgSize = FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL, err, LANG_USER_DEFAULT, win32ErrMsg,
                                      VL_WIN32_ERR_MSG_SIZE, NULL);

    if(errMsgSize == 0) {
        if(GetLastError() != ERROR_MR_MID_NOT_FOUND) {
            if(sprintf(win32ErrMsg, "Could not get error message for 0x%X", err) > 0) {
                return (char*)&win32ErrMsg;
            } else {
                return NULL;
            }
        } else {
            if(sprintf(win32ErrMsg, "Invalid Windows Error code (0x%X)", err) > 0) {
                return (char*)&win32ErrMsg;
            } else {
                return NULL;
            }
        }
    }

    while(errMsgSize > 1 && VL_isspace(win32ErrMsg[errMsgSize - 1])) {
        win32ErrMsg[--errMsgSize] = '\0';
    }

    return win32ErrMsg;
}

VLIBPROC bool VL_SetCurrentDir(const char *path)
{
    return (bool)SetCurrentDirectory(path);
}

VLIBPROC bool VL_FileExists(const char *path)
{
    return GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES;
}

VLIBPROC vl_fd VL_FopenForRead(const char *path)
{
    SECURITY_ATTRIBUTES attr = {0};
    attr.nLength = sizeof(SECURITY_ATTRIBUTES);
    attr.bInheritHandle = TRUE;

    vl_fd result = CreateFile(
        path,
        GENERIC_READ,
        0,
        &attr,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_READONLY,
        0
    );

    // check for VL_INVALID_FD
    return result;
}

VLIBPROC vl_fd VL_FopenForWrite(const char *path)
{
    if(ViewEq(ViewFromCstr(path), VIEW("/dev/null"))) path = "NUL";

    SECURITY_ATTRIBUTES attr = {0};
    attr.nLength = sizeof(SECURITY_ATTRIBUTES);
    attr.bInheritHandle = TRUE;

    vl_fd result = CreateFile(
        path,
        GENERIC_WRITE,
        0,
        &attr,
        CREATE_ALWAYS,
        FILE_ATTRIBUTE_NORMAL,
        0
    );

    return result;
}

VLIBPROC void VL_FileClose(vl_fd fd)
{
    CloseHandle(fd);
}

VLIBPROC bool VL_FileRead(vl_fd fd, void *bytes, uint32_t bytesSize, uint32_t *bytesRead)
{
    if(!bytesRead || bytesSize == 0) {
        return false;
    }

    uint32_t toRead = min(bytesSize, WIN32_MAX_FILE_READ_WRITE);
    long unsigned int readBytes;
    if(ReadFile(fd, bytes, toRead, &readBytes, 0)) {
        *bytesRead = (uint32_t)readBytes;
        if(readBytes == 0) {
            return false;
        }
    } else {
        *bytesRead = 0;
        return false;
    }
    return true;
}

VLIBPROC bool VL_Pipe(vl_fd *fdRead, vl_fd *fdWrite)
{
    VL_Assert(fdRead != 0);
    VL_Assert(fdWrite != 0);

    SECURITY_ATTRIBUTES attr = {
        .nLength = sizeof(SECURITY_ATTRIBUTES),
        .bInheritHandle = true,
    };
    return SUCCEEDED(CreatePipe(fdRead, fdWrite, &attr, 0));
}

VLIBPROC bool VL_PipeHasData(vl_fd read, bool *hasData)
{
    if(!read || !hasData) {
        return false;
    }

    long unsigned int bytes;
    if(!SUCCEEDED(PeekNamedPipe(read, 0, 0, 0, &bytes, 0))) {
        *hasData = false;
        return false;
    }
    *hasData = bytes > 0;
    return true;
}

VLIBPROC bool VL_GetLastWriteTime(const char *file, u64 *WriteTime)
{
    bool ok = false;

    WIN32_FILE_ATTRIBUTE_DATA data;
    if(GetFileAttributesEx(file, GetFileExInfoStandard, &data) &&
        (uint64_t)data.nFileSizeHigh + (uint64_t)data.nFileSizeLow > 0)
    {
        *WriteTime = *(uint64_t*)&data.ftLastWriteTime;
        ok = true;
    }

    return ok;
}

VLIBPROC file_type VL_GetFileType(const char *path)
{
    DWORD attr = GetFileAttributesA(path);
    if(attr == INVALID_FILE_ATTRIBUTES) return VL_FILE_INVALID;
    if(attr & FILE_ATTRIBUTE_DIRECTORY) return VL_FILE_DIRECTORY;
    if(attr & FILE_ATTRIBUTE_REPARSE_POINT) return VL_FILE_SYMLINK;
    return VL_FILE_REGULAR;
}

extern struct vl_globalcontext VL_globalContext;

VLIBPROC u64 VL_GetNanos(void)
{
    VL_AssertMsg(VL_globalContext.performanceFrequency != 0, "Error: You must call VL_Init() before calling VL_GetNanos()");

    LARGE_INTEGER time;
    QueryPerformanceCounter(&time);
    u64 secs = time.QuadPart / VL_globalContext.performanceFrequency;
    u64 nanos = (time.QuadPart % VL_globalContext.performanceFrequency) * 
        VL_NANOS_PER_SEC / VL_globalContext.performanceFrequency;
    return (VL_NANOS_PER_SEC * secs + nanos) - VL_globalContext.initTime;
}

vl_platform_error ReadFileChunk(vl_file_chunk *chunk, const char *file, uint32_t *chunkSize)
{
    VL_AssertMsg(chunk->Buffer && chunk->BufferSize, "Requires a valid buffer and a buffer size");

    if(!chunk->File) {
        chunk->File = CreateFileA(file, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);
        if(chunk->File == INVALID_HANDLE_VALUE) {
            DWORD winerror = GetLastError();
            switch(winerror) {
                case ERROR_INVALID_DRIVE: fallthrough;
                case ERROR_PATH_NOT_FOUND: fallthrough;
                case ERROR_FILE_NOT_FOUND: return VL_ERROR_FILE_NOT_FOUND;
                case ERROR_ACCESS_DENIED: return VL_ERROR_FILE_ACCESS_DENIED;

                default: return VL_ERROR_FILE_UNKNOWN;
            }
        }

        LARGE_INTEGER fileSize;
        if(GetFileSizeEx(chunk->File, &fileSize) == 0) {
            // NOTE: Shouldn't fail if CreateFile didn't fail
            return VL_ERROR_FILE_UNKNOWN;
        }

        chunk->RemainingFileSize = fileSize.QuadPart;
    } else if(chunk->RemainingFileSize == 0) {
        CloseHandle(chunk->File);
        chunk->File = 0;
        return VL_ERROR_FILE_EOF;
    }
    size_t outSize = VL_min(chunk->RemainingFileSize, (size_t)chunk->BufferSize);
    outSize = VL_min(outSize, WIN32_MAX_FILE_READ_WRITE);

    DWORD BytesRead;
    if(ReadFile(chunk->File, chunk->Buffer, (uint32_t)outSize, &BytesRead, 0) && (outSize == BytesRead))
    {
        *chunkSize = (uint32_t)outSize;
    } else {
        return VL_ERROR_FILE_UNKNOWN;
    }

    chunk->RemainingFileSize -= (uint32_t)outSize;
    return VL_ERROR_NO_ERROR;
}

VLIBPROC vl_platform_error ReadEntireFile(memory_arena *arena, const char *file, char **result, size_t *resultSize)
{
    VL_Assert(arena && file && result && resultSize);

    // TODO: Support for files greater than UINT32_MAX size (ReadFile only does max UINT32_MAX)

    HANDLE filehandle = CreateFileA(file, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);
    if(filehandle == INVALID_HANDLE_VALUE) {
        DWORD winerror = GetLastError();
        switch(winerror) {
            case ERROR_INVALID_DRIVE: fallthrough;
            case ERROR_PATH_NOT_FOUND: fallthrough;
            case ERROR_FILE_NOT_FOUND: return VL_ERROR_FILE_NOT_FOUND;
            case ERROR_ACCESS_DENIED: return VL_ERROR_FILE_ACCESS_DENIED;

            default: return VL_ERROR_FILE_UNKNOWN;
        }
    }

    LARGE_INTEGER fileSize;
    if(!GetFileSizeEx(filehandle, &fileSize)) {
        return VL_ERROR_FILE_UNKNOWN;
    }
    
    if(resultSize) *resultSize = fileSize.QuadPart;

    ArenaGetRemaining_opts getrem_opt;
    getrem_opt.Arena = arena;
    getrem_opt.Alignment = 1;
    if(ArenaGetRemaining_Opt(getrem_opt) < (size_t)fileSize.QuadPart) {
        return VL_ERROR_NO_MEM;
    }

    size_t arenaMark = arena->used;

    ArenaPushSize_opts pushsize_opt;
    pushsize_opt.Arena = arena;
    pushsize_opt.RequestSize = fileSize.QuadPart;
    pushsize_opt.Alignment = 1;
    *result = (char*)ArenaPushSize_Opt(pushsize_opt);

    uint32_t fileSizeUint32 = (uint32_t)fileSize.QuadPart;
    DWORD bytesRead;

    bool ok = ReadFile(filehandle, *result, fileSizeUint32, &bytesRead, 0) && (fileSize.QuadPart == bytesRead);
    if(!ok) {
        mem_zero(arena->base + arenaMark, arena->used - arenaMark);
        arena->used = arenaMark;
    }

    CloseHandle(filehandle);

    return ok ? VL_ERROR_NO_ERROR : VL_ERROR_FILE_UNKNOWN;
}

VLIBPROC vl_platform_error WriteEntireFile(const char *file, const void *data, size_t size)
{
    HANDLE fhandle = CreateFileA(file, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if(fhandle == INVALID_HANDLE_VALUE) {
        DWORD error = GetLastError();
        switch(error) {
            case ERROR_INVALID_DRIVE: fallthrough;
            case ERROR_PATH_NOT_FOUND: fallthrough;
            case ERROR_FILE_NOT_FOUND: return VL_ERROR_FILE_NOT_FOUND;
            case ERROR_ACCESS_DENIED: return VL_ERROR_FILE_ACCESS_DENIED;

            default: return VL_ERROR_FILE_UNKNOWN;
        }
    }

    uint8_t *fData = (uint8_t*)data;
    size_t bytesToWriteTotal = size;
    size_t bytesWrittenTotal = 0;
    DWORD bytesWritten = 0;
    while(bytesToWriteTotal > bytesWrittenTotal) {
        DWORD writeLength = (DWORD)VL_min(bytesToWriteTotal - bytesWrittenTotal, WIN32_MAX_FILE_READ_WRITE);
        if(!WriteFile(fhandle, fData, writeLength, &bytesWritten, 0)) {
            CloseHandle(fhandle);
            return VL_ERROR_FILE_UNKNOWN;
        }
        bytesWrittenTotal += (size_t)bytesWritten;
        fData += (size_t)bytesWritten;
    }

    CloseHandle(fhandle);
    return VL_ERROR_NO_ERROR;
}

VLIBPROC vl_platform_error VL_DeleteFile(const char *path)
{
    if(!DeleteFileA(path)) {
        DWORD error = GetLastError();
        switch(error) {
            case ERROR_FILE_NOT_FOUND: return VL_ERROR_FILE_NOT_FOUND;
            case ERROR_ACCESS_DENIED: return VL_ERROR_FILE_ACCESS_DENIED;
            default: return VL_ERROR_FILE_UNKNOWN;
        }
    }
    return VL_ERROR_NO_ERROR;
}
