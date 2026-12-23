// src/f4staging/f4blk_141620000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14162aa60
namespace f4m_14162aa60 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& arCopy);
    const char* data;
};

class BSTObjectArenaScrapAlloc {
public:
    void* Allocate(unsigned int auiSize) const;
    void* reserved;
};

struct StringBlock {
    StringBlock() : next(0) {}
    char entries[32 * sizeof(BSFixedString)];
    StringBlock* next;
};

class StringArena : public BSTObjectArenaScrapAlloc {
public:
    __forceinline void Add(const BSFixedString& arItem) {
        if (!tail || write == reinterpret_cast<BSFixedString*>(tail->entries) + 32) {
            StringBlock* pBlock = freeBlocks;
            if (pBlock) {
                freeBlocks = pBlock->next;
            } else {
                pBlock = static_cast<StringBlock*>(Allocate(sizeof(StringBlock)));
            }
            StringBlock* pNew = pBlock ? new (pBlock) StringBlock : 0;
            if (pNew) {
                *tailLink = pNew;
                tailLink = &pNew->next;
            }
            tail = pNew;
            write = reinterpret_cast<BSFixedString*>(pNew);
            if (!read)
                read = reinterpret_cast<BSFixedString*>(pNew);
        }
        BSFixedString* pSlot = write;
        ++count;
        ++write;
        if (pSlot)
            new (pSlot) BSFixedString(arItem);
    }

    StringBlock* head;
    StringBlock** tailLink;
    StringBlock* tail;
    StringBlock* freeBlocks;
    BSFixedString* write;
    BSFixedString* read;
    unsigned int count;
};

struct PublishChannelsFunctor {
    StringArena* pArena;
};

struct ChannelEntry {
    BSFixedString key;
    int value;
    ChannelEntry* next;
};

struct ChannelIterator {
    ChannelEntry* cur;
    ChannelEntry* limit;
};

class ChannelTable {
public:
    void ForEachImpl(const PublishChannelsFunctor& aFunctor) const;

    __forceinline ChannelIterator Begin() const {
        ChannelIterator it = { 0, 0 };
        if (entries) {
            it.limit = entries + capacity;
            it.cur = entries;
            bool found = false;
            while (!found && it.cur < it.limit) {
                if (it.cur->next) found = true; else ++it.cur;
            }
        }
        return it;
    }

    __forceinline ChannelIterator End() const {
        ChannelIterator it = { 0, 0 };
        if (entries) {
            it.limit = entries + capacity;
            it.cur = it.limit;
        }
        return it;
    }

    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeList;
    uint32_t freeCount;
    void* sentinel;
    void* allocator;
    ChannelEntry* entries;
};

// src: PC_PDB_2019 0x14162aa60
void ChannelTable::ForEachImpl(const PublishChannelsFunctor& aFunctor) const
{
    ChannelIterator it = Begin();
    ChannelEntry* pEnd = entries ? entries + capacity : 0;
    while (it.cur != pEnd) {
        aFunctor.pArena->Add(it.cur->key);
        do {
            ++it.cur;
        } while (it.cur < it.limit && !it.cur->next);
    }
}
}   // namespace f4m_14162aa60
