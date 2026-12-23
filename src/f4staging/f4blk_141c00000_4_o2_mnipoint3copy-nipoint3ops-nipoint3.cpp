// src/f4staging/f4blk_141c00000_4_o2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141c04650
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141c04650 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 layout (size 0x10; the PDB shows m_pt in a union with an x/y/z/w struct)
class NiPoint4
{
public:
    float m_pt[4];
};

// src: PC_PDB_2019 layout (size 0x30); Gamebryo 2.6 NiMatrix3.h
class NiMatrix3
{
public:
    NiMatrix3() {}
    // The game keeps entry (row, col) in m_pEntry[col] (one NiPoint4 per column).
    // Q14: GetEntry reads through a column pointer; the game re-reads the stored entries from memory for the
    // symmetric copies (and re-reads the centre after each store) rather than forwarding the computed values.
    float GetEntry(unsigned int uiRow, unsigned int uiCol) const { const float* pCol = m_pEntry[uiCol].m_pt; return pCol[uiRow]; }
    void SetEntry(unsigned int uiRow, unsigned int uiCol, float fEntry) { m_pEntry[uiCol].m_pt[uiRow] = fEntry; }

    NiPoint4 m_pEntry[3];
};

class NiOBBRoot;

// src: PC_PDB_2019 layout (size 0x80); Gamebryo 2.6 NiOBBox.h
class NiOBBox
{
public:
    NiPoint3& GetCenter() { return m_center; }

    NiPoint3 m_center;
    NiPoint3 m_basis[3];
    float m_extent[3];
    NiPoint3 m_wCenter;
    NiPoint3 m_wBasis[3];
    float m_wExtent[3];
    NiOBBRoot* m_pRoot;
};

// src: PC_PDB_2019 layout (size 0xa0); Gamebryo 2.6 NiOBBNode.h
class NiOBBNode
{
public:
    virtual ~NiOBBNode();
protected:
    NiMatrix3 ComputeCovarianceAndMean(const unsigned short* pTriList, const NiPoint3* pVertex, float* pArea,
        NiPoint3* pCentroid, int i0, int i1, int* pISplit);
public:
    NiOBBox m_box;
    NiOBBNode* m_pLeft;
    NiOBBNode* m_pRight;
    unsigned int m_uiChangeStamp;
};

// src: Gamebryo 2.6 source (NiOBBNode.cpp, NiOBBNode::ComputeCovarianceAndMean)
NiMatrix3 NiOBBNode::ComputeCovarianceAndMean(
    const unsigned short* pTriList, const NiPoint3* pVertex, float* pArea,
    NiPoint3* pCentroid, int i0, int i1, int* pISplit)
{
    NiPoint3 sum(0.0f, 0.0f, 0.0f);
    float fTotArea = 0.0f;
    float pSumCofactors[6] = { 0.f, 0.f, 0.f, 0.f, 0.f, 0.f };

    for (unsigned short i = (unsigned short)i0; i <= i1; i++)
    {
        // get triangle and its attributes
        int usTriangle = pISplit[i];
        int j = 3*usTriangle;
        const NiPoint3& p = pVertex[pTriList[j++]];
        const NiPoint3& q = pVertex[pTriList[j++]];
        const NiPoint3& r = pVertex[pTriList[j++]];
        const NiPoint3& avr = pCentroid[usTriangle];
        float area = pArea[usTriangle];

        // update covariance entries
        fTotArea += area;
        sum += area*avr;
        pSumCofactors[0] += area*(avr.x*avr.x+p.x*p.x+q.x*q.x+r.x*r.x);
        pSumCofactors[1] += area*(avr.x*avr.y+p.x*p.y+q.x*q.y+r.x*r.y);
        pSumCofactors[2] += area*(avr.x*avr.z+p.x*p.z+q.x*q.z+r.x*r.z);
        pSumCofactors[3] += area*(avr.y*avr.y+p.y*p.y+q.y*q.y+r.y*r.y);
        pSumCofactors[4] += area*(avr.y*avr.z+p.y*p.z+q.y*q.z+r.y*r.z);
        pSumCofactors[5] += area*(avr.z*avr.z+p.z*p.z+q.z*q.z+r.z*r.z);
    }

    float fInverseTotalArea = 1.0f/fTotArea;
    float fScale = 0.25f*fInverseTotalArea;

    NiPoint3& center = m_box.GetCenter();
    center = fInverseTotalArea*sum;

    NiMatrix3 C;
    C.SetEntry(0, 0, pSumCofactors[0]*fScale-center.x*center.x);
    C.SetEntry(0, 1, pSumCofactors[1]*fScale-center.x*center.y);
    C.SetEntry(0, 2, pSumCofactors[2]*fScale-center.x*center.z);
    C.SetEntry(1, 1, pSumCofactors[3]*fScale-center.y*center.y);
    C.SetEntry(1, 2, pSumCofactors[4]*fScale-center.y*center.z);
    C.SetEntry(2, 2, pSumCofactors[5]*fScale-center.z*center.z);
    C.SetEntry(1, 0, C.GetEntry(0, 1));
    C.SetEntry(2, 0, C.GetEntry(0, 2));
    C.SetEntry(2, 1, C.GetEntry(1, 2));

    return C;
}
}   // namespace f4m_141c04650
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
