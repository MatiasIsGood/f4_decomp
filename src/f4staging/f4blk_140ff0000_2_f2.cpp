// src/f4staging/f4blk_140ff0000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <math.h>

// @f4 0x140ff29f0
namespace f4m_140ff29f0 {
class BGSSaveGameBuffer;
class TESObjectREFR;
class Actor;

class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x;  // 0x00
    float y;  // 0x04
    float z;  // 0x08
};

class ActorStance
{
public:
    unsigned char ucStance;          // 0x00
    unsigned char ucStanceModifier;  // 0x01
    bool bMirrored;                  // 0x02
};

class BGSEquipIndex
{
public:
    BGSEquipIndex(unsigned int auiIndex) : uiIndex(auiIndex) {}

    unsigned int uiIndex;  // 0x00 name is a guess
};

// Projectile record data; field names are guesses.
class BGSProjectileData
{
public:
    unsigned int uiFlags;  // 0xC0 in BGSProjectile
    float fGravity;        // 0xC4 in BGSProjectile
};

class BGSProjectile
{
public:
    bool IsFlag17Set() const { return (data.uiFlags >> 17) & 1; }  // flag meaning unknown

    virtual ~BGSProjectile();

    uint64_t uiUnknown08;  // 0x08 meaning unknown
    uint64_t uiUnknown10;  // 0x10 meaning unknown
    uint64_t uiUnknown18;  // 0x18 meaning unknown
    uint64_t uiUnknown20;  // 0x20 meaning unknown
    uint64_t uiUnknown28;  // 0x28 meaning unknown
    uint64_t uiUnknown30;  // 0x30 meaning unknown
    uint64_t uiUnknown38;  // 0x38 meaning unknown
    uint64_t uiUnknown40;  // 0x40 meaning unknown
    uint64_t uiUnknown48;  // 0x48 meaning unknown
    uint64_t uiUnknown50;  // 0x50 meaning unknown
    uint64_t uiUnknown58;  // 0x58 meaning unknown
    uint64_t uiUnknown60;  // 0x60 meaning unknown
    uint64_t uiUnknown68;  // 0x68 meaning unknown
    uint64_t uiUnknown70;  // 0x70 meaning unknown
    uint64_t uiUnknown78;  // 0x78 meaning unknown
    uint64_t uiUnknown80;  // 0x80 meaning unknown
    uint64_t uiUnknown88;  // 0x88 meaning unknown
    uint64_t uiUnknown90;  // 0x90 meaning unknown
    uint64_t uiUnknown98;  // 0x98 meaning unknown
    uint64_t uiUnknownA0;  // 0xA0 meaning unknown
    uint64_t uiUnknownA8;  // 0xA8 meaning unknown
    uint64_t uiUnknownB0;  // 0xB0 meaning unknown
    uint64_t uiUnknownB8;  // 0xB8 meaning unknown
    BGSProjectileData data;  // 0xC0
};

class AITimer
{
public:
    float fStartTime;  // 0x00 name inferred
    float fDuration;   // 0x04 name inferred
};

extern float DAT_145ac7a08;  // current AI time (guess)
extern float DAT_145ad87c0;  // gravity scale setting value (guess)

class CombatController;

class CombatAimControllerBase
{
public:
    virtual ~CombatAimControllerBase();
    virtual void UnknownVirtual08();  // placeholder, not used here
    virtual void UnknownVirtual10();  // placeholder, not used here
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void UnknownVirtual20();  // placeholder, not used here

    unsigned int uiUnknown08;  // 0x08 meaning unknown
};

class CombatAimController : public CombatAimControllerBase
{
public:
    virtual void UnknownVirtual28();  // placeholder, not used here
    virtual void UnknownVirtual30();  // placeholder, not used here
    virtual void UnknownVirtual38();  // placeholder, not used here
    virtual void UnknownVirtual40();  // placeholder, not used here
    virtual void UnknownVirtual48();  // placeholder, not used here
    virtual bool CheckAim(float afMaxAngle);
    virtual void UnknownVirtual58();  // placeholder, not used here
    virtual void UnknownVirtual60();  // placeholder, not used here
    virtual void Update();

    CombatController* pCombatController;  // 0x10
    NiPoint3 AimLocation;                 // 0x18
    unsigned int hTarget;                 // 0x24
    int ePriority;                        // 0x28
    int eCurrentPriority;                 // 0x2C
    unsigned int uiOwnerID;               // 0x30
    int Flags;                            // 0x34
    AITimer UpdateTimer;                  // 0x38
};

class CombatProjectileAimController : public CombatAimController
{
public:
    bool CheckExactAim(Actor& arAttacker, TESObjectREFR& arTarget, const ActorStance& arStance,
                       const NiPoint3& arLocation, const NiPoint3& arRotation, const NiPoint3& arTargetAimLocation);
    bool CheckProjectileAim(Actor* apAttacker, TESObjectREFR* apTarget, const NiPoint3& arFireLocation,
                            const NiPoint3& arAimLocation, const NiPoint3& arTargetAimLocation) const;
    static bool CalculateFireLocation(const Actor* apAttacker, BGSEquipIndex aEquipIndex, const ActorStance& arStance,
                                      const NiPoint3& arLocation, const NiPoint3& arRotation,
                                      const NiPoint3& arTargetAimLocation, NiPoint3& arFireLocation);

