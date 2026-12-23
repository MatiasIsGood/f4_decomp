#include "f4_common.h"

struct Pair_141618380
{
    Pair_141618380(const Pair_141618380& o) throw() : value(o.value), flag(o.flag) {}
    uint32_t value;             // 0x00
    uint8_t flag;               // 0x04
};

void* FUN_141b41d70(void* self, const void* src) throw();

struct BSFixedString_141618380
{
    explicit BSFixedString_141618380(const void* src) throw() { FUN_141b41d70(this, src); }

    void* data;
};

struct Entry_141618380
{
    Entry_141618380(void* owner, const void* name, const Pair_141618380* pair) throw()
        : name(name), pair(*pair), owner(owner) {}
    BSFixedString_141618380 name;
    Pair_141618380 pair;
    void* owner;
};

inline void* operator new(size_t, void* p) throw() { return p; }

void FUN_141618380(void* mem, void* owner, const void* name, const Pair_141618380* pair)
{
    new (mem) Entry_141618380(owner, name, pair);
}
