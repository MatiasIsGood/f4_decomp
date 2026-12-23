// src/f4staging/f4blk_141910000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x1419170a0
namespace f4m_1419170a0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1419170a0)

struct hkMemoryAllocator_1419170a0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1419170a0 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_1419170a0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1419170a0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1419170a0<Elem_1419170a0>;
}   // namespace f4m_1419170a0

// @f4 0x141917100
namespace f4m_141917100 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141917100)

struct hkMemoryAllocator_141917100 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141917100 {
    uint64_t f[64];
};

template <typename T>
struct hkArrayBase_141917100 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141917100& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141917100<Elem_141917100>;
}   // namespace f4m_141917100

// @f4 0x141917160
namespace f4m_141917160 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141917160)

struct hkMemoryAllocator_141917160 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141917160 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_141917160 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141917160& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141917160<Elem_141917160>;
}   // namespace f4m_141917160

// @f4 0x1419171c0
namespace f4m_1419171c0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1419171c0)

struct hkMemoryAllocator_1419171c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1419171c0 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_1419171c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1419171c0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1419171c0<Elem_1419171c0>;
}   // namespace f4m_1419171c0

// @f4 0x141917220
namespace f4m_141917220 {
// addr: 0x1414f8f70
// src: reasoned name -- Havok array expand-by-one for a 16-byte element type

class hkMemoryAllocator;

// Grows the array storage when it is full.
void FUN_1414d7200(hkMemoryAllocator& allocator, void* array, int elementSize);

struct hkVector4f1414f8f70 {
    float x;
    float y;
    float z;
    float w;
};

struct hkArrayBase1414f8f70 {
    hkVector4f1414f8f70* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hkVector4f1414f8f70& FUN_141917220(hkArrayBase1414f8f70* array, hkMemoryAllocator& allocator)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff)) {
        FUN_1414d7200(allocator, array, sizeof(hkVector4f1414f8f70));
    }
    return array->m_data[array->m_size++];
}
}   // namespace f4m_141917220

// @f4 0x141917270
namespace f4m_141917270 {
class hkMemoryAllocator;

struct hkAabb16;

// src: PC_PDB_2019 (hknpHybridAabbTree<KeyType, ValueType, AabbType>::Node)
template <class KeyType, class ValueType, class AabbType>
class hknpHybridAabbTree
{
public:
	struct Node;
};
typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node hknpHybridAabbTreeNode;

// src: PC_PDB_2019 (hkArrayUtil::_reserveMore)
struct hkArrayUtil
{
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

// Copy-constructs n elements in place (Havok's hkArrayUtil::construct).
template <class T>
inline void hkConstructElements(T* p, int n, const T& t)
{
	for (int i = 0; i < n; ++i)
		p[i] = t;
}

// src: PC_PDB_2019 (hkArrayBase<T>: data, size, capacity and flags)
template <class T>
class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3fffffff };

	void _pushBack(hkMemoryAllocator& alloc, const T& e);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141917270
template <class T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& e)
{
	if (m_size == (m_capacityAndFlags & CAPACITY_MASK))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	hkConstructElements(m_data + m_size, 1, e);
	m_size++;
}

template void hkArrayBase<const hknpHybridAabbTreeNode*>::_pushBack(hkMemoryAllocator& alloc, const hknpHybridAabbTreeNode* const& e);
}   // namespace f4m_141917270

// @f4 0x1419172c0
namespace f4m_1419172c0 {
// addr: 0x1418a6030
// src: reasoned from the exported symbol name and instruction flow

class hkMemoryAllocator;

struct hkArrayUtilBase_1418a6030 {};
struct hkArrayUtil : hkArrayUtilBase_1418a6030 {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

struct Entry_1418a6030
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray_1418a6030
{
    Entry_1418a6030* data;
    int32_t size;
    uint32_t sizeAndFlags;
};

void FUN_1419172c0(EntryArray_1418a6030* array, hkMemoryAllocator& allocator, const Entry_1418a6030* entry)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(allocator, array, 0x20);

    Entry_1418a6030* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace f4m_1419172c0

// @f4 0x141917320
namespace f4m_141917320 {
struct HashSlot_141917320
{
    uint32_t value;
};

struct HashTable_141917320
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_141917320* slot, void* key, HashTable_141917320* table, int capacity, int mode);

HashSlot_141917320* FUN_141917320(HashTable_141917320* table, HashSlot_141917320* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 0x200);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141917320

// @f4 0x141917370
namespace f4m_141917370 {
struct HashSlot_141917320;
struct HashTable_141917320;

struct HashSlot_141917370
{
    uint32_t value;
};

struct HashTable_141917370
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141917320*,void*,HashTable_141917320*,int,int);

HashSlot_141917370* FUN_141917370(HashTable_141917370* table, HashSlot_141917370* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141917320*)slot, key, (HashTable_141917320*)table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141917370

// @f4 0x1419173c0
namespace f4m_1419173c0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1419173c0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419173c0
template <>
hkResult hkArrayBase<Elem_1419173c0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1419173c0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1419173c0

// @f4 0x141917410
namespace f4m_141917410 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141917410 {
    uint8_t unk00[512];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141917410
template <>
void hkArrayBase<Elem_141917410>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141917410)));
    }
    m_size = n;
}
}   // namespace f4m_141917410

// @f4 0x141917470
namespace f4m_141917470 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141917470 {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141917470
template <>
void hkArrayBase<Elem_141917470>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141917470)));
    }
    m_size = n;
}
}   // namespace f4m_141917470

// @f4 0x1419174d0
namespace f4m_1419174d0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    void _setSize(hkMemoryAllocator& alloc, int n);
    void _reserveImpl(hkMemoryAllocator& alloc, int n) {
        const int cap = getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            hkArrayUtil::_reserve(alloc, this, cc, sizeof(T));
        }
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

struct hkAabb16 { uint16_t m_min[4]; uint16_t m_max[4]; };
template <class A, class B, class C> class hknpHybridAabbTree { public: struct PtrPair { void* m_a; void* m_b; }; };
typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair HPtrPair;

// src: PC_PDB_2019 0x1419174d0
template <>
void hkArrayBase<HPtrPair>::_setSize(hkMemoryAllocator& alloc, int n) {
    _reserveImpl(alloc, n);
    m_size = n;
}
}   // namespace f4m_1419174d0
