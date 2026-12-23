// src/f4staging/f4blk_141840000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141846990
namespace f4m_141846990 {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator_1416dd8e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1416dd8e0 DAT_14382a4d0;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_141846990(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141846990

// @f4 0x141846e50
namespace f4m_141846e50 {
// src: placeholder name FUN_141846e50 (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkElemStub_141846e50 { char bytes[4]; };
struct hkArrayStub_141846e50 {
    hkElemStub_141846e50 *data; int size; int capacityAndFlags;
    hkElemStub_141846e50 *FUN_141846e50(int n);
};
hkElemStub_141846e50 *hkArrayStub_141846e50::FUN_141846e50(int n)
{
    int oldSize = size;
    int newSize = oldSize + n;
    int cap = capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int want = cap * 2;
        hkArrayUtil::_reserve(DAT_14382a4d0, this, newSize < want ? want : newSize, 4);
    }
    hkElemStub_141846e50 *p = data + oldSize;
    size += n;
    return p;
}
}   // namespace f4m_141846e50

// @f4 0x141846ec0
namespace f4m_141846ec0 {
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
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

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

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdSimdTree { 
struct Node
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
};
} 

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
    // src: PC_PDB_2019 0x141846ec0
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template hkcdSimdTree::Node* hkArray<hkcdSimdTree::Node, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace f4m_141846ec0

// @f4 0x141846f30
namespace f4m_141846f30 {
struct IntArray_141846f30
{
    int32_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t DAT_14382a4d0;

void FUN_1414d7200(void* lockBase, IntArray_141846f30* array, uint32_t allocatorTag);

int32_t* FUN_141846f30(IntArray_141846f30* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 4);

    int64_t index = (int64_t)(int32_t)array->size;
    int32_t* slot = array->data + index;
    array->size = (int32_t)array->size + 1;
    return slot;
}
}   // namespace f4m_141846f30

// @f4 0x141846f80
namespace f4m_141846f80 {
// src: PC_PDB_2019 (hkVector4f, reduced)
struct hkVector4f
{
    __m128 m_quad;
};

// src: PC_PDB_2019 (hkAabb)
class hkAabb
{
public:
    hkVector4f m_min;   // 00
    hkVector4f m_max;   // 10
};

// src: PC_PDB_2019 (hkcdSimdTree, reduced)
struct hkcdSimdTree
{
    // src: PC_PDB_2019 (hkcdSimdTree::Node: four child boxes, transposed)
    struct Node
    {
        __m128 m_lx;        // 00
        __m128 m_hx;        // 10
        __m128 m_ly;        // 20
        __m128 m_hy;        // 30
        __m128 m_lz;        // 40
        __m128 m_hz;        // 50
        int m_data[4];      // 60
    };

    void* m_unk00;          // 00
    Node* m_nodes;          // 08 (hkArray<Node> data)
    int m_nodesSize;        // 10
    int m_nodesCapacity;    // 14
};

// src: PC_PDB_2019 (hkcdDynamicSimdTree, reduced)
struct hkcdDynamicSimdTree : public hkcdSimdTree
{
    // src: PC_PDB_2019 (hkcdDynamicSimdTree::Location)
    struct Location
    {
        unsigned int m_parent : 30;
        unsigned int m_slot : 2;
    };

    int findInsertionPoint(const hkAabb& aabb, int nodeIndex) const;

    char unk18[0x238 - 0x18];
    Location* m_nodesParents;   // 238 (hkArray<Location> data)
};

// src: PC_PDB_2019 0x141846f80
int hkcdDynamicSimdTree::findInsertionPoint(const hkAabb& aabb, int nodeIndex) const
{
    __m128 aabbT[6];
    aabbT[0] = _mm_shuffle_ps(aabb.m_min.m_quad, aabb.m_min.m_quad, 0x00);
    aabbT[1] = _mm_shuffle_ps(aabb.m_min.m_quad, aabb.m_min.m_quad, 0x55);
    aabbT[2] = _mm_shuffle_ps(aabb.m_min.m_quad, aabb.m_min.m_quad, 0xaa);
    aabbT[3] = _mm_shuffle_ps(aabb.m_max.m_quad, aabb.m_max.m_quad, 0x00);
    aabbT[4] = _mm_shuffle_ps(aabb.m_max.m_quad, aabb.m_max.m_quad, 0x55);
    aabbT[5] = _mm_shuffle_ps(aabb.m_max.m_quad, aabb.m_max.m_quad, 0xaa);

    Location location = m_nodesParents[nodeIndex];
    while (location.m_parent) {
        const Node& parentNode = m_nodes[location.m_parent];
        __m128 cx = _mm_and_ps(_mm_cmple_ps(parentNode.m_lx, aabbT[0]), _mm_cmple_ps(aabbT[3], parentNode.m_hx));
        __m128 cy = _mm_and_ps(_mm_cmple_ps(parentNode.m_ly, aabbT[1]), _mm_cmple_ps(aabbT[4], parentNode.m_hy));
        __m128 cz = _mm_and_ps(_mm_cmple_ps(parentNode.m_lz, aabbT[2]), _mm_cmple_ps(aabbT[5], parentNode.m_hz));
        __m128 cxy = _mm_and_ps(cx, cy);
        __m128 cxyz = _mm_and_ps(cxy, cz);
        if (_mm_movemask_ps(cxyz) & (1 << location.m_slot))
            break;
        nodeIndex = location.m_parent;
        location = m_nodesParents[nodeIndex];
    }
    return nodeIndex;
}
}   // namespace f4m_141846f80
