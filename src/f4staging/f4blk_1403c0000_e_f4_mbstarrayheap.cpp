// src/f4staging/f4blk_1403c0000_e_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"

// @f4 0x1403ce980
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1403ce980 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The lambda of this function, written out as the closure the compiler generates (its capture and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (function name; class, base, member, method and parameter names, layouts)

// Private stand-ins until include/ has the types.

namespace BSContainer
{
// src: PDB 1.10.155 (enumerators)
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// The heap allocator's buffer accessor, which BSTArray.h declares, with the body of the game's own copy
// (0x140011fe0); the game's code inlines it.


class NiAVObject : public NiRefObject
{
};

class NiNode : public NiAVObject
{
};

// src: PDB 1.10.155 (member, the copy constructor and the destructor)
template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject)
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

// src: PDB 1.10.155 (member, the constructors and the destructor with their parameters); the copy constructor
// member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor, dereference and increment with their parameters); the
// copy constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, begin, end and the member template
// ForEach with its parameter); the inline members with their bodies as the template defines them; an empty array
// gives null iterators, as the game's code shows
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    template <class ItemFunctor>
    BSContainer::ForEachResult ForEach(const ItemFunctor& functor);
};

// src: PDB 1.10.155 (the member and the parameter's name of the callee)
class BSPortalGraph
{
public:
    void AttachQAlwaysRenderChild(NiAVObject* apObject);
};

namespace BSPrecomputedVisibility
{
// src: PDB 1.10.155 (the callee)
class MultiCellVisibilityData
{
public:
    void RegisterDynamicObject(NiAVObject* apObject);
};
}

// a global the shared map does not name, read through its placeholder
extern BSPrecomputedVisibility::MultiCellVisibilityData* DAT_1458d0aa8;

// src: PDB 1.10.155 (the closure's member; the closure's name and the call operator's parameter name are ours):
// TESObjectCELL::AttachToPortalGraph's lambda over the cell's nodes
struct AttachNodeLambda
{
    BSContainer::ForEachResult operator()(const NiPointer<NiNode>& aspNode) const
    {
        NiPointer<NiNode> spNode(aspNode);
        if (spNode.m_pObject)
        {
            pportalgraph->AttachQAlwaysRenderChild(spNode.m_pObject);
            DAT_1458d0aa8->RegisterDynamicObject(spNode.m_pObject);
        }
        return BSContainer::Continue;
    }

    BSPortalGraph* pportalgraph;
};

// The instance is written as its explicit specialization; the body is the template's: each item is passed to the
// functor until it answers anything but Continue, which is then returned.
template <>
template <>
BSContainer::ForEachResult BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>::ForEach<AttachNodeLambda>(
    const AttachNodeLambda& functor)
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (BSTArrayIterator<NiPointer<NiNode> > it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        result = functor(*it);
        if (result != BSContainer::Continue)
            break;
    }
    return result;
}
}   // namespace f4m_1403ce980
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1403ced20
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1403ced20 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The lambda of this function, written out as the closure the compiler generates (its capture and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (function name; class, base, member, method and parameter names, layouts)

// Private stand-ins until include/ has the types.

namespace BSContainer
{
// src: PDB 1.10.155 (enumerators)
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// The heap allocator's buffer accessor, which BSTArray.h declares, with the body of the game's own copy
// (0x140011fe0); the game's code inlines it.


class NiAVObject : public NiRefObject
{
};

class NiNode : public NiAVObject
{
};

// src: PDB 1.10.155 (member, the copy constructor and the destructor)
template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject)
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

// src: PDB 1.10.155 (member, the constructors and the destructor with their parameters); the copy constructor
// member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor, dereference and increment with their parameters); the
// copy constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, begin, end and the member template
// ForEach with its parameter); the inline members with their bodies as the template defines them; an empty array
// gives null iterators, as the game's code shows
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    template <class ItemFunctor>
    BSContainer::ForEachResult ForEach(const ItemFunctor& functor);
};

// src: PDB 1.10.155 (the member and the parameter's name of the callee)
class BSPortalGraph
{
public:
    void DetachQAlwaysRenderChild(NiAVObject* apObject);
};

namespace BSPrecomputedVisibility
{
// src: PDB 1.10.155 (the callee)
class MultiCellVisibilityData
{
public:
    void UnregisterDynamicObject(NiAVObject* apObject);
};
}

// a global the shared map does not name, read through its placeholder
extern BSPrecomputedVisibility::MultiCellVisibilityData* DAT_1458d0aa8;

// src: PDB 1.10.155 (the closure's member; the closure's name and the call operator's parameter name are ours):
// TESObjectCELL::Detach's lambda over the cell's nodes
struct DetachNodeLambda
{
    BSContainer::ForEachResult operator()(const NiPointer<NiNode>& aspNode) const
    {
        NiPointer<NiNode> spNode(aspNode);
        if (spNode.m_pObject)
        {
            pportalgraph->DetachQAlwaysRenderChild(spNode.m_pObject);
            DAT_1458d0aa8->UnregisterDynamicObject(spNode.m_pObject);
        }
        return BSContainer::Continue;
    }

    BSPortalGraph* pportalgraph;
};

// The instance is written as its explicit specialization; the body is the template's: each item is passed to the
// functor until it answers anything but Continue, which is then returned.
template <>
template <>
BSContainer::ForEachResult BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>::ForEach<DetachNodeLambda>(
    const DetachNodeLambda& functor)
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (BSTArrayIterator<NiPointer<NiNode> > it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        result = functor(*it);
        if (result != BSContainer::Continue)
            break;
    }
    return result;
}
}   // namespace f4m_1403ced20
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
