// src/f4staging/f4blk_1428f0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1428fa660
namespace f4m_1428fa660 {
struct Object_1428fa660 {
    char pad00[0x30];
    void* data;      // 30
    uint32_t count;  // 38
    float scale;     // 3C
};
void FUN_1428f9bb0(Object_1428fa660* object);

// Initializes through FUN_1428f9bb0, then clears the data with a scale of 1.
Object_1428fa660* FUN_1428fa660(Object_1428fa660* object)
{
    FUN_1428f9bb0(object);
    object->data = 0;
    object->count = 0;
    object->scale = 1.0f;
    return object;
}
}   // namespace f4m_1428fa660

// @f4 0x1428fa780
namespace f4m_1428fa780 {
namespace Umbra
{
class Vector2
{
 public:
    Vector2(float ax, float ay)
    {
        y = ay;
        x = ax;
    }

    float length() const
    {
        return sqrtf(lengthSqr());
    }

    float lengthSqr() const
    {
        return x * x + y * y;
    }

    float x;
    float y;
};

class Matrix2x2
{
 public:
    Vector2 getColumn(int i) const
    {
        return Vector2(m[0][i], m[1][i]);
    }

    bool isUniform() const;

    float m[2][2];
};

// src: PDB 1.10.155 0x1428fa780 (Umbra::Matrix2x2::isUniform)
bool Matrix2x2::isUniform() const
{
    double sx = getColumn(0).length();
    double sy = getColumn(1).length();
    return fabs(sx - sy) <= sx * 0.0001;
}
}
}   // namespace f4m_1428fa780

// @f4 0x1428fa800
namespace f4m_1428fa800 {
class NiMatrix3 {
public:
    float m_pEntry[3][3];
};

// Whether the three columns of the matrix have the same length within a relative tolerance (uniform scale).
bool FUN_1428fa800(const NiMatrix3& arMatrix) {
    double dLength0 = sqrtf(arMatrix.m_pEntry[0][0] * arMatrix.m_pEntry[0][0] + arMatrix.m_pEntry[1][0] * arMatrix.m_pEntry[1][0] + arMatrix.m_pEntry[2][0] * arMatrix.m_pEntry[2][0]);
    double dTolerance = dLength0 * 1.0e-4;
    double dLength1 = sqrtf(arMatrix.m_pEntry[0][1] * arMatrix.m_pEntry[0][1] + arMatrix.m_pEntry[1][1] * arMatrix.m_pEntry[1][1] + arMatrix.m_pEntry[2][1] * arMatrix.m_pEntry[2][1]);
    if (dTolerance >= fabs(dLength0 - dLength1)) {
        double dLength2 = sqrtf(arMatrix.m_pEntry[0][2] * arMatrix.m_pEntry[0][2] + arMatrix.m_pEntry[1][2] * arMatrix.m_pEntry[1][2] + arMatrix.m_pEntry[2][2] * arMatrix.m_pEntry[2][2]);
        if (dTolerance >= fabs(dLength0 - dLength2))
            return true;
    }
    return false;
}
}   // namespace f4m_1428fa800

// @f4 0x1428fa900
namespace f4m_1428fa900 {
namespace Umbra
{
class Vector3
{
 public:
    Vector3()
    {
    }

    Vector3(float ax, float ay, float az)
    {
        z = az;
        y = ay;
        x = ax;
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

    bool isUniform() const;

    float m[3][4];
};

// src: PDB 1.10.155 0x1428fa900 (Umbra::Matrix4x3::isUniform)
bool Matrix4x3::isUniform() const
{
    double sx = getColumn(0).length();
    double sy = getColumn(1).length();
    return fabs(sx - sy) <= sx * 0.0001 && fabs(sx - getColumn(2).length()) <= sx * 0.0001;
}
}
}   // namespace f4m_1428fa900

// @f4 0x1428faa00
namespace f4m_1428faa00 {
namespace Umbra
{
class Vector3
{
 public:
    Vector3()
    {
    }

