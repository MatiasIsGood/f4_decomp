// src/f4staging/f4blk_140a20000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "NiPoint2.h"

// @f4 0x140a24010
namespace f4m_140a24010 {
// src: PDB 1.10.155
struct BSSceneGraph
{
    char pad_0000[0x15c];
    float fCurrentFOV;                      // 0x15c
};

// src: PDB 1.10.155
struct BGSEquipIndex
{
    unsigned int uiIndex;
};

// src: PC_PDB_2019 0x140a24010
class BSFixedStringCS : public BSFixedString
{
};

class BSGFxObject
{
public:
    void SetMemberFloat(const char* memberName, float value);

    char pad_0000[8];
};

class AimModel
{
public:
    void GetFireConeRadiusExtents(float& fMaxRadius, float& fMinRadius) const;
    float GetFireConeRadius() const;
};

// src: PC_PDB_2019 0x140a24010
class HUDCrosshair
{
public:
    void UpdateSpreadReticleRadius();

private:
    char pad_0000[0x100];
    BSGFxObject CrosshairBase_mc;               // 0x100
    char pad_0108[0x600 - 0x108];
    BSFixedStringCS CurrentReticleState;        // 0x600
    NiPoint2 TopLeft;                           // 0x608
    NiPoint2 BottomRight;                       // 0x610
    float fScreenWidth;                         // 0x618
    float fMinRadius;                           // 0x61c
    float fMaxRadius;                           // 0x620
    float fOldRadius;                           // 0x624
};

extern const float DAT_142c48d60;               // 1.0f
extern const char DAT_142d151c0[];              // "Standard"
extern const char DAT_142d151e8[];              // "requestedRadius"
extern float DAT_14375fe50;                     // RAD_TO_DEG
extern BGSEquipIndex DAT_1458e2998;             // BGSEquipIndex::DEFAULT
extern BSFixedStringCS DAT_145a60d00;           // the "Standard" reticle state name
extern unsigned DAT_145a60d08;                  // its initialization guard
extern BSSceneGraph* DAT_145aa4358;             // Main::spWorldRoot's scene graph
extern Actor* DAT_145aa4388;                    // the player
extern unsigned DAT_146541f68;                  // BSGraphics::gState.uiBackBufferWidth

extern AimModel* FUN_140e01600(Actor* pActor, BGSEquipIndex equipIndex);
extern void FUN_141b42740(BSFixedStringCS* pString, const char* pcName);
extern void FUN_142bc8740();

static inline float Lerp(float a, float b, float t)
{
    return a + (b - a) * t;
}

// src: PC_PDB_2019 0x140a24010
void HUDCrosshair::UpdateSpreadReticleRadius()
{
    if ((DAT_145a60d08 & 1) == 0)
    {
        DAT_145a60d08 |= 1;
        FUN_141b42740(&DAT_145a60d00, DAT_142d151c0);
        atexit(FUN_142bc8740);
    }

    if (this->CurrentReticleState.pData == DAT_145a60d00.pData)
    {
        float fDegreesPerPixel = (float)DAT_146541f68 / DAT_145aa4358->fCurrentFOV;

        float fminRadius = 0.0f;
        float fmaxRadius = 0.0f;

        AimModel* pAimModel = FUN_140e01600(DAT_145aa4388, DAT_1458e2998);

        if (!pAimModel)
            return;

        pAimModel->GetFireConeRadiusExtents(fmaxRadius, fminRadius);

        fmaxRadius = fmaxRadius * (DAT_14375fe50 * fDegreesPerPixel);
        fminRadius = fminRadius * (DAT_14375fe50 * fDegreesPerPixel);

        float fRadius = pAimModel->GetFireConeRadius() * (DAT_14375fe50 * fDegreesPerPixel);

        if (fRadius != this->fOldRadius)
        {
            float width = this->BottomRight.x - this->TopLeft.x;
            float k = DAT_142c48d60 / this->fScreenWidth;
            this->fMinRadius = Lerp(this->TopLeft.x, width, k * fminRadius);
            this->fMaxRadius = Lerp(this->TopLeft.x, width, k * fmaxRadius);
            float fRequestedRadius = Lerp(this->TopLeft.x, width, k * fRadius);

            if (fRequestedRadius > this->fMaxRadius)
                fRequestedRadius = this->fMaxRadius;
            else if (fRequestedRadius < this->fMinRadius)
                fRequestedRadius = this->fMinRadius;

            this->CrosshairBase_mc.SetMemberFloat(DAT_142d151e8, fRequestedRadius);

            this->fOldRadius = fRadius;
        }
    }
}
}   // namespace f4m_140a24010

// @f4 0x140a24200
namespace f4m_140a24200 {
class NiPoint2
{
public:
    float x;
    float y;
};

class HUDCrosshair
{
public:
    void SetExtents(float afMaxRadius, float afMinRadius);
    uint8_t unk000[0x608];
    NiPoint2 TopLeft;          // 608
    NiPoint2 BottomRight;      // 610
    float fScreenWidth;        // 618
    float fMinRadius;          // 61c
    float fMaxRadius;          // 620
};

inline float Lerp(float a, float b, float t) { return (b - a) * t + a; }

// src: PC_PDB_2019 0x140a24200
void HUDCrosshair::SetExtents(float afMaxRadius, float afMinRadius)
{
    float fMax = afMaxRadius / fScreenWidth;
    float fMin = afMinRadius / fScreenWidth;
    fMinRadius = Lerp(TopLeft.x, BottomRight.x - TopLeft.x, fMin);
    fMaxRadius = Lerp(TopLeft.x, BottomRight.x - TopLeft.x, fMax);
}
}   // namespace f4m_140a24200
