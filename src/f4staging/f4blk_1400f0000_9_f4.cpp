// src/f4staging/f4blk_1400f0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include <new>

// @f4 0x1400f9570
namespace f4m_1400f9570 {
struct DeadArr : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear() { if (data) { Deallocate(); size = 0; } }
};

struct TES {
    char pad[0xe0];
    DeadArr DeadCount;
    void ClearDeadCountList();
};
struct Ctx { uint32_t prev; Ctx(uint32_t c) { prev = DAT_146a8c9c0; DAT_146a8c9c0 = c; } ~Ctx() { DAT_146a8c9c0 = prev; } };
// src: PC_PDB_2019 0x1400f9570
void TES::ClearDeadCountList()
{
    Ctx c(0x57);
    DeadCount.Clear();
}
}   // namespace f4m_1400f9570

// @f4 0x1400f9630
namespace f4m_1400f9630 {
class TESActorBase;

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kAbort = 0,
        kContinue = 1
    };
}

template <class T>
struct DeadCountBSTArray : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator
    {
        T* ptr;
        iterator(T* p) : ptr(p) {}
        ~iterator() {}
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
        iterator& operator++() { ++ptr; return *this; }
        T* operator->() const { return ptr; }
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    iterator Erase(iterator it)
    {
        uint32_t index = static_cast<uint32_t>(it.ptr - static_cast<T*>(data));
        uint32_t moveCount = 1;
        uint32_t remaining = size - index - 1;
        if (remaining < moveCount)
            moveCount = remaining;
        MoveItems(data, index, size - moveCount, moveCount, sizeof(T));
        --size;
        return iterator(size == 0 ? 0 : static_cast<T*>(data) + index);
    }
};

class TES
{
public:
    void ClearDeadCount(TESActorBase* apObject); // src: PC_PDB_2019 0x1400f9630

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
    DeadCountBSTArray<BSTTuple<TESActorBase*, uint16_t> > DeadCount;
};

// src: PC_PDB_2019 0x1400f9630
void TES::ClearDeadCount(TESActorBase* apObject)
{
    DeadCountBSTArray<BSTTuple<TESActorBase*, uint16_t> >::iterator it = DeadCount.begin();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    while (it != DeadCount.end() && eResult == BSContainer::kContinue)
    {
        bool bMatched = (it->first == apObject);
        eResult = bMatched ? BSContainer::kAbort : BSContainer::kContinue;
        if (bMatched)
        {
            it = DeadCount.Erase(it);
        }
        else
        {
            ++it;
        }
    }
}
}   // namespace f4m_1400f9630

// @f4 0x1400f9750
namespace f4m_1400f9750 {
// src: PC_PDB_2019 0x1400f9750

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }
    T* begin() { if (!this->size) return 0; return QData(); }
    T* end() { if (!this->size) return 0; return QData() + this->size; }

    template <class A1, class A2>
    uint32_t Emplace(A1 a1, A2 a2)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        const uint32_t uiIndex = this->AddUninitialized(kFunctor, this->capacity, sizeof(T));
        if (uiIndex != 0xffffffff) {
            new (&QData()[uiIndex]) T(a1, a2);
        }
        return uiIndex;
    }
};

class TESActorBase;

// How many of one base actor have died.
struct DeadCount {
    DeadCount(TESActorBase* apObject, unsigned short ausCount) : pObject(apObject), usCount(ausCount) {}
    TESActorBase* pObject;
    unsigned short usCount;
};

class TES {
public:
    void AddDeadCount(TESActorBase* apObject, unsigned short ausCount);

    unsigned char unknown0[0xe0];
    BSTArray<DeadCount, BSTArrayHeapAllocator> DeadCountA;   // 0xe0
};

void TES::AddDeadCount(TESActorBase* apObject, unsigned short ausCount)
{
    MemoryContextScope Context(0x57);
    for (DeadCount* pIter = DeadCountA.begin(), *pEnd = DeadCountA.end(); pIter != pEnd; ++pIter) {
        if (pIter->pObject == apObject) {
            pIter->usCount += ausCount;
            return;
        }
    }
    BSTArray<DeadCount, BSTArrayHeapAllocator>& kArray = DeadCountA;
    kArray.Emplace(apObject, ausCount);
}
}   // namespace f4m_1400f9750
