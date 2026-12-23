#include "f4_common.h"

extern "C" int memcmp(const void* buf1, const void* buf2, size_t count);

class JsonValue1414827e0
{
public:
    bool operator==(const JsonValue1414827e0& other) const;
};

struct JsonCZString1414827e0
{
    const char* str;
    uint32_t lengthFlags;
};

struct JsonPair1414827e0
{
    JsonCZString1414827e0 first;
    JsonValue1414827e0 second;
};

extern bool FUN_14148aef0(const JsonValue1414827e0& left, const JsonValue1414827e0& right);

// src: PC_PDB_2019 0x1414827e0
bool operator==(const JsonPair1414827e0& _Left, const JsonPair1414827e0& _Right)
{
    bool equal;

    if (!_Left.first.str) {
        uint32_t rightFlags = _Right.first.lengthFlags;
        equal = _Left.first.lengthFlags == rightFlags;
    }
    else {
        uint32_t leftLength = _Left.first.lengthFlags >> 2;
        uint32_t rightLength = _Right.first.lengthFlags >> 2;
        if (leftLength != rightLength)
            equal = false;
        else
            equal = memcmp(_Left.first.str, _Right.first.str, leftLength) == 0;
    }

    if (equal && FUN_14148aef0(_Left.second, _Right.second))
        return true;
    return false;
}
