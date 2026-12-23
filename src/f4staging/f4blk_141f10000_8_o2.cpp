// src/f4staging/f4blk_141f10000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f18010
namespace f4m_141f18010 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copy-constructs n elements from tcopy (the non-POD path).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // src: PC_PDB_2019 0x141f18010
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hkIntVector
{
public:
    __m128i m_quad;
};

template void hkArrayBase<hkIntVector>::_setSize(hkMemoryAllocator& alloc, int n, hkIntVector const& fill);
}   // namespace f4m_141f18010

// @f4 0x141f180a0
namespace f4m_141f180a0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141f180a0 {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f180a0
template <>
void hkArrayBase<Elem_141f180a0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141f180a0)));
    }
    m_size = n;
}
}   // namespace f4m_141f180a0

// @f4 0x141f18100
namespace f4m_141f18100 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141f18100 {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f18100
template <>
void hkArrayBase<Elem_141f18100>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141f18100)));
    }
    m_size = n;
}
}   // namespace f4m_141f18100

// @f4 0x141f18160
namespace f4m_141f18160 {
// src: PC_PDB_2019 0x141f18160
void _setTransformedPos(hkVector4d& out, const hkTransformd& t, const hkVector4d& v)
{
    out._setTransformedPos(t,v);
}
}   // namespace f4m_141f18160

// @f4 0x141f18240
namespace f4m_141f18240 {
extern void FUN_141f1ed40(uint64_t, uint64_t, uint64_t);
extern void FUN_141f1fb20(uint64_t);

void FUN_141f18240(uint64_t argument1)
{
  uint8_t buffer28 [32];

  FUN_141f1fb20((uint64_t)(buffer28));
  FUN_141f1ed40((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(buffer28));
  return;
}
}   // namespace f4m_141f18240

// @f4 0x141f18270
namespace f4m_141f18270 {
class hkMemoryAllocator { public: virtual void Slot0(); };
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator singleton

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};


template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(T));
        T* p = m_data + m_size;
        if (p) *p = t;
        m_size++;
    }
};

template <typename T, int N, typename D>
struct hkHandle
{
    T m_value;
};

namespace hkcdPlanarGeometryPrimitives
{
    struct PlaneIdDiscriminant;
    __declspec(align(16)) struct Plane
    {
        __declspec(align(16)) __int64 m_iEqn[4];
        __declspec(align(16)) double m_dEqn[4];
    };
}

class hkcdPlanarGeometryPlanesCollection
{
public:
    hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>
        addPlane(const hkcdPlanarGeometryPrimitives::Plane& plane);

    char pad[0x20];
    hkArray<hkcdPlanarGeometryPrimitives::Plane> m_planes;
};

// src: PC_PDB_2019 0x141f18270
hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>
hkcdPlanarGeometryPlanesCollection::addPlane(const hkcdPlanarGeometryPrimitives::Plane& plane)
{
    hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> id;
    id.m_value = (unsigned int)m_planes.m_size;
    m_planes.pushBack(plane);
    return id;
}
}   // namespace f4m_141f18270

// @f4 0x141f18530
namespace f4m_141f18530 {
template <int N> class hkSimdInt;

template <>
class hkSimdInt<256>
{
public:
    static int computeDiv32(const hkSimdInt<256>& num, const hkSimdInt<256>& den);

    __m128i m_hi;
    __m128i m_lo;
};

class hkIntVector
{
public:
    __m128i m_quad;
};

struct hkcdPlanarGeometryPrimitives
{
    struct Plane
    {
        __m128i m_quad;
    };
};

class hkcdPlanarGeometryPredicates
{
public:
    static void approximateIntersection(const hkcdPlanarGeometryPrimitives::Plane (&planes)[3], hkIntVector& intersectionOut);
    static void computeIntersectionDeterminants(const hkcdPlanarGeometryPrimitives::Plane (&planes)[3],
        hkSimdInt<256>* detX, hkSimdInt<256>* detY, hkSimdInt<256>* detZ, hkSimdInt<256>* detW);
};

// src: PC_PDB_2019 0x141f18530
void hkcdPlanarGeometryPredicates::approximateIntersection(const hkcdPlanarGeometryPrimitives::Plane (&planes)[3], hkIntVector& intersectionOut)
{
    hkSimdInt<256> detX, detW, detZ, detY;
    computeIntersectionDeterminants(planes, &detX, &detY, &detZ, &detW);
    const int z = hkSimdInt<256>::computeDiv32(detZ, detW);
    const int x = hkSimdInt<256>::computeDiv32(detX, detW);
    const int y = hkSimdInt<256>::computeDiv32(detY, detW);
    intersectionOut.m_quad = _mm_set_epi32(z, z, y, x);
}
}   // namespace f4m_141f18530

// @f4 0x141f18890
namespace f4m_141f18890 {
// src: PC_PDB_2019 0x141f18890

extern "C" const __m128d DAT_143828850;

class __declspec(align(32)) hkSimdDouble64 {
public:
    __m128d m_real;
    inline hkSimdDouble64() {}
    inline hkSimdDouble64(__m128d x) : m_real(x) {}
};

struct __declspec(align(32)) hkQuadDouble64 {
    __m128d m_quad[2];
};

class __declspec(align(32)) hkVector4d {
public:
    hkQuadDouble64 m_quad;
};

namespace hkcdPlanarGeometryPrimitives {
    typedef struct {
        char m_iEqn[32];
        hkVector4d m_dEqn;
    } Plane;
}

typedef struct {
    enum Orientation {
        ORIENTATION_ON_PLANE = 0,
        ORIENTATION_FRONT = 1,
        ORIENTATION_BACK = 2
    };

    static Orientation approximateOrientation(hkVector4d const& p, hkcdPlanarGeometryPrimitives::Plane const& plane);
} hkcdPlanarGeometryPredicates;

hkcdPlanarGeometryPredicates::Orientation hkcdPlanarGeometryPredicates::approximateOrientation(
    hkVector4d const& p,
    hkcdPlanarGeometryPrimitives::Plane const& plane)
{
    hkQuadDouble64 q;
    q.m_quad[0] = p.m_quad.m_quad[0];
    q.m_quad[1] = _mm_move_sd(DAT_143828850, p.m_quad.m_quad[1]);
    __m128d r1 = _mm_mul_pd(plane.m_dEqn.m_quad.m_quad[1], q.m_quad[1]);
    __m128d r0 = _mm_mul_pd(plane.m_dEqn.m_quad.m_quad[0], q.m_quad[0]);
    __m128d sum = _mm_add_pd(r1, r0);
    hkSimdDouble64 d = _mm_add_pd(_mm_shuffle_pd(sum, sum, 1), sum);
    __m128d zero = _mm_setzero_pd();
    if (_mm_ucomilt_sd(d.m_real, zero)) return ORIENTATION_BACK;
    if (_mm_ucomineq_sd(d.m_real, zero)) return ORIENTATION_FRONT;
    return ORIENTATION_ON_PLANE;
}
}   // namespace f4m_141f18890
