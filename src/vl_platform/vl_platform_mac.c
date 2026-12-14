/*
file: vl_platform_mac.c
date: 12 Dec. 2026
author: Víctor López Cortés
version: 1.0
licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
*/

VLIBPROC bool VL_Pipe(vl_fd *fdRead, vl_fd *fdWrite)
{
    // unimplemented (TODO)
    return false;
}

// Don't remember why this is implemented but VL_Pipe not :/
VLIBPROC bool VL_PipeHasData(vl_fd read, bool *hasData)
{
    struct pollfd pollfd = {
        .fd = read,
        /* POLLIN = data to read, POLLHUP = closed connection */
        .events = POLLIN | POLLHUP,
    };
    int status = poll(&pollfd, 1, 0);
    if(status == -1) {
        // failed
        return false;
    }
    if(status != 1) {
        // Nothing available
        return false;
    }

    if(pollfd.revents & POLLIN) {
        return true;
    } else if(pollfd.events & POLLHUP) {
        // broken pipe
        return false;
    }
    // unknown event
    return false;
}