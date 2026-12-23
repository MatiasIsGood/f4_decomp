// src/f4staging/f4blk_1401f0000_f_f2_mnipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include <xmmintrin.h>

// @f4 0x1401ff200
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_1401ff200 {
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PDB 1.10.155 0x1401ff200 (function name and parameter)
// src: PDB 1.10.155 (class, struct, enum, member, method and parameter names, the layouts of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (base, the conversion to __m128, the constructor from __m128, the operators and SqrLength; the size, 0x10)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& arRhs) { x = arRhs.x; y = arRhs.y; z = arRhs.z; }
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(reinterpret_cast<float*>(this), aRhs); }

    operator __m128() const { return _mm_load_ps(reinterpret_cast<const float*>(this)); }

    NiPoint3A operator*(float fScalar) const { return NiPoint3A(_mm_mul_ps(*this, _mm_set1_ps(fScalar))); }
    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(*this, pt)); }
    NiPoint3A operator-(const NiPoint3A& pt) const;
    NiPoint3A& operator+=(const NiPoint3A& pt);

    float SqrLength() const;
};

// src: PDB 1.10.155 (member)
class NiMatrix3
{
public:
    NiPoint3A operator*(const NiPoint3& pt) const
    {
        NiPoint3A result;
        result.x = pt.x * m_pEntry[0].m_pt[0] + pt.y * m_pEntry[1].m_pt[0] + pt.z * m_pEntry[2].m_pt[0];
        result.y = pt.x * m_pEntry[0].m_pt[1] + pt.y * m_pEntry[1].m_pt[1] + pt.z * m_pEntry[2].m_pt[1];
        result.z = pt.x * m_pEntry[0].m_pt[2] + pt.y * m_pEntry[1].m_pt[2] + pt.z * m_pEntry[2].m_pt[2];
        return result;
    }

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members and the point product)
class NiTransform
{
public:
    NiPoint3A operator*(const NiPoint3& arPoint) const
    {
        return (m_Rotate * arPoint) * m_fScale + NiPoint3A(m_Translate);
    }

    NiMatrix3 m_Rotate;    // 00
    NiPoint3 m_Translate;  // 30
    float m_fScale;        // 3c
};

// src: PDB 1.10.155 (members)
class NiQuaternion
{
public:
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

namespace BSConnectPoint
{
// src: PDB 1.10.155 (base and members; the size, 0x38)
class Parent : public BSIntrusiveRefCounted
{
public:
    BSFixedString ParentName;  // 08
    BSFixedString Name;        // 10
    NiQuaternion Rot;          // 18
    NiPoint3 Pos;              // 28
    float fScale;              // 34
};
}

// src: PDB 1.10.155 (struct BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155 (member and the assignment's parameter)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther);

    T* pPtr;
};

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

namespace
{
// src: PDB 1.10.155 (enumeration, the enumerators)
enum SnappedReferencePointStatusEnum
{
    SRPS_NO_REFERENCE = 0,
    SRPS_NO_SNAP_POINT = 1,
    SRPS_SNAP_POINT_FOUND = 2,
    SRPS_NON_REFERENCE_HIT = 3,
    SRPS_COUNT = 4
};

// src: PDB 1.10.155 (members; the size, 0x10)
struct SnappedReferencePointStatus
{
    SnappedReferencePointStatusEnum Status;                                                                 // 00
    uint8_t unknown004[0x4];
    BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> spFoundSnapPoint;  // 08
};

// src: PC_PDB_2019 0x1401fc4e0
bool IsValidSnapPoint(const BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>& arspItemConnectPoint);

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda inside `anonymous namespace'::GetSnappedReference: its captures in their order and its call operator)
class lambda_5a6045c16f6fe1a592ed05ef81bcbebb
{
public:
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>& arspItemSnapPoint) const;

    const NiTransform& detectRefTransf;
    const NiPoint3& arConnectPointWS;
    SnappedReferencePointStatus& arStatus;
};
}

// src: PDB 1.10.155 0x1401ff200 (the lambda's call operator)
BSContainer::ForEachResult lambda_5a6045c16f6fe1a592ed05ef81bcbebb::operator()(
    const BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>& arspItemSnapPoint) const
{
    if (IsValidSnapPoint(arspItemSnapPoint))
    {
        NiPoint3 kConnectPointWS = detectRefTransf * arspItemSnapPoint.pPtr->Pos;  // Q14: the transformed snap point, kept for the bytes (the PDB lists no such local); 345 B with it, 379 B without
        NiPoint3 kDiffWS = kConnectPointWS - arConnectPointWS;  // Q14: the difference to the connect point, kept for the bytes (the PDB lists no such local); 345 B with it, 372 B without
        if (kDiffWS.Dot(kDiffWS) < 4.0f)
        {
            arStatus.Status = SRPS_SNAP_POINT_FOUND;
            arStatus.spFoundSnapPoint = arspItemSnapPoint;
        }
    }

    return arStatus.Status == SRPS_SNAP_POINT_FOUND ? BSContainer::Stop : BSContainer::Continue;
}
}   // namespace f4m_1401ff200
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
