// src/f4staging/f4blk_141c00000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141c07050
namespace f4m_141c07050 {
// src: PC_PDB_2019 0x141c07050 (function name)
// src: PDB 1.10.155 (class, method, parameter and local names, layouts)

// src: PDB 1.10.155 (members, constructors, assignment, the difference, operator-=, the dot product, Cross)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& pt) const
    {
        NiPoint3 difference(*this);
        difference -= pt;
        return difference;
    }

    NiPoint3& operator-=(const NiPoint3& pt)
    {
        x -= pt.x;
        y -= pt.y;
        z -= pt.z;
        return *this;
    }
    float operator*(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }
    NiPoint3 Cross(const NiPoint3& pt) const { return NiPoint3(y * pt.z - z * pt.y, z * pt.x - x * pt.z, x * pt.y - y * pt.x); }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (FindIntersection, TestEdgeTri and their parameters)
class NiOBBLeaf
{
protected:
    static int FindIntersection(const NiPoint3* pVer0[3], const NiPoint3* pVer1[3], const NiPoint3& V, float fDT,
                                float& fTMin, NiPoint3& pmin);
    static int TestEdgeTri(const NiPoint3& edge0, const NiPoint3& edge1, const NiPoint3* pVer[3], const NiPoint3& N,
                           float fC, const NiPoint3& V, float fDT, float& fTMin, NiPoint3& pmin);
};

// Whether an edge of the triangle pVer0, moving at V over fDT, meets the triangle pVer1: each of its three edges is
// tested against pVer1's plane (normal N, constant fC), keeping the earliest contact in fTMin and pmin.
int NiOBBLeaf::FindIntersection(const NiPoint3* pVer0[3], const NiPoint3* pVer1[3], const NiPoint3& V, float fDT,
                                float& fTMin, NiPoint3& pmin)
{
    NiPoint3 firstSide = *pVer1[1] - *pVer1[0];
    NiPoint3 secondSide = *pVer1[2] - *pVer1[0];
    NiPoint3 N = firstSide.Cross(secondSide);
    float constant = N * *pVer1[0];

    int result = 0;
    result |= TestEdgeTri(*pVer0[0], *pVer0[1], pVer1, N, constant, V, fDT, fTMin, pmin);
    result |= TestEdgeTri(*pVer0[0], *pVer0[2], pVer1, N, constant, V, fDT, fTMin, pmin);
    result |= TestEdgeTri(*pVer0[1], *pVer0[2], pVer1, N, constant, V, fDT, fTMin, pmin);

    return result;
}
}   // namespace f4m_141c07050

// @f4 0x141c07460
namespace f4m_141c07460 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

class NiPoint3 {
public:
    NiPoint3() : x(DAT_145c08da0), y(DAT_145c08da4), z(DAT_145c08da8) {}
    float x, y, z;
};

class NiAVObject;

class NiCollisionGroup {
public:
    class Intersect {
    public:
        Intersect() : fTime(0.0f), appkTri1(nullptr), appkTri2(nullptr) {}

        NiAVObject* pkRoot0;
        NiAVObject* pkRoot1;
        NiAVObject* pkObj0;
        NiAVObject* pkObj1;
        float fTime;
        NiPoint3 kPoint;
        NiPoint3 kNormal0;
        NiPoint3 kNormal1;
        const NiPoint3** appkTri1;
        const NiPoint3** appkTri2;
    };
};

class NiOBBox {
public:
    void ComputeNormal(const NiPoint3& kPoint, NiPoint3& kNormal) const;
    uint8_t pad00[160 - 8];
};

class NiOBBNode {
protected:
    int CollisionCallback(NiCollisionGroup::Intersect& kIntersect);

public:
    uint8_t pad00[8];
    NiOBBox m_kBox;
};

class NiOBBLeaf : public NiOBBNode {
protected:
    static int FindIntersection(NiOBBLeaf* pTestLeaf0, NiOBBLeaf* pTestLeaf1, float& fTime, NiPoint3& kPoint);

    // src: PC_PDB_2019 0x141c07460
    int FaceFaceCollision(NiOBBLeaf* pTestLeaf, NiAVObject* pkRoot0, NiAVObject* pkRoot1, NiAVObject* pkObj0, NiAVObject* pkObj1, bool& bCollision);

public:
    const NiPoint3* m_pWorldVertex[3];
};

int NiOBBLeaf::FaceFaceCollision(NiOBBLeaf* pTestLeaf, NiAVObject* pkRoot0, NiAVObject* pkRoot1, NiAVObject* pkObj0, NiAVObject* pkObj1, bool& bCollision) {
    NiCollisionGroup::Intersect intr;
    intr.pkObj0 = pkObj0;
    intr.pkObj1 = pkObj1;
    intr.pkRoot0 = pkRoot0;
    intr.pkRoot1 = pkRoot1;

    if (FindIntersection(this, pTestLeaf, intr.fTime, intr.kPoint)) {
        bCollision = true;
        intr.appkTri1 = m_pWorldVertex;
        intr.appkTri2 = pTestLeaf->m_pWorldVertex;
        m_kBox.ComputeNormal(intr.kPoint, intr.kNormal0);
        pTestLeaf->m_kBox.ComputeNormal(intr.kPoint, intr.kNormal1);
        return CollisionCallback(intr);
    }
    return 0;
}
}   // namespace f4m_141c07460

// @f4 0x141c07570
namespace f4m_141c07570 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c03560(void*, int);

