// src/f4staging/f4blk_141810000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x1418110d0
namespace f4m_1418110d0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1418110d0
    void setSize(int n)
    {
        this->_setSize(Allocator::get(this), n);
    }

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

namespace hkGeometryProcessingInternals
{
    struct HashedEdgeValue
    {
        int m_a;
        int m_b;
        int m_value;
    };
}

template void hkArray<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int n);
}   // namespace f4m_1418110d0

// @f4 0x1418111d0
namespace f4m_1418111d0 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

class hkVector4f
{
public:
    __m128 m_quad;
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void setSize(int size, const Element& fill);
};

// src: PC_PDB_2019 0x1418111d0
template <>
void hkArray<hkVector4f, hkContainerHeapAllocator>::setSize(int size, const hkVector4f& fill)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        int newCapacity = (size < doubled) ? doubled : size;
        hkArrayUtil::_reserve(DAT_14382a4d0, this, newCapacity, sizeof(hkVector4f));
    }
    int count = size - m_size;
    hkVector4f* dest = m_data + m_size;
    for (int i = 0; i < count; ++i)
    {
        dest[i].m_quad = fill.m_quad;
    }
    m_size = size;
}
}   // namespace f4m_1418111d0

// @f4 0x141811320
namespace f4m_141811320 {
namespace hkcdDynamicTree {
template <class Index> struct CodecRaw {
    hkAabb m_aabb;
    Index m_parent, m_children[2];
    unsigned isInternal() const { return static_cast<unsigned>(m_children[0]); }
    void setAabb(const hkAabb &aabb) { m_aabb = aabb; }
    Index getChild(int side) const { return m_children[side]; }
    void include(const hkAabb &box) { m_aabb.includeAabb(box); }
    void getAabb(hkAabb &out) const { out = m_aabb; }
};
struct CodecRawUlong : CodecRaw<hkUlong> {};
struct AnisotropicMetric {
    struct MetricData {
        hkVector4f m_center, m_extent;
    };
    template <class Node>
    int metricSelect(const MetricData &, const Node *__restrict, const Node *__restrict) const;
};
template <class Node>
inline int AnisotropicMetric::metricSelect(const MetricData &metricData, const Node *__restrict x,
                                           const Node *__restrict y) const {
    hkVector4f cx, ex, cy, ey;
    hkAabb xAabb;
    x->getAabb(xAabb);
    hkAabb yAabb;
    y->getAabb(yAabb);
    xAabb.getCenter2(cx);
    xAabb.getExtents(ex);
    cx.sub(metricData.m_center);
    ex.add(metricData.m_extent);
    yAabb.getCenter2(cy);
    yAabb.getExtents(ey);
    cy.sub(metricData.m_center);
    ey.add(metricData.m_extent);
    const hkSimdFloat32 xCost = cx.lengthSquared<3>() * ex.horizontalAdd<3>();
    const hkSimdFloat32 yCost = cy.lengthSquared<3>() * ey.horizontalAdd<3>();
    return (xCost > yCost) ? 1 : 0;
}
template <int fixed, class Metric, class Node> struct DynamicStorage : Metric {
    hkArray<Node> m_nodes;
    hkUlong m_firstFree;
    hkResult reserveNodes(int);
    void releaseNode(hkUlong id) {
        *reinterpret_cast<hkUlong *>(&m_nodes[static_cast<int>(id)]) = m_firstFree;
        m_firstFree = id;
    }
    hkUlong allocateNode() {
        if (!m_firstFree)
            reserveNodes(1);
        hkUlong newNode = m_firstFree;
        m_firstFree = reinterpret_cast<const hkUlong *>(&m_nodes[static_cast<int>(m_firstFree)])[0];
        return newNode;
    }
};
struct DynamicStoragePtr : DynamicStorage<0, AnisotropicMetric, CodecRawUlong> {};
template <class Storage> struct Tree : Storage {
    unsigned m_numLeaves, m_path;
    hkUlong m_root;

    CodecRawUlong *getNode(hkUlong index) { return m_nodes.begin() + index; }
    hkUlong getIndex(const CodecRawUlong *n) const {
        return static_cast<hkUlong>(n - m_nodes.begin());
    }

  protected:
    __forceinline void internalInsert(hkUlong leafIndex, hkUlong insertionPoint,
                                      const hkAabb &leafAabb) {
        if (insertionPoint) {
            hkUlong branchIndex = allocateNode();
            CodecRawUlong *sibling = getNode(insertionPoint);
            CodecRawUlong *newParent = getNode(branchIndex);
            while (sibling->isInternal()) {
                MetricData metric;
                metric.m_center.setAdd(leafAabb.m_max, leafAabb.m_min);
                metric.m_extent.setSub(leafAabb.m_max, leafAabb.m_min);
                CodecRawUlong *children[2] = {getNode(sibling->getChild(0)),
                                              getNode(sibling->getChild(1))};
                sibling->include(leafAabb);
                sibling = children[metricSelect(metric, children[0], children[1])];
            }
            hkUlong parent = getIndex(newParent);
            if (sibling->m_parent) {
                hkUlong side = getNode(sibling->m_parent)->m_children[1] == getIndex(sibling);
                getNode(sibling->m_parent)->m_children[side] = parent;
            } else {
                m_root = parent;
            }
            newParent->m_parent = sibling->m_parent;
            newParent->m_children[0] = getIndex(sibling);
            newParent->m_children[1] = leafIndex;
            sibling->m_parent = parent;
            getNode(leafIndex)->m_parent = parent;
            hkAabb mergedAabb = sibling->m_aabb;
            mergedAabb.includeAabb(leafAabb);
            newParent->m_aabb = mergedAabb;
        } else {
            m_root = leafIndex;
            getNode(leafIndex)->m_parent = 0;
        }
    }
    __forceinline void internalInsert(hkUlong leafIndex, hkUlong insertionPoint) {
        const hkAabb leafAabb = getNode(leafIndex)->m_aabb;
        internalInsert(leafIndex, insertionPoint, leafAabb);
    }

  public:
    void update(hkUlong leaf, const hkAabb &aabb);
};
template <>
// src: PC_PDB_2019 0x141811320
void Tree<DynamicStoragePtr>::update(hkUlong leaf, const hkAabb &aabb) {
    CodecRawUlong *oldLeaf = getNode(leaf);
    const hkAabb oldBounds = oldLeaf->m_aabb;
    if (leaf != m_root) {
        CodecRawUlong *parent = getNode(oldLeaf->m_parent);
        CodecRawUlong *sibling = getNode(parent->m_children[1 - (parent->m_children[1] == leaf)]);
        if (parent->m_parent) {
            sibling->m_parent = parent->m_parent;
            hkUlong side = getNode(parent->m_parent)->m_children[1] == oldLeaf->m_parent;
            getNode(parent->m_parent)->m_children[side] = getIndex(sibling);
            releaseNode(oldLeaf->m_parent);
            CodecRawUlong *ancestor = getNode(sibling->m_parent);
            do {
                hkUlong next = ancestor->m_parent;
                CodecRawUlong *n = getNode(getIndex(ancestor));
                hkAabb combined;
                getNode(n->getChild(0))->getAabb(combined);
                combined.includeAabb(getNode(n->getChild(1))->m_aabb);
                n->setAabb(combined);
                if (combined.contains(oldBounds) || !next)
                    break;
                ancestor = getNode(next);
            } while (ancestor);
        } else {
            releaseNode(m_root);
            m_root = getIndex(sibling);
            sibling->m_parent = 0;
        }
    } else {
        m_root = 0;
    }
    getNode(leaf)->setAabb(aabb);
    internalInsert(leaf, m_root);
}
}
}   // namespace f4m_141811320

