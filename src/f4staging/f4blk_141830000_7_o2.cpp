// src/f4staging/f4blk_141830000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <xmmintrin.h>
#include <new>

// @f4 0x141837020
namespace f4m_141837020 {
namespace hkGeometry
{
// One triangle: four 32-bit indices/ids. // src: PDB 1.10.155
struct Triangle
{
    int m_a;
    int m_b;
    int m_c;
    int m_material;
};
}

// An allocator object; its first member is the vtable pointer. // src: PDB 1.10.155
struct hkMemoryAllocator
{
    void* vtable;
};

// hkArrayUtil::_reserveMore // src: PDB 1.10.155
void FUN_1414d7200(hkMemoryAllocator& alloc, const void** data, int elementSize);

template <typename T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _pushBack(hkMemoryAllocator& alloc, const T& t);
};

// hkArrayBase<hkGeometry::Triangle>::_pushBack  // src: PC_PDB_2019 0x141837020
template <>
void hkArrayBase<hkGeometry::Triangle>::_pushBack(hkMemoryAllocator& alloc, const hkGeometry::Triangle& t)
{
    if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
        FUN_1414d7200(alloc, (const void**)&m_data, sizeof(hkGeometry::Triangle));

    hkGeometry::Triangle* slot = &m_data[m_size];
    slot->m_a = t.m_a;
    slot->m_b = t.m_b;
    slot->m_c = t.m_c;
    slot->m_material = t.m_material;
    ++m_size;
}
}   // namespace f4m_141837020

// @f4 0x141837080
namespace f4m_141837080 {
struct HashSlot_141837080
{
    uint32_t value;
};

struct HashTable_141837080
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_141837080* slot, void* key, HashTable_141837080* table, int capacity, int mode);

HashSlot_141837080* FUN_141837080(HashTable_141837080* table, HashSlot_141837080* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 0x38);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141837080

// @f4 0x1418370d0
namespace f4m_1418370d0 {
struct HashSlot_141837080;
struct HashTable_141837080;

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
void FUN_1414d7140(HashSlot_141837080*,void*,HashTable_141837080*,int,int);

HashSlot* FUN_1418370d0(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141837080*)slot, key, (HashTable_141837080*)table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1418370d0

// @f4 0x141837390
namespace f4m_141837390 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h, hkArray.inl, hkArrayUtil.h and hkArrayUtil.inl
// src: PC_PDB_2019 0x141837390 (hkArrayBase<hkGeometryUtils::Node>::clear), 0x141836620 (Node's destructor)
// src: PDB 1.10.155 (the layout of hkArrayBase)
namespace hkGeometryUtils
{
    struct Node
    {
        ~Node();

        uint8_t unknown000[0x18];
    };
}

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    template <typename T>
    static void destruct(T* t, int n, hkTrait::TypeIsClass)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size, hkTrait::TypeIsClass());
        m_size = 0;
    }

    T* m_data;
    int m_size;
};

template void hkArrayBase<hkGeometryUtils::Node>::clear();
}   // namespace f4m_141837390

// @f4 0x141837410
namespace f4m_141837410 {
// src: PC_PDB_2019 0x140060630 (twin 0x141837410)

struct hkMemoryAllocator_141837410 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141837410 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141837410 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141837410*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141837410<Elem_141837410>;
}   // namespace f4m_141837410

// @f4 0x141837470
namespace f4m_141837470 {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {};

template <typename T>
struct hkArrayBase
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename A>
struct hkArray : hkArrayBase<T>
{
    ~hkArray() throw()
    {
        this->m_size = 0;
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = DAT_14382a4d0;
            allocator.Free(this->m_data, (this->m_capacityAndFlags & hkArrayBase<T>::CAPACITY_MASK) * sizeof(T));
        }
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
    void clearAndDeallocate();
};

namespace hkGeometryUtils {
struct Node {
    struct Edge {
        char data[8];
        hkArray<char[24], hkContainerHeapAllocator> first;
        hkArray<int, hkContainerHeapAllocator> second;
        char tail[16];
    };
};
}

// src: PC_PDB_2019 0x141837470
template <>
void hkArray<hkGeometryUtils::Node::Edge, hkContainerHeapAllocator>::clearAndDeallocate()
{
    hkGeometryUtils::Node::Edge* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~Edge();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        hkMemoryAllocator& allocator = DAT_14382a4d0;
        allocator.Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkGeometryUtils::Node::Edge));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141837470

// @f4 0x141837570
namespace f4m_141837570 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
class hkStringPtr { public: ~hkStringPtr(); const char* m_stringAndFlag; };
template <typename T, typename Allocator>
class hkArray {
public:
    void clearAndDeallocate();
    void clear() {
        T* p = m_data;
        for (int i = m_size - 1; i >= 0; --i)
            p[i].~T();
        m_size = 0;
    }
    void releaseMemory() {
        if ((m_capacityAndFlags & 0x80000000) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
namespace hkGeometryUtils { struct Node { ~Node(); uint64_t m_a, m_b, m_c; }; }

// src: PC_PDB_2019 0x141837570
template <>
void hkArray<hkGeometryUtils::Node, hkContainerTempAllocator>::clearAndDeallocate() {
    clear();
    releaseMemory();
}
}   // namespace f4m_141837570

// @f4 0x1418375f0
namespace f4m_1418375f0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418375f0)

struct hkMemoryAllocator_1418375f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418375f0 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_1418375f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1418375f0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418375f0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418375f0<Elem_1418375f0>;
}   // namespace f4m_1418375f0

// @f4 0x141837650
namespace f4m_141837650 {
// src: PC_PDB_2019 0x140060630 (twin 0x141837650)

struct hkMemoryAllocator_141837650 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141837650 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141837650 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141837650*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141837650<Elem_141837650>;
}   // namespace f4m_141837650

