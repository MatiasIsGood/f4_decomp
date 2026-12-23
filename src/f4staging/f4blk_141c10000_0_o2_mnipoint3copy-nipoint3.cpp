// src/f4staging/f4blk_141c10000_0_o2_mnipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <string.h>

// @f4 0x141c10d40
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141c10d40 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

struct NiQuaternion {
    float components[4];
};

extern "C" const NiPoint3 DAT_14384a538;
extern "C" const NiQuaternion DAT_145c0a848;
extern "C" const NiPoint3 DAT_145c08da0;
extern "C" const NiQuaternion DAT_143848c00;
extern "C" const float DAT_142e1ce4c;

class NiQuatTransform {
public:
    NiQuatTransform() : translation(DAT_14384a538), rotation(DAT_145c0a848), scale(DAT_142e1ce4c) {}

    NiPoint3 translation;
    NiQuaternion rotation;
    float scale;
};

class NiBlendInterpolator {
protected:
    unsigned char interpolatorState[0x1a];
    unsigned char m_ucInterpCount;
    unsigned char interpolatorData[0x2d];
};

class NiBlendAccumTransformInterpolator : public NiBlendInterpolator {
public:
    void ClearAccumulatedTransform();

private:
    struct AccumArrayItem;
    NiQuatTransform m_kAccumulatedTransformValue;
    AccumArrayItem* m_pkAccumArray;
    bool m_bReset;
};

static_assert(sizeof(NiBlendAccumTransformInterpolator) == 120, "accumulation layout");

// src: PC_PDB_2019 0x141c10d40
void NiBlendAccumTransformInterpolator::ClearAccumulatedTransform()
{
    if (m_ucInterpCount == 1) {
        NiQuatTransform invalidPose;
        m_kAccumulatedTransformValue = invalidPose;
    } else {
        NiQuatTransform& pose = m_kAccumulatedTransformValue;
        pose.translation = DAT_145c08da0;
        for (unsigned int index = 0; index < 4; ++index)
            memcpy(&pose.rotation.components[index], &DAT_143848c00.components[index], sizeof(float));
        pose.scale = 1.0f;
    }
    m_bReset = true;
}
}   // namespace f4m_141c10d40
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
