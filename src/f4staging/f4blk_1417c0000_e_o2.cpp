// src/f4staging/f4blk_1417c0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <limits.h>
#include <stdint.h>

// @f4 0x1417ce010
namespace f4m_1417ce010 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4c8;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_1417ce010(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4c8[4](&DAT_14382a4c8, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1417ce010

// @f4 0x1417ce2d0
namespace f4m_1417ce2d0 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_1417ce2d0(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_1417ce2d0

// @f4 0x1417ce300
namespace f4m_1417ce300 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_1417ce300(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_1417ce300

// @f4 0x1417ce330
namespace f4m_1417ce330 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_1417ce330(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_1417ce330

// @f4 0x1417ce360
namespace f4m_1417ce360 {
struct VirtualObject
{
    virtual void unknown000(int value);
    uint8_t unknown008[0x4];
    uint32_t refCount;
};

struct ObjectHolder
{
    VirtualObject* object;
};

void FUN_1417ce360(ObjectHolder* holder)
{
    VirtualObject* object = holder->object;
    if (object != NULL)
    {
        if (--object->refCount == 0)
            object->unknown000(1);
    }
    holder->object = NULL;
}
}   // namespace f4m_1417ce360

// @f4 0x1417ce390
namespace f4m_1417ce390 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void FUN_1417ce390(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_1417ce390

// @f4 0x1417ce3f0
namespace f4m_1417ce3f0 {
struct VirtualObject
{
    virtual void unknown000(int value);
    uint8_t unknown008[0x4];
    uint32_t refCount;
};

struct ObjectHolder
{
    VirtualObject* object;
};

void FUN_1417ce3f0(ObjectHolder* holder)
{
    VirtualObject* object = holder->object;
    if (object != NULL)
    {
        if (--object->refCount == 0)
            object->unknown000(1);
    }
    holder->object = NULL;
}
}   // namespace f4m_1417ce3f0

// @f4 0x1417ce420
namespace f4m_1417ce420 {
extern unsigned __int64 DAT_14382a4d0;

extern void FUN_1416dc710(void* map, void* allocator);   // src: PDB 1.10.155 hkMapBase::clearAndDeallocate
extern void FUN_1416dc570(void* map);                    // src: PDB 1.10.155 hkMapBase::~hkMapBase

typedef long long (*BufFreeFn)(void* self, void* data, unsigned int byteCount);

struct HkSerializeMultiMap {
    void* m_valueChainData;         // 0x00
    int m_valueChainSize;           // 0x08
    int m_valueChainCapacity;       // 0x0c
    char m_indexMap[0x10];          // 0x10
};

// hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*, hkPointerMap<hkDataClassDict*, int> >::~hkSerializeMultiMap  // src: PDB 1.10.155
void FUN_1417ce420(HkSerializeMultiMap* self)
{
    FUN_1416dc710(&self->m_indexMap, (void*)&DAT_14382a4d0);
    FUN_1416dc570(&self->m_indexMap);

    int capacity = self->m_valueChainCapacity;
    self->m_valueChainSize = 0;
    if (capacity >= 0) {
        long long vtable = *(long long*)&DAT_14382a4d0;
        ((BufFreeFn*)vtable)[4]((void*)&DAT_14382a4d0, self->m_valueChainData,
                                (unsigned int)((capacity & 0x3FFFFFFF) * 16));
    }
    self->m_valueChainData = nullptr;
    self->m_valueChainCapacity = (int)0x80000000;
}
}   // namespace f4m_1417ce420

// @f4 0x1417ce530
namespace f4m_1417ce530 {
struct ArrayDispatch;
extern const ArrayDispatch DAT_142dc91d8;
extern const ArrayDispatch DAT_142dc9098;
extern const ArrayDispatch DAT_142dc79b0;

struct Heap
{
    virtual ~Heap();
    virtual void* AllocateBlock(int32_t bytes);
    virtual void FreeBlock(void* block, int32_t bytes);
    virtual void* AllocateBuffer(int32_t& bytes);
    virtual void Release(void* block, int32_t bytes);
};

struct AllocationContext
{
    void* temporaryHeap;
    void* debugHeap;
    void* stackHeap;
    Heap* heap;
};

struct DataArray
{
    virtual ~DataArray();
    uint32_t referenceFlags;
    int32_t references;
};

struct ArrayStorage
{
    DataArray** entries;
    int32_t count;
    int32_t capacityAndFlags;

    void Release(Heap* heap)
    {
        const int32_t capacity = capacityAndFlags;
        count = 0;
        if (capacity >= 0)
            heap->Release(entries, (capacity & 0x3fffffff) * int32_t(sizeof(*entries)));
        entries = 0;
        capacityAndFlags = INT_MIN;
    }
};

struct NestedArray
{
    const ArrayDispatch* dispatch;
    uint64_t referenceState;
    ArrayStorage storage;
    AllocationContext* context;

    void ClearStorage()
    {
        dispatch = &DAT_142dc9098;
        storage.Release(context->heap);
        dispatch = &DAT_142dc79b0;
    }
};

void FUN_1417ce530(NestedArray* array)
{
    array->dispatch = &DAT_142dc91d8;
    int32_t index = 0;
    if (index < array->storage.count)
    {
        size_t offset = 0;
        do
        {
            DataArray* const* slot = reinterpret_cast<DataArray* const*>(
                reinterpret_cast<const uint8_t*>(array->storage.entries) + offset);
            DataArray* entry = *slot;
            if (entry && --entry->references == 0)
                delete entry;
            ++index;
            offset += sizeof(*slot);
        } while (index < array->storage.count);
    }
    array->ClearStorage();
}
}   // namespace f4m_1417ce530

// @f4 0x1417ce5f0
namespace f4m_1417ce5f0 {
struct DataImplementation
{
    virtual void Delete(uint32_t flags) = 0;
    uint32_t dataFlags;
    uint32_t referenceCount;

    void Release()
    {
        if (--referenceCount == 0)
        {
            Delete(1);
        }
    }
};

struct HeldData
{
    DataImplementation* implementation;
    size_t elementOffset;

    void Release()
    {
        if (implementation)
        {
            implementation->Release();
        }
    }
};

struct ArrayOfTuplesImplementation
{
    const void* vtable;
    uint32_t dataFlags;
    uint32_t referenceCount;
    size_t tupleWidth;
    HeldData values;
    HeldData indices;
};

extern const void* DAT_142dc8558;
extern const void* DAT_142dc79b0;

void FUN_1417ce5f0(ArrayOfTuplesImplementation* array)
{
    array->vtable = &DAT_142dc8558;
    array->values.Release();
    array->indices.Release();
    array->vtable = &DAT_142dc79b0;
}
}   // namespace f4m_1417ce5f0

// @f4 0x1417ce650
namespace f4m_1417ce650 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* __restrict m0; // +0x0
    bool pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[24];
    Object3* __restrict m18; // +0x18
};

struct Object3
{
    virtual void vf1() throw();
    virtual void vf0() throw();
    virtual void vf2();
    virtual void vf3() throw();
    virtual void vf4(void*, unsigned int);
};

extern bool DAT_142dc79b0[];
extern unsigned char DAT_142dc8198[];

void* FUN_1417ce650(Object* apArg1)
{
    apArg1->m0 = DAT_142dc8198;
    int value2;
    Object3* value3;
    value3 = apArg1->m20->m18;
    value2 = (&apArg1->m1c)[0];
    (&apArg1->m18)[0] = 0;
    if (0 <= value2)
    {
        value3->vf4((apArg1->m10), value2 & 0x3fffffff);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    (&apArg1->m0)[0] = DAT_142dc79b0;
    return DAT_142dc79b0;
}
}   // namespace f4m_1417ce650

// @f4 0x1417ce6b0
namespace f4m_1417ce6b0 {
struct ScratchAllocator
{
    virtual ~ScratchAllocator();
    virtual void* Allocate(uint32_t bytes);
    virtual void Reset();
    virtual void Trim();
    virtual void Release(void* memory, uint32_t bytes);
};

extern ScratchAllocator DAT_14382a4d0;

struct ScratchArray
{
    const void* dispatch;
    uint64_t referenceState;
    void* allocationContext;
    void* entries;
    uint32_t size;
    int32_t capacityAndFlags;

    void FUN_1417ce6b0();
};

inline void ReleaseScratchBuffer(void* buffer, uint32_t bytes)
{
    ScratchAllocator* allocator = &DAT_14382a4d0;
    allocator->Release(buffer, bytes);
}

void ScratchArray::FUN_1417ce6b0()
{
    const int32_t capacity = capacityAndFlags;
    size = 0;
    if (capacity >= 0)
        ReleaseScratchBuffer(entries, (capacity & 0x3fffffff) * 24u);
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1417ce6b0

// @f4 0x1417ce720
namespace f4m_1417ce720 {
struct ArrayDispatch;
extern const ArrayDispatch DAT_142dc8f58;
extern const ArrayDispatch DAT_142dc8e18;
extern const ArrayDispatch DAT_142dc79b0;

struct Heap
{
    virtual ~Heap();
    virtual void* AllocateBlock(int32_t bytes);
    virtual void FreeBlock(void* block, int32_t bytes);
    virtual void* AllocateBuffer(int32_t& bytes);
    virtual void Release(void* block, int32_t bytes);
};

struct AllocationContext
{
    void* temporaryHeap;
    void* debugHeap;
    void* stackHeap;
    Heap* heap;
};

struct StringStorage
{
    char** entries;
    int32_t count;
    int32_t capacityAndFlags;

    void Release(Heap* heap)
    {
        const int32_t capacity = capacityAndFlags;
        count = 0;
        if (capacity >= 0)
            heap->Release(entries, (capacity & 0x3fffffff) * int32_t(sizeof(*entries)));
        entries = 0;
        capacityAndFlags = INT_MIN;
    }
};

struct CStringArray
{
    const ArrayDispatch* dispatch;
    uint64_t referenceState;
    StringStorage storage;
    AllocationContext* context;

    void ClearStorage()
    {
        dispatch = &DAT_142dc8e18;
        storage.Release(context->heap);
        dispatch = &DAT_142dc79b0;
    }
};
void FUN_141654f80(char* text);

void FUN_1417ce720(CStringArray* array)
{
    array->dispatch = &DAT_142dc8f58;
    int32_t index = 0;
    if (index < array->storage.count)
    {
        size_t offset = 0;
        do
        {
            char* const* entry = reinterpret_cast<char* const*>(
                reinterpret_cast<const uint8_t*>(array->storage.entries) + offset);
            FUN_141654f80(*entry);
            ++index;
            offset += sizeof(*entry);
        }
        while (index < array->storage.count);
    }
    array->ClearStorage();
}
}   // namespace f4m_1417ce720

// @f4 0x1417ce7e0
namespace f4m_1417ce7e0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void FUN_1417ce7e0(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_1417ce7e0

// @f4 0x1417ce860
namespace f4m_1417ce860 {
struct ArrayDispatch;
extern const ArrayDispatch DAT_142dc8cd8;
extern const ArrayDispatch DAT_142dc8b98;
extern const ArrayDispatch DAT_142dc79b0;

struct Heap
{
    virtual ~Heap();
    virtual void* AllocateBlock(int32_t bytes);
    virtual void FreeBlock(void* block, int32_t bytes);
    virtual void* AllocateBuffer(int32_t& bytes);
    virtual void Release(void* block, int32_t bytes);
};

struct AllocationContext
{
    void* temporaryHeap;
    void* debugHeap;
    void* stackHeap;
    Heap* heap;
};

struct DataArray
{
    virtual ~DataArray();
    uint32_t referenceFlags;
    int32_t references;
};

struct ArrayStorage
{
    DataArray** entries;
    int32_t count;
    int32_t capacityAndFlags;

    void Release(Heap* heap)
    {
        const int32_t capacity = capacityAndFlags;
        count = 0;
        if (capacity >= 0)
            heap->Release(entries, (capacity & 0x3fffffff) * int32_t(sizeof(*entries)));
        entries = 0;
        capacityAndFlags = INT_MIN;
    }
};

struct NestedArray
{
    const ArrayDispatch* dispatch;
    uint64_t referenceState;
    ArrayStorage storage;
    AllocationContext* context;

    void ClearStorage()
    {
        dispatch = &DAT_142dc8b98;
        storage.Release(context->heap);
        dispatch = &DAT_142dc79b0;
    }
};

void FUN_1417ce860(NestedArray* array)
{
    array->dispatch = &DAT_142dc8cd8;
    int32_t index = 0;
    if (index < array->storage.count)
    {
        size_t offset = 0;
        do
        {
            DataArray* const* slot = reinterpret_cast<DataArray* const*>(
                reinterpret_cast<const uint8_t*>(array->storage.entries) + offset);
            DataArray* entry = *slot;
            if (entry && --entry->references == 0)
                delete entry;
            ++index;
            offset += sizeof(*slot);
        } while (index < array->storage.count);
    }
    array->ClearStorage();
}
}   // namespace f4m_1417ce860

// @f4 0x1417ce920
namespace f4m_1417ce920 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() throw() {}

    void operator delete(void* p, size_t nbytes)
    {
        hkDataRefCounted* object = static_cast<hkDataRefCounted*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
};



class hkDataAllocator
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Free(void* p, uint32_t count);     // 0x20
};

struct hkDataWorldHolder
{
    char pad00[0x18];
    hkDataAllocator* allocator;         // 0x18
};

template <class T>
struct hkArrayBase_1417ce920
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _clearAndDeallocate(hkDataAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.Free(m_data, getCapacity() * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;                          // 0x10
    int m_size;                         // 0x18
    int m_capacityAndFlags;             // 0x1C
};

template <class T>
class BasicArrayImplementation : public hkDataRefCounted
{
public:
    virtual ~BasicArrayImplementation() throw()
    {
        m_array._clearAndDeallocate(*m_world->allocator);
    }
    
    hkArrayBase_1417ce920<T> m_array;   // 0x10
    hkDataWorldHolder* m_world;         // 0x20
    char pad28[0x8];
};

struct RealArrayImplementation : public BasicArrayImplementation<float>
{
    virtual ~RealArrayImplementation() throw();
};

// src: PC_PDB_2019 0x1417ce920
RealArrayImplementation::~RealArrayImplementation() throw()
{
}
}   // namespace f4m_1417ce920

// @f4 0x1417ce990
namespace f4m_1417ce990 {
// src: PC_PDB_2019 0x1417ce990
// StructArrayImplementation::~StructArrayImplementation() (Havok/Common/Serialize/Data/Dict/hkDataObjectDict.cpp):
// releases each member's value array, takes this array out of the world tracker's per-class array set, frees the
// member table through the world's allocator and releases the class.

// src: Havok (hkResult)
struct hkResult
{
    int m_enum;
};

// src: Havok (hkMemoryAllocator: slot 4 bufFree)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// src: Havok (hkMapOperations / hkMapBase<hkUlong,hkUlong>)
template <class KEY>
struct hkMapOperations
{
};

template <class KEY, class VAL, class OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    VAL getWithDefault(KEY key, VAL def) const;
    hkResult remove(KEY key);

    void* m_elem;      // 00
    int m_numElems;    // 08
    int m_hashMod;     // 0c
};

typedef hkMapBase<unsigned __int64, unsigned __int64> hkUlongMap;

// src: Havok (hkDataRefCounted)
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    void removeReference() const
    {
        if (--m_count == 0)
            delete this;
    }

    int m_externalCount;           // 08
    mutable int m_count;           // 0c
};

class hkDataClassImpl;

// src: Havok (hkDataArrayImpl, slot 6 getClass)
class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual int getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int n) = 0;
    virtual void setSize(int size) = 0;
    virtual int getSize() const = 0;
    virtual const hkDataClassImpl* getClass() const = 0;
};

// src: Havok (hkDataClassDict, reduced)
class hkDataClassDict : public hkDataRefCounted
{
};

// src: Havok (hkRefPtr<T>)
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

// src: Havok (the world's object tracker, reduced: per-class sets of the arrays made for that class)
struct hkDataObjectTracker
{
    void removeArray(hkDataArrayImpl* arr)
    {
        hkUlongMap* arrays = (hkUlongMap*)m_arraysFromClass.getWithDefault((unsigned __int64)arr->getClass(), 0);
        arrays->remove((unsigned __int64)arr);
    }

    char m_unk00[0xa8];
    hkUlongMap m_arraysFromClass;   // a8
};

// src: Havok (hkDataWorldDict, reduced)
class hkDataWorldDict
{
public:
    char m_unk00[0x10];
    hkDataObjectTracker* m_tracker;    // 10
    hkMemoryAllocator* m_allocator;    // 18
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: PC_PDB_2019 (StructArrayImplementation, 64 bytes)
struct StructArrayImplementation : public hkDataArrayImpl
{
    struct MemberData
    {
        const char* m_name;           // 00
        hkDataArrayImpl* m_values;    // 08
    };

    virtual ~StructArrayImplementation() throw();
    virtual const hkDataClassImpl* getClass() const;

    hkArrayBase<MemberData> m_memberData;   // 10
    hkRefPtr<const hkDataClassDict> m_class;  // 20
    void* m_type;                           // 28 hkTypeManager::Type*
    int m_size;                             // 30
    hkDataWorldDict* m_world;               // 38
};

StructArrayImplementation::~StructArrayImplementation() throw()
{
    for (int i = 0; i < m_memberData.getSize(); ++i)
        m_memberData[i].m_values->removeReference();
    m_world->m_tracker->removeArray(this);
    m_memberData._clearAndDeallocate(*m_world->m_allocator);
}
}   // namespace f4m_1417ce990

// @f4 0x1417cea90
namespace f4m_1417cea90 {
// Havok memory allocator; slot 4 frees a block of a known size.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void Function02();
    virtual void Function03();
    virtual void blockFree(void* p, int numBytes) throw();
};

// Owner of the data objects; holds their allocator.
struct hkDataWorld
{
    uint8_t pad00[0x18];
    hkMemoryAllocator* allocator;  // 0x18
};

// Havok array: data, size and capacity with the "don't deallocate" flag in bit 31.
template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate(hkMemoryAllocator* allocator)
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            allocator->blockFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};

// Reference-counted Havok data object.  src: RTTI
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    uint32_t m_memSizeAndFlags;  // 0x08
};

// Variable-size integer array of a Havok data world.  src: RTTI
class VariableIntArrayImplementation : public hkDataRefCounted
{
public:
    __forceinline ~VariableIntArrayImplementation() throw()
    {
        m_small.clearAndDeallocate(m_world->allocator);
        m_large.clearAndDeallocate(m_world->allocator);
    }

    void FUN_1417cea90();

    hkDataWorld* m_world;              // 0x10
    uint8_t pad18[8];
    hkArray<int32_t> m_small;          // 0x20
    hkArray<int64_t> m_large;          // 0x30
};

// Destructor: frees both arrays, then tears down to the reference-counted base.
void VariableIntArrayImplementation::FUN_1417cea90()
{
    this->VariableIntArrayImplementation::~VariableIntArrayImplementation();
}
}   // namespace f4m_1417cea90

// @f4 0x1417ceb30
namespace f4m_1417ceb30 {
class HavokAllocator
{
public:
    virtual ~HavokAllocator();
    virtual void* BlockAllocate(int size);
    virtual void BlockFree(void* memory, int size);
    virtual void* BufferAllocate(int& size);
    virtual void BufferFree(void* memory, int size);
};

struct AllocatorRouter
{
    void* stackAllocator;
    HavokAllocator* debug;
    HavokAllocator* temporary;
    HavokAllocator* heap;
};

struct HavokIndexArray
{
    uint32_t* entries;
    int32_t count;
    int32_t capacityAndFlags;

    void ClearAndDeallocate(HavokAllocator* heap)
    {
        const int32_t capacity = capacityAndFlags;
        count = 0;
        if (capacity >= 0)
            heap->BufferFree(entries, (capacity & 0x3fffffff) * 4);
        entries = 0;
        capacityAndFlags = INT_MIN;
    }
};

struct VecArrayImplementation
{
    const void* const* dispatch;
    uint32_t referenceCount;
    uint32_t memoryFlags;
    HavokIndexArray indices;
    AllocatorRouter* router;
};

extern const void* const DAT_142dc8a58[];
extern const void* const DAT_142dc79b0[];

void FUN_1417ceb30(VecArrayImplementation* array)
{
    array->dispatch = DAT_142dc8a58;
    array->indices.ClearAndDeallocate(array->router->heap);
    array->dispatch = DAT_142dc79b0;
}
}   // namespace f4m_1417ceb30

// @f4 0x1417cebe0
namespace f4m_1417cebe0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    Object2* m28; // +0x28
};

