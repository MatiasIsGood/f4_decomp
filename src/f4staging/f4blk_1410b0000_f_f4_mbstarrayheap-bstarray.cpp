// src/f4staging/f4blk_1410b0000_f_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1410bfd60
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1410bfd60 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

class CombatBehaviorThread;
class CombatController;

template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    uint32_t QSize() const { return size; }
    uint32_t QAllocSize() const { return TAllocator::QAllocSize(); }

    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(QBuffer())[auiIndex]; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }

    // Q14: out-parameter Find preserves the in-loop item load and register assignment for uiIndex.
    void Find(const T& arItem, uint32_t& aruiResult) const
    {
        aruiResult = 0xffffffffu;
        for (uint32_t i = 0; i < size && aruiResult == 0xffffffffu; ++i)
        {
            if (static_cast<const T*>(QBuffer())[i] == arItem)
                aruiResult = i;
        }
    }

    bool SetAllocSize(uint32_t auiAllocSize)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<TAllocator>(this), QAllocSize(), auiAllocSize, sizeof(T));
    }

    // Q14: const-reference helper keeps capacity loaded once and preserves the addition operand order.
    void EnsureCapacityFor(const BSTArray<T, TAllocator>& arOther)
    {
        if (QSize() + arOther.QSize() > QAllocSize())
            SetAllocSize(QSize() + arOther.QSize());
    }

    bool Insert(uint32_t auiIndex, const T& arValue)
    {
        bool bInserted = InsertUninitialized(auiIndex);
        if (bInserted)
            new (&(*this)[auiIndex]) T(arValue);
        return bInserted;
    }

private:
    bool InsertUninitialized(uint32_t auiIndex)
    {
        return BSTArrayBase::InsertUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), QBuffer(), QAllocSize(),
                                                 auiIndex, sizeof(T));
    }
};

// Thread-local current CombatBehaviorThread pointer (TLS offset 0x8F0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorController
{
public:
    void AddThreads(const BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator>& arThreadArray);
    void QueueThread(CombatBehaviorThread* apThread);

    // ResourceMap (48 bytes, untouched here).
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> ThreadArray;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
    uint32_t uiNextThreadID;
};

// src: PC_PDB_2019 0x1410bfd60
void CombatBehaviorController::AddThreads(const BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator>& arThreadArray)
{
    uint32_t uiIndex;
    if (DAT_146a8c8f0)
        ThreadArray.Find(DAT_146a8c8f0, uiIndex);
    else
        uiIndex = 0xffffffffu;

    uint32_t uiInsertIndex = ThreadArray.QSize() - 1;
    if (uiIndex < uiInsertIndex)
        uiInsertIndex = uiIndex;

    ThreadArray.EnsureCapacityFor(arThreadArray);

    for (uint32_t uiThread = 0; uiThread < arThreadArray.QSize(); ++uiThread)
        ThreadArray.Insert(uiInsertIndex + 1 + uiThread, arThreadArray[uiThread]);

    if (DAT_146a8c8f0)
    {
        for (int iThread = static_cast<int>(arThreadArray.QSize()) - 1; iThread >= 0; --iThread)
            QueueThread(arThreadArray[iThread]);
    }
}
}   // namespace f4m_1410bfd60
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
