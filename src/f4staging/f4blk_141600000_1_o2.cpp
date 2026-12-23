// src/f4staging/f4blk_141600000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <atomic>

// @f4 0x141601230
namespace f4m_141601230 {
struct HashSlot_141601230
{
    uint32_t value;
};

struct HashTable_141601230
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern uint64_t DAT_14382a4d0;

void FUN_1414d7140(HashSlot_141601230* slot, uint64_t* key, HashTable_141601230* table, int capacity, int mode);

HashSlot_141601230* FUN_141601230(HashTable_141601230* table, HashSlot_141601230* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, &DAT_14382a4d0, table, capacity, 0xc);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141601230

// @f4 0x141601290
namespace f4m_141601290 {
struct HashSlot_141601230;
struct HashTable_141601230;

struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
extern uint64_t DAT_14382a4d0;
void FUN_1414d7140(HashSlot_141601230*,uint64_t*,HashTable_141601230*,int,int);

HashSlot* FUN_141601290(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141601230*)slot, (uint64_t*)&DAT_14382a4d0, (HashTable_141601230*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141601290

// @f4 0x1416012f0
namespace f4m_1416012f0 {
struct HashSlot_141601230;
struct HashTable_141601230;

struct HashSlot_1416012f0
{
    uint32_t value;
};

struct HashTable_1416012f0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
extern uint64_t DAT_14382a4d0;
void FUN_1414d7140(HashSlot_141601230*,uint64_t*,HashTable_141601230*,int,int);

HashSlot_1416012f0* FUN_1416012f0(HashTable_1416012f0* table, HashSlot_1416012f0* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141601230*)slot, (uint64_t*)&DAT_14382a4d0, (HashTable_141601230*)table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1416012f0

// @f4 0x141601350
namespace f4m_141601350 {
struct HashSlot_141601230;
struct HashTable_141601230;

struct HashSlot_141601350
{
    uint32_t value;
};

struct HashTable_141601350
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern uint64_t DAT_14382a4d0;
void FUN_1414d7140(HashSlot_141601230*, uint64_t*, HashTable_141601230*, int, int);

HashSlot_141601350* FUN_141601350(HashTable_141601350* table, HashSlot_141601350* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(reinterpret_cast<HashSlot_141601230*>(slot), &DAT_14382a4d0, reinterpret_cast<HashTable_141601230*>(table), capacity, 0xc);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141601350

// @f4 0x1416013b0
namespace f4m_1416013b0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_1416013b0 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_1416013b0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1416013b0
template <>
hkResult hkArray<Elem_1416013b0, Alloc_1416013b0>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_1416013b0::get(), this, newCap, static_cast<int>(sizeof(Elem_1416013b0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1416013b0

// @f4 0x141601430
namespace f4m_141601430 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141601430 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141601430 {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141601430
template <>
void hkArray<Elem_141601430, Alloc_141601430>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141601430::get(), this, newCap, static_cast<int>(sizeof(Elem_141601430)));
    }
    m_size = n;
}
}   // namespace f4m_141601430

// @f4 0x141601490
namespace f4m_141601490 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141601490 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141601490 {
    uint8_t unk00[5];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141601490
template <>
void hkArray<Elem_141601490, Alloc_141601490>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141601490::get(), this, newCap, static_cast<int>(sizeof(Elem_141601490)));
    }
    m_size = n;
}
}   // namespace f4m_141601490

// @f4 0x141601650
namespace f4m_141601650 {
namespace hkcdDynamicTree {

struct Aabb {
    __m128 m_min;
    __m128 m_max;

    void setUnion(const Aabb& a, const Aabb& b) {
        __m128 maxA = a.m_max;
        __m128 minA = a.m_min;
        __m128 maxB = b.m_max;
        __m128 minB;
        minB = b.m_min;
        __m128 minVal = _mm_min_ps((a.m_min), minB);
        m_min = minVal;
        __m128 maxVal = _mm_max_ps(maxA, maxB);
        m_min = minVal;
        m_max = maxVal;
    }
};

struct CodecRawUint64 {
    Aabb m_aabb;
    uint64_t m_parent;
    uint64_t m_children[2];

    bool isLeaf() const {
        return static_cast<uint32_t>(m_children[0]) == 0;
    }
};

struct DynamicStoragePtr {
    CodecRawUint64* m_nodes;
    int m_size;
    int m_capacityAndFlags;
    uint64_t m_firstFree;

    CodecRawUint64* getNode(uint64_t handle) {
        return &m_nodes[handle];
    }

    uint64_t getIndex(const CodecRawUint64* node) const {
        return static_cast<uint64_t>(node - m_nodes);
    }

    void setChild(uint64_t parent, int idx, uint64_t child) {
        getNode(parent)->m_children[idx] = child;
    }
};

template <class Storage>
struct Tree : public Storage {
    uint32_t m_numLeaves;
    uint32_t m_path;
    uint64_t m_root;

    void updateAabbFromChildren(uint64_t handle) {
        CodecRawUint64* n = getNode(handle);
        const CodecRawUint64* c0 = getNode(n->m_children[0]);
        const CodecRawUint64* c1 = getNode(n->m_children[1]);
        auto t1 = c0->m_aabb;
        auto t2 = c1->m_aabb;
        n->m_aabb.setUnion(t1, t2);
    }

    uint64_t rotateRight(uint64_t node);
};

// src: PC_PDB_2019 0x141601650
template <>
uint64_t Tree<DynamicStoragePtr>::rotateRight(uint64_t node) {
    CodecRawUint64* n = getNode(node);
    if (n->isLeaf()) {
        return 0;
    }

    CodecRawUint64* l = getNode(n->m_children[0]);
    if (l->isLeaf()) {
        return 0;
    }

    CodecRawUint64* lr = getNode(l->m_children[1]);
    uint64_t parent = n->m_parent;

    lr->m_parent = getIndex(n);
    n->m_children[0] = getIndex(lr);
    n->m_parent = getIndex(l);
    l->m_children[1] = getIndex(n);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    l->m_parent = parent;

    updateAabbFromChildren(getIndex(n));
    updateAabbFromChildren(getIndex(l));

    if (parent != 0) {
        int childIndex = (getNode(parent)->m_children[1] == node) ? 1 : 0;
        setChild(parent, childIndex, getIndex(l));
    } else {
        m_root = getIndex(l);
    }

    return getIndex(l);
}

}
}   // namespace f4m_141601650

// @f4 0x141601fc0
namespace f4m_141601fc0 {
struct Object_141601fc0
{
    uint64_t unk00;            
    uint64_t unk08;            
};

struct Inner_141601fc0
{
    uint8_t unk00[0x12];       
    uint8_t bitCount;          
    uint8_t unk13[0x4d];       
    Object_141601fc0* buffer;  
};

struct Context_141601fc0
{
    uint64_t unk00;            
    Inner_141601fc0* inner;    
};

void FUN_14186f6a0(Object_141601fc0* buffer, Context_141601fc0* context, uint32_t field, bool flag);

void FUN_141601fc0(Context_141601fc0* context, uint32_t value, bool flag)
{
    Inner_141601fc0* inner = context->inner;
    uint8_t shift = 32 - inner->bitCount;
    uint32_t field = (value >> shift) & ((1u << inner->bitCount) - 1);
    FUN_14186f6a0(inner->buffer + 1, context + 1, field, flag);
}
}   // namespace f4m_141601fc0
