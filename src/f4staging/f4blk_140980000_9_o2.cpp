// src/f4staging/f4blk_140980000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1409891e0
namespace f4m_1409891e0 {
extern "C"
{
    extern uint8_t DAT_145a5cfc0;
    extern uint32_t DAT_145a5cfc4;
}

class NiPoint3
{
public:
    NiPoint3() {}

    NiPoint3(float afX, float afY, float afZ)
        : x(afX)
        , y(afY)
        , z(afZ)
    {
    }

    NiPoint3& operator=(const NiPoint3& arRhs)
    {
        x = arRhs.x;
        y = arRhs.y;
        z = arRhs.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& arRhs) const
    {
        return NiPoint3(x + arRhs.x, y + arRhs.y, z + arRhs.z);
    }

    NiPoint3 operator-(const NiPoint3& arRhs) const
    {
        return NiPoint3(x - arRhs.x, y - arRhs.y, z - arRhs.z);
    }

    float SqrLength() const
    {
        return x * x + y * y + z * z;
    }

    float x;
    float y;
    float z;
};

namespace CombatMathUtilities
{
    struct ShapeFlags
    {
        ShapeFlags()
            : m_ucValue(0)
        {
        }

        void SetFlag(uint8_t aucMask, bool abSet)
        {
            if (abSet)
            {
                m_ucValue |= aucMask;
            }
            else
            {
                m_ucValue &= static_cast<uint8_t>(~aucMask);
            }
        }

        uint8_t m_ucValue;
    };

    class Shape
    {
    public:
        Shape(uint32_t auiType)
            : m_usUnk00(0)
            , m_ucType(static_cast<uint8_t>(auiType))
            , m_flags()
        {
        }

        uint16_t m_usUnk00;
        uint8_t m_ucType;
        ShapeFlags m_flags;
    };

    class Cone : public Shape
    {
    public:
        Cone(const NiPoint3& arStart, const NiPoint3& arEnd, float afRadiusStart, float afRadiusEnd)
            : Shape(DAT_145a5cfc0)
        {
            m_start = arStart;
            m_delta = arEnd - arStart;
            m_fLengthSq = m_delta.SqrLength();
            m_fRadiusStart = afRadiusStart;
            m_fRadiusEnd = afRadiusEnd;
        }

        Cone(const Cone& arOther)
            : Shape(arOther)
        {
            m_start = arOther.m_start;
            m_delta = arOther.m_delta;
            m_fLengthSq = arOther.m_fLengthSq;
            m_fRadiusStart = arOther.m_fRadiusStart;
            m_fRadiusEnd = arOther.m_fRadiusEnd;
        }

        const NiPoint3& GetStart() const { return m_start; }
        NiPoint3 GetEnd() const { return m_start + m_delta; }
        float GetRadiusStart() const { return m_fRadiusStart; }

        NiPoint3 m_start;
        NiPoint3 m_delta;
        float m_fLengthSq;
        float m_fRadiusStart;
        float m_fRadiusEnd;
    };

    class Cylinder : public Cone
    {
    public:
        float GetRadius() const { return GetRadiusStart(); }
    };

    template <typename ShapeT>
    class SweptShape;

    template <>
    class SweptShape<Cone> : public Shape
    {
    public:
        SweptShape(const Cone& arCone, const NiPoint3& arTranslation, bool abMoving)
            : Shape(DAT_145a5cfc4)
            , m_shape(arCone)
            , m_translation(arTranslation)
        {
            m_flags.SetFlag(2, abMoving);
        }

        Cone m_shape;
        NiPoint3 m_translation;
    };

    template <>
    class SweptShape<Cylinder> : public SweptShape<Cone>
    {
    public:
        SweptShape(const Cylinder& arCylinder, const NiPoint3& arTranslation, bool abMoving);
    };
}

// src: PC_PDB_2019 0x1409891e0
CombatMathUtilities::SweptShape<CombatMathUtilities::Cylinder>::SweptShape(
    const Cylinder& arCylinder,
    const NiPoint3& arTranslation,
    bool abMoving)
    : SweptShape<Cone>(
        Cone(arCylinder.GetStart(), arCylinder.GetEnd(), arCylinder.GetRadius(), arCylinder.GetRadius()),
        arTranslation,
        abMoving)
{
}
}   // namespace f4m_1409891e0

// @f4 0x140989670
namespace f4m_140989670 {
// src: PC_PDB_2019 0x140989670 ??0HalfSpace@CombatMathUtilities@@QEAA@AEBVNiPoint3@@0@Z

extern uint32_t DAT_145a5cfd0;

namespace CombatMathUtilities {
inline float Dot(const NiPoint3& a, const NiPoint3& b)
{
    return _mm_cvtss_f32(_mm_load_ss(&a.x)) * b.x + b.y * a.y + b.z * a.z;
}

struct ShapeType
{
    explicit ShapeType(uint8_t type) : value(type) {}
    uint8_t value;
};

class Shape
{
public:
    explicit Shape(uint32_t typeValue)
        : id(0), type(static_cast<uint8_t>(typeValue)), flags(0)
    {
    }

