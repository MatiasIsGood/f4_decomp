// src/f4staging/f4blk_141cb0000_f_f2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141cbf140
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141cbf140 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

static inline float Dot(const NiPoint3& a, NiPoint3 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// src: PC_PDB_2019
class NiPlane {
public:
    float Distance(const NiPoint3& arPoint) const { return (m_kNormal.x * arPoint.x + m_kNormal.y * arPoint.y + m_kNormal.z * arPoint.z) - m_fConstant; }

    NiPoint3 m_kNormal;
    float m_fConstant;
};

// src: PC_PDB_2019
class NiFrustumPlanes {
public:
    enum { MAX_PLANES = 6 };
    NiPlane m_akCullingPlanes[MAX_PLANES];
    unsigned int m_uiActivePlanes;
    unsigned int m_uiBasePlaneStates;
    unsigned int m_Pad[2];
};

// src: PC_PDB_2019
class BSOcclusionShape {
public:
    static bool TestLineSegmentAllPlanes(NiPoint3& akPoint0, NiPoint3& akPoint1, const NiPlane& akPlane0, const NiFrustumPlanes& akPlanes);
};

// src: PC_PDB_2019 0x141cbf140
bool BSOcclusionShape::TestLineSegmentAllPlanes(NiPoint3& akPoint0, NiPoint3& akPoint1, const NiPlane& akPlane0, const NiFrustumPlanes& akPlanes)
{
    const NiPoint3 kDir = akPoint1 - akPoint0;
    const NiPoint3 kNorm = akPlane0.m_kNormal;
    const float fDenom = Dot(kNorm, kDir);
    if (fDenom == 0.0f)
        return false;

    const float fT = (akPlane0.m_fConstant - Dot(akPoint0, kNorm)) / fDenom;
    if (fT < 0.0f || fT > 1.0f)
        return false;

    const NiPoint3 kPoint = kDir * fT + akPoint0;
    unsigned int uiBit = 1;
    for (int i = 0; i < NiFrustumPlanes::MAX_PLANES; ++i, uiBit += uiBit) {
        if (akPlanes.m_uiActivePlanes & uiBit) {
            if (akPlanes.m_akCullingPlanes[i].Distance(kPoint) <= -0.001f)
                return false;
        }
    }
    return true;
}
}   // namespace f4m_141cbf140
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
