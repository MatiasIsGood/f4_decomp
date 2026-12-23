// src/f4staging/f4blk_140dc0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140dcce40
namespace f4m_140dcce40 {
// src: PDB 1.10.155 (function name, parameter and local)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and layout names of the stand-in
// types; untouched ranges are gaps named by their offset)

class Actor;
class BSPathingCell;
class BSNavmeshInfo;
template <class ElemT, class AllocT> class BSTArray;
class TESObjectCELL;
class TESWorldSpace;
class BGSEquipSlot;
class EquippedItemData;
class EquippedWeaponData;
class TESObjectWEAP;
struct BSMovementDataChangedEvent;
struct BSTransformDeltaEvent;
struct BSSubGraphActivationUpdate;
struct bhkCharacterMoveFinishEvent;
struct bhkNonSupportContactEvent;
struct bhkCharacterStateChangeEvent;
struct MovementMessageUpdateRequestImmediate;
struct ActorCPMEvent;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;

namespace BGSInventoryListEvent
{
    struct Event;
}

namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}

namespace PerkValueEvents
{
    struct PerkValueChangedEvent;
    struct PerkEntryUpdatedEvent;
}

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted: IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameters): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors and the destructor)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { RefCountPolicy<T>::Acquire(aRhs.pPtr); }
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    operator void*() const { return pPtr; }
    bool operator!() const { return pPtr == 0; }

    T* pPtr;
};

// src: PDB 1.10.155 (template NiPointer: the constructors, the destructor, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (class IMovementState: virtual slots 0 to 16)
class IMovementState
{
public:
    virtual ~IMovementState();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual float DoGetLookingHeight() const = 0;
};

// src: PDB 1.10.155 (class ActorState: the base and the bit-field members; the size, 0x10)
class ActorState : public IMovementState
{
public:
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
    unsigned int : 10;
};

// src: PDB 1.10.155 (class MagicTarget; the size, 0x18)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (class IKeywordFormBase: the virtual destructor)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

// src: PDB 1.10.155 (class ActorValueOwner: the virtual destructor)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const class ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const class ActorValueInfo&) const;
    virtual float GetBaseActorValue(const class ActorValueInfo&) const;
};

// src: PDB 1.10.155 (class IPostAnimationChannelUpdateFunctor: the virtual destructor)
class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

// src: PDB 1.10.155 (class template BSTEventSource: the size)
template <class TEvent>
class BSTEventSource
{
public:
    uint8_t unknown000[0x58];
};

class BSAnimationGraphManager;
class BSAnimationGraphChannel;
class BShkbAnimationGraph;
class NiAVObject;
class BSFixedString;
template <class TElement> class BSScrapArray;
template <class T, template <class> class TRef> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

// The kit's holder header is flag-only under Q5, keeps the graph-variable accessor private and places several
// virtual functions in the wrong slots, so this private stand-in has the PDB's virtual functions in their vtable
// order, with the PDB's access labels, and the graph-variable accessor this unit calls. The overloads of
// GetGraphVariableImpl are declared in reverse, the order in which the compiler gives them the PDB's slots.
// src: PDB 1.10.155 (class IAnimationGraphManagerHolder: the virtual functions and labels, the accessor and its parameters)
class IAnimationGraphManagerHolder
{
public:
    bool GetGraphVariable(unsigned int aGraphVarId, bool& arbOut) const { return GetGraphVariableImpl(aGraphVarId, arbOut); }

protected:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString&);
    virtual void EventSuccessfullyProcessed();

private:
    virtual void ModifyInitialAnimationStateImpl(const bool);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const = 0;
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual bool PopulateGraphNodesToTarget(BSScrapArray<NiAVObject*>&) const;
    virtual bool ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual bool InitializeAnimationGraphVariables(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&);
    virtual void DoFailedToLoadGraph() const;
    virtual bool CreateAnimationChannels(BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> >&);
    virtual void PostCreateAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual void PostChangeAnimationManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&,
                                             const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual bool ShouldUpdateAnimation() const;
    virtual unsigned int GetGraphVariableCacheSize() const;
    virtual bool GetGraphVariableImpl(const BSFixedString&, bool&) const;
    virtual bool GetGraphVariableImpl(const BSFixedString&, int&) const;
    virtual bool GetGraphVariableImpl(const BSFixedString&, float&) const;
    virtual bool GetGraphVariableImpl(unsigned int, int&) const;
    virtual bool GetGraphVariableImpl(unsigned int, bool&) const;
    virtual bool GetGraphVariableImpl(unsigned int, float&) const;
    virtual void PreUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual void PostUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual void PreLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual void PostLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
};

class AIProcess;

// src: PDB 1.10.155 (class TESObjectREFR: the first bases; the new virtual slots are named by their offset; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    uint8_t unknown0b8[0x58];
};

