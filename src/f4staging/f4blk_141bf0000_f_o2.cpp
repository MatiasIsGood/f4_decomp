// src/f4staging/f4blk_141bf0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x141bff120
namespace f4m_141bff120 {
// src: PC_PDB_2019 0x141bff120 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts)
class NiStream;
class NiTransform;

// src: PDB 1.10.155 (members, constructors, assignment and the operators used here, with their parameters)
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

    NiPoint3& operator+=(const NiPoint3& pt)
    {
        x += pt.x;
        y += pt.y;
        z += pt.z;
        return *this;
    }

    NiPoint3& operator*=(float fScalar)
    {
        x *= fScalar;
        y *= fScalar;
        z *= fScalar;
        return *this;
    }

    friend NiPoint3 operator*(float fScalar, const NiPoint3& pt)
    {
        NiPoint3 scaled(pt);
        scaled *= fScalar;
        return scaled;
    }

    float x;
    float y;
    float z;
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

// src: PDB 1.10.155 (members, GetNormal)
class NiTrigon
{
public:
    NiPoint3 GetNormal() const;

    NiPoint3 m_kOrigin;
    NiPoint3 m_kEdge0;
    NiPoint3 m_kEdge1;
};

// src: PDB 1.10.155 (the Compute overload used here and its parameters)
class NiSqrDistance
{
public:
    static float Compute(const NiSegment& kSeg, const NiTrigon& kTri, float& fSegParm, float& fTriParm0,
                         float& fTriParm1);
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

// src: PDB 1.10.155 (base, members, GetSegment)
class NiCapsuleBV : public NiBoundingVolume
{
public:
    const NiSegment& GetSegment() const { return m_kCapsule.m_kSegment; }

private:
    NiPoint3 m_kCenter;
    NiPoint3 m_kAxis;
    float m_fExtent;
    NiCapsule m_kCapsule;
};

// src: PDB 1.10.155 (members, virtual slots 0 to 4 and their names)
class NiIntersector
{
public:
    enum IntersectionType
    {
        IT_INVALID = 0,
        IT_EMPTY = 1,
        IT_CONTACT = 2,
        IT_OVERLAP = 3
    };

    virtual ~NiIntersector();
    virtual void Test(const NiPoint3&, const NiPoint3&);
    virtual void Find(const NiPoint3&, const NiPoint3&);
    virtual float Pseudodistance(const NiPoint3&, const NiPoint3&, float) const = 0;
    virtual void ComputeContactInformation(const NiPoint3&, const NiPoint3&) = 0;

protected:
    float m_fMaxTime;
    float m_fDerivativeTimeStep;
    float m_fInvDerivativeTimeStep;
    float m_fPseudodistanceThreshold;
    int m_iMaxIterations;
    IntersectionType m_eIntersectionType;
    float m_fContactTime;
    NiPoint3 m_kContactPoint;
    NiPoint3 m_kContactNormal;
};

// src: PDB 1.10.155 (base, members, Pseudodistance and its parameters)
class NiCapsuleTriIntersector : public NiIntersector
{
public:
    virtual float Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime) const;
    virtual void ComputeContactInformation(const NiPoint3& kV0, const NiPoint3& kV1);

private:
    const NiCapsuleBV& m_kCapsule;
    NiTrigon m_kTri;
    float m_fInvRadiusSqr;
    mutable float m_fParameter0;
    mutable float m_fParameter1;
};

// The capsule and the triangle moved on by fTime at kV0 and kV1: the squared distance from the capsule's segment to
// the triangle, in units of the squared radius, less one (below zero when they overlap). The closest point's
// triangle parameters are kept.
float NiCapsuleTriIntersector::Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime) const
{
    NiSegment kMSegment = m_kCapsule.GetSegment();
    kMSegment.m_kOrigin += fTime * kV0;
    NiTrigon kMTri = m_kTri;
    kMTri.m_kOrigin += fTime * kV1;

    float fSegParameter;
    return NiSqrDistance::Compute(kMSegment, kMTri, fSegParameter, m_fParameter0, m_fParameter1) * m_fInvRadiusSqr -
           1.0f;
}
}   // namespace f4m_141bff120

// @f4 0x141bff400
namespace f4m_141bff400 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiCapsuleTriIntersector;

void FUN_141bfbc90(NiCapsuleTriIntersector* object);  // NiCapsuleTriIntersector's destructor

// src: RTTI (slot 0 of NiCapsuleTriIntersector's vtable, .?AVNiCapsuleTriIntersector@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiCapsuleTriIntersector* object, unsigned int flags)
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
}   // namespace f4m_141bff400

// @f4 0x141bff460
namespace f4m_141bff460 {
struct Point_141bff460
{
    float x, y, z;

    Point_141bff460() {}
    Point_141bff460(float x, float y, float z) : x(x), y(y), z(z) {}
    Point_141bff460 operator-(const Point_141bff460& o) const { return Point_141bff460(x - o.x, y - o.y, z - o.z); }
    Point_141bff460 operator*(float s) const { return Point_141bff460(x * s, y * s, z * s); }
    float Dot(const Point_141bff460& o) const { return x * o.x + y * o.y + z * o.z; }
};

struct Segment_141bff460
{
    Point_141bff460 start;      // 0x00
    Point_141bff460 dir;        // 0x0c
};

float FUN_141bff460(const Point_141bff460* p, const Segment_141bff460* s, float* t)
{
    Point_141bff460 d = *p - s->start;
    float dot = d.Dot(s->dir);
    *t = dot;
    if (!(dot > 0.0f))
    {
        *t = 0.0f;
    }
    else
    {
        float yy = s->dir.y * s->dir.y;
        float zz = s->dir.z * s->dir.z;
        float xx = s->dir.x * s->dir.x;
        float len2 = xx + yy + zz;
        if (dot >= len2)
        {
            *t = 1.0f;
            d = d - s->dir;
        }
        else
        {
            float u = dot / len2;
            *t = u;
            d = d - s->dir * u;
        }
    }
    return d.Dot(d);
}
}   // namespace f4m_141bff460
