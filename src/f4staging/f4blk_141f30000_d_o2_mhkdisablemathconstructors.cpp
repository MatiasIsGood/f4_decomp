// src/f4staging/f4blk_141f30000_d_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f3d1f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f3d1f0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const hkIntVector DAT_143830df0;

namespace hkcdStaticTree {
struct Codec3Axis {
  hkUint8 m_xyz[3];
  hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
  static __forceinline void unpack(const hkAabb &parent,
                                   const Codec3Axis &leftNode,
                                   const Codec3Axis &rightNode, hkAabb &leftOut,
                                   hkAabb &rightOut) {
    hkVector4f scale;
    scale.setSub(parent.m_max, parent.m_min);
    scale.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

    const hkIntVector &mask = DAT_143830df0;

    hkIntVector v0;
    v0.loadNotAligned<1>((const hkUint32 *)leftNode.m_xyz);
    v0.setSplit8To32(v0);
    hkIntVector hi0;
    hi0.setShiftRight32<4>(v0);
    hkIntVector lo0;
    lo0.setAnd(v0, mask);

    hkIntVector v1;
    v1.loadNotAligned<1>((const hkUint32 *)rightNode.m_xyz);
    v1.setSplit8To32(v1);
    hkIntVector hi1;
    hi1.setShiftRight32<4>(v1);
    hkIntVector lo1;
    lo1.setAnd(v1, mask);

    hkVector4f fLo0, fHi0, fLo1, fHi1;
    hi0.convertS32ToF32(fHi0);
    lo0.convertS32ToF32(fLo0);
    hi1.convertS32ToF32(fHi1);
    lo1.convertS32ToF32(fLo1);

    fLo0.mul(fLo0);
    fHi0.mul(fHi0);
    fLo1.mul(fLo1);
    fHi1.mul(fHi1);
    leftOut.m_min.setAddMul(parent.m_min, fHi0, scale);
    leftOut.m_max.setSubMul(parent.m_max, fLo0, scale);
    rightOut.m_min.setAddMul(parent.m_min, fHi1, scale);
    rightOut.m_max.setSubMul(parent.m_max, fLo1, scale);
  }
};

struct Codec3Axis6 : Codec3Axis {
  hkUint8 m_hiData;
  hkUint16 m_loData;
  hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
  __forceinline hkBool32 isInternal() const { return (hkInt8)m_hiData < 0; }
  __forceinline int getDelta() const {
    return m_loData | ((m_hiData & 0x7F) << 16);
  }
  __forceinline int getData() const { return m_loData | (m_hiData << 16); }
};

template <typename CODEC> struct DynamicStorage {
  typedef CODEC Codec;
  typedef int Handle;
  hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
  __forceinline int getNumNodes() const { return m_nodes.getSize(); }
  __forceinline const CODEC *getNode(int i, bool prefetch = true) const {
    (void)prefetch;
    return &m_nodes[i];
  }
};

class DynamicStorage6 : public DynamicStorage<Codec3Axis6> {};

template <typename STORAGE> class Tree : public STORAGE {
public:
  typedef typename STORAGE::Codec Codec;
  struct Slot {
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
    hkAabb m_aabb;
    hkPadSpu<int> m_index;
  };
  struct NodeContext : Slot {
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
    const Codec *m_node;
  };
  hkAabb m_domain;
  __forceinline bool isEmpty() const { return this->getNumNodes() == 0; }
  __forceinline void initializeRootContext(NodeContext &context,
                                           bool prefetch = true) const {
    context.m_aabb = m_domain;
    context.m_node = this->getNode(0, prefetch);
    context.m_index = 0;
  }
  __forceinline hkBool32 isInternal(const NodeContext &context) const {
    return context.m_node->isInternal();
  }
  __forceinline void setContextFromSlot(const Slot &slot, NodeContext &context,
                                        bool prefetch = true) const {
    context.m_aabb = slot.m_aabb;
    context.m_index = slot.m_index;
    context.m_node = this->getNode(slot.m_index, prefetch);
  }
  __forceinline void setSlotFromContext(const NodeContext &context,
                                        Slot &slot) const {
    slot = context;
  }
  __forceinline void fetchChildren(const NodeContext &parent,
                                   NodeContext *children,
                                   bool prefetch = true) const {
    const int leftIdx = (int)parent.m_index + 1;
    const int rightIdx = (int)parent.m_index + parent.m_node->getDelta() * 2;
    children[0].m_index = leftIdx;
    children[1].m_index = rightIdx;
    const Codec *left = this->getNode(leftIdx, prefetch);
    const Codec *right = this->getNode(rightIdx, prefetch);
    children[0].m_node = left;
    children[1].m_node = right;
    Codec3Axis::unpack(parent.m_aabb, *left, *right, children[0].m_aabb,
                       children[1].m_aabb);
  }
};
class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}

