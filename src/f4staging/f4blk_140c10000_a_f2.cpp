// src/f4staging/f4blk_140c10000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140c1a9b0
namespace f4m_140c1a9b0 {
// The original is a member of an anonymous-namespace sorter class, which cannot be spelled here, so the
// function keeps its address placeholder.

struct PipboyObject;
struct BSFixedStringCS { void* pData; };

struct PipboyIntValue { uint8_t pad[0x18]; int value; };
struct PipboyFloatValue { uint8_t pad[0x18]; float value; };
struct PipboyUIntValue { uint8_t pad[0x18]; uint32_t value; };

extern const uint8_t DAT_145a69460[];
extern const uint8_t DAT_145a693a8[];

PipboyObject* FUN_140c12e60(PipboyObject* apObject, const BSFixedStringCS& arEntryName);
PipboyUIntValue* FUN_140b8acf0(PipboyObject* apObject, const uint8_t* key);
PipboyFloatValue* FUN_140b9bf90(PipboyObject* apObject, const uint8_t* key);
PipboyIntValue* FUN_140b9aea0(PipboyObject* apObject, const uint8_t* key);

template <class T>
static __forceinline int CompareNullable(T* a, T* b)
{
    int result = 0;
    if (a) {
        if (!b) result = -1;
    } else if (b) {
        result = 1;
    }
    return result;
}

int FUN_140c1a9b0(void* self, PipboyObject* apP0, PipboyObject* apP1, const BSFixedStringCS& arEntryName)
{
    PipboyObject* p0 = FUN_140c12e60(apP0, arEntryName);
    PipboyObject* p1 = FUN_140c12e60(apP1, arEntryName);
    int result = CompareNullable(p0, p1);
    if (!p0 || !p1) return result;
    PipboyUIntValue* format = FUN_140b8acf0(p0, DAT_145a69460);
    switch (format->value) {
    case 0: {
        PipboyIntValue* a = FUN_140b9aea0(p0, DAT_145a693a8);
        PipboyIntValue* b = FUN_140b9aea0(p1, DAT_145a693a8);
        result = CompareNullable(a, b);
        if (!a || !b) return result;
        if (a->value < b->value) result = 1;
        else if (a->value > b->value) result = -1;
        break;
    }
    case 2: {
        PipboyFloatValue* a = FUN_140b9bf90(p0, DAT_145a693a8);
        PipboyFloatValue* b = FUN_140b9bf90(p1, DAT_145a693a8);
        result = CompareNullable(a, b);
        if (!a || !b) return result;
        if (a->value < b->value) result = 1;
        else if (a->value > b->value) result = -1;
        break;
    }
    }
    return result;
}
}   // namespace f4m_140c1a9b0
