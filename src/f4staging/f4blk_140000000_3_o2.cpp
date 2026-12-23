// src/f4staging/f4blk_140000000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <atomic>

// @f4 0x140003060
namespace f4m_140003060 {
// Reference slot released by the shared ref-counted release routine.
struct RefSlot
{
    void* pointer;   // +0x00
};

// Object holding two released slots at +0x08 and +0x10.
struct RefSlotHolder
{
    void*   unk00;    // +0x00
    RefSlot first;    // +0x08
    RefSlot second;   // +0x10
};

void FUN_141b41e60(RefSlot* slot);

// Releases both held references, the second one in tail position.
void FUN_140003060(RefSlotHolder* self)
{
    FUN_141b41e60(&self->second);
    return FUN_141b41e60(&self->first);
}
}   // namespace f4m_140003060

// @f4 0x1400030d0
namespace f4m_1400030d0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool alignmentRequired);

// src: initializes the memory manager and passes the requested byte count to its allocator.
void* AllocateDefaultAlignedBytes(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}
}   // namespace f4m_1400030d0

// @f4 0x140003110
namespace f4m_140003110 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

// src: uses the global memory manager's deallocator with the aligned flag clear.
void FreeDefaultAlignedAllocation(void* allocation)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, allocation, false);
}
}   // namespace f4m_140003110

// @f4 0x140003180
namespace f4m_140003180 {
// Reference-counted pointer member: its assignment operator keeps the count in
// the header ahead of the pointee.
struct RefPtr {
    void* pointee;
};

// Assigns the reference-counted pointer member at offset 8 from another object.
void FUN_141b41ed0(RefPtr* self, const RefPtr* rhs);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

// Copy assignment: copies the first member and assigns the counted pointer.
RefCountedHolder* FUN_140003180(RefCountedHolder* self, const RefCountedHolder* rhs)
{
    self->unk00 = rhs->unk00;
    FUN_141b41ed0(&self->unk08, &rhs->unk08);
    return self;
}
}   // namespace f4m_140003180

// @f4 0x1400031b0
namespace f4m_1400031b0 {
// A counted pointer to a shared object; it is declared and defined in the unit.
struct RefPtr;

// The shape of the counted pointer's assignment routine.
typedef void RefAssignFn(RefPtr* self, const RefPtr* rhs);
extern RefAssignFn FUN_141b41ed0;

// The payload of a shared record: a small POD head followed by a counted
// pointer to the shared body.
struct SharedRecord {
    int64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint8_t unk14;
    void* unk18;
};

// Copy assignment: the POD head is copied field by field and the counted
// pointer at 0x18 is assigned.
SharedRecord* FUN_1400031b0(SharedRecord* self, const SharedRecord* rhs)
{
    self->unk00 = rhs->unk00;
    self->unk08 = rhs->unk08;
    self->unk0c = rhs->unk0c;
    self->unk10 = rhs->unk10;
    self->unk14 = rhs->unk14;
    FUN_141b41ed0((RefPtr*)&self->unk18, (const RefPtr*)&rhs->unk18);
    return self;
}
}   // namespace f4m_1400031b0

// @f4 0x1400031f0
namespace f4m_1400031f0 {
// A counted pointer to a shared object; it is declared and defined in the unit.
struct RefPtr;

// The shape of the counted pointer's assignment routine.
typedef void RefAssignFn(RefPtr* self, const RefPtr* rhs);
extern RefAssignFn FUN_141b41ed0;

// A record with two counted pointers.
struct RefPair {
    int64_t unk00;
    void* unk08;
    void* unk10;
};

// Copy assignment: the leading word is copied and both counted pointers are
// assigned one after the other.
RefPair* FUN_1400031f0(RefPair* self, const RefPair* rhs)
{
    self->unk00 = rhs->unk00;
    FUN_141b41ed0((RefPtr*)&self->unk08, (const RefPtr*)&rhs->unk08);
    FUN_141b41ed0((RefPtr*)&self->unk10, (const RefPtr*)&rhs->unk10);
    return self;
}
}   // namespace f4m_1400031f0

// @f4 0x140003270
namespace f4m_140003270 {
class BSFixedString;

const char* FUN_141b41fe0(const BSFixedString* text);

// src: Reasoned from the node name passed to the MeatCuff_%s formatter.
const char* GetFixedStringData(const BSFixedString* text)
{
    return FUN_141b41fe0(text);
}
}   // namespace f4m_140003270

// @f4 0x140003280
namespace f4m_140003280 {
// Returns the pointer stored in the first slot of the object.
void *FUN_140003280(void **ppValue)
{
    return *ppValue;
}
}   // namespace f4m_140003280

