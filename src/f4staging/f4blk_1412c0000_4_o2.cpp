// src/f4staging/f4blk_1412c0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"

// @f4 0x1412c4010
namespace f4m_1412c4010 {
struct Arg3;
struct Object;

struct Arg3
{
	unsigned char u0;
};

struct Object
{
	char pad00[0x8];
	unsigned char u8;
	char pad09[0x7];
	unsigned __int64 u10;
};

void FUN_141b42770(Object*, unsigned __int64);

Object* FUN_1412c4010(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, Arg3* apArg3)
{
	FUN_141b42770(apThis, auiArg2);
	apThis->u8 = (unsigned char)apArg3->u0;
	apThis->u10 = auiArg1;
	return apThis;
}
}   // namespace f4m_1412c4010

// @f4 0x1412c4080
namespace f4m_1412c4080 {
struct Object
{
	volatile unsigned char u0;
	char pad01[0xf];
	volatile unsigned __int64 u10;
	volatile unsigned __int64 u18;
};
void FUN_140262680(Object* apThis);

Object* FUN_1412c4080(Object* apThis)
{
	apThis->u18 = 0xf;
	apThis->u10 = 0;
	apThis->u0 = 0;
	FUN_140262680(apThis);
	return apThis;
}
}   // namespace f4m_1412c4080

// @f4 0x1412c40b0
namespace f4m_1412c40b0 {
extern void* DAT_142d8da48[];
void FUN_140d3e560(void* apThis);

void** FUN_1412c40b0(void** apThis)
{
	*apThis = DAT_142d8da48;
	FUN_140d3e560(apThis);
	return apThis;
}
}   // namespace f4m_1412c40b0

// @f4 0x1412c40e0
namespace f4m_1412c40e0 {
extern const void* const DAT_142d8d828[];

void FUN_141b10fd0(void* allocator);
void FUN_141b10d00(void* arrayBase);

namespace
{
struct ZeroMember_1412c40e0
{
    ZeroMember_1412c40e0() : value(0) {}
    uint32_t value;
    uint32_t reserved;
};

class PrimaryBase_1412c40e0
{
public:
    PrimaryBase_1412c40e0()
    {
        vtable = DAT_142d8d828;
    }

    const void* const* vtable;
    ZeroMember_1412c40e0 unk08;
};

struct ArrayMember_1412c40e0
{
    ArrayMember_1412c40e0()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class RobotSelectionCallback : public PrimaryBase_1412c40e0
{
public:
    RobotSelectionCallback();

private:
    ArrayMember_1412c40e0 array;
    uint32_t unk28;
};

// src: PC_PDB_2019 0x1412c40e0
RobotSelectionCallback::RobotSelectionCallback()
{
    unk28 = 0;
}
}
}   // namespace f4m_1412c40e0

// @f4 0x1412c4160
namespace f4m_1412c4160 {
// A reference-counted base whose low 10 count bits are the strong references.  src: modding community (BSHandleRefObject)
struct BSHandleRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long refCount;
};

// The data in front of the counted base of the pointed-to objects.
struct HandleOwnerHead
{
    virtual ~HandleOwnerHead();

