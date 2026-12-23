// src/f4staging/f4blk_140ff0000_3_f5_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint2.h"
#include "AITimer.h"
#include "Actor.h"

// @f4 0x140ff3d40
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140ff3d40 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
template <class T> class NiPointer {
public:
    T *ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
    void reset() {
        if (ptr) {
            NiPointer previous;
            previous.ptr = ptr;
            ptr = 0;
        }
    }
    NiPointer &operator=(T *p) {
        if (ptr != p) {
            T *old = ptr;
            if (p)
                p->IncRefCount();
            ptr = p;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ReferenceHandle;
// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &handle, NiPointer<Actor> &out) {
    if (handle.iBits) {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned age = handle.iBits & 0x3e00000;
        HandleEntry &entry = DAT_1438cd030[index];
        out = static_cast<Actor *>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (out.ptr->m_uiRefCount >> 11) != index) {
            out = 0;
        }
    } else
        out.reset();
    return out.ptr != 0;
}
extern const ActorHandle DAT_1438cce04;

struct ActorSource {
    Actor *direct;
    ActorHandle handle;
    ActorSource() : direct(0) { handle.iBits = 0; }
    ActorSource(const ActorSource &o) : direct(o.direct), handle(o.handle) {}
    ActorSource(Actor *ptr, ActorHandle h) : direct(ptr) { handle.iBits = (ptr ? DAT_1438cce04 : h).iBits; }
};
struct ActorRef {
    NiPointer<Actor> held;
    Actor *actor;
    explicit ActorRef(const ActorSource &source) {
        if (source.handle.iBits) {
            FUN_140023870(source.handle, held);
            actor = held.ptr;
        } else {
            actor = source.direct;
        }
    }
};

class CombatController {
public:
    char combatData[0x68];
    ActorHandle hAttacker;
    char targetData[0x178 - 0x6c];
    NiPointer<Actor> spCachedAttacker;
};
// GetHeight takes the actor as receiver. The shared class omits this member.
extern float FUN_140d866a0(const Actor *self);
class CombatTargetPtrProxy {
public:
    ActorSource attacker;
    TESObjectREFR *reference;
    ReferenceHandle referenceHandle;
};
class CombatTargetPtr {
public:
    NiPointer<TESObjectREFR> held;
    TESObjectREFR *ref;
    Actor *pActor;
    CombatTargetPtr(const CombatTargetPtrProxy &);
};
struct CombatFlags {
    unsigned bits;
    void Set(unsigned bit) { bits |= (1u << bit); }
    bool Test(unsigned bit) const { return ((bits >> bit) & 1) != 0; }
};
enum ACTOR_LOS_LOCATION { LOS_DEFAULT = 2, LOS_ALTERNATE = 4 };
class CombatUtilities {
public:
    static void CalculateAnticipatedLocationAndAim(Actor *apActor, float afTime, NiPoint3 &arLocation,
                                                   NiPoint3 &arRotation, NiPoint2 &arAimAngles);
    static NiPoint3 GetTargetAttackOffset(TESObjectREFR *apTarget, ACTOR_LOS_LOCATION aeLOSLocation);
};
class CombatAimController {
public:
    char combatObject[0x10];
    CombatController *pCombatController;
    NiPoint3 AimLocation;
    ReferenceHandle hTarget;
    unsigned ePriority, eCurrentPriority, uiOwnerID;
    CombatFlags Flags;
    AITimer UpdateTimer;
    bool GetTargetLastSeenLocation(NiPoint3 &) const;
    bool GetTargetLastAttackLocation(NiPoint3 &) const;
    bool GetTargetLastKnownLocation(NiPoint3 &) const;
    bool GetTargetLastVisibleLocation(NiPoint3 &) const;
    bool IsTargetSeen() const;
    CombatTargetPtrProxy GetTarget() const;
    ActorSource GetAttacker() const {
        return pCombatController
                   ? ActorSource(pCombatController->spCachedAttacker.ptr, pCombatController->hAttacker)
                   : ActorSource();
    }
};

extern float DAT_145ac7a08;
class CombatRange {
public:
    float fMin, fMax;
};
class CombatProjectileAimController : public CombatAimController {
public:
    class BGSProjectile *pProjectile;
    float fProjectileSpeed, fProjectileRadius, fProjectileDelay;
    NiPoint3 AnticipatedLocation, AnticipatedRotation;
    NiPoint2 AnticipatedAimAngles;
    NiPoint3 AnticipatedFireLocation, TargetLocation, TargetLocationOffset, AimOffset;
    float fImpactTime, fFireTime;
    CombatRange Range;
    float fAimVariance;
    NiPointer<class NiAVObject> spFireNode;
    AITimeStamp fBlockedTimeStamp;

protected:
    void CalculateFireLocation(Actor *apActor, const NiPoint3 &arActorLocation, const NiPoint3 &arActorRotation,
                               const NiPoint2 &arAimAngles, NiPoint3 &arFireLocation) const;
    void CalculateAimLocation(const NiPoint3 &arFireLocation, TESObjectREFR &arTarget,
                              const NiPoint3 &arTargetLocationOffset, bool abAnticipateTargetLocation,
                              NiPoint3 &arTargetLocation, NiPoint3 &arAimLocation, float &arfImpactTime);
    void CalculateSuppressiveFireLocation();
};

extern const float DAT_142c4b1f4, DAT_143722478;
extern const float DAT_143722520, DAT_143722538;
static inline float HeightOffset(Actor *actor) {
    float scale = DAT_143722538;
    return scale * FUN_140d866a0(actor);
}
static inline float NonnegativeHeight(float height) {
    return height < 0.0f ? 0.0f : height;
}
// src: PC_PDB_2019 0x140ff3d40
void CombatProjectileAimController::CalculateSuppressiveFireLocation() {
    if (!GetTargetLastSeenLocation(TargetLocation) && !GetTargetLastAttackLocation(TargetLocation))
        return;
    NiPoint3 targetLastKnownLocation;
    NiPoint3 aimLocation;
    ActorRef spattacker(GetAttacker());
    Actor *attacker = spattacker.actor;
    CombatTargetPtr sptarget(GetTarget());
    CombatUtilities::CalculateAnticipatedLocationAndAim(attacker, fFireTime, AnticipatedLocation,
                                                        AnticipatedRotation, AnticipatedAimAngles);
    CalculateFireLocation(attacker, AnticipatedLocation, AnticipatedRotation, AnticipatedAimAngles,
                          AnticipatedFireLocation);
    ACTOR_LOS_LOCATION location;
    if (DAT_143722478 < fProjectileRadius && fBlockedTimeStamp.fTimeStamp <= DAT_142c4b1f4)
        location = LOS_ALTERNATE;
    else
        location = LOS_DEFAULT;
    TargetLocationOffset =
        location == LOS_DEFAULT && GetTargetLastVisibleLocation(TargetLocationOffset)
            ? (TargetLocationOffset - TargetLocation) +
                  NiPoint3(0.0f, 0.0f,
                           NonnegativeHeight(HeightOffset(attacker) + TargetLocation.z - TargetLocationOffset.z))
            : NiPoint3(0.0f, 0.0f, CombatUtilities::GetTargetAttackOffset(sptarget.ref, location).z);
    if (!IsTargetSeen() && GetTargetLastKnownLocation(targetLastKnownLocation)) {
        NiPoint3 direction(targetLastKnownLocation.x - TargetLocation.x,
                           targetLastKnownLocation.y - TargetLocation.y, 0.0f);
        direction.Unitize();
        TargetLocation -= direction * DAT_143722520;
    }
    CalculateAimLocation(AnticipatedFireLocation, *sptarget.ref, TargetLocationOffset, false, TargetLocation,
                         aimLocation, fImpactTime);
    AimLocation = Flags.Test(6) ? aimLocation + AimOffset : NiPoint3(aimLocation);
    UpdateTimer.fStartTime = DAT_145ac7a08;
    UpdateTimer.fTargetTime = 0.0f;
    Flags.Set(0);
    AimOffset = NiPoint3::ZERO;
}
}   // namespace f4m_140ff3d40
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
