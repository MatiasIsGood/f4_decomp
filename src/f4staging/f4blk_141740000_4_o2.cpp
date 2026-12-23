// src/f4staging/f4blk_141740000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <Windows.h>
#include <windows.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x141744340
namespace f4m_141744340 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// The per-thread stack allocator: blocks come off the top of the current slab.
class hkLifoAllocator {
public:
    void* fastBlockAlloc(int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end)
            m_cur = nextPtr;
        else
            ret = allocateFromNewSlab(numBytes);
        return ret;
    }

protected:
    void* allocateFromNewSlab(int numBytes);

    void* m_vtable;
    void* m_slabAllocator;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

class hkMemoryRouter {
public:
    hkLifoAllocator& stack() { return m_stack; }

    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }

    hkLifoAllocator m_stack;

    // s_memoryRouter: the thread-local slot that holds each thread's router
    static unsigned long DAT_145b02960;
};

template <typename TYPE>
TYPE* hkAllocateStack(int n, const char* what)
{
    hkMemoryRouter& a = hkMemoryRouter::getInstance();
    return static_cast<TYPE*>(a.stack().fastBlockAlloc((n * static_cast<int>(sizeof(TYPE)) + 127) & ~127));
}

class hkbStateListener;

template <typename T>
class hkArrayBase {
public:
    enum { DONT_DEALLOCATE_FLAG = (int)0x80000000 };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator {};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    hkArray() {}
};

template <typename T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x141744340
template <typename T>
hkLocalArray<T>::hkLocalArray(int capacity)
    : m_initialCapacity(capacity)
{
    this->m_data = capacity ? hkAllocateStack<T>(capacity, "hkLocalArray") : 0;
    this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
}

template hkLocalArray<hkbStateListener*>::hkLocalArray(int capacity);
}   // namespace f4m_141744340

// @f4 0x1417443d0
namespace f4m_1417443d0 {
extern DWORD DAT_145b02960;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;

protected:
    void* allocateFromNewSlab(int numBytes);

public:
    char* blockAlloc(int numBytes)
    {
        char* p = m_cur;
        char* end = p + numBytes;
        if (numBytes > m_slabSize || end > m_end)
            return static_cast<char*>(allocateFromNewSlab(numBytes));
        m_cur = end;
        return p;
    }
};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what);
};

class hkbGeneratorOutput;

// src: PC_PDB_2019 0x1417443d0
template <>
hkLocalBuffer<hkbGeneratorOutput const*>::hkLocalBuffer(int capacity, const char*)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    int numBytes = (capacity * static_cast<int>(sizeof(hkbGeneratorOutput const*)) + 127) & ~127;
    m_data = reinterpret_cast<hkbGeneratorOutput const**>(allocator->blockAlloc(numBytes));
    m_size = capacity;
}
}   // namespace f4m_1417443d0

// @f4 0x141744430
namespace f4m_141744430 {
extern unsigned DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

template <typename T> struct hkMapOperations
{
};

class hkbNodeInternalStateInfo;
struct hkContainerHeapAllocator
{
};

class hkLifoAllocator
{
public:
    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20

protected:
    void* allocateFromNewSlab(int size);

    template <typename K, typename V, typename A> friend class hkLocalPointerMap;
};

template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    static int getSizeInBytesFor(int numElements);
    void init(void* buffer, int sizeInBytes);

    void* elem;             // 0x00
    int numElems;           // 0x08
    int hashMod;            // 0x0c
};

typedef hkMapBase<unsigned long long, unsigned long long, hkMapOperations<unsigned long long> > hkMap64;

template <typename K, typename V, typename A>
class hkLocalPointerMap : public hkMap64
{
public:
    hkLocalPointerMap(int numKeys);

    void* buffer;           // 0x10
    int sizeInBytes;        // 0x18
};

// src: PC_PDB_2019 0x141744430
template <typename K, typename V, typename A>
hkLocalPointerMap<K, V, A>::hkLocalPointerMap(int numKeys)
{
    int size = getSizeInBytesFor(numKeys);
    sizeInBytes = size;
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
    int bytes = (size + 127) & ~127;
    char* p = allocator->cur;
    char* next = p + bytes;
    void* memory;
    if (bytes > allocator->slabSize || next > allocator->end)
        memory = allocator->allocateFromNewSlab(bytes);
    else
    {
        allocator->cur = next;
        memory = p;
    }
    buffer = memory;
    init(buffer, sizeInBytes);
}

template hkLocalPointerMap<short, const hkbNodeInternalStateInfo*, hkContainerHeapAllocator>::hkLocalPointerMap(int);
}   // namespace f4m_141744430

// @f4 0x1417444b0
namespace f4m_1417444b0 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_1417444b0 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* FUN_141506f20(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return FUN_141506f20(numBytes);
    }
};

extern DWORD DAT_145b02960;  // TLS slot of the memory router  src: reasoned

struct hkLocalPointerMap_1417444b0 {
    char pad[0x10];
    void* m_storage;
    int m_sizeInBytes;

    void* init(void* buf, int bytes);   // src: reasoned
    hkLocalPointerMap_1417444b0* FUN_1417444b0(int numKeys);
};
int FUN_1416dc970(int numKeys);
void FUN_1416dca00(void* self, void* buf, int bytes);

