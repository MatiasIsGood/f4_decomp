// src/f4staging/f4blk_1411b0000_d_f4_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <float.h>
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "Setting.h"
#include "NiPoint3.h"
#include "AITimer.h"

// @f4 0x1411bd670
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1411bd670 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1411bd670 (function name and the local)
// src: PDB 1.10.155 (class, member, method and layout names of the stand-in
// types; untouched ranges are gaps named by their offset)

class HandleManager;

template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle;

template <>
class BSUntypedPointerHandle<21, 5>
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(unsigned int aiVal);

    static const BSUntypedPointerHandle<21, 5> hNull;

    unsigned int iBits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(const Handle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(unsigned int aiVal);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    unsigned char unknown030[0xe0];
};

class ActorState
{
public:
    unsigned char unknown000[8];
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
};

class MagicTarget
{
public:
    unsigned char unknown000[0x18];
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    float GetRadius() const;

    unsigned char unknown138[0x490 - 0x138];
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    NiPointer(T* apObject) : m_pObject(apObject) { m_pObject = Acquire(m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }

protected:
    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        unsigned int iHandleEntryBits;                  // 0x0
        NiPointer<BSHandleRefObject> spPointer;         // 0x8
    };
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        const unsigned int uiBits = aHandle.iBits;
        if (uiBits) {
            const unsigned int uiIndex = uiBits & 0x1FFFFF;
            const unsigned int uiAge = uiBits & 0x3E00000;
            BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.getPtr());
            if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3E00000) != uiAge
                || (spSmartPointerOut->m_uiRefCount >> 11) != uiIndex)
                spSmartPointerOut = 0;
        } else {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* apObject, ActorHandle ahObject) : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle<21, 5>::hNull : ahObject) {}
    T* pObject;                // 0x0
    ActorHandle hObject;    // 0x8
};

template <class T>
class CombatHandlePtr {
public:
    explicit CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arProxy.pObject;
        }
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    NiPointer<T> spObject;     // 0x0
    T* pObject;                // 0x8
};

class CombatAimController;

class CombatController {
public:
    CombatHandlePtrProxy<Actor> GetTarget() const { return CombatHandlePtrProxy<Actor>(spCachedTarget.getPtr(), hTarget); }

    unsigned char unknown000[0x68];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    unsigned char unknown070[0xb0 - 0x70];
    CombatAimController* pActiveAimController;
    unsigned char unknown0b8[0x178 - 0xb8];
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
    unsigned char unknown188[0x190 - 0x188];
};

class CombatBehaviorController {
public:
    unsigned char unknown000[0x68];
    CombatController* pCombatController;
    unsigned char unknown070[8];
};

class CombatBehaviorThread {
public:
    unsigned char unknown000[0x158];
    CombatBehaviorController* pController;
    unsigned char unknown160[0x198 - 0x160];
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;   // CombatBehaviorController::pCurrentThread (src: PDB 1.10.155)

class BSPathingAvoidNode {
public:
    enum AVOID_NODE_TYPE
    {
        AVOID_NODE_SPHERE = 0,
        AVOID_NODE_CYLINDER = 1,
        AVOID_NODE_SPHERE_ACTOR = 2,
        AVOID_NODE_SPHERE_TARGET = 3,
        AVOID_NODE_SPHERE_THREAT = 4,
        AVOID_NODE_SPHERE_OBSTACLE = 5
    };

    BSPathingAvoidNode(const NiPoint3& arPoint, float afRadius, float afCost, AVOID_NODE_TYPE aeType) : Point1(arPoint), fRadius(afRadius), fCost(afCost), eType(aeType) {}

    NiPoint3 Point1;
    NiPoint3 Point2;
    float fRadius;
    float fCost;
    AVOID_NODE_TYPE eType;
};

class BSPathingSearchParameters
{
public:
    enum FLAGS
    {
        ALLOW_INCOMPLETE_PATH = 1,
        GO_DIRECT_IF_PATHING_FAILS = 2,
        IGNORE_SMOOTHING_IF_FAILS = 4,
        USE_PREFERRED_PATH = 8,
        REQUIRES_HAVOK = 0x10,
        AVOID_PREFERRED_PATH = 0x20,
        MUST_QUEUE = 0x40,
        CAN_SHORTCUT = 0x80,
        ALLOW_UNATTACHED_CELL = 0x100,
        PROCESS_SYNCHRONOUSLY = 0x200,
        RESOLVE_GOAL_TO_CLOSEST = 0x400
    };

    void SetFlag(FLAGS aeFlag) { uiFlags |= aeFlag; }

