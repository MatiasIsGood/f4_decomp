// src/f4staging/f4blk_140250000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140253f00
namespace f4m_140253f00 {
// addr: 0x140253f00
// src: reasoned name -- PC_PDB_2019 0x140253f00 Workshop::hknpClosestConnectPointCollector::getClosestSnapPointTransf

struct ConnectPointParent_140253f00;

struct ParentPointer_140253f00
{
    ConnectPointParent_140253f00* pPtr;
};

extern "C" const ParentPointer_140253f00* FUN_14023b410(ParentPointer_140253f00* self, const ParentPointer_140253f00* other) throw();

struct Point3_140253f00
{
    float x, y, z;
};

struct Point4_140253f00
{
    float x, y, z, w;

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }
    Point4_140253f00& operator=(const Point4_140253f00& pt)
    {
        Set(pt.x, pt.y, pt.z, pt.w);
        return *this;
    }
};

struct Matrix3_140253f00
{
    Point4_140253f00 m_pEntry[3];
};

struct Transform_140253f00
{
    Matrix3_140253f00 m_Rotate;    // 00
    Point3_140253f00 m_Translate;  // 30
    float m_fScale;                // 3C
};

struct MatchingConnectPoint_140253f00
{
    char pad00[8];
    ParentPointer_140253f00 spConnectPoint;     // 0x08
    char pad10[0x10];
    Transform_140253f00 SnapPointTransf;        // 0x20
    float fDistance;                            // 0x60
    char pad64[0xc];
};

struct CandidateArray_140253f00
{
    MatchingConnectPoint_140253f00** data;
    uint32_t capacity;
    char pad0c[4];
    uint32_t size;
    char pad14[0xc];
};

struct ClosestConnectPointCollector_140253f00
{
    char pad000[0x420];
    CandidateArray_140253f00 CandidatesA;                 // 0x420
    MatchingConnectPoint_140253f00 ClosestConnectPoint;   // 0x440

    bool FUN_140253f00(Transform_140253f00& arTransfOut, ParentPointer_140253f00& arClosestItemPoint, unsigned int aCandidateIndex) const;
};

bool ClosestConnectPointCollector_140253f00::FUN_140253f00(Transform_140253f00& arTransfOut, ParentPointer_140253f00& arClosestItemPoint, unsigned int aCandidateIndex) const
{
    bool result = false;
    if (3.402823466e+38f != ClosestConnectPoint.fDistance)
    {
        const MatchingConnectPoint_140253f00* point;
        if (aCandidateIndex == 0 || aCandidateIndex > CandidatesA.size)
            point = &ClosestConnectPoint;
        else
            point = CandidatesA.data[aCandidateIndex - 1];
        if (point)
        {
            arTransfOut = point->SnapPointTransf;
            FUN_14023b410(&arClosestItemPoint, &point->spConnectPoint);
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_140253f00
