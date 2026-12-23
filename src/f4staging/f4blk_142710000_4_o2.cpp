// src/f4staging/f4blk_142710000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1427144c0
namespace f4m_1427144c0 {
struct InitializedOwner1427144c0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner1427144c0* FUN_1427144c0(InitializedOwner1427144c0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_1427144c0

// @f4 0x1427144f0
namespace f4m_1427144f0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* FUN_141b10d00(BSTArrayBase* base);

PointerListB* FUN_1427144f0(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1427144f0

// @f4 0x142714520
namespace f4m_142714520 {
extern const char DAT_1438bda70[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_142714520(Entry* entry)
{
    entry->field_10 = DAT_1438bda70;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_142714520

// @f4 0x142714580
namespace f4m_142714580 {
extern const char DAT_1438bda78[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_142714580(Entry* entry)
{
    entry->field_10 = DAT_1438bda78;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_142714580

// @f4 0x1427145e0
namespace f4m_1427145e0 {
extern const char DAT_1438bda74[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_1427145e0(Entry* entry)
{
    entry->field_10 = DAT_1438bda74;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_1427145e0

// @f4 0x142714640
namespace f4m_142714640 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438bda70;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject* FUN_142714640(InitObject* self)
{
    self->vtable = &DAT_1438bda70;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_142714640

// @f4 0x1427146a0
namespace f4m_1427146a0 {
// The two handles the object takes from the database.
struct DatabaseHandles_1427146a0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1427146a0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1427146a0 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438bda78;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_1427146a0* FUN_1427146a0(InitObject_1427146a0* self)
{
    self->vtable = &DAT_1438bda78;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1427146a0 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427146a0

// @f4 0x142714700
namespace f4m_142714700 {
// The two handles the object takes from the database.
struct DatabaseHandles_142714700
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_142714700
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_142714700 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438bda74;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_142714700* FUN_142714700(InitObject_142714700* self)
{
    self->vtable = &DAT_1438bda74;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_142714700 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_142714700

// @f4 0x142714760
namespace f4m_142714760 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_142714760(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_142714760

// @f4 0x1427147a0
namespace f4m_1427147a0 {
// The object this initializer builds holds a pointer to a shared table, a few
// cleared counters and a cached reference to a lazily constructed singleton.
extern "C" {
extern char DAT_1438bda70[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void* FUN_141b0f450(void* object, void* guard);
void* FUN_141b0e470(void* object);
}

struct InitObject {
    int field00;
    int field04;
    int field08;
    int field0c;
    void* table;
    void* singleton;
    void* volatile field20;
};

// Constructs an InitObject, ensuring the shared singleton is initialized.
extern "C" InitObject* FUN_1427147a0(InitObject* self) {
    int zero = 0;

    self->table = DAT_1438bda70;
    self->field04 = zero;
    self->field08 = zero;
    self->field0c = zero;

    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }

    self->singleton = FUN_141b0e470(DAT_1438cc980);
    self->field20 = (void*)zero;
    return self;
}
}   // namespace f4m_1427147a0

// @f4 0x142714800
namespace f4m_142714800 {
extern const char DAT_1438bda78[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_142714800(Entry* entry)
{
    entry->field_10 = DAT_1438bda78;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_142714800

// @f4 0x142714860
namespace f4m_142714860 {
struct MemoryManager;
struct TableAllocator;
struct TableEntry;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const TableEntry DAT_1438bda74;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
TableAllocator* FUN_141b0e470(MemoryManager* manager);

struct ScatterTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const TableEntry* chainEnd;
    TableAllocator* allocator;
    TableEntry* volatile entries;
};

ScatterTable* FUN_142714860(ScatterTable* table)
{
    table->chainEnd = &DAT_1438bda74;
    table->capacity = 0;
    table->freeCount = 0;
    table->freeHint = 0;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    table->allocator = FUN_141b0e470(&DAT_1438cc980);
    table->entries = 0;
    return table;
}
}   // namespace f4m_142714860

// @f4 0x1427148c0
namespace f4m_1427148c0 {
struct Ref_1427148c0 {
    char pad00[8];
    volatile long refCount;  // 08
};
struct Object_1427148c0 {
    char head[8];
    Ref_1427148c0* ref;  // 08
};
void FUN_141b41d70(Object_1427148c0* object);

// Constructs the object: its head through FUN_141b41d70, then a new reference to ref.
Object_1427148c0* FUN_1427148c0(Object_1427148c0* object, void* unused, Ref_1427148c0** ref)
{
    FUN_141b41d70(object);
    object->ref = *ref;
    if (*ref) {
        _InterlockedIncrement(&(*ref)->refCount);
    }
    return object;
}
}   // namespace f4m_1427148c0

// @f4 0x142714900
namespace f4m_142714900 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void FUN_141b41d70(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* FUN_142714900(TargetObject* object, void* context, void** source)
{
    FUN_141b41d70(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    return object;
}
}   // namespace f4m_142714900

// @f4 0x142714940
namespace f4m_142714940 {
extern "C" void FUN_141b41d70(void* self);

struct Cls_1416ed5f0 {
    void* vtable;
    void* ref;
};

struct RefCounted_1416ed5f0 {
    uint64_t unk00;
    volatile long refCount;
};

extern "C" Cls_1416ed5f0* FUN_142714940(Cls_1416ed5f0* self, void* a2, void** src)
{
    FUN_141b41d70(self);
    self->ref = *src;
    void* p = *src;
    if (p != nullptr) {
        _InterlockedIncrement(&static_cast<RefCounted_1416ed5f0*>(p)->refCount);
    }
    return self;
}
}   // namespace f4m_142714940

// @f4 0x142714980
namespace f4m_142714980 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_140de1590 {
    void* data;
};

struct RefCounted_140de1590 {
    void** vtable;
    volatile long refCount;
};

struct Target_140de1590 {
    BSFixedString_140de1590 str;
    RefCounted_140de1590* ptr;
    void* unk10;
};

extern "C" Target_140de1590* FUN_142714980(Target_140de1590* self, void* param_rdx, const void* param_r8, RefCounted_140de1590** param_r9)
{
    FUN_141b41d70(&self->str, param_r8);
    RefCounted_140de1590* obj = *param_r9;
    self->ptr = obj;
    RefCounted_140de1590* obj2 = *param_r9;
    if (obj2 != nullptr) {
        _InterlockedIncrement(&obj2->refCount);
    }
    self->unk10 = param_rdx;
    return self;
}
}   // namespace f4m_142714980

// @f4 0x1427149d0
namespace f4m_1427149d0 {
extern "C" void FUN_141b41d70(void* dest, void* src);
extern "C" long _InterlockedIncrement(long volatile* addend);

struct CountedRef {
    long volatile refCount;
};

struct RefHolder {
    CountedRef* ref;
};

struct TargetObject {
    void* slot0;
    CountedRef* ref;
    void* slot10;
};

TargetObject* FUN_1427149d0(TargetObject* self, void* source, RefHolder* oldRef, RefHolder* newRef)
{
    FUN_141b41d70(self, oldRef);
    self->ref = newRef->ref;
    if (newRef->ref)
        _InterlockedIncrement(&newRef->ref->refCount);
    self->slot10 = source;
    return self;
}
}   // namespace f4m_1427149d0

// @f4 0x142714a20
namespace f4m_142714a20 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_140de1590 {
    void* data;
};

struct RefCounted_140de1590 {
    void** vtable;
    volatile long refCount;
};

struct Target_140de1590 {
    BSFixedString_140de1590 str;
    RefCounted_140de1590* ptr;
    void* unk10;
};

extern "C" Target_140de1590* FUN_142714a20(Target_140de1590* self, void* param_rdx, const void* param_r8, RefCounted_140de1590** param_r9)
{
    FUN_141b41d70(&self->str, param_r8);
    RefCounted_140de1590* obj = *param_r9;
    self->ptr = obj;
    RefCounted_140de1590* obj2 = *param_r9;
    if (obj2 != nullptr) {
        _InterlockedIncrement(&obj2->refCount);
    }
    self->unk10 = param_rdx;
    return self;
}
}   // namespace f4m_142714a20

// @f4 0x142714ad0
namespace f4m_142714ad0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_142714ad0(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_142714ad0

// @f4 0x142714b10
namespace f4m_142714b10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_142714b10(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_142714b10

// @f4 0x142714b50
namespace f4m_142714b50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_142714b50(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_142714b50

// @f4 0x142714b90
namespace f4m_142714b90 {
struct ScratchHeap;
struct MemoryManager;
struct ScatterEntry;

extern ScatterEntry DAT_1438bda70;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
ScratchHeap* FUN_141b0e470(MemoryManager* manager);

struct ScratchStorage
{
    ScratchHeap* heap;
    ScatterEntry* entries;

    ScratchStorage(ScratchHeap* scratchHeap) : heap(scratchHeap), entries(0) {}
};

struct ScratchScatterTable
{
    void** dispatch;
    uint32_t population;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ScatterEntry* chainEnd;
    ScratchStorage storage;

    ScratchScatterTable* FUN_142714b90();
};

ScratchScatterTable* ScratchScatterTable::FUN_142714b90()
{
    chainEnd = &DAT_1438bda70;
    capacity = 0;
    freeCount = 0;
    freeHint = 0;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    storage = ScratchStorage(FUN_141b0e470(&DAT_1438cc980));
    return this;
}
}   // namespace f4m_142714b90

// @f4 0x142714bf0
namespace f4m_142714bf0 {
// The two handles the object takes from the database.
struct DatabaseHandles_142714bf0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_142714bf0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_142714bf0 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438bda78;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_142714bf0* FUN_142714bf0(InitObject_142714bf0* self)
{
    self->vtable = &DAT_1438bda78;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_142714bf0 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_142714bf0

// @f4 0x142714c50
namespace f4m_142714c50 {
// The two handles the object takes from the database.
struct DatabaseHandles_142714c50
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_142714c50
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_142714c50 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438bda74;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_142714c50* FUN_142714c50(InitObject_142714c50* self)
{
    self->vtable = &DAT_1438bda74;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_142714c50 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_142714c50

// @f4 0x142714d10
namespace f4m_142714d10 {
extern void* DAT_14307bc28[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142714d10(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307bc28;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142714d10

// @f4 0x142714d50
namespace f4m_142714d50 {
extern void* DAT_14307bdc8[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142714d50(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307bdc8;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142714d50

// @f4 0x142714d90
namespace f4m_142714d90 {
extern void* DAT_14307be10[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142714d90(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307be10;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142714d90

// @f4 0x142714dd0
namespace f4m_142714dd0 {
extern void* DAT_14307bdf8[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142714dd0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307bdf8;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142714dd0

// @f4 0x142714e10
namespace f4m_142714e10 {
extern void* DAT_14307bde0[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142714e10(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307bde0;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142714e10

// @f4 0x142714e50
namespace f4m_142714e50 {
extern void* DAT_14307bd98[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142714e50(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307bd98;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142714e50

// @f4 0x142714e90
namespace f4m_142714e90 {
extern void* DAT_14307bc10[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142714e90(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307bc10;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142714e90

// @f4 0x142714ed0
namespace f4m_142714ed0 {
extern void* DAT_14307bdb0[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142714ed0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307bdb0;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142714ed0
