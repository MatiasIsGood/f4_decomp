// src/f4staging/f4blk_1410a0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "Setting.h"

// @f4 0x1410afa50
namespace f4m_1410afa50 {
extern const float DAT_145ad87f0;

// addr: 0x1410afa50
// src: public symbol PC_PDB_2019 0x1410afa50
// CombatUtilities::FindAngleOfProjectile
float FUN_1410afa50(float afDeltaXY, float afDeltaZ, float afSpeed, float afGravity, bool abLargeRoot)
{
    float speedSq = afSpeed * afSpeed;
    float gx = afDeltaXY * afGravity;
    float discriminant = speedSq * speedSq - (afDeltaZ * 2.0f * (afSpeed * afSpeed) + gx * afDeltaXY) * afGravity;
    if (discriminant > 0.0f)
    {
        float root = sqrtf(discriminant);
        float inv = 1.0f / gx;
        float lowSlope = (speedSq - root) * inv;
        float highSlope = (root + speedSq) * inv;
        float slope;
        if (abLargeRoot)
            slope = lowSlope > highSlope ? lowSlope : highSlope;
        else
            slope = lowSlope < highSlope ? lowSlope : highSlope;
        return atanf(slope);
    }
    return DAT_145ad87f0;
}
}   // namespace f4m_1410afa50

// @f4 0x1410afb10
namespace f4m_1410afb10 {
extern "C" {
extern float DAT_145ad87c0;
float FUN_1410afa50(float length, float height, float angle, float scale, bool flag);
}

struct FloatVector3 {
    float x;
    float y;
    float z;
};

void FUN_1410afb10(FloatVector3* vec, float angle, float scale, bool flag)
{
    float y = vec->y;
    float x = vec->x;
    float z = vec->z;
    vec->z = 0.0f;
    float length = sqrtf(x * x + y * y);
    FUN_1410afa50(length, z, angle, DAT_145ad87c0 * scale, flag);
}
}   // namespace f4m_1410afb10

// @f4 0x1410afc50
namespace f4m_1410afc50 {
class NiPoint3
{
public:
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

    NiPoint3 operator-(const NiPoint3& arPoint) const
    {
        return NiPoint3(x - arPoint.x, y - arPoint.y, z - arPoint.z);
    }

    float Length() const { return sqrtf(x * x + y * y + z * z); }

    float x;
    float y;
    float z;
};

// Projectile record data; field names are guesses.
class BGSProjectileData
{
public:
    uint32_t uiFlags;  // 0x00
    float fGravity;    // 0x04
};

// Base classes from the pdb layout; only their sizes matter here.
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;      // 0x08 SourceFiles (TESFileContainer), not used here
    uint32_t iFormFlags;       // 0x10
    uint32_t iFormID;          // 0x14
    uint16_t sInGameFormFlags; // 0x18
    uint8_t cFormType;         // 0x1A
};

class TESObject : public TESForm
{
};

class TESBoundObject : public TESObject
{
public:
    uint64_t uiUnknown20;  // 0x20 BoundData, layout not needed here
    uint64_t uiUnknown28;  // 0x28 BoundData, layout not needed here
    uint64_t uiUnknown30;  // 0x30 ObjectTemplate, layout not needed here
    uint64_t uiUnknown38;  // 0x38 ObjectTemplate, layout not needed here
    uint64_t uiUnknown40;  // 0x40 ObjectTemplate, layout not needed here
    uint64_t uiUnknown48;  // 0x48 ObjectTemplate, layout not needed here
    uint64_t uiUnknown50;  // 0x50 PreviewTransform, layout not needed here
    uint64_t uiUnknown58;  // 0x58 PreviewTransform, layout not needed here
    uint64_t uiUnknown60;  // 0x60 SoundTagComponent, layout not needed here
};

class TESFullName : public BaseFormComponent
{
public:
    const char* pFullName;  // 0x08 a BSFixedString in the game; name is a guess
};

class TESModel : public BaseFormComponent
{
public:
    const char* cModel;             // 0x08 a BSFixedString in the game
    void* pTexturesA;               // 0x10
    void* pMaterialsA;              // 0x18
    uint32_t* pAddonsA;             // 0x20
    uint8_t uiNumTextures;          // 0x28
    uint8_t uiNumTexturesSRGB;      // 0x29
    uint8_t uiNumAddons;            // 0x2A
    uint8_t NumMaterials;           // 0x2B
    uint8_t cFlags;                 // 0x2C
};

class BGSPreloadable : public BaseFormComponent
{
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    void* pData;  // 0x08 DestructibleObjectData*
};

