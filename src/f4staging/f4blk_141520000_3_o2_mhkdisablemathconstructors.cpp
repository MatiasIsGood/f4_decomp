// src/f4staging/f4blk_141520000_3_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141523970
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141523970 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree {
struct Codec32 {
    hkAabb m_aabb;
    // Free nodes link through the low halfword. Live nodes keep their links in W.
    hkUint16 nextFree() const { return reinterpret_cast<const hkUint16 *>(&m_aabb.m_min)[0]; }
    hkUint16 parent() const { return (hkUint16)m_aabb.m_min.getInt16W(); }
    void setParent(hkUint16 id) { m_aabb.m_min.setInt24W(id); }
    hkUint16 *children() { return reinterpret_cast<hkUint16 *>(&m_aabb.m_max.m_quad.m128_f32[3]); }
    void getUpperXYZ(hkVector4f &upper) const {
        const __m128i high = _mm_castps_si128(m_aabb.m_max.m_quad);
        upper.m_quad = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(high, 4), 4));
    }
    void getAabb(hkAabb &out) const {
        out.m_min = m_aabb.m_min;
        getUpperXYZ(out.m_max);
    }
    void include(const hkAabb &bounds) {
        hkAabb merged;
        merged.m_min.setMin(bounds.m_min, m_aabb.m_min);
        hkVector4f upper;
        getUpperXYZ(upper);
        hkVector4f &lowerBound = m_aabb.m_min;
        hkVector4f &upperBound = m_aabb.m_max;
        merged.m_max.setMax(bounds.m_max, upper);
        lowerBound.setXYZ(merged.m_min);
        upperBound.setXYZ(merged.m_max);
    }
    void setAabb(const hkAabb &bounds) {
        m_aabb.m_min.setXYZ(bounds.m_min);
        m_aabb.m_max.setXYZ(bounds.m_max);
    }
};
struct AnisotropicMetric {
    struct MetricData {
        hkVector4f m_center, m_extent;
    };
    template <class Node>
    __forceinline int metricSelect(const MetricData &leaf, const Node *a, const Node *b) const {
        hkAabb aabbA, aabbB;
        hkVector4f centerA, extentA, centerB, extentB;
        a->getAabb(aabbA);
        b->getAabb(aabbB);
        centerA.setAdd(aabbA.m_min, aabbA.m_max);
        aabbA.getExtents(extentA);
        centerA.sub(leaf.m_center);
        extentA.add(leaf.m_extent);
        centerB.setAdd(aabbB.m_min, aabbB.m_max);
        aabbB.getExtents(extentB);
        centerB.sub(leaf.m_center);
        extentB.add(leaf.m_extent);
        const hkSimdFloat32 costA = centerA.lengthSquared<3>() * extentA.horizontalAdd<3>();
        const hkSimdFloat32 costB = centerB.lengthSquared<3>() * extentB.horizontalAdd<3>();
        return (costA > costB) ? 1 : 0;
    }
};
template <int N, class Metric, class Codec> struct DynamicStorage : Metric {
    hkArray<Codec> m_nodes;
    hkUint16 m_firstFree;
    hkResult reserveNodes(int numAdditionalNodes);
    __forceinline hkUint16 allocateNode() {
        if (!m_firstFree)
            reserveNodes(1);
        const hkUint16 index = m_firstFree;
        m_firstFree = m_nodes[m_firstFree].nextFree();
        return index;
    }
    Codec *node(hkUint16 index) { return &m_nodes[index]; }
    hkUint16 indexOf(const Codec *n) const { return (hkUint16)(n - m_nodes.begin()); }
};
struct DynamicStorage16 : DynamicStorage<0, AnisotropicMetric, Codec32> {};
template <class Storage> struct Tree : Storage {
    int m_numLeaves, m_path;
    hkUint16 m_root;
    __forceinline hkUint16 insert(const hkAabb &aabb, hkUint16 data) {
        const hkUint16 leaf = allocateNode();
        Codec32 *added = node(leaf);
        added->children()[0] = 0;
        added->children()[1] = data;
        added->setAabb(aabb);
        hkAabb bounds;
        node(leaf)->getAabb(bounds);
        const hkUint16 root = m_root;
        if (root) {
            const hkUint16 branch = allocateNode();
            Codec32 *parent = node(branch);
            Codec32 *sibling = node(root);
            hkUint16 left;
            while ((left = sibling->children()[0]) != 0) {
                MetricData metric;
                metric.m_center.setAdd(bounds.m_max, bounds.m_min);
                metric.m_extent.setSub(bounds.m_max, bounds.m_min);
                Codec32 *children[2] = {node(left), node(sibling->children()[1])};
                sibling->include(bounds);
                sibling = children[metricSelect(metric, children[0], children[1])];
            }
            const hkUint16 parentId = indexOf(parent);
            if (sibling->parent()) {
                const hkUint16 previous = sibling->parent();
                const bool right = node(previous)->children()[1] == indexOf(sibling);
                node(previous)->children()[right] = parentId;
            } else {
                m_root = parentId;
            }
            parent->setParent(sibling->parent());
            parent->children()[0] = indexOf(sibling);
            parent->children()[1] = leaf;
            sibling->setParent(parentId);
            node(leaf)->setParent(parentId);
            hkAabb merged;
            sibling->getAabb(merged);
            merged.includeAabb(bounds);
            parent->setAabb(merged);
        } else {
            m_root = leaf;
            node(leaf)->setParent(0);
        }
        ++m_numLeaves;
        return leaf;
    }
};
struct DefaultTree32Storage : Tree<DynamicStorage16> {};
}
struct hknpDynamicCompoundShapeTree : hkcdDynamicTree::DefaultTree32Storage {};
struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<short, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;
class hknpShape;
struct hknpShapeInstance {
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<const hknpShape> m_shape;
    hkUint16 m_shapeTag, m_destructionTag;
    hkUint8 m_padding[30];
    void calculateAabb(hkAabb &aabbOut) const;
    void setLeafIndex(int id) { m_transform.getTranslation().setInt24W(id); }
};
struct hknpDynamicCompoundShapeData : hkReferencedObject {
    hknpDynamicCompoundShapeTree m_aabbTree;
};
template <class T> struct hkFreeListArrayElement {
    T m_pod;
};
template <class T, class Id, int Growth, class Operations> class hkFreeListArray {
    hkArray<hkFreeListArrayElement<T>> m_elements;
    int m_firstFree;

  public:
    T &operator[](Id id) { return m_elements[id.value()].m_pod; }
};
class hknpCompositeShape {
    char compositeState[96];
};
class hknpCompoundShape : public hknpCompositeShape {
  protected:
    hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance> m_instances;
    hkAabb m_aabb;
    hkBool m_isMutable;
    // The two signals are opaque here. Only their storage precedes the derived data.
    hkUint64 m_mutationSignals[2];
};
class hknpDynamicCompoundShape : public hknpCompoundShape {
    hknpDynamicCompoundShapeData *m_boundingVolumeData;

  protected:
    void addInstancesToBoundingVolume(const hknpShapeInstanceId *instanceIds, int numIds);
};
// src: PC_PDB_2019 0x141523970
void hknpDynamicCompoundShape::addInstancesToBoundingVolume(const hknpShapeInstanceId *instanceIds, int numIds) {
    for (int i = 0; i < numIds; ++i) {
        if (instanceIds[i].isValid()) {
            hknpShapeInstance &instance = m_instances[instanceIds[i]];
            hkAabb aabb;
            instance.calculateAabb(aabb);
            instance.setLeafIndex(m_boundingVolumeData->m_aabbTree.insert(aabb, instanceIds[i].value()));
        }
    }
}
}   // namespace f4m_141523970
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
