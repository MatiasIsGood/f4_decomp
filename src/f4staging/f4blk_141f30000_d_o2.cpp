// src/f4staging/f4blk_141f30000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f3d080
namespace f4m_141f3d080 {
struct hkMemoryAllocator_141f3d080 {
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
void __fastcall FUN_141f3d1f0(bool flag, void* treeA, void* treeB, void* stack, void* cb, void* a5, void* a6);
}

struct Elem_141f3d080 {
    uint8_t raw[96];
};

struct hkLifoAllocator_141f3d080 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141f3d080 {
    Elem_141f3d080* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141f3d080* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141f3d080(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141f3d080* lifo = static_cast<hkLifoAllocator_141f3d080*>(TlsGetValue(DAT_145b02960));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141f3d080))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141f3d080* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141f3d080*>(cur);
        } else {
            mem = static_cast<Elem_141f3d080*>(FUN_141506f20(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141f3d080() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141f3d080* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141f3d080))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141f3d080* lifo = static_cast<hkLifoAllocator_141f3d080*>(TlsGetValue(DAT_145b02960));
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
            reinterpret_cast<hkMemoryAllocator_141f3d080*>(DAT_14382a4d0)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141f3d080)));
        }
    }
};

// Allocates a LIFO-backed traversal stack and invokes the binary dynamic tree query helper.
// src: PC_PDB_2019 0x141f3d080
void hkcdDynamicTree_binary_141f3d080(bool flag, void* treeA, void* treeB, void* cb, void* a5, void* a6) {
    hkLocalArray_141f3d080 stack(0x40);
    FUN_141f3d1f0(flag, treeA, treeB, &stack, cb, a5, a6);
}
}   // namespace f4m_141f3d080

// @f4 0x141f3df10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f3df10 {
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
int FUN_141f3df10(RayCastQ& q, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext* children)
{
    hkSimdReal fraction0 = q.m_ray.m_direction.getComponent<3>();
    hkSimdReal fraction1 = fraction0;
    int ret = (hkcdIntersectRayAabb(q.m_ray, children[0].m_aabb, &fraction0) ? 1 : 0) | (hkcdIntersectRayAabb(q.m_ray, children[1].m_aabb, &fraction1) ? 2 : 0);
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace f4m_141f3df10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
