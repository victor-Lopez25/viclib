/*
file: vl_build.c
date: 13 Dec. 2026
author: Víctor López Cortés
version: 1.5.8
licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
*/

vl_log_level VL_MinimalLogLevel = VL_ECHO;

#if !defined(_WIN32)
#include <dirent.h>
#endif

#if defined(_WIN32)

struct dirent {
    char d_name[MAX_PATH+1];
};

typedef struct DIR DIR;

static DIR *opendir(const char *dirpath);
static struct dirent *readdir(DIR *dirp);
static int closedir(DIR *dirp);

#endif

VLIBPROC void VL_Log(vl_log_level lvl, const char *fmt, ...)
{
    // TODO: ability to specify VL_Log callback?

    if(lvl < VL_MinimalLogLevel) return;

    switch(lvl) {
        case VL_ECHO:
        case VL_INFO: {
            fprintf(stderr, "[INFO] ");
        } break;
        case VL_WARNING: {
            fprintf(stderr, "[WARNING] ");
        } break;
        case VL_ERROR: {
            fprintf(stderr, "[ERROR] ");
        } break;
        case VL_QUIET: return;
        default: VL_Assert(!"Unreachable");
    }

    va_list args;
    va_start(args, fmt);
    vfprintf(stderr, fmt, args);
    va_end(args);
    fprintf(stderr, "\n");
}

VLIBPROC bool MkdirIfNotExist(const char *path)
{
#if defined(_WIN32)
    int result = _mkdir(path);
#else
    int result = mkdir(path, 0755);
#endif
    if(result < 0) {
        if(errno == EEXIST) {
            VL_Log(VL_ECHO, "directory `%s` already exists", path);
            return true;
        }
        VL_Log(VL_ERROR, "could not create directory `%s`: %s", path, strerror(errno));
        return false;
    }

    VL_Log(VL_ECHO, "created directory `%s`", path);
    return true;
}

VLIBPROC bool VL_CopyFile(const char *src, const char *dst)
{
    VL_Log(VL_ECHO, "copying %s -> %s", src, dst);
#if defined(_WIN32)
    if(!CopyFile(src, dst, false)) {
        VL_Log(VL_ERROR, "Could not copy file: %s", Win32_ErrorMessage(GetLastError()));
        return false;
    }
    return true;
#else
    int src_fd = -1;
    int dst_fd = -1;
    size_t bufSize = 32*1024;
    size_t tempMark = temp_save();
    char *buf = (char*)VL_TempAlloc(bufSize, .Alignment = 1);

    VL_Assert(buf != NULL && "Buy more RAM lol!!");
    bool result = true;

    src_fd = open(src, O_RDONLY);
    if(src_fd < 0) {
        VL_Log(VL_ERROR, "Could not open file %s: %s", src, strerror(errno));
        VL_ReturnDefer(false);
    }

    struct stat src_stat;
    if(fstat(src_fd, &src_stat) < 0) {
        VL_Log(VL_ERROR, "Could not get mode of file %s: %s", src, strerror(errno));
        VL_ReturnDefer(false);
    }

    dst_fd = open(dst, O_CREAT | O_TRUNC | O_WRONLY, src_stat.st_mode);
    if(dst_fd < 0) {
        VL_Log(VL_ERROR, "Could not create file %s: %s", dst, strerror(errno));
        VL_ReturnDefer(false);
    }

    for(;;) {
        ssize_t n = read(src_fd, buf, bufSize);
        if(n == 0) break;
        if(n < 0) {
            VL_Log(VL_ERROR, "Could not read from file %s: %s", src, strerror(errno));
            VL_ReturnDefer(false);
        }
        char *buf2 = buf;
        while (n > 0) {
            ssize_t m = write(dst_fd, buf2, n);
            if(m < 0) {
                VL_Log(VL_ERROR, "Could not write to file %s: %s", dst, strerror(errno));
                VL_ReturnDefer(false);
            }
            n    -= m;
            buf2 += m;
        }
    }

defer:
    VL_TempRewind(tempMark);
    close(src_fd);
    close(dst_fd);
    return result;
#endif
}

VLIBPROC bool VL_CopyDirectoryRecursively_Impl(const char *src, const char *dst, const char *ext)
{
    bool result = true;
    vl_file_paths children = {0};
    string_builder srcSb = {0};
    string_builder dstSb = {0};
    size_t tempCheckpoint = VL_TempSave();

    file_type type = VL_GetFileType(src);
    if(type < 0) return false;

    switch(type) {
        case VL_FILE_DIRECTORY: {
            if(!MkdirIfNotExist(dst)) VL_ReturnDefer(false);
            if(!VL_ReadEntireDir(src, &children)) VL_ReturnDefer(false);

            for(size_t i = 0; i < children.count; i++) {
                if(!strcmp(children.items[i], ".")) continue;
                if(!strcmp(children.items[i], "..")) continue;

                srcSb.count = 0;
                SbAppendCstr(&srcSb, src);
                SbAppendCstr(&srcSb, "/");
                SbAppendCstr(&srcSb, children.items[i]);
                SbAppendNull(&srcSb);

                dstSb.count = 0;
                SbAppendCstr(&dstSb, dst);
                SbAppendCstr(&dstSb, "/");
                SbAppendCstr(&dstSb, children.items[i]);
                SbAppendNull(&dstSb);

                if(!VL_CopyDirectoryRecursively_Impl(srcSb.items, dstSb.items, ext)) {
                    VL_ReturnDefer(false);
                }
            }
        } break;

        case VL_FILE_REGULAR: {
            if(ViewEndsWith(ViewFromCstr(src), ViewFromCstr(ext)) && !VL_CopyFile(src, dst)) {
                VL_ReturnDefer(false);
            }
        } break;

        case VL_FILE_SYMLINK: {
            VL_Log(VL_WARNING, "TODO: Copying symlinks is not supported yet");
        } break;

        case VL_FILE_OTHER: {
            VL_Log(VL_ERROR, "Unsupported type of file %s", src);
            VL_ReturnDefer(false);
        } break;

        case VL_FILE_INVALID: {
            VL_Log(VL_ERROR, "Cannot copy file of invalid type %s", src);
            VL_ReturnDefer(false);
        } break;

        default: VL_Assert(!"Unreachable");
    }

defer:
    VL_TempRewind(tempCheckpoint);
    DaFree(srcSb);
    DaFree(dstSb);
    DaFree(children);
    return result;
}

VLIBPROC bool VL_CopyDirectoryRecursively_Opt(struct VL_CopyDirectoryRecursively_opts opt)
{
    VL_AssertMsg(opt.src != 0, "Invalid parameter: src directory is null");
    if(opt.dst == 0) opt.dst = ".";
    if(opt.ext == 0) opt.ext = "";

    VL_Log(VL_ECHO, "copying %s/*%s -> %s", opt.src, opt.ext, opt.dst);

    vl_log_level prevLogLevel = VL_MinimalLogLevel;
    VL_MinimalLogLevel = VL_INFO;
    bool ok = VL_CopyDirectoryRecursively_Impl(opt.src, opt.dst, opt.ext);
    VL_MinimalLogLevel = prevLogLevel;

    return ok;
}

