#include <stdio.h>
#include <string.h>

#define VL_REBUILD_URSELF(bin_path, src_path) VL_DEFAULT_REBUILD_URSELF(bin_path, src_path), VL_CC_DEBUG_INFO

#include "src/vl_archdetect.h"
#include "src/vl_base_defines.h"
#include "src/vl_intrinsics.h"
#include "src/vl_arena.h"
#include "src/vl_string_view.h"
#include "src/vl_exparray.h"
#include "src/vl_platform/vl_platform.h"
#include "src/vl_build/vl_build.h"
#include "src/vl_misc.h"

#include "src/vl_base_defines.c"
#include "src/vl_intrinsics.c"
#include "src/vl_arena.c"
#include "src/vl_string_view.c"
#include "src/vl_exparray.c"

#if OS_WINDOWS
#include "src/vl_platform/vl_platform_win32.c"
#else
#include "src/vl_platform/vl_platform_unix.c"
#if OS_LINUX
#include "src/vl_platform/vl_platform_linux.c"
#elif OS_MAC
#include "src/vl_platform/vl_platform_mac.c"
#endif
#endif

#include "src/vl_build/vl_build.c"

// Creates the header part of the library with all header files in src
bool DoHeader(string_builder *sb)
{
    const char *headers[] = {
        "src/vl_archdetect.h",
        "src/vl_base_defines.h",
        "src/vl_intrinsics.h",
        "src/vl_arena.h",
        "src/vl_string_view.h",
        "src/vl_exparray.h",
        "src/vl_platform/vl_platform.h",
        "src/vl_build/vl_build.h",
        "src/vl_serialize/vl_serialize.h",

        "src/vl_misc.h",
    };

    SbAppendCstr(sb,
        "#ifndef VICLIB_H\n"
        "#define VICLIB_H\n"
        "\n"
        "/*\n"
        "file: viclib.h\n"
        "date: 14 Dec. 2026\n"
        "author: Víctor López Cortés\n"
    );

    if(!SbReadEntireFile("VERSION", sb)) {
        VL_Log(VL_ERROR, "Could not read file '%s'. Exiting...\n", "VERSION");
        return false;
    }

    SbAppendCstr(sb, "\n"
        "licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)\n"
        "*/\n"
        "\n\n"
    );

    for(size_t i = 0; i < VL_ArrayLen(headers); i++) {
        const char *f = headers[i];
        if(!SbReadEntireFile(f, sb)) {
            VL_Log(VL_ERROR, "Could not read file '%s'. Exiting...\n", f);
            return false;
        }
        SbAppendCstr(sb, "\n");
    }

    return true;
}

// #endif for header
void DoHeaderEnd(string_builder *sb)
{
    SbAppendCstr(sb, "\n"
        "#endif // VICLIB_H\n"
    );
}

// Creates the header part of the library with all source files in src
bool DoSource(string_builder *sb)
{
    const char *sources[] = {
        "src/vl_base_defines.c",
        "src/vl_intrinsics.c",
        "src/vl_arena.c",
        "src/vl_string_view.c",
        "src/vl_exparray.c",
        "src/vl_build/vl_build.c",
        "src/vl_serialize/vl_serialize.c",
    };
    const char *f;

    for(size_t i = 0; i < VL_ArrayLen(sources); i++) {
        f = sources[i];
        if(!SbReadEntireFile(f, sb)) {
            VL_Log(VL_ERROR, "Could not read file '%s'. Exiting...\n", f);
            return false;
        }
        SbAppendCstr(sb, "\n");
    }

    SbAppendCstr(sb, "\n"
        "#if defined(_WIN32)\n"
    );

    f = "src/vl_platform/vl_platform_win32.c";
    if(!SbReadEntireFile(f, sb)) {
        VL_Log(VL_ERROR, "Could not read file '%s'. Exiting...\n", f);
        return false;
    }

    SbAppendCstr(sb, "\n"
        "#else\n"
    );

    f = "src/vl_platform/vl_platform_unix.c";
    if(!SbReadEntireFile(f, sb)) {
        VL_Log(VL_ERROR, "Could not read file '%s'. Exiting...\n", f);
        return false;
    }

    SbAppendCstr(sb, "\n"
        "#if defined(__gnu_linux__)\n"
    );

    f = "src/vl_platform/vl_platform_linux.c";
    if(!SbReadEntireFile(f, sb)) {
        VL_Log(VL_ERROR, "Could not read file '%s'. Exiting...\n", f);
        return false;
    }

    SbAppendCstr(sb, "\n"
        "#elif defined(__APPLE__) && defined(__MACH__)\n"
    );

    f = "src/vl_platform/vl_platform_mac.c";
    if(!SbReadEntireFile(f, sb)) {
        VL_Log(VL_ERROR, "Could not read file '%s'. Exiting...\n", f);
        return false;
    }

    SbAppendCstr(sb, "\n"
        "#endif // defined(__gnu_linux__)\n"
        "#endif // defined(_WIN32)\n"
    );

    return true;
}

// Creates 'lib/viclib.h' which contains every file in src
bool DoSingleFile(void)
{
    string_builder sb = {0};

    if(!DoHeader(&sb)) {
        return false;
    }

    SbAppendCstr(&sb,
        "\n"
        "#ifdef VICLIB_IMPLEMENTATION\n"
    );

    if(!DoSource(&sb)) {
        return false;
    }

    SbAppendCstr(&sb,
        "\n"
        "#endif // VICLIB_IMPLEMENTATION\n"
    );

    DoHeaderEnd(&sb);

    vl_platform_error err = WriteEntireFile("lib/viclib.h", sb.items, sb.count);
    if(err != VL_ERROR_NO_ERROR) {
        VL_Log(VL_ERROR, "Could not write file 'lib/viclib.h': %d\n", err);
        return false;
    }

    return true;
}

// Creates 'lib/viclib.h' which contains every header file in src
//     and 'lib/viclib.c' which contains every source file in src
bool DoHeaderAndSource(void)
{
    string_builder sb = {0};

    if(!DoHeader(&sb)) {
        return false;
    }
    DoHeaderEnd(&sb);

    vl_platform_error err = WriteEntireFile("lib/viclib.h", sb.items, sb.count);
    if(err != VL_ERROR_NO_ERROR) {
        VL_Log(VL_ERROR, "Could not write file 'lib/viclib.h': %d\n", err);
        return false;
    }

    sb.count = 0;

    SbAppendCstr(&sb,
        "/*\n"
        "file: viclib.c\n"
        "date: 14 Dec. 2026\n"
        "author: Víctor López Cortés\n"
    );

    if(!SbReadEntireFile("VERSION", &sb)) {
        VL_Log(VL_ERROR, "Could not read file '%s'. Exiting...\n", "VERSION");
        return false;
    }

    SbAppendCstr(&sb, "\n"
        "licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)\n"
        "*/\n"
        "\n\n"
    );

    if(!DoSource(&sb)) {
        return false;
    }

    err = WriteEntireFile("lib/viclib.c", sb.items, sb.count);
    if(err != VL_ERROR_NO_ERROR) {
        VL_Log(VL_ERROR, "Could not write file 'lib/viclib.h': %d\n", err);
        return false;
    }

    return true;
}

int main(int argc, char **argv)
{
    VL_GO_REBUILD_URSELF(argc, argv);

    MkdirIfNotExist("lib");

    if(!DoSingleFile()) {
        return 1;
    }
    return 0;
}
