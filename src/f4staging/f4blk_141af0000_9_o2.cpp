// src/f4staging/f4blk_141af0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141af90c0
namespace f4m_141af90c0 {
extern "C" void FUN_141b6efb0(void* self, uint32_t a, uint32_t b);
extern "C" int32_t FUN_141b7d450(void* self, void* ptr);

struct Obj_141af90c0 {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    void* unk10;
    uint32_t unk18;
};

struct Arg_141af90c0 {
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" int32_t FUN_141af90c0(Obj_141af90c0* self, Arg_141af90c0* arg)
{
    uint64_t* p = reinterpret_cast<uint64_t*>(self->unk08);
    uint32_t a = *reinterpret_cast<uint32_t*>(p);
    uint32_t b = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 8);
    uint32_t c = arg->unk04;

    uint8_t local[16];
    FUN_141b6efb0(local, a, c);
    *reinterpret_cast<uint32_t*>(local + 8) = b;
    int32_t result = FUN_141b7d450(local, self->unk10);
    self->unk00 = result;

    if (result == 0) {
        uint64_t* q = reinterpret_cast<uint64_t*>(self->unk10);
        if (*q != 0) {
            self->unk18 = arg->unk04;
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_141af90c0

// @f4 0x141af9140
namespace f4m_141af9140 {
extern "C" void FUN_141b6efb0(void* self, uint32_t a, uint32_t b);
extern "C" int32_t FUN_141b7d3f0(void* self, void* ptr);

struct Obj_141af90c0 {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    void* unk10;
    uint32_t unk18;
};

struct Arg_141af90c0 {
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" int32_t FUN_141af9140(Obj_141af90c0* self, Arg_141af90c0* arg)
{
    uint64_t* p = reinterpret_cast<uint64_t*>(self->unk08);
    uint32_t a = *reinterpret_cast<uint32_t*>(p);
    uint32_t b = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 8);
    uint32_t c = arg->unk04;

    uint8_t local[16];
    FUN_141b6efb0(local, a, c);
    *reinterpret_cast<uint32_t*>(local + 8) = b;
    int32_t result = FUN_141b7d3f0(local, self->unk10);
    self->unk00 = result;

    if (result == 0) {
        uint64_t* q = reinterpret_cast<uint64_t*>(self->unk10);
        if (*q != 0) {
            self->unk18 = arg->unk04;
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_141af9140

// @f4 0x141af9280
namespace f4m_141af9280 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c496c8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141af9280(void** self, uint32_t flags) {
    *self = DAT_142c496c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141af9280

// @f4 0x141af92d0
namespace f4m_141af92d0 {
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

void* FUN_141af92d0(OwnedObject* object, uint32_t flags)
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
}   // namespace f4m_141af92d0

// @f4 0x141af9320
namespace f4m_141af9320 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVBSAudioDataSrcBase@@)
class BSAudioDataSrcBase : public BSIntrusiveRefCounted {
public:
    virtual ~BSAudioDataSrcBase() {}
};

// src: RTTI (slot 0 of BSAudioDataSrcBase's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSAudioDataSrcBase* object, unsigned int flags)
{
    object->BSAudioDataSrcBase::~BSAudioDataSrcBase();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141af9320

// @f4 0x141af9370
namespace f4m_141af9370 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSXAudio2DataSrc;

void FUN_141af5bd0(BSXAudio2DataSrc* object);  // BSXAudio2DataSrc's destructor

// src: RTTI (slot 0 of BSXAudio2DataSrc's vtable, .?AVBSXAudio2DataSrc@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSXAudio2DataSrc* object, unsigned int flags)
{
    FUN_141af5bd0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141af9370

// @f4 0x141af93d0
namespace f4m_141af93d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141af93d0(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_141af93d0

// @f4 0x141af9450
namespace f4m_141af9450 {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<32> SmallPointerStorage_141af9450;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_141af9450> SmallPointerAllocator_141af9450;

// An array of up to four pointers held inline, growing to a heap block as needed.
class SmallPointerArray_141af9450 : public SmallPointerStorage_141af9450
{
public:
    BSTArrayBase base;  // 0x28
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_141af9450(SmallPointerArray_141af9450* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_141af9450 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_141af9450

// @f4 0x141af94d0
namespace f4m_141af94d0 {
struct BSTEventSinkBSXAudio2StreamEvent;  // BSTEventSink<BSXAudio2StreamEvent>

// BSTArray<BSTEventSink<BSXAudio2StreamEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSXAudio2StreamEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBSXAudio2StreamEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSXAudio2StreamEventPtrArray::Add(BSTEventSinkBSXAudio2StreamEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSXAudio2StreamEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSXAudio2StreamEvent**>(data)[index]) BSTEventSinkBSXAudio2StreamEvent*(item);
    }
    return index;
}
}   // namespace f4m_141af94d0

// @f4 0x141af9530
namespace f4m_141af9530 {
extern void* DAT_142e09e08;
uint32_t FUN_141b10d80(void* base, void* functor, uint32_t capacity, uint32_t elemSize);

struct Functor_141af9530 {
    void* vftable;
    void* allocator;
};

struct Elem_141af9530 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

struct Array_141af9530 {
    uint32_t m_o0;
    uint32_t m_o4;
    union {
        Elem_141af9530 m_o8_inline[1];
        Elem_141af9530* m_o8_heap;
    };
};

uint32_t FUN_141af9530(Array_141af9530* self, const Elem_141af9530* item) {
    Functor_141af9530 functor;
    functor.vftable = &DAT_142e09e08;
    functor.allocator = self;

    uint32_t idx = FUN_141b10d80((char*)self + 0x30, &functor, self->m_o0 & 0x7FFFFFFF, 0xC);
    if (idx != 0xFFFFFFFF) {
        Elem_141af9530* data = (self->m_o0 & 0x80000000) ? self->m_o8_inline : self->m_o8_heap;
        Elem_141af9530* elem = &data[idx];
        if (elem) {
            elem->a = item->a;
            elem->b = item->b;
            elem->c = item->c;
        }
    }
    return idx;
}
}   // namespace f4m_141af9530

// @f4 0x141af95c0
namespace f4m_141af95c0 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x20>, public BSTArrayBase {
public:
    uint32_t FUN_141af95c0();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_141af95c0()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x20> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_141af95c0

// @f4 0x141af9600
namespace f4m_141af9600 {
struct BSTEventSinkBSXAudio2StreamEvent;  // BSTEventSink<BSXAudio2StreamEvent>

// BSTArray<BSTEventSink<BSXAudio2StreamEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSXAudio2StreamEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSXAudio2StreamEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSXAudio2StreamEvent*));
}
}   // namespace f4m_141af9600

// @f4 0x141af9640
namespace f4m_141af9640 {
extern const void* const DAT_142e09e08[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSizeC_141af9640(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {DAT_142e09e08, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x30)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0xc);
}
}   // namespace f4m_141af9640

// @f4 0x141af9680
namespace f4m_141af9680 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_141af9680(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 36); }
}   // namespace f4m_141af9680

// @f4 0x141af9690
namespace f4m_141af9690 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141af9690(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141af9690

// @f4 0x141af96f0
namespace f4m_141af96f0 {
// FUN_141af96f0: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141af96f0 {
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
};

struct SmallArray_141af96f0 {
    void FUN_141af96f0(bool a_freeMemory);

    SmallArrayAllocator_141af96f0 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_141af96f0::FUN_141af96f0(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_141af96f0

// @f4 0x141af9730
namespace f4m_141af9730 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_141af9730(bool enable);
};

void NiCamera::FUN_141af9730(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_141af9730

// @f4 0x141af9760
namespace f4m_141af9760 {
struct BSTEventSinkBSXAudio2StreamEvent;  // BSTEventSink<BSXAudio2StreamEvent>

// BSTArray<BSTEventSink<BSXAudio2StreamEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSXAudio2StreamEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSXAudio2StreamEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141af9760

// @f4 0x141af9790
namespace f4m_141af9790 {
// FUN_141af9790: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141af9790 {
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
};

struct SmallArray_141af9790 {
    void FUN_141af9790(bool a_freeMemory);

    SmallArrayAllocator_141af9790 allocator;  // 00
    BSTArrayBase              base;       // 30
};

void SmallArray_141af9790::FUN_141af9790(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_141af9790

// @f4 0x141af9800
namespace f4m_141af9800 {
class PinnedArrayAllocator;
void FUN_141b11be0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_141af9800();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_141af9800()
{
    FUN_141b11be0(allocator);
}
}   // namespace f4m_141af9800

// @f4 0x141af9810
namespace f4m_141af9810 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141af9810(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141af9810

// @f4 0x141af9870
namespace f4m_141af9870 {
// Does nothing (an empty override or callback).
void FUN_141af9870()
{
}
}   // namespace f4m_141af9870

// @f4 0x141af9880
namespace f4m_141af9880 {
// Does nothing (an empty override or callback).
void FUN_141af9880()
{
}
}   // namespace f4m_141af9880

// @f4 0x141af9890
namespace f4m_141af9890 {
// Does nothing (an empty override or callback).
void FUN_141af9890()
{
}
}   // namespace f4m_141af9890

// @f4 0x141af98a0
namespace f4m_141af98a0 {
// Does nothing (an empty override or callback).
void FUN_141af98a0()
{
}
}   // namespace f4m_141af98a0

// @f4 0x141af98b0
namespace f4m_141af98b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141af9920(void*);

void FUN_141af98b0(Object* apArg1)
{
    FUN_141af9920(&apArg1->m8);
}
}   // namespace f4m_141af98b0

// @f4 0x141af98c0
namespace f4m_141af98c0 {
struct RegistryEntry
{
    const void* key;
    void* value;
    RegistryEntry* next;
};

struct RegistryBuckets
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t probeHint;
    RegistryEntry* sentinel;
};

RegistryEntry* FUN_141af98c0(const RegistryBuckets* table, RegistryEntry* entries,
                             uint32_t hash, const void* const& key)
{
    RegistryEntry* match = 0;
    if (entries)
    {
        size_t mask = table->capacity - 1;
        RegistryEntry* entry = entries + (mask & static_cast<size_t>(hash));
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    match = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return match;
}
}   // namespace f4m_141af98c0

// @f4 0x141af9920
namespace f4m_141af9920 {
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

bool FUN_141af9920(HashTable *table, const void **key, uint64_t *out)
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
}   // namespace f4m_141af9920

// @f4 0x141af99e0
namespace f4m_141af99e0 {
// BSTScatterTableEntry<BSXAudio2DataSrc*, BSResource::AsyncStream::PacketAlignedBuffer*>: one slot of the hash table.
struct BSXAudio2DataSrcBSResource_AsyncStream_PacketAlignedBufferEntry {
    void* key;
    void* value;
    BSXAudio2DataSrcBSResource_AsyncStream_PacketAlignedBufferEntry* next;
};

// BSTScatterTableKernel for keys BSXAudio2DataSrc* and values BSResource::AsyncStream::PacketAlignedBuffer*: the counts of a hash table.
struct BSXAudio2DataSrcBSResource_AsyncStream_PacketAlignedBufferEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSXAudio2DataSrcBSResource_AsyncStream_PacketAlignedBufferEntry* GetNewEntry(BSXAudio2DataSrcBSResource_AsyncStream_PacketAlignedBufferEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSXAudio2DataSrcBSResource_AsyncStream_PacketAlignedBufferEntry* BSXAudio2DataSrcBSResource_AsyncStream_PacketAlignedBufferEntryKernel::GetNewEntry(BSXAudio2DataSrcBSResource_AsyncStream_PacketAlignedBufferEntry* entries)
{
    BSXAudio2DataSrcBSResource_AsyncStream_PacketAlignedBufferEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_141af99e0

// @f4 0x141af9a60
namespace f4m_141af9a60 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_141af9a60(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_141af9a60

// @f4 0x141af9af0
namespace f4m_141af9af0 {
class BSScrapArrayAllocator {
public:
    void* heap;
    void** data;
    uint32_t capacity;
};

struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase {
    bool InsertPointer(uint32_t index, void* const& value);
};

bool FUN_141b10e10(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                   void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

// src: RTTI BSScrapArrayAllocator; REASONED inserts a pointer into the scrap-allocated array.
bool ScrapPointerArray::InsertPointer(uint32_t index, void* const& value) {
    const uint32_t currentCapacity = capacity;
    void** entries = data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    const bool inserted = FUN_141b10e10(this, allocator, entries, currentCapacity, index, sizeof(void*));
    if (inserted) {
        void** destination = data + index;
        if (destination) {
            *destination = value;
        }
    }
    return inserted;
}
}   // namespace f4m_141af9af0

// @f4 0x141af9b70
namespace f4m_141af9b70 {
uint64_t FUN_141b10e10(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c49db8[];

uint64_t FUN_141af9b70(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c49db8);
    const uint64_t callResult1 = FUN_141b10e10((arg1 + 0x18), reinterpret_cast<uintptr_t>(&localState1), value2, value1, static_cast<uint32_t>(arg2), 8);
    return callResult1;
}
}   // namespace f4m_141af9b70

// @f4 0x141af9bb0
namespace f4m_141af9bb0 {
struct BSTEventSinkBSXAudio2StreamEvent;  // BSTEventSink<BSXAudio2StreamEvent>

// BSTArray<BSTEventSink<BSXAudio2StreamEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSXAudio2StreamEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSXAudio2StreamEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSXAudio2StreamEvent*));
}
}   // namespace f4m_141af9bb0

// @f4 0x141af9be0
namespace f4m_141af9be0 {
// Does nothing (an empty override or callback).
void FUN_141af9be0()
{
}
}   // namespace f4m_141af9be0

// @f4 0x141af9bf0
namespace f4m_141af9bf0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141af9bf0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141af9bf0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141af9bf0;
class Unknown141af9bf0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141af9bf0 {
public:
    virtual ~UnknownSink141af9bf0();
    virtual int ProcessEvent(const UnknownEvent141af9bf0* event, Unknown141af9bf0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141af9bf0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141af9bf0*> sinks;
    BSTArray<UnknownSink141af9bf0*> pendingRegisters;
    BSTArray<UnknownSink141af9bf0*> pendingUnregisters;
    int8_t notifying;

    void FUN_141af9bf0(const UnknownEvent141af9bf0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141af9bf0::FUN_141af9bf0(const UnknownEvent141af9bf0* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141af9bf0
