#ifndef VICLIB_H
#define VICLIB_H

/*
file: viclib.h
date: 14 Dec. 2026
author: Víctor López Cortés
version: 1.4.2
licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
*/


#ifndef VL_ARCHDETECT_H
#define VL_ARCHDETECT_H

/*
file: vl_archdetect.h
date: 12 Dec. 2026
author: Víctor López Cortés
version: 1.0
licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
*/

#if defined(_WIN32)
# define OS_WINDOWS 1
#endif

#if defined(__gnu_linux__)
# define OS_LINUX 1
#endif

#if defined(__APPLE__) && defined(__MACH__)
# define OS_MAC 1
#endif

#if defined(__clang__)
# define COMPILER_CLANG 1
#elif defined(__GNUC__) || defined(__GNUG__)
# define COMPILER_GCC 1
#elif defined(__TINYC__)
# define COMPILER_TCC 1
#elif defined(_MSC_VER)
# define COMPILER_CL 1
// msvc doesn't support riscv
# if defined(_M_AMD64)
#  define ARCH_X64 1
# elif defined(_M_IX86)
#  define ARCH_X86 1
# elif defined(_M_ARM64)
#  define ARCH_ARM64 1
# elif defined(_M_ARM)
#  define ARCH_ARM32 1
# else
#  error architecture not supported yet
# endif
#else
# error compiler not supported yet
#endif

#if defined(COMPILER_CLANG) || defined(COMPILER_GCC)
# if defined(__amd64__) || defined(__amd64) || defined(__x86_64__) || defined(__x86_64)
#  define ARCH_X64 1
# elif defined(i386) || defined(__i386) || defined(__i386__)
#  define ARCH_X86 1
# elif defined(__aarch64__)
#  define ARCH_ARM64 1
# elif defined(__arm__)
#  define ARCH_ARM32 1
# elif defined(__riscv)
#  if defined(__riscv32)
#   define ARCH_RISCV32 1
#  else
#   define ARCH_RISCV64 1
#  endif
# elif defined(__loongarch__)
#  if __loongarch_grlen == 64
#   define ARCH_LOONG64
#  else
#   define ARCH_LOONG32
#  endif
# else
#  error architecture not supported yet
# endif
#endif

#if defined(ARCH_X64) || defined(ARCH_RISCV64) || defined(ARCH_ARM64)
# define ARCH_64BIT 1
#elif defined(ARCH_X86) || defined(ARCH_RISCV32) || defined(ARCH_ARM32)
# define ARCH_32BIT 1
#endif

// zeroify
#if !defined(ARCH_32BIT)
#define ARCH_32BIT 0
#endif
#if !defined(ARCH_64BIT)
#define ARCH_64BIT 0
#endif
#if !defined(ARCH_X64)
#define ARCH_X64 0
#endif
#if !defined(ARCH_X86)
#define ARCH_X86 0
#endif
#if !defined(ARCH_ARM32)
#define ARCH_ARM32 0
#endif
#if !defined(ARCH_ARM64)
#define ARCH_ARM64 0
#endif
#if !defined(ARCH_RISCV32)
#define ARCH_RISCV32 0
#endif
#if !defined(ARCH_RISCV64)
#define ARCH_RISCV64 0
#endif
#if !defined(ARCH_LOONG32)
#define ARCH_LOONG32 0
#endif
#if !defined(ARCH_LOONG64)
#define ARCH_LOONG64 0
#endif

#if !defined(COMPILER_CL)
#define COMPILER_CL 0
#endif
#if !defined(COMPILER_GCC)
#define COMPILER_GCC 0
#endif
#if !defined(COMPILER_CLANG)
#define COMPILER_CLANG 0
#endif

#if !defined(OS_WINDOWS)
#define OS_WINDOWS 0
#endif
#if !defined(OS_LINUX)
#define OS_LINUX 0
#endif
#if !defined(OS_MAC)
#define OS_MAC 0
#endif

// names
#if ARCH_X86
# define ARCH_NAME "x86"
#elif ARCH_X64
# define ARCH_NAME "x64"
#elif ARCH_ARM64
# define ARCH_NAME "arm64"
#elif ARCH_ARM32
# define ARCH_NAME "arm32"
#elif ARCH_RISCV64
# define ARCH_NAME "rv64"
#elif ARCH_RISCV32
# define ARCH_NAME "rv32"
#elif ARCH_LOONG32
# define ARCH_NAME "la432"
#elif ARCH_LOONG64
# define ARCH_NAME "la464"
#else
# error no name for this architecture
#endif

#if COMPILER_CL
# define COMPILER_NAME "cl"
#elif COMPILER_CLANG
# define COMPILER_NAME "clang"
#elif COMPILER_GCC
# define COMPILER_NAME "gcc"
#else
# error no name for this compiler
#endif

#if OS_WINDOWS
# define OS_NAME "win32"
#elif OS_LINUX
# define OS_NAME "linux"
#elif OS_MAC
# define OS_NAME "macos"
#else
# define OS_NAME "no_os"
#endif

#endif // VL_ARCHDETECT_H
#ifndef BASE_DEFINES_H
#define BASE_DEFINES_H

/*
file: vl_base_defines.h
date: 12 Dec. 2026
author: Víctor López Cortés
version: 1.0
licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
*/

#include <stdint.h>
#include <stdbool.h>

#ifndef VLIBPROC
# define VLIBPROC
#endif

#if !defined(VL_stringify)
# define VL_stringify_(a) #a
# define VL_stringify(a) VL_stringify_(a)
#endif
#if !defined(VL_glue)
# define VL_glue_(a,b) a##b
# define VL_glue(a,b) VL_glue_(a,b)
#endif

#ifndef VL_min
# define VL_min(A, B) ((A) < (B) ? (A) : (B))
#endif
#ifndef VL_max
# define VL_max(A, B) ((A) > (B) ? (A) : (B))
#endif

#ifndef VL_clamp
# define VL_clamp(x, low, high) (((x) < (low)) ? (low) : (((x) > (high)) ? (high) : (x)))
#endif

#if !defined(__COLUMN__)
# define __COLUMN__ 0
#endif

#define LOC_UNIX_STR __FILE__":" VL_stringify(__LINE__)":" VL_stringify(__COLUMN__)
#define LOC_MSVC_STR __FILE__"(" VL_stringify(__LINE__)")"
#define LOC_STR __FILE__"(" VL_stringify(__LINE__)":" VL_stringify(__COLUMN__)")"

#if defined(_MSC_VER) && !defined(__clang__)
# define VL_TODO(msg) PRAGMA(message(LOC_MSVC_STR ": TODO: " msg))
#else
# define VL_TODO(msg) PRAGMA(message("TODO: " msg))
#endif

#if defined(__cplusplus)
# if __cplusplus >= 201703L
#  define fallthrough [[fallthrough]]
# elif defined(__GNUC__) && __GNUC__ >= 7
#  define fallthrough __attribute__((fallthrough))
# else
#  define fallthrough /* fall through */
# endif
#else
# if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
#  define fallthrough [[fallthrough]]
# elif defined(__GNUC__) && __GNUC__ >= 7
#  define fallthrough __attribute__((fallthrough))
# else
#  define fallthrough /* fall through */
# endif
#endif

#if !defined(__cplusplus)
# if __STDC_VERSION__ >= 202311L
#  define VL_StaticAssert(expr, msg) static_assert(expr, msg)
# elif __STDC_VERSION__ >= 201112L
#  define VL_StaticAssert(expr, msg) _Static_assert(expr, msg)
# else
#  define VL_StaticAssert(expr, msg) do { \
    char VL_glue(__ignore__, __LINE__)[(expr)?1:-1]; \
    (void)VL_glue(__ignore__, __LINE__); \
  } while(0)
#endif
#else
# define VL_StaticAssert(expr, msg) static_assert(expr, msg)
#endif

// Any windows compiler
#if defined(_MSC_VER) || defined(__MINGW32__) || defined(__MINGW64__)
# define U64_Fmt "%llu"
# define S64_Fmt "%lld"
#else
# define U64_Fmt "%lu"
# define S64_Fmt "%ld"
#endif

#if defined(__cplusplus)
# define VL_CLITERAL(type) type
#else
# define VL_CLITERAL(type) (type)
#endif

// only works with static arrays!
#define VL_ArrayLen(arr) (sizeof(arr)/sizeof(arr[0]))

#define VL_ReturnDefer(value) do { result = (value); goto defer; } while(0)

/* VL_DebugBreakpoint for different platforms.
Implementation by SDL3 (sdl wiki says SDL2 also had this but code says since SDL3.1.3) */
#if defined(SDL_h_)
# define VL_DebugBreakpoint SDL_TriggerBreakpoint()
#elif defined(_MSC_VER)
/* Don't include intrin.h here because it contains C++ code */
extern void __cdecl __debugbreak(void);
# define VL_DebugBreakpoint __debugbreak()
#elif defined(ANDROID)
# include <assert.h>
# define VL_DebugBreakpoint assert(0)
#elif (defined(__GNUC__) || defined(__clang__)) && (defined(__i386__) || defined(__x86_64__))
# define VL_DebugBreakpoint __asm__ __volatile__ ( "int $3\n\t" )
#elif (defined(__GNUC__) || defined(__clang__)) && defined(__riscv)
# define VL_DebugBreakpoint __asm__ __volatile__ ( "ebreak\n\t" )
#elif (defined(OS_MAC) && (defined(__arm64__) || defined(__aarch64__)) )  /* this might work on other ARM targets, but this is a known quantity... */
# define VL_DebugBreakpoint __asm__ __volatile__ ( "brk #22\n\t" )
#elif defined(OS_MAC) && defined(__arm__)
# define VL_DebugBreakpoint __asm__ __volatile__ ( "bkpt #22\n\t" )
#elif defined(_WIN32) && ((defined(__GNUC__) || defined(__clang__)) && (defined(__arm64__) || defined(__aarch64__)) )
# define VL_DebugBreakpoint __asm__ __volatile__ ( "brk #0xF000\n\t" )
#elif defined(__386__) && defined(__WATCOMC__)
# define VL_DebugBreakpoint { _asm { int 0x03 } }
#elif defined(HAVE_SIGNAL_H) && !defined(__WATCOMC__)
# include <signal.h>
# define VL_DebugBreakpoint raise(SIGTRAP)
#else
/* How do we trigger breakpoints on this platform? */
# define VL_DebugBreakpoint Assert(false)
#endif

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef int8_t   s8;
typedef int16_t  s16;
typedef int32_t  s32;
typedef int64_t  s64;

typedef uint32_t b32;
typedef float    f32;
typedef double   f64;

struct vl_globalcontext {
    bool initted; // called VL_Init()
    int64_t initTime;
#if !defined(VICLIB_NO_PLATFORM) && defined(_WIN32)
    int64_t performanceFrequency;
#endif
};
extern struct vl_globalcontext VL_globalContext;

#if !defined(VL_printf)
# if defined(SDL_h_)
#  define VL_printf SDL_Log
# else
#  define VL_printf_Need_stdio 1
#  define VL_printf printf
# endif
#else
# define VL_printf_Need_stdio 0
#endif

#if !defined(VL_AssertAlways) || !defined(VL_AssertMsgAlways)
# if defined(QUIET_ASSERT)
#  define VL_AssertAlways(e) do{ if(!(e)) { VL_DebugBreakpoint; } }while(0)
#  define VL_AssertMsgAlways(e, msg) VL_AssertAlways(e)
# else
#  define VL_AssertAlways(e) do{ if(!(e)){ \
        VL_printf(__FILE__ "(" VL_stringify(__LINE__) "): Assert fail: " #e "\n"); \
        VL_DebugBreakpoint; } }while(0)
#  define VL_AssertMsgAlways(e, msglit) do{ if(!(e)){ \
        VL_printf(__FILE__ "(" VL_stringify(__LINE__) "): " msglit "\n"); \
        VL_DebugBreakpoint; } }while(0)
# endif
#endif // !defined(VL_AssertAlways) || !defined(VL_AssertMsgAlways)

#if RELEASE_MODE
# define VL_Assert(expr)
# define VL_AssertMsg(expr, msg)
#else
# define VL_Assert(expr) VL_AssertAlways(expr)
# define VL_AssertMsg(expr, msg) VL_AssertMsgAlways(expr, msg)
#endif

/* bool found = false; 
 * LinearSearch(string_view_array, string_view, ViewEq);
 * if(found) {...}
 * 
 * string_view_array must have count and items attributes
 */
#define LinearSearch(arr, item, equal) \
    for(size_t glue(i, glue(_, __LINE__)) = 0; \
        glue(i, glue(_, __LINE__)) < (arr)->count; \
        glue(i, glue(_, __LINE__))++) { \
        if(equal((item), (arr)->items[glue(i, glue(_, __LINE__))])) { found = true; break; } \
    }

#endif //BASE_DEFINES_H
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

# define VL_TempReset(shouldReset) ArenaClear(&arenaTemp, shouldReset)
// will align to 4 bytes unless specified otherwise
# define VL_TempAlloc(size, ...) ArenaPushSize_Opt(VL_CLITERAL(ArenaPushSize_opts){.Arena = &arenaTemp, .RequestSize = (size), __VA_ARGS__})
# define VL_Temp_strdup(s) Arena_strdup(&arenaTemp, s)
# define VL_Temp_strndup(s, n) Arena_strndup(&arenaTemp, s, n)
# define VL_TempSave() arenaTemp.used
# define VL_TempRewind(checkpoint) do { arenaTemp.used = checkpoint } while(0)
#endif

#endif // VL_ARENA_H
#ifndef VL_STRING_VIEW_H
#define VL_STRING_VIEW_H

/*
file: vl_string_view.h
date: 12 Dec. 2026
author: Víctor López Cortés
version: 1.0
licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
*/

#include <stdbool.h>

typedef struct {
    const char *items;
    size_t count;
} view;
#define VIEW(cstr_lit) ViewFromParts((cstr_lit), sizeof(cstr_lit) - 1)
#if defined(__cplusplus)
#define VIEW_STATIC(cstr_lit) {(const char*)(cstr_lit), sizeof(cstr_lit) - 1}
#else
#define VIEW_STATIC(cstr_lit) (view){(const char*)(cstr_lit), sizeof(cstr_lit) - 1}
#endif
#define VIEW_FMT "%.*s"
#define VIEW_ARG(v) (int)(v).count, (v).items

#define ViewIterateLines(src, idxName, lineName) \
    view lineName = ViewChopByLine(src); \
    for(size_t idxName = 0; (src)->count > 0 || lineName.count > 0; lineName = ViewChopByLine(src), idxName++)

#define ViewIterateSpaces(src, idxName, wordName) \
    view wordName = ViewChopByAnyDelim((src), VIEW_STATIC(" \n\t\v\f\r"), 0); \
    for(size_t idxName = 0; (src)->count > 0 || wordName.count > 0; wordName = ViewChopByAnyDelim((src), VIEW_STATIC(" \n\t\v\f\r"), 0), idxName++) \
        if(word.count > 0)

#define ViewIterateDelimiters(src, delims, idxName, tokName, delimName) \
    char delimName; \
    view tokName = ViewChopByAnyDelim((src), delims, &delimName); \
    for(size_t idxName = 0; (src)->count > 0 || tokName.count > 0 || delimName != '\0'; \
        tokName = ViewChopByAnyDelim((src), delims, &delimName), idxName++)

#ifndef VIEWPROC
# define VIEWPROC VLIBPROC
#endif

/* checks if the given character is a space. Only checks ascii space characters */
bool VL_isspace(int character);

/* returns a view pointing to the given data and with the given length */
VIEWPROC view ViewFromParts(const char *data, size_t length);
/* returns a view pointing to the given cstr and with the count given by strlen(cstr) */
VIEWPROC view ViewFromCstr(const char *cstr);
/* returns a slice of view v from [start, end) */
VIEWPROC view ViewSlice(view v, size_t start, size_t end);
/* compares two views, same result as strcmp(a, b). Returns a - b */
VIEWPROC int  ViewCompare(view a, view b);
/* compares two views for equality */
VIEWPROC bool ViewEq(view a, view b);
/* checks if view v starts with 'start' */
VIEWPROC bool ViewStartsWith(view v, view start);
/* checks if view v starts with 'start' and removes 'start' from `v` if it is true */
VIEWPROC bool ViewChopStartsWith(view *v, view start);
/* finds the needle in the haystack. Returns pointer to where needle was found or null */
VIEWPROC const char *ViewFind(view haystack, view needle);
/* finds the needle in the haystack
 * Returns:
 * - If the needle was found
 * - The part after the needle in `haystack`
 * - The part before the needle in `chopped` (optional)
 **/
VIEWPROC bool ViewFindChop(view *haystack, view needle, view *chopped);
/* finds a character c in a view v
 * Returns:
 * - If the character was found
 * - The index of where the character was found in `n` (optional)
 **/
VIEWPROC bool ViewFindCharacter(view v, char c, size_t *n);
/* finds a character c in a view v
 * Returns:
 * - If the character was found
 * - The part after the character in `v`
 * - The part before the character in chopped (optional)
 **/
VIEWPROC bool ViewFindChopCharacter(view *v, char c, view *chopped);
/* checks if view v ends with 'end' */
VIEWPROC bool ViewEndsWith(view v, view end);
/* chops view v by delimiter delim
 * Returns:
 * - The part before delim
 * - The part after delim in `v`
 **/
VIEWPROC view ViewChopByDelim(view *v, char delim);
/* chops view v by a line
 * Returns:
 * - The part before the first newline
 * - The part after the first newline in `v`
 * Checks for '\n' or "\r\n"
 **/
VIEWPROC view ViewChopByLine(view *v);
/* chops view v by any character in delims
 * Returns:
 * - The part before delim
 * - The part after delim in `v`
 * - The delim that was found from delims in delimiter (optional)
 **/
VIEWPROC view ViewChopByAnyDelim(view *v, view delims, char *delimiter);
/* chops view v by delimiter delim
 * Returns:
 * - The part before delim
 * - The part after delim in `v`
 * The full view is the delimiter
 **/
VIEWPROC view ViewChopByView(view *v, view delim);
/* chops n bytes from view v from the start
 * Returns:
 * - The starting n bytes of v as a view
 * - The remaining view after chopping in `v`
 **/
VIEWPROC view ViewChopLeft(view *v, size_t n);
/* chops n bytes from view v from the end
 * Returns:
 * - The starting (v->count - n) bytes of v as a view
 * - The remaining view after chopping in `v`
 **/
VIEWPROC view ViewChopRight(view *v, size_t n);
/* returns a left trimmed view v */
VIEWPROC view ViewTrimLeft(view v);
/* returns a right trimmed view v */
VIEWPROC view ViewTrimRight(view v);
/* returns a trimmed view v */
VIEWPROC view ViewTrim(view v);

#define PARSE_FAIL 0
#define PARSE_NO_DECIMALS 1 // for when you might want integer precision
#define PARSE_OK 2

/* parses a 64 bit signed integer from a view v
 * Returns:
 * - If an integer was found at the start of view v
 * - The result of the parse in `result`
 * - The remaining view after parsing the number in `remaining` (optional)
 *
 * Parses:
 *  - Sign (+ | -) {optional}
 *  - Prefix (0b | 0B | 0o | 0d | 0z | 0x | 0X) {optional}
 *  - Numbers after the previous 2 depending on the base from the prefix
 *
 * '0' is the prefix for octal in C, surprisingly, so '080' is an invalid number
 * ( try to compile: int n = 080; )
 * I checked out how Odin did octal and they do "0o" prefix, seemed more logical.
 * I also don't know what the "0z" prefix of base 12 is for but I'll just leave it there
 **/
VIEWPROC bool ViewParseS64(view v, s64 *result, view *remaining);

/* parses a base 10 64 bit floating point number from a view v
 * Returns:
 * - If an integer was found at the start of view v
 * - The result of the parse in `result`
 * - The remaining view after parsing the number in `remaining` (optional)
 *
 * Parses:
 *  - Sign (+ | -) {optional}
 *  - integer bits {optional}
 *  - decimal bits (after '.')
 *  - exponent part (after 'e' | 'E') {optional, slow (todo: make faster...)}
 **/
VIEWPROC int ViewParseF64(view v, f64 *result, view *remaining);

#endif // VL_STRING_VIEW_H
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
#ifndef VL_PLATFORM_H
#define VL_PLATFORM_H

/*
file: vl_platform.h
date: 12 Dec. 2026
author: Víctor López Cortés
version: 1.0
licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
*/

#include <stdint.h>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

typedef HANDLE vl_proc;
# define VL_INVALID_PROC INVALID_HANDLE_VALUE

typedef HANDLE vl_fd;
# define VL_INVALID_FD INVALID_HANDLE_VALUE

#define WIN32_MAX_FILE_READ_WRITE 1<<30
#define VL_PATH_MAX MAX_PATH

// Base on https://stackoverflow.com/a/75644008
// > .NET Core uses 4096 * sizeof(WCHAR) buffer on stack for FormatMessageW call. And...thats it.
// >
// > https://github.com/dotnet/runtime/blob/3b63eb1346f1ddbc921374a5108d025662fb5ffd/src/coreclr/utilcode/posterror.cpp#L264-L265
#ifndef VL_WIN32_ERR_MSG_SIZE
#define VL_WIN32_ERR_MSG_SIZE (4 * 1024)
#endif // VL_WIN32_ERR_MSG_SIZE

#elif defined(__gnu_linux__) || defined(__APPLE__) && defined(__MACH__)

// NOTE: I think this works on all of unix (including macos)
typedef int vl_proc;
# define VL_INVALID_PROC (-1)
typedef int vl_fd;
# define VL_INVALID_FD (-1)

#define LINUX_MAX_FILE_READ_WRITE 1<<30
#define VL_PATH_MAX PATH_MAX

#else
#error Unsupported OS
#endif

VLIBPROC bool VL_SetCurrentDir(const char *path);
VLIBPROC bool VL_FileExists(const char *path);

#if !defined(_WIN32)
bool IsDebuggerPresent(void);
#else
VLIBPROC char *Win32_ErrorMessage(uint32_t err);
#endif

/* Open file for reading */
VLIBPROC vl_fd VL_FopenForRead(const char *path);

/* Open file for writing
 * '/dev/null' on windows will be automatically changed to 'NUL' and vice versa */
VLIBPROC vl_fd VL_FopenForWrite(const char *path);

/* Close file handle */
VLIBPROC void VL_FileClose(vl_fd fd);

/* Read maximum bytesSize from fd file, returns the amount of bytes read in bytesRead */
VLIBPROC bool VL_FileRead(vl_fd fd, void *bytes, uint32_t bytesSize, uint32_t *bytesRead);

// TODO: Errors on these
VLIBPROC bool VL_Pipe(vl_fd *fdRead, vl_fd *fdWrite);
VLIBPROC bool VL_PipeHasData(vl_fd read, bool *hasData);

typedef enum {
    VL_FILE_INVALID = -1,
    VL_FILE_REGULAR = 0,
    VL_FILE_DIRECTORY,
    VL_FILE_SYMLINK,
    VL_FILE_OTHER,
} file_type;
VLIBPROC bool VL_GetLastWriteTime(const char *file, uint64_t *WriteTime);
VLIBPROC file_type VL_GetFileType(const char *path);

#define VL_NANOS_PER_SEC 1000000000
// Gets nanoseconds since the time VL_Init() was called, 
// if it wasn't called, it will get nanoseconds since unspecified epoch
VLIBPROC uint64_t VL_GetNanos(void);

typedef struct {
#if defined(_WIN32)
    HANDLE File;
#elif OS_LINUX || OS_MAC
    int fd;
    bool didFirstIteration; // Need because fd could be 0 (stdin)
#endif
    uint32_t BufferSize;
    uint8_t *Buffer;
    size_t RemainingFileSize;
} vl_file_chunk;

typedef enum {
    VL_ERROR_NO_ERROR = 0,
    VL_ERROR_FILE_NOT_FOUND,
    VL_ERROR_FILE_ACCESS_DENIED,
    /* for unix's EOVERFLOW */
    VL_ERROR_FILE_TOO_BIG,
    /* unknown error when reading/writing file, try again */
    VL_ERROR_FILE_UNKNOWN,
    /* ReadFileChunk found EOF (no error) */
    VL_ERROR_FILE_EOF,
    /* not enough memory to store requested data */
    VL_ERROR_NO_MEM,
} vl_platform_error;

VLIBPROC vl_platform_error ReadFileChunk(vl_file_chunk *chunk, const char *file, uint32_t *chunkSize);
VLIBPROC vl_platform_error ReadEntireFile(memory_arena *arena, const char *file, char **result, size_t *resultSize);
VLIBPROC vl_platform_error WriteEntireFile(const char *file, const void *data, size_t size);
VLIBPROC vl_platform_error VL_DeleteFile(const char *path);

#endif // VL_PLATFORM_H
#ifndef VL_BUILD_H
#define VL_BUILD_H