    uint16_t id;
    ShapeType type;
    uint8_t flags;
};

class Plane
{
public:
    Plane(const NiPoint3& point, const NiPoint3& normal) : m_normal(normal)
    {
        m_normal.Unitize();
        m_d = Dot(point, m_normal);
    }
    NiPoint3 m_normal;   // 0x00
    float m_d;           // 0x0c
};

template<class Derived> class ShapeT : public Shape
{
protected:
    ShapeT() : Shape(DAT_145a5cfd0) {}
};

class HalfSpace : public ShapeT<HalfSpace>
{
public:
    HalfSpace(const NiPoint3& point, const NiPoint3& normal);
    Plane m_Plane;       // 0x04
    NiPoint3 Point;    // 0x14
};

static_assert(sizeof(ShapeType) == 1, "shape type size");
static_assert(sizeof(Shape) == 4, "shape header size");
static_assert(sizeof(HalfSpace) == 32, "half-space size");

HalfSpace::HalfSpace(const NiPoint3& arPoint, const NiPoint3& arVector)
    : ShapeT<HalfSpace>(), m_Plane(arPoint, arVector), Point(arPoint)
{
}

} // namespace CombatMathUtilities
}   // namespace f4m_140989670

// @f4 0x140989800
namespace f4m_140989800 {
void FUN_1400269b0(void* self, const void* source);

struct Vector3Plane {
    float x;
    float y;
    float z;
    float d;
};

struct Vector3Pair {
    float x;
    float y;
    float z;
};

struct Plane4 {
    float x;
    float y;
    float z;
    float d;

    Plane4* FUN_140989800(const Vector3Pair* point, const Vector3Pair* source);
};

Plane4* Plane4::FUN_140989800(const Vector3Pair* point, const Vector3Pair* source)
{
    this->x = source->x;
    this->y = source->y;
    this->z = source->z;
    FUN_1400269b0(this, point);
    this->d = point->y * this->y + point->x * this->x + point->z * this->z;
    return this;
}
}   // namespace f4m_140989800

// @f4 0x1409898c0
namespace f4m_1409898c0 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x30  bytes inline (count after the inline space).
struct SmallArray30  : public BSTSmallArrayHeapAllocator<0x30 >, public BSTArrayBase {
};

void FUN_141b11be0(void* allocator);      // frees the heap block of a small array
void FUN_141b10fc0(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void FUN_1409898c0(SmallArray30 * array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        FUN_141b11be0(array);
        array->size = 0;
    }
    FUN_141b10fc0(array);
}
}   // namespace f4m_1409898c0

// @f4 0x140989910
namespace f4m_140989910 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x30  bytes inline (count after the inline space).
struct SmallArray30  : public BSTSmallArrayHeapAllocator<0x30 >, public BSTArrayBase {
};

void FUN_141b11be0(void* allocator);      // frees the heap block of a small array
void FUN_141b10fc0(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void FUN_140989910(SmallArray30 * array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        FUN_141b11be0(array);
        array->size = 0;
    }
    FUN_141b10fc0(array);
}
}   // namespace f4m_140989910

// @f4 0x140989a40
namespace f4m_140989a40 {
// The block of a small BSTArray: up to N bytes inline (top capacity bit set), otherwise on the heap.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) != 0 ? static_cast<void*>(local) : heap; }

    uint32_t capacity;
    union {
        void* heap;
        char local[N];
    };
};

struct PackedTriple {
    uint32_t first;
    uint32_t second;
    uint32_t third;
};

// A BSTSmallArray of 12-byte items with 48 bytes inline.
struct SmallTripleArray {
    uint32_t FUN_140989a40(const PackedTriple& item);

    BSTSmallArrayHeapAllocator<48> allocator;
    BSTArrayBase base;
};

// Appends item and returns its index.
uint32_t SmallTripleArray::FUN_140989a40(const PackedTriple& item) {
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity & 0x7fffffff, sizeof(PackedTriple));
    PackedTriple* slot = static_cast<PackedTriple*>(allocator.GetData()) + index;
    new (slot) PackedTriple(item);
    return index;
}
}   // namespace f4m_140989a40

// @f4 0x140989ac0
namespace f4m_140989ac0 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x30 bytes inline (count after the inline space).
struct SmallArray30 : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0xc-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t FUN_140989ac0(SmallArray30* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x30>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0xc);
}
}   // namespace f4m_140989ac0

// @f4 0x140989c70
namespace f4m_140989c70 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char DAT_145a5cfb8;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(DAT_145a5cfb8), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class AABB {
    ShapeData shape;
    NiPoint3 minimum, maximum;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float FUN_1408ef0c0(const SweptShape<AABB>&, const Capsule&);

template<>
// src: PC_PDB_2019 0x140989c70
float CalculateDistanceDispatcher2<SweptShape<SweptShape<AABB> >, Sphere>::CalculateDistance(
    const SweptShape<SweptShape<AABB> >& arShape1, const Sphere& arShape2)
{
    Capsule capsule(arShape2, -arShape1.sweep);
    return FUN_1408ef0c0(arShape1.baseShape, capsule);
}
}
}   // namespace f4m_140989c70

// @f4 0x140989e90
namespace f4m_140989e90 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char DAT_145a5cfb8;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(DAT_145a5cfb8), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class Box {
    ShapeData shape;
    __declspec(align(16)) float Orientation[3][4];
    NiPoint3 Center, HalfExtents;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float FUN_1408f3840(const SweptShape<Box>&, const Capsule&);

template<>
// src: PC_PDB_2019 0x140989e90
float CalculateDistanceDispatcher2<SweptShape<SweptShape<Box> >, Sphere>::CalculateDistance(
    const SweptShape<SweptShape<Box> >& arShape1, const Sphere& arShape2)
{
    Capsule capsule(arShape2, -arShape1.sweep);
    return FUN_1408f3840(arShape1.baseShape, capsule);
}
}
}   // namespace f4m_140989e90
