// src/f4staging/f4blk_141bf0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x141bfe2b0
namespace f4m_141bfe2b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiBoxCapsuleIntersector;

void FUN_141bfbc90(NiBoxCapsuleIntersector* object);  // NiBoxCapsuleIntersector's destructor

// src: RTTI (slot 0 of NiBoxCapsuleIntersector's vtable, .?AVNiBoxCapsuleIntersector@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiBoxCapsuleIntersector* object, unsigned int flags)
{
    FUN_141bfbc90(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141bfe2b0

// @f4 0x141bfe3b0
namespace f4m_141bfe3b0 {
// Stand-in for the accumulator object reached through parameter 2 at offset 0x398.
// Only vtable slot 5 (byte 0x28) and the 64-bit running total at +0x08 are used;
// the class is never constructed, so no vftable is emitted.
class Accumulator_141bfe3b0 {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual __int64 v05(void* data, unsigned int size);
    __int64 total;   // 0x08
};

// Stand-in for the object in parameter 1. FUN_141c07750 consumes the six 4-byte
// fields at +0x00..+0x14; this function hands the 4-byte field at +0x18 to the
// accumulator.
struct State_141bfe3b0 {
    int field00;   // 0x00
    int field04;   // 0x04
    int field08;   // 0x08
    int field0c;   // 0x0C
    int field10;   // 0x10
    int field14;   // 0x14
    int field18;   // 0x18
};

// Stand-in for parameter 2: only the pointer at +0x398 is read.
struct Arg_141bfe3b0 {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0a0;
    void* unk0a8;
    void* unk0b0;
    void* unk0b8;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    void* unk0e0;
    void* unk0e8;
    void* unk0f0;
    void* unk0f8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1a0;
    void* unk1a8;
    void* unk1b0;
    void* unk1b8;
    void* unk1c0;
    void* unk1c8;
    void* unk1d0;
    void* unk1d8;
    void* unk1e0;
    void* unk1e8;
    void* unk1f0;
    void* unk1f8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2a0;
    void* unk2a8;
    void* unk2b0;
    void* unk2b8;
    void* unk2c0;
    void* unk2c8;
    void* unk2d0;
    void* unk2d8;
    void* unk2e0;
    void* unk2e8;
    void* unk2f0;
    void* unk2f8;
    void* unk300;
    void* unk308;
    void* unk310;
    void* unk318;
    void* unk320;
    void* unk328;
    void* unk330;
    void* unk338;
    void* unk340;
    void* unk348;
    void* unk350;
    void* unk358;
    void* unk360;
    void* unk368;
    void* unk370;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    Accumulator_141bfe3b0* field398;   // 0x398
};

void FUN_141c07750(State_141bfe3b0* self, Arg_141bfe3b0* arg);

// Registers the argument with the two sub-objects of the state, then accumulates the
// state's field at +0x18 into the object held at arg+0x398.
void FUN_141bfe3b0(State_141bfe3b0* self, Arg_141bfe3b0* arg)
{
    FUN_141c07750(self, arg);
    Accumulator_141bfe3b0* acc = arg->field398;
    acc->total += acc->v05(&self->field18, 4);
}
}   // namespace f4m_141bfe3b0

// @f4 0x141bfe400
namespace f4m_141bfe400 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0x18.  src: reasoned name
struct Record {
    char unknown000[0x18];
    uint32_t value;

    void FUN_141bfe400(File* file);
};

void FUN_141c07790(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_141bfe400(File* file)
{
    FUN_141c07790(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_141bfe400

// @f4 0x141bfe440
namespace f4m_141bfe440 {
struct Arg2;
struct Arg1;
struct Object;

struct Arg2
{
	char pad00[0x3c];
	float f3c;
};

struct Arg1
{
	char pad00[0x3c];
	float f3c;
};

struct Object
{
	void** pVtable;
	char pad08[0x38];
	Arg1* p40;
	Arg2* p48;
	float f50;
	unsigned int u54;
	unsigned int u58;
};

extern void* DAT_142e1c260[];
void FUN_141bfbc10(Object*, float, float, float, unsigned int);

Object* FUN_141bfe440(Object* apThis, Arg1* apArg1, Arg2* apArg2, float afArg3, float afArg4, float afArg5, unsigned int auiArg6)
{
	FUN_141bfbc10(apThis, afArg3, afArg4, afArg5, (unsigned int)auiArg6);
	apThis->p40 = apArg1;
	apThis->p48 = apArg2;
	apThis->pVtable = DAT_142e1c260;
	float v0 = apArg1->f3c + apArg2->f3c;
	apThis->u54 = 0x7f7fffff;
	apThis->u58 = 0x7f7fffff;
	apThis->f50 = 1.0f / (v0 * v0);
	return apThis;
}
}   // namespace f4m_141bfe440

// @f4 0x141bfe4d0
namespace f4m_141bfe4d0 {
struct S_00eaee50_Point3
{
    float x, y, z;
    S_00eaee50_Point3(const S_00eaee50_Point3& p):x(p.x),y(p.y),z(p.z){}
    S_00eaee50_Point3()
    {}
    S_00eaee50_Point3(float fx, float fy, float afDepth) : x(fx), y(fy), z(afDepth)
    {}
    S_00eaee50_Point3 operator*(float s) const
    {
        return S_00eaee50_Point3(x * s, y * s, z * s);
    }
    S_00eaee50_Point3& operator+=(const S_00eaee50_Point3& p)
    {
        x += p.x;
        y += p.y;
        z += p.z;
        return *this;
    }
};

struct S_00eaee50_Line
{
    S_00eaee50_Point3 m_kStartPoint;
    S_00eaee50_Point3 m_kLightVector;
};

struct S_00eaee50_Shape
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int field20;
    S_00eaee50_Line m_kLine;
};

float FUN_141bff550(const S_00eaee50_Line& a, const S_00eaee50_Line& b, float* pS, float* pT);

struct S_00eaee50
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    void* field38;
    S_00eaee50_Shape* m_pkShapeA;
    S_00eaee50_Shape* m_pkShapeB;
    float m_fScale;
    float m_fParamA;
    float m_fParamB;

    float FUN_141bfe4d0(const S_00eaee50_Point3& kOffsetA, const S_00eaee50_Point3& kOffsetB, float fTime);
};

float S_00eaee50::FUN_141bfe4d0(const S_00eaee50_Point3& kOffsetA, const S_00eaee50_Point3& kOffsetB, float fTime)

{

    S_00eaee50_Line kA = m_pkShapeA->m_kLine;

    S_00eaee50_Line kB = m_pkShapeB->m_kLine;

    kA.m_kStartPoint += kOffsetA * fTime;

    kB.m_kStartPoint += kOffsetB * fTime;

    return FUN_141bff550(kA, kB, &m_fParamA, &m_fParamB) * m_fScale - 1.0f;

}
}   // namespace f4m_141bfe4d0

// @f4 0x141bfe880
namespace f4m_141bfe880 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiCapsuleCapsuleIntersector;

void FUN_141bfbc90(NiCapsuleCapsuleIntersector* object);  // NiCapsuleCapsuleIntersector's destructor

// src: RTTI (slot 0 of NiCapsuleCapsuleIntersector's vtable, .?AVNiCapsuleCapsuleIntersector@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiCapsuleCapsuleIntersector* object, unsigned int flags)
{
    FUN_141bfbc90(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141bfe880

// @f4 0x141bfe8e0
namespace f4m_141bfe8e0 {
// Stand-in for the intersector base; its constructor is FUN_141bfbc10.
class NiIntersector_FUN_141bfbc10
{
public:
    NiIntersector_FUN_141bfbc10(float time0, float time1, float time2, uint32_t flags);
    virtual ~NiIntersector_FUN_141bfbc10();

    char pad08[0x40 - 0x8];
};

struct Capsule_141bfe8e0
{
    char pad00[0x3c];
    float radius;               // 0x3C
};

struct Sphere_141bfe8e0
{
    char pad00[0x14];
    float radius;               // 0x14
};

// src: RTTI (vtable ??_7NiCapsuleSphereIntersector@@6B@)
class NiCapsuleSphereIntersector : public NiIntersector_FUN_141bfbc10
{
public:
    NiCapsuleSphereIntersector(Capsule_141bfe8e0* capsuleShape, Sphere_141bfe8e0* sphereShape, float time0, float time1, float time2, uint32_t flags);
    virtual ~NiCapsuleSphereIntersector();

    Capsule_141bfe8e0* capsule;   // 0x40
    Sphere_141bfe8e0* sphere;     // 0x48
    float inverseRadiusSquared;   // 0x50
    float contactTime;            // 0x54
};

NiCapsuleSphereIntersector::NiCapsuleSphereIntersector(Capsule_141bfe8e0* capsuleShape, Sphere_141bfe8e0* sphereShape, float time0, float time1, float time2, uint32_t flags)
    : NiIntersector_FUN_141bfbc10(time0, time1, time2, flags), capsule(capsuleShape), sphere(sphereShape)
{
    float radius = capsule->radius + sphere->radius;
    inverseRadiusSquared = 1.0f / (radius * radius);
    contactTime = 3.402823466e+38F;
}
}   // namespace f4m_141bfe8e0

// @f4 0x141bfe970
namespace f4m_141bfe970 {
// Source: FNV nicapsulesphereintersector.cpp, x64 layouts verified.
struct NiPoint3
{
    float x, y, z;

    NiPoint3(const NiPoint3& a):x(a.x),y(a.y),z(a.z){}
    NiPoint3()
    {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ)
    {}
    NiPoint3 operator+(const NiPoint3& kPt) const
    {
        return NiPoint3(x + kPt.x, y + kPt.y, z + kPt.z);
    }
    NiPoint3 operator*(float fScalar) const
    {
        return NiPoint3(x * fScalar, y * fScalar, z * fScalar);
    }
    NiPoint3& operator+=(const NiPoint3& kPt)
    {
        x += kPt.x;
        y += kPt.y;
        z += kPt.z;
        return *this;
    }
};

struct OriginDirectionPair
{
    NiPoint3 m_kStartPoint;
    NiPoint3 m_kLightVector;
};

struct S_00eaea50_Capsule
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int field20;
    OriginDirectionPair m_kOriginDirectionPair;
};

struct S_00eaea50_Sphere
{
    void* unk00;
    NiPoint3 m_kCenter;
};

float __cdecl FUN_141bff460(const NiPoint3& kPt, const OriginDirectionPair& kSeg, float& fParam);

struct S_00eaea50
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    void* field38;
    S_00eaea50_Capsule* m_pkCapsule;
    S_00eaea50_Sphere* m_pkSphere;
    float m_fValue;
    float m_fParam;

    float FUN_141bfe970(const NiPoint3& kV0, const NiPoint3& kV1, float fTime);
};

// @fnv 0x00eaea50
float S_00eaea50::FUN_141bfe970(const NiPoint3& kV0, const NiPoint3& kV1, float fTime)
{
    OriginDirectionPair kSeg = m_pkCapsule->m_kOriginDirectionPair;
    kSeg.m_kStartPoint += kV0 * fTime;
    NiPoint3 kSphereCenter(kV1);
    kSphereCenter.x*=fTime;kSphereCenter.y*=fTime;kSphereCenter.z*=fTime;
    kSphereCenter += m_pkSphere->m_kCenter;
    float fDist = FUN_141bff460(kSphereCenter, kSeg, m_fParam) * m_fValue - 1.0f;
    return fDist;
}
}   // namespace f4m_141bfe970

// @f4 0x141bfeca0
namespace f4m_141bfeca0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiCapsuleSphereIntersector;

void FUN_141bfbc90(NiCapsuleSphereIntersector* object);  // NiCapsuleSphereIntersector's destructor

// src: RTTI (slot 0 of NiCapsuleSphereIntersector's vtable, .?AVNiCapsuleSphereIntersector@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiCapsuleSphereIntersector* object, unsigned int flags)
{
    FUN_141bfbc90(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141bfeca0

// @f4 0x141bfed60
namespace f4m_141bfed60 {
struct TrianglePoint
{
    float x;
    float y;
    float z;

    TrianglePoint()
    {}
    TrianglePoint(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ)
    {}

    TrianglePoint Cross(const TrianglePoint& pt) const
    {
        return TrianglePoint(y * pt.z - z * pt.y, z * pt.x - x * pt.z, x * pt.y - y * pt.x);
    }
    void FUN_1400269b0();
};

struct Triangle
{
    int unk00;
    int unk04;
    int unk08;
    TrianglePoint m_kEdgeA;
    TrianglePoint m_kEdgeB;

    TrianglePoint GetNormal() const;
};

// Computes the cross product of m_kEdgeA and m_kEdgeB, normalizes it, and returns the resulting vector.
// src: New Vegas NiTrigon normal calculation twin.
TrianglePoint Triangle::GetNormal() const
{
    TrianglePoint kNormal = m_kEdgeA.Cross(m_kEdgeB);
    kNormal.FUN_1400269b0();
    return kNormal;
}
}   // namespace f4m_141bfed60

// @f4 0x141bfeee0
namespace f4m_141bfeee0 {
extern "C" void FUN_141b8f960(void* self, void* src);

extern "C" void FUN_141bfeee0(void* self, void* src)
{
    uint8_t* p = static_cast<uint8_t*>(self);
    FUN_141b8f960(p, src);
    FUN_141b8f960(p + 0xC, src);
    FUN_141b8f960(p + 0x18, src);
}
}   // namespace f4m_141bfeee0

// @f4 0x141bfef20
namespace f4m_141bfef20 {
extern "C" void FUN_141b8f9f0(void* self, void* src);

extern "C" void FUN_141bfef20(void* self, void* src)
{
    uint8_t* p = static_cast<uint8_t*>(self);
    FUN_141b8f9f0(p, src);
    FUN_141b8f9f0(p + 0xC, src);
    FUN_141b8f9f0(p + 0x18, src);
}
}   // namespace f4m_141bfef20

// @f4 0x141bfef60
namespace f4m_141bfef60 {
class NiPoint3
{
public:
    float x;
    float y;
    float z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    NiPoint3& operator=(const NiPoint3& kPt)
    {
        x = kPt.x;
        y = kPt.y;
        z = kPt.z;
        return *this;
    }
    NiPoint3& operator-=(const NiPoint3& kPt)
    {
        x -= kPt.x;
        y -= kPt.y;
        z -= kPt.z;
        return *this;
    }
    NiPoint3 operator-(const NiPoint3& kPt) const
    {
        NiPoint3 kResult;
        kResult.x = x - kPt.x;
        kResult.y = y - kPt.y;
        kResult.z = z - kPt.z;
        return kResult;
    }
};

extern NiPoint3 DAT_145c08da0;

class NiTrigon
{
public:
    NiPoint3 m_kOrigin;
    NiPoint3 m_kEdge0;
    NiPoint3 m_kEdge1;
    NiTrigon() : m_kOrigin(DAT_145c08da0), m_kEdge0(DAT_145c08da0), m_kEdge1(DAT_145c08da0) {}
};

class NiBoundingVolume
{
public:
    virtual ~NiBoundingVolume();
};

class NiSegment
{
public:
    NiPoint3 m_kOrigin;
    NiPoint3 m_kDirection;
};

class NiCapsule
{
public:
    NiSegment m_kSegment;
    float m_fRadius;
};

class NiCapsuleBV : public NiBoundingVolume
{
public:
    NiPoint3 m_kCenter;
    NiPoint3 m_kAxis;
    float m_fExtent;
    NiCapsule m_kCapsule;
};

class NiIntersector
{
public:
    NiIntersector(float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations);
    virtual ~NiIntersector();
    float m_fMaxTime;
    float m_fDerivativeTimeStep;
    float m_fInvDerivativeTimeStep;
    float m_fPseudodistanceThreshold;
    int m_iMaxIterations;
    int m_eIntersectionType;
    float m_fContactTime;
    NiPoint3 m_kContactPoint;
    NiPoint3 m_kContactNormal;
};

class NiCapsuleTriIntersector : public NiIntersector
{
public:
    NiCapsuleTriIntersector(const NiCapsuleBV& kCapsule, const NiPoint3& kP0, const NiPoint3& kP1, const NiPoint3& kP2,
        float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations);
    const NiCapsuleBV& m_kCapsule;
    NiTrigon m_kTri;
    float m_fInvRadiusSqr;
    float m_fParameter0;
    float m_fParameter1;
};

// src: PC_PDB_2019 0x141bfef60
NiCapsuleTriIntersector::NiCapsuleTriIntersector(const NiCapsuleBV& kCapsule, const NiPoint3& kP0, const NiPoint3& kP1,
    const NiPoint3& kP2, float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations)
    : NiIntersector(fMaxTime, fDerivativeTimeStep, fPseudodistanceThreshold, iMaxIterations), m_kCapsule(kCapsule)
{
    m_kTri.m_kOrigin = kP0;
    m_kTri.m_kEdge0 = kP1;
    m_kTri.m_kEdge0 -= kP0;
    m_kTri.m_kEdge1 = kP2;
    m_kTri.m_kEdge1 -= kP0;
    m_fInvRadiusSqr = 1.0f / (kCapsule.m_kCapsule.m_fRadius * kCapsule.m_kCapsule.m_fRadius);
    m_fParameter0 = 3.402823466e+38f;
    m_fParameter1 = 3.402823466e+38f;
}
}   // namespace f4m_141bfef60
