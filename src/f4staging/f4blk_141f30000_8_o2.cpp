// src/f4staging/f4blk_141f30000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <hkPlanarPrelude.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141f38040
namespace f4m_141f38040 {
namespace hkcdDynamicTree { class DefaultTree48Storage; }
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

// src: PC_PDB_2019 0x141f38040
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
template unsigned int hkcdAabbTree_castRay<hkcdDynamicTree::DefaultTree48Storage>(
    const void*, const hkVector4f&, const hkVector4f&, hkcdAabbTreeQueries::RaycastCollector*);
}   // namespace f4m_141f38040

// @f4 0x141f38110
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141f38110 {
namespace hkMath
{
extern "C" __declspec(align(16)) const int32_t DAT_142db9e90[4];
}
#define hkSse_floatTwo DAT_142db9e90
#undef hkSse_floatTwo

namespace hkcdDynamicTree
{
class DefaultTree48Storage;  // src: PC_PDB_2019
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
unsigned int hkcdAabbTree_castSphere<hkcdDynamicTree::DefaultTree48Storage>(
    const void* treePtr, const hkVector4f& start, const hkVector4f& end,
    const hkSimdFloat32& radius, hkcdAabbTreeQueries::RaycastCollector* collector)
{
    typedef hkcdDynamicTree::DefaultTree48Storage Tree;
    WrappedRaycastQuery<Tree> wrq(collector);
    hkcdRay ray;
    ray.setEndPoints(start, end, DAT_143828480);
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::sphereCast(
        *static_cast<const Tree*>(treePtr), ray, radius, wrq);
    return wrq.m_numHits;
}
}   // namespace f4m_141f38110
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f381f0
namespace f4m_141f381f0 {
void FUN_141f365a0(void* owner, void* value, void* valuePtr);

void FUN_141f381f0(void* owner, void* value, void* third)
{
    void* saved = owner;
    saved = third;
    FUN_141f365a0(owner, value, &saved);
}
}   // namespace f4m_141f381f0

// @f4 0x141f38210
namespace f4m_141f38210 {
void FUN_141f36450(uint8_t*, uint8_t*);
void FUN_141f38210(uint64_t a0, uint64_t a1)
{
    uint64_t t = a0;
    a0 = a1;
    FUN_141f36450((uint8_t*)t, (uint8_t*)&a0);
}
}   // namespace f4m_141f38210

// @f4 0x141f38230
namespace f4m_141f38230 {
// src: PC_PDB_2019 0x141f38230

class hkSimdFloat32;

class hkVector4f {
public:
    __m128 m_quad;

    inline void operator=(const hkVector4f& v) {
        m_quad = v.m_quad;
    }

    inline void setW(const hkSimdFloat32& w);
};

class hkSimdFloat32 {
public:
    __m128 m_real;

    inline hkSimdFloat32 operator*(const hkSimdFloat32& other) const {
        hkSimdFloat32 res;
        res.m_real = _mm_mul_ps(m_real, other.m_real);
        return res;
    }
};

inline void hkVector4f::setW(const hkSimdFloat32& w) {
    m_quad = _mm_shuffle_ps(m_quad, _mm_unpackhi_ps(m_quad, w.m_real), _MM_SHUFFLE(3, 0, 1, 0));
}

namespace hkcdAabbTreeQueries {
    class ClosestPointCollector {
    public:
        virtual ~ClosestPointCollector();
    };
}

namespace hkcdDynamicTree {
    class DefaultTree48Storage {};
}

template <typename TreeStorage>
struct WrappedClosestPointQuery {
    unsigned int m_key;
    hkVector4f m_point;
    hkcdAabbTreeQueries::ClosestPointCollector* m_collector;

    inline WrappedClosestPointQuery(hkcdAabbTreeQueries::ClosestPointCollector* collector)
        : m_key(0xffffffff), m_collector(collector) {}
};

namespace hkcdTreeQueriesStacks {
    struct Dynamic {};
}

template <typename Stack, int N, int M>
class hkcdTreeQueries {
public:
    template <typename TreeStorage, typename Query>
    static hkSimdFloat32 closest(
        TreeStorage const& tree,
        hkVector4f const& point,
        Query& query,
        hkSimdFloat32 const& maxDistanceSquared);
};

template <typename TreeStorage>
unsigned int hkcdAabbTree_getClosestPoint(
    void const* treePtr,
    hkVector4f const& point,
    hkSimdFloat32 const& maxDistance,
    hkcdAabbTreeQueries::ClosestPointCollector* collector,
    hkVector4f& closestPointOut)
{
    WrappedClosestPointQuery<TreeStorage> query(collector);
    query.m_point = point;
    hkSimdFloat32 distanceSquared = maxDistance * maxDistance;
    query.m_point.setW(distanceSquared);

    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::closest(
        *reinterpret_cast<TreeStorage const*>(treePtr),
        point,
        query,
        distanceSquared);

    closestPointOut = query.m_point;
    return query.m_key;
}

template unsigned int hkcdAabbTree_getClosestPoint<hkcdDynamicTree::DefaultTree48Storage>(
    void const*,
    hkVector4f const&,
    hkSimdFloat32 const&,
    hkcdAabbTreeQueries::ClosestPointCollector*,
    hkVector4f&);
}   // namespace f4m_141f38230

// @f4 0x141f382a0
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141f382a0 {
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

namespace hkcdDynamicTree {
    class DefaultTree48Storage {
    public:
        typedef unsigned int NodeHandle;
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

// src: PC_PDB_2019 0x141f382a0
template <>
void hkcdAabbTree_queryAabb<hkcdDynamicTree::DefaultTree48Storage>(const void* treePtr, const hkAabb& aabb, hkcdAabbTreeQueries::AabbCollector* collector) throw()
{
    const hkcdDynamicTree::DefaultTree48Storage& tree = *static_cast<const hkcdDynamicTree::DefaultTree48Storage*>(treePtr);
    WrappedAabbQuery<hkcdDynamicTree::DefaultTree48Storage> waq(collector);
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::aabbOverlapsWithEarlyExit(tree, aabb, waq);
}
}   // namespace f4m_141f382a0
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141f38610
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f38610 {
// twin propagate: copied from matched 0x141f377d0 (byte-identical normalised body), references renamed positionally
// src: PC_PDB_2019 0x141f377d0
// src: Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl (logic), hkcdTreeQueriesInternals.inl:781 RayCastWrapper::processChildren
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >,hkcdDynamicTree::DefaultTree48Storage>::Member::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext> (0x141f377d0, 291 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ??$call@UNodeContext@?$Tree@UDynamicStorage32@hkcdDynamicTree@@@hkcdDynamicTree@@@Member@?$IfProcessChildren@U?$RayCastWrapper@U?$WrappedRaycastQuery@VDefaultTree48Storage@hkcdDynamicTree@@@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@VDefaultTree48Storage@hkcdDynamicTree@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@SAHAEAU?$RayCastWrapper@U?$WrappedRaycastQuery@VDefaultTree48Storage@hkcdDynamicTree@@@@@2@PEBUNodeContext@?$Tree@UDynamicStorage32@hkcdDynamicTree@@@hkcdDynamicTree@@@Z
// signature:  public: static int __cdecl hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<struct WrappedRaycastQuery<class hkcdDynamicTree::DefaultTree48Storage> >,class hkcdDynamicTree::DefaultTree48Storage>::Member::call<struct hkcdDynamicTree::Tree<struct hkcdDynamicTree::DynamicStorage32>::NodeContext>(struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<struct WrappedRaycastQuery<class hkcdDynamicTree::DefaultTree48Storage> > &,struct hkcdDynamicTree::Tree<struct hkcdDynamicTree::DynamicStorage32>::NodeContext const *)
// params:     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > & q, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const * children
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    processChildren
// lines:      1 statement groups from the dev PDB line table (1.10.155 rva 0x1f377c0, relocations only)
//   +0x00..+0x122 hkcdtreequeriesinternals.inl:133  81 ins  INLINED from hkcdtreequeriesinternals.inl
//   statement order: 133
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: DAT_14382a4d0). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator DAT_14382a4d0
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkcdDynamicAabbTree.obj  (module hkcdDynamicAabbTree.obj, compiler 17.0.60610.1, build_diff relocations only, tier high)
// source:     Havok/Geometry/Internal/DataStructures/DynamicTree/hkcdDynamicAabbTree.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuGeometry/Internal/hkcdInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133
// types:      19 defined here, 1 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries;
namespace hkcdDynamicTree {
    template<class T0> struct CodecRaw;
}
namespace hkcdDynamicTree {
    template<class T0> struct DefaultDynamicStorage;
}
namespace hkcdDynamicTree {
    template<int V0, class T1, class T2> struct DynamicStorage;
}
namespace hkcdDynamicTree {
    template<class T0> struct Tree;
}
template<class T0> struct WrappedRaycastQuery;
class hkcdAabbTreeQueries;
namespace hkcdDynamicTree {
    struct AnisotropicMetric;
}
namespace hkcdDynamicTree {
    struct CodecRawUint;
}
namespace hkcdDynamicTree {
    class DefaultTree48Storage;
}
namespace hkcdDynamicTree {
    struct DynamicStorage32;
}
struct hkcdRay;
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
template<> struct WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage>
{
    hkcdAabbTreeQueries::RaycastCollector* m_collector;   // 0x0
    unsigned int m_hasHit;   // 0x8
};
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h:23  (size 0x30)
    template<> struct CodecRaw<unsigned int>
    {
        hkAabb m_aabb;   // 0x0
        unsigned int m_parent;   // 0x20
        unsigned int m_children[2];   // 0x24
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h:80  (size 0x30)
    struct CodecRawUint : public hkcdDynamicTree::CodecRaw<unsigned int>
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreemetrics.h:84  (size 0x1)
    struct AnisotropicMetric
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:130  (size 0x18)
    template<> struct DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint> : public hkcdDynamicTree::AnisotropicMetric
    {
        hkArray<hkcdDynamicTree::CodecRawUint,hkContainerHeapAllocator> m_nodes;   // 0x0
        unsigned int m_firstFree;   // 0x10
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:238  (size 0x18)
    template<> struct DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint> : public hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint>
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:256  (size 0x18)
    struct DynamicStorage32 : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint>
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:83  (size 0x28)
    template<> struct Tree<hkcdDynamicTree::DynamicStorage32> : public hkcdDynamicTree::DynamicStorage32
    {
        struct NodeContext;
        // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:358  (size 0x30)
        struct NodeContext
        {
            hkAabb m_aabb;   // 0x0
            const hkcdDynamicTree::CodecRawUint* m_node;   // 0x20
            unsigned int m_index;   // 0x28
        };
        unsigned int m_numLeaves;   // 0x18
        unsigned int m_path;   // 0x1c
        unsigned int m_root;   // 0x20
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:514  (size 0x28)
    class DefaultTree48Storage : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>
    {
    public:
    };
}
// havok/source/geometry/internal/types/hkcdray.h:26  (size 0x30)
struct hkcdRay
{
    hkVector4f m_origin;   // 0x0
    hkVector4f m_direction;   // 0x10
    hkVector4f m_invDirection;   // 0x20
};
// Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesstacks.inl:14  (size 0x1)
struct hkcdTreeQueriesStacks
{
    template<int V0, class T1> struct Dynamic;   // member template (instances are only named here)
};
// Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.h:68  (size 0x1)
template<> struct hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>
{
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >,hkcdDynamicTree::DefaultTree48Storage>)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:121  (size 0x1)
    template<class T0, class T1> struct IfProcessChildren
    {
        struct Member;
        // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133  (size 0x1)
        struct Member
        {
            // the target is a member template instance: static int call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(T0 & q, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const * children)
            template<class T0> static int call(T0 & q, T0 const * children);   // the target (member template declaration)
        };
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:485  (size 0x8)
    template<class T0> struct BaseWrapper
    {
        T0& m_query;   // 0x0
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:781  (size 0x50)
    template<class T0> struct RayCastWrapper : public hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<T0 >
    {
        hkcdRay m_ray;   // 0x10
        int m_selectResult;   // 0x40
    };
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >,hkcdDynamicTree::DefaultTree48Storage>::Member hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >,hkcdDynamicTree::DefaultTree48Storage> hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0> hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 1 ? 1 : -1];
typedef hkcdTreeQueriesStacks hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 1 ? 1 : -1];
typedef hkcdDynamicTree::DefaultTree48Storage hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 40 ? 1 : -1];
typedef hkcdDynamicTree::DynamicStorage32 hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 24 ? 1 : -1];
typedef hkcdDynamicTree::CodecRawUint hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 48 ? 1 : -1];
typedef hkcdDynamicTree::CodecRaw<unsigned int> hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 48 ? 1 : -1];
typedef char hkl_off7_m_aabb[offsetof(hkl_t7, m_aabb) == 0 ? 1 : -1];
typedef char hkl_off7_m_parent[offsetof(hkl_t7, m_parent) == 32 ? 1 : -1];
typedef char hkl_off7_m_children[offsetof(hkl_t7, m_children) == 36 ? 1 : -1];
typedef hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint> hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 24 ? 1 : -1];
typedef hkcdDynamicTree::AnisotropicMetric hkl_t9;
typedef char hkl_size9[sizeof(hkl_t9) == 1 ? 1 : -1];
typedef hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint> hkl_t10;
typedef char hkl_size10[sizeof(hkl_t10) == 24 ? 1 : -1];
typedef char hkl_off10_m_nodes[offsetof(hkl_t10, m_nodes) == 0 ? 1 : -1];
typedef char hkl_off10_m_firstFree[offsetof(hkl_t10, m_firstFree) == 16 ? 1 : -1];
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> hkl_t11;
typedef char hkl_size11[sizeof(hkl_t11) == 40 ? 1 : -1];
typedef char hkl_off11_m_numLeaves[offsetof(hkl_t11, m_numLeaves) == 24 ? 1 : -1];
typedef char hkl_off11_m_path[offsetof(hkl_t11, m_path) == 28 ? 1 : -1];
typedef char hkl_off11_m_root[offsetof(hkl_t11, m_root) == 32 ? 1 : -1];
typedef WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> hkl_t12;
typedef char hkl_size12[sizeof(hkl_t12) == 16 ? 1 : -1];
typedef char hkl_off12_m_collector[offsetof(hkl_t12, m_collector) == 0 ? 1 : -1];
typedef char hkl_off12_m_hasHit[offsetof(hkl_t12, m_hasHit) == 8 ? 1 : -1];
typedef hkcdAabbTreeQueries::RaycastCollector hkl_t13;
typedef char hkl_size13[sizeof(hkl_t13) == 8 ? 1 : -1];
typedef hkcdAabbTreeQueries hkl_t14;
typedef char hkl_size14[sizeof(hkl_t14) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > hkl_t15;
typedef char hkl_size15[sizeof(hkl_t15) == 80 ? 1 : -1];
typedef char hkl_off15_m_ray[offsetof(hkl_t15, m_ray) == 16 ? 1 : -1];
typedef char hkl_off15_m_selectResult[offsetof(hkl_t15, m_selectResult) == 64 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > hkl_t16;
typedef char hkl_size16[sizeof(hkl_t16) == 8 ? 1 : -1];
typedef hkcdRay hkl_t17;
typedef char hkl_size17[sizeof(hkl_t17) == 48 ? 1 : -1];
typedef char hkl_off17_m_origin[offsetof(hkl_t17, m_origin) == 0 ? 1 : -1];
typedef char hkl_off17_m_direction[offsetof(hkl_t17, m_direction) == 16 ? 1 : -1];
typedef char hkl_off17_m_invDirection[offsetof(hkl_t17, m_invDirection) == 32 ? 1 : -1];
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext hkl_t18;
typedef char hkl_size18[sizeof(hkl_t18) == 48 ? 1 : -1];
typedef char hkl_off18_m_aabb[offsetof(hkl_t18, m_aabb) == 0 ? 1 : -1];
typedef char hkl_off18_m_node[offsetof(hkl_t18, m_node) == 32 ? 1 : -1];
typedef char hkl_off18_m_index[offsetof(hkl_t18, m_index) == 40 ? 1 : -1];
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

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > RayCastQ;

// src: PC_PDB_2019 0x141f377d0
int FUN_141f38610(RayCastQ& q, const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext* children)
{
    hkSimdReal fraction0 = q.m_ray.m_direction.getComponent<3>();
    hkSimdReal fraction1 = fraction0;
    int ret = (hkcdIntersectRayAabb(q.m_ray, children[0].m_aabb, &fraction0) ? 1 : 0) | (hkcdIntersectRayAabb(q.m_ray, children[1].m_aabb, &fraction1) ? 2 : 0);
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace f4m_141f38610
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f38740
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f38740 {
// src: PC_PDB_2019 0x141f38740
// hkcdTreeQueries<Dynamic,64,0>::SphereCastWrapper<WrappedRaycastQuery<DefaultTree48Storage>>::processChildren: the ray cast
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

class hkcdDynamicTree
{
public:
    struct Codec32;

    struct DynamicStorage32
    {
        typedef Codec32 Node;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for NodeContext (0x30 bytes, the node AABB first).
        struct NodeContext
        {
            hkAabb m_aabb;
            const typename STORAGE::Node* m_node;
            hkUint32 m_index;
        };
    };

    class DefaultTree48Storage : public Tree<DynamicStorage32>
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
typedef hkcdDynamicQueries64::SphereCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > SphereCastW;
typedef hkcdDynamicTree::DefaultTree48Storage::NodeContext NodeContextT;

template <>
template <>
template <>
int SphereCastW::processChildren<hkcdDynamicTree::DefaultTree48Storage, NodeContextT>(const NodeContextT* children)
{
    return hkcdSphereCastProcessChildrenStandIn(*this, children);
}
}   // namespace f4m_141f38740
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f388a0
namespace f4m_141f388a0 {
struct hkAabb_141f388a0
{
    char m_min[16];
    char m_max[16];
};

struct LeafQuery_141f388a0
{
    virtual void Reserved0();
    virtual int processLeaf(uint32_t leafData, const hkAabb_141f388a0& aabb);
};

struct CodecRawUint_141f388a0
{
    char pad00[0x28];
    uint32_t m_data;                // 0x28

    uint32_t getLeafData() const { return m_data; }
};

struct NodeContext_141f388a0
{
    hkAabb_141f388a0 m_aabb;                // 0x00
    const CodecRawUint_141f388a0* m_node;   // 0x20
    uint32_t m_index;                       // 0x28
};

struct WrappedAabbQuery_141f388a0
{
    LeafQuery_141f388a0* m_query;

    int processLeaf(const NodeContext_141f388a0& leaf) { return m_query->processLeaf(leaf.m_node->getLeafData(), leaf.m_aabb); }
};

struct AabbOverlapsWithEarlyExitWrapper_141f388a0
{
    WrappedAabbQuery_141f388a0* m_query;    // 0x00
    uint32_t m_continue;                    // 0x08

    void processLeaf(const NodeContext_141f388a0& leaf) { m_continue = m_continue && m_query->processLeaf(leaf); }
};

void FUN_141f388a0(const void* tree, AabbOverlapsWithEarlyExitWrapper_141f388a0& q, const NodeContext_141f388a0& leaf)
{
    q.processLeaf(leaf);
}
}   // namespace f4m_141f388a0

// @f4 0x141f38910
namespace f4m_141f38910 {
struct hkVector4f {
    __m128 m_quad;
};

struct hkAabb {
    hkVector4f m_min;
    hkVector4f m_max;
};

struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hkSimdFloat32 {
    __m128 m_real;
};

namespace hkcdDynamicTree {
    struct CodecRawUint {
        hkAabb m_aabb;
        unsigned int m_children[2];
        unsigned int m_userData;
    };

    struct DynamicStorage32 {
        unsigned char m_pad[24];
    };

    class DefaultTree48Storage {};

    template <typename Storage>
    struct Tree : public Storage {
        unsigned int m_numLeaves;
        unsigned int m_path;
        unsigned int m_root;

        struct NodeContext {
            hkAabb m_aabb;
            const CodecRawUint* m_node;
            unsigned int m_index;
        };

        template <typename Query>
        void processLeaf(Query& q, const NodeContext& leaf) const;
    };
}

struct RayQueryTarget {
    virtual void unused0();
    virtual unsigned int processLeaf(unsigned int userData, const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf, hkSimdFloat32& maxFraction);
};

template <typename Storage>
struct WrappedRaycastQuery {
    RayQueryTarget* m_target;
    unsigned int m_flags;
};

struct hkcdTreeQueriesStacks {
    struct Dynamic {};
};

template <typename StackType, int StackSize, int Flags>
struct hkcdTreeQueries {
    template <typename Query>
    struct BaseWrapper {
        Query* m_query;
        unsigned char m_pad[8];
    };

    template <typename Query>
    struct RayCastWrapper : public BaseWrapper<Query> {
        hkcdRay m_ray;
        int m_selectResult;
    };
};

// src: PC_PDB_2019 0x141f38910
template <typename Storage>
template <typename Query>
void hkcdDynamicTree::Tree<Storage>::processLeaf(Query& q, const NodeContext& leaf) const
{
    WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage>* query = q.m_query;
    RayQueryTarget* target = query->m_target;
    hkSimdFloat32 maxFraction;
    maxFraction.m_real = _mm_shuffle_ps(q.m_ray.m_direction.m_quad, q.m_ray.m_direction.m_quad, 0xff);
    query->m_flags |= target->processLeaf(leaf.m_node->m_userData, leaf, maxFraction);
    q.m_ray.m_direction.m_quad = _mm_shuffle_ps(
        q.m_ray.m_direction.m_quad,
        _mm_unpackhi_ps(q.m_ray.m_direction.m_quad, maxFraction.m_real),
        0xc4);
}

template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::processLeaf<
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapper<
        WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > >(
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapper<
        WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >& q,
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf) const;
}   // namespace f4m_141f38910

// @f4 0x141f38970
namespace f4m_141f38970 {
namespace hkcdDynamicTree {

struct DynamicStorage32
{
    struct Node
    {
        hkAabb m_aabb;
        hkUint32 m_parent;
        hkUint32 m_left;
        hkUint32 m_leafData;
    };
};

template <class Storage>
struct Tree
{
    struct NodeContext
    {
        hkAabb m_aabb;
        const typename Storage::Node* m_node;
    };

    template <class Query>
    void processLeaf(Query& query, const NodeContext& context) const;
};

class DefaultTree48Storage
{
public:
    typedef Tree<DynamicStorage32>::NodeContext NodeContext;
};

} // namespace hkcdDynamicTree

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
};

template <class Tree>
struct WrappedRaycastQuery
{
    struct Collector
    {
        virtual ~Collector();
        virtual hkUint32 processLeaf(hkUint32 leafData, const typename Tree::NodeContext& context,
                                    hkSimdFloat32& fraction) = 0;
    };

    Collector* m_collector;
    hkUint32 m_hit;

    void processLeaf(const typename Tree::NodeContext& context, hkcdRay& ray)
    {
        hkSimdFloat32 fraction = ray.m_direction.getComponent<3>();
        m_hit |= m_collector->processLeaf(context.m_node->m_leafData, context, fraction);
        ray.m_direction.setXYZ_W(ray.m_direction, fraction);
    }
};

namespace hkcdTreeQueriesStacks {
struct Dynamic;
}

template <class Stack, int StackSize, int Flags>
struct hkcdTreeQueries
{
    template <class Query>
    struct SphereCastWrapper
    {
        Query& m_query;
        hkcdRay m_ray;
    };
};

// src: PC_PDB_2019 0x141f38970
template <>
template <>
void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::processLeaf(
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SphereCastWrapper<
        WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage>>& query,
    const NodeContext& context) const
{
    query.m_query.processLeaf(context, query.m_ray);
}
}   // namespace f4m_141f38970

// @f4 0x141f38a40
namespace f4m_141f38a40 {
struct Holder_141f38a40 {
    virtual void unk00() = 0;
    virtual uint32_t unk08(uint32_t arg, void* source, __m128* w) = 0;
};

struct Inner_141f38a40 {
    Holder_141f38a40* holder;       
    uint32_t flags;                 
};

struct BSub_141f38a40 {
    uint8_t unk00[0x28];            
    uint32_t value;                 
};

struct BStruct_141f38a40 {
    uint8_t unk00[0x20];            
    BSub_141f38a40* unk20;          
};

struct Outer_141f38a40 {
    Inner_141f38a40* inner;         
    uint8_t unk08[0x18];            
    __m128 vec;                     
};

void FUN_141f38a40(Outer_141f38a40* outer, BStruct_141f38a40* source)
{
    __m128 vec = outer->vec;
    Inner_141f38a40* inner = outer->inner;
    BSub_141f38a40* sub = source->unk20;
    Holder_141f38a40* holder = inner->holder;
    __m128 w = _mm_shuffle_ps(vec, vec, 0xff);
    uint32_t value = sub->value;
    uint32_t result = holder->unk08(value, source, &w);
    inner->flags |= result;
    __m128 reloaded = outer->vec;
    __m128 temp = _mm_unpackhi_ps(reloaded, w);
    outer->vec = _mm_shuffle_ps(reloaded, temp, 0xc4);
}
}   // namespace f4m_141f38a40

// @f4 0x141f38aa0
namespace f4m_141f38aa0 {
// src: PC_PDB_2019 0x141f38aa0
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
    void processLeaf(const typename hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf, hkcdRay& ray, hkSimdFloat32& radius);
    hkcdAabbTreeQueries::RaycastCollector* m_collector;
    unsigned int m_hasHit;
};

template <class S>
void WrappedRaycastQuery<S>::processLeaf(const typename hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf, hkcdRay& ray, hkSimdFloat32& radius)
{
    hkSimdFloat32 fraction;
    fraction.m_real = _mm_shuffle_ps(ray.m_direction.m_quad, ray.m_direction.m_quad, 0xff);
    m_hasHit |= m_collector->processLeaf(leaf.m_node->m_data, leaf.m_aabb, fraction);
    __m128 d = ray.m_direction.m_quad;
    ray.m_direction.m_quad = _mm_shuffle_ps(d, _mm_unpackhi_ps(d, fraction.m_real), 0xc4);
}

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

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SphereCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >::processLeaf<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext&);
}   // namespace f4m_141f38aa0

// @f4 0x141f38b10
namespace f4m_141f38b10 {
struct hkAabb
{
    float min[4];
    float max[4];
};

namespace hkcdDynamicTree
{
    struct CodecRawUint
    {
        char pad[0x28];
        unsigned int m_value;

        unsigned int getLeafData() const { return m_value; }
    };
    struct DynamicStorage32 {};

    template <class S>
    struct Tree
    {
        struct NodeContext
        {
            hkAabb m_aabb;
            const CodecRawUint* m_node;
            unsigned int m_index;
        };

        template <class Q>
        void processLeaf(Q& q, const NodeContext& leaf) const { q.processLeaf(leaf); }
    };

    class DefaultTree48Storage : public Tree<DynamicStorage32>
    {
    public:
        char data[40];
    };
}

namespace hkcdTreeQueriesStacks
{
    template <int N, class T>
    struct Dynamic
    {
        T data[N];
    };
}

class hkCollector
{
public:
    virtual void dummy0();
    virtual int collect(unsigned int index, const hkAabb& aabb);
};

class hkCollectorOwner
{
public:
    hkCollector* collector;
};

template <class Storage>
struct WrappedAabbQuery
{
    hkCollector* collector;

    int processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf)
    {
        return collector->collect(leaf.m_node->getLeafData(), leaf.m_aabb);
    }
};

template <template <int, class> class Stack, int N, int M>
struct hkcdTreeQueries
{
    template <class Q>
    struct BaseWrapper
    {
        Q* m_query;
    };

    template <class Q>
    struct AabbOverlapsWithEarlyExitWrapper : BaseWrapper<Q>
    {
        unsigned int m_continue;
        hkAabb m_aabb;

        void processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf)
        {
            m_continue = m_continue && this->m_query->processLeaf(leaf);
        }
    };

    template <class T, int Dummy>
    struct UnaryTrampoline
    {
        template <class Storage, class S, class Q>
        static void processLeaf(const Storage& tree, S&, Q& query,
                                const typename hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& context);
    };
};

// src: PC_PDB_2019 0x141f38b10
template <template <int, class> class Stack, int N, int M>
template <class T, int Dummy>
template <class Storage, class S, class Q>
void hkcdTreeQueries<Stack, N, M>::UnaryTrampoline<T, Dummy>::processLeaf(const Storage& tree, S&, Q& query,
        const typename hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& context)
{
    tree.processLeaf(query, context);
}

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>, 0>::processLeaf<hkcdDynamicTree::DefaultTree48Storage, hkcdTreeQueriesStacks::Dynamic<64, unsigned int>, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<WrappedAabbQuery<hkcdDynamicTree::DefaultTree48Storage> > >(const hkcdDynamicTree::DefaultTree48Storage&, hkcdTreeQueriesStacks::Dynamic<64, unsigned int>&, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<WrappedAabbQuery<hkcdDynamicTree::DefaultTree48Storage> >&, const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext&);
}   // namespace f4m_141f38b10

