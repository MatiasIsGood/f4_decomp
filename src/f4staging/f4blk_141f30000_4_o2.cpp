// src/f4staging/f4blk_141f30000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>
#include <intrin.h>

// @f4 0x141f34100
namespace f4m_141f34100 {
// src: PC_PDB_2019 0x141f34100
class hkMemoryAllocator;
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkcdPlanarGeometryPrimitives { public: struct PlaneIdDiscriminant; };

template<class Value, Value Invalid, class Domain>
struct hkHandle
{
    Value m_value;
};
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;

template<class T>
class hkArrayBase
{
protected:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

public:
    void _pushBack(hkMemoryAllocator& allocator, const T& item);
};

template<class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& item);
};
extern hkMemoryAllocator DAT_14382a4d0;

template<>
void hkArray<hkHandle<unsigned int, 268435455u, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator>::pushBack(const hkHandle<unsigned int, 268435455u, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>& item)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(hkHandle<unsigned int, 268435455u, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>));
    }
    std::copy_n(&item, 1, m_data + m_size);
    ++m_size;
}
}   // namespace f4m_141f34100

// @f4 0x141f34150
namespace f4m_141f34150 {
class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator DAT_14382a4d0;

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

struct hkContainerHeapAllocator {};

struct hkcdPlanarSolid {
    struct Node {
        static void* operator new(size_t, void* p) { return p; }
        static void operator delete(void*, void*) {}
        Node(const Node& o)
            : m_parent(o.m_parent), m_left(o.m_left), m_right(o.m_right), m_nextFreeNodeId(o.m_nextFreeNodeId),
              m_planeId(o.m_planeId), m_data(o.m_data), m_typeAndFlags(o.m_typeAndFlags) {}
        uint32_t m_parent;
        uint32_t m_left;
        uint32_t m_right;
        uint32_t m_nextFreeNodeId;
        uint32_t m_planeId;
        uint32_t m_data;
        uint32_t m_typeAndFlags;
    };
};

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename A>
class hkArray : public hkArrayBase<T> {
public:
    void pushBack(const T& e);
};

// src: PC_PDB_2019 0x141f34150
template <>
void hkArray<hkcdPlanarSolid::Node, hkContainerHeapAllocator>::pushBack(const hkcdPlanarSolid::Node& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(hkcdPlanarSolid::Node));
    new (m_data + m_size) hkcdPlanarSolid::Node(e);
    m_size++;
}
}   // namespace f4m_141f34150

