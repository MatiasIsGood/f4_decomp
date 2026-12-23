// src/f4staging/f4blk_1416f0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "BSTArray_inst.h"

// @f4 0x1416f0340
namespace f4m_1416f0340 {
namespace AnimationSpeedInformationTypes
{
    struct RequestedSpeed
    {
        float fRequestedSpeed;
    };

    struct GraphSpeedInput
    {
        float fGraphSpeedInput;
    };

    enum class GraphSpeedInputResponse
    {
        eNone = 0
    };

    struct AnimationStateAdjustment;
}

struct BSTObjectArenaScrapAlloc
{
    unsigned char pad00[8];
};

template <class T, class A, unsigned int N>
struct BSTObjectArena : BSTObjectArenaScrapAlloc
{
    void* pHead;
    void** ppTail;
    void* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

typedef BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> AdjustmentArena;

struct AnimationSpeedContour
{
    unsigned char pad00[0x58];
};

extern float DAT_142c48d68;
extern float DAT_142dc1710;
extern float DAT_142c48f30;
extern float DAT_142c54428;

extern "C" float FUN_1416eb620(const AnimationSpeedContour* contour,
    const AnimationSpeedInformationTypes::RequestedSpeed* request,
    float direction, const AdjustmentArena* arena);

extern "C" AnimationSpeedInformationTypes::GraphSpeedInputResponse FUN_1416eb7d0(
    const AnimationSpeedContour* contour,
    const AnimationSpeedInformationTypes::RequestedSpeed* request,
    float direction, const AdjustmentArena* arena,
    AnimationSpeedInformationTypes::GraphSpeedInput* graphInput,
    AdjustmentArena* stateAdjustment);

struct CollectionAnimationSpeedContour : AnimationSpeedContour
{
    BSTArray<AnimationSpeedContour*, BSTArrayHeapAllocator> ContourA;
    bool bDirectionCollection;

    AnimationSpeedInformationTypes::GraphSpeedInputResponse GetGraphSpeedForRequestedSpeedAndDirectionForSpeedContourHelper(
        const AnimationSpeedInformationTypes::RequestedSpeed& arRequestedSpeedC,
        float afDirectionC,
        const AdjustmentArena& arLastStateAdjustementMadeAC,
        AnimationSpeedInformationTypes::GraphSpeedInput& arGraphSpeedInput,
        AdjustmentArena& arStateAdjustementToMakeA) const;
};

// src: PC_PDB_2019 0x1416f0340
AnimationSpeedInformationTypes::GraphSpeedInputResponse CollectionAnimationSpeedContour::GetGraphSpeedForRequestedSpeedAndDirectionForSpeedContourHelper(
    const AnimationSpeedInformationTypes::RequestedSpeed& arRequestedSpeedC,
    float afDirectionC,
    const AdjustmentArena& arLastStateAdjustementMadeAC,
    AnimationSpeedInformationTypes::GraphSpeedInput& arGraphSpeedInput,
    AdjustmentArena& arStateAdjustementToMakeA) const
{
    AnimationSpeedInformationTypes::GraphSpeedInputResponse response = AnimationSpeedInformationTypes::GraphSpeedInputResponse::eNone;
    int chosen = -1;
    int fallback = -1;
    unsigned int index = 0;
    bool negativeFound = false;
    float bestDelta = DAT_142c48d68;

    if (ContourA.size > 0)
    {
        float lowThreshold = -1.5f;
        float zero = 0.0f;

        do
        {
            if (chosen != -1 || negativeFound)
                break;

            unsigned int contourIndex = index;
            AnimationSpeedContour* contour = ((AnimationSpeedContour**)ContourA.data)[contourIndex];
            if (contour)
            {
                float delta = FUN_1416eb620(contour, &arRequestedSpeedC, afDirectionC, &arLastStateAdjustementMadeAC);
                float absDelta = fabsf(delta);

                if (absDelta <= DAT_142c54428)
                {
                    chosen = (int)index;
                }
                else if (delta < zero && index == 0)
                {
                    chosen = -1;
                    if (delta >= lowThreshold)
                        chosen = 0;
                    negativeFound = true;
                }
                else if (absDelta < bestDelta)
                {
                    bestDelta = absDelta;
                    fallback = (int)index;
                }
            }
        } while (++index < ContourA.size);
    }

    if (chosen == -1 && fallback != -1)
        chosen = fallback;

    if ((unsigned int)chosen < ContourA.size)
    {
        AnimationSpeedContour* contour = ((AnimationSpeedContour**)ContourA.data)[(unsigned int)chosen];
        if (contour)
            response = FUN_1416eb7d0(contour, &arRequestedSpeedC, afDirectionC, &arLastStateAdjustementMadeAC, &arGraphSpeedInput, &arStateAdjustementToMakeA);
    }

    return response;
}
}   // namespace f4m_1416f0340

// @f4 0x1416f0bf0
namespace f4m_1416f0bf0 {
extern float DAT_145b0354c;

bool FUN_1416f0bf0(float* a, float* b)
{
    float d = *a - *b;
    if (d > 3.1415927f) {
        d = fmodf(d - -3.1415927f, 6.2831855f) - 3.1415927f;
    } else if (d < -3.1415927f) {
        d = fmodf(d - -3.1415927f, 6.2831855f) + 3.1415927f;
    }
    return DAT_145b0354c > fabsf(d);
}
}   // namespace f4m_1416f0bf0