// @f4 0x141811850
namespace f4m_141811850 {
// src: PC_PDB_2019 0x141811850 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkBool
{
    hkBool() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_01
{
    hkBool_01() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x2];
};

struct hkBool_08
{
    hkBool_08() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_09
{
    hkBool_09() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
};

struct hkBool_0A
{
    hkBool_0A() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_0B
{
    hkBool_0B() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
};

struct hkBool_0C
{
    hkBool_0C() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_0D
{
    hkBool_0D() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_0E
{
    hkBool_0E() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x1];
};

namespace hkgpConvexHull {
class BuildConfig
{
public:
    BuildConfig();

    hkBool m_allowLowerDimensions;   // 00 hkBool
    hkBool_01 m_alwaysComputeProjectionPlane;   // 01 hkBool
    float m_minCosAngle;   // 04
    hkBool_08 m_setSourceIndices;   // 08 hkBool
    hkBool_09 m_buildIndices;   // 09 hkBool
    hkBool_0A m_buildMassProperties;   // 0A hkBool
    hkBool_0B m_sortInputs;   // 0B hkBool
    hkBool_0C m_internalInputs;   // 0C hkBool
    hkBool_0D m_checkForDegeneratedMassProperties;   // 0D hkBool
    hkBool_0E m_ensurePlaneEnclosing;   // 0E hkBool
};
}


hkgpConvexHull::BuildConfig::BuildConfig()
    : m_allowLowerDimensions(), m_alwaysComputeProjectionPlane(), m_minCosAngle(0.999989986f), m_setSourceIndices(), m_buildIndices(), m_buildMassProperties(), m_sortInputs(), m_internalInputs(), m_checkForDegeneratedMassProperties(), m_ensurePlaneEnclosing()
{
}
}   // namespace f4m_141811850

// @f4 0x141811880
namespace f4m_141811880 {
struct Object;

struct Object
{
    unsigned int m0; // +0x0
    unsigned char m4; // +0x4
    uint8_t pad5[0x3];
    void* m8; // +0x8
    unsigned short m10; // +0x10
};


Object* FUN_141811880(Object* apArg1)
{
    apArg1->m0 = 0xffffffff;
    apArg1->m4 = 1;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_141811880

// @f4 0x1418118a0
namespace f4m_1418118a0 {
// src: PC_PDB_2019 0x1418118a0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace hkgpConvexHull {
class AbsoluteScaleConfig
{
public:
    AbsoluteScaleConfig();

    struct { uint32_t unk00; } m_method;   // 00 hkgpConvexHull::AbsoluteScaleConfig::Method
    float m_minComDistance;   // 04
    float m_featurePreservationFactor;   // 08
};
}


hkgpConvexHull::AbsoluteScaleConfig::AbsoluteScaleConfig()
{
    m_method.unk00 = (uint32_t)0x1;
    m_minComDistance = 9.99999975e-06f;
    m_featurePreservationFactor = 0.0f;
}
}   // namespace f4m_1418118a0

// @f4 0x1418118c0
namespace f4m_1418118c0 {
// src: PC_PDB_2019 0x1418118c0 (declaration types; members are read and written at byte offsets)

extern uint32_t DAT_145b02960;
extern uint8_t DAT_142dcb148[];
extern "C" __declspec(dllimport) uint64_t __stdcall TlsGetValue(uint32_t);
uint8_t* FUN_141824240(uint8_t*);

uint64_t FUN_1418118c0(uint8_t* a0)
{
    uint8_t* v0;
    uint32_t t0;
    uint64_t r1;
    uint64_t t2;
    uint64_t t3;
    uint64_t r4;
    uint8_t* t5;
    uint8_t* r6;
    *(uint32_t*)(a0 + 0x8) = 0xffff0001u;
    *(uint64_t*)(a0) = (uint64_t)DAT_142dcb148;
    t0 = DAT_145b02960;
    r1 = TlsGetValue(t0);
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)r1 + 0x58);
    t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2);
    r4 = ((uint64_t (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x8))(t2, 0x1f0);
    t5 = *(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x8);
    if ((r4 != (uint64_t)0)) {
        r6 = FUN_141824240((uint8_t*)r4);
        v0 = r6;
    } else {
        v0 = 0;
    }
    *(uint64_t*)(a0 + 0x10) = (uint64_t)v0;
    *(uint64_t*)(v0 + 0x10) = (uint64_t)a0;
    *(uint64_t*)(a0 + 0x18) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x20) = (uint64_t)0;
    return (uint64_t)a0;
}
}   // namespace f4m_1418118c0

// @f4 0x141811930
namespace f4m_141811930 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142c4a7c0[];
extern uint8_t DAT_142dcb148[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141811b10(uint64_t);
extern void FUN_141824ce0(uint64_t);

void FUN_141811930(uint64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value1 = argument1[2];
  *argument1 = reinterpret_cast<uint64_t>(DAT_142dcb148);
  if (value1 != 0) {
    FUN_141824ce0((uint64_t)(value1));
    value2 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value2 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value2 + 0x58)), (uint64_t)(value1), (uint64_t)(0x1f0));
  }
  FUN_141811b10((uint64_t)(argument1));
  *argument1 = reinterpret_cast<uint64_t>(DAT_142c4a7c0);
  return;
}
}   // namespace f4m_141811930

