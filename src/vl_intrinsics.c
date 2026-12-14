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