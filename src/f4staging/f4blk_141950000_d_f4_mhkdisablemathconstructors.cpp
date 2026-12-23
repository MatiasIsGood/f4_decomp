// src/f4staging/f4blk_141950000_d_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14195d460
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14195d460 {
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<..,0>::processLeaf<Tree<DynamicStoragePtr>, Dynamic<64,hkUint64>,
// AabbOverlapsWithEarlyExitWrapper<CollideShapeTriangle>> (hkgpMesh.cpp): the unary tree walk hands a leaf to the
// early-exit wrapper, which runs the convex-shape/triangle overlap policy on it while the query has not asked to stop.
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
    __forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf)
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

    hkSimdFloat32 m_minDist;
    const hkgpMesh::IConvexOverlap* m_ioverlap;
    hkgpMesh::IConvexOverlap::IConvexShape* m_shape;
    hkArray<hkgpMeshBase::Triangle*, hkContainerHeapAllocator>* m_triangles;
    bool m_overlapping;
    bool m_allowPenetration;
};

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbOverlapsWithEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            m_continue = m_continue && this->m_query->processLeaf(leaf);
        }

        hkUint32 m_continue;
        hkAabb m_aabb;
    };

    template <typename QUERIES, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename STACK, typename QUERY>
        static void processLeaf(const TREE& tree, STACK& stack, QUERY& query, const typename TREE::NodeContext& context);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;

// src: PC_PDB_2019 0x14195d460
template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 0>::processLeaf<
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>, hkcdTreeQueriesStacks::Dynamic<64, hkUint64>,
    hkcdDynamicQueries64::AabbOverlapsWithEarlyExitWrapper<CollideShapeTriangle> >(
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>& tree, hkcdTreeQueriesStacks::Dynamic<64, hkUint64>& stack,
    hkcdDynamicQueries64::AabbOverlapsWithEarlyExitWrapper<CollideShapeTriangle>& query,
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& context)
{
    query.processLeaf(context);
}
}   // namespace f4m_14195d460
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14195d7e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14195d7e0 {
// hkcdTreeQueries<Dynamic,64,0>::AabbOverlapsWithEarlyExitWrapper<CollideShapeTriangle>::processLeaf<NodeContext> (hkgpMesh.cpp):
// runs the convex-shape/triangle overlap policy on a leaf while the query has not asked to stop.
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
    __forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf)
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

    hkSimdFloat32 m_minDist;
    const hkgpMesh::IConvexOverlap* m_ioverlap;
    hkgpMesh::IConvexOverlap::IConvexShape* m_shape;
    hkArray<hkgpMeshBase::Triangle*, hkContainerHeapAllocator>* m_triangles;
    bool m_overlapping;
    bool m_allowPenetration;
};

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbOverlapsWithEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf);

        hkUint32 m_continue;
        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;

// src: PC_PDB_2019 0x14195d7e0
template <>
template <>
template <>
void hkcdDynamicQueries64::AabbOverlapsWithEarlyExitWrapper<CollideShapeTriangle>::processLeaf<
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext>(
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf)
{
    m_continue = m_continue && this->m_query->processLeaf(leaf);
}
}   // namespace f4m_14195d7e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
