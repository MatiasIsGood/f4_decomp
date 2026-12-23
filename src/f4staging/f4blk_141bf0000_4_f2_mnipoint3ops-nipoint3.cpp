// src/f4staging/f4blk_141bf0000_4_f2_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x141bf4360
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141bf4360 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

// The zero vector (NiPoint3::ZERO).
extern const NiPoint3 DAT_145c08da0;
// The smallest squared length (or plane-normal component) treated as non-zero.
extern const float DAT_14384a150;

// Moving-triangle intersection: the separating-axis tests of two triangles, one moving with a constant velocity.
// src: PC_PDB_2019 (class and member function names); layout reasoned from the tests' reads
class NiTriIntersect {
public:
    bool Test(float fTime);

protected:
    bool TestN();
    bool TestM();
    bool TestE0xF0();
    bool TestE0xF1();
    bool TestE0xF2();
    bool TestE1xF0();
    bool TestE1xF1();
    bool TestE1xF2();
    bool TestE2xF0();
    bool TestE2xF1();
    bool TestE2xF2();
    bool TestMxF0();
    bool TestMxF1();
    bool TestMxF2();
    bool TestNxE0();
    bool TestNxE1();
    bool TestNxE2();

    unsigned char m_initialState[0x40];
    NiPoint3 m_kPosition;           // 0x40
    NiPoint3 m_kVelocity;           // 0x4c
    NiPoint3 m_kCross;              // 0x58
    float m_fCrossLengthSquared;    // 0x64
    unsigned char m_firstState[0x90];
    NiPoint3 m_kNormal;             // 0xf8
    unsigned char m_secondState[0x34];
    float m_fPlaneDistance;         // 0x138
    float m_fPlaneSpeed;            // 0x13c
    unsigned char m_thirdState[0x54];
    NiPoint3 m_kAxis;               // 0x194
    unsigned char m_axisState[0xac];
    float m_fTime;                  // 0x24c
};

// NiPoint3::Cross and NiPoint3::Dot (not in the shared header)
static inline NiPoint3 Cross(const NiPoint3& p, const NiPoint3& pt)
{
    return NiPoint3(p.y * pt.z - p.z * pt.y, p.z * pt.x - p.x * pt.z, p.x * pt.y - p.y * pt.x);
}
static inline float Dot(const NiPoint3& p, const NiPoint3& pt)
{
    return p.x * pt.x + p.y * pt.y + p.z * pt.z;
}

// src: PC_PDB_2019 0x141bf4360
bool NiTriIntersect::Test(float fTime)
{
    m_fTime = fTime;
    if (!TestN())
        return false;
    if (!TestM())
        return false;

    NiPoint3 kCross;
    kCross.x = m_kNormal.y * m_kAxis.z - m_kNormal.z * m_kAxis.y;
    kCross.y = m_kAxis.x * m_kNormal.z - m_kNormal.x * m_kAxis.z;
    kCross.z = m_kNormal.x * m_kAxis.y - m_kAxis.x * m_kNormal.y;
    m_kCross = kCross;
    float fLengthSquared = kCross.x * kCross.x;
    fLengthSquared += kCross.y * kCross.y;
    fLengthSquared += kCross.z * kCross.z;
    m_fCrossLengthSquared = fLengthSquared;
    if (m_fCrossLengthSquared > DAT_14384a150) {
        if (!TestE0xF0())
            return false;
        if (!TestE0xF1())
            return false;
        if (!TestE0xF2())
            return false;
        if (!TestE1xF0())
            return false;
        if (!TestE1xF1())
            return false;
        if (!TestE1xF2())
            return false;
        if (!TestE2xF0())
            return false;
        if (!TestE2xF1())
            return false;
        if (!TestE2xF2())
            return false;
    } else {
        // The triangles' planes are parallel: move to the time the planes meet, if they do.
        if (fabsf(m_fPlaneSpeed) > DAT_14384a150) {
            float t = -(m_fPlaneDistance / m_fPlaneSpeed);
            m_kPosition += t * m_kVelocity;
            m_kVelocity.x = DAT_145c08da0.x;
            m_kVelocity.y = DAT_145c08da0.y;
            m_kVelocity.z = DAT_145c08da0.z;
        }
        if (!TestMxF0())
            return false;
        if (!TestMxF1())
            return false;
        if (!TestMxF2())
            return false;
        if (!TestNxE0())
            return false;
        if (!TestNxE1())
            return false;
        if (!TestNxE2())
            return false;
    }
    return true;
}
}   // namespace f4m_141bf4360
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141bf45c0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141bf45c0 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

// The zero vector (NiPoint3::ZERO).
extern const NiPoint3 DAT_145c08da0;
// The smallest squared length (or plane-normal component) treated as non-zero.
extern const float DAT_14384a150;

