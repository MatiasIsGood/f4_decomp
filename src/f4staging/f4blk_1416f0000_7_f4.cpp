// src/f4staging/f4blk_1416f0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "Setting.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"

// @f4 0x1416f7010
namespace f4m_1416f7010 {
class hkbBehaviorGraph;

class SymbolMapCollection {   // `anonymous namespace'::SymbolMapCollection
public:
    SymbolMapCollection(const SymbolMapCollection& arOther) { FUN_1416f8320(arOther); }
    void FUN_1416f8320(const SymbolMapCollection& arOther);   // SymbolMapCollection copy constructor
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};
typedef BSTTuple<const hkbBehaviorGraph*, SymbolMapCollection> GraphSymbols;

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    enum { kLocal = 0x80000000 };
    void* GetBuffer() { return (uiCapacity & kLocal) ? static_cast<void*>(&kData) : kData.pHeap; }
    uint32_t uiCapacity;   // 00
    uint32_t pad04;
    union {
        void* pHeap;
        char cLocal[N];
    } kData;               // 08
};

class GraphSymbolsArray : public BSTSmallArrayHeapAllocator<32> {
public:
    // BSTArray<GraphSymbols, BSTSmallArrayHeapAllocator<32>>::ConstructItems<const GraphSymbols&>
    void FUN_1416f7010(uint32_t aiStartIndex, uint32_t aiCount, const GraphSymbols& aP0);
};

void GraphSymbolsArray::FUN_1416f7010(uint32_t aiStartIndex, uint32_t aiCount, const GraphSymbols& aP0) {
    GraphSymbols* pItem = static_cast<GraphSymbols*>(GetBuffer()) + aiStartIndex;
    if (aiCount) {
        size_t uiRemaining = aiCount;
        do {
            new (pItem) GraphSymbols(aP0);
            ++pItem;
        } while (--uiRemaining);
    }
}
}   // namespace f4m_1416f7010

// @f4 0x1416f72f0
namespace f4m_1416f72f0 {
class BShkbAnimationGraph;

// Sets the thread's memory context for as long as it lives.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs)
{
    return arLhs.pData == arRhs.pData;
}

// src: PC_PDB_2019 (BSTSmartPointer: the pointer)
template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return pObject; }
    operator bool() const { return pObject != 0; }

    T* pObject;
};

// src: PC_PDB_2019 (BSTSmallArray<T, 1>: the high bit of the capacity word says the item is stored inline)
template <class T>
class BSTSmallArray
{
public:
    unsigned int size() const { return uiSize; }
    const T& operator[](unsigned int auiIndex) const
    {
        const T* pData = (uiCapacityAndFlag & 0x80000000) ? reinterpret_cast<const T*>(&pHeapData) : pHeapData;
        return pData[auiIndex];
    }

    unsigned int uiCapacityAndFlag;    // 0x00
    T* pHeapData;                      // 0x08 (the inline item when local)
    unsigned int uiSize;               // 0x10
};

class BSTObjectArenaScrapAlloc;

// src: PC_PDB_2019 (BSTObjectArena<BShkbAnimationGraph*, BSTObjectArenaScrapAlloc, 32>)
template <class T, class Allocator, unsigned int N>
class BSTObjectArena
{
public:
    void* FUN_1416fbff0();   // Reserve: room for one more item, or null

    void push_back(const T& arValue)
    {
        void* pSlot = FUN_1416fbff0();
        if (pSlot)
            new (pSlot) T(arValue);
    }
};

const BSFixedString& FUN_1416269a0(BShkbAnimationGraph* apGraph);   // a name of the graph
extern BSFixedString DAT_145b02e50;   // the name the lambda looks for

// src: PC_PDB_2019 (BSAnimationGraphManager, 224 bytes: its graphs at 0x40 and the update lock at 0xc8)
class BSAnimationGraphManager
{
public:
    template <class F>
    void ForEachAnimationGraph(const F& arFunctorC) const;

    char cData00[0x40];
    BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph> > spGraphA;   // 0x40
    char cData58[0xc8 - 0x58];
    mutable BSSpinLock slUpdateLock;                                  // 0xc8
};

// The lambda that collects the graphs whose name matches into an arena.
class lambda_9f609f42a18d705985ccca5b40baa3d7
{
public:
    void operator()(const BSTSmartPointer<BShkbAnimationGraph>& arspGraph) const
    {
        if (FUN_1416269a0(arspGraph.get()) == DAT_145b02e50)
            rGraphs.push_back(arspGraph.get());
    }

    BSTObjectArena<BShkbAnimationGraph*, BSTObjectArenaScrapAlloc, 32>& rGraphs;
};

// Calls the functor on each graph, with the update lock held.
// src: PC_PDB_2019 0x1416f72f0
template <class F>
void BSAnimationGraphManager::ForEachAnimationGraph(const F& arFunctorC) const
{
    ScopedMemoryContext kContext(0x73);
    BSAutoLock<BSSpinLock> kLock(slUpdateLock);
    for (unsigned int i = 0; i < spGraphA.size(); ++i)
    {
        const BSTSmartPointer<BShkbAnimationGraph>& rspGraph = spGraphA[i];
        if (rspGraph)
            arFunctorC(rspGraph);
    }
}

template void BSAnimationGraphManager::ForEachAnimationGraph<lambda_9f609f42a18d705985ccca5b40baa3d7>(
    const lambda_9f609f42a18d705985ccca5b40baa3d7& arFunctorC) const;
}   // namespace f4m_1416f72f0
