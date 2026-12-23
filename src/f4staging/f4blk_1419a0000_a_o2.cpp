// src/f4staging/f4blk_1419a0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1419aa420
namespace f4m_1419aa420 {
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
    ~hkArray();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
struct Match { int m_a; int m_b; };

// src: PC_PDB_2019 0x1419aa420
template <>
hkArray<Match, hkContainerHeapAllocator>::~hkArray() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace f4m_1419aa420

// @f4 0x1419aa480
namespace f4m_1419aa480 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419aa480)

struct hkMemoryAllocator_1419aa480 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419aa480 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1419aa480 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419aa480*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419aa480<Elem_1419aa480>;
}   // namespace f4m_1419aa480

// @f4 0x1419aa4e0
namespace f4m_1419aa4e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419aa4e0)

struct hkMemoryAllocator_1419aa4e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419aa4e0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1419aa4e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419aa4e0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419aa4e0<Elem_1419aa4e0>;
}   // namespace f4m_1419aa4e0

// @f4 0x1419aa570
namespace f4m_1419aa570 {
class MemoryAllocator_1419aa570 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct List_1419aa570 {
    void* data;             
    uint32_t size;          
    uint32_t capacity;      
};

struct Container_1419aa570 {
    uint8_t unk00[0x20];
    List_1419aa570 list20;  
    List_1419aa570 list30;  
    List_1419aa570 list40;  
    List_1419aa570 list50;  
};

extern uint32_t DAT_14382a4d0;

static inline MemoryAllocator_1419aa570* Allocator_1419aa570()
{
    return reinterpret_cast<MemoryAllocator_1419aa570*>(reinterpret_cast<uint8_t*>(&DAT_14382a4d0));
}

static inline void FreeList_1419aa570(List_1419aa570& list)
{
    uint32_t capacity = list.capacity;
    list.size = 0;
    if ((int)capacity >= 0)
        Allocator_1419aa570()->unk20(list.data, (capacity & 0x3fffffff) * 16);
    list.data = 0;
    list.capacity = 0x80000000;
}

void FUN_1419aa570(Container_1419aa570* container)
{
    FreeList_1419aa570(container->list50);
    FreeList_1419aa570(container->list40);
    FreeList_1419aa570(container->list30);
    FreeList_1419aa570(container->list20);
}
}   // namespace f4m_1419aa570

// @f4 0x1419aa670
namespace f4m_1419aa670 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* memory, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* memory, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get()
    {
        return DAT_14382a4d0;
    }
};

struct hkResult
{
    int m_enum;
    hkResult& operator=(const hkResult&);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElems, int elemSize);
};

namespace hkaSkeletonMapperUtils
{
struct UserChain
{
    uint64_t m_data;
    uint64_t m_size;
};
}

template <class T>
class hkArrayBase
{
protected:
    enum { CAPACITY_MASK = 0x3fffffff };
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x1419aa670
template <>
hkArray<hkaSkeletonMapperUtils::UserChain, hkContainerHeapAllocator>&
hkArray<hkaSkeletonMapperUtils::UserChain, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    const int otherSize = a.m_size;
    const int minSize = otherSize > m_size ? m_size : otherSize;
    const int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < otherSize)
    {
        int newCapacity = otherSize;
        if (newCapacity < capacity * 2)
            newCapacity = capacity * 2;
        hkResult result = hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, newCapacity, static_cast<int>(sizeof(hkaSkeletonMapperUtils::UserChain)));
    }

    const hkaSkeletonMapperUtils::UserChain* source = a.m_data;
    hkaSkeletonMapperUtils::UserChain* dest = m_data;
    for (int i = 0; i < minSize; ++i)
        dest[i] = source[i];

    const int count = otherSize - minSize;
    const hkaSkeletonMapperUtils::UserChain* source2 = a.m_data + minSize;
    hkaSkeletonMapperUtils::UserChain* dest2 = m_data + minSize;
    for (int i = 0; i < count; ++i)
    {
        hkaSkeletonMapperUtils::UserChain* p = dest2 + i;
        if (p)
            *p = source2[i];
    }
    m_size = otherSize;
    return *this;
}
}   // namespace f4m_1419aa670

