// src/f4staging/f4blk_140630000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14063bb20
namespace f4m_14063bb20 {
// src: PC_PDB_2019 0x14063bb20
// TESHavokUtilities::ScaleGameplayImpulseForce

class TESHavokUtilities
{
public:
    static float ScaleGameplayImpulseForce(float afBaseForce, unsigned int auiFilter,
                                           float afBodyMass, bool abUseMinMass);
};

extern const float DAT_14372bef8;
extern const float DAT_14372bf10;
extern const float DAT_14372bf28;
extern const float DAT_14372bf70;
extern const float DAT_14372bf40;
extern const float DAT_14372bf58;
extern const float DAT_14372bee0;

float TESHavokUtilities::ScaleGameplayImpulseForce(float afBaseForce, unsigned int auiFilter,
                                                   float afBodyMass, bool abUseMinMass)
{
    float fFactor;
    int iFilter = auiFilter & 0x7F;
    switch (iFilter)
    {
    case 14:
        fFactor = DAT_14372bef8;
        break;
    case 8:
    case 32:
    case 33:
        fFactor = DAT_14372bf10;
        break;
    case 10:
        fFactor = DAT_14372bf28;
        break;
    case 20:
        fFactor = DAT_14372bf70;
        break;
    default:
        fFactor = DAT_14372bf40;
        break;
    }

    if (abUseMinMass && afBodyMass < DAT_14372bf58)
        fFactor *= afBodyMass / DAT_14372bf58;

    return DAT_14372bee0 * fFactor * afBaseForce;
}
}   // namespace f4m_14063bb20

// @f4 0x14063bd50
namespace f4m_14063bd50 {
extern float DAT_143727f08;
extern float DAT_143727f20;
extern float DAT_143727f38;
extern float DAT_143727f50;
extern float DAT_143727f68;
extern float DAT_143727f80;
extern float DAT_143727f98;
extern float DAT_143727fb0;
extern float DAT_143727fc8;

float FUN_14063bd50(float value, float factor)
{
    float multiplier;
    if (value < DAT_143727f08)
        multiplier = 0.0f;
    else if (value < DAT_143727f20)
        multiplier = DAT_143727f50;
    else if (value < DAT_143727f38)
        multiplier = DAT_143727f68;
    else
        multiplier = DAT_143727f80;

    float result = 0.0f;
    if (factor > DAT_143727fc8)
        result = DAT_143727fb0 * factor + DAT_143727f98;
    return result * multiplier;
}
}   // namespace f4m_14063bd50
