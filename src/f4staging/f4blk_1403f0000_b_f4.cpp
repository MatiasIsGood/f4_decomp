// src/f4staging/f4blk_1403f0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1403fb740
namespace f4m_1403fb740 {
struct UniqueIDEntry
{
    uint16_t key;
    UniqueIDEntry* next;
};

extern "C" UniqueIDEntry DAT_1436ea488[];

struct UniqueIDTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t goodCount;
    UniqueIDEntry* sentinel;
    uint64_t allocatorPad;
    UniqueIDEntry* entries;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kAbort = 0,
        kContinue = 1
    };
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint32_t writerThread;
    volatile uint32_t lockState;
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint32_t value, uint32_t seed);
}

void FUN_140426b10(void* table);

class CollectUsedUniqueIDsVisitor
{
public:
    CollectUsedUniqueIDsVisitor()
    {
        table.capacity = 0;
        table.freeCount = 0;
        table.goodCount = 0;
        table.sentinel = DAT_1436ea488;
        table.entries = 0;
    }

    ~CollectUsedUniqueIDsVisitor()
    {
        FUN_140426b10(&table);
    }

    bool Contains(uint16_t uniqueID) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, uniqueID, 0);
        if (table.entries)
        {
            UniqueIDEntry* entry = &table.entries[crc & (table.capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == uniqueID)
                        return true;
                    entry = entry->next;
                } while (entry && entry != table.sentinel);
            }
        }
        return false;
    }

    uint64_t pad00;
    UniqueIDTable table;
};

class BGSInventoryItem
{
public:
    static BGSInventoryItem& GetScratchItem();

    template <class T>
    BSContainer::ForEachResult ForEachExtraList(T& visitor) const;

    uint64_t form;
    uint64_t stack;
};

template <class T>
struct InventoryItemArray
{
    struct iterator
    {
        T* ptr;
        iterator(T* p) : ptr(p) {}
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
        iterator& operator++() { ++ptr; return *this; }
        T& operator*() const { return *ptr; }
        T* operator->() const { return ptr; }
    };

    T* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;

    iterator begin() const { return iterator(size == 0 ? 0 : data); }
    iterator end() const { return iterator(size == 0 ? 0 : data + size); }
};

struct BGSInventoryList
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    InventoryItemArray<BGSInventoryItem> items;
    uint64_t unk70;
    BSReadWriteLock rwLock;
};

struct ContainerCollector
{
    BGSInventoryItem* scratchItem;
    CollectUsedUniqueIDsVisitor* visitor;
};

struct TESBoundObject;
void* FUN_140154b60(TESBoundObject* form, uint32_t componentTag);
void FUN_14041e260(void* container, ContainerCollector* collector);

class TESObjectREFR
{
public:
    unsigned short FindNextUniqueID() const; // src: PC_PDB_2019 0x1403fb740

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    TESBoundObject* baseObject;
    uint64_t unke8;
    uint64_t unkf0;
    BGSInventoryList* pInventoryList;
};

// src: PC_PDB_2019 0x1403fb740
unsigned short TESObjectREFR::FindNextUniqueID() const
{
    uint16_t result = 0;
    CollectUsedUniqueIDsVisitor visitor;
    BGSInventoryList* list = pInventoryList;
    if (list)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(list->rwLock);
        for (InventoryItemArray<BGSInventoryItem>::iterator it = list->items.begin(), end = list->items.end(); it != end; ++it)
        {
            it->ForEachExtraList(visitor);
        }
    }
    else if (baseObject)
    {
        void* container = FUN_140154b60(baseObject, 0x544e4343);
        if (container)
        {
            ContainerCollector collector;
            collector.scratchItem = &BGSInventoryItem::GetScratchItem();
            collector.visitor = &visitor;
            FUN_14041e260(container, &collector);
        }
    }

    uint16_t candidate = result;
    do
    {
        if (candidate >= 0xffff)
            break;
        ++candidate;
        if (!visitor.Contains(candidate))
            result = candidate;
    } while (result == 0);

    return result;
}
}   // namespace f4m_1403fb740
