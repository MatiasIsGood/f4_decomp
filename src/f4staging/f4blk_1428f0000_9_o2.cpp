// src/f4staging/f4blk_1428f0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1428f90c0
namespace f4m_1428f90c0 {
namespace Umbra
{
class Matrix4x4
{
 public:
    Matrix4x4()
    {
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

    float m[4][4];
};

class MatrixFactory
{
 public:
    static Matrix4x4 frustumInf(float fovY, float zNear, float epsilon);
};

// src: PDB 1.10.155 0x1428f90c0 (Umbra::MatrixFactory::frustumInf)
Matrix4x4 MatrixFactory::frustumInf(float fovY, float zNear, float epsilon)
{
    Matrix4x4 r;
    float f = 1.0f / tanf(fovY * 3.1415927f / 360.0f);
    r.m[0][0] = f;
    r.m[1][1] = f;
    r.m[2][2] = epsilon - 1.0f;
    r.m[2][3] = (epsilon - 2.0f) * zNear;
    r.m[3][2] = -1.0f;
    r.m[3][3] = 0.0f;
    return r;
}
}
}   // namespace f4m_1428f90c0

// @f4 0x1428f9170
namespace f4m_1428f9170 {
namespace Umbra
{
class Matrix4x4
{
 public:
    Matrix4x4(float m00, float m01, float m02, float m03, float m10, float m11, float m12, float m13, float m20,
              float m21, float m22, float m23, float m30, float m31, float m32, float m33)
    {
        m[0][0] = m00;
        m[1][0] = m10;
        m[2][0] = m20;
        m[3][0] = m30;
        m[0][1] = m01;
        m[1][1] = m11;
        m[2][1] = m21;
        m[3][1] = m31;
        m[0][2] = m02;
        m[1][2] = m12;
        m[2][2] = m22;
        m[3][2] = m32;
        m[0][3] = m03;
        m[1][3] = m13;
        m[2][3] = m23;
        m[3][3] = m33;
    }

    float m[4][4];
};

class MatrixFactory
{
 public:
    static Matrix4x4 frustumLH(float left, float right, float bottom, float top, float zNear, float zFar);
};

// src: PDB 1.10.155 0x1428f9170 (Umbra::MatrixFactory::frustumLH)
Matrix4x4 MatrixFactory::frustumLH(float left, float right, float bottom, float top, float zNear, float zFar)
{
    return Matrix4x4(2.0f * zNear / (right - left), 0.0f, (left + right) / (right - left), 0.0f,
                     0.0f, 2.0f * zNear / (top - bottom), (bottom + top) / (top - bottom), 0.0f,
                     0.0f, 0.0f, zFar / (zNear - zFar), zNear * zFar / (zNear - zFar),
                     0.0f, 0.0f, -1.0f, 0.0f);
}
}
}   // namespace f4m_1428f9170

// @f4 0x1428f94a0
namespace f4m_1428f94a0 {
// Computes the two 2D lengths of the two halves of a 4-float vector.  src: reasoned name
float* FUN_1428f94a0(const float* values, float* result)
{
    float x = values[0];
    float z = values[2];
    float y = values[1];
    float w = values[3];
    result[0] = sqrtf(z * z + x * x);
    result[1] = sqrtf(w * w + y * y);
    return result;
}
}   // namespace f4m_1428f94a0

// @f4 0x1428f9510
namespace f4m_1428f9510 {
namespace Umbra
{
class Vector3
{
 public:
    Vector3()
    {
    }

    Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az)
    {
    }

    float length() const
    {
        return sqrtf(lengthSqr());
    }

    float lengthSqr() const
    {
        return x * x + y * y + z * z;
    }

    float x;
    float y;
    float z;
};

class Matrix3x3
{
 public:
    Vector3 getColumn(int i) const
    {
        return Vector3(m[0][i], m[1][i], m[2][i]);
    }

    Vector3 getScale() const;

    float m[3][3];
};

// src: PDB 1.10.155 0x1428f9510 (Umbra::Matrix3x3::getScale)
Vector3 Matrix3x3::getScale() const
{
    return Vector3(getColumn(0).length(), getColumn(1).length(), getColumn(2).length());
}
}
}   // namespace f4m_1428f9510

// @f4 0x1428f9610
namespace f4m_1428f9610 {
namespace Umbra
{
class Vector3
{
 public:
    Vector3()
    {
    }

    Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az)
    {
    }

    float length() const
    {
        return sqrtf(lengthSqr());
    }

    float lengthSqr() const
    {
        return x * x + y * y + z * z;
    }

