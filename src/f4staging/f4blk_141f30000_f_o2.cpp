// src/f4staging/f4blk_141f30000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <hkPlanarPrelude.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x141f3f240
namespace f4m_141f3f240 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_141f3f240 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* FUN_141506f20(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return FUN_141506f20(numBytes);
    }
};

extern DWORD DAT_145b02960;  // TLS slot of the memory router  src: reasoned

void* FUN_141f3f240(int count)
{
    hkLifoAllocator_141f3f240* stack = (hkLifoAllocator_141f3f240*)TlsGetValue(DAT_145b02960);
    return stack->fastBlockAlloc(count * 96);
}
}   // namespace f4m_141f3f240

// @f4 0x141f3f290
namespace f4m_141f3f290 {
struct hkLifoAllocator_141f3f290;
void FUN_141507190(hkLifoAllocator_141f3f290* self, void* p, int numBytes);

struct hkLifoAllocator_141f3f290 {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;


    void fastBlockFree(char* p, int numBytes) {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && p + rounded == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
            return;
        }
        FUN_141507190(this, p, rounded);
    }
};

struct hkLifoAllocator_141f3f290;
void FUN_141507190(hkLifoAllocator_141f3f290* self, void* p, int numBytes);  // src: reasoned

extern DWORD DAT_145b02960;  // src: reasoned

struct hkbGeneratorOutput_141f3f290 { char d[96]; };

// src: PC_PDB_2019 0x141f3f290
void FUN_141f3f290(hkbGeneratorOutput_141f3f290* ptr, int n) {
    int bytes = (n * 96 + 127) & ~127;
    hkLifoAllocator_141f3f290* stack = (hkLifoAllocator_141f3f290*)TlsGetValue(DAT_145b02960);
    stack->fastBlockFree((char*)ptr, bytes);
}
}   // namespace f4m_141f3f290

// @f4 0x141f3f300
namespace f4m_141f3f300 {
namespace hkcdStaticTree { class DefaultTreeStorage6; }
namespace hkcdAabbTreeQueries { class RaycastCollector; }
namespace hkcdTreeQueriesStacks { struct Dynamic; }

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

template <class Tree>
struct WrappedRaycastQuery
{
    hkcdAabbTreeQueries::RaycastCollector* m_collector; // inferred name
    unsigned int m_result; // inferred name
};

template <class Stack, int Capacity, int Flags>
class hkcdTreeQueries
{
public:
    template <class Tree, class Query>
    static hkSimdFloat32 rayCast(const Tree&, const hkcdRay&, Query&);
};

// src: PC_PDB_2019 0x141f3f300
template <class Tree>
unsigned int hkcdAabbTree_castRay(const void* treePtr, const hkVector4f& start,
                                  const hkVector4f& end, hkcdAabbTreeQueries::RaycastCollector* collector)
{
    WrappedRaycastQuery<Tree> wrq = { collector, 0 };
    hkcdRay ray;
    hkVector4f direction;
    direction.setSub(end, start);
    direction.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
    direction.zeroIfTrue(direction.equalZero());
    hkVector4f inverse;
    inverse.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(direction);
    inverse.setInt24W(direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray.m_origin = start;
    ray.m_direction = direction;
    ray.m_invDirection = inverse;
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::rayCast(*static_cast<const Tree*>(treePtr), ray, wrq);
    return wrq.m_result;
}
template unsigned int hkcdAabbTree_castRay<hkcdStaticTree::DefaultTreeStorage6>(
    const void*, const hkVector4f&, const hkVector4f&, hkcdAabbTreeQueries::RaycastCollector*);
}   // namespace f4m_141f3f300

// @f4 0x141f3f3d0
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141f3f3d0 {
namespace hkMath
{
extern "C" __declspec(align(16)) const int32_t DAT_142db9e90[4];
}
#define hkSse_floatTwo DAT_142db9e90
#undef hkSse_floatTwo

namespace hkcdDynamicTree
{

}
namespace hkcdStaticTree
{
class DefaultTreeStorage6;
}

namespace hkcdAabbTreeQueries
{
class RaycastCollector;  // src: PC_PDB_2019
}

// src: PC_PDB_2019
struct hkcdRay
{
    hkVector4f m_origin;  // src: reasoned from the ray endpoints
    hkVector4f m_direction;  // src: reasoned from the endpoint difference
    hkVector4f m_invDirection;  // src: reasoned from the reciprocal direction

    // src: PC_PDB_2019 0x140027460
    void setEndPoints(const hkVector4f& start, const hkVector4f& end, const hkSimdFloat32& fraction);
};

namespace hkcdTreeQueriesStacks
{
struct Dynamic;  // src: PC_PDB_2019
}

// src: PC_PDB_2019
template <class Tree>
struct WrappedRaycastQuery
{
    hkcdAabbTreeQueries::RaycastCollector* m_collector;  // src: reasoned from the collector argument
    unsigned int m_numHits;  // src: reasoned from the returned hit count

    explicit WrappedRaycastQuery(hkcdAabbTreeQueries::RaycastCollector* collector)
    {
        m_numHits = 0;
        m_collector = collector;
    }
};

// src: PC_PDB_2019
template <class Stack, int StackSize, int Flags>
struct hkcdTreeQueries
{
    // src: PC_PDB_2019 0x141f390e0
    template <class Tree, class Query>
    static hkSimdFloat32 sphereCast(const Tree& tree, const hkcdRay& ray,
                                   const hkSimdFloat32& radius, Query& query);
};

extern "C" const hkSimdFloat32 DAT_143828480;

inline void hkcdRay::setEndPoints(const hkVector4f& start, const hkVector4f& end,
                                  const hkSimdFloat32& fraction)
{
    hkVector4f direction;
    direction.setSub(end, start);
    direction.setW(fraction);
    direction.zeroIfTrue(direction.equalZero());

    hkVector4f inverse;
    inverse.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(direction);
    inverse.setInt24W(direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    m_origin = start;
    m_direction = direction;
    m_invDirection = inverse;
}

template <class Tree>
unsigned int hkcdAabbTree_castSphere(const void* treePtr, const hkVector4f& start, const hkVector4f& end,
                                    const hkSimdFloat32& radius, hkcdAabbTreeQueries::RaycastCollector* collector);

// src: PC_PDB_2019 0x141f38110
template <>
unsigned int hkcdAabbTree_castSphere<hkcdStaticTree::DefaultTreeStorage6>(
    const void* treePtr, const hkVector4f& start, const hkVector4f& end,
    const hkSimdFloat32& radius, hkcdAabbTreeQueries::RaycastCollector* collector)
{
    typedef hkcdStaticTree::DefaultTreeStorage6 Tree;
    WrappedRaycastQuery<Tree> wrq(collector);
    hkcdRay ray;
    ray.setEndPoints(start, end, DAT_143828480);
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::sphereCast(
        *static_cast<const Tree*>(treePtr), ray, radius, wrq);
    return wrq.m_numHits;
}
}   // namespace f4m_141f3f3d0
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f3f4b0
namespace f4m_141f3f4b0 {
void FUN_141f3cf30(void* owner, void* value, void* valuePtr);

void FUN_141f3f4b0(void* owner, void* value, void* third)
{
    void* saved = owner;
    saved = third;
    FUN_141f3cf30(owner, value, &saved);
}
}   // namespace f4m_141f3f4b0

// @f4 0x141f3f4d0
namespace f4m_141f3f4d0 {
// src: PC_PDB_2019 0x141f3f4d0
// hkcdAabbTree_getAllPairs
// Wraps the collector in the query object the tree query expects and hands the whole
// tree to the all-pairs traversal.

namespace hkcdStaticTree
{
    class DefaultTreeStorage6;
}

namespace hkcdAabbTreeQueries
{
    class AllPairsCollector;
}

namespace hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
}

template <typename TREE>
struct WrappedAllPairsQuery
{
    WrappedAllPairsQuery(hkcdAabbTreeQueries::AllPairsCollector* collector) : m_collector(collector) {}

    hkcdAabbTreeQueries::AllPairsCollector* m_collector;   // 0x00
};

template <typename STACK, int N_STACK_SIZE, int N_SIMD>
class hkcdTreeQueries
{
public:
    template <typename TREE, typename QUERY>
    static void allPairs(TREE const& tree, QUERY& query);
};

template <typename TREE>
void hkcdAabbTree_getAllPairs(void const* treePtr, hkcdAabbTreeQueries::AllPairsCollector* collector)
{
    TREE const& tree = *static_cast<TREE const*>(treePtr);
    WrappedAllPairsQuery<TREE> query(collector);
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::allPairs(tree, query);
}

template void hkcdAabbTree_getAllPairs<hkcdStaticTree::DefaultTreeStorage6>(void const* treePtr, hkcdAabbTreeQueries::AllPairsCollector* collector);
}   // namespace f4m_141f3f4d0

// @f4 0x141f3f4f0
namespace f4m_141f3f4f0 {
class hkSimdFloat32
{
public:
    __m128 m_real;

