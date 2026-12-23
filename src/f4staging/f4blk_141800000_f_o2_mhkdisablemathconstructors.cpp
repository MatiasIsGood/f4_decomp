// src/f4staging/f4blk_141800000_f_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14180fac0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14180fac0 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: rebuilt from the listing and PDB layouts
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace hkcdDynamicTree {
    template<class T0> struct Tree;
}
namespace hkcdDynamicTree {
    template<class T0> struct CodecRaw;
}
namespace hkcdDynamicTree {
    template<class T0> struct DefaultDynamicStorage;
}
namespace hkcdDynamicTree {
    template<int V0, class T1, class T2> struct DynamicStorage;
}
namespace hkcdDynamicTree {
    struct AnisotropicMetric;
}
namespace hkcdDynamicTree {
    struct CodecRawUlong;
}
namespace hkcdDynamicTree {
    struct DynamicStoragePtr;
}
namespace hkcdDynamicTree {
    template<> struct CodecRaw<unsigned __int64>
    {
        hkAabb m_aabb;   // 0x0
        unsigned __int64 m_parent;   // 0x20
        unsigned __int64 m_children[2];   // 0x28
    };
}
namespace hkcdDynamicTree {
    struct CodecRawUlong : public hkcdDynamicTree::CodecRaw<unsigned __int64>
    {
    };
}
namespace hkcdDynamicTree {
    struct AnisotropicMetric
    {
    };
}
namespace hkcdDynamicTree {
    template<> struct DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUlong> : public hkcdDynamicTree::AnisotropicMetric
    {
        hkArray<hkcdDynamicTree::CodecRawUlong,hkContainerHeapAllocator> m_nodes;   // 0x0
        unsigned __int64 m_firstFree;   // 0x10
    };
}
namespace hkcdDynamicTree {
    template<> struct DefaultDynamicStorage<hkcdDynamicTree::CodecRawUlong> : public hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUlong>
    {
    };
}
namespace hkcdDynamicTree {
    struct DynamicStoragePtr : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUlong>
    {
    };
}
namespace hkcdDynamicTree {
    template<> struct Tree<hkcdDynamicTree::DynamicStoragePtr> : public hkcdDynamicTree::DynamicStoragePtr
    {
    protected:
        unsigned __int64 internalRemove(unsigned __int64 leafIndex);   // the target
    public:
        unsigned int m_numLeaves;   // 0x18
        unsigned int m_path;   // 0x1c
        unsigned __int64 m_root;   // 0x20
    };
}


