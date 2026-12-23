// src/f4staging/f4blk_141cf0000_7_o2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray_inst.h"

// @f4 0x141cf7b50
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141cf7b50 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


class BSBezierCurve {
public:
    NiPoint3 GetPosition(float afTime) const;

protected:
    float GetBernsteinValue(unsigned int degree, unsigned int index, float time) const;
    struct Sample;
    BSTArray<NiPoint3, BSTArrayHeapAllocator> PointsA;
    BSTArray<Sample, BSTArrayHeapAllocator> SamplesA;
};

extern "C" const NiPoint3 DAT_145c08da0;

// src: PC_PDB_2019 0x141cf7b50
NiPoint3 BSBezierCurve::GetPosition(float afTime) const
{
    unsigned int index = 0;
    const unsigned int count = PointsA.size;
    float y = DAT_145c08da0.y;
    float z = DAT_145c08da0.z;
    NiPoint3 result(DAT_145c08da0.x, y, z);
    if (index < count) {
        const NiPoint3* point = static_cast<const NiPoint3*>(PointsA.data);
        do {
            const float weight = GetBernsteinValue(count - 1, index, afTime);
            const NiPoint3& controlPoint = *point;
            const NiPoint3 contribution = weight * controlPoint;
            z += contribution.z;
            result.z = z;
            result.x += contribution.x;
            y += contribution.y;
            result.y = y;
            ++point;
        } while (++index < count);
    }
    return result;
}
}   // namespace f4m_141cf7b50
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
