#include <stdlib.h>
#include <stdio.h>

#if defined(_MSC_VER)
#include "raddbg_markup.h"
#endif

#define VICLIB_IMPLEMENTATION
#include "../lib/viclib.h"

void TestViewStrs()
{
    view T1 = VIEW_STATIC("1020");
    view T2 = ViewFromParts("1020", 4);
    view T3 = ViewFromCstr("1020");
    VL_Assert(ViewEq(T1, T2) && ViewEq(T2, T3));

    printf("Chop \""VIEW_FMT"\" by delim '0': ", VIEW_ARG(T1));
    view T4 = ViewChopByDelim(&T1, '0');
    printf("Chopped: \""VIEW_FMT"\"\tRemaining: \""VIEW_FMT"\"\n", VIEW_ARG(T4), VIEW_ARG(T1));
    VL_Assert(ViewEq(T4, VIEW("1")) && ViewEq(T1, VIEW("20")));

    printf("Chop \""VIEW_FMT"\" by view \"02\": ", VIEW_ARG(T2));
    view T5 = ViewChopByView(&T2, VIEW("02"));
    printf("Chopped: \""VIEW_FMT"\"\tRemaining: \""VIEW_FMT"\"\n", VIEW_ARG(T5), VIEW_ARG(T2));
    VL_Assert(ViewEq(T5, VIEW("1")) && ViewEq(T2, VIEW("0")));

    printf("Chop \""VIEW_FMT"\" left by 1:\t", VIEW_ARG(T3));
    view T6 = ViewChopLeft(&T3, 1);
    printf("Chopped: \""VIEW_FMT"\"\tRemaining: \""VIEW_FMT"\"\n", VIEW_ARG(T6), VIEW_ARG(T3));
    VL_Assert(ViewEq(T6, VIEW("1")) && ViewEq(T3, VIEW("020")));

    printf("Chop \""VIEW_FMT"\" right by 1:\t", VIEW_ARG(T3));
    T6 = ViewChopRight(&T3, 1);
    printf("Chopped: \""VIEW_FMT"\"\tRemaining: \""VIEW_FMT"\"\n", VIEW_ARG(T6), VIEW_ARG(T3));
    VL_Assert(ViewEq(T6, VIEW("0")) && ViewEq(T3, VIEW("02")));

    view T7 = VIEW_STATIC("\t \nHello\v\f\r");
    T6 = ViewTrim(T7);
    VL_Assert(ViewStartsWith(T6, VIEW("Hell")));
    VL_Assert(ViewFind(T6, VIEW("ell")) != 0);
    VL_Assert(ViewEndsWith(T6, VIEW("ello")));
    printf("To trim: \""VIEW_FMT"\"\tTrimmed: \""VIEW_FMT"\"\n", VIEW_ARG(T7), VIEW_ARG(T6));

    view T8 = ViewSlice(T6, 2, 4);
    printf("To slice: \""VIEW_FMT"\"\tSliced (2, 4): \""VIEW_FMT"\"\n", VIEW_ARG(T6), VIEW_ARG(T8));

    view T9 = 
        VIEW("typedef struct {\r\n"
             "    const char *items;\r\n"
             "    size_t count;\n"
             "} view;\n"
             "#define VIEW(cstr_lit) view_FromParts((cstr_lit), sizeof(cstr_lit) - 1)\r\n"
             "#define VIEW_STATIC(cstr_lit) {(const char*)(cstr_lit), sizeof(cstr_lit) - 1}\n"
             "#define VIEW_FMT \"%.*s\"\n"
             "#define VIEW_ARG(v) (int)(v).count, (v).items\n");
    view T10 = T9;
    printf("Splitting lines:\n"
           "source string: \""VIEW_FMT"\"\n", VIEW_ARG(T9));

    ViewIterateLines(&T9, lineIdx, line) printf("line %d: \'"VIEW_FMT"\'\n", (int)lineIdx, VIEW_ARG(line));

    view T11 = T10;
    printf("Splitting spaces:\n");
    ViewIterateSpaces(&T10, wordIdx, word)
        printf("word %d: \""VIEW_FMT"\"\t", (int)wordIdx, VIEW_ARG(word));

    printf("\nSplitting by separators:\n");
    view delims = VIEW_STATIC(" {}*;#().,");
    ViewIterateDelimiters(&T11, delims, tokIdx, token, delim)
        if((token.count > 0 && !(token.count == 1 && token.items[0] == '\n')) || delim != ' ')
            printf("token %d: \""VIEW_FMT"\"\tdelim found: '%c'\n", (int)tokIdx, VIEW_ARG(token), delim);
}