// @f4 0x1419aa760
namespace f4m_1419aa760 {
struct hkResult { hkResult() {} int res; };
class hkMemoryAllocator;
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator& alloc, void* arr, int n, int elemSize); };
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {};

struct hkaSkeletonMapperUtils
{
    struct UserMapping
    {
        static void* operator new(size_t, void* p) { return p; }
        static void operator delete(void*, void*) {}
        uint64_t m_lo;
        uint64_t m_hi;
    };
};

template <class T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class A>
struct hkArray : hkArrayBase<T>
{
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x1419aa760
template <>
hkArray<hkaSkeletonMapperUtils::UserMapping, hkContainerHeapAllocator>&
hkArray<hkaSkeletonMapperUtils::UserMapping, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    typedef hkaSkeletonMapperUtils::UserMapping UserMapping;
    int n = a.m_size;
    int numCommon = n > m_size ? m_size : n;
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < n)
    {
        int grown = capacity * 2;
        hkMemoryAllocator& allocator = DAT_14382a4d0;
        hkArrayUtil::_reserve(allocator, this, n < grown ? grown : n, sizeof(hkaSkeletonMapperUtils::UserMapping));
    }
    const UserMapping* src = a.m_data;
    UserMapping* dst = m_data;
    for (int i = 0; i < numCommon; ++i)
        dst[i] = src[i];
    const UserMapping* tailSrc = a.m_data + numCommon;
    UserMapping* tail = m_data + numCommon;
    int numTail = n - numCommon;
    for (int i = 0; i < numTail; ++i)
        new (&tail[i]) UserMapping(tailSrc[i]);
    m_size = n;
    return *this;
}
}   // namespace f4m_1419aa760

// @f4 0x1419aa8d0
namespace f4m_1419aa8d0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_1419aa8d0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1419aa8d0

// @f4 0x1419aa930
namespace f4m_1419aa930 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1419aa930)

struct hkMemoryAllocator_1419aa930 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1419aa930 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_1419aa930 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1419aa930& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1419aa930<Elem_1419aa930>;
}   // namespace f4m_1419aa930

// @f4 0x1419aa990
namespace f4m_1419aa990 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1419aa990)

struct hkMemoryAllocator_1419aa990 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1419aa990 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_1419aa990 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1419aa990& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1419aa990<Elem_1419aa990>;
}   // namespace f4m_1419aa990

// @f4 0x1419aa9f0
namespace f4m_1419aa9f0 {
// src: PC_PDB_2019 0x1419aa9f0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct Match
{
	char m_pad[8];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1419aa9f0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Match>;
}   // namespace f4m_1419aa9f0

// @f4 0x1419aaa40
namespace f4m_1419aaa40 {
class hkMemoryAllocator;

class hkaSkeletonMapperData
{
public:
    struct ChainMapping;
};

template <class T>
class hkArrayBase
{
public:
    void _insertAt(hkMemoryAllocator& alloc, int i, const T* p, int n);
};

// src: REASONED (no name in the shared symbol map; inserts one chain mapping)
void FUN_1419aaa40(hkArrayBase<hkaSkeletonMapperData::ChainMapping>& array, hkMemoryAllocator& alloc,
                   int i, const hkaSkeletonMapperData::ChainMapping* p)
{
    array._insertAt(alloc, i, p, 1);
}
}   // namespace f4m_1419aaa40

// @f4 0x1419aaa60
namespace f4m_1419aaa60 {
// src: PC_PDB_2019 0x1419aaa60
// No name is bound to this address in the shared symbol map, so the entry keeps
// its placeholder name.

class hkMemoryAllocator;

class hkaSkeletonMapperData
{
public:
    struct ChainMapping;
};

typedef hkaSkeletonMapperData::ChainMapping ChainMapping;

// The engine's dynamic array base: the storage, its size and its capacity with
// flags.
struct hkArrayBase
{
    ChainMapping* m_data;   // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c
};

// The engine's splice routine, called by its original address.
extern void FUN_1419aad80(hkArrayBase* pArray, hkMemoryAllocator& alloc, int i, int j,
                          ChainMapping const* t, int count);

// Inserts a run of chain mappings at an index: the run is spliced in at the
// front.
void FUN_1419aaa60(hkArrayBase* pArray, hkMemoryAllocator& alloc, int i, ChainMapping const* t,
                   int count)
{
    FUN_1419aad80(pArray, alloc, i, 0, t, count);
}
}   // namespace f4m_1419aaa60

// @f4 0x1419aaa80
namespace f4m_1419aaa80 {
class hkMemoryAllocator;

class hkaSkeletonMapperData
{
public:
    struct SimpleMapping;
};

template <class T>
class hkArrayBase
{
public:
    void _insertAt(hkMemoryAllocator& alloc, int i, const T* p, int n);
};

// src: REASONED (no name in the shared symbol map; inserts one simple mapping)
void FUN_1419aaa80(hkArrayBase<hkaSkeletonMapperData::SimpleMapping>& array, hkMemoryAllocator& alloc,
                   int i, const hkaSkeletonMapperData::SimpleMapping* p)
{
    array._insertAt(alloc, i, p, 1);
}
}   // namespace f4m_1419aaa80

// @f4 0x1419aaaa0
namespace f4m_1419aaaa0 {
// src: PC_PDB_2019 0x1419aaaa0
// hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::_insertAt
// Inserts count elements at the given index through the splice path.

class hkMemoryAllocator
{
};

class hkaSkeletonMapperData
{
public:
	struct SimpleMapping
	{
	};
};

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
	void _spliceInto(hkMemoryAllocator& alloc, int i, int front, T const* t, int count);
};

template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count)
{
	_spliceInto(alloc, i, 0, t, count);
}