namespace hkcdDynamicTree {
typedef Tree<DynamicStoragePtr> PtrTree;
typedef CodecRawUlong Node;

static inline Node* getNode(PtrTree* t, unsigned __int64 i) { return t->m_nodes.begin() + i; }
static inline unsigned __int64 getIndex(PtrTree* t, const Node* n) { return n - t->m_nodes.begin(); }
static inline void releaseNode(PtrTree* t, unsigned __int64 i) {
    *reinterpret_cast<unsigned __int64*>(&t->m_nodes[(int)i]) = t->m_firstFree;
    t->m_firstFree = i;
}
static inline int internalIndex(PtrTree* t, unsigned __int64 parent, unsigned __int64 child) {
    return getNode(t, parent)->m_children[1] == child;
}
static inline void replaceChild(PtrTree* t, unsigned __int64 parent, unsigned __int64 oldChild, unsigned __int64 newChild) {
    getNode(t, parent)->m_children[internalIndex(t, parent, oldChild)] = newChild;
}
static inline hkBool32 updateContain(PtrTree* t, unsigned __int64 index, const hkAabb& aabb) {
    Node* n = getNode(t, index);
    hkAabb u;
    u.m_min = getNode(t, n->m_children[0])->m_aabb.m_min;
    u.m_max = getNode(t, n->m_children[0])->m_aabb.m_max;
    const Node* c1 = getNode(t, n->m_children[1]);
    u.m_min.setMin(u.m_min, c1->m_aabb.m_min);
    u.m_max.setMax(u.m_max, c1->m_aabb.m_max);
    n->m_aabb = u;
    return u.contains(aabb);
}

// src: rebuilt from the listing and PDB layouts (hkcddynamictree.inl internalRemove)
unsigned __int64 Tree<DynamicStoragePtr>::internalRemove(unsigned __int64 leafIndex) {
    PtrTree* t = this;
    hkAabb aabb;
    aabb = getNode(t, leafIndex)->m_aabb;
    Node* leaf = getNode(t, leafIndex);
    if (leafIndex != m_root) {
        Node* parent = getNode(t, leaf->m_parent);
        Node* sibling = getNode(t, parent->m_children[1 - internalIndex(t, leaf->m_parent, leafIndex)]);
        if (parent->m_parent) {
            sibling->m_parent = parent->m_parent;
            replaceChild(t, parent->m_parent, leaf->m_parent, getIndex(t, sibling));
            releaseNode(t, leaf->m_parent);
            parent = getNode(t, sibling->m_parent);
            do {
                unsigned __int64 newParent = parent->m_parent;
                unsigned __int64 index = getIndex(t, parent);
                if (updateContain(t, index, aabb))
                    return index;
                parent = newParent ? getNode(t, newParent) : 0;
            } while (parent);
        } else {
            releaseNode(t, m_root);
            m_root = getIndex(t, sibling);
            sibling->m_parent = 0;
        }
    } else {
        m_root = 0;
    }
    return m_root;
}
}
}   // namespace f4m_14180fac0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14180fc60
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14180fc60 {
// src: rebuilt from the listing and PDB layouts
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace hkcdDynamicTree {
    template<class T0> struct Tree;
}
namespace hkcdDynamicTree {
    template<class T0> struct CodecRaw;
}
namespace hkcdDynamicTree {
    template<class T0> struct DefaultDynamicStorage;
}
namespace hkcdDynamicTree {
    template<int V0, class T1, class T2> struct DynamicStorage;
}
namespace hkcdDynamicTree {
    struct AnisotropicMetric;
}
namespace hkcdDynamicTree {
    struct CodecRawUlong;
}
namespace hkcdDynamicTree {
    struct DynamicStoragePtr;
}
namespace hkcdDynamicTree {
    template<> struct CodecRaw<unsigned __int64>
    {
        hkAabb m_aabb;   // 0x0
        unsigned __int64 m_parent;   // 0x20
        unsigned __int64 m_children[2];   // 0x28
    };
}
namespace hkcdDynamicTree {
    struct CodecRawUlong : public hkcdDynamicTree::CodecRaw<unsigned __int64>
    {
    };
}
namespace hkcdDynamicTree {
    struct AnisotropicMetric
    {
    };
}
namespace hkcdDynamicTree {
    template<> struct DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUlong> : public hkcdDynamicTree::AnisotropicMetric
    {
        hkArray<hkcdDynamicTree::CodecRawUlong,hkContainerHeapAllocator> m_nodes;   // 0x0
        unsigned __int64 m_firstFree;   // 0x10
    };
}
namespace hkcdDynamicTree {
    template<> struct DefaultDynamicStorage<hkcdDynamicTree::CodecRawUlong> : public hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUlong>
    {
    };
}
namespace hkcdDynamicTree {
    struct DynamicStoragePtr : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUlong>
    {
    };
}
namespace hkcdDynamicTree {
    template<> struct Tree<hkcdDynamicTree::DynamicStoragePtr> : public hkcdDynamicTree::DynamicStoragePtr
    {
    protected:
        unsigned __int64 internalRemove(unsigned __int64 leafIndex, hkAabb const & aabb);   // the target
    public:
        unsigned int m_numLeaves;   // 0x18
        unsigned int m_path;   // 0x1c
        unsigned __int64 m_root;   // 0x20
    };
}


namespace hkcdDynamicTree {
typedef Tree<DynamicStoragePtr> PtrTree;
typedef CodecRawUlong Node;

static inline Node* getNode(PtrTree* t, unsigned __int64 i) { return t->m_nodes.begin() + i; }
static inline unsigned __int64 getIndex(PtrTree* t, const Node* n) { return n - t->m_nodes.begin(); }
static inline void releaseNode(PtrTree* t, unsigned __int64 i) {
    *reinterpret_cast<unsigned __int64*>(&t->m_nodes[(int)i]) = t->m_firstFree;
    t->m_firstFree = i;
}
static inline int internalIndex(PtrTree* t, unsigned __int64 parent, unsigned __int64 child) {
    return getNode(t, parent)->m_children[1] == child;
}
static inline void replaceChild(PtrTree* t, unsigned __int64 parent, unsigned __int64 oldChild, unsigned __int64 newChild) {
    getNode(t, parent)->m_children[internalIndex(t, parent, oldChild)] = newChild;
}
static inline hkBool32 updateContain(PtrTree* t, unsigned __int64 index, const hkAabb& aabb) {
    Node* n = getNode(t, index);
    hkAabb u;
    u.m_min = getNode(t, n->m_children[0])->m_aabb.m_min;
    u.m_max = getNode(t, n->m_children[0])->m_aabb.m_max;
    const Node* c1 = getNode(t, n->m_children[1]);
    u.m_min.setMin(u.m_min, c1->m_aabb.m_min);
    u.m_max.setMax(u.m_max, c1->m_aabb.m_max);
    n->m_aabb = u;
    return u.contains(aabb);
}

// src: rebuilt from the listing and PDB layouts (hkcddynamictree.inl internalRemove)
unsigned __int64 Tree<DynamicStoragePtr>::internalRemove(unsigned __int64 leafIndex, const hkAabb& aabb) {
    PtrTree* t = this;
    if (leafIndex != m_root) {
        Node* leaf = getNode(t, leafIndex);
        Node* parent = getNode(t, leaf->m_parent);
        Node* sibling = getNode(t, parent->m_children[1 - internalIndex(t, leaf->m_parent, leafIndex)]);
        if (parent->m_parent) {
            sibling->m_parent = parent->m_parent;
            replaceChild(t, parent->m_parent, leaf->m_parent, getIndex(t, sibling));
            releaseNode(t, leaf->m_parent);
            parent = getNode(t, sibling->m_parent);
            do {
                unsigned __int64 newParent = parent->m_parent;
                unsigned __int64 index = getIndex(t, parent);
                if (updateContain(t, index, aabb))
                    return index;
                parent = newParent ? getNode(t, newParent) : 0;
            } while (parent);
        } else {
            releaseNode(t, m_root);
            m_root = getIndex(t, sibling);
            sibling->m_parent = 0;
        }
    } else {
        m_root = 0;
    }
    return m_root;
}
}
}   // namespace f4m_14180fc60
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
