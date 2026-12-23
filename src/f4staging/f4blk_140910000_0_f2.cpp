// src/f4staging/f4blk_140910000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <math.h>
#include <new>

// @f4 0x140910670
namespace f4m_140910670 {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 p(*this);
    p.x *= scale;
    p.y *= scale;
    p.z *= scale;
    return p;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 result(*this);
    result.x -= rhs.x;
    result.y -= rhs.y;
    result.z -= rhs.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float Length() const {
    float sum = x * x;
    sum += y * y;
    sum += z * z;
    return sqrtf(sum);
  }
  void Unitize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      const float inverse = 1.0f / length;
      *this *= inverse;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};

extern const float DAT_142c4caf0;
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
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {DAT_142c5bf48, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = DAT_142c496c8;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
class Box;
class Capsule {
public:
  unsigned int shapeType;
  struct LineSegment {
    NiPoint3 start, direction;
    float lengthSquared;
    const NiPoint3 &Start() const { return start; }
    NiPoint3 End() const {
      const NiPoint3 &base = Start();
      return direction + base;
    }
  } segment;
  float radius;
};
NiPoint3 CalculateSupport(const Capsule &, const NiPoint3 &);
NiPoint3 CalculateSupport(const Box &, const NiPoint3 &);
bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &, NiPoint3 &);

static __forceinline NiPoint3 Support(const Capsule &c, const NiPoint3 &d) {
  NiPoint3 unit(d);
  unit.Unitize();
  return (unit.dot(c.segment.direction) > 0.0f ? c.segment.End()
                                               : c.segment.Start()) +
         unit * c.radius;
}

template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x140910670
float CalculateDistance(const Capsule &arShape1, const Box &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  NiPoint3 currentPoint;
  {
    NiPoint3 first = CalculateSupport(arShape1, DAT_1438487a0);
    currentPoint.x = -DAT_1438487a0.x;
    currentPoint.y = -DAT_1438487a0.y;
    currentPoint.z = -DAT_1438487a0.z;
    NiPoint3 second = CalculateSupport(arShape2, currentPoint);
    simplex.push_back(first - second);
  }
  enum Result : signed char { Searching = -1, Separated, Intersecting };
  Result result = Searching;
  const NiPoint3 &initial = simplex.back();
  float x = initial.x;
  float y = initial.y;
  float z = initial.z;
  currentPoint.x = x;
  currentPoint.y = y;
  currentPoint.z = z;
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == Searching && iteration < 20;
       ++iteration) {
    NiPoint3 previous;
    previous.x = x;
    previous.y = y;
    previous.z = z;
    NiPoint3 dir = -previous;
    NiPoint3 point = Support(arShape1, dir);
    NiPoint3 opposite = CalculateSupport(arShape2, -dir);
    simplex.push_back(point - opposite);
    distance = previous.Length();
    const float projection = previous.dot(simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance < 0.01 ||
        previous.Length() < minimum + previous.Length() * DAT_142c4caf0)
      result = Separated;
    else {
      const bool containsOrigin = UpdateClosestPoint(simplex, currentPoint);
      z = currentPoint.z;
      y = currentPoint.y;
      x = currentPoint.x;
      if (containsOrigin)
        result = Intersecting;
    }
  }
  if (!(result < Intersecting && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  FUN_141b10fc0(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace f4m_140910670

// @f4 0x140910b70
namespace f4m_140910b70 {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 p(*this);
    p.x *= scale;
    p.y *= scale;
    p.z *= scale;
    return p;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 result(*this);
    result.x -= rhs.x;
    result.y -= rhs.y;
    result.z -= rhs.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float Length() const {
    float sum = x * x;
    sum += y * y;
    sum += z * z;
    return sqrtf(sum);
  }
  void Unitize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      const float inverse = 1.0f / length;
      *this *= inverse;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};

extern const float DAT_142c4caf0;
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
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {DAT_142c5bf48, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = DAT_142c496c8;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
class Cone;
class Capsule {
public:
  unsigned int shapeType;
  struct LineSegment {
    NiPoint3 start, direction;
    float lengthSquared;
    const NiPoint3 &Start() const { return start; }
    NiPoint3 End() const {
      const NiPoint3 &base = Start();
      return direction + base;
    }
  } segment;
  float radius;
};
NiPoint3 CalculateSupport(const Capsule &, const NiPoint3 &);
NiPoint3 CalculateSupport(const Cone &, const NiPoint3 &);
bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &, NiPoint3 &);

static __forceinline NiPoint3 Support(const Capsule &c, const NiPoint3 &d) {
  NiPoint3 unit(d);
  unit.Unitize();
  return (unit.dot(c.segment.direction) > 0.0f ? c.segment.End()
                                               : c.segment.Start()) +
         unit * c.radius;
}

template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x140910b70
float CalculateDistance(const Capsule &arShape1, const Cone &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  NiPoint3 currentPoint;
  {
    NiPoint3 first = CalculateSupport(arShape1, DAT_1438487a0);
    currentPoint.x = -DAT_1438487a0.x;
    currentPoint.y = -DAT_1438487a0.y;
    currentPoint.z = -DAT_1438487a0.z;
    NiPoint3 second = CalculateSupport(arShape2, currentPoint);
    simplex.push_back(first - second);
  }
  enum Result : signed char { Searching = -1, Separated, Intersecting };
  Result result = Searching;
  const NiPoint3 &initial = simplex.back();
  float x = initial.x;
  float y = initial.y;
  float z = initial.z;
  currentPoint.x = x;
  currentPoint.y = y;
  currentPoint.z = z;
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == Searching && iteration < 20;
       ++iteration) {
    NiPoint3 previous;
    previous.x = x;
    previous.y = y;
    previous.z = z;
    NiPoint3 dir = -previous;
    NiPoint3 point = Support(arShape1, dir);
    NiPoint3 opposite = CalculateSupport(arShape2, -dir);
    simplex.push_back(point - opposite);
    distance = previous.Length();
    const float projection = previous.dot(simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance < 0.01 ||
        previous.Length() < minimum + previous.Length() * DAT_142c4caf0)
      result = Separated;
    else {
      const bool containsOrigin = UpdateClosestPoint(simplex, currentPoint);
      z = currentPoint.z;
      y = currentPoint.y;
      x = currentPoint.x;
      if (containsOrigin)
        result = Intersecting;
    }
  }
  if (!(result < Intersecting && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  FUN_141b10fc0(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace f4m_140910b70
