// src/f4staging/f4blk_1408a0000_d_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "AITimer.h"
#include "BSPathingLocation.h"
#include "BSTArray_inst.h"

// @f4 0x1408ad370
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1408ad370 {
#define BSTARRAY_SPECIAL_MEMBERS

template<class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    void reset() {
        if (m_pObject) {
            NiPointer previous;
            previous.m_pObject = m_pObject;
            m_pObject = 0;
        }
    }
    void operator=(T* p) {
        T* old = m_pObject;
        if (old != p) {
            if (p) p->IncRefCount();
            m_pObject = p;
            if (old) old->DecRefCount();
        }
    }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject* pObject;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x140023740
bool FUN_140023740(ActorHandle& aHandle, NiPointer<Actor>& spSmartPointerOut) {
    const unsigned iBits = aHandle.iBits;
    if (iBits) {
        const unsigned iIndex = iBits & 0x1fffff;
        const unsigned iAge = iBits & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<Actor*>(entry.pObject);
        if (!(entry.iHandleEntryBits & 0x4000000) ||
            (entry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut.reset();
    }
    return spSmartPointerOut.m_pObject != 0;
}

class ResolvedActor {
public:
    NiPointer<Actor> owner;
    Actor* actor;
    explicit ResolvedActor(ActorHandle handle) {
        FUN_140023740(handle, owner);
        actor = owner.m_pObject;
    }
};
extern void FUN_142488da0(BSPathingLocation*);
extern void FUN_1424891c0(BSPathingLocation*);
class PathLocation : public BSPathingLocation {
public:
    PathLocation() { FUN_142488da0(this); }
    ~PathLocation() { FUN_1424891c0(this); }
};
template<class T> class CombatFlagsT {
public:
    T value;
    CombatFlagsT(T flags) : value(flags) {}
};
class CombatSuppressiveFireBehavior : public NiRefObject {};
class CombatController;
template<class T, class U> struct BSTTuple;
class FireSuppressorArray : public BSTArray<BSTTuple<float, CombatController*>, BSTArrayHeapAllocator> {
public:
    ~FireSuppressorArray() {
        if (data) { Deallocate(); size = 0; }
    }
};
class CombatSuppressiveFireRequest {
public:
    CombatSuppressiveFireRequest(Actor&, const NiPoint3&, const NiPoint3&, CombatFlagsT<int>);
    FireSuppressorArray SuppressorArray;
    Actor* pActor;
    NiPoint3 ActorLocation, ThreatLocation;
    float fActorThreatAngle;
    NiPointer<CombatSuppressiveFireBehavior> spBehavior;
    int eType;
    CombatFlagsT<int> Flags;
};
class CombatTacticalUtilities {
public:
    static bool CanRequestSuppressiveFire(Actor*);
    static CombatSuppressiveFireBehavior* RequestSuppressiveFireBehavior(CombatSuppressiveFireRequest&);
};
class CombatPath : public NiRefObject {
public:
    virtual void PureSlot2() = 0;
    virtual void SaveGame(class BGSSaveGameBuffer*) const;
    virtual void LoadGame(class BGSLoadGameBuffer*);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void PureSlot8() = 0;
    virtual bool GetPathDestination(BSPathingLocation&) const;
    ActorHandle hActor;
    int eState, eLastState, eSpeed;
    AITimer RetryTimer, WaitTimer;
    class CombatPathController* spPathController;
    CombatFlagsT<int> Flags;
};
class CombatCoverLocation;
class CombatCoveredPath : public CombatPath {
public:
    int eInternalState;
    CombatPath* spCoveredPath;
    CombatCoverLocation* spCoverLocation;
protected:
    NiPoint3 CalculateAimLocation(const NiPoint3&) const;
    bool RequestSuppressiveFire(NiPointer<CombatSuppressiveFireBehavior>& arspBehavior) const;
};

// src: PC_PDB_2019 0x1408ad370
bool CombatCoveredPath::RequestSuppressiveFire(NiPointer<CombatSuppressiveFireBehavior>& arspBehavior) const {
    ResolvedActor spactor(hActor);
    Actor* actor = spactor.actor;
    if (!arspBehavior.m_pObject && CombatTacticalUtilities::CanRequestSuppressiveFire(actor) && eSpeed >= 4) {
        const unsigned flag = 1u << 20;
        bool saved = ((actor->uiFlags >> 20) & 1) != 0;
        actor->uiFlags &= ~flag;
        PathLocation destination, coverLocation;
        GetPathDestination(destination);
        const NiPoint3& location = spCoveredPath->GetPathDestination(coverLocation) ? coverLocation.Location : destination.Location;
        CombatSuppressiveFireRequest request(*actor, CalculateAimLocation(location), destination.Location,
                                              spCoverLocation ? 0x40000000 : 1);
        arspBehavior = CombatTacticalUtilities::RequestSuppressiveFireBehavior(request);
        if (saved) actor->uiFlags |= flag;
        else actor->uiFlags &= ~flag;
    }
    return arspBehavior.m_pObject != 0;
}
}   // namespace f4m_1408ad370
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
