// src/f4staging/f4blk_1428f0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <math.h>

// @f4 0x1428f8220
namespace f4m_1428f8220 {
struct Matrix4 {
    float value[4][4];
};

// src: reasoned from the four column updates of an in-place matrix product
Matrix4 &PremultiplyMatrix4(Matrix4 &matrix, const Matrix4 &left) {
    {
        const float x = matrix.value[0][0];
        const float y = matrix.value[1][0];
        const float z = matrix.value[2][0];
        const float w = matrix.value[3][0];
        matrix.value[0][0] = left.value[0][0] * x + left.value[0][1] * y + left.value[0][2] * z +
                             left.value[0][3] * w;
        matrix.value[1][0] = left.value[1][0] * x + left.value[1][1] * y + left.value[1][2] * z +
                             left.value[1][3] * w;
        matrix.value[2][0] = left.value[2][0] * x + left.value[2][1] * y + left.value[2][2] * z +
                             left.value[2][3] * w;
        matrix.value[3][0] = left.value[3][0] * x + left.value[3][1] * y + left.value[3][2] * z +
                             left.value[3][3] * w;
    }
    {
        const float x = matrix.value[0][1];
        const float y = matrix.value[1][1];
        const float z = matrix.value[2][1];
        const float w = matrix.value[3][1];
        matrix.value[0][1] = left.value[0][0] * x + left.value[0][1] * y + left.value[0][2] * z +
                             left.value[0][3] * w;
        matrix.value[1][1] = left.value[1][0] * x + left.value[1][1] * y + left.value[1][2] * z +
                             left.value[1][3] * w;
        matrix.value[2][1] = left.value[2][0] * x + left.value[2][1] * y + left.value[2][2] * z +
                             left.value[2][3] * w;
        matrix.value[3][1] = left.value[3][0] * x + left.value[3][1] * y + left.value[3][2] * z +
                             left.value[3][3] * w;
    }
    {
        const float x = matrix.value[0][2];
        const float y = matrix.value[1][2];
        const float z = matrix.value[2][2];
        const float w = matrix.value[3][2];
        matrix.value[0][2] = left.value[0][0] * x + left.value[0][1] * y + left.value[0][2] * z +
                             left.value[0][3] * w;
        matrix.value[1][2] = left.value[1][0] * x + left.value[1][1] * y + left.value[1][2] * z +
                             left.value[1][3] * w;
        matrix.value[2][2] = left.value[2][0] * x + left.value[2][1] * y + left.value[2][2] * z +
                             left.value[2][3] * w;
        matrix.value[3][2] = left.value[3][0] * x + left.value[3][1] * y + left.value[3][2] * z +
                             left.value[3][3] * w;
    }
    {
        const float x = matrix.value[0][3];
        const float y = matrix.value[1][3];
        const float z = matrix.value[2][3];
        const float w = matrix.value[3][3];
        matrix.value[0][3] = left.value[0][0] * x + left.value[0][1] * y + left.value[0][2] * z +
                             left.value[0][3] * w;
        matrix.value[1][3] = left.value[1][0] * x + left.value[1][1] * y + left.value[1][2] * z +
                             left.value[1][3] * w;
        matrix.value[2][3] = left.value[2][0] * x + left.value[2][1] * y + left.value[2][2] * z +
                             left.value[2][3] * w;
        matrix.value[3][3] = left.value[3][0] * x + left.value[3][1] * y + left.value[3][2] * z +
                             left.value[3][3] * w;
    }
    return matrix;
}
}   // namespace f4m_1428f8220

