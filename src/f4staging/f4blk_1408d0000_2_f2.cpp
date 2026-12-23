// src/f4staging/f4blk_1408d0000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <math.h>
#include <new>

// @f4 0x1408d21d0
namespace f4m_1408d21d0 {
class NiPoint3 {
  public:
    float x, y, z;
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3 &other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    float Dot(const NiPoint3 &other) const { return x * other.x + y * other.y + z * other.z; }
    float Length() const { return sqrtf(Dot(*this)); }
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
    void *QBuffer() { return uiUsingInternalBuffer ? Buffer.local : Buffer.heap; }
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

template <class T, class Allocator> class BSTArray;

template <>
class BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<48>> : public BSTSmallArrayHeapAllocator<48>,
                                                           public BSTArrayBase {
    typedef BSTSmallArrayHeapAllocator<48> Allocator;

  public:
    void Clear(bool abFreeMemory) {
        if (ExtendedBuffer.allocator.QBuffer()) {
            if (abFreeMemory)
                ExtendedBuffer.allocator.Deallocate();
            size = 0;
        }
    }
    NiPoint3 *data() { return static_cast<NiPoint3 *>(ExtendedBuffer.allocator.QBuffer()); }
    NiPoint3 &back() { return data()[size - 1]; }
    unsigned Add(NiPoint3 &&amValue) {
        struct AllocatorFunctor {
            const void **vtable;
            Allocator *allocator;
        } functor = {DAT_142c5bf48, this};
        unsigned index =
            AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
                             ExtendedBuffer.allocator.uiAllocSize, sizeof(NiPoint3));
        functor.vtable = DAT_142c496c8;
        new (data() + index) NiPoint3(amValue);
        return index;
    }
};

template <class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
class AABB;
class HalfSpace;
template <class Shape> class SweptShape;
template <class First, class Second>
NiPoint3 CalculateSupport(const First &, const Second &, const NiPoint3 &);
bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &, NiPoint3 &);

template <class First, class Second> float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1408d21d0
float CalculateDistance(const SweptShape<SweptShape<AABB>> &arShape1, const HalfSpace &arShape2) {
    BSTSmallArray<NiPoint3, 4> simplex;
    FUN_141b10d00(&simplex);
    simplex.Add(CalculateSupport(arShape1, arShape2, DAT_1438487a0));
    const NiPoint3 &initial = simplex.back();
    float x = initial.x;
    float y = initial.y;
    float z = initial.z;
    NiPoint3 currentPoint(x, y, z);
    float distance = FLT_MAX;
    float lowerBound = 0.0f;
    enum IntersectionResult : signed char { searching = -1, separated = 0, intersects = 1 };
    IntersectionResult result = searching;
    for (unsigned iteration = 0; result == searching && iteration < 20; ++iteration) {
        const NiPoint3 previous(x, y, z);
        simplex.Add(CalculateSupport(arShape1, arShape2, -previous));
        distance = previous.Length();
        const float projection = previous.Dot(simplex.back()) / distance;
        lowerBound = lowerBound > projection ? lowerBound : projection;
        const float upperBound = previous.Length();
        if (distance < 0.01 || upperBound < lowerBound + previous.Length() * DAT_142c4caf0) {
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
    const float separation = result < intersects && distance > 0.01 ? distance : 0.0f;
    simplex.Clear(true);
    FUN_141b10fc0(&simplex);
    return separation;
}

}
}   // namespace f4m_1408d21d0

// @f4 0x1408d2540
namespace f4m_1408d2540 {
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
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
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
class AABB {
public:
  unsigned type;
  NiPoint3 minimum;
  NiPoint3 maximum;
};
template <class Shape> class SweptShape {
public:
  unsigned type;
  Shape shape;
  NiPoint3 sweep;
};
class Point {
public:
  unsigned type;
  NiPoint3 m_Point;
};
template <class Shape>
NiPoint3 CalculateSupport(const SweptShape<Shape> &, const NiPoint3 &);
bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &, NiPoint3 &);

static __forceinline NiPoint3 SupportInline(const AABB &s, const NiPoint3 &d) {
  float z = d.z > 0.0f ? s.maximum.z : s.minimum.z;
  float y = d.y > 0.0f ? s.maximum.y : s.minimum.y;
  float x = d.x > 0.0f ? s.maximum.x : s.minimum.x;
  return NiPoint3(x, y, z);
}
static __forceinline NiPoint3 SupportInline(const Point &p, const NiPoint3 &) {
  return p.m_Point;
}
template <class Shape>
static __forceinline NiPoint3
FinishSweep(const NiPoint3 &base, const Shape &shape, const NiPoint3 &dir) {
  NiPoint3 support(base);
  if (dir.Dot(shape.sweep) > 0.0f)
    support += shape.sweep;
  return support;
}

