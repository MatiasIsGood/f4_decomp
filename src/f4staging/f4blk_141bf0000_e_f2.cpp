// src/f4staging/f4blk_141bf0000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141bfe0c0
namespace f4m_141bfe0c0 {
// src: PC_PDB_2019 0x141bfe0c0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts)
class NiStream;
class NiTransform;
class NiCapsuleBV;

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

    NiPoint3 operator-(const NiPoint3& pt) const
    {
        NiPoint3 difference(*this);
        difference -= pt;
        return difference;
    }

    NiPoint3& operator+=(const NiPoint3& pt)
    {
        x += pt.x;
        y += pt.y;
        z += pt.z;
        return *this;
    }

    NiPoint3& operator-=(const NiPoint3& pt)
    {
        x -= pt.x;
        y -= pt.y;
        z -= pt.z;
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
class NiBox
{
public:
    NiPoint3 m_kCenter;
    NiPoint3 m_akAxis[3];
    float m_afExtent[3];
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

// src: PDB 1.10.155 (base, member, GetCenter, GetAxis, GetExtent, GetNormal and its parameters)
class NiBoxBV : public NiBoundingVolume
{
public:
    const NiPoint3& GetCenter() const { return m_kBox.m_kCenter; }
    const NiPoint3& GetAxis(int i) const { return m_kBox.m_akAxis[i]; }
    float GetExtent(int i) const { return m_kBox.m_afExtent[i]; }

    NiPoint3 GetNormal(int iSign0, int iSign1, int iSign2, const NiPoint3 kVelocity) const;

private:
    NiBox m_kBox;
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

// src: PDB 1.10.155 (base, members, Pseudodistance, ComputeContactInformation and its parameters)
class NiBoxCapsuleIntersector : public NiIntersector
{
public:
    virtual float Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime) const;
    virtual void ComputeContactInformation(const NiPoint3& kV0, const NiPoint3& kV1);

private:
    const NiBoxBV& m_kBox;
    const NiCapsuleBV& m_kCapsule;
    float m_fInvRadiusSqr;
    float m_afParameter[3];
};

// The contact of the box with the capsule: the closest point found in the box (its centre moved on to the contact
// time, then out along each axis by its parameter), and the box's normal at the faces that point lies on, chosen by
// the relative motion.
void NiBoxCapsuleIntersector::ComputeContactInformation(const NiPoint3& kV0, const NiPoint3& kV1)
{
    m_kContactPoint = kV0;
    m_kContactPoint *= m_fContactTime;
    m_kContactPoint += m_kBox.GetCenter();

    // for each axis: -1 or 1 when the point lies on the face at that end of the axis, otherwise 0
    int aiSign[3];
    for (int i = 0; i < 3; i++)
    {
        m_kContactPoint += m_afParameter[i] * m_kBox.GetAxis(i);

        if (m_afParameter[i] == -m_kBox.GetExtent(i))
        {
            aiSign[i] = -1;
        }
        else if (m_afParameter[i] == m_kBox.GetExtent(i))
        {
            aiSign[i] = 1;
        }
        else
        {
            aiSign[i] = 0;
        }
    }

    NiPoint3 relativeVelocity = kV1 - kV0;
    m_kContactNormal = m_kBox.GetNormal(aiSign[0], aiSign[1], aiSign[2], relativeVelocity);
}
}   // namespace f4m_141bfe0c0

// @f4 0x141bfe310
namespace f4m_141bfe310 {
struct FloatData;

bool FUN_141c076a0(const FloatData* self, const FloatData* other);

struct FloatData
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    float value;

    bool FUN_141bfe310(const FloatData* other) const;
};

// Equal when the base data is equal and the values are equal.
bool FloatData::FUN_141bfe310(const FloatData* other) const
{
    if (FUN_141c076a0(this, other) && value == other->value)
        return true;
    return false;
}
}   // namespace f4m_141bfe310

// @f4 0x141bfe360
namespace f4m_141bfe360 {
class NiSegment {
    float origin[3], direction[3];
public:
    bool operator==(const NiSegment&) const;
};
class NiCapsule {
    NiSegment m_kSegment;
    float m_fRadius;
public:
    bool operator==(const NiCapsule& other) const {
        return m_kSegment == other.m_kSegment && m_fRadius == other.m_fRadius;
    }
    bool operator!=(const NiCapsule&) const;
};
// src: PC_PDB_2019 0x141bfe360
bool NiCapsule::operator!=(const NiCapsule& other) const {
    return !(*this == other);
}
}   // namespace f4m_141bfe360

// @f4 0x141bfe640
namespace f4m_141bfe640 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &p) { *this = p; }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }

  NiPoint3 &operator-=(const NiPoint3 &rhs) {
    x -= rhs.x;
    y -= rhs.y;
    z -= rhs.z;
    return *this;
  }

  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }

  bool operator==(const NiPoint3 &p) const {
    return x == p.x && y == p.y && z == p.z;
  }
};

