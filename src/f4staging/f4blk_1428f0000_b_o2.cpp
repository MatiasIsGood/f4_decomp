// src/f4staging/f4blk_1428f0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x1428fb040
namespace f4m_1428fb040 {
struct Vector {
    float x, y, z;
    Vector(float x, float y, float z) : x(x), y(y), z(z) {}
};

struct Matrix4 {
    float m[4][4];
    void setAxis(unsigned column, const Vector& axis) {
        m[0][column] = axis.x;
        m[1][column] = axis.y;
        m[2][column] = axis.z;
    }

    Matrix4() {
        m[0][0] = 1.0f;
        m[0][1] = 0.0f;
        m[0][2] = 0.0f;
        m[0][3] = 0.0f;
        m[1][0] = 0.0f;
        m[1][1] = 1.0f;
        m[1][2] = 0.0f;
        m[1][3] = 0.0f;
        m[2][0] = 0.0f;
        m[2][1] = 0.0f;
        m[2][2] = 1.0f;
        m[2][3] = 0.0f;
        m[3][0] = 0.0f;
        m[3][1] = 0.0f;
        m[3][2] = 0.0f;
        m[3][3] = 1.0f;
    }
};

Matrix4 FUN_1428fb040(float angle, float x, float y, float z) {
    Matrix4 result;
    if (angle == 0.0f || (x == 0.0f && y == 0.0f && z == 0.0f))
        return result;
    Vector axis(x, y, z);
    double squaredLength = x * x + y * y + z * z;
    if (squaredLength != 0.0) {
        double inverse = 1.0 / sqrt(squaredLength);
        axis.x = static_cast<float>(x * inverse);
        axis.y = static_cast<float>(y * inverse);
        axis.z = static_cast<float>(z * inverse);
    }
    float xy = axis.x * axis.y;
    float xz = axis.x * axis.z;
    float yz = axis.y * axis.z;
    const float c = cosf(angle);
    const float s = sinf(angle);
    const float t = 1.0f - c;
    float xx = axis.x * axis.x;
    float yy = axis.y * axis.y;
    float zz = axis.z * axis.z;
    result.setAxis(0, Vector(xx * t + c, t * xy + s * axis.z, t * xz - s * axis.y));
    result.setAxis(1, Vector(t * xy - s * axis.z, yy * t + c, t * yz + s * axis.x));
    result.setAxis(2, Vector(t * xz + s * axis.y, t * yz - s * axis.x, zz * t + c));
    result.m[0][3] = 0.0f;
    result.m[1][3] = 0.0f;
    result.m[2][3] = 0.0f;
    result.m[3][3] = 1.0f;
    return result;
}
}   // namespace f4m_1428fb040

// @f4 0x1428fb2d0
namespace f4m_1428fb2d0 {
namespace Umbra
{
class Matrix4x3
{
 public:
    Matrix4x3(float m00, float m01, float m02, float m03, float m10, float m11, float m12, float m13, float m20,
              float m21, float m22, float m23)
    {
        m[0][0] = m00;
        m[1][0] = m10;
        m[2][0] = m20;
        m[0][1] = m01;
        m[1][1] = m11;
        m[2][1] = m21;
        m[0][3] = m03;
        m[1][3] = m13;
        m[2][3] = m23;
        m[0][2] = m02;
        m[1][2] = m12;
        m[2][2] = m22;
    }

    float m[3][4];
};

class MatrixFactory
{
 public:
    static Matrix4x3 rotateX(float angle);
};

// src: PDB 1.10.155 0x1428fb2d0 (Umbra::MatrixFactory::rotateX)
Matrix4x3 MatrixFactory::rotateX(float angle)
{
    float s = sinf(angle);
    float c = cosf(angle);
    return Matrix4x3(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, c, s, 0.0f, 0.0f, -s, c, 0.0f);
}
}
}   // namespace f4m_1428fb2d0

// @f4 0x1428fb350
namespace f4m_1428fb350 {
// FUN_1428fb350: sets this 3x3 matrix (rows padded to four floats) to a rotation of a_angle
// radians about the Y axis. Returns the matrix.

struct PaddedMatrix3
{
    PaddedMatrix3* FUN_1428fb350(float a_angle);

    float m[3][4];
};

PaddedMatrix3* PaddedMatrix3::FUN_1428fb350(float a_angle)
{
    float s = sinf(a_angle);
    float c = cosf(a_angle);
    m[2][0] = s;
    m[0][3] = 0.0f;
    m[1][0] = 0.0f;
    m[2][3] = 0.0f;
    m[0][1] = 0.0f;
    m[2][1] = 0.0f;
    m[0][0] = c;
    m[2][2] = c;
    m[0][2] = -s;
    m[1][2] = 0.0f;
    m[1][3] = 0.0f;
    m[1][1] = 1.0f;
    return this;
}
}   // namespace f4m_1428fb350

