#ifndef VL_ARENA_H
#define VL_ARENA_H

/*
file: vl_arena.h
date: 12 Dec. 2026
author: Víctor López Cortés
version: 1.1
licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
*/

#include <stdint.h>

#ifndef ARENAPROC
# define ARENAPROC VLIBPROC
#endif

# ifndef VICLIB_TEMP_SIZE
#  define VICLIB_TEMP_SIZE (4*1024*1024)
# endif // !defined(VICLIB_TEMP_SIZE)

typedef struct {
    size_t size;
    uint8_t *base;
    size_t used;

    int32_t scratchCount;
    int32_t splitCount;
} memory_arena;

typedef struct {
    memory_arena *arena;
    size_t startMemOffset;
} scratch_arena;

///////////////////////

typedef struct {
    memory_arena *Arena;
    size_t Alignment;
} ArenaGetRemaining_opts;
typedef struct {
    memory_arena *Arena;
    size_t RequestSize;
    size_t Alignment;
} ArenaPushSize_opts;
typedef struct {
    memory_arena *Arena;
    memory_arena *SplitArena;
    size_t SplitSize;
} ArenaSplit_opts;

// NOTE: Thanks Vjekoslav for the idea! (https://twitter.com/vkrajacic/status/1749816169736073295)

/* Returns the remaining size of the arena, considering alignment if given */
#define ArenaGetRemaining(arena, ...) ArenaGetRemaining_Opt( \
    VL_CLITERAL(ArenaGetRemaining_opts){.Arena = (arena), __VA_ARGS__})
/* Allocates a size of memory from the arena, considering alignment if given */
#define ArenaPushSize(arena, size, ...) ArenaPushSize_Opt( \
    VL_CLITERAL(ArenaPushSize_opts){.Arena = (arena), .RequestSize = (size), __VA_ARGS__})
/* Allocates a struct from the arena, considering alignment if given */
#define PushStruct(arena, type, ...) ArenaPushSize_Opt( \
    VL_CLITERAL(ArenaPushSize_opts){.Arena = (arena), .RequestSize = sizeof(type), __VA_ARGS__})
/* Allocates an array from the arena, considering alignment if given */
#define PushArray(arena, count, type, ...) ArenaPushSize_Opt( \
    VL_CLITERAL(ArenaPushSize_opts){.Arena = (arena), .RequestSize = (count)*sizeof(type), __VA_ARGS__})

/* Clears the arena size to 0, also zeroes memory if wanted */
#define ArenaClear(arena, ZeroMem) do{ \
        if(ZeroMem) { mem_zero((arena)->base, (arena)->size); } \
        (arena)->used = 0; \
    } while(0)
/* Allocates a string copied from `s` from the arena copying `n` bytes */
ARENAPROC char *Arena_strndup(memory_arena *Arena, const char *s, size_t n);
/* Allocates a string copied from `s` from the arena */
ARENAPROC char *Arena_strdup(memory_arena *Arena, const char *s);

/* Split arenas work like a stack, you must rejoin them as first in last out.
 * When you call ArenaSplit, it will remove the size requested from the original at (Base + Size - SplitSize)
 * Calling ArenaSplit without SplitSize will split the arena into two equal parts*
 * The equal parts may be different sizes due to alignment
 **/
#define ArenaSplit(arena, split, ...) ArenaSplit_Opt(VL_CLITERAL(ArenaSplit_opts){.Arena = (arena), .SplitArena = (split), __VA_ARGS__})
/* Split an arena into multiple equal parts */
#define ArenaSplitMultiple(arena, split, ...) ArenaSplitMultiple_Impl((arena), \
    (memory_arena*[]){(split), __VA_ARGS__}, sizeof((memory_arena*[]){(split), __VA_ARGS__})/sizeof(memory_arena*))
/* Rejoin split arenas into `arena` */
#define ArenaRejoinMultiple(arena, split, ...) ArenaRejoinMultiple_Impl((arena), \
    (memory_arena*[]){(split), __VA_ARGS__}, sizeof((memory_arena*[]){(split), __VA_ARGS__})/sizeof(memory_arena*))

/* Initialize an arena with some memory allocated into `base` with size `size` */
ARENAPROC void ArenaInit(memory_arena *arena, size_t size, void *base);
/* Begin a scratch arena */
ARENAPROC scratch_arena ArenaBeginScratch(memory_arena *arena);
/* End a scratch arena, optionally zero out memory allocated in the scratch */
ARENAPROC void ArenaEndScratch(scratch_arena scratch, bool zeroMem);
/* Get the current alignment offset for a specific alignment in an arena */
ARENAPROC size_t ArenaGetAlignmentOffset(memory_arena *arena, size_t alignment);

/* Rejoin a single split arena into an arena */
ARENAPROC void ArenaRejoin(memory_arena *arena, memory_arena *splitArena);

/* Implementation for ArenaGetRemaining */
ARENAPROC size_t ArenaGetRemaining_Opt(ArenaGetRemaining_opts opt);
/* Implementation for ArenaPushSize */
ARENAPROC void *ArenaPushSize_Opt(ArenaPushSize_opts opt);
/* Implementation for ArenaSplit */
ARENAPROC void ArenaSplit_Opt(ArenaSplit_opts opt);
/* Implementation for ArenaSplitMultiple */
ARENAPROC void ArenaSplitMultiple_Impl(memory_arena *arena, memory_arena **splitArenas, size_t splitArenaCount);
/* Implementation for ArenaRejoinMultiple */
ARENAPROC void ArenaRejoinMultiple_Impl(memory_arena *arena, memory_arena **splitArenas, size_t splitArenaCount);

#ifndef VICLIB_NO_TEMP_ARENA
extern memory_arena arenaTemp;

# define VL_TempReset() ArenaClear(&arenaTemp, false)
// will align to 4 bytes unless specified otherwise
# define VL_TempAlloc(size, ...) ArenaPushSize_Opt(VL_CLITERAL(ArenaPushSize_opts){.Arena = &arenaTemp, .RequestSize = (size), __VA_ARGS__})
# define VL_Temp_strdup(s) Arena_strdup(&arenaTemp, s)
# define VL_Temp_strndup(s, n) Arena_strndup(&arenaTemp, s, n)
# define VL_TempSave() arenaTemp.used
# define VL_TempRewind(checkpoint) do { arenaTemp.used = checkpoint } while(0)
#endif

#endif // VL_ARENA_H