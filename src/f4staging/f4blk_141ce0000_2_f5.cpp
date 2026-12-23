// src/f4staging/f4blk_141ce0000_2_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141ce21a0
namespace f4m_141ce21a0 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3 operator+(const NiPoint3& arPt) const { return NiPoint3(x + arPt.x, y + arPt.y, z + arPt.z); }
    NiPoint3 operator-(const NiPoint3& arPt) const { return NiPoint3(x - arPt.x, y - arPt.y, z - arPt.z); }
    NiPoint3 operator*(float afScalar) const { return NiPoint3(x * afScalar, y * afScalar, z * afScalar); }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
};

__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(const NiPoint3& arPt) { x = arPt.x; y = arPt.y; z = arPt.z; }
    float w;
};

class NiMatrix3 {
public:
    float entry[3][3];
};

class NiColorA {
public:
    float r;
    float g;
    float b;
    float a;
};

class BSUtilities {
public:
    static void GetRotationZToVectorTranspose(const NiPoint3A& arVector, NiMatrix3& arMatrix);
};

class BSShapeConstructor {
public:
    BSShapeConstructor() {}
    virtual ~BSShapeConstructor();
};

class BSCylinderConstructor : public BSShapeConstructor {
public:
    BSCylinderConstructor(float afRadius1, float afRadius2, float afHeight, unsigned int auiSegments = 36)
        : fRadius1(afRadius1), fRadius2(afRadius2), fHeight(afHeight), uiSegments(auiSegments), unk18(0) {}

    float fRadius1;         // +0x08
    float fRadius2;         // +0x0c
    float fHeight;          // +0x10
    unsigned int uiSegments;// +0x14
    uint8_t unk18;          // +0x18
};

class BSGeometryConstructor {
public:
    void AddShape(BSShapeConstructor& arShape, const NiPoint3& arCenter, const NiColorA& arColor, const NiMatrix3& arOrientation);
    void AddCone(float afRadius2, float afRadius1, const NiPoint3& arPoint1, const NiPoint3& arPoint2, const NiColorA& arColor);
};

// src: PC_PDB_2019 0x141ce21a0
void BSGeometryConstructor::AddCone(float afRadius2, float afRadius1, const NiPoint3& arPoint1, const NiPoint3& arPoint2, const NiColorA& arColor)
{
    NiMatrix3 orientation;
    BSUtilities::GetRotationZToVectorTranspose(NiPoint3A(arPoint2 - arPoint1), orientation);
    BSCylinderConstructor coneConstructor(afRadius1, afRadius2, (arPoint1 - arPoint2).Length());
    AddShape(coneConstructor, (arPoint1 + arPoint2) * 0.5f, arColor, orientation);
}
}   // namespace f4m_141ce21a0

// @f4 0x141ce2330
namespace f4m_141ce2330 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3 operator+(const NiPoint3& arPt) const { return NiPoint3(x + arPt.x, y + arPt.y, z + arPt.z); }
    NiPoint3 operator-(const NiPoint3& arPt) const { return NiPoint3(x - arPt.x, y - arPt.y, z - arPt.z); }
    NiPoint3 operator*(float afScalar) const { return NiPoint3(x * afScalar, y * afScalar, z * afScalar); }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
};

__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(const NiPoint3& arPt) { x = arPt.x; y = arPt.y; z = arPt.z; }
    float w;
};

class NiMatrix3 {
public:
    float entry[3][3];
};

class NiColorA {
public:
    float r;
    float g;
    float b;
    float a;
};

class BSUtilities {
public:
    static void GetRotationZToVectorTranspose(const NiPoint3A& arVector, NiMatrix3& arMatrix);
};

class BSShapeConstructor {
public:
    BSShapeConstructor() {}
    virtual ~BSShapeConstructor();
};

