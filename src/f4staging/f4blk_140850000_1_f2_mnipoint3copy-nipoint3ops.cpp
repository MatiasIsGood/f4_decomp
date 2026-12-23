// src/f4staging/f4blk_140850000_1_f2_mnipoint3copy-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1408517b0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_1408517b0 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

float FUN_14010d960(NiPoint3* apPoint) throw();         // NiPoint3::UnitizeGetLength
float FUN_141b8f780(const NiPoint3* apPoint) throw();   // NiPoint3::GetZAngleFromVector
// Tuning constants of the charge search (their names are not in the symbol map).
extern const float DAT_14371fb08;   // 180: the default search angle
extern const float DAT_14371fb20;   // 384: the extra distance before a charge is searched
extern const float DAT_14371fad8;   // 384: the distance mapped to the smallest angle
extern const float DAT_14371faf0;   // 1024: the distance mapped to the largest angle
extern const float DAT_14371faa8;   // 10: the smallest angle
extern const float DAT_14371fac0;   // 30: the largest angle

float MapRangeClamped(float afValue, float afInMin, float afInMax, float afOutMin, float afOutMax);

// src: PC_PDB_2019 (CombatChargingSearchData; the member names past the points are reasoned)
class CombatChargingSearchData
{
public:
    void Setup(const NiPoint3& arStart, const NiPoint3& arEnd);

    char cData00[0x10];
    NiPoint3 kStart;            // 0x10
    NiPoint3 kEnd;              // 0x1C
    NiPoint3 kDirection;        // 0x28
    char cData34[0x0C];
    float fHeading;             // 0x40
    float fSearchAngle;         // 0x44
    float fSearchTime;          // 0x48
    float fDistance;            // 0x4C
    float fMinDistance;         // 0x50
    float fMinChargeDistance;   // 0x54
};

// src: PC_PDB_2019 0x1408517b0
void CombatChargingSearchData::Setup(const NiPoint3& arStart, const NiPoint3& arEnd)
{
    kStart = arStart;
    kEnd = arEnd;
    kDirection = kStart - kEnd;
    fDistance = FUN_14010d960(&kDirection);
    fHeading = FUN_141b8f780(&kDirection);
    fSearchAngle = DAT_14371fb08;
    fSearchTime = 0.0f;
    if (fDistance > fMinChargeDistance + DAT_14371fb20)
    {
        fMinDistance = fMinDistance < fDistance ? fMinDistance : fDistance;
        fSearchAngle = MapRangeClamped(fDistance, DAT_14371fad8, DAT_14371faf0, DAT_14371faa8, DAT_14371fac0);
    }
}
}   // namespace f4m_1408517b0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
