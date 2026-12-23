// src/f4staging/f4blk_141b90000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cmath>
#include <xmmintrin.h>
#include <math.h>

// @f4 0x141b92d80
namespace f4m_141b92d80 {
class __declspec(align(16)) NiPoint4
{
public:
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

extern "C" const __m128 DAT_142c5aeb0;
extern "C" const __m128 DAT_142c5aec0;
extern "C" const __m128 DAT_142c5aed0;

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];

protected:
    bool Tridiagonal(float* const afDiag, float* const afSubd);
};

// src: PC_PDB_2019 0x141b92d80
bool NiMatrix3::Tridiagonal(float* const afDiag, float* const afSubd)
{
    // Householder reduction T = Q^t M Q
    float fM00 = m_pEntry[0].x;
    float fM01 = m_pEntry[1].x;
    float fM02 = m_pEntry[2].x;
    float fM11 = m_pEntry[1].y;
    float fM12 = m_pEntry[2].y;
    float fM22 = m_pEntry[2].z;

    afDiag[0] = fM00;
    if (fabsf(fM02) >= 1e-8f)
    {
        afSubd[0] = sqrtf(fM01 * fM01 + fM02 * fM02);
        float fInvLength = 1.0f / afSubd[0];
        fM01 *= fInvLength;
        fM02 *= fInvLength;
        float fQ = 2.0f * fM01 * fM12 + fM02 * (fM22 - fM11);
        afDiag[1] = fM11 + fM02 * fQ;
        afDiag[2] = fM22 - fM02 * fQ;
        afSubd[1] = fM12 - fM01 * fQ;

        m_pEntry[0].Set(1.0f, 0.0f, 0.0f, 0.0f);
        m_pEntry[1].Set(0.0f, fM01, fM02, 0.0f);
        m_pEntry[2].Set(0.0f, fM02, -fM01, 0.0f);
        return true;
    }

    afDiag[1] = fM11;
    afDiag[2] = fM22;
    afSubd[0] = fM01;
    afSubd[1] = fM12;
    // identity rows, loaded together as in the SIMD identity setter
    __m128 row0 = DAT_142c5aeb0;
    __m128 row1 = DAT_142c5aec0;
    __m128 row2 = DAT_142c5aed0;
    _mm_store_ps(&m_pEntry[0].x, row0);
    _mm_store_ps(&m_pEntry[1].x, row1);
    _mm_store_ps(&m_pEntry[2].x, row2);
    return false;
}
}   // namespace f4m_141b92d80

