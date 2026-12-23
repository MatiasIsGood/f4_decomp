// src/f4staging/f4blk_140540000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14054a010
namespace f4m_14054a010 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct Item_14054a010 { uint64_t pad00; void* str; uint64_t pad10; ~Item_14054a010() { FUN_141b41e60(&str); } };
struct Page_14054a010 { Item_14054a010 items[32]; Page_14054a010* next; };
struct ChunkQueue_14054a010 {
    uint64_t unk00; Page_14054a010* head; Page_14054a010** tailNext; Page_14054a010* tail;
    Page_14054a010* freeList; Item_14054a010* headPtr; Item_14054a010* curItem; uint32_t count;
    void PopFrontPage(Page_14054a010* cur, Page_14054a010* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        FUN_141b138c0(this, cur); head = next;
    }
    ~ChunkQueue_14054a010();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_14054a010::~ChunkQueue_14054a010() {
    while (count != 0) { curItem->~Item_14054a010(); Page_14054a010* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page_14054a010* next = freeList->next; FUN_141b138c0(this, freeList); freeList = next; }
    FUN_141b13890(this);
}
}   // namespace f4m_14054a010

// @f4 0x14054a150
namespace f4m_14054a150 {
struct ResourceKey;
struct ResourceValue;
struct ResourceEntry
{
    ResourceKey* key;
    ResourceValue* value;
    void* occupancy;

    void Clear()
    {
        if (occupancy)
        {
            ResourceValue* storedValue = value;
            ResourceKey* storedKey = key;
            FUN_14054f720(storedKey, storedValue);
            occupancy = 0;
        }
    }

    static void FUN_14054f720(ResourceKey* const& key, ResourceValue* const& value);
};

struct ResourceTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t available;
    uint32_t nextFree;
    void* sentinel;
    void* allocator;
    ResourceEntry* entries;

    void ResetCounters()
    {
        capacity = 0;
        available = 0;
        nextFree = 0;
    }
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

void FUN_14054a150(ResourceTable* table)
{
    ResourceEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        if (remaining)
        {
            do
            {
                --remaining;
                entry->Clear();
                ++entry;
            }
            while (remaining);
        }

        ResourceEntry* storage = table->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, storage, false);
        table->capacity = 0;
        table->available = 0;
        table->entries = 0;
        table->nextFree = 0;
    }
    else
    {
        table->ResetCounters();
    }
}
}   // namespace f4m_14054a150

// @f4 0x14054a210
namespace f4m_14054a210 {
extern "C" void FUN_14054f730(void* a, void* b);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool a);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14054a210 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

struct Elem_14054a210 {
    uint8_t unk00[8];
    void* unk08;
};

extern "C" void FUN_14054a210(Cls_14054a210* self)
{
    void* rbx = self->unk20;
    if (rbx != nullptr) {
        uint32_t edi = self->unk04;
        if (edi != 0) {
            do {
                --edi;
                Elem_14054a210* elem = static_cast<Elem_14054a210*>(rbx);
                if (elem->unk08 != nullptr) {
                    FUN_14054f730(elem, elem);
                    elem->unk08 = nullptr;
                    FUN_141b41e60(elem);
                }
                rbx = reinterpret_cast<uint8_t*>(rbx) + 0x10;
            } while (edi != 0);
        }
        void* blk = self->unk20;
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, blk, false);
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 4) = 0;
        self->unk20 = nullptr;
        self->unk0c = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 4) = 0;
    self->unk0c = 0;
}
}   // namespace f4m_14054a210

// @f4 0x14054a460
namespace f4m_14054a460 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void FUN_14054afd0(RefCountedBlock* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void FUN_14054a460(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    FUN_14054afd0(object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
}   // namespace f4m_14054a460

// @f4 0x14054a4c0
namespace f4m_14054a4c0 {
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
    void FUN_14054a4c0();
};

void ObjectStub::FUN_14054a4c0()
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
}   // namespace f4m_14054a4c0

// @f4 0x14054a510
namespace f4m_14054a510 {
struct ScriptCallable
{
    virtual void Copy();
    virtual void Move();
    virtual void Invoke();
    virtual const void* TargetType() const;
    virtual void Destroy(bool deallocate);
};

struct ScriptVisitor
{
    void* inlineStorage[3];
    ScriptCallable* callable;

    void Reset()
    {
        if (callable)
        {
            callable->Destroy(callable != reinterpret_cast<ScriptCallable*>(inlineStorage));
            callable = nullptr;
        }
    }

    ~ScriptVisitor()
    {
        Reset();
    }
};

void FUN_14054a510(ScriptVisitor& visitor)
{
    visitor.Reset();
    visitor.~ScriptVisitor();
}
}   // namespace f4m_14054a510

// @f4 0x14054a560
namespace f4m_14054a560 {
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
    void FUN_14054a560();
};

void ObjectStub::FUN_14054a560()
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
}   // namespace f4m_14054a560

