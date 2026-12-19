#ifndef VL_INTRINSICS_H
#define VL_INTRINSICS_H

/*
file: vl_intrinsics.h
date: 12 Dec. 2026
author: Víctor López Cortés
version: 1.1
licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
*/

#if defined(_MSC_VER)
#include <intrin.h>
#endif

/* Returns the number of leading 0-bits in val, starting at the most significant bit position
 * If val is 0, the result is undefined
 */
static inline uint32_t CountLeadingZerosU32(uint32_t val);
/* Returns the number of leading 0-bits in val, starting at the most significant bit position
 * If val is 0, the result is undefined
 */
static inline uint32_t CountLeadingZerosU64(uint64_t val);

/* Returns the number of leading 0-bits in val, starting at the least significant bit position
 * If val is 0, the result is undefined
 */
static inline uint32_t CountTrailingZerosU32(uint32_t val);
/* Returns the number of leading 0-bits in val, starting at the least significant bit position
 * If val is 0, the result is undefined
 */
static inline uint32_t CountTrailingZerosU64(uint64_t val);

/* Returns the number of leading 0-bits in val, starting at the most significant bit position
 * If val is 0, returns 32
 */
static inline uint32_t CountLeadingZerosSafeU32(uint32_t val);
/* Returns the number of leading 0-bits in val, starting at the most significant bit position
 * If val is 0, returns 64
 */
static inline uint32_t CountLeadingZerosSafeU64(uint64_t val);

/* Returns the number of leading 0-bits in val, starting at the least significant bit position
 * If val is 0, returns 32
 */
static inline uint32_t CountTrailingZerosSafeU32(uint32_t val);
/* Returns the number of leading 0-bits in val, starting at the least significant bit position
 * If val is 0, returns 64
 */
static inline uint32_t CountTrailingZerosSafeU64(uint64_t val);

#if !defined(mem_copy_non_overlapping) && !defined(mem_copy) && !defined(mem_zero) && !defined(mem_compare) && !defined(VL_strlen)
#if  defined(mem_copy_non_overlapping) ||  defined(mem_copy) ||  defined(mem_zero) ||  defined(mem_compare) ||  defined(VL_strlen)
#error Please either define all of the string.h functions or none...
#endif

#if defined(SDL_h_)
/* copy len bytes from src to dst. Undefined behaviour if one contains the other */
# define mem_copy_non_overlapping(dst, src, len) SDL_memcpy(dst, src, len)
/* copy len bytes from src to dst */
# define mem_copy(dst, src, len) SDL_memmove(dst, src, len)
/* zero out len bytes from data */
# define mem_zero(data, len) SDL_memset(data, 0, len)
/* compare str1 and str2. result = str1 - str2 */
# define mem_compare(str1, str2, count) SDL_memcmp(str1, str2, count)
/* returns the number of bytes of a string s until its first null ('\0') byte */
# define VL_strlen(s) SDL_strlen(s)
#elif defined(_STRING_H_) || defined(_INC_STRING)
/* copy len bytes from src to dst. Undefined behaviour if one contains the other */
# define mem_copy_non_overlapping(dst, src, len) memcpy(dst, src, len)
/* copy len bytes from src to dst */
# define mem_copy(dst, src, len) memmove(dst, src, len)
/* zero out len bytes from data */
# define mem_zero(data, len) memset(data, 0, len)
/* compare str1 and str2. result = str1 - str2 */
# define mem_compare(str1, str2, count) memcmp(str1, str2, count)
/* returns the number of bytes of a string s until its first null ('\0') byte */
# define VL_strlen(s) strlen(s)
#else
# define VL_NEED_STRING_H_IMPLEMENTATION
/* copy len bytes from src to dst. Undefined behaviour if one contains the other */
VLIBPROC void mem_copy_non_overlapping(void *dst, const void *src, size_t len);
/* copy len bytes from src to dst */
VLIBPROC void mem_copy(void *dst, const void *src, size_t len);
/* zero out len bytes from data */
VLIBPROC void mem_zero(void *data, size_t len);
/* compare str1 and str2. result = str1 - str2 */
VLIBPROC int mem_compare(const void *str1, const void *str2, size_t count);
/* returns the number of bytes of a string s until its first null ('\0') byte */
VLIBPROC size_t VL_strlen(const char *s);
#endif
#endif // !defined(any of the functions above)

