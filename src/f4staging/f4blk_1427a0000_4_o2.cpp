// src/f4staging/f4blk_1427a0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x1427a4250
namespace f4m_1427a4250 {
struct ArraySize {
    uint32_t count;
    ArraySize* FUN_141b10d00();
};

struct BufferStorage {
    void* heap;
    void* buffer;
    uint32_t capacity;
};

struct BufferArray : BufferStorage {
    ArraySize size;
    BufferArray* FUN_1427a4250();
};

BufferArray* BufferArray::FUN_1427a4250() {
    heap = 0;
    buffer = 0;
    capacity = 0;
    size.FUN_141b10d00();
    return this;
}
}   // namespace f4m_1427a4250

// @f4 0x1427a4280
namespace f4m_1427a4280 {
struct InitializedOwner1427a4280 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner1427a4280* FUN_1427a4280(InitializedOwner1427a4280* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_1427a4280

// @f4 0x1427a42b0
namespace f4m_1427a42b0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* FUN_141b10d00(BSTArrayBase* base);

PointerListB* FUN_1427a42b0(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1427a42b0

// @f4 0x1427a42e0
namespace f4m_1427a42e0 {
struct InitializedOwner1427a42e0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner1427a42e0* FUN_1427a42e0(InitializedOwner1427a42e0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_1427a42e0

// @f4 0x1427a4310
namespace f4m_1427a4310 {
struct InitializedOwner1427a4310 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner1427a4310* FUN_1427a4310(InitializedOwner1427a4310* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_1427a4310

// @f4 0x1427a4340
namespace f4m_1427a4340 {
struct InitializedOwner1427a4340 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner1427a4340* FUN_1427a4340(InitializedOwner1427a4340* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_1427a4340

// @f4 0x1427a4370
namespace f4m_1427a4370 {
struct InitializedOwner1427a4370 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner1427a4370* FUN_1427a4370(InitializedOwner1427a4370* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_1427a4370

// @f4 0x1427a43a0
namespace f4m_1427a43a0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1427a43a0: construct the array allocator and base, then return it.
void* FUN_1427a43a0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1427a43a0

// @f4 0x1427a43c0
namespace f4m_1427a43c0 {
// Two pointers and a count, then a member at +0x18.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    void* first;
    void* second;
    uint32_t count;
    uint32_t unknown014;
    Member member;

    Holder* FUN_1427a43c0();
};

void FUN_141b10d00(Member* member);

// Starts empty and constructs the member.
Holder* Holder::FUN_1427a43c0()
{
    first = 0;
    second = 0;
    count = 0;
    FUN_141b10d00(&member);
    return this;
}
}   // namespace f4m_1427a43c0

// @f4 0x1427a43f0
namespace f4m_1427a43f0 {
extern const char DAT_1438c31a8[];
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

Entry* FUN_1427a43f0(Entry* entry)
{
    entry->field_10 = DAT_1438c31a8;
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
}   // namespace f4m_1427a43f0

// @f4 0x1427a4450
namespace f4m_1427a4450 {
extern const char DAT_1438be1b4[];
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

Entry* FUN_1427a4450(Entry* entry)
{
    entry->field_10 = DAT_1438be1b4;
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
}   // namespace f4m_1427a4450

// @f4 0x1427a44b0
namespace f4m_1427a44b0 {
extern const char DAT_1438be1ac[];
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

Entry* FUN_1427a44b0(Entry* entry)
{
    entry->field_10 = DAT_1438be1ac;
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
}   // namespace f4m_1427a44b0

// @f4 0x1427a4510
namespace f4m_1427a4510 {
extern const char DAT_1438be1b8[];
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

Entry* FUN_1427a4510(Entry* entry)
{
    entry->field_10 = DAT_1438be1b8;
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
}   // namespace f4m_1427a4510

// @f4 0x1427a4570
namespace f4m_1427a4570 {
extern const char DAT_1438c31b8[];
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

Entry* FUN_1427a4570(Entry* entry)
{
    entry->field_10 = DAT_1438c31b8;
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
}   // namespace f4m_1427a4570

// @f4 0x1427a45d0
namespace f4m_1427a45d0 {
void FUN_1427a4c10(void* apThis);

void* FUN_1427a45d0(void* apThis)
{
	FUN_1427a4c10(apThis);
	return apThis;
}
}   // namespace f4m_1427a45d0

// @f4 0x1427a45f0
namespace f4m_1427a45f0 {
extern const char DAT_1438c31b4[];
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

Entry* FUN_1427a45f0(Entry* entry)
{
    entry->field_10 = DAT_1438c31b4;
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
}   // namespace f4m_1427a45f0

// @f4 0x1427a4650
namespace f4m_1427a4650 {
extern const char DAT_1438c31b0[];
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

Entry* FUN_1427a4650(Entry* entry)
{
    entry->field_10 = DAT_1438c31b0;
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
}   // namespace f4m_1427a4650

// @f4 0x1427a46b0
namespace f4m_1427a46b0 {
extern const char DAT_1438c31ac[];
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

Entry* FUN_1427a46b0(Entry* entry)
{
    entry->field_10 = DAT_1438c31ac;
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
}   // namespace f4m_1427a46b0

// @f4 0x1427a4710
namespace f4m_1427a4710 {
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
extern uint8_t DAT_1438c31a8;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject* FUN_1427a4710(InitObject* self)
{
    self->vtable = &DAT_1438c31a8;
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
}   // namespace f4m_1427a4710

// @f4 0x1427a4770
namespace f4m_1427a4770 {
// The two handles the object takes from the database.
struct DatabaseHandles_1427a4770
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1427a4770
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1427a4770 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438be1b4;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_1427a4770* FUN_1427a4770(InitObject_1427a4770* self)
{
    self->vtable = &DAT_1438be1b4;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1427a4770 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427a4770

// @f4 0x1427a47d0
namespace f4m_1427a47d0 {
// The two handles the object takes from the database.
struct DatabaseHandles_1427a47d0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1427a47d0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1427a47d0 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438be1ac;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_1427a47d0* FUN_1427a47d0(InitObject_1427a47d0* self)
{
    self->vtable = &DAT_1438be1ac;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1427a47d0 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427a47d0

// @f4 0x1427a4830
namespace f4m_1427a4830 {
// The two handles the object takes from the database.
struct DatabaseHandles_1427a4830
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1427a4830
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1427a4830 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438be1b8;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_1427a4830* FUN_1427a4830(InitObject_1427a4830* self)
{
    self->vtable = &DAT_1438be1b8;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1427a4830 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427a4830

// @f4 0x1427a4890
namespace f4m_1427a4890 {
// Constructs a handle that references a lazily initialized global manager.
// src: reasoned name (from the global-manager init/getter pattern)
extern "C" void FUN_141b0f450(void* memory, void* state);
extern "C" void* FUN_141b0e470(void* memory);

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];
extern char DAT_1438c31b8[];

struct HandleObj {
    uint64_t f00;
    uint32_t f08;
    uint32_t f0c;
    uint32_t f10;
    uint32_t f14;
    void*    f18;
    // The manager pointer and its reserved word are read by other threads,
    // so they are kept as synchronised, ordered stores.
    void* volatile f20;
    uint64_t volatile f28;
};

HandleObj* TrackedHandleInit(HandleObj* self)
{
    self->f18 = &DAT_1438c31b8;
    self->f0c = 0;
    self->f10 = 0;
    self->f14 = 0;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    self->f20 = FUN_141b0e470(&DAT_1438cc980);
    self->f28 = 0;
    return self;
}
}   // namespace f4m_1427a4890

// @f4 0x1427a48f0
namespace f4m_1427a48f0 {
void FUN_1427a4c10(void*);

void* FUN_1427a48f0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_1427a4c10(ptr);
    return apArg1;
}
}   // namespace f4m_1427a48f0

// @f4 0x1427a4910
namespace f4m_1427a4910 {
// The two handles the object takes from the database.
struct DatabaseHandles_1427a4910
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1427a4910
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1427a4910 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438c31b4;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_1427a4910* FUN_1427a4910(InitObject_1427a4910* self)
{
    self->vtable = &DAT_1438c31b4;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1427a4910 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427a4910

// @f4 0x1427a4970
namespace f4m_1427a4970 {
// The two handles the object takes from the database.
struct DatabaseHandles_1427a4970
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1427a4970
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1427a4970 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438c31b0;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_1427a4970* FUN_1427a4970(InitObject_1427a4970* self)
{
    self->vtable = &DAT_1438c31b0;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1427a4970 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427a4970

// @f4 0x1427a49d0
namespace f4m_1427a49d0 {
// The two handles the object takes from the database.
struct DatabaseHandles_1427a49d0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1427a49d0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1427a49d0 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438c31ac;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_1427a49d0* FUN_1427a49d0(InitObject_1427a49d0* self)
{
    self->vtable = &DAT_1438c31ac;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1427a49d0 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427a49d0

// @f4 0x1427a4a30
namespace f4m_1427a4a30 {
struct MemoryManager;
struct ScrapHeap;
struct ScratchEntry;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const ScratchEntry DAT_1438c31a8;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
ScrapHeap* FUN_141b0e470(MemoryManager* manager);

struct ScratchStorage
{
    ScrapHeap* heap;
    ScratchEntry* entries;

    explicit ScratchStorage(ScrapHeap* scratchHeap) : heap(scratchHeap), entries(0) {}
};

struct ScratchScatterTable
{
    uint32_t population;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const ScratchEntry* chainEnd;
    ScratchStorage storage;

    ScratchScatterTable* FUN_1427a4a30();
};

ScratchScatterTable* ScratchScatterTable::FUN_1427a4a30()
{
    chainEnd = &DAT_1438c31a8;
    capacity = 0;
    freeCount = 0;
    freeHint = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    storage = ScratchStorage(FUN_141b0e470(&DAT_1438cc980));
    return this;
}
}   // namespace f4m_1427a4a30

// @f4 0x1427a4a90
namespace f4m_1427a4a90 {
extern const char DAT_1438be1b4[];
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

Entry* FUN_1427a4a90(Entry* entry)
{
    entry->field_10 = DAT_1438be1b4;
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
}   // namespace f4m_1427a4a90

// @f4 0x1427a4af0
namespace f4m_1427a4af0 {
extern const char DAT_1438be1ac[];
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

Entry* FUN_1427a4af0(Entry* entry)
{
    entry->field_10 = DAT_1438be1ac;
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
}   // namespace f4m_1427a4af0

// @f4 0x1427a4b50
namespace f4m_1427a4b50 {
extern const char DAT_1438be1b8[];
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

Entry* FUN_1427a4b50(Entry* entry)
{
    entry->field_10 = DAT_1438be1b8;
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
}   // namespace f4m_1427a4b50

// @f4 0x1427a4bb0
namespace f4m_1427a4bb0 {
extern const char DAT_1438c31b8[];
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

Entry* FUN_1427a4bb0(Entry* entry)
{
    entry->field_10 = DAT_1438c31b8;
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
}   // namespace f4m_1427a4bb0

// @f4 0x1427a4c10
namespace f4m_1427a4c10 {
// Scatter-table layout from the game's debug information.
struct ScatterEntry
{
    unsigned char keyAndValue[0x10];
    ScatterEntry *pNext;
};

struct ScatterTable
{
    unsigned char reserved;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    const void *pTerminator;
    void *pThreadScrapHeap;
    ScatterEntry *pTable;

    ScatterTable *FUN_1427a4c10(unsigned int auiSize);
};

extern unsigned char DAT_1438c31b4[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern void FUN_141b0f450(const void *manager, const unsigned int *fence);
extern void *FUN_141b0e470(const void *manager);
extern void *FUN_141b13f70(void *heap, size_t byteCount, unsigned int alignment);

// Scatter-table constructor (BSTScatterTableBase)  // src: PDB 1.10.155
ScatterTable *ScatterTable::FUN_1427a4c10(unsigned int auiSize)
{
    ScatterTable *const result = this;
    unsigned int count;
    unsigned int capacity;
    if (auiSize != 0)
    {
        capacity = 1;
        for (int i = 31; capacity < auiSize; capacity *= 2)
        {
            if (i-- == 0)
                break;
        }
    }
    else
    {
        capacity = 0;
    }

    uiSize = capacity;
    uiFree = capacity;
    pTerminator = DAT_1438c31b4;
    uiLastFree = capacity;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    void *heap = FUN_141b0e470(DAT_1438cc980);
    pThreadScrapHeap = heap;

    ScatterEntry *entries;
    if (auiSize != 0)
        entries = (ScatterEntry *)FUN_141b13f70(heap, (size_t)uiSize * 24, 0x10);
    else
        entries = nullptr;
    pTable = entries;

    if (auiSize != 0 && entries != nullptr)
    {
        count = uiSize;
        ScatterEntry **next = count != 0 ? &entries->pNext : nullptr;
        while (count--)
        {
            *next = nullptr;
            next += 3;
        }
    }

    return result;
}
}   // namespace f4m_1427a4c10

// @f4 0x1427a4d00
namespace f4m_1427a4d00 {
extern const char DAT_1438c31b4[];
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

Entry* FUN_1427a4d00(Entry* entry)
{
    entry->field_10 = DAT_1438c31b4;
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
}   // namespace f4m_1427a4d00

// @f4 0x1427a4d60
namespace f4m_1427a4d60 {
extern const char DAT_1438c31b0[];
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

Entry* FUN_1427a4d60(Entry* entry)
{
    entry->field_10 = DAT_1438c31b0;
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
}   // namespace f4m_1427a4d60

// @f4 0x1427a4dc0
namespace f4m_1427a4dc0 {
extern const char DAT_1438c31ac[];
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

Entry* FUN_1427a4dc0(Entry* entry)
{
    entry->field_10 = DAT_1438c31ac;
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
}   // namespace f4m_1427a4dc0

// @f4 0x1427a4e20
namespace f4m_1427a4e20 {
struct FixedString
{
    const char* text;
};

struct EntryValue;
struct NamedEntry
{
    FixedString name;
    EntryValue* value;

    NamedEntry* FUN_1427a4e20(const FixedString& sourceName, EntryValue* const& sourceValue);
};

void FUN_141b41d70(FixedString* destination, const FixedString& source);

NamedEntry* NamedEntry::FUN_1427a4e20(const FixedString& sourceName, EntryValue* const& sourceValue)
{
    FUN_141b41d70(&name, sourceName);
    value = sourceValue;
    return this;
}
}   // namespace f4m_1427a4e20

// @f4 0x1427a4e50
namespace f4m_1427a4e50 {
struct RefCountedObject {
	void* vtable;
	volatile long refCount;
};

struct SmartPointer {
	RefCountedObject* pPtr;
};

struct KVStorage {
	BSFixedString Key;
	SmartPointer Value;
};

extern "C" void FUN_141b41d70(BSFixedString* thisPtr, const BSFixedString* key);

// src: PDB 1.10.155  BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::IFunction,BSTSmartPointerIntrusiveRefCount> >::BSTScatterTableDefaultKVStorage
KVStorage* FUN_1427a4e50(KVStorage* thisPtr, const BSFixedString* aKey, const SmartPointer* aValue)
{
	FUN_141b41d70(&thisPtr->Key, aKey);
	thisPtr->Value.pPtr = aValue->pPtr;
	if (aValue->pPtr != nullptr)
		_InterlockedIncrement(&aValue->pPtr->refCount);
	return thisPtr;
}
}   // namespace f4m_1427a4e50

// @f4 0x1427a4e90
namespace f4m_1427a4e90 {
struct Object_1427a4e90 {
    char head[8];
    char value[1];  // 08
};
void FUN_141b41d70(Object_1427a4e90* object);
void FUN_1426f9fc0(void* value, void* source);

// Constructs the object (FUN_141b41d70) with its value at +8 built from the source.
Object_1427a4e90* FUN_1427a4e90(Object_1427a4e90* object, void* unused, void* source)
{
    FUN_141b41d70(object);
    FUN_1426f9fc0(object->value, source);
    return object;
}
}   // namespace f4m_1427a4e90

// @f4 0x1427a4ec0
namespace f4m_1427a4ec0 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_1427a4ec0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1427a4ec0

// @f4 0x1427a4ef0
namespace f4m_1427a4ef0 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_1427a4ef0(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_1427a4ef0(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1427a4ef0

// @f4 0x1427a4f30
namespace f4m_1427a4f30 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

void FUN_141b41d70(FixedString* string, const FixedString* source);

// Reference-counted object.
struct RefCounted
{
    virtual ~RefCounted();

    long refCount;  // 0x08
};

// Smart pointer holding one reference.
struct RefPtr
{
    RefCounted* object;

    void CopyFrom(const RefPtr& other)
    {
        object = other.object;
        if (other.object)
            _InterlockedIncrement(&other.object->refCount);
    }
};

// A named binding of an object to an owner.
struct NamedBinding
{
    FixedString name;  // 0x00
    RefPtr object;     // 0x08
    void* owner;       // 0x10

    NamedBinding* FUN_1427a4f30(void* owner, const FixedString& name, const RefPtr& object);
};

// Constructs the binding from its name, object and owner.
NamedBinding* NamedBinding::FUN_1427a4f30(void* newOwner, const FixedString& newName, const RefPtr& newObject)
{
    FUN_141b41d70(&name, &newName);
    object.CopyFrom(newObject);
    owner = newOwner;
    return this;
}
}   // namespace f4m_1427a4f30

// @f4 0x1427a4f80
namespace f4m_1427a4f80 {
extern "C" void FUN_141b41d70(void* self, void* a);
extern "C" void FUN_1426f9fc0(void* self, const void* other);

struct Cls_1427a4f80 {
    uint8_t unk00[8];
    uint8_t record[0x40];
    void* field48;
};

extern "C" Cls_1427a4f80* FUN_1427a4f80(Cls_1427a4f80* self, void* a, void* b, void* c)
{
    FUN_141b41d70(self, b);
    FUN_1426f9fc0(self->record, c);
    self->field48 = a;
    return self;
}
}   // namespace f4m_1427a4f80

// @f4 0x1427a4fd0
namespace f4m_1427a4fd0 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_1427a4fd0(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_1427a4fd0(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1427a4fd0
