// src/f4staging/f4blk_1426f0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1426fa070
namespace f4m_1426fa070 {
struct Object_1426f9f70 {
    char head[8];
    char value[1];  // 08
};
void FUN_141b41d70(Object_1426f9f70* object);

// Constructs the object (when there is one) through FUN_141b41d70, then sets the flag bit in its first word.
Object_1426f9f70* FUN_1426fa070(Object_1426f9f70* object, void* other, bool flag)
{
    if (object) {
        FUN_141b41d70(object);
    }
    *reinterpret_cast<uint64_t*>(object->head) |= static_cast<uint8_t>(flag);
    return object;
}
}   // namespace f4m_1426fa070

// @f4 0x1426fa0a0
namespace f4m_1426fa0a0 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_1426fa0a0 {
    void* unk00;
    uint64_t unk08;
    uint8_t unk10;
};

extern "C" BSFixedString_1426fa0a0* FUN_1426fa0a0(BSFixedString_1426fa0a0* self, const BSFixedString_1426fa0a0* other)
{
    FUN_141b41d70(self, other);
    self->unk08 = other->unk08;
    self->unk10 = other->unk10;
    return self;
}
}   // namespace f4m_1426fa0a0

// @f4 0x1426fa0e0
namespace f4m_1426fa0e0 {
uint64_t FUN_141b41ca0();

uint64_t FUN_1426fa0e0(uint64_t arg1)
{
    FUN_141b41ca0();
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
    return arg1;
}
}   // namespace f4m_1426fa0e0

// @f4 0x1426fa190
namespace f4m_1426fa190 {
extern void FUN_141b41e60(void* elem);
extern void FUN_141b114b0(void* self);
extern void FUN_141b10fc0(void* base);

void FUN_1426fa190(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_141b41e60(data);
                data += 0x8;
                --n;
            } while (n != 0);
        }
        FUN_141b114b0(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    FUN_141b10fc0(base + 0x18);
}
}   // namespace f4m_1426fa190