void* FUN_141c07570(void* apArg1, int apArg2)
{
    FUN_141c03560(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c07570

// @f4 0x141c07630
namespace f4m_141c07630 {
class NiOBBLeaf;

bool FUN_141c07630(const NiOBBLeaf*)
{
    return true;
}
}   // namespace f4m_141c07630

// @f4 0x141c07640
namespace f4m_141c07640 {
struct Components
{
    float first;
    float second;
    float third;
};

struct ParameterBlock
{
    unsigned char header[0x14];
    Components components;
};

void FUN_141c07640(ParameterBlock* block, const Components& components)
{
    block->components = components;
}
}   // namespace f4m_141c07640

// @f4 0x141c07660
namespace f4m_141c07660 {
struct Point3 { float x,y,z; };
struct Segment { Point3 origin,direction; Point3 FUN_141c07660(float distance); };
// Evaluates origin plus a scaled direction.
Point3 Segment::FUN_141c07660(float distance) {
 Point3 scaled,point;
 scaled.x=distance*direction.x; scaled.y=distance*direction.y; scaled.z=distance*direction.z;
 point.x=origin.x+scaled.x; point.y=origin.y+scaled.y; point.z=origin.z+scaled.z;
 return point;
}
}   // namespace f4m_141c07660

// @f4 0x141c07750
namespace f4m_141c07750 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0xc.  src: reasoned name
struct Owner {
    char unknown000[0xc];
    Member member;

    void FUN_141c07750(Arg* arg);
};

void FUN_141b8f960(Owner* owner, Arg* arg);
void FUN_141b8f960(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::FUN_141c07750(Arg* arg)
{
    FUN_141b8f960(this, arg);
    FUN_141b8f960(&member, arg);
}
}   // namespace f4m_141c07750

// @f4 0x141c07790
namespace f4m_141c07790 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0xc.  src: reasoned name
struct Owner {
    char unknown000[0xc];
    Member member;

    void FUN_141c07790(Arg* arg);
};

void FUN_141b8f9f0(Owner* owner, Arg* arg);
void FUN_141b8f9f0(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::FUN_141c07790(Arg* arg)
{
    FUN_141b8f9f0(this, arg);
    FUN_141b8f9f0(&member, arg);
}
}   // namespace f4m_141c07790

// @f4 0x141c07eb0
namespace f4m_141c07eb0 {
struct BoxVector
{
    float x, y, z;

    BoxVector() {}
    BoxVector(const BoxVector& other)
    {
        y = other.y;
        x = other.x;
        z = other.z;
    }
    BoxVector(float x, float y, float z) : x(x), y(y), z(z) {}

    BoxVector& operator=(const BoxVector& p)
    {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};

struct __declspec(align(16)) PackedBoxVector {
    // The world-space center uses the three spatial lanes.
    union {
        float coordinates[3];
        __m128 packed;
    };

    PackedBoxVector operator*(float scale) const {
        PackedBoxVector result;
        result.packed = _mm_mul_ps(_mm_load_ps(packed.m128_f32), _mm_set1_ps(scale));
        return result;
    }

    PackedBoxVector& operator+=(PackedBoxVector rhs) {
        packed = _mm_add_ps(packed, rhs.packed);
        return *this;
    }

    PackedBoxVector operator+(PackedBoxVector rhs) const {
        PackedBoxVector sum = *this;
        sum += rhs;
        return sum;
    }
};

struct BoxRotation
{
    float entry[3][4];
    BoxVector rotate(const BoxVector& point) const
    {
        const float xFromX = entry[0][0] * point.x;
        return BoxVector(xFromX + entry[1][0] * point.y + entry[2][0] * point.z,
                         entry[0][1] * point.x + entry[1][1] * point.y + entry[2][1] * point.z,
                         entry[0][2] * point.x + entry[1][2] * point.y + entry[2][2] * point.z);
    }
};

struct BoxTransform
{
    BoxRotation rotation;
    BoxVector translation;
    float scale;
};

struct BoxFrame
{
    BoxVector center;
    BoxVector axis[3];
    float extent[3];
};

struct OrientedBoxFrames
{
    BoxFrame model, world;
};

void FUN_141c07eb0(OrientedBoxFrames& box, const BoxTransform& transform)
{
    PackedBoxVector offset;
    offset.coordinates[0] = transform.translation.x;
    offset.coordinates[1] = transform.translation.y;
    offset.coordinates[2] = transform.translation.z;
    PackedBoxVector rotated;
    const BoxVector point = box.model.center;
    rotated.coordinates[0] =
        transform.rotation.entry[0][0] * point.x + transform.rotation.entry[1][0] * point.y +
        transform.rotation.entry[2][0] * point.z;
    rotated.coordinates[1] =
        transform.rotation.entry[0][1] * point.x + transform.rotation.entry[1][1] * point.y +
        transform.rotation.entry[2][1] * point.z;
    rotated.coordinates[2] =
        transform.rotation.entry[0][2] * point.x + transform.rotation.entry[1][2] * point.y +
        transform.rotation.entry[2][2] * point.z;
    PackedBoxVector result = offset + rotated * transform.scale;
    __m128 center = result.packed;
    box.world.center = BoxVector(center.m128_f32[0], center.m128_f32[1], center.m128_f32[2]);
    box.world.axis[0] = transform.rotation.rotate(box.model.axis[0]);
    box.world.axis[1] = transform.rotation.rotate(box.model.axis[1]);
    box.world.axis[2] = transform.rotation.rotate(box.model.axis[2]);
    for (int axis = 0; axis < 3; ++axis)
        box.world.extent[axis] = box.model.extent[axis] * transform.scale;
}
}   // namespace f4m_141c07eb0
