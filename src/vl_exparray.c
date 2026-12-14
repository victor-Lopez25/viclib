/*
file: vl_exparray.c
date: 12 Dec. 2026
author: Víctor López Cortés
version: 1.0
licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)

dependencies:
 - vl_base_defines.h for VL_clamp
 - vl_intrinsics.h for mem_copy_non_overlapping and CountLeadingZeros
 - vl_arena.h for ExpArrayAppend
*/

VLIBPROC void *ExpArrayGet_Generic(exp_array_hdr const *xar, exp_array_meta meta, size_t idx)
{
    uint8_t **chunks = (uint8_t**)(xar+1);

    size_t chunkIdx = idx;
    size_t chunkCapacity = 1ULL << meta.shift;
    uint8_t chunksIdx = 0;

    size_t idxShift = idx >> meta.shift;
    if(idxShift > 0) {
        chunksIdx = (uint8_t)CountLeadingZerosU64(idxShift);
        chunkCapacity = 1ULL << (chunksIdx + meta.shift);
        chunkIdx -= chunkCapacity;
        chunksIdx += 1;
    }

    return chunks[chunksIdx] + chunkIdx * meta.elementSize;
}

VLIBPROC void *ExpArrayAppend_Generic(memory_arena *arena, exp_array_hdr *xar, exp_array_meta meta, void *data)
{
    uint8_t **chunks = (uint8_t**)(xar+1);

    size_t chunkIdx = xar->n;
    size_t chunkCapacity = 1ULL << meta.shift;
    uint8_t chunksIdx = 0;

    size_t idxShift = xar->n >> meta.shift;
    if(idxShift > 0) {
        chunksIdx = (uint8_t)CountLeadingZerosU64(idxShift);
        chunkCapacity = 1ULL << (chunksIdx + meta.shift);
        chunkIdx -= chunkCapacity;
        chunksIdx += 1;
    }

    if(chunks[chunksIdx] == 0) {
        ArenaPushSize_opts opt;
        opt.Arena = arena;
        opt.RequestSize = chunkCapacity * meta.elementSize;
        opt.Alignment = VL_clamp(meta.elementSize, 1, 4);
        if(opt.Alignment == 3) {
            opt.Alignment = 4;
        }

        chunks[chunksIdx] = (uint8_t*)ArenaPushSize_Opt(opt);
    }

    xar->n++;

    void *result = chunks[chunksIdx] + chunkIdx * meta.elementSize;
    mem_copy_non_overlapping(result, data, meta.elementSize);
    return result;
}
