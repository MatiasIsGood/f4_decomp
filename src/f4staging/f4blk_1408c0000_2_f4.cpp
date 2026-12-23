// src/f4staging/f4blk_1408c0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1408c2b90
namespace f4m_1408c2b90 {
struct Key
{
    int a;
    int b;

    Key(const Key& o) : a(o.a), b(o.b) {}
};

struct Value
{
    float v0;
    float v1;
    float v2;
    float v3;

    Value(const Value& o) : v0(o.v0), v1(o.v1), v2(o.v2), v3(o.v3) {}
    Value& operator=(const Value& o)
    {
        v0 = o.v0;
        v1 = o.v1;
        v2 = o.v2;
        v3 = o.v3;
        return *this;
    }
};

struct Entry
{
    Key key;
    Value value;
    Entry* next;

    Entry(const Key& newKey, const Value& newValue, Entry* nextEntry)
        : key(newKey), value(newValue)
    {
        (&next)[0] = nextEntry;
    }
};

struct Table;
extern Entry* FUN_1408c3ca0(Table*, Entry*);
extern void FUN_141b10830(uint32_t*, uint64_t, uint32_t);
extern "C" __declspec(dllimport) errno_t __stdcall memcpy_s(void*, size_t, const void*, size_t);

struct Table
{
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    Entry* sentinel;

    bool SetAt(Entry* entries, uint32_t hash, const Key& key, const Value& value);
};

bool Table::SetAt(Entry* entries, uint32_t hash, const Key& key, const Value& value)
{
    bool result = false;
    if (entries)
    {
        Entry* entry = (Entry*)((uint8_t*)entries + (((uint64_t)(capacity - 1) & (uint64_t)hash) << 5));
        if (!entry->next)
        {
            new (entry) Entry(key, value, sentinel);
            --freeCount;
            result = true;
        }
        else
        {
            Entry* cur = entry;
            do
            {
                if (cur->key.a == key.a && cur->key.b == key.b)
                {
                    cur->value = value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result)
            {
                Entry* freeEntry = FUN_1408c3ca0(this, entries);
                if (freeEntry)
                {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, *(uint64_t*)&entry->key, 0);
                    Entry* home = (Entry*)((uint8_t*)entries + (((uint64_t)(capacity - 1) & (uint64_t)existingHash) << 5));
                    if (entry == home)
                    {
                        new (freeEntry) Entry(key, value, entry->next);
                        entry->next = freeEntry;
                    }
                    else
                    {
                        while (home->next != entry)
                        {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(Entry), entry, sizeof(Entry));
                        home->next = freeEntry;
                        new (entry) Entry(key, value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1408c2b90