template void hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::_insertAt(hkMemoryAllocator& alloc, int i, hkaSkeletonMapperData::SimpleMapping const* t, int count);
}   // namespace f4m_1419aaaa0

// @f4 0x1419aaac0
namespace f4m_1419aaac0 {
struct QwordArray_1419ab380;

struct Object_1419aaac0
{
    uint16_t unk00;      
    uint16_t unk02;      
    uint16_t unk04;      
    uint16_t unk06;      
    uint64_t unk08;      
    __m128 unk10;        
    __m128 unk20;        
    __m128 unk30;        
    __m128 unk40;        
    __m128 unk50;        
    __m128 unk60;        
};

struct EntryArray_1419aaac0
{
    Object_1419aaac0* data;   
    int32_t size;            
    uint32_t capacity;       
};

extern uint32_t DAT_14382a4d0;
void FUN_1414d7200(void*,QwordArray_1419ab380*,uint32_t);

void FUN_1419aaac0(EntryArray_1419aaac0* array, void* allocator, const Object_1419aaac0* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        FUN_1414d7200(allocator, (QwordArray_1419ab380*)array, 0x70);

    Object_1419aaac0* slot = array->data + array->size;
    slot->unk00 = entry->unk00;
    slot->unk02 = entry->unk02;
    slot->unk04 = entry->unk04;
    slot->unk06 = entry->unk06;
    slot->unk10 = entry->unk10;
    slot->unk20 = entry->unk20;
    slot->unk30 = entry->unk30;
    slot->unk40 = entry->unk40;
    slot->unk50 = entry->unk50;
    slot->unk60 = entry->unk60;

    ++array->size;
}
}   // namespace f4m_1419aaac0

// @f4 0x1419aab60
namespace f4m_1419aab60 {
struct HashSlot_1419aab60
{
    uint32_t value;
};

struct HashTable_1419aab60
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_1419aab60* slot, void* key, HashTable_1419aab60* table, int capacity, int mode);

HashSlot_1419aab60* FUN_1419aab60(HashTable_1419aab60* table, HashSlot_1419aab60* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 0x70);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1419aab60

// @f4 0x1419aabb0
namespace f4m_1419aabb0 {
struct HashSlot_1419aab60;
struct HashTable_1419aab60;

struct HashSlot_1419aabb0
{
    uint32_t value;
};

struct HashTable_1419aabb0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_1419aab60*,void*,HashTable_1419aab60*,int,int);

HashSlot_1419aabb0* FUN_1419aabb0(HashTable_1419aabb0* table, HashSlot_1419aabb0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_1419aab60*)slot, key, (HashTable_1419aab60*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1419aabb0

// @f4 0x1419aac00
namespace f4m_1419aac00 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1419aac00 {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419aac00
template <>
hkResult hkArrayBase<Elem_1419aac00>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1419aac00)));
    }
    return hkResult(0);
}
}   // namespace f4m_1419aac00

