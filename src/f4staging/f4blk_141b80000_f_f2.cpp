// src/f4staging/f4blk_141b80000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <xmmintrin.h>

// @f4 0x141b8f6d0
namespace f4m_141b8f6d0 {
extern float DAT_142c48d68;
extern "C" __declspec(dllimport) int __cdecl _isnan(double);
extern "C" __declspec(dllimport) int __cdecl _finite(double);

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    bool IsOk() const;
};

// src: PC_PDB_2019 0x141b8f6d0
bool NiPoint3::IsOk() const
{
    if (x != DAT_142c48d68 && !_isnan((double)x) && _finite((double)x) &&
        y != DAT_142c48d68 && !_isnan((double)y) && _finite((double)y) &&
        z != DAT_142c48d68 && !_isnan((double)z) && _finite((double)z))
        return true;
    return false;
}
}   // namespace f4m_141b8f6d0

// @f4 0x141b8f780
namespace f4m_141b8f780 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern float DAT_145c08d90;

class NiPoint3
{
public:
    float unknown000;
    float unknown004;

    float GetUnclampedZAngleFromVector(void) const;
};

float FUN_141b8f780(NiPoint3* object)
{
    float angle = object->GetUnclampedZAngleFromVector();
    if (object->unknown000 != 0.0f || object->unknown004 != 0.0f) {
        angle = fmodf(angle, DAT_145c08d90);
        if (angle < 0.0f)
            angle += DAT_145c08d90;
    }
    return angle;
}
}   // namespace f4m_141b8f780

// @f4 0x141b8f7d0
namespace f4m_141b8f7d0 {
class NiPoint3;
class NiPoint3 {
public:
    float GetUnclampedZAngleFromVector() const;
};

extern float DAT_145c08d94;
extern float DAT_145c08d98;

// src: PC_PDB_2019 0x141b8f7d0
float NiPoint3::GetUnclampedZAngleFromVector() const
{
    uint8_t *self = (uint8_t *)this;
    float v1;
    float v2;

    v2 = *(float *)self;
    v1 = *(float *)(self + 4);
    if (v1 != 0.0f) {
        v2 = (float)atanf(v2 / v1);
        if (!(0.0f <= v1)) {
            return v2 + 3.1415927f;
        }
    }
    else {
        if (0.0f < v2) {
            return DAT_145c08d98;
        }
        if (v2 != 0.0f) {
            return DAT_145c08d94 * 270.0f;
        }
        v2 = 3.402823466e+38f;
    }
    return v2;
}
}   // namespace f4m_141b8f7d0

// @f4 0x141b8fa80
namespace f4m_141b8fa80 {
extern void* FUN_141b3d6c0(size_t bytes);

unsigned* FUN_141b8fa80()
{
    unsigned* table = static_cast<unsigned*>(FUN_141b3d6c0(256 * sizeof(unsigned)));
    float sample;
    unsigned* bits = reinterpret_cast<unsigned*>(&sample);
    for (unsigned index = 0; index < 128; ++index) {
        *bits = (index << 16) | 0x3f800000;
        sample = sqrtf(sample);
        table[index] = *bits & 0x007fffff;

        *bits = (index << 16) | 0x40000000;
        sample = sqrtf(sample);
        table[index + 128] = *bits & 0x007fffff;
    }
    return table;
}
}   // namespace f4m_141b8fa80

// @f4 0x141b8fe30
namespace f4m_141b8fe30 {
extern "C" bool FUN_1401e48b0(void* a, void* b);

struct Cls_141b8fe30 {
    uint8_t unk00[0x30];
    float f30;
    float f34;
    float f38;
    float f3c;
};

extern "C" bool FUN_141b8fe30(Cls_141b8fe30* self, Cls_141b8fe30* other)
{
    if (FUN_1401e48b0(self, other) &&
        self->f30 == other->f30 &&
        self->f34 == other->f34 &&
        self->f38 == other->f38 &&
        self->f3c == other->f3c)
    {
        return false;
    }
    return true;
}
}   // namespace f4m_141b8fe30

// @f4 0x141b8fea0
namespace f4m_141b8fea0 {
inline unsigned int XMVector4EqualR_(__m128 V1, __m128 V2)
{
    unsigned int CR = 0;
    __m128 vTemp = _mm_cmpeq_ps(V1, V2);
    int iTest = _mm_movemask_ps(vTemp);
    if (iTest == 0xf)
        CR = 0x80;
    else if (!iTest)
        CR = 0x20;
    return CR;
}

inline bool XMComparisonAllTrue_(unsigned int CR) { return (CR & 0x80) == 0x80; }

class NiPoint3 {
public:
    bool operator==(const NiPoint3& pt) const { return x == pt.x && y == pt.y && z == pt.z; }
    float x, y, z;
};

class NiPoint4 {
public:
    __m128 m_kVector;
};

class NiMatrix3 {
public:
    bool operator==(const NiMatrix3& mat) const
    {
        return XMComparisonAllTrue_(XMVector4EqualR_(m_pEntry[0].m_kVector, mat.m_pEntry[0].m_kVector)) &&
            XMComparisonAllTrue_(XMVector4EqualR_(m_pEntry[1].m_kVector, mat.m_pEntry[1].m_kVector)) &&
            XMComparisonAllTrue_(XMVector4EqualR_(m_pEntry[2].m_kVector, mat.m_pEntry[2].m_kVector));
    }
    NiPoint4 m_pEntry[3];
};

extern "C" const NiMatrix3 DAT_143848810;
extern "C" const NiPoint3 DAT_145c08da0;

class NiTransform {
public:
    bool IsIdentity() const;
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PC_PDB_2019 0x141b8fea0
bool NiTransform::IsIdentity() const
{
    bool bResult = false;
    if (m_Rotate == DAT_143848810 && m_Translate == DAT_145c08da0)
        bResult = fabsf(m_fScale - 1.0f) <= 0.0001;
    return bResult;
}
}   // namespace f4m_141b8fea0
