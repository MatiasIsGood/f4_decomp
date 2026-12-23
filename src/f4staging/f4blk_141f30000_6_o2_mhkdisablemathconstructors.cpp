// src/f4staging/f4blk_141f30000_6_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f36860
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f36860 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree {
template<class Index> struct CodecRaw {
    hkAabb m_aabb;
    Index m_parent;
    Index m_children[2];
};
struct CodecRawUint : CodecRaw<hkUint32> {};
struct DynamicStorage32 {
    typedef CodecRawUint Node;
    hkArray<Node> m_nodes;
    hkUint32 m_firstFree;
};

template<class Storage> struct Tree : Storage {
    hkUint32 m_numLeaves;
    hkUint32 m_path;
    hkUint32 m_root;

    struct NodeContext {
        hkAabb m_aabb;
        const typename Storage::Node* m_node;
        hkUint32 m_index;
    };

    __forceinline void setContextFromSlot(NodeContext& context, hkUint32 index) const {
        context.m_index = index;
        context.m_node = this->m_nodes.begin() + index;
        context.m_aabb = context.m_node->m_aabb;
    }
};
class DefaultTree48Storage : public Tree<DynamicStorage32> {};
}

namespace hkcdAabbTreeQueries {
class AllPairsCollector {
public:
    virtual ~AllPairsCollector();
    virtual void addPair(hkUint32, const hkAabb&, hkUint32, const hkAabb&);
};
}

template<class Tree> struct WrappedAllPairsQuery {
    hkcdAabbTreeQueries::AllPairsCollector* m_collector;
    __forceinline void processLeaves(const typename Tree::NodeContext& a, const typename Tree::NodeContext& b) {
        m_collector->addPair(a.m_node->m_children[1], a.m_aabb, b.m_node->m_children[1], b.m_aabb);
    }
};

template<class T> struct hkLocalArray : hkArray<T> {
    __forceinline void popBackUnchecked() { --this->m_size; }
    T* m_localMemory;
    int m_initialCapacity;
};

namespace hkcdTreeQueriesStacks {
template<int Capacity, class Slot> struct Dynamic {
    hkLocalArray<Slot> m_stack;
    __forceinline const Slot& pop() {
        const Slot& slot = m_stack.back();
        m_stack.popBackUnchecked();
        return slot;
    }
    __forceinline void push(const Slot& slot) {
        Slot& dest = m_stack.expandOne();
        hkArrayUtil::constructWithArray(&dest, 1, &slot, hkTrait::TypeIsPod());
    }
};
}