// @f4 0x1418119e0
namespace f4m_1418119e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_141811b10(void*);
void FUN_14182d590(void*, int);

void FUN_1418119e0(Object* apArg1)
{
    FUN_14182d590(apArg1->m10, 0);
    FUN_141811b10(apArg1);
}
}   // namespace f4m_1418119e0

// @f4 0x141811a10
namespace f4m_141811a10 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object_141811a10;
struct Object2_141811a10;
struct Object3_141811a10;
struct hkgpConvexHull;
struct Object5_141811a10;
struct Object6_141811a10;

struct Object_141811a10
{
    uint8_t pad0[0x58];
    Object2_141811a10* m58; // +0x58
};

struct Object2_141811a10
{
    virtual void vf0();
    virtual void* vf1(int);
    virtual void* vf2(void*, int);
};

struct Object3_141811a10
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

struct hkgpConvexHull
{
    Object3_141811a10* clone() const;
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
    Object6_141811a10* m20; // +0x20
};

struct Object5_141811a10
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object6_141811a10
{
    virtual void vf0();
    virtual void* vf1();
};

extern int DAT_145b02960;
Object3_141811a10* FUN_1418118c0(void*);
void* FUN_141824ce0(void*);
Object5_141811a10* FUN_141827e60(void*);
extern "C" __declspec(dllimport) Object_141811a10* __stdcall TlsGetValue(int);

