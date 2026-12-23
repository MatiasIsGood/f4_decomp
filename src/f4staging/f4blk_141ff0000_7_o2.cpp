// src/f4staging/f4blk_141ff0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141ff74a0
namespace f4m_141ff74a0 {
typedef hkcdPlanarGeometryPrimitives::Plane Plane;
typedef hkSimdInt<256> Determinant;
typedef hkSimdInt<512> Product;

// Compare the absolute X to Y ratios of AB and BC without dividing by W.
int FUN_141ff74a0(const Plane (&planesA)[3], const Plane (&planesB)[3],
                  const Plane (&planesC)[3], int axisX, int axisY) {
    Determinant ax, ay, bx, by, bw, cx, cy;
    Product abX, abY, bcX, bcY;
    {
        Determinant cw;
        Product awBy;
        {
            Determinant aw;
            Determinant *coords[3] = { 0 };
            coords[axisX] = &ax;
            coords[axisY] = &ay;
            hkcdPlanarGeometryPredicates::computeIntersectionDeterminants(
                planesA, coords[0], coords[1], coords[2], &aw);

            coords[axisX] = &bx;
            coords[axisY] = &by;
            hkcdPlanarGeometryPredicates::computeIntersectionDeterminants(
                planesB, coords[0], coords[1], coords[2], &bw);

            coords[axisX] = &cx;
            coords[axisY] = &cy;
            hkcdPlanarGeometryPredicates::computeIntersectionDeterminants(
                planesC, coords[0], coords[1], coords[2], &cw);

            abX.setMul(bw, ax);
            abX.subMul(aw, bx);
            abX.setAbs(abX);
            abY.setMul(bw, ay);
            awBy.setMul(aw, by);
        }
        abY.setSub(abY, awBy);
        abY.setAbs(abY);

        bcX.setMul(cw, bx);
        bcX.subMul(bw, cx);
        bcX.setAbs(bcX);
        bcY.setMul(cw, by);
    }
    bcY.subMul(bw, cy);
    bcY.setAbs(bcY);
    return Product::compareFractions(abX, abY, bcX, bcY);
}
}   // namespace f4m_141ff74a0

// @f4 0x141ff7f00
namespace f4m_141ff7f00 {
struct hkSimdInt128 {
    __m128i m_value;
};

struct hkInt128Vector4 {
    hkSimdInt128 m_x;
    hkSimdInt128 m_y;
    hkSimdInt128 m_z;
    hkSimdInt128 m_w;
};

struct hkVector4fComparison {
    __m128 m_mask;
};

extern "C" void FUN_141f21140(void* result, const void* a, const void* b);

struct hkInt128Vector4Target : hkInt128Vector4 {
    // src: PC_PDB_2019 0x141ff7f00
    hkVector4fComparison const less(hkInt128Vector4 const& v) const;
};

hkVector4fComparison const hkInt128Vector4Target::less(hkInt128Vector4 const& v) const
{
    __m128i amb[4];
    FUN_141f21140(&amb[0], &m_x, &v.m_x);
    FUN_141f21140(&amb[1], &m_y, &v.m_y);
    FUN_141f21140(&amb[2], &m_z, &v.m_z);

    __m128i t0 = _mm_unpackhi_epi32(amb[1], amb[0]);
    __m128i t1 = _mm_unpackhi_epi32(amb[3], amb[2]);
    __m128 t2 = _mm_shuffle_ps(_mm_castsi128_ps(t0), _mm_castsi128_ps(t1), 0xbb);

    hkVector4fComparison result;
    result.m_mask = _mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(t2), 31));
    return result;
}
}   // namespace f4m_141ff7f00