    void* owner;
    void* data;
    void* extra;
};

// An object that is counted through a BSHandleRefObject base placed after its first 0x20 bytes.
struct HandleCountedObject : HandleOwnerHead, BSHandleRefObject
{
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// A BSTArray of strong pointers to handle-counted objects.
struct HandleCountedObjectArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void FUN_1412c4160();
};

// Destroys the array: releases every element, frees the block and runs the base destructors.
void HandleCountedObjectArray::FUN_1412c4160()
{
    HandleCountedObject** items = (HandleCountedObject**)data;
    if (items)
    {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i)
        {
            if (items[i])
                items[i]->DecRefHandle();
        }
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1412c4160

// @f4 0x1412c4220
namespace f4m_1412c4220 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void FUN_1412c5100(TableEntry* entry, void** value);
void FUN_141b427e0(TableEntry* entry);
void FUN_141b0f450(MemoryPool* pool, int* initState);
void FUN_141b0f2e0(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void FUN_1412c4220(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                FUN_1412c5100(entry, &entry->value);
                entry->next = NULL;
                FUN_141b427e0(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_1412c4220

// @f4 0x1412c4330
namespace f4m_1412c4330 {
extern void* DAT_142d8da48[];
extern void* DAT_142c4df38[];
void FUN_140d3e590(void* apThis);

void FUN_1412c4330(void** apThis)
{
	*apThis = DAT_142d8da48;
	FUN_140d3e590(apThis);
	*apThis = DAT_142c4df38;
}
}   // namespace f4m_1412c4330

// @f4 0x1412c4360
namespace f4m_1412c4360 {
extern void* DAT_142c632f8[];
void FUN_1412c4160(void* apThis);

void FUN_1412c4360(void** apThis)
{
	FUN_1412c4160(apThis + 2);
	*apThis = DAT_142c632f8;
}
}   // namespace f4m_1412c4360

// @f4 0x1412c47d0
namespace f4m_1412c47d0 {
// src: PC_PDB_2019 0x1412c47d0 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_145aa4388;
bool FUN_140070090(uint8_t*, uint8_t*, uint8_t*);
bool FUN_14072af80(uint8_t*, uint8_t*, uint8_t*);
float FUN_1412c1530(uint8_t*, uint8_t*, float);

struct Acc50_uint64_t_1412c47d0 {
    uint8_t pad[0x50];
    uint64_t f;
    uint64_t Get() const { return f; }
};

int32_t FUN_1412c47d0(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t t0;
    bool r1;
    uint64_t t2;
    uint64_t t3;
    bool r4;
    uint64_t t5;
    uint64_t t6;
    float t7;
    float r8;
        v0 = (*(uint64_t*)(a1) != (uint64_t)0) ? ((const Acc50_uint64_t_1412c47d0*)(*(uint64_t*)(a1)))->Get() : (uint64_t)0;
    if ((v0 != (uint64_t)0)) {
        if (((uint8_t)((uint8_t)(*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)v0 + 0x10) + 0x70) >> (uint8_t)0xf) & (uint8_t)0x1) == (uint8_t)0x0)) {
            t0 = DAT_145aa4388;
            r1 = FUN_14072af80((uint8_t*)(v0 + (uint64_t)0x20), (uint8_t*)t0, (uint8_t*)t0);
            if (((uint8_t)r1 != (uint8_t)0x0)) {
                t2 = DAT_145aa4388;
                t3 = *(uint64_t*)((uint8_t*)(uint8_t*)v0 + 0x10);
                r4 = FUN_140070090((uint8_t*)t3, (uint8_t*)t2, (uint8_t*)t2);
                if (((uint8_t)r4 != (uint8_t)0x0)) {
                    t5 = *(uint64_t*)(a1);
                    t6 = *(uint64_t*)((uint8_t*)(uint8_t*)t5 + 0x48);
                    t7 = *(float*)((uint8_t*)(uint8_t*)t5 + 0x78);
                    r8 = FUN_1412c1530((uint8_t*)t6, (uint8_t*)v0, t7);
                    *(float*)(self) = (r8 + *(float*)(self));
                }
            }
        }
        v1 = v0;
    } else {
        v1 = (uint64_t)0;
    }
    return (int32_t)1;
}
}   // namespace f4m_1412c47d0

// @f4 0x1412c4870
namespace f4m_1412c4870 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b427e0(void*, int);

void* FUN_1412c4870(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b427e0(apArg1, apArg2);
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
}   // namespace f4m_1412c4870

// @f4 0x1412c48d0
namespace f4m_1412c48d0 {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char DAT_142d8da48[];
    extern char DAT_142c4df38[];
    extern int DAT_1438cce00;
    extern char DAT_1438cc980[];
    void FUN_140d3e590(void*);
    void FUN_141b0f450(void*, void*);
    void FUN_141b0f2e0(void*, void*, void*);
}

struct FUN_1412c48d0 {
    void* vptr;

    FUN_1412c48d0(int flag);
};

FUN_1412c48d0::FUN_1412c48d0(int flag)
{
    vptr = DAT_142d8da48;
    FUN_140d3e590(this);
    vptr = DAT_142c4df38;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_1412c48d0

// @f4 0x1412c4940
namespace f4m_1412c4940 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
};
void FUN_1412c4160(void* apThis);
extern void* DAT_142c632f8[];

Object* FUN_1412c4940(Object* apThis, unsigned int auiFlags)
{
	FUN_1412c4160(&apThis->k10);
	apThis->pVtable = DAT_142c632f8;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1412c4940

// @f4 0x1412c49b0
namespace f4m_1412c49b0 {
// A reference-counted engine object stored by pointer.  Only the reference
// count is touched here; it sits at 0x28 in the engine's layout.
struct RefObject {
    void* vtable;              // 0x00
    uint8_t unk08[0x20];       // 0x08
    long refCount;             // 0x28
};

// An engine array of RefObject pointers: the heap allocator first, then the
// element count.  src: reasoned from the shared BSTArray base types.
class RefArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Appends a reference and takes its own reference on it, returning the new
// element's index (or -1).  src: reasoned name
uint32_t FUN_1412c49b0(RefArray* array, RefObject* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->AddUninitialized(functor, array->capacity, sizeof(RefObject*));
    if (index != static_cast<uint32_t>(-1)) {
        RefObject** slot = reinterpret_cast<RefObject**>(array->data) + index;
        if (slot) {
            *slot = item;
            RefObject* object = item;
            if (object) {
                _InterlockedIncrement(&object->refCount);
            }
            *slot = object;
        }
    }
    return index;
}
}   // namespace f4m_1412c49b0

// @f4 0x1412c4a20
namespace f4m_1412c4a20 {
struct NiPointerActor;  // NiPointer<Actor>

// BSTArray<NiPointer<Actor>, BSTArrayHeapAllocator>
struct NiPointerActorArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerActorArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<Actor>) */);
}
}   // namespace f4m_1412c4a20

