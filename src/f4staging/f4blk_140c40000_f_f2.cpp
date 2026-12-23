// src/f4staging/f4blk_140c40000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140c4f2c0
namespace f4m_140c4f2c0 {
// addr: 0x140c4f2c0
// src: reasoned, PC_PDB_2019 0x140c4f2c0
// ActiveEffect::IsExpired, tells whether the effect has run past its duration


extern float DAT_14372e180;

struct EffectSetting_140c4f2c0
{
    char pad00[0x70];
    unsigned int uiFlags;       // 0x70
    char pad74[0x7c];
    int iCastingType;           // 0xf0
};

struct EffectItem_140c4f2c0
{
    char pad00[0x10];
    EffectSetting_140c4f2c0* pEffectSetting;    // 0x10
};

class ActiveEffect_140c4f2c0
{
public:
    char pad00[0x50];
    EffectItem_140c4f2c0* pEffect;  // 0x50
    char pad58[0x20];
    float fElapsed;             // 0x78
    float fDuration;            // 0x7c
    float fMagnitude;           // 0x80
    unsigned int uiFlags;       // 0x84

    static bool IsBitSet(const unsigned int& auiValue, unsigned int auiBit)
    {
        return ((auiValue >> auiBit) & 1) != 0;
    }

    int FUN_140c4f2c0();
};

int ActiveEffect_140c4f2c0::FUN_140c4f2c0()
{
    EffectSetting_140c4f2c0* pSetting = pEffect->pEffectSetting;
    if (pSetting->iCastingType == 2 && !IsBitSet(uiFlags, 13) && fDuration == 0.0f)
    {
        return fElapsed >= DAT_14372e180;
    }
    if (IsBitSet(uiFlags, 14) || IsBitSet(uiFlags, 8))
    {
        return 0;
    }
    if (IsBitSet(pSetting->uiFlags, 9) || fElapsed >= fDuration)
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_140c4f2c0
