// src/f4staging/f4blk_140ff0000_c_f5_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimer.h"
#include "Actor.h"
#include "NiPointer.h"
#include <math.h>
#include <string.h>

// @f4 0x140ffc1a0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140ffc1a0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// GetSmartPointer reads the handle by reference and assigns the owning actor pointer.
// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &handle, NiPointer<Actor> &out) {
    if (handle.iBits) {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned age = handle.iBits & 0x3e00000;
        HandleEntry &entry = DAT_1438cd030[index];
        out = static_cast<Actor *>(static_cast<BSHandleRefObject *>(entry.spPointer));
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
            (out->m_uiRefCount >> 11) != index) {
            out = 0;
        }
    } else {
        out = 0;
    }
    return out != 0;
}
extern const ActorHandle DAT_1438cce04;

struct ActorSource {
    Actor *direct;
    ActorHandle handle;
    ActorSource(const NiPointer<Actor> &cached, ActorHandle fallback) : direct(cached) {
        handle.iBits = (cached ? DAT_1438cce04 : fallback).iBits;
    }
};

struct ActorRef {
    NiPointer<Actor> held;
    Actor *actor;
    explicit ActorRef(const ActorSource &source) {
        if (source.handle.iBits) {
            FUN_140023870(source.handle, held);
            actor = held;
        } else {
            actor = source.direct;
        }
    }
};
class CombatGroup {
public:
    float GetTargetLastAttackTime(Actor *apTarget) const;
};
class CombatController {
public:
    char controllerState[0x40];
    CombatGroup *pCombatGroup;
    char combatState[0x68 - 0x48];
    ActorHandle hAttacker, hTarget;
    char behaviorState[0x108];
    NiPointer<Actor> spCachedAttacker, spCachedTarget;
    bool IsFleeing() const;
};
class CombatUtilities {
public:
    struct CheckDistanceProxy {
        float fDistanceSquared, fOffsetDistance;
        CheckDistanceProxy(float distance, float extent) : fDistanceSquared(distance), fOffsetDistance(extent) {}
        bool operator<(float range) const {
            range += fOffsetDistance;
            return fDistanceSquared < range * range;
        }
    };
    static CheckDistanceProxy CheckRange(const TESObjectREFR *attacker, const TESObjectREFR *target) {
        return CheckDistanceProxy(CalculateDistanceSquared(attacker, target),
                                  GetAttackerTargetExtents(attacker, target));
    }

    static float GetAttackerTargetExtents(const TESObjectREFR *apAttacker, const TESObjectREFR *apTarget);
    static float CalculateDistanceSquared(const TESObjectREFR *apRef1, const TESObjectREFR *apRef2);
};
// Interpolate shares the five-float entry point with MapRangeClamped.
float MapRangeClamped(float value, float inputMin, float inputMax, float outputMin, float outputMax);
// These direct calls take the actor or reference first. The shared classes omit the members.
extern float FUN_140dab4d0(const Actor *self, const NiPoint3 &arPoint); // CalculateViewDelta
extern TESForm *FUN_14040f1d0(const TESObjectREFR *self);               // GetSpace
// The process level is compared with zero as a 32-bit enumeration.
extern int FUN_140db8920(const Actor *self);                            // GetProcessLevel
extern const float DAT_143724d10;
extern const float DAT_143724d58;
extern const float DAT_143724d40;
extern const float DAT_143724d28;
extern const float DAT_143724ce0;
extern const float DAT_143724cc8;
extern const float DAT_143724cb0;
extern const float DAT_143724cf8;
extern const float DAT_142c48d60;
extern const float DAT_143724c98;
extern float DAT_145ad7358;
extern float DAT_145ac7a08;
extern unsigned char DAT_145a5cfb4;
namespace CombatMathUtilities {
struct DebugSphere {
    unsigned short flags;
    unsigned char type, reserved;
    NiPoint3 center;
    float radius;
};
class GenericShape {
public:
    unsigned short flags;
    unsigned char group, mode;
    NiPoint3 center;
    float radius;
    unsigned char shapeData[0x8c];
    GenericShape(const DebugSphere &sphere) { memcpy_s(this, sizeof(*this), &sphere, sizeof(sphere)); }
};
} // namespace CombatMathUtilities
using CombatMathUtilities::DebugSphere;
using CombatMathUtilities::GenericShape;
class CombatAreaShape {
public:
    virtual ~CombatAreaShape();
    virtual void Update();
    void *bookkeeping;
    CombatController *pCombatController;
    void *areaState;
    AITimer UpdateTimer;
    unsigned areaType;
    bool bActive, bTracking;
    char areaFlags[2];
    GenericShape Shape;
    TESForm *pSpace;

protected:
    void SetShape(const GenericShape &arShape);
};
class CombatAreaStandard : public CombatAreaShape {
public:
    float fBaseRadius;
    CombatGroup *GetGroup() const { return pCombatController->pCombatGroup; }
    virtual void Update();
};

// src: PC_PDB_2019 0x140ffc1a0
void CombatAreaStandard::Update() {
    ActorRef spattacker(ActorSource(pCombatController->spCachedAttacker, pCombatController->hAttacker));
    ActorRef sptarget(ActorSource(pCombatController->spCachedTarget, pCombatController->hTarget));
    const bool bWasTracking = bTracking;
    bTracking = FUN_140db8920(spattacker.actor) == 0 && !pCombatController->IsFleeing();

    if (bTracking) {
        bool bRecalculate = false;
        const float fLastAttackTime = GetGroup()->GetTargetLastAttackTime(sptarget.actor);
        if (fLastAttackTime < DAT_143724d10 || bWasTracking != bTracking || fBaseRadius <= 0.0f) {
            bRecalculate = true;
        } else {
            float delta = FUN_140dab4d0(sptarget.actor, spattacker.actor->data.Location);
            if (delta < DAT_145ad7358) {
                float range = MapRangeClamped(delta, 0.0f, DAT_145ad7358, DAT_143724d58, DAT_143724d40);
                if (CombatUtilities::CheckRange(sptarget.actor, spattacker.actor) < range)
                    bRecalculate = true;
            }
        }
        NiPoint3 center = Shape.center;
        if (bRecalculate) {
            center = spattacker.actor->data.Location;
            pSpace = FUN_14040f1d0(spattacker.actor);
            if (FUN_14040f1d0(sptarget.actor) == pSpace) {
                const unsigned flyState = spattacker.actor->nFlyState;
                if (flyState != 0 && flyState != 5 && FUN_14040f1d0(sptarget.actor) == pSpace)
                    center.z = sptarget.actor->data.Location.z;
                fBaseRadius = (center - sptarget.actor->data.Location).Length();
            }
        }
        float fRadius = (fLastAttackTime < DAT_143724d28 ? DAT_143724ce0 : DAT_143724cc8) + fBaseRadius;
        if (!(fRadius > DAT_143724cb0))
            fRadius = DAT_143724cb0;
        const unsigned flyState = spattacker.actor->nFlyState;
        fRadius *= (flyState == 0 || flyState == 5) ? DAT_142c48d60 : DAT_143724cf8;
        if (center != Shape.center || fRadius != Shape.radius) {
            DebugSphere sphere = {0, DAT_145a5cfb4, 0, center, fRadius};
            SetShape(GenericShape(sphere));
        }
    }
    float interval = DAT_143724c98;
    UpdateTimer.fStartTime = DAT_145ac7a08;
    UpdateTimer.fTargetTime = interval;
}
}   // namespace f4m_140ffc1a0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