// @f4 0x1428fb3c0
namespace f4m_1428fb3c0 {
struct Rotation_1428fb3c0
{
    float m[12];
};

Rotation_1428fb3c0* FUN_1428fb3c0(Rotation_1428fb3c0* r, float angle)
{
    float s = sinf(angle);
    float c = cosf(angle);
    r->m[4] = -s;
    r->m[1] = s;
    r->m[2] = r->m[3] = 0.0f;
    r->m[7] = r->m[8] = 0.0f;
    r->m[0] = c;
    r->m[5] = c;
    r->m[9] = 0.0f;
    r->m[6] = 0.0f;
    r->m[10] = 1.0f;
    r->m[11] = 0.0f;
    return r;
}
}   // namespace f4m_1428fb3c0

// @f4 0x1428fb680
namespace f4m_1428fb680 {
struct Vector3
{
    float x, y, z;

    Vector3(float xValue, float yValue, float zValue)
        : x(xValue), y(yValue), z(zValue) {}
};

struct Matrix3
{
    Vector3 row0, row1, row2;
    Vector3 FUN_1428fb680(const Vector3& v) const;
};

Vector3 Matrix3::FUN_1428fb680(const Vector3& v) const
{
    return Vector3(
        row0.x * v.x + row0.y * v.y + row0.z * v.z,
        row1.x * v.x + row1.y * v.y + row1.z * v.z,
        row2.x * v.x + row2.y * v.y + row2.z * v.z);
}
}   // namespace f4m_1428fb680

// @f4 0x1428fb710
namespace f4m_1428fb710 {
// Umbra math types.  // src: PDB 1.10.155
namespace Umbra {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Vector4 {
    float x;
    float y;
    float z;
    float w;
};

struct Matrix4x3 {
    Vector4 m[3];

    // Umbra::Matrix4x3::transform  // src: PDB 1.10.155
    Vector3 FUN_1428fb710(const Vector3& v) const;
};

// Transforms a point by the affine 4x3 matrix.  // src: PDB 1.10.155
Vector3 Matrix4x3::FUN_1428fb710(const Vector3& v) const
{
    Vector3 res;
    res.x = v.x * m[0].x + v.y * m[0].y + v.z * m[0].z + m[0].w;
    res.y = v.x * m[1].x + v.y * m[1].y + v.z * m[1].z + m[1].w;
    res.z = v.x * m[2].x + v.y * m[2].y + v.z * m[2].z + m[2].w;
    return res;
}
} // namespace Umbra
}   // namespace f4m_1428fb710

// @f4 0x1428fb7b0
namespace f4m_1428fb7b0 {
struct Vector4
{
	Vector4() {}
	Vector4(float afX, float afY, float afZ, float afW) : x(afX), y(afY), z(afZ), w(afW) {}

	float x;
	float y;
	float z;
	float w;
};

struct Matrix4x4
{
	Vector4 FUN_1428fb7b0(const Vector4& arVector) const;

	float m[4][4];
};

// Transforms a 4-component vector by the matrix rows.
Vector4 Matrix4x4::FUN_1428fb7b0(const Vector4& arVector) const
{
	return Vector4(m[0][0] * arVector.x + m[0][1] * arVector.y + m[0][2] * arVector.z + m[0][3] * arVector.w,
		m[1][0] * arVector.x + m[1][1] * arVector.y + m[1][2] * arVector.z + m[1][3] * arVector.w,
		m[2][0] * arVector.x + m[2][1] * arVector.y + m[2][2] * arVector.z + m[2][3] * arVector.w,
		m[3][0] * arVector.x + m[3][1] * arVector.y + m[3][2] * arVector.z + m[3][3] * arVector.w);
}
}   // namespace f4m_1428fb7b0

// @f4 0x1428fbb50
namespace f4m_1428fbb50 {
// src: reasoned name (Umbra visibility library): transposes a row-major 4x4 float matrix in place.
void UmbraMatrix4x4Transpose(float (*rows)[4])
{
    float t;
    t = rows[0][1]; rows[0][1] = rows[1][0]; rows[1][0] = t;
    t = rows[0][2]; rows[0][2] = rows[2][0]; rows[2][0] = t;
    t = rows[0][3]; rows[0][3] = rows[3][0]; rows[3][0] = t;
    t = rows[1][2]; rows[1][2] = rows[2][1]; rows[2][1] = t;
    t = rows[1][3]; rows[1][3] = rows[3][1]; rows[3][1] = t;
    t = rows[2][3]; rows[2][3] = rows[3][2]; rows[3][2] = t;
}
}   // namespace f4m_1428fbb50

// @f4 0x1428fbbc0
namespace f4m_1428fbbc0 {
// Returns the one of the two with the larger value (the first on a tie).
const float* FUN_1428fbbc0(const float* a, const float* b)
{
    return *a >= *b ? a : b;
}
}   // namespace f4m_1428fbbc0