    float fPreferredCostFactor;
    float fTangentSmoothingFactor;
    unsigned short uiRetryCount;
    unsigned short uiFlags;
};

class CombatPathingRequest
{
public:
    unsigned char unknown000[0xb0];
    BSPathingSearchParameters SearchParameters;
    unsigned char unknown0bc[0x168 - 0xbc];
};

class BSPathingLocation;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class CombatPath
{
public:
    enum SPEED
    {
        SPEED_NONE = 0,
        SPEED_WALK = 1,
        SPEED_FAST_WALK = 2,
        SPEED_JOG = 3,
        SPEED_SLOW_RUN = 4,
        SPEED_RUN = 5,
        SPEED_FAST_RUN = 6,
        SPEED_SPRINT = 7,
        SPEED_COUNT = 8
    };

    virtual ~CombatPath();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType() const = 0;
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;
    virtual void* GetPathDestination(unsigned int auiIndex) = 0;
    virtual bool GetPathDistance(float& arfPathDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arPathLocation) const;
    virtual void SetSpeed(SPEED aeSpeed);
    virtual void SetSpeed(float afSpeed);
    virtual void SetAccelerationDecelerationMult(float afAcceleration, float afDeceleration);
    virtual void* GetPathRequest(unsigned int auiIndex) = 0;
    virtual CombatPathingRequest* GetRequest() const = 0;

    void AddAvoidNode(const BSPathingAvoidNode& arAvoidNode);

    static const float DEFAULT_RADIUS;
    static const float SMALL_RADIUS;

    unsigned char unknown008[0x40 - 0x8];
};


template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT() : Flags(0) {}
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    bool Check(int aFlags) const { return (Flags & aFlags) != 0; }
    void Set(int aFlags, bool abValue)
    {
        if (abValue)
            Flags |= (1 << aFlags);
        else
            Flags &= ~(1 << aFlags);
    }

    T Flags;
};

class CombatRange
{
public:
    static const CombatRange ZERO;
    static const CombatRange INFINITE_RANGE;

    float fMinRange;
    float fMaxRange;
};

class CombatCoverSearchData
{
public:
    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    CombatFlagsT<int> Flags;
    unsigned char unknown008[8];
    CombatRange MaximumRange;
    unsigned char unknown018[0x3c - 0x18];
    NiPoint3 ThreatLocation;
    unsigned char unknown048[0x78 - 0x48];
};

class CombatCoverSearch {
public:
    unsigned char unknown000[0x10];
    CombatCoverSearchData SearchData;
    unsigned char unknown088[0x178 - 0x88];
};

extern SettingT<GameSettingCollection> fCombatCoverAvoidTargetUnknownRadius;
extern SettingT<GameSettingCollection> fCombatCoverAvoidTargetRadius;

class CombatCoverSearchResult;
class CombatCoverLocation;
class CombatSuppressiveFireBehavior;

class CombatBehaviorFindCover {
protected:
    void QueuePath();

public:
    NiPointer<CombatPath> spPath;
    NiPointer<CombatCoverSearch> spCoverSearch;
    NiPointer<CombatCoverSearchResult> spCoverSearchResult;
    NiPointer<CombatCoverLocation> spCoverLocation;
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    AITimer CheckCoverLocationTimer;
    float fSearchRadius;
};

// src: PC_PDB_2019 0x1411bd670
void CombatBehaviorFindCover::QueuePath()
{
    CombatHandlePtr<Actor> sptarget(DAT_146a8c8f0->pController->pCombatController->GetTarget());
    CombatCoverSearchData& rSearchData = spCoverSearch->SearchData; // the cover search data, a reference read by the margin, the minimum range and the avoidance node (the PDB lists no such local)
    const float fExtra = rSearchData.QFlag(1 << 17) ? fCombatCoverAvoidTargetUnknownRadius.Float() : fCombatCoverAvoidTargetRadius.Float(); // Q14: the radius margin, kept for the bytes (the PDB lists no such local); 393 B with it (exact), 388 B with the expression written inline in the radius sum
    float fMax = rSearchData.MaximumRange.fMinRange; // the clamped minimum range (the PDB lists no such local)
    if (!(fMax > fCombatCoverAvoidTargetUnknownRadius.Float()))
        fMax = fCombatCoverAvoidTargetUnknownRadius.Float();
    float fRadius = sptarget->GetRadius() + fExtra; // the avoidance radius, clamped by the range below (the PDB lists no such local)
    if (fRadius >= fMax)
        fRadius = fMax;
    spPath->AddAvoidNode(BSPathingAvoidNode(rSearchData.ThreatLocation, fRadius, FLT_MAX, BSPathingAvoidNode::AVOID_NODE_SPHERE));
    spPath->GetRequest()->SearchParameters.SetFlag(BSPathingSearchParameters::REQUIRES_HAVOK);
    spPath->Queue();
}
}   // namespace f4m_1411bd670
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
