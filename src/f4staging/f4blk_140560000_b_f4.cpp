// src/f4staging/f4blk_140560000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14056b7c0
namespace f4m_14056b7c0 {
// Constructor of a small object: vtable, a BSFixedString name at +0x08, then owner, id, flags and state.

class BSFixedString {
public:
    BSFixedString(const char* str);
};

class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();
    BSFixedString name;   // +0x08
    void* owner;          // +0x10
    int id;               // +0x18
    int flags;            // +0x1c
    short state;          // +0x20

    BGSBaseAlias(void* o, int i)
        : name((const char*)0), owner(o), id(i), flags(0), state(0)
    {
    }
};

BGSBaseAlias* FUN_14056b7c0(BGSBaseAlias* self, void* o, int i)
{
    __assume(self != 0);
    return new (self) BGSBaseAlias(o, i);
}
}   // namespace f4m_14056b7c0
