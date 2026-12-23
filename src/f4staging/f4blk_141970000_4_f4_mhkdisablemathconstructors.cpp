// src/f4staging/f4blk_141970000_4_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419743e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419743e0 {
// CollideShapeTriangle::processLeaf (hkgpMesh.cpp): tests one mesh triangle of the dynamic tree against a convex shape
// (support points on both sides of the triangle plane, then the full overlap distance) and collects the overlapping ones.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkgpMeshBase
{
    struct Vertex
    {
        void* m_links[4];
        hkVector4f m_position;
    };

    struct Triangle
    {
        void* m_links[2];
        Vertex* m_vertices[3];
        hkUint8 m_pad28[0x18];
        hkVector4f m_plane;
    };
};

class hkcdDynamicTree
{
public:
    struct CodecRawUlong
    {
        hkAabb m_aabb;
        hkUint64 m_parent;
        hkUint64 m_children[2];

        __forceinline hkUint64 getData() const { return m_children[1]; }
    };

    struct DynamicStoragePtr
    {
        typedef hkUint64 Index;
        typedef CodecRawUlong Node;
        Node* m_nodes;
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        struct NodeContext
        {
            hkAabb m_aabb;
            const CodecRawUlong* m_node;
            hkUint64 m_index;
        };
    };
};

struct hkgpMesh : public hkgpMeshBase
{
    struct IConvexOverlap
    {
        struct IConvexShape
        {
            virtual ~IConvexShape() {}
            virtual int getMaxIndex() const = 0;
            virtual void getSupportingVertex(const hkVector4f& direction, hkVector4f& vertexOut) const = 0;
        };

        virtual ~IConvexOverlap() {}
        virtual hkReal distance(const IConvexShape* shapeA, const IConvexShape* shapeB, bool allowPenetration) const = 0;
    };

    struct TriangleShape : public IConvexOverlap::IConvexShape
    {
        __forceinline TriangleShape(const Triangle* triangle) : m_triangle(triangle) {}
        int getMaxIndex() const;
        void getSupportingVertex(const hkVector4f& direction, hkVector4f& vertexOut) const;

        const Triangle* m_triangle;
    };
};

struct CollideShapeTriangle
{
    hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf);

    hkSimdFloat32 m_minDist;
    const hkgpMesh::IConvexOverlap* m_ioverlap;
    hkgpMesh::IConvexOverlap::IConvexShape* m_shape;
    hkArray<hkgpMeshBase::Triangle*, hkContainerHeapAllocator>* m_triangles;
    bool m_overlapping;
    bool m_allowPenetration;
};

// src: PC_PDB_2019 0x1419743e0
hkUint32 CollideShapeTriangle::processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf)
{
    hkgpMeshBase::Triangle* t = (hkgpMeshBase::Triangle*)leaf.m_node->getData();
    const hkVector4f plane = t->m_plane;
    hkVector4f negPlane; negPlane.setNeg<4>(t->m_plane);
    hkSimdFloat32 margin; margin.setMax(hkSimdFloat32::fromFloat(1e-6f), -m_minDist);
    hkVector4f support;
    m_shape->getSupportingVertex(plane, support);
    if (t->m_plane.dot4xyz1(support) < margin) return 1;
    m_shape->getSupportingVertex(negPlane, support);
    if (t->m_plane.dot4xyz1(support) > -margin) return 1;
    hkgpMesh::TriangleShape triShape(t);
    const hkSimdFloat32 d = hkSimdFloat32::fromFloat(m_ioverlap->distance(m_shape, &triShape, m_allowPenetration));
    if (d > m_minDist) return 1;
    m_overlapping = true;
    if (m_triangles)
    {
        m_triangles->pushBack(t);
        return 1;
    }
    return 0;
}
}   // namespace f4m_1419743e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
