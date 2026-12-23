// src/f4staging/f4blk_141950000_d_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14195d3a0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14195d3a0 {
// hkcdDynamicTree::Tree<DynamicStoragePtr>::processLeaf<ClosestFromPointWrapper<NearestFeaturePolicy>> (hkgpMesh.cpp):
// the tree hands a leaf to the closest-from-point wrapper, which runs the nearest-triangle policy on it.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkGeometryProcessing
{
    static hkSimdFloat32 squaredDistanceFromPointToTriangle(const hkVector4f& x, const hkVector4f& a, const hkVector4f& b,
                                                            const hkVector4f& c, hkVector4f& projection,
                                                            hkVector4f* barycentric);
};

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

        __forceinline Vertex* vertex(int i) const { return m_vertices[i]; }
        __forceinline hkVector4f position(int i) const { return m_vertices[i]->m_position; }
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

        template <typename QUERY>
        void processLeaf(QUERY& q, const NodeContext& leaf) const;
    };
};

struct NearestFeaturePolicy
{
    __forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf,
                                       const hkVector4f& point, hkSimdFloat32& distanceSquared)
    {
        return processLeaf((hkgpMeshBase::Triangle*)leaf.m_node->getData(), point, distanceSquared);
    }

    __forceinline hkUint32 processLeaf(hkgpMeshBase::Triangle* t, const hkVector4f& point, hkSimdFloat32& distanceSquared)
    {
        hkVector4f v[3] = { t->vertex(0)->m_position, t->vertex(1)->m_position, t->vertex(2)->m_position };
        hkVector4f projection, coordinates;
        const hkSimdFloat32 d2 = hkGeometryProcessing::squaredDistanceFromPointToTriangle(point, v[0], v[1], v[2], projection, &coordinates);
        if (d2 < distanceSquared)
        {
            distanceSquared = d2;
            m_normal = projection;
            m_coordinates = coordinates;
            m_nearestTriangle = t;
        }
        return 1;
    }

    hkVector4f m_normal;
    hkVector4f m_coordinates;
    hkgpMeshBase::Triangle* m_nearestTriangle;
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
    struct ClosestFromPointWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            this->m_query->processLeaf(leaf, m_point, m_distanceSquared);
        }

        hkVector4f m_point;
        hkSimdFloat32 m_distanceSquared;
        int m_selectResult;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;

// src: PC_PDB_2019 0x14195d3a0
template <>
template <>
void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::processLeaf<
    hkcdDynamicQueries64::ClosestFromPointWrapper<NearestFeaturePolicy> >(
    hkcdDynamicQueries64::ClosestFromPointWrapper<NearestFeaturePolicy>& q, const NodeContext& leaf) const
{
    q.processLeaf(leaf);
}
}   // namespace f4m_14195d3a0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14195daa0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14195daa0 {
// hkcdTreeQueries<Dynamic,64,0>::ClosestFromPointWrapper<NearestFeaturePolicy>::processLeaf<NodeContext> (hkgpMesh.cpp):
// forwards a leaf to the nearest-triangle policy with the wrapper's point and running squared distance.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkGeometryProcessing
{
    static hkSimdFloat32 squaredDistanceFromPointToTriangle(const hkVector4f& x, const hkVector4f& a, const hkVector4f& b,
                                                            const hkVector4f& c, hkVector4f& projection,
                                                            hkVector4f* barycentric);
};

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

        __forceinline Vertex* vertex(int i) const { return m_vertices[i]; }
        __forceinline hkVector4f position(int i) const { return m_vertices[i]->m_position; }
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

struct NearestFeaturePolicy
{
    __forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf,
                                       const hkVector4f& point, hkSimdFloat32& distanceSquared)
    {
        return processLeaf((hkgpMeshBase::Triangle*)leaf.m_node->getData(), point, distanceSquared);
    }

    __forceinline hkUint32 processLeaf(hkgpMeshBase::Triangle* t, const hkVector4f& point, hkSimdFloat32& distanceSquared)
    {
        hkVector4f v[3] = { t->vertex(0)->m_position, t->vertex(1)->m_position, t->vertex(2)->m_position };
        hkVector4f projection, coordinates;
        const hkSimdFloat32 d2 = hkGeometryProcessing::squaredDistanceFromPointToTriangle(point, v[0], v[1], v[2], projection, &coordinates);
        if (d2 < distanceSquared)
        {
            distanceSquared = d2;
            m_normal = projection;
            m_coordinates = coordinates;
            m_nearestTriangle = t;
        }
        return 1;
    }

    hkVector4f m_normal;
    hkVector4f m_coordinates;
    hkgpMeshBase::Triangle* m_nearestTriangle;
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
    struct ClosestFromPointWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf);

        hkVector4f m_point;
        hkSimdFloat32 m_distanceSquared;
        int m_selectResult;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;

// src: PC_PDB_2019 0x14195daa0
template <>
template <>
template <>
void hkcdDynamicQueries64::ClosestFromPointWrapper<NearestFeaturePolicy>::processLeaf<
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext>(
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf)
{
    this->m_query->processLeaf(leaf, m_point, m_distanceSquared);
}
}   // namespace f4m_14195daa0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