// @f4 0x141f38b80
namespace f4m_141f38b80 {
struct Object_141f38b80
{
    virtual void unk00() = 0;
    virtual uint32_t calculate(int value, void* context, __m128& out) = 0;
};

struct Holder_141f38b80
{
    Object_141f38b80* object;            
    uint32_t flags;                      
    uint32_t unk0c;                      
};

struct ValueHolder_141f38b80
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    int32_t value;                       
};

struct Context_141f38b80
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t valueHolderAddress;         
};

struct Wrapper_141f38b80
{
    Holder_141f38b80* holder;            
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    __m128 vec;                          
};

void FUN_141f38b80(void* unused1, void* unused2, Wrapper_141f38b80* wrapper, Context_141f38b80* context)
{
    Holder_141f38b80* holder = wrapper->holder;
    __m128 original = wrapper->vec;
    uint64_t valueHolderAddress = context->valueHolderAddress;
    Object_141f38b80* object = holder->object;

    __m128 out = _mm_shuffle_ps(original, original, 0xff);
    int value = ((ValueHolder_141f38b80*)valueHolderAddress)->value;
    uint32_t result = object->calculate(value, context, out);
    holder->flags |= result;

    __m128 fresh = wrapper->vec;
    __m128 mixed = _mm_unpackhi_ps(fresh, out);
    fresh = _mm_shuffle_ps(fresh, mixed, 0xc4);
    wrapper->vec = fresh;
}
}   // namespace f4m_141f38b80

