// src/f4staging/f4blk_141c20000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c27cf0
namespace f4m_141c27cf0 {
class NiObjectNET;
extern const float DAT_142e1ee7c;   // INVALID_TIME (-FLT_MAX)
class NiQuatTransform;
class NiInterpolator {
public:
    virtual ~NiInterpolator();
};
class NiBlendInterpolator {
public:
    enum { ONLY_USE_HIGHEST_WEIGHT_MASK = 1 };
    struct InterpArrayItem {
        NiInterpolator* m_spInterpolator;   // 00
        float m_fWeight;                    // 08
        float m_fNormalizedWeight;          // 0c
        uint8_t m_cPriority;                // 10
        float m_fEaseSpinner;               // 14
        float m_fUpdateTime;                // 18
    };
    bool GetOnlyUseHighestWeight() const { return (m_uFlags & ONLY_USE_HIGHEST_WEIGHT_MASK) != 0; }
    bool GetUpdateTimeForItem(float& fTime, InterpArrayItem& kItem) {
        if (GetOnlyUseHighestWeight())
            fTime = kItem.m_fUpdateTime;
        return fTime != DAT_142e1ee7c;
    }
    void ComputeNormalizedWeights();
    virtual ~NiBlendInterpolator();
    uint64_t unk08;
    float m_fLastTime;                  // 10
    uint32_t unk14;
    uint8_t m_uFlags;                   // 18
    uint8_t m_ucArraySize;              // 19
    uint8_t m_ucInterpCount;            // 1a
    InterpArrayItem* m_pkInterpArray;   // 20
};
class NiBlendAccumTransformInterpolator : public NiBlendInterpolator {
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue);
protected:
    bool StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue);
    void CalculateValue(uint8_t ucIndex, float fTime, NiObjectNET* pkInterpTarget);
    bool BlendValues(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue);
};

// src: PC_PDB_2019 0x141c27cf0
bool NiBlendAccumTransformInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue) {
    bool bReturnValue = false;
    if (m_ucInterpCount == 1) {
        bReturnValue = StoreSingleValue(fTime, pkInterpTarget, kValue);
    } else if (m_ucInterpCount > 0) {
        ComputeNormalizedWeights();
        for (uint8_t uc = 0; uc < m_ucArraySize; uc++) {
            float fUpdateTime = fTime;
            InterpArrayItem& kItem = m_pkInterpArray[uc];
            if (kItem.m_spInterpolator && kItem.m_fNormalizedWeight != 0.0f) {
                if (!GetUpdateTimeForItem(fUpdateTime, kItem))
                    continue;
                CalculateValue(uc, fUpdateTime, pkInterpTarget);
            }
        }
        bReturnValue = BlendValues(fTime, pkInterpTarget, kValue);
    }
    m_fLastTime = fTime;
    return bReturnValue;
}
}   // namespace f4m_141c27cf0

// @f4 0x141c27de0
namespace f4m_141c27de0 {
extern "C" { extern float DAT_142c4b1f4; }

class NiQuatTransform
{
public:
    NiQuatTransform HierApply(const NiQuatTransform& kAccum) const;

    bool IsTranslateValid() const { return DAT_142c4b1f4 != m_kTranslate[0]; }
    bool IsRotateValid() const { return DAT_142c4b1f4 != m_kRotate[1]; }
    bool IsScaleValid() const { return DAT_142c4b1f4 != m_fScale; }
    bool IsTransformInvalid() const
    {
        return !IsScaleValid() && !IsRotateValid() && !IsTranslateValid();
    }

    float m_kTranslate[3];
    float m_kRotate[4];
    float m_fScale;
};

class NiBlendInterpolator
{
public:
    virtual ~NiBlendInterpolator() {}

    char m_pad08[0x12];
    unsigned char m_ucArrayCount; // 0x1a
    unsigned char m_ucSingleIdx;  // 0x1b
    char m_pad1c[0x48 - 0x1c];
};

class NiBlendAccumTransformInterpolator : public NiBlendInterpolator
{
public:
    struct AccumArrayItem
    {
        float m_fLastTime;
        NiQuatTransform m_kAccumTransform;
        char m_pad24[128 - 4 - 32];
    };

    virtual bool GetValue(NiQuatTransform& kValue) const;

    NiQuatTransform m_kAccumulatedTransformValue; // 0x48
    AccumArrayItem* m_pkAccumArray;               // 0x68
    bool m_bReset;                                // 0x70
};

// src: PC_PDB_2019 0x141c27de0
bool NiBlendAccumTransformInterpolator::GetValue(NiQuatTransform& kValue) const
{
    if (m_kAccumulatedTransformValue.IsTransformInvalid())
    {
        return false;
    }

    if (m_ucArrayCount == 1)
    {
        kValue = m_kAccumulatedTransformValue.HierApply(
            m_pkAccumArray[m_ucSingleIdx].m_kAccumTransform);
    }
    else
    {
        kValue = m_kAccumulatedTransformValue;
    }

    return true;
}
}   // namespace f4m_141c27de0

// @f4 0x141c27ec0
namespace f4m_141c27ec0 {
extern "C" {
    extern unsigned char DAT_142e1ee78;
    extern float DAT_142c4b1f4;
}

class NiInterpolator
{
public:
    virtual ~NiInterpolator() {}
    char m_pad08[0x10];
};

class NiQuatTransform
{
public:
    NiQuatTransform HierApply(const NiQuatTransform& kAccum) const;

