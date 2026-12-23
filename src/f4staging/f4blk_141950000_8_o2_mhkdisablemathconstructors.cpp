// src/f4staging/f4blk_141950000_8_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141958500
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141958500 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree {
struct CodecRawUlong {
    hkAabb m_aabb;
    hkUlong m_parent;
    hkUlong m_children[2];

    // Only the low 32 bits of the first child distinguish branches from leaves.
    bool isInternal() const { return static_cast<hkUint32>(m_children[0]) != 0; }
};

struct DynamicStoragePtr {
    typedef CodecRawUlong Node;
    hkArray<Node> m_nodes;
    hkUlong m_firstFree;
};
template <class Storage> struct Tree : Storage {
    hkUint32 m_numLeaves;
    hkUint32 m_path;
    hkUlong m_root;

    struct NodeContext {
        hkAabb m_aabb;
        const typename Storage::Node *m_node;
        hkUlong m_index;
    };

    __forceinline void setContextFromSlot(NodeContext &context, hkUlong index) const {
        context.m_index = index;
        context.m_node = this->m_nodes.begin() + index;
        context.m_aabb = context.m_node->m_aabb;
    }
};
} // namespace hkcdDynamicTree

typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> Tree;

class hkgpMeshBase {
  public:
    struct Triangle;
};
class hkgpMesh {
  public:
    struct TrianglePair {
        hkgpMeshBase::Triangle *m_a;
        hkgpMeshBase::Triangle *m_b;
    };
};

struct TrianglePairCollector {
    hkArray<hkgpMesh::TrianglePair> &m_pairs;
    __forceinline void processLeaves(const Tree::NodeContext &a, const Tree::NodeContext &b) {
        // In a leaf the second child holds the triangle pointer.
        hkgpMesh::TrianglePair &pair = m_pairs.expandOne();
        pair.m_a = reinterpret_cast<hkgpMeshBase::Triangle *>(a.m_node->m_children[1]);
        pair.m_b = reinterpret_cast<hkgpMeshBase::Triangle *>(b.m_node->m_children[1]);
    }
};

template <class T> struct hkLocalArray : hkArray<T> {
    __forceinline void popBackUnchecked() { --this->m_size; }
    T *m_localMemory;
    int m_initialCapacity;
};

namespace hkcdTreeQueriesStacks {
template <int Capacity, class Slot> struct Dynamic {
    hkLocalArray<Slot> m_stack;
    __forceinline const Slot &pop() {
        // Popping a pair changes the count but leaves its two indices intact.
        const Slot &slot = m_stack.back();
        m_stack.popBackUnchecked();
        return slot;
    }
    __forceinline void push(const Slot &slot) {
        Slot &dest = m_stack.expandOne();
        hkArrayUtil::constructWithArray(&dest, 1, &slot, hkTrait::TypeIsPod());
    }
};
} // namespace hkcdTreeQueriesStacks

