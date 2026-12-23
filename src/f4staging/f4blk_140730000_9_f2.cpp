// src/f4staging/f4blk_140730000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1407392b0
namespace f4m_1407392b0 {
extern const float DAT_142c48d60;
extern const float DAT_143743cc0;
extern const float DAT_143743cf0;
extern const float DAT_143743d08;

struct FadeTarget;
void FUN_14281cc70(FadeTarget* target, float value);
void FUN_142888af0(float a, float b);

struct FadeController {
    void FUN_1407392b0(float value, bool force);

    uint8_t unk00[0x10];
    float fadeEnd;
    uint8_t unk14[0xc];
    float fadeStart;
    uint8_t unk24[0xc];
    FadeTarget* target;
    float current;
};

// Sets the fade amount (clamped to 0..1).
void FadeController::FUN_1407392b0(float value, bool force) {
    if (value > DAT_142c48d60) {
        value = DAT_142c48d60;
    } else if (!(value >= 0.0f)) {
        value = 0.0f;
    }
    if (force || value < current) {
        current = value;
        FUN_14281cc70(target, value);
    }
    FUN_142888af0(DAT_143743cf0, DAT_143743d08);
    if (force) {
        fadeEnd = DAT_143743cc0 + fadeStart;
    }
}
}   // namespace f4m_1407392b0

// @f4 0x140739330
namespace f4m_140739330 {
extern "C" void FUN_14281cc70(void* self);
extern "C" void FUN_142888af0(float a, float b);
extern "C" float DAT_142c48d60;
extern "C" float DAT_143743d08;
extern "C" float DAT_143743cf0;
extern "C" float DAT_143743cc0;

struct Cls_140739330 {
    uint8_t unk00[0x10];
    float unk10;
    uint8_t unk14[0xc];
    float unk20;
    uint8_t unk24[0xc];
    void* unk30;
    float unk38;
};

extern "C" void FUN_140739330(Cls_140739330* self, float xmm1)
{
    float v = xmm1 + self->unk38;
    float one = DAT_142c48d60;
    if (v > one) {
        v = one;
    } else if (v < 0.0f) {
        v = 0.0f;
    }
    self->unk38 = v;
    FUN_14281cc70(self->unk30);
    FUN_142888af0(DAT_143743cf0, DAT_143743d08);
    self->unk10 = DAT_143743cc0 + self->unk20;
}
}   // namespace f4m_140739330

// @f4 0x140739410
namespace f4m_140739410 {
extern const float DAT_142c48d60;
extern unsigned char DAT_143743c90[];
extern unsigned __int64 DAT_143743cb0;
extern float DAT_143743cd8;
extern float DAT_143743cf0;
extern float DAT_143743d08;

extern char FUN_14072e620(void* pEffect, float fDelta);
extern void FUN_142888af0(float fFalloff, float fScale);
extern void FUN_141b10830(unsigned int* pCRC, unsigned __int64 key, int iZero);
extern void FUN_14281cc70(void* pWeapon, float fAmount);
extern void FUN_140739580(unsigned char* pTable, unsigned __int64 pData, unsigned int uCRC, void** ppKey, void* pFunctor);

struct NiObjectBase {
    void* pVftable;
    unsigned int nRefCount;
    unsigned int nReserved;
};

struct BSTempEffect {
    NiObjectBase base;
    float fLifetime;          // 0x10
    void* pCell;              // 0x18
    float fAge;               // 0x20
    bool bInitialized;        // 0x24
    unsigned char pad1[3];
    unsigned int uiEffectID;  // 0x28
    unsigned int pad2;        // 0x2c
};

struct BSTempEffectWeaponBlood : BSTempEffect {
    void* spWeapon;        // 0x30
    float fBloodAmount;    // 0x38
};

// BSTempEffectWeaponBlood::Update  // src: PDB 1.10.155
char FUN_140739410(BSTempEffectWeaponBlood* pThis, float fDelta)
{
    char bResult = FUN_14072e620(pThis, fDelta);
    FUN_142888af0(DAT_143743cf0, DAT_143743d08);

    if (!bResult) {
        float fDiff = pThis->fAge - pThis->fLifetime;
        float fFade = DAT_143743cd8;
        if (fDiff <= fFade) {
            float fAlpha = (fFade - fDiff) / fFade;
            float fBound = DAT_142c48d60;
            if (fAlpha > fBound || (fBound = 0.0f, fAlpha < fBound))
                fAlpha = fBound;

            if (fAlpha < pThis->fBloodAmount) {
                void* pWeapon = pThis->spWeapon;
                pThis->fBloodAmount = fAlpha;
                FUN_14281cc70(pWeapon, fAlpha);
            }

            FUN_142888af0(DAT_143743cf0, DAT_143743d08);
            return 1;
        }

        void* arKey = pThis->spWeapon;
        unsigned int aiCRC;
        FUN_141b10830(&aiCRC, (unsigned __int64)arKey, 0);

        char arFunctor;
        FUN_140739580(DAT_143743c90, DAT_143743cb0, aiCRC, &arKey, &arFunctor);
    }

    return bResult;
}
}   // namespace f4m_140739410
