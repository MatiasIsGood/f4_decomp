// src/f4staging/f4blk_140f10000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "hkPlanarPrelude.h"

// @f4 0x140f12c20
#pragma push_macro("VSLOT")
namespace f4m_140f12c20 {
#define VSLOT(n) virtual void VirtualSlot##n();

class NiAVObject;

struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
};

class hknpShape
{
public:
    enum ScaleMode
    {
        SCALE_SURFACE = 0,
        SCALE_VERTICES = 1
    };
};

class hknpScaledConvexShape : public hknpShape
{
};

struct hknpActivationBehavior
{
    enum Enum
    {
        ACTIVATE = 0,
        DO_NOT_ACTIVATE = 1
    };
};

class hknpBody
{
public:
    hkUint8 m_pad00[0x48];
    const hknpShape* m_shape;          // 48
    hkUint8 m_pad50[0x60 - 0x50];
    hknpBodyId m_id;                   // 60
    hkUint8 m_pad64[0x90 - 0x64];
};

// src: map names (hknpBSWorld::DeferPhysicsCommands 0x141d6c760, setScaledConvexShapeScale 0x141d6d650, setBodyPosition
// 0x141d6cf60); the four access-mark members have no map names (bodies seen in bhkAutoWorldMark 0x140064d40 / 0x1400586c0)
class hknpBSWorld
{
public:
    static void DeferPhysicsCommands(bool abDefer);
    void setScaledConvexShapeScale(hknpBodyId bodyId, hknpScaledConvexShape* shape, const hkVector4f& scale, hknpShape::ScaleMode mode);
    void setBodyPosition(hknpBodyId bodyId, const hkVector4f& position, hknpActivationBehavior::Enum activationBehavior);

    void FUN_141d6d890();   // markForWrite
    void FUN_141d6d8d0();   // markForRead
    void FUN_141d6d8b0();   // unmarkForWrite
    void FUN_141d6d8f0();   // unmarkForRead
};

extern __declspec(thread) bool DAT_146a8d539;

// src: map (bhkAutoWorldMark: constructor 0x140064d40, destructor 0x1400586c0; world pointer at +0, MarkType at +8,
// kNone = 2). The map's constructor takes const bhkWorld* and reads its hknpBSWorld; here the mark is built from the
// hknpBSWorld that bhkNPCollisionObject::AccessWorld returns (no load through a bhkWorld in the game's code), and the
// temporary is moved into the loop-scope mark (move-assign form as in the site-verified 0x141d90840)
class bhkAutoWorldMark
{
public:
    enum MarkType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    bhkAutoWorldMark() : pWorld(0), eMark(kNone) {}

    bhkAutoWorldMark(hknpBSWorld* apWorld, MarkType aeMark) : pWorld(apWorld), eMark(aeMark)
    {
        if (!DAT_146a8d539)
        {
            if (pWorld)
                Mark();
        }
        else
        {
            pWorld = 0;
            eMark = kNone;
        }
    }

    ~bhkAutoWorldMark()   // kept copy 0x1400586c0
    {
        if (pWorld)
        {
            Unmark();
            pWorld = 0;
            eMark = kNone;
        }
    }

    bhkAutoWorldMark& operator=(bhkAutoWorldMark&& arRhs)
    {
        if (pWorld != arRhs.pWorld)
        {
            if (pWorld)
            {
                Unmark();
                pWorld = 0;
                eMark = kNone;
            }
            pWorld = arRhs.pWorld;
            eMark = arRhs.eMark;
            arRhs.pWorld = 0;
            arRhs.eMark = kNone;
        }
        return *this;
    }

    // src: reasoned name (the kept constructor and destructor select the read or write member by eMark inline)
    void Mark()
    {
        if (eMark == kRead)
            pWorld->FUN_141d6d8d0();
        else
            pWorld->FUN_141d6d890();
    }

    void Unmark()
    {
        if (eMark == kRead)
            pWorld->FUN_141d6d8f0();
        else
            pWorld->FUN_141d6d8b0();
    }

    hknpBSWorld* pWorld;
    MarkType eMark;
};

class bhkNPCollisionObject
{
public:
    hknpBodyId GetBodyId() const;
    const hknpBody* GetBody() const;
    hknpBSWorld* FUN_141d7f880();   // AccessWorld
};

class BSAnimationGraphManager;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static Acquire/Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace RagdollSystemUtils
{
    struct GetRagdollPoseAABBFunctor
    {
        GetRagdollPoseAABBFunctor(hkAabb& arAabb) : pAabb(&arAabb), bFound(false) {}

        hkAabb* pAabb;   // 00
        bool bFound;     // 08
    };
}

class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();

    template <class F>
    void ForEachAnimationGraph(F& arFunctor);

    long uiRefCount;   // 08
};

