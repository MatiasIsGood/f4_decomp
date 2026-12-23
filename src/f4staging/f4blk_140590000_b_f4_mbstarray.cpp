// src/f4staging/f4blk_140590000_b_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14059bc50
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14059bc50 {
#define BSTARRAY_SPECIAL_MEMBERS

class TESPackage;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear()
    {
        if (this->data)
            this->size = 0;
    }

    bool SetAllocSize(uint32_t auiNewCapacity)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return BSTArrayBase::SetAllocSize(kFunctor, this->capacity, auiNewCapacity, sizeof(T));
    }

    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return BSTArrayBase::AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }

    void PrepareCopy(const BSTArray& arOther)
    {
        Clear();
        uint32_t uiNewSize = this->size;
        uint32_t uiCap = this->capacity;
        uiNewSize += arOther.size;
        if (uiNewSize > uiCap)
            SetAllocSize(uiNewSize);
    }
};

class BGSSceneAction
{
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void Copy(BGSSceneAction* apCopy);

    uint32_t iActorID;
    uint16_t iStartPhase;
    uint16_t iEndPhase;
    uint32_t iFlags;
    bool bActive : 1;
    bool bActionComplete : 1;
    uint32_t iUniqueID : 30;
};

class BGSSceneActionPackage : public BGSSceneAction
{
public:
    virtual void Copy(BGSSceneAction* apCopy);

    uint32_t iCurrentPackIndex;
    BSTArray<TESPackage*, BSTArrayHeapAllocator> PackagesA;
};

// src: PC_PDB_2019 0x14059bc50
void BGSSceneActionPackage::Copy(BGSSceneAction* apCopy)
{
    BGSSceneAction::Copy(apCopy);
    BGSSceneActionPackage* pOther = static_cast<BGSSceneActionPackage*>(apCopy);
    PackagesA.PrepareCopy(pOther->PackagesA);
    for (uint32_t i = 0; i < pOther->PackagesA.size; ++i)
    {
        TESPackage* const* pItems = static_cast<TESPackage**>(pOther->PackagesA.data);
        uint32_t uiIndex = PackagesA.AddUninitialized();
        if (uiIndex != 0xFFFFFFFF)
        {
            TESPackage** pSlot = &static_cast<TESPackage**>(PackagesA.data)[uiIndex];
            if (pSlot)
                new (pSlot) TESPackage*(pItems[i]);
        }
    }
}
}   // namespace f4m_14059bc50
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