struct Object2
{
    virtual void vf0(int);
    uint8_t pad8[0x4];
    int mc; // +0xc
};


extern unsigned char DAT_142dc79b0[];
extern unsigned char DAT_142dc7e48[];
void FUN_1417d69a0(Object*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* FUN_1417cebe0(Object* apArg1)
{
    apArg1->m0 = DAT_142dc7e48;
    FUN_1417d69a0(apArg1);
    if (apArg1->m28 != 0)
    {
        Object2* value2 = apArg1->m28;
        if (--apArg1->m28->mc == 0)
        {
            value2->vf0(1);
        }
    }
    (&apArg1->m28)[0] = 0;
    if (apArg1->m18 != 0)
    {
        HkRemoveReference(apArg1->m18);
    }
    apArg1->m18 = 0;
    apArg1->m0 = DAT_142dc79b0;
    return DAT_142dc79b0;
}
}   // namespace f4m_1417cebe0

// @f4 0x1417cec80
namespace f4m_1417cec80 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
extern uint8_t DAT_142dc79b0[];
extern uint8_t DAT_142dc7ec8[];
void FUN_1417d6ad0();

void FUN_1417cec80(uint64_t *argument1)

{
  int *destination1;
  uint64_t *value2;
  
  *argument1 = (uint64_t)DAT_142dc7ec8;
  FUN_1417d6ad0();
  value2 = (uint64_t *)argument1[2];
  if (value2 != (uint64_t *)0x0) {
    destination1 = (int *)((int64_t)value2 + 0xc);
    *destination1 = *destination1 + -1;
    if (*destination1 == 0) {
      (*reinterpret_cast<const StoredCallback1*>(*value2))((uint64_t)(value2), (uint64_t)(1));
    }
  }
  argument1[2] = 0;
  *argument1 = (uint64_t)DAT_142dc79b0;
  return;
}
}   // namespace f4m_1417cec80

