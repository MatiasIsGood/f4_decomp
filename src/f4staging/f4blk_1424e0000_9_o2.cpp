// src/f4staging/f4blk_1424e0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <math.h>

// @f4 0x1424e9000
namespace f4m_1424e9000 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// MovementHandlerAgent (src: RTTI)
struct MovementHandlerAgent {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
};

// src: RTTI vtable ??_7MovementHandlerAgent@@6B@
extern const void* const DAT_14302ecd8[];
// src: RTTI vtable ??_7MovementHandlerAgent@@6BIMovementHandlerAgent@@@
extern const void* const DAT_14302ed50[];
void FUN_1424ef0f0(void* object);
void FUN_1424e6d00(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the MovementHandlerAgent vtable)
MovementHandlerAgent* MovementHandlerAgent_ScalarDeletingDestructor(MovementHandlerAgent* object, uint32_t flags)
{
    object->vtable = DAT_14302ecd8;
    object->vtableIMovementHandlerAgent = DAT_14302ed50;
    FUN_1424ef0f0(&object->vtableIMovementHandlerAgent);
    FUN_1424e6d00(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1424e9000

// @f4 0x1424e9080
namespace f4m_1424e9080 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424e7da0(void*, int);

void* FUN_1424e9080(void* apArg1, int apArg2)
{
    FUN_1424e7da0(apArg1, apArg2);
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
}   // namespace f4m_1424e9080

// @f4 0x1424e90e0
namespace f4m_1424e90e0 {
struct IMovementHandlerAgent;  // IMovementHandlerAgent

// BSTArray<IMovementHandlerAgent*, BSTArrayHeapAllocator>
struct IMovementHandlerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(IMovementHandlerAgent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t IMovementHandlerAgentPtrArray::Add(IMovementHandlerAgent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(IMovementHandlerAgent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<IMovementHandlerAgent**>(data)[index]) IMovementHandlerAgent*(item);
    }
    return index;
}
}   // namespace f4m_1424e90e0

// @f4 0x1424e9140
namespace f4m_1424e9140 {
struct IMovementHandlerAgent;  // IMovementHandlerAgent

// BSTArray<IMovementHandlerAgent*, BSTArrayHeapAllocator>
struct IMovementHandlerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IMovementHandlerAgentPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(IMovementHandlerAgent*));
}
}   // namespace f4m_1424e9140

