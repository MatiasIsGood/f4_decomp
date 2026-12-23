// src/f4staging/f4blk_1407d0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <cstdint>

// @f4 0x1407d5170
namespace f4m_1407d5170 {
extern "C" {
    void FUN_141b10d00(void* param1);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint32_t unk_field_9;
};

TargetObject* FUN_1407d5170(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    FUN_141b10d00((uint8_t*)self + 0x78);
    return self;
}
}   // namespace f4m_1407d5170

// @f4 0x1407d51d0
namespace f4m_1407d51d0 {
struct BSSoundHandle;  // BSSoundHandle
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSSoundHandle, BSTArrayHeapAllocator>
struct BSSoundHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1407d51d0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSSoundHandleArray::FUN_1407d51d0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1407d51d0

// @f4 0x1407d5210
namespace f4m_1407d5210 {
// FUN_1407d5210: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1407d5210 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1407d5210 {
    void FUN_1407d5210();

    SmallArrayAllocator_1407d5210 allocator;  // 00
    BSTArrayBase              base;       // 78
};

void SmallArray_1407d5210::FUN_1407d5210()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_1407d5210

// @f4 0x1407d52d0
namespace f4m_1407d52d0 {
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

void FUN_1407d5d90(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1407d52d0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_1407d5d90(entry, &entry->owner);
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
}   // namespace f4m_1407d52d0

// @f4 0x1407d53f0
namespace f4m_1407d53f0 {
// FUN_1407d53f0: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1407d53f0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1407d53f0 {
    void FUN_1407d53f0();

    SmallArrayAllocator_1407d53f0 allocator;  // 00
    BSTArrayBase              base;       // 78
};

void SmallArray_1407d53f0::FUN_1407d53f0()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_1407d53f0

// @f4 0x1407d54b0
namespace f4m_1407d54b0 {
void FUN_141ac8110(void*, void*);
void FUN_141ac88c0(void*, unsigned char);

int FUN_1407d54b0(void* apArg1, void* apArg2)
{
    FUN_141ac8110(apArg2, apArg2);
    FUN_141ac88c0(apArg2, 1);
    return 1;
}
}   // namespace f4m_1407d54b0

// @f4 0x1407d54e0
namespace f4m_1407d54e0 {
struct SignalHandle
{
    uint32_t id;
    uint32_t state;
};
struct SignalList;
struct SignalCount;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

bool FUN_141ac8110(SignalHandle* signal) throw();
void FUN_141ac88c0(SignalHandle* signal, bool release) throw();
void FUN_141b111f0(SignalList* signals) throw();
void FUN_141b10fc0(SignalCount* count) throw();
void FUN_141b11250(SignalList* signals) throw();
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct SignalCount
{
    uint32_t value;
    __forceinline ~SignalCount() throw() { FUN_141b10fc0(this); }
};

struct SignalAllocator
{
    SignalHandle* entries;
    uint32_t capacity;
    uint32_t allocationFlags;

    __forceinline ~SignalAllocator() throw()
    {
        FUN_141b11250(reinterpret_cast<SignalList*>(this));
    }
};

struct SignalList : SignalAllocator
{
    SignalCount count;

    SignalHandle* Begin() const { return count.value == 0 ? 0 : entries; }
    SignalHandle* End() const { return count.value == 0 ? 0 : entries + count.value; }

    __forceinline ~SignalList() throw()
    {
        SignalHandle* current = Begin();
        SignalHandle* end = End();
        while (current != end)
        {
            FUN_141ac8110(current);
            FUN_141ac88c0(current, true);
            ++current;
        }
        if (entries)
        {
            FUN_141b111f0(this);
            count.value = 0;
        }
    }
};

struct Callback;
struct CallbackData;

void FUN_1407d54e0(Callback*, CallbackData*, SignalList* signals)
{
    if (signals)
    {
        signals->SignalList::~SignalList();
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, signals, false);
    }
}
}   // namespace f4m_1407d54e0

// @f4 0x1407d55b0
namespace f4m_1407d55b0 {
struct Arg1;
struct Local10;
struct Object;

struct Member30_Arg1
{
	char data[0x30];
};

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x1c];
	Member30_Arg1 k30;
	unsigned char u60;
};

