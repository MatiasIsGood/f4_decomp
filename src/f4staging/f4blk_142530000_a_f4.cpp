// src/f4staging/f4blk_142530000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14253aaa0
namespace f4m_14253aaa0 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    void* data;
};

struct NamedEntry_14253aaa0 {
    uint8_t kind;
    BSFixedString name;
    void* value;

    NamedEntry_14253aaa0(const uint8_t& entryKind, const BSFixedString& entryName, void* entryValue)
        : kind(entryKind), name(entryName), value(entryValue)
    {
    }
};

// Constructs a named entry (kind, a copy of the name, value) in the storage it is given, unless the storage is null.
void FUN_14253aaa0(void* storage, void* value, const uint8_t* kind, const BSFixedString* name)
{
    new (storage) NamedEntry_14253aaa0(*kind, *name, value);
}
}   // namespace f4m_14253aaa0