// @f4 0x140003290
namespace f4m_140003290 {
struct TEntry {
    uintptr_t first;
    uintptr_t second;
};

bool FUN_140003290(TEntry** a, TEntry** b) {
    TEntry* y = *b;
    TEntry* x = *a;
    return ((x->second < y->second) & (x->first == y->first)) | (x->first < y->first);
}
}   // namespace f4m_140003290

// @f4 0x1400032c0
namespace f4m_1400032c0 {
struct Range
{
    const void* first;
    const void* second;
};

bool FUN_1400032c0(Range** a, Range** b)
{
    Range* y = *b;
    Range* x = *a;
    return ((x->second < y->second) & (x->first == y->first)) | (x->first < y->first);
}
}   // namespace f4m_1400032c0

// @f4 0x1400032f0
namespace f4m_1400032f0 {
struct Range
{
    const void* first;
    const void* second;
};

bool FUN_1400032f0(Range** a, Range** b)
{
    Range* y = *b;
    Range* x = *a;
    return ((x->second > y->second) & (x->first == y->first)) | (x->first > y->first);
}
}   // namespace f4m_1400032f0

// @f4 0x140003320
namespace f4m_140003320 {
struct Range
{
    const void* first;
    const void* second;
};

bool FUN_140003320(Range** a, Range** b)
{
    Range* y = *b;
    Range* x = *a;
    return ((x->second > y->second) & (x->first == y->first)) | (x->first > y->first);
}
}   // namespace f4m_140003320

// @f4 0x140003350
namespace f4m_140003350 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Reference slot released by the shared release routine; it sits at the start
// of the block freed below.
struct RefSlot;

typedef void RefReleaseFn(RefSlot* slot);
extern RefReleaseFn FUN_141b41e60;

void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* block, bool aligned);

// Head of the block being released: the slot first, then the field at +0x10
// that is cleared before the release.
struct ReleasedBlockHead
{
    void*    unk00;
    void*    unk08;
    uint64_t unk10;
};

// Clears the block pointer and releases the block through the default
// allocator when the low flag bit is set.
ReleasedBlockHead* FUN_140003350(ReleasedBlockHead* object, int flags)
{
    object->unk10 = 0;
    FUN_141b41e60((RefSlot*)object);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }

    return object;
}
}   // namespace f4m_140003350

// @f4 0x1400033b0
namespace f4m_1400033b0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b6d030(void* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* block, bool aligned);

// Releases a block through the default allocator when the low flag bit is set.
void* FUN_1400033b0(void* object, int flags)
{
    FUN_141b6d030(object);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }

    return object;
}
}   // namespace f4m_1400033b0

// @f4 0x140003410
namespace f4m_140003410 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b6d030(void* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* block, bool aligned);

// Releases a block through the default allocator when the low flag bit is set.
void* FUN_140003410(void* object, int flags)
{
    FUN_141b6d030(object);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }

    return object;
}
}   // namespace f4m_140003410

// @f4 0x140003470
namespace f4m_140003470 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b6d030(void* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* block, bool aligned);

// Releases a block through the default allocator when the low flag bit is set.
void* FUN_140003470(void* object, int flags)
{
    FUN_141b6d030(object);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }

    return object;
}
}   // namespace f4m_140003470

// @f4 0x1400034d0
namespace f4m_1400034d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1427acfe0(long* object);
void FUN_141b0f450(void* heap, uint32_t* state);
void FUN_141b0f2e0(void* heap, void* object, bool aligned);
void FUN_141b6d030(void* self);
}

void* FUN_1400034d0(void* self, uint32_t flags)
{
    long* object = *reinterpret_cast<long**>(static_cast<uint8_t*>(self) + 0x20);
    if (object && _InterlockedDecrement(object) == 0) {
        FUN_1427acfe0(object);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }

    FUN_141b6d030(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }

    return self;
}
}   // namespace f4m_1400034d0

// @f4 0x140003580
namespace f4m_140003580 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b6d030(void*);
void FUN_1427acfe0(void*);
void FUN_141b41e60(void*);
void FUN_141b41ed0(void*, void*);

