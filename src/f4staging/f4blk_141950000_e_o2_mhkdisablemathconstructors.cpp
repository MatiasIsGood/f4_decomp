// src/f4staging/f4blk_141950000_e_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14195efc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14195efc0 {
// src: PC_PDB_2019 0x14195efc0 (names/layouts); control flow written from the game's listing
#define HK_DISABLE_MATH_CONSTRUCTORS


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
        unsigned int m_numLeaves;
        unsigned int m_path;
        unsigned __int64 m_root;
    };
}
struct hkgpMeshBase { struct Triangle; };
struct hkgpMeshInternals
{
    struct SimpleCollector
    {
        hkArray<hkgpMeshBase::Triangle *,hkContainerHeapAllocator> m_triangles;
        hkBool32 processLeaf(const unsigned __int64& key)
        {
            m_triangles.pushBack(*(hkgpMeshBase::Triangle* const*)&key);
            return 1;
        }
    };
};

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries
{
    template<class T0> struct BaseWrapper
    {
        T0& m_query;
    };
    template<class T0> struct AabbOverlapsWithEarlyExitWrapper : public BaseWrapper<T0>
    {
        unsigned int m_continue;
        hkAabb m_aabb;

        hkBool32 aabbOverlaps(const hkAabb& box) const
        {
            return m_continue && box.overlaps(m_aabb);
        }
        __forceinline void leaf(const unsigned __int64& key)
        {
            m_continue = m_continue ? this->m_query.processLeaf(key) : 0;
        }
    };

    template<class T0, class T1, class T2> static void unary(T0 const & tree, T1 & stackInstance, T2 & query)
    {
        if (tree.m_root == 0)
        {
            return;
        }
        const hkcdDynamicTree::CodecRawUlong* node = tree.m_nodes.begin() + tree.m_root;
        const int base = stackInstance.m_stack.getSize();
        const hkAabb rootBox = node->m_aabb;
        if (!query.aabbOverlaps(rootBox))
        {
            return;
        }
        for (;;)
        {
            if ((unsigned int)node->m_children[0] != 0)
            {
                const unsigned __int64 i0 = node->m_children[0];
                const unsigned __int64 i1 = node->m_children[1];
                const hkcdDynamicTree::CodecRawUlong* left = tree.m_nodes.begin() + i0;
                node = tree.m_nodes.begin() + i1;
                const hkAabb b0 = left->m_aabb;
                const hkAabb b1 = node->m_aabb;
                const int hit = (query.aabbOverlaps(b0) ? 1 : 0) | (query.aabbOverlaps(b1) ? 2 : 0);
                if (hit != 0)
                {
                    switch (hit)
                    {
                    case 1:
                        node = left;
                        continue;
                    case 2:
                        continue;
                    case 3:
                        stackInstance.m_stack.expandOne() = i1;
                        node = left;
                        continue;
                    }
                }
            }
            else
            {
                query.leaf(node->m_children[1]);
            }
            if (stackInstance.m_stack.getSize() <= base)
            {
                break;
            }
            const unsigned __int64& top = stackInstance.m_stack.back();
            stackInstance.m_stack.popBack();
            node = tree.m_nodes.begin() + top;
        }
    }
};

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdTreeQueriesStacks::Dynamic<64,unsigned __int64>,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsWithEarlyExitWrapper<hkgpMeshInternals::SimpleCollector> >(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>&, hkcdTreeQueriesStacks::Dynamic<64,unsigned __int64>&, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsWithEarlyExitWrapper<hkgpMeshInternals::SimpleCollector>&);

}   // namespace f4m_14195efc0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
