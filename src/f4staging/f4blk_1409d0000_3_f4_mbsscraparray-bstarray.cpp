// src/f4staging/f4blk_1409d0000_3_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"

// @f4 0x1409d3100
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1409d3100 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    STOP = 0,
    CONTINUE = 1
};
}

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    typedef BSTArrayAllocatorFunctor<Allocator> Functor;

    explicit BSTArray(uint32_t auiReserve) { InitialReserve(Functor(this), auiReserve, sizeof(T)); }
    ~BSTArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }

    // Calls the functor on each item until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& aFunctor)
    {
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (aFunctor(*it) != BSContainer::CONTINUE)
                return BSContainer::STOP;
        }
        return BSContainer::CONTINUE;
    }

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

// Only the virtual this function calls is named: slots 2-44 are placeholders.
class NiAVObject : public NiRefObject
{
public:
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void SetAppCulled(bool abAppCulled);   // slot 45 (+0x168), src: modding community
};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

namespace BGSMod
{
namespace Attachment
{
class Mod;
}
}

class NiNode;

namespace BGSMod
{
void DetachParentsAddedByNode(NiPointer<NiAVObject>& arNode, NiNode& arParent);
}

class TaskQueueInterface
{
public:
    void QueueNodeDetach(NiAVObject* __restrict apNode);
};

extern TaskQueueInterface* DAT_145ac64f0;   // the task queue singleton

// The child visitor's captures: the mod and the list it fills.
struct CollectNodesAddedByMod
{
    CollectNodesAddedByMod(const BGSMod::Attachment::Mod*& arMod, BSScrapArray<NiAVObject*>& arNodes) :
        pmod(arMod), nodesToRemove(arNodes)
    {
    }

    const BGSMod::Attachment::Mod*& pmod;
    BSScrapArray<NiAVObject*>& nodesToRemove;
};

class NiNode
{
public:
    void FUN_1409d91f0(const CollectNodesAddedByMod& arFunctor);   // NiNode::ForEachChild for that visitor
};

// The inner step's closure: culls a collected node, unhooks it from the parents the mod added and queues its detach.
struct DetachCollectedNode
{
    DetachCollectedNode(NiNode*& arNode) : pNode(arNode) {}

    BSContainer::ForEachResult operator()(NiAVObject* apChild) const
    {
        apChild->SetAppCulled(true);
        NiPointer<NiAVObject> spChild(apChild);
        BGSMod::DetachParentsAddedByNode(spChild, *pNode);
        DAT_145ac64f0->QueueNodeDetach(apChild);
        return BSContainer::CONTINUE;
    }

    NiNode*& pNode;
};

// RemoveModGeometry's per-mod step. The original is a lambda (its parameter pmod and its local nodesToRemove keep
// their names); its closure, which holds the node by reference, is written out as a struct, and so are the two
// lambdas it uses.
struct RemoveModGeometryFunctor
{
    BSContainer::ForEachResult operator()(const BGSMod::Attachment::Mod* pmod) const;

    NiNode*& pNode;
};

// src: PC_PDB_2019 0x1409d3100
BSContainer::ForEachResult RemoveModGeometryFunctor::operator()(const BGSMod::Attachment::Mod* pmod) const
{
    BSScrapArray<NiAVObject*> nodesToRemove(2);
    NiNode& rNode = *pNode;
    rNode.FUN_1409d91f0(CollectNodesAddedByMod(pmod, nodesToRemove));
    nodesToRemove.ForEach(DetachCollectedNode(pNode));
    return BSContainer::CONTINUE;
}
}   // namespace f4m_1409d3100
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
