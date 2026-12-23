// src/f4staging/f4blk_1416f0000_5_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x1416f5a50
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1416f5a50 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: reasoned name (the thread's current memory context, a thread-local the memory manager reads)
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class BShkbAnimationGraph;
class hkbBehaviorGraph;
class hkbAnimationBindingWithTriggers;
struct BSTSmartPointerHavokRefCount;

template <class T, class RefManager>
class BSTSmartPointer;

// src: PC_PDB_2019 (BSTHashMap<K, V, BSTDefaultScatterTable>: only the layout is used here)
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::HashPolicyType
{
public:
    typedef typename Traits::EntryType Entry;

    unsigned int uiCapacity;    // 04
    unsigned int uiFree;        // 08
    unsigned int uiGood;        // 0c
    Entry* pSentinel;           // 10
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType
{
public:
    typename Traits::EntryType* pTable;   // 20
};

template <class Key, class Value>
struct BSTDefaultScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table TableType;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::TableType
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: the allocation size with the local-buffer flag in its top bit, then
// the heap pointer or the local buffer); QBuffer and QAllocSize: reasoned names, as the kit's BSTArrayHeapAllocator
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return (uiAllocSize & 0x80000000) ? static_cast<void*>(Buffer.LocalBuffer) : Buffer.pHeapBuffer; }
    const void* QBuffer() const
    {
        return (uiAllocSize & 0x80000000) ? static_cast<const void*>(Buffer.LocalBuffer) : Buffer.pHeapBuffer;
    }
    unsigned int QAllocSize() const { return uiAllocSize & 0x7FFFFFFF; }

    unsigned int uiAllocSize;   // 00
    union
    {
        void* pHeapBuffer;
        char LocalBuffer[N];
    } Buffer;                   // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>: the members this function uses, as in the verified AppendTo 0x140beccf0)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }

    uint32_t Add(const T& arItem)
    {
        const uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF)
            new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

private:
    // src: PC_PDB_2019 (BSTArray::AddUninitialized(), private, no arguments)
    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return BSTArrayBase::AddUninitialized(kFunctor, this->QAllocSize(), sizeof(T));
    }
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (BSTTuple<T, U>)
template <class T, class U>
struct BSTTuple
{
    T First;
    U Second;
};

// src: reasoned layout (LoadedBehavior: the loaded sub-behavior's graph first)
struct LoadedBehavior
{
    const hkbBehaviorGraph* pSubGraph;   // 00
};

// src: PC_PDB_2019 (SharedBehaviorGraphData, 0x118 bytes; the fields up to LoadedSubBehaviorA)
struct SharedBehaviorGraphData
{
    BSTHashMap<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, BSTSmartPointerHavokRefCount> > AnimationBindingMap;   // 00
    BSTHashMap<BSFixedString, int> mNameToEventID;               // 30
    BSTHashMap<BSFixedString, int> mNameToVariableID;            // 60
    BSTHashMap<BSFixedString, int> mNameToCharacterPropertyID;   // 90
    hkbBehaviorGraph* pRootSubGraph;                             // c0
    BSTSmallArray<LoadedBehavior, 1> LoadedSubBehaviorA;         // c8
};

// src: PC_PDB_2019 (hkbSymbolIdMap, 0x30 bytes)
class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual ~hkbSymbolIdMap();
    virtual int getExternal(int) const;
    virtual int getInternal(int) const;

    hkArray<int, hkContainerHeapAllocator> m_internalToExternalMap;                // 10
    hkPointerMap<int, int, hkContainerHeapAllocator> m_externalToInternalMap;      // 20
};

// src: PC_PDB_2019 (AutoMemContext: sets the thread's memory context for its scope; its constructor is bound in the
// map at 0x1400078e0)
enum MEM_CONTEXT
{
};

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool, const char*, int) : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = aeContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

namespace
{
// src: PC_PDB_2019 (the three sub-graph symbol maps: the animation graph, the template root, the name table and the
// loaded sub-graph follow hkbSymbolIdMap; getExternal 0x1416f4da0 and getInternal 0x1416f4eb0 are bound in the map)
class SubGraphEventSymbolMap : public hkbSymbolIdMap
{
public:
    SubGraphEventSymbolMap(const BShkbAnimationGraph& arAnimationGraph, const hkbBehaviorGraph* apTemplateSubGraphRoot,
                           const BSTHashMap<BSFixedString, int>& armSubGraphNameToEventID, const hkbBehaviorGraph* apSubGraph)
        : rAnimationGraph(arAnimationGraph), pTemplateSubGraphRoot(apTemplateSubGraphRoot),
          rmSubGraphNameToEventID(armSubGraphNameToEventID), pSubGraph(apSubGraph)
    {
    }

    virtual int getExternal(int aiInternalID) const;
    virtual int getInternal(int aiExternalID) const;

