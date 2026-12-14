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