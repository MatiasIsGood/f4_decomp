// src/f4staging/f4blk_141570000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <cstdint>
#include <new>
#include <emmintrin.h>

// @f4 0x141571050
namespace f4m_141571050 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141570680(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141571050(void* self, uint32_t flags) {
    FUN_141570680(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x30);
    }
    return self;
}
}   // namespace f4m_141571050

// @f4 0x141571120
namespace f4m_141571120 {
// src: Havok (hkArrayBase<T>::_append(alloc, a, numElems) for a 8-byte element): reserves room (max(new size, twice
// the capacity) through hkArrayUtil::_reserve) when needed, copies the elements to the end and grows the size.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element141571120
{
    char data[0x8];
};

// src: Havok (hkArrayUtil::_reserve)
hkResult FUN_1414d7140(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArrayUtil::copy)
template <class T>
inline void Copy141571120(T* dst, const T* src, int n)
{
    for (int i = 0; i < n; ++i)
        dst[i] = src[i];
}

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase141571120
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        if (getCapacity() < n) {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            FUN_1414d7140(alloc, this, newCapacity, sizeof(T));
        }
    }
    void _append(hkMemoryAllocator& alloc, const T* a, int numElems);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template <class T>
void hkArrayBase141571120<T>::_append(hkMemoryAllocator& alloc, const T* a, int numElems)
{
    int newSize = m_size + numElems;
    if (newSize > getCapacity())
        _reserve(alloc, newSize);
    Copy141571120(m_data + m_size, a, numElems);
    m_size = newSize;
}

template class hkArrayBase141571120<Element141571120>;
}   // namespace f4m_141571120