// @f4 0x1428f8570
namespace f4m_1428f8570 {
struct Matrix4 {
    float row[4][4];
};

struct AffineMatrix {
    float row[3][4];
};

Matrix4& FUN_1428f8570(Matrix4& matrix, const AffineMatrix& transform)
{
    {
        const float x = matrix.row[0][0];
        const float y = matrix.row[1][0];
        const float z = matrix.row[2][0];
        const float w = matrix.row[3][0];
        matrix.row[0][0] = x * transform.row[0][0] + y * transform.row[0][1]
                              + z * transform.row[0][2] + w * transform.row[0][3];
        matrix.row[1][0] = x * transform.row[1][0] + y * transform.row[1][1]
                              + z * transform.row[1][2] + w * transform.row[1][3];
        matrix.row[2][0] = x * transform.row[2][0] + y * transform.row[2][1]
                              + z * transform.row[2][2] + w * transform.row[2][3];
    }

    {
        const float x = matrix.row[0][1];
        const float y = matrix.row[1][1];
        const float z = matrix.row[2][1];
        const float w = matrix.row[3][1];
        matrix.row[0][1] = x * transform.row[0][0] + y * transform.row[0][1]
                              + z * transform.row[0][2] + w * transform.row[0][3];
        matrix.row[1][1] = x * transform.row[1][0] + y * transform.row[1][1]
                              + z * transform.row[1][2] + w * transform.row[1][3];
        matrix.row[2][1] = x * transform.row[2][0] + y * transform.row[2][1]
                              + z * transform.row[2][2] + w * transform.row[2][3];
    }

    {
        const float x = matrix.row[0][2];
        const float y = matrix.row[1][2];
        const float z = matrix.row[2][2];
        const float w = matrix.row[3][2];
        matrix.row[0][2] = x * transform.row[0][0] + y * transform.row[0][1]
                              + z * transform.row[0][2] + w * transform.row[0][3];
        matrix.row[1][2] = x * transform.row[1][0] + y * transform.row[1][1]
                              + z * transform.row[1][2] + w * transform.row[1][3];
        matrix.row[2][2] = x * transform.row[2][0] + y * transform.row[2][1]
                              + z * transform.row[2][2] + w * transform.row[2][3];
    }

    {
        const float x = matrix.row[0][3];
        const float y = matrix.row[1][3];
        const float z = matrix.row[2][3];
        const float w = matrix.row[3][3];
        matrix.row[0][3] = x * transform.row[0][0] + y * transform.row[0][1]
                              + z * transform.row[0][2] + w * transform.row[0][3];
        matrix.row[1][3] = x * transform.row[1][0] + y * transform.row[1][1]
                              + z * transform.row[1][2] + w * transform.row[1][3];
        matrix.row[2][3] = x * transform.row[2][0] + y * transform.row[2][1]
                              + z * transform.row[2][2] + w * transform.row[2][3];
    }
    return matrix;
}
}   // namespace f4m_1428f8570

// @f4 0x1428f89a0
namespace f4m_1428f89a0 {
float FUN_1428f89a0(float arg1, float arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8, float arg9)
{
    return (((((arg5 * arg9) - (arg6 * arg8)) * arg1) - (((arg2 * arg9) - (arg3 * arg8)) * arg4)) + (((arg2 * arg6) - (arg3 * arg5)) * arg7));
}
}   // namespace f4m_1428f89a0

// @f4 0x1428f8a50
namespace f4m_1428f8a50 {
float FUN_1428f8a50(float *argument1)



{

  return (argument1[5] * argument1[6] - argument1[3] * argument1[8]) * argument1[1] +

         (argument1[4] * argument1[8] - argument1[7] * argument1[5]) * *argument1 +

         (argument1[7] * argument1[3] - argument1[4] * argument1[6]) * argument1[2];

}
}   // namespace f4m_1428f8a50

// @f4 0x1428f8ae0
namespace f4m_1428f8ae0 {
struct Matrix4 { float row[4][4]; };

static inline float minor2(float a, float b, float c, float d)
{
    return a * d - b * c;
}

static inline float minor3(float a, float d, float g,
                           float b, float e, float h,
                           float c, float f, float i)
{
    return a * minor2(e, f, h, i) - b * minor2(d, f, g, i) + c * minor2(d, e, g, h);
}

float FUN_1428f8ae0(const Matrix4& matrix)
{
    const float (&m)[4][4] = matrix.row;
    return m[0][0] * minor3(m[1][1], m[2][1], m[3][1],
                                m[1][2], m[2][2], m[3][2],
                                m[1][3], m[2][3], m[3][3])
         - m[0][1] * minor3(m[1][0], m[2][0], m[3][0],
                                m[1][2], m[2][2], m[3][2],
                                m[1][3], m[2][3], m[3][3])
         + m[0][2] * minor3(m[1][0], m[2][0], m[3][0],
                                m[1][1], m[2][1], m[3][1],
                                m[1][3], m[2][3], m[3][3])
         - m[0][3] * minor3(m[1][0], m[2][0], m[3][0],
                                m[1][1], m[2][1], m[3][1],
                                m[1][2], m[2][2], m[3][2]);
}
}   // namespace f4m_1428f8ae0

