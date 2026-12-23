// src/f4staging/f4blk_142910000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14291a080
namespace f4m_14291a080 {
struct Vector_14291a080 {
    float x;
    float y;
    float z;
};
void FUN_14291a0c0(void* object, float ax, float bx, float ay, float by, float az, float bz);

// Runs FUN_14291a0c0 with the components of both vectors interleaved.
void FUN_14291a080(void* object, const Vector_14291a080& a, const Vector_14291a080& b)
{
    FUN_14291a0c0(object, a.x, b.x, a.y, b.y, a.z, b.z);
}
}   // namespace f4m_14291a080

// @f4 0x14291a0c0
namespace f4m_14291a0c0 {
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

class ShadowUtils
{
public:
    static void getOrthoProjectionMatrix(Matrix4x4& out, float minX, float maxX, float minY, float maxY, float minZ, float maxZ);
};

// Orthographic projection matrix mapping [minX,maxX] x [minY,maxY] x [minZ,maxZ] to [-1,1] x [-1,1] x [0,1].
// src: reasoned name (Umbra::ShadowUtils sibling between getCameraDof at 0x142918f40 and getWorldToLightMatrix at 0x14291ad80)
void ShadowUtils::getOrthoProjectionMatrix(Matrix4x4& out, float minX, float maxX, float minY, float maxY, float minZ, float maxZ)
{
    float scaleZ = 1.0f / (maxZ - minZ);
    out.setColumn(0, Vector4(-2.0f / (minX - maxX), 0.0f, 0.0f, 0.0f));
    out.setColumn(1, Vector4(0.0f, -2.0f / (minY - maxY), 0.0f, 0.0f));
    out.setColumn(2, Vector4(0.0f, 0.0f, scaleZ, 0.0f));
    out.setColumn(3, Vector4(maxX * 2.0f / (minX - maxX) + 1.0f, maxY * 2.0f / (minY - maxY) + 1.0f, -(scaleZ * minZ), 1.0f));
}

} // namespace Umbra
}   // namespace f4m_14291a0c0
