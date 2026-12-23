// src/f4staging/f4blk_142570000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <chrono>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142579040
namespace f4m_142579040 {
struct Obj {
    char m_pad_0x0[0x28];
    void* m_value;
};

void FUN_142579040(Obj* self) { if (self->m_value) self->m_value = 0; }
}   // namespace f4m_142579040

// @f4 0x142579060
namespace f4m_142579060 {
struct Obj {
    char m_pad_0x0[0x28];
    void* m_value;
};

void FUN_142579060(Obj* self) { if (self->m_value) self->m_value = 0; }
}   // namespace f4m_142579060

// @f4 0x142579080
namespace f4m_142579080 {
extern void* DAT_145a679f0;

void FUN_142579080()
{
    DAT_145a679f0 = 0;
}
}   // namespace f4m_142579080

// @f4 0x142579090
namespace f4m_142579090 {
extern void* DAT_145a679f0;

void FUN_142579090()
{
    DAT_145a679f0 = 0;
}
}   // namespace f4m_142579090

// @f4 0x1425790a0
namespace f4m_1425790a0 {
// Does nothing (an empty override or callback).
void FUN_1425790a0()
{
}
}   // namespace f4m_1425790a0

// @f4 0x1425790b0
namespace f4m_1425790b0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void FUN_1425790b0(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1425790b0

// @f4 0x1425790c0
namespace f4m_1425790c0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void FUN_1425790c0(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1425790c0

// @f4 0x1425790d0
namespace f4m_1425790d0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void FUN_1425790d0(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1425790d0

// @f4 0x1425790e0
namespace f4m_1425790e0 {
// Does nothing (an empty override or callback).
void FUN_1425790e0()
{
}
}   // namespace f4m_1425790e0

// @f4 0x1425790f0
namespace f4m_1425790f0 {
struct Obj {
    void* m_value;
};

void FUN_1425790f0(Obj* self) { self->m_value = 0; }
}   // namespace f4m_1425790f0

// @f4 0x142579100
namespace f4m_142579100 {
struct Obj {
    void* m_value;
};

void FUN_142579100(Obj* self) { self->m_value = 0; }
}   // namespace f4m_142579100

// @f4 0x142579110
namespace f4m_142579110 {
// An object with a flag at +0x8.  src: reasoned name
struct Object {
    char unknown000[0x8];
    bool flag;

    void FUN_142579110();
};

// Clears the flag if it is set.
void Object::FUN_142579110()
{
    if (flag)
        flag = false;
}
}   // namespace f4m_142579110

// @f4 0x142579120
namespace f4m_142579120 {
// An object with a flag at +0x8.  src: reasoned name
struct Object {
    char unknown000[0x8];
    bool flag;

    void FUN_142579120();
};

// Clears the flag if it is set.
void Object::FUN_142579120()
{
    if (flag)
        flag = false;
}
}   // namespace f4m_142579120

// @f4 0x142579130
namespace f4m_142579130 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void FUN_142579130(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_142579130

// @f4 0x142579140
namespace f4m_142579140 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void FUN_142579140(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_142579140

// @f4 0x142579150
namespace f4m_142579150 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_142579150(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_142579150

// @f4 0x142579190
namespace f4m_142579190 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_142579190(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_142579190

// @f4 0x1425791d0
namespace f4m_1425791d0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425791d0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425791d0

// @f4 0x142579210
namespace f4m_142579210 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_142579210(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_142579210

// @f4 0x142579250
namespace f4m_142579250 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_142579250(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_142579250

// @f4 0x142579290
namespace f4m_142579290 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_142579290(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142579290

// @f4 0x1425792c0
namespace f4m_1425792c0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_1425792c0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1425792c0

// @f4 0x1425792f0
namespace f4m_1425792f0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_1425792f0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1425792f0

// @f4 0x142579320
namespace f4m_142579320 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_142579320(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142579320

// @f4 0x142579350
namespace f4m_142579350 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_142579350(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142579350

// @f4 0x142579380
namespace f4m_142579380 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_142579380(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142579380

// @f4 0x1425793b0
namespace f4m_1425793b0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_1425793b0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1425793b0

// @f4 0x1425793e0
namespace f4m_1425793e0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_1425793e0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1425793e0

// @f4 0x142579410
namespace f4m_142579410 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_142579410(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142579410

// @f4 0x142579440
namespace f4m_142579440 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_142579440(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142579440

// @f4 0x142579470
namespace f4m_142579470 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_142579470(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142579470

// @f4 0x1425794a0
namespace f4m_1425794a0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_1425794a0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1425794a0

// @f4 0x1425794d0
namespace f4m_1425794d0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct ListNode {
    ListNode* next;
};

struct ListIter {
    ListNode* ptr;
    ListIter(ListNode* p) : ptr(p) {}
};

struct ListHead {
    ListNode* first;
    ListIter FUN_14257c3b0(ListNode* firstNode, ListNode* lastNode);
};

void* FUN_1425794d0(ListHead* head)
{
    ListNode* node = head->first;
    head->FUN_14257c3b0(node->next, node);
    node = head->first;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0f2e0(&DAT_1438cc980, node, 0);
}
}   // namespace f4m_1425794d0

// @f4 0x142579530
namespace f4m_142579530 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_142579530(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142579530

// @f4 0x142579570
namespace f4m_142579570 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_142579570(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142579570

// @f4 0x1425795b0
namespace f4m_1425795b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1425795b0(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425795b0

// @f4 0x1425795f0
namespace f4m_1425795f0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_1425795f0();
};

void ObjectStub::FUN_1425795f0()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1425795f0

// @f4 0x142579640
namespace f4m_142579640 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_142579640();
};

void ObjectStub::FUN_142579640()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_142579640

// @f4 0x142579690
namespace f4m_142579690 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct ListNode {
    ListNode* next;
};

struct ListIter {
    ListNode* ptr;
    ListIter(ListNode* p) : ptr(p) {}
};

struct ListHead {
    ListNode* first;
    ListIter FUN_14257c3b0(ListNode* firstNode, ListNode* lastNode);
};

void* FUN_142579690(ListHead* head)
{
    ListNode* node = head->first;
    head->FUN_14257c3b0(node->next, node);
    node = head->first;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0f2e0(&DAT_1438cc980, node, 0);
}
}   // namespace f4m_142579690

// @f4 0x1425796f0
namespace f4m_1425796f0 {
struct FUN_14148a140_VirtualTable
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

extern "C" void FUN_14148a140_VirtualMethod(void* rdx, int32_t edx);

extern "C" void FUN_1425796f0(void* rcx)
{
    void* obj = *(void**)rcx;

    if (obj != nullptr)
    {
        FUN_14148a140_VirtualTable* vtable = *(FUN_14148a140_VirtualTable**)obj;
        void* method_ptr = vtable->unk00;
        ((void (*)(void*, int32_t))method_ptr)(obj, 1);
    }
}
}   // namespace f4m_1425796f0

// @f4 0x142579710
namespace f4m_142579710 {
extern const char DAT_143037160[];
extern const char DAT_1430370d0[];

bool FUN_14259b540(const char* apExpression, const char* apFile, const char* apFunction, int aiLine);

namespace bnet {

    template <class T, int N>
    class FixedVector {
    public:
        ~FixedVector() {
            m_count = 0;
        }

        size_t m_count;
        T m_data[N];
    };

    template <class T, bool CheckOnAccess = true>
    class Optional {
    public:
        ~Optional() {
            if (HasData()) {
                Clear();
            }
        }

        bool HasData() const {
            return m_hasData;
        }

        T& Get() {
            if (!HasData() && FUN_14259b540("HasData()", DAT_143037160, DAT_1430370d0, 0x147)) {
                __debugbreak();
            }
            return *reinterpret_cast<T*>(m_storage);
        }

        void Destroy() {
            if (!HasData() && FUN_14259b540("HasData()", DAT_143037160, DAT_1430370d0, 0x142)) {
                __debugbreak();
            }
            Get().~T();
        }

        void Clear() {
            if (!HasData() && FUN_14259b540("HasData()", DAT_143037160, DAT_1430370d0, 0x13D)) {
                __debugbreak();
            }
            Destroy();
            m_hasData = false;
        }

        char m_storage[sizeof(T)];
        bool m_hasData;
    };

    class BNetOption {
    public:
        // src: PC_PDB_2019 0x142579710
        ~BNetOption();

        uint64_t m_allocator0;
        uint64_t m_allocator1;
        uint32_t m_userActivationSettings;
        uint32_t m_systemActivationSettings;
        void* m_logFct;
        uint32_t m_logMinSeverity;
        uint32_t m_pad24;
        void* m_assertFct;
        uint32_t m_jobThreadCount;
        uint32_t m_pad34;
        FixedVector<uint64_t, 32> m_threadAffinities;
        FixedVector<int, 32> m_threadPriorities;
        int m_threadSleepTime;
        uint32_t m_platformOptions;
        uint64_t m_formatCode[4];
        bool m_ignoreSslCertificate;
        uint8_t m_pad1F1[7];
        Optional<std::chrono::milliseconds, true> m_timeout;
    };

    // src: PC_PDB_2019 0x142579710
    BNetOption::~BNetOption() {
    }

}
}   // namespace f4m_142579710

// @f4 0x1425797b0
namespace f4m_1425797b0 {
// The game heap: a static buffer that is set up on first use.
extern char DAT_1438cc980[];       // cbuffer
extern unsigned int DAT_1438cce00; // uiinitFence

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void Deallocate(void* pMemory, bool bAligned);
protected:
    static void UpdateInitState(char*, unsigned int*);
};

struct DynamicMemoryManagementPol {};

template <class T, int N, class MemoryPolicy>
class BSStringT {
public:
    ~BSStringT() {
        T* pOld = pString;
        if (pOld) {
            MemoryManager::GetSingleton().Deallocate(pOld, false);
            pString = 0;
        }
    }
    T* pString;
    unsigned int uiUnknown08;
    unsigned int uiUnknown0C;
};

namespace BSPlatform {
enum EnvironmentType { ENV_UNKNOWN };

class BSBNetEnvironment {
public:
    ~BSBNetEnvironment();

    EnvironmentType eEnvironment;
    BSStringT<char, -1, DynamicMemoryManagementPol> sBeamKey;
    BSStringT<char, -1, DynamicMemoryManagementPol> sOAuthId;
    int iEntitlementsProductId;
    int iMotdProductId;
    BSStringT<char, -1, DynamicMemoryManagementPol> sLoggingKey;
    int iLoggingProductId;
    bool bEnableLogging;
    int iMinHttpResonseStatusToLog;
    bool bEnableEventLogging;
    bool bIsLiveEventLogging;
    BSStringT<char, -1, DynamicMemoryManagementPol> sAccountsURL;
    BSStringT<char, -1, DynamicMemoryManagementPol> sModsURL;
};

// src: PC_PDB_2019 0x1425797b0
BSBNetEnvironment::~BSBNetEnvironment() {}
}
}   // namespace f4m_1425797b0

// @f4 0x142579910
namespace f4m_142579910 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f2e0(void*, char*, bool);
extern void FUN_141b0f450(void*, unsigned*);

// src: PDB 1.10.155
template <class CharT, int N>
struct FixedLengthMemoryManagementPol
{
	CharT pMemberString[N];
};

// src: PDB 1.10.155
template <class CharT, int N>
struct DynamicMemoryManagementPol
{
};

// src: PDB 1.10.155
template <class CharT, int N, template <class, int> class MemoryManagementPol>
struct BSStringT;

// src: PDB 1.10.155
template <class CharT, int N>
struct BSStringT<CharT, N, FixedLengthMemoryManagementPol> : FixedLengthMemoryManagementPol<CharT, N>
{
	CharT* pString;
	unsigned short sLen;
	unsigned short sMaxLen;

	~BSStringT()
	{
		if (pString != nullptr)
			pString = nullptr;
	}
};

// src: PDB 1.10.155
template <class CharT, int N>
struct BSStringT<CharT, N, DynamicMemoryManagementPol> : DynamicMemoryManagementPol<CharT, N>
{
	CharT* pString;
	unsigned short sLen;
	unsigned short sMaxLen;

	~BSStringT()
	{
		CharT* accountId = pString;
		if (accountId != nullptr)
		{
			if (DAT_1438cce00 != 2)
				FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
			FUN_141b0f2e0(DAT_1438cc980, accountId, false);
			pString = nullptr;
		}
	}
};

// src: PDB 1.10.155
template <int N>
struct BSStaticStringT : BSStringT<char, N, FixedLengthMemoryManagementPol>
{
};

namespace BSPlatform
{
	// src: PDB 1.10.155
	class BSBizIntEventManager
	{
	public:
		enum TrackedMenuType : int { };

		BSStaticStringT<40> sSessionUuid;
		BSStaticStringT<40> sPersistentUuid;
		BSStringT<char, -1, DynamicMemoryManagementPol> sAccountId;
		TrackedMenuType eMenuTypeOn;
		bool bDidInitialDauEvent;

		~BSBizIntEventManager();
	};

	// src: PC_PDB_2019 0x142579910
	BSBizIntEventManager::~BSBizIntEventManager() {}
}
}   // namespace f4m_142579910

// @f4 0x1425799b0
namespace f4m_1425799b0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void FUN_1425799b0(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1425799b0

// @f4 0x1425799c0
namespace f4m_1425799c0 {
void FUN_1425799e0();
void FUN_1429372a8(void*, int, int, void (*)());

void FUN_1425799c0(void* apArg1)
{
    FUN_1429372a8(apArg1, 0x230, 0x14, FUN_1425799e0);
}
}   // namespace f4m_1425799c0

// @f4 0x1425799e0
namespace f4m_1425799e0 {
struct Obj {
    char m_pad_0x0[0x228];
    unsigned char m_value;
};

void FUN_1425799e0(Obj* self) { if (self->m_value) self->m_value = 0; }
}   // namespace f4m_1425799e0

// @f4 0x142579a00
namespace f4m_142579a00 {
struct FUN_142579a00;
void FUN_14257a1c0(FUN_142579a00* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct FUN_142579a00
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	FUN_142579a00();
};

FUN_142579a00::FUN_142579a00() :
	bFlag(false)
{
	FUN_14257a1c0(this);
}
}   // namespace f4m_142579a00

// @f4 0x142579a30
namespace f4m_142579a30 {
struct Str_142579a30 {
    Str_142579a30(Str_142579a30& other);
    void* unknown00;
    size_t length;      // 0x08
    char buffer[1];     // 0x10
};

void FUN_14257a330(Str_142579a30* dest, char* source, size_t length);

Str_142579a30::Str_142579a30(Str_142579a30& other)
{
    length = 0;
    buffer[0] = 0;
    FUN_14257a330(this, other.buffer, other.length);
    other.length = 0;
    other.buffer[0] = 0;
}
}   // namespace f4m_142579a30

// @f4 0x142579a80
namespace f4m_142579a80 {
struct FUN_142579a80;
void FUN_14257a560(FUN_142579a80* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct FUN_142579a80
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	FUN_142579a80();
};

FUN_142579a80::FUN_142579a80() :
	bFlag(false)
{
	FUN_14257a560(this);
}
}   // namespace f4m_142579a80

// @f4 0x142579ab0
namespace f4m_142579ab0 {
struct FUN_142579ab0;
void FUN_14257a1c0(FUN_142579ab0* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct FUN_142579ab0
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	FUN_142579ab0();
};

FUN_142579ab0::FUN_142579ab0() :
	bFlag(false)
{
	FUN_14257a1c0(this);
}
}   // namespace f4m_142579ab0

// @f4 0x142579ae0
namespace f4m_142579ae0 {
// FixedString move assignment operator // src: PDB 1.10.155
struct FixedString {
    char        pad[8];       // offset 0
    int64_t     m_length;     // offset 8
    char        m_buffer[257];// offset 0x10
};

// Append member function // src: PDB 1.10.155
void __fastcall FUN_14257a330(FixedString* self, const char* src, int64_t length);

FixedString* __fastcall FUN_142579ae0(FixedString* self, FixedString* other)
{
    self->m_length = 0;
    self->m_buffer[0] = 0;
    FUN_14257a330(self, other->m_buffer, other->m_length);
    other->m_length = 0;
    other->m_buffer[0] = 0;
    return self;
}
}   // namespace f4m_142579ae0

// @f4 0x142579b30
namespace f4m_142579b30 {
struct FUN_142579b30;
void FUN_14257a560(FUN_142579b30* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct FUN_142579b30
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	FUN_142579b30();
};

FUN_142579b30::FUN_142579b30() :
	bFlag(false)
{
	FUN_14257a560(this);
}
}   // namespace f4m_142579b30

// @f4 0x142579b60
namespace f4m_142579b60 {
namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};

template <class C, int N, int A, int B, class Alloc> class FixedStringBase;
template <int N, int A, int B, class Alloc> class FixedString;

namespace _detail {
template <class C, int N, int A, int B, class Alloc>
class FixedString {
public:
    FixedString() throw() : m_pad(0), m_size(0) { m_text[0] = 0; }
private:
    void Append(const C* s, size_t n) throw();
    friend class _impl::FixedString<N, A, B, Alloc>;

protected:
    void* m_pad;            // 0x00
    size_t m_size;          // 0x08
    C m_text[N];            // 0x10
};
}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc> {
public:
    FixedString& operator=(FixedString&& other) throw()
    {
        this->m_size = 0;
        this->m_text[0] = 0;
        this->Append(other.m_text, other.m_size);
        other.m_size = 0;
        other.m_text[0] = 0;
        return *this;
    }
};
}

class BNetError {
public:
    int code;
    int pad;
};

class BNetErrorResult {
public:
    BNetErrorResult& operator=(BNetErrorResult&& other);

    BNetError m_error;
    _impl::FixedString<256, 0, 0, _impl::StdAllocator<char> > m_message;
};

// src: PC_PDB_2019 0x142579b60
BNetErrorResult& BNetErrorResult::operator=(BNetErrorResult&& other)
{
    m_error = other.m_error;
    m_message = static_cast<_impl::FixedString<256, 0, 0, _impl::StdAllocator<char> >&&>(other.m_message);
    return *this;
}
}
}   // namespace f4m_142579b60

// @f4 0x142579d40
namespace f4m_142579d40 {
void FUN_142579d80(void* apThis);

void* FUN_142579d40(void* apThis)
{
	FUN_142579d80(apThis);
	return apThis;
}
}   // namespace f4m_142579d40

// @f4 0x142579d60
namespace f4m_142579d60 {
struct TreeNode;

struct TreeIterator
{
    TreeNode* node;

    TreeIterator& FUN_142579d60();
};

TreeIterator& FUN_142579d80(TreeIterator& iterator);

TreeIterator& TreeIterator::FUN_142579d60()
{
    FUN_142579d80(*this);
    return *this;
}
}   // namespace f4m_142579d60

// @f4 0x142579d80
namespace f4m_142579d80 {
// A red-black tree node of a std::map (VS2012 layout).
struct TreeNode_142579d80 {
    TreeNode_142579d80* left;
    TreeNode_142579d80* parent;
    TreeNode_142579d80* right;
    char color;
    char isNil;
};

struct TreeIterator_142579d80 {
    TreeNode_142579d80* ptr;

    TreeIterator_142579d80& operator--();
};

// src: reasoned name (std::_Tree iterator operator--: steps to the in-order predecessor)
TreeIterator_142579d80& TreeIterator_142579d80::operator--()
{
    if (ptr->isNil) {
        ptr = ptr->right;
    } else if (!ptr->left->isNil) {
        TreeNode_142579d80* node = ptr->left;
        while (!node->right->isNil)
            node = node->right;
        ptr = node;
    } else {
        TreeNode_142579d80* node;
        while (!(node = ptr->parent)->isNil && ptr == node->left)
            ptr = node;
        if (!ptr->isNil)
            ptr = node;
    }
    return *this;
}
}   // namespace f4m_142579d80

// @f4 0x142579e00
namespace f4m_142579e00 {
class BGSProcedureRange
{
public:
    virtual ~BGSProcedureRange();
};

class BGSProcedureRangeCreator
{
public:
    void FUN_142579e00(BGSProcedureRange* procedure);
};

void BGSProcedureRangeCreator::FUN_142579e00(BGSProcedureRange* procedure)
{
    delete procedure;
}
}   // namespace f4m_142579e00

// @f4 0x142579e20
namespace f4m_142579e20 {
// Comparator: true when the first 64-bit key is below the second (unsigned). The first argument is not read.
bool FUN_142579e20(void* a_unused, const unsigned __int64& a_left, const unsigned __int64& a_right)
{
	return a_left < a_right;
}
}   // namespace f4m_142579e20

// @f4 0x142579e30
namespace f4m_142579e30 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_143038348[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink142579e30 {
    const void* const* vftable;

    EventSink142579e30* FUN_142579e30(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink142579e30* EventSink142579e30::FUN_142579e30(uint32_t flags)
{
    vftable = DAT_143038348;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142579e30

// @f4 0x142579e80
namespace f4m_142579e80 {
extern char DAT_143038348;                 // ??_7BaseCallback@bnet@@6B@
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls142579e80 {
public:
    void* vtbl;             // +0x00

    Cls142579e80* FUN_142579e80(uint32_t flags);
};

Cls142579e80* Cls142579e80::FUN_142579e80(uint32_t flags)
{
    vtbl = &DAT_143038348;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_142579e80

// @f4 0x142579ed0
namespace f4m_142579ed0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143038348[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142579ed0(void** self, uint32_t flags) {
    *self = DAT_143038348;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142579ed0

// @f4 0x142579f20
namespace f4m_142579f20 {
struct CallbackOwner;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1425b27b0(CallbackOwner* object);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

CallbackOwner* FUN_142579f20(CallbackOwner* object, unsigned flags)
{
    FUN_1425b27b0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_142579f20

// @f4 0x142579f80
namespace f4m_142579f80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142572100(void*, int);

void* FUN_142579f80(void* apArg1, int apArg2)
{
    FUN_142572100(apArg1, apArg2);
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
}   // namespace f4m_142579f80

// @f4 0x142579fe0
namespace f4m_142579fe0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct StorageOwner
{
    void FUN_1425da0a0();
};

StorageOwner* FUN_142579fe0(StorageOwner* object, uint32_t deletionFlags)
{
    object->FUN_1425da0a0();
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_142579fe0