struct Local10
{
	char pad00[0x8];
};

struct Object
{
	unsigned char u0;
};

void FUN_141aee0e0(void*, void*);
void FUN_141aee1d0(void*, unsigned char, unsigned int);
void FUN_141aee240(void*, unsigned char, unsigned int);

unsigned int FUN_1407d55b0(Object* apThis, Arg1* apArg1)
{
	Local10 kLocal10;
	if (apArg1)
	{
	if (!((unsigned char)(apArg1->u10 >> 5) & 1))
	{
	if ((apArg1->u60 & 1))
	{
	FUN_141aee0e0(&kLocal10, &apArg1->k30);
	if (apThis->u0)
	{
	FUN_141aee1d0(&kLocal10, 1, 0x64);
	return 1;
	}
	FUN_141aee240(&kLocal10, 1, 0x64);
	}
	}
	}
	return 1;
}
}   // namespace f4m_1407d55b0

// @f4 0x1407d5610
namespace f4m_1407d5610 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_1407d5610(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407d5610

// @f4 0x1407d5690
namespace f4m_1407d5690 {
extern char DAT_142c496c8;                 // ??_7IAllocatorFunctor@BSTArrayBase@@6B@
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1407d5690 {
public:
    void* vtbl;             // +0x00

    Cls1407d5690* FUN_1407d5690(int flags);
};

Cls1407d5690* Cls1407d5690::FUN_1407d5690(int flags)
{
    vtbl = &DAT_142c496c8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1407d5690

// @f4 0x1407d56e0
namespace f4m_1407d56e0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

void* FUN_1407d56e0(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407d56e0

// @f4 0x1407d5730
namespace f4m_1407d5730 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1407d5730(PointerArray* array, void* const& item) {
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
}   // namespace f4m_1407d5730

// @f4 0x1407d5790
namespace f4m_1407d5790 {
// src: reasoned name (BSTSmallArray<NiPoint3, 108-byte inline buffer>::push_back): appends a copy of the point and
// returns its index, or -1 if the block could not grow.

// The heap-or-inline block of a BSTSmallArray: the top bit of the capacity word marks the inline buffer.
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<108> > vtable)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

// src: Gamebryo (NiPoint3)
struct NiPoint31407d5790
{
    float x, y, z;
};

class PointSmallArray1407d5790 : public BSTSmallArrayHeapAllocator<108>, public BSTArrayBase
{
public:
    uint32_t PushBack(const NiPoint31407d5790& item);
};

uint32_t PointSmallArray1407d5790::PushBack(const NiPoint31407d5790& item)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<108> > functor(this);
    uint32_t index = AddUninitialized(functor, capacity & 0x7FFFFFFF, sizeof(NiPoint31407d5790));
    if (index != 0xFFFFFFFF) {
        NiPoint31407d5790* items = (capacity & 0x80000000) ? (NiPoint31407d5790*)local : (NiPoint31407d5790*)heap;
        new (&items[index]) NiPoint31407d5790(item);
    }
    return index;
}
}   // namespace f4m_1407d5790

// @f4 0x1407d5820
namespace f4m_1407d5820 {
struct BSSoundHandle;  // BSSoundHandle

// BSTArray<BSSoundHandle, BSTArrayHeapAllocator>
struct BSSoundHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSSoundHandleArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSSoundHandle) */);
}
}   // namespace f4m_1407d5820

// @f4 0x1407d5860
namespace f4m_1407d5860 {
extern const void* const DAT_142d02518[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSizeC(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {DAT_142d02518, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x78)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0xc);
}
}   // namespace f4m_1407d5860

// @f4 0x1407d58a0
namespace f4m_1407d58a0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_1407d58a0(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 108); }
}   // namespace f4m_1407d58a0

// @f4 0x1407d58b0
namespace f4m_1407d58b0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1407d58b0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1407d58b0

