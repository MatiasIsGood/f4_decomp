// src/f4staging/f4blk_140040000_7_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <string.h>

// @f4 0x140047410
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140047410 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

class BGSAttachParentArray : public BaseFormComponent
{
public:
    void ClearAllParentGroups();

private:
    char pad08[0x10];
};

class BGSKeyword;

template <class T, class U>
struct BSTTuple;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }

    static void operator delete(void* apMemory)
    {
        MemoryManager::Instance().Deallocate(apMemory, false);
    }
};

typedef BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator> AttachParentGroups;

struct BSTScatterTableDefaultKVStorage;

template <class K, class V, class Storage = BSTScatterTableDefaultKVStorage>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy;

template <class Entry>
struct BSTScatterTableHeapAllocator;

template <class K, class V, class Storage, class Hash, class Allocator, unsigned int MinimumSize>
struct BSTScatterTableTraits;

template <class Traits>
struct BSTScatterTableKernel;

template <class K, class V, class Storage, class Hash, class Allocator, unsigned int MinimumSize>
struct BSTScatterTableKernel<BSTScatterTableTraits<K, V, Storage, Hash, Allocator, MinimumSize> >
{
    static void NoOpFunctor(const K& arKey, const V& arValue);
};

template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> entry_type;

    __forceinline const entry_type* Find(const K& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        const entry_type* pFound = 0;
        if (pTable) {
            const entry_type* pEntry = &pTable[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    __forceinline bool GetAt(const K& akKey, V& arValue) const
    {
        const entry_type* pEntry = Find(akKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    __forceinline void RemoveAt(const K& akKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        if (!pTable)
            return;

        entry_type* pEntry = &pTable[uiHash & (uiCapacity - 1)];
        if (!pEntry->pNext)
            return;

        entry_type* pEnd = pSentinel;
        entry_type* pPrevious = 0;
        do {
            if (pEntry->key == akKey) {
                entry_type* pNext = pEntry->pNext;
                if (pNext == pEnd) {
                    if (pPrevious)
                        pPrevious->pNext = pEnd;
                    pEntry->pNext = 0;
                } else {
                    pEntry->pNext = 0;
                    memcpy_s(pEntry, sizeof(*pEntry), pNext, sizeof(*pNext));
                    pNext->pNext = 0;
                }
                ++counts.uiFree;
                break;
            }
            pPrevious = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pEnd);
    }

    __forceinline void ReleaseIfEmpty()
    {
        unsigned int uiRemaining = uiCapacity;
        if (uiRemaining == counts.uiFree) {
            if (pTable) {
                entry_type* pEntry = pTable;
                while (uiRemaining) {
                    --uiRemaining;
                    if (pEntry->pNext) {
                        typedef BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
                            BSTScatterTableDefaultHashPolicy<K>,
                            BSTScatterTableHeapAllocator<entry_type>, 8> Traits;
                        BSTScatterTableKernel<Traits>::NoOpFunctor(pEntry->key, pEntry->value);
                        pEntry->pNext = 0;
                    }
                    ++pEntry;
                }
                entry_type* pBlock = pTable;
                MemoryManager::Instance().Deallocate(pBlock, false);
                pTable = 0;
            }
            uiCapacity = 0;
            uiPackedCounts = 0;
        }
    }

    struct Counts
    {
        unsigned int uiFree;
        unsigned int uiGood;
    };

    char pad00[0x0c];
    unsigned int uiCapacity;
    union {
        Counts counts;
        uint64_t uiPackedCounts;
    };
    entry_type* pSentinel;
    char pad20[0x08];
    entry_type* pTable;
};

extern "C" BSTHashMap<const BGSAttachParentArray*, AttachParentGroups*> DAT_1436cdf10;

// src: PC_PDB_2019 0x140047410
void BGSAttachParentArray::ClearAllParentGroups()
{
    AttachParentGroups* pGroups;
    if (DAT_1436cdf10.GetAt(this, pGroups)) {
        DAT_1436cdf10.RemoveAt(this);
        delete pGroups;
        DAT_1436cdf10.ReleaseIfEmpty();
    }
}
}   // namespace f4m_140047410
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
