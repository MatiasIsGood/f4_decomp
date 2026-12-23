// src/f4staging/f4blk_141c40000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c4a3b0
namespace f4m_141c4a3b0 {
struct NiFloatData // src: PDB 1.10.155
{
    char pad0[0x10];
    unsigned int m_uiNumKeys;  // 0x10
    void* m_pkKeys;            // 0x18
    int m_eType;               // 0x20
    unsigned char m_ucKeySize; // 0x24
};

struct NiKeyBasedInterpolator // src: PDB 1.10.155
{
    char pad0[0x10];
    float m_fLastTime; // 0x10
    char pad1[0x4];
};

struct BSTreadTransfInterpolator : NiKeyBasedInterpolator // src: PDB 1.10.155
{
    void* Links;                // 0x18
    unsigned int uiNumLinks;    // 0x20
    float fCurrLerp;            // 0x24
    float fDiffLerp;            // 0x28
    unsigned int uiLastLerpIdx; // 0x2c
    NiFloatData* spLerpData;    // 0x30
};

extern const float DAT_142c48d60;

float __fastcall FUN_141c2d1d0(float afTime, void* pkKeys, int eType, unsigned int numKeys, unsigned int* pLastIdx, unsigned char ucSize); // NiFloatKey::GenInterp  // src: PDB 1.10.155

// BSTreadTransfInterpolator::Update  // src: PC_PDB_2019 0x141c4a3b0
bool __fastcall FUN_141c4a3b0(BSTreadTransfInterpolator* thisPtr, float afTime, void* pTarget, void* pValue)
{
    NiFloatData* data = thisPtr->spLerpData;
    unsigned int numKeys = data->m_uiNumKeys;
    int eType = data->m_eType;
    unsigned char ucSize = data->m_ucKeySize;
    float currentTime = afTime;
    void* keys = data->m_pkKeys;

    if (numKeys != 0)
    {
        unsigned int lastIdx = thisPtr->uiLastLerpIdx;
        float interp = FUN_141c2d1d0(afTime, keys, eType, numKeys, &lastIdx, ucSize);
        bool wentBack = currentTime < thisPtr->m_fLastTime;
        thisPtr->uiLastLerpIdx = lastIdx;
        float result = interp;
        if (wentBack)
        {
            float curr = thisPtr->fCurrLerp;
            if (result < curr)
                thisPtr->fDiffLerp = (DAT_142c48d60 - curr) + result;
            else
                thisPtr->fDiffLerp = result - curr;
        }
        else
        {
            thisPtr->fDiffLerp = result - thisPtr->fCurrLerp;
        }
        thisPtr->fCurrLerp = result;
    }
    thisPtr->m_fLastTime = currentTime;
    return true;
}
}   // namespace f4m_141c4a3b0
