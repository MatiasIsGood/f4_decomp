// src/f4staging/f4blk_141250000_6_f2_mnipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x141256e10
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141256e10 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

inline NiPoint3 Cross(const NiPoint3& arA, const NiPoint3& arB)
{
    return NiPoint3(arA.y * arB.z - arA.z * arB.y, arA.z * arB.x - arA.x * arB.z, arA.x * arB.y - arA.y * arB.x);
}

inline NiPoint3 UnitCross(const NiPoint3& arA, const NiPoint3& arB)
{
    NiPoint3 kResult = Cross(arA, arB);
    kResult.UnitizeGetLength();
    return kResult;
}

extern const NiPoint3 DAT_1438487c0;   // world up

struct NiPoint4 {
    NiPoint4() {}
    explicit NiPoint4(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z), w(0.0f) {}
    __m128 Packed() const { return _mm_load_ps(&x); }
    NiPoint4& operator=(const NiPoint4& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        w = arOther.w;
        return *this;
    }

    float x;   // 0x0
    float y;   // 0x4
    float z;   // 0x8
    float w;   // 0xc
};

class __declspec(align(16)) NiMatrix3 {
public:
    NiMatrix3() {}
    NiMatrix3(const NiPoint3& arRight, const NiPoint3& arDirection, const NiPoint3& arUp)
    {
        entry[0] = NiPoint4(arRight);
        entry[1] = NiPoint4(arDirection);
        entry[2] = NiPoint4(arUp);
    }

    void FromEulerAnglesZXY(float afZ, float afX, float afY);

    NiMatrix3 operator*(const NiMatrix3& arMat) const
    {
        NiMatrix3 result;
        __m128 axis0 = entry[0].Packed();
        __m128 axis1 = entry[1].Packed();
        __m128 axis2 = entry[2].Packed();
        __m128 row0 = arMat.entry[0].Packed();
        __m128 row1 = arMat.entry[1].Packed();
        __m128 x0 = _mm_mul_ps(_mm_shuffle_ps(row0, row0, 0x00), axis0);
        __m128 x1 = _mm_mul_ps(_mm_shuffle_ps(row1, row1, 0x00), axis0);
        __m128 y0 = _mm_mul_ps(_mm_shuffle_ps(row0, row0, 0x55), axis1);
        __m128 y1 = _mm_mul_ps(_mm_shuffle_ps(row1, row1, 0x55), axis1);
        __m128 z0 = _mm_mul_ps(_mm_shuffle_ps(row0, row0, 0xaa), axis2);
        __m128 z1 = _mm_mul_ps(_mm_shuffle_ps(row1, row1, 0xaa), axis2);
        // Q14: row 0 starts as its x term in the product and is read back; adding x0 directly gives the same values,
        // but the game's schedule copies row0 for the x term before the y term only with this form
        _mm_store_ps(&result.entry[0].x, x0);
        __m128 sum0 = _mm_add_ps(y0, _mm_load_ps(&result.entry[0].x));
        __m128 sum1 = _mm_add_ps(y1, x1);
        __m128 out0 = _mm_add_ps(sum0, z0);
        _mm_store_ps(&result.entry[0].x, out0);
        __m128 out1 = _mm_add_ps(sum1, z1);
        _mm_store_ps(&result.entry[1].x, out1);
        __m128 row2 = arMat.entry[2].Packed();
        __m128 x2 = _mm_mul_ps(_mm_shuffle_ps(row2, row2, 0x00), axis0);
        __m128 y2 = _mm_mul_ps(_mm_shuffle_ps(row2, row2, 0x55), axis1);
        __m128 z2 = _mm_mul_ps(_mm_shuffle_ps(row2, row2, 0xaa), axis2);
        __m128 sum2 = _mm_add_ps(y2, x2);
        __m128 out2 = _mm_add_ps(sum2, z2);
        _mm_store_ps(&result.entry[2].x, out2);
        return result;
    }

    NiPoint4 entry[3];   // 0x0
};

class NiQuaternion {
public:
    void FromRotation(const NiMatrix3& arRotation);

    float m_fW;   // 0x0
    float m_fX;   // 0x4
    float m_fY;   // 0x8
    float m_fZ;   // 0xc
};

class VATS {
public:
    void GetTargetPos(NiPoint3& arPosition) const;
};

extern VATS* DAT_1458e2a30;   // VATS singleton

struct BSTPoint3 {
    float x;   // 0x0
    float y;   // 0x4
    float z;   // 0x8
};

class TESCameraState {
public:
    virtual ~TESCameraState();

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint32_t uiId;      // 0x20
    uint32_t uiUnk24;   // 0x24
};

class VATSCameraState : public TESCameraState {
public:
    virtual void GetRotation(NiQuaternion& arRotation) const;

    void* pCollisionRig;          // 0x28 (CameraCollisionRig)
    BSTPoint3 VATSRotation;       // 0x30
    NiPoint3 VATSTranslation;     // 0x3c
    void* pPrevCamLocationObj;    // 0x48
};

// src: PC_PDB_2019 0x141256e10
void VATSCameraState::GetRotation(NiQuaternion& arRotation) const
{
    NiPoint3 kUp = DAT_1438487c0;
    const NiPoint3 kTranslation = VATSTranslation;
    NiPoint3 vatsTargetPos;
    DAT_1458e2a30->GetTargetPos(vatsTargetPos);
    NiPoint3 kDirection(kTranslation.x - vatsTargetPos.x, kTranslation.y - vatsTargetPos.y, kTranslation.z - vatsTargetPos.z);
    kDirection.UnitizeGetLength();
    NiPoint3 kRight = UnitCross(kUp, kDirection);
    NiPoint3 kNormal = UnitCross(kDirection, kRight);
    NiMatrix3 vatsCameraRot(kRight, -kDirection, kNormal);
    NiMatrix3 resultRot;
    resultRot.FromEulerAnglesZXY(VATSRotation.z, VATSRotation.x, VATSRotation.y);
    vatsCameraRot = vatsCameraRot * resultRot;
    arRotation.FromRotation(vatsCameraRot);
}
}   // namespace f4m_141256e10
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