VLIBPROC bool VL_ReadDirectoryFilesRecursively(const char *parent, vl_file_paths *children)
{
    bool result = true;

    vl_file_paths children_tmp = {0};
    string_builder src_sb = {0};

    file_type type = VL_GetFileType(parent);
    if(type < 0) return false;

    switch(type) {
        case VL_FILE_DIRECTORY: {
            if(!VL_ReadEntireDir(parent, &children_tmp)) VL_ReturnDefer(false);

            for(size_t i = 0; i < children_tmp.count; ++i) {
                if(strcmp(children_tmp.items[i], ".") == 0) continue;
                if(strcmp(children_tmp.items[i], "..") == 0) continue;

                src_sb.count = 0;
                SbAppendCstr(&src_sb, parent);
                SbAppendCstr(&src_sb, "/");
                SbAppendCstr(&src_sb, children_tmp.items[i]);
                SbAppendNull(&src_sb);

                if(!VL_ReadDirectoryFilesRecursively(src_sb.items, children)) {
                    VL_ReturnDefer(false);
                }
            }
        } break;

        case VL_FILE_REGULAR:
        case VL_FILE_SYMLINK: {
            DaAppend(children, VL_Temp_strdup(parent));
        } break;

        case VL_FILE_OTHER: {
            VL_Log(VL_ERROR, "Unsupported type of file %s", parent);
            VL_ReturnDefer(false);
        } break;

        case VL_FILE_INVALID: {
            VL_Log(VL_ERROR, "Could not read file of invalid type %s", parent);
            VL_ReturnDefer(false);
        } break;

        default: VL_Assert(!"unreachable");
    }

defer:
    DaFree(children_tmp);
    DaFree(src_sb);
    return result;
}

VLIBPROC bool VL_ReadEntireDir(const char *parent, vl_file_paths *children)
{
    bool result = true;
    DIR *dir = NULL;
    struct dirent *ent = NULL;

    dir = opendir(parent);
    if (dir == NULL) {
#ifdef _WIN32
        VL_Log(VL_ERROR, "Could not open directory %s: %s", parent, Win32_ErrorMessage(GetLastError()));
#else
        VL_Log(VL_ERROR, "Could not open directory %s: %s", parent, strerror(errno));
#endif // _WIN32
        VL_ReturnDefer(false);
    }

    errno = 0;
    ent = readdir(dir);
    while (ent != NULL) {
        const char *path = VL_Temp_strdup(ent->d_name);
        DaAppend(children, path);
        ent = readdir(dir);
    }

    if (errno != 0) {
#ifdef _WIN32
        VL_Log(VL_ERROR, "Could not read directory %s: %s", parent, Win32_ErrorMessage(GetLastError()));
#else
        VL_Log(VL_ERROR, "Could not read directory %s: %s", parent, strerror(errno));
#endif // _WIN32
        VL_ReturnDefer(false);
    }

defer:
    if (dir) closedir(dir);
    return result;
}

VLIBPROC bool SbReadEntireFile(const char *path, string_builder *sb)
{
    memory_arena inline_arena;
    inline_arena.size = sb->capacity;
    inline_arena.base = (uint8_t*)sb->items;
    inline_arena.used = sb->count;

    char *dummyRes;
    size_t resSize;
    vl_platform_error err =
        ReadEntireFile(&inline_arena, path, &dummyRes, &resSize);

    switch(err) {
        case VL_ERROR_NO_ERROR: {
            sb->count += resSize;
            return true;
        } break;

        case VL_ERROR_FILE_ACCESS_DENIED: {
            VL_Log(VL_ERROR, "Could not read file '%s': Access denied", path);
            return false;
        } break;
        
        case VL_ERROR_FILE_NOT_FOUND: {
            VL_Log(VL_ERROR, "Could not read file '%s': Not found", path);
            return false;
        } break;
        
        case VL_ERROR_FILE_TOO_BIG: {
            VL_Log(VL_ERROR, "Could not read file '%s': Too big", path);
            return false;
        } break;
        
        case VL_ERROR_NO_MEM: {
            size_t newSize = sb->count + resSize;
            DaReserve(sb, newSize);

            inline_arena.base = (uint8_t*)sb->items;
            inline_arena.size = sb->capacity;
            err = ReadEntireFile(&inline_arena, path, &dummyRes, &resSize);
            if(err == VL_ERROR_NO_ERROR) {
                sb->count += resSize;
            }
            return err == VL_ERROR_NO_ERROR;
        } break;

        default: {
            VL_Log(VL_ERROR, "Could not read file '%s': Unknown", path);
            return false;
        } break;
    }
}

VLIBPROC int SbAppendf(string_builder *sb, const char *fmt, ...)
{
    va_list args;

    va_start(args, fmt);
    int n = vsnprintf(NULL, 0, fmt, args);
    va_end(args);

    // NOTE: the new_capacity needs to be +1 because of the null terminator.
    // However, further below we increase sb->count by n, not n + 1.
    // This is because we don't want the sb to include the null terminator. The user can always Sbappend_null() if they want it
    DaReserve(sb, sb->count + n + 1);
    char *dest = sb->items + sb->count;
    va_start(args, fmt);
    vsnprintf(dest, n+1, fmt, args);
    va_end(args);

    sb->count += n;

    return n;
}

VLIBPROC bool SbPadAlign(string_builder *sb, size_t size)
{
    size_t rem = sb->count%size;
    if(rem == 0) return true;
    for(size_t i = 0; i < size - rem; ++i) {
        DaAppend(sb, 0);
    }
    return true;
}

VLIBPROC bool VL_ProcWait(vl_proc proc)
{
    // TODO: Move this function to platform layer ?
    if(proc == VL_INVALID_PROC) return false;

#ifdef _WIN32
    DWORD result = WaitForSingleObject(
                       proc,    // HANDLE hHandle,
                       INFINITE // DWORD  dwMilliseconds
                   );

    if(result == WAIT_FAILED) {
        VL_Log(VL_ERROR, "could not wait on child process: %s", Win32_ErrorMessage(GetLastError()));
        return false;
    }

    DWORD exit_status;
    if(!GetExitCodeProcess(proc, &exit_status)) {
        VL_Log(VL_ERROR, "could not get process exit code: %s", Win32_ErrorMessage(GetLastError()));
        return false;
    }

    if(exit_status != 0) {
        VL_Log(VL_ERROR, "command exited with exit code %lu", exit_status);
        return false;
    }

    CloseHandle(proc);

    return true;
#else
    for(;;) {
        int wstatus = 0;
        if(waitpid(proc, &wstatus, 0) < 0) {
            VL_Log(VL_ERROR, "could not wait on command (pid %d): %s", proc, strerror(errno));
            return false;
        }

        if(WIFEXITED(wstatus)) {
            int exit_status = WEXITSTATUS(wstatus);
            if(exit_status != 0) {
                VL_Log(VL_ERROR, "command exited with exit code %d", exit_status);
                return false;
            }

            break;
        }

        if(WIFSIGNALED(wstatus)) {
            VL_Log(VL_ERROR, "command process was terminated by signal %d", WTERMSIG(wstatus));
            return false;
        }
    }

    return true;
#endif
}

VLIBPROC int VL__ProcWaitAsync(vl_proc proc, int ms)
{
    if (proc == VL_INVALID_PROC) return false;

#ifdef _WIN32
    DWORD result = WaitForSingleObject(
                       proc,    // HANDLE hHandle,
                       ms       // DWORD  dwMilliseconds
                   );

    if(result == WAIT_TIMEOUT) {
        return 0;
    }

    if(result == WAIT_FAILED) {
        VL_Log(VL_ERROR, "could not wait on child process: %s", Win32_ErrorMessage(GetLastError()));
        return -1;
    }

    DWORD exit_status;
    if(!GetExitCodeProcess(proc, &exit_status)) {
        VL_Log(VL_ERROR, "could not get process exit code: %s", Win32_ErrorMessage(GetLastError()));
        return -1;
    }

    if(exit_status != 0) {
        VL_Log(VL_ERROR, "command exited with exit code %lu", exit_status);
        return -1;
    }

    CloseHandle(proc);

    return 1;
#else
    long ns = ms*1000*1000;
    struct timespec duration = {
        .tv_sec = ns/(1000*1000*1000),
        .tv_nsec = ns%(1000*1000*1000),
    };

    int wstatus = 0;
    pid_t pid = waitpid(proc, &wstatus, WNOHANG);
    if(pid < 0) {
        VL_Log(VL_ERROR, "could not wait on command (pid %d): %s", proc, strerror(errno));
        return -1;
    }

    if(pid == 0) {
        nanosleep(&duration, NULL);
        return 0;
    }

    if(WIFEXITED(wstatus)) {
        int exit_status = WEXITSTATUS(wstatus);
        if(exit_status != 0) {
            VL_Log(VL_ERROR, "command exited with exit code %d", exit_status);
            return -1;
        }

        return 1;
    }

    if(WIFSIGNALED(wstatus)) {
        VL_Log(VL_ERROR, "command process was terminated by signal %d", WTERMSIG(wstatus));
        return -1;
    }

    nanosleep(&duration, NULL);
    return 0;
#endif
}

