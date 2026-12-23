// src/f4staging/f4blk_140290000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <stdint.h>

// @f4 0x1402944a0
namespace f4m_1402944a0 {
class TESRegionObject
{
public:
    struct REGION_OBJECT_DATA_OLD
    {
        unsigned char cDensity;              // 0x00
        unsigned char cCluster;              // 0x01
        unsigned char cMinSlopeDegrees;      // 0x02
        unsigned char cMaxSlopeDegrees;      // 0x03
        unsigned short sParentRadius;        // 0x04
        unsigned short sGenerateNearRadius;  // 0x06
        unsigned short sDistanceFromWaterLevel; // 0x08
        int eUnderwater;                     // 0x0c
    };

    struct REGION_OBJECT_DATA
    {
        float fDensity;                      // 0x00
        unsigned char cCluster;              // 0x04
        unsigned char cMinSlopeDegrees;      // 0x05
        unsigned char cMaxSlopeDegrees;      // 0x06
        unsigned char cObjectFlags;          // 0x07
        unsigned short sParentRadius;        // 0x08
        unsigned short sGenerateNearRadius;  // 0x0a
        float fMinimumZ;                     // 0x0c
        float fMaximumZ;                     // 0x10
        float fSinkBase;                     // 0x14
        float fSinkVariance;                 // 0x18
        float fScaleVariance;                // 0x1c
        short sXAngleVariance;               // 0x20
        short sYAngleVariance;               // 0x22
        short sZAngleVariance;               // 0x24
        unsigned int dVertexColor;           // 0x28
    };

    // src: PC_PDB_2019 0x1402944a0
    static void ConvertOldToNew(REGION_OBJECT_DATA_OLD& aOld, REGION_OBJECT_DATA& aNew);
};

void TESRegionObject::ConvertOldToNew(TESRegionObject::REGION_OBJECT_DATA_OLD& aOld, TESRegionObject::REGION_OBJECT_DATA& aNew)
{
    aNew.fDensity = static_cast<float>(aOld.cDensity);
    aNew.cCluster = aOld.cCluster;
    aNew.cMinSlopeDegrees = aOld.cMinSlopeDegrees;
    aNew.cMaxSlopeDegrees = aOld.cMaxSlopeDegrees;
    aNew.sParentRadius = aOld.sParentRadius;
    aNew.sGenerateNearRadius = aOld.sGenerateNearRadius;

    const float fDistance = fabsf(static_cast<float>(aOld.sDistanceFromWaterLevel));
    const float fNegDistance = -fDistance;

    switch (aOld.eUnderwater)
    {
    case 0:
        aNew.fMinimumZ = fDistance;
        aNew.fMaximumZ = 200000.0F;
        break;
    case 1:
        aNew.fMinimumZ = 0.0F;
        aNew.fMaximumZ = fDistance;
        break;
    case 2:
        aNew.fMinimumZ = -200000.0F;
        aNew.fMaximumZ = fNegDistance;
        break;
    case 3:
        aNew.fMinimumZ = fNegDistance;
        aNew.fMaximumZ = 0.0F;
        break;
    case 4:
        break;
    case 5:
        aNew.fMinimumZ = fNegDistance;
        aNew.fMaximumZ = fDistance;
        break;
    case 6:
        aNew.fMinimumZ = -200000.0F;
        aNew.fMaximumZ = fDistance;
        break;
    case 7:
        aNew.fMinimumZ = fNegDistance;
        aNew.fMaximumZ = 200000.0F;
        break;
    default:
        aNew.fMinimumZ = 0.0F;
        aNew.fMaximumZ = 200000.0F;
        break;
    }
}

}   // namespace f4m_1402944a0

// @f4 0x140294d00
namespace f4m_140294d00 {
extern "C" float DAT_142c4b7a8;
extern "C" void FUN_140295140(void* self);

extern "C" bool FUN_140294d00(void* self, float value)
{
    if (!(value < 0.0f) && !(value > DAT_142c4b7a8) && value != *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 0x10)) {
        *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 0x10) = value;
        FUN_140295140(self);
        return true;
    }
    return false;
}
}   // namespace f4m_140294d00

// @f4 0x140294f10
namespace f4m_140294f10 {
uint64_t FUN_140295140();

uint8_t FUN_140294f10(uint64_t arg1, float arg2)
{
    const float value41 = *reinterpret_cast<const float*>(arg1 + 0x1c);
    if (!(arg2 == value41)) {
        const float value101 = *reinterpret_cast<const float*>(arg1 + 0x20);
        if (!(arg2 > value101)) {
            *reinterpret_cast<float*>(arg1 + 0x1c) = arg2;
            FUN_140295140();
            return 1;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}
}   // namespace f4m_140294f10

// @f4 0x140294f40
namespace f4m_140294f40 {
uint64_t FUN_140295140();

uint8_t FUN_140294f40(uint64_t arg1, float arg2)
{
    const float value41 = *reinterpret_cast<const float*>(arg1 + 0x20);
    if (!(arg2 == value41)) {
        const float value101 = *reinterpret_cast<const float*>(arg1 + 0x1c);
        if (!(arg2 < value101)) {
            *reinterpret_cast<float*>(arg1 + 0x20) = arg2;
            FUN_140295140();
            return 1;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}
}   // namespace f4m_140294f40
