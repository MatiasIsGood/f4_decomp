// src/f4staging/f4blk_141540000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141549550
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141549550 {
// src: PC_PDB_2019 0x141549550
// hkcdTreeQueries<Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0>>
// ::processChildren, reached through IfProcessChildren<...>::call / ::Member::call (all forced inline).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

struct hknpStaticCompoundShapeInternals;

// Private stand-in: a bit field whose word storage pointer sits at +0x20.
struct hknpInstanceFilterStandIn
{
    __forceinline int get(int index) const
    {
        return (m_words[index / 32] >> (index % 32)) & 1;
    }

    hkUint8 m_pad0[0x20];
    hkUint32* m_words;
};
template <typename T>
struct hknpCompoundShapeInternals
{
    // Private stand-in: only the collector pointer (+0x48) is read here.
    // Private stand-in: the optional instance filter (+0x08) and the collector pointer (+0x48) are read here.
    template <int N>
    struct ShapeCast
    {
        hkUint8 m_pad0[0x8];
        const hknpInstanceFilterStandIn* m_instanceFilter;
        hkUint8 m_pad10[0x38];
        hknpCollisionQueryCollector* m_collector;
    };
};

// Private stand-in: the ray-vs-AABB slab test of the AABB cast (entry clamped at 0, exit at the early-out fraction).
__forceinline bool hkcdIntersectRayAabbStandIn(const hkcdRay& ray, const hkAabb& aabb, const hkSimdReal& earlyOutHitFraction,
    hkSimdReal& entryOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    hkVector4 tMax; tMax.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
    hkSimdReal exit; exit.setMin(tMax.horizontalMin<3>(), earlyOutHitFraction);
    return entryOut.isLessEqual(exit);
}

// Private stand-in: a null filter enables every instance.
template <typename Q, typename NC>
__forceinline hkBool32 hknpIsInstanceEnabledStandIn(const Q& q, const NC& c)
{
    return !q.m_instanceFilter || q.m_instanceFilter->get(c.m_instanceId);
}

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis6;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
    };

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
            int m_instanceId;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };
};

struct hkcdStaticMeshTreeBase
{
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
    };
};

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
{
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
    struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children) const
        {
            const NODE_CONTEXT& c0 = children[0];
            const NODE_CONTEXT& c1 = children[1];
            hkAabb aabbs[2];
            aabbs[0].m_min.setSub(c0.m_aabb.m_min, m_halfExtent);
            aabbs[0].m_max.setAdd(c0.m_aabb.m_max, m_halfExtent);
            aabbs[1].m_min.setSub(c1.m_aabb.m_min, m_halfExtent);
            aabbs[1].m_max.setAdd(c1.m_aabb.m_max, m_halfExtent);

            hkSimdReal entry0, entry1;
            const int hit0 = hkcdIntersectRayAabbStandIn(m_ray, aabbs[0], this->m_query->m_collector->m_earlyOutHitFraction, entry0) ? (hknpIsInstanceEnabledStandIn(*this->m_query, c0) ? 1 : 0) : 0;
            const int hit1 = hkcdIntersectRayAabbStandIn(m_ray, aabbs[1], this->m_query->m_collector->m_earlyOutHitFraction, entry1) ? (hknpIsInstanceEnabledStandIn(*this->m_query, c1) ? 2 : 0) : 0;
            const int result = hit0 | hit1;
            if (result == 3)
            {
                m_selectResult = (bool)entry1.isLess(entry0);
            }
            return result;
        }

        hkcdRay m_ray;
        hkVector4 m_halfExtent;
        mutable int m_selectResult;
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
typedef hkcdDynamicQueries64::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<1>> AabbCastWrapperFiltered;