class BGSProjectile : public TESBoundObject, public TESFullName, public TESModel, public BGSPreloadable,
                      public BGSDestructibleObjectForm
{
public:
    // Bit 17 forces a gravity of 1 (flag meaning unknown).
    bool IsFlag17Set() const { return (Data.uiFlags >> 17) & 1; }
    float GetGravity() const { return IsFlag17Set() ? 1.0f : Data.fGravity; }

    BGSProjectileData Data;  // 0xC0
};

extern SettingT<GameSettingCollection> fGrenadeHighArcSpeedMult;
extern float DAT_145ad87c0;  // gravity scale (meaning guessed)
extern const float DAT_145ad87f0;  // DEG_45 (45 degrees in radians), not bound in the symbol map

class CombatUtilities
{
public:
    static float FindAngleOfProjectile(float afDistance, float afHeight, float afSpeed, float afGravity, bool abHighArc)
    {
        float fAngle = DAT_145ad87f0;
        float fSpeedSqr = afSpeed * afSpeed;
        float fRoot = fSpeedSqr * fSpeedSqr - afGravity * (afGravity * afDistance * afDistance + 2.0f * afHeight * fSpeedSqr);
        if (fRoot > 0.0f)
        {
            fRoot = sqrtf(fRoot);
            float fInverse = 1.0f / (afGravity * afDistance);
            float fLow = (fSpeedSqr - fRoot) * fInverse;
            float fHigh = (fSpeedSqr + fRoot) * fInverse;
            float fTangent;
            if (abHighArc)
                fTangent = fLow > fHigh ? fLow : fHigh;
            else
                fTangent = fLow < fHigh ? fLow : fHigh;
            fAngle = atanf(fTangent);
        }
        return fAngle;
    }

    static float ComputeProjectileTime(BGSProjectile* apProjectile, NiPoint3 aStartPoint, NiPoint3 aTargetedPoint,
                                       bool abHighArc, float afSpeed);
};

// src: PC_PDB_2019 0x1410afc50
float CombatUtilities::ComputeProjectileTime(BGSProjectile* apProjectile, NiPoint3 aStartPoint,
                                             NiPoint3 aTargetedPoint, bool abHighArc, float afSpeed)
{
    NiPoint3 delta = aStartPoint - aTargetedPoint;
    if (apProjectile->GetGravity() == 0.0f)
        return delta.Length() / afSpeed;

    if (abHighArc && afSpeed == 0.0f)
        afSpeed *= fGrenadeHighArcSpeedMult.uValue.f;

    float fHeight = delta.z;
    float fDistance = sqrtf(delta.x * delta.x + delta.y * delta.y);
    float fAngle = FindAngleOfProjectile(fDistance, fHeight, afSpeed, apProjectile->GetGravity() * DAT_145ad87c0, false);
    return fDistance / (cosf(fAngle) * afSpeed);
}
}   // namespace f4m_1410afc50

// @f4 0x1410afde0
namespace f4m_1410afde0 {
// src: PC_PDB_2019 (BGSProjectileData, reduced). Flag and type bits from the PRJ record layout (modding community):
// bit 0 = hitscan; the projectile type sits in bits 16-22 (lobber = 0x20000, flamethrower = 0x80000).
struct BGSProjectileData
{
    bool IsHitscan() const { return (uiFlags & 1) != 0; }
    unsigned int GetType() const { return uiFlags & 0x7f0000; }
    bool IsLobber() const { return (uiFlags >> 17) & 1; }

    unsigned int uiFlags;   // 00
    float fGravity;         // 04
    float fSpeed;           // 08
    float fRange;           // 0c
};

class BGSProjectile
{
public:
    char unk00[0xc0];
    BGSProjectileData Data;  // c0
};

extern float DAT_142c48d60;
extern float DAT_145ad87c0;

class CombatUtilities
{
public:
    static float GetProjectileMaximumRange(BGSProjectile* apProjectile, float afProjectileSpeed);
};

// src: PC_PDB_2019 0x1410afde0
float CombatUtilities::GetProjectileMaximumRange(BGSProjectile* apProjectile, float afProjectileSpeed)
{
    float fRange = apProjectile->Data.fRange;
    if (!apProjectile->Data.IsHitscan() && apProjectile->Data.GetType() != 0x80000)
    {
        float fGravity;
        if (apProjectile->Data.IsLobber())
            fGravity = DAT_142c48d60;
        else
        {
            fGravity = apProjectile->Data.fGravity;
            if (fGravity <= 0.0f)
                return fRange;
        }
        fGravity *= DAT_145ad87c0;
        if (afProjectileSpeed == 0.0f)
            afProjectileSpeed = apProjectile->Data.fSpeed;
        return afProjectileSpeed * afProjectileSpeed / fGravity;
    }
    return fRange;
}
}   // namespace f4m_1410afde0