/*
file: vl_build.h
date: 13 Dec. 2026
author: Víctor López Cortés
version: 1.5.8
licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
*/

#if !defined(_WIN32) && !defined(_GNU_SOURCE)
# define _GNU_SOURCE
#endif

// Huge TODO: Try to do this without stdlib.h?
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <stdio.h>
#include <errno.h>

#if defined(_WIN32)
# if !defined(_CRT_SECURE_NO_WARNINGS)
#  define _CRT_SECURE_NO_WARNINGS
# endif
#include <direct.h>
#include <io.h>
#else

#include <sys/types.h>
#include <sys/wait.h>
#endif

#ifndef VL_realloc
# define VL_realloc realloc
#endif
#ifndef VL_free
# define VL_free free
#endif

// Initial capacity of a dynamic array
#ifndef VL_DA_INIT_CAP
# define VL_DA_INIT_CAP 256
#endif

#if defined(_WIN32)
# define VL_EXE_EXTENSION ".exe"
# define VL_DLL_EXTENSION ".dll"
#else
# define VL_EXE_EXTENSION
# if defined(__APPLE__) && defined(__MACH__)
#  define VL_DLL_EXTENSION ".dynlib"
# else
#  define VL_DLL_EXTENSION ".so"
# endif
#endif

#if defined(_MSC_VER)
# define VL_OBJ_EXT ".obj"
#else
# define VL_OBJ_EXT ".o"
#endif

#ifndef VL_CMAKE_MSVC_GENERATOR
# define VL_CMAKE_MSVC_GENERATOR "Visual Studio 17 2022"
#endif

#ifndef VL_CMAKE_MINGW_GENERATOR
# define VL_CMAKE_MINGW_GENERATOR "MinGW Makefiles"
#endif

#ifndef VL_CMAKE_MSYS_GENERATOR
# define VL_CMAKE_MSYS_GENERATOR "MSYS Makefiles"
#endif

#ifndef VL_CMAKE_UNIX_GENERATOR
# define VL_CMAKE_UNIX_GENERATOR "Unix Makefiles"
#endif

#ifndef VL_CMAKE_GCC_GENERATOR
# if defined(_WIN32)
#  define VL_CMAKE_GCC_GENERATOR VL_CMAKE_MINGW_GENERATOR
# else
#  define VL_CMAKE_GCC_GENERATOR VL_CMAKE_UNIX_GENERATOR
# endif
#endif

#ifndef VL_CMAKE_CLANG_GENERATOR
# if defined(_WIN32)
#  define VL_CMAKE_CLANG_GENERATOR VL_CMAKE_MINGW_GENERATOR
# else
#  define VL_CMAKE_CLANG_GENERATOR VL_CMAKE_UNIX_GENERATOR
# endif
#endif

#ifndef PRINT_TIME_Fmt
# define PRINT_TIME_Fmt U64_Fmt"mins %02usecs %03u.%03u%03ums"
#endif

#ifndef PRINT_TIME_Arg
# define PRINT_TIME_Arg(time) (time/60000000000), (uint32_t)((time/1000000000)%60), \
    (uint32_t)((time/1000000)%1000), (uint32_t)((time/1000)%1000), (uint32_t)(time%1000)
#endif

/* Returns a struct initializer with items in the first element and count in the second */
#define VL_GetSlice(type, ...) \
    {(type[]){__VA_ARGS__}, sizeof((type[]){__VA_ARGS__})/sizeof(type)}
/* Returns a dynamic array initializer with items in the first element, count in the second and capacity at 0 in the third */
#define VL_GetDaSlice(type, ...) \
    {.items = (type[]){__VA_ARGS__}, \
     .count = sizeof((type[]){__VA_ARGS__})/sizeof(type), \
     .capacity = 0}

#define VL_GetStrSlice(...) VL_GetSlice(const char*, __VA_ARGS__)
#define VL_GetDaStrSlice(...) VL_GetDaSlice(const char*, __VA_ARGS__)

#ifdef __cplusplus
# define VL_DECLTYPE_CAST(T) (decltype(T))
#else
# define VL_DECLTYPE_CAST(T)
#endif

#if defined(__GNUC__) || defined(__clang__)
//   https://gcc.gnu.org/onlinedocs/gcc-4.7.2/gcc/Function-Attributes.html
# ifdef __MINGW_PRINTF_FORMAT
#  define VL_PRINTF_FORMAT(STRING_INDEX, FIRST_TO_CHECK) __attribute__ ((format (__MINGW_PRINTF_FORMAT, STRING_INDEX, FIRST_TO_CHECK)))
# else
#  define VL_PRINTF_FORMAT(STRING_INDEX, FIRST_TO_CHECK) __attribute__ ((format (printf, STRING_INDEX, FIRST_TO_CHECK)))
# endif // __MINGW_PRINTF_FORMAT
#else
// MSVC can't do this iirc
# define VL_PRINTF_FORMAT(STRING_INDEX, FIRST_TO_CHECK)
#endif

#if defined(_WIN32) && defined(_MSC_VER)
# define VL_CC_DEBUG_INFO "-Zi"
#else
# define VL_CC_DEBUG_INFO "-g"
#endif

#if defined(_WIN32)
# if defined(_MSC_VER)
#  define VL_DEFAULT_REBUILD_URSELF(bin_path, src_path) "cl.exe", "-nologo", "-FC", "-GR-", "-EHa", temp_sprintf("/Fe:%s", bin_path), src_path, "-W4", "-D_CRT_SECURE_NO_WARNINGS"
# elif defined(__GNUC__) || defined(__GNUG__)
#  if defined(__cplusplus)
#   define VL_DEFAULT_REBUILD_URSELF(bin_path, src_path) "gcc", "-x", "c++", "-o", bin_path, src_path, "-Wall", "-Wextra"
#  else
#   define VL_DEFAULT_REBUILD_URSELF(bin_path, src_path) "gcc", "-x", "c", "-o", bin_path, src_path, "-Wall", "-Wextra"
#  endif
# elif defined(__clang__)
#  if defined(__cplusplus)
#   define VL_DEFAULT_REBUILD_URSELF(bin_path, src_path) "clang", "-x", "c++", "-o", bin_path, src_path, "-Wall", "-Wextra"
#  else
#   define VL_DEFAULT_REBUILD_URSELF(bin_path, src_path) "clang", "-x", "c", "-o", bin_path, src_path, "-Wall", "-Wextra"
#  endif
# elif defined(__TINYC__)
#  define VL_DEFAULT_REBUILD_URSELF(bin_path, src_path) "tcc", "-o", bin_path, src_path, "-Wall", "-Wextra"
# endif
#else
// not windows
# if defined(__cplusplus)
#  define VL_DEFAULT_REBUILD_URSELF(bin_path, src_path) "cc", "-x", "c++", "-o", bin_path, src_path, "-Wall", "-Wextra"
# else
#  define VL_DEFAULT_REBUILD_URSELF(bin_path, src_path) "cc", "-x", "c", "-o", bin_path, src_path, "-Wall", "-Wextra"
# endif
#endif

#ifndef VL_REBUILD_URSELF
// In case you just want to add something in, like a "-D" which works on every compiler the same
# define VL_REBUILD_URSELF(bin_path, src_path) VL_DEFAULT_REBUILD_URSELF(bin_path, src_path)
#endif

typedef enum {
    VL_ECHO,
    VL_INFO,
    VL_WARNING,
    VL_ERROR,
    VL_QUIET = 8, // in case you want to put something before
} vl_log_level;

// 0 is default so if none is chosen, use the current compiler
typedef enum {
#if COMPILER_GCC
    CCompiler_GCC = 0,
    CCompiler_Clang,
    CCompiler_MSVC,
    CCompiler_TCC,
#elif COMPILER_CLANG
    CCompiler_Clang = 0,
    CCompiler_GCC,
    CCompiler_MSVC,
    CCompiler_TCC,
#elif COMPILER_CL
    CCompiler_MSVC = 0,
    CCompiler_Clang,
    CCompiler_GCC,
    CCompiler_TCC,
#elif COMPILER_TCC
    CCompiler_TCC = 0,
    CCompiler_Clang,
    CCompiler_MSVC,
    CCompiler_GCC,
#endif
} vl_c_compiler;

typedef enum {
    Compile_Executable = 0,
    Compile_Object,
    Compile_DynamicLibrary,
    Compile_StaticLibrary,
} vl_compile_type;

typedef enum {
    Optimize_Nothing = 0,
    Optimize_Speed = 1, /* -O3 for gcc, clang, -O2 for msvc */
    Optimize_Size = 2, /* -Os for gcc, clang, msvc */
} vl_optimization_option;

typedef enum {
    VL_INSTALL_MODE_RELEASE,
    VL_INSTALL_MODE_RELEASE_WITH_DEBUG,
    VL_INSTALL_MODE_DEBUG,
} vl_install_mode;

typedef struct {
    const char **items;
    size_t count;
    size_t capacity;
} vl_file_paths;

typedef struct {
    char *items;
    size_t count;
    size_t capacity;
} string_builder;

typedef struct {
    vl_proc *items;
    size_t count;
    size_t capacity;
} vl_procs;

typedef struct {
    const char **items;
    size_t count;
    size_t capacity;
#if defined(_WIN32)
    // to know if you specified /link at some point
    bool msvc_linkflags;
#endif
} vl_cmd;

typedef struct {
    vl_c_compiler cc;
    vl_compile_type type;
    vl_optimization_option optimize;

    bool debug; /* Adds "-g", "-Zi" or nothing */
    bool incremental; /* only for msvc */
    bool gcSections; /* adds "-Wl,--gc-sections", "-opt:ref" or nothing */
    bool warnings; /* adds "-Wall -Wextra", "-W4" or nothing */
    bool warningsAsErrors; /* adds "-Werror", "-WX" or nothing */
    vl_file_paths sourceFiles;
    const char *output;
    const char *outputDir;
    vl_file_paths includePaths;
    vl_file_paths extraCompilerFlags;

    /* One of these will get chosen, use for disabling specific warnings, etc. */
    vl_file_paths extraMsvcFlags; /* msvc specific flags */
    vl_file_paths extraGccClangFlags; /* common gcc/clang/tcc flags */
    vl_file_paths extraGccFlags; /* gcc specific flags */
    vl_file_paths extraClangFlags; /* clang specific flags */

    vl_file_paths libPaths;
    vl_file_paths libs;
} vl_compile_ctx;

typedef struct {
    vl_c_compiler cc;
    vl_install_mode mode;
    const char *installDir; // if not specified, won't do `cmake --install`
    vl_file_paths libs;
    vl_file_paths extraCompilerFlags;
} vl_install_info;

struct VL_CopyDirectoryRecursively_opts {
    const char *src;
    const char *dst;
    const char *ext;
};

typedef struct {
    vl_cmd *cmd;
    // Run the command asynchronously appending its vl_proc to the provided vl_procs array
    vl_procs *async;
    // Maximum processes in the .async list.
    size_t maxProcs;
    // redirect to file. 'NUL' and '/dev/null' will work on both windows and linux
    const char *stdinPath;
    const char *stdoutPath;
    const char *stderrPath;
} vl_cmd_opts;

struct compiler_info_opts {
    vl_cmd *cmd;
    vl_c_compiler cc;
};

extern vl_log_level VL_MinimalLogLevel;

VLIBPROC void VL_Log(vl_log_level lvl, const char *fmt, ...) VL_PRINTF_FORMAT(2, 3);

VLIBPROC bool MkdirIfNotExist(const char *path);
VLIBPROC bool VL_CopyFile(const char *src, const char *dst);
#ifdef __cplusplus
/* CopyDirectoryRecursively(src, dst, ext) or (src) or (src, dst) */
#define VL_CopyDirectoryRecursively(src_path, ...) \
    VL_CopyDirectoryRecursively_Opt(VL_CopyDirectoryRecursively_opts{(src_path, __VA_ARGS__)})
#else
#define VL_CopyDirectoryRecursively(src_path, ...) \
    VL_CopyDirectoryRecursively_Opt((struct VL_CopyDirectoryRecursively_opts){.src = (src_path), __VA_ARGS__})
#endif
VLIBPROC bool VL_CopyDirectoryRecursively_Impl(const char *src_path, const char *dst_path, const char *ext);
VLIBPROC bool VL_CopyDirectoryRecursively_Opt(struct VL_CopyDirectoryRecursively_opts opt);
VLIBPROC bool VL_ReadDirectoryFilesRecursively(const char *parent, vl_file_paths *children);
VLIBPROC bool VL_ReadEntireDir(const char *parent, vl_file_paths *children);

VLIBPROC bool SbReadEntireFile(const char *path, string_builder *sb);
// Does not append null terminator to sb
VLIBPROC int SbAppendf(string_builder *sb, const char *fmt, ...) VL_PRINTF_FORMAT(2, 3);
VLIBPROC bool SbPadAlign(string_builder *sb, size_t size);

// Wait until the process has finished
VLIBPROC bool VL_ProcWait(vl_proc proc);

// Pretty hard to understand, so it's marked as private
VLIBPROC int VL__ProcWaitAsync(vl_proc proc, int ms);

// Wait until all the processes have finished
VLIBPROC bool VL_ProcsWait(vl_procs procs);

// Wait until all the processes have finished and empty the procs array.
VLIBPROC bool VL_ProcsFlush(vl_procs *procs);

// Render a string representation of a command into a string builder. Keep in mind the the
// string builder is not NULL-terminated by default. Use SbAppendNull if you plan to
// use it as a C string.
VLIBPROC void VL_CmdRender(vl_cmd cmd, string_builder *render);

VLIBPROC bool CmdRun_Opt(vl_cmd_opts opt);

VLIBPROC int VL_GetCountProcs(void);

VLIBPROC vl_proc VL_CmdStartProcess(vl_cmd cmd, vl_fd *fdin, vl_fd *fdout, vl_fd *fderr, bool render);

VLIBPROC char *temp_sprintf(const char *fmt, ...) VL_PRINTF_FORMAT(1, 2);

// Given any path returns the last part of that path.
// "/path/to/a/file.c" -> "file.c"; "/path/to/a/directory" -> "directory"
VLIBPROC const char *VL_PathName(const char *path);

// same as VL_MoveFile
#define VL_Rename(old, New) VL_MoveFile(old, New)

// Changes the filename of `old` to `New`
VLIBPROC bool VL_MoveFile(const char *old, const char *New);

VLIBPROC const char *VL_temp_GetCurrentDir(void);
VLIBPROC bool VL_SetCurrentDir(const char *path);
// Returns you the directory part of the path allocated on the temporary storage.
VLIBPROC char *VL_temp_DirName(const char *path);
VLIBPROC char *VL_temp_FileName(const char *path);
VLIBPROC char *VL_temp_FileExt(const char *path);
VLIBPROC char *VL_temp_RunningExecutablePath(void);

// Only checks the filetime of all the input files vs output file
#define VL_NeedsRebuild(out, in, ...) VL_NeedsRebuild_Impl(out, ((const char*[]){in, __VA_ARGS__}), sizeof((const char*[]){in, __VA_ARGS__})/sizeof(const char*))
VLIBPROC int VL_NeedsRebuild_Impl(const char *output_path, const char **input_paths, size_t input_paths_count);

VLIBPROC void VL_cc_Opt(struct compiler_info_opts opt);
#define VL_cc(Cmd, ...) VL_cc_Opt((struct compiler_info_opts){.cmd = (Cmd), __VA_ARGS__})

VLIBPROC void VL_ccWarnings_Opt(struct compiler_info_opts opt);
#define VL_ccWarnings(Cmd, ...) VL_ccWarnings_Opt((struct compiler_info_opts){.cmd = (Cmd), __VA_ARGS__})

VLIBPROC void VL_ccWarningsAsErrors_Opt(struct compiler_info_opts opt);
#define VL_ccWarningsAsErrors(Cmd, ...) VL_ccWarningsAsErrors_Opt((struct compiler_info_opts){.cmd = (Cmd), __VA_ARGS__})

VLIBPROC void VL_ccOutput_Opt(struct compiler_info_opts opt, const char *output);
#define VL_ccOutput(Cmd, out, ...) VL_ccOutput_Opt((struct compiler_info_opts){.cmd = (Cmd), __VA_ARGS__}, out)

VLIBPROC void VL_ccDebug_Opt(struct compiler_info_opts opt);
#define VL_ccDebug(Cmd, ...) VL_ccDebug_Opt((struct compiler_info_opts){.cmd = (Cmd), __VA_ARGS__})

VLIBPROC void VL_ccLib_Opt(struct compiler_info_opts opt, const char *lib);
#define VL_ccLib(Cmd, lib, ...) VL_ccLib_Opt((struct compiler_info_opts){.cmd = (Cmd), __VA_ARGS__}, lib)

VLIBPROC void VL_ccIncludepath_Opt(struct compiler_info_opts opt, const char *includepath);
#define VL_ccIncludePath(Cmd, includepath, ...) VL_ccLibpath_Opt((struct compiler_info_opts){.cmd = (Cmd), __VA_ARGS__}, includepath)

VLIBPROC void VL_ccLibpath_Opt(struct compiler_info_opts opt, const char *libpath);
#define VL_ccLibpath(Cmd, libpath, ...) VL_ccLibpath_Opt((struct compiler_info_opts){.cmd = (Cmd), __VA_ARGS__}, libpath)

/* Example usage:
```c
vl_cmd cmd = {0};
vl_compile_ctx ctx = {
    .debug = true,
    .warnings = true,
    .sourceFiles = VL_GetDaStrSlice("main.c"),
    .output = "example", // extension is added in VL_CCompile()
};
// default output is executable
if(!VL_CCompile(&cmd, &ctx)) {
    fprintf(stderr, "Failed to compile main.c\n");
}
```
 */
VLIBPROC bool VL_CCompile_Opt(vl_compile_ctx *ctx, vl_cmd_opts opt);
#define VL_CCompile(Cmd, ctx, ...) \
    VL_CCompile_Opt((ctx), (vl_cmd_opts){.cmd = (Cmd), __VA_ARGS__})

// Checks the filetime of all input files and all files #included by them
VLIBPROC int VL_Needs_C_Rebuild(vl_cmd *cmd, vl_compile_ctx *ctx);

/* Used internally in VL_CCompile */
VLIBPROC char *VL_GetFilePathFromCompileCtx(vl_compile_ctx *ctx);

/* Dependencies:
· git: used to clone SDL repo
> On linux - make sure you have installed: https://wiki.libsdl.org/SDL3/README-linux#build-dependencies
> On windows - cmake: used to build & install SDL

> Directory structure made by this function:
 dynamic_libs
 include
 └───SDL3
 lib
 vendor
 ├───SDL
 ├───SDL-build-clang
 ├───SDL-build-gcc
 └───SDL-build-msvc
 *depending on what compiler was chosen it will use vendor/SDL-build-[clang|gcc|msvc]

Usage:
```c
vl_cmd cmd = {0};
vl_install_info sdlInfo = {
    .mode = VL_INSTALL_MODE_RELEASE, // default to RELEASE
    .cc = CCompiler_MSVC, // default to current compiler
};
if(!Install_SDL3(&cmd, &sdlInfo)) {
    VL_Log(VL_ERROR, "Could not install SDL3");
    return -1;
}

vl_compile_ctx ctx = {
    .cc = CCompiler_MSVC,
    .debug = true,
    .warnings = true,
    .sourceFiles = VL_GetDaStrSlice("main.c"),
    .output = "example",
    .includePaths = VL_GetDaStrSlice("include"),
    .extraCompilerFlags = sdlInfo.extraCompilerFlags, // used for rpath
    .libs = sdlInfo.libs,
    .libPaths = VL_GetDaStrSlice("lib"),
};
if(!VL_CCompile(&cmd, &ctx)) {
    VL_Log(VL_ERROR, "Failed to compile main.c");
    return -1;
}

VL_InstallInfoFree(sdlInfo); // remember to free!
```
**/
bool Install_SDL3(vl_cmd *cmd, vl_install_info *info);

VLIBPROC void VL__GoRebuildUrself(int argc, char **argv, const char **src_paths, size_t path_count);

#ifdef __cplusplus
template<typename... Args>
static inline void VL_CppWrapper_GoRebuildUrself(int argc, char **argv, Args... sourceFiles)
{
    const char *src[] = { sourceFiles... };
    VL__GoRebuildUrself(argc, argv, src, sizeof(src)/sizeof(src[0]));
}
#define VL_GO_REBUILD_URSELF(argc, argv, ...) VL_CppWrapper_GoRebuildUrself(argc, argv, __FILE__, __VA_ARGS__)
#else
#define VL_GO_REBUILD_URSELF(argc, argv, ...) VL__GoRebuildUrself(argc, argv, ((const char*[]){__FILE__, __VA_ARGS__}), sizeof((const char*[]){__FILE__, __VA_ARGS__})/sizeof(const char*))
#endif

#if defined(_WIN32)
VLIBPROC char *Win32_ErrorMessage(uint32_t err);
#endif

#define DaReserve(da, ExpectedCapacity)                                                  \
    do {                                                                                 \
        if((ExpectedCapacity) > (da)->capacity) {                                        \
            if((da)->capacity == 0) {                                                    \
                VL_AssertMsg((da)->count == 0,                                           \
                  "Error: the dyn array has a count > 0 but a 0 capacity\n"              \
                  "A possible cause is VL_GetSlice. It should only be used when not resizing"); \
                (da)->capacity = VL_DA_INIT_CAP;                                         \
            }                                                                            \
            while((ExpectedCapacity) > (da)->capacity) {                                 \
                (da)->capacity *= 2;                                                     \
            }                                                                            \
            (da)->items = VL_DECLTYPE_CAST((da)->items)VL_realloc((da)->items, (da)->capacity * sizeof(*(da)->items)); \
            VL_Assert((da)->items != NULL && "Buy more RAM lol");                        \
        }                                                                                \
    } while(0)

#define DaAppendMany(da, NewItems, NewItemCount)                                        \
    do {                                                                                \
        DaReserve((da), (da)->count + (NewItemCount));                                  \
        memcpy((da)->items + (da)->count, (NewItems), (NewItemCount)*sizeof(*(da)->items)); \
        (da)->count += (NewItemCount);                                                  \
    } while(0)

#define DaAppend(da, item)                   \
    do {                                     \
        DaReserve((da), (da)->count + 1);    \
        (da)->items[(da)->count++] = (item); \
    } while(0)

#define DaFree(da) VL_free((da).items)
#define DaRemoveUnordered(da, i)                     \
    do {                                             \
        size_t j = (i);                              \
        VL_Assert(j < (da)->count);                  \
        (da)->items[j] = (da)->items[--(da)->count]; \
    } while(0)

#define DaForeach(Type, it, da) for(Type *it = (da)->items; it < (da)->items + (da)->count; ++it)

#define SbAppendBuf(sb, buf, size) DaAppendMany(sb, buf, size)
// does not include null character
#define SbAppendCstr(sb, cstr) do { \
        const char *s = (cstr);     \
        size_t n##_##__LINE__ = strlen(s);   \
        DaAppendMany(sb, s, n##_##__LINE__); \
    } while (0)

#define SbAppendNull(sb) DaAppend(sb, 0)
#define SbFree(sb) VL_free((sb).items)

#ifdef __cplusplus
/* '/dev/null' on windows will be automatically changed to 'NUL' and vice versa */
#define CmdRun(Cmd, ...) CmdRun_Opt(vl_cmd_opts{(Cmd), __VA_ARGS__})

template<typename... Args>
static inline void VL_CppWrapper_CmdAppend(vl_cmd *cmd, Args... strs)
{
    const char *args[] = { strs... };
    DaAppendMany(cmd, args, sizeof(args)/sizeof(args[0]));
}
#define CmdAppend(cmd, ...) VL_CppWrapper_CmdAppend(cmd, __VA_ARGS__)
#else
/* '/dev/null' on windows will be automatically changed to 'NUL' and vice versa */
#define CmdRun(Cmd, ...) CmdRun_Opt((vl_cmd_opts){.cmd = (Cmd), __VA_ARGS__})

#define CmdAppend(cmd, ...) \
    DaAppendMany(cmd, \
                  ((const char*[]){__VA_ARGS__}), \
                  (sizeof((const char*[]){__VA_ARGS__})/sizeof(const char*)))
#endif

#define CmdExtend(cmd, other_cmd) \
    DaAppendMany(cmd, (other_cmd)->items, (other_cmd)->count)

#define CmdFree(cmd) VL_free(cmd.items)

#define VL_InstallInfoFree(info) DaFree(info.libs); DaFree(info.extraCompilerFlags)

#endif // VL_BUILD_H
#ifndef VL_SERIALIZE_H
#define VL_SERIALIZE_H

/*
file: vl_serialize.h
date: 14 Dec. 2026
author: Víctor López Cortés
version: 1.3.3
licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
dependencies: at least vl_build
*/