// src: PDB 1.10.155 (class Actor: the bases; the new virtual slots are named by their offset; the size, 0x490)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState,
    public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>,
    public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>,
    public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>,
    public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>,
    public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
    public BSTEventSource<ActorCPMEvent>
{
public:
    void WarpTo(const NiPoint3& arPos, float fHeading, float fPitch, TESObjectCELL* apInterior, TESWorldSpace* apWorld, bool abUpdateData, bool abFromMount, bool abIgnorePlayerFollowerWarpRestrictions);
    virtual void unknown630();
    virtual float GetHeading() const;
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6a0();
    virtual void unknown6a8();
    virtual void unknown6b0();
    virtual void unknown6b8();
    virtual void unknown6c0();
    virtual void unknown6c8();
    virtual void unknown6d0();
    virtual void unknown6d8();
    virtual void unknown6e0();
    virtual float GetCurrentEyeLevel() const;
    virtual void unknown6f0();
    virtual void unknown6f8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void GetEyeVector(NiPoint3&, NiPoint3&, bool) const;
    virtual void unknown740();
    virtual void unknown748();
    virtual void unknown750();
    virtual void unknown758();
    virtual void unknown760();
    virtual void unknown768();
    virtual void unknown770();
    virtual void unknown778();
    virtual void unknown780();
    virtual void unknown788();
    virtual void unknown790();
    virtual void unknown798();
    virtual void unknown7a0();
    virtual void unknown7a8();
    virtual void unknown7b0();
    virtual void unknown7b8();
    virtual void unknown7c0();
    virtual void unknown7c8();
    virtual void unknown7d0();
    virtual void UpdateAlpha();
    uint8_t unknown2d0[0x30];
    AIProcess* pCurrentProcess;
    uint8_t unknown308[0x188];
};


// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class SyncQueueObj: the intrusive-counted base; the size, 0x10)
class SyncQueueObj : public BSIntrusiveRefCounted
{
public:
    virtual ~SyncQueueObj();
};

// src: PDB 1.10.155 (class RefrInteraction: base, GetActor with its parameter; the size, 0x20)
class RefrInteraction : public SyncQueueObj
{
public:
    bool GetActor(NiPointer<Actor>& arspActor) const;

    uint8_t unknown010[0x10];
};

// src: PDB 1.10.155 (class BSPathingLocation: members, GetLocation; the size, 0x30)
class BSPathingLocation
{
public:
    const NiPoint3& GetLocation() const { return Location; }

    NiPoint3 Location;
    uint8_t unknown00c[0x4];
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
    uint8_t unknown02c[0x4];
};

// src: PDB 1.10.155 (class MovementMessageWarpToLocation: members, QLocation and QEulerAngles; the size, 0x50)
class MovementMessageWarpToLocation
{
public:
    const BSPathingLocation& QLocation() const { return Location; }
    const NiPoint3& QEulerAngles() const { return EulerAngles; }

    uint8_t unknown000[0x10];
    BSPathingLocation Location;
    NiPoint3 EulerAngles;
};

// src: PDB 1.10.155 (class PathingCell: GetWorldSpace and GetCell; the size, 0x18)
class PathingCell
{
public:
    TESWorldSpace* GetWorldSpace() const;
    TESObjectCELL* GetCell() const;

    uint8_t unknown000[0x18];
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is Actor::OnWarpActor.
// src: PDB 1.10.155 (the lambda of Actor::OnWarpActor: its constructor, its captures in their order and kind, and its call operator)
class lambda_21e7ff9429fc3ac37ba801338dcf7df0
{
public:
    lambda_21e7ff9429fc3ac37ba801338dcf7df0(BSPathingLocation& _dest, const MovementMessageWarpToLocation& _arWarpToLocation, PathingCell*& _ppathingCell)
        : dest(_dest), arWarpToLocation(_arWarpToLocation), ppathingCell(_ppathingCell)
    {
    }

    BSContainer::ForEachResult operator()(BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> aspInteraction) const;

    BSPathingLocation& dest;
    const MovementMessageWarpToLocation& arWarpToLocation;
    PathingCell*& ppathingCell;
};

// src: PDB 1.10.155 (the lambda's call operator)
BSContainer::ForEachResult lambda_21e7ff9429fc3ac37ba801338dcf7df0::operator()(BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> aspInteraction) const
{
    NiPointer<Actor> sprider;
    if (aspInteraction.GetPtr())
    {
        if (aspInteraction->GetActor(sprider))
            sprider->WarpTo(dest.GetLocation(), arWarpToLocation.QEulerAngles().z, arWarpToLocation.QEulerAngles().x, ppathingCell->GetCell(), ppathingCell->GetWorldSpace(), false, true, false);
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140dcce40
