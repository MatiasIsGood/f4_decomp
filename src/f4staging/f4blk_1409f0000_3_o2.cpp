// src/f4staging/f4blk_1409f0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include <new>

// @f4 0x1409f30f0
namespace f4m_1409f30f0 {
// A heap array laid out as the engine's BSTArray: allocator block, then element count.
struct HeapArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ArrayPairOwner
{
    void* unk00;
    HeapArray first;
    HeapArray second;
};

void FUN_1409ee7b0(HeapArray* array, bool release);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);
void FUN_141b41e60(ArrayPairOwner* owner);

static inline void ClearArray(HeapArray* array)
{
    if (array->allocator.data)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
}

// Releases both arrays, destroys them, then runs the base teardown.
void FUN_1409f30f0(ArrayPairOwner* owner)
{
    FUN_1409ee7b0(&owner->first, true);
    ClearArray(&owner->second);
    ClearArray(&owner->second);
    FUN_141b10fc0(&owner->second.base);
    FUN_141b11250(&owner->second.allocator);
    ClearArray(&owner->first);
    FUN_141b10fc0(&owner->first.base);
    FUN_141b11250(&owner->first.allocator);
    FUN_141b41e60(owner);
}
}   // namespace f4m_1409f30f0

// @f4 0x1409f3510
namespace f4m_1409f3510 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1409f30f0(void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

int FUN_1409f3510(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_1409f30f0(apArg2, apArg2);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
    }
    return 1;
}
}   // namespace f4m_1409f3510

// @f4 0x1409f35a0
namespace f4m_1409f35a0 {
// The inner handler interface.  src: reasoned name
struct Handler {
    virtual void Unknown00();
    virtual bool Run(void* argument, uint32_t flags);  // +0x08
};

// The lookup record: a result byte and a handle to the handler.  src: reasoned name
struct LookupRecord {
    uint8_t* result;   // +0x00
    void** handle;     // +0x08
};

// An object that owns a lookup record.  src: reasoned name
struct LookupOwner {
    LookupRecord* record;  // +0x00
};

// Runs the handler and stores its verdict, returning whether it failed.
// src: reasoned name
bool RunLookup(LookupOwner* self, void** argument)
{
    LookupRecord* record = self->record;
    Handler* handler = *(Handler**)record->handle;

    bool value = handler->Run(*argument, 0);
    *record->result = value;
    return *record->result == 0;
}
}   // namespace f4m_1409f35a0

// @f4 0x1409f35e0
namespace f4m_1409f35e0 {
class DispatchInterface1409f35e0_1f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
uint64_t FUN_1409f55c0(uint64_t, uint32_t, uint64_t);

bool FUN_1409f35e0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(value61);
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(value151);
    const uint64_t callResult311 = reinterpret_cast<DispatchInterface1409f35e0_1f*>((value181 + 0x158))->Invoke(value91, 0);
    if (!(static_cast<uint8_t>(callResult311) == 0)) {
        const uint64_t value381 = *reinterpret_cast<const uint64_t*>(value61);
        const uint64_t value411 = *reinterpret_cast<const uint64_t*>(value61 + 0x8);
        FUN_1409f55c0(value411, 0, value381);
        const uint64_t value521 = *reinterpret_cast<const uint64_t*>(value61 + 0x10);
        *reinterpret_cast<uint8_t*>(value521) = 1;
    }
    const uint64_t value591 = *reinterpret_cast<const uint64_t*>(value61 + 0x10);
    const uint8_t value651 = *reinterpret_cast<const uint8_t*>(value591);
    return value651 == static_cast<uint8_t>(0);
}
}   // namespace f4m_1409f35e0

// @f4 0x1409f3630
namespace f4m_1409f3630 {
extern float DAT_142c48d60;  // the value passed

void FUN_14281a880(void* object, float value, uint32_t flags);  // the call

// src: reasoned name (one instance of a functor template; the first parameter is the unused functor). Calls
// 0x14281a880 on the item with DAT_142c48d60 and 0; asks to continue.
uint32_t FUN_1409f3630(void* functor, void* const* item)
{
    FUN_14281a880(*item, DAT_142c48d60, 0);
    return 1;
}
}   // namespace f4m_1409f3630