#include <math.h>
#include <float.h> /* NAN */
#include <stdint.h>
#include <stdbool.h>

#ifndef SERIALIZE_PROC
#define SERIALIZE_PROC VLIBPROC
#endif // SERIALIZE_PROC

/* This library will only print utf8 strings */

// TODO: Remove trailing newlines (at the end) of TOML generation

#ifndef DEFAULT_PARSE_CHUNK_SIZE
#define DEFAULT_PARSE_CHUNK_SIZE 4096
#endif // DEFAULT_PARSE_CHUNK_SIZE

#ifndef MIN_PARSE_CHUNK_SIZE
#define MIN_PARSE_CHUNK_SIZE 1024
#endif // MIN_PARSE_CHUNK_SIZE

#if DEFAULT_PARSE_CHUNK_SIZE < MIN_PARSE_CHUNK_SIZE
#error MIN_PARSE_CHUNK_SIZE must be less than DEFAULT_PARSE_CHUNK_SIZE
#endif

typedef enum {
    SerializeType_JSON,
    SerializeType_C99_Initializer,
    SerializeType_XML,
    SerializeType_TOML,
} vl_serialize_type;

typedef enum {
    SerializeScope_Object,
    SerializeScope_Array,
} vl_serialize_scope_type;

typedef struct {
    vl_serialize_scope_type type;
    bool prev_needs_comma;
    bool did_key;
    bool scope_needs_newline; /* for TOML */
    view current_elem;
    view array_elem_name;
    uint32_t array_elem_idx;
} vl_serialize_scope;

typedef struct {
    vl_serialize_type type;
    uint8_t indent;
    const char *float_fmt; // default is "%lf"
} GetSerializeContext_opts;

typedef struct {
    vl_serialize_type type;
    const char *buffer;
    uint32_t buffer_size;
    const char *filename;
} GetDeserializeContext_opts;

typedef struct vl_serialize_context vl_serialize_context;
struct vl_serialize_context {
    vl_serialize_type type;
    bool is_serializing; /* is serialize/deserialize context */
    string_builder output;

    struct {
        vl_serialize_scope *items;
        size_t count;
        size_t capacity;
    } scopes;

    union {
        struct {
            view current_elem;
            const char *float_fmt;
            uint8_t indent;
            bool should_quote_strings;
            
            union {
                struct {
                    bool ignore_element_begin;
                    bool done_first_object;
                    bool should_push_scope;
                    vl_serialize_scope_type scope_type_to_push;
                    size_t count_non_newline_scopes;
                } TOML;
                struct {
                    bool should_pop_scope;
                } XML;
            } as;
        } serialize;

        struct {
            vl_file_chunk file_chunk;
            const char *filename;
            size_t current_chunk_size;
            size_t used_buffer_size;

            bool fatal_error;
            bool must_free_chunk_buffer;
        } deserialize;
    } as;

    bool (*ObjectBegin)(vl_serialize_context *ctx);
    bool (*AttributeNameView)(vl_serialize_context *ctx, view *name);
    bool (*ObjectEnd)(vl_serialize_context *ctx);
    bool (*ArrayBeginView)(vl_serialize_context *ctx, view name);
    bool (*ArrayEnd)(vl_serialize_context *ctx);

    bool (*SerializeNull)(vl_serialize_context *ctx);
    bool (*SerializeOpBool)(vl_serialize_context *ctx, bool *val);
    bool (*SerializeOpInt)(vl_serialize_context *ctx, int64_t *val);
    bool (*SerializeOpFloat)(vl_serialize_context *ctx, double *val);
    bool (*SerializeOpString)(vl_serialize_context *ctx, char **val);
    bool (*SerializeOpView)(vl_serialize_context *ctx, view *val);

    // Internals
    void (*ElementBegin)(vl_serialize_context *ctx);
    void (*ElementEnd)(vl_serialize_context *ctx);
};

struct VL_ArrayBegin_opts {
    vl_serialize_context *ctx;
    const char *elem_name; /* array elements name, used in XML generation */
};

#define VL_ObjectBegin(serialize_ctx) ((serialize_ctx)->ObjectBegin(serialize_ctx))
/* When deserializing:
   Returns the Attribute name in `v`. Checks if it's the same name as what was given if `v.count` is not 0
*/
#define VL_AttributeNameView(serialize_ctx, v) ((serialize_ctx)->AttributeNameView((serialize_ctx), v))
#define VL_ObjectEnd(serialize_ctx) ((serialize_ctx)->ObjectEnd(serialize_ctx))
#define VL_ArrayBegin(serialize_ctx, ...) VL_ArrayBegin_Impl((struct VL_ArrayBegin_opts){.ctx = (serialize_ctx), __VA_ARGS__})
#define VL_ArrayEnd(serialize_ctx) ((serialize_ctx)->ArrayEnd(serialize_ctx))

#define VL_SerializeNull(serialize_ctx) ((serialize_ctx)->SerializeNull(serialize_ctx))
#define VL_SerializeOpBool(serialize_ctx, val) ((serialize_ctx)->SerializeOpBool((serialize_ctx), val))
#define VL_SerializeOpInt(serialize_ctx, val) ((serialize_ctx)->SerializeOpInt((serialize_ctx), val))
#define VL_SerializeOpFloat(serialize_ctx, val) ((serialize_ctx)->SerializeOpFloat((serialize_ctx), val))
/* returns a strndup to VL_SerializeOpView in val */
#define VL_SerializeOpString(serialize_ctx, val) ((serialize_ctx)->SerializeOpString((serialize_ctx), val))
/* returns a slice to data in val */
#define VL_SerializeOpView(serialize_ctx, val) ((serialize_ctx)->SerializeOpView((serialize_ctx), val))

SERIALIZE_PROC vl_serialize_context GetSerializeContext_Impl(GetSerializeContext_opts opt);
SERIALIZE_PROC vl_serialize_context GetDeserializeContext_Impl(GetDeserializeContext_opts opt);

#ifdef __cplusplus
#define GetSerializeContext(Type, ...) \
    GetSerializeContext_Impl(GetSerializeContext_opts{(Type), __VA_ARGS__})

#define GetDeserializeContext(Type, ...) \
    GetDeserializeContext_Impl(GetDeserializeContext_opts{(Type), __VA_ARGS__})
#else
#define GetSerializeContext(Type, ...) \
    GetSerializeContext_Impl((GetSerializeContext_opts){.type = (Type), __VA_ARGS__})

#define GetDeserializeContext(Type, ...) \
    GetDeserializeContext_Impl((GetDeserializeContext_opts){.type = (Type), __VA_ARGS__})
#endif

/* clear the memory used to reuse it for some other serialization/deserialization */
SERIALIZE_PROC void VL_SerializeClear(vl_serialize_context *ctx);
/* free the context, serialization or deserialization */
SERIALIZE_PROC void VL_SerializeFree(vl_serialize_context *ctx);

SERIALIZE_PROC bool VL_ArrayBegin_Impl(struct VL_ArrayBegin_opts opt);

SERIALIZE_PROC bool VL_SerializeAttributeName(vl_serialize_context *ctx, const char *name);
SERIALIZE_PROC bool VL_SerializeAttributeNameView(vl_serialize_context *ctx, view name);

#define VL_ExpectAttributeName(ctx, name) VL_SerializeAttributeName(ctx, name)
#define VL_ExpectAttributeNameView(ctx, name) VL_SerializeAttributeNameView(ctx, name)

SERIALIZE_PROC void VL_SerializeBool(vl_serialize_context *ctx, bool b);
SERIALIZE_PROC void VL_SerializeInt(vl_serialize_context *ctx, int64_t val);

// TODO: More floating point printing options?
SERIALIZE_PROC void VL_SerializeFloat(vl_serialize_context *ctx, double val);

SERIALIZE_PROC void VL_SerializeString(vl_serialize_context *ctx, const char *s);
SERIALIZE_PROC void VL_SerializeView(vl_serialize_context *ctx, view v);

#endif // VL_SERIALIZE_H
#ifndef VL_MISC_H
#define VL_MISC_H

/*
file: vl_misc.h
date: 14 Dec. 2026
author: Víctor López Cortés
version: 1.0
licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
*/

#if defined(RADDBG_MARKUP_H) && defined(_MSC_VER)
#if defined(VL_STRING_VIEW_H)
raddbg_type_view(view, text(array($.items, $.count)));
#endif

#if defined(VL_BUILD_H)
raddbg_type_view(vl_file_paths, text(array($.items, $.count)));
raddbg_type_view(string_builder, text(array($.items, $.count)));
raddbg_type_view(vl_procs, text(array($.items, $.count)));
raddbg_type_view(vl_cmd, text(array($.items, $.count)));
#endif

// TODO: More stuff here...

#if defined(SDL_h_)
raddbg_type_view(SDL_Surface, $.format == SDL_PixelFormat.SDL_PIXELFORMAT_RGBA32 ? 
    bitmap($.pixels, $.w, $.h, RGBA32) : $);
#endif
#endif // RADDBG_MARKUP_H

#endif // VL_MISC_H


#ifdef VICLIB_IMPLEMENTATION
/*
file: vl_base_defines.c
date: 12 Dec. 2026
author: Víctor López Cortés
version: 1.0
licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
*/

struct vl_globalcontext VL_globalContext;


#if defined(VL_NEED_STRING_H_IMPLEMENTATION)

/*
file: vl_intrinsics.c
date: 12 Dec. 2026
author: Víctor López Cortés
version: 1.0
licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
*/

#include <stddef.h> /* size_t */

#define VICLIB_MEMCPY_ALIGN (sizeof(size_t)-1)

VLIBPROC void mem_copy_non_overlapping(void *dst, const void *src, size_t len)
{
    u8 *d = (u8*)dst;
    const u8 *s = (const u8*)src;
    if(((uintptr_t)d & VICLIB_MEMCPY_ALIGN) != ((uintptr_t)s & VICLIB_MEMCPY_ALIGN))
        goto misaligned;

    for(; ((uintptr_t)d & VICLIB_MEMCPY_ALIGN) && len != 0; len--) *d++ = *s++;
    if(len != 0) {
        size_t *wideDst = (size_t*)d;
        const size_t *wideSrc = (const size_t*)s;

        for(; len >= sizeof(size_t); len -= sizeof(size_t)) *wideDst++ = *wideSrc++;
        d = (u8*)wideDst;
        s = (const u8*)wideSrc;
misaligned:
        for(; len != 0; len--) *d++ = *s++;
    }
}

#undef VICLIB_MEMCPY_ALIGN

VLIBPROC void mem_copy(void *dst, const void *src, size_t len)
{
    u8 *d = (u8*)dst;
    const u8 *s = (const u8*)src;

    if((uintptr_t)dst == (uintptr_t)src) return;
    if((uintptr_t)s-(uintptr_t)d-len <= -2*len) {
        mem_copy_non_overlapping(d, s, len);
        return;
    }

    if(d < s) {
#if COMPILER_GCC
		if((uintptr_t)s % sizeof(size_t) == (uintptr_t)d % sizeof(size_t)) {
			while((uintptr_t)d % sizeof(size_t)) {
				if(!len--) return;
				*d++ = *s++;
			}
            __attribute__((__may_alias__)) size_t *wideDst = (size_t*)d;
            __attribute__((__may_alias__)) size_t *wideSrc = (size_t*)s;
			for(; len >= sizeof(size_t); len -= sizeof(size_t)) *d++ = *s++;
            d = (u8*)wideDst;
            s = (const u8*)wideSrc;
        }
#endif
		for(; len; len--) *d++ = *s++;
    } else {
#if COMPILER_GCC
		if((uintptr_t)s % sizeof(size_t) == (uintptr_t)d % sizeof(size_t)) {
			while((uintptr_t)(d + len) % sizeof(size_t)) {
				if(!len--) return;
				d[len] = s[len];
			}
			while(len >= sizeof(size_t)) {
                len -= sizeof(size_t);
                *(__attribute__((__may_alias__)) size_t*)(d + len) = 
                    *(__attribute__((__may_alias__)) size_t*)(s + len);
            }
        }
#endif
		while(len) len--, d[len] = s[len];
    }
}

VLIBPROC void mem_zero(void *data, size_t len)
{
    size_t i;

    if ((uintptr_t)data % sizeof(size_t) == 0 &&
        len % sizeof(size_t) == 0) {
        size_t *d = (size_t*)data;

        for(i = 0; i < len/sizeof(size_t); i++) {
            d[i] = 0;
        }
    }
    else {
        char *d = (char*)data;

        for(i = 0; i < len; i++) {
            d[i] = 0;
        }
    }
}

VLIBPROC int mem_compare(const void *str1, const void *str2, size_t count)
{
    const unsigned char *s1 = (const unsigned char*)str1;
    const unsigned char *s2 = (const unsigned char*)str2;

    for(;count-- > 0;) {
        if(*s1++ != *s2++)
            return s1[-1] - s2[-1];
    }
    return 0;
}

VLIBPROC size_t VL_strlen(const char *s)
{
    size_t n = 0;
    for(; *s != 0; s++) n++;
    return n;
}

#endif // defined(VL_NEED_STRING_H_IMPLEMENTATION)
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

/*
file: vl_string_view.c
date: 12 Dec. 2026
author: Víctor López Cortés
version: 1.0
licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
*/

bool VL_isspace(int character)
{
    char c = (char)character;
    return(c == ' ' || c == '\n' || c == '\t' ||
           c == '\v' || c == '\f' || c == '\r');
}

VIEWPROC view ViewFromParts(const char *data, size_t length)
{
    view v;
    v.items = data;
    v.count = length;
    return v;
}

VIEWPROC view ViewFromCstr(const char *cstr)
{
    view v;
    v.items = cstr;
    v.count = strlen(cstr);
    return v;
}

VIEWPROC view ViewSlice(view a, size_t start, size_t end)
{
    VL_AssertMsg(start <= end, "start must be smaller or equal to end");
    VL_AssertMsg(end <= a.count, "end must be less or equal to the source view count");
    return ViewFromParts(a.items + start, end - start);
}

VIEWPROC view ViewTrimLeft(view v)
{
    size_t i = 0;
    for(;i < v.count && VL_isspace(v.items[i]);) i += 1;

    return ViewFromParts((const char*)(v.items + i), v.count - i);
}
VIEWPROC view ViewTrimRight(view v)
{
    size_t i = 0;
    for(;i < v.count && VL_isspace(v.items[v.count - 1 - i]);) i += 1;

    return ViewFromParts((const char*)v.items, v.count - i);
}
VIEWPROC view ViewTrim(view v)
{
    return ViewTrimRight(ViewTrimLeft(v));
}

VIEWPROC int ViewCompare(view a, view b)
{
    char res = 0;
    for(size_t i = 0; i < min(a.count, b.count); i++)
    {
        res = a.items[i] - b.items[i];
        if(res != 0) return res;
    }
    return (int)a.count - (int)b.count;
}

VIEWPROC bool ViewEq(view a, view b)
{
    if(a.count != b.count) return false;
    else return mem_compare(a.items, b.items, a.count) == 0;
}

VIEWPROC bool ViewStartsWith(view v, view start)
{
    if(start.count > v.count) return false;
    else return ViewEq(ViewFromParts(v.items, start.count), start);
}

VIEWPROC bool ViewChopStartsWith(view *v, view start)
{
    bool found = ViewStartsWith(*v, start);
    if(found) {
        v->items += start.count;
        v->count -= start.count;
    }
    return found;
}

VIEWPROC const char *ViewFind(view haystack, view needle)
{
    if(needle.count == 0) return haystack.items;
    if(needle.count > haystack.count) return (const char*)0;
    else if(needle.count == haystack.count) {
        return mem_compare(haystack.items, needle.items, haystack.count) == 0 ?
            haystack.items : 0;
    }

    size_t i = 0;
    for(; i < haystack.count && haystack.items[i] != needle.items[0]; i++);
    if(i == haystack.count || needle.count == 1) return (const char*)0;
    haystack.items += i;
    haystack.count -= i;
    if(haystack.count < needle.count) return (const char*)0;

    // Stolen from the musl's implementation of memmem
    switch(needle.count) {
        case 2: {
            // twobyte_memmem
            uint16_t nw = needle.items[0] << 8 | needle.items[1];
            uint16_t hw = haystack.items[0] << 8 | haystack.items[1];
            for (haystack.items += 2, haystack.count -= 2; haystack.count; haystack.count--, hw = hw << 8 | *haystack.items++)
                if(hw == nw) return (const char*)(haystack.items - 2);
            return hw == nw ? (const char*)(haystack.items - 2) : (const char*)0;
        } break;

        case 3: {
            // threebyte_memmem
            uint32_t nw = (uint32_t)needle.items[0] << 24 | needle.items[1] << 16 | needle.items[2] << 8;
            uint32_t hw = (uint32_t)haystack.items[0] << 24 | haystack.items[1] << 16 | haystack.items[2] << 8;
            for (haystack.items += 3, haystack.count -= 3; haystack.count; haystack.count--, hw = (hw | *haystack.items++) << 8)
                if (hw == nw) return (const char*)(haystack.items - 3);
            return hw == nw ? (const char*)(haystack.items - 3) : (const char*)0;
        } break;

        case 4: {
            // fourbyte_memmem
            uint32_t nw = (uint32_t)needle.items[0] << 24 | needle.items[1] << 16 | needle.items[2] << 8 | needle.items[3];
            uint32_t hw = (uint32_t)haystack.items[0] << 24 | haystack.items[1] << 16 | haystack.items[2] << 8 | haystack.items[3];
            for (haystack.items += 4, haystack.count -= 4; haystack.count; haystack.count--, hw = hw << 8 | *haystack.items++)
                if (hw == nw) return (const char*)(haystack.items - 4);
            return hw == nw ? (const char*)(haystack.items - 4) : (const char*)0;
        } break;
    }

    // twoway_memmem
    // TODO
    for(i = 0; i < haystack.count - needle.count; i++) {
        if(mem_compare(haystack.items + i, needle.items, needle.count) == 0)
            return (const char*)(haystack.items + i);
    }
    return (const char*)0;
}

VIEWPROC bool ViewFindChop(view *haystack, view needle, view *chopped)
{
    const char *s = ViewFind(*haystack, needle);
    if(s) {
        size_t count = s - haystack->items;
        if(chopped) {
            chopped->items = haystack->items;
            chopped->count = count;
        }
        haystack->items = s + needle.count;
        haystack->count -= count + needle.count;
        return true;
    }
    return false;
}

VIEWPROC bool ViewFindCharacter(view v, char c, size_t *n)
{
    for(size_t i = 0; i < v.count; i++) {
        if(v.items[i] == c) {
            if(n) *n = i;
            return true;
        }
    }
    return false;
}

VIEWPROC bool ViewFindChopCharacter(view *v, char c, view *chopped)
{
    size_t count;
    bool found = ViewFindCharacter(*v, c, &count);
    if(found) {
        if(chopped) {
            chopped->items = v->items;
            chopped->count = count;
        }
        // skip the character
        v->items = v->items + count + 1;
        v->count -= count + 1;
    }
    return found;
}

VIEWPROC bool ViewEndsWith(view v, view end)
{
    if(end.count > v.count) return false;
    else return ViewEq(ViewFromParts(v.items + v.count - end.count, end.count), end);
}

VIEWPROC view ViewChopByDelim(view *v, char delim)
{
    size_t i = 0;
    for(;i < v->count && v->items[i] != delim;) i += 1;

    view Result = ViewFromParts((const char*)v->items, i);

    if(i < v->count) {
        v->count -= i + 1;
        v->items += i + 1;
    }
    else {
        v->count -= i;
        v->items += i;
    }

    return Result;
}

VIEWPROC view ViewChopByLine(view *v)
{
    size_t moveLen = 1;
    size_t i = 0;
    for(;i < v->count && v->items[i] != '\n';) i += 1;
    if(v->items[i-1] == '\r') {
        moveLen = 2;
        i--;
    }

    view Result = ViewFromParts((const char*)v->items, i);

    if(i < v->count) {
        v->count -= i + moveLen;
        v->items += i + moveLen;
    }
    else {
        v->count -= i;
        v->items += i;
    }

    return Result;
}

VIEWPROC view ViewChopByAnyDelim(view *v, view delims, char *delimiter)
{
    view Result;
    if(delimiter) *delimiter = 0;

    size_t i = 0;
    for(; i < v->count; i++) {
        for(size_t j = 0; j < delims.count; j++)
            if(delims.items[j] == v->items[i]) {
                if(delimiter) *delimiter = v->items[i];
                goto done;
            }
    }

done:
    Result = ViewFromParts((const char*)v->items, i);

    if(i < v->count) {
        v->count -= i + 1;
        v->items += i + 1;
    }
    else {
        v->count -= i;
        v->items += i;
    }

    return Result;
}

VIEWPROC view ViewChopByView(view *v, view delim)
{
    view Window = ViewFromParts((const char*)v->items, delim.count);
    size_t i = 0;
    for(; i + delim.count < v->count && !ViewEq(Window, delim);) {
        i++;
        Window.items++;
    }

    view Result = ViewFromParts((const char*)v->items, i);

    if(i + delim.count == v->count) {
        // include last <delim.count> characters if they aren't
        //  equal to delim
        Result.count += delim.count;
    }

    v->items += i + delim.count;
    v->count -= i + delim.count;

    return Result;
}

VIEWPROC view ViewChopLeft(view *v, size_t n)
{
    if(n > v->count) n = v->count;

    view Result = ViewFromParts((const char*)v->items, n);
    v->items += n;
    v->count -= n;

    return Result;
}

VIEWPROC view ViewChopRight(view *v, size_t n)
{
    if(n > v->count) n = v->count;

    view Result = ViewFromParts((const char*)(v->items + v->count - n), n);
    v->count -= n;

    return Result;
}

static int VL_digit_val(int c)
{
    int v = 16;
    if(c >= '0' && c <= '9') {
        v = c - '0';
    }
    else if(c >= 'a' && c <= 'z') {
        v = c - 'a' + 10;
    }
    else if(c >= 'A' && c <= 'Z') {
        v = c - 'A' + 10;
    }
    return v;
}

VIEWPROC bool ViewParseS64(view v, s64 *result, view *remaining)
{
    VL_AssertMsg(result != 0, "Result parameter must be a valid pointer");
    v = ViewTrimLeft(v);
    if(v.count == 0) return false;

    bool Neg = false;
    if(v.count > 1) {
        if(v.items[0] == '-') {
            Neg = true;
            v.items++;
            v.count--;
        } else if(v.items[0] == '+') {
            v.items++;
            v.count--;
        }
    }

    int Base = 10;
    // try to parse a prefix
    if(v.count > 2 && v.items[0] == '0') {
        if(v.items[1] == 'b' || v.items[1] == 'B') {
            Base = 2; v.items += 2; v.count -= 2;
        } else if(v.items[1] == 'o') {
            Base = 8; v.items += 2; v.count -= 2;
        } else if(v.items[1] == 'd') {
            Base = 10; v.items += 2; v.count -= 2;
        } else if(v.items[1] == 'z') {
            Base = 12; v.items += 2; v.count -= 2;
        } else if(v.items[1] == 'x' || v.items[1] == 'X') {
            Base = 16; v.items += 2; v.count -= 2;
        }
    }

    int Digit = VL_digit_val((int)v.items[0]);
    if(Digit >= Base) return false;

    s64 Value = 0;
    int j = 0;
    for(; j < (int)v.count; j++) {
        char c = v.items[j];
        if(c != '_') {
            Digit = VL_digit_val((int)c);
            if(Digit >= Base) {
                // invalid digit
                break;
            }
            Value *= Base;
            Value += Digit;
        }
    }

    if(Neg) Value = -Value;
    *result = Value;
    if(remaining) {
        remaining->items = v.items + (size_t)j;
        remaining->count = v.count - (size_t)j;
    }

    return true;
}

