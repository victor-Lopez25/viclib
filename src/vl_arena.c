/*
file: string_view.h
date: 12 Dec. 2026
author: Víctor López Cortés
version: 1.0
licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)

dependencies:
 - vl_intrinsics.h for mem_copy_non_overlapping, VL_strlen, mem_zero and VL_Assert*
*/

#include <stddef.h>

#if !defined(VICLIB_NO_TEMP_ARENA)
uint8_t VL_TempMemory[VICLIB_TEMP_SIZE] = {0};
memory_arena arenaTemp = {
    /* .size = */ VICLIB_TEMP_SIZE,
    /* .base = */ VL_TempMemory,
    /* .used = */ 0,
    /* .scratchCount = */ 0,
    /* .splitCount = */ 0,
};
#endif // !defined(VICLIB_NO_TEMP_ARENA)

ARENAPROC char *Arena_strndup(memory_arena *arena, const char *s, size_t n)
{
    ArenaPushSize_opts opt;
    opt.Arena = arena;
    opt.RequestSize = n + 1;
    opt.Alignment = 1;

    char *result = (char*)ArenaPushSize_Opt(opt);
    mem_copy_non_overlapping(result, s, n);
    result[n] = '\0';
    return result;
}

ARENAPROC char *Arena_strdup(memory_arena *arena, const char *s)
{
    size_t n = VL_strlen(s);
    return Arena_strndup(arena, s, n);
}

ARENAPROC void ArenaInit(memory_arena *arena, size_t size, void *base)
{
    arena->used = 0;
    arena->size = size;
    arena->base = (uint8_t*)base;
    arena->scratchCount = 0;
    arena->splitCount = 0;
}

ARENAPROC size_t ArenaGetAlignmentOffset(memory_arena *arena, size_t alignment)
{
    size_t alignOffset = 0;
    size_t currentMemLoc = (size_t)arena->base + arena->used;
    size_t alignMask = alignment - 1;
    if(currentMemLoc & alignMask) {
        alignOffset = alignment - (currentMemLoc & alignMask);
    }
    return alignOffset;
}

ARENAPROC size_t ArenaGetRemaining_Opt(ArenaGetRemaining_opts opt)
{
    if(opt.Alignment < 1) opt.Alignment = 4;
    size_t result = opt.Arena->size - (opt.Arena->used + ArenaGetAlignmentOffset(opt.Arena, opt.Alignment));
    return result;
}

ARENAPROC void *ArenaPushSize_Opt(ArenaPushSize_opts opt)
{
    if(opt.Alignment < 1) opt.Alignment = 4;
    size_t size = opt.RequestSize;
    size_t alignOffset = ArenaGetAlignmentOffset(opt.Arena, opt.Alignment);
    size += alignOffset;

    VL_AssertMsg((opt.Arena->used + size) <= opt.Arena->size, "Assert Fail: Full arena size reached");
    void *mem = opt.Arena->base + opt.Arena->used + alignOffset;
    opt.Arena->used += size;

    return mem;
}

ARENAPROC void ArenaSplit_Opt(ArenaSplit_opts opt)
{
    VL_AssertMsg(opt.Arena->size > opt.SplitSize, "Need more memory in arena to split to requested size");
    if(opt.SplitSize == 0) {
        ArenaGetRemaining_opts getrem_opt;
        getrem_opt.Arena = opt.Arena;
        getrem_opt.Alignment = 1;
        opt.SplitSize = ArenaGetRemaining_Opt(getrem_opt) / 2;
    }

    opt.Arena->splitCount++;
    opt.Arena->size = opt.Arena->size - opt.SplitSize;

    opt.SplitArena->size = opt.SplitSize;
    opt.SplitArena->base = opt.Arena->base + opt.Arena->size;
    opt.SplitArena->used = 0;
    opt.SplitArena->scratchCount = 0;
    opt.SplitArena->splitCount = 0;

    ArenaPushSize_opts pushsize_opt;
    pushsize_opt.Arena = opt.SplitArena;
    pushsize_opt.RequestSize = 0;
    pushsize_opt.Alignment = 4;
    // 'leak' up to 4 bytes here to keep the memory aligned
    ArenaPushSize_Opt(pushsize_opt);
}

ARENAPROC void ArenaRejoin(memory_arena *arena, memory_arena *splitArena)
{
    VL_AssertMsg(arena->splitCount > 0, "This split arena doesn't belong to the arena");
    VL_AssertMsg(arena->base + arena->size == splitArena->base, "Split arenas must be rejoined as a stack; first in last out");
    VL_AssertMsg(splitArena->scratchCount == 0, "Rejoining a split arena without Ending all its scratch arenas will cause conflicts with the original arena");
    VL_AssertMsg(splitArena->splitCount == 0, "Rejoining a split arena without rejoining its split arenas will cause memory leaks");
    splitArena->base = 0;
    splitArena->used = 0;
    arena->size += splitArena->size;
    arena->splitCount--;
}

ARENAPROC void ArenaSplitMultiple_Impl(memory_arena *arena, memory_arena **splitArenas, size_t splitArenaCount)
{
    ArenaGetRemaining_opts opt;
    opt.Arena = arena;
    opt.Alignment = 1;

    size_t splitSize = ArenaGetRemaining_Opt(opt) / (splitArenaCount + 1);
    for(size_t splitIdx = 0; splitIdx < splitArenaCount; splitIdx++) {
        ArenaSplit_opts split_opt;
        split_opt.Arena = arena;
        split_opt.SplitArena = splitArenas[splitIdx];
        split_opt.SplitSize = splitSize;

        ArenaSplit_Opt(split_opt);
    }
}

ARENAPROC void ArenaRejoinMultiple_Impl(memory_arena *arena, memory_arena **splitArenas, size_t splitArenaCount)
{
    for(int64_t splitIdx = (int64_t)splitArenaCount - 1; splitIdx >= 0; splitIdx--) {
        ArenaRejoin(arena, splitArenas[splitIdx]);
    }
}

ARENAPROC scratch_arena ArenaBeginScratch(memory_arena *arena)
{
    scratch_arena scratch = {
        .arena = arena,
        .startMemOffset = arena->used,
    };
    arena->scratchCount += 1;

    return scratch;
}

ARENAPROC void ArenaEndScratch(scratch_arena scratch, bool zeroMem)
{
    memory_arena *arena = scratch.arena;
    VL_Assert(arena->used >= scratch.startMemOffset);
    if(zeroMem) {
        mem_zero(arena->base + scratch.startMemOffset, arena->used - scratch.startMemOffset);
    }
    arena->used = scratch.startMemOffset;
    VL_Assert(arena->scratchCount > 0);
    arena->scratchCount -= 1;
}