class BSCylinderConstructor : public BSShapeConstructor {
public:
    BSCylinderConstructor(float afRadius1, float afRadius2, float afHeight, unsigned int auiSegments = 36)
        : fRadius1(afRadius1), fRadius2(afRadius2), fHeight(afHeight), uiSegments(auiSegments), unk18(0) {}

    float fRadius1;         // +0x08
    float fRadius2;         // +0x0c
    float fHeight;          // +0x10
    unsigned int uiSegments;// +0x14
    uint8_t unk18;          // +0x18
};

class BSGeometryConstructor {
public:
    void AddWireShape(BSShapeConstructor& arShape, const NiPoint3& arCenter, const NiColorA& arColor, const NiMatrix3& arOrientation);
    void AddWireCone(float afRadius1, float afRadius2, const NiPoint3& arPoint1, const NiPoint3& arPoint2, const NiColorA& arColor);
};

// src: PC_PDB_2019 0x141ce2330
void BSGeometryConstructor::AddWireCone(float afRadius1, float afRadius2, const NiPoint3& arPoint1, const NiPoint3& arPoint2, const NiColorA& arColor)
{
    NiMatrix3 orientation;
    BSUtilities::GetRotationZToVectorTranspose(NiPoint3A(arPoint2 - arPoint1), orientation);
    BSCylinderConstructor coneConstructor(afRadius2, afRadius1, (arPoint1 - arPoint2).Length());
    AddWireShape(coneConstructor, (arPoint1 + arPoint2) * 0.5f, arColor, orientation);
}
}   // namespace f4m_141ce2330

// @f4 0x141ce2580
namespace f4m_141ce2580 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3 operator+(const NiPoint3& arPt) const { return NiPoint3(x + arPt.x, y + arPt.y, z + arPt.z); }
    NiPoint3 operator-(const NiPoint3& arPt) const { return NiPoint3(x - arPt.x, y - arPt.y, z - arPt.z); }
    NiPoint3 operator*(float afScalar) const { return NiPoint3(x * afScalar, y * afScalar, z * afScalar); }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
};

__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(const NiPoint3& arPt) { x = arPt.x; y = arPt.y; z = arPt.z; }
    float w;
};

class NiMatrix3 {
public:
    float entry[3][3];
};

class NiColorA {
public:
    float r;
    float g;
    float b;
    float a;
};

class BSUtilities {
public:
    static void GetRotationZToVectorTranspose(const NiPoint3A& arVector, NiMatrix3& arMatrix);
};

class BSShapeConstructor {
public:
    BSShapeConstructor() {}
    virtual ~BSShapeConstructor();
};

class BSCapsuleConstructor : public BSShapeConstructor {
public:
    BSCapsuleConstructor(float afRadius, float afLength, unsigned int auiSegments = 36)
        : fRadius(afRadius), fLength(afLength), uiSegments(auiSegments) {}

    float fRadius;         // +0x08
    float fLength;         // +0x0c
    unsigned int uiSegments; // +0x10
    unsigned int unk14;      // +0x14

    float unk18;             // +0x18
};

class BSGeometryConstructor {
public:
    void AddShape(BSShapeConstructor& arShape, const NiPoint3& arCenter, const NiColorA& arColor, const NiMatrix3& arOrientation);
    void AddCapsule(float afRadius, const NiPoint3& arPoint1, const NiPoint3& arPoint2, const NiColorA& arColor);
};

// src: PC_PDB_2019 0x141ce2580
void BSGeometryConstructor::AddCapsule(float afRadius, const NiPoint3& arPoint1, const NiPoint3& arPoint2, const NiColorA& arColor)
{
    NiMatrix3 orientation;
    BSUtilities::GetRotationZToVectorTranspose(NiPoint3A(arPoint2 - arPoint1), orientation);
    BSCapsuleConstructor capsuleConstructor(afRadius, (arPoint1 - arPoint2).Length() + afRadius * 2.0f);
    AddShape(capsuleConstructor, (arPoint1 + arPoint2) * 0.5f, arColor, orientation);
}
}   // namespace f4m_141ce2580