// @f4 0x1407d5910
namespace f4m_1407d5910 {
struct BSSoundHandle;  // BSSoundHandle

// BSTArray<BSSoundHandle, BSTArrayHeapAllocator>
struct BSSoundHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSSoundHandleArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1407d5910

// @f4 0x1407d5940
namespace f4m_1407d5940 {
// FUN_1407d5940: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1407d5940 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
};

struct SmallArray_1407d5940 {
    void FUN_1407d5940(bool a_freeMemory);

    SmallArrayAllocator_1407d5940 allocator;  // 00
    BSTArrayBase              base;       // 78
};

void SmallArray_1407d5940::FUN_1407d5940(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_1407d5940

// @f4 0x1407d59d0
namespace f4m_1407d59d0 {
class PinnedArrayAllocator;
void FUN_141b11be0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_1407d59d0();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_1407d59d0()
{
    FUN_141b11be0(allocator);
}
}   // namespace f4m_1407d59d0

// @f4 0x1407d59e0
namespace f4m_1407d59e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1407d59e0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1407d59e0

// @f4 0x1407d5a50
namespace f4m_1407d5a50 {
// Empty stub: performs no work and returns to the caller.
void __stdcall FUN_1407d5a50() {}
}   // namespace f4m_1407d5a50

// @f4 0x1407d5a60
namespace f4m_1407d5a60 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1407d5ad0(void*);

void FUN_1407d5a60(Object* apArg1)
{
    FUN_1407d5ad0(&apArg1->m8);
}
}   // namespace f4m_1407d5a60

// @f4 0x1407d5a70
namespace f4m_1407d5a70 {
struct FUN_1407d5a70_Entry {
    uint64_t key;
    uint64_t value;
    FUN_1407d5a70_Entry* next;
};

struct FUN_1407d5a70_Table {
    uint32_t reserved;
    uint32_t capacity;
    uint64_t pad;
    FUN_1407d5a70_Entry* sentinel;
};

// Finds the entry holding the key in the hash chain selected by the hash, or null.
FUN_1407d5a70_Entry* FUN_1407d5a70(FUN_1407d5a70_Table* table, FUN_1407d5a70_Entry* entries, uint32_t hash, const uint64_t* key)
{
    FUN_1407d5a70_Entry* result = 0;
    if (entries) {
        FUN_1407d5a70_Entry* entry = &entries[(table->capacity - 1) & hash];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1407d5a70

// @f4 0x1407d5ad0
namespace f4m_1407d5ad0 {
void FUN_141b10830(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool FUN_1407d5ad0(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_1407d5ad0

// @f4 0x1407d5bb0
namespace f4m_1407d5bb0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_1407d5bb0(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1407d5bb0

// @f4 0x1407d5c60
namespace f4m_1407d5c60 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_1407d5c60(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_1407d5c60(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 8);
}
}   // namespace f4m_1407d5c60

// @f4 0x1407d5ca0
namespace f4m_1407d5ca0 {
class BSSoundHandle {
public:
    BSSoundHandle() : uiSoundID(0xFFFFFFFF), bAssumeSuccess(false), uiState(0) {}

    uint32_t uiSoundID;
    bool bAssumeSuccess;
    uint8_t uiState;
};

bool FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor, uint32_t reserveSize, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    bool InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize);
};

// src: PC_PDB_2019 0x1407d5ca0
template <class T, class Allocator>
bool BSTArray<T, Allocator>::InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize) {
    size = 0;
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    bool ok = FUN_141b10d50(this, functor, aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize, sizeof(T));
    if (ok && aiInitialSize > 0) {
        T* items = static_cast<T*>(data);
        for (uint32_t i = 0; i < aiInitialSize; ++i) {
            new (&items[i]) T();
        }
        size = aiInitialSize;
    }
    return ok;
}

template bool BSTArray<BSSoundHandle, BSTArrayHeapAllocator>::InitialSetup(unsigned int, unsigned int);
}   // namespace f4m_1407d5ca0

// @f4 0x1407d5d50
namespace f4m_1407d5d50 {
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSizeC(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x78)->MoveItems(items, dest, source, count, 0xc);
}
}   // namespace f4m_1407d5d50

// @f4 0x1407d5d90
namespace f4m_1407d5d90 {
// Empty stub: performs no work and returns to the caller.
void __stdcall FUN_1407d5d90() {}
}   // namespace f4m_1407d5d90

// @f4 0x1407d5da0
namespace f4m_1407d5da0 {
// Stand-in for the object whose word at 0 has its sign bit cleared.
struct WordHolder_1407d5da0
{
    uint32_t unk00;                 // 0x00
};

// Returns the stored word with the top bit cleared.
uint32_t FUN_1407d5da0(const WordHolder_1407d5da0* self)
{
    return self->unk00 & 0x7FFFFFFFu;
}
}   // namespace f4m_1407d5da0

// @f4 0x1407d5db0
namespace f4m_1407d5db0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1407d5db0 {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* FUN_1407d5db0();
};

void* Cls1407d5db0::FUN_1407d5db0()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace f4m_1407d5db0

// @f4 0x1407d5dd0
namespace f4m_1407d5dd0 {
// src: reasoned name

extern unsigned char DAT_145a57a20[];

void* FUN_1407d5dd0()
{
    return DAT_145a57a20;
}
}   // namespace f4m_1407d5dd0

// @f4 0x1407d5de0
namespace f4m_1407d5de0 {
// Returns the object it is given unchanged.
void* FUN_1407d5de0(void* self)
{
    return self;
}
}   // namespace f4m_1407d5de0

// @f4 0x1407d5df0
namespace f4m_1407d5df0 {
struct Holder_1407db430;

// Returns the object it was handed unchanged.
Holder_1407db430* FUN_1407d5df0(Holder_1407db430* self)
{
    return self;
}
}   // namespace f4m_1407d5df0

// @f4 0x1407d5e00
namespace f4m_1407d5e00 {
// Stand-in for the object whose flag word at 0x60 is tested.
struct FlagWord_1407d5e00
{
    uint8_t unk00[0x60];
    uint32_t unk60;                 // 0x60
};

// Reports whether the low flag bit is set.
int32_t FUN_1407d5e00(const FlagWord_1407d5e00* self)
{
    return self->unk60 & 1;
}
}   // namespace f4m_1407d5e00

// @f4 0x1407d5e10
namespace f4m_1407d5e10 {
// src: reasoned name

extern unsigned char DAT_14374a090[];

void* FUN_1407d5e10()
{
    return DAT_14374a090;
}
}   // namespace f4m_1407d5e10

// @f4 0x1407d5e20
namespace f4m_1407d5e20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1407d5e20(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1407d5e20

// @f4 0x1407d5e30
namespace f4m_1407d5e30 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1407d5e30(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1407d5e30

// @f4 0x1407d5e40
namespace f4m_1407d5e40 {
struct Obj {
    char m_pad_0x0[0xa8];
    void* m_value;
};

void* FUN_1407d5e40(Obj* self) { return self->m_value; }
}   // namespace f4m_1407d5e40

// @f4 0x1407d5eb0
namespace f4m_1407d5eb0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_1407d6330(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_1407d5eb0();
};

void BSTScatterTable::FUN_1407d5eb0() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_1407d6330(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1407d5eb0

// @f4 0x1407d5fc0
namespace f4m_1407d5fc0 {
struct SmallArray12 {
    uint32_t flags;
    uint32_t pad04;
    union {
        void* ptr;
        uint64_t inline08;
    };
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    BSTArrayBase base;

    void* GetBuffer() {
        if ((flags & 0x80000000u) != 0) {
            return &inline08;
        }
        return ptr;
    }

    void FUN_1407d5fc0(uint32_t a_index, uint32_t a_count);
};

void SmallArray12::FUN_1407d5fc0(uint32_t a_index, uint32_t a_count) {
    uint32_t count = base.size;
    if (a_count == count) {
        if (GetBuffer() != nullptr) {
            base.size = 0;
        }
    } else {
        uint32_t moveCount = count - a_index - a_count;
        void* buf = GetBuffer();
        base.MoveItems(buf, a_index, a_index + a_count, moveCount, 12);
        base.size -= a_count;
    }
}
}   // namespace f4m_1407d5fc0
