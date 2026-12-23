// src/f4staging/f4blk_140ff0000_3_f5_mbsuntypedpointerhandle-nipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint2.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "OBJ_REFR.h"
#include <float.h>

// @f4 0x140ff3930
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140ff3930 {
// src: PC_PDB_2019 0x140ff3930 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and enumeration names, layouts and virtual slots of the
// stand-in types; untouched ranges are gaps named by their offset)
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class Actor;
class BGSProjectile;
class CombatController;
class HandleManager;
class NiAVObject;
class TESObjectREFR;

extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;  // BSUntypedPointerHandle<21,5>::hNull
extern float DAT_145ac7a08;                                // AITimer::fTimer

// src: PDB 1.10.155 (enumeration, the enumerators)
enum ACTOR_LOS_LOCATION : int
{
    ACTOR_LOS_LOCATION_NONE = 0,
    ACTOR_LOS_LOCATION_EYE = 1,
    ACTOR_LOS_LOCATION_HEAD = 2,
    ACTOR_LOS_LOCATION_TORSO = 3,
    ACTOR_LOS_LOCATION_FEET = 4,
    ACTOR_LOS_LOCATION_COUNT = 5,
};

// src: PDB 1.10.155 (class template, member, constructors, destructor, conversions, the size, 0x8)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject);
    NiPointer(const NiPointer<T>& arPtr);
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer<T>& operator=(T* apObject);
    NiPointer<T>& operator=(const NiPointer<T>& arPtr);
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (the virtual destructor, members; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (bases, member data at 0xc0; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unknown030[0x90];
    OBJ_REFR data;
    uint8_t unknown0f0[0x20];
};

// src: PDB 1.10.155 (class template, base, constructors, the size, 0x4)
template <class T, class T1>
class BSPointerHandle : public T1
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const T1& arHandle) : T1(arHandle) {}
    BSPointerHandle(const BSPointerHandle& arHandle) : T1(arHandle) {}
    BSPointerHandle(unsigned int aiBits);
    const BSPointerHandle& operator=(const T1& arHandle);
    const BSPointerHandle& operator=(const BSPointerHandle& arHandle);
    const BSPointerHandle& operator=(unsigned int aiBits);
};

// src: PDB 1.10.155 (class template, GetSmartPointer from its PDB prototype)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >&, NiPointer<T>&);
};

// src: PDB 1.10.155 (class template, members, constructors, the size, 0x10)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy() : pObject(0) {}
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > arHandle)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : arHandle)
    {
    }
    CombatHandlePtrProxy(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > arHandle) : pObject(0), hObject(arHandle) {}
    CombatHandlePtrProxy(T* apObject);

    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

// src: PDB 1.10.155 (class template, members, the constructor from the proxy, conversions, the size, 0x10)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits != 0)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject.m_pObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }
    CombatHandlePtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >);
    CombatHandlePtr();
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// src: PDB 1.10.155 (bases, the size, 0x20)
class CombatTargetPtrProxy : public CombatHandlePtrProxy<Actor>, public CombatHandlePtrProxy<TESObjectREFR>
{
};

// src: PDB 1.10.155 (base, member, constructor from the proxy, the size, 0x18)
class CombatTargetPtr : public CombatHandlePtr<TESObjectREFR>
{
public:
    CombatTargetPtr(const CombatTargetPtrProxy& arProxy);
    Actor* pActor;
};

// src: PDB 1.10.155 (class, members, IsSet from its PDB prototype, the size, 0x4)
class AITimeStamp
{
public:
    bool IsSet() const { return fTimeStamp > -FLT_MAX; }

    float fTimeStamp;
};

// src: PDB 1.10.155 (class, members, the size, 0x8)
class AITimer
{
public:
    float fStartTime;
    float fTargetTime;
};

// src: PDB 1.10.155 (class template, member, Set with its parameters, the size, 0x4)
template <class T>
class CombatFlagsT
{
public:
    void Set(int aiMask, bool abSet)
    {
        if (abSet)
            Flags |= aiMask;
        else
            Flags &= ~aiMask;
    }

    int Flags;
};

// src: PDB 1.10.155 (class, members at their offsets, GetTargetLastSuspectedLocation from its PDB prototype, the size, 0xc0)
class CombatState
{
public:
    bool GetTargetLastSuspectedLocation(NiPoint3& arLocation) const;