struct S { char pad[0x18]; uint64_t f18; };
void* FUN_140003580(S* self, uint32_t flags)
{
    FUN_141b41e60(&self->f18);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140003580

// @f4 0x1400035e0
namespace f4m_1400035e0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b6d030(void*);
void FUN_1427acfe0(void*);
void FUN_141b41e60(void*);
void FUN_141b41ed0(void*, void*);

struct S { char pad[8]; uint64_t f08; uint64_t f10; };
void* FUN_1400035e0(S* self, uint32_t flags)
{
    FUN_141b41e60(&self->f10);
    FUN_141b41e60(&self->f08);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1400035e0

// @f4 0x140003650
namespace f4m_140003650 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1427acfe0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140003650(void* object, uint32_t flags)
{
    FUN_1427acfe0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140003650

// @f4 0x1400036b0
namespace f4m_1400036b0 {
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation() {}

    IAIWorldLocation* FUN_1400036b0(uint32_t deleteFlags);
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

IAIWorldLocation* IAIWorldLocation::FUN_1400036b0(uint32_t deleteFlags)
{
    IAIWorldLocation::~IAIWorldLocation();
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400036b0

// @f4 0x140003700
namespace f4m_140003700 {
typedef void (*ElementDestructor)(void* element);

void FUN_140003700(void* elements, size_t elementSize, int32_t count, ElementDestructor destroy)
{
    char* end = static_cast<char*>(elements) + count * elementSize;
    while (--count >= 0)
    {
        end -= elementSize;
        destroy(end);
    }
}
}   // namespace f4m_140003700

// @f4 0x140003780
namespace f4m_140003780 {
extern "C" void FUN_141b41ed0(void* destination, const void* source);

void* FUN_140003780(uint8_t* base, uint8_t* entry, uint8_t* destination)
{
    void** slot = reinterpret_cast<void**>(entry + 0x38);
    void* value = *slot;

    const uint32_t index = static_cast<uint32_t>(((entry - base) - 0x40000) >> 6);
    const size_t offset = (static_cast<size_t>(index) + 0xe020) << 5;

    *reinterpret_cast<uint64_t*>(destination) =
        *reinterpret_cast<const uint64_t*>(base + offset);
    *reinterpret_cast<uint32_t*>(destination + 0x08) =
        *reinterpret_cast<const uint32_t*>(base + offset + 0x08);
    *reinterpret_cast<uint32_t*>(destination + 0x0c) =
        *reinterpret_cast<const uint32_t*>(base + offset + 0x0c);
    *reinterpret_cast<uint32_t*>(destination + 0x10) =
        *reinterpret_cast<const uint32_t*>(base + offset + 0x10);
    destination[0x14] = base[offset + 0x14];

    FUN_141b41ed0(destination + 0x18, base + 0x18 + offset);
    *slot = 0;
    return value;
}
}   // namespace f4m_140003780

// @f4 0x140003800
namespace f4m_140003800 {
void FUN_141b41ed0(void* dst, const void* src);

unsigned __int64 FUN_140003800(char* base, char* elem, char* out) {
    unsigned __int64 old = *(unsigned __int64*)(elem + 0x38);
    unsigned __int64 idx = (unsigned int)(((elem - base - 0x4000) >> 6));
    char* rec = base + idx * 24;
    *(unsigned __int64*)out = *(unsigned __int64*)(rec + 0x1c400);
    FUN_141b41ed0(out + 8, rec + 0x1c408);
    FUN_141b41ed0(out + 0x10, rec + 0x1c410);
    *(unsigned __int64*)(elem + 0x38) = 0;
    return old;
}
}   // namespace f4m_140003800

// @f4 0x140003890
namespace f4m_140003890 {
template <class T, uint32_t N>
class LockFreeRing
{
public:
	void FUN_140003890(T* a_item);

	T*            slots[N];       // 00000
	uint8_t       pad0[0x80];     // 40000
	volatile long readIndex;      // 40080
	uint8_t       pad[0x7C];
	volatile long commitIndex;    // +0x100
	uint8_t       pad2[0x7C];
	volatile long writeIndex;     // +0x180
};

struct RingItem;

template <>
void LockFreeRing<RingItem, 0x8000>::FUN_140003890(RingItem* a_item)
{
	long index = writeIndex;
	for (;;) {
		long next = index + 1;
		if (((readIndex ^ next) & 0x7FFF) == 0) {
			Sleep(0);
			index = writeIndex;
			continue;
		}
		if (_InterlockedCompareExchange(&writeIndex, next, index) == index)
			break;
		index = writeIndex;
	}
	slots[index & 0x7FFF] = a_item;
	long commit = commitIndex;
	while (slots[commit & 0x7FFF]) {
		if (commitIndex == writeIndex)
			break;
		if (_InterlockedCompareExchange(&commitIndex, commit + 1, commit) != commit)
			break;
		commit = commitIndex;
	}
}
}   // namespace f4m_140003890

// @f4 0x140003960
namespace f4m_140003960 {
// src: PC_PDB_2019 0x140003960

typedef struct
{
    void*    m_slots[2048];
    char     pad0[0x80];
    volatile long m_tail;
    char     pad1[0x7c];
    volatile long m_outHead;
    char     pad2[0x7c];
    volatile long m_head;
    char     pad3[0x80];
} AddQueue;

extern "C" void FUN_140003960(AddQueue* q, void* apElement)
{
    AddQueue& self = *q;
    long head = self.m_head;
    for (;;)
    {
        long next = head + 1;
        if (((self.m_tail ^ next) & 0x7ff) == 0)
        {
            Sleep(0);
            head = self.m_head;
            continue;
        }
        if (_InterlockedCompareExchange((long*)&self.m_head, next, head) == head)
            break;
        head = self.m_head;
    }
    self.m_slots[head & 0x7ff] = apElement;
    long outHead = self.m_outHead;
    while (self.m_slots[outHead & 0x7ff] != 0)
    {
        if (self.m_outHead == self.m_head)
            break;
        if (_InterlockedCompareExchange((long*)&self.m_outHead, outHead + 1, outHead) != outHead)
            break;
        outHead = self.m_outHead;
    }
}
}   // namespace f4m_140003960

// @f4 0x140003b00
namespace f4m_140003b00 {
// The record whose member at +0x20 is handed on.
struct Record03b00
{
	void* unk00;     // 00
	void* unk08;     // 08
	void* unk10;     // 10
	void* unk18;     // 18
	void* m_member;  // 20
};

// The first argument: a handle passed by value, with a destructor; this callback does not use it.
struct Context03b00
{
	void* m_value;  // 00

	~Context03b00() {}
};

void FUN_141c815d0(void* a_first, void* a_second, void* a_third, void** a_member);

// A callback: drops its first argument, hands the next three on with the address of the record's member at +0x20.
void FUN_140003b00(Context03b00 a_context, void* a_first, void* a_second, void* a_third, Record03b00* a_record)
{
	FUN_141c815d0(a_first, a_second, a_third, &a_record->m_member);
}
}   // namespace f4m_140003b00

// @f4 0x140003b30
namespace f4m_140003b30 {
// addr: 0x14000dcf0
// src: reasoned name

extern "C" void FUN_1414a5fd0(void*, void*, void*, void*, void*);

void FUN_140003b30(void* a, void* b, void* c, void* d, char* e)
{
    FUN_1414a5fd0(b, c, d, e + 0x20, e + 0x28);
    goto done;
done:;
}
}   // namespace f4m_140003b30

// @f4 0x140003e70
namespace f4m_140003e70 {
class BSFixedString;
class FactoryManager_140003e70;

class FactoryCreator_140003e70
{
public:
    virtual ~FactoryCreator_140003e70();
    virtual void* Create();
};

FactoryManager_140003e70* FUN_140005480();
FactoryCreator_140003e70* FUN_140004370(FactoryManager_140003e70* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_140003e70(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_140003e70* creator = FUN_140004370(FUN_140005480(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_140003e70

// @f4 0x140003ec0
namespace f4m_140003ec0 {
class MemoryManager;

void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

// src: Reasoned from MemoryManager::Deallocate and its callers.
void FreeUnalignedMemory(MemoryManager* manager, void* allocation)
{
    FUN_141b0f2e0(manager, allocation, false);
}
}   // namespace f4m_140003ec0

// @f4 0x140003ed0
namespace f4m_140003ed0 {
// Drops the count by one and returns the value after the drop.
int FUN_140003ed0(std::atomic<int> *pReferenceCount)
{
    return --*pReferenceCount;
}
}   // namespace f4m_140003ed0

// @f4 0x140003ee0
namespace f4m_140003ee0 {
// Block whose word at offset 0x0C holds a reference count in its upper 20 bits.
struct RefCountedHandle
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile long refCountAndFlags;  // 0C
};

// Drops one reference and returns the remaining reference count.
int FUN_140003ee0(RefCountedHandle* handle)
{
    long current = handle->refCountAndFlags;
    long expected;
    long released;
    do {
        expected = current;
        released = expected - 0x1000;
        current = _InterlockedCompareExchange(&handle->refCountAndFlags, released, expected);
    } while (current != expected);
    return released & 0xfffff000;
}
}   // namespace f4m_140003ee0

// @f4 0x140003f10
namespace f4m_140003f10 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b6d030(void* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void FUN_140003f10(void* unused, void* object)
{
    if (object == nullptr)
        return;

    FUN_141b6d030(object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
}   // namespace f4m_140003f10

// @f4 0x140003f60
namespace f4m_140003f60 {
struct MemoryManager;
struct EntryOwner;
struct OwnedEntry;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b6d030(OwnedEntry* entry);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

void FUN_140003f60(EntryOwner* owner, OwnedEntry* entry)
{
    if (entry)
    {
        FUN_141b6d030(entry);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, entry, false);
    }
}
}   // namespace f4m_140003f60

// @f4 0x140003fb0
namespace f4m_140003fb0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b6d030(void* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void FUN_140003fb0(void* unused, void* object)
{
    if (object == nullptr)
        return;

    FUN_141b6d030(object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
}   // namespace f4m_140003fb0