// The same object as other matched units name it, where they treat the Find tests as free functions.
struct TriangleSweep;
bool TestSecondTriangleFaceContact(TriangleSweep* apSweep);
bool TestFirstEdgePairContact(TriangleSweep* apSweep);
bool TestFirstEdgeAgainstSecondEdgeContact(TriangleSweep* apSweep);
bool TestSecondEdgeAgainstFirstEdgeContact(TriangleSweep* apSweep);
bool TestSecondEdgePairContact(TriangleSweep* apSweep);
bool TestThirdEdgeAgainstFirstEdgeContact(TriangleSweep* apSweep);
bool TestThirdEdgeAgainstSecondEdgeContact(TriangleSweep* apSweep);
bool TestSecondTriangleNormalCrossEdge0(TriangleSweep* apSweep);
bool TestSecondTriangleNormalCrossEdge2(TriangleSweep* apSweep);
bool TestFirstTriangleNormalCrossEdge0(TriangleSweep* apSweep);
bool TestFirstTriangleNormalCrossEdge1(TriangleSweep* apSweep);
bool TestFirstTriangleNormalCrossEdge2(TriangleSweep* apSweep);

// Moving-triangle intersection: the separating-axis tests of two triangles, one moving with a constant velocity.
// src: PC_PDB_2019 (class and member function names); layout reasoned from the tests' reads
class NiTriIntersect {
public:
    bool Find(float fTime, float& rfTime, NiPoint3& kIntersect, bool bComputeNormals, NiPoint3* pkNormal0,
        NiPoint3* pkNormal1);

protected:
    bool FindN();
    bool FindE0xF2();
    bool FindE1xF2();
    bool FindE2xF2();
    bool FindMxF1();
    void LocateIntersection();
    TriangleSweep* Sweep() { return reinterpret_cast<TriangleSweep*>(this); }

    unsigned char m_initialState[0x40];
    NiPoint3 m_kPosition;           // 0x40
    NiPoint3 m_kVelocity;           // 0x4c
    NiPoint3 m_kCross;              // 0x58
    float m_fCrossLengthSquared;    // 0x64
    unsigned char m_firstState[0x90];
    NiPoint3 m_kNormal;             // 0xf8
    unsigned char m_secondState[0x34];
    float m_fPlaneDistance;         // 0x138
    float m_fPlaneSpeed;            // 0x13c
    unsigned char m_thirdState[0x54];
    NiPoint3 m_kAxis;               // 0x194
    unsigned char m_axisState[0xac];
    float m_fTime;                  // 0x24c
    float m_fContactTime;           // 0x250
    NiPoint3 m_kContactPoint;       // 0x254
};

// src: PC_PDB_2019 0x141bf45c0
bool NiTriIntersect::Find(float fTime, float& rfTime, NiPoint3& kIntersect, bool bComputeNormals,
    NiPoint3* pkNormal0, NiPoint3* pkNormal1)
{
    m_fTime = fTime;
    m_fContactTime = 0.0f;
    if (!FindN())
        return false;
    if (!TestSecondTriangleFaceContact(Sweep()))
        return false;

    NiPoint3 kCross;
    kCross.x = m_kNormal.y * m_kAxis.z - m_kNormal.z * m_kAxis.y;
    kCross.y = m_kAxis.x * m_kNormal.z - m_kNormal.x * m_kAxis.z;
    kCross.z = m_kNormal.x * m_kAxis.y - m_kAxis.x * m_kNormal.y;
    m_kCross = kCross;
    float fLengthSquared = kCross.x * kCross.x;
    fLengthSquared += kCross.y * kCross.y;
    fLengthSquared += kCross.z * kCross.z;
    m_fCrossLengthSquared = fLengthSquared;
    if (m_fCrossLengthSquared > DAT_14384a150) {
        if (!TestFirstEdgePairContact(Sweep()))
            return false;
        if (!TestFirstEdgeAgainstSecondEdgeContact(Sweep()))
            return false;
        if (!FindE0xF2())
            return false;
        if (!TestSecondEdgeAgainstFirstEdgeContact(Sweep()))
            return false;
        if (!TestSecondEdgePairContact(Sweep()))
            return false;
        if (!FindE1xF2())
            return false;
        if (!TestThirdEdgeAgainstFirstEdgeContact(Sweep()))
            return false;
        if (!TestThirdEdgeAgainstSecondEdgeContact(Sweep()))
            return false;
        if (!FindE2xF2())
            return false;
    } else {
        // The triangles' planes are parallel: move to the time the planes meet, if they do.
        if (fabsf(m_fPlaneSpeed) > DAT_14384a150) {
            float t = -(m_fPlaneDistance / m_fPlaneSpeed);
            m_kPosition += t * m_kVelocity;
            m_kVelocity.x = DAT_145c08da0.x;
            m_kVelocity.y = DAT_145c08da0.y;
            m_kVelocity.z = DAT_145c08da0.z;
        }
        if (!TestSecondTriangleNormalCrossEdge0(Sweep()))
            return false;
        if (!FindMxF1())
            return false;
        if (!TestSecondTriangleNormalCrossEdge2(Sweep()))
            return false;
        if (!TestFirstTriangleNormalCrossEdge0(Sweep()))
            return false;
        if (!TestFirstTriangleNormalCrossEdge1(Sweep()))
            return false;
        if (!TestFirstTriangleNormalCrossEdge2(Sweep()))
            return false;
    }

    LocateIntersection();
    rfTime = m_fContactTime;
    kIntersect = m_kContactPoint;
    if (bComputeNormals) {
        *pkNormal0 = m_kNormal;
        pkNormal0->Unitize();
        *pkNormal1 = m_kAxis;
        pkNormal1->Unitize();
    }
    return true;
}
}   // namespace f4m_141bf45c0
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
