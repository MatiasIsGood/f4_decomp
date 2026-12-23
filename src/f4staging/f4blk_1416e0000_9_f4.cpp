// src/f4staging/f4blk_1416e0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>

// @f4 0x1416e9600
namespace f4m_1416e9600 {
class BSFixedString
{
public:
    const char* data;

    BSFixedString(const char* text);
};

struct FixedStringArray
{
    BSFixedString* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;

    void FUN_1416e9600(uint32_t index, uint32_t count, const char* value);
};

void FixedStringArray::FUN_1416e9600(uint32_t index, uint32_t count, const char* value)
{
    BSFixedString* item = data + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        new (item) BSFixedString(value);
        ++item;
    }
}
}   // namespace f4m_1416e9600

// @f4 0x1416e9650
namespace f4m_1416e9650 {

struct RefCountedEntry_1416e9650
{
    virtual void DeleteThis(uint32_t flags);

    uint32_t unk08;
    long refCount;  // upper 20 bits count references

    void DecRef()
    {
        long oldValue = refCount;
        long expected;
        long newValue;
        do {
            expected = oldValue;
            newValue = expected - 0x1000;
            oldValue = _InterlockedCompareExchange(&refCount, newValue, expected);
        } while (oldValue != expected);
        if ((newValue & 0xFFFFF000) == 0) {
            DeleteThis(1);
        }
    }
};

struct EntryPtr_1416e9650
{
    RefCountedEntry_1416e9650* ptr;

    EntryPtr_1416e9650() : ptr(0) {}
    ~EntryPtr_1416e9650()
    {
        if (ptr) {
            ptr->DecRef();
        }
    }
};

struct QueryRange_1416e9650
{
    uint32_t begin;
    uint32_t end;
};

QueryRange_1416e9650* FUN_141b6efb0(QueryRange_1416e9650* range, uint32_t begin, uint32_t end);

struct QueryKey_1416e9650
{
    QueryRange_1416e9650 range;
    uint32_t type;

    QueryKey_1416e9650()
    {
        range.begin = 0;
        range.end = 0;
        type = 0;
    }

    explicit QueryKey_1416e9650(uint32_t a_type)
    {
        FUN_141b6efb0(&range, 0, 0);
        type = a_type;
    }
};

struct QueryData;

struct Query;
Query* FUN_141b71700(Query* query);
void FUN_141b715e0(QueryData* data);

struct Query
{
    QueryData* data;

    Query() { FUN_141b71700(this); }
    ~Query() { FUN_141b715e0(data); }
};


void FUN_141b71ed0(QueryData* data, QueryKey_1416e9650* filter);
bool FUN_141b71f60(QueryData* data, QueryKey_1416e9650* key, EntryPtr_1416e9650* entry);
void FUN_1416e8fd0(void* target, QueryKey_1416e9650* key, EntryPtr_1416e9650* entry);

uint32_t FUN_1416e9650(void* self, uint32_t type, void* target)
{
    QueryKey_1416e9650 key;
    EntryPtr_1416e9650 entry;
    Query query;
    uint32_t none = 1;
    QueryKey_1416e9650 filter(type);
    FUN_141b71ed0(query.data, &filter);

    while (FUN_141b71f60(query.data, &key, &entry) && key.type == type) {
        FUN_1416e8fd0(target, &key, &entry);
        none = 0;
    }
    return none;
}




}   // namespace f4m_1416e9650