// @f4 0x1424e9190
namespace f4m_1424e9190 {
struct IMovementHandlerAgent;  // IMovementHandlerAgent

// BSTArray<IMovementHandlerAgent*, BSTArrayHeapAllocator>
struct IMovementHandlerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void IMovementHandlerAgentPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1424e9190

// @f4 0x1424e91c0
namespace f4m_1424e91c0 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void FUN_141b41d70(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void FUN_1424e91c0(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    FUN_141b41d70(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_1424e91c0

// @f4 0x1424e9210
namespace f4m_1424e9210 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementArbiter;

class MovementHandlerArbiter;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementArbiter* FUN_1424e7d30(void* memory);  // MovementHandlerArbiter's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter>'s vtable, shared by the factory classes built on it). Makes a new MovementHandlerArbiter on the
// engine heap for this creator.
MovementArbiter* Create(BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x80, 0, false);
    if (memory) {
        return FUN_1424e7d30(memory);
    }
    return 0;
}
}   // namespace f4m_1424e9210

// @f4 0x1424e9260
#pragma push_macro("MovementArbiter_DESTRUCTOR_DECLARED")
namespace f4m_1424e9260 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementArbiter_DESTRUCTOR_DECLARED
#define MovementArbiter_DESTRUCTOR_DECLARED
class MovementArbiter {
public:
    virtual ~MovementArbiter();
};
#endif

void FUN_1424e9260(void*, MovementArbiter* product)
{
    delete product;
}
}   // namespace f4m_1424e9260
#pragma pop_macro("MovementArbiter_DESTRUCTOR_DECLARED")

// @f4 0x1424e9280
namespace f4m_1424e9280 {
// Does nothing (an empty override or callback).
void FUN_1424e9280()
{
}
}   // namespace f4m_1424e9280

// @f4 0x1424e9290
namespace f4m_1424e9290 {
// BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorMovementArbiterEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorMovementArbiterEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<MovementArbiter>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorMovementArbiterEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorMovementArbiterEntry* GetNewEntry(BSFixedStringIBSTCreatorMovementArbiterEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorMovementArbiterEntry* BSFixedStringIBSTCreatorMovementArbiterEntryKernel::GetNewEntry(BSFixedStringIBSTCreatorMovementArbiterEntry* entries)
{
    BSFixedStringIBSTCreatorMovementArbiterEntry* entry = nullptr;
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
}   // namespace f4m_1424e9290

// @f4 0x1424e9330
namespace f4m_1424e9330 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void FUN_1424e9330(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_1424e9330

// @f4 0x1424e93a0
namespace f4m_1424e93a0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct StaticObject {
    void* vtable;
};

extern int DAT_146594654;
extern uint32_t DAT_146594660;
extern StaticObject DAT_146594658;
extern char DAT_14302ee70;
extern void DAT_142c022c0();

void FUN_142936bcc(void (*function)());

static inline int BeginInit(int* flag)
{
    int state = *flag;
    if (state != 2) {
        state = _InterlockedCompareExchange(reinterpret_cast<long*>(flag), 1, 0);
        if (state == 1) {
            unsigned int tries = 0;
            do {
                unsigned long delay;
                if (tries < 10000) {
                    ++tries;
                    delay = 0;
                } else {
                    delay = 1;
                }
                Sleep(delay);
                state = *flag;
            } while (state == 1);
        }
    }
    return state;
}

// Returns a lazily constructed static object, guarded by a spin-wait initialisation flag.
StaticObject* FUN_1424e93a0()
{
    int state = BeginInit(&DAT_146594654);
    if ((DAT_146594660 & 1) == 0) {
        DAT_146594660 |= 1;
        DAT_146594658.vtable = &DAT_14302ee70;
        FUN_142936bcc(DAT_142c022c0);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_146594654 = 2;
    }
    return &DAT_146594658;
}










}   // namespace f4m_1424e93a0

// @f4 0x1424e9450
namespace f4m_1424e9450 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct StaticObject {
    void* vtable;
};

extern int DAT_146594644;
extern uint32_t DAT_146594650;
extern StaticObject DAT_146594648;
extern char DAT_14302ee40;
extern void DAT_142c022d0();

void FUN_142936bcc(void (*function)());

static inline int BeginInit(int* flag)
{
    int state = *flag;
    if (state != 2) {
        state = _InterlockedCompareExchange(reinterpret_cast<long*>(flag), 1, 0);
        if (state == 1) {
            unsigned int tries = 0;
            do {
                unsigned long delay;
                if (tries < 10000) {
                    ++tries;
                    delay = 0;
                } else {
                    delay = 1;
                }
                Sleep(delay);
                state = *flag;
            } while (state == 1);
        }
    }
    return state;
}

// Returns a lazily constructed static object, guarded by a spin-wait initialisation flag.
StaticObject* FUN_1424e9450()
{
    int state = BeginInit(&DAT_146594644);
    if ((DAT_146594650 & 1) == 0) {
        DAT_146594650 |= 1;
        DAT_146594648.vtable = &DAT_14302ee40;
        FUN_142936bcc(DAT_142c022d0);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_146594644 = 2;
    }
    return &DAT_146594648;
}










}   // namespace f4m_1424e9450

// @f4 0x1424e9510
namespace f4m_1424e9510 {
extern "C" void FUN_1424e98b0(void* self, uint32_t count);

struct Cls_1424e9510 {
    void** vtable;
};

struct Cls_1424e9510_arg {
    uint8_t unk00[8];
    void** data;
};

extern "C" bool FUN_1424e9510(Cls_1424e9510* self, Cls_1424e9510_arg* arg)
{
    uint32_t count;
    reinterpret_cast<void(*)(Cls_1424e9510*, uint32_t*)>(self->vtable[4])(self, &count);
    FUN_1424e98b0(arg, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            void** data = arg->data;
            void** vtbl = self->vtable;
            reinterpret_cast<void(*)(Cls_1424e9510*, void**)>(vtbl[0])(self, &data[i]);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace f4m_1424e9510

// @f4 0x1424e9590
namespace f4m_1424e9590 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool FUN_1424e9590(Arg* first, Arg* second);
};

void FUN_1424e9820(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::FUN_1424e9590(Arg* first, Arg* second)
{
    FUN_1424e9820(&member, first, &second);
    return true;
}
}   // namespace f4m_1424e9590

// @f4 0x1424e95b0
namespace f4m_1424e95b0 {
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void FUN_1424e96d0(void* table, void* entries, uint32_t hash, void* entry);

void FUN_1424e95b0(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x318);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x20;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x318) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, *reinterpret_cast<uint64_t*>(oldEntries), 0);
                FUN_1424e96d0(self, *reinterpret_cast<void**>(base + 0x318), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_1424e95b0

// @f4 0x1424e9660
namespace f4m_1424e9660 {
// A BSTArray of 8-byte elements on the heap allocator.
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes count elements at index, keeping the order of the rest
// src: reasoned name (BSTArray RemoveItems pattern)
void BSTPointerArrayRemoveItems(BSTPointerArray* array, uint32_t index, uint32_t count)
{
    uint32_t size = array->base.size;
    if (count == size) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
        return;
    }
    array->base.MoveItems(array->allocator.data, index, index + count, size - index - count, 8);
    array->base.size -= count;
}
}   // namespace f4m_1424e9660

// @f4 0x1424e96d0
namespace f4m_1424e96d0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_1424e9290(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1424e96d0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_1424e9290(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1424e96d0

// @f4 0x1424e9820
namespace f4m_1424e9820 {
// Engine helpers, bound by address.
extern void FUN_141b10830(void* result, void* key, bool flag);
extern bool FUN_1424e86e0(void* self, void* list, uint32_t value, void* arg2, void* arg3, uint8_t* out);
extern void FUN_1424e95b0(void* self);

// The owning object: it keeps a list handle at 0x318.
struct Object {
    uint8_t unknown[0x318];
    void* list;
};

void FUN_1424e9820(Object* self, void** arg2, void* arg3)
{
    uint32_t scratch;
    FUN_141b10830(&scratch, *arg2, false);
    uint32_t value = scratch;
    uint8_t out;
    while (!FUN_1424e86e0(self, self->list, value, arg2, arg3, &out))
        FUN_1424e95b0(self);
}
}   // namespace f4m_1424e9820

// @f4 0x1424e98b0
namespace f4m_1424e98b0 {
struct FixedString
{
    const char* text;
};

struct StringArray
{
    void* allocator;
    FixedString* entries;
    uint32_t capacity;
    uint32_t growthCount;
    uint32_t size;
};

bool FUN_141b112d0(StringArray* array, uint32_t capacity, uint32_t entrySize);
bool FUN_141b11360(StringArray* array, uint32_t capacity, uint32_t count,
                  uint32_t start, uint32_t offset, uint32_t entrySize);
void FUN_14054e3f0(StringArray* array, uint32_t start, uint32_t count);
void FUN_14003a280(StringArray* array, uint32_t start, uint32_t count);
void FUN_141b41e60(FixedString* entry);

bool FUN_1424e98b0(StringArray* array, uint32_t requestedSize)
{
    bool success = true;
    if (!requestedSize)
    {
        FixedString* entry = array->entries;
        if (entry)
        {
            const uint32_t size = array->size;
            if (size)
            {
                size_t remaining = size;
                do
                {
                    FUN_141b41e60(entry++);
                } while (--remaining);
            }
            array->size = 0;
        }
    }
    else
    {
        const uint32_t size = array->size;
        if (requestedSize == size)
        {
            success = requestedSize == size;
        }
        else if (requestedSize > array->capacity)
        {
            if (!array->capacity)
                success = FUN_141b112d0(array, requestedSize, sizeof(FixedString));
            else
                success = FUN_141b11360(array, requestedSize, size, 0, 0, sizeof(FixedString));
            if (!success)
                goto finished;
            FUN_14054e3f0(array, array->size, requestedSize - array->size);
        }
        else if (requestedSize < size)
        {
            FUN_14003a280(array, requestedSize, size - requestedSize);
        }
        else
        {
            FUN_14054e3f0(array, size, requestedSize - size);
        }
    }
    array->size = requestedSize;
finished:
    return success;
}
}   // namespace f4m_1424e98b0

// @f4 0x1424e9a00
namespace f4m_1424e9a00 {
struct IMovementHandlerAgent;
struct MovementHandlerOutputDataSmallDelta;
template <class Agent, class Data>
class MovementAgentNullTracker;

void FUN_1424e9a00(MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta>*)
{
}
}   // namespace f4m_1424e9a00

// @f4 0x1424e9a10
namespace f4m_1424e9a10 {
struct IMovementHandlerAgent;
struct MovementHandlerUpdateDataSmallDelta;
template <class Agent, class Data>
class MovementAgentNullTracker;

void FUN_1424e9a10(MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta>*)
{
}
}   // namespace f4m_1424e9a10

// @f4 0x1424e9ac0
namespace f4m_1424e9ac0 {
extern float DAT_142c49dd8;     // upper bound of the principal range
extern float DAT_142c49ddc;     // lower bound
extern float DAT_142c54430;     // full period

// Wraps angle into the principal range, then divides by duration; 0 when duration <= 0.
float FUN_1424e9ac0(float angle, float duration)
{
    if (duration > 0.0f)
    {
        if (angle > DAT_142c49dd8)
            angle = fmodf(angle - DAT_142c49ddc, DAT_142c54430) - DAT_142c49dd8;
        else if (!(angle >= DAT_142c49ddc))
            angle = fmodf(angle - DAT_142c49ddc, DAT_142c54430) + DAT_142c49dd8;
        return angle / duration;
    }
    return 0.0f;
}
}   // namespace f4m_1424e9ac0

// @f4 0x1424e9b50
namespace f4m_1424e9b50 {
extern "C" void FUN_1424e9d80(float x, float y, float z, void* out);

extern "C" void FUN_1424e9b50(const float* src, float* dst)
{
    float x = src[2];
    float y = src[0];
    float z = src[1];
    uint8_t out[0x30];
    FUN_1424e9d80(x, y, z, out);
    float* result = reinterpret_cast<float*>(out + 0x10);
    dst[0] = result[0];
    dst[1] = result[1];
    dst[2] = result[2];
}
}   // namespace f4m_1424e9b50

// @f4 0x1424e9ba0
namespace f4m_1424e9ba0 {
struct Rotation_1424e9ba0 {
    float entry[3][3];
};

void FUN_1424e9be0(void* object, Rotation_1424e9ba0* rotation);
void FUN_141b926f0(const Rotation_1424e9ba0* rotation, float* third, float* first, float* second);

// Builds the object's rotation with FUN_1424e9be0 and converts it into the three angles of `angles` (FUN_141b926f0).
void FUN_1424e9ba0(void* object, float* angles)
{
    Rotation_1424e9ba0 rotation;
    FUN_1424e9be0(object, &rotation);
    FUN_141b926f0(&rotation, angles + 2, angles, angles + 1);
}
}   // namespace f4m_1424e9ba0

// @f4 0x1424e9fa0
namespace f4m_1424e9fa0 {
// src: reasoned - atan2f(self[0], self[1])
float FUN_1424e9fa0(float* self)
{
    return atan2f(self[0], self[1]);
}
}   // namespace f4m_1424e9fa0