// TODO: Better exponent parsing
int ViewParseF64(view v, f64 *result, view *remaining)
{
    VL_AssertMsg(result != 0, "Result parameter must be a valid pointer");
    v = ViewTrimLeft(v);
    if(v.count == 0) return PARSE_FAIL;
    bool DecimalPart = false;

    bool Neg = false;
    if(v.count > 1) {
        if(v.items[0] == '-') {
            Neg = true;
            v.items++;
            v.count--;
        } else if(v.items[0] == '+') {
            v.items++;
            v.count--;
        }
    }

    if(v.count > 1 && v.items[0] == '.') {
        DecimalPart = true;
        v.items++;
        v.count--;
    }

    if(*v.items > '9' || *v.items < '0') return PARSE_FAIL;

    double Val = 0.0;
    double Multiplier = 1.0;

    bool FoundExponent = false;
    view ExponentStr;
    size_t j = 0;
    for(; j < v.count; j++) {
        char c = v.items[j];
        if(c == '.') {
            DecimalPart = true;
            if(j+1 < v.count && (v.items[j+1] > '9' || v.items[j+1] < '0')) {
                break;
            }
        } else if(c == 'e' || c == 'E') {
            // Try to parse exponent
            // Not sure how I feel about this, there probably is a better way to do this
            ExponentStr = ViewFromParts(v.items + j + 1, v.count - j - 1);

            bool Prefixed = false;
            bool ExpNeg = false;
            if(ExponentStr.count > 1) {
                if(ExponentStr.items[0] == '-') {
                    Prefixed = true;
                    ExpNeg = true;
                    ExponentStr.items++;
                    ExponentStr.count--;
                } else if(ExponentStr.items[0] == '+') {
                    Prefixed = true;
                    ExponentStr.items++;
                    ExponentStr.count--;
                }
            }

            if(ExponentStr.count < 1) break;
            if(*ExponentStr.items > '9' || *ExponentStr.items < '0') break;
            
            FoundExponent = true;
            size_t ExpEnd = 0;
            for(; ExpEnd < ExponentStr.count; ExpEnd++) {
                if(ExponentStr.items[ExpEnd] > '9' || ExponentStr.items[ExpEnd] < '0') break;
            }

            double ExpMultiplier = 10.0;
            int charVal = ExponentStr.items[ExpEnd - 1] - '0';
            if(ExpNeg) {
                for(int k = 0; k < charVal; k++) Val /= ExpMultiplier;
                ExpMultiplier = 10000000000.0;
                for(s64 k = (s64)ExpEnd - 2; k >= 0; k--) {
                    charVal = ExponentStr.items[k] - '0';
                    for(int l = 0; l < charVal; l++) Val /= ExpMultiplier;
                    ExpMultiplier *= 10000000000.0;
                }
            } else {
                for(int k = 0; k < charVal; k++) Val *= ExpMultiplier;
                ExpMultiplier = 10000000000.0;
                for(s64 k = (s64)ExpEnd - 2; k >= 0; k--) {
                    charVal = ExponentStr.items[k] - '0';
                    for(int l = 0; l < charVal; l++) Val *= ExpMultiplier;
                    ExpMultiplier *= 10000000000.0;
                }
            }

            j += 1 + ExpEnd + (size_t)Prefixed;
            break;
        } else if(c > '9' || c < '0') {
            // found non numeric character
            break;
        } else if(DecimalPart) {
            Multiplier *= 0.1;
            Val += (v.items[j] - '0')*Multiplier;
        } else {
            Val *= 10.0;
            Val += v.items[j] - '0';
        }
    }

    if(Neg) Val = -Val;
    *result = Val;
    if(remaining) {
        remaining->items = v.items + j;
        remaining->count = v.count - j;
    }
    return (DecimalPart || FoundExponent) ? PARSE_OK : PARSE_NO_DECIMALS;
}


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

/*
file: vl_build.c
date: 13 Dec. 2026
author: Víctor López Cortés
version: 1.5.8
licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
*/

vl_log_level VL_MinimalLogLevel = VL_ECHO;

#if !defined(_WIN32)
#include <dirent.h>
#endif

#if defined(_WIN32)

struct dirent {
    char d_name[MAX_PATH+1];
};

typedef struct DIR DIR;

static DIR *opendir(const char *dirpath);
static struct dirent *readdir(DIR *dirp);
static int closedir(DIR *dirp);

#endif

VLIBPROC void VL_Log(vl_log_level lvl, const char *fmt, ...)
{
    // TODO: ability to specify VL_Log callback?

    if(lvl < VL_MinimalLogLevel) return;

    switch(lvl) {
        case VL_ECHO:
        case VL_INFO: {
            fprintf(stderr, "[INFO] ");
        } break;
        case VL_WARNING: {
            fprintf(stderr, "[WARNING] ");
        } break;
        case VL_ERROR: {
            fprintf(stderr, "[ERROR] ");
        } break;
        case VL_QUIET: return;
        default: VL_Assert(!"Unreachable");
    }

    va_list args;
    va_start(args, fmt);
    vfprintf(stderr, fmt, args);
    va_end(args);
    fprintf(stderr, "\n");
}

VLIBPROC bool MkdirIfNotExist(const char *path)
{
#if defined(_WIN32)
    int result = _mkdir(path);
#else
    int result = mkdir(path, 0755);
#endif
    if(result < 0) {
        if(errno == EEXIST) {
            VL_Log(VL_ECHO, "directory `%s` already exists", path);
            return true;
        }
        VL_Log(VL_ERROR, "could not create directory `%s`: %s", path, strerror(errno));
        return false;
    }

    VL_Log(VL_ECHO, "created directory `%s`", path);
    return true;
}

VLIBPROC bool VL_CopyFile(const char *src, const char *dst)
{
    VL_Log(VL_ECHO, "copying %s -> %s", src, dst);
#if defined(_WIN32)
    if(!CopyFile(src, dst, false)) {
        VL_Log(VL_ERROR, "Could not copy file: %s", Win32_ErrorMessage(GetLastError()));
        return false;
    }
    return true;
#else
    int src_fd = -1;
    int dst_fd = -1;
    size_t bufSize = 32*1024;
    size_t tempMark = temp_save();
    char *buf = (char*)VL_TempAlloc(bufSize, .Alignment = 1);

    VL_Assert(buf != NULL && "Buy more RAM lol!!");
    bool result = true;

    src_fd = open(src, O_RDONLY);
    if(src_fd < 0) {
        VL_Log(VL_ERROR, "Could not open file %s: %s", src, strerror(errno));
        VL_ReturnDefer(false);
    }

    struct stat src_stat;
    if(fstat(src_fd, &src_stat) < 0) {
        VL_Log(VL_ERROR, "Could not get mode of file %s: %s", src, strerror(errno));
        VL_ReturnDefer(false);
    }

    dst_fd = open(dst, O_CREAT | O_TRUNC | O_WRONLY, src_stat.st_mode);
    if(dst_fd < 0) {
        VL_Log(VL_ERROR, "Could not create file %s: %s", dst, strerror(errno));
        VL_ReturnDefer(false);
    }

    for(;;) {
        ssize_t n = read(src_fd, buf, bufSize);
        if(n == 0) break;
        if(n < 0) {
            VL_Log(VL_ERROR, "Could not read from file %s: %s", src, strerror(errno));
            VL_ReturnDefer(false);
        }
        char *buf2 = buf;
        while (n > 0) {
            ssize_t m = write(dst_fd, buf2, n);
            if(m < 0) {
                VL_Log(VL_ERROR, "Could not write to file %s: %s", dst, strerror(errno));
                VL_ReturnDefer(false);
            }
            n    -= m;
            buf2 += m;
        }
    }

defer:
    VL_TempRewind(tempMark);
    close(src_fd);
    close(dst_fd);
    return result;
#endif
}

VLIBPROC bool VL_CopyDirectoryRecursively_Impl(const char *src, const char *dst, const char *ext)
{
    bool result = true;
    vl_file_paths children = {0};
    string_builder srcSb = {0};
    string_builder dstSb = {0};
    size_t tempCheckpoint = VL_TempSave();

    file_type type = VL_GetFileType(src);
    if(type < 0) return false;

    switch(type) {
        case VL_FILE_DIRECTORY: {
            if(!MkdirIfNotExist(dst)) VL_ReturnDefer(false);
            if(!VL_ReadEntireDir(src, &children)) VL_ReturnDefer(false);

            for(size_t i = 0; i < children.count; i++) {
                if(!strcmp(children.items[i], ".")) continue;
                if(!strcmp(children.items[i], "..")) continue;

                srcSb.count = 0;
                SbAppendCstr(&srcSb, src);
                SbAppendCstr(&srcSb, "/");
                SbAppendCstr(&srcSb, children.items[i]);
                SbAppendNull(&srcSb);

                dstSb.count = 0;
                SbAppendCstr(&dstSb, dst);
                SbAppendCstr(&dstSb, "/");
                SbAppendCstr(&dstSb, children.items[i]);
                SbAppendNull(&dstSb);

                if(!VL_CopyDirectoryRecursively_Impl(srcSb.items, dstSb.items, ext)) {
                    VL_ReturnDefer(false);
                }
            }
        } break;

        case VL_FILE_REGULAR: {
            if(ViewEndsWith(ViewFromCstr(src), ViewFromCstr(ext)) && !VL_CopyFile(src, dst)) {
                VL_ReturnDefer(false);
            }
        } break;

        case VL_FILE_SYMLINK: {
            VL_Log(VL_WARNING, "TODO: Copying symlinks is not supported yet");
        } break;

        case VL_FILE_OTHER: {
            VL_Log(VL_ERROR, "Unsupported type of file %s", src);
            VL_ReturnDefer(false);
        } break;

        case VL_FILE_INVALID: {
            VL_Log(VL_ERROR, "Cannot copy file of invalid type %s", src);
            VL_ReturnDefer(false);
        } break;

        default: VL_Assert(!"Unreachable");
    }

defer:
    VL_TempRewind(tempCheckpoint);
    DaFree(srcSb);
    DaFree(dstSb);
    DaFree(children);
    return result;
}

VLIBPROC bool VL_CopyDirectoryRecursively_Opt(struct VL_CopyDirectoryRecursively_opts opt)
{
    VL_AssertMsg(opt.src != 0, "Invalid parameter: src directory is null");
    if(opt.dst == 0) opt.dst = ".";
    if(opt.ext == 0) opt.ext = "";

    VL_Log(VL_ECHO, "copying %s/*%s -> %s", opt.src, opt.ext, opt.dst);

    vl_log_level prevLogLevel = VL_MinimalLogLevel;
    VL_MinimalLogLevel = VL_INFO;
    bool ok = VL_CopyDirectoryRecursively_Impl(opt.src, opt.dst, opt.ext);
    VL_MinimalLogLevel = prevLogLevel;

    return ok;
}

VLIBPROC bool VL_ReadDirectoryFilesRecursively(const char *parent, vl_file_paths *children)
{
    bool result = true;

    vl_file_paths children_tmp = {0};
    string_builder src_sb = {0};

    file_type type = VL_GetFileType(parent);
    if(type < 0) return false;

    switch(type) {
        case VL_FILE_DIRECTORY: {
            if(!VL_ReadEntireDir(parent, &children_tmp)) VL_ReturnDefer(false);

            for(size_t i = 0; i < children_tmp.count; ++i) {
                if(strcmp(children_tmp.items[i], ".") == 0) continue;
                if(strcmp(children_tmp.items[i], "..") == 0) continue;

                src_sb.count = 0;
                SbAppendCstr(&src_sb, parent);
                SbAppendCstr(&src_sb, "/");
                SbAppendCstr(&src_sb, children_tmp.items[i]);
                SbAppendNull(&src_sb);

                if(!VL_ReadDirectoryFilesRecursively(src_sb.items, children)) {
                    VL_ReturnDefer(false);
                }
            }
        } break;

        case VL_FILE_REGULAR:
        case VL_FILE_SYMLINK: {
            DaAppend(children, VL_Temp_strdup(parent));
        } break;

        case VL_FILE_OTHER: {
            VL_Log(VL_ERROR, "Unsupported type of file %s", parent);
            VL_ReturnDefer(false);
        } break;

        case VL_FILE_INVALID: {
            VL_Log(VL_ERROR, "Could not read file of invalid type %s", parent);
            VL_ReturnDefer(false);
        } break;

        default: VL_Assert(!"unreachable");
    }

defer:
    DaFree(children_tmp);
    DaFree(src_sb);
    return result;
}

VLIBPROC bool VL_ReadEntireDir(const char *parent, vl_file_paths *children)
{
    bool result = true;
    DIR *dir = NULL;
    struct dirent *ent = NULL;

    dir = opendir(parent);
    if (dir == NULL) {
#ifdef _WIN32
        VL_Log(VL_ERROR, "Could not open directory %s: %s", parent, Win32_ErrorMessage(GetLastError()));
#else
        VL_Log(VL_ERROR, "Could not open directory %s: %s", parent, strerror(errno));
#endif // _WIN32
        VL_ReturnDefer(false);
    }

    errno = 0;
    ent = readdir(dir);
    while (ent != NULL) {
        const char *path = VL_Temp_strdup(ent->d_name);
        DaAppend(children, path);
        ent = readdir(dir);
    }

    if (errno != 0) {
#ifdef _WIN32
        VL_Log(VL_ERROR, "Could not read directory %s: %s", parent, Win32_ErrorMessage(GetLastError()));
#else
        VL_Log(VL_ERROR, "Could not read directory %s: %s", parent, strerror(errno));
#endif // _WIN32
        VL_ReturnDefer(false);
    }

defer:
    if (dir) closedir(dir);
    return result;
}

VLIBPROC bool SbReadEntireFile(const char *path, string_builder *sb)
{
    memory_arena inline_arena;
    inline_arena.size = sb->capacity;
    inline_arena.base = (uint8_t*)sb->items;
    inline_arena.used = sb->count;

    char *dummyRes;
    size_t resSize;
    vl_platform_error err =
        ReadEntireFile(&inline_arena, path, &dummyRes, &resSize);

    switch(err) {
        case VL_ERROR_NO_ERROR: {
            sb->count += resSize;
            return true;
        } break;

        case VL_ERROR_FILE_ACCESS_DENIED: {
            VL_Log(VL_ERROR, "Could not read file '%s': Access denied", path);
            return false;
        } break;
        
        case VL_ERROR_FILE_NOT_FOUND: {
            VL_Log(VL_ERROR, "Could not read file '%s': Not found", path);
            return false;
        } break;
        
        case VL_ERROR_FILE_TOO_BIG: {
            VL_Log(VL_ERROR, "Could not read file '%s': Too big", path);
            return false;
        } break;
        
        case VL_ERROR_NO_MEM: {
            size_t newSize = sb->count + resSize;
            DaReserve(sb, newSize);

            inline_arena.base = (uint8_t*)sb->items;
            inline_arena.size = sb->capacity;
            err = ReadEntireFile(&inline_arena, path, &dummyRes, &resSize);
            if(err == VL_ERROR_NO_ERROR) {
                sb->count += resSize;
            }
            return err == VL_ERROR_NO_ERROR;
        } break;

        default: {
            VL_Log(VL_ERROR, "Could not read file '%s': Unknown", path);
            return false;
        } break;
    }
}

VLIBPROC int SbAppendf(string_builder *sb, const char *fmt, ...)
{
    va_list args;

    va_start(args, fmt);
    int n = vsnprintf(NULL, 0, fmt, args);
    va_end(args);

    // NOTE: the new_capacity needs to be +1 because of the null terminator.
    // However, further below we increase sb->count by n, not n + 1.
    // This is because we don't want the sb to include the null terminator. The user can always Sbappend_null() if they want it
    DaReserve(sb, sb->count + n + 1);
    char *dest = sb->items + sb->count;
    va_start(args, fmt);
    vsnprintf(dest, n+1, fmt, args);
    va_end(args);

    sb->count += n;

    return n;
}

VLIBPROC bool SbPadAlign(string_builder *sb, size_t size)
{
    size_t rem = sb->count%size;
    if(rem == 0) return true;
    for(size_t i = 0; i < size - rem; ++i) {
        DaAppend(sb, 0);
    }
    return true;
}

VLIBPROC bool VL_ProcWait(vl_proc proc)
{
    // TODO: Move this function to platform layer ?
    if(proc == VL_INVALID_PROC) return false;

#ifdef _WIN32
    DWORD result = WaitForSingleObject(
                       proc,    // HANDLE hHandle,
                       INFINITE // DWORD  dwMilliseconds
                   );

    if(result == WAIT_FAILED) {
        VL_Log(VL_ERROR, "could not wait on child process: %s", Win32_ErrorMessage(GetLastError()));
        return false;
    }

    DWORD exit_status;
    if(!GetExitCodeProcess(proc, &exit_status)) {
        VL_Log(VL_ERROR, "could not get process exit code: %s", Win32_ErrorMessage(GetLastError()));
        return false;
    }

    if(exit_status != 0) {
        VL_Log(VL_ERROR, "command exited with exit code %lu", exit_status);
        return false;
    }

    CloseHandle(proc);

    return true;
#else
    for(;;) {
        int wstatus = 0;
        if(waitpid(proc, &wstatus, 0) < 0) {
            VL_Log(VL_ERROR, "could not wait on command (pid %d): %s", proc, strerror(errno));
            return false;
        }

        if(WIFEXITED(wstatus)) {
            int exit_status = WEXITSTATUS(wstatus);
            if(exit_status != 0) {
                VL_Log(VL_ERROR, "command exited with exit code %d", exit_status);
                return false;
            }

            break;
        }

        if(WIFSIGNALED(wstatus)) {
            VL_Log(VL_ERROR, "command process was terminated by signal %d", WTERMSIG(wstatus));
            return false;
        }
    }

    return true;
#endif
}

VLIBPROC int VL__ProcWaitAsync(vl_proc proc, int ms)
{
    if (proc == VL_INVALID_PROC) return false;

#ifdef _WIN32
    DWORD result = WaitForSingleObject(
                       proc,    // HANDLE hHandle,
                       ms       // DWORD  dwMilliseconds
                   );

    if(result == WAIT_TIMEOUT) {
        return 0;
    }

    if(result == WAIT_FAILED) {
        VL_Log(VL_ERROR, "could not wait on child process: %s", Win32_ErrorMessage(GetLastError()));
        return -1;
    }

    DWORD exit_status;
    if(!GetExitCodeProcess(proc, &exit_status)) {
        VL_Log(VL_ERROR, "could not get process exit code: %s", Win32_ErrorMessage(GetLastError()));
        return -1;
    }

    if(exit_status != 0) {
        VL_Log(VL_ERROR, "command exited with exit code %lu", exit_status);
        return -1;
    }

    CloseHandle(proc);

    return 1;
#else
    long ns = ms*1000*1000;
    struct timespec duration = {
        .tv_sec = ns/(1000*1000*1000),
        .tv_nsec = ns%(1000*1000*1000),
    };

    int wstatus = 0;
    pid_t pid = waitpid(proc, &wstatus, WNOHANG);
    if(pid < 0) {
        VL_Log(VL_ERROR, "could not wait on command (pid %d): %s", proc, strerror(errno));
        return -1;
    }

    if(pid == 0) {
        nanosleep(&duration, NULL);
        return 0;
    }

    if(WIFEXITED(wstatus)) {
        int exit_status = WEXITSTATUS(wstatus);
        if(exit_status != 0) {
            VL_Log(VL_ERROR, "command exited with exit code %d", exit_status);
            return -1;
        }

        return 1;
    }

    if(WIFSIGNALED(wstatus)) {
        VL_Log(VL_ERROR, "command process was terminated by signal %d", WTERMSIG(wstatus));
        return -1;
    }

    nanosleep(&duration, NULL);
    return 0;
#endif
}

// Wait until all the processes have finished
VLIBPROC bool VL_ProcsWait(vl_procs procs)
{
    bool ok = true;
    for(size_t i = 0; i < procs.count; ++i) {
        ok = VL_ProcWait(procs.items[i]) && ok;
    }
    return ok;
}

// Wait until all the processes have finished and empty the procs array.
VLIBPROC bool VL_ProcsFlush(vl_procs *procs)
{
    bool ok = VL_ProcsWait(*procs);
    procs->count = 0;
    return ok;
}

VLIBPROC void VL_CmdRender(vl_cmd cmd, string_builder *render)
{
    for(size_t i = 0; i < cmd.count; ++i) {
        const char *arg = cmd.items[i];
        if(arg == NULL) break;
        if(i > 0) SbAppendCstr(render, " ");
        if(!strchr(arg, ' ')) {
            SbAppendCstr(render, arg);
        } else {
            DaAppend(render, '\'');
            SbAppendCstr(render, arg);
            DaAppend(render, '\'');
        }
    }
}

VLIBPROC bool CmdRun_Opt(vl_cmd_opts opt)
{
    bool result = true;
    vl_fd fdin = VL_INVALID_FD;
    vl_fd fdout = VL_INVALID_FD;
    vl_fd fderr = VL_INVALID_FD;
    vl_proc proc = VL_INVALID_PROC;
    vl_fd *optFdin = 0;
    vl_fd *optFdout = 0;
    vl_fd *optFderr = 0;

    size_t max_procs = opt.maxProcs > 0 ? opt.maxProcs : (size_t) VL_GetCountProcs() + 1;

    if(opt.async && max_procs > 0) {
        while(opt.async->count >= max_procs) {
            for(size_t i = 0; i < opt.async->count; ++i) {
                int ret = VL__ProcWaitAsync(opt.async->items[i], 1);
                if(ret < 0) VL_ReturnDefer(false);
                if(ret) {
                    DaRemoveUnordered(opt.async, i);
                    break;
                }
            }
        }
    }

    if(opt.stdinPath) {
        fdin = VL_FopenForRead(opt.stdinPath);
        if(fdin == VL_INVALID_FD) VL_ReturnDefer(false);
        optFdin = &fdin;
    }
    if(opt.stdoutPath) {
        fdout = VL_FopenForWrite(opt.stdoutPath);
        if(fdout == VL_INVALID_FD) VL_ReturnDefer(false);
        optFdout = &fdout;
    }
    if(opt.stderrPath) {
        fderr = VL_FopenForWrite(opt.stderrPath);
        if(fderr == VL_INVALID_FD) VL_ReturnDefer(false);
        optFderr = &fderr;
    }
    proc = VL_CmdStartProcess(*opt.cmd, optFdin, optFdout, optFderr, true);

    if(opt.async) {
        if(proc == VL_INVALID_PROC) VL_ReturnDefer(false);
        DaAppend(opt.async, proc);
    } else {
        if(!VL_ProcWait(proc)) VL_ReturnDefer(false);
    }

defer:
    if(optFdin)  VL_FileClose(*optFdin);
    if(optFdout) VL_FileClose(*optFdout);
    if(optFderr) VL_FileClose(*optFderr);
    opt.cmd->count = 0;
#if defined(_WIN32)
    opt.cmd->msvc_linkflags = 0;
#endif
    return result;
}

VLIBPROC int VL_GetCountProcs(void)
{
    static int count = 0;
    if(count != 0) return count;
#ifdef _WIN32
    SYSTEM_INFO siSysInfo;
    GetSystemInfo(&siSysInfo);
    count = siSysInfo.dwNumberOfProcessors;
#else
    count = sysconf(_SC_NPROCESSORS_ONLN);
#endif
    return count;
}

VLIBPROC char *temp_sprintf(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    int n = vsnprintf(NULL, 0, fmt, args);
    va_end(args);

    VL_Assert(n >= 0);
    char *result = (char*)ArenaPushSize(&arenaTemp, (size_t)(n + 1), .Alignment = 1);
    va_start(args, fmt);
    vsnprintf(result, n + 1, fmt, args);
    va_end(args);

    return result;
}

VLIBPROC const char *VL_PathName(const char *path)
{
#ifdef _WIN32
    const char *p1 = strrchr(path, '/');
    const char *p2 = strrchr(path, '\\');
    const char *p = (p1 > p2)? p1 : p2;  // NULL is ignored if the other search is successful
    return p ? p + 1 : path;
#else
    const char *p = strrchr(path, '/');
    return p ? p + 1 : path;
#endif // _WIN32
}

VLIBPROC bool VL_MoveFile(const char *old_path, const char *new_path)
{
    // TODO: Move this to platform layer ?
    VL_Log(VL_ECHO, "renaming %s -> %s", old_path, new_path);
#ifdef _WIN32
    if(!MoveFileEx(old_path, new_path, MOVEFILE_REPLACE_EXISTING)) {
        VL_Log(VL_ERROR, "could not rename %s to %s: %s", old_path, new_path, Win32_ErrorMessage(GetLastError()));
        return false;
    }
#else
    if(rename(old_path, new_path) < 0) {
        VL_Log(VL_ERROR, "could not rename %s to %s: %s", old_path, new_path, strerror(errno));
        return false;
    }
#endif // _WIN32
    return true;
}

VLIBPROC int VL_NeedsRebuild_Impl(const char *output_path, const char **input_paths, size_t input_paths_count)
{
    u64 outputFileTime;
    if(!VL_GetLastWriteTime(output_path, &outputFileTime)) return 1;

    for(size_t i = 0; i < input_paths_count; ++i) {
        const char *input_path = input_paths[i];
        u64 inputFileTime;
        if(!VL_GetLastWriteTime(input_path, &inputFileTime)) return -1;

        // NOTE: if even a single input_path is fresher than output_path that's 100% rebuild
        if(inputFileTime > outputFileTime) return 1;
    }

    return 0;
}

