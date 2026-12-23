// src/f4staging/f4blk_141be0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x141bee290
namespace f4m_141bee290 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (NiBoundingVolume, vtable slot 0 is its scalar deleting destructor)
class NiBoundingVolume
{
public:
	virtual ~NiBoundingVolume() {}

	void* FUN_141bee290(unsigned int flags);
};

void* NiBoundingVolume::FUN_141bee290(unsigned int flags)
{
	this->NiBoundingVolume::~NiBoundingVolume();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141bee290

// @f4 0x141bee2e0
namespace f4m_141bee2e0 {
struct NiPoint3_141bee2e0 {
    float x;
    float y;
    float z;

    NiPoint3_141bee2e0& operator+=(const NiPoint3_141bee2e0& arPt)
    {
        x += arPt.x;
        y += arPt.y;
        z += arPt.z;
        return *this;
    }

    NiPoint3_141bee2e0& operator*=(float afScalar)
    {
        x *= afScalar;
        y *= afScalar;
        z *= afScalar;
        return *this;
    }
};

struct NiSegment {
    NiPoint3_141bee2e0 m_kOrigin;
    NiPoint3_141bee2e0 m_kDirection;
};

struct NiCapsule {
    NiSegment m_kSegment;
    float m_fRadius;
};

class NiBoundingVolume {
public:
    virtual ~NiBoundingVolume();
};

class NiCapsuleBV : public NiBoundingVolume {
public:
    NiPoint3_141bee2e0 m_kCenter;
    NiPoint3_141bee2e0 m_kAxis;
    float m_fExtent;
    NiCapsule m_kCapsule;

protected:
    void CalculateCapsule();
};

// src: PC_PDB_2019 0x141bee2e0
void NiCapsuleBV::CalculateCapsule()
{
    NiPoint3_141bee2e0* pOrigin = &m_kCapsule.m_kSegment.m_kOrigin;
    *pOrigin = m_kAxis;
    *pOrigin *= (m_kCapsule.m_fRadius - m_fExtent);
    *pOrigin += m_kCenter;

    NiPoint3_141bee2e0* pDir = &m_kCapsule.m_kSegment.m_kDirection;
    *pDir = m_kAxis;
    *pDir *= (m_fExtent - m_kCapsule.m_fRadius) * 2.0f;
}
}   // namespace f4m_141bee2e0

// @f4 0x141bee390
namespace f4m_141bee390 {
class MemoryManager;
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once
extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: Gamebryo (NiPoint3, copied float by float)
struct CapsulePoint3 {
    float x;
    float y;
    float z;

    CapsulePoint3(const CapsulePoint3& other) throw() : x(other.x), y(other.y), z(other.z) {}
};

class NiCapsuleBV;
class NiCapsuleBVView;
extern CapsulePoint3 DAT_145c08da0;   // NiPoint3::ZERO
extern CapsulePoint3 DAT_1438487a0;   // the default axis
extern float DAT_142c48d60;           // 1.0
NiCapsuleBV* FUN_141becc40(void* memory, float radius, float extent, CapsulePoint3 center, CapsulePoint3 axis);  // the constructor; returns it

// src: RTTI (slot 6 of NiCapsuleBV's vtable) and Gamebryo (Create): a new unit capsule on the engine heap (radius
// and extent 1, centered at the origin on the default axis).
NiCapsuleBV* Create(NiCapsuleBVView* volume)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x40, 0, false);
    if (memory) {
        return FUN_141becc40(memory, DAT_142c48d60, DAT_142c48d60, DAT_145c08da0, DAT_1438487a0);
    }
    return 0;
}
}   // namespace f4m_141bee390

// @f4 0x141bee4b0
namespace f4m_141bee4b0 {
class NiCapsuleBV;

unsigned int FUN_141bee4b0(const NiCapsuleBV*)
{
    return 2u;
}
}   // namespace f4m_141bee4b0

// @f4 0x141bee4c0
namespace f4m_141bee4c0 {
class Result2;

class Result2
{

public:
	virtual void V0(unsigned __int64);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_145c08da0[];
extern char DAT_1438487b0[];
void FUN_141b0f450(void*, void*);
Result2* FUN_141bf0550(unsigned __int64, void*, void*);

Result2* FUN_141bee4c0(unsigned __int64 auiArg0)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x28, 0, false);
	Result2* v0;
	if (r1)
	{
	Result2* r2 = FUN_141bf0550(r1, DAT_145c08da0, DAT_1438487b0);
	v0 = r2;
	}
	else
	{
	v0 = 0;
	}
	v0->V0(auiArg0);
	return v0;
}
}   // namespace f4m_141bee4c0

// @f4 0x141bee540
namespace f4m_141bee540 {
struct Stream;
struct Point3 {
    float x;
    float y;
    float z;
};
struct Plane {
    Point3 normal;
    float constant;
};
struct BoundingVolume {
    const void* methods;
};
struct HalfSpaceVolume {
    BoundingVolume base;
    Plane plane;
    Point3 center;