    Vector3(float ax, float ay, float az)
    {
        z = az;
        y = ay;
        x = ax;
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

class Matrix4x4
{
 public:
    Vector3 getColumn(int i) const
    {
        return Vector3(m[0][i], m[1][i], m[2][i]);
    }

    bool isUniform() const;

    float m[4][4];
};

// src: PDB 1.10.155 0x1428faa00 (Umbra::Matrix4x4::isUniform)
bool Matrix4x4::isUniform() const
{
    if (m[3][0] != 0.0f || m[3][1] != 0.0f || m[3][2] != 0.0f || m[3][3] != 1.0f)
        return false;
    double sx = getColumn(0).length();
    double sy = getColumn(1).length();
    return fabs(sx - sy) <= sx * 0.0001 && fabs(sx - getColumn(2).length()) <= sx * 0.0001;
}
}
}   // namespace f4m_1428faa00

// @f4 0x1428faca0
namespace f4m_1428faca0 {
namespace Umbra
{
    class Vector4
    {
    public:
        float x;
        float y;
        float z;
        float w;

        Vector4(float inX, float inY, float inZ, float inW)
            : x(inX), y(inY), z(inZ), w(inW)
        {
        }
    };

    class Matrix4x4
    {
    public:
        float m[4][4];

        void setColumn(int col, const Vector4& v)
        {
            m[0][col] = v.x;
            m[1][col] = v.y;
            m[2][col] = v.z;
            m[3][col] = v.w;
        }
    };

    class MatrixFactory
    {
    public:
        static Matrix4x4 ortho(float left, float right, float bottom, float top, float zNear, float zFar);
    };

    // src: reasoned name (Umbra::MatrixFactory sibling of frustumLH at 0x1428f9170 and rotateX at 0x1428fb2d0)
    Matrix4x4 MatrixFactory::ortho(float left, float right, float bottom, float top, float zNear, float zFar)
    {
        Matrix4x4 result;
        result.setColumn(0, Vector4(2.0f / (right - left), 0.0f, 0.0f, 0.0f));
        result.setColumn(1, Vector4(0.0f, 2.0f / (top - bottom), 0.0f, 0.0f));
        result.setColumn(2, Vector4(0.0f, 0.0f, -2.0f / (zFar - zNear), 0.0f));
        result.setColumn(3, Vector4(-(left + right) / (right - left), -(bottom + top) / (top - bottom), -(zNear + zFar) / (zFar - zNear), -1.0f));
        return result;
    }
}
}   // namespace f4m_1428faca0

// @f4 0x1428fada0
namespace f4m_1428fada0 {
struct Point3 {
  float x, y, z;
  Point3() {}
  Point3(float px, float py, float pz) : x(px), y(py), z(pz) {}
  float squaredLength() const { return x * x + y * y + z * z; }
  Point3 normalized() const {
    float inverse = 1.0f / sqrtf(squaredLength());
    return Point3(x * inverse, y * inverse, z * inverse);
  }
  Point3 cross(const Point3 &rhs) const {
    return Point3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                  x * rhs.y - y * rhs.x);
  }
};
struct Matrix4 {
  float elements[4][4];
};

Matrix4 FUN_1428fada0(const Point3 &direction) {
  Point3 forward = direction.normalized();
  float ax = fabsf(forward.x), ay = fabsf(forward.y), az = fabsf(forward.z);
  Point3 up;
  if (ax <= ay && ax <= az)
    up = Point3(0.0f, -forward.z, forward.y);
  else if (ay <= ax && ay <= az)
    up = Point3(-forward.z, 0.0f, forward.x);
  else
    up = Point3(-forward.y, forward.x, 0.0f);
  double square = up.y * up.y + up.x * up.x + up.z * up.z;
  if (square != 0.0) {
    double inverse = 1.0 / sqrt(square);
    up.x = static_cast<float>(up.x * inverse);
    up.y = static_cast<float>(up.y * inverse);
    up.z = static_cast<float>(up.z * inverse);
  }
  Point3 right = forward.cross(up).normalized();
  Matrix4 frame;
  frame.elements[0][0] = right.x;
  frame.elements[1][0] = right.y;
  frame.elements[2][0] = right.z;
  frame.elements[3][0] = 0.0f;
  frame.elements[0][1] = up.x;
  frame.elements[1][1] = up.y;
  frame.elements[2][1] = up.z;
  frame.elements[3][1] = 0.0f;
  frame.elements[0][2] = forward.x;
  frame.elements[1][2] = forward.y;
  frame.elements[2][2] = forward.z;
  frame.elements[3][2] = 0.0f;
  frame.elements[0][3] = 0.0f;
  frame.elements[1][3] = 0.0f;
  frame.elements[2][3] = 0.0f;
  frame.elements[3][3] = 1.0f;
  return frame;
}
}   // namespace f4m_1428fada0
