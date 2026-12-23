// src/f4staging/f4blk_142040000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1420486b0
namespace f4m_1420486b0 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

struct RefCountedObject
{
    void* vtable;
    int32_t refCount;

    void FUN_14210ebf0();
};

struct ObjectPointer
{
    RefCountedObject* object;

    ObjectPointer(const ObjectPointer& other)
    {
        if (other.object)
            other.object->FUN_14210ebf0();
        object = other.object;
    }
};

struct ValueEntry
{
    ObjectPointer object;
    uint64_t unk08;
    uint64_t unk10;
};

struct NamedValueEntry
{
    BSFixedString key;
    ValueEntry value;
    NamedValueEntry* next;

    NamedValueEntry(NamedValueEntry* nextEntry, const BSFixedString& name, const ValueEntry& entry)
        : key(name), value(entry), next(nextEntry)
    {
    }
};

// Constructs a scatter-table entry in place from its key, value and chain link.
void FUN_1420486b0(NamedValueEntry* entry, NamedValueEntry* next, const BSFixedString& key, const ValueEntry& value)
{
    new (entry) NamedValueEntry(next, key, value);
}
}   // namespace f4m_1420486b0