    void FUN_141bee540(Stream& stream);
};

void FUN_141bf3570(BoundingVolume*, Stream&);
void FUN_141baae50(Plane*, Stream&);
void FUN_141b8f960(Point3*, Stream&);

void HalfSpaceVolume::FUN_141bee540(Stream& stream)
{
    FUN_141bf3570(&base, stream);
    FUN_141baae50(&plane, stream);
    return FUN_141b8f960(&center, stream);
}
}   // namespace f4m_141bee540

// @f4 0x141bee580
namespace f4m_141bee580 {
// Reference: saved FNV NiHalfSpaceBV stream method; target base and two member bindings independently verified. Reference name is not assumed as target identity.
struct Stream;struct Member16 {float x,y,z,w;void FUN_141baaea0(Stream&);};struct Member12 {float x,y,z;void FUN_141b8f9f0(Stream&);};
struct Object {void* field0;Member16 first;Member12 second;void FUN_141bf3580(Stream&);void FUN_141bee580(Stream&);};
void Object::FUN_141bee580(Stream& stream){FUN_141bf3580(stream);first.FUN_141baaea0(stream);second.FUN_141b8f9f0(stream);}
}   // namespace f4m_141bee580

// @f4 0x141bee660
namespace f4m_141bee660 {
struct Point{float x,y,z;Point(){}Point(float a,float b,float c):x(a),y(b),z(c){}Point& operator=(const Point& p){x=p.x;y=p.y;z=p.z;return *this;} float Dot(const Point& p)const{return x*p.x+y*p.y+z*p.z;}};
struct Matrix{float m00,m01,m02,m03,m10,m11,m12,m13,m20,m21,m22,m23;Point operator*(const Point& p)const{return Point(p.x*m00+p.y*m10+p.z*m20,p.x*m01+p.y*m11+p.z*m21,p.x*m02+p.y*m12+p.z*m22);}};
struct Transform{Matrix rotation;Point translation;float scale;};
struct Plane{void* vtable;Point normal;float constant;void FUN_141bee660(const Plane&,const Transform&);};
void Plane::FUN_141bee660(const Plane& model,const Transform& world){Point n=world.rotation*model.normal;float c=world.translation.Dot(n)+world.scale*model.constant;normal=n;constant=c;}
}   // namespace f4m_141bee660

// @f4 0x141bee730
namespace f4m_141bee730 {
// Whether another half-space bounding volume has the same plane as this one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// The plane as the NIF format names its type (src: nif.xml (NifTools), NiPlane).
struct NiPlane
{
    float normal[3];
    float constant;
};

// src: RTTI (NiHalfSpaceBV; base NiBoundingVolume); the field as the NIF format names it (src: nif.xml (NifTools),
// HalfSpaceBV: Plane).
class NiHalfSpaceBV
{
public:
    virtual ~NiHalfSpaceBV();
    bool FUN_141bee730(const NiHalfSpaceBV& other) const;
    bool FUN_141bee5c0(const NiPlane& plane) const;   // whether a plane is this one's

    NiPlane plane;   // 008
};

bool NiHalfSpaceBV::FUN_141bee730(const NiHalfSpaceBV& other) const
{
    return FUN_141bee5c0(other.plane);
}
}   // namespace f4m_141bee730

// @f4 0x141bee850
namespace f4m_141bee850 {
class Object_141bee850 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual bool Slot09();
};

// src: reasoned; the negation of vtable slot 9 (a second class). Name unknown.
bool FUN_141bee850(Object_141bee850* object)
{
    return !object->Slot09();
}
}   // namespace f4m_141bee850

// @f4 0x141beec50
namespace f4m_141beec50 {
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

    float operator*(const NiPoint3& kPt) const { return x * kPt.x + y * kPt.y + z * kPt.z; }
};

class NiPlane
{
public:
    NiPoint3 m_kNormal;
    float m_fConstant;

    const NiPoint3& GetNormal() const { return m_kNormal; }
    float GetConstant() const { return m_fConstant; }
};

// Bounding volume bounded by a single plane (RTTI NiHalfSpaceBV).
struct NiHalfSpaceBV
{
    const void* const* vtable;
    NiPlane m_kPlane;

    const NiPlane& GetPlane() const { return m_kPlane; }
};

// Tests two moving half spaces for contact within the time step: they always meet unless their
// normals are opposite, and opposite half spaces meet when the gap closes in time.
bool FUN_141beec50(float fTime, const NiHalfSpaceBV& kBV0, const NiPoint3& kV0, const NiHalfSpaceBV& kBV1,
    const NiPoint3& kV1)
{
    const NiPlane& kP0 = kBV0.GetPlane();
    const NiPlane& kP1 = kBV1.GetPlane();
    if (kP0.GetNormal() * kP1.GetNormal() > -0.999999f)
        return true;

    float fC1 = kP1.GetConstant();
    float fC0 = kP0.GetConstant();
    if (!(fC0 > -fC1))
        return true;

    NiPoint3 kV;
    kV.z = kV1.z - kV0.z;
    kV.y = kV1.y - kV0.y;
    kV.x = kV1.x - kV0.x;
    float fDot = kP0.GetNormal() * kV;
    if (!(fDot > 0.0f))
        return false;
    return fDot * fTime - fC1 >= fC0;
}
}   // namespace f4m_141beec50

