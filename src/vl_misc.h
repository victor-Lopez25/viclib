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
