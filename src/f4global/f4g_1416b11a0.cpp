#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

extern const NiPoint3 DAT_145c08da0;   // NiPoint3::ZERO

// src: PC_PDB_2019 (NiTransform: rotation, translation, uniform scale)
class NiTransform
{
public:
    float m_Rotate[3][4];    // 0x00
    NiPoint3 m_Translate;    // 0x30
    float m_fScale;          // 0x3C
};

// src: PC_PDB_2019 (NiAVObject; only the local transform is modelled)
class NiAVObject
{
public:
    uint8_t aUnknown00[0x30];   // 0x00
    NiTransform m_kLocal;       // 0x30
};

// src: PC_PDB_2019 (AnimationStanceNodeLocationData<T>: one location per stance)
template <class T>
class AnimationStanceNodeLocationData
{
public:
    enum
    {
        STANCE_COUNT = 3
    };

    void GenerateData(const NiAVObject* apSkeleton, AnimationStanceNodeLocationData& arNodeLocationData) const;

    T NodeLocationArray[STANCE_COUNT];   // 0x00
};

// The node locations scaled by the skeleton's local scale (1 without a skeleton).
// src: PC_PDB_2019 0x1416b11a0
template <class T>
void AnimationStanceNodeLocationData<T>::GenerateData(const NiAVObject* apSkeleton,
                                                      AnimationStanceNodeLocationData& arNodeLocationData) const
{
    for (int i = 0; i < STANCE_COUNT; ++i)
    {
        const float fScale = apSkeleton ? apSkeleton->m_kLocal.m_fScale : 1.0f;
        const T& kLocation = NodeLocationArray[i];
        T& kResult = arNodeLocationData.NodeLocationArray[i];
        kResult = DAT_145c08da0 + kLocation * fScale;
    }
}

template class AnimationStanceNodeLocationData<NiPoint3>;