// src: PC_PDB_2019 0x141811a10
Object3_141811a10* hkgpConvexHull::clone() const
{
    Object_141811a10* result = (Object_141811a10*)TlsGetValue(DAT_145b02960);
    void* result2 = result->m58->vf1(0x28);
    Object3_141811a10* value5;
    if (result2 != 0)
    {
        Object3_141811a10* result3 = (Object3_141811a10*)FUN_1418118c0(result2);
        value5 = result3;
    }
    else
    {
        value5 = 0;
    }
    void* value10 = value5->m10;
    if (value5->m10 != 0)
    {
        void* value6 = value5->m10;
        FUN_141824ce0(value5->m10);
        Object_141811a10* result5 = (Object_141811a10*)TlsGetValue(DAT_145b02960);
        result5->m58->vf2(value6, 0x1f0);
        value10 = value6;
    }
    value5->m10 = 0;
    Object5_141811a10* result7 = (Object5_141811a10*)FUN_141827e60(this->m10);
    value5->m10 = result7;
    result7->m10 = value5;
    value5->m18 = this->m18;
    if (this->m20 != 0)
    {
        void* result8 = this->m20->vf1();
        value5->m20 = result8;
        return value5;
    }
    value5->m20 = 0;
    return value5;
}
}   // namespace f4m_141811a10

