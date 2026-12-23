// src/f4staging/f4blk_1404a0000_a_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <utility>

// @f4 0x1404aac10
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1404aac10 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class BGSFootstep;
class BGSFootstepSet;
struct lambda_37a9c43331a83d894e0fd8b2f3d41a58;

void FUN_140153d70(TESForm* apForm, bool abInitialized);              // TESForm::SetInitialized
TESFile* FUN_140153690(TESForm* apForm, int aiIndex);                 // TESForm::GetFile
void FUN_1401549f0(uint32_t& aruiFormID, TESFile* apFile);            // TESForm::AddCompileIndex
TESForm* FUN_140152c90(uint32_t auiFormID);                           // TESForm::GetFormByNumericID

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayAllocatorFunctor<Allocator> Functor;

    explicit BSTArray(uint32_t auiReserve) { InitialReserve(Functor(this), auiReserve, sizeof(T)); }
    ~BSTArray()
    {
        if (this->data)
        {
            this->Deallocate();
            size = 0;
        }
    }

    uint32_t Add(const T& arItem)
    {
        uint32_t idx = AddUninitialized(Functor(this), this->capacity, sizeof(T));
        if (idx != 0xFFFFFFFFu)
        {
            T* p = static_cast<T*>(this->data) + idx;
            if (p)
                *p = arItem;
        }
        return idx;
    }

    void Swap(BSTArray& arOther)
    {
        std::swap(size, arOther.size);
        std::swap(this->capacity, arOther.capacity);
        std::swap(this->data, arOther.data);
    }

    // ForEach<lambda_37a9c43331a83d894e0fd8b2f3d41a58> (0x1404aaee0)
    BSContainer::ForEachResult FUN_1404aaee0(const lambda_37a9c43331a83d894e0fd8b2f3d41a58& aFunctor);
};

class BGSFootstep : public TESForm
{
public:
    virtual ~BGSFootstep();
};

// src: PC_PDB_2019 (BGSFootstepSet: a TESForm with five footstep arrays)
class BGSFootstepSet : public TESForm
{
public:
    virtual void InitItemImpl();

    BSTArray<BGSFootstep*, BSTArrayHeapAllocator> EntriesA[5];
};

// Closure passed to EntriesA[i].ForEach in InitItemImpl (0x1404aaee0).
struct lambda_37a9c43331a83d894e0fd8b2f3d41a58
{
    BSTArray<BGSFootstep*, BSTArrayHeapAllocator>& initArray;
    BGSFootstepSet* const pThis;
};

template <class T, class Allocator>
BSContainer::ForEachResult BSTArray<T, Allocator>::FUN_1404aaee0(const lambda_37a9c43331a83d894e0fd8b2f3d41a58& aFunctor)
{
    BGSFootstep** begin = static_cast<BGSFootstep**>(this->data);
    BGSFootstep** end = begin + this->size;
    for (BGSFootstep** it = begin; it != end; ++it)
    {
        BGSFootstep* entry = *it;
        uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(entry));
        if (formID != 0 && aFunctor.pThis != 0)
        {
            TESFile* file = FUN_140153690(aFunctor.pThis, -1);
            FUN_1401549f0(formID, file);
            TESForm* form = FUN_140152c90(formID);
            entry = dynamic_cast<BGSFootstep*>(form);
            if (!entry)
                continue;
        }
        aFunctor.initArray.Add(entry);
    }
    return BSContainer::kContinue;
}

// src: PC_PDB_2019 0x1404aac10
void BGSFootstepSet::InitItemImpl()
{
    if (!static_cast<bool>((iFormFlags >> 3) & 1))
    {
        for (uint32_t i = 0; i < 5; ++i)
        {
            BSTArray<BGSFootstep*, BSTArrayHeapAllocator> initArray(EntriesA[i].size);
            const lambda_37a9c43331a83d894e0fd8b2f3d41a58 kResolve = { initArray, this };
            EntriesA[i].FUN_1404aaee0(kResolve);
            initArray.Swap(EntriesA[i]);
        }
        FUN_140153d70(this, true);
    }
}
}   // namespace f4m_1404aac10
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