void TestParsing()
{
    view TestStr = VIEW_STATIC("123");
    s64 Val;
    bool ok = ViewParseS64(TestStr, &Val, 0);
    VL_Assert(ok);
    printf(S64_Fmt"\n", Val);

    TestStr = VIEW("+123Hello");
    view Remaining;
    VL_Assert(ViewParseS64(TestStr, &Val, &Remaining));
    printf("string: \""VIEW_FMT"\" -> num: "S64_Fmt", remaining: \""VIEW_FMT"\"\n",
           VIEW_ARG(TestStr), Val, VIEW_ARG(Remaining));

    TestStr = VIEW("-123");
    VL_Assert(ViewParseS64(TestStr, &Val, 0));
    printf(S64_Fmt"\n", Val);
    TestStr = VIEW("+123");
    VL_Assert(ViewParseS64(TestStr, &Val, 0));
    printf(S64_Fmt"\n", Val);

    TestStr = VIEW("0xFF");
    VL_Assert(ViewParseS64(TestStr, &Val, 0));
    printf(S64_Fmt"\n", Val);

    TestStr = VIEW("0b0110");
    VL_Assert(ViewParseS64(TestStr, &Val, 0));
    printf(S64_Fmt"\n", Val);

    TestStr = VIEW("-0d1234");
    VL_Assert(ViewParseS64(TestStr, &Val, 0));
    printf(S64_Fmt"\n", Val);

    f64 F64Val;
    TestStr = VIEW("2.71828");
    VL_Assert(ViewParseF64(TestStr, &F64Val, 0) == PARSE_OK);
    printf("%lf\n", F64Val);

    TestStr = VIEW("-.135hello");
    VL_Assert(ViewParseF64(TestStr, &F64Val, &TestStr) == PARSE_OK);
    printf("val: %lf, rem: "VIEW_FMT"\n", F64Val, VIEW_ARG(TestStr));

    TestStr = VIEW("1.32e+4hello");
    VL_Assert(ViewParseF64(TestStr, &F64Val, &TestStr) == PARSE_OK);
    printf("val: %lf, rem: "VIEW_FMT"\n", F64Val, VIEW_ARG(TestStr));
    printf("val: %lf\n", 1.32e+4);

    TestStr = VIEW("1.32e-3hello");
    VL_Assert(ViewParseF64(TestStr, &F64Val, &TestStr) == PARSE_OK);
    printf("val: %lf, rem: "VIEW_FMT"\n", F64Val, VIEW_ARG(TestStr));
    printf("val: %lf\n", 1.32e-3);
}

void TestLoc()
{
    printf("current code location with different styles:\n");
    printf(LOC_MSVC_STR"\n");
    printf(LOC_UNIX_STR"\n");
    printf(LOC_STR"\n\n");
}

void TestIntrinsics(void) {
    printf("CountLeadingZerosU32(0b000110110100) = %u\n", CountLeadingZerosU32(0b000110110100));
    printf("CountLeadingZerosU64(0b000110110100) = %u\n", CountLeadingZerosU64(0b000110110100));
    printf("CountTrailingZerosU32(0b000110110100) = %u\n", CountTrailingZerosU32(0b000110110100));
    printf("CountTrailingZerosU64(0b000110110100) = %u\n", CountTrailingZerosU64(0b000110110100));
    printf("CountLeadingZerosSafeU32(0b000110110100) = %u\n", CountLeadingZerosSafeU32(0b000110110100));
    printf("CountLeadingZerosSafeU64(0b000110110100) = %u\n", CountLeadingZerosSafeU64(0b000110110100));
    printf("CountTrailingZerosSafeU32(0b000110110100) = %u\n", CountTrailingZerosSafeU32(0b000110110100));
    printf("CountTrailingZerosSafeU64(0b000110110100) = %u\n", CountTrailingZerosSafeU64(0b000110110100));

    printf("CountLeadingZerosU32(0) = %u\n", CountLeadingZerosU32(0)); /* These are undefined */
    printf("CountLeadingZerosU64(0) = %u\n", CountLeadingZerosU64(0)); /* These are undefined */
    printf("CountTrailingZerosU32(0) = %u\n", CountTrailingZerosU32(0)); /* These are undefined */
    printf("CountTrailingZerosU64(0) = %u\n", CountTrailingZerosU64(0)); /* These are undefined */

    printf("CountLeadingZerosSafeU32(0) = %u\n", CountLeadingZerosSafeU32(0));
    printf("CountLeadingZerosSafeU64(0) = %u\n", CountLeadingZerosSafeU64(0));
    printf("CountTrailingZerosSafeU32(0) = %u\n", CountTrailingZerosSafeU32(0));
    printf("CountTrailingZerosSafeU64(0) = %u\n", CountTrailingZerosSafeU64(0));
}

bool IsSorted(int *arr, int len) {
    for(int i = 0; i < len - 1; i++) {
        if(arr[i] > arr[i + 1]) {
            return false;
        }
    }
    return true;
}

void TestAll()
{
    TestViewStrs();
    TestParsing();
    TestLoc();
    TestIntrinsics();
}

int main()
{
    TestAll();
    //TestParsing();

    return 0;
}