// @f4 0x141f34360
namespace f4m_141f34360 {
struct HashSlot_141f32fa0;
struct HashTable_141f32fa0;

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
extern uint32_t DAT_14382a4d0;
void FUN_1414d7140(HashSlot_141f32fa0*,void*,HashTable_141f32fa0*,int,int);

HashSlot* FUN_141f34360(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141f32fa0*)slot, &DAT_14382a4d0, (HashTable_141f32fa0*)table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f34360

// @f4 0x141f343c0
namespace f4m_141f343c0 {
struct HashSlot_141f32fa0;
struct HashTable_141f32fa0;
struct HashSlot_1414e1450;
struct HashTable_1414e1450;

struct HashSlot_141f343c0
{
    uint32_t value;
};

struct HashTable_141f343c0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern uint32_t DAT_14382a4d0;
void FUN_1414d7140(HashSlot_141f32fa0*, void*, HashTable_141f32fa0*, int, int);

HashSlot_141f343c0* FUN_141f343c0(HashTable_141f343c0* table, HashSlot_141f343c0* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(reinterpret_cast<HashSlot_141f32fa0*>((HashSlot_1414e1450*)slot), &DAT_14382a4d0, reinterpret_cast<HashTable_141f32fa0*>((HashTable_1414e1450*)table), capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f343c0

// @f4 0x141f34420
namespace f4m_141f34420 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141f34420 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141f34420 {
    uint8_t unk00[20];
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

// src: PC_PDB_2019 0x141f34420
template <>
hkResult hkArray<Elem_141f34420, Alloc_141f34420>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_141f34420::get(), this, newCap, static_cast<int>(sizeof(Elem_141f34420)));
    }
    return hkResult(0);
}
}   // namespace f4m_141f34420

// @f4 0x141f34480
namespace f4m_141f34480 {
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
    hkResult reserve(int size);
    hkResult reserveImpl(int n) {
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
class hkcdPlanarSolid { public: struct Node { uint32_t m_data[7]; }; };

// src: PC_PDB_2019 0x141f34480
template <>
hkResult hkArray<hkcdPlanarSolid::Node, hkContainerHeapAllocator>::reserve(int size) {
    return reserveImpl(size);
}
}   // namespace f4m_141f34480

// @f4 0x141f344e0
namespace f4m_141f344e0 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

class hkContainerHeapAllocator;

enum hkResultEnum
{
    HK_SUCCESS
};

struct hkResult
{
    hkResult(hkResultEnum result) : m_enum(result) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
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
    hkResult reserveExactly(int size);
};

class hkcdPlanarSolid { public: struct ArraySlot; };

template <class Element>
struct hkFreeListArrayElement;

// src: PC_PDB_2019 0x141f344e0
template <>
hkResult hkArray<hkFreeListArrayElement<hkcdPlanarSolid::ArraySlot>, hkContainerHeapAllocator>::reserveExactly(int size)
{
    const int capacityMask = 0x3fffffff;
    const int elementSize = 8;
    if ((m_capacityAndFlags & capacityMask) < size)
        return hkArrayUtil::_reserve(DAT_14382a4d0, this, size, elementSize);
    return HK_SUCCESS;
}
}   // namespace f4m_141f344e0

// @f4 0x141f34530
namespace f4m_141f34530 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj_141f34530 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141f34530
template <>
void hkRefPtr<Obj_141f34530>::setAndDontIncrementRefCount(Obj_141f34530* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141f34530

// @f4 0x141f345f0
namespace f4m_141f345f0 {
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

namespace hkcdPlanarSolid
{
struct NodeIdDiscriminant
{
};
}

template <class T, unsigned int INVALID_VALUE, class DISCRIMINANT>
struct hkHandle
{
    unsigned int m_value;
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

// src: PC_PDB_2019 0x141f345f0
template <>
void hkArray<hkHandle<unsigned int, 0xffffffff, hkcdPlanarSolid::NodeIdDiscriminant>, hkContainerHeapAllocator>::setSize(
    int size, const hkHandle<unsigned int, 0xffffffff, hkcdPlanarSolid::NodeIdDiscriminant>& fill)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        int newCapacity = (size < doubled) ? doubled : size;
        hkArrayUtil::_reserve(DAT_14382a4d0, this, newCapacity,
                              sizeof(hkHandle<unsigned int, 0xffffffff, hkcdPlanarSolid::NodeIdDiscriminant>));
    }
    int count = size - m_size;
    hkHandle<unsigned int, 0xffffffff, hkcdPlanarSolid::NodeIdDiscriminant>* dest = m_data + m_size;
    for (int i = 0; i < count; ++i)
    {
        dest[i] = fill;
    }
    m_size = size;
}
}   // namespace f4m_141f345f0

// @f4 0x141f34690
namespace f4m_141f34690 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141f34690 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141f34690 {
    uint8_t unk00[8];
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

// src: PC_PDB_2019 0x141f34690
template <>
void hkArray<Elem_141f34690, Alloc_141f34690>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141f34690::get(), this, newCap, static_cast<int>(sizeof(Elem_141f34690)));
    }
    m_size = n;
}
}   // namespace f4m_141f34690

// @f4 0x141f346f0
namespace f4m_141f346f0 {
void FUN_141f346f0(uint64_t *argument1,uint64_t *argument2)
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
}   // namespace f4m_141f346f0

// @f4 0x141f34720
namespace f4m_141f34720 {
void FUN_141f34720(uint64_t *argument1,uint64_t *argument2)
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
}   // namespace f4m_141f34720

// @f4 0x141f34750
namespace f4m_141f34750 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned int m20; // +0x20
};

void FUN_141f34720(void*);

void FUN_141f34750(Object* apArg1)
{
    FUN_141f34720(&apArg1->m10);
    apArg1->m20 = 0xffffffff;
}
}   // namespace f4m_141f34750

// @f4 0x141f34790
namespace f4m_141f34790 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ea2060[];

Object* FUN_141f34790(Object* apArg1)
{
    apArg1->m0 = DAT_142ea2060;
    return apArg1;
}
}   // namespace f4m_141f34790

// @f4 0x141f347a0
namespace f4m_141f347a0 {
struct Obj_141f347a0
{
    void* FUN_141f347a0();
};

void* Obj_141f347a0::FUN_141f347a0()
{
    return this;
}
}   // namespace f4m_141f347a0

// @f4 0x141f347b0
namespace f4m_141f347b0 {
struct Obj_141f347b0
{
    void* FUN_141f347b0();
};

void* Obj_141f347b0::FUN_141f347b0()
{
    return this;
}
}   // namespace f4m_141f347b0

// @f4 0x141f347c0
namespace f4m_141f347c0 {
struct Obj_141f347c0
{
    void* FUN_141f347c0();
};

void* Obj_141f347c0::FUN_141f347c0()
{
    return this;
}
}   // namespace f4m_141f347c0

// @f4 0x141f347d0
namespace f4m_141f347d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141f347d0(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141f347d0

// @f4 0x141f347e0
namespace f4m_141f347e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141f347e0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f347e0

// @f4 0x141f34830
namespace f4m_141f34830 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141f34830(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f34830