class IAnimationGraphManagerHolder
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3)
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arManager) const;   // +0x20

    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& arManager) const { return GetAnimationGraphManagerImpl(arManager); }   // kept copy 0x1400d9800

    // src: reasoned name (the PDB lists no manager pointer among UpdatePoseBounds' locals, so it lives in an inlined
    // helper that visits every graph of the holder's manager)
    template <class F>
    void ForEachAnimationGraph(F& arFunctor) const
    {
        BSTSmartPointer<BSAnimationGraphManager> spManager;
        if (GetAnimationGraphManager(spManager))
            spManager->ForEachAnimationGraph(arFunctor);
    }
};

class BSHandleRefObject : public NiRefObject
{
};

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BGSInventoryListEvent;

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent>,
                      public IAnimationGraphManagerHolder
{
public:
    VSLOT(74) VSLOT(75) VSLOT(76) VSLOT(77) VSLOT(78) VSLOT(79)
    VSLOT(80) VSLOT(81) VSLOT(82) VSLOT(83) VSLOT(84) VSLOT(85) VSLOT(86) VSLOT(87) VSLOT(88) VSLOT(89)
    VSLOT(90) VSLOT(91) VSLOT(92) VSLOT(93) VSLOT(94) VSLOT(95) VSLOT(96) VSLOT(97) VSLOT(98) VSLOT(99)
    VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119)
    VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129)
    VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138)
    // overloaded virtuals land in reverse declaration order: Get3D(bool) +0x458, Get3D() +0x460
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
};

class Actor : public TESObjectREFR
{
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator {
    public:
        const_iterator(const T* ap) : p(ap) {}
        const T& operator*() const { return *p; }
        const T* operator->() const { return p; }
        const_iterator& operator++() { ++p; return *this; }
        bool operator!=(const const_iterator& o) const { return p != o.p; }
        const T* p;
    };
    uint32_t QSize() const { return size; }
    bool IsEmpty() const { return size == 0; }
    const_iterator begin() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data); }
    const_iterator end() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data + QSize()); }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

namespace
{
    // the capture of UpdatePoseBounds' scene-graph visit (the map names the functor by this lambda hash)
    struct lambda_bd804c1ca710f6a96648a58e539dfe2a
    {
        lambda_bd804c1ca710f6a96648a58e539dfe2a(hkAabb& arAabb) : pAabb(&arAabb) {}
        hkAabb* pAabb;
    };
}

namespace BSVisit
{
    enum BSVisitControl
    {
        kStop = 0,
        kContinue = 1
    };

    // BSVisit::TraverseScenegraphNPCollision<lambda_bd804c1ca710f6a96648a58e539dfe2a>
    BSVisitControl FUN_140f17960(NiAVObject* apObject, const lambda_bd804c1ca710f6a96648a58e539dfe2a& arFunctor);
}

namespace
{
// src: PC_PDB_2019 0x140f12c20
void UpdatePoseBounds(const BSScrapArray<BSTTuple<Actor*, bhkNPCollisionObject*> >& arActorAndPoseBoundA)
{
    if (arActorAndPoseBoundA.IsEmpty())
        return;

    hknpBSWorld::DeferPhysicsCommands(true);
    bhkAutoWorldMark kMark;
    for (const BSTTuple<Actor*, bhkNPCollisionObject*>& kEntry : arActorAndPoseBoundA)
    {
        if (!kEntry.second->GetBodyId().isValid())
            continue;

        hkAabb ragdollPoseAABB;
        ragdollPoseAABB.setEmpty();
        RagdollSystemUtils::GetRagdollPoseAABBFunctor funct(ragdollPoseAABB);
        kEntry.first->ForEachAnimationGraph(funct);
        if (!funct.bFound || !ragdollPoseAABB.isValid())
            BSVisit::FUN_140f17960(kEntry.first->Get3D(false), lambda_bd804c1ca710f6a96648a58e539dfe2a(ragdollPoseAABB));

        hknpBSWorld* pWorld = kEntry.second->FUN_141d7f880();
        if (ragdollPoseAABB.isValid() && pWorld)
        {
            kMark = bhkAutoWorldMark(pWorld, bhkAutoWorldMark::kRead);
            const hknpBody* pBody = kEntry.second->GetBody();
            // Q14: the scaled shape is read before the box math (the game loads it there), and the centre before the half extents
            hknpScaledConvexShape* pShape = const_cast<hknpScaledConvexShape*>(static_cast<const hknpScaledConvexShape*>(pBody->m_shape));
            hkVector4f poseBoundCenter;
            ragdollPoseAABB.getCenter(poseBoundCenter);
            hkVector4f poseBoundScale;
            ragdollPoseAABB.getHalfExtents(poseBoundScale);
            pWorld->setScaledConvexShapeScale(pBody->m_id, pShape, poseBoundScale, hknpShape::SCALE_VERTICES);
            pWorld->setBodyPosition(pBody->m_id, poseBoundCenter, hknpActivationBehavior::ACTIVATE);
        }
    }
    hknpBSWorld::DeferPhysicsCommands(false);
}
}
}   // namespace f4m_140f12c20
#pragma pop_macro("VSLOT")
