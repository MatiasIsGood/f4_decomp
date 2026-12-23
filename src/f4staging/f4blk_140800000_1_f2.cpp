// src/f4staging/f4blk_140800000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <math.h>
#include <intrin.h>

// @f4 0x140801450
namespace f4m_140801450 {
const NiPoint3& FUN_141610730(const void*); // BSTInterpolatorData<NiPoint3>::GetZeroItem
float FUN_141c94520(unsigned short); // BSUtilities::ConvertHalfToFloat

template <class T>
class BSTInterpolatorData
{
public:
    const NiPoint3& GetEnd() const
    {
        return uiSize > (unsigned int)!IsZeroBased()
            ? GetItemData()[uiSize - 1]
            : FUN_141610730(this);
    }
    const unsigned short* GetTimeData() const
    {
        return reinterpret_cast<const unsigned short*>(
            (reinterpret_cast<uintptr_t>(InterpolatorDataA) & ~uintptr_t(1)) + uiSize * sizeof(NiPoint3));
    }
    const NiPoint3* GetItemData() const
    {
        return reinterpret_cast<const NiPoint3*>(reinterpret_cast<uintptr_t>(InterpolatorDataA) & ~uintptr_t(1));
    }
    bool IsZeroBased() const { return ((uintptr_t)InterpolatorDataA & 1) != 0; }
    unsigned int QSize() const { return uiSize; }

    char* InterpolatorDataA;
    unsigned int uiSize;
};

struct ClipGeneratorData
{
    uint8_t unknown000[0xC];
    float fStartTime;
};

struct BoundAnimationData
{
    uint8_t unknown000[0x8];
    BSTInterpolatorData<NiPoint3> translations;
    uint8_t unknown018[0x18];
    float fDuration;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int index) const
    {
        return reinterpret_cast<const T*>(data)[index];
    }
};

static inline float SquaredLength(const NiPoint3& point)
{
    float result = point.x * point.x;
    result += point.y * point.y;
    result += point.z * point.z;
    return result;
}

namespace AnimationSystemUtils
{
    struct UtilsClipData
    {
        const ClipGeneratorData* pClipData;
        const BoundAnimationData* pAnimData;
        float fPlaybackSpeed;
        float fMotionWeight;
        float fCurrentTime;
        uint8_t unknown01C[4];

        float LocalTime(float time) const
        {
            if (fPlaybackSpeed > 0.0f)
                return (time - pClipData->fStartTime) / fPlaybackSpeed;
            return (time - pAnimData->fDuration + pClipData->fStartTime) / fPlaybackSpeed;
        }
    };

    bool GetAnimationTranslation(const BSScrapArray<UtilsClipData>& arClipData, NiPoint3& translation);
    void GetTranslationFromClipData(const BSScrapArray<UtilsClipData>& arClipData, float time, NiPoint3& translation);
    bool GetAnimationTimeForDistance(const BSScrapArray<UtilsClipData>& arClipData, float afDistance, float& arfTime);
}

