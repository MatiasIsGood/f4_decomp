// src/f4staging/f4blk_141be0000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x141bee5c0
namespace f4m_141bee5c0 {
struct PlaneComponents
{
    float x;
    float y;
    float z;
    float distance;
};

struct NormalizedPlaneStorage
{
    void* vtable;
    PlaneComponents plane;
};

// src: reasoned name; normalizes a plane's normal and scales its distance by the same length.
void NormalizePlaneComponents(NormalizedPlaneStorage* output, const PlaneComponents* input)
{
    float x = input->x;
    float y = input->y;
    float z = input->z;
    float distance = input->distance;
    float length = sqrtf(x * x + y * y + z * z);
    if (length > 0.000001f) {
        float reciprocal = 1.0f / length;
        x *= reciprocal;
        y *= reciprocal;
        z *= reciprocal;
    } else {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
        length = 0.0f;
    }
    output->plane.x = x;
    output->plane.y = y;
    output->plane.z = z;
    output->plane.distance = distance / length;
}
}   // namespace f4m_141bee5c0

// @f4 0x141bee7e0
namespace f4m_141bee7e0 {
// src: modding community (NiPlane: normal and constant)
struct NiPlane {
    NiPoint3 normal;
    float constant;
};

// src: RTTI (.?AVNiHalfSpaceBV@@) and the modding community (Gamebryo NiBoundingVolume: Type() is slot 3, 5 is the
// half-space type)
class NiHalfSpaceBV {
public:
    virtual ~NiHalfSpaceBV();
    virtual void Unk01();
    virtual void Unk02();
    virtual int Type() const;

    NiPlane plane;  // 08
};

// src: modding community (NiBoundingVolume::operator==, slot 9, here NiHalfSpaceBV's) and RTTI. Equal when the other
// volume is a half space with the same plane.
bool IsEqual(NiHalfSpaceBV* bv, NiHalfSpaceBV* other)
{
    if (other->Type() != 5) {
        return false;
    }
    if (other->plane.normal.x != bv->plane.normal.x || other->plane.normal.y != bv->plane.normal.y ||
        other->plane.normal.z != bv->plane.normal.z || other->plane.constant != bv->plane.constant) {
        return false;
    }
    return true;
}
}   // namespace f4m_141bee7e0

// @f4 0x141bee870
namespace f4m_141bee870 {
// src: PC_PDB_2019 0x141bee870 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)
class NiStream;
class NiTransform;

// src: PDB 1.10.155 (members, constructors, Dot, the difference, operator-=)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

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
    float Dot(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (members, GetNormal, Distance)
class NiPlane
{
public:
    const NiPoint3& GetNormal() const { return m_kNormal; }
    // the signed distance of the point from the plane, positive on the side the normal points to
    float Distance(const NiPoint3& kPoint) const { return m_kNormal.Dot(kPoint) - m_fConstant; }

    NiPoint3 m_kNormal;
    float m_fConstant;
};

// src: PDB 1.10.155 (members)
class NiSphere
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

// src: PDB 1.10.155 (virtual slots 0 to 9 and their names)
class NiBoundingVolume
{
public:
    virtual void LoadBinary(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual ~NiBoundingVolume();
    virtual int Type() const;
    virtual unsigned WhichObjectIntersect() const;
    virtual void UpdateWorldData(const NiBoundingVolume&, const NiTransform&) = 0;
    virtual NiBoundingVolume* Create() const = 0;
    virtual NiBoundingVolume* Clone() const = 0;
    virtual void Copy(const NiBoundingVolume&) = 0;
    virtual bool operator==(const NiBoundingVolume&) const = 0;
};

// src: PDB 1.10.155 (base, member, GetSphere, GetCenter)
class NiSphereBV : public NiBoundingVolume
{
public:
    const NiSphere& GetSphere() const { return m_kSphere; }
    const NiPoint3& GetCenter() const { return m_kSphere.m_kCenter; }

private:
    NiSphere m_kSphere;
};

// src: PDB 1.10.155 (base, members, HalfSpaceSphereTestIntersect and its parameters)
class NiHalfSpaceBV : public NiBoundingVolume
{
public:
    static bool HalfSpaceSphereTestIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
                                             const NiBoundingVolume& kABV1, const NiPoint3& kV1);

private:
    NiPlane m_kPlane;
    NiPoint3 m_kCenter;
};

// Whether the sphere kABV1, moving at kV1, meets the half space kABV0, moving at kV0, within fTime: at once when it
// already touches the half space, otherwise when it moves towards the plane and reaches it in time.
bool NiHalfSpaceBV::HalfSpaceSphereTestIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
                                                 const NiBoundingVolume& kABV1, const NiPoint3& kV1)
{
    const NiHalfSpaceBV& halfSpace = static_cast<const NiHalfSpaceBV&>(kABV0);
    const NiSphereBV& sphere = static_cast<const NiSphereBV&>(kABV1);
    const NiPlane& plane = halfSpace.m_kPlane;

    float signedDistance = plane.Distance(sphere.GetCenter());
    if (signedDistance >= -sphere.GetSphere().m_fRadius)
    {
        return true;
    }

    // in the plane's frame: the plane stands still and the sphere moves at the difference of the velocities
    NiPoint3 relativeVelocity = kV1 - kV0;
    float approach = plane.GetNormal().Dot(relativeVelocity);

    if (approach <= 0.0f)
    {
        return false;
    }

    return signedDistance + fTime * approach >= -sphere.GetSphere().m_fRadius;
}
}   // namespace f4m_141bee870

