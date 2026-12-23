// src/f4staging/f4blk_141640000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141640140
namespace f4m_141640140 {
// A pooled string.  src: modding community (BSFixedString)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

struct NamedBounds {
    uint32_t values[5];
};

struct NamedBoundsEntry {
    NamedBoundsEntry(void* owner, const BSFixedString& name, const NamedBounds& bounds) : name(name), bounds(bounds), owner(owner) {}

    BSFixedString name;
    NamedBounds bounds;
    void* owner;
};

// Constructs an entry in place.
void FUN_141640140(void* memory, void* owner, const BSFixedString& name, const NamedBounds& bounds) {
    if (memory) {
        new (memory) NamedBoundsEntry(owner, name, bounds);
    }
}
}   // namespace f4m_141640140
