// src/f4staging/f4blk_142490000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <intrin.h>

// @f4 0x142490190
namespace f4m_142490190 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct HeightSource {
    virtual ~HeightSource();

    long refCount;

    bool FUN_1424b3360(uint16_t index, const NiPoint3& point, float* height);
};

struct HeightSourcePointer {
    HeightSource* object;
};

bool FUN_142489a90(const NiPoint3& point);
bool FUN_1424898f0(const NiPoint3& point, HeightSourcePointer& source, uint16_t& index);

struct SavedContext {
    uint32_t value;
};

struct HeightQuery {
    bool FUN_142490190(const NiPoint3& position, float* height);
};

bool HeightQuery::FUN_142490190(const NiPoint3& position, float* height)
{
    SavedContext saved = { DAT_146a8c9c0 };
    DAT_146a8c9c0 = 0x47;
    NiPoint3 point = position;
    bool found = false;
    if (FUN_142489a90(position)) {
        HeightSourcePointer source;
        source.object = 0;
        uint16_t index = 0;
        if (FUN_1424898f0(position, source, index) && source.object->FUN_1424b3360(index, point, height))
            found = fabsf(*height - point.z) < 180.0f;
        HeightSource* current = source.object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            delete current;
    }
    if (!found)
        *height = point.z;
    DAT_146a8c9c0 = saved.value;
    return found;
}
}   // namespace f4m_142490190

// @f4 0x1424902a0
namespace f4m_1424902a0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator+(const NiPoint3 &p) const {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
  friend NiPoint3 operator*(float s, const NiPoint3 &p) {
    return NiPoint3(s * p.x, s * p.y, s * p.z);
  }
  NiPoint3 &operator-=(const NiPoint3 &p) {
    x -= p.x;
    y -= p.y;
    z -= p.z;
    return *this;
  }
  NiPoint3 Cross(const NiPoint3 &p) const {
    return NiPoint3(y * p.z - z * p.y, z * p.x - x * p.z, x * p.y - y * p.x);
  }
  float Dot(const NiPoint3 &p) const { return x * p.x + y * p.y + z * p.z; }
  float SqrLength() const { return x * x + y * y + z * z; }
  float Unitize() {
    float length = sqrtf(x * x + y * y + z * z);
    if (length > 1.0e-6f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      x = 0;
      y = 0;
      z = 0;
      length = 0;
    }
    return length;
  }
};
extern const NiPoint3 DAT_1438487c0, DAT_145c08da0;
extern __declspec(thread) unsigned DAT_146a8c9c0;
class MemoryContext {
  unsigned previous;

public:
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x47; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavmesh, *pNavmeshes, *pCell;
  unsigned short usTriangle;
  unsigned char flags, clientData;
  BSPathingLocation() throw();
  BSPathingLocation(const BSPathingLocation &) throw();
  BSPathingLocation(const NiPoint3 &, const BSPathingLocation &) throw();
  ~BSPathingLocation() throw();
};
class BSPathing {
public:
  struct CheckLineOfSightFilter;
  bool CheckLineOfSight(BSPathingLocation &, const NiPoint3 &,
                        BSPathingLocation *, CheckLineOfSightFilter *) throw();
  bool Check(BSPathingLocation &start, BSPathingLocation &goal,
             BSPathingLocation *out, CheckLineOfSightFilter *filter) {
    MemoryContext scope;
    return CheckLineOfSight(start, goal.Location, out, filter);
  }
  NiPoint3 ComputeInitialTangentForActor(float, const BSPathingLocation &,
                                         const BSPathingLocation &, float);
};
// src: PC_PDB_2019 0x1424902a0
NiPoint3 BSPathing::ComputeInitialTangentForActor(
    float afHeading, const BSPathingLocation &aLocation,
    const BSPathingLocation &aNextLocation, float afRadius) {
  MemoryContext scope;
  NiPoint3 heading(sinf(afHeading), cosf(afHeading), 0.0f);
  BSPathingLocation startLoc(aLocation);
  NiPoint3 start = startLoc.Location;
  NiPoint3 end = start + heading * 256.0f;
  BSPathingLocation retIntersection;
  if (!CheckLineOfSight(startLoc, end, &retIntersection, 0))
    end = retIntersection.Location;

  NiPoint3 delta = end - start;
  NiPoint3 offset = delta.Cross(DAT_1438487c0);
  offset.Unitize();
  offset = offset * afRadius;

  BSPathingLocation startLeft(start - offset, startLoc);
  BSPathingLocation goalLeft(end - offset, startLoc);
  if (!Check(startLeft, goalLeft, &retIntersection, 0)) {
    if ((retIntersection.Location - startLeft.Location).SqrLength() <
        delta.SqrLength())
      end = retIntersection.Location;
  }
  BSPathingLocation startRight(offset + start, startLoc);
  BSPathingLocation goalRight(offset + end, startLoc);
  if (!Check(startRight, goalRight, &retIntersection, 0)) {
    if ((retIntersection.Location - startRight.Location).SqrLength() <
        delta.SqrLength())
      end = retIntersection.Location;
  }
  end -= 1.2f * (afRadius * heading);

  BSPathingLocation nextLoc(aNextLocation);
  NiPoint3 next = nextLoc.Location;
  BSPathingLocation retIntersection2;
  if (!CheckLineOfSight(nextLoc, end, &retIntersection2, 0))
    return DAT_145c08da0;
  BSPathingLocation nextLeft(next - offset, nextLoc);
  BSPathingLocation nextGoalLeft(end - offset, nextLoc);
  if (!Check(nextLeft, nextGoalLeft, &retIntersection2, 0))
    return DAT_145c08da0;
  BSPathingLocation nextRight(next + offset, nextLoc);
  BSPathingLocation nextGoalRight(offset + end, nextLoc);
  if (!Check(nextRight, nextGoalRight, &retIntersection2, 0))
    return DAT_145c08da0;

  NiPoint3 toNext = next - start;
  float distance = toNext.Unitize();
  float dot = toNext.Dot(heading);
  if (dot < -0.7f)
    return DAT_145c08da0;
  if (dot < 0.0f && distance < 64.0f)
    return DAT_145c08da0;
  return end - start;
}
}   // namespace f4m_1424902a0
