// src/f4staging/f4blk_1401e0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1401eb110
namespace f4m_1401eb110 {
// src: PC_PDB_2019 0x1401eb110

class VatsEffectTarget
{
public:
    volatile long iRefCount;
    uint8_t pad04[0x84];
    void* pActiveEffect;
    void* pSecondaryEffect;
};

extern void FUN_1401e7e60(VatsEffectTarget* apTarget);
extern void FUN_1401ed660(void* apArray, uint32_t auiIndex, uint32_t auiCount);

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Delete(T* apObject)
    {
        FUN_1401e7e60(apObject);
        MemoryManager::Instance().Deallocate(apObject, false);
    }

    template <class T>
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
        {
            Delete(apObject);
        }
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        RefCount::Release(pObject);
    }

    T* operator->() const
    {
        return pObject;
    }

    T* pObject;
};

typedef BSTSmartPointer<VatsEffectTarget> VatsEffectTargetPtr;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator() : pCurrent(nullptr) {}
        const_iterator(T* apCurrent) : pCurrent(apCurrent) {}
        const_iterator(const const_iterator& arOther) : pCurrent(arOther.pCurrent) {}
        ~const_iterator() {}

        const_iterator& operator=(const const_iterator& arOther)
        {
            pCurrent = arOther.pCurrent;
            return *this;
        }

        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++() { ++pCurrent; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }

        T* pCurrent;
    };

    class iterator : public const_iterator
    {
    public:
        iterator() : const_iterator(nullptr) {}
        iterator(T* apCurrent) : const_iterator(apCurrent) {}

        T& operator*() const { return *this->pCurrent; }
        iterator& operator++() { ++this->pCurrent; return *this; }
    };

    T* QData() { return static_cast<T*>(this->data); }

    iterator begin()
    {
        if (this->size == 0)
            return iterator(nullptr);
        return iterator(QData());
    }

    iterator end()
    {
        T* pEnd;
        if (!this->size)
            pEnd = nullptr;
        else
            pEnd = QData() + this->size;
        return iterator(pEnd);
    }

    iterator GetIterator(uint32_t auiIndex)
    {
        if (this->size == 0)
            return iterator(nullptr);
        return iterator(QData() + auiIndex);
    }

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiRemaining = this->size - auiIndex - auiCount;
        uint32_t uiMoveCount = uiRemaining < auiCount ? uiRemaining : auiCount;
        QData()[auiIndex].~T();
        this->MoveItems(this->data, auiIndex, this->size - uiMoveCount, uiMoveCount, sizeof(T));
        this->size -= auiCount;
    }

    iterator Remove(const_iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pCurrent - QData());
        FUN_1401ed660(this, uiIndex, 1);
        return GetIterator(uiIndex);
    }

    void ConditionalRemove(const struct VatsTargetCleanupFunctor& aFunctor, bool abRemoveFast);
};

struct VatsTargetCleanupFunctor
{
    bool operator()(const VatsEffectTargetPtr& arTarget) const
    {
        return arTarget->pActiveEffect == nullptr && arTarget->pSecondaryEffect == nullptr;
    }
};

// Removes inactive VATS effect targets from the array, either by swap-with-last or in-order shift.
// src: PC_PDB_2019 0x1401eb110
template <>
void BSTArray<VatsEffectTargetPtr, BSTArrayHeapAllocator>::ConditionalRemove(const VatsTargetCleanupFunctor& aFunctor, bool abRemoveFast)
{
    iterator curr = begin();
    BSContainer::ForEachResult eContinue = BSContainer::kContinue;
    while (eContinue == BSContainer::kContinue && curr != end())
    {
        bool bRemove = aFunctor(*curr);
        if (bRemove)
        {
            if (abRemoveFast)
            {
                uint32_t uiIndex = static_cast<uint32_t>(curr.pCurrent - QData());
                RemoveFast(uiIndex, 1);
                curr = GetIterator(uiIndex);
            }
            else
                curr = Remove(curr);
        }
        else
        {
            ++curr;
        }
    }
}
}   // namespace f4m_1401eb110