    float x;
    float y;
    float z;
};

class Matrix4x3
{
 public:
    Vector3 getColumn(int i) const
    {
        return Vector3(m[0][i], m[1][i], m[2][i]);
    }

    Vector3 getScale() const;

    float m[3][4];
};

// src: PDB 1.10.155 0x1428f9610 (Umbra::Matrix4x3::getScale)
Vector3 Matrix4x3::getScale() const
{
    return Vector3(getColumn(0).length(), getColumn(1).length(), getColumn(2).length());
}
}
}   // namespace f4m_1428f9610

// @f4 0x1428f9710
namespace f4m_1428f9710 {
namespace Umbra
{
class Vector3
{
 public:
    Vector3()
    {
    }

    Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az)
    {
    }

    float length() const
    {
        return sqrtf(lengthSqr());
    }

    float lengthSqr() const
    {
        return x * x + y * y + z * z;
    }

    float x;
    float y;
    float z;
};

class Vector4
{
 public:
    Vector4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw)
    {
    }

    float length() const
    {
        return sqrtf(lengthSqr());
    }

    float lengthSqr() const
    {
        return x * x + y * y + z * z + w * w;
    }

    float x;
    float y;
    float z;
    float w;
};

class Matrix4x4
{
 public:
    Vector4 getColumn(int i) const
    {
        return Vector4(m[0][i], m[1][i], m[2][i], m[3][i]);
    }

    Vector3 getScale() const;

    float m[4][4];
};

// src: PDB 1.10.155 0x1428f9710 (Umbra::Matrix4x4::getScale)
Vector3 Matrix4x4::getScale() const
{
    return Vector3(getColumn(0).length(), getColumn(1).length(), getColumn(2).length());
}
}
}   // namespace f4m_1428f9710

// @f4 0x1428f98f0
namespace f4m_1428f98f0 {
// src: reasoned name (Umbra visibility library): sets a row-major 4x4 float matrix to identity.
void UmbraMatrix4x4SetIdentity(float* m)
{
    m[0] = 1.0f;  m[1] = 0.0f;  m[2] = 0.0f;  m[3] = 0.0f;
    m[4] = 0.0f;  m[5] = 1.0f;  m[6] = 0.0f;  m[7] = 0.0f;
    m[8] = 0.0f;  m[9] = 0.0f;  m[10] = 1.0f; m[11] = 0.0f;
    m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
}
}   // namespace f4m_1428f98f0

// @f4 0x1428f9930
namespace f4m_1428f9930 {
namespace Umbra
{
    // src: PDB 1.10.155 (class Matrix2x2 and the member invert with its parameter and return types, from the function's public symbol;
    // the PDB has no type record for the class)
    class Matrix2x2
    {
    public:
        Matrix2x2& invert(const Matrix2x2& other);

        float elements[4];
    };

    Matrix2x2& Matrix2x2::invert(const Matrix2x2& other)
    {
        Matrix2x2 source = other; // Q14: a copy of the argument matrix, kept for the bytes (the PDB lists no such local; reading the argument directly makes the target DIFFER)
        float determinant = source.elements[0] * source.elements[3] - source.elements[1] * source.elements[2]; // Q14: the determinant, kept for the bytes (the PDB lists no such local; folded into the reciprocal it makes the target DIFFER)
        float scale = 1.0f / determinant; // Q14: the reciprocal determinant, kept for the bytes (the PDB lists no such local; inlined into each assignment it makes the target DIFFER)
        elements[0] = source.elements[3] * scale;
        elements[1] = -(source.elements[1] * scale);
        elements[2] = -(source.elements[2] * scale);
        elements[3] = source.elements[0] * scale;
        return *this;
    }
}
}   // namespace f4m_1428f9930

// @f4 0x1428f99b0
namespace f4m_1428f99b0 {
extern float DAT_142c48d60; // DAT_142c48d60

namespace Umbra
{
    // Private stand-in until include/ has the class; layout unproven.
    struct Vector3
    {
        float x;
        float y;
        float z;
    };

    class Matrix3x3
    {
    public:
        Matrix3x3& invert(const Matrix3x3& other); // src: PDB 1.10.155

        Vector3 m[3];
    };