// Wait until all the processes have finished
VLIBPROC bool VL_ProcsWait(vl_procs procs)
{
    bool ok = true;
    for(size_t i = 0; i < procs.count; ++i) {
        ok = VL_ProcWait(procs.items[i]) && ok;
    }
    return ok;
}

// Wait until all the processes have finished and empty the procs array.
VLIBPROC bool VL_ProcsFlush(vl_procs *procs)
{
    bool ok = VL_ProcsWait(*procs);
    procs->count = 0;
    return ok;
}

VLIBPROC void VL_CmdRender(vl_cmd cmd, string_builder *render)
{
    for(size_t i = 0; i < cmd.count; ++i) {
        const char *arg = cmd.items[i];
        if(arg == NULL) break;
        if(i > 0) SbAppendCstr(render, " ");
        if(!strchr(arg, ' ')) {
            SbAppendCstr(render, arg);
        } else {
            DaAppend(render, '\'');
            SbAppendCstr(render, arg);
            DaAppend(render, '\'');
        }
    }
}

VLIBPROC bool CmdRun_Opt(vl_cmd_opts opt)
{
    bool result = true;
    vl_fd fdin = VL_INVALID_FD;
    vl_fd fdout = VL_INVALID_FD;
    vl_fd fderr = VL_INVALID_FD;
    vl_proc proc = VL_INVALID_PROC;
    vl_fd *optFdin = 0;
    vl_fd *optFdout = 0;
    vl_fd *optFderr = 0;

    size_t max_procs = opt.maxProcs > 0 ? opt.maxProcs : (size_t) VL_GetCountProcs() + 1;

    if(opt.async && max_procs > 0) {
        while(opt.async->count >= max_procs) {
            for(size_t i = 0; i < opt.async->count; ++i) {
                int ret = VL__ProcWaitAsync(opt.async->items[i], 1);
                if(ret < 0) VL_ReturnDefer(false);
                if(ret) {
                    DaRemoveUnordered(opt.async, i);
                    break;
                }
            }
        }
    }

    if(opt.stdinPath) {
        fdin = VL_FopenForRead(opt.stdinPath);
        if(fdin == VL_INVALID_FD) VL_ReturnDefer(false);
        optFdin = &fdin;
    }
    if(opt.stdoutPath) {
        fdout = VL_FopenForWrite(opt.stdoutPath);
        if(fdout == VL_INVALID_FD) VL_ReturnDefer(false);
        optFdout = &fdout;
    }
    if(opt.stderrPath) {
        fderr = VL_FopenForWrite(opt.stderrPath);
        if(fderr == VL_INVALID_FD) VL_ReturnDefer(false);
        optFderr = &fderr;
    }
    proc = VL_CmdStartProcess(*opt.cmd, optFdin, optFdout, optFderr, true);

    if(opt.async) {
        if(proc == VL_INVALID_PROC) VL_ReturnDefer(false);
        DaAppend(opt.async, proc);
    } else {
        if(!VL_ProcWait(proc)) VL_ReturnDefer(false);
    }

defer:
    if(optFdin)  VL_FileClose(*optFdin);
    if(optFdout) VL_FileClose(*optFdout);
    if(optFderr) VL_FileClose(*optFderr);
    opt.cmd->count = 0;
#if defined(_WIN32)
    opt.cmd->msvc_linkflags = 0;
#endif
    return result;
}

VLIBPROC int VL_GetCountProcs(void)
{
    static int count = 0;
    if(count != 0) return count;
#ifdef _WIN32
    SYSTEM_INFO siSysInfo;
    GetSystemInfo(&siSysInfo);
    count = siSysInfo.dwNumberOfProcessors;
#else
    count = sysconf(_SC_NPROCESSORS_ONLN);
#endif
    return count;
}

VLIBPROC char *temp_sprintf(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    int n = vsnprintf(NULL, 0, fmt, args);
    va_end(args);

    VL_Assert(n >= 0);
    char *result = (char*)ArenaPushSize(&arenaTemp, (size_t)(n + 1), .Alignment = 1);
    va_start(args, fmt);
    vsnprintf(result, n + 1, fmt, args);
    va_end(args);

    return result;
}

VLIBPROC const char *VL_PathName(const char *path)
{
#ifdef _WIN32
    const char *p1 = strrchr(path, '/');
    const char *p2 = strrchr(path, '\\');
    const char *p = (p1 > p2)? p1 : p2;  // NULL is ignored if the other search is successful
    return p ? p + 1 : path;
#else
    const char *p = strrchr(path, '/');
    return p ? p + 1 : path;
#endif // _WIN32
}

VLIBPROC bool VL_MoveFile(const char *old_path, const char *new_path)
{
    // TODO: Move this to platform layer ?
    VL_Log(VL_ECHO, "renaming %s -> %s", old_path, new_path);
#ifdef _WIN32
    if(!MoveFileEx(old_path, new_path, MOVEFILE_REPLACE_EXISTING)) {
        VL_Log(VL_ERROR, "could not rename %s to %s: %s", old_path, new_path, Win32_ErrorMessage(GetLastError()));
        return false;
    }
#else
    if(rename(old_path, new_path) < 0) {
        VL_Log(VL_ERROR, "could not rename %s to %s: %s", old_path, new_path, strerror(errno));
        return false;
    }
#endif // _WIN32
    return true;
}

VLIBPROC int VL_NeedsRebuild_Impl(const char *output_path, const char **input_paths, size_t input_paths_count)
{
    u64 outputFileTime;
    if(!VL_GetLastWriteTime(output_path, &outputFileTime)) return 1;

    for(size_t i = 0; i < input_paths_count; ++i) {
        const char *input_path = input_paths[i];
        u64 inputFileTime;
        if(!VL_GetLastWriteTime(input_path, &inputFileTime)) return -1;

        // NOTE: if even a single input_path is fresher than output_path that's 100% rebuild
        if(inputFileTime > outputFileTime) return 1;
    }

    return 0;
}

VLIBPROC char *VL_GetFilePathFromCompileCtx(vl_compile_ctx *ctx)
{
    char *output = temp_sprintf("%s/%s", ctx->outputDir, ctx->output);
    VL_AssertMsg(output || (ctx->type == Compile_Object),
        "Output path must be specified unless compiling for object file output");
#if defined(_WIN32)
    if(ctx->type == Compile_Executable) {
        output = temp_sprintf("%s.exe", output);
    }
#else
    if(ctx->type == Compile_Executable) {}
#endif
    else if(ctx->type == Compile_Object) {
        if(output) {
            if(ctx->cc == CCompiler_MSVC) {
                output = temp_sprintf("%s.obj", output);
            } else {
                output = temp_sprintf("%s.o", output);
            }
        }
    } else if(ctx->type == Compile_DynamicLibrary) {
        output = temp_sprintf("%s" VL_DLL_EXTENSION, output);
    } else if(ctx->type == Compile_StaticLibrary) {
        if(ctx->cc == CCompiler_MSVC) {
            output = temp_sprintf("%s.obj", output);
        } else {
            output = temp_sprintf("%s.o", output);
        }
    }
    return output;
}

