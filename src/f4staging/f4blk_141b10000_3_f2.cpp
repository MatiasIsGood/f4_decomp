// src/f4staging/f4blk_141b10000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141b138d0
namespace f4m_141b138d0 {
extern float DAT_1438457d0;     // global time multiplier

class BSTimer
{
public:
    void Update(unsigned int auiTime);

    int64_t iHighPrecisionInitTime;     // 0x00
    float fClamp;                       // 0x08
    float fClampRemainder;              // 0x0c
    float fDelta;                       // 0x10
    float fRealTimeDelta;               // 0x14
    uint64_t uiLastTime;                // 0x18
    uint64_t uiFirstTime;               // 0x20
    uint64_t uiDisabledLastTime;        // 0x28
    uint64_t uiDisabledFirstTime;       // 0x30
    unsigned int uiDisableCounter;      // 0x38
    bool bUseGlobalTimeMultiplierTarget;// 0x3c
};

// src: PC_PDB_2019 0x141b138d0
void BSTimer::Update(unsigned int auiTime)
{
    uint64_t uiCurrentTime = auiTime - uiFirstTime;
    if (uiDisableCounter == 0)
    {
    if (fClamp != 0.0f)
    {
        float fTime = fClamp + fClampRemainder;
        unsigned int uiMS = (unsigned int)(int64_t)fTime;
        fDelta = fClamp * 0.001f;
        fClampRemainder = fTime - (float)uiMS;
        uiCurrentTime = uiLastTime + uiMS;
    }
    else
    {
        uint64_t uiDiff = uiCurrentTime - uiLastTime;
        if (uiDiff > 0xa6)
            uiDiff = 0xa6;
        else if (uiDiff < 8)
            uiDiff = 8;
        fDelta = (float)uiDiff * 0.001f;
    }
    uiLastTime = uiCurrentTime;
    fRealTimeDelta = fDelta;
    fDelta = fDelta * DAT_1438457d0;
    }
    else
    {
        fDelta = 0.0f;
        fRealTimeDelta = 0.0f;
    }
}
}   // namespace f4m_141b138d0

// @f4 0x141b139a0
namespace f4m_141b139a0 {
struct Timer_141b139a0
{
    char pad00[0x10];
    float scale;                // 0x10
    char pad14[0x3c - 0x14];
    uint8_t active;             // 0x3c

    void FUN_141b139a0(float newRate, bool rescale);
};

extern float DAT_1438457d0;     // current rate
extern float DAT_1438457d4;     // requested rate

void Timer_141b139a0::FUN_141b139a0(float newRate, bool rescale)
{
    if (active)
    {
        DAT_1438457d4 = newRate;
        if (rescale)
        {
            float current = DAT_1438457d0;
            float ratio = current > 0.0f ? newRate / current : 0.0f;
            scale = ratio * scale;
            DAT_1438457d0 = DAT_1438457d4;
        }
    }
    else
    {
        DAT_1438457d4 = newRate;
        float current = DAT_1438457d0;
        if (newRate != current)
        {
            scale = scale / current;
            DAT_1438457d0 = newRate;
            scale = newRate * scale;
        }
    }
}
}   // namespace f4m_141b139a0

// @f4 0x141b13a20
namespace f4m_141b13a20 {
extern float DAT_1438457d0; // Current global time multiplier.
extern float DAT_1438457d4; // Target global time multiplier.

class BSTimer
{
public:
    static void UpdateGlobalTimeMultiplier();
};

// src: PC_PDB_2019 0x141b13a20
void BSTimer::UpdateGlobalTimeMultiplier()
{
    float current = DAT_1438457d0;
    const float target = DAT_1438457d4;
    if (current != target) {
        const float scaledStep = current * 0.02f;
        const float step = scaledStep < 0.02f ? 0.02f : scaledStep;
        if (current < target) {
            current += step;
            if (current < target) {
                DAT_1438457d0 = current;
            } else {
                DAT_1438457d0 = target;
            }
        } else {
            current -= step;
            if (current > target) {
                DAT_1438457d0 = current;
            } else {
                DAT_1438457d0 = target;
            }
        }
    }
}
}   // namespace f4m_141b13a20
