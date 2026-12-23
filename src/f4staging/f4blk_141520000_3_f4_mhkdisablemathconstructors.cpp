// src/f4staging/f4blk_141520000_3_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1415231d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415231d0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree {
struct Codec32 {
    hkAabb m_aabb;
    // Free nodes link through the low halfword. Live nodes keep both children in W.
    hkUint16 nextFree() const { return reinterpret_cast<const hkUint16 *>(&m_aabb.m_min)[0]; }
    bool isLeaf() { return getChild(0) == 0; }
    hkUint16 getChild(int i) { return children()[i]; }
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
        extentA.setSub(aabbA.m_max, aabbA.m_min);
        centerA.sub(leaf.m_center);
        extentA.add(leaf.m_extent);
        centerB.setAdd(aabbB.m_min, aabbB.m_max);
        extentB.setSub(aabbB.m_max, aabbB.m_min);
        centerB.sub(leaf.m_center);
        extentB.add(leaf.m_extent);
        const hkSimdFloat32 distanceA = centerA.dot<3>(centerA);
        const hkSimdFloat32 costA = distanceA * extentA.horizontalAdd<3>();
        const hkSimdFloat32 distanceB = centerB.dot<3>(centerB);
        const hkSimdFloat32 costB = distanceB * extentB.horizontalAdd<3>();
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
    unsigned m_numLeaves, m_path;
    hkUint16 m_root;
    void compactIndices();
    hkResult rebuildBranchSAH(hkUint16 branch, hkBool minimize, int numBins, int bottomUpThreshold);

    __forceinline hkResult rebuildSAH() { return rebuildBranchSAH(m_root, true, 32, 16); }
    __forceinline hkUint16 next(hkUint16 branch, hkUint16 &current) {
        if (current) {
            hkUint16 left = node(current)->getChild(0);
            if (left) {
                return left;
            } else {
                hkUint16 parent = node(current)->parent();
                while (parent != branch && node(parent)->getChild(1) == current) {
                    current = parent;
                    parent = node(current)->parent();
                }
                hkUint16 right = parent ? node(parent)->getChild(1) : current;
                return parent == branch && right == current ? 0 : right;
            }
        }
        return 0;
    }
    __forceinline void collectLeaves(hkArray<hkUint16> &leaves) {
        const hkUint16 branch = m_root;
        if (!branch)
            return;
        if (!node(branch)->isLeaf()) {
            for (hkUint16 i = node(branch)->getChild(0); i; i = next(branch, i))
                if (node(i)->isLeaf())
                    leaves.pushBack(i);
        } else {
            leaves.pushBack(branch);
        }
    }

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
            while ((left = sibling->getChild(0)) != 0) {
                MetricData metric;
                metric.m_center.setAdd(bounds.m_min, bounds.m_max);
                metric.m_extent.setSub(bounds.m_max, bounds.m_min);
                Codec32 *children[2] = {node(left), node(sibling->getChild(1))};
                sibling->include(bounds);
                sibling = children[metricSelect(metric, children[0], children[1])];
            }
            const hkUint16 parentId = indexOf(parent);
            if (sibling->parent()) {
                const hkUint16 previous = sibling->parent();
                const bool right = node(previous)->getChild(1) == indexOf(sibling);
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
struct DefaultTree32Storage : Tree<DynamicStorage16> {
    DefaultTree32Storage();
};
} // namespace hkcdDynamicTree
struct hknpDynamicCompoundShapeTree : hkcdDynamicTree::DefaultTree32Storage {};
class __declspec(align(16)) hknpShape : public hkReferencedObject {
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    class hkRefCountedProperties *m_properties;
};
template <class T> struct hknpSparseCompactMap {
    hkUint32 m_secondaryKeyMask, m_sencondaryKeyBits;
    hkArray<hkUint16> m_primaryKeyToIndex;
    hkArray<T> m_valueAndSecondaryKeys;
};
class hknpCompositeShape : public hknpShape {
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
    hkUint32 m_shapeTagCodecInfo;
};
struct hknpShapeInstance {
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<const hknpShape> m_shape;
    hkUint16 m_shapeTag, m_destructionTag;
    hkUint8 tagData[4];
    hkUint8 m_isFree;
    hkUint8 m_padding[25];
    void calculateAabb(hkAabb &) const;
    __forceinline void setLeafIndex(int leaf) { m_transform.getTranslation().setInt24W(leaf); }
};
template <class T> struct hkFreeListArrayElement {
    T m_pod;
};
template <class T, class Handle, int Growth, class Operations> struct hkFreeListArray {
    hkArray<hkFreeListArrayElement<T>> m_elements;
    int m_firstFree;
    int getCapacity() const { return m_elements.getSize(); }
    const T &operator[](Handle handle) const { return m_elements[handle.value()].m_pod; }
};
struct hknpShapeSignals {
    struct ShapeMutatedSignal {
        void *m_slots;
    } m_shapeMutated;
    struct ShapeDestroyedSignal {
        void *m_slots;
    } m_shapeDestroyed;
};
typedef hkHandle<short, 32767, struct hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;
class hknpCompoundShape : public hknpCompositeShape {
  protected:
    hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance> m_instances;
    hkAabb m_aabb;
    hkBool m_isMutable;
    hknpShapeSignals m_mutationSignals;
};
struct hknpDynamicCompoundShapeData : hkReferencedObject {
    hknpDynamicCompoundShapeTree m_aabbTree;
};
class hknpDynamicCompoundShape : public hknpCompoundShape {
    hknpDynamicCompoundShapeData *m_boundingVolumeData;

