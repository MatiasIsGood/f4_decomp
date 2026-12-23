// src/f4staging/f4blk_1424c0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1424c82c0
namespace f4m_1424c82c0 {
// src: PC_PDB_2019 0x1424c82c0
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ix, float iy, float iz) : x(ix), y(iy), z(iz) {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
    NiPoint3 operator-(const NiPoint3& o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    NiPoint3 operator+(const NiPoint3& o) const { return NiPoint3(x + o.x, y + o.y, z + o.z); }
    float Dot(const NiPoint3& o) const { return x * o.x + y * o.y + z * o.z; }
    NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
};

class BSNavmeshMath {
public:
    static bool SegmentCircleIntersection(const NiPoint3& aSegmentStart, const NiPoint3& aSegmentEnd,
                                          const NiPoint3& aCircleCenter, float afCircleRadius);
};

bool BSNavmeshMath::SegmentCircleIntersection(const NiPoint3& aSegmentStart, const NiPoint3& aSegmentEnd,
                                              const NiPoint3& aCircleCenter, float afCircleRadius)
{

    NiPoint3 closest = aSegmentStart;
    NiPoint3 d = aSegmentEnd - aSegmentStart;
    float t = (aCircleCenter - aSegmentStart).Dot(d);
    if (t > 0.0f) {
        float len2 = d.Dot(d);
        if (!(len2 > t)) {
            closest = aSegmentEnd;
        } else {
            closest = aSegmentStart + d * (t / len2);
        }
    }
    NiPoint3 diff = aCircleCenter - closest;
    return afCircleRadius * afCircleRadius > diff.Dot(diff);
}
}   // namespace f4m_1424c82c0

// @f4 0x1424c8a80
namespace f4m_1424c8a80 {
struct CirclePoint {
  float x, y, z;
  CirclePoint(float a, float b, float c) : x(a), y(b), z(c) {}
  CirclePoint(const CirclePoint &p) : x(p.x), y(p.y), z(p.z) {}
  CirclePoint operator-() const { return CirclePoint(-x, -y, -z); }
  CirclePoint &operator+=(const CirclePoint &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
};
struct FlatCircle {
  CirclePoint center;
  float radius;
};
struct CircleSegment {
  CirclePoint start, end;
};

enum IntersectionKind {
  NoContact,
  SecondOnly,
  FirstOnly,
  Tangent,
  TwoCrossings,
  Enclosed
};
enum SegmentLocation { Unclassified, Interior, Endpoint };

struct CircleContact {
  SegmentLocation location;
  float xy[2];
  float fraction;
};

struct CircleIntersections {
  IntersectionKind kind;
  CircleContact contacts[2];
};

bool FUN_1424c8830(const FlatCircle &, const CircleSegment &,
                   CircleIntersections &);

bool FUN_1424c8a80(const FlatCircle &circle, const CircleSegment &segment,
                   CircleIntersections &hits) {
  bool hit = FUN_1424c8830(circle, segment, hits);
  if (hit) {
    CirclePoint delta = segment.start;
    delta += -circle.center;
    if (hits.kind == Tangent) {
      hit = hits.contacts[0].fraction >= -0.001f &&
            !(hits.contacts[0].fraction > 1.001f);
      if (hit) {
        if (hits.contacts[0].fraction >= 0.001f &&
            !(hits.contacts[0].fraction > 0.999f))
          hits.contacts[0].location = Interior;
        else
          hits.contacts[0].location = Endpoint;
      } else
        hits.kind = NoContact;
    } else {
      bool first = hits.contacts[0].fraction >= -0.001f &&
                   !(hits.contacts[0].fraction > 1.001f);
      bool second = hits.contacts[1].fraction >= -0.001f &&
                    !(hits.contacts[1].fraction > 1.001f);
      hit = first || second;
      if (first && second) {
        hits.kind = TwoCrossings;
        if (hits.contacts[0].fraction >= 0.001f &&
            !(hits.contacts[0].fraction > 0.999f))
          hits.contacts[0].location = Interior;
        else
          hits.contacts[0].location = Endpoint;
        if (hits.contacts[1].fraction >= 0.001f &&
            !(hits.contacts[1].fraction > 0.999f))
          hits.contacts[1].location = Interior;
        else
          hits.contacts[1].location = Endpoint;
      } else if (first) {
        hits.kind = FirstOnly;
        if (hits.contacts[0].fraction >= 0.001f &&
            !(hits.contacts[0].fraction > 0.999f))
          hits.contacts[0].location = Interior;
        else
          hits.contacts[0].location = Endpoint;
      } else if (second) {
        hits.kind = SecondOnly;
        hits.contacts[0].xy[0] = hits.contacts[1].xy[0];
        hits.contacts[0].xy[1] = hits.contacts[1].xy[1];
        hits.contacts[0].fraction = hits.contacts[1].fraction;
        if (hits.contacts[0].fraction >= 0.001f &&
            !(hits.contacts[0].fraction > 0.999f))
          hits.contacts[0].location = Interior;
        else
          hits.contacts[0].location = Endpoint;
      } else {
        hits.kind = delta.y * delta.y + delta.x * delta.x <
                            circle.radius * circle.radius
                        ? Enclosed
                        : NoContact;
      }
    }
  }
  return hit;
}
}   // namespace f4m_1424c8a80
