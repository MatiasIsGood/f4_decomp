// src/f4staging/f4blk_1415e0000_0_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1415e0760
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415e0760 {
// src: PC_PDB_2019 0x1415e0760
// ref: Ghidra decompile of the Havok 2014 prebuilt hkcdInternal (debug), hkcdDynamicTree::Tree
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree
{
    typedef unsigned __int64 NodeId;

    template<class T> struct CodecRaw
    {
        hkAabb m_aabb;
        T m_parent;
        T m_children[2];

        inline unsigned int isInternal() const { return (unsigned int)m_children[0]; }
        inline T getChild(int i) const { return m_children[i]; }
    };

    struct CodecRawUlong : CodecRaw<NodeId> {};

    struct DynamicStoragePtr
    {
        hkArray<CodecRawUlong> m_nodes;
        NodeId m_firstFree;
    };

    template<class Storage> struct Tree : Storage
    {
        unsigned int m_numLeaves;
        unsigned int m_path;
        NodeId m_root;

        inline const CodecRawUlong* getNode(NodeId n) const
        {
            return m_nodes.begin() + n;
        }

        inline NodeId nextRightNode(NodeId n, NodeId stop) const
        {
            if (n)
            {
                NodeId parent = getNode(n)->m_parent;
                while (parent != stop && getNode(parent)->getChild(1) == n)
                {
                    n = parent;
                    parent = getNode(n)->m_parent;
                }
                NodeId rightNode = parent ? getNode(parent)->getChild(1) : n;
                if (parent != stop || rightNode != n)
                    return rightNode;
            }
            return 0;
        }

        inline NodeId nextLeftNode(NodeId n, NodeId stop = 0) const
        {
            if (!n)
                return 0;
            if (getNode(n)->isInternal())
                return getNode(n)->getChild(0);
            return nextRightNode(n, stop);
        }

        __forceinline int countLeaves(NodeId n) const
        {
            int count = 0;
            if (n)
            {
                const NodeId parent = n;
                if (getNode(n)->isInternal())
                {
                    for (n = getNode(n)->getChild(0); n; n = nextLeftNode(n, parent))
                        count += !getNode(n)->isInternal();
                }
                else
                    count = 1;
            }
            return count;
        }

        inline hkSimdFloat32 surfaceArea(NodeId n) const
        {
            const hkAabb& box = getNode(n)->m_aabb;
            hkVector4f l, u;
            l.setSub(box.m_max, box.m_min);
            u.setPermutation<hkVectorPermutation::YZXW>(l);
            return l.dot<3>(u);
        }

        hkSimdFloat32 computeCost() const;
    };

    // src: PC_PDB_2019 0x1415e0760 hkcdDynamicTree.inl
    template<> hkSimdFloat32 Tree<DynamicStoragePtr>::computeCost() const
    {
        hkSimdFloat32 cost;
        cost.setZero();
        hkSimdFloat32 minSA;
        minSA.setFromFloat(1.0e-7f);
        for (NodeId n = m_root; n; n = nextLeftNode(n))
        {
            const CodecRawUlong* node = getNode(n);
            if (node->isInternal())
            {
                const hkSimdFloat32 saN = surfaceArea(n);
                if (saN > minSA)
                {
                    const hkSimdFloat32 saL = surfaceArea(node->getChild(0));
                    const hkSimdFloat32 saR = surfaceArea(node->getChild(1));
                    hkSimdFloat32 cL, cR;
                    cL.setFromFloat(float(countLeaves(node->getChild(0))));
                    cR.setFromFloat(float(countLeaves(node->getChild(1))));
                    cost = cost + (saL / saN) * cL + (saR / saN) * cR;
                }
            }
        }
        return cost;
    }
}
}   // namespace f4m_1415e0760
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
