// src/f4staging/f4blk_142710000_2_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x142712a80
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142712a80 {
#define BSTARRAY_SPECIAL_MEMBERS

class BSFixedString
{
public:
    ~BSFixedString();
    const char* text;
};

struct ScrapHeap
{
    void Deallocate(void* block);
};

struct BSScrapArrayAllocator
{
    void Deallocate();
    void* heap;
    void* data;
    uint32_t capacity;
};

struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase
{
    ~ScrapArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

struct SaveTypeInfo
{
    volatile long refCount;
    uint32_t pad04;
    BSFixedString name;
    ScrapArray entries;
};

struct SaveTypeInfoBlock
{
    ScrapHeap* heap;
    SaveTypeInfo info;
};

struct ScatterEntry
{
    BSFixedString key;
    SaveTypeInfo* value;
    ScatterEntry* next;
};

typedef void (*KillFunctor)(const BSFixedString&, SaveTypeInfo* const&);

struct ScatterTable
{
    uint32_t pad00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    uint64_t pad10;
    ScrapHeap* heap;
    ScatterEntry* table;

    void FUN_142712a80(KillFunctor functor, bool freeMemory);
};

void ScatterTable::FUN_142712a80(KillFunctor functor, bool freeMemory)
{
    ScatterEntry* entry = table;
    if (entry)
    {
        uint32_t remaining = size;
        if (remaining)
        {
            do
            {
                --remaining;
                if (entry->next)
                {
                    functor(entry->key, entry->value);
                    SaveTypeInfo* value = entry->value;
                    entry->next = 0;
                    if (value && _InterlockedDecrement(&value->refCount) == 0)
                    {
                        value->~SaveTypeInfo();
                        SaveTypeInfoBlock* block = (SaveTypeInfoBlock*)((char*)value - 8);
                        block->heap->Deallocate(block);
                    }
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeMemory)
        {
            heap->Deallocate(table);
            size = 0;
            table = 0;
        }
    }
    else
    {
        size = 0;
    }
    freeCount = size;
    lastFree = size;
}
}   // namespace f4m_142712a80
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