    bool IsTranslateValid() const { return DAT_142c4b1f4 != m_kTranslate[0]; }
    bool IsRotateValid() const { return DAT_142c4b1f4 != m_kRotate[1]; }
    bool IsScaleValid() const { return DAT_142c4b1f4 != m_fScale; }
    bool IsTransformInvalid() const
    {
        return !IsScaleValid() && !IsRotateValid() && !IsTranslateValid();
    }

    float m_kTranslate[3];
    float m_kRotate[4];
    float m_fScale;
};

class NiBlendInterpolator
{
public:
    virtual ~NiBlendInterpolator() {}
    virtual unsigned char AddInterpInfo(NiInterpolator* pkInterpolator, float fWeight, char cPriority, float fEaseSpinner);

    char m_pad08[0x12];
    unsigned char m_ucArrayCount;
    unsigned char m_ucSingleIdx;
    char m_pad1c[0x48 - 0x1c];
};

class NiBlendAccumTransformInterpolator : public NiBlendInterpolator
{
public:
    struct AccumArrayItem
    {
        void ClearValues();

        float m_fLastTime;
        NiQuatTransform m_kAccumTransform;
        char m_pad24[128 - 4 - 32];
    };

    virtual unsigned char AddInterpInfo(NiInterpolator* pkInterpolator, float fWeight, char cPriority, float fEaseSpinner);

    NiQuatTransform m_kAccumulatedTransformValue;
    AccumArrayItem* m_pkAccumArray;
    bool m_bReset;
};

// src: PC_PDB_2019 0x141c27ec0
unsigned char NiBlendAccumTransformInterpolator::AddInterpInfo(
    NiInterpolator* pkInterpolator, float fWeight, char cPriority, float fEaseSpinner)
{
    unsigned char ucSingleIdx = m_ucSingleIdx;
    unsigned char ucIndex = NiBlendInterpolator::AddInterpInfo(
        pkInterpolator, fWeight, cPriority, fEaseSpinner);
    if (ucIndex != DAT_142e1ee78)
    {
        m_pkAccumArray[ucIndex].ClearValues();
        if (m_ucArrayCount == 1)
            m_bReset = true;
        else if (m_ucArrayCount == 2)
        {
            if (!m_kAccumulatedTransformValue.IsTransformInvalid() &&
                !m_pkAccumArray[ucSingleIdx].m_kAccumTransform.IsTransformInvalid())
            {
                m_kAccumulatedTransformValue = m_kAccumulatedTransformValue.HierApply(
                    m_pkAccumArray[ucSingleIdx].m_kAccumTransform);
            }
            m_pkAccumArray[ucSingleIdx].ClearValues();
        }
    }
    return ucIndex;
}
}   // namespace f4m_141c27ec0

// @f4 0x141c27ff0
namespace f4m_141c27ff0 {
extern const float DAT_142c4b1f4;

struct Point3 {
    float x;
    float y;
    float z;

    Point3& operator=(const Point3& source)
    {
        x = source.x;
        y = source.y;
        z = source.z;
        return *this;
    }
};

struct Quaternion {
    float w;
    float x;
    float y;
    float z;

    Quaternion& operator=(const Quaternion& source)
    {
        w = source.w;
        x = source.x;
        y = source.y;
        z = source.z;
        return *this;
    }
};

struct QuatTransform {
    Point3 translation;
    Quaternion rotation;
    float scale;

    bool IsValid() const
    {
        return DAT_142c4b1f4 != scale || DAT_142c4b1f4 != rotation.x || DAT_142c4b1f4 != translation.x;
    }

    QuatTransform& operator=(const QuatTransform& source)
    {
        translation = source.translation;
        rotation = source.rotation;
        scale = source.scale;
        return *this;
    }

    QuatTransform& FUN_141c1bd40(QuatTransform& result, const QuatTransform& other) const;
};

struct AccumulatedBlend {
    float weight;
    QuatTransform transform;
    unsigned char accumulationState[0x5c];

    void FUN_141c26b80();
};

struct Interpolator;

struct BlendSlot {
    Interpolator* interpolator;
    unsigned char blendState[0x18];
};

struct NiBlendAccumTransformInterpolator {
    unsigned char interpolatorState[0x1a];
    uint8_t activeCount;
    uint8_t singleIndex;
    BlendSlot* slots;
    unsigned char blendState[0x20];
    QuatTransform accumulated;
    AccumulatedBlend* blends;
    bool resetAccumulation;

    void FUN_141c2a300(uint8_t index);
    void FUN_141c27ff0(uint8_t index);
};

void NiBlendAccumTransformInterpolator::FUN_141c27ff0(uint8_t index)
{
    if (activeCount == 1)
    {
        const uint8_t activeIndex = singleIndex;
        if (index == activeIndex && accumulated.IsValid())
        {
            const QuatTransform& transform = blends[activeIndex].transform;
            if (transform.IsValid())
            {
                QuatTransform combined;
                accumulated = accumulated.FUN_141c1bd40(combined, transform);
            }
        }
    }

    const bool occupied = slots[index].interpolator != 0;
    FUN_141c2a300(index);
    if (activeCount == 1 && occupied)
    {
        resetAccumulation = true;
        blends[singleIndex].FUN_141c26b80();
    }
}
}   // namespace f4m_141c27ff0