template <>
template <>
template <>
int hkcdDynamicQueries64::IfProcessChildren<AabbCastWrapperFiltered, hknpStaticCompoundShapeTree>::Member::call<hknpStaticCompoundShapeTree::NodeContext>(
    AabbCastWrapperFiltered& q, const hknpStaticCompoundShapeTree::NodeContext* c)
{
    return q.processChildren<hknpStaticCompoundShapeTree>(c);
}
}   // namespace f4m_141549550
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141549730
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141549730 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> >,hknpStaticCompoundShapeTree>::Member::call<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext> (0x141549730, 328 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ??$call@UNodeContext@?$Tree@VDynamicStorage6@hkcdStaticTree@@@hkcdStaticTree@@@Member@?$IfProcessChildren@U?$AabbCastWrapperExternal@U?$ShapeCast@$0A@@?$hknpCompoundShapeInternals@VhknpStaticCompoundShapeInternals@@@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@UhknpStaticCompoundShapeTree@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@SAHAEAU?$AabbCastWrapperExternal@U?$ShapeCast@$0A@@?$hknpCompoundShapeInternals@VhknpStaticCompoundShapeInternals@@@@@2@PEBUNodeContext@?$Tree@VDynamicStorage6@hkcdStaticTree@@@hkcdStaticTree@@@Z
// signature:  public: static int __cdecl hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<struct hknpCompoundShapeInternals<class hknpStaticCompoundShapeInternals>::ShapeCast<0> >,struct hknpStaticCompoundShapeTree>::Member::call<struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage6>::NodeContext>(struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<struct hknpCompoundShapeInternals<class hknpStaticCompoundShapeInternals>::ShapeCast<0> > &,struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage6>::NodeContext const *)
// params:     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> > & q, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const * children
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    processChildren
// lines:      1 statement groups from the dev PDB line table (1.10.155 rva 0x1549720, relocations only)
//   +0x00..+0x147 hkcdtreequeriesinternals.inl:133  88 ins  INLINED from hkcdtreequeriesinternals.inl
//   statement order: 133
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: DAT_14382a4d0). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator DAT_14382a4d0
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hknpStaticCompoundShape.obj  (module hknpStaticCompoundShape.obj, compiler 17.0.61219.0, build_diff relocations only, tier high)
// source:     Havok/Physics/Physics/Collide/Shape/Composite/Compound/Static/hknpStaticCompoundShape.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_PHYSICS_BUILD HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_DISABLE_OLD_VECTOR4_INTERFACE _UNICODE UNICODE
// class hdr:  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133
// types:      51 defined here, 8 forward-declared, 3 enums
// enums:      hknpCollisionDispatchType::Enum, hknpShape::FlagsEnum, hknpShapeTagCodec::Type (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries;
template<class T0> class hknpSparseCompactMap;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkSignal1;
template<class T0, class T1, int V2> class hkPtrAndInt;
namespace hkcdStaticTree {
    template<class T0> struct DynamicStorage;
}
namespace hkcdStaticTree {
    template<class T0> class Tree;
}
template<class T0> struct hknpCompoundShapeInternals;
template<class T0> struct hkFreeListArrayElement;
class hkRefCountedProperties;
struct hkSignal;
struct hkSignal0;
struct hkSlot;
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
class hknpBody;
struct hknpCollisionDispatchType;
class hknpCollisionFilter;
struct hknpCollisionQuery;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpCompositeShape;
class hknpCompoundShape;
struct hknpCompoundShapeInternalsKeyMask;
struct hknpCompoundShapeKeyMask;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeCastQuery;
struct hknpShapeInstance;
struct hknpShapeInstanceIdDiscriminant;
struct hknpShapeKeyMask;
struct hknpShapeKeyPath;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpStaticCompoundShape;
struct hknpStaticCompoundShapeData;
class hknpStaticCompoundShapeInternals;
struct hknpStaticCompoundShapeTree;
class hknpTriangleShape;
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
// Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesstacks.inl:14  (size 0x1)
struct hkcdTreeQueriesStacks
{
    template<int V0, class T1> struct Dynamic;   // member template (instances are only named here)
};
// havok/source/common/base/container/freelistarray/hkfreelistarray.h:63  (size 0x18)
template<> struct hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8,hknpShapeInstance>
{
    hkArray<hkFreeListArrayElement<hknpShapeInstance>,hkContainerHeapAllocator> m_elements;   // 0x0
    int m_firstFree;   // 0x10
};
// havok/source/physics/physics/collide/shape/hknpshapetype.h:62  (size 0x1)
struct hknpCollisionDispatchType
{
    enum Enum {};   // enumerators are not in the PDB facts
};
// havok/source/physics/physics/collide/shape/hknpshape.h:45  (size 0x30)
class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum {};   // enumerators are not in the PDB facts
    hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;   // 0x10
    unsigned char m_numShapeKeyBits;   // 0x12
    hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;   // 0x13
    float m_convexRadius;   // 0x14
    unsigned __int64 m_userData;   // 0x18
    hkRefCountedProperties* m_properties;   // 0x20
    unsigned char pad_0028[0x8];
};
// havok/source/physics/physics/collide/shape/composite/hknpsparsecompactmap.h:32  (size 0x28)
template<> class hknpSparseCompactMap<unsigned short>
{
public:
    unsigned int m_secondaryKeyMask;   // 0x0
    unsigned int m_sencondaryKeyBits;   // 0x4
    hkArray<unsigned short,hkContainerHeapAllocator> m_primaryKeyToIndex;   // 0x8
    hkArray<unsigned short,hkContainerHeapAllocator> m_valueAndSecondaryKeys;   // 0x18
};
// havok/source/physics/physics/collide/shape/composite/hknpcompositeshape.h:20  (size 0x60)
class hknpCompositeShape : public hknpShape
{
public:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;   // 0x30
    unsigned int m_shapeTagCodecInfo;   // 0x58
};
// havok/source/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h:17  (size 0x80)
struct hknpShapeInstance
{
    hkTransformf m_transform;   // 0x0
    hkVector4f m_scale;   // 0x40
    hkRefPtr<hknpShape const > m_shape;   // 0x50
    unsigned short m_shapeTag;   // 0x58
    unsigned short m_destructionTag;   // 0x5a
    unsigned char m_padding[30];   // 0x5c
};
// havok/source/common/base/types/hkptrandint.h:14  (size 0x8)
template<> class hkPtrAndInt<hkSlot,unsigned int,3>
{
public:
    unsigned __int64 m_ptrAndInt;   // 0x0
};
// havok/source/common/base/types/hksignalslots.h:37  (size 0x18)
struct hkSlot
{
    virtual ~hkSlot();   // the vptr at 0 (declared only)
    hkPtrAndInt<hkSlot,unsigned int,3> m_next;   // 0x8
    void* m_object;   // 0x10
};
// havok/source/common/base/types/hksignalslots.h:63  (size 0x8)
struct hkSignal
{
    hkPtrAndInt<hkSlot,unsigned int,3> m_slots;   // 0x0
};
// havok/source/common/base/types/hksignalslots.hxx:10  (size 0x8)
struct hkSignal0 : public hkSignal
{
};
// havok/source/common/base/types/hksignalslots.hxx:10  (size 0x8)
template<> struct hkSignal1<unsigned char> : public hkSignal
{
};
// havok/source/physics/physics/collide/shape/hknpshapesignals.h:17  (size 0x10)
class hknpShapeSignals
{
public:
    struct ShapeDestroyedSignal;
    struct ShapeMutatedSignal;
    // havok/source/physics/physics/collide/shape/hknpshapesignals.h:39  (size 0x8)
    struct ShapeMutatedSignal : public hkSignal1<unsigned char>
    {
    };
    // havok/source/physics/physics/collide/shape/hknpshapesignals.h:40  (size 0x8)
    struct ShapeDestroyedSignal : public hkSignal0
    {
    };
    hknpShapeSignals::ShapeMutatedSignal m_shapeMutated;   // 0x0
    hknpShapeSignals::ShapeDestroyedSignal m_shapeDestroyed;   // 0x8
};
// havok/source/physics/physics/collide/shape/composite/compound/hknpcompoundshape.h:65  (size 0xc0)
class hknpCompoundShape : public hknpCompositeShape
{
public:
    hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8,hknpShapeInstance> m_instances;   // 0x60
    hkAabb m_aabb;   // 0x80
    hkBool m_isMutable;   // 0xa0
    hknpShapeSignals m_mutationSignals;   // 0xa8
};
// havok/source/physics/physics/collide/shape/composite/compound/static/hknpstaticcompoundshape.h:22  (size 0xd0)
class hknpStaticCompoundShape : public hknpCompoundShape
{
public:
    hknpStaticCompoundShapeData* m_boundingVolumeData;   // 0xc0
};
// Havok/physics/internal/collide/shape/composite/compound/static/hknpstaticcompoundshapeinternals.h:18  (size 0xd0)
class hknpStaticCompoundShapeInternals : public hknpStaticCompoundShape
{
public:
};
// Havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h:338  (size 0xd0)
template<> struct hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals> : public hknpStaticCompoundShapeInternals
{
    // generic: one definition for 1 instance(s) here (hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::Accessor<0>)
    // Havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h:488  (size 0x10)
    template<int V0> struct Accessor
    {
        const hknpStaticCompoundShape* m_targetShape;   // 0x0
        const hknpCompoundShapeInternalsKeyMask* m_mask;   // 0x8
    };
    // generic: one definition for 1 instance(s) here (hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0>)
    // Havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h:814  (size 0x58)
    template<int V0> struct ShapeCast : public hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::Accessor<0>
    {
        hknpCollisionQueryContext* m_queryContext;   // 0x10
        const hknpShapeCastQuery* m_query;   // 0x18
        const hknpShapeQueryInfo* m_queryShapeInfo;   // 0x20
        const hknpQueryFilterData* m_targetShapeFilterData;   // 0x28
        const hknpShapeQueryInfo* m_targetShapeInfo;   // 0x30
        const hknpShapeTagCodec* m_targetShapeTagCodec;   // 0x38
        bool m_queryAndTargetSwapped;   // 0x40
        hknpCollisionQueryCollector* m_collector;   // 0x48
        hknpCollisionQueryCollector* m_startCollector;   // 0x50
    };
};
// Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.h:68  (size 0x1)
template<> struct hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>
{
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> >,hknpStaticCompoundShapeTree>)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:121  (size 0x1)
    template<class T0, class T1> struct IfProcessChildren
    {
        struct Member;
        // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133  (size 0x1)
        struct Member
        {
            // the target is a member template instance: static int call<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>(T0 & q, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const * children)
            template<class N> static int call(T0 & q, N const * children);
        };
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:485  (size 0x8)
    template<class T0> struct BaseWrapper
    {
        T0& m_query;   // 0x0
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:1108  (size 0x60)
    template<class T0> struct AabbCastWrapperExternal : public hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<T0 >
    {
        hkcdRay m_ray;   // 0x10
        hkVector4f m_halfExtent;   // 0x40
        int m_selectResult;   // 0x50
    };
};
// havok/source/common/base/types/properties/hkrefcountedproperties.h:19  (size 0x10)
class hkRefCountedProperties
{
public:
    struct Entry;
    hkArray<hkRefCountedProperties::Entry,hkContainerHeapAllocator> m_entries;   // 0x0
};
// havok/source/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h:142  (size 0x1)
struct hknpShapeInstanceIdDiscriminant
{
};
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:300  (size 0x30)
    class DefaultTreeStorage6 : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
    {
    public:
    };
}
// Havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h:27  (size 0x30)
struct hknpStaticCompoundShapeTree : public hkcdStaticTree::DefaultTreeStorage6
{
};
// Havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h:53  (size 0x40)
struct hknpStaticCompoundShapeData : public hkReferencedObject
{
    hknpStaticCompoundShapeTree m_aabbTree;   // 0x10
};
// havok/source/physics/physics/collide/shape/hknpshapekeymask.h:16  (size 0x8)
struct hknpShapeKeyMask : public hkBaseObject
{
};
// havok/source/physics/physics/collide/shape/composite/compound/hknpcompoundshape.h:203  (size 0x8)
struct hknpCompoundShapeKeyMask : public hknpShapeKeyMask
{
};
// Havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h:218  (size 0x30)
struct hknpCompoundShapeInternalsKeyMask : public hknpCompoundShapeKeyMask
{
    const hknpCompoundShape* m_shape;   // 0x8
    hkArray<hknpShapeKeyMask *,hkContainerHeapAllocator> m_instanceMasks;   // 0x10
    hkArray<unsigned int,hkContainerHeapAllocator> m_filter;   // 0x20
};
// havok/source/physics/physics/collide/query/hknpcollisionquery.h:65  (size 0x28)
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;   // 0x0
    const hknpShapeTagCodec* m_shapeTagCodec;   // 0x8
    hknpTriangleShape* m_queryTriangle;   // 0x10
    hknpTriangleShape* m_targetTriangle;   // 0x18
    unsigned int m_externallyAllocatedTriangles;   // 0x20
};
// havok/source/physics/physics/dynamics/material/hknpmaterialid.h:18  (size 0x2)
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
    hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/physics/hknptypes.h:397  (size 0x10)
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;   // 0x0
    hkPadSpu<unsigned int> m_collisionFilterInfo;   // 0x4
    hkPadSpu<unsigned __int64> m_userData;   // 0x8
};
// havok/source/physics/physics/collide/query/hknpcollisionquery.h:160  (size 0x20)
struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter *> m_filter;   // 0x0
    hknpQueryFilterData m_filterData;   // 0x8
    unsigned char m_levelOfDetail;   // 0x18
};
// havok/source/physics/physics/collide/query/hknpcollisionquery.h:213  (size 0x80)
struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<hknpShape const *> m_shape;   // 0x20
    hkcdRay m_ray;   // 0x30
    hkPadSpu<float> m_accuracy;   // 0x60
    hkPadSpu<float> m_startTolerance;   // 0x64
    hkPadSpu<float> m_hitTolerance;   // 0x68
    hkPadSpu<hknpBody const *> m_body;   // 0x70
};
// havok/source/physics/physics/hknptypes.h:138  (size 0x8)
struct hknpShapeKeyPath
{
    unsigned int m_key;   // 0x0
    int m_size;   // 0x4
};
// havok/source/physics/physics/collide/query/hknpcollisionquery.h:111  (size 0x60)
struct hknpShapeQueryInfo
{
    hkPadSpu<hknpBody const *> m_body;   // 0x0
    hkPadSpu<hknpShape const *> m_rootShape;   // 0x8
    hkPadSpu<hknpShape const *> m_parentShape;   // 0x10
    hknpShapeKeyPath m_shapeKeyPath;   // 0x18
    hkPadSpu<hkTransformf const *> m_shapeToWorld;   // 0x20
    hkPadSpu<hknpShapeKeyMask const *> m_shapeKeyMask;   // 0x28
    hkPadSpu<float> m_shapeConvexRadius;   // 0x30
    hkPadSpu<unsigned int> m_shapeIsScaled;   // 0x34
    hkPadSpu<unsigned int> m_shapeScaleMode;   // 0x38
    hkVector4f m_shapeScale;   // 0x40
    hkVector4f m_shapeScaleOffset;   // 0x50
};
// havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h:24  (size 0x18)
class hknpShapeTagCodec : public hkReferencedObject
{
public:
    enum Type {};   // enumerators are not in the PDB facts
    hkEnum<hknpShapeTagCodec::Type,unsigned char> m_type;   // 0x10
};
// havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h:17  (size 0x20)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    int m_hints;   // 0x8
    hkSimdFloat32 m_earlyOutThreshold;   // 0x10
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> >,hknpStaticCompoundShapeTree>::Member hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> >,hknpStaticCompoundShapeTree> hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0> hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 1 ? 1 : -1];
typedef hkcdTreeQueriesStacks hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 1 ? 1 : -1];
typedef hknpStaticCompoundShapeInternals hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 208 ? 1 : -1];
typedef hknpStaticCompoundShape hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 208 ? 1 : -1];
typedef char hkl_off5_m_boundingVolumeData[offsetof(hkl_t5, m_boundingVolumeData) == 192 ? 1 : -1];
typedef hknpCompoundShape hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 192 ? 1 : -1];
typedef char hkl_off6_m_instances[offsetof(hkl_t6, m_instances) == 96 ? 1 : -1];
typedef char hkl_off6_m_aabb[offsetof(hkl_t6, m_aabb) == 128 ? 1 : -1];
typedef char hkl_off6_m_isMutable[offsetof(hkl_t6, m_isMutable) == 160 ? 1 : -1];
typedef char hkl_off6_m_mutationSignals[offsetof(hkl_t6, m_mutationSignals) == 168 ? 1 : -1];
typedef hknpCompositeShape hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 96 ? 1 : -1];
typedef char hkl_off7_m_edgeWeldingMap[offsetof(hkl_t7, m_edgeWeldingMap) == 48 ? 1 : -1];
typedef char hkl_off7_m_shapeTagCodecInfo[offsetof(hkl_t7, m_shapeTagCodecInfo) == 88 ? 1 : -1];
typedef hknpShape hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 48 ? 1 : -1];
typedef char hkl_off8_m_flags[offsetof(hkl_t8, m_flags) == 16 ? 1 : -1];
typedef char hkl_off8_m_numShapeKeyBits[offsetof(hkl_t8, m_numShapeKeyBits) == 18 ? 1 : -1];
typedef char hkl_off8_m_dispatchType[offsetof(hkl_t8, m_dispatchType) == 19 ? 1 : -1];
typedef char hkl_off8_m_convexRadius[offsetof(hkl_t8, m_convexRadius) == 20 ? 1 : -1];
typedef char hkl_off8_m_userData[offsetof(hkl_t8, m_userData) == 24 ? 1 : -1];
typedef char hkl_off8_m_properties[offsetof(hkl_t8, m_properties) == 32 ? 1 : -1];
typedef hknpCollisionDispatchType hkl_t9;
typedef char hkl_size9[sizeof(hkl_t9) == 1 ? 1 : -1];
typedef hkRefCountedProperties hkl_t10;
typedef char hkl_size10[sizeof(hkl_t10) == 16 ? 1 : -1];
typedef char hkl_off10_m_entries[offsetof(hkl_t10, m_entries) == 0 ? 1 : -1];
typedef hknpSparseCompactMap<unsigned short> hkl_t11;
typedef char hkl_size11[sizeof(hkl_t11) == 40 ? 1 : -1];
typedef char hkl_off11_m_secondaryKeyMask[offsetof(hkl_t11, m_secondaryKeyMask) == 0 ? 1 : -1];
typedef char hkl_off11_m_sencondaryKeyBits[offsetof(hkl_t11, m_sencondaryKeyBits) == 4 ? 1 : -1];
typedef char hkl_off11_m_primaryKeyToIndex[offsetof(hkl_t11, m_primaryKeyToIndex) == 8 ? 1 : -1];
typedef char hkl_off11_m_valueAndSecondaryKeys[offsetof(hkl_t11, m_valueAndSecondaryKeys) == 24 ? 1 : -1];
typedef hknpShapeInstance hkl_t12;
typedef char hkl_size12[sizeof(hkl_t12) == 128 ? 1 : -1];
typedef char hkl_off12_m_transform[offsetof(hkl_t12, m_transform) == 0 ? 1 : -1];
typedef char hkl_off12_m_scale[offsetof(hkl_t12, m_scale) == 64 ? 1 : -1];
typedef char hkl_off12_m_shape[offsetof(hkl_t12, m_shape) == 80 ? 1 : -1];
typedef char hkl_off12_m_shapeTag[offsetof(hkl_t12, m_shapeTag) == 88 ? 1 : -1];
typedef char hkl_off12_m_destructionTag[offsetof(hkl_t12, m_destructionTag) == 90 ? 1 : -1];
typedef char hkl_off12_m_padding[offsetof(hkl_t12, m_padding) == 92 ? 1 : -1];
typedef hknpShapeInstanceIdDiscriminant hkl_t13;
typedef char hkl_size13[sizeof(hkl_t13) == 1 ? 1 : -1];
typedef hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8,hknpShapeInstance> hkl_t14;
typedef char hkl_size14[sizeof(hkl_t14) == 24 ? 1 : -1];
typedef char hkl_off14_m_elements[offsetof(hkl_t14, m_elements) == 0 ? 1 : -1];
typedef char hkl_off14_m_firstFree[offsetof(hkl_t14, m_firstFree) == 16 ? 1 : -1];
typedef hknpShapeSignals hkl_t15;
typedef char hkl_size15[sizeof(hkl_t15) == 16 ? 1 : -1];
typedef char hkl_off15_m_shapeMutated[offsetof(hkl_t15, m_shapeMutated) == 0 ? 1 : -1];
typedef char hkl_off15_m_shapeDestroyed[offsetof(hkl_t15, m_shapeDestroyed) == 8 ? 1 : -1];
typedef hknpShapeSignals::ShapeMutatedSignal hkl_t16;
typedef char hkl_size16[sizeof(hkl_t16) == 8 ? 1 : -1];
typedef hkSignal1<unsigned char> hkl_t17;
typedef char hkl_size17[sizeof(hkl_t17) == 8 ? 1 : -1];
typedef hkSignal hkl_t18;
typedef char hkl_size18[sizeof(hkl_t18) == 8 ? 1 : -1];
typedef char hkl_off18_m_slots[offsetof(hkl_t18, m_slots) == 0 ? 1 : -1];
typedef hkSlot hkl_t19;
typedef char hkl_size19[sizeof(hkl_t19) == 24 ? 1 : -1];
typedef char hkl_off19_m_next[offsetof(hkl_t19, m_next) == 8 ? 1 : -1];
typedef char hkl_off19_m_object[offsetof(hkl_t19, m_object) == 16 ? 1 : -1];
typedef hkPtrAndInt<hkSlot,unsigned int,3> hkl_t20;
typedef char hkl_size20[sizeof(hkl_t20) == 8 ? 1 : -1];
typedef char hkl_off20_m_ptrAndInt[offsetof(hkl_t20, m_ptrAndInt) == 0 ? 1 : -1];
typedef hknpShapeSignals::ShapeDestroyedSignal hkl_t21;
typedef char hkl_size21[sizeof(hkl_t21) == 8 ? 1 : -1];
typedef hkSignal0 hkl_t22;
typedef char hkl_size22[sizeof(hkl_t22) == 8 ? 1 : -1];
typedef hknpStaticCompoundShapeData hkl_t23;
typedef char hkl_size23[sizeof(hkl_t23) == 64 ? 1 : -1];
typedef char hkl_off23_m_aabbTree[offsetof(hkl_t23, m_aabbTree) == 16 ? 1 : -1];
typedef hknpStaticCompoundShapeTree hkl_t24;
typedef char hkl_size24[sizeof(hkl_t24) == 48 ? 1 : -1];
typedef hkcdStaticTree::DefaultTreeStorage6 hkl_t25;
typedef char hkl_size25[sizeof(hkl_t25) == 48 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage6 hkl_t26;
typedef char hkl_size26[sizeof(hkl_t26) == 16 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis6 hkl_t27;
typedef char hkl_size27[sizeof(hkl_t27) == 6 ? 1 : -1];
typedef char hkl_off27_m_hiData[offsetof(hkl_t27, m_hiData) == 3 ? 1 : -1];
typedef char hkl_off27_m_loData[offsetof(hkl_t27, m_loData) == 4 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis hkl_t28;
typedef char hkl_size28[sizeof(hkl_t28) == 3 ? 1 : -1];
typedef char hkl_off28_m_xyz[offsetof(hkl_t28, m_xyz) == 0 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6> hkl_t29;
typedef char hkl_size29[sizeof(hkl_t29) == 16 ? 1 : -1];
typedef char hkl_off29_m_nodes[offsetof(hkl_t29, m_nodes) == 0 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> hkl_t30;
typedef char hkl_size30[sizeof(hkl_t30) == 48 ? 1 : -1];
typedef char hkl_off30_m_domain[offsetof(hkl_t30, m_domain) == 16 ? 1 : -1];
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> hkl_t31;
typedef char hkl_size31[sizeof(hkl_t31) == 88 ? 1 : -1];
typedef char hkl_off31_m_queryContext[offsetof(hkl_t31, m_queryContext) == 16 ? 1 : -1];
typedef char hkl_off31_m_query[offsetof(hkl_t31, m_query) == 24 ? 1 : -1];
typedef char hkl_off31_m_queryShapeInfo[offsetof(hkl_t31, m_queryShapeInfo) == 32 ? 1 : -1];
typedef char hkl_off31_m_targetShapeFilterData[offsetof(hkl_t31, m_targetShapeFilterData) == 40 ? 1 : -1];
typedef char hkl_off31_m_targetShapeInfo[offsetof(hkl_t31, m_targetShapeInfo) == 48 ? 1 : -1];
typedef char hkl_off31_m_targetShapeTagCodec[offsetof(hkl_t31, m_targetShapeTagCodec) == 56 ? 1 : -1];
typedef char hkl_off31_m_queryAndTargetSwapped[offsetof(hkl_t31, m_queryAndTargetSwapped) == 64 ? 1 : -1];
typedef char hkl_off31_m_collector[offsetof(hkl_t31, m_collector) == 72 ? 1 : -1];
typedef char hkl_off31_m_startCollector[offsetof(hkl_t31, m_startCollector) == 80 ? 1 : -1];
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals> hkl_t32;
typedef char hkl_size32[sizeof(hkl_t32) == 208 ? 1 : -1];
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::Accessor<0> hkl_t33;
typedef char hkl_size33[sizeof(hkl_t33) == 16 ? 1 : -1];
typedef char hkl_off33_m_targetShape[offsetof(hkl_t33, m_targetShape) == 0 ? 1 : -1];
typedef char hkl_off33_m_mask[offsetof(hkl_t33, m_mask) == 8 ? 1 : -1];
typedef hknpCompoundShapeInternalsKeyMask hkl_t34;
typedef char hkl_size34[sizeof(hkl_t34) == 48 ? 1 : -1];
typedef char hkl_off34_m_shape[offsetof(hkl_t34, m_shape) == 8 ? 1 : -1];
typedef char hkl_off34_m_instanceMasks[offsetof(hkl_t34, m_instanceMasks) == 16 ? 1 : -1];
typedef char hkl_off34_m_filter[offsetof(hkl_t34, m_filter) == 32 ? 1 : -1];
typedef hknpCompoundShapeKeyMask hkl_t35;
typedef char hkl_size35[sizeof(hkl_t35) == 8 ? 1 : -1];
typedef hknpShapeKeyMask hkl_t36;
typedef char hkl_size36[sizeof(hkl_t36) == 8 ? 1 : -1];
typedef hknpCollisionQueryContext hkl_t37;
typedef char hkl_size37[sizeof(hkl_t37) == 40 ? 1 : -1];
typedef char hkl_off37_m_dispatcher[offsetof(hkl_t37, m_dispatcher) == 0 ? 1 : -1];
typedef char hkl_off37_m_shapeTagCodec[offsetof(hkl_t37, m_shapeTagCodec) == 8 ? 1 : -1];
typedef char hkl_off37_m_queryTriangle[offsetof(hkl_t37, m_queryTriangle) == 16 ? 1 : -1];
typedef char hkl_off37_m_targetTriangle[offsetof(hkl_t37, m_targetTriangle) == 24 ? 1 : -1];
typedef char hkl_off37_m_externallyAllocatedTriangles[offsetof(hkl_t37, m_externallyAllocatedTriangles) == 32 ? 1 : -1];
typedef hknpShapeCastQuery hkl_t38;
typedef char hkl_size38[sizeof(hkl_t38) == 128 ? 1 : -1];
typedef char hkl_off38_m_shape[offsetof(hkl_t38, m_shape) == 32 ? 1 : -1];
typedef char hkl_off38_m_ray[offsetof(hkl_t38, m_ray) == 48 ? 1 : -1];
typedef char hkl_off38_m_accuracy[offsetof(hkl_t38, m_accuracy) == 96 ? 1 : -1];
typedef char hkl_off38_m_startTolerance[offsetof(hkl_t38, m_startTolerance) == 100 ? 1 : -1];
typedef char hkl_off38_m_hitTolerance[offsetof(hkl_t38, m_hitTolerance) == 104 ? 1 : -1];
typedef char hkl_off38_m_body[offsetof(hkl_t38, m_body) == 112 ? 1 : -1];
typedef hknpCollisionQuery hkl_t39;
typedef char hkl_size39[sizeof(hkl_t39) == 32 ? 1 : -1];
typedef char hkl_off39_m_filter[offsetof(hkl_t39, m_filter) == 0 ? 1 : -1];
typedef char hkl_off39_m_filterData[offsetof(hkl_t39, m_filterData) == 8 ? 1 : -1];
typedef char hkl_off39_m_levelOfDetail[offsetof(hkl_t39, m_levelOfDetail) == 24 ? 1 : -1];
typedef hknpQueryFilterData hkl_t40;
typedef char hkl_size40[sizeof(hkl_t40) == 16 ? 1 : -1];
typedef char hkl_off40_m_materialId[offsetof(hkl_t40, m_materialId) == 0 ? 1 : -1];
typedef char hkl_off40_m_collisionFilterInfo[offsetof(hkl_t40, m_collisionFilterInfo) == 4 ? 1 : -1];
typedef char hkl_off40_m_userData[offsetof(hkl_t40, m_userData) == 8 ? 1 : -1];
typedef hknpMaterialId hkl_t41;
typedef char hkl_size41[sizeof(hkl_t41) == 2 ? 1 : -1];
typedef hkcdRay hkl_t42;
typedef char hkl_size42[sizeof(hkl_t42) == 48 ? 1 : -1];
typedef char hkl_off42_m_origin[offsetof(hkl_t42, m_origin) == 0 ? 1 : -1];
typedef char hkl_off42_m_direction[offsetof(hkl_t42, m_direction) == 16 ? 1 : -1];
typedef char hkl_off42_m_invDirection[offsetof(hkl_t42, m_invDirection) == 32 ? 1 : -1];
typedef hknpShapeQueryInfo hkl_t43;
typedef char hkl_size43[sizeof(hkl_t43) == 96 ? 1 : -1];
typedef char hkl_off43_m_body[offsetof(hkl_t43, m_body) == 0 ? 1 : -1];
typedef char hkl_off43_m_rootShape[offsetof(hkl_t43, m_rootShape) == 8 ? 1 : -1];
typedef char hkl_off43_m_parentShape[offsetof(hkl_t43, m_parentShape) == 16 ? 1 : -1];
typedef char hkl_off43_m_shapeKeyPath[offsetof(hkl_t43, m_shapeKeyPath) == 24 ? 1 : -1];
typedef char hkl_off43_m_shapeToWorld[offsetof(hkl_t43, m_shapeToWorld) == 32 ? 1 : -1];
typedef char hkl_off43_m_shapeKeyMask[offsetof(hkl_t43, m_shapeKeyMask) == 40 ? 1 : -1];
typedef char hkl_off43_m_shapeConvexRadius[offsetof(hkl_t43, m_shapeConvexRadius) == 48 ? 1 : -1];
typedef char hkl_off43_m_shapeIsScaled[offsetof(hkl_t43, m_shapeIsScaled) == 52 ? 1 : -1];
typedef char hkl_off43_m_shapeScaleMode[offsetof(hkl_t43, m_shapeScaleMode) == 56 ? 1 : -1];
typedef char hkl_off43_m_shapeScale[offsetof(hkl_t43, m_shapeScale) == 64 ? 1 : -1];
typedef char hkl_off43_m_shapeScaleOffset[offsetof(hkl_t43, m_shapeScaleOffset) == 80 ? 1 : -1];
typedef hknpShapeKeyPath hkl_t44;
typedef char hkl_size44[sizeof(hkl_t44) == 8 ? 1 : -1];
typedef char hkl_off44_m_key[offsetof(hkl_t44, m_key) == 0 ? 1 : -1];
typedef char hkl_off44_m_size[offsetof(hkl_t44, m_size) == 4 ? 1 : -1];
typedef hknpShapeTagCodec hkl_t45;
typedef char hkl_size45[sizeof(hkl_t45) == 24 ? 1 : -1];
typedef char hkl_off45_m_type[offsetof(hkl_t45, m_type) == 16 ? 1 : -1];
typedef hknpCollisionQueryCollector hkl_t46;
typedef char hkl_size46[sizeof(hkl_t46) == 32 ? 1 : -1];
typedef char hkl_off46_m_hints[offsetof(hkl_t46, m_hints) == 8 ? 1 : -1];
typedef char hkl_off46_m_earlyOutThreshold[offsetof(hkl_t46, m_earlyOutThreshold) == 16 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> > hkl_t47;
typedef char hkl_size47[sizeof(hkl_t47) == 96 ? 1 : -1];
typedef char hkl_off47_m_ray[offsetof(hkl_t47, m_ray) == 16 ? 1 : -1];
typedef char hkl_off47_m_halfExtent[offsetof(hkl_t47, m_halfExtent) == 64 ? 1 : -1];
typedef char hkl_off47_m_selectResult[offsetof(hkl_t47, m_selectResult) == 80 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> > hkl_t48;
typedef char hkl_size48[sizeof(hkl_t48) == 8 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext hkl_t49;
typedef char hkl_size49[sizeof(hkl_t49) == 64 ? 1 : -1];
typedef char hkl_off49_m_node[offsetof(hkl_t49, m_node) == 48 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot hkl_t50;
typedef char hkl_size50[sizeof(hkl_t50) == 48 ? 1 : -1];
typedef char hkl_off50_m_aabb[offsetof(hkl_t50, m_aabb) == 0 ? 1 : -1];
typedef char hkl_off50_m_index[offsetof(hkl_t50, m_index) == 32 ? 1 : -1];

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> > AabbCastQuery;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext StaticNodeContext;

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

template<> template<>
int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<AabbCastQuery,hknpStaticCompoundShapeTree>::Member::call<StaticNodeContext>(AabbCastQuery& q, const StaticNodeContext* children)
{
    hkAabb e0, e1;
    e0.m_min.setSub(children[0].m_aabb.m_min, q.m_halfExtent);
    e0.m_max.setAdd(children[0].m_aabb.m_max, q.m_halfExtent);
    e1.m_min.setSub(children[1].m_aabb.m_min, q.m_halfExtent);
    e1.m_max.setAdd(children[1].m_aabb.m_max, q.m_halfExtent);
    hkSimdFloat32 fraction0 = q.m_query.m_collector->m_earlyOutThreshold;
    hkSimdFloat32 fraction1 = q.m_query.m_collector->m_earlyOutThreshold;
    int h0 = hkcdIntersectRayAabb(q.m_ray, e0, &fraction0) ? 1 : 0;
    int ret = 0;
    if (hkcdIntersectRayAabb(q.m_ray, e1, &fraction1)) ret = 2;
    ret |= h0;
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace f4m_141549730
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141549880
namespace f4m_141549880 {
struct hknpShapeKeyMask;
class hknpStaticCompoundShape;
class hknpStaticCompoundShapeInternals;
struct hknpStaticCompoundShapeTree;

struct hknpStaticCompoundShapeKeyMask
{
    virtual ~hknpStaticCompoundShapeKeyMask();

    const hknpStaticCompoundShape* m_shape;
    hkArray<hknpShapeKeyMask*, hkContainerHeapAllocator> m_childMasks;
    hkArray<hkUint32, hkContainerHeapAllocator> m_enabledNodes;

    __forceinline hkBool32 isNodeEnabled(int nodeIndex) const
    {
        return ((m_enabledNodes[nodeIndex / 32] >> (nodeIndex % 32)) & 1) != 0;
    }

    static __forceinline hkBool32 isNodeEnabled(const hknpStaticCompoundShapeKeyMask* mask, int nodeIndex)
    {
        if (mask && !mask->isNodeEnabled(nodeIndex)) {
            return 0;
        }
        return 1;
    }
};

template <class Internals>
struct hknpCompoundShapeInternals
{
    template <bool IsStatic>
    struct ClosestPointsToConvexQuery
    {
        const hknpStaticCompoundShape* m_shape;
        const hknpStaticCompoundShapeKeyMask* m_shapeKeyMask;

        __forceinline const hknpStaticCompoundShapeKeyMask* getShapeKeyMask() const
        {
            return m_shapeKeyMask;
        }
    };
};

namespace hkcdStaticTree
{
    class DynamicStorage6;

    template <class Storage>
    struct Tree
    {
        struct NodeContext
        {
            struct Child
            {
                hkAabb m_bounds;
                int m_nodeIndex;
                char m_nodeData[28];
            };
            Child m_children[2];
        };
    };
}

namespace hkcdTreeQueriesStacks
{
    struct Dynamic;
}

template <class Stack, int StackSize, int Flags>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult { NONE, FIRST, SECOND, BOTH };

    template <class Query>
    struct ClosestFromAabbWrapper
    {
        hkPadSpu<Query*> m_query;
        char m_queryData[0x28];
        hkVector4f m_center;
        hkVector4f m_halfExtents;
        hkSimdFloat32 m_maxDistanceSquared;
        int m_closerChild;

        __forceinline hkSimdFloat32 distanceSquared(const hkAabb& bounds) const
        {
            hkVector4f minimum, maximum, nearest, separation;
            minimum.setSub(bounds.m_min, m_halfExtents);
            maximum.setAdd(bounds.m_max, m_halfExtents);
            nearest.setMax(minimum, m_center);
            nearest.setMin(maximum, nearest);
            separation.setSub(m_center, nearest);
            return separation.lengthSquared<3>();
        }
    };

    template <class Wrapper, class Tree>
    struct IfProcessChildren
    {
        struct Member
        {
            template <class NodeContext>
            static int call(Wrapper& wrapper, const NodeContext* node);
        };
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> CompoundTreeQueries;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<true> CompoundQuery;
typedef CompoundTreeQueries::ClosestFromAabbWrapper<CompoundQuery> ClosestWrapper;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext StaticNodeContext;

// src: PC_PDB_2019
template <class Stack, int StackSize, int Flags>
template <class Wrapper, class Tree>
template <class NodeContext>
int
hkcdTreeQueries<Stack, StackSize, Flags>::IfProcessChildren<Wrapper, Tree>::Member::call(Wrapper& wrapper,
                                                                             const NodeContext* node)
{
    const hkSimdFloat32 firstDistance = wrapper.distanceSquared(node->m_children[0].m_bounds);
    const hkSimdFloat32 secondDistance = wrapper.distanceSquared(node->m_children[1].m_bounds);
    const int first = !firstDistance.isGreater(wrapper.m_maxDistanceSquared)
        ? (hknpStaticCompoundShapeKeyMask::isNodeEnabled(wrapper.m_query->getShapeKeyMask(),
                                                        node->m_children[0].m_nodeIndex) ? FIRST : NONE)
        : NONE;
    const int second = !secondDistance.isGreater(wrapper.m_maxDistanceSquared)
        ? (hknpStaticCompoundShapeKeyMask::isNodeEnabled(wrapper.m_query->getShapeKeyMask(),
                                                        node->m_children[1].m_nodeIndex) ? SECOND : NONE)
        : NONE;
    const int result = first | second;
    if (result == BOTH) {
        wrapper.m_closerChild = secondDistance.isLess(firstDistance) != 0;
    }
    return result;
}

template int
CompoundTreeQueries::IfProcessChildren<ClosestWrapper, hknpStaticCompoundShapeTree>::Member::call<StaticNodeContext>(
    ClosestWrapper&, const StaticNodeContext*);
}   // namespace f4m_141549880

// @f4 0x141549c00
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141549c00 {
// src: PC_PDB_2019 0x141549c00
// hkcdTreeQueries<Dynamic,64,0>::RayCastWrapperExternal<hknpCompressedMeshShapeInternals::RayCastQuery<0>>
// ::processChildren, reached through IfProcessChildren<...>::call / ::Member::call (all forced inline).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

class hknpStaticCompoundShapeInternals;
template <typename T>
struct hknpCompoundShapeInternals
{
    // Private stand-in: only the collector pointer (+0x38) is read here.
    template <int N>
    struct RayCast
    {
        hkUint8 m_pad0[0x38];
        hknpCollisionQueryCollector* m_collector;
    };
};

// Private stand-in: the ray-vs-AABB slab test (entry fraction clamped at 0; the exit slabs are returned so the
// caller can clamp them at the early-out fraction).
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

// Private stand-in for the body of RayCastWrapperExternal::processChildren: slab-test the ray against both child
// AABBs (bit i of the result: child i hit) and remember which child is nearer when both are hit.
template <typename WRAPPER, typename NODE_CONTEXT>
__forceinline int hkcdRayCastProcessChildrenStandIn(const WRAPPER& w, const NODE_CONTEXT* children)
{
    const hkSimdReal& earlyOut = w.m_query->m_collector->m_earlyOutHitFraction;
    hkSimdReal entry0, entry1;
    hkVector4 tMax0, tMax1;
    hkcdRayAabbEntryStandIn(w.m_ray, children[0].m_aabb, entry0, tMax0);
    hkcdRayAabbEntryStandIn(w.m_ray, children[1].m_aabb, entry1, tMax1);
    hkSimdReal ex[2];
    ex[1].setMin(tMax1.horizontalMin<3>(), earlyOut);
    ex[0].setMin(tMax0.horizontalMin<3>(), earlyOut);
    const bool hit0 = entry0.isLessEqual(ex[0]);
    const bool hit1 = entry1.isLessEqual(ex[1]);
    const int result = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
    if (result == 3)
    {
    w.m_selectResult = (bool)entry1.isLess(entry0);
    }
    return result;
    }

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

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

};

class hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
{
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
    struct RayCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children) const
        {
            return hkcdRayCastProcessChildrenStandIn(*this, children);
        }

        hkcdRay m_ray;
        mutable int m_selectResult;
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
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::RayCast<0>> RayCastWrapperExt;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContext6;

template <>
template <>
template <>
int hkcdDynamicQueries64::IfProcessChildren<RayCastWrapperExt, hknpStaticCompoundShapeTree>::Member::call<NodeContext6>(
    RayCastWrapperExt& q, const NodeContext6* children)
{
    return q.processChildren<hknpStaticCompoundShapeTree>(children);
}
}   // namespace f4m_141549c00
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
