// src/f4staging/f4blk_140ed0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <string.h>

// @f4 0x140edc020
namespace f4m_140edc020 {
extern "C" {
void FUN_140ee46a0(void* entry, void* val);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_140edc020(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 24)) {
                FUN_140ee46a0(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 24) = nullptr;
            }
            entries += 32;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_140edc020

// @f4 0x140edc0e0
namespace f4m_140edc0e0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_140ee46b0(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_140edc0e0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_140ee46b0(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140edc0e0

// @f4 0x140edc1a0
namespace f4m_140edc1a0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_140ee46c0(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_140edc1a0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_140ee46c0(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140edc1a0

// @f4 0x140edc290
namespace f4m_140edc290 {
// Releases a reference-counted object held at offset 8 and frees it when the count reaches zero.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

struct RefCountedData_140ed8d00_140edc290 {
    volatile long refCount;
};

void FUN_1401e7e60(RefCountedData_140ed8d00_140edc290* data);

struct RefHolder_140ed8d00_140edc290 {
    uint64_t unk00;
    RefCountedData_140ed8d00_140edc290* data;
};

void FUN_140edc290(RefHolder_140ed8d00_140edc290* holder)
{
    RefCountedData_140ed8d00_140edc290* data = holder->data;
    if (data && _InterlockedDecrement(&data->refCount) == 0) {
        FUN_1401e7e60(data);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(data, false);
    }
}
}   // namespace f4m_140edc290

// @f4 0x140edc340
namespace f4m_140edc340 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
    uint64_t unknown010;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

extern "C" long _InterlockedDecrement(long* addend);

void FUN_1401e7e60(RefCounted* object);
void FUN_141b0f450(unsigned char* manager, int* state);
void FUN_141b0f2e0(unsigned char* manager, void* object, int flags);

void FUN_140edc340(Reference* reference)
{
    RefCounted* object = reference->object;
    reference->unknown010 = 0;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            FUN_1401e7e60(object);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, object, 0);
        }
    }
}
}   // namespace f4m_140edc340

// @f4 0x140edc450
namespace f4m_140edc450 {
// Does nothing (an empty override or callback).
void FUN_140edc450()
{
}
}   // namespace f4m_140edc450

// @f4 0x140edc460
namespace f4m_140edc460 {
// Does nothing (an empty override or callback).
void FUN_140edc460()
{
}
}   // namespace f4m_140edc460

// @f4 0x140edc470
namespace f4m_140edc470 {
// Does nothing (an empty override or callback).
void FUN_140edc470()
{
}
}   // namespace f4m_140edc470

// @f4 0x140edc480
namespace f4m_140edc480 {
struct List_140edc480
{
    void FUN_140ed39b0(void (*function)(), bool flag);
};

void FUN_140ee46e0();

struct Owner_140edc480
{
    void FUN_140edc480();

    uint64_t       unk00;
    List_140edc480 items; // 0x08
};

// Runs the handler over the owner's items.
void Owner_140edc480::FUN_140edc480()
{
    items.FUN_140ed39b0(FUN_140ee46e0, true);
}
}   // namespace f4m_140edc480

// @f4 0x140edc4a0
namespace f4m_140edc4a0 {
// The storage of a small array: inline while the top capacity bit is set, otherwise on the heap.
struct SmallArrayAllocator140edc4a0 {
    uint32_t capacity;
    union {
        void* heapData;
        uint8_t localData[0x20];
    };

    void* GetData() { return (capacity & 0x80000000) ? localData : heapData; }
};

struct SmallArray140edc4a0 {
    SmallArrayAllocator140edc4a0 allocator;
    BSTArrayBase count;
};

void FUN_141b11be0(SmallArrayAllocator140edc4a0* allocator);
void FUN_141b10fc0(BSTArrayBase* array);

// src: reasoned name (destroys a small array of trivially destructible items)
void FUN_140edc4a0(SmallArray140edc4a0* array)
{
    if (array->allocator.GetData()) {
        FUN_141b11be0(&array->allocator);
        array->count.size = 0;
    }
    FUN_141b10fc0(&array->count);
}
}   // namespace f4m_140edc4a0

// @f4 0x140edc520
namespace f4m_140edc520 {
extern "C" void* DAT_142d438d0[];
extern "C" void* DAT_142d438b8[];
extern "C" uint8_t* DAT_145a64318;
extern "C" void FUN_140ef9bc0(void* mgr, void* sink);
extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t arg);
extern "C" void FUN_140ee1170(void* self);

struct AutoSpinLock_140edc520 {
    BSSpinLock* lock;
    AutoSpinLock_140edc520(BSSpinLock* l) : lock(l) {
        FUN_1400244d0(l, 0);
    }
    ~AutoSpinLock_140edc520() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct FlagWrap_140edc520 {
    uint8_t val;
    ~FlagWrap_140edc520() {
        if (val) val = 0;
    }
};

struct EventSink_140edc520 {
    void* vtbl;
    ~EventSink_140edc520() {
        vtbl = DAT_142d438b8;
    }
};

struct EventSource_140edc520 : EventSink_140edc520 {
    uint8_t pad08[0x4];
    FlagWrap_140edc520 flag28;
    uint8_t padMid[0x3];
    BSSpinLock lock;

