// src/f4staging/f4blk_141d30000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <stdint.h>

// @f4 0x141d31b90
namespace f4m_141d31b90 {
namespace BSGraphics
{
// src: reasoned layout (the dynamic-resolution state of the render target manager, from 0xf88)
class RenderTargetManager
{
public:
    void FUN_141d31b90(const NiPoint3& arEye, const NiPoint3& arOldEye, const NiPoint3& arDirection,
                       const NiPoint3& arOldDirection);

    unsigned char ucRenderTargetData[0xf88];
    float fDynamicWidthRatio;          // 0xf88
    float fDynamicHeightRatio;         // 0xf8c
    float fLowestWidthRatio;           // 0xf90
    float fLowestHeightRatio;          // 0xf94
    float fRatioIncreasePerFrame;      // 0xf98
    float fRatioDecreasePerFrame;      // 0xf9c
    float fMotionTolerance;            // 0xfa0
    bool bIncreasing;                  // 0xfa4
    bool bUseLowest;                   // 0xfa5
    bool bIncreaseOnlyWhenMoving;      // 0xfa6
    bool bEnabled;                     // 0xfa7
    bool bResolutionScaled;            // 0xfa8
    unsigned int uiFramesBetweenIncrease;   // 0xfac
    unsigned int uiFrameCount;         // 0xfb0
    unsigned int uiForceFullResolution;     // 0xfb4
};
}

// src: reasoned (each component within the tolerance)
inline bool IsWithinTolerance(const NiPoint3& arA, const NiPoint3& arB, float afTolerance)
{
    return fabsf(arA.x - arB.x) < afTolerance && fabsf(arA.y - arB.y) < afTolerance &&
           fabsf(arA.z - arB.z) < afTolerance;
}

// src: reasoned (the game clears the low 14 mantissa bits of the ratio)
inline float QuantizeRatio(float afRatio)
{
    *reinterpret_cast<unsigned int*>(&afRatio) &= ~0x3fffu;
    return afRatio;
}

// src: reasoned name (no PDB name: steps the dynamic-resolution ratios by camera motion and a frame interval)
void BSGraphics::RenderTargetManager::FUN_141d31b90(const NiPoint3& arEye, const NiPoint3& arOldEye,
                                                    const NiPoint3& arDirection, const NiPoint3& arOldDirection)
{
    if (uiForceFullResolution) {
        fDynamicHeightRatio = 1.0f;
        fDynamicWidthRatio = 1.0f;
        bIncreasing = true;
    } else {
        bool bMoved = false;
        if (!IsWithinTolerance(arEye, arOldEye, fMotionTolerance) ||
            !IsWithinTolerance(arDirection, arOldDirection, fMotionTolerance * 0.05f))
            bMoved = true;
        if (!bUseLowest) {
            if (bIncreasing) {
                if (uiFrameCount >= uiFramesBetweenIncrease && (!bIncreaseOnlyWhenMoving || bMoved)) {
                    fDynamicHeightRatio = QuantizeRatio(fDynamicHeightRatio + fRatioIncreasePerFrame);
                    fDynamicWidthRatio = QuantizeRatio(fDynamicWidthRatio + fRatioIncreasePerFrame);
                    fDynamicHeightRatio = fDynamicHeightRatio > 1.0f ? 1.0f : fDynamicHeightRatio;
                    fDynamicWidthRatio = fDynamicWidthRatio > 1.0f ? 1.0f : fDynamicWidthRatio;
                    uiFrameCount = 0;
                } else {
                    ++uiFrameCount;
                }
            } else {
                fDynamicHeightRatio -= fRatioDecreasePerFrame;
                fDynamicWidthRatio -= fRatioDecreasePerFrame;
                fDynamicHeightRatio = QuantizeRatio(fDynamicHeightRatio < fLowestHeightRatio ? fLowestHeightRatio
                                                                                             : fDynamicHeightRatio);
                fDynamicWidthRatio = QuantizeRatio(fDynamicWidthRatio < fLowestWidthRatio ? fLowestWidthRatio
                                                                                          : fDynamicWidthRatio);
            }
        } else {
            fDynamicHeightRatio = QuantizeRatio(fLowestHeightRatio);
            fDynamicWidthRatio = QuantizeRatio(fLowestWidthRatio);
        }
    }
    bResolutionScaled = fDynamicHeightRatio != 1.0f || fDynamicWidthRatio != 1.0f;
}
}   // namespace f4m_141d31b90

// @f4 0x141d31df0
namespace f4m_141d31df0 {
void FUN_141d31df0(uint64_t arg1, uint64_t arg2, float arg3)
{
    const float value1 = *reinterpret_cast<const float*>(arg1 + 0xf8c);
    if (!(arg3 != value1)) {
        const float value91 = *reinterpret_cast<const float*>(arg1 + 0xf88);
        if (!(arg3 != value91)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0xfa8) = 0;
        } else {
            *reinterpret_cast<uint8_t*>(arg1 + 0xfa8) = 1;
        }
    } else {
        *reinterpret_cast<uint8_t*>(arg1 + 0xfa8) = 1;
    }
}
}   // namespace f4m_141d31df0