template <template <int, class> class StackType, int Capacity, int Flags> struct hkcdTreeQueries {
    template <class A, class B> struct SlotPair {
        hkUlong m_nodeA, m_nodeB;
    };
    template <class Q> struct BaseWrapper {
        Q &m_query;
    };
    template <class Q> struct AllPairsWrapper : BaseWrapper<Q> {
        template <class C> __forceinline hkBool32 processNodes(const C &first, const C &second) const {
            return first.m_aabb.overlaps(second.m_aabb);
        }
    };
    template <class A, class B, class Stack, class Query>
    static void binary(bool, const A &, const B &, Stack &, Query &, const typename A::NodeContext *,
                       const typename B::NodeContext *);
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> Queries;
typedef Queries::SlotPair<Tree, Tree> Pair;
typedef hkcdTreeQueriesStacks::Dynamic<64, Pair> PairStack;
typedef Queries::AllPairsWrapper<TrianglePairCollector> PairQuery;

// src: PC_PDB_2019 0x141958500
template <> template <>
void Queries::binary<Tree, Tree, PairStack, PairQuery>(bool self, const Tree &treeA, const Tree &treeB,
                                                       PairStack &stackInstance, PairQuery &query,
                                                       const Tree::NodeContext *rootContextA,
                                                       const Tree::NodeContext *rootContextB) {
    if (bool((!treeA.m_root) | (!treeB.m_root)))
        return;

    const int stackBase = stackInstance.m_stack.getSize();
    Tree::NodeContext contextA, contextB;
    if (rootContextA)
        contextA = *rootContextA;
    else
        treeA.setContextFromSlot(contextA, treeA.m_root);
    if (rootContextB)
        contextB = *rootContextB;
    else
        treeB.setContextFromSlot(contextB, treeB.m_root);
    hkUlong slotA = contextA.m_index;
    hkUlong slotB = contextB.m_index;
    hkVector4Comparison upperRoot = contextB.m_aabb.m_min.lessEqual(contextA.m_aabb.m_max);
    hkVector4Comparison lowerRoot = contextA.m_aabb.m_min.lessEqual(contextB.m_aabb.m_max);
    hkVector4Comparison overlap;
    overlap.setAnd(lowerRoot, upperRoot);
    if (!self && !(overlap.allAreSet<hkVector4ComparisonMask::MASK_XYZ>() > 0))
        return;

    for (;;) {
        if (self && contextA.m_node == contextB.m_node) {
            if (contextA.m_node->isInternal()) {
                Tree::NodeContext children[2];
                treeA.setContextFromSlot(children[0], contextA.m_node->m_children[0]);
                treeA.setContextFromSlot(children[1], contextA.m_node->m_children[1]);
                Pair rr = {children[1].m_index, children[1].m_index};
                stackInstance.push(rr);
                const hkAabb left = children[0].m_aabb;
                if (left.overlaps(children[1].m_aabb) > 0) {
                    Pair lr = {children[0].m_index, children[1].m_index};
                    stackInstance.push(lr);
                }
                slotA = children[0].m_index;
                slotB = children[0].m_index;
                contextA = children[0];
                contextB = children[0];
                continue;
            }
        } else if (contextA.m_node->isInternal()) {
            Tree::NodeContext childrenA[2];
            treeA.setContextFromSlot(childrenA[0], contextA.m_node->m_children[0]);
            treeA.setContextFromSlot(childrenA[1], contextA.m_node->m_children[1]);
            if (contextB.m_node->isInternal()) {
                Tree::NodeContext childrenB[2];
                treeB.setContextFromSlot(childrenB[0], contextB.m_node->m_children[0]);
                treeB.setContextFromSlot(childrenB[1], contextB.m_node->m_children[1]);
                hkVector4Comparison lower00 = childrenA[0].m_aabb.m_min.lessEqual(childrenB[0].m_aabb.m_max);
                hkVector4Comparison upper00 = childrenB[0].m_aabb.m_min.lessEqual(childrenA[0].m_aabb.m_max);
                hkVector4Comparison overlap00;
                overlap00.setAnd(lower00, upper00);
                hkBool32 c00 = overlap00.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
                hkVector4Comparison lower01 = childrenA[0].m_aabb.m_min.lessEqual(childrenB[1].m_aabb.m_max);
                hkVector4Comparison upper01 = childrenB[1].m_aabb.m_min.lessEqual(childrenA[0].m_aabb.m_max);
                hkVector4Comparison overlap01;
                overlap01.setAnd(lower01, upper01);
                hkBool32 c01 = overlap01.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
                hkBool32 c10 = query.processNodes(childrenA[1], childrenB[0]);
                hkBool32 c11 = query.processNodes(childrenA[1], childrenB[1]);
                if (c11 > 0) {
                    Pair p11 = {childrenA[1].m_index, childrenB[1].m_index};
                    stackInstance.push(p11);
                }
                if (c10 > 0) {
                    Pair p10 = {childrenA[1].m_index, childrenB[0].m_index};
                    stackInstance.push(p10);
                }
                if (c01) {
                    Pair p01 = {childrenA[0].m_index, childrenB[1].m_index};
                    stackInstance.push(p01);
                }
                if (c00) {
                    Pair p00 = {childrenA[0].m_index, childrenB[0].m_index};
                    stackInstance.push(p00);
                }
            } else {
                const hkAabb boundsB = contextB.m_aabb;
                const hkAabb leftBoundsA = childrenA[0].m_aabb;
                hkVector4Comparison lower0 = leftBoundsA.m_min.lessEqual(boundsB.m_max);
                hkVector4Comparison upper0 = boundsB.m_min.lessEqual(leftBoundsA.m_max);
                hkVector4Comparison overlap0;
                overlap0.setAnd(lower0, upper0);
                hkBool32 c0 = overlap0.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
                hkVector4Comparison lower1 = childrenA[1].m_aabb.m_min.lessEqual(boundsB.m_max);
                hkVector4Comparison upper1 = boundsB.m_min.lessEqual(childrenA[1].m_aabb.m_max);
                hkVector4Comparison overlap1;
                overlap1.setAnd(lower1, upper1);
                hkBool32 c1 = overlap1.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
                if (c1 > 0) {
                    Pair p1 = {childrenA[1].m_index, slotB};
                    stackInstance.push(p1);
                }
                if (c0 > 0) {
                    Pair p0 = {childrenA[0].m_index, slotB};
                    stackInstance.push(p0);
                }
            }
        } else if (contextB.m_node->isInternal()) {
            Tree::NodeContext childrenB[2];
            treeB.setContextFromSlot(childrenB[0], contextB.m_node->m_children[0]);
            treeB.setContextFromSlot(childrenB[1], contextB.m_node->m_children[1]);
            hkBool32 c0 = query.processNodes(contextA, childrenB[0]);
            hkBool32 c1 = query.processNodes(contextA, childrenB[1]);
            if (c1 > 0) {
                Pair p1 = {slotA, childrenB[1].m_index};
                stackInstance.push(p1);
            }
            if (c0 > 0) {
                Pair p0 = {slotA, childrenB[0].m_index};
                stackInstance.push(p0);
            }
        } else {
            query.m_query.processLeaves(contextA, contextB);
        }
        if (stackInstance.m_stack.getSize() <= stackBase)
            break;
        const Pair &pair = stackInstance.pop();
        slotA = pair.m_nodeA;
        slotB = pair.m_nodeB;
        treeA.setContextFromSlot(contextA, slotA);
        treeB.setContextFromSlot(contextB, slotB);
    }
}
}   // namespace f4m_141958500
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
