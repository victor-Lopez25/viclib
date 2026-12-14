#include <stdio.h>

#define VICLIB_IMPLEMENTATION
#include "../lib/viclib.h"

void TestReadEntireFile(void)
{
    size_t size;
    char *data;
    vl_platform_error error =
        ReadEntireFile(&arenaTemp, "examples/example.c", &data, &size);
    if(error == VL_ERROR_NO_ERROR) {
        printf("%.*s\n", (int)size, data);
    } else {
        printf("Error: %d\n", error);
    }
}

void TestReadFileChunk(void)
{
    u8 tmpBuffer[128];
    vl_file_chunk Chunk = {
        .Buffer = tmpBuffer,
        .BufferSize = sizeof(tmpBuffer),
    };

    u32 ChunkSize;
    vl_platform_error error;
    for(size_t ChunkIdx = 0;
        error = ReadFileChunk(&Chunk, "examples/example.c", &ChunkSize),
        error == VL_ERROR_NO_ERROR;
        ChunkIdx++)
    {
        printf("Chunk "U64_Fmt": %.*s\n", ChunkIdx, ChunkSize, tmpBuffer);
    }
    if(error != VL_ERROR_FILE_EOF) {
        printf("Error: %d\n", error);
    }
}

int main()
{
    TestReadEntireFile();
    TestReadFileChunk();

    return 0;
}
