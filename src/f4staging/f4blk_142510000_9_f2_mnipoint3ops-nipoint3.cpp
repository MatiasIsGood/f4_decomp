// src/f4staging/f4blk_142510000_9_f2_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x1425193f0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1425193f0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

inline float SqrLength(const NiPoint3& v) { return v.x * v.x + v.y * v.y + v.z * v.z; }

class BSPathingAvoidNode
{
public:
    enum AVOID_NODE_TYPE
    {
        AVOID_NODE_SPHERE = 0,
        AVOID_NODE_CYLINDER = 1
    };

    float GetCostForPoint(const NiPoint3& arPoint) const;

    NiPoint3 Point1;
    NiPoint3 Point2;
    float fRadius;
    float fCost;
    AVOID_NODE_TYPE eType;
};

// src: PC_PDB_2019 0x1425193f0
float BSPathingAvoidNode::GetCostForPoint(const NiPoint3& arPoint) const
{
    float fDistSqr = FLT_MAX;
    const float fRadiusSqr = fRadius * fRadius;
    if (fRadiusSqr > 0.0f)
    {
        switch (eType)
        {
        case AVOID_NODE_CYLINDER:
        {
            const NiPoint3 kDir = Point2 - Point1;
            const NiPoint3 kOffset = arPoint - Point1;
            const float fLengthSqr = kDir.x * kDir.x + kDir.y * kDir.y + kDir.z * kDir.z;
            const float fProjection = kOffset.x * kDir.x + kOffset.y * kDir.y + kOffset.z * kDir.z;
            const NiPoint3 kOffsetToEnd = arPoint - Point2;   // Q14: unreferenced; keeps the vector's registers as in the game
            if (fProjection < 0.0f)
            {
                fDistSqr = SqrLength(arPoint - Point1);
            }
            else if (fProjection > fLengthSqr)
            {
                const NiPoint3 kEnd = arPoint - Point2;
                fDistSqr = kEnd * kEnd;
            }
            else
            {
                fDistSqr = kOffset * kOffset - fProjection * fProjection / fLengthSqr;
            }
        }
        break;
        default:
        {
            const NiPoint3 kDiff = Point1 - arPoint;
            fDistSqr = kDiff * kDiff;
        }
        }
    }
    return fDistSqr < fRadiusSqr ? (1.0f - fDistSqr / fRadiusSqr) * fCost : 0.0f;
}
}   // namespace f4m_1425193f0
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
