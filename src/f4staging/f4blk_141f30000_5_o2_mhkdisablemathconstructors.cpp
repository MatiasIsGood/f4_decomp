// src/f4staging/f4blk_141f30000_5_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f35cc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f35cc0 {
// src: rebuilt from the listing and PDB layouts (hkcddynamictree.inl:255 remove, h:307 and inl:1119 internalRemove, inlined)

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
    struct CodecRawUint;
}
namespace hkcdDynamicTree {
    struct DynamicStorage32;
}
namespace hkcdDynamicTree {
    template<> struct CodecRaw<unsigned int>
    {
        hkAabb m_aabb;   // 0x0
        unsigned int m_parent;   // 0x20
        unsigned int m_children[2];   // 0x24
    };
}
namespace hkcdDynamicTree {
    struct CodecRawUint : public hkcdDynamicTree::CodecRaw<unsigned int>
    {
    };
}
namespace hkcdDynamicTree {
    struct AnisotropicMetric
    {
    };
}
namespace hkcdDynamicTree {
    template<> struct DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint> : public hkcdDynamicTree::AnisotropicMetric
    {
        hkArray<hkcdDynamicTree::CodecRawUint,hkContainerHeapAllocator> m_nodes;   // 0x0
        unsigned int m_firstFree;   // 0x10
    };
}
namespace hkcdDynamicTree {
    template<> struct DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint> : public hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint>
    {
    };
}
namespace hkcdDynamicTree {
    struct DynamicStorage32 : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint>
    {
    };
}
namespace hkcdDynamicTree {
    template<> struct Tree<hkcdDynamicTree::DynamicStorage32> : public hkcdDynamicTree::DynamicStorage32
    {
        unsigned int m_numLeaves;   // 0x18
        unsigned int m_path;   // 0x1c
        unsigned int m_root;   // 0x20
    };
}

namespace hkcdDynamicTree {
typedef Tree<DynamicStorage32> PtrTree;
typedef CodecRawUint Node;

static inline Node* getNode(PtrTree* t, unsigned int i) { return t->m_nodes.begin() + i; }
static inline unsigned int getIndex(PtrTree* t, const Node* n) { return (unsigned int)(n - t->m_nodes.begin()); }
static inline void releaseNode(PtrTree* t, unsigned int i) {
    *reinterpret_cast<unsigned int*>(&t->m_nodes[(int)i]) = t->m_firstFree;
    t->m_firstFree = i;
}
static inline int internalIndex(PtrTree* t, unsigned int parent, unsigned int child) {
    return getNode(t, parent)->m_children[1] == child;
}
static inline void replaceChild(PtrTree* t, unsigned int parent, unsigned int oldChild, unsigned int newChild) {
    getNode(t, parent)->m_children[internalIndex(t, parent, oldChild)] = newChild;
}
static inline hkBool32 updateContain(PtrTree* t, unsigned int index, const hkAabb& aabb) {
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

}

class hkcdDynamicAabbTree : public hkReferencedObject
{
public:
    void remove(unsigned int handle);   // the target
    hkBool m_shouldDeleteTree;   // 0x10
    void* m_treePtr;   // 0x18
};
// src: rebuilt from the listing and PDB layouts
void hkcdDynamicAabbTree::remove(unsigned int handle) {
    using namespace hkcdDynamicTree;
    PtrTree* t = (PtrTree*)m_treePtr;
    unsigned int leafIndex = handle;
    hkAabb aabb;
    aabb.m_min = getNode(t, leafIndex)->m_aabb.m_min;
    aabb.m_max = getNode(t, leafIndex)->m_aabb.m_max;
    if (leafIndex != t->m_root) {
        Node* lf = getNode(t, leafIndex);
        Node* parent = getNode(t, lf->m_parent);
        Node* sibling = getNode(t, parent->m_children[1 - internalIndex(t, lf->m_parent, leafIndex)]);
        if (parent->m_parent) {
            sibling->m_parent = parent->m_parent;
            replaceChild(t, parent->m_parent, lf->m_parent, getIndex(t, sibling));
            releaseNode(t, lf->m_parent);
            parent = getNode(t, sibling->m_parent);
            do {
                unsigned int newParent = parent->m_parent;
                unsigned int index = getIndex(t, parent);
                if (updateContain(t, index, aabb))
                    break;
                parent = newParent ? getNode(t, newParent) : 0;
            } while (parent);
        } else {
            releaseNode(t, t->m_root);
            t->m_root = getIndex(t, sibling);
            sibling->m_parent = 0;
        }
    } else {
        t->m_root = 0;
    }
    releaseNode(t, handle);
    --t->m_numLeaves;
}
}   // namespace f4m_141f35cc0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