// @f4 0x141811b10
namespace f4m_141811b10 {
typedef void (*Callback2V)(uint64_t, uint64_t);

void FUN_141811b10(int64_t argument1)
{
  uint64_t *value1;

  value1 = *(uint64_t **)(argument1 + 0x20);
  if (value1 != (uint64_t *)0x0) {
    ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(1));
  }
  *(uint64_t *)(argument1 + 0x20) = 0;
  return;
}
}   // namespace f4m_141811b10

// @f4 0x141811b40
namespace f4m_141811b40 {
extern void FUN_14197f610(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141811b40(int64_t argument1,uint64_t argument2,uint64_t argument3,uint32_t *argument4)
{
  uint32_t *value1;

  value1 = *(uint32_t **)(argument1 + 0x10);
  *value1 = *argument4;
  value1[1] = argument4[1];
  value1[2] = argument4[2];
  value1[3] = argument4[3];
  FUN_14197f610((uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(0), (uint64_t)(0));
  return;
}
}   // namespace f4m_141811b40

// @f4 0x141811b90
namespace f4m_141811b90 {
struct hkStridedVertices
{
    const hkReal* m_vertices;
    int m_numVertices;
    int m_striding;
};

class hkgpConvexHull : public hkReferencedObject
{
public:
    struct BuildConfig;
    int build(const hkStridedVertices& vertices, const BuildConfig& config);
    int build(const hkVector4f* vertices, int numVertices, const BuildConfig& config);
};

// src: PC_PDB_2019 0x141811b90
int hkgpConvexHull::build(const hkStridedVertices& vertices, const BuildConfig& config)
{
    if (vertices.m_striding == sizeof(hkVector4f) && (reinterpret_cast<hkUlong>(vertices.m_vertices) & 15) == 0) {
        return build(reinterpret_cast<const hkVector4f*>(vertices.m_vertices), vertices.m_numVertices, config);
    } else {
        const hkReal* vertex = vertices.m_vertices;
        hkArrayBase<hkVector4f> positions;
        positions._setSize(hkContainerHeapAllocator::s_alloc, vertices.m_numVertices);
        for (int i = 0; i < vertices.m_numVertices; ++i) {
            positions[i].load<3, HK_IO_BYTE_ALIGNED>(vertex);
            positions[i].zeroComponent<3>();
            vertex = reinterpret_cast<const hkReal*>(reinterpret_cast<const char*>(vertex) + vertices.m_striding);
        }
        const int result = build(positions.getSize() ? positions.begin() : 0, positions.getSize(), config);
        positions._clearAndDeallocate(hkContainerHeapAllocator::s_alloc);
        return result;
    }
}
}   // namespace f4m_141811b90

// @f4 0x141811cf0
namespace f4m_141811cf0 {
struct Vec4_141811cf0
{
    uint32_t unk00;                   
    uint32_t unk04;                   
    uint32_t unk08;                   
    uint32_t unk0c;                   
};

struct TargetObject_141811cf0
{
    Vec4_141811cf0 vec00;             
    uint8_t unk10[0xf0];              
    __m128 vec100;                    
};

struct RootObject_141811cf0
{
    uint64_t unk00;                   
    uint64_t unk08;                   
    TargetObject_141811cf0* target;   
};

void FUN_14197f610(TargetObject_141811cf0* target, void* arg2, void* arg3, bool flag, void* extra);

void FUN_141811cf0(RootObject_141811cf0* root, void* arg2, void* arg3,
                   __m128* arg4, Vec4_141811cf0* arg5)
{
    root->target->vec00 = *arg5;
    root->target->vec100 = *arg4;
    FUN_14197f610(root->target, arg2, arg3, true, 0);
}
}   // namespace f4m_141811cf0