// @f4 0x1428f8ea0
namespace f4m_1428f8ea0 {
extern float DAT_142c48d60;
void FUN_1428f8ed0(void* result, float a, float b, float c, float d);

// Builds the result through FUN_1428f8ed0 with 1 as the third value.
void* FUN_1428f8ea0(void* result, float a, float b, float d)
{
    FUN_1428f8ed0(result, a, DAT_142c48d60, b, d);
    return result;
}
}   // namespace f4m_1428f8ea0

// @f4 0x1428f8ed0
namespace f4m_1428f8ed0 {
// A 4x4 matrix.  src: reasoned
struct Matrix4 {
    float entry[4][4];
};

// Builds a perspective projection from a vertical field of view in degrees.  src: reasoned
Matrix4* FUN_1428f8ed0(Matrix4* matrix, float fieldOfView, float aspect, float nearDistance, float farDistance)
{
    float angle = fieldOfView * 3.14159265f / 360.0f;
    float depth = 1.0f / (farDistance - nearDistance);
    matrix->entry[0][1] = 0.0f;
    matrix->entry[0][2] = 0.0f;
    matrix->entry[0][3] = 0.0f;
    matrix->entry[1][0] = 0.0f;
    matrix->entry[1][2] = 0.0f;
    matrix->entry[1][3] = 0.0f;
    matrix->entry[2][0] = 0.0f;
    matrix->entry[2][1] = 0.0f;
    matrix->entry[3][0] = 0.0f;
    matrix->entry[3][1] = 0.0f;
    float scale = 1.0f / tanf(angle);
    matrix->entry[0][0] = scale;
    matrix->entry[2][2] = (nearDistance + farDistance) * -1.0f * depth;
    matrix->entry[1][1] = scale / aspect;
    matrix->entry[2][3] = nearDistance * farDistance * -2.0f * depth;
    matrix->entry[3][2] = -1.0f;
    matrix->entry[3][3] = 0.0f;
    return matrix;
}
}   // namespace f4m_1428f8ed0

// @f4 0x1428f8fd0
namespace f4m_1428f8fd0 {
namespace Umbra
{

class Vector4
{
public:
    float x;
    float y;
    float z;
    float w;

    Vector4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
};

class Matrix4x4
{
public:
    float m[4][4];

    void setColumn(int c, const Vector4& v)
    {
        m[0][c] = v.x;
        m[1][c] = v.y;
        m[2][c] = v.z;
        m[3][c] = v.w;
    }
};

class MatrixFactory
{
public:
    static Matrix4x4 frustum(float left, float right, float bottom, float top, float nearPlane, float farPlane);
};

// Perspective projection frustum matrix (OpenGL clip space [-1, 1]).
// src: reasoned from adjacent Umbra::MatrixFactory::frustumInf (0x1428f90c0) and Umbra::MatrixFactory::frustumLH (0x1428f9170)
Matrix4x4 MatrixFactory::frustum(float left, float right, float bottom, float top, float nearPlane, float farPlane)
{
    Matrix4x4 mat;
    mat.setColumn(0, Vector4(2.0f * nearPlane / (right - left), 0.0f, 0.0f, 0.0f));
    mat.setColumn(1, Vector4(0.0f, 2.0f * nearPlane / (top - bottom), 0.0f, 0.0f));
    mat.setColumn(2, Vector4((left + right) / (right - left), (bottom + top) / (top - bottom), -(nearPlane + farPlane) / (farPlane - nearPlane), -1.0f));
    mat.setColumn(3, Vector4(0.0f, 0.0f, -(2.0f * farPlane * nearPlane) / (farPlane - nearPlane), 0.0f));
    return mat;
}

} // namespace Umbra
}   // namespace f4m_1428f8fd0
