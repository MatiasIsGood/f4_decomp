// src/f4staging/f4blk_141610000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1416182e0
namespace f4m_1416182e0 {
// Placement-constructs a named entry: a BSFixedString name, a copied 8-byte value and an owner pointer.

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& a_rhs);

    const char* data;
};

struct NamedEntry
{
    NamedEntry(void* a_owner, const BSFixedString& a_name, const uint64_t& a_value) :
        name(a_name),
        value(a_value),
        owner(a_owner)
    {
    }

    BSFixedString name;
    uint64_t value;
    void* owner;
};

void FUN_1416182e0(void* a_memory, void* a_owner, const BSFixedString& a_name, const uint64_t& a_value)
{
    new (a_memory) NamedEntry(a_owner, a_name, a_value);
}
}   // namespace f4m_1416182e0
