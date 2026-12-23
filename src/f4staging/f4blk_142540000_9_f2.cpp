// src/f4staging/f4blk_142540000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <math.h>

// @f4 0x1425499b0
namespace f4m_1425499b0 {
struct PathPoint {
  float x, y, z;

  PathPoint() {}
  PathPoint(float x, float y, float z) : x(x), y(y), z(z) {}
  PathPoint(const PathPoint &other) : x(other.x), y(other.y), z(other.z) {}
  PathPoint operator+(const PathPoint &v) const {
    return PathPoint(x + v.x, y + v.y, z + v.z);
  }
  PathPoint &operator-=(const PathPoint &v) {
    x -= v.x;
    y -= v.y;
    z -= v.z;
    return *this;
  }
  float normalize() {
    float length = sqrtf(x * x + y * y + z * z);
    if (length > 1.0e-6f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
      length = 0.0f;
    }
    return length;
  }
  float dot(const PathPoint &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathProjection {
  float distance, lastDistance;
  unsigned index, lastEdge;
  bool firstFront, lastFront;
};
struct Outline {
  PathPoint lowerBound, upperBound;
  unsigned pointCapacity : 31, inlinePoints : 1;
  union PointStorage {
    PathPoint *heap;
    float local[30];
  } storage;
  unsigned pointCount;
  char edgeState[12];
  PathPoint *points() {
    return inlinePoints ? reinterpret_cast<PathPoint *>(&storage)
                        : storage.heap;
  }
  void FUN_1425641c0();
  unsigned FUN_142563670(const PathPoint &, const PathPoint &, bool,
                         PathProjection &);
};
extern void FUN_1424c57e0(const PathPoint &, const PathPoint &,
                          const PathPoint &, PathPoint &, float *);
struct PathBoundary {
  char pathState[0x58];
  unsigned outlineCapacity : 31, inlineOutlines : 1;
  union OutlineStorage {
    Outline *heap;
    char local[0x2a0];
  } storage;
  unsigned outlineCount;
  Outline &at(unsigned i) {
    return (inlineOutlines ? reinterpret_cast<Outline *>(&storage)
                           : storage.heap)[i];
  }
  bool FUN_142549d00(const PathPoint &, float offset, Outline &);
  bool FUN_1425499b0(const PathPoint &, const PathPoint &, const void *, float,
                     float);
};
bool PathBoundary::FUN_1425499b0(const PathPoint &origin,
                                 const PathPoint &direction, const void *,
                                 float offset, float reach) {
  bool clear = true;
  if (reach > 0.0f && outlineCount) {
    for (unsigned i = 0; i < outlineCount && clear; ++i) {
      at(i).FUN_1425641c0();
      PathProjection hit;
      PathPoint end = origin + direction;
      at(i).FUN_142563670(origin, end, true, hit);
      clear = hit.distance > reach;
      if (!clear) {
        const PathPoint &a = at(i).points()[hit.index];
        const PathPoint &b = at(i).points()[hit.index + 1];
        PathPoint closest = origin;
        FUN_1424c57e0(origin, a, b, closest, 0);
        closest -= origin;
        float distance = closest.normalize();
        float along = closest.dot(direction);
        if (along > 0.0f && !(distance / along > reach)) {
          float side = hit.distance > 0.0f || hit.distance == -FLT_MAX
                           ? offset
                           : -offset;
          clear = FUN_142549d00(origin, side, at(i));
        } else {
          clear = true;
        }
      }
    }
  }
  return clear;
}
}   // namespace f4m_1425499b0