VLIBPROC char *VL_GetFilePathFromCompileCtx(vl_compile_ctx *ctx)
{
    char *output = temp_sprintf("%s/%s", ctx->outputDir, ctx->output);
    VL_AssertMsg(output || (ctx->type == Compile_Object),
        "Output path must be specified unless compiling for object file output");
#if defined(_WIN32)
    if(ctx->type == Compile_Executable) {
        output = temp_sprintf("%s.exe", output);
    }
#else
    if(ctx->type == Compile_Executable) {}
#endif
    else if(ctx->type == Compile_Object) {
        if(output) {
            if(ctx->cc == CCompiler_MSVC) {
                output = temp_sprintf("%s.obj", output);
            } else {
                output = temp_sprintf("%s.o", output);
            }
        }
    } else if(ctx->type == Compile_DynamicLibrary) {
        output = temp_sprintf("%s" VL_DLL_EXTENSION, output);
    } else if(ctx->type == Compile_StaticLibrary) {
        if(ctx->cc == CCompiler_MSVC) {
            output = temp_sprintf("%s.obj", output);
        } else {
            output = temp_sprintf("%s.o", output);
        }
    }
    return output;
}

VLIBPROC int VL_Needs_C_Rebuild(vl_cmd *cmd, vl_compile_ctx *ctx)
{
    view *includes;
    size_t callMemSize;
    size_t countIncludes = 0;
    view data, line;
#if COMPILER_GCC
    CmdAppend(cmd, "gcc", "-MM");
#elif COMPILER_CLANG
    CmdAppend(cmd, "clang", "-MM");
#elif COMPILER_CL
    CmdAppend(cmd, "cl", "/showIncludes", "/Zs", "/nologo");
#else
    // unimplemented
    return -1;
#endif

    size_t iniMark = VL_TempSave();

    const char *output = VL_GetFilePathFromCompileCtx(ctx);

    int needsRebuildSimple = VL_NeedsRebuild_Impl(output, ctx->sourceFiles.items, ctx->sourceFiles.count);
    if(needsRebuildSimple != 0) {
        VL_TempRewind(iniMark);
        return needsRebuildSimple;
    }

    DaAppendMany(cmd, ctx->sourceFiles.items, ctx->sourceFiles.count);
    struct compiler_info_opts info = {
        .cmd = cmd,
        .cc = ctx->cc,
    };
    for(size_t i = 0; i < ctx->includePaths.count; i++) {
        VL_ccIncludepath_Opt(info, ctx->includePaths.items[i]);
    }

    int result = 0;
    vl_fd read;
    vl_fd write;
    if(!VL_Pipe(&read, &write)) {
        VL_Log(VL_ERROR, "Could not create pipe for VL_Needs_C_Rebuild");
        VL_TempRewind(iniMark);
        return -1;
    }

    vl_proc proc = VL_CmdStartProcess(*cmd, 0, &write, 0, false);
    VL_FileClose(write);

    char *abuf = (char*)arenaTemp.base + arenaTemp.used;

    char buf[2048];
    for(;;) {
        uint32_t bytesRead;
        if(!VL_FileRead(read, buf, (uint32_t)sizeof(buf), &bytesRead)) {
            break;
        }

        if(arenaTemp.used + (size_t)bytesRead >= arenaTemp.size) {
            VL_Log(VL_ERROR, "No memory left in VL_Needs_C_Rebuild");
            VL_ReturnDefer(-1);
        }
        mem_copy_non_overlapping(arenaTemp.base + arenaTemp.used, buf, bytesRead);
        arenaTemp.used += bytesRead;
    }

    callMemSize = arenaTemp.used - iniMark;

#if defined(__GNUC__) || defined(__GNUG__) || defined(__clang__)
    // NOTE: Full format:
    // file1.o: file1.c <include list>
    // file2.o: file2.c <include list>
    // etc.
    data = ViewTrimRight(ViewFromParts(abuf, callMemSize));

    includes = (view*)(arenaTemp.base + arenaTemp.used + ArenaGetAlignmentOffset(&arenaTemp, sizeof(view)));

    line = ViewChopByLine(&data);
    for(; data.count > 0 || line.count > 0; line = ViewChopByLine(&data)) {
        // NOTE: "file.o: "
        ViewChopByView(&line, VIEW(": "));
        // NOTE: "file.c"
        ViewChopByDelim(&line, ' ');

        while(line.count > 0) {
            view inc = ViewChopByDelim(&line, ' ');
            if(inc.items[0] == '\\') {
                /* Skip '\n' and ' ' after '\n' */
                line = ViewChopByLine(&data);
                line.items++;
                line.count--;
                continue;
            }

            if(arenaTemp.used + sizeof(view) >= arenaTemp.size) {
                VL_Log(VL_ERROR, "No memory left in VL_Needs_C_Rebuild");
                VL_ReturnDefer(-1);
            }
            mem_copy_non_overlapping(includes + countIncludes, &inc, sizeof(view));
            arenaTemp.used += sizeof(view);

            countIncludes++;
        }
    }

#elif defined(_MSC_VER)
    data = ViewFromParts(abuf, callMemSize);
    //printf(VIEW_FMT, VIEW_ARG(data));

    includes = (view*)(arenaTemp.base + arenaTemp.used + ArenaGetAlignmentOffset(&arenaTemp, sizeof(view)));

    line = ViewChopByLine(&data);
    for(; data.count > 0 || line.count > 0; line = ViewChopByLine(&data)) {
        if(ViewChopStartsWith(&line, VIEW("Note: including file: "))) {
            if(arenaTemp.used + sizeof(view) >= arenaTemp.size) {
                VL_Log(VL_ERROR, "No memory left in VL_Needs_C_Rebuild");
                VL_ReturnDefer(-1);
            }
            // Remove spaces from the left showing include depth
            line = ViewTrimLeft(line);
            mem_copy_non_overlapping(includes + countIncludes, &line, sizeof(view));
            arenaTemp.used += sizeof(view);

            countIncludes++;
        } else {
            // NOTE: This is a source filename, maybe it's useful to handle this later
        }
    }
#endif

    uint64_t outputFileTime;
    if(!VL_GetLastWriteTime(output, &outputFileTime)) return 1;

    char path[VL_PATH_MAX+1];
    for(size_t i = 0; i < countIncludes; i++) {
        view inc = includes[i];
        if(inc.count > VL_PATH_MAX) {
            VL_Log(VL_WARNING, "Ignoring file '" VIEW_FMT "' because its path is longer than max path",
                   VIEW_ARG(inc));
            continue;
        }

        mem_copy_non_overlapping(path, inc.items, inc.count);
        path[inc.count] = '\0';

        u64 inputFileTime;
        if(!VL_GetLastWriteTime(path, &inputFileTime)) VL_ReturnDefer(-1);

        // NOTE: if even a single input_path is fresher than output_path that's 100% rebuild
        if(inputFileTime > outputFileTime) VL_ReturnDefer(1);
    }

defer:
    if(!VL_ProcWait(proc)) {
        VL_Log(VL_ERROR, "Could not wait for process to get includes");
        result = -1;
    }

    VL_FileClose(read);

    VL_TempRewind(iniMark);

    return result;
}

VLIBPROC const char *VL_temp_GetCurrentDir(void)
{
#ifdef _WIN32
    DWORD nBufferLength = GetCurrentDirectory(0, NULL);
    if (nBufferLength == 0) {
        VL_Log(VL_ERROR, "could not get current directory: %s", Win32_ErrorMessage(GetLastError()));
        return NULL;
    }

    char *buffer = (char*) VL_TempAlloc(nBufferLength, .Alignment = 1);
    if (GetCurrentDirectory(nBufferLength, buffer) == 0) {
        VL_Log(VL_ERROR, "could not get current directory: %s", Win32_ErrorMessage(GetLastError()));
        return NULL;
    }

    return buffer;
#else
    char *buffer = (char*) VL_TempAlloc(PATH_MAX, .Alignment = 1);
    if (getcwd(buffer, PATH_MAX) == NULL) {
        VL_Log(VL_ERROR, "could not get current directory: %s", strerror(errno));
        return NULL;
    }

    return buffer;
#endif // _WIN32
}

VLIBPROC char *VL_temp_DirName(const char *path)
{
#ifndef _WIN32
    // Stolen from the musl's implementation of dirname.
    // We are implementing our own one because libc vendors cannot agree on whether dirname(3)
    // modifies the path or not.
    if(!path || !*path) return VL_Temp_strndup(".", 1);
    size_t i = strlen(path) - 1;
    for(; path[i] == '/'; i--) if(!i) return VL_Temp_strndup("/", 1);
    for(; path[i] != '/'; i--) if(!i) return VL_Temp_strndup(".", 1);
    for(; path[i] == '/'; i--) if(!i) return VL_Temp_strndup("/", 1);
    return VL_Temp_strndup(path, i + 1);
#else
    if(!path) path = ""; // Treating NULL as empty.
    char *drive = (char*)VL_TempAlloc(_MAX_DRIVE, .Alignment = 1);
    char *dir   = (char*)VL_TempAlloc(_MAX_DIR, .Alignment = 1);
    // https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-2010/8e46eyt7(v=vs.100)
    errno_t ret = _splitpath_s(path, drive, _MAX_DRIVE, dir, _MAX_DIR, NULL, 0, NULL, 0);
    VL_Assert(ret == 0);
    return temp_sprintf("%s%s", drive, dir);
#endif // _WIN32
}

VLIBPROC char *VL_temp_FileName(const char *path)
{
#ifndef _WIN32
    // Stolen from the musl's implementation of dirname.
    // We are implementing our own one because libc vendors cannot agree on whether basename(3)
    // modifies the path or not.
    if(!path || !*path) return VL_Temp_strndup(".", 1);
    size_t i = strlen(path)-1;
    char *s = VL_Temp_strndup(path, i);
    for(; i&&s[i]=='/'; i--) s[i] = 0;
    for(; i&&s[i-1]!='/'; i--);
    return s+i;
#else
    if(!path) path = ""; // Treating NULL as empty.
    char *fname = (char*)VL_TempAlloc(_MAX_FNAME, .Alignment = 1);
    char *ext = (char*)VL_TempAlloc(_MAX_EXT, .Alignment = 1);
    // https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-2010/8e46eyt7(v=vs.100)
    errno_t ret = _splitpath_s(path, NULL, 0, NULL, 0, fname, _MAX_FNAME, ext, _MAX_EXT);
    VL_Assert(ret == 0);
    return temp_sprintf("%s%s", fname, ext);
#endif // _WIN32
}

VLIBPROC char *VL_temp_FileExt(const char *path)
{
#ifndef _WIN32
    return strrchr(VL_temp_FileName(path), '.');
#else
    if(!path) path = ""; // Treating NULL as empty.
    char *ext = (char*)VL_TempAlloc(_MAX_EXT, .Alignment = 1);
    // https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-2010/8e46eyt7(v=vs.100)
    errno_t ret = _splitpath_s(path, NULL, 0, NULL, 0, NULL, 0, ext, _MAX_EXT);
    VL_Assert(ret == 0);
    return ext;
#endif // _WIN32
}

VLIBPROC char *VL_temp_RunningExecutablePath(void)
{
#if defined(__linux__)
    char buf[4096];
    int length = readlink("/proc/self/exe", buf, ArrayLen(buf));
    if(length < 0) return VL_Temp_strndup("", 0);
    return VL_Temp_strndup(buf, length);
#elif defined(_WIN32)
    char buf[MAX_PATH];
    int length = GetModuleFileNameA(NULL, buf, MAX_PATH);
    return VL_Temp_strndup(buf, length);
#elif defined(__APPLE__)
    char buf[4096];
    uint32_t size = ArrayLen(buf);
    if(_NSGetExecutablePath(buf, &size) != 0) return VL_Temp_strndup("", 0);
    int length = strlen(buf);
    return VL_Temp_strndup(buf, length);
#elif defined(__FreeBSD__)
    char buf[4096];
    int mib[4] = { CTL_KERN, KERN_PROC, KERN_PROC_PATHNAME, -1 };
    size_t length = sizeof(buf);
    if(sysctl(mib, 4, buf, &length, NULL, 0) < 0) return VL_Temp_strndup("", 0);
    return VL_Temp_strndup(buf, length);
#elif defined(__HAIKU__)
    int cookie = 0;
    image_info info;
    while(get_next_image_info(B_CURRENT_TEAM, &cookie, &info) == B_OK) {
        if(info.type == B_APP_IMAGE) break;
    }
    return temp_strdup(info.name);
#else
    fprintf(stderr, LOC_STR": TODO: %s is not implemented for this platform\n", __FUNCTION__);
    return VL_Temp_strndup("", 0);
#endif
}

VLIBPROC void VL_cc_Opt(struct compiler_info_opts opt)
{
    switch(opt.cc) {
        case CCompiler_GCC: {
            CmdAppend(opt.cmd, "cc");
        } break;
        case CCompiler_Clang: {
            CmdAppend(opt.cmd, "clang");
        } break;
        case CCompiler_MSVC: {
            CmdAppend(opt.cmd, "cl.exe");
        } break;
        case CCompiler_TCC: {
            CmdAppend(opt.cmd, "tcc");
        } break;
    }
}

VLIBPROC void VL_ccWarnings_Opt(struct compiler_info_opts opt)
{
    switch(opt.cc) {
        case CCompiler_GCC:
        case CCompiler_TCC:
        case CCompiler_Clang: {
            CmdAppend(opt.cmd, "-Wall", "-Wextra");
        } break;
        case CCompiler_MSVC: {
            CmdAppend(opt.cmd, "-W4", "-nologo", "-D_CRT_SECURE_NO_WARNINGS");
        } break;
    }
}

VLIBPROC void VL_ccWarningsAsErrors_Opt(struct compiler_info_opts opt)
{
    switch(opt.cc) {
        case CCompiler_GCC:
        case CCompiler_TCC:
        case CCompiler_Clang: {
            CmdAppend(opt.cmd, "-Werror");
        } break;
        case CCompiler_MSVC: {
            CmdAppend(opt.cmd, "-WX");
        } break;
    }
}

VLIBPROC void VL_ccOutput_Opt(struct compiler_info_opts opt, const char *output)
{
    VL_Assert(output);
    switch(opt.cc) {
        case CCompiler_GCC:
        case CCompiler_TCC:
        case CCompiler_Clang: {
            CmdAppend(opt.cmd, "-o", output);
        } break;
        case CCompiler_MSVC: {
            CmdAppend(opt.cmd, temp_sprintf("/Fe:%s", output));
        } break;
    }
}

VLIBPROC void VL_ccDebug_Opt(struct compiler_info_opts opt)
{
    switch(opt.cc) {
        case CCompiler_GCC:
        case CCompiler_TCC:
        case CCompiler_Clang: {
            CmdAppend(opt.cmd, "-g");
        } break;
        case CCompiler_MSVC: {
            CmdAppend(opt.cmd, "-Zi");
        } break;
    }
}

VLIBPROC void VL_ccLib_Opt(struct compiler_info_opts opt, const char *lib)
{
#if defined(_WIN32)
    if(opt.cc == CCompiler_MSVC && !opt.cmd->msvc_linkflags) {
        CmdAppend(opt.cmd, "/link");
        opt.cmd->msvc_linkflags = true;
    }
#endif

    switch(opt.cc) {
        case CCompiler_GCC:
        case CCompiler_TCC:
        case CCompiler_Clang: {
            CmdAppend(opt.cmd, "-l", lib);
        } break;
        case CCompiler_MSVC: {
            CmdAppend(opt.cmd, temp_sprintf("%s.lib", lib));
        } break;
    }
}

VLIBPROC void VL_ccIncludepath_Opt(struct compiler_info_opts opt, const char *includepath)
{
    CmdAppend(opt.cmd, "-I", includepath);
}

VLIBPROC void VL_ccLibpath_Opt(struct compiler_info_opts opt, const char *libpath)
{
#if defined(_WIN32)
    if(opt.cc == CCompiler_MSVC && !opt.cmd->msvc_linkflags) {
        CmdAppend(opt.cmd, "/link");
        opt.cmd->msvc_linkflags = true;
    }
#endif

    switch(opt.cc) {
        case CCompiler_GCC:
        case CCompiler_TCC:
        case CCompiler_Clang: {
            CmdAppend(opt.cmd, "-L", libpath);
        } break;
        case CCompiler_MSVC: {
            CmdAppend(opt.cmd, temp_sprintf("/libpath:%s", libpath));
        } break;
    }
}

VLIBPROC bool VL_CCompile_Opt(vl_compile_ctx *ctx, vl_cmd_opts opt)
{
    struct compiler_info_opts info = {
        .cmd = opt.cmd,
        .cc = ctx->cc,
    };

    if(!ctx->outputDir) {
        ctx->outputDir = ".";
    }
    const char *output = VL_GetFilePathFromCompileCtx(ctx);
    VL_cc_Opt(info);

    // compile only, don't link
    if((ctx->type == Compile_StaticLibrary) ||
       (ctx->type == Compile_Object))
    {
        CmdAppend(opt.cmd, "-c");
    }

    DaAppendMany(opt.cmd, ctx->sourceFiles.items, ctx->sourceFiles.count);
    /* If compiling for an object, output file path is autoassigned by compiler unless specified */
    if(output) {
        if(((ctx->type == Compile_Object) || (ctx->type == Compile_StaticLibrary)) && (ctx->cc == CCompiler_MSVC))
        {
            CmdAppend(opt.cmd, temp_sprintf("-Fo:%s", output));
        } else {
            VL_ccOutput_Opt(info, output);
        }
    }

    if(ctx->optimize == Optimize_Speed) {
        if(ctx->cc == CCompiler_MSVC) {
            CmdAppend(opt.cmd, "-O2");
        } else if((ctx->cc == CCompiler_GCC) || (ctx->cc == CCompiler_Clang)) {
            CmdAppend(opt.cmd, "-O3");
        }
    } else if(ctx->optimize == Optimize_Size) {
        if(ctx->cc != CCompiler_TCC) {
            CmdAppend(opt.cmd, "-Os");
        }
    }

    if(ctx->debug) VL_ccDebug_Opt(info);
    if(ctx->warnings) VL_ccWarnings_Opt(info);
    if(ctx->warningsAsErrors) VL_ccWarningsAsErrors_Opt(info);
    for(size_t i = 0; i < ctx->includePaths.count; i++) {
        VL_ccIncludepath_Opt(info, ctx->includePaths.items[i]);
    }

    /* extra compiler flags */
    DaAppendMany(opt.cmd, ctx->extraCompilerFlags.items, ctx->extraCompilerFlags.count);
    if(ctx->cc == CCompiler_MSVC) {
        DaAppendMany(opt.cmd, ctx->extraMsvcFlags.items, ctx->extraMsvcFlags.count);
    } else {
        DaAppendMany(opt.cmd, ctx->extraGccClangFlags.items, ctx->extraGccClangFlags.count);
        if(ctx->cc == CCompiler_GCC) {
            DaAppendMany(opt.cmd, ctx->extraGccFlags.items, ctx->extraGccFlags.count);
        } else if(ctx->cc == CCompiler_Clang) {
            DaAppendMany(opt.cmd, ctx->extraClangFlags.items, ctx->extraClangFlags.count);
        }
    }

    /* after "/link" in msvc */
    for(size_t i = 0; i < ctx->libPaths.count; i++) {
        VL_ccLibpath_Opt(info, ctx->libPaths.items[i]);
    }

    for(size_t i = 0; i < ctx->libs.count; i++) {
        VL_ccLib_Opt(info, ctx->libs.items[i]);
    }

#if defined(_WIN32)
    if((ctx->cc == CCompiler_MSVC) && !opt.cmd->msvc_linkflags) {
        CmdAppend(opt.cmd, "/link");
        opt.cmd->msvc_linkflags = true;
    }
#endif

    if(ctx->type == Compile_DynamicLibrary) {
        if(ctx->cc == CCompiler_MSVC) {
            CmdAppend(opt.cmd, "/DLL");
        } else {
            CmdAppend(opt.cmd, "-shared");
        }
    }

    if(!ctx->incremental && (ctx->cc == CCompiler_MSVC)) {
        CmdAppend(opt.cmd, "-incremental:no");
    }
    if(ctx->gcSections) {
        if(ctx->cc == CCompiler_MSVC) {
            CmdAppend(opt.cmd, "-opt:ref");
        } else {
            CmdAppend(opt.cmd, "-Wl,--gc-sections");
        }
    }

    bool ok = CmdRun_Opt(opt);

    if(ok && ctx->type == Compile_StaticLibrary) {
        if(ctx->cc == CCompiler_MSVC) {
            CmdAppend(opt.cmd, "lib", "-nologo", output);
        } else {
            CmdAppend(opt.cmd, "ar", "rcs",
                temp_sprintf("%s/lib%s.a", ctx->outputDir, ctx->output), output);
        }

        if(opt.async) {
            VL_ProcWait(opt.async->items[opt.async->count - 1]);
        }
        ok = CmdRun_Opt(opt);
    }

    return ok;
}

bool Install_SDL3(vl_cmd *cmd, vl_install_info *info)
{
    bool result = true;

    const char *modeStr;
    const char *directoryOut;
    const char *cmakeOutDir;
    const char *cmakeGenerator;
    const char *sdlLibName;
    const char *newDllPath;
#if defined(_WIN32)
    const char *sdlDllName = "SDL3.dll";
    const char *sdlLibNewPath;
#else
    (void)sdlLibName; (void)cmakeOutDir;
    const char *sdlDllName = "libSDL3" VL_DLL_EXTENSION;
#endif

    if(info->cc == CCompiler_MSVC) {
        directoryOut = "SDL-build-msvc";
        cmakeGenerator = VL_CMAKE_MSVC_GENERATOR;
        sdlLibName = "SDL3.lib";
    } else if(info->cc == CCompiler_GCC) {
        directoryOut = "SDL-build-gcc";
        cmakeGenerator = VL_CMAKE_GCC_GENERATOR;
        sdlLibName = "libSDL3.dll.a";
    } else if(info->cc == CCompiler_Clang) {
        directoryOut = "SDL-build-clang";
        cmakeGenerator = VL_CMAKE_CLANG_GENERATOR;
        sdlLibName = "libSDL3.dll.a";
    } else {
        VL_Log(VL_ERROR, "Unsupported compiler.\n"
                         "Supported compilers: [CCompiler_MSVC, CCompiler_GCC, CCompiler_Clang]");
        return false;
    }

    if(info->mode == VL_INSTALL_MODE_RELEASE) {
        modeStr = "Release";
    } else if(info->mode == VL_INSTALL_MODE_RELEASE_WITH_DEBUG) {
        modeStr = "RelWithDebInfo";
    } else if(info->mode == VL_INSTALL_MODE_DEBUG) {
        modeStr = "Debug";
    } else {
        VL_Log(VL_ERROR, "Unknown install mode\n"
                         "supported modes are: [VL_INSTALL_MODE_RELEASE, VL_INSTALL_MODE_RELEASE_WITH_DEBUG, VL_INSTALL_MODE_DEBUG]");
        return false;
    }

    uint64_t tempMark = VL_TempSave();
#if defined(_WIN32)
    bool skipped = VL_FileExists("dynamic_libs/SDL3.dll");
#else
    bool skipped = VL_FileExists("dynamic_libs/libSDL3.so");
#endif
    if(skipped) {
        goto get_info;
    }

    MkdirIfNotExist("vendor");
    VL_SetCurrentDir("vendor");

    if(!VL_FileExists("SDL")) {
        const char *clone_url = "https://github.com/libsdl-org/SDL.git";
        CmdAppend(cmd, "git", "clone", clone_url, "--single-branch", "--depth=1");
        if(!CmdRun(cmd)) {
            VL_Log(VL_ERROR, "Could not clone SDL repo");
            VL_ReturnDefer(false);
        }
    }

    CmdAppend(cmd, "cmake", "-S", "SDL", "-B", directoryOut, "-G", cmakeGenerator);
    if(info->cc == CCompiler_GCC) {
        CmdAppend(cmd, "-DCMAKE_C_COMPILER=gcc", "-DCMAKE_CXX_COMPILER=g++");
    } else if(info->cc == CCompiler_Clang) {
        CmdAppend(cmd, "-DCMAKE_C_COMPILER=clang", "-DCMAKE_CXX_COMPILER=clang++");
    }
    if(!CmdRun(cmd)) {
        VL_Log(VL_ERROR, "Could not configure build");
        VL_ReturnDefer(false);
    }

    CmdAppend(cmd, "cmake", "--build", directoryOut, "--config", modeStr);
    if(!CmdRun(cmd)) {
        VL_Log(VL_ERROR, "Could not build SDL");
        VL_ReturnDefer(false);
    }

    if(info->installDir) {
        CmdAppend(cmd, "cmake", "--install", directoryOut, "--config", modeStr, "--prefix", info->installDir);
        if(!CmdRun(cmd)) {
            VL_Log(VL_ERROR, "Could not intall SDL in '%s' directory", info->installDir);
            VL_ReturnDefer(false);
        }
    }

    if(!VL_FileExists("../include/SDL3")) {
        MkdirIfNotExist("../include");
        if(!VL_CopyDirectoryRecursively("SDL/include/SDL3", "../include/SDL3")) {
            VL_Log(VL_ERROR, "Could not copy SDL3 include directory");
            VL_ReturnDefer(false);
        }
    }

    cmakeOutDir = temp_sprintf("%s/%s", directoryOut, modeStr);
    newDllPath = temp_sprintf("../dynamic_libs/%s", sdlDllName);
    if(!VL_FileExists(newDllPath)) {
#if defined(_WIN32)
        if(info->cc == CCompiler_MSVC) {
            
            if(!VL_CopyDirectoryRecursively(cmakeOutDir, "../dynamic_libs", VL_DLL_EXTENSION)) {
                VL_Log(VL_ERROR, "Could not copy SDL3 dlls");
                VL_ReturnDefer(false);
            }
            if(info->mode != VL_INSTALL_MODE_RELEASE) {
                if(!VL_CopyDirectoryRecursively(cmakeOutDir, "../dynamic_libs", ".pdb")) {
                    VL_Log(VL_ERROR, "Could not copy SDL3 pdbs");
                    VL_ReturnDefer(false);
                }
            }
        } else {
            if(!VL_CopyFile(temp_sprintf("%s/%s", directoryOut, sdlDllName), newDllPath)) {
                VL_Log(VL_ERROR, "Could not copy SDL3 dll");
                VL_ReturnDefer(false);
            }
        }
#else
        char buf[2048];
        char *realPath = realpath(temp_sprintf("%s/%s", directoryOut, sdlDllName), buf);
        if(!realPath) {
            VL_Log(VL_ERROR, "Could not get real path from SDL" VL_DLL_EXTENSION " symlink");
            VL_ReturnDefer(false);
        }

        MkdirIfNotExist("../dynamic_libs");
        MkdirIfNotExist("../lib");

        const char *unversionedLib = temp_sprintf("../lib/%s", sdlDllName);
        const char *unversionedDll = newDllPath;

        const char *versionedLib = temp_sprintf("../lib/%s.0", sdlDllName);
        const char *versionedDll = temp_sprintf("../dynamic_libs/%s.0", sdlDllName);

        if((symlink(realPath, unversionedLib) == -1) ||
           (symlink(realPath, unversionedDll) == -1) ||
           (symlink(realPath, versionedLib) == -1) ||
           (symlink(realPath, versionedDll) == -1))
        {
            VL_Log(VL_ERROR, "Could not create symlink to SDL3" VL_DLL_EXTENSION ": %s", strerror(errno));
            VL_ReturnDefer(false);
        }
#endif
    }

#if defined(_WIN32)
    sdlLibNewPath = temp_sprintf("../lib/%s", sdlLibName);
    if(!VL_FileExists(sdlLibNewPath)) {
        MkdirIfNotExist("../lib");
        const char *oldPath;
        if(info->cc == CCompiler_MSVC) {
            oldPath = temp_sprintf("%s/%s", cmakeOutDir, sdlLibName);
        } else {
            oldPath = temp_sprintf("%s/%s", directoryOut, sdlLibName);
        }
        if(!VL_CopyFile(oldPath, sdlLibNewPath)) {
            VL_Log(VL_ERROR, "Could not copy %s", sdlLibName);
            VL_ReturnDefer(false);
        }
    }
#endif

get_info:
    info->libs.items = 0;
    info->libs.count = 0;
    info->libs.capacity = 0;
    info->extraCompilerFlags.items = 0;
    info->extraCompilerFlags.count = 0;
    info->extraCompilerFlags.capacity = 0;
#if defined(_WIN32)
    // NOTE: SDL3.lib or libSDL3.dll.a
    DaAppend(&info->libs, (info->cc == CCompiler_MSVC) ? "SDL3" : "SDL3.dll");
#else
    DaAppend(&info->libs, "SDL3");
    DaAppend(&info->extraCompilerFlags, "-Wl,-rpath,$ORIGIN/lib");
#endif
    if(skipped) return true;

defer:
    VL_TempRewind(tempMark);
    VL_SetCurrentDir("..");
    return result;
}

