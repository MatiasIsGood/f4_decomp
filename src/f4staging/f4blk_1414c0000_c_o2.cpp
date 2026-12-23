// src/f4staging/f4blk_1414c0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1414cc030
namespace f4m_1414cc030 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char DAT_14382a4d0;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void FUN_1414cc030();
};

void BufferStub::FUN_1414cc030()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&DAT_14382a4d0;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1414cc030

// @f4 0x1414cc090
namespace f4m_1414cc090 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_1414cc090(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1414cc090

// @f4 0x1414cc0f0
namespace f4m_1414cc0f0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_1414cc0f0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1414cc0f0

// @f4 0x1414cc150
namespace f4m_1414cc150 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_1414cc150(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1414cc150

// @f4 0x1414cc230
namespace f4m_1414cc230 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
struct Host { uint64_t unk00[4]; hkArray8 m_arr; };
void FUN_1414cc230(Host* self) {
    self->m_arr.m_size = 0;
    if (self->m_arr.m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_arr.m_data, (self->m_arr.m_capacityAndFlags & 0x3fffffff) * 8);
    }
    self->m_arr.m_data = 0;
    self->m_arr.m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1414cc230

// @f4 0x1414cc2a0
namespace f4m_1414cc2a0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
struct Host { uint64_t unk00[4]; hkArray8 m_arr; };
void FUN_1414cc2a0(Host* self) {
    self->m_arr.m_size = 0;
    if (self->m_arr.m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_arr.m_data, (self->m_arr.m_capacityAndFlags & 0x3fffffff) * 8);
    }
    self->m_arr.m_data = 0;
    self->m_arr.m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1414cc2a0

// @f4 0x1414cc310
namespace f4m_1414cc310 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
struct Host { uint64_t unk00[4]; hkArray8 m_arr; };
void FUN_1414cc310(Host* self) {
    self->m_arr.m_size = 0;
    if (self->m_arr.m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_arr.m_data, (self->m_arr.m_capacityAndFlags & 0x3fffffff) * 8);
    }
    self->m_arr.m_data = 0;
    self->m_arr.m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1414cc310

// @f4 0x1414cc380
namespace f4m_1414cc380 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
struct Host { uint64_t unk00[4]; hkArray8 m_arr; };
void FUN_1414cc380(Host* self) {
    self->m_arr.m_size = 0;
    if (self->m_arr.m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_arr.m_data, (self->m_arr.m_capacityAndFlags & 0x3fffffff) * 8);
    }
    self->m_arr.m_data = 0;
    self->m_arr.m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1414cc380

// @f4 0x1414cc3f0
namespace f4m_1414cc3f0 {
struct _1414cc3f0_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void __fastcall Free(void* p, uint32_t bytes) = 0;
};

extern "C" uint8_t DAT_14382a4d0[];

struct _1414cc3f0_Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void _1414cc3f0_Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_1414cc3f0_Alloc*)DAT_14382a4d0)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0x90);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace f4m_1414cc3f0

// @f4 0x1414cc450
namespace f4m_1414cc450 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_1414cc450(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1414cc450

// @f4 0x1414cc4b0
namespace f4m_1414cc4b0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_1414cc4b0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1414cc4b0

// @f4 0x1414cc510
namespace f4m_1414cc510 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char DAT_14382a4d0;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void FUN_1414cc510();
};

void BufferStub::FUN_1414cc510()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&DAT_14382a4d0;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1414cc510

// @f4 0x1414cc570
namespace f4m_1414cc570 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char DAT_14382a4d0;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void FUN_1414cc570();
};

void BufferStub::FUN_1414cc570()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&DAT_14382a4d0;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1414cc570

// @f4 0x1414cc5d0
namespace f4m_1414cc5d0 {
class hkClass;

class hkReferencedObject1414cc5d0 {
public:
    virtual ~hkReferencedObject1414cc5d0();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1414cc5d0 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1414cc5d0 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1414cc5d0(hkReferencedObject1414cc5d0*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1414cc5d0* object = slot;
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
}   // namespace f4m_1414cc5d0

// @f4 0x1414cc630
namespace f4m_1414cc630 {
class hkClass;

class hkReferencedObject1414cc630 {
public:
    virtual ~hkReferencedObject1414cc630();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1414cc630 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1414cc630 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1414cc630(hkReferencedObject1414cc630*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1414cc630* object = slot;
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
}   // namespace f4m_1414cc630

// @f4 0x1414cc690
namespace f4m_1414cc690 {
class hkClass;

class hkReferencedObject1414cc690 {
public:
    virtual ~hkReferencedObject1414cc690();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1414cc690 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1414cc690 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1414cc690(hkReferencedObject1414cc690*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1414cc690* object = slot;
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
}   // namespace f4m_1414cc690

// @f4 0x1414cc6f0
namespace f4m_1414cc6f0 {
class hkClass;

class hkReferencedObject1414cc6f0 {
public:
    virtual ~hkReferencedObject1414cc6f0();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1414cc6f0 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1414cc6f0 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1414cc6f0(hkReferencedObject1414cc6f0*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1414cc6f0* object = slot;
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
}   // namespace f4m_1414cc6f0

// @f4 0x1414cc750
namespace f4m_1414cc750 {
union ReferenceState
{
    long combined;
    volatile long atomic;
    struct
    {
        uint32_t count : 16;
        uint32_t allocationSize : 16;
    } fields;
    struct
    {
        uint16_t count;
        uint16_t allocationSize;
    } parts;
};

struct HavokObject
{
    virtual void Destroy();
    virtual void GetClassType();
    virtual void CalculateContentStatistics();
    virtual void DeleteThis();

