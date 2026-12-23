// src/f4staging/f4blk_1408c0000_6_o2_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <emmintrin.h>

// @f4 0x1408c6f50
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1408c6f50 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (class template, from its instance CombatFlagsT<char> (the parameter names are ours), the constructor, parameter names, members at their offsets, the size, 0x1)
template <class T0>
class CombatFlagsT
{
public:
    CombatFlagsT(T0 aFlags);

    T0 Flags;
};

// src: PDB 1.10.155 (the constructor, parameter names, members at their offsets, the size, 0x4)
namespace CombatMathUtilities
{
    class Shape
    {
    public:
        Shape(unsigned int auiType);

        unsigned short usID;
        unsigned char ucType;
        CombatFlagsT<char> Flags;
    };
}

// src: PDB 1.10.155 (the class template, from its instance CombatMathUtilities::ShapeT<CombatMathUtilities::Box> (the parameter names are ours), base, the constructor, static members, the size, 0x4)
namespace CombatMathUtilities
{
    template <class T0>
    class ShapeT : public CombatMathUtilities::Shape
    {
    public:
        ShapeT();

        static unsigned int uiShapeType;
    };
}

// src: PDB 1.10.155 (the constructors, the copy assignment, parameter names, members at their offsets, static members, the size, 0x10)
class NiPoint4
{
public:
    struct NiPoint4Struct
    {
        float x;
        float y;
        float z;
        float w;
    };

    NiPoint4(const NiPoint4& arRhs);
    NiPoint4(__m128);
    NiPoint4(const NiPoint3& pt, float fW);
    NiPoint4(float fX, float fY, float fZ, float fW);
    NiPoint4();

    const NiPoint4& operator=(const NiPoint4& arRhs);

    static const NiPoint4 ZERO;

    union
    {
        NiPoint4::NiPoint4Struct v;
        float m_pt[4];
    };
};

// src: PDB 1.10.155 (the class, constructors with their parameter names, members at their offsets, static members, the size, 0x30)
class NiMatrix3
{
public:
    NiMatrix3(const NiMatrix3& aRhs);
    NiMatrix3(const __m128& col0, const __m128& col1, const __m128& col2);
    NiMatrix3(const NiPoint3& col0, const NiPoint3& col1, const NiPoint3& col2);
    NiMatrix3(bool);
    NiMatrix3();

    static const NiMatrix3 ZERO;
    static const NiMatrix3 IDENTITY;

    NiPoint3 operator*(const NiPoint3& pt) const {
        NiPoint3 kRes;
        kRes.x = m_pEntry[0].m_pt[0] * pt.x + m_pEntry[0].m_pt[1] * pt.y;
        kRes.x += m_pEntry[0].m_pt[2] * pt.z;
        kRes.y = m_pEntry[1].m_pt[0] * pt.x;
        kRes.y += m_pEntry[1].m_pt[1] * pt.y;
        kRes.y += m_pEntry[1].m_pt[2] * pt.z;
        kRes.z = m_pEntry[2].m_pt[0] * pt.x;
        kRes.z += m_pEntry[2].m_pt[1] * pt.y;
        kRes.z += m_pEntry[2].m_pt[2] * pt.z;
        return kRes;
    }
    NiPoint4 m_pEntry[3];
};

namespace CombatMathUtilities
{
    class AABB;

// src: PDB 1.10.155 (base, the constructors with their parameter names, members at their offsets, the size, 0x60, gaps named by their offset)
    class Box : public CombatMathUtilities::ShapeT<CombatMathUtilities::Box>
    {
    public:
        Box(const NiPoint3& arPoint1, const NiPoint3& arPoint2, float afWidth, float afHeight);
        Box(const NiPoint3& arPoint, const NiPoint3& arMinOffset, const NiPoint3& arMaxOffset, float afRotation);
        Box(const NiPoint3& arCenter, const NiPoint3& arHalfExtents, const NiMatrix3& arOrientation);
        Box(const CombatMathUtilities::AABB& arAABB, const NiMatrix3& arOrientation);
        Box();

        unsigned char unknown004[0xc];
        NiMatrix3 Orientation;
        NiPoint3 Center;
        NiPoint3 HalfExtents;
        unsigned char unknown058[0x8];
    };
}

namespace CombatMathUtilities
{
static __forceinline float AxisDistSq(float fValue, float fMin, const float& fHalf) {
    if (!(fValue >= fMin))
        return (fMin - fValue) * (fMin - fValue);
    else if (fValue > fHalf)
        return (fValue - fHalf) * (fValue - fHalf);
    return 0.0f;
}

static __forceinline float SquareOuterAxis(float fValue, float fMin, const float& fHalf) {
    if (!(fValue >= fMin))
        return (fMin - fValue) * (fMin - fValue);
    else if (fValue > fHalf)
        return (fValue - _mm_cvtss_f32(_mm_load_ss(&fHalf))) * (fValue - _mm_cvtss_f32(_mm_load_ss(&fHalf)));
    return 0.0f;
}

// src: PC_PDB_2019 0x1408c6f50
float CalculateDistanceSquared(const Box& arBox, const NiPoint3& arPoint) {
    NiPoint3 kLocal = arBox.Orientation * (arPoint - arBox.Center);
    NiPoint3 kMin;
    kMin.x = -arBox.HalfExtents.x;
    kMin.y = -_mm_cvtss_f32(_mm_load_ss(&arBox.HalfExtents.y));
    kMin.z = -_mm_cvtss_f32(_mm_load_ss(&arBox.HalfExtents.z));
    float fDist = AxisDistSq(kLocal.x, kMin.x, arBox.HalfExtents.x);
    fDist += SquareOuterAxis(kLocal.y, kMin.y, arBox.HalfExtents.y);
    return SquareOuterAxis(kLocal.z, kMin.z, arBox.HalfExtents.z) + fDist;
}
}
}   // namespace f4m_1408c6f50
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