  protected:
    void buildBoundingVolume();
    struct Iterator {
        const hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance> &instances;
        int index;
        Iterator(const hknpDynamicCompoundShape &s) : instances(s.m_instances), index(-1) { next(); }
        void next() {
            while (hkBool(++index < instances.getCapacity()))
                if (!instances.m_elements[static_cast<short>(index)].m_pod.m_isFree)
                    return;
            index = -1;
        }
        short getIndex() const { return static_cast<short>(index); }
        const hknpShapeInstance &get() const { return instances[hknpShapeInstanceId(getIndex())]; }
    };
};
template <class T> class hkLocalArray : public hkArray<T> {
  public:
    __forceinline hkLocalArray(int capacity) {
        m_initialCapacity = capacity;
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray() {
        if (m_localMemory == this->m_data) {
            this->m_size = 0;
        }
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

    T *m_localMemory;
    int m_initialCapacity;
};

static_assert(sizeof(hknpCompoundShape) == 192, "compound shape size");
static_assert(sizeof(hknpShapeInstance) == 128, "instance stride");
static_assert(sizeof(hknpDynamicCompoundShapeData) == 56, "bounding volume data size");

// src: PC_PDB_2019 0x1415231d0
void hknpDynamicCompoundShape::buildBoundingVolume() {
    hknpDynamicCompoundShapeTree &tree = (m_boundingVolumeData = new hknpDynamicCompoundShapeData)->m_aabbTree;
    tree.reserveNodes(2 * m_instances.getCapacity());
    if (m_instances.getCapacity() > 0) {
        int numInstances = 0;
        for (Iterator it(*this); it.index != -1; it.next()) {
            hkAabb aabb;
            it.get().calculateAabb(aabb);
            tree.insert(aabb, it.getIndex());
            ++numInstances;
        }
        if (tree.rebuildSAH() == HK_SUCCESS)
            tree.compactIndices();

        hkLocalArray<hkUint16> leaves(numInstances);
        tree.collectLeaves(leaves);
        for (int i = 0, count = leaves.getSize(); i < count; ++i) {
            const hkLong leaf = leaves[i];
            const short id = static_cast<short>(tree.m_nodes.begin()[leaf].getChild(1));
            m_instances.m_elements[id].m_pod.setLeafIndex(static_cast<int>(leaf));
        }
    }
}
}   // namespace f4m_1415231d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
