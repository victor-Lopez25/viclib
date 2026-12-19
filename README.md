# VicLib

Header-only library which does some basic stuff you might want in a lot of programs

Can be compiled as c++ too!

### viclib core includes:
 - Assertions
 - Arena implementation
 - Some intrinsics
 - String view implementation (View* functions)
 - Simple memory functions (mem_copy, mem_zero, mem_compare)
 - Exponential array (xar). See https://azmr.uk/bsc25
 - Some file operations (filetime, read/write entirefile, getfiletype)

### vl_build includes:
 - string builder implementation (string_builder)
 - list implementation (Da*)
 - File operations (read, write, copy, delete, rename)
 - Directory operations (get cwd, set cwd, pushd, popd, readdir, copy directory recursively)
 - Processes, in async too (cmd*)
 - Some filepath operations
 - helpers to use any c compiler (VL_cc*) (gcc, clang, msvc are supported)
 - a function to build SDL3 (Install_SDL3)
 - NOB_GO_REBUILD_URSELF technology (tm)

### vl_serialize:
Serialization library to serialize data into textual formats.
> Supported serialization formats
 - JSON
 - C99 Initializers
 - XML
 - TOML
> Supported deserialization formats
 - JSON

To download the header only lib:
```console
wget -O viclib.h https://github.com/victor-Lopez25/viclib/raw/refs/heads/main/lib/viclib.h
```

Or use the compositor yourself:
```console
gcc compositor.c -o compositor[.exe]
./compositor
```

### WARNING: preferably use latest release and not a commit to main, since it could be broken

## Quick start
### viclib.h:
```c
// include any stuff you might need for viclib before including viclib.h
#include <stdio.h>
#include <stdlib.h>

#define VICLIB_IMPLEMENTATION
#include "viclib.h"

int main()
{
    char *file = "somefile.txt";
    size_t filesize;
    // since VICLIB_NO_PLATFORM was not defined before including viclib.h, this will call the specific OS version of ReadEntireFile
    char *data;
    vl_platform_error err = ReadEntireFile(&arenaTemp, file, &data, &filesize);
    if(err != VL_ERROR_NO_ERROR) {
        fprintf(stderr, "Could not read file '%s': %d\n", file, err);
        return 1;
    }
    view v = ViewFromParts(data, filesize);
    printf(VIEW_FMT"\n", VIEW_ARG(v)); // print the entire file
    return 0;
}
```

### vl_build:
```c
// vl_build is included in viclib.h when the compositor has been ran with it
#define VICLIB_IMPLEMENTATION
#include "viclib.h"

int main(int argc, char **argv)
{
    // rebuilds this file and rerruns it if needed, add extra files to the macro if you need to test if multiple files have been modified
    VL_GO_REBUILD_URSELF(argc, argv);

    vl_cmd cmd = {0};
    VL_cc(&cmd); // chooses the compiler you used to compile this by default
    VL_ccOutput(&cmd, "test" VL_EXE_EXTENSION); // add an output, on msvc it will add "/Fe:<output>", on gcc/clang it will add "-o", "<output>"
    CmdAppend(&cmd, "src/main.c"); // add source files, or any other arguments
    VL_ccWarnings(&cmd); // add warnings for each compiler; msvc -> "-W4", gcc/clang -> "-Wall", "-Wextra"
    VL_ccDebug(&cmd); // add debug info for each compiler; msvc -> "-Zi", gcc/clang -> "-g"

    // runs the command stored in cmd and resets cmd
    if(!CmdRun(&cmd)) return 1;

    return 0;
}
```

### vl_serialize:
You may use `VL_SerializeOp*` for both serialization and deserialization, it gets chosen depending on the context