static __forceinline NiPoint3 SupportInline(const SweptShape<AABB> &a,
                                            const NiPoint3 &dir) {
  NiPoint3 support = SupportInline(a.shape, dir);
  const NiPoint3 &delta = a.sweep;
  if (delta.Dot(dir) > 0.0f)
    support += delta;
  return support;
}
template <class Shape>
static __forceinline NiPoint3 SupportInline(const SweptShape<Shape> &a,
                                            const NiPoint3 &dir) {
  const NiPoint3 inner = SupportInline(a.shape, dir);
  return FinishSweep(inner, a, dir);
}

template <class Shape>
static __forceinline NiPoint3 Difference(const SweptShape<Shape> &a,
                                         const Point &b, const NiPoint3 &dir) {
  const NiPoint3 first = SupportInline(a, dir);
  const NiPoint3 second = SupportInline(b, -dir);
  return first - second;
}

template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1408d2540
float CalculateDistance(const SweptShape<SweptShape<AABB>> &arShape1,
                        const Point &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  {
    const NiPoint3 base = CalculateSupport(arShape1.shape, DAT_1438487a0);
    const NiPoint3 initialSupport = FinishSweep(base, arShape1, DAT_1438487a0);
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
      const NiPoint3 direction(-x, -y, -z);
      simplex.push_back(Difference(arShape1, arShape2, direction));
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
}   // namespace f4m_1408d2540

// @f4 0x1408d2a70
namespace f4m_1408d2a70 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3(const NiPoint3 &other) : x(other.x), y(other.y), z(other.z) {}
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float Dot(const NiPoint3 &other) const { return x * other.x + y * other.y + z * other.z; }
  float Length() const { return sqrtf(Dot(*this)); }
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
  void *GetBuffer() { return uiUsingInternalBuffer ? Buffer.local : Buffer.heap; }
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

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { FUN_141b10d00(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {DAT_142c5bf48, this};
    unsigned index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
                                      ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = DAT_142c496c8;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
class AABB;
class Cone;
class Box;
class Capsule;
class Sphere;
template <class Shape> class SweptShape;
template <class First, class Second>
NiPoint3 CalculateSupport(const First &, const Second &, const NiPoint3 &);
bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &, NiPoint3 &);

template <class First, class Second> float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1408d2a70
float CalculateDistance(const SweptShape<SweptShape<Box>> &arShape1,
                        const SweptShape<SweptShape<Box>> &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(CalculateSupport(arShape1, arShape2, DAT_1438487a0));
  const NiPoint3 &initial = simplex.back();
  float x = initial.x;
  float y = initial.y;
  float z = initial.z;
  NiPoint3 currentPoint(x, y, z);
  float distance = FLT_MAX;
  float minimum = 0.0f;
  enum Result : signed char { Searching = -1, Separated, Intersecting };
  Result result = Searching;
  for (unsigned iteration = 0; result == Searching && iteration < 20; ++iteration) {
    const NiPoint3 previous(x, y, z);
    simplex.push_back(CalculateSupport(arShape1, arShape2, -previous));
    distance = previous.Length();
    const float projection = previous.Dot(simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance < 0.01 || previous.Length() < minimum + previous.Length() * DAT_142c4caf0)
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
}   // namespace f4m_1408d2a70

// @f4 0x1408d2de0
namespace f4m_1408d2de0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3(const NiPoint3 &other) : x(other.x), y(other.y), z(other.z) {}
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float Dot(const NiPoint3 &other) const { return x * other.x + y * other.y + z * other.z; }
  float Length() const { return sqrtf(Dot(*this)); }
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
  void *GetBuffer() { return uiUsingInternalBuffer ? Buffer.local : Buffer.heap; }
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

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { FUN_141b10d00(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {DAT_142c5bf48, this};
    unsigned index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
                                      ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = DAT_142c496c8;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
class AABB;
class Cone;
class Box;
class Capsule;
class Sphere;
template <class Shape> class SweptShape;
template <class First, class Second>
NiPoint3 CalculateSupport(const First &, const Second &, const NiPoint3 &);
bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &, NiPoint3 &);

template <class First, class Second> float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1408d2de0
float CalculateDistance(const SweptShape<SweptShape<Box>> &arShape1,
                        const SweptShape<SweptShape<AABB>> &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(CalculateSupport(arShape1, arShape2, DAT_1438487a0));
  const NiPoint3 &initial = simplex.back();
  float x = initial.x;
  float y = initial.y;
  float z = initial.z;
  NiPoint3 currentPoint(x, y, z);
  float distance = FLT_MAX;
  float minimum = 0.0f;
  enum Result : signed char { Searching = -1, Separated, Intersecting };
  Result result = Searching;
  for (unsigned iteration = 0; result == Searching && iteration < 20; ++iteration) {
    const NiPoint3 previous(x, y, z);
    simplex.push_back(CalculateSupport(arShape1, arShape2, -previous));
    distance = previous.Length();
    const float projection = previous.Dot(simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance < 0.01 || previous.Length() < minimum + previous.Length() * DAT_142c4caf0)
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
}   // namespace f4m_1408d2de0