    const BShkbAnimationGraph& rAnimationGraph;                       // 30
    const hkbBehaviorGraph* pTemplateSubGraphRoot;                    // 38
    const BSTHashMap<BSFixedString, int>& rmSubGraphNameToEventID;    // 40
    const hkbBehaviorGraph* pSubGraph;                                // 48
};

class SubGraphVariableSymbolMap : public hkbSymbolIdMap
{
public:
    SubGraphVariableSymbolMap(const BShkbAnimationGraph& arAnimationGraph, const hkbBehaviorGraph* apTemplateSubGraphRoot,
                              const BSTHashMap<BSFixedString, int>& armSubGraphNameToVariableID, const hkbBehaviorGraph* apSubGraph)
        : rAnimationGraph(arAnimationGraph), pTemplateSubGraphRoot(apTemplateSubGraphRoot),
          rmSubGraphNameToVariableID(armSubGraphNameToVariableID), pSubGraph(apSubGraph)
    {
    }

    virtual int getExternal(int aiInternalID) const;
    virtual int getInternal(int aiExternalID) const;

    const BShkbAnimationGraph& rAnimationGraph;                          // 30
    const hkbBehaviorGraph* pTemplateSubGraphRoot;                       // 38
    const BSTHashMap<BSFixedString, int>& rmSubGraphNameToVariableID;    // 40
    const hkbBehaviorGraph* pSubGraph;                                   // 48
};

class SubGraphCharacterPropertySymbolMap : public hkbSymbolIdMap
{
public:
    SubGraphCharacterPropertySymbolMap(const BShkbAnimationGraph& arAnimationGraph, const hkbBehaviorGraph* apTemplateSubGraphRoot,
                                       const BSTHashMap<BSFixedString, int>& armSubGraphNameToCharacterPropertyID,
                                       const hkbBehaviorGraph* apSubGraph)
        : rAnimationGraph(arAnimationGraph), pTemplateSubGraphRoot(apTemplateSubGraphRoot),
          rmSubGraphNameToCharacterPropertyID(armSubGraphNameToCharacterPropertyID), pSubGraph(apSubGraph)
    {
    }

    virtual int getExternal(int aiInternalID) const;
    virtual int getInternal(int aiExternalID) const;

    const BShkbAnimationGraph& rAnimationGraph;                                   // 30
    const hkbBehaviorGraph* pTemplateSubGraphRoot;                                // 38
    const BSTHashMap<BSFixedString, int>& rmSubGraphNameToCharacterPropertyID;    // 40
    const hkbBehaviorGraph* pSubGraph;                                            // 48
};

// src: PC_PDB_2019 (SymbolMapCollection: the three maps; its copy constructor 0x1416f8320 and destructor 0x1416f8f60
// are the compiler-generated ones, kept out of line)
struct SymbolMapCollection
{
    hkRefPtr<SubGraphEventSymbolMap> spEventMap;                          // 00
    hkRefPtr<SubGraphVariableSymbolMap> spVariableMap;                    // 08
    hkRefPtr<SubGraphCharacterPropertySymbolMap> spCharacterPropertyMap;   // 10
};

typedef BSTTuple<const hkbBehaviorGraph*, SymbolMapCollection> SymbolMapTuple;

// src: PC_PDB_2019 (BehaviorGraphSwapData: the sub-graph handle, the shared data and the symbol maps per sub-graph)
struct BehaviorGraphSwapData
{
    unsigned __int64 uiSubgraphHandle;                                      // 00
    const SharedBehaviorGraphData* pSharedData;                             // 08
    BSTArray<SymbolMapTuple, BSTSmallArrayHeapAllocator<32> > SymbolMapsA;   // 10
};

// src: PC_PDB_2019 0x1416f5a50
void SetupNewSharedData(const BShkbAnimationGraph& arAnimationGraph, BehaviorGraphSwapData& arSwapData)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x73), false, nullptr, 0);
    for (uint32_t uiIndex = 0; arSwapData.pSharedData && arSwapData.pSharedData->pRootSubGraph &&
                               uiIndex < arSwapData.pSharedData->LoadedSubBehaviorA.size;
         ++uiIndex)
    {
        SymbolMapTuple tupleData;
        if (arSwapData.pSharedData->LoadedSubBehaviorA[uiIndex].pSubGraph)
        {
            const hkbBehaviorGraph* pSubGraph = arSwapData.pSharedData->LoadedSubBehaviorA[uiIndex].pSubGraph;
            tupleData.First = pSubGraph;
            tupleData.Second.spEventMap = hkRefNew<SubGraphEventSymbolMap>(new SubGraphEventSymbolMap(
                arAnimationGraph, arSwapData.pSharedData->pRootSubGraph, arSwapData.pSharedData->mNameToEventID,
                arSwapData.pSharedData->LoadedSubBehaviorA[uiIndex].pSubGraph));
            tupleData.Second.spVariableMap = hkRefNew<SubGraphVariableSymbolMap>(new SubGraphVariableSymbolMap(
                arAnimationGraph, arSwapData.pSharedData->pRootSubGraph, arSwapData.pSharedData->mNameToVariableID,
                arSwapData.pSharedData->LoadedSubBehaviorA[uiIndex].pSubGraph));
            tupleData.Second.spCharacterPropertyMap = hkRefNew<SubGraphCharacterPropertySymbolMap>(new SubGraphCharacterPropertySymbolMap(
                arAnimationGraph, arSwapData.pSharedData->pRootSubGraph, arSwapData.pSharedData->mNameToCharacterPropertyID,
                arSwapData.pSharedData->LoadedSubBehaviorA[uiIndex].pSubGraph));
            arSwapData.SymbolMapsA.Add(tupleData);
        }
    }
}
}
}   // namespace f4m_1416f5a50
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
