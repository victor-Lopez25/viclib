/*
file: vl_platform_linux.c
date: 12 Dec. 2026
author: Víctor López Cortés
version: 1.0
licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
*/

VLIBPROC bool VL_Pipe(vl_fd *fdRead, vl_fd *fdWrite)
{
    if(!fdRead || !fdWrite) {
        return false;
    }

    vl_fd descs[2];
    int status = pipe2(descs, O_CLOEXEC);
    if(status == 0) {
        *fdRead = descs[0];
        *fdWrite = descs[1];
    }
    return status == 0;
}

VLIBPROC bool VL_PipeHasData(vl_fd read, bool *hasData)
{
    if(!read || !hasData) {
        return false;
    }

    *hasData = false;

    struct pollfd pollfd = {
        .fd = read,
        /* POLLIN = data to read, POLLHUP = closed connection */
        .events = POLLIN | POLLHUP,
    };
    struct timespec timeoutTime = {
        .tv_sec = 0,
        .tv_nsec = 0,
    };
    int status = ppoll(&pollfd, 1, &timeoutTime, 0);
    if(status == -1) {
        // failed
        return false;
    }
    if(status != 1) {
        // Nothing available but didn't fail
        return true;
    }

    if(pollfd.revents & POLLIN) {
        *hasData = true;
        return true;
    } else if(pollfd.events & POLLHUP) {
        // broken pipe
        return false;
    }
    // unknown event
    return false;
}