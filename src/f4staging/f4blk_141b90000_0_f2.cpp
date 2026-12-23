// src/f4staging/f4blk_141b90000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <cmath>
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x141b90110
namespace f4m_141b90110 {
struct BasisMatrix {
    float entries[3][4];
};

BasisMatrix* FUN_141b90110(const BasisMatrix* matrix, BasisMatrix* result, const BasisMatrix* basis)
{
    BasisMatrix product;
    for (unsigned column = 0; column < 3; ++column) {
        for (unsigned row = 0; row < 3; ++row) {
            product.entries[row][column] = 0.0f;
            for (unsigned k = 0; k < 3; ++k)
                product.entries[row][column] += matrix->entries[row][k] * basis->entries[k][column];
        }
    }

    for (unsigned column = 0; column < 3; ++column) {
        for (unsigned row = 0; row < 3; ++row) {
            result->entries[row][column] = 0.0f;
            for (unsigned k = 0; k < 3; ++k)
                result->entries[row][column] += product.entries[k][column] * basis->entries[k][row];
        }
    }
    return result;
}
}   // namespace f4m_141b90110

// @f4 0x141b906a0
namespace f4m_141b906a0 {
// src: PC_PDB_2019 (NiMath)
float NiFastATan2(float fY, float fX);

// NI_HALF_PI (Gamebryo NiMath constant)
extern const float DAT_143848800;

// src: Gamebryo NiMath (NiASin: clamps the argument to [-1, 1])
inline float NiASin(float fValue, float fHalfPi)
{
    if (-1.0f < fValue)
    {
        if (fValue < 1.0f)
            return asinf(fValue);
        else
            return fHalfPi;
    }
    else
    {
        return -fHalfPi;
    }
}

// src: PC_PDB_2019 (NiMatrix3)
class NiMatrix3
{
public:
    bool ToEulerAnglesXYZ(float& rfXAngle, float& rfYAngle, float& rfZAngle) const;

    float m_pEntry[3][4];   // rows padded to 16 bytes
};

// src: PC_PDB_2019 0x141b906a0
// Splits the rotation into X, Y and Z Euler angles; false when the solution is not unique (gimbal lock).
bool NiMatrix3::ToEulerAnglesXYZ(float& rfXAngle, float& rfYAngle, float& rfZAngle) const
{
    const float fHalfPi = DAT_143848800;
    rfYAngle = -NiASin(m_pEntry[2][0], fHalfPi);
    if (rfYAngle < fHalfPi)
    {
        if (rfYAngle > -fHalfPi)
        {
            rfXAngle = -NiFastATan2(-m_pEntry[2][1], m_pEntry[2][2]);
            rfZAngle = -NiFastATan2(-m_pEntry[1][0], m_pEntry[0][0]);
            return true;
        }
        else
        {
            // Not a unique solution.
            float fRmY = NiFastATan2(m_pEntry[0][1], m_pEntry[1][1]);
            rfZAngle = 0.0f;
            rfXAngle = fRmY - rfZAngle;
            return false;
        }
    }
    else
    {
        float fRpY = NiFastATan2(m_pEntry[0][1], m_pEntry[1][1]);
        rfZAngle = 0.0f;
        rfXAngle = rfZAngle - fRpY;
        return false;
    }
}
}   // namespace f4m_141b906a0

// @f4 0x141b907b0
namespace f4m_141b907b0 {
// src: PC_PDB_2019 0x141b907b0

extern const float DAT_143848800;

float NiFastATan2(float fA, float fB);

class NiMatrix3 {
public:
    float m_pEntry[3][4];

    bool ToEulerAnglesXZY(float& rfXAngle, float& rfZAngle,
        float& rfYAngle) const;
};

bool NiMatrix3::ToEulerAnglesXZY(float& rfXAngle, float& rfZAngle,
    float& rfYAngle) const
{
    float fHalfPi = DAT_143848800;

    float fSinZ = m_pEntry[1][0];
    float fZ;
    if (fSinZ > -1.0f) {
        if (fSinZ < 1.0f) {
            fZ = asinf(fSinZ);
        } else {
            fZ = fHalfPi;
        }
    } else {
        fZ = -fHalfPi;
    }

    rfZAngle = fZ;
    float fX;
    if (fZ < fHalfPi) {
        if (fZ > -fHalfPi) {
            rfXAngle = -NiFastATan2(m_pEntry[1][2], m_pEntry[1][1]);
            rfYAngle = -NiFastATan2(m_pEntry[2][0], m_pEntry[0][0]);
            return true;
        }
        float fB = m_pEntry[2][2];
        float fA = -m_pEntry[0][2];
        fX = NiFastATan2(fA, fB);
    } else {
        float fB = m_pEntry[2][2];
        float fA = -m_pEntry[0][2];
        fX = -NiFastATan2(fA, fB);
    }
    rfYAngle = 0.0f;
    rfXAngle = fX;
    return false;
}
}   // namespace f4m_141b907b0

// @f4 0x141b908b0
namespace f4m_141b908b0 {
// src: PC_PDB_2019 0x141b908b0

// NI_HALF_PI
extern float DAT_143848800;

float NiFastATan2(float fY, float fX);

inline float NiASin(float fValue)
{
    if (-1.0f < fValue)
    {
        if (fValue < 1.0f)
            return asinf(fValue);
        else
            return DAT_143848800;
    }
    else
    {
        return -DAT_143848800;
    }
}

class NiMatrix3
{
public:
    bool ToEulerAnglesYXZ(float& rfYAngle, float& rfXAngle, float& rfZAngle) const;

