// src/f4staging/f4blk_140ce0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <string.h>

// @f4 0x140ce64e0
namespace f4m_140ce64e0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& aCRC, unsigned __int64 aData, unsigned int aSeed);
}

class TESGlobal : public TESForm {
public:
    unsigned char pad20[0x10];
    float fValue;   // 0x30

    bool TestBoolFlag(unsigned int auiBit) const { return ((iFormFlags >> auiBit) & 1) != 0; }
};

struct BSTScatterTableDefaultKVStorage {};

template <class K>
struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class S>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};

template <class E>
class BSTScatterTableScrapAllocator {
public:
    BSTScatterTableScrapAllocator() : pHeap(MemoryManager::Instance().GetThreadScrapHeap()), pEntries(0) {}
    ScrapHeap* pHeap;
    E* pEntries;
};

template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef A allocator_type;
};

extern unsigned char DAT_143789a30;

template <class T>
class BSTScatterTableKernel {
public:
    typedef typename T::key_type key_type;
    typedef typename T::mapped_type mapped_type;
    typedef typename T::entry_type entry_type;

    struct NoOpPreviousValueFunctor {};

    BSTScatterTableKernel()
    {
        uiCapacity = 0;
        uiFreeCount = 0;
        uiFreeIdx = 0;
        pEOL = reinterpret_cast<entry_type*>(&DAT_143789a30);
    }

    template <class F>
    __declspec(noalias) bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const mapped_type& arValue, F& arFunctor);

    unsigned int uiPad;         // 0x0
    unsigned int uiCapacity;    // 0x4
    unsigned int uiFreeCount;   // 0x8
    unsigned int uiFreeIdx;     // 0xc
    entry_type* pEOL;           // 0x10
};


class BGSSaveLoadGlobalData;

template <class T>
class BSTScatterTableBase : public BSTScatterTableKernel<T> {
    friend class BGSSaveLoadGlobalData;
protected:
    BSTScatterTableBase() {}
    __declspec(noalias) ~BSTScatterTableBase();
private:
    __declspec(noalias) void Rehash();
protected:
    typename T::allocator_type kAllocator;   // 0x18
};

struct BSTHashMapHeader_ce64e0 {
    unsigned __int64 uiHeader;
};

template <class K, class V>
class BSTScrapHashMap
    : public BSTHashMapHeader_ce64e0, public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
          BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > {
};

class BGSLoadGameBuffer {
public:
    bool LoadFormID(unsigned int& arFormID);
    unsigned int LoadVariableSizedValue();
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiCount);
};

class BGSConstructFormsInAllFilesMap {
public:
    void AddForm(TESForm* apForm, unsigned int auiFile);
};

class Calendar {
public:
    void SetRawDaysPassed();
};

struct GlobalFormArray {
    unsigned char pad00[0x170];
    TESGlobal** pData;
    unsigned int uiCapacity;
    unsigned int pad17c;
    unsigned int uiSize;

    TESGlobal** begin()
    {
        if (!uiSize)
            return 0;
        return pData;
    }
    TESGlobal** end()
    {
        if (!uiSize)
            return 0;
        return pData + uiSize;
    }
};

inline unsigned int CalculateHash(TESGlobal* apKey)
{
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(apKey), 0);
    return uiHash;
}

struct FormSystem {
    unsigned char pad00[0x1a8];
    BGSConstructFormsInAllFilesMap kConstructFormsMap;
};

extern GlobalFormArray* DAT_1458cf080;
extern FormSystem* DAT_145a73360;
extern Calendar* DAT_1458d0ac0;
TESForm* FUN_140152c90(unsigned int auiFormID);

class BGSSaveLoadGlobalData {
protected:
    static void LoadGlobals(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x140ce64e0
void BGSSaveLoadGlobalData::LoadGlobals(BGSLoadGameBuffer* apLoadGameBuffer)
{
    typedef BSTScrapHashMap<TESGlobal*, bool> GlobalsMapType;
    typedef GlobalsMapType::entry_type Entry;

    BGSConstructFormsInAllFilesMap* pConstructMap = &DAT_145a73360->kConstructFormsMap;
    GlobalsMapType GlobalsMap;

    GlobalFormArray* pArray = DAT_1458cf080;
    for (TESGlobal** pIt = pArray->begin(), **pEnd = pArray->end(); pIt != pEnd; ++pIt) {
        TESGlobal* pGlobal = *pIt;
        if (!pGlobal)
            continue;
        TESGlobal* pKey = pGlobal;
        bool bValue = true;
        GlobalsMapType::NoOpPreviousValueFunctor kFunctor;
        unsigned int uiHash = CalculateHash(pGlobal);
        while (!GlobalsMap.SetAt(GlobalsMap.kAllocator.pEntries, uiHash, pKey, bValue, kFunctor))
            GlobalsMap.Rehash();
    }

    Entry* pEntries = GlobalsMap.kAllocator.pEntries;
    Entry* pEOL = GlobalsMap.pEOL;
    unsigned int uiRemoved = GlobalsMap.uiFreeCount;
    unsigned int uiCapacity = GlobalsMap.uiCapacity;
    unsigned int uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    if (uiCount) {
        for (unsigned int i = 0; i < uiCount; ++i) {
            unsigned int uiFormID = 0;
            apLoadGameBuffer->LoadFormID(uiFormID);
            TESGlobal* pGlobal = dynamic_cast<TESGlobal*>(FUN_140152c90(uiFormID));
            float fValue = 0.0f;
            apLoadGameBuffer->LoadDataEndian(&fValue, 4, 4);
            if (!pGlobal)
                continue;
            if (!pGlobal->TestBoolFlag(6))
                pGlobal->fValue = fValue;
            unsigned int uiHash = CalculateHash(pGlobal);
            if (!pEntries)
                continue;
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (!pEntry->next)
                continue;
            Entry* pPrev = 0;
            Entry* pFound = 0;
            do {
                if (pEntry->key == pGlobal) {
                    pFound = pEntry;
                    break;
                }
                pPrev = pEntry;
                pEntry = pEntry->next;
            } while (pEntry != pEOL);
            if (!pFound)
                continue;
            pEntry = pFound;
            Entry* pNext = pEntry->next;
            if (pNext == pEOL) {
                if (pPrev)
                    pPrev->next = pEOL;
                pEntry->next = 0;
            } else {
                pEntry->next = 0;
                memcpy_s(pEntry, sizeof(Entry), pNext, sizeof(Entry));
                pNext->next = 0;
            }
            ++uiRemoved;
        }
        GlobalsMap.uiFreeCount = uiRemoved;
    }

    Entry* pCur = 0;
    Entry* pLimit = 0;
    if (pEntries) {
        pCur = pEntries;
        pLimit = pEntries + uiCapacity;
        for (bool b = true; b;) {
            if (pCur < pLimit && !pCur->next)
                ++pCur;
            else
                b = false;
        }
    }
    while (pCur != (pEntries ? pEntries + uiCapacity : 0)) {
        TESGlobal* pGlobal = 0;
        if (pCur)
            pGlobal = pCur->key;
        if (!pGlobal->TestBoolFlag(6))
            pConstructMap->AddForm(pGlobal, 0);
        do
            ++pCur;
        while (pCur < pLimit && !pCur->next);
    }
    DAT_1458d0ac0->SetRawDaysPassed();
}
}   // namespace f4m_140ce64e0