// @f4 0x141f38be0
namespace f4m_141f38be0 {
struct Object_141f38be0
{
    virtual void unk00() = 0;
    virtual uint32_t unk08(int value, void* context, __m128& out) = 0;
};

struct Holder_141f38be0
{
    Object_141f38be0* object;            
    uint32_t flags;                      
    uint32_t unk0c;                      
};

struct ValueHolder_141f38be0
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    int32_t value;                       
};

struct Context_141f38be0
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t valueHolderAddress;         
};

struct Wrapper_141f38be0
{
    Holder_141f38be0* holder;            
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    __m128 vec;                          
};

void FUN_141f38be0(void* unused1, void* unused2, Wrapper_141f38be0* wrapper, Context_141f38be0* context)
{
    Holder_141f38be0* holder = wrapper->holder;
    __m128 original = wrapper->vec;
    uint64_t valueHolderAddress = context->valueHolderAddress;
    Object_141f38be0* object = holder->object;

    __m128 out = _mm_shuffle_ps(original, original, 0xff);
    int value = ((ValueHolder_141f38be0*)valueHolderAddress)->value;
    uint32_t result = object->unk08(value, context, out);
    holder->flags |= result;

    __m128 fresh = wrapper->vec;
    __m128 mixed = _mm_unpackhi_ps(fresh, out);
    fresh = _mm_shuffle_ps(fresh, mixed, 0xc4);
    wrapper->vec = fresh;
}
}   // namespace f4m_141f38be0