VLIBPROC int VL_Needs_C_Rebuild(vl_cmd *cmd, vl_compile_ctx *ctx)
{
    view *includes;
    size_t callMemSize;
    size_t countIncludes = 0;
    view data, line;
#if COMPILER_GCC
    CmdAppend(cmd, "gcc", "-MM");
#elif COMPILER_CLANG
    CmdAppend(cmd, "clang", "-MM");
#elif COMPILER_CL
    CmdAppend(cmd, "cl", "/showIncludes", "/Zs", "/nologo");
#else
    // unimplemented
    return -1;
#endif

    size_t iniMark = VL_TempSave();

    const char *output = VL_GetFilePathFromCompileCtx(ctx);

    int needsRebuildSimple = VL_NeedsRebuild_Impl(output, ctx->sourceFiles.items, ctx->sourceFiles.count);
    if(needsRebuildSimple != 0) {
        VL_TempRewind(iniMark);
        return needsRebuildSimple;
    }

    DaAppendMany(cmd, ctx->sourceFiles.items, ctx->sourceFiles.count);
    struct compiler_info_opts info = {
        .cmd = cmd,
        .cc = ctx->cc,
    };
    for(size_t i = 0; i < ctx->includePaths.count; i++) {
        VL_ccIncludepath_Opt(info, ctx->includePaths.items[i]);
    }

    int result = 0;
    vl_fd read;
    vl_fd write;
    if(!VL_Pipe(&read, &write)) {
        VL_Log(VL_ERROR, "Could not create pipe for VL_Needs_C_Rebuild");
        VL_TempRewind(iniMark);
        return -1;
    }

    vl_proc proc = VL_CmdStartProcess(*cmd, 0, &write, 0, false);
    VL_FileClose(write);

    char *abuf = (char*)arenaTemp.base + arenaTemp.used;

    char buf[2048];
    for(;;) {
        uint32_t bytesRead;
        if(!VL_FileRead(read, buf, (uint32_t)sizeof(buf), &bytesRead)) {
            break;
        }

        if(arenaTemp.used + (size_t)bytesRead >= arenaTemp.size) {
            VL_Log(VL_ERROR, "No memory left in VL_Needs_C_Rebuild");
            VL_ReturnDefer(-1);
        }
        mem_copy_non_overlapping(arenaTemp.base + arenaTemp.used, buf, bytesRead);
        arenaTemp.used += bytesRead;
    }

    callMemSize = arenaTemp.used - iniMark;

#if defined(__GNUC__) || defined(__GNUG__) || defined(__clang__)
    // NOTE: Full format:
    // file1.o: file1.c <include list>
    // file2.o: file2.c <include list>
    // etc.
    data = ViewTrimRight(ViewFromParts(abuf, callMemSize));

    includes = (view*)(arenaTemp.base + arenaTemp.used + ArenaGetAlignmentOffset(&arenaTemp, sizeof(view)));

    line = ViewChopByLine(&data);
    for(; data.count > 0 || line.count > 0; line = ViewChopByLine(&data)) {
        // NOTE: "file.o: "
        ViewChopByView(&line, VIEW(": "));
        // NOTE: "file.c"
        ViewChopByDelim(&line, ' ');

        while(line.count > 0) {
            view inc = ViewChopByDelim(&line, ' ');
            if(inc.items[0] == '\\') {
                /* Skip '\n' and ' ' after '\n' */
                line = ViewChopByLine(&data);
                line.items++;
                line.count--;
                continue;
            }

            if(arenaTemp.used + sizeof(view) >= arenaTemp.size) {
                VL_Log(VL_ERROR, "No memory left in VL_Needs_C_Rebuild");
                VL_ReturnDefer(-1);
            }
            mem_copy_non_overlapping(includes + countIncludes, &inc, sizeof(view));
            arenaTemp.used += sizeof(view);

            countIncludes++;
        }
    }

#elif defined(_MSC_VER)
    data = ViewFromParts(abuf, callMemSize);
    //printf(VIEW_FMT, VIEW_ARG(data));

    includes = (view*)(arenaTemp.base + arenaTemp.used + ArenaGetAlignmentOffset(&arenaTemp, sizeof(view)));

    line = ViewChopByLine(&data);
    for(; data.count > 0 || line.count > 0; line = ViewChopByLine(&data)) {
        if(ViewChopStartsWith(&line, VIEW("Note: including file: "))) {
            if(arenaTemp.used + sizeof(view) >= arenaTemp.size) {
                VL_Log(VL_ERROR, "No memory left in VL_Needs_C_Rebuild");
                VL_ReturnDefer(-1);
            }
            // Remove spaces from the left showing include depth
            line = ViewTrimLeft(line);
            mem_copy_non_overlapping(includes + countIncludes, &line, sizeof(view));
            arenaTemp.used += sizeof(view);

            countIncludes++;
        } else {
            // NOTE: This is a source filename, maybe it's useful to handle this later
        }
    }
#endif

    uint64_t outputFileTime;
    if(!VL_GetLastWriteTime(output, &outputFileTime)) return 1;

    char path[VL_PATH_MAX+1];
    for(size_t i = 0; i < countIncludes; i++) {
        view inc = includes[i];
        if(inc.count > VL_PATH_MAX) {
            VL_Log(VL_WARNING, "Ignoring file '" VIEW_FMT "' because its path is longer than max path",
                   VIEW_ARG(inc));
            continue;
        }

        mem_copy_non_overlapping(path, inc.items, inc.count);
        path[inc.count] = '\0';

        u64 inputFileTime;
        if(!VL_GetLastWriteTime(path, &inputFileTime)) VL_ReturnDefer(-1);

        // NOTE: if even a single input_path is fresher than output_path that's 100% rebuild
        if(inputFileTime > outputFileTime) VL_ReturnDefer(1);
    }

defer:
    if(!VL_ProcWait(proc)) {
        VL_Log(VL_ERROR, "Could not wait for process to get includes");
        result = -1;
    }

    VL_FileClose(read);

    VL_TempRewind(iniMark);

    return result;
}

VLIBPROC const char *VL_temp_GetCurrentDir(void)
{
#ifdef _WIN32
    DWORD nBufferLength = GetCurrentDirectory(0, NULL);
    if (nBufferLength == 0) {
        VL_Log(VL_ERROR, "could not get current directory: %s", Win32_ErrorMessage(GetLastError()));
        return NULL;
    }

    char *buffer = (char*) VL_TempAlloc(nBufferLength, .Alignment = 1);
    if (GetCurrentDirectory(nBufferLength, buffer) == 0) {
        VL_Log(VL_ERROR, "could not get current directory: %s", Win32_ErrorMessage(GetLastError()));
        return NULL;
    }

    return buffer;
#else
    char *buffer = (char*) VL_TempAlloc(PATH_MAX, .Alignment = 1);
    if (getcwd(buffer, PATH_MAX) == NULL) {
        VL_Log(VL_ERROR, "could not get current directory: %s", strerror(errno));
        return NULL;
    }

    return buffer;
#endif // _WIN32
}

