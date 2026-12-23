// src/f4staging/f4blk_1411f0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1411fc370
namespace f4m_1411fc370 {
struct PathPoint {
  float x, y, z;
  PathPoint(float x, float y, float z) : x(x), y(y), z(z) {}
  PathPoint(const PathPoint &p) : x(p.x), y(p.y), z(p.z) {}
  PathPoint operator-(const PathPoint &p) const {
    return PathPoint(x - p.x, y - p.y, z - p.z);
  }
  float dot(const PathPoint &p) const { return x * p.x + y * p.y + z * p.z; }
  float squared() const { return dot(*this); }
};

struct PathLine {
  PathPoint origin, direction;
  float lengthSquared;
  PathLine(const PathPoint &a, const PathPoint &b)
      : origin(a), direction(b - a), lengthSquared(direction.squared()) {}
  float project(const PathPoint &point) const {
    return direction.dot(point - origin) / lengthSquared;
  }
};
struct PathSpan {
  PathPoint start, end;
  unsigned knot;
  float parameter;
};
struct CurveSearch {
  PathPoint FUN_1411f9780(const PathSpan &span, const PathPoint &query) const;
};
struct PathHit {
  PathPoint point;
  float distance;
  int compare(const PathHit &other) const {
    if (other.distance > distance)
      return 1;
    if (distance > other.distance)
      return -1;
    return 0;
  }
  PathHit(const PathPoint &p, float d) : point(p), distance(d) {}
};

class ScrapHeap;
bool FUN_141b10e10(BSTArrayBase &,
                   BSTArrayAllocatorFunctor<BSScrapArrayAllocator> &, void *,
                   unsigned, unsigned, unsigned);
struct PathHits : BSScrapArrayAllocator, BSTArrayBase {
  PathHit &at(unsigned i) { return static_cast<PathHit *>(data)[i]; }
  void find(const PathHit &hit, unsigned &result) {
    unsigned index = ~0u;
    int lo = 0;
    if (!size)
      index = 0;
    else {
      int hi = size - 1;
      while (lo <= hi && index == ~0u) {
        unsigned mid = lo + ((hi - lo) >> 1);
        int order = at(mid).compare(hit);
        if (order < 0)
          hi = mid - 1;
        else if (order > 0)
          lo = mid + 1;
        else
          index = mid;
      }
      if (index == ~0u)
        index = lo;
    }
    result = index;
  }
};
struct PathVisitor {
  const PathPoint &query;
  const CurveSearch &curve;
  float &limit;
  PathHits &hits;
};
int FUN_1411fc370(PathVisitor &visitor, const PathSpan &span) {
  PathPoint a = span.start;
  PathPoint b = span.end;
  PathLine line(a, b);
  float t = line.project(visitor.query);
  if (t >= 0.0f) {
    PathPoint nearest =
        t >= 1.0f ? b : visitor.curve.FUN_1411f9780(span, visitor.query);
    float d = (nearest - visitor.query).squared();
    if (d < visitor.limit) {
      PathHit hit(nearest, d);
      PathHits &hits = visitor.hits;
      unsigned index;
      hits.find(hit, index);
      if (index != ~0u) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&hits);
        if (FUN_141b10e10(hits, allocator, hits.data, hits.capacity, index,
                          sizeof(PathHit)))
          new (static_cast<PathHit *>(hits.data) + index) PathHit(hit);
      }
    }
  } else {
    if (span.parameter > 0.0f) {
      float d = (a - visitor.query).squared();
      visitor.limit = visitor.limit < d ? visitor.limit : d;
    }
  }
  return 1;
}
}   // namespace f4m_1411fc370
