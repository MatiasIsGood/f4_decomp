// src/f4staging/f4blk_1417f0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1417f80a0
namespace f4m_1417f80a0 {
// src: PC_PDB_2019 0x1417f80a0
// hkStringMap<hkDataClassImpl*, hkContainerHeapAllocator>::hkStringMap
// Starts the map empty.

class hkDataClassImpl;

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

// The hash table a string map is built on.
template <typename OPS, typename ALLOC>
struct hkCachedHashMap
{
public:
	hkCachedHashMap(OPS a_ops);
};

template <typename KEY, typename ALLOC>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOC>
{
public:
	hkStringMap();
};

template <typename KEY, typename ALLOC>
hkStringMap<KEY, ALLOC>::hkStringMap()
	: hkCachedHashMap<hkStringMapOperations, ALLOC>(hkStringMapOperations())
{
}

template class hkStringMap<hkDataClassImpl*, hkContainerHeapAllocator>;
}   // namespace f4m_1417f80a0

// @f4 0x1417f80e0
namespace f4m_1417f80e0 {
struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

template <typename Ops, typename Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
    char m_storage[0x18];
};

template <typename V, typename Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStringMap() : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations()) {}
};

template <typename T, typename Alloc>
class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkVersionPatchManager
{
    class UidFromClassVersion
    {
    public:
        UidFromClassVersion();

        hkStringMap<int, hkContainerHeapAllocator> m_indexFromName;     // 0x00
        hkArray<const char*, hkContainerHeapAllocator> m_names;         // 0x18
        hkStringMap<char*, hkContainerHeapAllocator> m_cachedNames;     // 0x28
    };
}

// src: PC_PDB_2019 0x1417f80e0
hkVersionPatchManager::UidFromClassVersion::UidFromClassVersion()
{
}
}   // namespace f4m_1417f80e0

// @f4 0x1417f8120
namespace f4m_1417f8120 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f8120)

struct hkMemoryAllocator_1417f8120 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417f8120 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1417f8120 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417f8120*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417f8120<Elem_1417f8120>;
}   // namespace f4m_1417f8120

// @f4 0x1417f8180
namespace f4m_1417f8180 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f8180)

struct hkMemoryAllocator_1417f8180 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417f8180 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417f8180 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417f8180*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417f8180<Elem_1417f8180>;
}   // namespace f4m_1417f8180

// @f4 0x1417f81e0
namespace f4m_1417f81e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f81e0)

struct hkMemoryAllocator_1417f81e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417f81e0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1417f81e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417f81e0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417f81e0<Elem_1417f81e0>;
}   // namespace f4m_1417f81e0

// @f4 0x1417f8240
namespace f4m_1417f8240 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f8240)

struct hkMemoryAllocator_1417f8240 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417f8240 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1417f8240 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417f8240*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417f8240<Elem_1417f8240>;
}   // namespace f4m_1417f8240

// @f4 0x1417f82a0
namespace f4m_1417f82a0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f82a0)

struct hkMemoryAllocator_1417f82a0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417f82a0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417f82a0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417f82a0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417f82a0<Elem_1417f82a0>;
}   // namespace f4m_1417f82a0

// @f4 0x1417f8300
namespace f4m_1417f8300 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f8300)

struct hkMemoryAllocator_1417f8300 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417f8300 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417f8300 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417f8300*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417f8300<Elem_1417f8300>;
}   // namespace f4m_1417f8300

