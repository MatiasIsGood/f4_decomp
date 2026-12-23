// src/f4staging/f4blk_141520000_6_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1415268e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415268e0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree
{
    // 32-byte node: the AABB with the parent index in min.w and the two child indices in max.w.
    struct Codec32
    {
        union
        {
            hkQuadFloat32 m_min;
            struct
            {
                hkReal m_minXYZ[3];
                hkUint32 m_parent;
            };
        };
        union
        {
            hkQuadFloat32 m_max;
            struct
            {
                hkReal m_maxXYZ[3];
                hkUint16 m_children[2];
            };
        };

        bool isInternal() const { return m_children[0] != 0; }
    };

    struct DynamicStorage16
    {
        typedef Codec32 Node;
        typedef hkUint16 Index;

        hkArray<Node> m_nodes;
        Index m_firstFree;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        typedef typename STORAGE::Node Node;
        typedef typename STORAGE::Index Index;

        struct NodeContext
        {
            hkAabb m_aabb;
            const Node* m_node;
            Index m_index;

            bool isInternal() const { return m_node->isInternal(); }
        };

        bool isEmpty() const { return m_root == 0; }

        void initializeRootContext(NodeContext& context) const
        {
            context.m_index = m_root;
            context.m_node = &this->m_nodes[context.m_index];
            hkVector4f max; max.m_quad = context.m_node->m_max;
            context.m_aabb.m_max.setXYZ_0(max);
            context.m_aabb.m_min.m_quad = context.m_node->m_min;
        }

        void fetchChildren(const NodeContext& parent, NodeContext* children) const
        {
            {
                NodeContext& child = children[0];
                child.m_index = parent.m_node->m_children[0];
                child.m_node = &this->m_nodes[child.m_index];
                hkVector4f max; max.m_quad = child.m_node->m_max;
                child.m_aabb.m_max.setXYZ_0(max);
                child.m_aabb.m_min.m_quad = child.m_node->m_min;
            }
            {
                NodeContext& child = children[1];
                child.m_index = parent.m_node->m_children[1];
                child.m_node = &this->m_nodes[child.m_index];
                hkVector4f max; max.m_quad = child.m_node->m_max;
                child.m_aabb.m_max.setXYZ_0(max);
                child.m_aabb.m_min.m_quad = child.m_node->m_min;
            }
        }

        void getDomain(hkAabb& domainAabb) const
        {
            if (m_root)
            {
                const Node& node = this->m_nodes[m_root];
                hkVector4f max; max.m_quad = node.m_max;
                domainAabb.m_max.setXYZ_0(max);
                domainAabb.m_min.m_quad = node.m_min;
            }
            else
                domainAabb.setEmpty();
        }

        int m_numLeaves;
        hkUint32 m_path;
        Index m_root;
    };
}

struct hknpDynamicCompoundShapeTree : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>
{
};

struct hknpDynamicCompoundShapeData : public hkReferencedObject
{
    hknpDynamicCompoundShapeTree m_aabbTree;
};

struct hknpShapeInstance
{
    hkTransformf m_transform;
    hkVector4f m_scale;
    const void* m_shape;
    hkUint16 m_shapeTag;
    hkUint8 m_destructionTag;
    hkUint8 m_padding[37];
};

class hknpDynamicCompoundShape
{
public:
    void* m_vtable;
    char m_shapeBase[0x58];
    hkArray<hknpShapeInstance> m_instances;
    char m_compoundBase[0x50];
    hknpDynamicCompoundShapeData* m_boundingVolumeData;
};

struct hknpDynamicCompoundShapeInternals
{
    static const hknpDynamicCompoundShapeTree* getTree(const hknpDynamicCompoundShape* shape)
    {
        return &shape->m_boundingVolumeData->m_aabbTree;
    }

    static const hknpShapeInstance& getInstance(const hknpDynamicCompoundShape* shape, hkInt16 instanceId)
    {
        return shape->m_instances[instanceId];
    }
};

template <typename INTERNALS>
struct hknpCompoundShapeInternals : public INTERNALS
{
    template <typename TREE>
    static void calcAabbImpl(const hknpDynamicCompoundShape* shape, hkAabb& aabbOut);
};

extern const char DAT_142dbd810[];
extern const char DAT_142dbd860[];

// src: PC_PDB_2019 0x1415268e0
template <>
template <>
void hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::calcAabbImpl<hknpDynamicCompoundShapeTree>(
    const hknpDynamicCompoundShape* shape, hkAabb& aabbOut)
{
    typedef hknpDynamicCompoundShapeTree TREE;
    aabbOut.setEmpty();
    const TREE* tree = getTree(shape);
    if (!tree->isEmpty())
    {
        hkInplaceArray<TREE::NodeContext, 32> stack;
        tree->initializeRootContext(stack.expandOne());
        do
        {
            TREE::NodeContext node = stack.back();
            stack.popBack();
            if (node.isInternal())
            {
                tree->fetchChildren(node, stack.expandBy(2));
            }
            else
            {
                const hknpShapeInstance& instance = getInstance(shape, node.m_node->m_children[1]);
                // Q14: the instance flags are a hkUint16 in column 0 W; bit 6 = enabled
                if ((hkUint16)((hkUint32)instance.m_transform.getColumn<0>().getInt24W() >> 6) & 1)
                    aabbOut.includeAabb(node.m_aabb);
            }
        } while (stack.getSize());

        if (aabbOut.isEmpty())
        {
            hkStringBuf str;
            str.printf(DAT_142dbd810, shape);
            hkAabb domainAabb;
            tree->getDomain(domainAabb);
            hkVector4f center;
            domainAabb.getCenter(center);
            aabbOut.includePoint(center);
        }
    }
    else
    {
        hkStringBuf str;
        str.printf(DAT_142dbd860, shape);
        aabbOut.includePoint(hkVector4f::getZero());
    }
}
}   // namespace f4m_1415268e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
