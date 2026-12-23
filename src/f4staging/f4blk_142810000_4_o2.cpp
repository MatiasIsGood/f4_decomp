// src/f4staging/f4blk_142810000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x142814010
namespace f4m_142814010 {
// src: PC_PDB_2019 0x142814010 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142c4a948[];
uint32_t FUN_141b10d80(uint8_t*, uint8_t*, uint32_t, uint32_t);

void FUN_142814010(uint64_t a0, uint64_t a1)
{
    uint64_t l18[2];
    uint32_t t0;
    uint32_t r1;
    t0 = *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x8);
    *(uint64_t*)((uint8_t*)l18 + 0x8) = a0;
    *(uint64_t*)((uint8_t*)l18) = (uint64_t)DAT_142c4a948;
    r1 = FUN_141b10d80((uint8_t*)(a0 + (uint64_t)0x10), ((uint8_t*)l18), t0, 8);
    if ((r1 != 0xffffffffu)) {
        if (((*(uint64_t*)((uint8_t*)(uint8_t*)a0) + ((uint64_t)r1 * (uint64_t)8)) != (uint64_t)0)) {
            *(uint64_t*)((uint8_t*)(uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)a0) + ((uint64_t)r1 * (uint64_t)8))) = a1;
            if ((a1 != (uint64_t)0)) {
                _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)a1 + 0x8));
                return;
            } else {
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }
}
}   // namespace f4m_142814010

// @f4 0x1428140a0
namespace f4m_1428140a0 {
struct QueuedObject
{
    void* object;
    float priority;
};

// qsort comparison of the queued objects of ShadowSceneNode::UpdateQueuedObjectLightingStart: highest value first.
int FUN_1428140a0(const void* left, const void* right)
{
    float leftPriority = static_cast<const QueuedObject*>(left)->priority;
    float rightPriority = static_cast<const QueuedObject*>(right)->priority;
    if (leftPriority > rightPriority)
        return -1;
    return rightPriority > leftPriority;
}
}   // namespace f4m_1428140a0

