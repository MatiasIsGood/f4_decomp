// src/f4staging/f4blk_141310000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1413180f0
namespace f4m_1413180f0 {
void FUN_141318370(void* apThis);

void* FUN_1413180f0(void* apThis)
{
	FUN_141318370(apThis);
	return apThis;
}
}   // namespace f4m_1413180f0

// @f4 0x141318150
namespace f4m_141318150 {
void FUN_141318370(void*);

void* FUN_141318150(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_141318370(ptr);
    return apArg1;
}
}   // namespace f4m_141318150

// @f4 0x1413181b0
namespace f4m_1413181b0 {
void FUN_141318370(void*);

void* FUN_1413181b0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_141318370(ptr);
    return apArg1;
}
}   // namespace f4m_1413181b0

// @f4 0x1413181f0
namespace f4m_1413181f0 {
void FUN_141318270(void* apThis);

void* FUN_1413181f0(void* apThis)
{
	FUN_141318270(apThis);
	return apThis;
}
}   // namespace f4m_1413181f0

// @f4 0x141318230
namespace f4m_141318230 {
void FUN_141318370(void* apThis);

void* FUN_141318230(void* apThis)
{
	FUN_141318370(apThis);
	return apThis;
}
}   // namespace f4m_141318230

// @f4 0x141318270
namespace f4m_141318270 {
extern "C" {
extern int32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_14380b50c[];
void FUN_141b0f450(void* allocator, void* state);
void* FUN_141b0efd0(void* allocator, size_t bytes, uint32_t a3, uint32_t a4);
}

// A two-word slot in the backing store; its link field is cleared on construction.
struct ArraySlot {
    void* value;
    void* link;
};

struct ArrayContainer {
    uint32_t reserved0;   // 0x00
    uint32_t capacity;    // 0x04
    uint32_t count;       // 0x08
    uint32_t limit;       // 0x0c
    void* emptyData;      // 0x10
    uint8_t pad[0x08];    // 0x18
    void* storage;        // 0x20
};

static_assert(offsetof(ArrayContainer, storage) == 0x20, "layout");

// Clears the link field of every slot in a freshly allocated block.
static void clearSlots(ArraySlot* slot, uint32_t n)
{
    while (n--) {
        slot->link = nullptr;
        ++slot;
    }
}

ArrayContainer* FUN_141318270(ArrayContainer* self, uint32_t count)
{
    uint32_t cap;
    if (count != 0) {
        cap = 1;
        uint32_t bit = 31;
        while (cap < count && bit--)
            cap <<= 1;
    } else {
        cap = 0;
    }

    self->capacity = cap;
    self->count = cap;
    self->limit = cap;
    self->emptyData = DAT_14380b50c;

    void* storage;
    if (count != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        storage = FUN_141b0efd0(&DAT_1438cc980, static_cast<size_t>(cap) * 16, 0, 0);
    } else {
        storage = nullptr;
    }
    self->storage = storage;

    if (count != 0 && storage != nullptr) {
        uint32_t n = self->capacity;
        if (n != 0)
            clearSlots(static_cast<ArraySlot*>(storage), n);
    }
    return self;
}
}   // namespace f4m_141318270

