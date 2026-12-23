// src/f4staging/f4blk_1400f0000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1400fecc0
namespace f4m_1400fecc0 {
extern float DAT_1436d4d68;
extern float DAT_1436d4d50;
extern float DAT_1436d4d80;
extern float DAT_1436d4d98;
extern float DAT_1438c4e18;
extern float DAT_1438c4e1c;
extern float DAT_1438c4e20;
extern float DAT_1438c4e24;
extern float DAT_1438c4e28;
extern float DAT_1438c4e2c;
extern float DAT_1438c4e38;
extern float DAT_1438c4e40;
extern void* DAT_145aa4388;
extern void* DAT_1458d0a98;

class BGSGrassManager
{
public:
    void UpdateGrassRadius();
};

struct FadeOutMultiplierSource
{
    unsigned char pad00[0x78];
    float fadeOutMultiplier;
};

struct FadeOutMultiplierHolder
{
    unsigned char pad00[0xcc8];
    FadeOutMultiplierSource* source;
};

class TES
{
public:
    static void InitFadeOutMultipliers();
};

// src: PC_PDB_2019 0x1400fecc0
void TES::InitFadeOutMultipliers()
{
    FadeOutMultiplierHolder* holder = (FadeOutMultiplierHolder*)DAT_145aa4388;
    float fadeOut = DAT_1436d4d50;
    float distant = DAT_1436d4d68;
    DAT_1438c4e20 = distant;
    if (holder)
    {
        FadeOutMultiplierSource* source = holder->source;
        if (source)
        {
            float multiplier = source->fadeOutMultiplier;
            if (multiplier != 0.0f)
                fadeOut *= multiplier;
        }
    }
    float common = DAT_1436d4d80;
    DAT_1438c4e24 = fadeOut;
    DAT_1438c4e18 = common;
    DAT_1438c4e1c = common;
    DAT_1438c4e28 = common;
    DAT_1438c4e2c = common;
    DAT_1438c4e38 = common;
    DAT_1438c4e40 = DAT_1436d4d98;
    ((BGSGrassManager*)DAT_1458d0a98)->UpdateGrassRadius();
}
}   // namespace f4m_1400fecc0
