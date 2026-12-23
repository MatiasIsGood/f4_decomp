// src/f4staging/f4blk_141800000_b_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14180b920
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14180b920 {
// src: PC_PDB_2019 0x14180b920 (names/layouts); control flow written from the game's listing
#define HK_DISABLE_MATH_CONSTRUCTORS

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries;
template<class T0> class hkLocalArray : public hkArray<T0,hkContainerHeapAllocator>
{
public:
    T0* m_localMemory;
    int m_initialCapacity;
};
struct hkcdTreeQueriesStacks
{
    template<int V0, class T1> struct Dynamic
    {
        hkLocalArray<T1> m_stack;
    };
};
namespace hkcdDynamicTree {
    template<class T0> struct CodecRaw
    {
        hkAabb m_aabb;
        T0 m_parent;
        T0 m_children[2];
    };
    struct CodecRawUlong : public CodecRaw<unsigned __int64> {};
    struct DynamicStoragePtr
    {
        hkArray<CodecRawUlong,hkContainerHeapAllocator> m_nodes;
        unsigned __int64 m_firstFree;
    };
    template<class T0> struct Tree : public T0
    {
        struct NodeContext
        {
            hkAabb m_aabb;
            const hkcdDynamicTree::CodecRawUlong* m_node;
            unsigned __int64 m_index;
        };
        unsigned int m_numLeaves;
        unsigned int m_path;
        unsigned __int64 m_root;
    };
}
namespace hkGeometryProcessingInternals
{
    struct NearestFeaturePolicy
    {
        const hkcdDynamicTree::CodecRawUlong* m_leaf;
        template<class NodeContext> inline void processLeaf(const hkVector4f& point, const NodeContext& leaf, hkSimdFloat32& distanceSquared)
        {
            hkVector4f center;
            leaf.m_aabb.getCenter(center);
            hkVector4f d;
            d.setSub(point, center);
            const hkSimdFloat32 distance = d.lengthSquared<3>();
            if (distance < distanceSquared)
            {
                distanceSquared = distance;
                m_leaf = leaf.m_node;
            }
        }
    };
}

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries
{
    template<class T0> struct BaseWrapper
    {
        T0& m_query;
    };
    template<class T0> struct ClosestFromPointWrapper : public BaseWrapper<T0>
    {
        hkVector4f m_point;
        hkSimdFloat32 m_distanceSquared;
        int m_selectResult;

        hkSimdFloat32 distanceSquared(const hkAabb& box) const
        {
            hkVector4f closest;
            closest.setMax(box.m_min, m_point);
            closest.setMin(box.m_max, closest);
            hkVector4f d;
            d.setSub(m_point, closest);
            return d.lengthSquared<3>();
        }
        template<class NodeContext> inline void processLeaf(const NodeContext& leaf)
        {
            this->m_query.processLeaf(m_point, leaf, m_distanceSquared);
        }
    };

    template<class Tree, class Stack, class Query> static void unary(Tree const & tree, Stack & stackInstance, Query & query)
    {
        typedef typename Tree::NodeContext NodeContext;
        if (tree.m_root)
        {
            const int base = stackInstance.m_stack.getSize();
            NodeContext current;
            current.m_index = tree.m_root;
            current.m_node = tree.m_nodes.begin() + current.m_index;
            current.m_aabb = current.m_node->m_aabb;
            if (query.distanceSquared(current.m_aabb) <= query.m_distanceSquared)
            {
                for (;;)
                {
                    if ((unsigned int)current.m_node->m_children[0] != 0)
                    {
                        NodeContext children[2];
                        children[0].m_index = current.m_node->m_children[0];
                        children[1].m_index = current.m_node->m_children[1];
                        children[0].m_node = tree.m_nodes.begin() + children[0].m_index;
                        children[1].m_node = tree.m_nodes.begin() + children[1].m_index;
                        children[0].m_aabb = children[0].m_node->m_aabb;
                        children[1].m_aabb = children[1].m_node->m_aabb;
                        const hkSimdFloat32 d0 = query.distanceSquared(children[0].m_aabb);
                        int h0 = (d0 <= query.m_distanceSquared) ? 1 : 0;
                        const hkSimdFloat32 d1 = query.distanceSquared(children[1].m_aabb);
                        int hit = 0;
                        if (d1 <= query.m_distanceSquared) hit = 2;
                        hit |= h0;
                        if (hit == 3)
                        {
                            query.m_selectResult = d1 < d0 ? 1 : 0;
                        }
                        switch (hit)
                        {
                        case 0:
                            if (stackInstance.m_stack.getSize() <= base)
                            {
                                return;
                            }
                            {
                                const unsigned __int64& top = stackInstance.m_stack.back();
                                stackInstance.m_stack.popBack();
                                current.m_index = top;
                                current.m_node = tree.m_nodes.begin() + current.m_index;
                                current.m_aabb = current.m_node->m_aabb;
                            }
                            continue;
                        case 1:
                            current = children[0];
                            continue;
                        case 2:
                            current = children[1];
                            continue;
                        case 3:
                            {
                                const hkLong first = query.m_selectResult;
                                stackInstance.m_stack.expandOne() = children[1 - (int)first].m_index;
                                current = children[first];
                            }
                            continue;
                        }
                    }
                    else
                    {
                        query.processLeaf(current);
                    }
                    if (stackInstance.m_stack.getSize() <= base)
                    {
                        break;
                    }
                    const unsigned __int64& top = stackInstance.m_stack.back();
                    stackInstance.m_stack.popBack();
                    current.m_index = top;
                    current.m_node = tree.m_nodes.begin() + current.m_index;
                    current.m_aabb = current.m_node->m_aabb;
                }
            }
        }
    }
};

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdTreeQueriesStacks::Dynamic<64,unsigned __int64>,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy> >(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>&, hkcdTreeQueriesStacks::Dynamic<64,unsigned __int64>&, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy>&);
}   // namespace f4m_14180b920
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