// @f4 0x141beed60
namespace f4m_141beed60 {
struct NiPoint3 {
    float x, y, z;
    float operator*(const NiPoint3& p) const { return x * p.x + y * p.y + z * p.z; }
    NiPoint3 operator-(const NiPoint3& p) const
    {
        NiPoint3 r = *this;
        r.x -= p.x;
        r.y -= p.y;
        r.z -= p.z;
        return r;
    }
};

struct NiPlane {
    NiPoint3 normal;
    float constant;
    float Distance(const NiPoint3& p) const { return normal * p - constant; }
};

class NiBoundingVolume {
public:
    virtual ~NiBoundingVolume();
};

class NiHalfSpaceBV : public NiBoundingVolume {
public:
    NiPlane m_kPlane;
    NiPoint3 m_kCenter;

    static bool HalfSpaceTriTestIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
                                          const NiPoint3& kVert0, const NiPoint3& kVert1, const NiPoint3& kVert2,
                                          const NiPoint3& kV1);
};

// src: PC_PDB_2019 0x141beed60
bool NiHalfSpaceBV::HalfSpaceTriTestIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
                                              const NiPoint3& kVert0, const NiPoint3& kVert1,
                                              const NiPoint3& kVert2, const NiPoint3& kV1)
{
    const NiHalfSpaceBV& hs = static_cast<const NiHalfSpaceBV&>(kABV0);
    const NiPlane& pl = hs.m_kPlane;
    float d0 = pl.Distance(kVert0);
    if (d0 >= 0.0f)
        return true;
    float d1 = pl.Distance(kVert1);
    if (d1 >= 0.0f)
        return true;
    float d2 = pl.Distance(kVert2);
    if (d2 >= 0.0f)
        return true;
    float rel = pl.normal * (kV1 - kV0);
    if (!(rel > 0.0f))
        return false;
    float t = -(rel * fTime);
    return d0 >= t || d1 >= t || d2 >= t;
}
}   // namespace f4m_141beed60

// @f4 0x141beeed0
namespace f4m_141beeed0 {
struct CollisionVector
{
    float x, y, z;
    CollisionVector() {}
    CollisionVector(float a, float b, float c) : x(a), y(b), z(c) {}

    CollisionVector& operator=(const CollisionVector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }

    CollisionVector& operator+=(const CollisionVector& v)
    {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }

    CollisionVector& operator-=(const CollisionVector& v)
    {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }

    CollisionVector& operator*=(float s)
    {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }

    float Dot(const CollisionVector& v) const
    {
        return x * v.x + y * v.y + z * v.z;
    }
};

struct CollisionPlane
{
    CollisionVector normal;
    float constant;
    float Distance(const CollisionVector& point) const { return normal.Dot(point) - constant; }
};

struct CollisionVolume
{
    virtual ~CollisionVolume();
};

struct CollisionHalfSpace : CollisionVolume
{
    CollisionPlane plane;
};

struct CollisionSphere : CollisionVolume
{
    CollisionVector center;
    float radius;
};

// src: reasoned from the half-space and moving sphere contact equations
bool FindHalfSpaceSphereContact(float duration, const CollisionHalfSpace& halfSpace,
                   const CollisionVector& planeVelocity, const CollisionSphere& sphere,
                   const CollisionVector& sphereVelocity, float& contactTime,
                   CollisionVector& contact, bool calcNormals,
                   CollisionVector& planeNormal, CollisionVector& sphereNormal)
{
    const CollisionPlane& plane = halfSpace.plane;
    float distance = plane.Distance(sphere.center);
    if (distance >= -sphere.radius) {
        contactTime = 0.0f;
        contact = plane.normal;
        contact *= -distance;
        contact += sphere.center;
        if (calcNormals) {
            sphereNormal = plane.normal;
            planeNormal = sphereNormal;
            planeNormal *= -1.0f;
        }
        return true;
    }

    CollisionVector relative;
    relative = sphereVelocity;
    relative -= planeVelocity;
    float speed = plane.normal.Dot(relative);
    if (!(speed > 0.0f && distance + speed * duration >= -sphere.radius))
        return false;
    contactTime = -((sphere.radius + distance) / speed);
    if (calcNormals) {
        sphereNormal = plane.normal;
        planeNormal = sphereNormal;
        planeNormal *= -1.0f;
    }
    CollisionVector offset;
    offset = sphereNormal;
    offset *= sphere.radius;
    contact = sphereVelocity;
    contact *= contactTime;
    contact += offset;
    contact += sphere.center;
    return true;
}
}   // namespace f4m_141beeed0