    __forceinline hkSimdFloat32() {}
    __forceinline hkSimdFloat32(__m128 r) : m_real(r) {}

    __forceinline hkSimdFloat32 operator*(const hkSimdFloat32& other) const {
        return hkSimdFloat32(_mm_mul_ps(m_real, other.m_real));
    }
};

class hkVector4f
{
public:
    __m128 m_quad;

    __forceinline hkVector4f() {}
    __forceinline hkVector4f(__m128 q) : m_quad(q) {}

    __forceinline void operator=(const hkVector4f& other) {
        m_quad = other.m_quad;
    }

    __forceinline void setW(const hkSimdFloat32& w) {
        __m128 unpck = _mm_unpackhi_ps(m_quad, w.m_real);
        m_quad = _mm_shuffle_ps(m_quad, unpck, 0xc4);
    }
};

namespace hkcdAabbTreeQueries {
    class ClosestPointCollector {
    public:
        virtual ~ClosestPointCollector();
    };
}

namespace hkcdStaticTree {
    class DefaultTreeStorage6;
}

namespace hkcdTreeQueriesStacks {
    struct Dynamic {};
}

template <typename TreeStorage>
struct WrappedClosestPointQuery
{
    unsigned int m_closestKey;
    hkVector4f m_closestPoint;
    hkcdAabbTreeQueries::ClosestPointCollector* m_collector;

