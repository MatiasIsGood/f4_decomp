// src/f4staging/f4blk_1424e0000_a_f2_mnipoint3copy-nipoint3math-nipoint3-nipoint4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include <xmmintrin.h>

// @f4 0x1424eace0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace f4m_1424eace0 {
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern const __m128 DAT_142c48f50;

static __forceinline void SetRow(NiPoint4& row, const NiPoint3& axis) {
    row.Set(axis.x, axis.y, axis.z, 0.0f);
}

static __forceinline void SetBasis(NiMatrix3& basis, const NiPoint3& right, const NiPoint3& direction,
                                   NiPoint3 normal) {
    SetRow(basis.m_pEntry[0], right);
    SetRow(basis.m_pEntry[1], direction);
    SetRow(basis.m_pEntry[2], normal);
}

static __forceinline __m128 Packed(const NiPoint4& row) { return _mm_load_ps(row.m_pt); }

static __forceinline NiMatrix3 Transposed(const NiMatrix3& input) {
    NiMatrix3 result;
    const NiPoint4* entry = input.m_pEntry;
    __m128 row0 = Packed(entry[0]);
    __m128 row1 = Packed(entry[1]);
    __m128 row2 = Packed(entry[2]);
    __m128 ab = _mm_shuffle_ps(row0, row1, 0x44);
    __m128 highAB = _mm_shuffle_ps(row0, row1, 0xee);
    __m128 cd = _mm_shuffle_ps(row2, DAT_142c48f50, 0x44);
    __m128 highCD = _mm_shuffle_ps(row2, DAT_142c48f50, 0xee);
    _mm_store_ps(result.m_pEntry[0].m_pt, _mm_shuffle_ps(ab, cd, 0x88));
    _mm_store_ps(result.m_pEntry[1].m_pt, _mm_shuffle_ps(ab, cd, 0xdd));
    _mm_store_ps(result.m_pEntry[2].m_pt, _mm_shuffle_ps(highAB, highCD, 0x88));
    return result;
}

static __forceinline __m128 Rotate(const NiMatrix3& matrix, __m128 rightAxis, __m128 v) {
    const NiPoint4* entry = matrix.m_pEntry;
    __m128 x = _mm_mul_ps(rightAxis, _mm_shuffle_ps(v, v, 0));
    __m128 y = _mm_mul_ps(Packed(entry[1]), _mm_shuffle_ps(v, v, 0x55));
    __m128 z = _mm_mul_ps(Packed(entry[2]), _mm_shuffle_ps(v, v, 0xaa));
    return _mm_add_ps(_mm_add_ps(x, y), z);
}

static __forceinline NiPoint4 MakeRow(__m128 v) {
    NiPoint4 row;
    row.v.x = v.m128_f32[0];
    row.v.y = v.m128_f32[1];
    row.v.z = v.m128_f32[2];
    row.v.w = v.m128_f32[3];
    return row;
}

static __forceinline void SetRow(NiPoint4& row, __m128 v) { row = MakeRow(v); }

static __forceinline void MultiplyRow(NiPoint4& dest, const NiPoint4& source, const NiMatrix3& right, __m128 rightAxis) {
    __m128 v = Packed(source);
    SetRow(dest, Rotate(right, rightAxis, v));
}

static __forceinline NiMatrix3 Multiply(const NiMatrix3& left, const NiMatrix3& right) {
    NiMatrix3 result;
    __m128 rightAxis = Packed(right.m_pEntry[0]);

    __m128 v = Packed(left.m_pEntry[0]);
    const NiPoint4* entry = right.m_pEntry;
    const __m128& direction = Packed(entry[1]);
    const __m128& xScale = _mm_shuffle_ps(v, v, 0);
    __m128 x = _mm_mul_ps(rightAxis, xScale);
    __m128 y = _mm_mul_ps(direction, _mm_shuffle_ps(v, v, 0x55));
    __m128 z = _mm_mul_ps(Packed(entry[2]), _mm_shuffle_ps(v, v, 0xaa));
    SetRow(result.m_pEntry[0], _mm_add_ps(_mm_add_ps(x, y), z));

    MultiplyRow(result.m_pEntry[1], left.m_pEntry[1], right, rightAxis);
    MultiplyRow(result.m_pEntry[2], left.m_pEntry[2], right, rightAxis);
    return result;
}

static __forceinline NiPoint3 UnitPerpendicular(const NiPoint3& a, const NiPoint3& b) {
    NiPoint3 normal(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
    normal.Unitize();
    return normal;
}

static __forceinline void CopyMatrix(NiMatrix3& dest, const NiMatrix3& source) {
    for (int i = 0; i < 3; ++i)
        dest.m_pEntry[i] = source.m_pEntry[i];
}

namespace MovementUtils {
// src: PC_PDB_2019 0x1424eace0
void ComputeRotationBetweenDirectionVectors(const NiPoint3& arFromUnitVec, const NiPoint3& arToUnitVec,
                                            NiMatrix3& arOutRot) {
    NiPoint3 fromRight = UnitPerpendicular(arFromUnitVec, NiPoint3::UNIT_Z);
    NiMatrix3 fromRot;
    SetBasis(fromRot, fromRight, arFromUnitVec, fromRight.Cross(arFromUnitVec));
    NiPoint3 toRight = UnitPerpendicular(arToUnitVec, NiPoint3::UNIT_Z);
    NiMatrix3 toRot;
    SetBasis(toRot, toRight, arToUnitVec, toRight.Cross(arToUnitVec));
    CopyMatrix(arOutRot, Multiply(Transposed(fromRot), toRot));
}
}
}   // namespace f4m_1424eace0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