    uint8_t unknown000[0x20];
    bool bTargetDetected;
    bool bTargetLost;
    bool bTargetKnown;
    bool bTargetSuspected;
    bool bTargetInvestigated;
    bool bTargetConfirmed;
    bool bTargetLOS;
    bool bTarget360LOS;
    bool bTargetObstructed;
    uint8_t unknown029[0x3];
    ACTOR_LOS_LOCATION eTargetLOSLocation;
    uint8_t unknown030[0x90];
};

// src: PDB 1.10.155 (base, members at their offsets, GetAttacker and GetTarget from their PDB prototypes, the size, 0x190)
class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker.m_pObject, hAttacker);
    }
    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget.m_pObject, hTarget);
    }

    uint8_t unknown000[0x48];
    CombatState* pCombatState;
    uint8_t unknown050[0x18];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    uint8_t unknown070[0x108];
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
    uint8_t unknown188[0x8];
};

// src: PDB 1.10.155 (bases, member pCombatController at 0x328, the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x218];
    CombatController* pCombatController;
    uint8_t unknown330[0x160];
};

// src: PDB 1.10.155 (class, members; the size, 0x8)
class CombatRange
{
public:
    float fMinRange;
    float fMaxRange;
};

// src: PDB 1.10.155 (base, the nested enumeration FLAGS with its enumerators, members at their offsets, QFlag with its
// parameter, SetFlag, GetAttacker, GetTarget; the size, 0x40)
class CombatAimController
{
public:
    enum FLAGS
    {
        ACTIVE = 1,
        DISABLED = 2,
        OFFENSIVE = 4,
        LONG_RANGE = 8,
        DISABLE_AIM = 0x10,
        BLOCKED = 0x20,
        FIRING = 0x40,
        AIMED = 0x80,
        READY = 0x100,
        IGNORE_AIM = 0x200,
        CONTINUOUS = 0x400,
        CHECK_AIM = 0x800,
        USE_SUPPRESSIVE_FIRE = 0x1000,
        FORCE_SUPPRESSIVE_FIRE = 0x2000,
        INACTIVE = 0x4000,
        FAILED = 0x8000
    };

    bool QFlag(int aFlags) const { return (Flags.Flags & aFlags) != 0; }
    void SetFlag(int aiFlag, bool abSet) { Flags.Set(aiFlag, abSet); }
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return pCombatController ? CombatHandlePtrProxy<Actor>(pCombatController->spCachedAttacker.m_pObject, pCombatController->hAttacker) : CombatHandlePtrProxy<Actor>();
    }
    CombatTargetPtrProxy GetTarget() const;

    virtual ~CombatAimController();

    uint8_t unknown008[0x8];
    CombatController* pCombatController;
    NiPoint3 AimLocation;
    uint8_t unknown024[0x10];
    CombatFlagsT<int> Flags;
    AITimer UpdateTimer;
};

// src: PDB 1.10.155 (class, statics from their PDB prototypes)
class CombatUtilities
{
public:
    static void CalculateAnticipatedLocationAndAim(Actor* apActor, float afTime, NiPoint3& arLocation,
                                                   NiPoint3& arRotation, NiPoint2& arAimAngles);
    static NiPoint3 GetTargetAttackOffset(TESObjectREFR* apTarget, ACTOR_LOS_LOCATION aeLOSLocation);
};

// src: PDB 1.10.155 (base, members at their offsets, the size, 0xd0)
class CombatProjectileAimController : public CombatAimController
{
protected:
    void CalculateAimLocation();
    void CalculateFireLocation(Actor* apActor, const NiPoint3& arActorLocation, const NiPoint3& arActorRotation,
                               const NiPoint2& arAimAngles, NiPoint3& arFireLocation) const;
    void CalculateAimLocation(const NiPoint3& arFireLocation, TESObjectREFR& arTarget,
                              const NiPoint3& arTargetLocationOffset, bool abAnticipateTargetLocation,
                              NiPoint3& arTargetLocation, NiPoint3& arAimLocation, float& arfImpactTime);
    void CalculateAimOffset(Actor* apActor, const NiPoint3& arTargetLocationOffset, ACTOR_LOS_LOCATION aeLOSLocation);

public:
    BGSProjectile* pProjectile;
    float fProjectileSpeed;
    float fProjectileRadius;
    float fProjectileDelay;
    NiPoint3 AnticipatedLocation;
    NiPoint3 AnticipatedRotation;
    NiPoint2 AnticipatedAimAngles;
    NiPoint3 AnticipatedFireLocation;
    NiPoint3 TargetLocation;
    NiPoint3 TargetLocationOffset;
    NiPoint3 AimOffset;
    float fImpactTime;
    float fFireTime;
    CombatRange Range;
    float fAimVariance;
    NiPointer<NiAVObject> spFireNode;
    AITimeStamp fBlockedTimeStamp;
    uint8_t unknown0c4[0xc];
};

