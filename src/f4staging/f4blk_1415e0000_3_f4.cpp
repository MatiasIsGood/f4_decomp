// src/f4staging/f4blk_1415e0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1415e34a0
namespace f4m_1415e34a0 {
namespace hkcdDynamicTree {
template <class Index> struct CodecRaw {
  hkAabb m_aabb;
  Index m_parent, m_children[2];
  const hkAabb &getAabb() const { return m_aabb; }
  Index getParent() const { return m_parent; }
  void setAabb(const hkAabb &bounds) { m_aabb = bounds; }
  void setParent(Index p) { m_parent = p; }
  void setChild(int i, Index v) { m_children[i] = v; }
  Index getChild(int i) const { return m_children[i]; }
  hkBool32 isInternal() const { return static_cast<hkBool32>(m_children[0]); }
};
struct CodecRawUlong : CodecRaw<hkUlong> {};
struct AnisotropicMetric {};
template <int Fixed, class Metric, class Node> struct DynamicStorage : Metric {
  hkArray<Node> m_nodes;
  hkUlong m_firstFree;
  hkResult reserveNodes(int);
  void releaseAll() {
    m_nodes.clearAndDeallocate();
    m_firstFree = 0;
  }
  hkUlong allocateNode() {
    if (!m_firstFree)
      reserveNodes(1);
    hkUlong result = m_firstFree;
    const Node &first = m_nodes[static_cast<int>(m_firstFree)];
    m_firstFree = *reinterpret_cast<const hkUlong *>(&first.m_aabb);
    return result;
  }
  void releaseNode(hkUlong id) {
    *reinterpret_cast<hkUlong *>(&m_nodes[static_cast<int>(id)]) = m_firstFree;
    m_firstFree = id;
  }
};
struct DynamicStoragePtr : DynamicStorage<0, AnisotropicMetric, CodecRawUlong> {
};
template <class Storage> struct Tree : Storage {
  unsigned m_numLeaves, m_path;
  hkUlong m_root;
  const CodecRawUlong *getNode(hkUlong index, bool useCache = true) const {
    return m_nodes.begin() + index;
  }
  CodecRawUlong *getNode(hkUlong index, bool useCache = true) {
    return m_nodes.begin() + index;
  }
  hkUlong next(hkUlong current, hkUlong root) {
    if (!current)
      return 0;
    if (getNode(current)->isInternal())
      return getNode(current)->m_children[0];
    hkUlong previous = current, parent = getNode(current)->m_parent;
    while (parent != root && getNode(parent)->m_children[1] == previous) {
      previous = parent;
      parent = getNode(previous)->m_parent;
    }
    hkUlong sibling = parent ? getNode(parent)->m_children[1] : previous;
    return parent == root && sibling == previous ? 0 : sibling;
  }
  __forceinline void collectNodes(hkUlong node, hkArray<hkUlong> &nodes) {
    if (node) {
      nodes.pushBack(node);
      if (getNode(node)->isInternal()) {
        for (hkUlong current = getNode(node)->m_children[0]; current;
             current = next(current, node))
          nodes.pushBack(current);
      }
    }
  }
  void cloneNode(hkUlong id, const CodecRawUlong &source) {
    hkAabb bounds = source.getAabb();
    CodecRawUlong *dest = getNode(id);
    hkUlong parent = source.getParent();
    hkUlong left = source.getChild(0);
    hkUlong right = source.getChild(1);
    dest->setAabb(bounds);
    dest->setParent(parent);
    dest->setChild(0, left);
    dest->setChild(1, right);
  }
  void clear() {
    Storage::releaseAll();
    m_root = 0;
    m_numLeaves = 0;
    m_path = 0;
  }
  void detachBranch(hkUlong node, hkUlong leafData, Tree &branchOut);
};
template <>
// src: PC_PDB_2019 0x1415e34a0
void Tree<DynamicStoragePtr>::detachBranch(hkUlong node, hkUlong leafData,
                                           Tree &branchOut) {
  branchOut.clear();
  hkArray<hkUlong> nodes;
  collectNodes(node, nodes);
  hkPointerMap<int, int> indexMap;
  indexMap.reserve(nodes.getSize());
  for (int i = 0; i < nodes.getSize(); ++i) {
    hkUlong oldIndex = nodes[i];
    hkUlong newIndex = branchOut.allocateNode();
    CodecRawUlong *nodePtr = getNode(oldIndex);
    int leaf = !nodePtr->isInternal();
    indexMap.insert(static_cast<int>(nodes[i]), static_cast<int>(newIndex));
    branchOut.cloneNode(newIndex, *nodePtr);
    branchOut.m_numLeaves += leaf;
    m_numLeaves -= leaf;
    if (i)
      releaseNode(oldIndex);
    else {
      ++m_numLeaves;
      nodePtr->setChild(1, leafData);
      nodePtr->setChild(0, 0);
      branchOut.m_root = newIndex;
    }
  }
  for (int i = 0; i < nodes.getSize(); ++i) {
    CodecRawUlong &n = *branchOut.getNode(
        indexMap.getValue(indexMap.findKey(static_cast<int>(nodes[i]))));
    n.setParent(indexMap.getWithDefault(static_cast<int>(n.getParent()), 0));
    if (n.isInternal()) {
      n.setChild(0, indexMap.getValue(
                        indexMap.findKey(static_cast<int>(n.getChild(0)))));
      n.setChild(1, indexMap.getValue(
                        indexMap.findKey(static_cast<int>(n.getChild(1)))));
    }
  }
}
} // namespace hkcdDynamicTree
}   // namespace f4m_1415e34a0
