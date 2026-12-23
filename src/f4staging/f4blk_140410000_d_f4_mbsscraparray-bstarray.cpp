// src/f4staging/f4blk_140410000_d_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x14041d820
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14041d820 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files the allocations of its scope under a memory context and restores the previous one at scope exit.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U>
    uint32_t push_back(const U& arItem)
    {
        const uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
        if (uiIndex != (uint32_t)-1)
            new (static_cast<T*>(this->QBuffer()) + uiIndex) T(arItem);
        return uiIndex;
    }
};

// src: reasoned layout (BSTSmallArray<T,N>: capacity with the local-buffer bit 31, then the heap pointer or the local
// buffer, then the size)
template <class T, unsigned int N>
class BSTSmallArray
{
public:
    T* QBuffer() { return (uiFlags & 0x80000000) ? reinterpret_cast<T*>(&pHeap) : pHeap; }
    T& operator[](uint32_t auiIndex) { return QBuffer()[auiIndex]; }

    uint32_t uiFlags;    // +0x00
    uint32_t uiPad04;
    T* pHeap;            // +0x08 (or the local buffer)
    uint32_t uiSize;     // +0x10
};

template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return pPtr; }

    T* pPtr;
};

struct BSAnimationGraphEvent;
template <class Event>
class BSTEventSource
{
public:
    char cPad00[0x58];
};

// src: PC_PDB_2019 (BShkbAnimationGraph: its BSTEventSource<BSAnimationGraphEvent> base is at +0x68)
class BShkbAnimationGraphHead
{
public:
    char cPad00[0x68];
};
class BShkbAnimationGraph : public BShkbAnimationGraphHead, public BSTEventSource<BSAnimationGraphEvent>
{
};

namespace AnimationSystemUtils
{
// src: PC_PDB_2019 (GetEventSourcePointersFunctor<E>: the array to fill and whether anything was found)
template <class Event>
struct GetEventSourcePointersFunctor
{
    BSTArray<BSTEventSource<Event>*, BSScrapArrayAllocator>& rEventSourceA;   // +0x00
    bool bSuccessful;                                                        // +0x08

    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph>& aspGraph)
    {
        if (aspGraph.get()) {
            rEventSourceA.push_back(aspGraph.get());
            bSuccessful = true;
        }
        return BSContainer::kContinue;
    }
};
}

// src: PC_PDB_2019 (BSAnimationGraphManager, 0xe0 bytes)
class BSAnimationGraphManager
{
public:
    template <class T>
    void ForEachAnimationGraph(T& arFunctor);

    char cPad00[0x40];
    BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph>, 1> spGraphA;   // +0x40
    char cPad58[0xc8 - 0x58];
    BSSpinLock slUpdateLock;                                           // +0xc8
};

template <class T>
void BSAnimationGraphManager::ForEachAnimationGraph(T& arFunctor)
{
    MemoryContextScope kScope(0x73);
    BSAutoLock<BSSpinLock> kLock(slUpdateLock);
    for (uint32_t i = 0; i < spGraphA.uiSize; ++i)
        arFunctor(spGraphA[i]);
}

// src: PC_PDB_2019 0x14041d820
template void BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::GetEventSourcePointersFunctor<BSAnimationGraphEvent> >(
    AnimationSystemUtils::GetEventSourcePointersFunctor<BSAnimationGraphEvent>& arFunctor);
}   // namespace f4m_14041d820
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
