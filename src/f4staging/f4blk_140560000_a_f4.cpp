// src/f4staging/f4blk_140560000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x14056a950
namespace f4m_14056a950 {
class BGSKeyword;
class BGSLocation;
class TESQuest;

namespace BSCRC32 {
void GenerateCRC(uint32_t& arCRC, uint64_t aData, uint32_t aSeed);
}

class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        return DAT_1438cc980;
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};
class BSFixedString
{
public:
    ~BSFixedString();

    const char* pString;
};

class TESCondition
{
public:
    ~TESCondition();

    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

    void* pHead;
};

class TESDataHandler
{
public:
    uint8_t unk0000[0x100d];
    bool bClearingData;  // +0x100d
};

extern TESDataHandler* DAT_1458cf080;

// Scatter-table entry: key, value and the chain link.
template <class K, class V>
struct BSTHashMapEntry
{
    K key;
    V value;
    BSTHashMapEntry* next;
};

// BSTHashMap<K, V, BSTDefaultScatterTable>
template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTHashMapEntry<K, V> Entry;

    __forceinline bool Remove(K apKey)
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(apKey), 0);
        if (!pEntries)
            return false;
        Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (!pEntry->next)
            return false;
        Entry* pPrev = 0;
        do
        {
            if (pEntry->key == apKey)
            {
                Entry* pNext = pEntry->next;
                if (pNext == pSentinel)
                {
                    if (pPrev)
                        pPrev->next = pSentinel;
                    pEntry->next = 0;
                }
                else
                {
                    pEntry->next = 0;
                    memcpy_s(pEntry, sizeof(Entry), pNext, sizeof(Entry));
                    pNext->next = 0;
                }
                ++uiFree;
                return true;
            }
            pPrev = pEntry;
            pEntry = pEntry->next;
        } while (pEntry != pSentinel);
        return false;
    }

    void* unk00;          // +0x00
    uint32_t unk08;       // +0x08
    uint32_t uiCapacity;  // +0x0C
    uint32_t uiFree;      // +0x10
    uint32_t uiGood;      // +0x14
    Entry* pSentinel;     // +0x18
    void* pAllocator;     // +0x20
    Entry* pEntries;      // +0x28
};

class BGSBaseAlias;
extern BSTHashMap<BGSBaseAlias*, void*> DAT_143714130;

class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias() {}

    void RemoveFromLinkedExternalMap();

    BSFixedString AliasName;  // +0x08
    void* unk10;              // +0x10
    uint32_t unk18;           // +0x18
    uint32_t unk1c;           // +0x1C
    uint32_t unk20;           // +0x20
};

class BGSLocAlias : public BGSBaseAlias
{
public:
    virtual ~BGSLocAlias();

    BGSLocation* pForcedLoc;              // +0x28
    BGSKeyword* pForcedFromAliasFilter;   // +0x30
    TESQuest* pExternalQuest;             // +0x38
    TESCondition* pConditions;            // +0x40
    uint32_t uiForcedFromAlias;           // +0x48
    uint32_t uiForcedFromEvent;           // +0x4C
    uint32_t uiForcedEventData;           // +0x50
    uint32_t uiExternalAlias;             // +0x54
    uint32_t uiClosestToAlias;            // +0x58
};

// src: PC_PDB_2019 0x14056a950
BGSLocAlias::~BGSLocAlias()
{
    delete pConditions;
    DAT_143714130.Remove(this);
    if (!DAT_1458cf080->bClearingData)
        RemoveFromLinkedExternalMap();
}
}   // namespace f4m_14056a950
