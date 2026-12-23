// src/f4staging/f4blk_1405b0000_a_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x1405ba4f0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1405ba4f0 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: modding community (BSTArray<T, Allocator>: the allocator, then the element count)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct iterator
    {
        iterator(T* apEntry) : pEntry(apEntry) {}
        bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        iterator& operator++()
        {
            ++pEntry;
            return *this;
        }
        T& operator*() const { return *pEntry; }

        T* pEntry;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
    uint32_t QSize() const { return size; }

    template <class U>
    uint32_t push_back(const U& arItem)
    {
        const uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
        if (uiIndex != (uint32_t)-1)
            new (static_cast<T*>(this->QBuffer()) + uiIndex) T(arItem);
        return uiIndex;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PC_PDB_2019 (the engine's array quicksort; out-of-line instances bound in the shared symbol map)
template <class T, class F, class A>
unsigned int ArrayPartitionRecursive(BSTArray<T, A>& arArray, F& aFunc, unsigned int auiLow, unsigned int auiHigh);

template <class T, class F, class A>
void ArrayQuickSortRecursive(BSTArray<T, A>& arArray, F& aFunc, unsigned int auiLow, unsigned int auiHigh)
{
    if (auiLow < auiHigh)
    {
        const unsigned int uiPivot = ArrayPartitionRecursive(arArray, aFunc, auiLow, auiHigh);
        if (uiPivot > auiLow)
            ArrayQuickSortRecursive(arArray, aFunc, auiLow, uiPivot - 1);
        if (uiPivot < arArray.QSize() - 1)
            ArrayQuickSortRecursive(arArray, aFunc, uiPivot + 1, auiHigh);
    }
}

// src: reasoned name (the sort entry point: the whole array when it has two or more elements)
template <class T, class F, class A>
void ArrayQuickSort(BSTArray<T, A>& arArray, F& aFunc)
{
    if (arArray.QSize() > 1)
        ArrayQuickSortRecursive(arArray, aFunc, 0, arArray.QSize() - 1);
}

class TESRace;

// src: PC_PDB_2019 (enum SEX)
enum SEX
{
    SEX_NONE = -1,
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

// src: PC_PDB_2019 (class TESNPC; only the members used here)
class TESNPC
{
public:
    SEX GetSex();
    // src: reasoned names (TESRaceForm's race at +0x1b8; actor base flag bit 2 marks a character-creation preset)
    TESRace* GetRace() const { return pFormRace; }
    bool IsCharGenFacePreset() const { return static_cast<bool>((uiActorBaseFlags >> 2) & 1); }

    static void FillCharGenPresetList(TESRace* apRace, SEX aeSex, BSScrapArray<TESNPC*>& arOutList);

    char pad00[0x70];
    uint32_t uiActorBaseFlags;   // 0x70
    char pad74[0x1b8 - 0x74];
    TESRace* pFormRace;          // 0x1b8
};

// src: PC_PDB_2019 (TESDataHandler; the NPC form array)
class TESDataHandler
{
public:
    // src: reasoned name (the form array of type NPC_)
    BSTArray<TESNPC*>& GetNPCArray() { return NPCArray; }

    char pad000[0x4a0];
    BSTArray<TESNPC*> NPCArray;   // 0x4a0
};

// src: PC_PDB_2019 (PlayerCharacter; its base object, TESObjectREFR::data.pObjectReference)
class PlayerCharacter
{
public:
    // src: reasoned name
    TESNPC* GetBaseObject() const { return pObjectReference; }

    char pad000[0xe0];
    TESNPC* pObjectReference;   // 0xe0
};

extern TESDataHandler* DAT_1458cf080;    // TESDataHandler singleton
extern PlayerCharacter* DAT_145aa4388;   // the player

int PresetIndexSortFunction(TESNPC* const& arA, TESNPC* const& arB);

// src: PC_PDB_2019 0x1405ba4f0
void TESNPC::FillCharGenPresetList(TESRace* apRace, SEX aeSex, BSScrapArray<TESNPC*>& arOutList)
{
    bool bRequirePreset = true;
    for (;;)
    {
        BSTArray<TESNPC*>& npcs = DAT_1458cf080->GetNPCArray();
        for (BSTArray<TESNPC*>::iterator it = npcs.begin(), itEnd = npcs.end(); it != itEnd; ++it)
        {
            TESNPC* pNPC = *it;
            if (pNPC && pNPC->GetRace() == apRace && pNPC->GetSex() == aeSex && (!bRequirePreset || pNPC->IsCharGenFacePreset()) &&
                pNPC != DAT_145aa4388->GetBaseObject())
                arOutList.push_back(pNPC);
        }
        if (arOutList.QSize() != 0 || !bRequirePreset)
            break;
        bRequirePreset = false;
    }

    ArrayQuickSort(arOutList, PresetIndexSortFunction);
}
}   // namespace f4m_1405ba4f0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