```c
/* serialization example */

// get a context, here you specify JSON, C99_Initializer, XML or TOML
// indent controls how many spaces to add (indent = 0 or unspecified means everything in the same line)
vl_serialize_context ctx = GetSerializeContext(SerializeType_JSON, .indent = 2);

VL_ObjectBegin(&ctx);
  VL_SerializeAttributeName(&ctx, "somenullobj");
  VL_SerializeNull(&ctx);

  VL_SerializeAttributeName(&ctx, "string-values");
  // if specified, a name will be used for XML array elements, else it will use the names 'element n'
  VL_ArrayBegin(&ctx, "stringval");
    VL_SerializeString(&ctx, "hyper!");
    VL_SerializeView(&ctx, VIEW("In the view"));
  VL_ArrayEnd(&ctx);
VL_ObjectEnd(&ctx);

// output to stdout, to file, etc.
printf(VIEW_FMT"\n", VIEW_ARG(ctx.output));
// this also works: printf("%.*s\n", (int)ctx.output.count, ctx.output.items);
```

### Important note for deserialization
Floating point parsing for exponents is kind of bad right now, it will be made better soon
```c
/* deserialization example */

size_t fsize;
char *data;
vl_platform_error err = ReadEntireFile(&arenaTemp, "my.json", &data, &fsize);
if(err != VL_ERROR_NO_ERROR) {
    fprintf(stderr, "Could not read file my.json: %d\n", err);
    return false;
}

vl_serialize_context ctx = GetDeserializeContext(SerializeType_JSON, .buffer = data, .buffer_size = fsize);

VL_ObjectBegin(&ctx);
  // VL_SerializeAttributeName and VL_ExpectAttributeName do the same, the only difference is the name of the function
  if(VL_ExpectAttributeName(&ctx, "somenullobj")) {
    VL_SerializeNull(&ctx); // this will expect 'null'
  }

  // you can use 'VL_AttributeNameView' to get the next attribute name when deserializing
  // make sure name.count is 0 if you want to get the name and not expect it
  view name = {0};
  if(VL_AttributeNameView(&ctx, &name)) {
    int64_t val;
    VL_SerializeOpInt(&ctx, &val);

    printf(VIEW_FMT ": " S64_Fmt "\n", VIEW_ARG(name), val);
  }

  if(VL_ExpectAttributeName(&ctx, "string-values")) {
    VL_ArrayBegin(&ctx, "stringval");
      char *s;
      view v;
      VL_SerializeOpString(&ctx, &s); // returns a duplicate of the string (allocates)
      VL_SerializeOpView(&ctx, &v); // returns a slice
    VL_ArrayEnd(&ctx);
  }
VL_ObjectEnd(&ctx);
```

### Defines

To have any of these take effect, you must define them _before_ including this file
 - VICLIB_IMPLEMENTATION: If you want to have the implementation (only in one file)
 - READ_ENTIRE_FILE_MAX: If you want to have a max file read size, default is 0xFFFFFFFF (4GB)
 - QUIET_ASSERT: If you want the assertions to add a breakpoint but not print
 - RELEASE_MODE: Have some stuff work faster, right now, assertions get compiled out when this is defined
 - VICLIB_PROC: Define to 'static' or some kind of export as needed
 - VICLIB_TEMP_SIZE: ArenaTemp size, default is 4\*1024\*1024 bytes
 - VICLIB_NO*: If you want to remove parts of the library:
   - VICLIB_NO_TEMP_ARENA: remove ArenaTemp
   - VICLIB_NO_FILE_IO: remove any file IO functions. Useful for when you already have some other library that does file IO (for example SDL -> SDL_LoadFile)
   - VICLIB_NO_PLATFORM: remove any platform-dependent code. This will remove a lot of stuff and is not allowed when using vl_build.h since it depends on it
Check ErrorNumber when errors occur.

### Many thanks to the inspirations for this library
 - Mr4th's 4ed_base_types.h - https://mr-4th.itch.io/4coder (find the file in 'custom' directory)
 - stb header-only libraries - https://github.com/nothings/stb
 - tsoding's string view - https://github.com/tsoding/sv
 - tsoding's nobuild - https://github.com/tsoding/nob.h

### Licences
Licenses are in the individual files and in viclib.h, everything is licensed by [Víctor López Cortés](https://github.com/victor-Lopez25) under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0)