hkLocalPointerMap_1417444b0* hkLocalPointerMap_1417444b0::FUN_1417444b0(int numKeys)
{
    int bytes = FUN_1416dc970(numKeys);
    m_sizeInBytes = bytes;
    hkLifoAllocator_1417444b0* stack = (hkLifoAllocator_1417444b0*)TlsGetValue(DAT_145b02960);
    m_storage = stack->fastBlockAlloc(bytes);
    FUN_1416dca00(this, m_storage, m_sizeInBytes);
    return this;
}
}   // namespace f4m_1417444b0

// @f4 0x141744900
namespace f4m_141744900 {
struct Manager_141744900 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(unsigned int id, int flag);
    virtual uint8_t* unk30(unsigned int* out, unsigned int id);
};

extern Manager_141744900* DAT_145b03130;

struct Result_141744900 {
    unsigned int id;      
    uint8_t flag;         
};

Result_141744900* FUN_141744900(Result_141744900* result, unsigned int id)
{
    Manager_141744900* manager = DAT_145b03130;
    result->id = id;

    unsigned int out;
    uint8_t* value = manager->unk30(&out, id);
    result->flag = *value;

    manager->unk28(id, 0);
    return result;
}
}   // namespace f4m_141744900

// @f4 0x1417449c0
namespace f4m_1417449c0 {
extern uint8_t DAT_142dc3030[];
extern void FUN_1414b0100(uint64_t);

uint64_t * FUN_1417449c0(uint64_t *argument1)
{
  *(uint32_t *)(argument1 + 1) = 0xffff0001;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142dc3030);
  argument1[2] = 0;
  FUN_1414b0100((uint64_t)(argument1 + 3));
  argument1[4] = 0;
  return argument1;
}
}   // namespace f4m_1417449c0

// @f4 0x141744a50
namespace f4m_141744a50 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_141744a50 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t DAT_14382a4d0;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_141744a50 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void FUN_141744a50(PointerArray_141744a50* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_141744a50* allocator = reinterpret_cast<Object_141744a50*>(&DAT_14382a4d0);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141744a50

// @f4 0x141744ab0
namespace f4m_141744ab0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141744ab0)

struct hkMemoryAllocator_141744ab0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141744ab0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141744ab0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141744ab0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141744ab0<Elem_141744ab0>;
}   // namespace f4m_141744ab0

// @f4 0x141744b10
namespace f4m_141744b10 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_141744b10 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t DAT_14382a4d0;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_141744b10 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void FUN_141744b10(PointerArray_141744b10* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_141744b10* allocator = reinterpret_cast<Object_141744b10*>(&DAT_14382a4d0);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141744b10

// @f4 0x141744b70
namespace f4m_141744b70 {
// src: PC_PDB_2019 0x140060630 (twin 0x141744b70)

struct hkMemoryAllocator_141744b70 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141744b70 {
    uint64_t f;
};

template <typename T>
struct hkArray_141744b70 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141744b70*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141744b70<Elem_141744b70>;
}   // namespace f4m_141744b70

// @f4 0x141744bd0
namespace f4m_141744bd0 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_141744bd0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t DAT_14382a4d0;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_141744bd0 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void FUN_141744bd0(PointerArray_141744bd0* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_141744bd0* allocator = reinterpret_cast<Object_141744bd0*>(&DAT_14382a4d0);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141744bd0

// @f4 0x141744c30
namespace f4m_141744c30 {
// Havok heap allocator singleton (hkContainerHeapAllocator::s_alloc). Its vtable's
// fifth entry frees a block. // src: PDB 1.10.155
struct AllocatorVTable {
    void (*unk00)();
    void (*unk08)();
    void (*unk10)();
    void (*unk18)();
    void (*bufFree)(void* allocator, void* block, uint32_t byteCount);
};

struct HeapAllocator {
    AllocatorVTable* vtable;
};

extern HeapAllocator DAT_14382a4d0; // hkContainerHeapAllocator::s_alloc // src: PDB 1.10.155

// Havok heap allocator tag; carries no state. // src: PDB 1.10.155
struct hkContainerHeapAllocator {
};

// Growable array header: data pointer, element count, capacity with flags. // src: PDB 1.10.155
template <typename T, typename Allocator>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray();
};

// State listener in the behavior graph system. // src: PDB 1.10.155
struct hkbStateListener {
};

// Destroys the hkArray, freeing the backing storage if it was heap-allocated.
// src: PC_PDB_2019 0x141744c30
hkArray<hkbStateListener*, hkContainerHeapAllocator>::~hkArray()
{
    int capacityAndFlags = this->m_capacityAndFlags;
    this->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        DAT_14382a4d0.vtable->bufFree(&DAT_14382a4d0, this->m_data,
                                      8u * (uint32_t)(capacityAndFlags & 0x3fffffff));
    }
    this->m_data = nullptr;
    this->m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141744c30

// @f4 0x141744c90
namespace f4m_141744c90 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_141744c90 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t DAT_14382a4d0;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_141744c90 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void FUN_141744c90(PointerArray_141744c90* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_141744c90* allocator = reinterpret_cast<Object_141744c90*>(&DAT_14382a4d0);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141744c90

// @f4 0x141744cf0
namespace f4m_141744cf0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141744cf0)

struct hkMemoryAllocator_141744cf0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_141744cf0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141744cf0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141744cf0*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141744cf0<Elem_141744cf0>;
}   // namespace f4m_141744cf0

// @f4 0x141744d50
namespace f4m_141744d50 {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

// src: PC_PDB_2019 0x141744d50
template <>
hkArray<hkRefVariant, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace f4m_141744d50

// @f4 0x141744e20
namespace f4m_141744e20 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void FUN_141744e20(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &DAT_14382a4d0;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141744e20
