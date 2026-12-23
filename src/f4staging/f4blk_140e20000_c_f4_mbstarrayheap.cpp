// src/f4staging/f4blk_140e20000_c_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"

// @f4 0x140e2c220
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140e2c220 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// src: PC_PDB_2019 0x140e2c220 (function name)
// src: PDB 1.10.155 (class, base, member, method, parameter and enumerator names, layouts)

// Private stand-ins until include/ has the types.

// The heap allocator's accessor, which BSTArray.h declares, with the body of the game's own copy (0x140011fe0); the
// game's code inlines it.// The const accessor with the body of the game's own copy (0x1400248f0), also inlined by the game's code.// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the index operator and Add)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int aiPos) const { return static_cast<const T*>(this->QBuffer())[aiPos]; }

    unsigned int Add(const T& arItem);   // 0x140011500 (the scrap array's instance)
};

// src: PDB 1.10.155 (the scrap array over the same base)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (the Find template over the array and its parameters); the body is the game's own copy of this
// instance (0x140e326e0)
template <class T, class Matcher, class BlockAllocator, class Wanted>
unsigned int Find(const BSTArray<T, BlockAllocator>& arArray, const Wanted& arValue, unsigned int aiStartIndex,
                  const Matcher& arFunctor)
{
    unsigned int uiFound = static_cast<unsigned int>(-1);
    unsigned int uiSize = arArray.size;
    for (unsigned int i = aiStartIndex; i < uiSize && uiFound == static_cast<unsigned int>(-1); ++i)
    {
        if (arFunctor(arArray[i], arValue))
            uiFound = i;
    }
    return uiFound;
}

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_AI_PROCESS = 0x70
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code (brief
// 026's verified form, 0x141c95bc0)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (members, constructor, destructor, assignment)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { Release(m_pObject); }

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* previous = m_pObject;
            m_pObject = Acquire(apObject);
            Release(previous);
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arPtr) { return operator=(arPtr.m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

class TESForm;

// src: PDB 1.10.155 (members, the assignment; the size, 0x10)
class BGSObjectInstance
{
public:
    BGSObjectInstance& operator=(const BGSObjectInstance& arInstance);   // 0x1402f7c20

    TESForm* pObject;
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (member)
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

// src: PDB 1.10.155 (the base chain, shortened to NiRefObject, which holds the reference count)
class EquippedItemData : public NiRefObject
{
};

// src: PDB 1.10.155 (CheckForSlotConflict and its parameter)
class BGSEquipSlot
{
public:
    bool CheckForSlotConflict(const BGSEquipSlot* apSlot) const;
};

// src: PDB 1.10.155 (members, QEquipSlot; the copy is the compiler's; the size, 0x28)
class EquippedItem
{
public:
    const BGSEquipSlot* QEquipSlot() const { return pEquipSlot; }

    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex EquipIndex;
    NiPointer<EquippedItemData> spData;
};

// src: PDB 1.10.155 (the file-local functor and its call operator over a slot): an equipped item whose slot conflicts
// with the given one
namespace
{
struct SearchEquippedItemsFunctor
{
    bool operator()(const EquippedItem& arItem, const BGSEquipSlot* apSlot) const
    {
        return arItem.QEquipSlot()->CheckForSlotConflict(apSlot);
    }
};
}

// src: PDB 1.10.155 (members; the size, 0x4c0)
class MiddleHighProcessData
{
public:
    uint8_t unknown000[0x280];
    BSSpinLock EquippedItemsLock;
    BSTArray<EquippedItem, BSTArrayHeapAllocator> EquippedItems;
    uint8_t unknown2a0[0x220];
};

class MiddleLowProcessData;

// src: PDB 1.10.155 (members, GetEquippedItemArrayLock, GetItemsInSlot and its parameters; the size, 0xe8)
class AIProcess
{
public:
    BSSpinLock* FUN_140e7ace0() const;   // GetEquippedItemArrayLock: the game calls it out of line here
    void GetItemsInSlot(const BGSEquipSlot* apSlot, BSScrapArray<EquippedItem>& arReturnArray) const;

private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    uint8_t unknown010[0xd8];
};

// Adds every equipped item whose slot conflicts with the given slot to the return array, under the equipped items' lock.
void AIProcess::GetItemsInSlot(const BGSEquipSlot* apSlot, BSScrapArray<EquippedItem>& arReturnArray) const
{
    if (pMiddleHigh)
    {
        BSAutoLock<BSSpinLock> locker(FUN_140e7ace0());
        unsigned int uiIndex = Find(pMiddleHigh->EquippedItems, apSlot, 0, SearchEquippedItemsFunctor());
        while (uiIndex != static_cast<unsigned int>(-1))
        {
            AutoMemContext memContext(MC_AI_PROCESS, false, __FILE__, __LINE__);
            arReturnArray.Add(pMiddleHigh->EquippedItems[uiIndex]);
            uiIndex = Find(pMiddleHigh->EquippedItems, apSlot, uiIndex + 1, SearchEquippedItemsFunctor());
        }
    }
}
}   // namespace f4m_140e2c220
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