template<template<int, class> class StackType, int Capacity, int Flags>
struct hkcdTreeQueries {
    template<class A, class B> struct SlotPair {
        hkUint32 m_nodeA, m_nodeB;
    };
    template<class Q> struct BaseWrapper {
        Q& m_query;
    };
    template<class Q> struct AllPairsWrapper : BaseWrapper<Q> {
        template<class C> __forceinline hkBool32 processNodes(const C& first, const C& second) const {
            return first.m_aabb.overlaps(second.m_aabb);
        }
    };
    template<class A, class B, class Stack, class Query>
    static void binary(bool, const A&, const B&, Stack&, Query&,
                       const typename A::NodeContext*, const typename B::NodeContext*);
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> Queries;
typedef hkcdDynamicTree::DefaultTree48Storage Tree48;
typedef Queries::SlotPair<Tree48, Tree48> Pair;
typedef hkcdTreeQueriesStacks::Dynamic<64, Pair> PairStack;
typedef Queries::AllPairsWrapper<WrappedAllPairsQuery<Tree48> > PairQuery;

// src: PC_PDB_2019 0x141f36860
template<> template<>
void Queries::binary<Tree48, Tree48, PairStack, PairQuery>(
    bool self, const Tree48& treeA, const Tree48& treeB, PairStack& stackInstance, PairQuery& query,
    const Tree48::NodeContext* rootContextA, const Tree48::NodeContext* rootContextB)
{
    if (bool((!treeA.m_root) | (!treeB.m_root)))
        return;

    const int stackBase = stackInstance.m_stack.getSize();
    Tree48::NodeContext contextA, contextB;
    if (rootContextA)
        contextA = *rootContextA;
    else
        treeA.setContextFromSlot(contextA, treeA.m_root);
    if (rootContextB)
        contextB = *rootContextB;
    else
        treeB.setContextFromSlot(contextB, treeB.m_root);
    hkUint32 slotA = contextA.m_index;
    hkUint32 slotB = contextB.m_index;
    if (!self && !(query.processNodes(contextB, contextA) > 0))
        return;

    for (;;) {
        if (self && contextA.m_node == contextB.m_node) {
            if (contextA.m_node->m_children[0]) {
                Tree48::NodeContext children[2];
                treeA.setContextFromSlot(children[0], contextA.m_node->m_children[0]);
                treeA.setContextFromSlot(children[1], contextA.m_node->m_children[1]);
                Pair rr = { children[1].m_index, children[1].m_index };
                stackInstance.push(rr);
                if (query.processNodes(children[0], children[1]) > 0) {
                    Pair lr = { children[0].m_index, children[1].m_index };
                    stackInstance.push(lr);
                }
                slotA = children[0].m_index;
                slotB = children[0].m_index;
                contextA = children[0];
                contextB = children[0];
                continue;
            }
        } else if (contextA.m_node->m_children[0]) {
            Tree48::NodeContext childrenA[2];
            treeA.setContextFromSlot(childrenA[0], contextA.m_node->m_children[0]);
            treeA.setContextFromSlot(childrenA[1], contextA.m_node->m_children[1]);
            if (contextB.m_node->m_children[0]) {
                Tree48::NodeContext childrenB[2];
                treeB.setContextFromSlot(childrenB[0], contextB.m_node->m_children[0]);
                treeB.setContextFromSlot(childrenB[1], contextB.m_node->m_children[1]);
                hkBool32 c00 = query.processNodes(childrenA[0], childrenB[0]);
                hkBool32 c01 = query.processNodes(childrenA[0], childrenB[1]);
                hkBool32 c10 = query.processNodes(childrenA[1], childrenB[0]);
                hkBool32 c11 = query.processNodes(childrenA[1], childrenB[1]);
                if (c11 > 0) {
                    Pair p11 = { childrenA[1].m_index, childrenB[1].m_index };
                    stackInstance.push(p11);
                }
                if (c10 > 0) {
                    Pair p10 = { childrenA[1].m_index, childrenB[0].m_index };
                    stackInstance.push(p10);
                }
                if (c01) {
                    Pair p01 = { childrenA[0].m_index, childrenB[1].m_index };
                    stackInstance.push(p01);
                }
                if (c00) {
                    Pair p00 = { childrenA[0].m_index, childrenB[0].m_index };
                    stackInstance.push(p00);
                }
            } else {
                hkBool32 c0 = query.processNodes(childrenA[0], contextB);
                hkBool32 c1 = query.processNodes(childrenA[1], contextB);
                if (c1 > 0) {
                    Pair p1 = { childrenA[1].m_index, slotB };
                    stackInstance.push(p1);
                }
                if (c0 > 0) {
                    Pair p0 = { childrenA[0].m_index, slotB };
                    stackInstance.push(p0);
                }
            }
        } else if (contextB.m_node->m_children[0]) {
            Tree48::NodeContext childrenB[2];
            treeB.setContextFromSlot(childrenB[0], contextB.m_node->m_children[0]);
            treeB.setContextFromSlot(childrenB[1], contextB.m_node->m_children[1]);
            hkBool32 c0 = query.processNodes(contextA, childrenB[0]);
            hkBool32 c1 = query.processNodes(contextA, childrenB[1]);
            if (c1 > 0) {
                Pair p1 = { slotA, childrenB[1].m_index };
                stackInstance.push(p1);
            }
            if (c0 > 0) {
                Pair p0 = { slotA, childrenB[0].m_index };
                stackInstance.push(p0);
            }
        } else {
            query.m_query.processLeaves(contextA, contextB);
        }
        if (stackInstance.m_stack.getSize() <= stackBase)
            break;
        const Pair& pair = stackInstance.pop();
        slotA = pair.m_nodeA;
        slotB = pair.m_nodeB;
        treeA.setContextFromSlot(contextA, slotA);
        treeB.setContextFromSlot(contextB, slotB);
    }
}
}   // namespace f4m_141f36860
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