// @f4 0x1418376b0
namespace f4m_1418376b0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418376b0)

struct hkMemoryAllocator_1418376b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_1418376b0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1418376b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418376b0*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418376b0<Elem_1418376b0>;
}   // namespace f4m_1418376b0

// @f4 0x141837710
namespace f4m_141837710 {
// addr: 0x141837710
// src: reasoned from callee symbol (element copy-assignment loop)

struct Edge_141837710
{
    uint8_t unk00[0x38];
};

void FUN_141834a50(Edge_141837710* dst, const Edge_141837710* src);

void FUN_141837710(Edge_141837710* dst, const Edge_141837710* src, int n)
{
    for (int i = 0; i < n; i++)
    {
        FUN_141834a50(&dst[i], &src[i]);
    }
}
}   // namespace f4m_141837710

// @f4 0x141837930
namespace f4m_141837930 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int32_t numBytes) = 0;
    virtual void blockFree(void* p, int32_t numBytes) = 0;
    virtual void* bufAlloc(int32_t& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int32_t numBytes) = 0;
};

struct hkResult {
    int32_t m_enum;
    hkResult() {}
};

struct hkArrayUtil {
    static hkResult __cdecl _reserve(hkMemoryAllocator& a, void* array, int32_t reqElem, int32_t sizeElem);
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr();
    hkStringPtr(const hkStringPtr& other);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& other);
};

namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<true>);
};

struct hkGeometryUtils {
    struct Node {
        struct Triangle {
            uint32_t unk00;
            uint32_t unk04;
            uint32_t unk08;
            uint32_t unk0c;
            uint32_t unk10;
            uint32_t unk14;
        };
    };
};

// src: PC_PDB_2019 0x141837930
template <>
hkArrayBase<hkGeometryUtils::Node::Triangle>&
hkArrayBase<hkGeometryUtils::Node::Triangle>::copyFromArray(
    hkMemoryAllocator& a,
    const hkArrayBase<hkGeometryUtils::Node::Triangle>& other,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(a, this, nextCap, sizeof(hkGeometryUtils::Node::Triangle));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, other.m_data, common);
    construct(m_data + common, other.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace f4m_141837930

// @f4 0x141837b90
namespace f4m_141837b90 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

extern unsigned char DAT_14382a4d0[];
void FUN_1414d7200(void*, Object*, int);
void FUN_141834c30(void*, void*);

void FUN_141837b90(Object* apArg1, void* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        FUN_1414d7200(DAT_14382a4d0, apArg1, 0x38);
    }
    if (((uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 0x38)) != 0)
    {
        FUN_141834c30((uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 0x38), apArg2);
    }
    ++apArg1->m8;
}
}   // namespace f4m_141837b90

// @f4 0x141837bf0
namespace f4m_141837bf0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

extern unsigned char DAT_14382a4c8[];
void FUN_1414d7200(void*, Object*, int);
void FUN_141834580(void*, void*);

void FUN_141837bf0(Object* apArg1, void* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        FUN_1414d7200(DAT_14382a4c8, apArg1, 0x18);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24) != 0)
    {
        FUN_141834580((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24, apArg2);
    }
    ++apArg1->m8;
}
}   // namespace f4m_141837bf0

// @f4 0x141837c50
namespace f4m_141837c50 {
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
    void pushBack(const T& e) {
        if (this->m_size == this->getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        ::new (this->m_data + this->m_size) T(e);
        this->m_size++;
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
namespace hkGeometryUtils { struct Node { struct Triangle { int m_a, m_b, m_c, m_d, m_e, m_f; }; }; }
typedef hkGeometryUtils::Node::Triangle GTri;

// src: PC_PDB_2019 0x141837c50
template void hkArray<GTri, hkContainerHeapAllocator>::pushBack(const GTri& e);
}   // namespace f4m_141837c50

// @f4 0x141837cd0
namespace f4m_141837cd0 {
struct Item_141837cd0
{
    uint32_t unk00;     
    uint32_t unk04;     
    uint32_t unk08;     
    uint32_t unk0c;     
};

struct ItemArray_141837cd0
{
    Item_141837cd0* data;   
    int32_t size;           
    uint32_t capacity;      
};

extern uint8_t DAT_14382a4d0[];
void FUN_1414d7200(void*, ItemArray_141837cd0*, int);

void FUN_141837cd0(ItemArray_141837cd0* array, const Item_141837cd0* item)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 0x10);

    Item_141837cd0* slot = array->data + array->size;
    slot->unk00 = item->unk00;
    slot->unk04 = item->unk04;
    slot->unk08 = item->unk08;
    slot->unk0c = item->unk0c;

    ++array->size;
}
}   // namespace f4m_141837cd0

// @f4 0x141837dd0
namespace f4m_141837dd0 {
void FUN_141837dd0(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace f4m_141837dd0

// @f4 0x141837e00
namespace f4m_141837e00 {
void FUN_141837e00(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace f4m_141837e00

// @f4 0x141837e30
namespace f4m_141837e30 {
void FUN_142936d92();

void FUN_141837e30(void)
{
    FUN_142936d92();
    return;
}
}   // namespace f4m_141837e30

// @f4 0x141837e40
namespace f4m_141837e40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern unsigned char DAT_142dbdf48[];
void FUN_1415df270(Object*, int);

void* FUN_141837e40(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142dbdf48;
    if (apArg2 != 0)
    {
        if (apArg1->m10 < 2)
        {
            FUN_1415df270(apArg1, apArg2);
        }
    }
    return apArg1;
}
}   // namespace f4m_141837e40