#if defined(_WIN32)
static void Win32_CmdQuote(vl_cmd cmd, string_builder *quoted)
{
    for(size_t i = 0; i < cmd.count; ++i) {
        const char *arg = cmd.items[i];
        if(arg == NULL) break;
        size_t len = strlen(arg);
        if(i > 0) DaAppend(quoted, ' ');
        if(len != 0 && NULL == strpbrk(arg, " \t\n\v\"")) {
            // no need to quote
            DaAppendMany(quoted, arg, len);
        } else {
            // we need to escape:
            // 1. double quotes in the original arg
            // 2. consequent backslashes before a double quote
            size_t backslashes = 0;
            DaAppend(quoted, '\"');
            for(size_t j = 0; j < len; ++j) {
                char x = arg[j];
                if(x == '\\') {
                    backslashes += 1;
                } else {
                    if(x == '\"') {
                        // escape backslashes (if any) and the double quote
                        for(size_t k = 0; k < 1+backslashes; ++k) {
                            DaAppend(quoted, '\\');
                        }
                    }
                    backslashes = 0;
                }
                DaAppend(quoted, x);
            }
            // escape backslashes (if any)
            for(size_t k = 0; k < backslashes; ++k) {
                DaAppend(quoted, '\\');
            }
            DaAppend(quoted, '\"');
        }
    }
}
#endif

VLIBPROC vl_proc VL_CmdStartProcess(vl_cmd cmd, vl_fd *fdin, vl_fd *fdout, vl_fd *fderr, bool render)
{
    if(cmd.count < 1) {
        VL_Log(VL_ERROR, "Could not run empty command");
        return VL_INVALID_PROC;
    }
#if defined(_WIN32)
    cmd.msvc_linkflags = false;
#endif

    string_builder sb = {0};
    if(render) {
        VL_CmdRender(cmd, &sb);
        SbAppendNull(&sb);
        VL_Log(VL_INFO, "CMD: %s", sb.items);
        SbFree(sb);
        memset(&sb, 0, sizeof(sb));
    }

#if defined(_WIN32)
    // https://docs.microsoft.com/en-us/windows/win32/procthread/creating-a-child-process-with-redirected-input-and-output

    STARTUPINFO siStartInfo;
    ZeroMemory(&siStartInfo, sizeof(siStartInfo));
    siStartInfo.cb = sizeof(STARTUPINFO);
    // NOTE: theoretically setting NULL to std handles should not be a problem
    // https://docs.microsoft.com/en-us/windows/console/getstdhandle?redirectedfrom=MSDN#attachdetach-behavior
    // TODO: check for errors in GetStdHandle
    siStartInfo.hStdError = fderr ? *fderr : GetStdHandle(STD_ERROR_HANDLE);
    siStartInfo.hStdOutput = fdout ? *fdout : GetStdHandle(STD_OUTPUT_HANDLE);
    siStartInfo.hStdInput = fdin ? *fdin : GetStdHandle(STD_INPUT_HANDLE);
    siStartInfo.dwFlags |= STARTF_USESTDHANDLES;

    PROCESS_INFORMATION piProcInfo;
    ZeroMemory(&piProcInfo, sizeof(PROCESS_INFORMATION));

    Win32_CmdQuote(cmd, &sb);
    SbAppendNull(&sb);
    BOOL bSuccess = CreateProcessA(NULL, sb.items, NULL, NULL, TRUE, 0, NULL, NULL, &siStartInfo, &piProcInfo);
    SbFree(sb);

    if(!bSuccess) {
        VL_Log(VL_ERROR, "Could not create child process for %s: %s", cmd.items[0], Win32_ErrorMessage(GetLastError()));
        return VL_INVALID_PROC;
    }

    CloseHandle(piProcInfo.hThread);

    return piProcInfo.hProcess;
#else
    pid_t cpid = fork();
    if(cpid < 0) {
        VL_Log(VL_ERROR, "Could not fork child process: %s", strerror(errno));
        return VL_INVALID_PROC;
    }

    if(cpid == 0) {
        if(fdin) {
            if(dup2(*fdin, STDIN_FILENO) < 0) {
                VL_Log(VL_ERROR, "Could not setup stdin for child process: %s", strerror(errno));
                exit(1);
            }
        }

        if(fdout) {
            if(dup2(*fdout, STDOUT_FILENO) < 0) {
                VL_Log(VL_ERROR, "Could not setup stdout for child process: %s", strerror(errno));
                exit(1);
            }
        }

        if(fderr) {
            if(dup2(*fderr, STDERR_FILENO) < 0) {
                VL_Log(VL_ERROR, "Could not setup stderr for child process: %s", strerror(errno));
                exit(1);
            }
        }

        // NOTE: This leaks a bit of memory in the child process.
        // But do we actually care? It's a one off leak anyway...
        vl_cmd cmdNull = {0};
        DaAppendMany(&cmdNull, cmd.items, cmd.count);
        CmdAppend(&cmdNull, NULL);

        if(execvp(cmd.items[0], (char * const*) cmdNull.items) < 0) {
            VL_Log(VL_ERROR, "Could not exec child process for %s: %s", cmd.items[0], strerror(errno));
            exit(1);
        }
        VL_Assert(!"unreachable");
    }

    return cpid;
#endif
}

VLIBPROC void VL__GoRebuildUrself(int argc, char **argv, const char **src_paths, size_t path_count)
{
    VL_Assert(argc > 0);
    // We don't want to recompile if a debugger is present, this would cause
    // the debugger to get confused since it doesn't know that
    // the new process is the one that it needs to debug
    if(IsDebuggerPresent()) return;

    const char *bin_path = *argv;
    argc--;
    argv++;
#ifdef _WIN32
    // On Windows executables almost always invoked without extension, so
    // it's ./nob, not ./nob.exe. For renaming the extension is a must.
    if(!ViewEndsWith(ViewFromCstr(bin_path), VIEW_STATIC(".exe"))) {
        bin_path = temp_sprintf("%s.exe", bin_path);
    }
#endif

    int rebuild_is_needed = VL_NeedsRebuild_Impl(bin_path, src_paths, path_count);
    if(rebuild_is_needed < 0) exit(1);
    if(!rebuild_is_needed) return;

    vl_cmd cmd = {0};

    const char *old_bin_path = temp_sprintf("%s.old", bin_path);

    if(!VL_Rename(bin_path, old_bin_path)) exit(1);
    CmdAppend(&cmd, VL_REBUILD_URSELF(bin_path, src_paths[0]));
    if(!CmdRun(&cmd)) {
        VL_Rename(old_bin_path, bin_path);
        exit(1);
    }
#ifdef VL_EXPERIMENTAL_DELETE_OLD
    // NOTE: Must not delete on windows at least
    VL_DeleteFile(old_binary_path);
#endif

    CmdAppend(&cmd, bin_path);
    DaAppendMany(&cmd, argv, argc);
    if(!CmdRun(&cmd)) exit(1);
    exit(0);
}

// minirent.h SOURCE BEGIN ////////////////////////////////////////
#if defined(_WIN32)
struct DIR
{
    HANDLE hFind;
    WIN32_FIND_DATA data;
    struct dirent *dirent;
};

VLIBPROC DIR *opendir(const char *dirpath)
{
    VL_Assert(dirpath);

    char buffer[MAX_PATH];
    snprintf(buffer, MAX_PATH, "%s\\*", dirpath);

    DIR *dir = (DIR*)VL_realloc(NULL, sizeof(DIR));
    memset(dir, 0, sizeof(DIR));

    dir->hFind = FindFirstFile(buffer, &dir->data);
    if(dir->hFind == INVALID_HANDLE_VALUE) {
        // TODO: opendir should set errno accordingly on FindFirstFile fail
        // https://docs.microsoft.com/en-us/windows/win32/api/errhandlingapi/nf-errhandlingapi-getlasterror
        errno = ENOSYS;
        goto fail;
    }

    return dir;

fail:
    if(dir) {
        VL_free(dir);
    }

    return NULL;
}

VLIBPROC struct dirent *readdir(DIR *dirp)
{
    VL_Assert(dirp);

    if(dirp->dirent == NULL) {
        dirp->dirent = (struct dirent*)VL_realloc(NULL, sizeof(struct dirent));
        memset(dirp->dirent, 0, sizeof(struct dirent));
    } else {
        if(!FindNextFile(dirp->hFind, &dirp->data)) {
            if(GetLastError() != ERROR_NO_MORE_FILES) {
                // TODO: readdir should set errno accordingly on FindNextFile fail
                // https://docs.microsoft.com/en-us/windows/win32/api/errhandlingapi/nf-errhandlingapi-getlasterror
                errno = ENOSYS;
            }

            return NULL;
        }
    }

    memset(dirp->dirent->d_name, 0, sizeof(dirp->dirent->d_name));

    strncpy(
        dirp->dirent->d_name,
        dirp->data.cFileName,
        sizeof(dirp->dirent->d_name) - 1);

    return dirp->dirent;
}

VLIBPROC int closedir(DIR *dirp)
{
    VL_Assert(dirp);

    if(!FindClose(dirp->hFind)) {
        // TODO: closedir should set errno accordingly on FindClose fail
        // https://docs.microsoft.com/en-us/windows/win32/api/errhandlingapi/nf-errhandlingapi-getlasterror
        errno = ENOSYS;
        return -1;
    }

    if (dirp->dirent) {
        VL_free(dirp->dirent);
    }
    VL_free(dirp);

    return 0;
}
#endif // _WIN32
// minirent.h SOURCE END ////////////////////////////////////////

/*
file: vl_serialize.c
date: 14 Dec. 2026
author: Víctor López Cortés
version: 1.3.2
licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
dependencies: at least vl_build
*/

static vl_serialize_scope *VL__SerializeScopePush(vl_serialize_context *ctx, vl_serialize_scope_type type)
{
    vl_serialize_scope scope = {
        .type = type,
        .prev_needs_comma = false,
        .did_key = false,
    };
    DaAppend(&ctx->scopes, scope);
    return &ctx->scopes.items[ctx->scopes.count - 1];
}

static void VL__SerializeScopePop(vl_serialize_context *ctx)
{
    VL_Assert(ctx->scopes.count > 0);
    ctx->scopes.count--;
    mem_zero(&ctx->scopes.items[ctx->scopes.count], sizeof(*ctx->scopes.items));
}

static uint8_t VL__Utf8CharLen(uint8_t ch)
{
    if((ch & 0x80) == 0) return 1;

    switch(ch & 0xf0) {
        case 0xf0: return 4;
        case 0xe0: return 3;
        default:   return 2;
    }
}

static void VL__SerializeViewNoElement(vl_serialize_context *ctx, view v)
{
    const char *hex = "0123456789abcdef";
    const char *special_chars = "btnvfr";

    const char *s = v.items;
    for(size_t i = 0; i < v.count; i++) {
        uint8_t ch = ((uint8_t*)s)[i];
        if(ch == '"' || ch == '\\') {
            DaAppend(&ctx->output, '\\');
            DaAppend(&ctx->output, s[i]);
        } else if(ch >= '\b' && ch <= '\r') {
            DaAppend(&ctx->output, '\\');
            DaAppend(&ctx->output, special_chars[ch - '\b']);
        } else if(ch >= 0x20 && ch <= 0x7f) {
            DaAppend(&ctx->output, s[i]);
        } else {
            uint8_t utf8len = VL__Utf8CharLen(ch);
            if(utf8len == 1) {
                SbAppendBuf(&ctx->output, "\\u00", 4);
                DaAppend(&ctx->output, hex[(ch >> 4) % 0x0f]);
                DaAppend(&ctx->output, hex[ch % 0x0f]);
            } else {
                SbAppendBuf(&ctx->output, s + i, utf8len);
                i += utf8len - 1;
            }
        }
    }
}

//////////////////////////////////////////////

static void VL_SerializeJSON_ElementBegin(vl_serialize_context *ctx)
{
    if(ctx->scopes.count > 0) {
        vl_serialize_scope *scope = &ctx->scopes.items[ctx->scopes.count - 1];
        if(scope->prev_needs_comma && !scope->did_key) {
            DaAppend(&ctx->output, ',');
        }
        if(ctx->as.serialize.indent) {
            if(scope->did_key) DaAppend(&ctx->output, ' ');
            else {
                SbAppendf(&ctx->output, "\n%*s", (int)(ctx->scopes.count*ctx->as.serialize.indent), "");
            }
        }
    }
}

static void VL_SerializeJSON_ElementEnd(vl_serialize_context *ctx)
{
    if(ctx->scopes.count > 0) {
        vl_serialize_scope *scope = &ctx->scopes.items[ctx->scopes.count - 1];
        scope->prev_needs_comma = true;
        scope->did_key = false;
    }
}

static bool VL_SerializeJSON_ObjectBegin(vl_serialize_context *ctx)
{
    ctx->ElementBegin(ctx);
    DaAppend(&ctx->output, '{');
    VL__SerializeScopePush(ctx, SerializeScope_Object);

    return true;
}

static bool VL_SerializeJSON_AttributeNameView(vl_serialize_context *ctx, view *name)
{
    ctx->ElementBegin(ctx);
    VL_AssertMsg(ctx->scopes.count > 0, "Error: Must be in an object before adding an attribute");
    vl_serialize_scope *scope = &ctx->scopes.items[ctx->scopes.count - 1];
    VL_AssertMsg(scope->type == SerializeScope_Object, "Error: Must be in an object to make `key = value` pairs");
    VL_AssertMsg(!scope->did_key, "Error: Can only have key-value pairs, no double keys");
    
    DaAppend(&ctx->output, '"');
    VL__SerializeViewNoElement(ctx, *name);
    SbAppendf(&ctx->output, "\":");
    scope->did_key = true;

    return true;
}

static bool VL_SerializeJSON_ObjectEnd(vl_serialize_context *ctx)
{
    vl_serialize_scope *scope = &ctx->scopes.items[ctx->scopes.count - 1];
    VL_AssertMsg(scope->type == SerializeScope_Object, "Error: Last element was not an array and called VL_ObjectEnd");
    if(ctx->as.serialize.indent > 0 && scope->prev_needs_comma) {
        SbAppendf(&ctx->output, "\n%*s", (int)(ctx->as.serialize.indent*(ctx->scopes.count - 1)), "");
    }
    DaAppend(&ctx->output, '}');
    VL__SerializeScopePop(ctx);
    ctx->ElementEnd(ctx);

    return true;
}

static bool VL_SerializeJSON_ArrayBeginView(vl_serialize_context *ctx, view v)
{
    (void)v; // NOTE: JSON doesn't give a name to array elements
    ctx->ElementBegin(ctx);
    DaAppend(&ctx->output, '[');
    VL__SerializeScopePush(ctx, SerializeScope_Array);

    return true;
}

static bool VL_SerializeJSON_ArrayEnd(vl_serialize_context *ctx)
{
    vl_serialize_scope *scope = &ctx->scopes.items[ctx->scopes.count - 1];
    VL_AssertMsg(scope->type == SerializeScope_Array, "Error: Last json element was not an array and called VL_ArrayEnd");
    if(ctx->as.serialize.indent > 0 && scope->prev_needs_comma) {
        SbAppendf(&ctx->output, "\n%*s", (int)(ctx->as.serialize.indent*(ctx->scopes.count - 1)), "");
    }
    DaAppend(&ctx->output, ']');
    VL__SerializeScopePop(ctx);
    ctx->ElementEnd(ctx);

    return true;
}

//////////////////////////////////////////////

static void VL_SerializeC99_Initializer_ElementBegin(vl_serialize_context *ctx)
{
    if(ctx->scopes.count > 0) {
        vl_serialize_scope *scope = &ctx->scopes.items[ctx->scopes.count - 1];
        if(scope->prev_needs_comma && !scope->did_key) {
            DaAppend(&ctx->output, ',');
        }

        if(scope->did_key) SbAppendf(&ctx->output, ctx->as.serialize.indent ? " = " : "=");
        else if(ctx->as.serialize.indent) {
            SbAppendf(&ctx->output, "\n%*s", (int)(ctx->scopes.count*ctx->as.serialize.indent), "");
        }
    }
}

static bool VL_SerializeC99_Initializer_AttributeNameView(vl_serialize_context *ctx, view *name)
{
    ctx->ElementBegin(ctx);
    VL_AssertMsg(ctx->scopes.count > 0, "Error: Must be in an object before adding an attribute");
    vl_serialize_scope *scope = &ctx->scopes.items[ctx->scopes.count - 1];
    VL_AssertMsg(scope->type == SerializeScope_Object, "Error: Must be in an object to make `key = value` pairs");
    VL_AssertMsg(!scope->did_key, "Error: Can only have key-value pairs, no double keys");

    DaAppend(&ctx->output, '.');
    VL__SerializeViewNoElement(ctx, *name);
    scope->did_key = true;

    return true;
}

static bool VL_SerializeC99_Initializer_ArrayBeginView(vl_serialize_context *ctx, view v)
{
    (void)v; // NOTE: C99 initializers don't give a name to array elements
    ctx->ElementBegin(ctx);
    DaAppend(&ctx->output, '{');
    VL__SerializeScopePush(ctx, SerializeScope_Array);

    return true;
}

static bool VL_SerializeC99_Initializer_ArrayEnd(vl_serialize_context *ctx)
{
    vl_serialize_scope *scope = &ctx->scopes.items[ctx->scopes.count - 1];
    VL_AssertMsg(scope->type == SerializeScope_Array, "Error: Last C literal element was not an array and called VL_ArrayEnd");
    if(ctx->as.serialize.indent > 0 && scope->prev_needs_comma) {
        SbAppendf(&ctx->output, "\n%*s", (int)(ctx->as.serialize.indent*(ctx->scopes.count - 1)), "");
    }
    DaAppend(&ctx->output, '}');
    VL__SerializeScopePop(ctx);
    ctx->ElementEnd(ctx);

    return true;
}

//////////////////////////////////////////////

static void VL_SerializeXML_ElementBegin(vl_serialize_context *ctx)
{
    if(ctx->scopes.count > 0) {
        vl_serialize_scope *scope = &ctx->scopes.items[ctx->scopes.count - 1];
        if(scope->prev_needs_comma) {
            if(ctx->as.serialize.indent) {
                if(!scope->did_key) SbAppendf(&ctx->output, "\n%*s", (int)(ctx->as.serialize.indent*(ctx->scopes.count - 1)), "");
            }
        }

        if(scope->type == SerializeScope_Array) {
            if(ViewEq(scope->array_elem_name, VIEW(""))) {
                SbAppendf(&ctx->output, "<element %u>", scope->array_elem_idx);
            } else {
                SbAppendf(&ctx->output, "<"VIEW_FMT">", VIEW_ARG(scope->array_elem_name));
            }
            scope->array_elem_idx++;
        }
    }
}

static void VL_SerializeXML_ElementEnd(vl_serialize_context *ctx)
{
    VL_AssertMsg(ctx->scopes.count > 0, "Must be in a scope to call ElementEnd");
    vl_serialize_scope *scope = &ctx->scopes.items[ctx->scopes.count - 1];
    scope->prev_needs_comma = true;
    scope->did_key = false;
    if(ctx->as.serialize.as.XML.should_pop_scope) {
        ctx->as.serialize.as.XML.should_pop_scope = false;

        vl_serialize_scope_type popped_scope_type = scope->type;
        view popped_scope_current_elem = scope->current_elem;
        size_t popped_scope_array_elem_idx = scope->array_elem_idx;
        VL__SerializeScopePop(ctx);
        if(ctx->scopes.count == 0) return;
        
        if(ctx->as.serialize.indent > 0) {
            if(((popped_scope_type == SerializeScope_Array) && 
                (popped_scope_array_elem_idx != 0)) ||
               ((popped_scope_type == SerializeScope_Object) && 
                !ViewEq(popped_scope_current_elem, VIEW(""))))
            {
                SbAppendf(&ctx->output, "\n%*s", (int)(ctx->as.serialize.indent*(ctx->scopes.count - 1)), "");
            } 
        }

        scope = &ctx->scopes.items[ctx->scopes.count - 1];
        scope->did_key = false;
    }

    if(scope->type == SerializeScope_Array) {
        if(scope->array_elem_idx != 0) {
            if(ViewEq(scope->current_elem, VIEW(""))) {
                SbAppendf(&ctx->output, "</element %u>", scope->array_elem_idx - 1);
            } else {
                SbAppendf(&ctx->output, "</"VIEW_FMT">", VIEW_ARG(scope->array_elem_name));
            }
        }
    } else {
        if(!ViewEq(scope->current_elem, VIEW(""))) {
            SbAppendf(&ctx->output, "</"VIEW_FMT">", VIEW_ARG(scope->current_elem));
        }
    }
}

static bool VL_SerializeXML_ObjectBegin(vl_serialize_context *ctx)
{
    ctx->ElementBegin(ctx);
    vl_serialize_scope *scope = VL__SerializeScopePush(ctx, SerializeScope_Object);
    scope->prev_needs_comma = true;

    return true;
}

