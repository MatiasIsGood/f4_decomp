// src/f4staging/f4blk_141c00000_6_f2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141c06c50
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141c06c50 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: Gamebryo 2.6 source (NiOBBLeaf.h)
class NiOBBLeaf
{
protected:
    static void ComputeBarycenter(const NiPoint3& v0, const NiPoint3& v1,
        const NiPoint3& v2, const NiPoint3& p, float pCenter[3]);
    static int TentativeCollision(float fDT, const NiPoint3& N, float fC,
        const NiPoint3& V, const NiPoint3& q0, const NiPoint3& q1,
        float& fT0, NiPoint3& p0, float& fT1, NiPoint3& p1);
    static int TestEdgeTri(const NiPoint3& edge0, const NiPoint3& edge1,
        const NiPoint3* pVer[3], const NiPoint3& N, float fC,
        const NiPoint3& V, float fDT, float& fTMin, NiPoint3& pmin);
};

// src: PC_PDB_2019 0x141c06c50
// src: Gamebryo 2.6 source (NiOBBLeaf.cpp, NiOBBLeaf::TestEdgeTri)
int NiOBBLeaf::TestEdgeTri(const NiPoint3& edge0, const NiPoint3& edge1,
    const NiPoint3* pVer[3], const NiPoint3& N, float fC, const NiPoint3& V,
    float fDT, float& fTMin, NiPoint3& pmin)
{
    float fT0, fT1;
    NiPoint3 p0, p1;

    if (TentativeCollision(fDT, N, fC, V, edge0, edge1, fT0, p0, fT1, p1))
    {
        // clip time-projected edge against triangle

        float pBary0[3], pBary1[3];
        // Q14: vertices bound in reverse order (v2, v1, v0).
        const NiPoint3& v2 = *pVer[2];
        const NiPoint3& v1 = *pVer[1];
        const NiPoint3& v0 = *pVer[0];
        ComputeBarycenter(v0, v1, v2, p0, pBary0);
        ComputeBarycenter(v0, v1, v2, p1, pBary1);

        float fS, fT, fA0, fA1, fA2;

        if (pBary0[0] < 0.0f)
        {
            if (pBary1[0] < 0.0f)
                return 0;

            fS = pBary0[0] / (pBary0[0] - pBary1[0]);
            fA1 = (1 - fS) * pBary0[1] + fS * pBary1[1];
            fA2 = (1 - fS) * pBary0[2] + fS * pBary1[2];
            if (fA1 >= 0.0f && fA2 >= 0.0f)
            {
                fT = fT0 * (1 - fS) + fT1 * fS;
                if (fT < fTMin)
                {
                    fTMin = fT;
                    // Q14: pmin starts as p1*fS and gains the p0 terms per component.
                    pmin = p1 * fS;
                    pmin.x += (1 - fS) * p0.x;
                    pmin.y += (1 - fS) * p0.y;
                    pmin.z += (1 - fS) * p0.z;
                }
                return 1;
            }
            else
                return 0;
        }

        if (pBary0[1] < 0.0f)
        {
            if (pBary1[1] < 0.0f)
                return 0;

            fS = pBary0[1] / (pBary0[1] - pBary1[1]);
            fA0 = (1 - fS) * pBary0[0] + fS * pBary1[0];
            fA2 = (1 - fS) * pBary0[2] + fS * pBary1[2];
            if (fA0 >= 0.0f && fA2 >= 0.0f)
            {
                fT = fT0 * (1 - fS) + fT1 * fS;
                if (fT < fTMin)
                {
                    fTMin = fT;
                    // Q14: pmin starts as p1*fS and gains the p0 terms per component.
                    pmin = p1 * fS;
                    pmin.x += (1 - fS) * p0.x;
                    pmin.y += (1 - fS) * p0.y;
                    pmin.z += (1 - fS) * p0.z;
                }
                return 1;
            }
            else
                return 0;
        }

        if (pBary0[2] < 0.0f)
        {
            if (pBary1[2] < 0.0f)
                return 0;

            fS = pBary0[2] / (pBary0[2] - pBary1[2]);
            fA0 = (1 - fS) * pBary0[0] + fS * pBary1[0];
            fA1 = (1 - fS) * pBary0[1] + fS * pBary1[1];
            if (fA0 >= 0.0f && fA1 >= 0.0f)
            {
                fT = fT0 * (1 - fS) + fT1 * fS;
                if (fT < fTMin)
                {
                    fTMin = fT;
                    // Q14: pmin starts as p1*fS and gains the p0 terms per component.
                    pmin = p1 * fS;
                    pmin.x += (1 - fS) * p0.x;
                    pmin.y += (1 - fS) * p0.y;
                    pmin.z += (1 - fS) * p0.z;
                }
                return 1;
            }
            else
                return 0;
        }

        if (fT0 < fTMin)
        {
            fTMin = fT0;
            pmin = p0;
        }

        return 1;
    }

    return 0;
}
}   // namespace f4m_141c06c50
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