// src: PC_PDB_2019 0x140801450
bool AnimationSystemUtils::GetAnimationTimeForDistance(
    const BSScrapArray<AnimationSystemUtils::UtilsClipData>& arClipData, float afDistance, float& arfTime)
{
    using namespace AnimationSystemUtils;
    bool found = false;
    float distance = afDistance; // Q14: the requested distance, adjusted in place below, kept for the bytes (the PDB lists no such local); the same size either way, but without it (using the parameter directly) twenty instruction rows differ
    if (arClipData.size == 1 && arClipData[0].pClipData && arClipData[0].pAnimData)
    {
        const UtilsClipData& clip = arClipData[0];
        const BSTInterpolatorData<NiPoint3>& keys = clip.pAnimData->translations;
        float nextSq = SquaredLength(keys.GetEnd()) * clip.fMotionWeight * clip.fMotionWeight;
        if (distance < 0.0f)
        {
            distance += sqrtf(nextSq);
            if (distance <= 0.0f)
                distance = 0.0f;
        }
        const float distanceSq = distance * distance;
        if (distanceSq <= nextSq)
        {
            int lower = keys.IsZeroBased() ? -1 : 0;
            for (int i = (int)keys.QSize() - 2; i >= lower && !found; --i)
            {
                float sq = i >= 0 ? SquaredLength(keys.GetItemData()[i]) * clip.fMotionWeight * clip.fMotionWeight : 0.0f;
                if (sq <= distanceSq)
                {
                    float time = i >= 0 ? FUN_141c94520(keys.GetTimeData()[i]) : 0.0f;
                    float previous = sqrtf(sq);
                    float nextTime = FUN_141c94520(keys.GetTimeData()[i + 1]);
                    float fraction = (distance - previous) / (sqrtf(nextSq) - previous);
                    arfTime = clip.LocalTime(time + (nextTime - time) * fraction);
                    found = true;
                }
                nextSq = sq;
            }
        }
    }
    else
    {
        NiPoint3 translation;
        if (GetAnimationTranslation(arClipData, translation))
        {
            float nextSq = SquaredLength(translation);
            if (distance < 0.0f)
            {
                distance += sqrtf(nextSq);
                if (distance <= 0.0f)
                    distance = 0.0f;
            }
            const float distanceSq = distance * distance;
            if (distanceSq <= nextSq)
            {
                unsigned int best = 0;
                float bestSq = 0.0f;
                float nextTime = 0.0f;
                for (unsigned int i = 0; i < arClipData.size; ++i)
                {
                    float end = arClipData[i].pAnimData ? arClipData[i].LocalTime(arClipData[i].pAnimData->fDuration) : 0.0f;
                    nextTime = nextTime > end ? nextTime : end;
                    float sq = arClipData[i].pAnimData ? SquaredLength(arClipData[i].pAnimData->translations.GetEnd()) * arClipData[i].fMotionWeight : 0.0f;
                    if (sq > bestSq)
                    {
                        bestSq = sq;
                        best = i;
                    }
                }
                const UtilsClipData& clip = arClipData[best];
                const BSTInterpolatorData<NiPoint3>& keys = clip.pAnimData->translations;
                int lower = keys.IsZeroBased() ? -1 : 0;
                for (int i = (int)keys.QSize() - 2; i >= lower && !found; --i)
                {
                    float time = i >= 0 ? clip.LocalTime(FUN_141c94520(keys.GetTimeData()[i])) : 0.0f;
                    GetTranslationFromClipData(arClipData, time, translation);
                    float sq = SquaredLength(translation);
                    if (sq <= distanceSq)
                    {
                        float previous = sqrtf(sq);
                        float fraction = (distance - previous) / (sqrtf(nextSq) - previous);
                        arfTime = time + (nextTime - time) * fraction;
                        found = true;
                    }
                    nextSq = sq;
                    nextTime = time;
                }
            }
        }
    }
    return found;
}
}   // namespace f4m_140801450

// @f4 0x140801d30
namespace f4m_140801d30 {
// src: reasoned (a reference-counted object, deleting destructor in slot 0)
struct Object_140801d30
{
    virtual void DeleteThis(uint32_t free); // slot 0

    volatile long refCount; // 0x08
};

// src: reasoned (the item looked at; its value at 0x48)
struct Item_140801d30
{
    uint8_t unk00[0x48];
    float   value; // 0x48
};

void FUN_140804da0(Object_140801d30* object, Item_140801d30*** item); // updates the item through the object

// src: reasoned (a source with an object query in slot 4)
class Source_140801d30
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool GetObject(Object_140801d30** object); // slot 4

    bool FUN_140801d30(Item_140801d30* item);
};

// Whether, after updating it through the source's object, the item's value is positive.
bool Source_140801d30::FUN_140801d30(Item_140801d30* item)
{
    Object_140801d30* object = NULL;
    bool positive = false;
    if (GetObject(&object))
    {
        Item_140801d30* current = item;
        Item_140801d30** pointer = &current;
        FUN_140804da0(object, &pointer);
        positive = current->value > 0.0f;
    }
    Object_140801d30* held = object;
    if (held && _InterlockedDecrement(&held->refCount) == 0)
    {
        held->DeleteThis(1);
    }
    return positive;
}
}   // namespace f4m_140801d30