// @f4 0x1412c4a60
namespace f4m_1412c4a60 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1412c4a60(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1412c4a60

// @f4 0x1412c4d50
namespace f4m_1412c4d50 {
typedef volatile long AtomicLong;

// A node held by the array: its reference-count sub-object sits at +0x20.
struct RefCountedNode {
    virtual void unkVirtual();
    virtual void Release();
    uint32_t lockCount;  // 0x08
};

struct ArrayNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCountedNode ref;  // 0x20
};

// The heap allocator is the leading sub-object, so Deallocate() acts on the
// array itself and the element count follows it.
struct ArrayLike : BSTArrayHeapAllocator {
    uint32_t size;  // 0x10
};

void FUN_1412c4d50(ArrayLike* self, bool deallocateBuffer) {
    ArrayNode** elements = static_cast<ArrayNode**>(self->data);
    if (elements == nullptr) return;

    uint32_t count = self->size;
    if (count != 0) {
        for (size_t i = count; i != 0; --i) {
            ArrayNode* node = *elements;
            if (node != nullptr) {
                RefCountedNode* ref = &node->ref;
                if ((_InterlockedDecrement((AtomicLong*)&ref->lockCount) & 0x3ff) == 0) {
                    ref->Release();
                }
            }
            ++elements;
        }
    }

    if (deallocateBuffer) self->Deallocate();
    self->size = 0;
}
}   // namespace f4m_1412c4d50

// @f4 0x1412c4de0
namespace f4m_1412c4de0 {
struct TargetObject
{
    uint8_t unknown000[8];
    uint8_t unknown008;
    uint8_t unknown009[7];
    void* unknown010;
};

void FUN_141b42770(TargetObject* object, void* data);

void FUN_1412c4de0(TargetObject* object, void* value, void* data, uint8_t* source)
{
    if (object == NULL)
        return;
    FUN_141b42770(object, data);
    uint8_t byte = *source;
    object->unknown010 = value;
    object->unknown008 = byte;
}
}   // namespace f4m_1412c4de0

// @f4 0x1412c4e20
namespace f4m_1412c4e20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1412c4e20(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1412c4e20

// @f4 0x1412c4e60
namespace f4m_1412c4e60 {
uint32_t FUN_14211cf90();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412c4e60(char* arg0)
{
    uint32_t result1 = FUN_14211cf90();
    if (result1 == 0) {
        *reinterpret_cast<uint64_t*>(arg0) -= 1;
    }
}
}   // namespace f4m_1412c4e60

// @f4 0x1412c4e90
namespace f4m_1412c4e90 {
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    uint32_t refCount;
};

struct TESObjectREFR
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRefObject;
};

struct RefPointerArray
{
    TESObjectREFR** data;
};

void FUN_1412c4e90(RefPointerArray* array, uint32_t start, uint32_t count)
{
    TESObjectREFR** entry = array->data + start;
    for (uint32_t i = 0; i < count; ++i)
    {
        TESObjectREFR* ref = entry[i];
        if (ref)
        {
            BSHandleRefObject* obj = &ref->handleRefObject;
            if ((_InterlockedDecrement((long*)&obj->refCount) & 0x3FF) == 0)
                obj->DeleteThis();
        }
    }
}
}   // namespace f4m_1412c4e90

// @f4 0x1412c4f10
namespace f4m_1412c4f10 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* FUN_1412c4f10(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_1412c4f10

// @f4 0x1412c4f70
namespace f4m_1412c4f70 {
// FUN_1412c4f70: looks a 64-bit key up in a scatter table of one-byte values; when it is there, copies its value out.
// Returns whether it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef unsigned char uint8_t;

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

// A BSTScatterTable (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint8_t value;
        Entry* next;
    };

    bool FUN_1412c4f70(const uint64_t& key, uint8_t& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[8];
    Entry* entries;
};

bool ScatterTable::FUN_1412c4f70(const uint64_t& key, uint8_t& value) const
{
    uint32_t hash = HashKey(key);
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace f4m_1412c4f70
