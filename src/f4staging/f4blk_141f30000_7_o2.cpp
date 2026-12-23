// src/f4staging/f4blk_141f30000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>

// @f4 0x141f37200
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f37200 {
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
int FUN_141f37200(RayCastQ& q, const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext* children)
{
    hkSimdReal fraction0 = q.m_ray.m_direction.getComponent<3>();
    hkSimdReal fraction1 = fraction0;
    int ret = (hkcdIntersectRayAabb(q.m_ray, children[0].m_aabb, &fraction0) ? 1 : 0) | (hkcdIntersectRayAabb(q.m_ray, children[1].m_aabb, &fraction1) ? 2 : 0);
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace f4m_141f37200
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f377d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f377d0 {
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
int FUN_141f377d0(RayCastQ& q, const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext* children)
{
    hkSimdReal fraction0 = q.m_ray.m_direction.getComponent<3>();
    hkSimdReal fraction1 = fraction0;
    int ret = (hkcdIntersectRayAabb(q.m_ray, children[0].m_aabb, &fraction0) ? 1 : 0) | (hkcdIntersectRayAabb(q.m_ray, children[1].m_aabb, &fraction1) ? 2 : 0);
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace f4m_141f377d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f37900
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f37900 {
// src: PC_PDB_2019 0x141f37900
// hkcdTreeQueries<Dynamic,64,0>::SphereCastWrapper<WrappedRaycastQuery<DefaultTree48Storage>>::processChildren: the ray cast
// against both child AABBs expanded by the sphere radius (bit i of the result: child i hit; when both are hit,
// remember which one is nearer), reached through IfProcessChildren<...>::Member::call (forced inline).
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
        __forceinline int processChildren(const NODE_CONTEXT* children)
        {
            const hkSimdReal earlyOut = m_ray.getFraction();
            hkAabb aabbs[2];
            aabbs[0] = children[0].m_aabb;
            aabbs[1] = children[1].m_aabb;
            aabbs[0].m_min.sub(m_radius);
            aabbs[0].m_max.add(m_radius);
            aabbs[1].m_min.sub(m_radius);
            aabbs[1].m_max.add(m_radius);
            hkSimdReal entry0, entry1;
            hkVector4 tMax0, tMax1;
            hkcdRayAabbEntryStandIn(m_ray, aabbs[0], entry0, tMax0);
            hkcdRayAabbEntryStandIn(m_ray, aabbs[1], entry1, tMax1);
            hkSimdReal ex[2];
            ex[1].setMin(tMax1.horizontalMin<3>(), earlyOut);
            ex[0].setMin(tMax0.horizontalMin<3>(), earlyOut);
            const bool hit0 = entry0.isLessEqual(ex[0]);
            const bool hit1 = entry1.isLessEqual(ex[1]);
            const int result = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
            if (result == 3)
            {
                m_selectResult = (bool)entry1.isLess(entry0);
            }
            return result;
        }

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
int hkcdDynamicQueries64::IfProcessChildren<SphereCastW, hkcdDynamicTree::DefaultTree48Storage>::Member::call<NodeContextT>(SphereCastW& q, const NodeContextT* c)
{
    return q.processChildren<hkcdDynamicTree::DefaultTree48Storage>(c);
}
}   // namespace f4m_141f37900
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f37f80
namespace f4m_141f37f80 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141f37f80)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_141f37f80 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* FUN_141506f20(StackAlloc_141f37f80* self, int size);

void* FUN_141f37f80(int n, const char*) {
    StackAlloc_141f37f80* s = reinterpret_cast<StackAlloc_141f37f80*>(TlsGetValue(DAT_145b02960));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return FUN_141506f20(s, sz);
}
}   // namespace f4m_141f37f80

// @f4 0x141f37fd0
namespace f4m_141f37fd0 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141f37fd0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_141f37fd0 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void FUN_141507190(StackAlloc_141f37fd0* self, void* ptr, int size);

void FUN_141f37fd0(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc_141f37fd0* s = reinterpret_cast<StackAlloc_141f37fd0*>(TlsGetValue(DAT_145b02960));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    FUN_141507190(s, ptr, aligned);
}
}   // namespace f4m_141f37fd0