// @f4 0x141bee970
namespace f4m_141bee970 {
// src: PC_PDB_2019 0x141bee970 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)
class NiStream;
class NiTransform;

// src: PDB 1.10.155 (members, constructors, Dot, the difference, operator-=)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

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
    float Dot(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (members, GetNormal, Distance)
class NiPlane
{
public:
    const NiPoint3& GetNormal() const { return m_kNormal; }
    // the signed distance of the point from the plane, positive on the side the normal points to
    float Distance(const NiPoint3& kPoint) const { return m_kNormal.Dot(kPoint) - m_fConstant; }

    NiPoint3 m_kNormal;
    float m_fConstant;
};

// src: PDB 1.10.155 (members)
class NiSphere
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

// src: PDB 1.10.155 (virtual slots 0 to 9 and their names)
class NiBoundingVolume
{
public:
    virtual void LoadBinary(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual ~NiBoundingVolume();
    virtual int Type() const;
    virtual unsigned WhichObjectIntersect() const;
    virtual void UpdateWorldData(const NiBoundingVolume&, const NiTransform&) = 0;
    virtual NiBoundingVolume* Create() const = 0;
    virtual NiBoundingVolume* Clone() const = 0;
    virtual void Copy(const NiBoundingVolume&) = 0;
    virtual bool operator==(const NiBoundingVolume&) const = 0;
};

// src: PDB 1.10.155 (members)
class NiBox
{
public:
    NiPoint3 m_kCenter;
    NiPoint3 m_akAxis[3];
    float m_afExtent[3];
};

// src: PDB 1.10.155 (base, member, GetBox, GetCenter)
class NiBoxBV : public NiBoundingVolume
{
public:
    const NiBox& GetBox() const { return m_kBox; }
    const NiPoint3& GetCenter() const { return m_kBox.m_kCenter; }

private:
    NiBox m_kBox;
};

// src: PDB 1.10.155 (function name and parameter)
inline float NiAbs(float fValue)
{
    return fabsf(fValue);
}

// src: PDB 1.10.155 (base, members, HalfSpaceBoxTestIntersect and its parameters)
class NiHalfSpaceBV : public NiBoundingVolume
{
public:
    static bool HalfSpaceBoxTestIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
                                          const NiBoundingVolume& kABV1, const NiPoint3& kV1);

private:
    NiPlane m_kPlane;
    NiPoint3 m_kCenter;
};

// Whether the box kABV1, moving at kV1, meets the half space kABV0, moving at kV0, within fTime. The box reaches as
// far towards the plane as the sum of its extents projected on the normal; it meets the half space at once when its
// centre is that close already, otherwise when it moves towards the plane and gets that close in time.
bool NiHalfSpaceBV::HalfSpaceBoxTestIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
                                              const NiBoundingVolume& kABV1, const NiPoint3& kV1)
{
    const NiHalfSpaceBV& halfSpace = static_cast<const NiHalfSpaceBV&>(kABV0);
    const NiBoxBV& boxVolume = static_cast<const NiBoxBV&>(kABV1);
    const NiPlane& plane = halfSpace.m_kPlane;
    const NiBox& box = boxVolume.GetBox();

    float projected[3] = {box.m_afExtent[0] * plane.GetNormal().Dot(box.m_akAxis[0]),
                          box.m_afExtent[1] * plane.GetNormal().Dot(box.m_akAxis[1]),
                          box.m_afExtent[2] * plane.GetNormal().Dot(box.m_akAxis[2])};

    float reach = NiAbs(projected[0]) + NiAbs(projected[1]) + NiAbs(projected[2]);

    float signedDistance = plane.Distance(boxVolume.GetCenter());
    if (signedDistance >= -reach)
    {
        return true;
    }

    // in the plane's frame: the plane stands still and the box moves at the difference of the velocities
    NiPoint3 relativeVelocity = kV1 - kV0;
    float approach = plane.GetNormal().Dot(relativeVelocity);

    if (approach <= 0.0f)
    {
        return false;
    }

    return signedDistance + fTime * approach >= -reach;
}
}   // namespace f4m_141bee970