    ReferenceState state;

    void RemoveReference()
    {
        long previous;
        uint32_t next;
        do
        {
            previous = state.atomic;
            ReferenceState updated;
            updated.combined = previous;
            --updated.fields.count;
            next = updated.combined;
        }
        while (_InterlockedCompareExchange(&state.atomic, next, previous) != previous);

        if (static_cast<uint16_t>(next) == 0)
            DeleteThis();
    }
};

struct Reference
{
    HavokObject* object;

    void FUN_1414cc750();
};

void Reference::FUN_1414cc750()
{
    HavokObject* current = object;
    if (current && current->state.parts.allocationSize)
        current->RemoveReference();
    object = 0;
}
}   // namespace f4m_1414cc750

// @f4 0x1414cc7b0
namespace f4m_1414cc7b0 {
class hkClass;

class hkReferencedObject1414cc7b0 {
public:
    virtual ~hkReferencedObject1414cc7b0();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1414cc7b0 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1414cc7b0 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1414cc7b0(hkReferencedObject1414cc7b0*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1414cc7b0* object = slot;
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
}   // namespace f4m_1414cc7b0

// @f4 0x1414cc810
namespace f4m_1414cc810 {
class hkClass;

class hkReferencedObject1414cc810 {
public:
    virtual ~hkReferencedObject1414cc810();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1414cc810 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1414cc810 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1414cc810(hkReferencedObject1414cc810*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1414cc810* object = slot;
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
}   // namespace f4m_1414cc810

// @f4 0x1414cc870
namespace f4m_1414cc870 {
struct RefObject {
    virtual void unk00() {}
    virtual void unk08() {}
    virtual void unk10() {}
    virtual void release() {}
    union {
        volatile long refCount;
        struct {
            uint16_t count;
            uint16_t flags;
        };
    };
};

struct PointerHolder {
    RefObject* object;
};

void FUN_1414cc870(PointerHolder* holder)
{
    RefObject* object;
    memcpy(&object, holder, sizeof(object));
    if (object == nullptr || object->flags == 0) {
        holder->object = nullptr;
        return;
    }

    long oldCount;
    long newCount;
    do {
        oldCount = object->refCount;
        newCount = (oldCount & 0xFFFF0000L) | ((oldCount - 1) & 0xFFFFL);
    } while (_InterlockedCompareExchange(&object->refCount, newCount, oldCount) != oldCount);

    if ((newCount & 0xFFFFL) == 0)
        object->release();
    holder->object = nullptr;
}
}   // namespace f4m_1414cc870

// @f4 0x1414cc8d0
namespace f4m_1414cc8d0 {
class hkClass;

class hkReferencedObject1414cc8d0 {
public:
    virtual ~hkReferencedObject1414cc8d0();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1414cc8d0 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1414cc8d0 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1414cc8d0(hkReferencedObject1414cc8d0*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1414cc8d0* object = slot;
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
}   // namespace f4m_1414cc8d0

// @f4 0x1414cc930
namespace f4m_1414cc930 {
class hkClass;

class hkReferencedObject1414cc930 {
public:
    virtual ~hkReferencedObject1414cc930();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1414cc930 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1414cc930 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1414cc930(hkReferencedObject1414cc930*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1414cc930* object = slot;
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
}   // namespace f4m_1414cc930

// @f4 0x1414ccab0
namespace f4m_1414ccab0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_1414ccab0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1414ccab0

// @f4 0x1414ccce0
namespace f4m_1414ccce0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
struct Host { uint64_t unk00[4]; hkArray8 m_arr; };
void FUN_1414ccce0(Host* self) {
    self->m_arr.m_size = 0;
    if (self->m_arr.m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_arr.m_data, (self->m_arr.m_capacityAndFlags & 0x3fffffff) * 8);
    }
    self->m_arr.m_data = 0;
    self->m_arr.m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1414ccce0

// @f4 0x1414ccd50
namespace f4m_1414ccd50 {
class hkClass;

class hkReferencedObject1414ccd50 {
public:
    virtual ~hkReferencedObject1414ccd50();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1414ccd50 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1414ccd50 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1414ccd50(hkReferencedObject1414ccd50*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1414ccd50* object = slot;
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
}   // namespace f4m_1414ccd50

// @f4 0x1414ccf20
namespace f4m_1414ccf20 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
struct Host { uint64_t unk00[4]; hkArray8 m_arr; };
void FUN_1414ccf20(Host* self) {
    self->m_arr.m_size = 0;
    if (self->m_arr.m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_arr.m_data, (self->m_arr.m_capacityAndFlags & 0x3fffffff) * 8);
    }
    self->m_arr.m_data = 0;
    self->m_arr.m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1414ccf20

// @f4 0x1414ccfa0
namespace f4m_1414ccfa0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_1414ccfa0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1414ccfa0
