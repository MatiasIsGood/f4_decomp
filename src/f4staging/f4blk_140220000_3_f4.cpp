// src/f4staging/f4blk_140220000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"

// @f4 0x1402230e0
#pragma push_macro("NIOBJ_VSLOT")
namespace f4m_1402230e0 {
class bhkWorld;

template <class T>
class NiPointer
{
public:
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

#define NIOBJ_VSLOT(n) virtual void VirtualSlot##n();

// NiObject: slots 2..39 (0x10..0x138) are not modelled by name here.
class NiObject : public NiRefObject
{
public:
    NIOBJ_VSLOT(02) NIOBJ_VSLOT(03) NIOBJ_VSLOT(04) NIOBJ_VSLOT(05) NIOBJ_VSLOT(06) NIOBJ_VSLOT(07)
    NIOBJ_VSLOT(08) NIOBJ_VSLOT(09) NIOBJ_VSLOT(10) NIOBJ_VSLOT(11) NIOBJ_VSLOT(12) NIOBJ_VSLOT(13)
    NIOBJ_VSLOT(14) NIOBJ_VSLOT(15) NIOBJ_VSLOT(16) NIOBJ_VSLOT(17) NIOBJ_VSLOT(18) NIOBJ_VSLOT(19)
    NIOBJ_VSLOT(20) NIOBJ_VSLOT(21) NIOBJ_VSLOT(22) NIOBJ_VSLOT(23) NIOBJ_VSLOT(24) NIOBJ_VSLOT(25)
    NIOBJ_VSLOT(26) NIOBJ_VSLOT(27) NIOBJ_VSLOT(28) NIOBJ_VSLOT(29) NIOBJ_VSLOT(30) NIOBJ_VSLOT(31)
    NIOBJ_VSLOT(32) NIOBJ_VSLOT(33) NIOBJ_VSLOT(34) NIOBJ_VSLOT(35) NIOBJ_VSLOT(36) NIOBJ_VSLOT(37)
    NIOBJ_VSLOT(38) NIOBJ_VSLOT(39)
};

class NiAVObject;
class NiCollisionObject : public NiObject
{
public:
    virtual void SetSceneGraphObject(NiAVObject* apSceneObject);   // slot 40 (+0x140)
    NIOBJ_VSLOT(41) NIOBJ_VSLOT(42) NIOBJ_VSLOT(43) NIOBJ_VSLOT(44) NIOBJ_VSLOT(45)

    NiAVObject* pSceneObject;   // 10
};

class NiAVObject : public NiObject
{
public:
    void SetCollisionObject(NiCollisionObject* apCollisionObject)
    {
        spCollisionObject = apCollisionObject;
        if (spCollisionObject && spCollisionObject->pSceneObject != this)
            spCollisionObject->SetSceneGraphObject(this);
    }

    char pad010[0x100 - 0x10];
    NiPointer<NiCollisionObject> spCollisionObject;   // 100
};

class bhkNPCollisionObject : public NiCollisionObject
{
public:
    virtual void AddToWorld(bhkWorld& arWorld);   // slot 46 (+0x170)
    virtual void RemoveFromWorld();               // slot 47 (+0x178)
    void ReleaseSystemInstance();                 // 0x141d81840
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };

    template <class Container, class Functor>
    ForEachResult ForEach(Container& arContainer, Functor& arFunctor)
    {
        ForEachResult eResult = kContinue;
        typename Container::iterator itBegin = arContainer.begin();
        typename Container::iterator& it = itBegin;
        for (typename Container::iterator itEnd = arContainer.end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != kContinue)
                break;
        }
        return eResult;
    }
}

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : pItem(arOther.pItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }

    T* pItem;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }
};

typedef BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> CollisionArray_1402230e0;

struct Lambda_1402230e0
{
    BSContainer::ForEachResult operator()(NiPointer<bhkNPCollisionObject>& arspObject) const
    {
        arspObject->RemoveFromWorld();
        arspObject->ReleaseSystemInstance();
        NiAVObject* pSceneObject = arspObject->pSceneObject;
        if (pSceneObject)
        {
            pSceneObject->SetCollisionObject(0);
            arspObject->SetSceneGraphObject(0);
        }
        return BSContainer::kContinue;
    }
};

BSContainer::ForEachResult FUN_1402230e0(CollisionArray_1402230e0& arArray, const Lambda_1402230e0& arFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    CollisionArray_1402230e0::iterator itBegin = arArray.begin();
    CollisionArray_1402230e0::iterator& it = itBegin;
    for (CollisionArray_1402230e0::iterator itEnd = arArray.end(); it != itEnd; ++it)
    {
        eResult = arFunctor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_1402230e0
#pragma pop_macro("NIOBJ_VSLOT")