    __forceinline WrappedClosestPointQuery(hkcdAabbTreeQueries::ClosestPointCollector* collector)
        : m_closestKey(0xffffffff), m_collector(collector)
    {
    }
};

template <typename Stack, int Capacity, int Flags>
struct hkcdTreeQueries
{
    template <typename TreeStorage, typename Query>
    static hkSimdFloat32 closest(
        const TreeStorage& tree,
        const hkVector4f& point,
        Query& query,
        const hkSimdFloat32& maxDistanceSquared);
};

// src: PC_PDB_2019 0x141f3f4f0
template <typename TreeStorage>
unsigned int hkcdAabbTree_getClosestPoint(
    void const* treePtr,
    hkVector4f const& point,
    hkSimdFloat32 const& maxDistance,
    hkcdAabbTreeQueries::ClosestPointCollector* collector,
    hkVector4f& closestPointOut)
{
    WrappedClosestPointQuery<TreeStorage> query(collector);
    query.m_closestPoint = point;
    hkSimdFloat32 distanceSquared = maxDistance * maxDistance;
    query.m_closestPoint.setW(distanceSquared);

    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::closest(
        *reinterpret_cast<TreeStorage const*>(treePtr),
        point,
        query,
        distanceSquared);

    closestPointOut = query.m_closestPoint;
    return query.m_closestKey;
}

template unsigned int hkcdAabbTree_getClosestPoint<hkcdStaticTree::DefaultTreeStorage6>(
    void const* treePtr,
    hkVector4f const& point,
    hkSimdFloat32 const& maxDistance,
    hkcdAabbTreeQueries::ClosestPointCollector* collector,
    hkVector4f& closestPointOut);
}   // namespace f4m_141f3f4f0

// @f4 0x141f3f560
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141f3f560 {
#define HK_MASKTOCMP_F DAT_142dbfcc0
extern "C" { extern __declspec(align(16)) const int DAT_142dbfcc0[16*4]; }

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline explicit hkLocalArray(int capacity) throw()
        : hkArray<T>(), m_initialCapacity(capacity)
    {
        int bytes = (capacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        T* mem = static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc(bytes));
        this->m_data = mem;
        m_localMemory = mem;
        this->m_capacityAndFlags = capacity | static_cast<int>(0x80000000u);
    }

    __forceinline ~hkLocalArray() throw()
    {
        T* localMem = m_localMemory;
        if (localMem == this->m_data)
            this->m_size = 0;
        int bytes = (m_initialCapacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        hkMemoryRouter::getInstance().stack().fastBlockFree(localMem, bytes);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

namespace hkcdAabbTreeQueries {
    class AabbCollector {
    public:
        virtual ~AabbCollector();
    };
}

namespace hkcdStaticTree {
    class DynamicStorage6 {};
    template <class STORAGE>
    class Tree {
    public:
        struct Slot {
            hkUint32 m_data[12];
        };
    };
    class DefaultTreeStorage6 {
    public:
        typedef Tree<DynamicStorage6>::Slot NodeHandle;
    };
}

template <class TREE>
struct WrappedAabbQuery {
    hkcdAabbTreeQueries::AabbCollector* m_collector;
    __forceinline explicit WrappedAabbQuery(hkcdAabbTreeQueries::AabbCollector* collector) : m_collector(collector) {}
};

namespace hkcdTreeQueriesStacks {
    template <int N, typename T>
    struct Dynamic {
        hkLocalArray<T> m_stack;
        __forceinline Dynamic() throw() : m_stack(N) {}
        __forceinline ~Dynamic() throw() {}
    };
}

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct AabbOverlapsWithEarlyExitWrapper {
        QUERY* m_query;
        int m_earlyOut;
        hkAabb m_aabb;

        __forceinline AabbOverlapsWithEarlyExitWrapper(const hkAabb& aabb, QUERY& query)
            : m_query(&query), m_earlyOut(1)
        {
            m_aabb = aabb;
        }
    };

    template <class TREE, class STACK_INST, class WRAPPER>
    static void unary(const TREE& tree, STACK_INST& stack, WRAPPER& wrapper) throw();

    template <class TREE, class QUERY>
    static __forceinline void aabbOverlapsWithEarlyExit(const TREE& tree, const hkAabb& aabb, QUERY& query) throw()
    {
        AabbOverlapsWithEarlyExitWrapper<QUERY> wrapper(aabb, query);
        STACK<STACK_SIZE, typename TREE::NodeHandle> stack;
        unary(tree, stack, wrapper);
    }
};

template <class TREE>
void hkcdAabbTree_queryAabb(const void* treePtr, const hkAabb& aabb, hkcdAabbTreeQueries::AabbCollector* collector) throw();

// src: PC_PDB_2019 0x141f3f560
template <>
void hkcdAabbTree_queryAabb<hkcdStaticTree::DefaultTreeStorage6>(const void* treePtr, const hkAabb& aabb, hkcdAabbTreeQueries::AabbCollector* collector) throw()
{
    const hkcdStaticTree::DefaultTreeStorage6& tree = *static_cast<const hkcdStaticTree::DefaultTreeStorage6*>(treePtr);
    WrappedAabbQuery<hkcdStaticTree::DefaultTreeStorage6> waq(collector);
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::aabbOverlapsWithEarlyExit(tree, aabb, waq);
}
}   // namespace f4m_141f3f560
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141f3f6c0
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141f3f6c0 {
#define HK_MASKTOCMP_F DAT_142dbfcc0
extern "C" { extern __declspec(align(16)) const int DAT_142dbfcc0[16*4]; }

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline explicit hkLocalArray(int capacity) throw()
        : hkArray<T>(), m_initialCapacity(capacity)
    {
        int bytes = (capacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        T* mem = static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc(bytes));
        this->m_data = mem;
        m_localMemory = mem;
        this->m_capacityAndFlags = capacity | static_cast<int>(0x80000000u);
    }

    __forceinline ~hkLocalArray() throw()
    {
        T* localMem = m_localMemory;
        if (localMem == this->m_data)
            this->m_size = 0;
        int bytes = (m_initialCapacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        hkMemoryRouter::getInstance().stack().fastBlockFree(localMem, bytes);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

namespace hkcdAabbTreeQueries {
    class AabbCollector {
    public:
        virtual ~AabbCollector();
    };
}

namespace hkcdStaticTree {
    class DynamicStorage6 {};
    template <class STORAGE>
    class Tree {
    public:
        struct Slot {
            hkUint32 m_data[12];
        };
    };
    class DefaultTreeStorage6 {
    public:
        typedef Tree<DynamicStorage6>::Slot NodeHandle;
    };
}

template <class TREE>
struct WrappedAabbHitsQuery {
    hkArray<hkUint32, hkContainerTempAllocator>* m_hits;
    hkResult* m_result;
    __forceinline WrappedAabbHitsQuery(hkArray<hkUint32, hkContainerTempAllocator>& hits, hkResult& result) : m_hits(&hits), m_result(&result) {}
};

namespace hkcdTreeQueriesStacks {
    template <int N, typename T>
    struct Dynamic {
        hkLocalArray<T> m_stack;
        __forceinline Dynamic() throw() : m_stack(N) {}
        __forceinline ~Dynamic() throw() {}
    };
}

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct AabbOverlapsNoEarlyExitWrapper {
        QUERY* m_query;
        hkAabb m_aabb;

        __forceinline AabbOverlapsNoEarlyExitWrapper(const hkAabb& aabb, QUERY& query)
            : m_query(&query)
        {
            m_aabb = aabb;
        }
    };

    template <class TREE, class STACK_INST, class WRAPPER>
    static void unary(const TREE& tree, STACK_INST& stack, WRAPPER& wrapper) throw();

    template <class TREE, class QUERY>
    static __forceinline void aabbOverlapsNoEarlyExit(const TREE& tree, const hkAabb& aabb, QUERY& query) throw()
    {
        AabbOverlapsNoEarlyExitWrapper<QUERY> wrapper(aabb, query);
        STACK<STACK_SIZE, typename TREE::NodeHandle> stack;
        unary(tree, stack, wrapper);
    }
};

template <class TREE>
hkResult hkcdAabbTree_queryAabbHits(const void* treePtr, const hkAabb& aabb, hkArray<hkUint32, hkContainerTempAllocator>& hits) throw();

// src: PC_PDB_2019 0x141f3f6c0
template <>
hkResult hkcdAabbTree_queryAabbHits<hkcdStaticTree::DefaultTreeStorage6>(const void* treePtr, const hkAabb& aabb, hkArray<hkUint32, hkContainerTempAllocator>& hits) throw()
{
    hkResult result = HK_SUCCESS;
    const hkcdStaticTree::DefaultTreeStorage6& tree = *static_cast<const hkcdStaticTree::DefaultTreeStorage6*>(treePtr);
    WrappedAabbHitsQuery<hkcdStaticTree::DefaultTreeStorage6> wahq(hits, result);
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::aabbOverlapsNoEarlyExit(tree, aabb, wahq);
    return result;
}
}   // namespace f4m_141f3f6c0
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141f3f8d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f3f8d0 {
// twin propagate: copied from matched 0x141f3e4e0 (byte-identical normalised body), references renamed positionally
// src: PC_PDB_2019 0x141f3e4e0
// src: Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl (logic)
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >,hkcdStaticTree::DefaultTreeStorage6>::Member::call<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext> (0x141f3e4e0, 291 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ??$call@UNodeContext@?$Tree@VDynamicStorage6@hkcdStaticTree@@@hkcdStaticTree@@@Member@?$IfProcessChildren@U?$RayCastWrapper@U?$WrappedRaycastQuery@VDefaultTreeStorage6@hkcdStaticTree@@@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@VDefaultTreeStorage6@hkcdStaticTree@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@SAHAEAU?$RayCastWrapper@U?$WrappedRaycastQuery@VDefaultTreeStorage6@hkcdStaticTree@@@@@2@PEBUNodeContext@?$Tree@VDynamicStorage6@hkcdStaticTree@@@hkcdStaticTree@@@Z
// signature:  public: static int __cdecl hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<struct WrappedRaycastQuery<class hkcdStaticTree::DefaultTreeStorage6> >,class hkcdStaticTree::DefaultTreeStorage6>::Member::call<struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage6>::NodeContext>(struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<struct WrappedRaycastQuery<class hkcdStaticTree::DefaultTreeStorage6> > &,struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage6>::NodeContext const *)
// params:     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > & q, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const * children
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    processChildren
// lines:      1 statement groups from the dev PDB line table (1.10.155 rva 0x1f3e4d0, relocations only)
//   +0x00..+0x122 hkcdtreequeriesinternals.inl:133  81 ins  INLINED from hkcdtreequeriesinternals.inl
//   statement order: 133
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: DAT_14382a4d0). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator DAT_14382a4d0
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkcdStaticAabbTree.obj  (module hkcdStaticAabbTree.obj, compiler 17.0.60610.1, build_diff relocations only, tier high)
// source:     Havok/Geometry/Internal/DataStructures/StaticTree/hkcdStaticAabbTree.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuGeometry/Internal/hkcdInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133
// types:      18 defined here, 1 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries;
namespace hkcdStaticTree {
    template<class T0> struct DynamicStorage;
}
namespace hkcdStaticTree {
    template<class T0> class Tree;
}
template<class T0> struct WrappedRaycastQuery;
class hkcdAabbTreeQueries;
struct hkcdRay;
namespace hkcdStaticTree {
    struct Codec3Axis;
}
namespace hkcdStaticTree {
    struct Codec3Axis6;
}
namespace hkcdStaticTree {
    class DefaultTreeStorage6;
}
namespace hkcdStaticTree {
    class DynamicStorage6;
}
struct hkcdTreeQueriesStacks;
// Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreequeries.h:16  (size 0x1)
class hkcdAabbTreeQueries
{
public:
    class RaycastCollector;
    // Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreequeries.h:22  (size 0x8)
    class RaycastCollector
    {
    public:
        virtual ~RaycastCollector();   // the vptr at 0 (declared only)
    };
};
// Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h:27  (size 0x10)
template<> struct WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6>
{
    hkcdAabbTreeQueries::RaycastCollector* m_collector;   // 0x0
    unsigned int m_hasHit;   // 0x8
};
// havok/source/geometry/internal/types/hkcdray.h:26  (size 0x30)
struct hkcdRay
{
    hkVector4f m_origin;   // 0x0
    hkVector4f m_direction;   // 0x10
    hkVector4f m_invDirection;   // 0x20
};
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:32  (size 0x3)
    struct Codec3Axis
    {
        unsigned char m_xyz[3];   // 0x0
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:247  (size 0x6)
    struct Codec3Axis6 : public hkcdStaticTree::Codec3Axis
    {
        unsigned char m_hiData;   // 0x3
        unsigned short m_loData;   // 0x4
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:26  (size 0x10)
    template<> struct DynamicStorage<hkcdStaticTree::Codec3Axis6>
    {
        hkArray<hkcdStaticTree::Codec3Axis6,hkContainerHeapAllocator> m_nodes;   // 0x0
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:101  (size 0x10)
    class DynamicStorage6 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6>
    {
    public:
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:39  (size 0x30)
    template<> class Tree<hkcdStaticTree::DynamicStorage6> : public hkcdStaticTree::DynamicStorage6
    {
    public:
        struct NodeContext;
        struct Slot;
        // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:177  (size 0x30)
        struct Slot
        {
            hkAabb m_aabb;   // 0x0
            hkPadSpu<int> m_index;   // 0x20
        };
        // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:188  (size 0x40)
        struct NodeContext : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot
        {
            const hkcdStaticTree::Codec3Axis6* m_node;   // 0x30
        };
        hkAabb m_domain;   // 0x10
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:300  (size 0x30)
    class DefaultTreeStorage6 : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
    {
    public:
    };
}
// Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesstacks.inl:14  (size 0x1)
struct hkcdTreeQueriesStacks
{
    template<int V0, class T1> struct Dynamic;   // member template (instances are only named here)
};
// Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.h:68  (size 0x1)
template<> struct hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>
{
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >,hkcdStaticTree::DefaultTreeStorage6>)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:121  (size 0x1)
    template<class T0, class T1> struct IfProcessChildren
    {
        struct Member;
        // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133  (size 0x1)
        struct Member
        {
            // the target is a member template instance: static int call<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>(T0 & q, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const * children)
            template<class T0> static int call(T0 & q, T0 const * children);   // the target (member template declaration)
        };
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:485  (size 0x8)
    template<class T0> struct BaseWrapper
    {
        T0& m_query;   // 0x0
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:781  (size 0x50)
    template<class T0> struct RayCastWrapper : public hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<T0 >
    {
        hkcdRay m_ray;   // 0x10
        int m_selectResult;   // 0x40
    };
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >,hkcdStaticTree::DefaultTreeStorage6>::Member hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >,hkcdStaticTree::DefaultTreeStorage6> hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0> hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 1 ? 1 : -1];
typedef hkcdTreeQueriesStacks hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 1 ? 1 : -1];
typedef hkcdStaticTree::DefaultTreeStorage6 hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 48 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage6 hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 16 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis6 hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 6 ? 1 : -1];
typedef char hkl_off6_m_hiData[offsetof(hkl_t6, m_hiData) == 3 ? 1 : -1];
typedef char hkl_off6_m_loData[offsetof(hkl_t6, m_loData) == 4 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 3 ? 1 : -1];
typedef char hkl_off7_m_xyz[offsetof(hkl_t7, m_xyz) == 0 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6> hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 16 ? 1 : -1];
typedef char hkl_off8_m_nodes[offsetof(hkl_t8, m_nodes) == 0 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> hkl_t9;
typedef char hkl_size9[sizeof(hkl_t9) == 48 ? 1 : -1];
typedef char hkl_off9_m_domain[offsetof(hkl_t9, m_domain) == 16 ? 1 : -1];
typedef WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> hkl_t10;
typedef char hkl_size10[sizeof(hkl_t10) == 16 ? 1 : -1];
typedef char hkl_off10_m_collector[offsetof(hkl_t10, m_collector) == 0 ? 1 : -1];
typedef char hkl_off10_m_hasHit[offsetof(hkl_t10, m_hasHit) == 8 ? 1 : -1];
typedef hkcdAabbTreeQueries::RaycastCollector hkl_t11;
typedef char hkl_size11[sizeof(hkl_t11) == 8 ? 1 : -1];
typedef hkcdAabbTreeQueries hkl_t12;
typedef char hkl_size12[sizeof(hkl_t12) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > hkl_t13;
typedef char hkl_size13[sizeof(hkl_t13) == 80 ? 1 : -1];
typedef char hkl_off13_m_ray[offsetof(hkl_t13, m_ray) == 16 ? 1 : -1];
typedef char hkl_off13_m_selectResult[offsetof(hkl_t13, m_selectResult) == 64 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > hkl_t14;
typedef char hkl_size14[sizeof(hkl_t14) == 8 ? 1 : -1];
typedef hkcdRay hkl_t15;
typedef char hkl_size15[sizeof(hkl_t15) == 48 ? 1 : -1];
typedef char hkl_off15_m_origin[offsetof(hkl_t15, m_origin) == 0 ? 1 : -1];
typedef char hkl_off15_m_direction[offsetof(hkl_t15, m_direction) == 16 ? 1 : -1];
typedef char hkl_off15_m_invDirection[offsetof(hkl_t15, m_invDirection) == 32 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext hkl_t16;
typedef char hkl_size16[sizeof(hkl_t16) == 64 ? 1 : -1];
typedef char hkl_off16_m_node[offsetof(hkl_t16, m_node) == 48 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot hkl_t17;
typedef char hkl_size17[sizeof(hkl_t17) == 48 ? 1 : -1];
typedef char hkl_off17_m_aabb[offsetof(hkl_t17, m_aabb) == 0 ? 1 : -1];
typedef char hkl_off17_m_index[offsetof(hkl_t17, m_index) == 32 ? 1 : -1];
// src: Havok 2014 SDK hkcdIntersectRayAabb.inl (hkcdRayDirectionAabbIntersect, hkcdIntersectRayAabb)
inline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4Parameter rayInvDirection, const hkAabb& aabb, hkSimdReal* fractionInOut)
{
    hkVector4 dNearTemp;  dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4 dFarTemp;   dFarTemp.setMul(aabb.m_max, rayInvDirection);

    hkVector4 dNear;  dNear.setMin(dNearTemp, dFarTemp);
    hkVector4 dFar;   dFar.setMax(dNearTemp, dFarTemp);

    const hkSimdReal fraction = *fractionInOut;

    hkSimdReal nearMax = dNear.horizontalMax<3>();
    hkSimdReal farMin  = dFar.horizontalMin<3>();

    nearMax.setMax(nearMax, (hkSimdReal::getConstant<HK_QUADREAL_0>()));
    farMin.setMin(farMin, fraction);

    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

inline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > RayCastQ;

// src: PC_PDB_2019 0x141f3e4e0
int FUN_141f3f8d0(RayCastQ& q, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext* children)
{
    hkSimdReal fraction0 = q.m_ray.m_direction.getComponent<3>();
    hkSimdReal fraction1 = fraction0;
    int ret = (hkcdIntersectRayAabb(q.m_ray, children[0].m_aabb, &fraction0) ? 1 : 0) | (hkcdIntersectRayAabb(q.m_ray, children[1].m_aabb, &fraction1) ? 2 : 0);
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace f4m_141f3f8d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f3fa00
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f3fa00 {
// src: PC_PDB_2019 0x141f3fa00
// hkcdTreeQueries<Dynamic,64,0>::SphereCastWrapper<WrappedRaycastQuery<DefaultTreeStorage6>>::processChildren: the ray cast
// against both child AABBs expanded by the sphere radius (bit i of the result: child i hit; when both are hit,
// remember which one is nearer).
// Havok 2014.1 unit: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    __forceinline const hkSimdReal getFraction() const { return m_direction.getComponent<3>(); }

    hkVector4 m_origin;
    hkVector4 m_direction;     // .w = the hit fraction limit
    hkVector4 m_invDirection;
};

// Private stand-in: the ray-vs-AABB slab test, split so the caller clamps the exits at the ray fraction
// (entry fraction clamped at 0; the exit slabs are returned).
__forceinline void hkcdRayAabbEntryStandIn(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal& entryOut, hkVector4& tMaxOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    tMaxOut.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
}

class hkcdStaticTree
{
public:
    class Codec3Axis6;

    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes, the node AABB first).
        struct Slot
        {
            hkAabb m_aabb;
            hkUint8 m_pad20[0x10];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };

    class DefaultTreeStorage6 : public Tree<DynamicStorage6>
    {
    };
};

// Private stand-in: the wrapped raycast query (not read here).
template <typename TREE>
struct WrappedRaycastQuery
{
    void* m_impl;
};

// Private stand-in for the body of SphereCastWrapper::processChildren.
template <typename WRAPPER, typename NODE_CONTEXT>
__forceinline int hkcdSphereCastProcessChildrenStandIn(WRAPPER& w, const NODE_CONTEXT* children)
{
    hkAabb aabbs[2];
    aabbs[0] = children[0].m_aabb;
    aabbs[1] = children[1].m_aabb;
    aabbs[0].m_min.sub(w.m_radius);
    aabbs[0].m_max.add(w.m_radius);
    aabbs[1].m_min.sub(w.m_radius);
    aabbs[1].m_max.add(w.m_radius);
    const hkSimdReal& earlyOut = w.m_ray.getFraction();
    hkSimdReal entry0, entry1;
    hkVector4 tMax0, tMax1;
    hkcdRayAabbEntryStandIn(w.m_ray, aabbs[0], entry0, tMax0);
    hkcdRayAabbEntryStandIn(w.m_ray, aabbs[1], entry1, tMax1);
    hkSimdReal exit0; exit0.setMin(tMax0.horizontalMin<3>(), earlyOut);
    hkSimdReal exit1; exit1.setMin(tMax1.horizontalMin<3>(), earlyOut);
    const bool hit0 = entry0.isLessEqual(exit0);
    const bool hit1 = entry1.isLessEqual(exit1);
    const int result = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
    if (result == 3)
    {
        w.m_selectResult = (bool)entry1.isLess(entry0);
    }
    return result;
}

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0
    };

    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct SphereCastWrapper : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        int processChildren(const NODE_CONTEXT* children);

        hkcdRay m_ray;
        hkVector4 m_radius;
        int m_selectResult;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                return q.template processChildren<TREE>(c);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Member::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::SphereCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > SphereCastW;
typedef hkcdStaticTree::DefaultTreeStorage6::NodeContext NodeContextT;

template <>
template <>
template <>
int SphereCastW::processChildren<hkcdStaticTree::DefaultTreeStorage6, NodeContextT>(const NodeContextT* children)
{
    return hkcdSphereCastProcessChildrenStandIn(*this, children);
}
}   // namespace f4m_141f3fa00
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f3fb60
namespace f4m_141f3fb60 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Node
{
    uint8_t unknown000[3];
    uint8_t value3;
    uint16_t value4;
};

struct Tree
{
    virtual void unknown000();
    virtual uint32_t unknown008(uint32_t key);
};

struct NodeHolder
{
    Tree* unknown000;
};

struct Query
{
    uint8_t unknown000[0x30];
    Node* unknown030;
};

struct Wrapper
{
    NodeHolder* unknown000;
    uint32_t active;
};

void FUN_141f3fb60(Tree* tree, Wrapper* wrapper, Query* query)
{
    if (wrapper->active != 0)
    {
        NodeHolder* holder = wrapper->unknown000;
        Node* node = query->unknown030;
        uint32_t key = ((uint32_t)node->value3 << 16) | node->value4;
        if (holder->unknown000->unknown008(key) != 0)
        {
            wrapper->active = 1;
            return;
        }
    }
    wrapper->active = 0;
}
}   // namespace f4m_141f3fb60

// @f4 0x141f3fbd0
namespace f4m_141f3fbd0 {
struct Context_141f3fbd0;

struct Object_141f3fbd0 {
    virtual void unk00() = 0;
    virtual uint32_t unk08(uint32_t code, Context_141f3fbd0* context, float* saved) = 0;
};

struct Inner_141f3fbd0 {
    Object_141f3fbd0* object;    
    uint32_t flags;              
};

struct Tag_141f3fbd0 {
    uint8_t unk00[3];            
    uint8_t code;                
    uint16_t value;              
};

struct Context_141f3fbd0 {
    uint8_t unk00[0x30];         
    Tag_141f3fbd0* tag;          
};

struct Data_141f3fbd0 {
    Inner_141f3fbd0* inner;      
    uint8_t unk08[0x18];         
    __m128 vec;                  
};

uint32_t FUN_141f3fbd0(void* unused, Data_141f3fbd0* data, Context_141f3fbd0* context)
{
    __m128 vec = data->vec;
    Inner_141f3fbd0* inner = data->inner;
    Tag_141f3fbd0* tag = context->tag;
    Object_141f3fbd0* object = inner->object;
    __m128 saved = _mm_shuffle_ps(vec, vec, 0xff);
    float* savedPtr = saved.m128_f32;
    uint32_t code = ((uint32_t)tag->code << 16) | tag->value;
    uint32_t result = object->unk08(code, context, savedPtr);
    inner->flags |= result;
    __m128 current = data->vec;
    __m128 combined = _mm_unpackhi_ps(current, _mm_load_ps(savedPtr));
    data->vec = _mm_shuffle_ps(current, combined, 0xc4);
    return result;
}
}   // namespace f4m_141f3fbd0

// @f4 0x141f3fc30
namespace f4m_141f3fc30 {
struct hkSimdReal {
    __m128 m_quad;
};

struct hkVector4 {
    __m128 m_quad;

    hkSimdReal getW() const {
        hkSimdReal w;
        w.m_quad = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(3, 3, 3, 3));
        return w;
    }

    void setW(const hkSimdReal& w) {
        m_quad = _mm_shuffle_ps(m_quad, _mm_unpackhi_ps(m_quad, w.m_quad), _MM_SHUFFLE(3, 0, 1, 0));
    }
};

struct hkcdStaticTreeNode {
    uint8_t  m_pad[3];
    uint8_t  m_type;
    uint16_t m_index;
};

struct hkcdRayCastQuery {
    virtual uint32_t castA(uint32_t key, const void* data, hkSimdReal& radius) = 0;
    virtual uint32_t castB(uint32_t key, const void* data, hkSimdReal& radius) = 0;
};

struct hkcdQueryState {
    hkcdRayCastQuery* m_query;
    uint32_t          m_flags;
};

struct hkcdSphereCastWrapper {
    hkcdQueryState* m_state;
    uint64_t        m_handle;
    hkVector4       m_offset;
    hkVector4       m_sphere;
};

struct hkcdTreeStorage {
    uint64_t               m_data0;
    uint64_t               m_data1;
    uint64_t               m_data2;
    uint64_t               m_data3;
    uint64_t               m_data4;
    uint64_t               m_data5;
    hkcdStaticTreeNode*    m_node;
};

uint32_t FUN_141f3fc30(void* tree, hkcdSphereCastWrapper* wrapper, hkcdTreeStorage* storage)
{
    (void)tree;
    hkcdQueryState* state = wrapper->m_state;
    hkcdRayCastQuery* query = state->m_query;
    hkSimdReal radius = wrapper->m_sphere.getW();
    uint32_t key = ((uint32_t)storage->m_node->m_type << 16) | storage->m_node->m_index;
    uint32_t result = query->castB(key, storage, radius);
    state->m_flags |= result;
    wrapper->m_sphere.setW(radius);
    return result;
}
}   // namespace f4m_141f3fc30

// @f4 0x141f3fca0
namespace f4m_141f3fca0 {
struct Codec3Axis6
{
    uint8_t aUnk00[3];
    uint8_t ucHigh;
    uint16_t usLow;

    uint32_t getData() const
    {
        return (static_cast<uint32_t>(ucHigh) << 16) | usLow;
    }
};

struct NodeContext
{
    uint8_t aUnk00[0x30];
    const Codec3Axis6* m_node;
};

struct QueryImpl
{
    virtual void VFunc00();
    virtual int processLeaf(uint32_t auiData, const NodeContext& arLeaf);
};

struct WrappedAabbQuery
{
    QueryImpl* m_pQuery;

    int processLeaf(const NodeContext& arLeaf)
    {
        return m_pQuery->processLeaf(arLeaf.m_node->getData(), arLeaf);
    }
};

struct Wrapper
{
    WrappedAabbQuery* m_query;
    uint32_t m_continue;

    void FUN_141f3fca0(const NodeContext& leaf);
};

// src: PC_PDB_2019 0x141f3fca0
void Wrapper::FUN_141f3fca0(const NodeContext& leaf)
{
    if (m_continue && m_query->processLeaf(leaf))
        m_continue = 1u;
    else
        m_continue = 0u;
}
}   // namespace f4m_141f3fca0

// @f4 0x141f3fd00
namespace f4m_141f3fd00 {
struct Arg2_141f3fd00;

struct Target_141f3fd00 {
    virtual void unk00() = 0;
    virtual uint32_t unk08(uint32_t value, Arg2_141f3fd00* arg, __m128* buffer) = 0;
};

struct Middle_141f3fd00 {
    Target_141f3fd00* target;               
    uint32_t flags;                         
};

struct Packed_141f3fd00 {
    uint8_t unk00;                          
    uint8_t unk01;                          
    uint8_t unk02;                          
    uint8_t alpha;                          
    uint16_t color;                         
};

struct Arg2_141f3fd00 {
    uint8_t unk00[0x30];                    
    Packed_141f3fd00* packed;               
};

struct Outer_141f3fd00 {
    Middle_141f3fd00* middle;               
    uint8_t unk08[0x20 - 0x08];             
    float values[4];                        
};

void FUN_141f3fd00(Outer_141f3fd00* outer, Arg2_141f3fd00* arg2)
{
    Packed_141f3fd00* packed = arg2->packed;
    __m128 initial = _mm_load_ps(outer->values);
    Middle_141f3fd00* middle = outer->middle;
    Target_141f3fd00* target = middle->target;
    __m128 broadcast = _mm_shuffle_ps(initial, initial, 0xff);
    __m128 buffer = broadcast;

    uint32_t value = ((uint32_t)packed->alpha << 16) | packed->color;
    uint32_t result = target->unk08(value, arg2, &buffer);
    middle->flags |= result;

    __m128 original = _mm_load_ps(outer->values);
    __m128 high = _mm_unpackhi_ps(original, buffer);
    __m128 updated = _mm_shuffle_ps(original, high, 0xc4);
    _mm_store_ps(outer->values, updated);
}
}   // namespace f4m_141f3fd00

// @f4 0x141f3fd70
namespace f4m_141f3fd70 {
// src: PC_PDB_2019 0x141f3fd70
// Passes the leaf to the raycast collector with the ray's current fraction (direction.w), then writes the
// (possibly shortened) fraction back into direction.w.
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdStaticTree {
struct Codec3Axis6
{
    unsigned char m_xyz[3];
    unsigned char m_hiData;
    unsigned short m_loData;
    unsigned int getData() const { return (m_hiData << 16) | m_loData; }
};
class DynamicStorage6;
class DefaultTreeStorage6;
template <class S> struct Tree
{
    struct NodeContext
    {
        hkAabb m_aabb;
        char pad[0x10];
        const Codec3Axis6* m_node; // 0x30
        unsigned int m_index;
    };
};
}

namespace hkcdDynamicTree {
struct CodecRawUint { char pad[0x28]; unsigned int m_data; };
struct DynamicStorage32;
struct DefaultTree48Storage;
template <class S> struct Tree
{
    struct NodeContext
    {
        hkAabb m_aabb;
        const CodecRawUint* m_node;
        unsigned int m_index;
    };
};
}

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

namespace hkcdAabbTreeQueries {
class RaycastCollector
{
public:
    virtual ~RaycastCollector();
    virtual unsigned int processLeaf(unsigned int leafKey, const hkAabb& leafAabb, hkSimdFloat32& closestHitFractionInOut) = 0;
};
}

template <class S> struct WrappedRaycastQuery
{
    void processLeaf(const typename hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf, hkcdRay& ray, hkSimdFloat32& radius, bool enabled = true)
    {
        if (!enabled)
            return;
        hkSimdFloat32 fraction;
        fraction.m_real = _mm_shuffle_ps(ray.m_direction.m_quad, ray.m_direction.m_quad, 0xff);
        m_hasHit |= m_collector->processLeaf(leaf.m_node->getData(), leaf.m_aabb, fraction);
        __m128 d = ray.m_direction.m_quad;
        ray.m_direction.m_quad = _mm_shuffle_ps(d, _mm_unpackhi_ps(d, fraction.m_real), 0xc4);
    }
    hkcdAabbTreeQueries::RaycastCollector* m_collector;
    unsigned int m_hasHit;
};


namespace hkcdTreeQueriesStacks { struct Dynamic; }

template <class STACK, int N, int M> struct hkcdTreeQueries
{
    template <class QUERY> struct SphereCastWrapper
    {
        template <class NODE> void processLeaf(const NODE& leaf) { m_query->processLeaf(leaf, m_ray, m_radius); }
        QUERY* m_query;
        char pad[8];
        hkcdRay m_ray;           // 0x10
        hkSimdFloat32 m_radius;  // 0x40
        int m_selectResult;      // 0x50
    };
};

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SphereCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >::processLeaf<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext&);
}   // namespace f4m_141f3fd70

// @f4 0x141f3fdf0
namespace f4m_141f3fdf0 {
struct hkAabb { float m_min[4]; float m_max[4]; };
namespace hkcdStaticTree {
struct Codec3Axis6 {
    int getIndex() const { return (m_hiData << 16) | m_loData; }
    uint8_t m_xyz[3];    // 0
    uint8_t m_hiData;    // 3
    uint16_t m_loData;   // 4
};
class DefaultTreeStorage6 {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
class DynamicStorage6 {};
template <class S>
class Tree {
public:
    struct Slot { const void* m_node; int m_index; };
    struct NodeContext {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        const Codec3Axis6* m_node;   // 30
        uint64_t unk38;
    };
};
}
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContext6;
class hkcdLeafCollector {
public:
    virtual ~hkcdLeafCollector();
    virtual int processLeaf(int leafIndex, const NodeContext6& context) = 0;   // 08
};
template <class TREE>
struct WrappedAabbQuery {
    int processLeaf(const NodeContext6& context) { return m_collector->processLeaf(context.m_node->getIndex(), context); }
    hkcdLeafCollector* m_collector;
};
namespace hkcdTreeQueriesStacks {
template <int N, class T>
struct Dynamic { uint64_t m_stack[4]; };
}
template <template <int, class> class STACK, int N, int M>
struct hkcdTreeQueries {
    template <class QUERY>
    struct AabbOverlapsWithEarlyExitWrapper {
        QUERY* m_query;          // 00
        unsigned int m_continue; // 08
        hkAabb m_aabb;           // 10
    };
    template <class Q, int I>
    struct UnaryTrampoline {
        template <class TREE, class STACKT, class QUERY>
        static void processLeaf(const TREE& tree, STACKT&, QUERY& query, const NodeContext6& context);
    };
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> TQ;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> TQStack;
typedef TQ::AabbOverlapsWithEarlyExitWrapper<WrappedAabbQuery<hkcdStaticTree::DefaultTreeStorage6> > TQWrapper;

// src: PC_PDB_2019 0x141f3fdf0
template <>
template <>
template <>
void TQ::UnaryTrampoline<TQ, 0>::processLeaf<hkcdStaticTree::DefaultTreeStorage6, TQStack, TQWrapper>(const hkcdStaticTree::DefaultTreeStorage6& tree, TQStack&, TQWrapper& query, const NodeContext6& context) {
    query.m_continue = query.m_continue && query.m_query->processLeaf(context);
}
}   // namespace f4m_141f3fdf0

// @f4 0x141f3fe60
namespace f4m_141f3fe60 {
// src: PC_PDB_2019 0x141f3fe60

struct Codec3Axis6 {
    uint8_t pad[3];
    uint8_t m_keyHi;
    uint16_t m_keyLo;
};

struct Ray {
    __m128 m_from;
    __m128 m_direction;
    __m128 m_invDirection;
};

namespace hkcdStaticTree {
    class DynamicStorage6;

    template <typename Storage>
    class Tree {
    public:
        struct Slot {};
        struct NodeContext {
            char pad[48];
            const Codec3Axis6* m_node;
        };
    };

    class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}

struct ICastQuery {
    virtual ~ICastQuery();
    virtual int castRay(unsigned int primitiveKey, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& context, __m128& hitFraction) = 0;
};

namespace hkcdTreeQueriesStacks {
    template <int N, typename Slot>
    struct Dynamic {
        char m_stack[32];
    };
}

template <typename TreeStorage>
struct WrappedRaycastQuery {
    ICastQuery* m_castQuery;
    int m_result;

    __forceinline void processLeaf(const typename TreeStorage::NodeContext& context, Ray& ray) {
        __m128 fraction = _mm_shuffle_ps(ray.m_direction, ray.m_direction, 0xff);
        const Codec3Axis6* node = context.m_node;
        unsigned int primitiveKey = ((unsigned int)node->m_keyHi << 16) | node->m_keyLo;
        m_result |= m_castQuery->castRay(primitiveKey, context, fraction);
        __m128 unpck = _mm_unpackhi_ps(ray.m_direction, fraction);
        ray.m_direction = _mm_shuffle_ps(ray.m_direction, unpck, 0xc4);
    }
};

template <template <int, typename> class Stack, int Capacity, int Flags>
struct hkcdTreeQueries {
    template <typename Query>
    struct RayCastWrapper {
        Query* m_query;
        char pad[8];
        Ray m_ray;
        int m_selectResult;

        template <typename Context>
        __forceinline void processLeaf(const Context& context) {
            m_query->processLeaf(context, m_ray);
        }
    };

    template <typename TreeQueries, int IntParam>
    struct UnaryTrampoline {
        template <typename Tree, typename StackType, typename Query>
        static void processLeaf(const Tree& tree, StackType& stack, Query& query, const typename Tree::NodeContext& context) {
            query.processLeaf(context);
        }
    };
};

typedef hkcdStaticTree::DefaultTreeStorage6 TreeType;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> StackType;
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > QueryType;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext ContextType;

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>, 0>::processLeaf<TreeType, StackType, QueryType>(const TreeType&, StackType&, QueryType&, const ContextType&);
}   // namespace f4m_141f3fe60

// @f4 0x141f3fed0
namespace f4m_141f3fed0 {
// src: PC_PDB_2019 0x141f3fed0

namespace hkcdStaticTree {
    struct Codec3Axis6 {
        uint8_t pad[3];
        uint8_t m_keyHi;
        uint16_t m_keyLo;
    };

    class DynamicStorage6;

    template <typename Storage>
    class Tree {
    public:
        struct Slot {};
        struct NodeContext {
            char pad[48];
            const Codec3Axis6* m_node;
        };
    };

    class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}

namespace hkcdTreeQueriesStacks {
    template <int N, typename T>
    struct Dynamic {
        char pad[32];
    };
}

struct IQueryTarget {
    virtual ~IQueryTarget();
    virtual int processLeaf(unsigned int primitiveKey, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& context, __m128* fraction);
};

template <typename Tree>
struct WrappedRaycastQuery {
    IQueryTarget* m_target;
    int m_hasHit;
};

struct hkVector4f {
    __m128 m_quad;
};

struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    char pad[16];
};

template <template <int, typename> class StackPolicy, int N, int M>
struct hkcdTreeQueries {
    template <typename Child>
    struct BaseWrapper {
        Child* m_query;
        char pad[8];
    };

    template <typename Child>
    struct SphereCastWrapper : public BaseWrapper<Child> {
        hkcdRay m_ray;
        char pad2[32];
    };

    template <typename Impl, int Mode>
    struct UnaryTrampoline {
        template <typename Tree, typename Stack, typename Query>
        static void processLeaf(const Tree& tree, Stack& stack, Query& query, const typename Tree::NodeContext& context);
    };
};

template <template <int, typename> class StackPolicy, int N, int M>
template <typename Impl, int Mode>
template <typename Tree, typename Stack, typename Query>
void hkcdTreeQueries<StackPolicy, N, M>::UnaryTrampoline<Impl, Mode>::processLeaf(
    const Tree& tree, Stack& stack, Query& query, const typename Tree::NodeContext& context)
{
    WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6>* q = query.m_query;
    IQueryTarget* target = q->m_target;
    __m128 hitFraction = _mm_shuffle_ps(query.m_ray.m_direction.m_quad, query.m_ray.m_direction.m_quad, 0xff);
    unsigned int primitiveKey = ((unsigned int)context.m_node->m_keyHi << 16) | context.m_node->m_keyLo;
    int hit = target->processLeaf(primitiveKey, context, &hitFraction);
    q->m_hasHit |= hit;
    __m128 unpck = _mm_unpackhi_ps(query.m_ray.m_direction.m_quad, hitFraction);
    query.m_ray.m_direction.m_quad = _mm_shuffle_ps(query.m_ray.m_direction.m_quad, unpck, 0xc4);
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> Queries;
typedef Queries::UnaryTrampoline<Queries, 0> Trampoline;
typedef hkcdStaticTree::DefaultTreeStorage6 TreeType;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> StackType;
typedef Queries::SphereCastWrapper<WrappedRaycastQuery<TreeType> > QueryType;

template void Trampoline::processLeaf<TreeType, StackType, QueryType>(
    const TreeType&, StackType&, QueryType&, const TreeType::NodeContext&);
}   // namespace f4m_141f3fed0

// @f4 0x141f3ff40
namespace f4m_141f3ff40 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct NodeContext
{
    uint8_t unknown000[3];
    uint8_t unknown003;
    uint16_t unknown004;
};

struct Stack
{
    uint8_t unknown000[0x30];
    NodeContext* unknown030;
};

struct Query
{
    uint8_t unknown000[0x30];
    NodeContext* unknown030;
};

struct VObject
{
    virtual void unknown000() = 0;
    virtual void unknown008(uint32_t stackValue, Stack* stack, uint32_t queryValue, Query* query) = 0;
};

struct Owner
{
    VObject* unknown000;
};

struct Wrapper
{
    Owner* unknown000;
};

void FUN_141f3ff40(Wrapper* object, Stack* stack, Query* query)
{
    NodeContext* stackContext = stack->unknown030;
    NodeContext* queryContext = query->unknown030;
    Owner* owner = object->unknown000;
    VObject* vobject = owner->unknown000;
    uint32_t queryValue = (uint32_t)queryContext->unknown003 << 0x10 | queryContext->unknown004;
    uint32_t stackValue = (uint32_t)stackContext->unknown003 << 0x10 | stackContext->unknown004;
    vobject->unknown008(stackValue, stack, queryValue, query);
}
}   // namespace f4m_141f3ff40

// @f4 0x141f3ffa0
namespace f4m_141f3ffa0 {
struct Payload_141f3ffa0
{
    uint8_t unk00;                  
    uint8_t unk01;                  
    uint8_t unk02;                  
    uint8_t unk03;                  
    uint16_t unk04;                 
};

struct Holder_141f3ffa0
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    uint64_t unk28;                 
    Payload_141f3ffa0* payload;     
};

struct TargetObject_141f3ffa0
{
    virtual void unk00() = 0;
    virtual void unk08(int first, Holder_141f3ffa0* second, int third, Holder_141f3ffa0* fourth) = 0;
};

struct Handle_141f3ffa0
{
    TargetObject_141f3ffa0* target; 
};

void FUN_141f3ffa0(uint64_t unused0, uint64_t unused1, uint64_t unused2, uint64_t unused3,
                   Handle_141f3ffa0** handle, Holder_141f3ffa0* second,
                   Holder_141f3ffa0* fourth)
{
    TargetObject_141f3ffa0* obj = (*handle)->target;
    int first = (uint32_t)second->payload->unk03 << 16 | second->payload->unk04;
    int third = (uint32_t)fourth->payload->unk03 << 16 | fourth->payload->unk04;
    obj->unk08(first, second, third, fourth);
}
}   // namespace f4m_141f3ffa0
