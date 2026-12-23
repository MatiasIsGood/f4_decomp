// src/f4staging/f4blk_141540000_b_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14154b480
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14154b480 {
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace hkcdStaticTree {
    template<int V0> struct Filtering;
}
namespace hkcdStaticTree {
    template<class T0> struct DynamicStorage;
}
namespace hkcdStaticTree {
    template<class T0> class Tree;
}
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
struct hknpStaticCompoundShapeTree;
namespace hkcdStaticTree {
    struct Codec3Axis
    {
        unsigned char m_xyz[3];   // 0x0
    };
}
namespace hkcdStaticTree {
    struct Codec3Axis6 : public hkcdStaticTree::Codec3Axis
    {
        unsigned char m_hiData;   // 0x3
        unsigned short m_loData;   // 0x4
    };
}
namespace hkcdStaticTree {
    template<> struct DynamicStorage<hkcdStaticTree::Codec3Axis6>
    {
        hkArray<hkcdStaticTree::Codec3Axis6,hkContainerHeapAllocator> m_nodes;   // 0x0
    };
}
namespace hkcdStaticTree {
    class DynamicStorage6 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6>
    {
    public:
    };
}
namespace hkcdStaticTree {
    template<> class Tree<hkcdStaticTree::DynamicStorage6> : public hkcdStaticTree::DynamicStorage6
    {
    public:
        struct NodeContext;
        struct Slot;
        struct Slot
        {
            hkAabb m_aabb;   // 0x0
            hkPadSpu<int> m_index;   // 0x20
        };
        struct NodeContext : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot
        {
            const hkcdStaticTree::Codec3Axis6* m_node;   // 0x30
        };
        hkAabb m_domain;   // 0x10
    };
}
namespace hkcdStaticTree {
    template<> struct Filtering<1>
    {
        template<class T0> static bool computeFilter(T0 const & tree, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const & node, unsigned int * clusters);   // the target (member template declaration)
    };
}
namespace hkcdStaticTree {
    class DefaultTreeStorage6 : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
    {
    public:
    };
}
struct hknpStaticCompoundShapeTree : public hkcdStaticTree::DefaultTreeStorage6
{
};


extern const hkSimdFloat32 DAT_143828600;
extern const hkIntVector DAT_143830df0;

namespace hkcdStaticTree {
typedef Tree<DynamicStorage6>::NodeContext NodeCtx;

// src: rebuilt from the listing and PDB layouts (hkcdstatictree.inl:349-361)
template<>
bool Filtering<1>::computeFilter<hknpStaticCompoundShapeTree>(const hknpStaticCompoundShapeTree& tree, const NodeCtx& node, unsigned int* clusters)
{
    NodeCtx children[2];
    if (node.m_node->m_hiData & 0x80)
    {
        children[0].m_index = node.m_index + 1;
        children[1].m_index = node.m_index + (((node.m_node->m_hiData & 0x7f) << 16) | node.m_node->m_loData) * 2;
        children[0].m_node = &tree.m_nodes[children[0].m_index];
        children[1].m_node = &tree.m_nodes[children[1].m_index];
        {
            hkVector4f extent;
            extent.setSub(node.m_aabb.m_max, node.m_aabb.m_min);
            extent.mul(DAT_143828600);

            hkIntVector bitsA; bitsA.load<1>((const hkUint32*)children[0].m_node);
            bitsA.setSplit8To32(bitsA);
            hkIntVector bitsB; bitsB.load<1>((const hkUint32*)children[1].m_node);
            bitsB.setSplit8To32(bitsB);

            hkIntVector imaxA; imaxA.setAnd(bitsA, DAT_143830df0);
            hkIntVector iminA; iminA.setShiftRight32<4>(bitsA);
            hkIntVector imaxB; imaxB.setAnd(bitsB, DAT_143830df0);
            hkIntVector iminB; iminB.setShiftRight32<4>(bitsB);

            hkVector4f minA; iminA.convertS32ToF32(minA); minA.mul(minA);
            hkVector4f maxA; imaxA.convertS32ToF32(maxA); maxA.mul(maxA);
            hkVector4f minB; iminB.convertS32ToF32(minB); minB.mul(minB);
            hkVector4f maxB; imaxB.convertS32ToF32(maxB); maxB.mul(maxB);

            children[0].m_aabb.m_min.setAddMul(node.m_aabb.m_min, minA, extent);
            children[0].m_aabb.m_max.setSubMul(node.m_aabb.m_max, maxA, extent);
            children[1].m_aabb.m_min.setAddMul(node.m_aabb.m_min, minB, extent);
            children[1].m_aabb.m_max.setSubMul(node.m_aabb.m_max, maxB, extent);
        }
        const bool valid = computeFilter<hknpStaticCompoundShapeTree>(tree, children[1], clusters)
                         | computeFilter<hknpStaticCompoundShapeTree>(tree, children[0], clusters);
        const int idx = node.m_index;
        const int c_index = idx / 32;
        const int b_index = idx % 32;
        clusters[c_index] = (clusters[c_index] & ~(1 << b_index)) | ((valid ? 1u : 0u) << b_index);
        return valid;
    }
    const int idx = node.m_index;
    return (clusters[idx / 32] >> (idx % 32)) & 1;
}
}
}   // namespace f4m_14154b480
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