// @f4 0x1415711c0
namespace f4m_1415711c0 {
typedef void* Element;

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void FUN_1415711c0(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_1415711c0(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1415711c0

// @f4 0x141571220
namespace f4m_141571220 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// class key unknown (no RTTI)
class hkcdStaticTree {
public:
    // class key unknown (no RTTI)
    struct Codec3Axis6 {
        uint8_t data[0x6];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its heap block (unless it does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkcdStaticTree::Codec3Axis6>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkcdStaticTree::Codec3Axis6)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141571220

// @f4 0x141571270
namespace f4m_141571270 {
class MemoryAllocator
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(void* buffer, int32_t numBytes);
};

struct Element64
{
    unsigned char unknown000[0x40];
};

class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void FUN_141571270(MemoryAllocator& allocator);

    Element64* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::FUN_141571270(MemoryAllocator& allocator)
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        allocator.unknown020(_data, (_capacityAndFlags & kCapacityMask) * sizeof(Element64));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace f4m_141571270

// @f4 0x1415712d0
namespace f4m_1415712d0 {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void FUN_1415712d0(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_1415712d0(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1415712d0

// @f4 0x141571330
namespace f4m_141571330 {
class hkMemoryAllocator {
public:
    virtual void f0() throw();
    virtual void f1() throw();
    virtual void f2() throw();
    virtual void f3() throw();
    virtual void bufFree(void* p, int32_t numBytes) throw();
};
struct hkContainerHeapAllocator;
extern hkContainerHeapAllocator DAT_14382a4d0;
static inline hkMemoryAllocator& ContainerHeap() throw() {
    return *(hkMemoryAllocator*)&DAT_14382a4d0;
}

template <class T>
class hkArray {
public:
    T* data;
    int32_t size;
    int32_t capacityAndFlags;

    hkArray() : data(0), size(0), capacityAndFlags(0x80000000) {}
    ~hkArray() {
        for (int32_t i = size - 1; i >= 0; --i) {
            data[i].~T();
        }
        size = 0;
        if (capacityAndFlags >= 0) {
            ContainerHeap().bufFree(data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }
    void clear() throw() {
        for (int32_t i = size - 1; i >= 0; --i) {
            data[i].~T();
        }
        size = 0;
    }
};

struct Entry64 {
    hkArray<uint64_t> items;
    uint64_t extra0;
    uint64_t extra1;
    uint64_t extra2;
    uint64_t extra3;
    uint64_t extra4;
    uint64_t extra5;
};

void FUN_141571330(hkArray<Entry64>* array, hkMemoryAllocator* allocator) throw()
{
    Entry64* base = array->data;
    for (int32_t i = array->size - 1; i >= 0; --i) {
        base[i].~Entry64();
    }
    array->size = 0;
    if (array->capacityAndFlags >= 0) {
        allocator->bufFree(array->data, (array->capacityAndFlags & 0x3fffffff) * sizeof(Entry64));
    }
    array->data = 0;
    array->capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141571330

// @f4 0x141571400
namespace f4m_141571400 {
// src: PC_PDB_2019 0x141571400 (twin 0x141571400)

extern "C" void* DAT_14382a4d0;

struct hkMemoryAllocator_141571400 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141571400 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    uint64_t f[2];

    ~Elem_141571400() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141571400*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 8);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArrayBase_141571400 {
    Elem_141571400* m_data;
    int m_size;
    int m_capacityAndFlags;

    void FUN_141571400(hkMemoryAllocator_141571400& alloc) {
        Elem_141571400* p = m_data;
        for (int i = m_size - 1; i >= 0; --i) {
            p[i].~Elem_141571400();
        }
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(Elem_141571400)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

void call_141571400(hkArrayBase_141571400* a, hkMemoryAllocator_141571400& alloc) {
    a->FUN_141571400(alloc);
}
}   // namespace f4m_141571400

// @f4 0x1415714d0
namespace f4m_1415714d0 {
// Clears the count and returns owned storage through the allocator.
struct MemoryInterface {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void FUN_1415714d0(MemoryInterface& memory);
};
void Buffer::FUN_1415714d0(MemoryInterface& memory) {
 used=0;
 if((capacityFlags&0x80000000)==0) memory.returnStorage(storage,(capacityFlags&0x3fffffff)*48);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace f4m_1415714d0

// @f4 0x141571520
namespace f4m_141571520 {
typedef void* Element;

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void FUN_141571520(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_141571520(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141571520

// @f4 0x141571580
namespace f4m_141571580 {
// src: reasoned name
struct Element40 {
    char unknown00[0x40];
};

// A growable array: data, size, then capacity with two flag bits on top.  src: modding community (Scaleform ArrayData)
struct ArrayData40 {
    Element40* data;
    int size;
    int capacity;

    Element40* FUN_141571580(void* heap, int count);
};

// The array's allocation policy (stateless).  src: reasoned name
struct ArrayAllocator {
    void FUN_1414d7140(void* heap, void* array, int capacity, int elementSize);
};

// Appends `count` uninitialised elements and returns the first of them.
Element40* ArrayData40::FUN_141571580(void* heap, int count)
{
    int oldSize = size;
    int needed = oldSize + count;
    int cap = capacity & 0x3fffffff;
    if (cap < needed) {
        int grown = cap * 2;
        if (needed < grown)
            needed = grown;
        ArrayAllocator allocator;
        allocator.FUN_1414d7140(heap, this, needed, sizeof(Element40));
    }
    size += count;
    return data + oldSize;
}
}   // namespace f4m_141571580

// @f4 0x1415715f0
namespace f4m_1415715f0 {
// src: reasoned name
struct Element40 {
    char unknown00[0x40];
};

// A growable array: data, size, then capacity with two flag bits on top.  src: modding community (Scaleform ArrayData)
struct ArrayData40 {
    Element40* data;
    int size;
    int capacity;

    Element40* FUN_1415715f0(void* heap, int count);
};

// The array's allocation policy (stateless).  src: reasoned name
struct ArrayAllocator {
    void FUN_1414d7140(void* heap, void* array, int capacity, int elementSize);
};

// Appends `count` uninitialised elements and returns the first of them.
Element40* ArrayData40::FUN_1415715f0(void* heap, int count)
{
    int oldSize = size;
    int needed = oldSize + count;
    int cap = capacity & 0x3fffffff;
    if (cap < needed) {
        int grown = cap * 2;
        if (needed < grown)
            needed = grown;
        ArrayAllocator allocator;
        allocator.FUN_1414d7140(heap, this, needed, sizeof(Element40));
    }
    size += count;
    return data + oldSize;
}
}   // namespace f4m_1415715f0

// @f4 0x141571660
namespace f4m_141571660 {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };
struct Allocator;
struct Array;
void FUN_1414d7200(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& FUN_141571660(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::FUN_141571660(Allocator& allocator)
{
    if (count == (capacity & 0x3fffffff))
        FUN_1414d7200(allocator, this, sizeof(Element));
    return data[count++];
}
}   // namespace f4m_141571660

// @f4 0x1415716b0
namespace f4m_1415716b0 {
struct Entry
{
    uint8_t data[0x30];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

void FUN_1414d7200(void* source, Array* array, int entrySize);

Entry* FUN_1415716b0(Array* array, void* source)
{
    if (array->count == (array->capacity & 0x3fffffff))
        FUN_1414d7200(source, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace f4m_1415716b0

// @f4 0x141571700
namespace f4m_141571700 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void FUN_1414d7200(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void FUN_141571700(Allocator& allocator, const Element& value);
};
void Array::FUN_141571700(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) FUN_1414d7200(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141571700

// @f4 0x141571750
namespace f4m_141571750 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_141571750(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141571750

// @f4 0x1415717a0
namespace f4m_1415717a0 {
// A hash slot filled in by the insertion helper.
struct HashSlot
{
    uint32_t value;
};

// The table whose live-entry count sits at 0x0C.
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

// Looks up a proportional hash slot, inserting or clearing it as needed.
HashSlot* FUN_1415717a0(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 6);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1415717a0

// @f4 0x1415717f0
namespace f4m_1415717f0 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_1415717f0(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1415717f0

// @f4 0x141571840
namespace f4m_141571840 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_141571840(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141571840

// @f4 0x141571890
namespace f4m_141571890 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_141571890(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141571890

// @f4 0x1415718e0
namespace f4m_1415718e0 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_1415718e0(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1415718e0

// @f4 0x141571930
namespace f4m_141571930 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_141571930(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141571930

// @f4 0x141571980
namespace f4m_141571980 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* FUN_141571980(hkArray8* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        FUN_1414d7140(res, alloc, self, numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141571980

// @f4 0x1415719e0
namespace f4m_1415719e0 {
// src: Havok (hkArrayBase<T>::_setSize(alloc, n, fill) for a 4-byte element): reserves max(n, twice the capacity)
// through hkArrayUtil::_reserve when needed, fills the new elements with the given value, and sets the size to n.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element1415719e0
{
    char data[0x4];
};

// src: Havok (hkArrayUtil::_reserve)
hkResult FUN_1414d7140(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArrayUtil::construct with a fill value)
template <class T>
inline void Construct1415719e0(T* p, int n, const T& fill)
{
    for (int i = 0; i < n; ++i)
        p[i] = fill;
}

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase1415719e0
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template <class T>
void hkArrayBase1415719e0<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        FUN_1414d7140(alloc, this, newCapacity, sizeof(T));
    }
    Construct1415719e0(m_data + m_size, n - m_size, fill);
    m_size = n;
}

template class hkArrayBase1415719e0<Element1415719e0>;
}   // namespace f4m_1415719e0

// @f4 0x141571a70
namespace f4m_141571a70 {
struct ArrayAllocator;

struct PointerArray
{
    void** entries;
    int32_t size;
    int32_t capacityAndFlags;
};

struct ReserveResult
{
    int32_t code;
};

void FUN_1414d7140(ReserveResult* result, ArrayAllocator* allocator, PointerArray* array,
                   int32_t capacity, int32_t elementSize);

void FUN_141571a70(PointerArray* array, ArrayAllocator* allocator, int32_t size, void* const& fill)
{
    const int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        const int32_t doubled = capacity * 2;
        const int32_t requested = size < doubled ? doubled : size;
        ReserveResult result;
        FUN_1414d7140(&result, allocator, array, requested, sizeof(*array->entries));
    }

    const int32_t appendedCount = size - array->size;
    void** appended = array->entries + array->size;
    for (int64_t index = 0; index < appendedCount; ++index)
        appended[index] = fill;
    array->size = size;
}
}   // namespace f4m_141571a70

// @f4 0x141571b00
namespace f4m_141571b00 {
// src: Havok (hkArrayBase<T>::_setSize for a 6-byte element): sets the size to n, first reserving
// max(n, twice the capacity) through hkArrayUtil::_reserve when the capacity is too small.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element141571b00
{
    char data[0x6];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase141571b00
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult FUN_1414d7140(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
void hkArrayBase141571b00<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        FUN_1414d7140(alloc, this, newCapacity, sizeof(T));
    }
    m_size = n;
}

template class hkArrayBase141571b00<Element141571b00>;
}   // namespace f4m_141571b00

// @f4 0x141571b60
namespace f4m_141571b60 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

enum hkResult
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

extern void FUN_1414d7140(hkResult* result, hkMemoryAllocator& alloc, void* array, int capacity, int elementSize);

struct hkPointerArray141571b60
{
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    void _setSize(hkMemoryAllocator& alloc, int n, void* const& fill);
};

// src: reasoned name (Havok hkArrayBase::_setSize for an 8-byte element: grow, then fill the new slots)
void hkPointerArray141571b60::_setSize(hkMemoryAllocator& alloc, int n, void* const& fill)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < n) {
        int doubled = 2 * capacity;
        hkResult result;
        FUN_1414d7140(&result, alloc, this, n < doubled ? doubled : n, 8);
    }
    int count = n - m_size;
    void** dst = m_data + m_size;
    for (int i = 0; i < count; i++)
        dst[i] = fill;
    m_size = n;
}
}   // namespace f4m_141571b60

// @f4 0x141571d30
namespace f4m_141571d30 {
// src: PC_PDB_2019 0x141571d30

class hkTransformf;

class hkVector4f
{
public:
    __m128 m_quad;

    inline void mul(hkVector4f const& a)
    {
        m_quad = _mm_mul_ps(m_quad, a.m_quad);
    }

    inline void _setTransformedPos(hkTransformf const& t, hkVector4f const& v);
    inline void _setRotatedDir(hkTransformf const& t, hkVector4f const& v);
    inline void normalize();
};

class hkTransformf
{
public:
    hkVector4f m_rotation[3];   // col0, col1, col2
    hkVector4f m_translation;
};

extern __m128 DAT_142db9ea0;    // 1.5  (rsqrt Newton constant)
extern __m128 DAT_142db9eb0;    // 0.5  (rsqrt Newton constant)

struct hknpCollisionResult;

class hknpCollisionQueryCollector
{
public:
    virtual void v0() = 0;                     // slot 0
    virtual void v1() = 0;                     // slot 1
    virtual void v2() = 0;                     // slot 2
    virtual void addHit(hknpCollisionResult const& hit) = 0;  // slot 3

    void* m_field8;                            // 0x08..0x10
    hkVector4f m_field10;                      // 0x10..0x20
};

struct hknpCollisionResult
{
    hkVector4f m_position;     // 0x00
    hkVector4f m_normal;       // 0x10
    float m_fraction;          // 0x20
    float m_fraction_pad;      // 0x24
    unsigned char m_queryBodyInfo[16]; // 0x28..0x38
    unsigned char m_queryBodyInfo2[8]; // 0x38..0x40
    unsigned char m_hitBodyInfo[24];   // 0x40..0x58
    int m_queryType;           // 0x58
    int m_queryType2;          // 0x5c
};

class hknpStaticCompoundShapeInternals
{
};

void hkVector4f::_setTransformedPos(hkTransformf const& t, hkVector4f const& v)
{
    __m128 vy = _mm_shuffle_ps(v.m_quad, v.m_quad, 0x55);
    __m128 vx = _mm_shuffle_ps(v.m_quad, v.m_quad, 0);
    __m128 vz = _mm_shuffle_ps(v.m_quad, v.m_quad, 0xaa);
    m_quad = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(vy, t.m_rotation[1].m_quad),
                                             _mm_mul_ps(vx, t.m_rotation[0].m_quad)),
                                   _mm_mul_ps(vz, t.m_rotation[2].m_quad)),
                        t.m_translation.m_quad);
}

void hkVector4f::_setRotatedDir(hkTransformf const& t, hkVector4f const& v)
{
    __m128 vy = _mm_shuffle_ps(v.m_quad, v.m_quad, 0x55);
    __m128 vx = _mm_shuffle_ps(v.m_quad, v.m_quad, 0);
    __m128 vz = _mm_shuffle_ps(v.m_quad, v.m_quad, 0xaa);
    m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(vy, t.m_rotation[1].m_quad),
                                   _mm_mul_ps(vx, t.m_rotation[0].m_quad)),
                        _mm_mul_ps(vz, t.m_rotation[2].m_quad));
}

void hkVector4f::normalize()
{
    __m128 n2 = _mm_mul_ps(m_quad, m_quad);
    __m128 len2 = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(n2, n2, 0x55), _mm_shuffle_ps(n2, n2, 0)), _mm_shuffle_ps(n2, n2, 0xaa));
    __m128 r = _mm_rsqrt_ps(len2);
    r = _mm_mul_ps(_mm_sub_ps(DAT_142db9ea0, _mm_mul_ps(_mm_mul_ps(len2, r), r)), _mm_mul_ps(r, DAT_142db9eb0));
    m_quad = _mm_mul_ps(m_quad, r);
}

template <class TR>
class hknpCompoundShapeInternals
{
public:
    class ScaleAndTransformCollector : public hknpCollisionQueryCollector
    {
    public:
        hkVector4f m_scale;                    // 0x20
        hkVector4f m_invScale;                 // 0x30
        hkTransformf const* m_transform;       // 0x40
        hknpCollisionQueryCollector* m_childCollector; // 0x48

        virtual void addHit(hknpCollisionResult const& flippedHit);
    };
};

template <class TR>
void hknpCompoundShapeInternals<TR>::ScaleAndTransformCollector::addHit(hknpCollisionResult const& flippedHit)
{
    hknpCollisionResult hit = flippedHit;
    hit.m_position.mul(m_scale);
    hit.m_position._setTransformedPos(*m_transform, hit.m_position);
    hit.m_normal.mul(m_invScale);
    hit.m_normal._setRotatedDir(*m_transform, hit.m_normal);
    hit.m_normal.normalize();
    m_childCollector->addHit(hit);
    m_field10.m_quad = m_childCollector->m_field10.m_quad;
}

template class hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>;
}   // namespace f4m_141571d30

// @f4 0x141571e40
namespace f4m_141571e40 {
struct PoolEntry {
    int64_t next;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct GrowTag {
    uint64_t unk00;
};

// A pool of 64-byte entries chained into a free list by index.
struct EntryPool {
    PoolEntry* entries;
    uint64_t unk08;
    int64_t freeHead;
};

void FUN_141577950(EntryPool* pool, GrowTag* tag, uint32_t count);

// Takes a free entry index, growing the pool first when none is free.
int64_t FUN_141571e40(EntryPool* pool) {
    if (!pool->freeHead) {
        GrowTag tag;
        FUN_141577950(pool, &tag, 1);
    }
    int64_t head = pool->freeHead;
    pool->freeHead = pool->entries[static_cast<int32_t>(head)].next;
    return head;
}
}   // namespace f4m_141571e40

// @f4 0x141571ea0
namespace f4m_141571ea0 {
struct Array
{
    uint32_t* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

struct Container
{
    Array* array;
};

extern unsigned char DAT_14382a4d0[];

void FUN_1414d7200(void* allocator, Array* array, int entrySize);

void FUN_141571ea0(Container* object, void* owner, uint32_t value)
{
    Array* array = object->array;
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(DAT_14382a4d0, array, sizeof(uint32_t));
    array->entries[array->count++] = value;
}
}   // namespace f4m_141571ea0

// @f4 0x141571f70
namespace f4m_141571f70 {
struct Obj_141571f70
{
    int FUN_141571f70();
};

int Obj_141571f70::FUN_141571f70()
{
    return 0x30;
}
}   // namespace f4m_141571f70

// @f4 0x141571f80
namespace f4m_141571f80 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_141571f80(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_141571f80

// @f4 0x141571f90
namespace f4m_141571f90 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern uint64_t DAT_14382a4d0[];

namespace hkcdDynamicTree {

struct DynamicStoragePtr {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    uint64_t m_firstFree;
};

template <typename Storage>
struct Tree : public Storage {
    unsigned int m_numLeaves;
    unsigned int m_path;
    unsigned __int64 m_root;

    void clear();
};

// src: PC_PDB_2019 0x141571f90
template <>
void Tree<DynamicStoragePtr>::clear() {
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0)->bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * 64);
    }
    m_data = 0;
    m_capacityAndFlags = static_cast<int>(0x80000000u);
    m_firstFree = 0;
    m_root = 0;
    m_numLeaves = 0;
    m_path = 0;
}

}
}   // namespace f4m_141571f90
