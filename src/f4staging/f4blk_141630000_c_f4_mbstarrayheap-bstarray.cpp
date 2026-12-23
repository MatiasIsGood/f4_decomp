// src/f4staging/f4blk_141630000_c_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14163c4f0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14163c4f0 {
// src: PC_PDB_2019 0x14163c4f0
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// Stand-in declarations for the types this function needs; include/ does not define them yet.

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    long uiRefCount;
};

// src: PC_PDB_2019 (BSIRagdollDriver)
class BSIRagdollDriver
{
public:
    virtual ~BSIRagdollDriver();
};

// src: PC_PDB_2019 (BShkbAnimationGraph)
class BShkbAnimationGraph : public BSIRagdollDriver, public BSIntrusiveRefCounted
{
public:
    virtual ~BShkbAnimationGraph();
};

// src: PC_PDB_2019 (BSTSmartPointer with the intrusive reference count)
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->uiRefCount);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->uiRefCount);
    }
    ~BSTSmartPointer() { Release(); }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pOld = pObject;
        if (arOther.pObject != pOld)
        {
            if (arOther.pObject)
                _InterlockedIncrement(&arOther.pObject->uiRefCount);
            pObject = arOther.pObject;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }

    void Release()
    {
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }

    bool operator==(const BSTSmartPointer& arOther) const { return pObject == arOther.pObject; }

    T* pObject;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct HeapAllocatorFunctor
{
    const void* const* pVTable;
    BSTArrayHeapAllocator* pAllocator;
};

// src: PC_PDB_2019 (BSTArray)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int GetItemIndex(const T& arItem) const
    {
        unsigned int uiIndex = 0xffffffff;
        for (unsigned int i = 0; i < size && uiIndex == 0xffffffff; ++i)
        {
            if (static_cast<const T*>(this->QBuffer())[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    void Add(const T& arItem)
    {
        HeapAllocatorFunctor kFunctor;
        kFunctor.pVTable = DAT_142c4a948;
        kFunctor.pAllocator = this;
        unsigned int uiIndex = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(kFunctor), this->QAllocSize(), sizeof(T));
        kFunctor.pVTable = DAT_142c496c8;
        if (uiIndex != 0xffffffff)
        {
            T* pItem = static_cast<T*>(this->QBuffer()) + uiIndex;
            if (pItem)
                new (pItem) T(arItem);
        }
    }
};

namespace
{
class GraphPhysicsStepListener
{
public:
    enum
    {
        MAX_FIXED_GRAPHS = 30
    };

    void AddGraphToUpdate(BShkbAnimationGraph* apGraph);

    unsigned char pad00[0x10];
    unsigned int uiFixedGraphs;                                                       // 0x10
    BSTSmartPointer<BShkbAnimationGraph> FixedGraphsA[MAX_FIXED_GRAPHS];              // 0x18
    BSTArray<BSTSmartPointer<BShkbAnimationGraph> > OverflowGraphsA;                  // 0x108
    BSSpinLock GraphsLock;                                                            // 0x120
};

// Queues a graph for the physics step once.
void GraphPhysicsStepListener::AddGraphToUpdate(BShkbAnimationGraph* apGraph)
{
    BSTSmartPointer<BShkbAnimationGraph> spGraph(apGraph);
    BSAutoLock<BSSpinLock> kLock(GraphsLock);
    if (uiFixedGraphs < MAX_FIXED_GRAPHS)
    {
        bool bFound = false;
        for (unsigned int i = 0; i < uiFixedGraphs && !bFound; ++i)
            bFound = FixedGraphsA[i] == spGraph;
        if (!bFound)
            FixedGraphsA[uiFixedGraphs++] = spGraph;
    }
    else if (OverflowGraphsA.GetItemIndex(spGraph) == 0xffffffff)
    {
        OverflowGraphsA.Add(spGraph);
    }
}
}
}   // namespace f4m_14163c4f0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
