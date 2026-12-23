// src/f4staging/f4blk_141ba0000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141ba9290
namespace f4m_141ba9290 {
// Reference: FNV niquaternion.cpp GetAngleAndAxis; target has native float math and no volatile intermediates.
extern const float DAT_142c4b194,DAT_142c4b1f0,DAT_142c49dd8;
extern float FUN_142936e28(float);
struct Quaternion {float w,x,y,z;void FUN_141ba9290(float* angle,float* axis);};
void Quaternion::FUN_141ba9290(float* angle,float* axis){float square=x*x+y*y+z*z;float length=(float)sqrt(square);if(length<DAT_142c4b194){*angle=0;axis[0]=0;axis[1]=0;axis[2]=0;return;}float scalar=w;float half;if(scalar>DAT_142c4b1f0){if(scalar<1.0f)half=FUN_142936e28(scalar);else half=0;}else half=DAT_142c49dd8;*angle=half*2.0f;float inverse=1.0f/length;axis[0]=inverse*x;axis[1]=inverse*y;axis[2]=inverse*z;}
}   // namespace f4m_141ba9290

// @f4 0x141ba94c0
namespace f4m_141ba94c0 {
class NiMatrix3
{
public:
    float m_pEntry[3][4];
    const float& operator()(unsigned int row, unsigned int col) const { return m_pEntry[row][col]; }
};
class NiQuaternion
{
public:
    float m_fW, m_fX, m_fY, m_fZ;
    void FromRotation(const NiMatrix3& rot);
};
extern const int DAT_143848c10[3];
inline float rotationSqrt(float value)
{
    return sqrtf(value);
}
// src: PC_PDB_2019 0x141ba94c0
void NiQuaternion::FromRotation(const NiMatrix3& rot)
{
    float trace = rot(0, 0) + rot(1, 1) + rot(2, 2);
    if (trace > 0.0f)
    {
        float root = rotationSqrt(trace + 1.0f);
        m_fW = 0.5f * root;
        root = 0.5f / root;
        m_fX = (rot(1, 2) - rot(2, 1)) * root;
        m_fY = (rot(2, 0) - rot(0, 2)) * root;
        m_fZ = (rot(0, 1) - rot(1, 0)) * root;
    }
    else
    {
        int i = 0;
        if (rot(1, 1) > rot(0, 0))
            i = 1;
        if (rot(2, 2) > rot(i, i))
            i = 2;
        int j = DAT_143848c10[i];
        int k = DAT_143848c10[j];
        float root = rotationSqrt(rot(i, i) - rot(j, j) - rot(k, k) + 1.0f);
        float* component[3] = { &m_fX, &m_fY, &m_fZ };
        *component[i] = 0.5f * root;
        root = 0.5f / root;
        m_fW = (rot(j, k) - rot(k, j)) * root;
        *component[j] = (rot(i, j) + rot(j, i)) * root;
        *component[k] = (rot(i, k) + rot(k, i)) * root;
    }
}



}   // namespace f4m_141ba94c0

// @f4 0x141ba98e0
namespace f4m_141ba98e0 {
struct Color_141ba98e0 {
    float r;
    float g;
    float b;
};

// src: reasoned; clamps each channel to at most 1. Name unknown.
void FUN_141ba98e0(Color_141ba98e0* color)
{
    if (color->r > 1.0f) {
        color->r = 1.0f;
    }
    if (color->g > 1.0f) {
        color->g = 1.0f;
    }
    if (color->b > 1.0f) {
        color->b = 1.0f;
    }
}
}   // namespace f4m_141ba98e0