// @f4 0x142814180
namespace f4m_142814180 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void FUN_14010d0b0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_142814180(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14010d0b0((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_142814180

// @f4 0x142814210
namespace f4m_142814210 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_142814210(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_142814210

// @f4 0x142814230
namespace f4m_142814230 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_142814230(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142814230

// @f4 0x142814260
namespace f4m_142814260 {
// An object counted by reference (the count at +8).
struct CountedObject
{
	void* vtable;
	volatile long refCount;
};

// A counting pointer to it: taking the pointer adds a reference.
struct CountedPointer
{
	CountedObject* object;

	CountedPointer(CountedObject* a_object) : object(a_object)
	{
		if (object)
			_InterlockedIncrement(&object->refCount);
	}
};

// A BSTArray of counting pointers.
struct CountedPointerArray
{
	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10

	uint32_t FUN_142814260(CountedObject* a_object);
};

// Appends a counting pointer to the object: one slot is added at the end, then the pointer is built in it. Returns
// the slot's index, or 0xFFFFFFFF when the array could not grow.
uint32_t CountedPointerArray::FUN_142814260(CountedObject* a_object)
{
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
	uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(CountedPointer));
	if (index != 0xFFFFFFFF)
		new (static_cast<CountedPointer*>(allocator.data) + index) CountedPointer(a_object);
	return index;
}
}   // namespace f4m_142814260

// @f4 0x1428142d0
namespace f4m_1428142d0 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int FUN_1428142d0(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_1428142d0

// @f4 0x142814340
namespace f4m_142814340 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int FUN_142814340(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_142814340

// @f4 0x142814520
namespace f4m_142814520 {
void FUN_14285b860(void*, void*);
uint8_t FUN_14286e560();
uint8_t FUN_14286e570();
void FUN_14286e960(void*, void*);

void FUN_142814520(void* object, void* object2)
{
    if (FUN_14286e560() != 0) {
        if (FUN_14286e570() != 0) {
            FUN_14286e960(object, object2);
            return;
        }
    }
    FUN_14285b860(object, object2);
}
}   // namespace f4m_142814520

// @f4 0x142814570
namespace f4m_142814570 {
extern "C" bool FUN_14286e560();
extern "C" bool FUN_14286e570();
extern "C" void FUN_14286e960(void* first, void* second);
extern "C" void FUN_14285b6b0(void* first, void* second);

// Resolves a combined check: only when both gates pass is the accept path taken.
// src: reasoned name from the call graph in the executable
void PassesCombinedCheck(void* first, void* second) {
    if (FUN_14286e560() && FUN_14286e570()) {
        FUN_14286e960(first, second);
        return;
    }
    FUN_14285b6b0(first, second);
}
}   // namespace f4m_142814570

// @f4 0x142814b20
namespace f4m_142814b20 {
struct BSLight;  // BSLight

// BSTArray<BSLight*, BSTArrayHeapAllocator>
struct BSLightPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSLight*, BSLight*>: tells whether two items are the same.
struct BSLightEqualFunctor {
    bool operator()(const BSLight* a, const BSLight* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find(BSLightPtrArray& array, BSLight*& key, uint32_t start, BSLightEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSLight**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_142814b20

// @f4 0x142814b70
namespace f4m_142814b70 {
struct BSLight;  // BSLight

// BSTArray<BSLight*, BSTArrayHeapAllocator>
struct BSLightPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSLightPtrArray& array, BSLight*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSLight**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_142814b70

// @f4 0x142814bc0
namespace f4m_142814bc0 {
// An engine array of 8-byte elements (pointers): the heap block, then the element count.  src: modding community (layout)
class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    int32_t FUN_142814bc0(void* const& item, uint32_t startIndex) const;
};

// Index of the first element equal to item at or after startIndex, or -1.  src: reasoned name
int32_t BSTPointerArray::FUN_142814bc0(void* const& item, uint32_t startIndex) const
{
    int32_t index = -1;
    for (uint32_t i = startIndex; i < size && index == -1; ++i) {
        if (static_cast<void**>(data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_142814bc0

// @f4 0x142814c10
namespace f4m_142814c10 {
// The same machine code as Find<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&) (0x14001cf40); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_142814c10(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_142814c10

// @f4 0x142814c60
namespace f4m_142814c60 {
struct BSPortal;  // BSPortal

// BSTArray<BSPortal*, BSTArrayHeapAllocator>
struct BSPortalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSPortal*, BSPortal*>: tells whether two items are the same.
struct BSPortalEqualFunctor {
    bool operator()(const BSPortal* a, const BSPortal* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find(BSPortalPtrArray& array, BSPortal*& key, uint32_t start, BSPortalEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSPortal**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_142814c60

// @f4 0x142814cb0
namespace f4m_142814cb0 {
struct BSPortal;  // BSPortal

// BSTArray<BSPortal*, BSTArrayHeapAllocator>
struct BSPortalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSPortalPtrArray& array, BSPortal*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSPortal**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_142814cb0

// @f4 0x142814d00
namespace f4m_142814d00 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int FUN_142814d00(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_142814d00

// @f4 0x142814d50
namespace f4m_142814d50 {
// The same machine code as Find<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&) (0x14001cf40); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_142814d50(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_142814d50

// @f4 0x142814da0
namespace f4m_142814da0 {
// An engine array of 8-byte elements (pointers): the heap block, then the element count.  src: modding community (layout)
class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    int32_t FUN_142814da0(void* const& item, uint32_t startIndex) const;
};

// Index of the first element equal to item at or after startIndex, or -1.  src: reasoned name
int32_t BSTPointerArray::FUN_142814da0(void* const& item, uint32_t startIndex) const
{
    int32_t index = -1;
    for (uint32_t i = startIndex; i < size && index == -1; ++i) {
        if (static_cast<void**>(data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_142814da0

// @f4 0x142814df0
namespace f4m_142814df0 {
// The same machine code as Find<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&) (0x14001cf40); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_142814df0(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_142814df0

// @f4 0x142814e40
namespace f4m_142814e40 {
// An engine array of 8-byte elements (pointers): the heap block, then the element count.  src: modding community (layout)
class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    int32_t FUN_142814e40(void* const& item, uint32_t startIndex) const;
};

// Index of the first element equal to item at or after startIndex, or -1.  src: reasoned name
int32_t BSTPointerArray::FUN_142814e40(void* const& item, uint32_t startIndex) const
{
    int32_t index = -1;
    for (uint32_t i = startIndex; i < size && index == -1; ++i) {
        if (static_cast<void**>(data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_142814e40

// @f4 0x142814e90
namespace f4m_142814e90 {
// An engine array of 8-byte elements (pointers): the heap block, then the element count.  src: modding community (layout)
class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    int32_t FUN_142814e90(void* const& item, uint32_t startIndex) const;
};

// Index of the first element equal to item at or after startIndex, or -1.  src: reasoned name
int32_t BSTPointerArray::FUN_142814e90(void* const& item, uint32_t startIndex) const
{
    int32_t index = -1;
    for (uint32_t i = startIndex; i < size && index == -1; ++i) {
        if (static_cast<void**>(data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_142814e90
