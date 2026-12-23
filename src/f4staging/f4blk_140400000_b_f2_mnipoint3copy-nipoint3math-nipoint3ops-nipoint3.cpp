// src/f4staging/f4blk_140400000_b_f2_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x14040b230
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14040b230 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern float DAT_14384e8b0;

struct NiColor {
    float r;
    float g;
    float b;
};

struct SplineGenerationParams {
    NiPoint3 kStart;            // 0x00
    NiPoint3 kEnd;              // 0x0C
    float fThickness;           // 0x18
    uint8_t pad1C[0x08];        // 0x1C
    float fSlack;               // 0x24
    float fWindSensibility;     // 0x28
    float fWindFlexibility;     // 0x2C
    bool bDetached;             // 0x30
    float fTileCount;           // 0x34
    NiColor kColor;             // 0x38
    uint16_t usNumTiles;        // 0x44
};

class ExtraDataList {
public:
    bool GetBendableSplineInfo(float* apThickness, float* apSlack, NiPoint3* apHalfExtent, bool* apDetached) const;
};

class TESBoundObject {
public:
    uint8_t pad00[0x1A];
    uint8_t ucFormType;         // 0x1A
    uint8_t pad1B[0x68 - 0x1B];
    float fTilesPerLength;      // 0x68
    uint16_t usNumTiles;        // 0x6C
    uint8_t ucFlags;            // 0x6E
    uint8_t pad6F;              // 0x6F
    NiColor kDefaultColor;      // 0x70
    float fWindFlexibility;     // 0x7C
    float fWindSensibility;     // 0x80
};

class TESObjectREFR {
public:
    void GetSplineGenerationParams(SplineGenerationParams& arParams) const;

    uint8_t pad00[0xE0];
    TESBoundObject* pObjectReference; // 0xE0
    uint8_t padE8[0x100 - 0xE8];
    ExtraDataList* pExtraList;        // 0x100
};

void TESObjectREFR::GetSplineGenerationParams(SplineGenerationParams& arParams) const {
    if (!pObjectReference || pObjectReference->ucFormType != 0x35) {
        return;
    }
    TESBoundObject* pBase = pObjectReference;

    NiPoint3 kHalfExtent;
    float fLength = 0.0f;
    pExtraList->GetBendableSplineInfo(&arParams.fThickness, &arParams.fSlack, &kHalfExtent, &arParams.bDetached);

    if ((pBase->ucFlags & 1) > 0) {
        float fHalfLen = kHalfExtent.Length() * 2.0f;
        if (fHalfLen > 0.0f) {
            float fA = (DAT_14384e8b0 * fHalfLen * arParams.fSlack) / (fHalfLen * fHalfLen);
            for (float fX = 0.0f; fX <= fHalfLen; fX += 0.1f) {
                float fY0 = fA * fX * fX;
                float fNextX = fX + 0.1f;
                float fY1 = fA * fNextX * fNextX;
                float fDY = fY1 - fY0;
                fLength += sqrtf(fDY * fDY + 0.1f * 0.1f);
            }
        }
        fLength *= 2.0f;
    }

    arParams.kColor = pBase->kDefaultColor;
    arParams.fTileCount = ((pBase->ucFlags & 1) != 0) ? (fLength * pBase->fTilesPerLength) : pBase->fTilesPerLength;
    arParams.usNumTiles = pBase->usNumTiles;
    arParams.fWindSensibility = pBase->fWindSensibility;
    arParams.fWindFlexibility = pBase->fWindFlexibility;
    arParams.kStart = -kHalfExtent;
    arParams.kEnd = kHalfExtent;
}
}   // namespace f4m_14040b230
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
