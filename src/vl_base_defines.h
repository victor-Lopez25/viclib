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