VLIBPROC char *VL_temp_DirName(const char *path)
{
#ifndef _WIN32
    // Stolen from the musl's implementation of dirname.
    // We are implementing our own one because libc vendors cannot agree on whether dirname(3)
    // modifies the path or not.
    if(!path || !*path) return VL_Temp_strndup(".", 1);
    size_t i = strlen(path) - 1;
    for(; path[i] == '/'; i--) if(!i) return VL_Temp_strndup("/", 1);
    for(; path[i] != '/'; i--) if(!i) return VL_Temp_strndup(".", 1);
    for(; path[i] == '/'; i--) if(!i) return VL_Temp_strndup("/", 1);
    return VL_Temp_strndup(path, i + 1);
#else
    if(!path) path = ""; // Treating NULL as empty.
    char *drive = (char*)VL_TempAlloc(_MAX_DRIVE, .Alignment = 1);
    char *dir   = (char*)VL_TempAlloc(_MAX_DIR, .Alignment = 1);
    // https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-2010/8e46eyt7(v=vs.100)
    errno_t ret = _splitpath_s(path, drive, _MAX_DRIVE, dir, _MAX_DIR, NULL, 0, NULL, 0);
    VL_Assert(ret == 0);
    return temp_sprintf("%s%s", drive, dir);
#endif // _WIN32
}

VLIBPROC char *VL_temp_FileName(const char *path)
{
#ifndef _WIN32
    // Stolen from the musl's implementation of dirname.
    // We are implementing our own one because libc vendors cannot agree on whether basename(3)
    // modifies the path or not.
    if(!path || !*path) return VL_Temp_strndup(".", 1);
    size_t i = strlen(path)-1;
    char *s = VL_Temp_strndup(path, i);
    for(; i&&s[i]=='/'; i--) s[i] = 0;
    for(; i&&s[i-1]!='/'; i--);
    return s+i;
#else
    if(!path) path = ""; // Treating NULL as empty.
    char *fname = (char*)VL_TempAlloc(_MAX_FNAME, .Alignment = 1);
    char *ext = (char*)VL_TempAlloc(_MAX_EXT, .Alignment = 1);
    // https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-2010/8e46eyt7(v=vs.100)
    errno_t ret = _splitpath_s(path, NULL, 0, NULL, 0, fname, _MAX_FNAME, ext, _MAX_EXT);
    VL_Assert(ret == 0);
    return temp_sprintf("%s%s", fname, ext);
#endif // _WIN32
}

VLIBPROC char *VL_temp_FileExt(const char *path)
{
#ifndef _WIN32
    return strrchr(VL_temp_FileName(path), '.');
#else
    if(!path) path = ""; // Treating NULL as empty.
    char *ext = (char*)VL_TempAlloc(_MAX_EXT, .Alignment = 1);
    // https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-2010/8e46eyt7(v=vs.100)
    errno_t ret = _splitpath_s(path, NULL, 0, NULL, 0, NULL, 0, ext, _MAX_EXT);
    VL_Assert(ret == 0);
    return ext;
#endif // _WIN32
}

VLIBPROC char *VL_temp_RunningExecutablePath(void)
{
#if defined(__linux__)
    char buf[4096];
    int length = readlink("/proc/self/exe", buf, ArrayLen(buf));
    if(length < 0) return VL_Temp_strndup("", 0);
    return VL_Temp_strndup(buf, length);
#elif defined(_WIN32)
    char buf[MAX_PATH];
    int length = GetModuleFileNameA(NULL, buf, MAX_PATH);
    return VL_Temp_strndup(buf, length);
#elif defined(__APPLE__)
    char buf[4096];
    uint32_t size = ArrayLen(buf);
    if(_NSGetExecutablePath(buf, &size) != 0) return VL_Temp_strndup("", 0);
    int length = strlen(buf);
    return VL_Temp_strndup(buf, length);
#elif defined(__FreeBSD__)
    char buf[4096];
    int mib[4] = { CTL_KERN, KERN_PROC, KERN_PROC_PATHNAME, -1 };
    size_t length = sizeof(buf);
    if(sysctl(mib, 4, buf, &length, NULL, 0) < 0) return VL_Temp_strndup("", 0);
    return VL_Temp_strndup(buf, length);
#elif defined(__HAIKU__)
    int cookie = 0;
    image_info info;
    while(get_next_image_info(B_CURRENT_TEAM, &cookie, &info) == B_OK) {
        if(info.type == B_APP_IMAGE) break;
    }
    return temp_strdup(info.name);
#else
    fprintf(stderr, LOC_STR": TODO: %s is not implemented for this platform\n", __FUNCTION__);
    return VL_Temp_strndup("", 0);
#endif
}

VLIBPROC void VL_cc_Opt(struct compiler_info_opts opt)
{
    switch(opt.cc) {
        case CCompiler_GCC: {
            CmdAppend(opt.cmd, "cc");
        } break;
        case CCompiler_Clang: {
            CmdAppend(opt.cmd, "clang");
        } break;
        case CCompiler_MSVC: {
            CmdAppend(opt.cmd, "cl.exe");
        } break;
        case CCompiler_TCC: {
            CmdAppend(opt.cmd, "tcc");
        } break;
    }
}

VLIBPROC void VL_ccWarnings_Opt(struct compiler_info_opts opt)
{
    switch(opt.cc) {
        case CCompiler_GCC:
        case CCompiler_TCC:
        case CCompiler_Clang: {
            CmdAppend(opt.cmd, "-Wall", "-Wextra");
        } break;
        case CCompiler_MSVC: {
            CmdAppend(opt.cmd, "-W4", "-nologo", "-D_CRT_SECURE_NO_WARNINGS");
        } break;
    }
}

VLIBPROC void VL_ccWarningsAsErrors_Opt(struct compiler_info_opts opt)
{
    switch(opt.cc) {
        case CCompiler_GCC:
        case CCompiler_TCC:
        case CCompiler_Clang: {
            CmdAppend(opt.cmd, "-Werror");
        } break;
        case CCompiler_MSVC: {
            CmdAppend(opt.cmd, "-WX");
        } break;
    }
}

VLIBPROC void VL_ccOutput_Opt(struct compiler_info_opts opt, const char *output)
{
    VL_Assert(output);
    switch(opt.cc) {
        case CCompiler_GCC:
        case CCompiler_TCC:
        case CCompiler_Clang: {
            CmdAppend(opt.cmd, "-o", output);
        } break;
        case CCompiler_MSVC: {
            CmdAppend(opt.cmd, temp_sprintf("/Fe:%s", output));
        } break;
    }
}

VLIBPROC void VL_ccDebug_Opt(struct compiler_info_opts opt)
{
    switch(opt.cc) {
        case CCompiler_GCC:
        case CCompiler_TCC:
        case CCompiler_Clang: {
            CmdAppend(opt.cmd, "-g");
        } break;
        case CCompiler_MSVC: {
            CmdAppend(opt.cmd, "-Zi");
        } break;
    }
}

VLIBPROC void VL_ccLib_Opt(struct compiler_info_opts opt, const char *lib)
{
#if defined(_WIN32)
    if(opt.cc == CCompiler_MSVC && !opt.cmd->msvc_linkflags) {
        CmdAppend(opt.cmd, "/link");
        opt.cmd->msvc_linkflags = true;
    }
#endif

    switch(opt.cc) {
        case CCompiler_GCC:
        case CCompiler_TCC:
        case CCompiler_Clang: {
            CmdAppend(opt.cmd, "-l", lib);
        } break;
        case CCompiler_MSVC: {
            CmdAppend(opt.cmd, temp_sprintf("%s.lib", lib));
        } break;
    }
}

VLIBPROC void VL_ccIncludepath_Opt(struct compiler_info_opts opt, const char *includepath)
{
    CmdAppend(opt.cmd, "-I", includepath);
}

