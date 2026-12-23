// src/f4staging/f4blk_141240000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x141241570
namespace f4m_141241570 {
struct CombatRange
{
    float fMinRange;
    float fMaxRange;
};

struct CombatInventory
{
    char pad_000[0x1B0];
    float fMaxRange;
    char pad_1B4[0x28];
    float fDetectionRange;
};

struct CombatController
{
    char pad_000[0x50];
    CombatInventory* pCombatInventory;
};

struct Actor
{
    char pad_000[0x328];
    CombatController* pCombatController;
};

struct CombatAIFormulas
{
    static void CalcOptimalRanges(Actor* apActor, const NiPoint3& arTargetLocation, CombatRange& arOptimalRange);
};

extern "C" {
    extern float DAT_14371eb18;
    extern float DAT_14371eb30;
    extern float DAT_14371eb48;
    extern float DAT_14371eb60;
    extern float DAT_14371eb78;
    extern float DAT_14371eb90;
    extern float DAT_14371eba8;
    extern float DAT_14371ebc0;
    extern const float DAT_142c48d68;

    void FUN_1412416b0(Actor* apActor, const NiPoint3& arTargetLocation, CombatRange& arOptimalRange);
    float FUN_14123b730(Actor* apActor);
    float FUN_14123ba90(float a, float b, float c, float d);
}

// src: PC_PDB_2019 0x141241570
void CombatAIFormulas::CalcOptimalRanges(Actor* apActor, const NiPoint3& arTargetLocation, CombatRange& arOptimalRange)
{
    FUN_1412416b0(apActor, arTargetLocation, arOptimalRange);
    float rangeDifference = arOptimalRange.fMaxRange - arOptimalRange.fMinRange;
    float offensiveMultOffset = FUN_14123b730(apActor);
    float minRangeOffsetMult = FUN_14123ba90(offensiveMultOffset, DAT_14371eb18, DAT_14371eb30, DAT_14371eb48);
    float maxRangeOffsetMult = FUN_14123ba90(offensiveMultOffset, DAT_14371eb60, DAT_14371eb78, DAT_14371eb90);
    float maxRangeOffsetMin = DAT_14371ebc0;
    float minRange = arOptimalRange.fMinRange;
    float maxRange = arOptimalRange.fMaxRange;
    float maxRangeOffset = maxRangeOffsetMult * rangeDifference;
    if (maxRangeOffset > maxRangeOffsetMin)
    {
    }
    else
        maxRangeOffset = maxRangeOffsetMin;
    float adjustedMaxRange = maxRange - maxRangeOffset;
    if (adjustedMaxRange > minRange)
    {
    }
    else
        adjustedMaxRange = minRange;
    arOptimalRange.fMaxRange = adjustedMaxRange;
    float minRangeOffsetMin = DAT_14371eba8;
    float minRangeOffset = minRangeOffsetMult * rangeDifference;
    if (minRangeOffset > minRangeOffsetMin)
    {
    }
    else
        minRangeOffset = minRangeOffsetMin;
    float adjustedMinRange = minRangeOffset + minRange;
    if (adjustedMinRange >= adjustedMaxRange)
        adjustedMinRange = adjustedMaxRange;
    arOptimalRange.fMinRange = adjustedMinRange;

    CombatController* pCombatController = apActor->pCombatController;
    float inventoryMaxRange;
    if (pCombatController != nullptr)
    {
        CombatInventory* pCombatInventory = pCombatController->pCombatInventory;
        float detectionRange = pCombatInventory->fDetectionRange;
        inventoryMaxRange = pCombatInventory->fMaxRange;
        if (inventoryMaxRange >= detectionRange)
            inventoryMaxRange = detectionRange;
    }
    else
    {
        inventoryMaxRange = DAT_142c48d68;
    }
    if (adjustedMaxRange >= inventoryMaxRange)
        adjustedMaxRange = inventoryMaxRange;
    arOptimalRange.fMaxRange = adjustedMaxRange;
    if (adjustedMinRange < adjustedMaxRange)
        arOptimalRange.fMinRange = adjustedMinRange;
    else
        arOptimalRange.fMinRange = adjustedMaxRange;
}
}   // namespace f4m_141241570

// @f4 0x1412416b0
namespace f4m_1412416b0 {
extern float DAT_14371ebd8;
extern float DAT_14371ebf0;
extern float DAT_14371ec08;
extern float DAT_14371ec20;
extern float DAT_14371ec38;
extern float DAT_14371ec50;
extern float DAT_14371ec68;
extern float DAT_14371ec80;
extern float DAT_14371ec98;
extern float DAT_14371ecb0;

float FUN_14123ba90(float value, float a, float b, float c);

struct Unknown1412416b0Point {
    float x;
    float y;
    float z;
};

struct Unknown1412416b0Range {
    float low;
    float high;
};

struct Unknown1412416b0Data {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    float unk1B0;
    float unk1B4;
    float unk1B8;
    float unk1BC;
    float unk1C0;
    uint32_t unk1C4;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint32_t unk1D8;
    float unk1DC;
};

struct Unknown1412416b0Holder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Unknown1412416b0Data* unk50;
};

inline float Unknown1412416b0Max(float a, float b)
{
    return a > b ? a : b;
}

inline float Unknown1412416b0Min(float a, float b)
{
    return a < b ? a : b;
}

class Unknown1412416b0 {
public:
    float FUN_14123b730();

    float GetLimit() const
    {
        if (unk328) {
            Unknown1412416b0Data* data = unk328->unk50;
            return Unknown1412416b0Min(data->unk1B0, data->unk1DC);
        }
        return FLT_MAX;
    }

    void FUN_1412416b0(const Unknown1412416b0Point* point, Unknown1412416b0Range* range);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    float unkD8;
    uint32_t unkDC;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    Unknown1412416b0Holder* unk328;
};

// Works out the height range from the holder's data and the point's height, then clamps it to the limit.
void Unknown1412416b0::FUN_1412416b0(const Unknown1412416b0Point* point, Unknown1412416b0Range* range)
{
    if (unk328) {
        Unknown1412416b0Data* data = unk328->unk50;
        float low = FUN_14123ba90(FUN_14123b730(), DAT_14371ebd8, DAT_14371ebf0, DAT_14371ec08);
        low = Unknown1412416b0Max(low, Unknown1412416b0Max(DAT_14371ec20 + data->unk1BC, data->unk1C0));
        float top = Unknown1412416b0Max(data->unk1B0 - DAT_14371ecb0, data->unk1C0);
        low = Unknown1412416b0Max(low, (point->z - unkD8) * DAT_14371ec98);
        low = Unknown1412416b0Min(low, top);
        float high = Unknown1412416b0Min(DAT_14371ec50 + data->unk1B8, DAT_14371ec80);
        range->high = high;
        float value = Unknown1412416b0Max(data->unk1B4 - DAT_14371ec38 - low, 0.0f) * DAT_14371ec68 + low;
        value = Unknown1412416b0Min(value, high);
        range->low = value;
        high = Unknown1412416b0Min(high, GetLimit());
        range->high = high;
        range->low = Unknown1412416b0Min(value, high);
    }
}
}   // namespace f4m_1412416b0