// @f4 0x1428fbbd0
namespace f4m_1428fbbd0 {
// Returns the one of the two with the smaller value (the first on a tie).
const int32_t* FUN_1428fbbd0(const int32_t* a, const int32_t* b)
{
    return *a <= *b ? a : b;
}
}   // namespace f4m_1428fbbd0

// @f4 0x1428fbbe0
namespace f4m_1428fbbe0 {
// Returns the one of the two with the smaller value (the first on a tie).
const float* FUN_1428fbbe0(const float* a, const float* b)
{
    return *b >= *a ? a : b;
}
}   // namespace f4m_1428fbbe0

// @f4 0x1428fbbf0
namespace f4m_1428fbbf0 {
struct FUN_1428fbbf0_Struct {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
};

extern "C" FUN_1428fbbf0_Struct* FUN_1428fbbf0(FUN_1428fbbf0_Struct* self, const FUN_1428fbbf0_Struct* src)
{
    self->unk00 = src->unk00;
    self->unk04 = src->unk04;
    self->unk08 = src->unk08;
    self->unk0c = src->unk0c;
    self->unk10 = src->unk10;
    self->unk14 = src->unk14;
    self->unk18 = src->unk18;
    self->unk1c = src->unk1c;
    self->unk20 = src->unk20;
    self->unk24 = src->unk24;
    self->unk28 = src->unk28;
    self->unk2c = src->unk2c;
    return self;
}
}   // namespace f4m_1428fbbf0

// @f4 0x1428fbc40
namespace f4m_1428fbc40 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" TargetStruct* FUN_1428fbc40(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;
    self->unk20 = 0;
    self->unk28 = 0;

    return self;
}
}   // namespace f4m_1428fbc40

// @f4 0x1428fbc60
namespace f4m_1428fbc60 {
struct Object;

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};



Object* FUN_1428fbc60(Object* apThis, unsigned int auiArg1, unsigned int auiArg2, unsigned int auiArg3, unsigned int auiArg4)
{
	apThis->u0 = (unsigned int)auiArg1;
	apThis->u4 = (unsigned int)auiArg2;
	apThis->uc = (unsigned int)auiArg4;
	apThis->u8 = (unsigned int)auiArg3;
	return apThis;
}
}   // namespace f4m_1428fbc60

// @f4 0x1428fbc80
namespace f4m_1428fbc80 {
struct Vector4 {
    float x;
    float y;
    float z;
    float w;
};

// a - b.
Vector4 FUN_1428fbc80(const Vector4& a, const Vector4& b) {
    Vector4 result;
    result.x = a.x - b.x;
    result.y = a.y - b.y;
    result.z = a.z - b.z;
    result.w = a.w - b.w;
    return result;
}
}   // namespace f4m_1428fbc80

// @f4 0x1428fbcd0
namespace f4m_1428fbcd0 {
struct Vector4
{
    float x;
    float y;
    float z;
    float w;
};

Vector4 FUN_1428fbcd0(const Vector4& left, const Vector4& right)
{
    Vector4 sum = {
        left.x + right.x,
        left.y + right.y,
        left.z + right.z,
        left.w + right.w
    };
    return sum;
}
}   // namespace f4m_1428fbcd0

// @f4 0x1428fbd20
namespace f4m_1428fbd20 {
extern float DAT_142c48d60;
struct Vector_1428fbd20 {
    float x;
    float y;
    float z;
};

// The vector divided by divisor.
Vector_1428fbd20 FUN_1428fbd20(const Vector_1428fbd20& vector, float divisor)
{
    float scale = DAT_142c48d60 / divisor;
    Vector_1428fbd20 result;
    result.x = vector.x * scale;
    result.y = vector.y * scale;
    result.z = vector.z * scale;
    return result;
}
}   // namespace f4m_1428fbd20

// @f4 0x1428fbd60
namespace f4m_1428fbd60 {
struct Vector4
{
    float x;
    float y;
    float z;
    float w;

    Vector4& FUN_1428fbd60(float factor);
};

Vector4& Vector4::FUN_1428fbd60(float factor)
{
    x *= factor;
    y *= factor;
    z *= factor;
    w *= factor;
    return *this;
}
}   // namespace f4m_1428fbd60

// @f4 0x1428fbda0
namespace f4m_1428fbda0 {
union Vector_1428fbda0 {
    float f[4];
    __m128 v;
};

// The direction (x, y, z, 0) as a vector.
__m128 FUN_1428fbda0(const float* direction)
{
    Vector_1428fbda0 result;
    result.f[0] = direction[0];
    result.f[1] = direction[1];
    result.f[2] = direction[2];
    result.f[3] = 0.0f;
    return result.v;
}
}   // namespace f4m_1428fbda0
