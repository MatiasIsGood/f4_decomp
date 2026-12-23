// src/f4staging/f4blk_1400a0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1400a5650
namespace f4m_1400a5650 {
class HandleManager;
class BGSKeyword;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (ExtraLinkedRefChildren)
class ExtraLinkedRefChildren
{
public:
    // src: PC_PDB_2019 (ExtraLinkedRefChildren::LinkedRefChild)
    // src: modding-community layout (the keyword, then the handle of the child reference)
    struct LinkedRefChild
    {
        BGSKeyword* pKeyword;                       // 00
        BSPointerHandle<TESObjectREFR> hRefChild;   // 08
    };
};

// src: reasoned name (the callback a walk over the linked-reference children reports each child to)
class LinkedRefChildVisitor
{
public:
    virtual ~LinkedRefChildVisitor();
    virtual void Visit(BGSKeyword* apKeyword, TESObjectREFR* apRefChild);
};

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::ForEachLinkedRefChildFunctor in ExtraDataList.cpp)
    // src: reasoned name (the member: the callback each child is handed to)
    struct ForEachLinkedRefChildFunctor
    {
        LinkedRefChildVisitor* pVisitor;    // 00

        // Looks the child reference up and hands it with its keyword to the callback.
        BSContainer::ForEachResult operator()(const ExtraLinkedRefChildren::LinkedRefChild& arChild)
        {
            BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(arChild.hRefChild));
            pVisitor->Visit(arChild.pKeyword, spref);
            return BSContainer::kContinue;
        }
    };
}

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<16>)
// src: modding-community layout (the capacity with the local-buffer flag in its top bit, then the buffer)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    // src: reasoned name (the elements: the local buffer, or the heap block)
    void* GetBuffer() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;          // 00
    union
    {
        void* heap;
        char local[N];
    };                          // 08
};

// src: PC_PDB_2019 (BSTArrayIterator<T>: the element pointer)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator at 0, BSTArrayBase with the count at 18)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator begin()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->GetBuffer()));
    }

    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator end()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->GetBuffer()) + size);
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// Hands every linked-reference child to the functor in order and stops early when the functor asks to.
// src: PC_PDB_2019 0x1400a5650
template <>
template <>
BSContainer::ForEachResult
BSTArray<ExtraLinkedRefChildren::LinkedRefChild, BSTSmallArrayHeapAllocator<16> >::
    ForEach<ForEachLinkedRefChildFunctor>(ForEachLinkedRefChildFunctor& functor)
{
    iterator it = begin();
    iterator itEnd = end();
    for (; it != itEnd; ++it)
    {
        // Q14: the element is reached through a const reference to the iterator; dereferencing the iterator
        // directly keeps it in a register, where the game keeps it on the stack and reloads it after the release.
        const iterator& itCurrent = it;
        if (functor(*itCurrent) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1400a5650

// @f4 0x1400a5b50
namespace f4m_1400a5b50 {
namespace BSContainer
{
enum ForEachResult_1400a5b50
{
    kStop = 0,
    kContinue = 1
};
}

class Actor_1400a5b50;

template <uint32_t BitCount, uint32_t PageBits>
class BSUntypedPointerHandle_1400a5b50
{
public:
    uint32_t handle;
};

template <class T, class HandleType>
class BSPointerHandle_1400a5b50
{
public:
    HandleType handle;
};

class BSIntrusiveRefCounted_1400a5b50
{
public:
    virtual ~BSIntrusiveRefCounted_1400a5b50();

    volatile long m_refCount;
};

class RefrInteraction_1400a5b50 : public BSIntrusiveRefCounted_1400a5b50
{
public:
    BSPointerHandle_1400a5b50<Actor_1400a5b50, BSUntypedPointerHandle_1400a5b50<21, 5> > targetHandle;

    void FUN_140f1c950();
};

class Actor_1400a5b50
{
public:
    BSPointerHandle_1400a5b50<Actor_1400a5b50, BSUntypedPointerHandle_1400a5b50<21, 5> > FUN_140d89690();
};

template <class T>
class BSTSmartPointer_1400a5b50
{
public:
    BSTSmartPointer_1400a5b50() : p(0) {}
    BSTSmartPointer_1400a5b50(const BSTSmartPointer_1400a5b50& arRhs) : p(arRhs.p)
    {
        if (arRhs.p)
            _InterlockedIncrement(&arRhs.p->m_refCount);
    }
    ~BSTSmartPointer_1400a5b50()
    {
        if (p && _InterlockedDecrement(&p->m_refCount) == 0)
            delete p;
    }

    T* operator->() const { return p; }
    operator T*() const { return p; }

private:
    T* p;
};

struct InteractionArray_1400a5b50 : public BSTArrayHeapAllocator, public BSTArrayBase
{
    typedef BSTSmartPointer_1400a5b50<RefrInteraction_1400a5b50> elem_t;
    struct iterator_1400a5b50
    {
        elem_t* p;
        iterator_1400a5b50(elem_t* ap) : p(ap) {}
        elem_t& operator*() const { return *p; }
        iterator_1400a5b50& operator++() { ++p; return *this; }
        bool operator!=(const iterator_1400a5b50& o) const { return p != o.p; }
    };
    iterator_1400a5b50 begin() const
    {
        elem_t* r = 0;
        if (size)
            r = static_cast<elem_t*>(data);
        return iterator_1400a5b50(r);
    }
    iterator_1400a5b50 end() const
    {
        elem_t* r = 0;
        if (size)
            r = static_cast<elem_t*>(data) + size;
        return iterator_1400a5b50(r);
    }

    BSContainer::ForEachResult_1400a5b50 FUN_1400a5b50(const struct RevertInteractionFunctor_1400a5b50& arFunctor);
};

struct RevertInteractionFunctor_1400a5b50
{
    Actor_1400a5b50* const* ppActor;

    BSContainer::ForEachResult_1400a5b50 operator()(BSTSmartPointer_1400a5b50<RefrInteraction_1400a5b50> spInteraction) const
    {
        if (spInteraction)
        {
            BSUntypedPointerHandle_1400a5b50<21, 5> targetHandle = spInteraction->targetHandle.handle;
            if (targetHandle.handle == (*ppActor)->FUN_140d89690().handle.handle)
                spInteraction->FUN_140f1c950();
        }
        return BSContainer::kContinue;
    }
};

// addr: 0x1400a5b50
// src: public symbol name, PC_PDB_2019 0x1400a5b50
BSContainer::ForEachResult_1400a5b50 InteractionArray_1400a5b50::FUN_1400a5b50(const RevertInteractionFunctor_1400a5b50& arFunctor)
{
    iterator_1400a5b50&& rBegin = begin();
    iterator_1400a5b50 pEnd = end();
    for (; rBegin != pEnd; ++rBegin)
    {
        if (arFunctor(*rBegin) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1400a5b50