    Matrix3x3& Matrix3x3::invert(const Matrix3x3& other)
    {
        Vector3 row0 = other.m[0]; // first row of the source matrix, held because the stores below may overwrite the source
        Vector3 row1 = other.m[1]; // second row of the source matrix, held for the same reason
        Vector3 row2 = other.m[2]; // third row of the source matrix, held for the same reason

        float c0 = row2.z * row1.y - row1.z * row2.y; // first component of the cross product of the second and third rows (read again for the determinant and the first store)
        float c1 = row1.z * row2.x - row1.x * row2.z; // second component of that cross product (read twice)
        float c2 = row1.x * row2.y - row1.y * row2.x; // third component of that cross product (read twice)

        float invDet = DAT_142c48d60 / (row0.x * c0 + row0.y * c1 + row0.z * c2); // reciprocal of the determinant (scales all nine stores)

        m[0].x = c0 * invDet;
        m[1].x = c1 * invDet;
        m[2].x = c2 * invDet;

        m[0].y = (row0.z * row2.y - row0.y * row2.z) * invDet;
        m[1].y = (row0.x * row2.z - row0.z * row2.x) * invDet;
        m[2].y = (row0.y * row2.x - row0.x * row2.y) * invDet;

        m[0].z = (row0.y * row1.z - row0.z * row1.y) * invDet;
        m[1].z = (row0.z * row1.x - row0.x * row1.z) * invDet;
        m[2].z = (row0.x * row1.y - row0.y * row1.x) * invDet;

        return *this;
    }
}
}   // namespace f4m_1428f99b0

// @f4 0x1428f9bb0
namespace f4m_1428f9bb0 {
struct AffineMatrix
{
    float row[3][4];
};

AffineMatrix& FUN_1428f9bb0(AffineMatrix& inverse, const AffineMatrix& matrix)
{
    float a = matrix.row[0][0];
    float b = matrix.row[0][1];
    float c = matrix.row[0][2];
    const float translateX = matrix.row[0][3];
    const float d = matrix.row[1][0];
    const float e = matrix.row[1][1];
    const float f = matrix.row[1][2];
    const float translateY = matrix.row[1][3];
    const float g = matrix.row[2][0];
    const float h = matrix.row[2][1];
    const float i = matrix.row[2][2];
    const float translateZ = matrix.row[2][3];

    float firstColumn[3];
    firstColumn[0] = e * i - f * h;
    firstColumn[1] = f * g - d * i;
    firstColumn[2] = d * h - e * g;

    const float scale = 1.0f / (firstColumn[0] * a + firstColumn[1] * b + firstColumn[2] * c);
    a *= scale;
    b *= scale;
    c *= scale;
    firstColumn[0] *= scale;
    firstColumn[1] *= scale;
    firstColumn[2] *= scale;

    const float r00 = firstColumn[0];
    const float r01 = c * h - b * i;
    const float r02 = b * f - c * e;
    inverse.row[0][0] = r00;
    inverse.row[0][1] = r01;
    inverse.row[0][2] = r02;
    inverse.row[0][3] = -(r00 * translateX + r01 * translateY + r02 * translateZ);

    const float r10 = firstColumn[1];
    const float r12 = c * d - a * f;
    const float r11 = a * i - c * g;
    inverse.row[1][0] = r10;
    inverse.row[1][2] = r12;
    inverse.row[1][1] = r11;
    inverse.row[1][3] = -(r10 * translateX + r11 * translateY + r12 * translateZ);

    const float r20 = firstColumn[2];
    const float r21 = b * g - a * h;
    const float r22 = a * e - b * d;
    inverse.row[2][0] = r20;
    inverse.row[2][1] = r21;
    inverse.row[2][2] = r22;
    inverse.row[2][3] = -(r20 * translateX + r21 * translateY + r22 * translateZ);
    return inverse;
}
}   // namespace f4m_1428f9bb0

