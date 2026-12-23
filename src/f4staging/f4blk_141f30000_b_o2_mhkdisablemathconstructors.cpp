// src/f4staging/f4blk_141f30000_b_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f3b440
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f3b440 {
// src: rebuilt from the listing and PDB layouts
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace hkcdDynamicTree {
    template<class T0> struct Tree;
    template<class T0> struct CodecRaw;
    template<class T0> struct DefaultDynamicStorage;
    template<int V0, class T1, class T2> struct DynamicStorage;
    struct AnisotropicMetric;
    struct CodecRawUint;
    struct DynamicStorage32;
    template<> struct CodecRaw<unsigned int>
    {
        hkAabb m_aabb;   // 0x0
        unsigned int m_parent;   // 0x20
        unsigned int m_children[2];   // 0x24
    };
    struct CodecRawUint : public hkcdDynamicTree::CodecRaw<unsigned int>
    {
    };
    struct AnisotropicMetric
    {
    };
    template<> struct DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint> : public hkcdDynamicTree::AnisotropicMetric
    {
        hkArray<hkcdDynamicTree::CodecRawUint,hkContainerHeapAllocator> m_nodes;   // 0x0
        unsigned int m_firstFree;   // 0x10
    };
    template<> struct DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint> : public hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint>
    {
    };
    struct DynamicStorage32 : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint>
    {
    };
    template<> struct Tree<hkcdDynamicTree::DynamicStorage32> : public hkcdDynamicTree::DynamicStorage32
    {
    protected:
        unsigned int internalRemove(unsigned int leafIndex);   // the target
    public:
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

// src: rebuilt from the listing and PDB layouts (hkcddynamictree.inl internalRemove, leaf-aabb wrapper inlined)
unsigned int Tree<DynamicStorage32>::internalRemove(unsigned int leafIndex) {
    PtrTree* t = this;
    hkAabb aabb;
    aabb.m_min = getNode(t, leafIndex)->m_aabb.m_min;
    aabb.m_max = getNode(t, leafIndex)->m_aabb.m_max;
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
                unsigned int newParent = parent->m_parent;
                unsigned int index = getIndex(t, parent);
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
}   // namespace f4m_141f3b440
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f3b870
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f3b870 {
// src: rebuilt from the listing and PDB layouts (hkcdDynamicTree.inl optimizeIncremental, nextOptimizationNode/getAnscenstor/internalRemove/internalInsert inlined; idioms from work 141f35cc0 remove, 141f35170 insert, 141f3c350 update)
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::optimizeIncremental (0x141f3b870, 1345 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?optimizeIncremental@?$Tree@UDynamicStorage32@hkcdDynamicTree@@@hkcdDynamicTree@@QEAAXHH@Z
// signature:  public: void __cdecl hkcdDynamicTree::Tree<struct hkcdDynamicTree::DynamicStorage32>::optimizeIncremental(int,int)
// params:     int passes, int lookahead
// locals:     ins  (names only: the PDB facts carry no local types)
// inlined:    getNode, internalRemove, nextOptimizationNode, getAnscenstor, internalInsert
//   inlined callee candidates (same object file, by name): hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::internalRemove
// callee:     0x141696c00 hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint>::reserveNodes
// lines:      10 statement groups from the dev PDB line table (1.10.155 rva 0x1f3b860, identical)
//   +0x00..+0x00 hkcddynamictree.inl:311  0 ins  INLINED from hkcddynamictree.inl
//   +0x00..+0x7f hkcddynamictree.inl:312  31 ins  INLINED from hkcddynamictree.inl
//   +0x80..+0xd5 hkcddynamictree.inl:316  26 ins  INLINED from hkcddynamictree.inl
//   +0xd6..+0x271 hkcddynamictree.inl:317  117 ins  INLINED from hkcddynamictree.inl
//   +0x272..+0x275 hkcddynamictree.inl:318  2 ins  INLINED from hkcddynamictree.inl
//   +0x276..+0x2ab hkcddynamictree.inl:320  17 ins  INLINED from hkcddynamictree.inl
//   +0x2ac..+0x2ae hkcddynamictree.inl:321  1 ins  INLINED from hkcddynamictree.inl
//   +0x2af..+0x4e5 hkcddynamictree.inl:323  157 ins  calls ?reserveNodes@?$DynamicStorage@$0A@UAnisotropicMetric@hkcdDy  INLINED from hkcddynamictree.inl
//   +0x4e6..+0x532 hkcddynamictree.inl:324  12 ins  INLINED from hkcddynamictree.inl
//   +0x533..+0x540 hkcddynamictree.inl:326  5 ins  INLINED from hkcddynamictree.inl
//   statement order: 311 312 316 317 318 320 321 323 324 326
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: DAT_14382a4d0). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator DAT_14382a4d0
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkcdDynamicAabbTree.obj  (module hkcdDynamicAabbTree.obj, compiler 17.0.60610.1, build_diff identical, tier high)
// source:     Havok/Geometry/Internal/DataStructures/DynamicTree/hkcdDynamicAabbTree.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuGeometry/Internal/hkcdInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:83
// types:      7 defined here, 0 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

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
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h:23  (size 0x30)
    template<> struct CodecRaw<unsigned int>
    {
        hkAabb m_aabb;   // 0x0
        unsigned int m_parent;   // 0x20
        unsigned int m_children[2];   // 0x24
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h:80  (size 0x30)
    struct CodecRawUint : public hkcdDynamicTree::CodecRaw<unsigned int>
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreemetrics.h:84  (size 0x1)
    struct AnisotropicMetric
    {
        struct MetricData { hkVector4f m_center; hkVector4f m_extents; };   // PDB local type (hkcddynamictreemetrics.h); members inferred from metricInitialize
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:130  (size 0x18)
    template<> struct DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint> : public hkcdDynamicTree::AnisotropicMetric
    {
        hkResult reserveNodes(int numAdditionalNodes);   // callee 0x141696c00
        hkArray<hkcdDynamicTree::CodecRawUint,hkContainerHeapAllocator> m_nodes;   // 0x0
        unsigned int m_firstFree;   // 0x10
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:238  (size 0x18)
    template<> struct DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint> : public hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint>
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:256  (size 0x18)
    struct DynamicStorage32 : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint>
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:83  (size 0x28)
    template<> struct Tree<hkcdDynamicTree::DynamicStorage32> : public hkcdDynamicTree::DynamicStorage32
    {
        void optimizeIncremental(int passes, int lookahead);   // the target
        unsigned int m_numLeaves;   // 0x18
        unsigned int m_path;   // 0x1c
        unsigned int m_root;   // 0x20
    };
}

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 40 ? 1 : -1];
typedef char hkl_off0_m_numLeaves[offsetof(hkl_t0, m_numLeaves) == 24 ? 1 : -1];
typedef char hkl_off0_m_path[offsetof(hkl_t0, m_path) == 28 ? 1 : -1];
typedef char hkl_off0_m_root[offsetof(hkl_t0, m_root) == 32 ? 1 : -1];
typedef hkcdDynamicTree::DynamicStorage32 hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 24 ? 1 : -1];
typedef hkcdDynamicTree::CodecRawUint hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 48 ? 1 : -1];
typedef hkcdDynamicTree::CodecRaw<unsigned int> hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 48 ? 1 : -1];
typedef char hkl_off3_m_aabb[offsetof(hkl_t3, m_aabb) == 0 ? 1 : -1];
typedef char hkl_off3_m_parent[offsetof(hkl_t3, m_parent) == 32 ? 1 : -1];
typedef char hkl_off3_m_children[offsetof(hkl_t3, m_children) == 36 ? 1 : -1];
typedef hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint> hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 24 ? 1 : -1];
typedef hkcdDynamicTree::AnisotropicMetric hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 1 ? 1 : -1];
typedef hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint> hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 24 ? 1 : -1];
typedef char hkl_off6_m_nodes[offsetof(hkl_t6, m_nodes) == 0 ? 1 : -1];
typedef char hkl_off6_m_firstFree[offsetof(hkl_t6, m_firstFree) == 16 ? 1 : -1];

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
    hkVector4Comparison mincomp = u.m_min.lessEqual(aabb.m_min);
    hkVector4Comparison maxcomp = aabb.m_max.lessEqual(u.m_max);
    hkVector4Comparison both = maxcomp; both.setAnd(both, mincomp);
    return both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
}