VLIBPROC void VL_ccLibpath_Opt(struct compiler_info_opts opt, const char *libpath)
{
#if defined(_WIN32)
    if(opt.cc == CCompiler_MSVC && !opt.cmd->msvc_linkflags) {
        CmdAppend(opt.cmd, "/link");
        opt.cmd->msvc_linkflags = true;
    }
#endif

    switch(opt.cc) {
        case CCompiler_GCC:
        case CCompiler_TCC:
        case CCompiler_Clang: {
            CmdAppend(opt.cmd, "-L", libpath);
        } break;
        case CCompiler_MSVC: {
            CmdAppend(opt.cmd, temp_sprintf("/libpath:%s", libpath));
        } break;
    }
}

VLIBPROC bool VL_CCompile_Opt(vl_compile_ctx *ctx, vl_cmd_opts opt)
{
    struct compiler_info_opts info = {
        .cmd = opt.cmd,
        .cc = ctx->cc,
    };

    if(!ctx->outputDir) {
        ctx->outputDir = ".";
    }
    const char *output = VL_GetFilePathFromCompileCtx(ctx);
    VL_cc_Opt(info);

    // compile only, don't link
    if((ctx->type == Compile_StaticLibrary) ||
       (ctx->type == Compile_Object))
    {
        CmdAppend(opt.cmd, "-c");
    }

    DaAppendMany(opt.cmd, ctx->sourceFiles.items, ctx->sourceFiles.count);
    /* If compiling for an object, output file path is autoassigned by compiler unless specified */
    if(output) {
        if(((ctx->type == Compile_Object) || (ctx->type == Compile_StaticLibrary)) && (ctx->cc == CCompiler_MSVC))
        {
            CmdAppend(opt.cmd, temp_sprintf("-Fo:%s", output));
        } else {
            VL_ccOutput_Opt(info, output);
        }
    }

    if(ctx->optimize == Optimize_Speed) {
        if(ctx->cc == CCompiler_MSVC) {
            CmdAppend(opt.cmd, "-O2");
        } else if((ctx->cc == CCompiler_GCC) || (ctx->cc == CCompiler_Clang)) {
            CmdAppend(opt.cmd, "-O3");
        }
    } else if(ctx->optimize == Optimize_Size) {
        if(ctx->cc != CCompiler_TCC) {
            CmdAppend(opt.cmd, "-Os");
        }
    }

    if(ctx->debug) VL_ccDebug_Opt(info);
    if(ctx->warnings) VL_ccWarnings_Opt(info);
    if(ctx->warningsAsErrors) VL_ccWarningsAsErrors_Opt(info);
    for(size_t i = 0; i < ctx->includePaths.count; i++) {
        VL_ccIncludepath_Opt(info, ctx->includePaths.items[i]);
    }

    /* extra compiler flags */
    DaAppendMany(opt.cmd, ctx->extraCompilerFlags.items, ctx->extraCompilerFlags.count);
    if(ctx->cc == CCompiler_MSVC) {
        DaAppendMany(opt.cmd, ctx->extraMsvcFlags.items, ctx->extraMsvcFlags.count);
    } else {
        DaAppendMany(opt.cmd, ctx->extraGccClangFlags.items, ctx->extraGccClangFlags.count);
        if(ctx->cc == CCompiler_GCC) {
            DaAppendMany(opt.cmd, ctx->extraGccFlags.items, ctx->extraGccFlags.count);
        } else if(ctx->cc == CCompiler_Clang) {
            DaAppendMany(opt.cmd, ctx->extraClangFlags.items, ctx->extraClangFlags.count);
        }
    }

    /* after "/link" in msvc */
    for(size_t i = 0; i < ctx->libPaths.count; i++) {
        VL_ccLibpath_Opt(info, ctx->libPaths.items[i]);
    }

    for(size_t i = 0; i < ctx->libs.count; i++) {
        VL_ccLib_Opt(info, ctx->libs.items[i]);
    }

#if defined(_WIN32)
    if((ctx->cc == CCompiler_MSVC) && !opt.cmd->msvc_linkflags) {
        CmdAppend(opt.cmd, "/link");
        opt.cmd->msvc_linkflags = true;
    }
#endif

    if(ctx->type == Compile_DynamicLibrary) {
        if(ctx->cc == CCompiler_MSVC) {
            CmdAppend(opt.cmd, "/DLL");
        } else {
            CmdAppend(opt.cmd, "-shared");
        }
    }

    if(!ctx->incremental && (ctx->cc == CCompiler_MSVC)) {
        CmdAppend(opt.cmd, "-incremental:no");
    }
    if(ctx->gcSections) {
        if(ctx->cc == CCompiler_MSVC) {
            CmdAppend(opt.cmd, "-opt:ref");
        } else {
            CmdAppend(opt.cmd, "-Wl,--gc-sections");
        }
    }

    bool ok = CmdRun_Opt(opt);

    if(ok && ctx->type == Compile_StaticLibrary) {
        if(ctx->cc == CCompiler_MSVC) {
            CmdAppend(opt.cmd, "lib", "-nologo", output);
        } else {
            CmdAppend(opt.cmd, "ar", "rcs",
                temp_sprintf("%s/lib%s.a", ctx->outputDir, ctx->output), output);
        }

        if(opt.async) {
            VL_ProcWait(opt.async->items[opt.async->count - 1]);
        }
        ok = CmdRun_Opt(opt);
    }

    return ok;
}