// @f4 0x1417ced00
namespace f4m_1417ced00 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* FUN_1417ced00()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_1417ced00

// @f4 0x1417ced30
namespace f4m_1417ced30 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_1417ced30(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1417ced30

// @f4 0x1417ced60
namespace f4m_1417ced60 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* FUN_1417ced60()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0xb8);
}
}   // namespace f4m_1417ced60

// @f4 0x1417ced90
namespace f4m_1417ced90 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_1417ced90(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1417ced90

// @f4 0x1417cedc0
namespace f4m_1417cedc0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_1417cedc0(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace f4m_1417cedc0

// @f4 0x1417cee00
namespace f4m_1417cee00 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_1417cee00(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_1417cee00

// @f4 0x1417cee40
namespace f4m_1417cee40 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_1417cee40(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_1417cee40

// @f4 0x1417cee90
namespace f4m_1417cee90 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_1417cee90(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xb8);
    }
}
}   // namespace f4m_1417cee90

// @f4 0x1417ceed0
namespace f4m_1417ceed0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_1417ceed0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_1417ceed0

// @f4 0x1417cef20
namespace f4m_1417cef20 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_1417cef20(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_1417cef20

// @f4 0x1417cef70
namespace f4m_1417cef70 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_1417cef70(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_1417cef70

// @f4 0x1417cefc0
namespace f4m_1417cefc0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void FUN_1417cefc0(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_1417cefc0
