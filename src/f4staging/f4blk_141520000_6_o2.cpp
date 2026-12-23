// src/f4staging/f4blk_141520000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1415261d0
namespace f4m_1415261d0 {
struct hkMemoryAllocator_1415261d0 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t DAT_145b02960;
extern uint8_t DAT_14382a4d0[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall FUN_141506f20(void* lifo, int32_t alignedBytes);
void __fastcall FUN_141507190(void* lifo, void* ptr, int32_t numBytes);
void __fastcall FUN_1415364c0(const void* tree, void* stack, void* wrapper);
}

struct Elem_1415261d0 {
    uint8_t raw[2];
};

struct hkLifoAllocator_1415261d0 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_1415261d0 {
    Elem_1415261d0* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_1415261d0* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_1415261d0(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_1415261d0* lifo = static_cast<hkLifoAllocator_1415261d0*>(TlsGetValue(DAT_145b02960));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_1415261d0))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_1415261d0* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_1415261d0*>(cur);
        } else {
            mem = static_cast<Elem_1415261d0*>(FUN_141506f20(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_1415261d0() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_1415261d0* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_1415261d0))) + 0x7f) & ~0x7f;
        hkLifoAllocator_1415261d0* lifo = static_cast<hkLifoAllocator_1415261d0*>(TlsGetValue(DAT_145b02960));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            FUN_141507190(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415261d0*>(DAT_14382a4d0)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_1415261d0)));
        }
    }
};

struct Ray_1415261d0 {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper_1415261d0 {
    void* collector;
    uint64_t pad08;
    Ray_1415261d0 ray;
    __m128 halfExtents;
    uint32_t pad50;
};

// Allocates a LIFO-backed traversal stack and runs an AABB cast tree query.
// src: PC_PDB_2019 0x1415261d0
void hkcdTreeQueries_aabbCast_1415261d0(const void* tree, const Ray_1415261d0& ray, const __m128& halfExtents, void* collector) {
    Wrapper_1415261d0 w;
    w.collector = collector;
    w.ray = ray;
    w.halfExtents = halfExtents;
    hkLocalArray_1415261d0 stack(0x40);
    FUN_1415364c0(tree, &stack, &w);
}
}   // namespace f4m_1415261d0

// @f4 0x141526630
namespace f4m_141526630 {
struct hkMemoryAllocator_141526630 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t DAT_145b02960;
extern uint8_t DAT_14382a4d0[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall FUN_141506f20(void* lifo, int32_t alignedBytes);
void __fastcall FUN_141507190(void* lifo, void* ptr, int32_t numBytes);
void __fastcall FUN_141537de0(const void* tree, void* stack, void* wrapper);
}

struct Elem_141526630 {
    uint8_t raw[2];
};

struct hkLifoAllocator_141526630 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141526630 {
    Elem_141526630* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141526630* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141526630(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141526630* lifo = static_cast<hkLifoAllocator_141526630*>(TlsGetValue(DAT_145b02960));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141526630))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141526630* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141526630*>(cur);
        } else {
            mem = static_cast<Elem_141526630*>(FUN_141506f20(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141526630() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141526630* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141526630))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141526630* lifo = static_cast<hkLifoAllocator_141526630*>(TlsGetValue(DAT_145b02960));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            FUN_141507190(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_141526630*>(DAT_14382a4d0)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141526630)));
        }
    }
};

struct Aabb_141526630 {
    __m128 minV;
    __m128 maxV;
};

struct Wrapper_141526630 {
    void* collector;
    uint64_t pad08;
    Aabb_141526630 aabb;
};

// Allocates a LIFO-backed traversal stack and runs an AABB overlap tree query.
// src: PC_PDB_2019 0x141526630
void hkcdTreeQueries_aabbOverlaps_141526630(const void* tree, const Aabb_141526630& aabb, void* collector) {
    Wrapper_141526630 w;
    w.collector = collector;
    w.aabb = aabb;
    hkLocalArray_141526630 stack(0x40);
    FUN_141537de0(tree, &stack, &w);
}
}   // namespace f4m_141526630

// @f4 0x141526770
namespace f4m_141526770 {
struct hkMemoryAllocator_141526770 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t DAT_145b02960;
extern uint8_t DAT_14382a4d0[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall FUN_141506f20(void* lifo, int32_t alignedBytes);
void __fastcall FUN_141507190(void* lifo, void* ptr, int32_t numBytes);
void __fastcall FUN_141538480(const void* tree, void* stack, void* wrapper);
}

struct Elem_141526770 {
    uint8_t raw[2];
};

struct hkLifoAllocator_141526770 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141526770 {
    Elem_141526770* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141526770* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141526770(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141526770* lifo = static_cast<hkLifoAllocator_141526770*>(TlsGetValue(DAT_145b02960));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141526770))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141526770* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141526770*>(cur);
        } else {
            mem = static_cast<Elem_141526770*>(FUN_141506f20(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141526770() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141526770* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141526770))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141526770* lifo = static_cast<hkLifoAllocator_141526770*>(TlsGetValue(DAT_145b02960));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            FUN_141507190(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_141526770*>(DAT_14382a4d0)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141526770)));
        }
    }
};