// @f4 0x14054a6f0
namespace f4m_14054a6f0 {
extern "C" {
    void FUN_141b6d030(void* param);
}

struct RefCounted {
    void* vtable;
    int32_t refCount;
    uint32_t pad;
};

struct RefCountedVTable {
    void* unk_0;
    void (*Release)(RefCounted* self);
};

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    RefCounted* refCounted;
};

void FUN_14054a6f0(TargetObject* self) {
    RefCounted* rc = self->refCounted;
    if (rc != nullptr) {
        if (_InterlockedDecrement((long*)&rc->refCount) == 0) {
            RefCountedVTable* vtable = *(RefCountedVTable**)rc;
            vtable->Release(rc);
        }
    }
    FUN_141b6d030(self);
}
}   // namespace f4m_14054a6f0

// @f4 0x14054a7a0
namespace f4m_14054a7a0 {
extern "C" long _InterlockedDecrement(long* value);

struct BSFixedString
{
    ~BSFixedString();
};

struct RefCounted
{
    virtual void unknown000(int value);
    long refCount;
};

struct Object
{
    RefCounted* refCounted;
    BSFixedString fixedString;
};

void FUN_14054a7a0(Object* object)
{
    object->fixedString.~BSFixedString();
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL && _InterlockedDecrement(&refCounted->refCount) == 0)
        refCounted->unknown000(1);
}
}   // namespace f4m_14054a7a0

// @f4 0x14054a7e0
namespace f4m_14054a7e0 {
extern "C" long _InterlockedDecrement(long* value);

struct BSFixedString
{
    ~BSFixedString();
};

struct RefCounted
{
    virtual void unknown000(int value);
    long refCount;
};

struct Object
{
    RefCounted* refCounted;
    BSFixedString fixedString;
};

void FUN_14054a7e0(Object* object)
{
    object->fixedString.~BSFixedString();
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL && _InterlockedDecrement(&refCounted->refCount) == 0)
        refCounted->unknown000(1);
}
}   // namespace f4m_14054a7e0

// @f4 0x14054a870
namespace f4m_14054a870 {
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
void FUN_14054a870(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14054a870

// @f4 0x14054a8a0
namespace f4m_14054a8a0 {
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
void FUN_14054a8a0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14054a8a0

// @f4 0x14054a8d0
namespace f4m_14054a8d0 {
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
void FUN_14054a8d0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14054a8d0

// @f4 0x14054a900
namespace f4m_14054a900 {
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
void FUN_14054a900(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14054a900

// @f4 0x14054a930
namespace f4m_14054a930 {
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
void FUN_14054a930(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14054a930

// @f4 0x14054aab0
namespace f4m_14054aab0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void* DAT_142ca23c8;
extern "C" void* DAT_142c972f8;

struct FUN_14054aab0_RefCounted {
    void** vtable;
    volatile long refCount;
};

struct FUN_14054aab0_Struct {
    void* vtable;
    FUN_14054aab0_RefCounted* unk08;
    uint64_t unk10;
};

extern "C" void FUN_14054aab0(FUN_14054aab0_Struct* self)
{
    self->vtable = &DAT_142ca23c8;
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_14054aab0_RefCounted* ref = self->unk08;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            typedef void (*ReleaseFunc)(FUN_14054aab0_RefCounted*, int);
            ReleaseFunc func = reinterpret_cast<ReleaseFunc>(ref->vtable[0]);
            func(ref, 1);
        }
    }
    self->vtable = &DAT_142c972f8;
}
}   // namespace f4m_14054aab0

// @f4 0x14054ab00
namespace f4m_14054ab00 {
extern "C" {
    void FUN_140554600(void* self);
    void* DAT_142c175e8[];
}

extern "C" {
    void* DAT_142c9c088[];
}

void FUN_14054ab00(void* self) {
    *(void**)self = DAT_142c9c088;
    FUN_140554600(self);
    void (*ctor)(void*) = (void (*)(void*))DAT_142c175e8[0];
    ctor(self);
}
}   // namespace f4m_14054ab00

// @f4 0x14054ab30
namespace f4m_14054ab30 {
extern "C" void FUN_140554600(void* self);
extern "C" void* DAT_142c9c7b0;
extern "C" void* DAT_142c9c088;
extern "C" void (*DAT_142c175e8)(void*);
extern "C" void (*DAT_142c17758)(void*);

extern "C" void FUN_14054ab30(void* self)
{
    uint8_t* rdi = static_cast<uint8_t*>(self);
    uint8_t* rcx = rdi - 0x80;
    void* rax = *reinterpret_cast<void**>(rdi - 0x98);
    int32_t off = *reinterpret_cast<int32_t*>(static_cast<uint8_t*>(rax) + 4);
    *reinterpret_cast<void**>(rcx + off - 0x18) = &DAT_142c9c7b0;
    void* rax2 = *reinterpret_cast<void**>(rcx - 0x18);
    int32_t off2 = *reinterpret_cast<int32_t*>(static_cast<uint8_t*>(rax2) + 4);
    *reinterpret_cast<int32_t*>(rcx + off2 - 0x1c) = off2 - 0x98;
    *reinterpret_cast<void**>(rcx) = &DAT_142c9c088;
    FUN_140554600(rcx);
    DAT_142c175e8(rdi - 0x80);
    DAT_142c17758(rdi - 0x78);
}
}   // namespace f4m_14054ab30

// @f4 0x14054aba0
namespace f4m_14054aba0 {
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
    void FUN_14054aba0();
};

void ObjectStub::FUN_14054aba0()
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
}   // namespace f4m_14054aba0

// @f4 0x14054abf0
namespace f4m_14054abf0 {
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
    void FUN_14054abf0();
};

void ObjectStub::FUN_14054abf0()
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
}   // namespace f4m_14054abf0

// @f4 0x14054ac40
namespace f4m_14054ac40 {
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
    void FUN_14054ac40();
};

void ObjectStub::FUN_14054ac40()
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
}   // namespace f4m_14054ac40

// @f4 0x14054ac90
namespace f4m_14054ac90 {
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
    void ReleaseStored();
};

void ObjectStub::ReleaseStored()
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
}   // namespace f4m_14054ac90

// @f4 0x14054ace0
namespace f4m_14054ace0 {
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
    void FUN_14054ace0();
};

void ObjectStub::FUN_14054ace0()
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
}   // namespace f4m_14054ace0

