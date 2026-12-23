// src/f4staging/f4blk_140cc0000_6_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x140cc6ba0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140cc6ba0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// The range result a radio distance check fills in (RadioManager.cpp's RangeInfo; layout from its use, field names
// assumed).
struct RangeInfo
{
    NiPoint3 kReceiverPos;         // 0x00
    NiPoint3 kTransmitterPos;      // 0x0c
    char cData18[0x20 - 0x18];
    unsigned int uiReceiverData;   // 0x20
    unsigned int uiTransmitterData; // 0x24
    float fDistance;               // 0x28
    float fSignal;                 // 0x2c
    float fNextCheck;              // 0x30
    char cData34[0x3e - 0x34];
    bool bInRange;                 // 0x3e
};

extern float DAT_143789590;   // the weakest signal inside the outer radius

// Limits a value to a range.
inline float Clamp(float afValue, float afMin, float afMax)
{
    if (afValue > afMin)
    {
        if (afValue >= afMax)
            return afMax;
    }
    else
    {
        afValue = afMin;
    }
    return afValue;
}

// The captures of the lambda in RadioManager.cpp (all by reference), in order.
struct RangeResultWriter
{
    void FUN_140cc6ba0(float aDist, float aInnerRad, float aOuterRad, float aNextCheck) const;

    RangeInfo*& rpRangeInfo;                // 0x00
    const NiPoint3& rkReceiverPos;          // 0x08
    const NiPoint3& rkTransmitterPos;       // 0x10
    const unsigned int& ruiReceiverData;    // 0x18
    const unsigned int& ruiTransmitterData; // 0x20
    bool& rbFound;                          // 0x28
};

// Fills in the range result for a distance: the two positions, the distance, the signal (full inside the inner radius,
// fading to none at the outer one, and never below the minimum while inside the outer radius), when to check again, and
// whether the receiver is in range.
// src: PC_PDB_2019 0x140cc6ba0
void RangeResultWriter::FUN_140cc6ba0(float aDist, float aInnerRad, float aOuterRad, float aNextCheck) const
{
    float fSignal = (aDist - aOuterRad) / (aInnerRad - aOuterRad);
    rpRangeInfo->kReceiverPos = rkReceiverPos;
    rpRangeInfo->kTransmitterPos = rkTransmitterPos;
    rpRangeInfo->uiReceiverData = ruiReceiverData;
    rpRangeInfo->uiTransmitterData = ruiTransmitterData;
    rpRangeInfo->fDistance = aDist;
    fSignal = Clamp(fSignal, 0.0f, 1.0f);
    if (!(aDist > aOuterRad) && !(fSignal >= DAT_143789590))
        fSignal = DAT_143789590;
    rpRangeInfo->fSignal = fSignal;
    rpRangeInfo->fNextCheck = aNextCheck;
    rpRangeInfo->bInRange = aOuterRad >= aDist;
    rbFound = true;
}
}   // namespace f4m_140cc6ba0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
