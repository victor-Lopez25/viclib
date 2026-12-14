#define VL_REBUILD_URSELF(bin_path, src_path) VL_DEFAULT_REBUILD_URSELF(bin_path, src_path), VL_CC_DEBUG_INFO
#define VL_SERIALIZE_IMPLEMENTATION
#include "../vl_serialize.h"

#include <float.h>

int main(int argc, char **argv)
{
    VL_GO_REBUILD_URSELF(argc, argv, "vl_serialize.h");

    char data[] = 
        "{\n"
        "  \"somenullobj\": null,\n"
        "  \"boolean-values\": [\n"
        "    true,\n"
        "    false\n"
        "  ],\n"
        "  \"integers\": [\n"
        "    0,\n"
        "    1,\n"
        "    2,\n"
        "    3\n"
        "  ],\n"
        "  \"string-values\": [\n"
        "    \"hyper!\",\n"
        "    \"In the view\"\n"
        "  ]\n"
        "  \"floating-point-values\": [\n"
        "    0.0,\n"
        "    -0.0,\n"
        "    134.576,\n"
        "    null,\n"
        "    null\n"
        "  ]\n"
        "  \"another-object\": {\n"
        "    \"empty-array\": [],\n"
        "    \"empty-object\": {}\n"
        "  },\n"
        "  \"deep-object\": {\n"
        "    \"deeper-object\": {\n"
        "      \"deeperer-object\": {\n"
        "        \"deep-arr\": [\n"
        "          \"abcdef\",\n"
        "          \"ghijkl\"\n"
        "        ],\n"
        "        \"value\": 10\n"
        "      }\n"
        "    }\n"
        "  }\n"
        "}";

    vl_serialize_context ctx = GetDeserializeContext(SerializeType_JSON, .buffer = data, .buffer_size = sizeof(data));

    VL_Assert(VL_ObjectBegin(&ctx));
    if(VL_AttributeName(&ctx, "somenullobj")) {
        VL_Assert(VL_SerializeNull(&ctx));
    }

    if(VL_AttributeName(&ctx, "boolean-values")) {
        VL_Assert(VL_ArrayBegin(&ctx));
            bool boolean;
            VL_Assert(VL_SerializeOpBool(&ctx, &boolean) && boolean);
            VL_Assert(VL_SerializeOpBool(&ctx, &boolean) && !boolean);
        VL_Assert(VL_ArrayEnd(&ctx));
    }

    if(VL_AttributeName(&ctx, "integers")) {
        VL_Assert(VL_ArrayBegin(&ctx));
            int64_t val;
            for(int i = 0; i < 4; i++) {
                VL_Assert(VL_SerializeOpInt(&ctx, &val) && (val == i));
            }
        VL_Assert(VL_ArrayEnd(&ctx));
    }

    if(VL_AttributeName(&ctx, "string-values")) {
        VL_Assert(VL_ArrayBegin(&ctx));
            char *s;
            VL_Assert(VL_SerializeOpString(&ctx, &s) && !strcmp(s, "hyper!"));
            free(s); // remember to free this!

            view v;
            VL_Assert(VL_SerializeOpView(&ctx, &v) && ViewEq(v, VIEW("In the view")));
        VL_Assert(VL_ArrayEnd(&ctx));
    }

    VL_AttributeName(&ctx, "floating-point-values");
    VL_ArrayBegin(&ctx);
        double val;
        // NOTE: float parsing is pretty bad in viclib.h (specifically for exponent parsing)
        //       will rework soon
        VL_Assert(VL_SerializeOpFloat(&ctx, &val));
        VL_Assert(VL_SerializeOpFloat(&ctx, &val));
        VL_Assert(VL_SerializeOpFloat(&ctx, &val));
        VL_Assert(VL_SerializeOpFloat(&ctx, &val));
        VL_Assert(VL_SerializeOpFloat(&ctx, &val));
    VL_ArrayEnd(&ctx);

    if(VL_AttributeName(&ctx, "another-object")) {
        VL_Assert(VL_ObjectBegin(&ctx));
            if(VL_AttributeName(&ctx, "empty-array")) {
                VL_Assert(VL_ArrayBegin(&ctx));
                VL_Assert(VL_ArrayEnd(&ctx));
            }

            if(VL_AttributeName(&ctx, "empty-object")) {
                VL_Assert(VL_ObjectBegin(&ctx));
                VL_Assert(VL_ObjectEnd(&ctx));
            }
        VL_Assert(VL_ObjectEnd(&ctx));
    }

    if(VL_AttributeName(&ctx, "deep-object")) {
        VL_Assert(VL_ObjectBegin(&ctx));
        if(VL_AttributeName(&ctx, "deeper-object")) {
            VL_Assert(VL_ObjectBegin(&ctx));
            if(VL_AttributeName(&ctx, "deeperer-object")) {
                VL_Assert(VL_ObjectBegin(&ctx));
                    if(VL_AttributeName(&ctx, "deep-arr")) {
                        VL_Assert(VL_ArrayBegin(&ctx));
                        view v;
                        VL_Assert(VL_SerializeOpView(&ctx, &v));
                        VL_Assert(VL_SerializeOpView(&ctx, &v));
                        VL_Assert(VL_ArrayEnd(&ctx));
                    }

                    if(VL_AttributeName(&ctx, "value")) {
                        int64_t val;
                        VL_Assert(VL_SerializeOpInt(&ctx, &val));
                    }
                VL_Assert(VL_ObjectEnd(&ctx));
            }
            VL_Assert(VL_ObjectEnd(&ctx));
        }
        VL_Assert(VL_ObjectEnd(&ctx));
    }
    VL_Assert(VL_ObjectEnd(&ctx));

    return 0;
}