    float m_pEntry[3][4];
};

bool NiMatrix3::ToEulerAnglesYXZ(float& rfYAngle, float& rfXAngle, float& rfZAngle) const
{
    float fHalfPi = DAT_143848800;
    rfXAngle = NiASin(m_pEntry[2][1]);
    if (rfXAngle < fHalfPi)
    {
        if (rfXAngle > -fHalfPi)
        {
            rfYAngle = -NiFastATan2(m_pEntry[2][0], m_pEntry[2][2]);
            rfZAngle = -NiFastATan2(m_pEntry[0][1], m_pEntry[1][1]);
            return true;
        }
        else
        {
            float fRmY = NiFastATan2(-m_pEntry[1][0], m_pEntry[0][0]);
            rfZAngle = 0.0f;
            rfYAngle = fRmY;
            return false;
        }
    }
    else
    {
        float fRpY = NiFastATan2(-m_pEntry[1][0], m_pEntry[0][0]);
        rfZAngle = 0.0f;
        rfYAngle = -fRpY;
        return false;
    }
}
}   // namespace f4m_141b908b0

// @f4 0x141b909b0
namespace f4m_141b909b0 {
struct Mat3_141b909b0
{
	float m00, m01, m02, pad03;
	float m10, m11, m12, pad13;
	float m20, m21, m22, pad23;
};

extern float DAT_143848800;		// half pi
extern float DAT_142c4b1f0;		// -1
extern float DAT_142c48d60;		// 1

float FUN_141ba8930(float y, float x);

static inline float ClampedASin_141b909b0(float value, float halfPi)
{
	if (value > DAT_142c4b1f0)
	{
		if (value < DAT_142c48d60)
			return asinf(value);
		return halfPi;
	}
	return -halfPi;
}

bool FUN_141b909b0(const Mat3_141b909b0* m, float* a, float* b, float* c)
{
	float halfPi = DAT_143848800;
	float y = -ClampedASin_141b909b0(m->m01, halfPi);
	*b = y;
	if (!(y >= halfPi))
	{
		if (y > -halfPi)
		{
			*a = -FUN_141ba8930(-m->m02, m->m00);
			*c = -FUN_141ba8930(-m->m21, m->m11);
			return true;
		}
		float r = FUN_141ba8930(m->m12, m->m22);
		*c = 0;
		*a = r;
		return false;
	}
	float r = -FUN_141ba8930(m->m12, m->m22);
	*c = 0;
	*a = r;
	return false;
}
}   // namespace f4m_141b909b0

// @f4 0x141b90ac0
namespace f4m_141b90ac0 {
extern float DAT_143848800;
float NiFastATan2(float y, float x);

struct NiPoint4
{
    float x, y, z, w;
};

class NiMatrix3
{
public:
    bool ToEulerAnglesZYX(float& rfZAngle, float& rfYAngle, float& rfXAngle) const;

    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 0x141b90ac0
bool NiMatrix3::ToEulerAnglesZYX(float& rfZAngle, float& rfYAngle, float& rfXAngle) const
{
    const float halfPi = DAT_143848800;
    float s = m_pEntry[0].z;
    float y;
    if (s > -1.0f) {
        if (s < 1.0f)
            y = asinf(s);
        else
            y = halfPi;
    } else {
        y = -halfPi;
    }
    rfYAngle = y;

    float z;
    if (y < halfPi) {
        if (y > -halfPi) {
            rfZAngle = -NiFastATan2(m_pEntry[0].y, m_pEntry[0].x);
            rfXAngle = -NiFastATan2(m_pEntry[1].z, m_pEntry[2].z);
            return true;
        }
        z = NiFastATan2(-m_pEntry[1].x, m_pEntry[2].x);
    } else {
        z = -NiFastATan2(-m_pEntry[1].x, m_pEntry[2].x);
    }
    rfXAngle = 0.0f;
    rfZAngle = z;
    return false;
}
}   // namespace f4m_141b90ac0

// @f4 0x141b90cb0
namespace f4m_141b90cb0 {
extern const float DAT_143848800;  // pi/2
extern const float DAT_142c4b1f0;  // -1.0f
extern const float DAT_142c48d60;  // 1.0f
extern const float DAT_142c49190;  // sign bit

class NiMatrix3
{
public:
    bool SlowToEulerAngleZXY(NiPoint3& angles) const;

    float m00;  // 00
    float m01;  // 04
    float m02;  // 08
    float pad0c;
    float m10;  // 10
    float m11;  // 14
    float m12;  // 18
    float pad1c;
    float m20;  // 20
    float m21;  // 24
    float m22;  // 28
    float pad2c;
};

// src: PC_PDB_2019 0x141b90cb0
bool NiMatrix3::SlowToEulerAngleZXY(NiPoint3& angles) const
{
    __m128 halfPi = _mm_load_ss(&DAT_143848800);
    __m128 sign = _mm_load_ss(&DAT_142c49190);

    float v = m12;
    float x;
    if (v > DAT_142c4b1f0)
    {
        if (v < DAT_142c48d60)
            x = asinf(v);
        else
            x = _mm_cvtss_f32(halfPi);
    }
    else
        x = -_mm_cvtss_f32(halfPi);
    x = -x;
    angles.x = x;

    if (x < _mm_cvtss_f32(halfPi))
    {
        float negHalfPi = -_mm_cvtss_f32(halfPi);
        if (x > negHalfPi)
        {
            angles.z = -atan2f(-m10, m11);
            angles.y = -atan2f(-m02, m22);
            return true;
        }
        float a0 = m00;
        float b0 = m20;
        angles.y = 0.0f;
        angles.z = atan2f(b0, a0);
        return false;
    }
    float a1 = m00;
    float b1 = m20;
    angles.y = 0.0f;
    angles.z = -atan2f(b1, a1);
    return false;
}
}   // namespace f4m_141b90cb0