// @f4 0x1419aac50
namespace f4m_1419aac50 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1419aac50 {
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

// src: PC_PDB_2019 0x1419aac50
template <>
hkResult hkArrayBase<Elem_1419aac50>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1419aac50)));
    }
    return hkResult(0);
}
}   // namespace f4m_1419aac50

// @f4 0x1419aaca0
namespace f4m_1419aaca0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1419aaca0 {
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

// src: PC_PDB_2019 0x1419aaca0
template <>
hkResult hkArrayBase<Elem_1419aaca0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1419aaca0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1419aaca0

// @f4 0x1419aacf0
namespace f4m_1419aacf0 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

class hkaSkeletonMapperData
{
public:
    struct PartitionMappingRange
    {
    public:
        void* unk00;
    };
};

// src: PC_PDB_2019 0x1419aacf0
template <>
void hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange>::_setSize(hkMemoryAllocator& alloc, int n, hkaSkeletonMapperData::PartitionMappingRange const& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(hkaSkeletonMapperData::PartitionMappingRange)));
    }
    hkArrayUtil::destruct<hkaSkeletonMapperData::PartitionMappingRange>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<hkaSkeletonMapperData::PartitionMappingRange>(m_data + m_size, n - m_size, fill);
    m_size = n;
}
}   // namespace f4m_1419aacf0

// @f4 0x1419aad80
namespace f4m_1419aad80 {
typedef int16_t hkInt16;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

namespace hkMemUtil
{
    void memMove(void* dst, const void* src, int nbytes);
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return static_cast<T*>(p);
    }
};

namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    void operator=(const hkQuaternionf& q) { m_vec = q.m_vec; }

    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

class hkaSkeletonMapperData
{
public:
    struct ChainMapping
    {
        hkInt16 m_startBoneA;
        hkInt16 m_endBoneA;
        hkInt16 m_startBoneB;
        hkInt16 m_endBoneB;
        hkQsTransformf m_startAFromBTransform;
        hkQsTransformf m_endAFromBTransform;
    };
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares these HK_FORCE_INLINE.)
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    // Replaces numdel elements at index with numtoinsert copies from p (plain-data version).
    // src: PC_PDB_2019 0x1419aad80
    void _spliceInto(hkMemoryAllocator& alloc, int index, int numdel, const T* p, int numtoinsert)
    {
        const int newsize = m_size + numtoinsert - numdel;
        const int numtomove = m_size - index - numdel;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index + numdel, numtomove * int(sizeof(T)));
        copy(m_data + index, p, numtoinsert);
        m_size = newsize;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkaSkeletonMapperData::ChainMapping>::_spliceInto(hkMemoryAllocator& alloc, int index, int numdel,
                                                                           const hkaSkeletonMapperData::ChainMapping* p, int numtoinsert);
}   // namespace f4m_1419aad80

// @f4 0x1419aaed0
namespace f4m_1419aaed0 {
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

namespace hkMemUtil
{
    void memMove(void* dst, const void* src, int nbytes);
}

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

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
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

    // Replaces numdel elements at index with numtoinsert elements copied from p (POD).
    // src: PC_PDB_2019 0x1419aaed0
    void _spliceInto(hkMemoryAllocator& alloc, int index, int numdel, const T* p, int numtoinsert)
    {
        int newsize = m_size - numdel + numtoinsert;
        int numToMove = m_size - index - numdel;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index + numdel, numToMove * static_cast<int>(sizeof(T)));
        hkArrayUtil::copy<T>(m_data + index, p, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    hkVector4f    m_translation;
    hkQuaternionf m_rotation;
    hkVector4f    m_scale;
};

class hkaSkeletonMapperData
{
public:
    struct SimpleMapping
    {
        short          m_boneA;
        short          m_boneB;
        hkQsTransformf m_aFromBTransform;
    };
};

template void hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::_spliceInto(hkMemoryAllocator& alloc, int index, int numdel, hkaSkeletonMapperData::SimpleMapping const* p, int numtoinsert);
}   // namespace f4m_1419aaed0