// @f4 0x1409f3660
namespace f4m_1409f3660 {
struct UnkTyped_1409f3660
{
    void* type;  // 00
};

struct UnkOwner_1409f3660
{
    void* handler;  // 00
};

extern void* DAT_145b02e50;

UnkTyped_1409f3660* FUN_1416269a0(void* object);
int FUN_1409f36c0(void* handler, void* object, UnkTyped_1409f3660* typed);
int FUN_1409f3660(UnkOwner_1409f3660* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped_1409f3660* typed = FUN_1416269a0(*object);
        if (typed->type == DAT_145b02e50)
        {
            result = FUN_1409f36c0(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace f4m_1409f3660

// @f4 0x1409f36c0
namespace f4m_1409f36c0 {
// src: reasoned (the part of the source object at 0x140)
struct Part_1409f36c0
{
    uint8_t unk00[0x10];
};

void FUN_14081bd00(void* list, Part_1409f36c0* part);
void FUN_14081a910(void* list, Part_1409f36c0* part);

// src: reasoned
struct Source_1409f36c0
{
    uint8_t        unk000[0x140];
    Part_1409f36c0 part; // 0x140
};

// src: reasoned
struct Target_1409f36c0
{
    uint8_t unk000[0x170];
    uint8_t list[0x10]; // 0x170
};

// src: reasoned
struct Action_1409f36c0
{
    int32_t FUN_1409f36c0(Target_1409f36c0* target);

    Source_1409f36c0* source; // 0x00
    bool              add;    // 0x08
};

// Adds the source's part to the target's list, or removes it. Always succeeds.
int32_t Action_1409f36c0::FUN_1409f36c0(Target_1409f36c0* target)
{
    if (add)
    {
        FUN_14081bd00(target->list, source ? &source->part : NULL);
    }
    else
    {
        FUN_14081a910(target->list, source ? &source->part : NULL);
    }
    return 1;
}
}   // namespace f4m_1409f36c0

// @f4 0x1409f3750
namespace f4m_1409f3750 {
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

void* FUN_1409f3750(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1409f3750

// @f4 0x1409f37a0
namespace f4m_1409f37a0 {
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

void* FUN_1409f37a0(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1409f37a0

// @f4 0x1409f37f0
namespace f4m_1409f37f0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

extern void FUN_141b0f450(void*, void*);
extern void FUN_141b0f2e0(void*, void*, void*);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1409f37f0 {
public:
    char pad1[8];           // Q4 debt (0x00-0x07)
    uint64_t f08;           // +0x08

    Cls1409f37f0* FUN_1409f37f0(bool flags);
};

Cls1409f37f0* Cls1409f37f0::FUN_1409f37f0(bool flags)
{
    f08 = 0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1409f37f0

// @f4 0x1409f3840
namespace f4m_1409f3840 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	NiRefObject* p0;
	unsigned __int64 u8;
};


Object* FUN_1409f3840(Object* apThis, unsigned int auiFlags)
{
	apThis->u8 = 0;
	if (NiRefObject* p0 = apThis->p0)
	{
		if (_InterlockedDecrement(&p0->m_uiRefCount) == 0)
			p0->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1409f3840

// @f4 0x1409f38b0
namespace f4m_1409f38b0 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one counted reference,
// written out). Drops the reference, deleting the object when it was the last, and returns the holder's memory to
// the engine heap when bit 0 of flags is set.
NiPointer* FUN_1409f38b0(NiPointer* holder, uint32_t flags)
{
    NiRefObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_1409f38b0

// @f4 0x1409f3920
namespace f4m_1409f3920 {
extern "C" void* DAT_142c5fba8;
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct BSInputEventUser_1409f3920 {
    uint8_t unk00[0x10];
    void* vtable;
};

extern "C" BSInputEventUser_1409f3920* FUN_1409f3920(BSInputEventUser_1409f3920* self, uint32_t flags)
{
    self->vtable = &DAT_142c5fba8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1409f3920

// @f4 0x1409f3970
namespace f4m_1409f3970 {
extern "C" void* DAT_142d11c98;
extern "C" void* DAT_142c5fba8;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

struct InputHandler_1409f3970 {
    void* vtable;
    uint64_t unk08;
    void* vtable10;
};

extern "C" InputHandler_1409f3970* FUN_1409f3970(InputHandler_1409f3970* self, uint32_t flags)
{
    self->vtable = &DAT_142d11c98;
    self->vtable10 = &DAT_142c5fba8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1409f3970

// @f4 0x1409f39d0
namespace f4m_1409f39d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1409f30f0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1409f39d0(void* apArg1, int apArg2)
{
    FUN_1409f30f0(apArg1, apArg2);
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
}   // namespace f4m_1409f39d0

// @f4 0x1409f3a30
namespace f4m_1409f3a30 {
// src: modding community (Buffout 4 PDB)
namespace BuildABot {
class ModTreeNode;
}

class ScrapHeap;

// BSTArray<BuildABot::ModTreeNode*, BSScrapArrayAllocator>
struct BuildABotModTreeNodePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(BuildABot::ModTreeNode*&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BuildABotModTreeNodePtrArrayScrap::Add(BuildABot::ModTreeNode*&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BuildABot::ModTreeNode*));
    new (&static_cast<BuildABot::ModTreeNode**>(data)[index]) BuildABot::ModTreeNode*(static_cast<BuildABot::ModTreeNode*&&>(item));
    return index;
}
}   // namespace f4m_1409f3a30

// @f4 0x1409f3a90
namespace f4m_1409f3a90 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1409f3a90(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1409f3a90

// @f4 0x1409f3af0
namespace f4m_1409f3af0 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t FUN_1409f3af0(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_1409f3af0

// @f4 0x1409f3b50
namespace f4m_1409f3b50 {
// The same machine code as BSTArray<BSTTuple<hknpBodyId,hknpBodyId>,BSTArrayHeapAllocator>::Add(BSTTuple<hknpBodyId,hknpBodyId>&&) (0x14063a330); the declarations below are named after that copy's types.

// BSTTuple<hknpBodyId,hknpBodyId>
struct BSTTupleHknpBodyIdHknpBodyId {
    BSTTupleHknpBodyIdHknpBodyId(const BSTTupleHknpBodyIdHknpBodyId& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>, BSTArrayHeapAllocator>
struct BSTTupleHknpBodyIdHknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1409f3b50(BSTTupleHknpBodyIdHknpBodyId&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BSTTupleHknpBodyIdHknpBodyIdArray::FUN_1409f3b50(BSTTupleHknpBodyIdHknpBodyId&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleHknpBodyIdHknpBodyId));
    new (&static_cast<BSTTupleHknpBodyIdHknpBodyId*>(data)[index]) BSTTupleHknpBodyIdHknpBodyId(static_cast<BSTTupleHknpBodyIdHknpBodyId&&>(item));
    return index;
}
}   // namespace f4m_1409f3b50

// @f4 0x1409f3bb0
namespace f4m_1409f3bb0 {
// BSTTuple<BGSMod::Attachment::Mod*,uchar>
struct BSTTupleBGSMod_Attachment_ModUchar {
    BSTTupleBGSMod_Attachment_ModUchar(const BSTTupleBGSMod_Attachment_ModUchar& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint8_t value1;
};
class ScrapHeap;

// BSTArray<BSTTuple<BGSMod::Attachment::Mod*,uchar>, BSScrapArrayAllocator>
struct BSTTupleBGSMod_Attachment_ModUcharArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleBGSMod_Attachment_ModUchar& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleBGSMod_Attachment_ModUcharArrayScrap::Add(const BSTTupleBGSMod_Attachment_ModUchar& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSMod_Attachment_ModUchar));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleBGSMod_Attachment_ModUchar*>(data)[index]) BSTTupleBGSMod_Attachment_ModUchar(item);
    }
    return index;
}
}   // namespace f4m_1409f3bb0

// @f4 0x1409f3c20
namespace f4m_1409f3c20 {
// BSTTuple<BGSMod::Attachment::Mod*,uchar>
struct BSTTupleBGSMod_Attachment_ModUchar {
    BSTTupleBGSMod_Attachment_ModUchar(const BSTTupleBGSMod_Attachment_ModUchar& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint8_t value1;
};

// BSTArray<BSTTuple<BGSMod::Attachment::Mod*,uchar>, BSTArrayHeapAllocator>
struct BSTTupleBGSMod_Attachment_ModUcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleBGSMod_Attachment_ModUchar& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleBGSMod_Attachment_ModUcharArray::Add(const BSTTupleBGSMod_Attachment_ModUchar& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSMod_Attachment_ModUchar));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleBGSMod_Attachment_ModUchar*>(data)[index]) BSTTupleBGSMod_Attachment_ModUchar(item);
    }
    return index;
}
}   // namespace f4m_1409f3c20

// @f4 0x1409f3c90
namespace f4m_1409f3c90 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** FUN_1409f6710(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t FUN_1409f3c90(PointerBlockPool* pool, void* const* value)
{
    void** slot = FUN_1409f6710(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_1409f3c90

// @f4 0x1409f3cc0
namespace f4m_1409f3cc0 {
// src: reasoned name. A word and a byte.
struct WordAndByte {
    void* word;    // 00
    uint8_t byte;  // 08
};

// src: reasoned name. A table with a count at +0x38.
struct CountedSlotTable {
    char unk00[0x38];
    int32_t count;  // 38
};

WordAndByte* FUN_1409f67a0(CountedSlotTable* table);  // the slot to fill (null when none)

// src: reasoned name. Copies the value into the table's slot, if any; returns the last index.
int32_t FUN_1409f3cc0(CountedSlotTable* table, const WordAndByte* value)
{
    WordAndByte* slot = FUN_1409f67a0(table);
    if (slot) {
        slot->word = value->word;
        slot->byte = value->byte;
    }
    return table->count - 1;
}
}   // namespace f4m_1409f3cc0

// @f4 0x1409f3d30
namespace f4m_1409f3d30 {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T*>::AddUninitialized, one instance of the template). Makes room for one more
// item through the scrap allocator's functor and returns its index, or -1.
uint32_t FUN_1409f3d30(ScrapPointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_1409f3d30

// @f4 0x1409f3d70
namespace f4m_1409f3d70 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_1409f3d70(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_1409f3d70

// @f4 0x1409f3db0
namespace f4m_1409f3db0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_1409f3db0(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_1409f3db0

// @f4 0x1409f3df0
namespace f4m_1409f3df0 {
// A BSTArray of 0x10-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray10 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the scrap allocator's functor and returns its index, or -1.
uint32_t FUN_1409f3df0(ScrapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace f4m_1409f3df0

// @f4 0x1409f3e30
namespace f4m_1409f3e30 {
// A BSTArray of 0x10-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray10 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_1409f3e30(HeapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace f4m_1409f3e30

// @f4 0x1409f3e70
namespace f4m_1409f3e70 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1409f3e70(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1409f3e70

// @f4 0x1409f3ec0
namespace f4m_1409f3ec0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1409f3ec0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1409f3ec0

// @f4 0x1409f3f10
namespace f4m_1409f3f10 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1409f3f10(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1409f3f10

// @f4 0x1409f3f60
namespace f4m_1409f3f60 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1409f3f60(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1409f3f60

// @f4 0x1409f3fb0
namespace f4m_1409f3fb0 {
// src: reasoned name. A block of a chunked queue: 0x100 bytes of items, then the link to the next block.
struct QueueBlock100 {
    char items[0x100];    // 000
    QueueBlock100* next;  // 100
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition {
    QueuePosition(char* item, QueueBlock100* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock100* block;  // 08
};

// src: reasoned name. A chunked queue of 0x100-byte blocks.
struct ChunkedQueue100 {
    void* unk00;           // 00
    QueueBlock100* first;  // 08
    void* unk10;           // 10
    QueueBlock100* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueueReader_1409f3fb0 : public ChunkedQueue100 {
public:
    QueuePosition FUN_1409f3fb0();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition ChunkedQueueReader_1409f3fb0::FUN_1409f3fb0()
{
    return writePosition == readPosition ? QueuePosition(ReadStart(), 0)
                                         : QueuePosition(first ? writePosition : 0, first);
}
}   // namespace f4m_1409f3fb0
