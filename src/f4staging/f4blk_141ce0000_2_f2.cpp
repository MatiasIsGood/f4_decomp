// src/f4staging/f4blk_141ce0000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x141ce2760
namespace f4m_141ce2760 {
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3 operator+(const NiPoint3& r) const { return NiPoint3(x + r.x, y + r.y, z + r.z); }
    NiPoint3 operator-(const NiPoint3& r) const { return NiPoint3(x - r.x, y - r.y, z - r.z); }
    NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }

    float GetDistance(const NiPoint3& r) const
    {
        float dx = x - r.x;
        float dy = y - r.y;
        float dz = z - r.z;
        return sqrtf(dx * dx + dy * dy + dz * dz);
    }
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    float w;
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& p) : NiPoint3(p) {}
};

class NiColorA
{
public:
    float r, g, b, a;
};

class __declspec(align(16)) NiMatrix3
{
public:
    float entry[3][4];
};

class BSUtilities
{
public:
    static void GetRotationZToVectorTranspose(const NiPoint3A& arVector, NiMatrix3& arMatrix);
};

class BSShapeConstructor
{
public:
    virtual ~BSShapeConstructor();
};

class BSCapsuleConstructor : public BSShapeConstructor
{
public:
    float fRadius;
    float fHeight;
    unsigned int uiSegments;

    BSCapsuleConstructor(float afRadius, float afHeight, unsigned int auiSegments)
        : fRadius(afRadius), fHeight(afHeight), uiSegments(auiSegments) {}
};

class BSGeometryConstructor
{
public:
    void AddWireShape(BSShapeConstructor& arShape, const NiPoint3& arCenter, const NiColorA& arColor, const NiMatrix3& arMatrix) throw();
    void AddWireCapsule(float afRadius, const NiPoint3& arPoint1, const NiPoint3& arPoint2, const NiColorA& arColor);
};

// src: PC_PDB_2019 0x141ce2760
void BSGeometryConstructor::AddWireCapsule(float afRadius, const NiPoint3& arPoint1, const NiPoint3& arPoint2, const NiColorA& arColor)
{
    NiMatrix3 rot;
    BSUtilities::GetRotationZToVectorTranspose(arPoint2 - arPoint1, rot);

    BSCapsuleConstructor capsule(afRadius, arPoint1.GetDistance(arPoint2) + afRadius * 2.0f, 20);
    AddWireShape(capsule, (arPoint1 + arPoint2) * 0.5f, arColor, rot);
}
}   // namespace f4m_141ce2760