// @f4 0x141b92ed0
namespace f4m_141b92ed0 {
bool FUN_141b92ed0(float basis[][4], float diagonal[3], float subdiagonal[2]) {
    for (int iteration = 0; iteration < 32; ++iteration) {
        float c, s, previous, sum;
        // A negligible subdiagonal leaves at most one two-dimensional block.
        sum = fabsf(diagonal[0]) + fabsf(diagonal[1]);
        if (fabsf(subdiagonal[0]) + sum == sum) {
            subdiagonal[0] = 0.0f;
            sum = fabsf(diagonal[1]) + fabsf(diagonal[2]);
            if (fabsf(subdiagonal[1]) + sum != sum) {
                float delta = diagonal[1] - diagonal[2];
                sum = diagonal[1] + diagonal[2];
                float root = sqrtf(delta * delta + 4.0f * subdiagonal[1] * subdiagonal[1]);
                float lower = 0.5f * (sum - root);
                float upper = 0.5f * (sum + root);

                if (delta >= 0.0f) {
                    c = subdiagonal[1];
                    s = diagonal[1] - lower;
                } else {
                    c = diagonal[2] - lower;
                    s = subdiagonal[1];
                }
                float inverseLength = 1.0f / sqrtf(c * c + s * s);
                c *= inverseLength;
                s *= inverseLength;

                for (int axis = 0; axis < 3; ++axis) {
                    previous = basis[2][axis];
                    basis[2][axis] = s * basis[1][axis] + c * previous;
                    basis[1][axis] = c * basis[1][axis] - s * previous;
                }

                diagonal[1] = lower;
                diagonal[2] = upper;
            }
            subdiagonal[1] = 0.0f;
            return true;
        }
        sum = fabsf(diagonal[1]) + fabsf(diagonal[2]);
        if (fabsf(subdiagonal[1]) + sum == sum) {
            subdiagonal[1] = 0.0f;
            sum = fabsf(diagonal[0]) + fabsf(diagonal[1]);
            if (fabsf(subdiagonal[0]) + sum != sum) {
                float delta = diagonal[0] - diagonal[1];
                sum = diagonal[0] + diagonal[1];
                float root = sqrtf(delta * delta + 4.0f * subdiagonal[0] * subdiagonal[0]);
                float lower = 0.5f * (sum - root);
                float upper = 0.5f * (sum + root);

                if (delta >= 0.0f) {
                    c = subdiagonal[0];
                    s = diagonal[0] - lower;
                } else {
                    c = diagonal[1] - lower;
                    s = subdiagonal[0];
                }
                float inverseLength = 1.0f / sqrtf(c * c + s * s);
                c *= inverseLength;
                s *= inverseLength;

                for (int axis = 0; axis < 3; ++axis) {
                    previous = basis[1][axis];
                    basis[1][axis] = s * basis[0][axis] + c * previous;
                    basis[0][axis] = c * basis[0][axis] - s * previous;
                }

                diagonal[0] = lower;
                diagonal[1] = upper;
            }
            subdiagonal[0] = 0.0f;
            return true;
        }
        // Apply the implicit shift, then accumulate both rotations in the basis.
        float ratio = (diagonal[1] - diagonal[0]) / (2.0f * subdiagonal[0]);
        float rootLength = sqrtf(1.0f + ratio * ratio);
        float offDiagonal = subdiagonal[1];
        float shiftedDiagonal = diagonal[2] - diagonal[0];
        if (ratio >= 0.0f)
            shiftedDiagonal += subdiagonal[0] / (ratio + rootLength);
        else
            shiftedDiagonal += subdiagonal[0] / (ratio - rootLength);

        if (fabsf(offDiagonal) >= fabsf(shiftedDiagonal)) {
            c = shiftedDiagonal / offDiagonal;
            s = 1.0f / sqrtf(1.0f + c * c);
            c *= s;
        } else {
            s = offDiagonal / shiftedDiagonal;
            c = 1.0f / sqrtf(1.0f + s * s);
            s *= c;
        }

        for (int axis = 0; axis < 3; ++axis) {
            previous = basis[2][axis];
            basis[2][axis] = s * basis[1][axis] + c * previous;
            basis[1][axis] = c * basis[1][axis] - s * previous;
        }

        float correction = (diagonal[1] - diagonal[2]) * s + 2.0f * subdiagonal[1] * c;
        float projectedOffDiagonal = c * subdiagonal[0];
        offDiagonal = s * subdiagonal[0];
        shiftedDiagonal = c * correction - subdiagonal[1];
        correction *= s;
        if (fabsf(offDiagonal) >= fabsf(shiftedDiagonal)) {
            ratio = shiftedDiagonal / offDiagonal;
            rootLength = sqrtf(1.0f + ratio * ratio);
            subdiagonal[1] = offDiagonal * rootLength;
            s = 1.0f / rootLength;
            c = ratio * s;
        } else {
            ratio = offDiagonal / shiftedDiagonal;
            rootLength = sqrtf(1.0f + ratio * ratio);
            subdiagonal[1] = shiftedDiagonal * rootLength;
            c = 1.0f / rootLength;
            s = ratio * c;
        }

        for (int axis = 0; axis < 3; ++axis) {
            previous = basis[1][axis];
            basis[1][axis] = s * basis[0][axis] + c * previous;
            basis[0][axis] = c * basis[0][axis] - s * previous;
        }

        float middle = diagonal[1] - correction;
        diagonal[2] += correction;
        correction = (diagonal[0] - middle) * s + 2.0f * projectedOffDiagonal * c;
        subdiagonal[0] = c * correction - projectedOffDiagonal;
        correction *= s;
        diagonal[1] = middle + correction;
        diagonal[0] -= correction;
    }
    return false;
}
}   // namespace f4m_141b92ed0