typedef AnisotropicMetric::MetricData MetricData;
// hkcddynamictreemetrics.h:101 AnisotropicMetric::metricInitialize (PDB inlinee)
static inline void metricInitialize(const hkAabb& aabb, MetricData& data) {
    aabb.getCenter2(data.m_center);
    aabb.getExtents(data.m_extents);
}
// hkcddynamictreemetrics.h:108 AnisotropicMetric::metricSelect (PDB inlinee)
static inline int metricSelect(const MetricData& data, const Node* a, const Node* b) {
    hkAabb aabbA; aabbA.m_min = a->m_aabb.m_min; aabbA.m_max = a->m_aabb.m_max;
    hkAabb aabbB; aabbB.m_min = b->m_aabb.m_min; aabbB.m_max = b->m_aabb.m_max;
    hkVector4f cy, ey, ex, cx;
    aabbA.getCenter2(cx);
    aabbB.getCenter2(cy);
    aabbA.getExtents(ex);
    aabbB.getExtents(ey);
    cx.sub(data.m_center);
    cy.sub(data.m_center);
    ex.add(data.m_extents);
    ey.add(data.m_extents);
    return (ex.horizontalAdd<3>() * cx.lengthSquared<3>()) > (ey.horizontalAdd<3>() * cy.lengthSquared<3>()) ? 1 : 0;

}

