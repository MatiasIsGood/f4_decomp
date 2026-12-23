// src/f4staging/f4blk_141c00000_7_o2_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <float.h>
#include "NiPoint3.h"

// @f4 0x141c07210
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141c07210 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class NiOBBNode;
class NiOBBRoot {
public:
    virtual ~NiOBBRoot();
    float m_fDeltaTime;
    NiOBBNode* m_pTree;
    bool m_bTransformChanged;
    NiPoint3 m_velocity;
};

class NiOBBox {
public:
    NiPoint3 m_center, m_basis[3];
    float m_extent[3];
    NiPoint3 m_wCenter, m_wBasis[3];
    float m_wExtent[3];
    NiOBBRoot* m_pRoot;
};

class NiOBBNode {
protected:
    virtual ~NiOBBNode();
    NiOBBox m_box;
    NiOBBNode *m_pLeft, *m_pRight;
    unsigned int m_uiChangeStamp;
};

class NiOBBLeaf : public NiOBBNode {
protected:
    const NiPoint3* m_pWorldVertex[3];

    static int FindIntersection(NiOBBLeaf* pLeaf0, NiOBBLeaf* pLeaf1, float& fT, NiPoint3& p);
    static int FindIntersection(const NiPoint3** const pVer0, const NiPoint3** const pVer1,
                                const NiPoint3& V, float fDT, float& fTMin, NiPoint3& pmin);

    static int TestMotion(const NiPoint3** moving, const NiPoint3** fixed, const NiPoint3& V,
                          float fDT, float& time, NiPoint3& point)
    {
        float limit = FLT_MAX;
        int hit = FindIntersection(moving, fixed, V, fDT, limit, point);
        time = limit;
        return hit;
    }
};

static inline void CopyPoint(NiPoint3& dst, const NiPoint3& src)
{
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
}

// src: PC_PDB_2019 0x141c07210
int NiOBBLeaf::FindIntersection(NiOBBLeaf* pLeaf0, NiOBBLeaf* pLeaf1, float& fT, NiPoint3& p)
{
    NiPoint3 p0, p1;
    float fT0, fT1;
    const NiOBBRoot& root = *pLeaf0->m_box.m_pRoot;
    NiPoint3 v0;
    v0.x = root.m_velocity.x;
    const NiPoint3& velocity = pLeaf1->m_box.m_pRoot->m_velocity;
    v0.y = root.m_velocity.y;
    v0.z = root.m_velocity.z;
    const NiPoint3 v1 = velocity;
    const float dt0 = root.m_fDeltaTime;
    NiPoint3 V = v0 - v1;
    int hit0 = TestMotion(pLeaf0->m_pWorldVertex, pLeaf1->m_pWorldVertex, V, dt0, fT0, p0);

    const float dt1 = root.m_fDeltaTime;
    CopyPoint(V, v1 - root.m_velocity);
    int hit1 = TestMotion(pLeaf1->m_pWorldVertex, pLeaf0->m_pWorldVertex, V, dt1, fT1, p1);

    if (hit0) {
        if (hit1) {
            if (!(fT0 > fT1)) {
                fT = fT0;
                CopyPoint(p, velocity);
                p *= fT0;
                p += p0;
            } else {
                fT = fT1;
                CopyPoint(p, root.m_velocity);
                p *= fT1;
                p += p1;
            }
        } else {
            fT = fT0;
            CopyPoint(p, velocity);
            p *= fT0;
            p += p0;
        }
    } else if (hit1) {
        fT = fT1;
        CopyPoint(p, root.m_velocity);
        p *= fT1;
        p += p1;
    } else
        return 0;
    return 1;
}
}   // namespace f4m_141c07210
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