static bool VL_SerializeXML_AttributeNameView(vl_serialize_context *ctx, view *name)
{
    ctx->ElementBegin(ctx);
    VL_AssertMsg(ctx->scopes.count > 0, "Error: Must be in a scope before adding an attribute");
    vl_serialize_scope *scope = &ctx->scopes.items[ctx->scopes.count - 1];
    VL_AssertMsg(!scope->did_key, "Error: Can only have key-value pairs, no double keys");
    
    SbAppendf(&ctx->output, "<"VIEW_FMT">", VIEW_ARG(*name));
    scope->current_elem = *name;
    scope->prev_needs_comma = false;
    scope->did_key = true;

    return true;
}

static bool VL_SerializeXML_ObjectEnd(vl_serialize_context *ctx)
{
    vl_serialize_scope *scope = &ctx->scopes.items[ctx->scopes.count - 1];
    VL_AssertMsg(scope->type == SerializeScope_Object, "Error: Last XML element was not an array and called VL_ArrayEnd");
    ctx->as.serialize.as.XML.should_pop_scope = true;
    ctx->ElementEnd(ctx);
    scope = &ctx->scopes.items[ctx->scopes.count - 1];
    scope->prev_needs_comma = true;

    return true;
}

static bool VL_SerializeXML_ArrayBeginView(vl_serialize_context *ctx, view elem_name)
{
    ctx->ElementBegin(ctx);
    vl_serialize_scope *scope = VL__SerializeScopePush(ctx, SerializeScope_Array);
    scope->array_elem_name = elem_name;
    scope->prev_needs_comma = true;

    return true;
}

static bool VL_SerializeXML_ArrayEnd(vl_serialize_context *ctx)
{
    vl_serialize_scope *scope = &ctx->scopes.items[ctx->scopes.count - 1];
    VL_AssertMsg(scope->type == SerializeScope_Array, "Error: Outer scope was not an array and called VL_ArrayEnd");
    ctx->as.serialize.as.XML.should_pop_scope = true;
    ctx->ElementEnd(ctx);
    vl_serialize_scope *outer_scope = &ctx->scopes.items[ctx->scopes.count - 1];
    outer_scope->prev_needs_comma = true;

    return true;
}

//////////////////////////////////////////////

static void VL_SerializeTOML_ElementBegin(vl_serialize_context *ctx)
{
    vl_serialize_scope_type outer_scope_type = 0;
    bool outer_scope_needs_newline = false;
    if(ctx->scopes.count > 0) {
        outer_scope_type = ctx->scopes.items[ctx->scopes.count - 1].type;
        outer_scope_needs_newline = ctx->scopes.items[ctx->scopes.count - 1].scope_needs_newline;
    }
    
    vl_serialize_scope *scope;
    if(ctx->as.serialize.as.TOML.should_push_scope) {
        scope = VL__SerializeScopePush(ctx, ctx->as.serialize.as.TOML.scope_type_to_push);
    } else {
        scope = &ctx->scopes.items[ctx->scopes.count - 1];
    }

    if(ctx->as.serialize.as.TOML.ignore_element_begin) {
        ctx->as.serialize.as.TOML.ignore_element_begin = false;
        return;
    }

    if(scope->prev_needs_comma) {
        DaAppend(&ctx->output, outer_scope_needs_newline ? '\n' : ',');
    }

    if(ctx->as.serialize.indent && !outer_scope_needs_newline) {
        SbAppendf(&ctx->output, "\n%*s", (int)(ctx->as.serialize.indent*ctx->as.serialize.as.TOML.count_non_newline_scopes), "");
    }

    if(outer_scope_type == SerializeScope_Object) {
        SbAppendf(&ctx->output, VIEW_FMT"%s", VIEW_ARG(ctx->as.serialize.current_elem),
            ctx->as.serialize.indent ? " = " : "=");
    }
}

static void VL_SerializeTOML_ElementEnd(vl_serialize_context *ctx)
{
    if(ctx->scopes.count > 0) {
        vl_serialize_scope *scope = &ctx->scopes.items[ctx->scopes.count - 1];
        scope->prev_needs_comma = true;

        if(scope->scope_needs_newline) {
            DaAppend(&ctx->output, '\n');
        }
    }
}

static bool VL_SerializeTOML_ObjectBegin(vl_serialize_context *ctx)
{
    if(ctx->scopes.count <= 1) ctx->as.serialize.as.TOML.ignore_element_begin = true;
    ctx->as.serialize.as.TOML.scope_type_to_push = SerializeScope_Object;
    ctx->as.serialize.as.TOML.should_push_scope = true;
    ctx->ElementBegin(ctx);
    ctx->as.serialize.as.TOML.should_push_scope = false;

    vl_serialize_scope *scope = &ctx->scopes.items[ctx->scopes.count - 1];
    if(ctx->scopes.count == 1) {
        scope->scope_needs_newline = true;
    } else if(ctx->scopes.count > 2 || ctx->scopes.items[1].type == SerializeScope_Array) {
        ctx->as.serialize.as.TOML.count_non_newline_scopes++;
        DaAppend(&ctx->output, '{');
    } else if(ctx->scopes.count == 2) {
        if(!ctx->as.serialize.as.TOML.done_first_object) {
            ctx->as.serialize.as.TOML.done_first_object = true;
            SbAppendf(&ctx->output, "\n["VIEW_FMT"]\n", VIEW_ARG(ctx->as.serialize.current_elem));
        } else {
            SbAppendf(&ctx->output, "["VIEW_FMT"]\n", VIEW_ARG(ctx->as.serialize.current_elem));
        }

        scope->scope_needs_newline = true;
    }

    return true;
}

static bool VL_SerializeTOML_AttributeNameView(vl_serialize_context *ctx, view *name)
{
    //ctx->ElementBegin(ctx);
    VL_AssertMsg(ctx->scopes.count > 0, "Error: Must be in an object before adding an attribute");
    vl_serialize_scope *scope = &ctx->scopes.items[ctx->scopes.count - 1];
    VL_AssertMsg(scope->type == SerializeScope_Object, "Error: Must be in an object to make `key = value` pairs");
    ctx->as.serialize.current_elem = *name;

    return true;
}

static bool VL_SerializeTOML_ObjectEnd(vl_serialize_context *ctx)
{
    vl_serialize_scope *scope = &ctx->scopes.items[ctx->scopes.count - 1];
    VL_AssertMsg(scope->type == SerializeScope_Object, "Error: Last toml element was not an object and called VL_ObjectEnd");
    if(!scope->scope_needs_newline) {
        ctx->as.serialize.as.TOML.count_non_newline_scopes--;
        if(ctx->as.serialize.indent > 0 && scope->prev_needs_comma) {
            SbAppendf(&ctx->output, "\n%*s", (int)(ctx->as.serialize.indent*ctx->as.serialize.as.TOML.count_non_newline_scopes), "");
        }
        DaAppend(&ctx->output, '}');
    }
    
    VL__SerializeScopePop(ctx);
    ctx->ElementEnd(ctx);

    return true;
}

static bool VL_SerializeTOML_ArrayBeginView(vl_serialize_context *ctx, view elem_name)
{
    (void)elem_name; // NOTE: TOML doesn't give a name to array elements
    VL_AssertMsg(ctx->scopes.count > 0, "Error: An outmost scope of an array is not allowed in TOML");

    ctx->as.serialize.as.TOML.scope_type_to_push = SerializeScope_Array;
    ctx->as.serialize.as.TOML.should_push_scope = true;
    ctx->ElementBegin(ctx);
    ctx->as.serialize.as.TOML.should_push_scope = false;

    ctx->as.serialize.as.TOML.count_non_newline_scopes++;
    DaAppend(&ctx->output, '[');

    return true;
}

static bool VL_SerializeTOML_ArrayEnd(vl_serialize_context *ctx)
{
    vl_serialize_scope *scope = &ctx->scopes.items[ctx->scopes.count - 1];
    VL_AssertMsg(scope->type == SerializeScope_Array, "Error: Last toml element was not an array and called VL_ArrayEnd");
    ctx->as.serialize.as.TOML.count_non_newline_scopes--;
    if(ctx->as.serialize.indent > 0 && scope->prev_needs_comma) {
        SbAppendf(&ctx->output, "\n%*s", (int)(ctx->as.serialize.indent*ctx->as.serialize.as.TOML.count_non_newline_scopes), "");
    }
    DaAppend(&ctx->output, ']');
    VL__SerializeScopePop(ctx);
    ctx->ElementEnd(ctx);

    return true;
}

//////////////////////////////////////////////

static bool VL_SerializeOutputNull(vl_serialize_context *ctx)
{
    ctx->ElementBegin(ctx);
    SbAppendf(&ctx->output, "null");
    ctx->ElementEnd(ctx);
    return true;
}

static bool VL_SerializeOutputBool(vl_serialize_context *ctx, bool *val)
{
    VL_SerializeBool(ctx, *val);
    return true;
}
static bool VL_SerializeOutputInt(vl_serialize_context *ctx, int64_t *val)
{
    VL_SerializeBool(ctx, *val);
    return true;
}
static bool VL_SerializeOutputFloat(vl_serialize_context *ctx, double *val)
{
    VL_SerializeFloat(ctx, *val);
    return true;
}
static bool VL_SerializeOutputString(vl_serialize_context *ctx, char **val)
{
    VL_SerializeString(ctx, *val);
    return true;
}
static bool VL_SerializeOutputView(vl_serialize_context *ctx, view *val)
{
    VL_SerializeView(ctx, *val);
    return true;
}

//////////////////////////////////////////////

SERIALIZE_PROC vl_serialize_context GetSerializeContext_Impl(GetSerializeContext_opts opt)
{
    vl_serialize_context result = {0};
    result.as.serialize.indent = opt.indent;
    result.type = opt.type;
    result.as.serialize.float_fmt = opt.float_fmt ? opt.float_fmt : "%lf";
    result.is_serializing = true;

    result.SerializeNull = VL_SerializeOutputNull;
    result.SerializeOpBool = VL_SerializeOutputBool;
    result.SerializeOpInt = VL_SerializeOutputInt;
    result.SerializeOpFloat = VL_SerializeOutputFloat;
    result.SerializeOpString = VL_SerializeOutputString;
    result.SerializeOpView = VL_SerializeOutputView;
    switch(opt.type) {
        case SerializeType_JSON: {
            result.ObjectBegin = VL_SerializeJSON_ObjectBegin;
            result.AttributeNameView = VL_SerializeJSON_AttributeNameView;
            result.ObjectEnd = VL_SerializeJSON_ObjectEnd;

            result.ArrayBeginView = VL_SerializeJSON_ArrayBeginView;
            result.ArrayEnd = VL_SerializeJSON_ArrayEnd;

            result.ElementBegin = VL_SerializeJSON_ElementBegin;
            result.ElementEnd = VL_SerializeJSON_ElementEnd;
            result.as.serialize.should_quote_strings = true;
        } break;

        case SerializeType_C99_Initializer: {
            result.ObjectBegin = VL_SerializeJSON_ObjectBegin;
            result.AttributeNameView = VL_SerializeC99_Initializer_AttributeNameView;
            result.ObjectEnd = VL_SerializeJSON_ObjectEnd;

            result.ArrayBeginView = VL_SerializeC99_Initializer_ArrayBeginView;
            result.ArrayEnd = VL_SerializeC99_Initializer_ArrayEnd;

            result.ElementBegin = VL_SerializeC99_Initializer_ElementBegin;
            result.ElementEnd = VL_SerializeJSON_ElementEnd;
            result.as.serialize.should_quote_strings = true;
        } break;

        case SerializeType_XML: {
            result.ObjectBegin = VL_SerializeXML_ObjectBegin;
            result.AttributeNameView = VL_SerializeXML_AttributeNameView;
            result.ObjectEnd = VL_SerializeXML_ObjectEnd;

            result.ArrayBeginView = VL_SerializeXML_ArrayBeginView;
            result.ArrayEnd = VL_SerializeXML_ArrayEnd;

            result.ElementBegin = VL_SerializeXML_ElementBegin;
            result.ElementEnd = VL_SerializeXML_ElementEnd;
            result.as.serialize.should_quote_strings = false;
        } break;

        case SerializeType_TOML: {
            result.ObjectBegin = VL_SerializeTOML_ObjectBegin;
            result.AttributeNameView = VL_SerializeTOML_AttributeNameView;
            result.ObjectEnd = VL_SerializeTOML_ObjectEnd;

            result.ArrayBeginView = VL_SerializeTOML_ArrayBeginView;
            result.ArrayEnd = VL_SerializeTOML_ArrayEnd;

            result.ElementBegin = VL_SerializeTOML_ElementBegin;
            result.ElementEnd = VL_SerializeTOML_ElementEnd;            
            result.as.serialize.should_quote_strings = true;
        } break;

        default: {
            VL_AssertMsg(false, "Unknown serialize type");
        } break;
    }

    return result;
}

//////////////////////////////////////////////

static inline void VL__DeserializeFetchNextChunk(vl_serialize_context *ctx)
{
    if((ctx->as.deserialize.file_chunk.RemainingFileSize > 0) &&
       (ctx->as.deserialize.used_buffer_size > 
        (ctx->as.deserialize.current_chunk_size - MIN_PARSE_CHUNK_SIZE)))
    {
        size_t prev_remaining = 
            ctx->as.deserialize.current_chunk_size - ctx->as.deserialize.used_buffer_size;
        
        /* move start <-- end */
        mem_copy(ctx->as.deserialize.file_chunk.Buffer,
            ctx->as.deserialize.file_chunk.Buffer + ctx->as.deserialize.used_buffer_size,
            prev_remaining);

        uint8_t *buffer = ctx->as.deserialize.file_chunk.Buffer;
        size_t buffer_size = ctx->as.deserialize.file_chunk.BufferSize;

        ctx->as.deserialize.file_chunk.Buffer += prev_remaining;
        ctx->as.deserialize.file_chunk.BufferSize -= (uint32_t)prev_remaining;

        uint32_t curr_read_size;
        ReadFileChunk(&ctx->as.deserialize.file_chunk, ctx->as.deserialize.filename, &curr_read_size);

        ctx->as.deserialize.file_chunk.Buffer = buffer;
        ctx->as.deserialize.file_chunk.BufferSize = (uint32_t)buffer_size;
        ctx->as.deserialize.current_chunk_size = curr_read_size + prev_remaining;
    }
}

static bool VL__DeserializeGetRemaining(vl_serialize_context *ctx, view *remaining)
{
    if(ctx->as.deserialize.fatal_error) return false;

    VL__DeserializeFetchNextChunk(ctx);

    const char *start = (const char*)ctx->as.deserialize.file_chunk.Buffer + ctx->as.deserialize.used_buffer_size;
    size_t remaining_size = ctx->as.deserialize.current_chunk_size - ctx->as.deserialize.used_buffer_size;

    *remaining = ViewFromParts(start, remaining_size);
    *remaining = ViewTrimLeft(*remaining);

    return remaining_size > 0;
}

//////////////////////////////////////////////

static bool JSON_ExpectObjectBegin(vl_serialize_context *ctx)
{
    view remaining;
    if(!VL__DeserializeGetRemaining(ctx, &remaining)) return false;

    bool found_expected = (remaining.items[0] == '{');
    ctx->as.deserialize.fatal_error = !found_expected;
    ctx->as.deserialize.used_buffer_size = ctx->as.deserialize.current_chunk_size - (remaining.count - 1);
    return found_expected;
}

static bool JSON_ExpectAttributeName(vl_serialize_context *ctx, view *name)
{
    view remaining;
    if(!VL__DeserializeGetRemaining(ctx, &remaining)) return false;

    bool found_expected = (remaining.items[0] == '"');
    ViewChopLeft(&remaining, 1);
    if(name->count > 0) {
        found_expected = found_expected && ViewChopStartsWith(&remaining, *name);
    } else {
        name->items = remaining.items;
        for(int i = 0; i < remaining.count; i++) {
            if(remaining.items[i] == '"') {
                name->count = i;
                remaining.count -= i;
                remaining.items += i;
                break;
            }
        }
    }
    found_expected = found_expected && (remaining.count > 1) && (remaining.items[0] == '"');
    ViewChopLeft(&remaining, 1);
    remaining = ViewTrimLeft(remaining);
    found_expected = found_expected && (remaining.count > 1) && (remaining.items[0] == ':');
    
    if(found_expected) {
        ctx->as.deserialize.used_buffer_size = 
            ctx->as.deserialize.current_chunk_size - (remaining.count - 1);
    }
    return found_expected;
}

static bool JSON_ExpectObjectEnd(vl_serialize_context *ctx)
{
    view remaining;
    if(!VL__DeserializeGetRemaining(ctx, &remaining)) return false;

    bool found_expected = (remaining.items[0] == '}');
    remaining = ViewTrimLeft(ViewFromParts(remaining.items + 1, remaining.count - 1));
    if((remaining.count > 0) && (remaining.items[0] == ',')) {
        ViewChopLeft(&remaining, 1);
    }
    ctx->as.deserialize.fatal_error = !found_expected;
    ctx->as.deserialize.used_buffer_size = ctx->as.deserialize.current_chunk_size - remaining.count;
    return found_expected;
}

static bool JSON_ExpectArrayBegin(vl_serialize_context *ctx, view name)
{
    (void)name;
    view remaining;
    if(!VL__DeserializeGetRemaining(ctx, &remaining)) return false;

    bool found_expected = (remaining.items[0] == '[');
    ctx->as.deserialize.fatal_error = !found_expected;    
    ctx->as.deserialize.used_buffer_size = ctx->as.deserialize.current_chunk_size - (remaining.count - 1);
    return found_expected;
}

static bool JSON_ExpectArrayEnd(vl_serialize_context *ctx)
{
    view remaining;
    if(!VL__DeserializeGetRemaining(ctx, &remaining)) return false;

    bool found_expected = (remaining.items[0] == ']');
    remaining = ViewTrimLeft(ViewFromParts(remaining.items + 1, remaining.count - 1));
    if((remaining.count > 0) && (remaining.items[0] == ',')) {
        ViewChopLeft(&remaining, 1);
    }
    ctx->as.deserialize.fatal_error = !found_expected;    
    ctx->as.deserialize.used_buffer_size = ctx->as.deserialize.current_chunk_size - remaining.count;
    return found_expected;
}

//////////////////////////////////////////////

static bool VL_SerializeExpectNull(vl_serialize_context *ctx)
{
    view remaining;
    if(!VL__DeserializeGetRemaining(ctx, &remaining)) return false;

    bool found_expected = ViewChopStartsWith(&remaining, VIEW("null"));
    remaining = ViewTrimLeft(remaining);
    if((remaining.count > 0) && (remaining.items[0] == ',')) {
        ViewChopLeft(&remaining, 1);
    }
    if(found_expected) {
        ctx->as.deserialize.used_buffer_size = 
            ctx->as.deserialize.current_chunk_size - remaining.count;
    }
    return found_expected;
}

static bool VL_SerializeExpectBool(vl_serialize_context *ctx, bool *val)
{
    view remaining;
    if(!VL__DeserializeGetRemaining(ctx, &remaining)) return false;

    if(ViewChopStartsWith(&remaining, VIEW("true"))) {
        *val = true;
    } else if(ViewChopStartsWith(&remaining, VIEW("false"))) {
        *val = false;
    } else {
        return false;
    }
    remaining = ViewTrimLeft(remaining);
    if((remaining.count > 0) && (remaining.items[0] == ',')) {
        ViewChopLeft(&remaining, 1);
    }
    ctx->as.deserialize.used_buffer_size = ctx->as.deserialize.current_chunk_size - remaining.count;
    return true;
}

static bool VL_SerializeExpectInt(vl_serialize_context *ctx, int64_t *val)
{
    view remaining;
    if(!VL__DeserializeGetRemaining(ctx, &remaining)) return false;

    if(ViewParseS64(remaining, val, &remaining)) {
        remaining = ViewTrimLeft(remaining);
        if((remaining.count > 0) && (remaining.items[0] == ',')) {
            ViewChopLeft(&remaining, 1);
        }
        ctx->as.deserialize.used_buffer_size = ctx->as.deserialize.current_chunk_size - remaining.count;
        return true;
    } else {
        return false;
    }
}

static bool VL_SerializeExpectFloat(vl_serialize_context *ctx, double *val)
{
    view remaining;
    if(!VL__DeserializeGetRemaining(ctx, &remaining)) return false;

    if(ViewParseF64(remaining, val, &remaining)) {
        remaining = ViewTrimLeft(remaining);
        if((remaining.count > 0) && (remaining.items[0] == ',')) {
            ViewChopLeft(&remaining, 1);
        }
        ctx->as.deserialize.used_buffer_size = ctx->as.deserialize.current_chunk_size - remaining.count;
        return true;
    } else if(ViewChopStartsWith(&remaining, VIEW("null"))) {
        *val = NAN;
        if((remaining.count > 0) && (remaining.items[0] == ',')) {
            ViewChopLeft(&remaining, 1);
        }
        ctx->as.deserialize.used_buffer_size = ctx->as.deserialize.current_chunk_size - remaining.count;
        return true;
    } else {
        return false;
    }
}

//////////////////////////////////////////////

static bool VL_SerializeJSON_ExpectView(vl_serialize_context *ctx, view *val)
{
    view remaining;
    if(!VL__DeserializeGetRemaining(ctx, &remaining)) return false;

    bool found_expected = (remaining.items[0] == '"');
    ViewChopLeft(&remaining, 1);
    if(!found_expected) return false;

    int64_t i = 0;
    for(; i < (int64_t)remaining.count; i++) {
        if((remaining.items[i] == '"') && (remaining.items[i-1] != '\\')) {
            found_expected = true;
            break;
        }
    }
    if(!found_expected) return false;

    view result = ViewFromParts(remaining.items, i);
    remaining = ViewFromParts(remaining.items + i, remaining.count - i);
    found_expected = found_expected && (remaining.count > 1) && (remaining.items[0] == '"');

    if(found_expected) {
        ViewChopLeft(&remaining, 1);
        remaining = ViewTrimLeft(remaining);
        if((remaining.count > 0) && (remaining.items[0] == ',')) {
            ViewChopLeft(&remaining, 1);
        }

        *val = result;
        ctx->as.deserialize.used_buffer_size = 
            ctx->as.deserialize.current_chunk_size - remaining.count;
    }
    return found_expected;
}

//////////////////////////////////////////////

static bool VL_SerializeExpectString(vl_serialize_context *ctx, char **val)
{
    view result;
    bool ok = ctx->SerializeOpView(ctx, &result);
    if(ok) {
        *val = malloc(result.count + 1);
        mem_copy_non_overlapping(*val, result.items, result.count);
        (*val)[result.count] = '\0';
    }
    return ok;
}

//////////////////////////////////////////////

SERIALIZE_PROC vl_serialize_context GetDeserializeContext_Impl(GetDeserializeContext_opts opt)
{
    VL_AssertMsgAlways(opt.buffer || opt.filename, "Error: Must be given a buffer with data or a file to read from");
    vl_serialize_context result = {0};
    result.type = opt.type;
    if(!opt.buffer) {
        if(opt.buffer_size < DEFAULT_PARSE_CHUNK_SIZE) {
            opt.buffer_size = DEFAULT_PARSE_CHUNK_SIZE;
        }
        opt.buffer = malloc(opt.buffer_size);
        mem_zero((void*)opt.buffer, opt.buffer_size);
        result.as.deserialize.must_free_chunk_buffer = true;
    } else if(opt.filename) {
        VL_AssertMsgAlways(opt.buffer_size >= DEFAULT_PARSE_CHUNK_SIZE, "Error: buffer size must be at least DEFAULT_PARSE_CHUNK_SIZE size");
    }
    result.as.deserialize.file_chunk.Buffer = (uint8_t*)opt.buffer;
    result.as.deserialize.file_chunk.BufferSize = opt.buffer_size;

    if(opt.filename) {
        result.as.deserialize.filename = opt.filename;
        uint32_t curr_read_size;
        ReadFileChunk(&result.as.deserialize.file_chunk, opt.filename, &curr_read_size);
        result.as.deserialize.current_chunk_size = curr_read_size;
    } else {
        result.as.deserialize.current_chunk_size = opt.buffer_size;
    }

    result.SerializeNull = VL_SerializeExpectNull;
    result.SerializeOpBool = VL_SerializeExpectBool;
    result.SerializeOpInt = VL_SerializeExpectInt;
    result.SerializeOpFloat = VL_SerializeExpectFloat;
    result.SerializeOpString = VL_SerializeExpectString;

    switch(opt.type) {
        case SerializeType_JSON: {
            result.ObjectBegin = JSON_ExpectObjectBegin;
            result.AttributeNameView = JSON_ExpectAttributeName;
            result.ObjectEnd = JSON_ExpectObjectEnd;

            result.ArrayBeginView = JSON_ExpectArrayBegin;
            result.ArrayEnd = JSON_ExpectArrayEnd;

            result.SerializeOpView = VL_SerializeJSON_ExpectView;
        } break;

        case SerializeType_XML:
        case SerializeType_TOML:
        case SerializeType_C99_Initializer: {
            VL_AssertMsgAlways(false, "Deserializing not supported for chosen type");
        } break;

        default: {
            VL_AssertMsg(false, "Unknown serialize type");
        } break;
    }

    return result;
}