// @f4 0x141f38c40
namespace f4m_141f38c40 {
struct InnerContext {
    uint8_t unknown000[0x28];
    uint32_t unknown028;
};

struct Context {
    uint8_t unknown000[0x20];
    InnerContext* unknown020;
};

struct Target {
    virtual void unknown000();
    virtual void unknown008(uint32_t firstValue, Context* context, uint32_t secondValue, Context* source);
};

struct Holder {
    Target* unknown000;
};

struct Wrapper {
    Holder* unknown000;
};

void FUN_141f38c40(Wrapper* wrapper, Context* context, Context* source)
{
    Holder* holder = wrapper->unknown000;
    InnerContext* inner = context->unknown020;
    Target* target = holder->unknown000;
    InnerContext* sourceInner = source->unknown020;
    uint32_t firstValue = inner->unknown028;
    target->unknown008(firstValue, context, sourceInner->unknown028, source);
}
}   // namespace f4m_141f38c40

// @f4 0x141f38ff0
namespace f4m_141f38ff0 {
namespace hkcdDynamicTree { class DefaultTree48Storage; }
namespace hkcdAabbTreeQueries { class RaycastCollector; }
namespace hkcdTreeQueriesStacks { struct Dynamic; }

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;

    void setEndPoints(const hkVector4f& start, const hkVector4f& end, const hkSimdFloat32& fraction)
    {
        hkVector4f direction;
        direction.setSub(end, start);
        direction.setXYZ_W(direction, fraction);
        direction.zeroIfTrue(direction.equalZero());
        hkVector4f inverse;
        inverse.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(direction);
        inverse.setInt24W(direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
        m_origin = start;
        m_direction = direction;
        m_invDirection = inverse;
    }
};

template <class Tree>
struct WrappedRaycastQuery
{
    hkcdAabbTreeQueries::RaycastCollector* m_collector;
    unsigned int m_hasHit;
};

template <class Stack, int Capacity, int Flags>
class hkcdTreeQueries
{
public:
    template <class Tree, class Query>
    static hkSimdFloat32 rayCast(const Tree&, const hkcdRay&, Query&);
    template <class Tree, class Query>
    static hkSimdFloat32 rayCast(const Tree& tree, const hkVector4f& from, const hkVector4f& to,
                                 Query& query, const hkSimdFloat32& fraction);
};

// src: PC_PDB_2019 0x141f38ff0
template <class Stack, int Capacity, int Flags>
template <class Tree, class Query>
hkSimdFloat32 hkcdTreeQueries<Stack, Capacity, Flags>::rayCast(const Tree& tree, const hkVector4f& from,
                                                               const hkVector4f& to, Query& query,
                                                               const hkSimdFloat32& fraction)
{
    hkcdRay ray;
    ray.setEndPoints(from, to, fraction);
    return rayCast(tree, ray, query);
}
template hkSimdFloat32 hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::rayCast<
    hkcdDynamicTree::DefaultTree48Storage, WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >(
    const hkcdDynamicTree::DefaultTree48Storage&, const hkVector4f&, const hkVector4f&,
    WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage>&, const hkSimdFloat32&);
}   // namespace f4m_141f38ff0
