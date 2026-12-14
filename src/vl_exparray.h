#ifndef VL_EXPARRAY_H
#define VL_EXPARRAY_H

/*
file: vl_exparray.h
date: 12 Dec. 2026
author: Víctor López Cortés
version: 1.0
licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)

dependencies:
 - vl_arena.h for ExpArrayAppend
*/

// Exponential array (xar). See: https://azmr.uk/bsc25/

/*
 * Be minimally careful with the size of an exp_array, as e.g. 18 ptrs means 160Bytes, 30 ptrs means 256Bytes
 * This is definitely not huge but you also can't just have an unbounded amount of them
 * This is just a suggestion, this will be almost 128M items with shift = 8 (you might also want a greater shift instead)
 *
 * This is the partial sum formula in case you want to calculate the max amount of items:
 * Sum[0..n](2^(x + k)) = 2^k * (-1 + 2^(1 + n))
 * with x being the number that goes from 0 to n
 *      k being the initial shift for the exp_array
 *      n being the maximum chunk count
 */
#define VICLIB_EXP_ARRAY_CHUNK_COUNT 18

/* This is a suggestion.
 * I usually use this shift to avoid doing a bunch of allocations at the start
 * and because I use Exponential arrays for huge lists
 */
#define VICLIB_EXP_ARRAY_CHUNK_SHIFT 8

typedef struct {
    uint8_t  shift;
    uint8_t  chunkCount;
    // I might add something useful here at some point
    uint16_t reserved;
    uint32_t elementSize;
} exp_array_meta;

typedef struct {
    size_t n;
} exp_array_hdr;

#define VL_ExpArray(type, chunkCount) \
  struct { \
    exp_array_meta meta; \
    exp_array_hdr hdr; \
    type *chunks[chunkCount]; \
  }

#define VL_Define_ExpArray(type, chunkCount, name) typedef exp_array(type, chunkCount) name

/* Initializes the metadata of the exponential array */
#define VL_ExpArrayInit(exp, Shift) do { \
    StaticAssert((Shift) > 1 && (Shift) < 20, "shift should be at least 1 and at most 20 (it doesn't make sense to make it more)"); \
    (exp).meta.shift = (Shift); \
    (exp).meta.chunkCount = ArrayLen((exp).chunks); \
    (exp).meta.elementSize = sizeof((exp).chunks[0][0]); \
  } while(0)

#define ExpArrayGet(exp, idx) ExpArrayGet_Generic(&(exp)->hdr, (exp)->meta, idx)
VLIBPROC void *ExpArrayGet_Generic(exp_array_hdr const *xar, exp_array_meta meta, size_t idx);

#define ExpArrayAppend(arena, exp, item) ExpArrayAppend_Generic((arena), &(exp)->hdr, (exp)->meta, &(item))
VLIBPROC void *ExpArrayAppend_Generic(memory_arena *arena, exp_array_hdr *xar, exp_array_meta meta, void *data);

#endif // VL_EXPARRAY_H