struct Segment {
  NiPoint3 origin, direction;
};
struct CapsuleVolume {
  virtual ~CapsuleVolume();
  NiPoint3 center, axis;
  float extent;
  Segment segment;
  float radius;
};
struct NiCapsuleCapsuleIntersector {
  virtual ~NiCapsuleCapsuleIntersector();
  float maxTime, timeStep, inverseTimeStep, tolerance;
  unsigned maxIterations, type;
  float time;
  NiPoint3 point, normal;
  CapsuleVolume *first, *second;
  float distanceSquared, firstParameter, secondParameter;
  void ComputeContactInformation(const NiPoint3 &, const NiPoint3 &);
};
extern void FUN_141c07660(const Segment &, NiPoint3 &, float);
extern float FUN_1400269b0(NiPoint3 &);
extern const NiPoint3 DAT_1438487c0;

// src: RTTI class and corresponding box-sphere contact method
void NiCapsuleCapsuleIntersector::ComputeContactInformation(
    const NiPoint3 &velocity0, const NiPoint3 &velocity1) {
  NiPoint3 first, second;
  FUN_141c07660(this->first->segment, first, firstParameter);
  FUN_141c07660(this->second->segment, second, secondParameter);
  if (type == 2) {
    first += velocity0 * time;
    second += velocity1 * time;
    const NiPoint3 contactCenter = first;
    normal = second;
    normal -= first;
    FUN_1400269b0(normal);
    point = normal;
    point *= this->first->radius;
    point += contactCenter;
  } else {
    point = second;
    point += first;
    point *= 0.5f;
    if (second == first)
      normal = DAT_1438487c0;
    else {
      normal = second;
      normal -= first;
      FUN_1400269b0(normal);
    }
  }
}
}   // namespace f4m_141bfe640

// @f4 0x141bfea80
namespace f4m_141bfea80 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &p) { *this = p; }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }

  NiPoint3 &operator-=(const NiPoint3 &rhs) {
    x -= rhs.x;
    y -= rhs.y;
    z -= rhs.z;
    return *this;
  }

  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }

  bool operator==(const NiPoint3 &p) const {
    return x == p.x && y == p.y && z == p.z;
  }
};

struct Segment {
  NiPoint3 origin, direction;
};
struct CapsuleVolume {
  virtual ~CapsuleVolume();
  NiPoint3 center, axis;
  float extent;
  Segment segment;
  float radius;
};
struct SphereVolume {
  virtual ~SphereVolume();
  NiPoint3 center;
  float radius;
};
struct NiCapsuleSphereIntersector {
  virtual ~NiCapsuleSphereIntersector();
  float maxTime, timeStep, inverseTimeStep, tolerance;
  unsigned maxIterations, type;
  float time;
  NiPoint3 point, normal;
  CapsuleVolume *first;
  SphereVolume *second;
  float distanceSquared, firstParameter;
  void ComputeContactInformation(const NiPoint3 &, const NiPoint3 &);
};
extern void FUN_141c07660(const Segment &, NiPoint3 &, float);
extern float FUN_1400269b0(NiPoint3 &);
extern const NiPoint3 DAT_1438487c0;

// src: RTTI class and corresponding box-sphere contact method
void NiCapsuleSphereIntersector::ComputeContactInformation(
    const NiPoint3 &velocity0, const NiPoint3 &velocity1) {
  NiPoint3 first;
  FUN_141c07660(this->first->segment, first, firstParameter);
  NiPoint3 second = this->second->center;
  if (type == 2) {
    first += velocity0 * time;
    second += velocity1 * time;
    const NiPoint3 contactCenter = first;
    normal = second;
    normal -= first;
    FUN_1400269b0(normal);
    point = normal;
    point *= this->first->radius;
    point += contactCenter;
  } else {
    point = first;
    point += second;
    point *= 0.5f;
    if (first == second)
      normal = DAT_1438487c0;
    else {
      normal = second;
      normal -= first;
      FUN_1400269b0(normal);
    }
  }
}
}   // namespace f4m_141bfea80