// @f4 0x14054ad80
namespace f4m_14054ad80 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	void** pVtable;
	char pad08[0x6f8];
	NiRefObject* p700;
};
extern void* DAT_142c9bf88[];
void FUN_14054f690(Object* apThis);
void FUN_141bb91c0(Object* apThis);

void FUN_14054ad80(Object* apThis)
{
	apThis->pVtable = DAT_142c9bf88;
	FUN_14054f690(apThis);
	if (NiRefObject* p700 = apThis->p700)
	{
		if (_InterlockedDecrement(&p700->m_uiRefCount) == 0)
			p700->DeleteThis();
	}
	FUN_141bb91c0(apThis);
}
}   // namespace f4m_14054ad80

// @f4 0x14054aeb0
namespace f4m_14054aeb0 {
struct OutputFile
{
    uint32_t status;
    void* handle;
};

struct OutputInfoStream
{
    const void* dispatch;
    size_t position;
    char buffer[512];
    OutputFile file;
    uint32_t pendingBytes;

    void FUN_14054aeb0();
};

extern const void* const DAT_142c9c448[];
uint32_t FUN_141b47920(OutputFile* file, const void* data, size_t size, size_t& written);
void FUN_141b46fa0(OutputFile* file);
void FUN_141b3f1a0(OutputInfoStream* stream);

void OutputInfoStream::FUN_14054aeb0()
{
    dispatch = DAT_142c9c448;
    if (pendingBytes)
    {
        size_t written = 0;
        const uint32_t result = FUN_141b47920(&file, buffer, pendingBytes, written);
        const uint32_t fileMode = 0x80000000;
        file.status = (file.status & fileMode) | result;
        pendingBytes = 0;
    }

    FUN_141b46fa0(&file);
    FUN_141b3f1a0(this);
}
}   // namespace f4m_14054aeb0

// @f4 0x14054af30
namespace f4m_14054af30 {
// src: PC_PDB_2019 0x14054af30 IAliasFunctor::~IAliasFunctor
extern uint8_t DAT_142c51f78[];

struct Ref
{
    void** vtbl;            // 0
    volatile long refCount; // 8
};
struct FnImpl
{
    void** vtbl;
};
struct FuncHolder
{
    uint8_t buf[0x18];   // 0x08
    FnImpl* impl;        // 0x20
};
struct Functor
{
    void** vptr;         // 0x00
    FuncHolder fn;       // 0x08
    Ref* ref;            // 0x28
    ~Functor();
};

Functor::~Functor()
{
    Ref* r = ref;
    if (r && _InterlockedDecrement(&r->refCount) == 0)
        ((void(*)(Ref*, int))r->vtbl[0])(r, 1);
    FuncHolder* f = &fn;
    FnImpl* p = f->impl;
    void** v = p ? p->vtbl : nullptr;
    if (p)
    {
        bool heap = (p != (FnImpl*)f);
        ((void(*)(FnImpl*, bool))v[4])(p, heap);
        f->impl = nullptr;
    }
    p = f->impl;
    if (p)
    {
        void** v2 = p->vtbl;
        bool heap = (p != (FnImpl*)f);
        ((void(*)(FnImpl*, bool))v2[4])(p, heap);
        f->impl = nullptr;
    }
    vptr = (void**)DAT_142c51f78;
}
}   // namespace f4m_14054af30