bool Install_SDL3(vl_cmd *cmd, vl_install_info *info)
{
    bool result = true;

    const char *modeStr;
    const char *directoryOut;
    const char *cmakeOutDir;
    const char *cmakeGenerator;
    const char *sdlLibName;
    const char *newDllPath;
#if defined(_WIN32)
    const char *sdlDllName = "SDL3.dll";
    const char *sdlLibNewPath;
#else
    (void)sdlLibName; (void)cmakeOutDir;
    const char *sdlDllName = "libSDL3" VL_DLL_EXTENSION;
#endif

    if(info->cc == CCompiler_MSVC) {
        directoryOut = "SDL-build-msvc";
        cmakeGenerator = VL_CMAKE_MSVC_GENERATOR;
        sdlLibName = "SDL3.lib";
    } else if(info->cc == CCompiler_GCC) {
        directoryOut = "SDL-build-gcc";
        cmakeGenerator = VL_CMAKE_GCC_GENERATOR;
        sdlLibName = "libSDL3.dll.a";
    } else if(info->cc == CCompiler_Clang) {
        directoryOut = "SDL-build-clang";
        cmakeGenerator = VL_CMAKE_CLANG_GENERATOR;
        sdlLibName = "libSDL3.dll.a";
    } else {
        VL_Log(VL_ERROR, "Unsupported compiler.\n"
                         "Supported compilers: [CCompiler_MSVC, CCompiler_GCC, CCompiler_Clang]");
        return false;
    }

    if(info->mode == VL_INSTALL_MODE_RELEASE) {
        modeStr = "Release";
    } else if(info->mode == VL_INSTALL_MODE_RELEASE_WITH_DEBUG) {
        modeStr = "RelWithDebInfo";
    } else if(info->mode == VL_INSTALL_MODE_DEBUG) {
        modeStr = "Debug";
    } else {
        VL_Log(VL_ERROR, "Unknown install mode\n"
                         "supported modes are: [VL_INSTALL_MODE_RELEASE, VL_INSTALL_MODE_RELEASE_WITH_DEBUG, VL_INSTALL_MODE_DEBUG]");
        return false;
    }

    uint64_t tempMark = VL_TempSave();
#if defined(_WIN32)
    bool skipped = VL_FileExists("dynamic_libs/SDL3.dll");
#else
    bool skipped = VL_FileExists("dynamic_libs/libSDL3.so");
#endif
    if(skipped) {
        goto get_info;
    }

    MkdirIfNotExist("vendor");
    VL_SetCurrentDir("vendor");

    if(!VL_FileExists("SDL")) {
        const char *clone_url = "https://github.com/libsdl-org/SDL.git";
        CmdAppend(cmd, "git", "clone", clone_url, "--single-branch", "--depth=1");
        if(!CmdRun(cmd)) {
            VL_Log(VL_ERROR, "Could not clone SDL repo");
            VL_ReturnDefer(false);
        }
    }

    CmdAppend(cmd, "cmake", "-S", "SDL", "-B", directoryOut, "-G", cmakeGenerator);
    if(info->cc == CCompiler_GCC) {
        CmdAppend(cmd, "-DCMAKE_C_COMPILER=gcc", "-DCMAKE_CXX_COMPILER=g++");
    } else if(info->cc == CCompiler_Clang) {
        CmdAppend(cmd, "-DCMAKE_C_COMPILER=clang", "-DCMAKE_CXX_COMPILER=clang++");
    }
    if(!CmdRun(cmd)) {
        VL_Log(VL_ERROR, "Could not configure build");
        VL_ReturnDefer(false);
    }

    CmdAppend(cmd, "cmake", "--build", directoryOut, "--config", modeStr);
    if(!CmdRun(cmd)) {
        VL_Log(VL_ERROR, "Could not build SDL");
        VL_ReturnDefer(false);
    }

    if(info->installDir) {
        CmdAppend(cmd, "cmake", "--install", directoryOut, "--config", modeStr, "--prefix", info->installDir);
        if(!CmdRun(cmd)) {
            VL_Log(VL_ERROR, "Could not intall SDL in '%s' directory", info->installDir);
            VL_ReturnDefer(false);
        }
    }

    if(!VL_FileExists("../include/SDL3")) {
        MkdirIfNotExist("../include");
        if(!VL_CopyDirectoryRecursively("SDL/include/SDL3", "../include/SDL3")) {
            VL_Log(VL_ERROR, "Could not copy SDL3 include directory");
            VL_ReturnDefer(false);
        }
    }

    cmakeOutDir = temp_sprintf("%s/%s", directoryOut, modeStr);
    newDllPath = temp_sprintf("../dynamic_libs/%s", sdlDllName);
    if(!VL_FileExists(newDllPath)) {
#if defined(_WIN32)
        if(info->cc == CCompiler_MSVC) {
            
            if(!VL_CopyDirectoryRecursively(cmakeOutDir, "../dynamic_libs", VL_DLL_EXTENSION)) {
                VL_Log(VL_ERROR, "Could not copy SDL3 dlls");
                VL_ReturnDefer(false);
            }
            if(info->mode != VL_INSTALL_MODE_RELEASE) {
                if(!VL_CopyDirectoryRecursively(cmakeOutDir, "../dynamic_libs", ".pdb")) {
                    VL_Log(VL_ERROR, "Could not copy SDL3 pdbs");
                    VL_ReturnDefer(false);
                }
            }
        } else {
            if(!VL_CopyFile(temp_sprintf("%s/%s", directoryOut, sdlDllName), newDllPath)) {
                VL_Log(VL_ERROR, "Could not copy SDL3 dll");
                VL_ReturnDefer(false);
            }
        }
#else
        char buf[2048];
        char *realPath = realpath(temp_sprintf("%s/%s", directoryOut, sdlDllName), buf);
        if(!realPath) {
            VL_Log(VL_ERROR, "Could not get real path from SDL" VL_DLL_EXTENSION " symlink");
            VL_ReturnDefer(false);
        }

        MkdirIfNotExist("../dynamic_libs");
        MkdirIfNotExist("../lib");

        const char *unversionedLib = temp_sprintf("../lib/%s", sdlDllName);
        const char *unversionedDll = newDllPath;

        const char *versionedLib = temp_sprintf("../lib/%s.0", sdlDllName);
        const char *versionedDll = temp_sprintf("../dynamic_libs/%s.0", sdlDllName);

        if((symlink(realPath, unversionedLib) == -1) ||
           (symlink(realPath, unversionedDll) == -1) ||
           (symlink(realPath, versionedLib) == -1) ||
           (symlink(realPath, versionedDll) == -1))
        {
            VL_Log(VL_ERROR, "Could not create symlink to SDL3" VL_DLL_EXTENSION ": %s", strerror(errno));
            VL_ReturnDefer(false);
        }
#endif
    }

#if defined(_WIN32)
    sdlLibNewPath = temp_sprintf("../lib/%s", sdlLibName);
    if(!VL_FileExists(sdlLibNewPath)) {
        MkdirIfNotExist("../lib");
        const char *oldPath;
        if(info->cc == CCompiler_MSVC) {
            oldPath = temp_sprintf("%s/%s", cmakeOutDir, sdlLibName);
        } else {
            oldPath = temp_sprintf("%s/%s", directoryOut, sdlLibName);
        }
        if(!VL_CopyFile(oldPath, sdlLibNewPath)) {
            VL_Log(VL_ERROR, "Could not copy %s", sdlLibName);
            VL_ReturnDefer(false);
        }
    }
#endif

get_info:
    info->libs.items = 0;
    info->libs.count = 0;
    info->libs.capacity = 0;
    info->extraCompilerFlags.items = 0;
    info->extraCompilerFlags.count = 0;
    info->extraCompilerFlags.capacity = 0;
#if defined(_WIN32)
    // NOTE: SDL3.lib or libSDL3.dll.a
    DaAppend(&info->libs, (info->cc == CCompiler_MSVC) ? "SDL3" : "SDL3.dll");
#else
    DaAppend(&info->libs, "SDL3");
    DaAppend(&info->extraCompilerFlags, "-Wl,-rpath,$ORIGIN/lib");
#endif
    if(skipped) return true;

defer:
    VL_TempRewind(tempMark);
    VL_SetCurrentDir("..");
    return result;
}

#if defined(_WIN32)
static void Win32_CmdQuote(vl_cmd cmd, string_builder *quoted)
{
    for(size_t i = 0; i < cmd.count; ++i) {
        const char *arg = cmd.items[i];
        if(arg == NULL) break;
        size_t len = strlen(arg);
        if(i > 0) DaAppend(quoted, ' ');
        if(len != 0 && NULL == strpbrk(arg, " \t\n\v\"")) {
            // no need to quote
            DaAppendMany(quoted, arg, len);
        } else {
            // we need to escape:
            // 1. double quotes in the original arg
            // 2. consequent backslashes before a double quote
            size_t backslashes = 0;
            DaAppend(quoted, '\"');
            for(size_t j = 0; j < len; ++j) {
                char x = arg[j];
                if(x == '\\') {
                    backslashes += 1;
                } else {
                    if(x == '\"') {
                        // escape backslashes (if any) and the double quote
                        for(size_t k = 0; k < 1+backslashes; ++k) {
                            DaAppend(quoted, '\\');
                        }
                    }
                    backslashes = 0;
                }
                DaAppend(quoted, x);
            }
            // escape backslashes (if any)
            for(size_t k = 0; k < backslashes; ++k) {
                DaAppend(quoted, '\\');
            }
            DaAppend(quoted, '\"');
        }
    }
}
#endif