// @f4 0x1426fa2c0
namespace f4m_1426fa2c0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_1426fa2c0(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_1426fa2c0(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_1426fa2c0

// @f4 0x1426fa300
namespace f4m_1426fa300 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_1426fa300(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_1426fa300(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_1426fa300

// @f4 0x1426fa360
namespace f4m_1426fa360 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_14054afd0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void** FUN_1426fa360(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            FUN_14054afd0(old);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace f4m_1426fa360

// @f4 0x1426fa3d0
namespace f4m_1426fa3d0 {
struct Object_1426fa430 {
    char head[8];
    char value[1];  // 08
};
struct Bits_1426fa3d0 {
    uint32_t low : 9;
    uint32_t high : 23;
};
struct Object_1426fa3d0 {
    char head[8];
    Bits_1426fa3d0 bits;  // 08
};
void FUN_141b41ed0(Object_1426fa430* object);

// Copy-constructs the object: its head through FUN_141b41ed0, then both bit fields at +8.
Object_1426fa3d0* FUN_1426fa3d0(Object_1426fa3d0* object, const Object_1426fa3d0* other)
{
    FUN_141b41ed0(reinterpret_cast<Object_1426fa430*>(object));
    object->bits.low = other->bits.low;
    object->bits.high = other->bits.high;
    return object;
}
}   // namespace f4m_1426fa3d0

// @f4 0x1426fa430
namespace f4m_1426fa430 {
struct Object_1426fa430 {
    char head[8];
    char value[1];  // 08
};
void FUN_141b41ed0(Object_1426fa430* object);
void FUN_14054b350(void* value, void* source);

// Copy-constructs the object: its head through FUN_141b41ed0, its value at +8 through FUN_14054b350.
Object_1426fa430* FUN_1426fa430(Object_1426fa430* object, Object_1426fa430* other)
{
    FUN_141b41ed0(object);
    FUN_14054b350(object->value, other->value);
    return object;
}
}   // namespace f4m_1426fa430

// @f4 0x1426fa460
namespace f4m_1426fa460 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned char u10;
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned char u10;
};

void FUN_141b41ed0();

Object* FUN_1426fa460(Object* apThis, Arg1* apArg1)
{
	FUN_141b41ed0();
	apThis->u8 = apArg1->u8;
	apThis->u10 = (unsigned char)apArg1->u10;
	return apThis;
}
}   // namespace f4m_1426fa460

// @f4 0x1426fa6b0
namespace f4m_1426fa6b0 {
void FUN_140035720();

int FUN_1426fa6b0()
{
    FUN_140035720();
    return 1;
}
}   // namespace f4m_1426fa6b0

// @f4 0x1426fa6d0
namespace f4m_1426fa6d0 {
// FUN_1426fa6d0: assigns the key the next sequential id and inserts the pair into the owner's
// hash table, growing the table until the insert succeeds. Returns 1.

struct IdHash
{
    unsigned int value;
};

void FUN_141b10830(IdHash* a_out, void* a_key, unsigned int a_seed);

struct IdTable
{
    bool FUN_1426f9a50(void* a_entries, unsigned int a_hash, void** a_key, unsigned int* a_value, void** a_slot);
    void FUN_1426fc330();

    unsigned char pad00[0x20];
    void* entries;
};

struct IdTableOwner
{
    void* unk00;
    IdTable table;
};

struct IdAssigner
{
    unsigned int FUN_1426fa6d0(void** a_key);

    IdTableOwner* owner;
    unsigned int nextID;
};

struct PendingInsert
{
    unsigned int id;
    IdHash hash;
    unsigned long long unused;
};

unsigned int IdAssigner::FUN_1426fa6d0(void** a_key)
{
    PendingInsert pending;
    pending.id = nextID;
    nextID = pending.id + 1;
    IdTable* table = &owner->table;
    FUN_141b10830(&pending.hash, *a_key, 0);
    unsigned int hashValue = pending.hash.value;
    void* slot;
    while (!table->FUN_1426f9a50(table->entries, hashValue, a_key, &pending.id, &slot)) {
        table->FUN_1426fc330();
    }
    return 1;
}
}   // namespace f4m_1426fa6d0

// @f4 0x1426fa780
namespace f4m_1426fa780 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1426fa780(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1426fa780

// @f4 0x1426fa7f0
namespace f4m_1426fa7f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1426f0960(void*, int);

void* FUN_1426fa7f0(void* apArg1, int apArg2)
{
    FUN_1426f0960((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1426fa7f0

// @f4 0x1426fa850
namespace f4m_1426fa850 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1426fa850(void* apArg1, int apArg2)
{
    FUN_141b41e60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1426fa850

// @f4 0x1426fa8b0
namespace f4m_1426fa8b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1426f3140(void*, int);

void* FUN_1426fa8b0(void* apArg1, int apArg2)
{
    FUN_1426f3140(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1426fa8b0

// @f4 0x1426fa910
namespace f4m_1426fa910 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1426fa200(void*, int);

void* FUN_1426fa910(void* apArg1, int apArg2)
{
    FUN_1426fa200(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1426fa910

// @f4 0x1426fa970
namespace f4m_1426fa970 {
// Releases a held reference-counted object and optionally frees the holder.

extern MemoryManager DAT_1438cc980;

struct RefCountedObject
{
    virtual void DeleteThis(unsigned int a_flags);
    long refCount;
};

struct RefHolder
{
    void* owner;
    RefCountedObject* object;
};

extern unsigned int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_manager, unsigned int* a_state);

RefHolder* FUN_1426fa970(RefHolder* a_this, unsigned int a_flags)
{
    RefCountedObject* object = a_this->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        object->DeleteThis(1);
    if (a_flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(a_this, false);
    }
    return a_this;
}
}   // namespace f4m_1426fa970

// @f4 0x1426fa9e0
namespace f4m_1426fa9e0 {
extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap's start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* heap, int32_t* state);  // starts the heap on first use

// A pooled, reference-counted string.  src: modding community
class BSFixedString {
public:
    ~BSFixedString();

    uintptr_t data;
};

// An object that starts with a string whose lowest pointer bit is used as a mark.
struct MarkedName {
    BSFixedString name;
};

// Deleting destructor: releases the string and, when bit 0 of flags is set, returns the object's memory to the heap.
void* FUN_1426fa9e0(MarkedName* object, uint32_t flags)
{
    object->name.data &= ~(uintptr_t)1;
    object->name.~BSFixedString();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1426fa9e0

// @f4 0x1426faa40
namespace f4m_1426faa40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1426faa40(void* apArg1, int apArg2)
{
    FUN_141b41e60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1426faa40

// @f4 0x1426faaa0
namespace f4m_1426faaa0 {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

namespace BSScript {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class PropertyGroupInfo : public BSIntrusiveRefCounted {
};
}

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<BSScript::PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount> BSScript_PropertyGroupInfoPtr;

// BSTArray<BSTSmartPointer<BSScript::PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSScript_PropertyGroupInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSScript_PropertyGroupInfoPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t BSScript_PropertyGroupInfoPtrArray::Add(const BSScript_PropertyGroupInfoPtr& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSScript_PropertyGroupInfoPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSScript_PropertyGroupInfoPtr*>(data)[index]) BSScript_PropertyGroupInfoPtr(item);
    }
    return index;
}
}   // namespace f4m_1426faaa0

// @f4 0x1426fab80
namespace f4m_1426fab80 {
struct BSTSmartPointerBSScript_PropertyGroupInfoBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSScript::PropertyGroupInfo,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSScript::PropertyGroupInfo,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSScript_PropertyGroupInfoBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSScript_PropertyGroupInfoBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSScript::PropertyGroupInfo,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1426fab80
