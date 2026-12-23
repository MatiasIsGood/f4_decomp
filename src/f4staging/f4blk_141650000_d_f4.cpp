// src/f4staging/f4blk_141650000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14165d250
namespace f4m_14165d250 {
namespace hkcdDynamicTree {
struct AnisotropicMetric {
    struct MetricData {
        hkVector4f m_center, m_extent;
        explicit MetricData(const hkAabb &box) {
            m_center.setAdd(box.m_max, box.m_min);
            m_extent.setSub(box.m_max, box.m_min);
        }
    };
    template <class Codec>
    int metricSelect(const MetricData &leaf, const Codec *a, const Codec *b) const {
        hkVector4f cx, cy, ex, ey;
        const hkAabb ax = a->m_aabb, ay = b->m_aabb;
        cx.setAdd(ax.m_max, ax.m_min);
        ax.getExtents(ex);
        cy.setAdd(ay.m_max, ay.m_min);
        ay.getExtents(ey);
        cx.sub(leaf.m_center);
        ex.add(leaf.m_extent);
        cy.sub(leaf.m_center);
        ey.add(leaf.m_extent);
        cx.mul(cx);
        cy.mul(cy);
        return ex.horizontalAdd<3>() * cx.horizontalAdd<3>() >
               ey.horizontalAdd<3>() * cy.horizontalAdd<3>();
    }
};
typedef hkUint32 NodeId;
template <class Index> struct CodecRaw {
    hkAabb m_aabb;
    Index m_parent;
    Index m_children[2];
};
struct CodecRawUint : CodecRaw<NodeId> {};
typedef CodecRawUint Node;
template <int N, class Metric, class Codec> struct DynamicStorage : Metric {
    hkArray<Codec> m_nodes;
    NodeId m_firstFree;
    DynamicStorage() : m_nodes(0) {}
    __forceinline void releaseAll() {
        m_nodes.clearAndDeallocate();
        m_firstFree = 0;
    }
    hkResult reserveNodes(int count);
    NodeId allocateNode() {
        if (!m_firstFree)
            reserveNodes(1);
        NodeId result = m_firstFree;
        // A free node stores its successor in the first word of its bounds.
        m_firstFree = *reinterpret_cast<const NodeId *>(&m_nodes[int(result)].m_aabb);
        return result;
    }
    Codec &node(NodeId id) { return m_nodes.begin()[id]; }
    NodeId id(const Codec *n) const { return NodeId(n - m_nodes.begin()); }
};
struct DynamicStorage32 : DynamicStorage<0, AnisotropicMetric, CodecRawUint> {};
template <class Storage> struct Tree : Storage {
    unsigned m_numLeaves, m_path;
    NodeId m_root;
    Tree() { clear(); }
    __forceinline void clear() {
        releaseAll();
        m_numLeaves = m_path = m_root = 0;
    }
    hkResult rebuildBranchSAH(unsigned, hkBool, int, int);
    template <class Other> void copyTo(Other &) const;
    __forceinline void insert(const hkAabb &aabb, unsigned data) {
        NodeId leaf = allocateNode();
        Node &entry = node(leaf);
        entry.m_children[0] = 0;
        entry.m_children[1] = data;
        entry.m_aabb = aabb;
        internalInsert(leaf, m_root);
        ++m_numLeaves;
    }
    __forceinline void internalInsert(NodeId leaf, NodeId insertionPoint) {
        hkAabb bounds = node(leaf).m_aabb;
        NodeId root = insertionPoint;
        if (root) {
            NodeId branch = allocateNode();
            Node *parent = &node(branch);
            Node *sibling = &node(root);
            NodeId left;
            while ((left = sibling->m_children[0]) != 0) {
                Node *children[2] = {&node(left), &node(sibling->m_children[1])};
                sibling->m_aabb.setUnion(sibling->m_aabb, bounds);
                AnisotropicMetric::MetricData metric(bounds);
                sibling = children[metricSelect(metric, children[0], children[1]) != 0];
            }
            NodeId parentId = id(parent);
            if (sibling->m_parent) {
                NodeId old = sibling->m_parent;
                const bool right = node(old).m_children[1] == id(sibling);
                node(old).m_children[right] = parentId;
            } else {
                m_root = parentId;
            }
            parent->m_parent = sibling->m_parent;
            parent->m_children[0] = id(sibling);
            parent->m_children[1] = leaf;
            sibling->m_parent = parentId;
            node(leaf).m_parent = parentId;
            const hkAabb siblingBounds = sibling->m_aabb;
            parent->m_aabb.setUnion(siblingBounds, bounds);
        } else {
            m_root = leaf;
            node(leaf).m_parent = 0;
        }
    }
};
} // namespace hkcdDynamicTree
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> DynamicTree;
namespace hkcdStaticTree {
struct Codec3Axis6 {
    hkUint8 m_xyz[3], m_hiData;
    hkUint16 m_loData;
};
class DynamicStorage6 {
  public:
    hkArray<Codec3Axis6> m_nodes;
};
template <class Storage> class Tree : public Storage {
  public:
    hkAabb m_domain;
    template <class Dynamic> void convertFromDynamicTree(const Dynamic &);
};
class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}
class hkcdSimdTree {
  public:
    hkArray<hkAabb> m_nodes;
    void clear();
    template <class Tree> void buildFromGenericTree(const Tree &);
};
struct hknpExternMeshShapeBuildContext : hkReferencedObject {
    hkUint8 m_buildState[0x48];
    hknpExternMeshShapeBuildContext();
};
struct hknpExternMeshShapeData : hkReferencedObject {
    hkcdStaticTree::DefaultTreeStorage6 m_tree;
    hkcdSimdTree m_simdTree;
    void *m_simdTreeData;
    hknpExternMeshShapeBuildContext *m_buildContext;
    hknpExternMeshShapeData();
};
class hknpExternMeshShapeGeometry : public hkReferencedObject {
  public:
    virtual int getNumTriangles() const = 0;
    virtual void getTriangleVertices(int, hkVector4f *) const = 0;
    virtual hkUint16 getTriangleShapeTag(int) const = 0;
    virtual bool isMutable() const = 0;
};
class hknpExternMeshShape {
  public:
    static hknpExternMeshShapeData *buildBoundingVolume(const hknpExternMeshShapeGeometry *, bool,
                                                        float, hkArray<int> *);
};
namespace hkcdTriangleUtil {
unsigned isDegenerate(hkVector4f const &, hkVector4f const &, hkVector4f const &,
                      hkSimdFloat32 const &);
}
extern void FUN_141696de0(hkArray<hkcdDynamicTree::Node> *, hkArray<hkcdDynamicTree::Node> &);

// src: PC_PDB_2019 0x14165d250
hknpExternMeshShapeData *
hknpExternMeshShape::buildBoundingVolume(const hknpExternMeshShapeGeometry *geometry,
                                         bool buildSimdTree, float tolerance,
                                         hkArray<int> *degenerateTriangles) {
    DynamicTree tree;
    const int numTriangles = geometry->getNumTriangles();
    hkSimdFloat32 epsilon;
    epsilon.setFromFloat(tolerance);
    tree.reserveNodes(numTriangles * 2);
    for (int i = 0; i < numTriangles; ++i) {
        hkVector4f vertices[3];
        geometry->getTriangleVertices(i, vertices);
        if (hkcdTriangleUtil::isDegenerate(vertices[0], vertices[1], vertices[2], epsilon)) {
            if (degenerateTriangles)
                degenerateTriangles->pushBack(i);
        } else {
            hkAabb bounds;
            bounds.m_min.setMin(vertices[0], vertices[1]);
            bounds.m_max.setMax(vertices[0], vertices[1]);
            bounds.m_min.setMin(bounds.m_min, vertices[2]);
            bounds.m_max.setMax(bounds.m_max, vertices[2]);
            tree.insert(bounds, i);
        }
    }
    {
        hkResult rebuilt = tree.rebuildBranchSAH(tree.m_root, true, 32, 16);
        if (rebuilt == HK_SUCCESS && tree.m_root) {
            DynamicTree compact;
            tree.copyTo(compact);
            FUN_141696de0(&compact.m_nodes, tree.m_nodes);
            unsigned freeNode = compact.m_firstFree;
            compact.m_firstFree = tree.m_firstFree;
            tree.m_firstFree = freeNode;
            tree.m_root = 1;
        }
    }
    hknpExternMeshShapeData *data = new hknpExternMeshShapeData;
    data->m_tree.convertFromDynamicTree(tree);
    data->m_simdTree.clear();
    if (buildSimdTree || geometry->isMutable())
        data->m_simdTree.buildFromGenericTree(data->m_tree);
    if (geometry->isMutable())
        data->m_buildContext = new hknpExternMeshShapeBuildContext;
    return data;
}
}   // namespace f4m_14165d250