struct Aabb_141526770 {
    __m128 minV;
    __m128 maxV;
};

struct Wrapper_141526770 {
    void* collector;
    uint64_t pad08;
    Aabb_141526770 aabb;
};

// Allocates a LIFO-backed traversal stack and runs an AABB overlap tree query.
// src: PC_PDB_2019 0x141526770
void hkcdTreeQueries_aabbOverlaps_141526770(const void* tree, const Aabb_141526770& aabb, void* collector) {
    Wrapper_141526770 w;
    w.collector = collector;
    w.aabb = aabb;
    hkLocalArray_141526770 stack(0x40);
    FUN_141538480(tree, &stack, &w);
}
}   // namespace f4m_141526770

// @f4 0x141526d30
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141526d30 {
// twin propagate: copied from matched 0x141527a60 (byte-identical normalised body), references renamed positionally
// src: PC_PDB_2019 0x141527a60
// ref: Havok 2014.1 treequeries (hkcdtreequeriesinternals.inl AabbCastWrapperExternal::processChildren), hkcdIntersectRayAabb
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpCollisionQueryCollector_
{
    void* vfptr;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

struct ShapeCastQueryUnscaled
{
    unsigned char pad[0x48];
    hknpCollisionQueryCollector_* m_collector;
};

struct AabbCastWrapperExternal
{
    ShapeCastQueryUnscaled* m_query;
    hkcdRay m_ray;
    hkVector4f m_halfExtent;
    int m_selectResult;
};

struct NodeContext
{
    hkAabb m_aabb;
    int m_index;
    int pad[3];
};

// src: Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-39 (hkcdRayDirectionAabbIntersect), :59-75 (hkcdIntersectRayAabb); copied as plain inline (SDK marks them HK_FORCE_INLINE; not forced here, no SDK #include)
inline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4Parameter rayInvDirection, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkVector4f dNearTemp;  dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4f dFarTemp;   dFarTemp.setMul(aabb.m_max, rayInvDirection);
    hkVector4f dNear;  dNear.setMin(dNearTemp, dFarTemp);
    hkVector4f dFar;   dFar.setMax(dNearTemp, dFarTemp);
    const hkSimdFloat32 fraction = *fractionInOut;
    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin  = dFar.horizontalMin<3>();
    nearMax.setMax(nearMax, (hkSimdFloat32::getConstant<HK_QUADREAL_0>()));
    farMin.setMin(farMin, fraction);
    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

inline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

int FUN_141526d30(AabbCastWrapperExternal& q, const NodeContext* c)
{
    hkAabb e0, e1;
    e0.m_min.setSub(c[0].m_aabb.m_min, q.m_halfExtent);
    e0.m_max.setAdd(c[0].m_aabb.m_max, q.m_halfExtent);
    e1.m_min.setSub(c[1].m_aabb.m_min, q.m_halfExtent);
    e1.m_max.setAdd(c[1].m_aabb.m_max, q.m_halfExtent);

    hkSimdFloat32 fraction0 = q.m_query->m_collector->m_earlyOutThreshold;
    hkSimdFloat32 fraction1 = q.m_query->m_collector->m_earlyOutThreshold;
    int h0 = hkcdIntersectRayAabb(q.m_ray, e0, &fraction0) ? 1 : 0;
    int ret = 0;
    if (hkcdIntersectRayAabb(q.m_ray, e1, &fraction1)) ret = 2;
    ret |= h0;
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace f4m_141526d30
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141526e80
namespace f4m_141526e80 {
struct NodeCtx_141526e80 {
    hkAabb child0;
    hkVector4f pad20;
    hkAabb child1;
};

struct Query_141526e80 {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    int Call(const NodeCtx_141526e80& ctx);
};

// src: PC_PDB_2019 0x141526e80
int Query_141526e80::Call(const NodeCtx_141526e80& ctx) {
    hkBool32 h0 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child0, smallestNonHitAabb);
    hkBool32 h1 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child1, smallestNonHitAabb);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace f4m_141526e80

// @f4 0x141526f70
namespace f4m_141526f70 {
struct NodeCtx_141526f70 {
    hkAabb child0;
    hkVector4f pad20;
    hkAabb child1;
};

struct Query_141526f70 {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    int Call(const NodeCtx_141526f70& ctx);
};

// src: PC_PDB_2019 0x141526f70
int Query_141526f70::Call(const NodeCtx_141526f70& ctx) {
    hkBool32 h0 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child0, smallestNonHitAabb);
    hkBool32 h1 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child1, smallestNonHitAabb);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace f4m_141526f70