namespace hkcdAabbTreeQueries {
class AllPairsCollector {
public:
  virtual ~AllPairsCollector();
  virtual void addPair(hkUint32, const hkAabb &, hkUint32, const hkAabb &);
};
}

template <class Tree> struct WrappedAllPairsQuery {
  hkcdAabbTreeQueries::AllPairsCollector *m_collector;
  __forceinline void processLeaves(const typename Tree::NodeContext &a,
                                   const typename Tree::NodeContext &b) {
    m_collector->addPair(a.m_node->getData(), a.m_aabb,
                         b.m_node->getData(), b.m_aabb);
  }
};

namespace hkcdTreeQueriesStacks {
template <int Capacity, class Pair> struct Dynamic {
  hkArray<Pair> m_stack;
  template <class SlotA, class SlotB>
  __forceinline void push(const SlotA &a, const SlotB &b) {
    Pair &pair = m_stack.expandOne();
    pair.m_nodeA = a;
    pair.m_nodeB = b;
  }
  template <class SlotA, class SlotB>
  __forceinline void pop(SlotA &a, SlotB &b) {
    const Pair &pair = m_stack.back();
    m_stack.popBack();
    a = pair.m_nodeA;
    b = pair.m_nodeB;
  }
};
}

template <template <int, class> class StackType, int Capacity, int Flags>
struct hkcdTreeQueries {
  template <class A, class B> struct SlotPair {
    typename A::Slot m_nodeA;
    typename B::Slot m_nodeB;
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
  };
  template <class Q> struct AllPairsWrapper {
    Q &m_query;
    template <class A, class B>
    __forceinline hkBool32 processNodes(const A &a, const B &b) const {
      return a.m_aabb.overlaps(b.m_aabb);
    }
  };
  template <class A, class B, class Stack, class Query>
  static void binary(bool, const A &, const B &, Stack &, Query &,
                     const typename A::NodeContext *, const typename B::NodeContext *);
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> Queries;
typedef hkcdStaticTree::DefaultTreeStorage6 StaticTree;
typedef Queries::SlotPair<StaticTree, StaticTree> StaticPair;
typedef hkcdTreeQueriesStacks::Dynamic<64, StaticPair> PairStack;
typedef Queries::AllPairsWrapper<WrappedAllPairsQuery<StaticTree> > PairQuery;

// src: PC_PDB_2019 0x141f3d1f0
template <> template <>
void Queries::binary<StaticTree, StaticTree, PairStack, PairQuery>(
    bool self, const StaticTree &treeA, const StaticTree &treeB,
    PairStack &stackInstance, PairQuery &query,
    const StaticTree::NodeContext *rootContextA,
    const StaticTree::NodeContext *rootContextB) {
  StaticTree::NodeContext contextA, contextB;
  StaticTree::Slot slotA, slotB;
  if (treeA.isEmpty() | treeB.isEmpty())
    return;
  const int stackBase = stackInstance.m_stack.getSize();
  if (rootContextA)
    contextA = *rootContextA;
  else
    treeA.initializeRootContext(contextA);
  if (rootContextB)
    contextB = *rootContextB;
  else
    treeB.initializeRootContext(contextB);
  treeA.setSlotFromContext(contextA, slotA);
  treeB.setSlotFromContext(contextB, slotB);
  hkVector4Comparison upperRoot = contextB.m_aabb.m_min.lessEqual(contextA.m_aabb.m_max);
  hkVector4Comparison lowerRoot = contextA.m_aabb.m_min.lessEqual(contextB.m_aabb.m_max);
  hkVector4Comparison overlapRoot;
  overlapRoot.setAnd(lowerRoot, upperRoot);
  if (!self && !(overlapRoot.allAreSet<hkVector4ComparisonMask::MASK_XYZ>() > 0))
    return;

  for (;;) {
    if (self && contextA.m_node == contextB.m_node) {
      if (treeA.isInternal(contextA)) {
        StaticTree::NodeContext children[2];
        treeA.fetchChildren(contextA, children);
        stackInstance.push(children[1], children[1]);
        if (query.processNodes(children[0], children[1]) > 0)
          stackInstance.push(children[0], children[1]);
        treeA.setSlotFromContext(children[0], slotA);
        treeB.setSlotFromContext(children[0], slotB);
        contextA = children[0];
        contextB = children[0];
        continue;
      }
    } else if (treeA.isInternal(contextA)) {
      StaticTree::NodeContext childrenA[2];
      treeA.fetchChildren(contextA, childrenA);
      if (treeB.isInternal(contextB)) {
        StaticTree::NodeContext childrenB[2];
        treeB.fetchChildren(contextB, childrenB);
        hkBool32 c00 = query.processNodes(childrenA[0], childrenB[0]);
        hkBool32 c01 = query.processNodes(childrenA[0], childrenB[1]);
        hkBool32 c10 = query.processNodes(childrenA[1], childrenB[0]);
        hkBool32 c11 = query.processNodes(childrenA[1], childrenB[1]);
        if (c11 > 0)
          stackInstance.push(childrenA[1], childrenB[1]);
        if (c10 > 0)
          stackInstance.push(childrenA[1], childrenB[0]);
        if (c01)
          stackInstance.push(childrenA[0], childrenB[1]);
        if (c00)
          stackInstance.push(childrenA[0], childrenB[0]);
      } else {
        const hkAabb boundsA0 = childrenA[0].m_aabb;
        const hkAabb boundsB = contextB.m_aabb;
        hkBool32 c0 = boundsA0.overlaps(boundsB);
        const hkAabb boundsA1 = childrenA[1].m_aabb;
        hkBool32 c1 = boundsA1.overlaps(boundsB);
        if (c1 > 0)
          stackInstance.push(childrenA[1], slotB);
        if (c0 > 0)
          stackInstance.push(childrenA[0], slotB);
      }
    } else if (treeB.isInternal(contextB)) {
      StaticTree::NodeContext childrenB[2];
      treeB.fetchChildren(contextB, childrenB);
      const hkAabb boundsA = contextA.m_aabb;
      hkVector4Comparison lowerLeft = boundsA.m_min.lessEqual(childrenB[0].m_aabb.m_max);
      hkVector4Comparison upperLeft = childrenB[0].m_aabb.m_min.lessEqual(boundsA.m_max);
      hkVector4Comparison overlapLeft;
      overlapLeft.setAnd(lowerLeft, upperLeft);
      hkBool32 c0 = overlapLeft.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
      hkBool32 c1 = boundsA.overlaps(childrenB[1].m_aabb);
      if (c1 > 0)
        stackInstance.push(slotA, childrenB[1]);
      if (c0 > 0)
        stackInstance.push(slotA, childrenB[0]);
    } else {
      query.m_query.processLeaves(contextA, contextB);
    }
    if (stackInstance.m_stack.getSize() <= stackBase)
      break;
    stackInstance.pop(slotA, slotB);
    treeA.setContextFromSlot(slotA, contextA);
    treeB.setContextFromSlot(slotB, contextB);
  }
}
}   // namespace f4m_141f3d1f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
