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