// @f4 0x1417f8360
namespace f4m_1417f8360 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct hkResult {
    hkResult() {}
    int m_enum;
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqCapacity, int sizeElem);
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _reserve(hkMemoryAllocator& alloc, int n) {
        const int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }
    T* _expandBy(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

template <class K, class V, class A> class hkPointerMap {};
template <class K, class V, class Map>
class hkSerializeMultiMap {
public:
    struct Value {
        V m_value;
        int m_next;
    };
};
typedef hkSerializeMultiMap<uint64_t, int, hkPointerMap<uint64_t, int, hkContainerHeapAllocator> >::Value MultiValue;

// src: PC_PDB_2019 0x1417f8360
template <>
hkArray<MultiValue, hkContainerHeapAllocator>::~hkArray() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace f4m_1417f8360

// @f4 0x1417f8420
namespace f4m_1417f8420 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_1417f8420(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_1417f8420

// @f4 0x1417f8450
namespace f4m_1417f8450 {
class Allocator_1417f8450 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern char DAT_14382a4d0;

void FUN_1416dc710(void* obj, void* allocator);
void FUN_1416dc570(void* obj);

struct BufferOwner_1417f8450 {
    void* data;
    uint32_t unk08;
    int32_t count;
    uint64_t unk10;
    uint64_t unk18;
};

void FUN_1417f8450(BufferOwner_1417f8450* buffer)
{
    FUN_1416dc710(&buffer->unk10, reinterpret_cast<Allocator_1417f8450*>(reinterpret_cast<uint8_t*>(&DAT_14382a4d0)));
    FUN_1416dc570(&buffer->unk10);

    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        Allocator_1417f8450* allocator = reinterpret_cast<Allocator_1417f8450*>(reinterpret_cast<uint8_t*>(&DAT_14382a4d0));
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417f8450

// @f4 0x1417f84c0
namespace f4m_1417f84c0 {
class Allocator_1417f84c0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern char DAT_14382a4d0;

void FUN_1416dc710(void* obj, void* allocator);
void FUN_1416dc570(void* obj);

struct BufferOwner_1417f84c0 {
    void* data;
    uint32_t unk08;
    int32_t count;
    uint64_t unk10;
    uint64_t unk18;
};

void FUN_1417f84c0(BufferOwner_1417f84c0* buffer)
{
    FUN_1416dc710(&buffer->unk10, reinterpret_cast<Allocator_1417f84c0*>(reinterpret_cast<uint8_t*>(&DAT_14382a4d0)));
    FUN_1416dc570(&buffer->unk10);

    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        Allocator_1417f84c0* allocator = reinterpret_cast<Allocator_1417f84c0*>(reinterpret_cast<uint8_t*>(&DAT_14382a4d0));
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417f84c0

// @f4 0x1417f8530
namespace f4m_1417f8530 {
class Allocator_1417f8530 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern char DAT_14382a4d0;

void FUN_1416dc710(void* obj, void* allocator);
void FUN_1416dc570(void* obj);

struct BufferOwner_1417f8530 {
    void* data;
    uint32_t unk08;
    int32_t count;
    uint64_t unk10;
    uint64_t unk18;
};

void FUN_1417f8530(BufferOwner_1417f8530* buffer)
{
    FUN_1416dc710(&buffer->unk10, reinterpret_cast<Allocator_1417f8530*>(reinterpret_cast<uint8_t*>(&DAT_14382a4d0)));
    FUN_1416dc570(&buffer->unk10);

    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        Allocator_1417f8530* allocator = reinterpret_cast<Allocator_1417f8530*>(reinterpret_cast<uint8_t*>(&DAT_14382a4d0));
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417f8530

// @f4 0x1417f85b0
namespace f4m_1417f85b0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1417f85b0(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x40));
  return;
}
}   // namespace f4m_1417f85b0

// @f4 0x1417f85e0
namespace f4m_1417f85e0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1417f85e0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417f85e0

// @f4 0x1417f8610
namespace f4m_1417f8610 {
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

void FUN_1417f8610(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1417f8610

// @f4 0x1417f8660
namespace f4m_1417f8660 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1417f8660(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x40));
  }
  return;
}
}   // namespace f4m_1417f8660

// @f4 0x1417f86a0
namespace f4m_1417f86a0 {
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

void FUN_1417f86a0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1417f86a0

// @f4 0x1417f86f0
namespace f4m_1417f86f0 {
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

void FUN_1417f86f0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1417f86f0

// @f4 0x1417f8810
namespace f4m_1417f8810 {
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

hkObj* target_1417f8810(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1417f8810

// @f4 0x1417f8870
namespace f4m_1417f8870 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1417f6290(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_1417f8870(void* self, uint32_t flags) {
    FUN_1417f6290(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x40);
    }
    return self;
}
}   // namespace f4m_1417f8870

// @f4 0x1417f88c0
namespace f4m_1417f88c0 {
// src: PC_PDB_2019 0x1417f88c0 (twin 0x1417f88c0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Heap_1417f88c0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct Router_1417f88c0 {
    uint64_t f0[11];
    Heap_1417f88c0* m_heap;
};

struct hkRefObj_1417f88c0 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_1417f88c0*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct Wrapper_1417f88c0 {
    void* vftable;
    uint16_t m_refCount;
    uint16_t m_memSizeAndFlags;
    uint32_t f_0c;
    const hkRefObj_1417f88c0* m_nameReg;

    void* FUN_1417f88c0(uint32_t flags) {
        if (m_nameReg) {
            m_nameReg->removeReference();
        }
        m_nameReg = nullptr;
        vftable = &DAT_142c4a7c0;
        if (flags & 1) {
            int sz = (m_memSizeAndFlags == 0xFFFF) ? 24 : m_memSizeAndFlags;
            Router_1417f88c0* r = reinterpret_cast<Router_1417f88c0*>(TlsGetValue(DAT_145b02960));
            r->m_heap->blockFree(this, sz);
        }
        return this;
    }
};

void* call_1417f88c0(Wrapper_1417f88c0* w, uint32_t flags) {
    return w->FUN_1417f88c0(flags);
}
}   // namespace f4m_1417f88c0

// @f4 0x1417f8970
namespace f4m_1417f8970 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1417f4f70(void* self);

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

hkObj* target_1417f8970(hkObj* self, uint32_t flags) {
    FUN_1417f4f70(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1417f8970

// @f4 0x1417f89d0
namespace f4m_1417f89d0 {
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

void FUN_1417f89d0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_1417f89d0

// @f4 0x1417f8a30
namespace f4m_1417f8a30 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1417f8a30)

struct hkMemoryAllocator_1417f8a30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1417f8a30 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_1417f8a30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1417f8a30& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1417f8a30<Elem_1417f8a30>;
}   // namespace f4m_1417f8a30

// @f4 0x1417f8a90
namespace f4m_1417f8a90 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1417f8a90)

struct hkMemoryAllocator_1417f8a90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1417f8a90 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_1417f8a90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1417f8a90& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1417f8a90<Elem_1417f8a90>;
}   // namespace f4m_1417f8a90

// @f4 0x1417f8af0
namespace f4m_1417f8af0 {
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

void FUN_1417f8af0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_1417f8af0

// @f4 0x1417f8b50
namespace f4m_1417f8b50 {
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

void FUN_1417f8b50(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_1417f8b50

// @f4 0x1417f8bb0
namespace f4m_1417f8bb0 {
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

void FUN_1417f8bb0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_1417f8bb0

// @f4 0x1417f8c10
namespace f4m_1417f8c10 {
// src: PC_PDB_2019 0x1417f8c10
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

struct Unnamed_1417f8c10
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

// src: PC_PDB_2019 0x1417f8c10
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Unnamed_1417f8c10>;
}   // namespace f4m_1417f8c10

// @f4 0x1417f8c60
namespace f4m_1417f8c60 {
// src: PC_PDB_2019 0x1417f8c60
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

struct Unnamed_1417f8c60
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

// src: PC_PDB_2019 0x1417f8c60
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Unnamed_1417f8c60>;
}   // namespace f4m_1417f8c60

// @f4 0x1417f8cb0
namespace f4m_1417f8cb0 {
// src: PC_PDB_2019 0x1417f8cb0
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

struct Unnamed_1417f8cb0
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

// src: PC_PDB_2019 0x1417f8cb0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Unnamed_1417f8cb0>;
}   // namespace f4m_1417f8cb0

// @f4 0x1417f8d00
namespace f4m_1417f8d00 {
// src: PC_PDB_2019 0x1417f8d00
// hkArrayBase<UidItem>::_insertAt
// Inserts one element at the given index by forwarding to the counted overload.

class hkMemoryAllocator
{
};

struct UidItem
{
};

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const& t);
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
};

template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int i, T const& t)
{
	_insertAt(alloc, i, &t, 1);
}

template void hkArrayBase<UidItem>::_insertAt(hkMemoryAllocator& alloc, int i, UidItem const& t);
}   // namespace f4m_1417f8d00

// @f4 0x1417f8d20
namespace f4m_1417f8d20 {
// src: PC_PDB_2019 0x1417f8d20
// hkArrayBase<UidItem>::_insertAt
// Inserts count elements at the given index through the splice path.

class hkMemoryAllocator
{
};

struct UidItem
{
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

template void hkArrayBase<UidItem>::_insertAt(hkMemoryAllocator& alloc, int i, UidItem const* t, int count);
}   // namespace f4m_1417f8d20

// @f4 0x1417f8d40
namespace f4m_1417f8d40 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

namespace hkVersionPatchManager { struct PatchInfo; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1417f8d40
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<const hkVersionPatchManager::PatchInfo*>::_pushBack(hkMemoryAllocator& alloc, const hkVersionPatchManager::PatchInfo* const& t);
}   // namespace f4m_1417f8d40

// @f4 0x1417f8d90
namespace f4m_1417f8d90 {
// addr: 0x1417f8d90
// src: reasoned (hkArray push_back of a 16-byte element)

struct TwoQwordEntry_1417f8d90
{
    uint64_t unk00;
    uint64_t unk08;
};

struct TwoQwordEntryArray_1417f8d90
{
    TwoQwordEntry_1417f8d90* data;
    int32_t size;
    uint32_t capacityBits;
};

void FUN_1414d7200(void* lock, void* owner, int size);

void FUN_1417f8d90(TwoQwordEntryArray_1417f8d90* array, void* lock, const TwoQwordEntry_1417f8d90* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(lock, array, 0x10);

    TwoQwordEntry_1417f8d90* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_1417f8d90

// @f4 0x1417f8df0
namespace f4m_1417f8df0 {
struct HashSlot_1417f2490;
struct HashTable_1417f2490;

struct HashSlot_1417f8df0
{
    uint32_t value;
};

struct HashTable_1417f8df0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_1417f2490*,void*,HashTable_1417f2490*,int,int);

HashSlot_1417f8df0* FUN_1417f8df0(HashTable_1417f8df0* table, HashSlot_1417f8df0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_1417f2490*)slot, key, (HashTable_1417f2490*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1417f8df0

// @f4 0x1417f8e40
namespace f4m_1417f8e40 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1417f8e40 {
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

// src: PC_PDB_2019 0x1417f8e40
template <>
hkResult hkArrayBase<Elem_1417f8e40>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1417f8e40)));
    }
    return hkResult(0);
}
}   // namespace f4m_1417f8e40

// @f4 0x1417f8e90
namespace f4m_1417f8e90 {
struct HashSlot_1417f2490;
struct HashTable_1417f2490;

struct HashSlot_1417f8e90
{
    uint32_t value;
};

struct HashTable_1417f8e90
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_1417f2490*,void*,HashTable_1417f2490*,int,int);

HashSlot_1417f8e90* FUN_1417f8e90(HashTable_1417f8e90* table, HashSlot_1417f8e90* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
        FUN_1414d7140((HashSlot_1417f2490*)slot, key, (HashTable_1417f2490*)table, capacity, 0x10);
    else
        slot->value = 0;
    return slot;
}
}   // namespace f4m_1417f8e90

// @f4 0x1417f8ee0
namespace f4m_1417f8ee0 {
// src: PC_PDB_2019 0x1417f8ee0

namespace hkVersionPatchManager { struct PatchInfo; }

class hkMemoryAllocator;

struct hkResult
{
    hkResult(int status = 0) : m_status(status) {}
    int m_status;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int newNumElems, int elemSize);
};

namespace hkMath
{
    template <typename T>
    inline T max2(T a, T b)
    {
        return a < b ? b : a;
    }
}

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    enum { CAPACITY_MASK = 0x3fffffff };

    void _setSize(hkMemoryAllocator& alloc, int n);
};

template <typename T>
void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    if ((m_capacityAndFlags & CAPACITY_MASK) < n)
    {
        int newCapacity = hkMath::max2(n, (m_capacityAndFlags & CAPACITY_MASK) * 2);
        hkArrayUtil::_reserve(alloc, this, newCapacity, sizeof(T));
        m_size = n;
    }
    else
    {
        m_size = n;
    }
}

template class hkArrayBase<hkVersionPatchManager::PatchInfo const*>;
}   // namespace f4m_1417f8ee0

// @f4 0x1417f8f40
namespace f4m_1417f8f40 {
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

    // Copy-constructs n elements (the non-POD path).
    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (dst + i) T(src[i]);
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
    // src: PC_PDB_2019 0x1417f8f40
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

struct UidItem
{
    unsigned __int64 uid;
    int              patchIndex;
};

template void hkArrayBase<UidItem>::_spliceInto(hkMemoryAllocator& alloc, int index, int numdel, UidItem const* p, int numtoinsert);
}   // namespace f4m_1417f8f40