// the value of the fCombatAimProjectileGroundMinRadius setting (src: PDB 1.10.155), which the shared map does not name
extern float DAT_143722478;

// the value of the fCombatAimProjectileBlockedPartialTime setting (src: PDB 1.10.155), which the shared map does not name
extern float DAT_143722460;

// src: PC_PDB_2019 0x140ff3930
void CombatProjectileAimController::CalculateAimLocation()
{
    CombatHandlePtr<Actor> spattacker(GetAttacker());
    Actor* pAttacker = spattacker.pObject;  // read again after the calls below; without it the text is twenty bytes longer
    CombatTargetPtr sptarget(GetTarget());
    CombatUtilities::CalculateAnticipatedLocationAndAim(pAttacker, fFireTime, AnticipatedLocation, AnticipatedRotation,
                                                        AnticipatedAimAngles);
    CalculateFireLocation(pAttacker, AnticipatedLocation, AnticipatedRotation, AnticipatedAimAngles,
                          AnticipatedFireLocation);
    CombatController* const* ppCC = &pAttacker->pCombatController;
    CombatController* pCombatController = *ppCC;
    TargetLocation = sptarget.pObject->data.Location;
    bool bAnticipateTargetLocation = true;
    ACTOR_LOS_LOCATION aeLOSLocation = ACTOR_LOS_LOCATION_HEAD;
    ACTOR_LOS_LOCATION eDefaultLOSLocation = aeLOSLocation;
    if (pCombatController && CombatHandlePtr<Actor>(pCombatController->GetTarget()).pObject == sptarget.pActor)
    {
        CombatState* pCombatState = pAttacker->pCombatController->pCombatState;
        aeLOSLocation = pCombatState->bTarget360LOS ? pCombatState->eTargetLOSLocation : eDefaultLOSLocation;
        bAnticipateTargetLocation = pCombatState->bTargetKnown;
        pCombatState->GetTargetLastSuspectedLocation(TargetLocation);
    }
    ACTOR_LOS_LOCATION aeOriginalLOSLocation = aeLOSLocation;
    if (DAT_143722478 < fProjectileRadius && fBlockedTimeStamp.fTimeStamp == -FLT_MAX)
        aeLOSLocation = ACTOR_LOS_LOCATION_FEET;
    else if (aeLOSLocation == ACTOR_LOS_LOCATION_TORSO && fBlockedTimeStamp.fTimeStamp > -FLT_MAX &&
             DAT_145ac7a08 - fBlockedTimeStamp.fTimeStamp >= DAT_143722460)
        aeLOSLocation = eDefaultLOSLocation;
    NiPoint3 aimLocation = NiPoint3::ZERO;
    TargetLocationOffset = CombatUtilities::GetTargetAttackOffset(sptarget.pObject, aeLOSLocation);
    CalculateAimLocation(AnticipatedFireLocation, *sptarget.pObject, TargetLocationOffset, bAnticipateTargetLocation,
                         TargetLocation, aimLocation, fImpactTime);
    AimLocation = QFlag(FIRING) ? NiPoint3(aimLocation.x + AimOffset.x, aimLocation.y + AimOffset.y,
                                           aimLocation.z + AimOffset.z)
                                : NiPoint3(aimLocation.x, aimLocation.y, aimLocation.z);
    UpdateTimer.fStartTime = DAT_145ac7a08;
    UpdateTimer.fTargetTime = 0.0f;
    SetFlag(ACTIVE, true);
    CalculateAimOffset(sptarget.pActor, TargetLocationOffset,
                       aeLOSLocation == aeOriginalLOSLocation ? aeLOSLocation : ACTOR_LOS_LOCATION_NONE);
}
}   // namespace f4m_140ff3930
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