// @f4 0x141beeb00
namespace f4m_141beeb00 {
// src: PC_PDB_2019 0x141beeb00 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)
class NiStream;
class NiTransform;

// src: PDB 1.10.155 (members, constructors, Dot, the difference, operator-=)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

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
    float Dot(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (members, GetNormal, Distance)
class NiPlane
{
public:
    const NiPoint3& GetNormal() const { return m_kNormal; }
    // the signed distance of the point from the plane, positive on the side the normal points to
    float Distance(const NiPoint3& kPoint) const { return m_kNormal.Dot(kPoint) - m_fConstant; }

    NiPoint3 m_kNormal;
    float m_fConstant;
};

// src: PDB 1.10.155 (members)
class NiSegment
{
public:
    NiPoint3 m_kOrigin;
    NiPoint3 m_kDirection;
};

// src: PDB 1.10.155 (members)
class NiCapsule
{
public:
    NiSegment m_kSegment;
    float m_fRadius;
};
// src: PDB 1.10.155 (virtual slots 0 to 9 and their names)
class NiBoundingVolume
{
public:
    virtual void LoadBinary(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual ~NiBoundingVolume();
    virtual int Type() const;
    virtual unsigned WhichObjectIntersect() const;
    virtual void UpdateWorldData(const NiBoundingVolume&, const NiTransform&) = 0;
    virtual NiBoundingVolume* Create() const = 0;
    virtual NiBoundingVolume* Clone() const = 0;
    virtual void Copy(const NiBoundingVolume&) = 0;
    virtual bool operator==(const NiBoundingVolume&) const = 0;
};

// src: PDB 1.10.155 (base, members, GetCapsule)
class NiCapsuleBV : public NiBoundingVolume
{
public:
    const NiCapsule& GetCapsule() const { return m_kCapsule; }

private:
    NiPoint3 m_kCenter;
    NiPoint3 m_kAxis;
    float m_fExtent;
    NiCapsule m_kCapsule;
};

// src: PDB 1.10.155 (base, members, HalfSpaceCapsuleTestIntersect and its parameters)
class NiHalfSpaceBV : public NiBoundingVolume
{
public:
    static bool HalfSpaceCapsuleTestIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
                                              const NiBoundingVolume& kABV1, const NiPoint3& kV1);

private:
    NiPlane m_kPlane;
    NiPoint3 m_kCenter;
};

// Whether the capsule kABV1, moving at kV1, meets the half space kABV0, moving at kV0, within fTime: at once when
// either end of its segment already lies within its radius of the half space, otherwise when it moves towards the
// plane and one of the ends reaches it in time.
bool NiHalfSpaceBV::HalfSpaceCapsuleTestIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
                                                  const NiBoundingVolume& kABV1, const NiPoint3& kV1)
{
    const NiHalfSpaceBV& halfSpace = static_cast<const NiHalfSpaceBV&>(kABV0);
    const NiCapsuleBV& capsule = static_cast<const NiCapsuleBV&>(kABV1);
    const NiPlane& plane = halfSpace.m_kPlane;
    const NiCapsule& shape = capsule.GetCapsule();

    float startDistance = plane.Distance(shape.m_kSegment.m_kOrigin);
    if (startDistance >= -shape.m_fRadius)
    {
        return true;
    }

    float endDistance = startDistance + plane.GetNormal().Dot(shape.m_kSegment.m_kDirection);
    if (endDistance >= -shape.m_fRadius)
    {
        return true;
    }

    // in the plane's frame: the plane stands still and the capsule moves at the difference of the velocities
    NiPoint3 relativeVelocity = kV1 - kV0;
    float approach = plane.GetNormal().Dot(relativeVelocity);

    if (approach <= 0.0f)
    {
        return false;
    }

    float reach = -(shape.m_fRadius + fTime * approach);
    return startDistance >= reach || endDistance >= reach;
}
}   // namespace f4m_141beeb00
