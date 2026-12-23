// src/f4staging/f4blk_140ff0000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include <float.h>

// @f4 0x140ff41f0
namespace f4m_140ff41f0 {
struct AimPoint {
  float x, y, z;
  AimPoint &operator+=(const AimPoint &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  AimPoint operator-(const AimPoint &p) const {
    AimPoint d = {x - p.x, y - p.y, z - p.z};
    return d;
  }
  AimPoint &operator=(const AimPoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  float lengthXY() const { return sqrtf(x * x + y * y); }
  float length() const { return sqrtf(x * x + y * y + z * z); }
};
struct AimEffects {
  char formData[0xc0];
  unsigned flags;
  float scale;
  bool unitScale() const { return ((flags >> 17) & 1) != 0; }
};
struct CombatAimState {
  char controllerState[0x34];
  unsigned flags;
  char forms[8];
  AimEffects *effect;
  float speed, interval, delay;
  char settings[0x20];
  AimPoint origin;
  char targetState[0x28];
  float elapsed;
  bool usesOwnDelay() const { return ((flags >> 10) & 1) != 0; }
};
struct CombatTarget;
extern const float DAT_142c48d68;
extern float DAT_145b5b6d0, DAT_145ad87c0, DAT_143722370;
extern unsigned DAT_143722358;
extern float FUN_1410afa50(float, float, float, float, bool);
extern float FUN_1410afb60(float, float, float);
extern void FUN_1410b2710(CombatTarget *, float, AimPoint &);
void FUN_140ff41f0(CombatAimState *state, const AimPoint &origin,
                   CombatTarget *target, const AimPoint &offset, bool update,
                   AimPoint &point, AimPoint &result, float &time) {
  point += offset;
  result = point;
  float delay = state->elapsed + state->delay +
                (state->usesOwnDelay() ? 0.0f : DAT_145b5b6d0);
  float scale =
      state->effect && state->speed < DAT_142c48d68
          ? (state->effect->unitScale() ? 1.0f : state->effect->scale) *
                DAT_145ad87c0
          : 0.0f;
  AimPoint delta = point - origin;
  if (update && (state->speed < DAT_142c48d68 || delay > DAT_143722370)) {
    float previous = 0.0f, adjustment = 0.0f;
    for (unsigned i = 0; i < DAT_143722358; ++i) {
      float t = delay;
      if (scale > 0.0f) {
        float xy = delta.lengthXY();
        adjustment = FUN_1410afa50(xy, delta.z, state->speed, scale, false);
        t += FUN_1410afb60(xy, adjustment, state->speed);
      } else {
        t +=
            state->speed < DAT_142c48d68 ? delta.length() / state->speed : 0.0f;
      }

      if (fabsf(t - previous) < DAT_143722370)
        break;
      FUN_1410b2710(target, t, point);
      point += offset;
      delta = point - origin;
      previous = t;
    }
    time = previous - state->delay;
    result = point;
    result.z = adjustment != 0.0f
                   ? state->origin.z +
                         (point - state->origin).lengthXY() * tanf(adjustment)
                   : result.z;
  } else if (scale > 0.0f) {
    float xy = delta.lengthXY();
    float adjustment = FUN_1410afa50(xy, delta.z, state->speed, scale, false);
    result.z = state->origin.z + xy * tanf(adjustment);
    time = FUN_1410afb60(xy, adjustment, state->speed);
  } else {
    time = state->speed < DAT_142c48d68 ? delta.length() / state->speed : 0.0f;
  }
}
}   // namespace f4m_140ff41f0

// @f4 0x140ff45c0
namespace f4m_140ff45c0 {
// src: PC_PDB_2019 0x140ff45c0
// CombatProjectileAimController::CalculateAimLocation (Game/AI/Combat/CombatAimController.cpp): aims at the target,
// raised for the projectile's arc when the projectile is affected by gravity.

extern float DAT_145ad87c0;   // gravity scale applied to projectile gravity

// src: PC_PDB_2019 (BGSProjectile, reduced)
class BGSProjectile
{
public:
    bool IgnoresGravity() const { return (uiFlags >> 17) & 1; }   // reasoned: gravity reads as 1 when set

    float GetGravity() const
    {
        return IgnoresGravity() ? 1.0f : fGravity;
    }

    char unk00[0xC0];
    unsigned int uiFlags;   // C0
    float fGravity;         // C4
};

// src: PC_PDB_2019 (CombatUtilities)
class CombatUtilities
{
public:
    static float FindAngleOfProjectile(float afDistance, float afHeight, float afSpeed, float afGravity, bool abHighArc);
};

// src: PC_PDB_2019 (CombatProjectileAimController, reduced)
class CombatProjectileAimController
{
public:
    void CalculateAimLocation(const NiPoint3& arFireLocation, const NiPoint3& arTargetAimLocation, NiPoint3& arAimLocation);

    char unk00[0x40];
    BGSProjectile* pProjectile;           // 40
    float fProjectileSpeed;               // 48
    float fProjectileRadius;              // 4C
    float fProjectileDelay;               // 50
    NiPoint3 AnticipatedLocation;         // 54
    NiPoint3 AnticipatedRotation;         // 60
    float AnticipatedAimAngles[2];        // 6C
    NiPoint3 AnticipatedFireLocation;     // 74
};

void CombatProjectileAimController::CalculateAimLocation(const NiPoint3& arFireLocation, const NiPoint3& arTargetAimLocation, NiPoint3& arAimLocation)
{
    arAimLocation = arTargetAimLocation;
    if (!pProjectile || fProjectileSpeed >= FLT_MAX)
        return;
    float fGravity = pProjectile->GetGravity() * DAT_145ad87c0;
    if (fGravity > 0.0f)
    {
        float fDeltaX = arTargetAimLocation.x - arFireLocation.x;
        float fDeltaY = arTargetAimLocation.y - arFireLocation.y;
        float fDeltaZ = arTargetAimLocation.z - arFireLocation.z;
        float fDistance = sqrtf(fDeltaY * fDeltaY + fDeltaX * fDeltaX);
        float fAngle = CombatUtilities::FindAngleOfProjectile(fDistance, fDeltaZ, fProjectileSpeed, fGravity, false);
        arAimLocation.z = tanf(fAngle) * fDistance + AnticipatedFireLocation.z;
    }
}
}   // namespace f4m_140ff45c0
