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

