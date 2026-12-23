// src/f4staging/f4blk_140050000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"

// @f4 0x14005c1d0
#pragma push_macro("NIOBJ_VSLOT")
namespace f4m_14005c1d0 {
class NiAVObject;
class bhkWorld;

template <class T>
class NiPointer
{
public:
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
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

class NiCollisionObject : public NiObject
{
public:
    virtual void SetSceneGraphObject(NiAVObject* apSceneObject);   // slot 40 (+0x140)
    NIOBJ_VSLOT(41) NIOBJ_VSLOT(42) NIOBJ_VSLOT(43) NIOBJ_VSLOT(44) NIOBJ_VSLOT(45)

    NiAVObject* pSceneObject;   // 10
};

class bhkNPCollisionObject : public NiCollisionObject
{
public:
    virtual void AddToWorld(bhkWorld& arWorld);   // slot 46 (+0x170)
    virtual void RemoveFromWorld();               // slot 47 (+0x178)
};

extern __declspec(thread) int DAT_146a8c9c0;

struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
    ~AutoMemContext() { DAT_146a8c9c0 = iOld; }
    int iOld;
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
    void clear()
    {
        if (this->data)
        {
            T* p = (T*)this->data;
            const uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i, ++p)
                p->~T();
            size = 0;
        }
    }
};

typedef BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> CollisionArray_14005c1d0;

struct RemoveFunctor_14005c1d0
{
    BSContainer::ForEachResult operator()(NiPointer<bhkNPCollisionObject>& arspObject) const
    {
        arspObject->RemoveFromWorld();
        return BSContainer::kContinue;
    }
};

// the second per-element lambda (detaches the scene object); its ForEach instance is out of line
struct DetachFunctor_14005c1d0
{
};

BSContainer::ForEachResult FUN_14005d190(CollisionArray_14005c1d0& arArray, DetachFunctor_14005c1d0& arFunctor);

class CellHfCollision : public NiRefObject
{
public:
    void Kill();

    CollisionArray_14005c1d0 CollisionA;   // 10
};

// src: PC_PDB_2019 0x14005c1d0
void CellHfCollision::Kill()
{
    RemoveFunctor_14005c1d0 kRemove;
    BSContainer::ForEach(CollisionA, kRemove);
    AutoMemContext kMemContext(0x36);
    DetachFunctor_14005c1d0 kDetach;
    FUN_14005d190(CollisionA, kDetach);
    CollisionA.clear();
}
}   // namespace f4m_14005c1d0
#pragma pop_macro("NIOBJ_VSLOT")