    BGSProjectile* pProjectile;        // 0x40
    float fProjectileSpeed;            // 0x48
    float fProjectileRadius;           // 0x4C
    float fProjectileDelay;            // 0x50
    NiPoint3 AnticipatedLocation;      // 0x54
    NiPoint3 AnticipatedRotation;      // 0x60
    float fAnticipatedAimAngleX;       // 0x6C NiPoint2 AnticipatedAimAngles
    float fAnticipatedAimAngleY;       // 0x70
    NiPoint3 AnticipatedFireLocation;  // 0x74
};

class CombatUtilities
{
public:
    static float FindAngleOfProjectile(float afDistance, float afHeight, float afSpeed, float afGravity, bool abHighArc);
};

// src: PC_PDB_2019 0x140ff29f0
bool CombatProjectileAimController::CheckExactAim(Actor& arAttacker, TESObjectREFR& arTarget,
                                                  const ActorStance& arStance, const NiPoint3& arLocation,
                                                  const NiPoint3& arRotation, const NiPoint3& arTargetAimLocation)
{
    if (DAT_145ac7a08 > UpdateTimer.fStartTime)
        Update();

    NiPoint3 fireLocation;
    // Only the low byte of the owner ID is used as the equip index.
    CalculateFireLocation(&arAttacker, BGSEquipIndex(static_cast<unsigned char>(uiOwnerID)), arStance, arLocation,
                          arRotation, arTargetAimLocation, fireLocation);

    NiPoint3 aimLocation;
    aimLocation = arTargetAimLocation;
    if (pProjectile && fProjectileSpeed < FLT_MAX)
    {
        float fGravity = (pProjectile->IsFlag17Set() ? 1.0f : pProjectile->data.fGravity) * DAT_145ad87c0;
        if (fGravity > 0.0f)
        {
            float fDeltaX = aimLocation.x - fireLocation.x;
            float fDeltaY = aimLocation.y - fireLocation.y;
            float fDeltaZ = aimLocation.z - fireLocation.z;
            float fDistance = sqrtf(fDeltaX * fDeltaX + fDeltaY * fDeltaY);
            float fAngle = CombatUtilities::FindAngleOfProjectile(fDistance, fDeltaZ, fProjectileSpeed, fGravity,
                                                                  false);
            aimLocation.z = tanf(fAngle) * fDistance + AnticipatedFireLocation.z;
        }
    }

    return CheckProjectileAim(&arAttacker, &arTarget, fireLocation, aimLocation, arTargetAimLocation);
}
}   // namespace f4m_140ff29f0

// @f4 0x140ff2e80
namespace f4m_140ff2e80 {
class NiPoint2 {
public:
    float x;
    float y;
};

extern const NiPoint2 DAT_145c08fd8;   // NiPoint2::ZERO
extern const float DAT_142c48d68;

class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
    NiPoint3& operator+=(const NiPoint3& pt)
    {
        x += pt.x;
        y += pt.y;
        z += pt.z;
        return *this;
    }
    float x;
    float y;
    float z;
};

class BGSEquipIndex {
public:
    unsigned int uiIndex;
};

class ActorStance {
public:
    unsigned char ucStance;
    unsigned char ucStanceModifier;
    bool bMirrored;
};

class Actor {
public:
    float GetStanceLookingHeight(const ActorStance& arStance) const;
};

class CombatUtilities {
public:
    static void GetAimAnglesFromVector(const NiPoint3& arVector, float& arHeading, float& arPitch);
    static void GetAimAnglesFromVector(const NiPoint3& arVector, const NiPoint3& arRotation, float& arHeading, float& arPitch);
};

namespace ActorUtils {
void ApplyActorRotation(const NiPoint3& arRotation, NiPoint3& arPoint);
}

class CombatProjectileAimController {
public:
    static bool CalculateFireLocation(const Actor* apActor, BGSEquipIndex aEquipIndex, const ActorStance& arStance,
                                      const NiPoint3& arActorLocation, const NiPoint3& arActorRotation,
                                      const NiPoint3& arAimLocation, NiPoint3& arFireLocation);
    static bool CalculateFireLocationOffset(const Actor* apActor, BGSEquipIndex aEquipIndex, const ActorStance& arStance,
                                            const NiPoint2& arAimAngles, NiPoint3& arFireLocationOffset);
};

// src: PC_PDB_2019 0x140ff2e80
bool CombatProjectileAimController::CalculateFireLocation(const Actor* apActor, BGSEquipIndex aEquipIndex,
                                                          const ActorStance& arStance, const NiPoint3& arActorLocation,
                                                          const NiPoint3& arActorRotation, const NiPoint3& arAimLocation,
                                                          NiPoint3& arFireLocation)
{
    NiPoint3 aimVec = arAimLocation - arActorLocation;
    aimVec.z -= apActor->GetStanceLookingHeight(arStance);
    NiPoint2 aimAngles = DAT_145c08fd8;
    NiPoint3 actorRotation = arActorRotation;
    if (actorRotation.z == DAT_142c48d68)
        CombatUtilities::GetAimAnglesFromVector(aimVec, actorRotation.z, aimAngles.y);
    else
        CombatUtilities::GetAimAnglesFromVector(aimVec, actorRotation, aimAngles.x, aimAngles.y);
    bool bresult = CalculateFireLocationOffset(apActor, aEquipIndex, arStance, aimAngles, arFireLocation);
    ActorUtils::ApplyActorRotation(actorRotation, arFireLocation);
    arFireLocation += arActorLocation;
    return bresult;
}
}   // namespace f4m_140ff2e80
