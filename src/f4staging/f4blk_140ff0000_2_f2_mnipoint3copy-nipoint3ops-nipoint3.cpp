// src/f4staging/f4blk_140ff0000_2_f2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "Actor.h"
#include "Setting.h"
#include <math.h>

// @f4 0x140ff2b70
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140ff2b70 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

enum { kActorReference = 65 };

inline bool HasFormFlag(const TESForm &form, unsigned bit) { return ((form.iFormFlags >> bit) & 1) != 0; }
inline float SqrLength(const NiPoint3 &point) { return point.Dot(point); }

class BGSProjectile;
class BGSExplosion;
class CombatAimController {
  public:
    char controllerState[52];
    unsigned Flags;
    bool HasFlag(unsigned bit) const { return ((Flags >> bit) & 1) != 0; }
    char UpdateTimer[8];
};
class CombatProjectileAimController : public CombatAimController {
  public:
    BGSProjectile *pProjectile;
    float fProjectileSpeed, fProjectileRadius;
    bool CheckProjectileAim(Actor *, TESObjectREFR *, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &) const;
};

extern SettingT<GameSettingCollection> fCombatAimProjectileSuppressiveFireHitFraction,
    fCombatAimProjectileDestructibleMinDistance, fCombatAimProjectileDestructibleExplosionMinDamage,
    fCombatAimProjectileDestructibleMaxDamage;
extern bool FUN_1410b0dc0(class Actor *apActor, class BGSProjectile *apProjectile, float afProjectileSpeed,
                          class NiPoint3 const &arStartLocation, class NiPoint3 const &arTargetedPoint,
                          class NiPoint3 *apHitLocation, class TESObjectREFR **apRefHit,
                          float *apDistanceFraction);
extern bool FUN_140dff960(Actor const *self, class Actor *apActor);
extern bool FUN_140c66c50(class NiPoint3 const &arLocation, class Actor *apTarget);
extern bool FUN_140fefe10(CombatAimController const *self);
extern float FUN_1410b6b10(class TESObjectREFR const *apRef, class NiPoint3 const &arLocation);
extern float FUN_14013cb90(class TESObjectREFR *apRef, float afRequiredRadius, float afRequiredDamage,
                           class BGSExplosion **apOutExplosion);

// src: PC_PDB_2019 0x140ff2b70
bool CombatProjectileAimController::CheckProjectileAim(Actor *apAttacker, TESObjectREFR *apTarget,
                                                       const NiPoint3 &arFireLocation,
                                                       const NiPoint3 &arAimLocation,
                                                       const NiPoint3 &arTargetLocation) const {
    TESObjectREFR *phitRef = 0;
    float fhitFraction = 0.0f;
    NiPoint3 hitLocation = NiPoint3::ZERO;
    bool clear = true;
    if (!FUN_1410b0dc0(apAttacker, pProjectile, fProjectileSpeed, arFireLocation, arAimLocation, &hitLocation,
                       &phitRef, &fhitFraction)) {
        clear = false;
        Actor *hitActor = 0;
        if (phitRef)
            hitActor = phitRef->cFormType == kActorReference ? static_cast<Actor *>(phitRef) : 0;
        Actor *targetActor = 0;
        if (apTarget)
            targetActor = apTarget->cFormType == kActorReference ? static_cast<Actor *>(apTarget) : 0;
        if (phitRef && (phitRef == apTarget ||
                        (HasFlag(2) && targetActor && hitActor && FUN_140dff960(apAttacker, hitActor)))) {
            clear = true;
        } else if (targetActor && !hitActor && fProjectileRadius > 0.0f &&
                   SqrLength(hitLocation - arTargetLocation) < fProjectileRadius * fProjectileRadius) {
            NiPoint3 modifiedHitLocation = hitLocation - (hitLocation - arFireLocation) * 0.0001f;
            if (FUN_140c66c50(modifiedHitLocation, targetActor))
                clear = true;
        }
        if (!clear && !hitActor) {
            if ((Flags & 0x3000) && fhitFraction > fCombatAimProjectileSuppressiveFireHitFraction.Float() &&
                !FUN_140fefe10(this)) {
                clear = true;
            } else if (phitRef && HasFormFlag(*phitRef, 24) && !HasFormFlag(*phitRef, 23)) {
                if (FUN_1410b6b10(phitRef, arFireLocation) >
                    fCombatAimProjectileDestructibleMinDistance.Float() *
                        fCombatAimProjectileDestructibleMinDistance.Float()) {
                    float requiredDamage = fCombatAimProjectileDestructibleExplosionMinDamage.Float();
                    float distance = sqrtf(FUN_1410b6b10(phitRef, arTargetLocation));
                    if (fCombatAimProjectileDestructibleMaxDamage.Float() >
                        FUN_14013cb90(phitRef, distance, requiredDamage, 0))
                        clear = true;
                }
            }
        }
    }
    return clear;
}
}   // namespace f4m_140ff2b70
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