static inline unsigned int getAnscenstor(PtrTree* t, unsigned int idx, int levels) {
    if (levels >= 0) {
        int k = levels;
        while (k != 0) {
            k--;
            unsigned int p = getNode(t, idx)->m_parent;
            if (!p) break;
            idx = p;
        }
    } else {
        idx = t->m_root;
    }
    return idx;
}

void Tree<DynamicStorage32>::optimizeIncremental(int passes, int lookahead) {
    PtrTree* t = this;
    if (passes > 0 && t->m_root && getNode(t, t->m_root)->m_children[0]) {
        int i = passes;
        do {
            unsigned int path = t->m_path++;
            Node* n = getNode(t, t->m_root);
            do {
                n = getNode(t, n->m_children[path & 1]);
                path = (path >> 1) | (path << 31);
            } while (n->m_children[0]);
            unsigned int ins = getIndex(t, n);
            unsigned int insertionPoint;
            {
                hkAabb aabb;
                aabb.m_min = getNode(t, ins)->m_aabb.m_min;
                aabb.m_max = getNode(t, ins)->m_aabb.m_max;
                if (ins != t->m_root) {
                    Node* lf = getNode(t, ins);
                    Node* parent = getNode(t, lf->m_parent);
                    Node* sibling = getNode(t, parent->m_children[1 - internalIndex(t, lf->m_parent, ins)]);
                    if (parent->m_parent) {
                        sibling->m_parent = parent->m_parent;
                        replaceChild(t, parent->m_parent, lf->m_parent, getIndex(t, sibling));
                        releaseNode(t, lf->m_parent);
                        parent = getNode(t, sibling->m_parent);
                        do {
                            unsigned int newParent = parent->m_parent;
                            unsigned int index = getIndex(t, parent);
                            if (updateContain(t, index, aabb)) {
                                insertionPoint = index;
                                goto removed;
                            }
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
                insertionPoint = t->m_root;
            }
removed:
            if (insertionPoint) {
                insertionPoint = getAnscenstor(t, insertionPoint, lookahead);
            }
            hkAabb leafAabb;
            leafAabb.m_min = getNode(t, ins)->m_aabb.m_min;
            leafAabb.m_max = getNode(t, ins)->m_aabb.m_max;
            if (insertionPoint) {
                if (t->m_firstFree == 0) t->reserveNodes(1);
                unsigned int newNode = t->m_firstFree;
                t->m_firstFree = *reinterpret_cast<unsigned int*>(&t->m_nodes[(int)newNode]);
                Node* newParent = getNode(t, newNode);
                Node* sibling = getNode(t, insertionPoint);
                unsigned int c0 = sibling->m_children[0];
                if (c0) {
                    MetricData metric;
                    metricInitialize(leafAabb, metric);
                    do {
                        Node* children[2];
                        children[0] = getNode(t, c0);
                        children[1] = getNode(t, sibling->m_children[1]);
                        sibling->m_aabb.includeAabb(leafAabb);
                        int sel = metricSelect(metric, children[0], children[1]);
                        sibling = children[sel];
                        c0 = sibling->m_children[0];
                    } while (c0);
                }
                unsigned int newParentIndex = getIndex(t, newParent);
                unsigned int sp = sibling->m_parent;
                if (sp) {
                    getNode(t, sp)->m_children[getNode(t, sp)->m_children[1] == getIndex(t, sibling)] = newParentIndex;
                } else {
                    t->m_root = newParentIndex;
                }
                newParent->m_parent = sibling->m_parent;
                newParent->m_children[0] = getIndex(t, sibling);
                newParent->m_children[1] = ins;
                sibling->m_parent = newParentIndex;
                getNode(t, ins)->m_parent = newParentIndex;
                hkAabb u;
                u.m_min = sibling->m_aabb.m_min; u.m_max = sibling->m_aabb.m_max;
                newParent->m_aabb.m_min.setMin(u.m_min, leafAabb.m_min);
                newParent->m_aabb.m_max.setMax(u.m_max, leafAabb.m_max);
            } else {
                t->m_root = ins;
                getNode(t, ins)->m_parent = 0;
            }
        } while (--i);
    }
}
}
}   // namespace f4m_141f3b870
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