    ~EventSource_140edc520();
};

// Unregisters and clears the VPlayerAutoAimActorEvent value event source under spin-lock.
// src: reasoned name
EventSource_140edc520::~EventSource_140edc520()
{
    vtbl = DAT_142d438d0;
    if (DAT_145a64318) {
        FUN_140ef9bc0(DAT_145a64318 + 0x10, this);
    }
    {
        AutoSpinLock_140edc520 guard(&lock);
        if (flag28.val) flag28.val = 0;
        FUN_140ee1170(this);
    }
}
}   // namespace f4m_140edc520

// @f4 0x140edc5b0
namespace f4m_140edc5b0 {
extern "C" void* DAT_142d438a0[];
extern "C" void* DAT_142d43888[];
extern "C" uint8_t* DAT_145a66348;
extern "C" void FUN_140ef9d60(void* mgr, void* sink);
extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t arg);
extern "C" void FUN_140de9150(void* self);

struct AutoSpinLock_140edc5b0 {
    BSSpinLock* lock;
    AutoSpinLock_140edc5b0(BSSpinLock* l) : lock(l) {
        FUN_1400244d0(l, 0);
    }
    ~AutoSpinLock_140edc5b0() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct FlagWrap_140edc5b0 {
    uint8_t val;
    ~FlagWrap_140edc5b0() {
        if (val) val = 0;
    }
};

struct EventSink_140edc5b0 {
    void* vtbl;
    ~EventSink_140edc5b0() {
        vtbl = DAT_142d43888;
    }
};

struct EventSource_140edc5b0 : EventSink_140edc5b0 {
    uint8_t pad08[0x4];
    FlagWrap_140edc5b0 flag28;
    uint8_t padMid[0x3];
    BSSpinLock lock;