// @f4 0x1428f9e20
namespace f4m_1428f9e20 {
struct Matrix4 {
    float row[4][4];
};

extern const float DAT_142c48d60;
// The affine inverse takes the first three rows of each matrix at the same address.
extern Matrix4& FUN_1428f9bb0(Matrix4& inverse, const Matrix4& matrix);

Matrix4& FUN_1428f9e20(Matrix4& inverse, const Matrix4& matrix)
{
    if (matrix.row[3][0] == 0.0f && matrix.row[3][1] == 0.0f &&
        matrix.row[3][2] == 0.0f && matrix.row[3][3] == DAT_142c48d60) {
        FUN_1428f9bb0(inverse, matrix);
        inverse.row[3][0] = 0.0f;
        inverse.row[3][1] = 0.0f;
        inverse.row[3][2] = 0.0f;
        inverse.row[3][3] = 1.0f;
        return inverse;
    }

    // Snapshot the input before writing cofactors so inversion can run in place.
    float row2[4];
    const float m30 = matrix.row[3][0];
    const float m31 = matrix.row[3][1];
    const float m32 = matrix.row[3][2];
    const float m33 = matrix.row[3][3];
    const float m00 = matrix.row[0][0];
    const float m01 = matrix.row[0][1];
    const float m02 = matrix.row[0][2];
    const float m03 = matrix.row[0][3];
    const float m10 = matrix.row[1][0];
    const float m11 = matrix.row[1][1];
    const float m12 = matrix.row[1][2];
    const float m13 = matrix.row[1][3];
    row2[0] = matrix.row[2][0];
    row2[1] = matrix.row[2][1];
    row2[2] = matrix.row[2][2];
    row2[3] = matrix.row[2][3];

    // Each minor is named by its pair of rows and pair of columns.
    const float det23_01 = row2[0] * m31 - row2[1] * m30;
    const float det23_02 = row2[0] * m32 - row2[2] * m30;
    const float det23_03 = row2[0] * m33 - row2[3] * m30;
    const float det23_12 = row2[1] * m32 - row2[2] * m31;
    const float det23_13 = row2[1] * m33 - row2[3] * m31;
    const float det23_23 = row2[2] * m33 - row2[3] * m32;

    inverse.row[0][0] = m11 * det23_23 - m12 * det23_13 + m13 * det23_12;
    inverse.row[1][0] = -(m10 * det23_23 - m12 * det23_03 + m13 * det23_02);
    inverse.row[2][0] = m10 * det23_13 - m11 * det23_03 + m13 * det23_01;
    inverse.row[3][0] = -(m10 * det23_12 - m11 * det23_02 + m12 * det23_01);

    inverse.row[0][1] = -(m01 * det23_23 - m02 * det23_13 + m03 * det23_12);
    inverse.row[1][1] = m00 * det23_23 - m02 * det23_03 + m03 * det23_02;
    inverse.row[2][1] = -(m00 * det23_13 - m01 * det23_03 + m03 * det23_01);
    inverse.row[3][1] = m00 * det23_12 - m01 * det23_02 + m02 * det23_01;

    const float det13_03 = m10 * m33 - m13 * m30;
    const float det13_01 = m10 * m31 - m11 * m30;
    const float det13_02 = m10 * m32 - m12 * m30;
    const float det13_12 = m11 * m32 - m12 * m31;
    const float det13_13 = m11 * m33 - m13 * m31;
    const float det13_23 = m12 * m33 - m13 * m32;

    inverse.row[0][2] = m01 * det13_23 - m02 * det13_13 + m03 * det13_12;
    inverse.row[1][2] = -(m00 * det13_23 - m02 * det13_03 + m03 * det13_02);
    inverse.row[2][2] = m00 * det13_13 - m01 * det13_03 + m03 * det13_01;
    inverse.row[3][2] = -(m00 * det13_12 - m01 * det13_02 + m02 * det13_01);

    const float det12_01 = m10 * row2[1] - m11 * row2[0];
    const float det12_02 = m10 * row2[2] - m12 * row2[0];
    const float det12_03 = m10 * row2[3] - m13 * row2[0];
    const float det12_12 = m11 * row2[2] - m12 * row2[1];
    const float det12_13 = m11 * row2[3] - m13 * row2[1];
    const float det12_23 = m12 * row2[3] - m13 * row2[2];

    inverse.row[0][3] = -(m01 * det12_23 - m02 * det12_13 + m03 * det12_12);
    inverse.row[1][3] = m00 * det12_23 - m02 * det12_03 + m03 * det12_02;
    inverse.row[2][3] = -(m00 * det12_13 - m01 * det12_03 + m03 * det12_01);
    inverse.row[3][3] = m00 * det12_12 - m01 * det12_02 + m02 * det12_01;

    const float det = m00 * inverse.row[0][0] + m01 * inverse.row[1][0]
                    + m02 * inverse.row[2][0] + m03 * inverse.row[3][0];
    if (det != 1.0f) {
        const float scale = 1.0f / det;
        inverse.row[0][0] *= scale;
        inverse.row[0][1] *= scale;
        inverse.row[0][2] *= scale;
        inverse.row[0][3] *= scale;
        inverse.row[1][0] *= scale;
        inverse.row[1][1] *= scale;
        inverse.row[1][2] *= scale;
        inverse.row[1][3] *= scale;
        inverse.row[2][0] *= scale;
        inverse.row[2][1] *= scale;
        inverse.row[2][2] *= scale;
        inverse.row[2][3] *= scale;
        inverse.row[3][0] *= scale;
        inverse.row[3][1] *= scale;
        inverse.row[3][2] *= scale;
        inverse.row[3][3] *= scale;
    }
    return inverse;
}
}   // namespace f4m_1428f9e20