VLIBPROC vl_proc VL_CmdStartProcess(vl_cmd cmd, vl_fd *fdin, vl_fd *fdout, vl_fd *fderr, bool render)
{
    if(cmd.count < 1) {
        VL_Log(VL_ERROR, "Could not run empty command");
        return VL_INVALID_PROC;
    }
#if defined(_WIN32)
    cmd.msvc_linkflags = false;
#endif

    string_builder sb = {0};
    if(render) {
        VL_CmdRender(cmd, &sb);
        SbAppendNull(&sb);
        VL_Log(VL_INFO, "CMD: %s", sb.items);
        SbFree(sb);
        memset(&sb, 0, sizeof(sb));
    }

#if defined(_WIN32)
    // https://docs.microsoft.com/en-us/windows/win32/procthread/creating-a-child-process-with-redirected-input-and-output

    STARTUPINFO siStartInfo;
    ZeroMemory(&siStartInfo, sizeof(siStartInfo));
    siStartInfo.cb = sizeof(STARTUPINFO);
    // NOTE: theoretically setting NULL to std handles should not be a problem
    // https://docs.microsoft.com/en-us/windows/console/getstdhandle?redirectedfrom=MSDN#attachdetach-behavior
    // TODO: check for errors in GetStdHandle
    siStartInfo.hStdError = fderr ? *fderr : GetStdHandle(STD_ERROR_HANDLE);
    siStartInfo.hStdOutput = fdout ? *fdout : GetStdHandle(STD_OUTPUT_HANDLE);
    siStartInfo.hStdInput = fdin ? *fdin : GetStdHandle(STD_INPUT_HANDLE);
    siStartInfo.dwFlags |= STARTF_USESTDHANDLES;

    PROCESS_INFORMATION piProcInfo;
    ZeroMemory(&piProcInfo, sizeof(PROCESS_INFORMATION));

    Win32_CmdQuote(cmd, &sb);
    SbAppendNull(&sb);
    BOOL bSuccess = CreateProcessA(NULL, sb.items, NULL, NULL, TRUE, 0, NULL, NULL, &siStartInfo, &piProcInfo);
    SbFree(sb);

    if(!bSuccess) {
        VL_Log(VL_ERROR, "Could not create child process for %s: %s", cmd.items[0], Win32_ErrorMessage(GetLastError()));
        return VL_INVALID_PROC;
    }

    CloseHandle(piProcInfo.hThread);

    return piProcInfo.hProcess;
#else
    pid_t cpid = fork();
    if(cpid < 0) {
        VL_Log(VL_ERROR, "Could not fork child process: %s", strerror(errno));
        return VL_INVALID_PROC;
    }

    if(cpid == 0) {
        if(fdin) {
            if(dup2(*fdin, STDIN_FILENO) < 0) {
                VL_Log(VL_ERROR, "Could not setup stdin for child process: %s", strerror(errno));
                exit(1);
            }
        }

        if(fdout) {
            if(dup2(*fdout, STDOUT_FILENO) < 0) {
                VL_Log(VL_ERROR, "Could not setup stdout for child process: %s", strerror(errno));
                exit(1);
            }
        }

        if(fderr) {
            if(dup2(*fderr, STDERR_FILENO) < 0) {
                VL_Log(VL_ERROR, "Could not setup stderr for child process: %s", strerror(errno));
                exit(1);
            }
        }

        // NOTE: This leaks a bit of memory in the child process.
        // But do we actually care? It's a one off leak anyway...
        vl_cmd cmdNull = {0};
        DaAppendMany(&cmdNull, cmd.items, cmd.count);
        CmdAppend(&cmdNull, NULL);

        if(execvp(cmd.items[0], (char * const*) cmdNull.items) < 0) {
            VL_Log(VL_ERROR, "Could not exec child process for %s: %s", cmd.items[0], strerror(errno));
            exit(1);
        }
        VL_Assert(!"unreachable");
    }

    return cpid;
#endif
}

VLIBPROC void VL__GoRebuildUrself(int argc, char **argv, const char **src_paths, size_t path_count)
{
    VL_Assert(argc > 0);
    // We don't want to recompile if a debugger is present, this would cause
    // the debugger to get confused since it doesn't know that
    // the new process is the one that it needs to debug
    if(IsDebuggerPresent()) return;

    const char *bin_path = *argv;
    argc--;
    argv++;
#ifdef _WIN32
    // On Windows executables almost always invoked without extension, so
    // it's ./nob, not ./nob.exe. For renaming the extension is a must.
    if(!ViewEndsWith(ViewFromCstr(bin_path), VIEW_STATIC(".exe"))) {
        bin_path = temp_sprintf("%s.exe", bin_path);
    }
#endif

    int rebuild_is_needed = VL_NeedsRebuild_Impl(bin_path, src_paths, path_count);
    if(rebuild_is_needed < 0) exit(1);
    if(!rebuild_is_needed) return;

    vl_cmd cmd = {0};

    const char *old_bin_path = temp_sprintf("%s.old", bin_path);

    if(!VL_Rename(bin_path, old_bin_path)) exit(1);
    CmdAppend(&cmd, VL_REBUILD_URSELF(bin_path, src_paths[0]));
    if(!CmdRun(&cmd)) {
        VL_Rename(old_bin_path, bin_path);
        exit(1);
    }
#ifdef VL_EXPERIMENTAL_DELETE_OLD
    // NOTE: Must not delete on windows at least
    VL_DeleteFile(old_binary_path);
#endif

    CmdAppend(&cmd, bin_path);
    DaAppendMany(&cmd, argv, argc);
    if(!CmdRun(&cmd)) exit(1);
    exit(0);
}

// minirent.h SOURCE BEGIN ////////////////////////////////////////
#if defined(_WIN32)
struct DIR
{
    HANDLE hFind;
    WIN32_FIND_DATA data;
    struct dirent *dirent;
};

VLIBPROC DIR *opendir(const char *dirpath)
{
    VL_Assert(dirpath);

    char buffer[MAX_PATH];
    snprintf(buffer, MAX_PATH, "%s\\*", dirpath);

    DIR *dir = (DIR*)VL_realloc(NULL, sizeof(DIR));
    memset(dir, 0, sizeof(DIR));

    dir->hFind = FindFirstFile(buffer, &dir->data);
    if(dir->hFind == INVALID_HANDLE_VALUE) {
        // TODO: opendir should set errno accordingly on FindFirstFile fail
        // https://docs.microsoft.com/en-us/windows/win32/api/errhandlingapi/nf-errhandlingapi-getlasterror
        errno = ENOSYS;
        goto fail;
    }

    return dir;

fail:
    if(dir) {
        VL_free(dir);
    }

    return NULL;
}

VLIBPROC struct dirent *readdir(DIR *dirp)
{
    VL_Assert(dirp);

    if(dirp->dirent == NULL) {
        dirp->dirent = (struct dirent*)VL_realloc(NULL, sizeof(struct dirent));
        memset(dirp->dirent, 0, sizeof(struct dirent));
    } else {
        if(!FindNextFile(dirp->hFind, &dirp->data)) {
            if(GetLastError() != ERROR_NO_MORE_FILES) {
                // TODO: readdir should set errno accordingly on FindNextFile fail
                // https://docs.microsoft.com/en-us/windows/win32/api/errhandlingapi/nf-errhandlingapi-getlasterror
                errno = ENOSYS;
            }

            return NULL;
        }
    }

    memset(dirp->dirent->d_name, 0, sizeof(dirp->dirent->d_name));

    strncpy(
        dirp->dirent->d_name,
        dirp->data.cFileName,
        sizeof(dirp->dirent->d_name) - 1);

    return dirp->dirent;
}

VLIBPROC int closedir(DIR *dirp)
{
    VL_Assert(dirp);

    if(!FindClose(dirp->hFind)) {
        // TODO: closedir should set errno accordingly on FindClose fail
        // https://docs.microsoft.com/en-us/windows/win32/api/errhandlingapi/nf-errhandlingapi-getlasterror
        errno = ENOSYS;
        return -1;
    }

    if (dirp->dirent) {
        VL_free(dirp->dirent);
    }
    VL_free(dirp);

    return 0;
}
#endif // _WIN32
// minirent.h SOURCE END ////////////////////////////////////////
