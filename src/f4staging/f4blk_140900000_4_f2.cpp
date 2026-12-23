// src/f4staging/f4blk_140900000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <math.h>
#include <new>

// @f4 0x140904ee0
namespace f4m_140904ee0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3(const NiPoint3 &other) : x(other.x), y(other.y), z(other.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float Dot(const NiPoint3 &other) const {
    return x * other.x + y * other.y + z * other.z;
  }
  float Length() const { return sqrtf(Dot(*this)); }
};

extern const NiPoint3 DAT_1438487a0;
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];
extern void FUN_141b10d00(BSTArrayBase *);
extern void FUN_141b10fc0(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { FUN_141b10d00(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    const unsigned capacity = ExtendedBuffer.allocator.uiAllocSize;
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {DAT_142c5bf48, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity,
        sizeof(T));
    functor.vtable = DAT_142c496c8;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
class Point {
public:
  unsigned type;
  NiPoint3 m_Point;
};
template <class Shape> class SweptShape;
template <> class SweptShape<Point> {
public:
  unsigned type;
  Point shape;
  NiPoint3 sweep;
};
bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &, NiPoint3 &);

static inline NiPoint3 SupportInline(const Point &point, const NiPoint3 &) {
  return point.m_Point;
}
static inline NiPoint3 SupportInline(const SweptShape<Point> &s,
                                     const NiPoint3 &d) {
  float x = s.shape.m_Point.x;
  float y = s.shape.m_Point.y;
  float z = s.shape.m_Point.z;
  const float sy = s.sweep.y;
  const float sx = s.sweep.x;
  const float sz = s.sweep.z;
  if (d.y * sy + d.x * sx + d.z * sz > 0.0f) {
    x += sx;
    y += sy;
    z += sz;
  }
  return NiPoint3(x, y, z);
}

template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x140904ee0
float CalculateDistance(const SweptShape<Point> &arShape1,
                        const Point &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  {
    const NiPoint3 initialSupport = SupportInline(arShape1, DAT_1438487a0);
    simplex.push_back(initialSupport - SupportInline(arShape2, -DAT_1438487a0));
  }
  float separation;
  {
    const NiPoint3 &initial = simplex.back();
    float x = initial.x;
    float y = initial.y;
    float z = initial.z;
    NiPoint3 currentPoint(x, y, z);
    float distance = FLT_MAX;
    float lowerBound = 0.0f;
    enum IntersectionResult : signed char {
      searching = -1,
      separated = 0,
      intersects = 1
    };
    IntersectionResult result = searching;
    for (unsigned iteration = 0; result == searching && iteration < 20;
         ++iteration) {
      const NiPoint3 previous(x, y, z);
      const float dx = -previous.x, dy = -previous.y, dz = -previous.z;
      const NiPoint3 direction(dx, dy, dz);
      NiPoint3 first = SupportInline(arShape1, direction);
      const NiPoint3 opposite(-dx, -dy, -dz);
      const NiPoint3 second = SupportInline(arShape2, opposite);
      simplex.push_back(first - second);
      distance = previous.Length();
      const float projection = previous.Dot(simplex.back()) / distance;
      lowerBound = lowerBound > projection ? lowerBound : projection;
      if (distance < 0.01 || distance < lowerBound + distance * 0.0001f) {
        result = separated;
      } else {
        const bool containsOrigin = UpdateClosestPoint(simplex, currentPoint);
        z = currentPoint.z;
        y = currentPoint.y;
        x = currentPoint.x;
        if (containsOrigin)
          result = intersects;
      }
    }
    separation = result < intersects && distance > 0.01 ? distance : 0.0f;
  }
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  FUN_141b10fc0(&simplex);
  return separation;
}

} // namespace CombatMathUtilities
}   // namespace f4m_140904ee0
