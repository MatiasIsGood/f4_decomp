// src/f4staging/f4blk_1408d0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <math.h>
#include <new>

// @f4 0x1408d10a0
namespace f4m_1408d10a0 {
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
class Point;
template <class Shape> class SweptShape;
template <class First, class Second>
NiPoint3 CalculateSupport(const First &, const Second &, const NiPoint3 &);
bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &, NiPoint3 &);

template <class First, class Second> float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1408d10a0
float CalculateDistance(const SweptShape<SweptShape<AABB>> &arShape1,
                        const SweptShape<Point> &arShape2) {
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
}   // namespace f4m_1408d10a0

// @f4 0x1408d1410
namespace f4m_1408d1410 {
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
template <class Shape> class SweptShape;
template <class First, class Second>
NiPoint3 CalculateSupport(const First &, const Second &, const NiPoint3 &);
bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &, NiPoint3 &);

template <class First, class Second> float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1408d1410
float CalculateDistance(const SweptShape<SweptShape<AABB>> &arShape1, const AABB &arShape2) {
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
}   // namespace f4m_1408d1410

// @f4 0x1408d1780
namespace f4m_1408d1780 {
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
class Box;
template <class Shape> class SweptShape;
template <class First, class Second>
NiPoint3 CalculateSupport(const First &, const Second &, const NiPoint3 &);
bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &, NiPoint3 &);

template <class First, class Second> float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1408d1780
float CalculateDistance(const SweptShape<SweptShape<AABB>> &arShape1, const Box &arShape2) {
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
}   // namespace f4m_1408d1780

// @f4 0x1408d1af0
namespace f4m_1408d1af0 {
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
class Capsule;
template <class Shape> class SweptShape;
template <class First, class Second>
NiPoint3 CalculateSupport(const First &, const Second &, const NiPoint3 &);
bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &, NiPoint3 &);

template <class First, class Second> float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1408d1af0
float CalculateDistance(const SweptShape<SweptShape<AABB>> &arShape1, const Capsule &arShape2) {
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
}   // namespace f4m_1408d1af0

// @f4 0x1408d1e60
namespace f4m_1408d1e60 {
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
// src: PC_PDB_2019 0x1408d1e60
float CalculateDistance(const SweptShape<SweptShape<AABB>> &arShape1,
                        const Cone &arShape2) {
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
}   // namespace f4m_1408d1e60
