// src/f4staging/f4blk_140600000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"

// @f4 0x140609120
namespace f4m_140609120 {
// Appends a BSFixedString built from a C string to an owner's string array and returns the new element's index.

class BSFixedString
{
public:
    BSFixedString(const char* a_string);

    void* data;
};

struct FixedStringArrayOwner_140609120
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    BSTArrayHeapAllocator stringsAllocator;
    BSTArrayBase strings;
};

void* FUN_140036a00(FixedStringArrayOwner_140609120* a_owner);

int FUN_140609120(FixedStringArrayOwner_140609120* a_owner, const char* a_string)
{
    void* slot = FUN_140036a00(a_owner);
    new (slot) BSFixedString(a_string);
    return a_owner->strings.size - 1;
}
}   // namespace f4m_140609120