    ~EventSource_140edc5b0();
};

// Unregisters and clears the VPlayerCommandTypeEvent value event source under spin-lock.
// src: reasoned name
EventSource_140edc5b0::~EventSource_140edc5b0()
{
    vtbl = DAT_142d438a0;
    if (DAT_145a66348) {
        FUN_140ef9d60(DAT_145a66348 + 0x10, this);
    }
    {
        AutoSpinLock_140edc5b0 guard(&lock);
        if (flag28.val) flag28.val = 0;
        FUN_140de9150(this);
    }
}
}   // namespace f4m_140edc5b0

// @f4 0x140edc680
namespace f4m_140edc680 {
// NiTMap<unsigned int, unsigned char> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTMap_unsignedint_unsignedchar {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTMap and of its NiTMapBase (src: RTTI)
extern const void* const DAT_142d43848[];
extern const void* const DAT_142d43808[];
// RemoveAll of this map type
void FUN_140ef2c50(NiTMap_unsignedint_unsignedchar* map);
// NiFree
void FUN_141b3d920(void* memory);

// src: RTTI: destructor of NiTMap<unsigned int, unsigned char> (NiTMapBase destructor inlined)
void DestroyNiTMap_unsignedint_unsignedchar(NiTMap_unsignedint_unsignedchar* map)
{
    map->vtable = DAT_142d43848;
    FUN_140ef2c50(map);
    map->vtable = DAT_142d43808;
    FUN_140ef2c50(map);
    FUN_141b3d920(map->m_ppkHashTable);
}
}   // namespace f4m_140edc680

// @f4 0x140edc6c0
namespace f4m_140edc6c0 {
void NiFree(void* p);
void FUN_140ef2c50(void* self);

template <class T> class DFALL {};
template <class K, class V> class NiTMapItem {};

template <class Alloc, class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();


    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

template <class Alloc, class K, class V>
NiTMapBase<Alloc, K, V>::~NiTMapBase()
{
    FUN_140ef2c50(this);
    NiFree(m_ppkHashTable);
}

template class NiTMapBase<DFALL<NiTMapItem<uint32_t, unsigned char> >, uint32_t, unsigned char>;
}   // namespace f4m_140edc6c0

// @f4 0x140edc6f0
namespace f4m_140edc6f0 {
class hkClass;

class hkReferencedObject140edc6f0 {
public:
    virtual ~hkReferencedObject140edc6f0();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields140edc6f0 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields140edc6f0 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_140edc6f0(hkReferencedObject140edc6f0*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject140edc6f0* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_140edc6f0

// @f4 0x140edc750
namespace f4m_140edc750 {
// FUN_140edc750: runs FUN_140125010 on its part at +0x20, then FUN_141b47fb0 on itself.
// src: reasoned (name unknown)
struct Inner_140edc750 {
    uint64_t unk00;  // 00

    void FUN_140125010();
};

struct Object_140edc750 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner_140edc750 part;  // 20

    void FUN_141b47fb0();
    void FUN_140edc750();
};

void Object_140edc750::FUN_140edc750()
{
    part.FUN_140125010();
    FUN_141b47fb0();
}
}   // namespace f4m_140edc750

// @f4 0x140edc770
namespace f4m_140edc770 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// A BSTArray whose element type needs no destruction.
struct FUN_140edc770_Array_140125010_140edc770 {
    ~FUN_140edc770_Array_140125010_140edc770()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Two BSTArrays side by side.
struct FUN_140edc770_ArrayPair_140125010_140edc770 {
    FUN_140edc770_Array_140125010_140edc770 first;
    FUN_140edc770_Array_140125010_140edc770 second;
};

void FUN_140edc770(FUN_140edc770_ArrayPair_140125010_140edc770* pair)
{
    pair->second.~FUN_140edc770_Array_140125010_140edc770();
    pair->first.~FUN_140edc770_Array_140125010_140edc770();
}
}   // namespace f4m_140edc770

// @f4 0x140edc8c0
namespace f4m_140edc8c0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_140edc8c0(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_140edc8c0

// @f4 0x140edc920
namespace f4m_140edc920 {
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
void* FUN_140edc920(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_140edc920

// @f4 0x140edc960
namespace f4m_140edc960 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140edc960(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, true);
}
}   // namespace f4m_140edc960

// @f4 0x140edc9f0
namespace f4m_140edc9f0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_140edc9f0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140edc9f0

// @f4 0x140edcac0
namespace f4m_140edcac0 {
struct Data_140edcac0
{
    uint64_t a0, a8, a10;
    uint32_t d18, d1c, d20, d24, d28, d2c;
    uint64_t q30, q38, q40;
    uint32_t d48, d4c, d50;
    uint8_t b54, b55, b56, b57, b58;

    Data_140edcac0& FUN_140edcac0(const Data_140edcac0& o);
};

Data_140edcac0& Data_140edcac0::FUN_140edcac0(const Data_140edcac0& o)
{
    a0 = o.a0;
    a8 = o.a8;
    a10 = o.a10;
    d18 = o.d18;
    d1c = o.d1c;
    d20 = o.d20;
    d24 = o.d24;
    d28 = o.d28;
    d2c = o.d2c;
    q30 = o.q30;
    q38 = o.q38;
    q40 = o.q40;
    d48 = o.d48;
    d4c = o.d4c;
    d50 = o.d50;
    b54 = o.b54;
    b55 = o.b55;
    b56 = o.b56;
    b57 = o.b57;
    b58 = o.b58;
    return *this;
}
}   // namespace f4m_140edcac0

// @f4 0x140edcb50
namespace f4m_140edcb50 {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* a, const char* b);

class BSStringT_260
{
public:
    char buffer[0x108];
    char* pString;

    const char* c_str() const { return pString ? pString : ""; }
    int Compare(const char* apString) const
    {
        if (!apString)
            return pString ? 1 : 0;
        return _stricmp(c_str(), apString);
    }

    bool operator==(const BSStringT_260& arString) const;
};

bool BSStringT_260::operator==(const BSStringT_260& arString) const
{
    const char* pOther = arString.c_str();
    const char* pMine = c_str();
    int iResult;
    if (pOther)
        iResult = _stricmp(pMine, pOther);
    else
        iResult = (pString != 0);
    return iResult == 0;
}
}   // namespace f4m_140edcb50

// @f4 0x140edcbe0
namespace f4m_140edcbe0 {
extern const char DAT_142c4bb83[];
template<class T,int Limit>class FixedLengthMemoryManagementPol {public:T pMemberString[Limit];};
template<class T,int Limit,template<class,int>class Policy>class BSStringT:public Policy<T,Limit> {
public:
 T* pString;unsigned short sLen,sMaxLen;
 const T* c_str()const{return pString?pString:DAT_142c4bb83;}
  static int CompareValues(const T* safe,const T* text,const T* current) {
  int result=0;if(text)result=_stricmp(safe,text);else result=current!=0;return result;
 }
 int Compare(const T* text)const {return CompareValues(c_str(),text,pString);}
 bool operator!=(const BSStringT&)const;
};
// src: PC_PDB_2019 0x140edcbe0
template<>
bool BSStringT<char,260,FixedLengthMemoryManagementPol>::operator!=(const BSStringT& arString)const {
 return Compare(arString.c_str())!=0;
}
}   // namespace f4m_140edcbe0