/* zero out a struct (will fill in padding bytes too) */
#define ZeroStruct(S) mem_zero(&(S), sizeof(S))

// static inline function implementations

uint32_t CountLeadingZerosU32(uint32_t val)
{
#if defined(__GNUC__) || defined(__GNUG__) || defined(__clang__) || defined(__TINYC__)
    return __builtin_clz(val);
#elif COMPILER_CL
    uint32_t idx = 0;
    _BitScanReverse(&idx, val);
    return idx ^ 31;
#else
    for(uint32_t i = 0; i < 32; i++) {
        if((val & (1 << (31 - i))) != 0) return i;
    }
    return 32;
#endif
}

uint32_t CountLeadingZerosU64(uint64_t val)
{
#if defined(__GNUC__) || defined(__GNUG__) || defined(__clang__) || defined(__TINYC__)
    return __builtin_clzll(val);
#elif COMPILER_CL
    uint32_t idx = 0;
    _BitScanReverse64(&idx, val);
    return idx ^ 63;
#else
    for(uint32_t i = 0; i < 64; i++) {
        if((val & (1 << (63 - i))) != 0) return i;
    }
    return 64;
#endif
}

uint32_t CountTrailingZerosU32(uint32_t val)
{
#if defined(__GNUC__) || defined(__GNUG__) || defined(__clang__) || defined(__TINYC__)
    return __builtin_ctz(val);
#elif COMPILER_CL
    uint32_t idx = 0;
    _BitScanForward(&idx, val);
    return idx;
#else
    for(uint32_t i = 0; i < 32; i++) {
        if((val & (1 << i)) != 0) return i;
    }
    return 32;
#endif
}

uint32_t CountTrailingZerosU64(uint64_t val)
{
#if defined(__GNUC__) || defined(__GNUG__) || defined(__clang__) || defined(__TINYC__)
    return __builtin_ctzll(val);
#elif COMPILER_CL
    uint32_t idx = 0;
    _BitScanForward64(&idx, val);
    return idx;
#else
    for(uint32_t i = 0; i < 64; i++) {
        if((val & (1 << i)) != 0) return i;
    }
    return 64;
#endif
}

uint32_t CountLeadingZerosSafeU32(uint32_t val)
{
#if defined(__GNUC__) || defined(__GNUG__) || defined(__clang__) || defined(__TINYC__)
    return val ? __builtin_clz(val) : 32;
#elif COMPILER_CL
    uint32_t idx = 0;
    _BitScanReverse(&idx, val);
    return val ? idx ^ 31 : 32;
#else
    for(uint32_t i = 0; i < 32; i++) {
        if((val & (1 << (31 - i))) != 0) return i;
    }
    return 32;
#endif
}

uint32_t CountLeadingZerosSafeU64(uint64_t val)
{
#if defined(__GNUC__) || defined(__GNUG__) || defined(__clang__) || defined(__TINYC__)
    return val ? __builtin_clzll(val) : 64;
#elif COMPILER_CL
    uint32_t idx = 0;
    _BitScanReverse64(&idx, val);
    return val ? idx ^ 63 : 64;
#else
    for(uint32_t i = 0; i < 64; i++) {
        if((val & (1 << (63 - i))) != 0) return i;
    }
    return 64;
#endif
}

uint32_t CountTrailingZerosSafeU32(uint32_t val)
{
#if defined(__GNUC__) || defined(__GNUG__) || defined(__clang__) || defined(__TINYC__)
    return val ? __builtin_ctz(val) : 32;
#elif COMPILER_CL
    uint32_t idx = 0;
    return _BitScanForward(&idx, val) ? idx : 32;
#else
    for(uint32_t i = 0; i < 32; i++) {
        if((val & (1 << i)) != 0) return i;
    }
    return 32;
#endif
}

uint32_t CountTrailingZerosSafeU64(uint64_t val)
{
#if defined(__GNUC__) || defined(__GNUG__) || defined(__clang__) || defined(__TINYC__)
    return val ? __builtin_ctzll(val) : 64;
#elif COMPILER_CL
    uint32_t idx = 0;
    return _BitScanForward64(&idx, val) ? idx : 64;
#else
    for(uint32_t i = 0; i < 64; i++) {
        if((val & (1 << i)) != 0) return i;
    }
    return 64;
#endif
}

#endif // VL_INTRINSICS_H