// @f4 0x141318370
namespace f4m_141318370 {
extern char DAT_14380db24;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* manager, void* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* FUN_141318370(Table* table, uint32_t requested)
{
    uint32_t capacity;
    if (requested != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < requested) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &DAT_14380db24;
    Entry* entries;
    if (requested != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<Entry*>(FUN_141b0efd0(&DAT_1438cc980, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (requested != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace f4m_141318370

// @f4 0x141318470
namespace f4m_141318470 {
extern "C" void FUN_1426ed160(void* ptr);

struct RefCounted_1412fde60 {
    volatile long refCount;
};

struct Result_1412fde60 {
    void* ptr0;
    RefCounted_1412fde60* ptr8;
};

extern "C" Result_1412fde60* FUN_141318470(Result_1412fde60* self, void** src, RefCounted_1412fde60** src2)
{
    void* v = *src;
    self->ptr0 = v;
    void* v2 = *src;
    if (v2 != nullptr) {
        FUN_1426ed160(v2);
    }
    RefCounted_1412fde60* r = *src2;
    self->ptr8 = r;
    RefCounted_1412fde60* r2 = *src2;
    if (r2 != nullptr) {
        _InterlockedIncrement(&r2->refCount);
    }
    return self;
}
}   // namespace f4m_141318470

// @f4 0x1413184c0
namespace f4m_1413184c0 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void FUN_141b41d70(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* FUN_1413184c0(TargetObject* object, void* context, void** source)
{
    FUN_141b41d70(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    return object;
}
}   // namespace f4m_1413184c0

// @f4 0x141318500
namespace f4m_141318500 {
// Atomic increment of a 32-bit reference count.
extern "C" long _InterlockedIncrement(long* value);

// The object whose lifetime is tracked by a reference-counted handle.
struct RefCounter {
    uint32_t count;
};

// A handle: an object pointer, a reference-count block, and an owner value.
struct Handle {
    void* object;       // +0x00
    RefCounter* refs;   // +0x08
    void* owner;        // +0x10
};

void FUN_1426ed160(void* object);

// Copies a handle, acquiring a reference on the counted block.
Handle* FUN_141318500(Handle* self, void* owner, void** objectSource, RefCounter** refSource)
{
    self->object = *objectSource;
    if (*objectSource)
        FUN_1426ed160(*objectSource);

    self->refs = *refSource;
    if (*refSource)
        _InterlockedIncrement(reinterpret_cast<long*>(&(*refSource)->count));

    self->owner = owner;
    return self;
}
}   // namespace f4m_141318500

// @f4 0x141318560
namespace f4m_141318560 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_14016f0e0 {
    void* data;
};

struct RefCounted_14016f0e0 {
    volatile long refCount;
};

struct Result_14016f0e0 {
    BSFixedString_14016f0e0 str;
    RefCounted_14016f0e0* ref;
    void* unk10;
};

extern "C" Result_14016f0e0* FUN_141318560(Result_14016f0e0* self, void* param_rdx, const void* param_r8, RefCounted_14016f0e0** param_r9)
{
    FUN_141b41d70(&self->str, param_r8);
    self->ref = *param_r9;
    RefCounted_14016f0e0* ref = *param_r9;
    if (ref != nullptr) {
        _InterlockedIncrement(&ref->refCount);
    }
    self->unk10 = param_rdx;
    return self;
}
}   // namespace f4m_141318560

// @f4 0x1413186b0
namespace f4m_1413186b0 {
void FUN_141318270(void*);

void* FUN_1413186b0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_141318270(ptr);
    return apArg1;
}
}   // namespace f4m_1413186b0

// @f4 0x1413186d0
namespace f4m_1413186d0 {
void FUN_141318270(void*);

void* FUN_1413186d0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_141318270(ptr);
    return apArg1;
}
}   // namespace f4m_1413186d0

// @f4 0x141318810
namespace f4m_141318810 {
extern char DAT_142d8f710;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_141318810(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8f710;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141318810

// @f4 0x141318850
namespace f4m_141318850 {
extern char DAT_142d8f728;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_141318850(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8f728;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141318850

// @f4 0x141318890
namespace f4m_141318890 {
extern char DAT_142d8f6b0;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_141318890(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8f6b0;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141318890

// @f4 0x1413188d0
namespace f4m_1413188d0 {
struct ScriptErrorContext;
struct CachedErrorMessage;

struct FixedString
{
    const char* text;
};

extern const void* const DAT_142d8f6f8[];
void FUN_14270a120(CachedErrorMessage* error);
void FUN_141b41ca0(FixedString* text);

struct CachedErrorMessage
{
    const void* dispatch;
    const ScriptErrorContext* context;
    FixedString cachedText;

    CachedErrorMessage* FUN_1413188d0(const ScriptErrorContext* source);
};

CachedErrorMessage* CachedErrorMessage::FUN_1413188d0(const ScriptErrorContext* source)
{
    FUN_14270a120(this);
    context = source;
    dispatch = DAT_142d8f6f8;
    FUN_141b41ca0(&cachedText);
    return this;
}
}   // namespace f4m_1413188d0

// @f4 0x141318910
namespace f4m_141318910 {
extern char DAT_142d8f6c8;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_141318910(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8f6c8;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141318910

// @f4 0x141318950
namespace f4m_141318950 {
extern char DAT_142d8f6e0;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_141318950(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8f6e0;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141318950

// @f4 0x141318c10
namespace f4m_141318c10 {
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

void FUN_14131a7c0(TableEntry* entry, void** value);
void FUN_141318cf0(TableEntry* entry);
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
void FUN_141318c10(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                FUN_14131a7c0(entry, &entry->value);
                entry->next = NULL;
                FUN_141318cf0(entry);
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
}   // namespace f4m_141318c10

// @f4 0x141318cf0
namespace f4m_141318cf0 {
extern "C" void FUN_141317470(void* self, void* fn, uint8_t flag);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int FUN_1426ed210(void* self);
extern "C" void FUN_1426ebfa0(void* self);
extern "C" void FUN_14131a7d0();
extern "C" int DAT_1438cce00;
extern "C" int DAT_1438cc980;

struct RefCounted_141318cf0 {
    volatile long refCount;
};

struct Cls_141318cf0 {
    void* unk00;
    void* unk08;
};

extern "C" void FUN_141318cf0(Cls_141318cf0* self)
{
    void* rbx = self->unk08;
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&reinterpret_cast<RefCounted_141318cf0*>(rbx)->refCount) == 0) {
            FUN_141317470(reinterpret_cast<uint8_t*>(rbx) + 0x10, reinterpret_cast<void*>(FUN_14131a7d0), 1);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
        }
    }
    rbx = self->unk00;
    if (rbx != nullptr) {
        if (FUN_1426ed210(rbx) == 0) {
            FUN_1426ebfa0(rbx);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
        }
    }
}
}   // namespace f4m_141318cf0

// @f4 0x141318db0
namespace f4m_141318db0 {
extern "C" void FUN_1412f9a60(void* self, void* fn, bool flag);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_1413033a0();
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_141318db0 {
    volatile long refCount;
};

struct Cls_141318db0 {
    uint64_t unk00;
    RefCounted_141318db0* ref;
};

extern "C" void FUN_141318db0(Cls_141318db0* self)
{
    RefCounted_141318db0* rbx = self->ref;
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            FUN_1412f9a60(reinterpret_cast<uint8_t*>(rbx) + 0x10, reinterpret_cast<void*>(&FUN_1413033a0), true);
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
        }
    }
    FUN_141b41e60(self);
}
}   // namespace f4m_141318db0

// @f4 0x141318eb0
namespace f4m_141318eb0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void FUN_142718050(RefCountedBlock* object);
void FUN_141b0f450(void*,uint32_t*);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void FUN_141318eb0(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    FUN_142718050(object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, (uint32_t*)&DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
}   // namespace f4m_141318eb0

// @f4 0x141318f10
namespace f4m_141318f10 {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char DAT_14131a7d0[];
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedDecrement(long* addend);

void FUN_141317470(uint8_t* object, unsigned char* info, bool flag);
void FUN_141b0f450(MemoryManager* pool, int* state);
void FUN_141b0f2e0(MemoryManager* pool, void* object, int flags);

void FUN_141318f10(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    FUN_141317470(&object->unknown010, DAT_14131a7d0, true);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, object, 0);
}
}   // namespace f4m_141318f10

// @f4 0x141318f70
namespace f4m_141318f70 {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1413033a0[];
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedDecrement(long* addend);

void FUN_1412f9a60(uint8_t* object, unsigned char* info, bool flag);
void FUN_141b0f450(MemoryManager* pool, int* state);
void FUN_141b0f2e0(MemoryManager* pool, void* object, int flags);

void FUN_141318f70(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    FUN_1412f9a60(&object->unknown010, DAT_1413033a0, true);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, object, 0);
}
}   // namespace f4m_141318f70

// @f4 0x141318fe0
namespace f4m_141318fe0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_141318fe0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_141318fe0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_141318fe0