//////////////////////////////////////////////

SERIALIZE_PROC void VL_SerializeClear(vl_serialize_context *ctx)
{
    if(ctx->is_serializing) {
        /* serialization context */
        ctx->scopes.count = 0;
        ctx->output.count = 0;
        ctx->as.serialize.current_elem = VIEW("");
        if(ctx->type == SerializeType_TOML) {
            ctx->as.serialize.as.TOML.done_first_object = false;
            ctx->as.serialize.as.TOML.count_non_newline_scopes = 0;
        }
    } else {
        /* deserialization context */
        ctx->as.deserialize.current_chunk_size = 0;
        ctx->as.deserialize.used_buffer_size = 0;
        ctx->as.deserialize.fatal_error = false;
    }
}

SERIALIZE_PROC void VL_SerializeFree(vl_serialize_context *ctx)
{
    if(ctx->is_serializing) {
        /* serialization context */
        if(ctx->scopes.items != 0) {
            free(ctx->scopes.items);
            ctx->scopes.items = 0;
            ctx->scopes.capacity = 0;
            ctx->scopes.count = 0;
        }

        if(ctx->output.items != 0) {
            free(ctx->output.items);
            ctx->output.items = 0;
            ctx->output.capacity = 0;
            ctx->output.count = 0;
        }
    } else {
        /* deserialization context */
        if(ctx->as.deserialize.must_free_chunk_buffer) {
            free(ctx->as.deserialize.file_chunk.Buffer);
            ctx->as.deserialize.file_chunk.Buffer = 0;
            ctx->as.deserialize.file_chunk.BufferSize = 0;
        }
    }
}

//////////////////////////////////////////////

SERIALIZE_PROC bool VL_SerializeAttributeName(vl_serialize_context *ctx, const char *name)
{
    view v = ViewFromCstr(name);
    return ctx->AttributeNameView(ctx, &v);
}

SERIALIZE_PROC bool VL_SerializeAttributeNameView(vl_serialize_context *ctx, view name)
{
    return ctx->AttributeNameView(ctx, &name);
}

SERIALIZE_PROC bool VL_ArrayBegin_Impl(struct VL_ArrayBegin_opts opt)
{
    return opt.ctx->ArrayBeginView(opt.ctx,
            opt.elem_name ? ViewFromCstr(opt.elem_name) : VIEW(""));
}

SERIALIZE_PROC void VL_SerializeBool(vl_serialize_context *ctx, bool b)
{
    ctx->ElementBegin(ctx);
    SbAppendf(&ctx->output, b ? "true" : "false");
    ctx->ElementEnd(ctx);
}

SERIALIZE_PROC void VL_SerializeInt(vl_serialize_context *ctx, int64_t val)
{
    ctx->ElementBegin(ctx);
    SbAppendf(&ctx->output, S64_Fmt, val);
    ctx->ElementEnd(ctx);
}

SERIALIZE_PROC void VL_SerializeFloat(vl_serialize_context *ctx, double val)
{
    ctx->ElementBegin(ctx);
    if(isnan(val - val)) { /* check if val is NaN or Inf */
        SbAppendf(&ctx->output, "null");
    } else {
        SbAppendf(&ctx->output, ctx->as.serialize.float_fmt, val);
    }
    ctx->ElementEnd(ctx);
}

SERIALIZE_PROC void VL_SerializeString(vl_serialize_context *ctx, const char *s)
{
    VL_SerializeView(ctx, ViewFromCstr(s));
}

SERIALIZE_PROC void VL_SerializeView(vl_serialize_context *ctx, view v)
{
    ctx->ElementBegin(ctx);
    if(ctx->as.serialize.should_quote_strings) {
        DaAppend(&ctx->output, '"');
        VL__SerializeViewNoElement(ctx, v);
        DaAppend(&ctx->output, '"');
    } else {
        SbAppendf(&ctx->output, VIEW_FMT, VIEW_ARG(v));
    }
    ctx->ElementEnd(ctx);
}


#if defined(_WIN32)
/*
file: vl_platform_win32.c
date: 12 Dec. 2026
author: Víctor López Cortés
version: 1.0
licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
*/

VLIBPROC char *Win32_ErrorMessage(uint32_t err)
{
    static char win32ErrMsg[VL_WIN32_ERR_MSG_SIZE] = {0};
    DWORD errMsgSize = FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL, err, LANG_USER_DEFAULT, win32ErrMsg,
                                      VL_WIN32_ERR_MSG_SIZE, NULL);

    if(errMsgSize == 0) {
        if(GetLastError() != ERROR_MR_MID_NOT_FOUND) {
            if(sprintf(win32ErrMsg, "Could not get error message for 0x%X", err) > 0) {
                return (char*)&win32ErrMsg;
            } else {
                return NULL;
            }
        } else {
            if(sprintf(win32ErrMsg, "Invalid Windows Error code (0x%X)", err) > 0) {
                return (char*)&win32ErrMsg;
            } else {
                return NULL;
            }
        }
    }

    while(errMsgSize > 1 && VL_isspace(win32ErrMsg[errMsgSize - 1])) {
        win32ErrMsg[--errMsgSize] = '\0';
    }

    return win32ErrMsg;
}

VLIBPROC bool VL_SetCurrentDir(const char *path)
{
    return (bool)SetCurrentDirectory(path);
}

VLIBPROC bool VL_FileExists(const char *path)
{
    return GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES;
}

VLIBPROC vl_fd VL_FopenForRead(const char *path)
{
    SECURITY_ATTRIBUTES attr = {0};
    attr.nLength = sizeof(SECURITY_ATTRIBUTES);
    attr.bInheritHandle = TRUE;

    vl_fd result = CreateFile(
        path,
        GENERIC_READ,
        0,
        &attr,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_READONLY,
        0
    );

    // check for VL_INVALID_FD
    return result;
}

VLIBPROC vl_fd VL_FopenForWrite(const char *path)
{
    if(ViewEq(ViewFromCstr(path), VIEW("/dev/null"))) path = "NUL";

    SECURITY_ATTRIBUTES attr = {0};
    attr.nLength = sizeof(SECURITY_ATTRIBUTES);
    attr.bInheritHandle = TRUE;

    vl_fd result = CreateFile(
        path,
        GENERIC_WRITE,
        0,
        &attr,
        CREATE_ALWAYS,
        FILE_ATTRIBUTE_NORMAL,
        0
    );

    return result;
}

VLIBPROC void VL_FileClose(vl_fd fd)
{
    CloseHandle(fd);
}

VLIBPROC bool VL_FileRead(vl_fd fd, void *bytes, uint32_t bytesSize, uint32_t *bytesRead)
{
    if(!bytesRead || bytesSize == 0) {
        return false;
    }

    uint32_t toRead = min(bytesSize, WIN32_MAX_FILE_READ_WRITE);
    long unsigned int readBytes;
    if(ReadFile(fd, bytes, toRead, &readBytes, 0)) {
        *bytesRead = (uint32_t)readBytes;
        if(readBytes == 0) {
            return false;
        }
    } else {
        *bytesRead = 0;
        return false;
    }
    return true;
}

VLIBPROC bool VL_Pipe(vl_fd *fdRead, vl_fd *fdWrite)
{
    VL_Assert(fdRead != 0);
    VL_Assert(fdWrite != 0);

    SECURITY_ATTRIBUTES attr = {
        .nLength = sizeof(SECURITY_ATTRIBUTES),
        .bInheritHandle = true,
    };
    return SUCCEEDED(CreatePipe(fdRead, fdWrite, &attr, 0));
}

VLIBPROC bool VL_PipeHasData(vl_fd read, bool *hasData)
{
    if(!read || !hasData) {
        return false;
    }

    long unsigned int bytes;
    if(!SUCCEEDED(PeekNamedPipe(read, 0, 0, 0, &bytes, 0))) {
        *hasData = false;
        return false;
    }
    *hasData = bytes > 0;
    return true;
}

VLIBPROC bool VL_GetLastWriteTime(const char *file, u64 *WriteTime)
{
    bool ok = false;

    WIN32_FILE_ATTRIBUTE_DATA data;
    if(GetFileAttributesEx(file, GetFileExInfoStandard, &data) &&
        (uint64_t)data.nFileSizeHigh + (uint64_t)data.nFileSizeLow > 0)
    {
        *WriteTime = *(uint64_t*)&data.ftLastWriteTime;
        ok = true;
    }

    return ok;
}

VLIBPROC file_type VL_GetFileType(const char *path)
{
    DWORD attr = GetFileAttributesA(path);
    if(attr == INVALID_FILE_ATTRIBUTES) return VL_FILE_INVALID;
    if(attr & FILE_ATTRIBUTE_DIRECTORY) return VL_FILE_DIRECTORY;
    if(attr & FILE_ATTRIBUTE_REPARSE_POINT) return VL_FILE_SYMLINK;
    return VL_FILE_REGULAR;
}

extern struct vl_globalcontext VL_globalContext;

VLIBPROC u64 VL_GetNanos(void)
{
    VL_AssertMsg(VL_globalContext.performanceFrequency != 0, "Error: You must call VL_Init() before calling VL_GetNanos()");

    LARGE_INTEGER time;
    QueryPerformanceCounter(&time);
    u64 secs = time.QuadPart / VL_globalContext.performanceFrequency;
    u64 nanos = (time.QuadPart % VL_globalContext.performanceFrequency) * 
        VL_NANOS_PER_SEC / VL_globalContext.performanceFrequency;
    return (VL_NANOS_PER_SEC * secs + nanos) - VL_globalContext.initTime;
}

vl_platform_error ReadFileChunk(vl_file_chunk *chunk, const char *file, uint32_t *chunkSize)
{
    VL_AssertMsg(chunk->Buffer && chunk->BufferSize, "Requires a valid buffer and a buffer size");

    if(!chunk->File) {
        chunk->File = CreateFileA(file, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);
        if(chunk->File == INVALID_HANDLE_VALUE) {
            DWORD winerror = GetLastError();
            switch(winerror) {
                case ERROR_INVALID_DRIVE: fallthrough;
                case ERROR_PATH_NOT_FOUND: fallthrough;
                case ERROR_FILE_NOT_FOUND: return VL_ERROR_FILE_NOT_FOUND;
                case ERROR_ACCESS_DENIED: return VL_ERROR_FILE_ACCESS_DENIED;

                default: return VL_ERROR_FILE_UNKNOWN;
            }
        }

        LARGE_INTEGER fileSize;
        if(GetFileSizeEx(chunk->File, &fileSize) == 0) {
            // NOTE: Shouldn't fail if CreateFile didn't fail
            return VL_ERROR_FILE_UNKNOWN;
        }

        chunk->RemainingFileSize = fileSize.QuadPart;
    } else if(chunk->RemainingFileSize == 0) {
        CloseHandle(chunk->File);
        chunk->File = 0;
        return VL_ERROR_FILE_EOF;
    }
    size_t outSize = VL_min(chunk->RemainingFileSize, (size_t)chunk->BufferSize);
    outSize = VL_min(outSize, WIN32_MAX_FILE_READ_WRITE);

    DWORD BytesRead;
    if(ReadFile(chunk->File, chunk->Buffer, (uint32_t)outSize, &BytesRead, 0) && (outSize == BytesRead))
    {
        *chunkSize = (uint32_t)outSize;
    } else {
        return VL_ERROR_FILE_UNKNOWN;
    }

    chunk->RemainingFileSize -= (uint32_t)outSize;
    return VL_ERROR_NO_ERROR;
}

VLIBPROC vl_platform_error ReadEntireFile(memory_arena *arena, const char *file, char **result, size_t *resultSize)
{
    VL_Assert(arena && file && result && resultSize);

    // TODO: Support for files greater than UINT32_MAX size (ReadFile only does max UINT32_MAX)

    HANDLE filehandle = CreateFileA(file, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);
    if(filehandle == INVALID_HANDLE_VALUE) {
        DWORD winerror = GetLastError();
        switch(winerror) {
            case ERROR_INVALID_DRIVE: fallthrough;
            case ERROR_PATH_NOT_FOUND: fallthrough;
            case ERROR_FILE_NOT_FOUND: return VL_ERROR_FILE_NOT_FOUND;
            case ERROR_ACCESS_DENIED: return VL_ERROR_FILE_ACCESS_DENIED;

            default: return VL_ERROR_FILE_UNKNOWN;
        }
    }

    LARGE_INTEGER fileSize;
    if(!GetFileSizeEx(filehandle, &fileSize)) {
        return VL_ERROR_FILE_UNKNOWN;
    }
    
    if(resultSize) *resultSize = fileSize.QuadPart;

    ArenaGetRemaining_opts getrem_opt;
    getrem_opt.Arena = arena;
    getrem_opt.Alignment = 1;
    if(ArenaGetRemaining_Opt(getrem_opt) < (size_t)fileSize.QuadPart) {
        return VL_ERROR_NO_MEM;
    }

    size_t arenaMark = arena->used;

    ArenaPushSize_opts pushsize_opt;
    pushsize_opt.Arena = arena;
    pushsize_opt.RequestSize = fileSize.QuadPart;
    pushsize_opt.Alignment = 1;
    *result = (char*)ArenaPushSize_Opt(pushsize_opt);

    uint32_t fileSizeUint32 = (uint32_t)fileSize.QuadPart;
    DWORD bytesRead;

    bool ok = ReadFile(filehandle, *result, fileSizeUint32, &bytesRead, 0) && (fileSize.QuadPart == bytesRead);
    if(!ok) {
        mem_zero(arena->base + arenaMark, arena->used - arenaMark);
        arena->used = arenaMark;
    }

    CloseHandle(filehandle);

    return ok ? VL_ERROR_NO_ERROR : VL_ERROR_FILE_UNKNOWN;
}

VLIBPROC vl_platform_error WriteEntireFile(const char *file, const void *data, size_t size)
{
    HANDLE fhandle = CreateFileA(file, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if(fhandle == INVALID_HANDLE_VALUE) {
        DWORD error = GetLastError();
        switch(error) {
            case ERROR_INVALID_DRIVE: fallthrough;
            case ERROR_PATH_NOT_FOUND: fallthrough;
            case ERROR_FILE_NOT_FOUND: return VL_ERROR_FILE_NOT_FOUND;
            case ERROR_ACCESS_DENIED: return VL_ERROR_FILE_ACCESS_DENIED;

            default: return VL_ERROR_FILE_UNKNOWN;
        }
    }

    uint8_t *fData = (uint8_t*)data;
    size_t bytesToWriteTotal = size;
    size_t bytesWrittenTotal = 0;
    DWORD bytesWritten = 0;
    while(bytesToWriteTotal > bytesWrittenTotal) {
        DWORD writeLength = (DWORD)VL_min(bytesToWriteTotal - bytesWrittenTotal, WIN32_MAX_FILE_READ_WRITE);
        if(!WriteFile(fhandle, fData, writeLength, &bytesWritten, 0)) {
            CloseHandle(fhandle);
            return VL_ERROR_FILE_UNKNOWN;
        }
        bytesWrittenTotal += (size_t)bytesWritten;
        fData += (size_t)bytesWritten;
    }

    CloseHandle(fhandle);
    return VL_ERROR_NO_ERROR;
}

VLIBPROC vl_platform_error VL_DeleteFile(const char *path)
{
    if(!DeleteFileA(path)) {
        DWORD error = GetLastError();
        switch(error) {
            case ERROR_FILE_NOT_FOUND: return VL_ERROR_FILE_NOT_FOUND;
            case ERROR_ACCESS_DENIED: return VL_ERROR_FILE_ACCESS_DENIED;
            default: return VL_ERROR_FILE_UNKNOWN;
        }
    }
    return VL_ERROR_NO_ERROR;
}

#else
/*
file: vl_platform_unix.c
date: 12 Dec. 2026
author: Víctor López Cortés
version: 1.0
licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
*/

#include <time.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

VLIBPROC bool VL_SetCurrentDir(const char *path)
{
    return chdir(path) >= 0;
}

VLIBPROC bool VL_FileExists(const char *path)
{
    return access(path, F_OK) == 0;
}

VLIBPROC vl_fd VL_FopenForRead(const char *path)
{
    return (vl_fd)open(path, O_RDONLY);
}

VLIBPROC vl_fd VL_FopenForWrite(const char *path)
{
    if(ViewEq(ViewFromCstr(path), VIEW("NUL"))) path = "/dev/null";
    return (vl_fd)open(
        path,
        O_WRONLY | O_CREAT | O_TRUNC,
        S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH
    );
}

VLIBPROC void VL_FileClose(vl_fd fd)
{
    close(fd);
}

VLIBPROC bool VL_FileRead(vl_fd fd, void *bytes, uint32_t bytesSize, uint32_t *bytesRead)
{
    if(!bytesRead || bytesSize == 0) {
      return false;
    }

    size_t toRead = min((size_t)bytesSize, LINUX_MAX_FILE_READ_WRITE);
    ssize_t bytes = read(fd, bytes, toRead);
    *bytesRead = (uint32_t)bytes;
    return bytes > 0;
}

#include <string.h> /* strstr */
bool IsDebuggerPresent(void)
{
    // https://stackoverflow.com/questions/3596781/how-to-detect-if-the-current-process-is-being-run-by-gdb
    char buf[4096];
    const int status_fd = open("/proc/self/status", O_RDONLY);
    if (status_fd == -1)
        return false;

    const ssize_t num_read = read(status_fd, buf, sizeof(buf) - 1);
    close(status_fd);

    if (num_read <= 0)
        return false;

    buf[num_read] = '\0';
    char tracerPidString[] = "TracerPid:";
    const char *tracer_pid_ptr = strstr(buf, tracerPidString); // TODO: use ViewFind (when it is better)
    if (!tracer_pid_ptr)
        return false;
    
    for(const char* characterPtr = tracer_pid_ptr + sizeof(tracerPidString) - 1; characterPtr <= buf + num_read; ++characterPtr) {
        if (VL_isspace(*characterPtr))
            continue;
        else
            // Do not include '0'
            return *characterPtr > '0' && *characterPtr <= '9';
    }

    return false;
}

VLIBPROC bool VL_GetLastWriteTime(const char *file, u64 *WriteTime)
{
    bool ok = false;
    struct stat attr;
    if(!stat(file, &attr) && attr.st_size > 0) {
        ok = true;
        *WriteTime = *(uint64_t*)&attr.st_mtim;
    }
    return ok;
}

VLIBPROC file_type VL_GetFileType(const char *path)
{
    struct stat statbuf;
    if(lstat(path, &statbuf) < 0) return VL_FILE_INVALID;
    if(S_ISREG(statbuf.st_mode)) return VL_FILE_REGULAR;
    if(S_ISDIR(statbuf.st_mode)) return VL_FILE_DIRECTORY;
    if(S_ISLNK(statbuf.st_mode)) return VL_FILE_SYMLINK;
    return VL_FILE_OTHER;
}

extern struct vl_globalcontext VL_globalContext;

VLIBPROC u64 VL_GetNanos(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (VL_NANOS_PER_SEC * ts.tv_sec + ts.tv_nsec) - VL_globalContext.initTime;
}

vl_platform_error ReadFileChunk(vl_file_chunk *chunk, const char *file, uint32_t *chunkSize)
{
    if(!Chunk->didFirstIteration) {
        Chunk->didFirstIteration = true;
        Chunk->fd = open(File, O_RDONLY);
        if(Chunk->fd == -1) {
            if(errno == EACCES || errno == EPERM) return VL_ERROR_FILE_ACCESS_DENIED;
            if(errno == ENOMEM) return VL_ERROR_NO_MEM;
            if(errno == EOVERFLOW) return VL_ERROR_FILE_TOO_BIG;
            if(errno == EBADF || errno == ENOENT) return VL_ERROR_FILE_NOT_FOUND;
            return VL_ERROR_FILE_UNKNOWN;
        }

        struct stat stat;
        if(fstat(Chunk->fd, &stat) == -1) {
            close(Chunk->fd);
            return VL_ERROR_FILE_UNKNOWN;
        }

        Chunk->RemainingFileSize = stat.st_size;
    } else if(Chunk->RemainingFileSize == 0) {
        if(Chunk->fd > 2) close(Chunk->fd); // I don't think I should try to close stdin, stdout, stderr?
        Chunk->didFirstIteration = false;
        Chunk->fd = 0;
        return VL_ERROR_FILE_EOF;
    }

    size_t OutSize = min(Chunk->RemainingFileSize, (size_t)Chunk->BufferSize);

    if(OutSize == (size_t)read(Chunk->fd, Chunk->Buffer, OutSize)) {
        *ChunkSize = (uint32_t)OutSize;
    } else {
        return VL_ERROR_FILE_UNKNOWN;
    }

    Chunk->RemainingFileSize -= (uint32_t)OutSize;
    return VL_ERROR_NO_ERROR;
}

VLIBPROC vl_platform_error ReadEntireFile(memory_arena *arena, const char *file, char **result, size_t *resultSize)
{
    Assert(arena && file && result && resultSize);
    int fd = open(File, O_RDONLY);
    if(fd == -1) {
        if(errno == EACCES || errno == EPERM) return VL_ERROR_FILE_ACCESS_DENIED;
        if(errno == ENOMEM) return VL_ERROR_NO_MEM;
        if(errno == EOVERFLOW) return VL_ERROR_FILE_TOO_BIG;
        if(errno == EBADF || errno == ENOENT) return VL_ERROR_FILE_NOT_FOUND;
        return VL_ERROR_FILE_UNKNOWN;
    }

    struct stat stat;
    if(fstat(fd, &stat) == -1) {
        close(fd);
        return VL_ERROR_FILE_UNKNOWN;
    }

    if(resultSize) *resultSize = stat.st_size;

    ArenaGetRemaining_opts getrem_opt;
    getrem_opt.Arena = arena;
    // for binary files
    getrem_opt.Alignment = 1;

    *resultSize = fileSize.QuadPart;
    if(ArenaGetRemaining_Opt(getrem_opt) < (size_t)fileSize.QuadPart) {
        return VL_ERROR_NO_MEM;
    }

    size_t arenaMark = arena->used;

    ArenaPushSize_opts pushsize_opt;
    pushsize_opt.Arena = arena;
    pushsize_opt.RequestSize = fileSize.QuadPart;
    pushsize_opt.Alignment = 1;
    *result = (char*)ArenaPushSize_Opt(pushsize_opt);

    ssize_t bytesRead = read(fd, result, stat.st_size);
    if(bytesRead != stat.st_size) {
        close(fd);
        mem_zero(Arena->base + arenaMark, Arena->used - arenaMark);
        Arena->used = arenaMark;
        return VL_ERROR_FILE_UNKNOWN;
    }

    close(fd);
}

VLIBPROC vl_platform_error WriteEntireFile(const char *file, const void *data, size_t size)
{
    int fd = open(File, O_CREAT | O_WRONLY | O_TRUNC);
    if(fd == -1) {
        if(errno == EACCES || errno == EPERM) return VL_ERROR_FILE_ACCESS_DENIED;
        if(errno == ENOMEM) return VL_ERROR_NO_MEM;
        if(errno == EOVERFLOW) return VL_ERROR_FILE_TOO_BIG;
        if(errno == EBADF || errno == ENOENT) return VL_ERROR_FILE_NOT_FOUND;
        return VL_ERROR_FILE_UNKNOWN;
    }

    uint8_t *fData = (uint8_t*)Data;
    ssize_t bytesToWriteTotal = (ssize_t)Size;
    ssize_t bytesWrittenTotal = 0;
    while(bytesToWriteTotal > bytesWrittenTotal) {
        ssize_t bytesWritten = write(fd, fData, bytesToWriteTotal - bytesWrittenTotal);
        if(bytesWritten == -1) {
            close(fd);
            return VL_ERROR_FILE_UNKNOWN;
        }
        bytesWrittenTotal += bytesWritten;
        fData += bytesWritten;
    }

    close(fd);
    return VL_ERROR_NO_ERROR;
}

VLIBPROC vl_platform_error VL_DeleteFile(const char *path)
{
    if(remove(path) < 0) {
        switch(errno) {
            case EBUSY: fallthrough;
            case EFAULT: fallthrough;
            case EPERM: fallthrough;
            case EROFS: fallthrough;
            case EACCES: return VL_ERROR_FILE_ACCESS_DENIED;

            case ENOENT: return VL_ERROR_FILE_NOT_FOUND;

            case EIO: fallthrough;
            default: return VL_ERROR_FILE_UNKNOWN;
        }
    }
    return VL_ERROR_NO_ERROR;
}

#if defined(__gnu_linux__)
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
#elif defined(__APPLE__) && defined(__MACH__)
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
#endif // defined(__gnu_linux__)
#endif // defined(_WIN32)

#endif // VICLIB_IMPLEMENTATION

#endif // VICLIB_H
