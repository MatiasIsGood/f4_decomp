// src/f4staging/f4blk_142700000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x142708140
namespace f4m_142708140 {
struct ScriptObjectData;

void FUN_142708160(ScriptObjectData* data);

// Initializes the data in place and returns it.
ScriptObjectData* FUN_142708140(ScriptObjectData* data)
{
    FUN_142708160(data);
    return data;
}
}   // namespace f4m_142708140

// @f4 0x142708160
namespace f4m_142708160 {
void FUN_141b10d00(BSTArrayBase* base);
bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSTArray of 8-byte items on the scrap heap.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    ScrapPointerArray* FUN_142708160(uint32_t capacity, uint32_t count);
};

ScrapPointerArray* ScrapPointerArray::FUN_142708160(uint32_t capacity, uint32_t count)
{
    allocator.heap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    FUN_141b10d00(&base);
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    if (FUN_141b10d50(&base, functor, capacity > count ? capacity : count, 8) && count != 0) {
        base.size = count;
    }
    return this;
}
}   // namespace f4m_142708160

// @f4 0x1427081f0
namespace f4m_1427081f0 {
void FUN_141b10d00(uint32_t*);

struct Object {
    uint32_t flags;
};

void* FUN_1427081f0(Object* obj)
{
    obj->flags = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace f4m_1427081f0

// @f4 0x142708220
namespace f4m_142708220 {
extern const char DAT_1438bd5b8[];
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

Entry* FUN_142708220(Entry* entry)
{
    entry->field_10 = DAT_1438bd5b8;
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
}   // namespace f4m_142708220

// @f4 0x142708280
namespace f4m_142708280 {
struct ScratchHeap;
struct MemoryManager;
struct ScatterEntry;

extern ScatterEntry DAT_1438bd5b8;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
ScratchHeap* FUN_141b0e470(MemoryManager* manager);

struct ScratchStorage
{
    ScratchHeap* heap;
    ScatterEntry* entries;

    explicit ScratchStorage(ScratchHeap* scratchHeap) : heap(scratchHeap), entries(0) {}
};

struct ScratchScatterTable
{
    const void* dispatch;
    uint32_t population;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ScatterEntry* chainEnd;
    ScratchStorage storage;

    ScratchScatterTable* FUN_142708280();
};

ScratchScatterTable* ScratchScatterTable::FUN_142708280()
{
    chainEnd = &DAT_1438bd5b8;
    capacity = 0;
    freeCount = 0;
    freeHint = 0;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    storage = ScratchStorage(FUN_141b0e470(&DAT_1438cc980));
    return this;
}
}   // namespace f4m_142708280

// @f4 0x1427082e0
namespace f4m_1427082e0 {
struct ScratchHeap;
struct MemoryManager;
struct ScatterEntry;

extern ScatterEntry DAT_1438bd5b8;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
ScratchHeap* FUN_141b0e470(MemoryManager* manager);

struct ScratchStorage
{
    ScratchHeap* heap;
    ScatterEntry* entries;

    explicit ScratchStorage(ScratchHeap* scratchHeap) : heap(scratchHeap), entries(0) {}
};

struct ScratchScatterTable
{
    uint32_t population;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ScatterEntry* chainEnd;
    ScratchStorage storage;

    ScratchScatterTable* FUN_1427082e0();
};

ScratchScatterTable* ScratchScatterTable::FUN_1427082e0()
{
    chainEnd = &DAT_1438bd5b8;
    capacity = 0;
    freeCount = 0;
    freeHint = 0;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    storage = ScratchStorage(FUN_141b0e470(&DAT_1438cc980));
    return this;
}
}   // namespace f4m_1427082e0

// @f4 0x142708360
namespace f4m_142708360 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_142708360(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_142708360

// @f4 0x1427083a0
namespace f4m_1427083a0 {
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
extern uint8_t DAT_1438bd5b8;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject* FUN_1427083a0(InitObject* self)
{
    self->vtable = &DAT_1438bd5b8;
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
}   // namespace f4m_1427083a0

// @f4 0x142708400
namespace f4m_142708400 {
void FUN_141b10d00(uint32_t*);

struct Object {
    uint32_t flags;
};

void* FUN_142708400(Object* obj)
{
    obj->flags = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace f4m_142708400

// @f4 0x1427084f0
namespace f4m_1427084f0 {
uint64_t FUN_141b41ca0();

uint64_t FUN_1427084f0(uint64_t arg1)
{
    FUN_141b41ca0();
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
    return arg1;
}
}   // namespace f4m_1427084f0

// @f4 0x1427085c0
namespace f4m_1427085c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    uint8_t m10;
    uint8_t m10_hi; // +0x10
    uint8_t pad12[0x2];
    int m14; // +0x14
    uint8_t pad18[0x8];
    void* m20; // +0x20
    void* m28; // +0x28
    int m30; // +0x30
    uint8_t pad34[0x4];
    unsigned char m38; // +0x38
    uint8_t pad39[0x7];
    void* m40; // +0x40
    void* m48; // +0x48
    int m50; // +0x50
    uint8_t pad54[0x4];
    unsigned char m58; // +0x58
    uint8_t pad59[0x7];
    void* m60; // +0x60
    void* m68; // +0x68
    int m70; // +0x70
    uint8_t pad74[0x4];
    unsigned char m78; // +0x78
    uint8_t pad79[0x7];
    void* m80; // +0x80
    void* m88; // +0x88
    int m90; // +0x90
    uint8_t pad94[0x4];
    unsigned char m98; // +0x98
    uint8_t pad99[0x7];
    unsigned char ma0; // +0xa0
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* FUN_141b10d00(void*);
void* FUN_141b41ca0(void*);
void* FUN_141b41d40(void*, void*);
void* FUN_141b41d70(void*, void*);
void* FUN_14278aa00(void*, int);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void* FUN_1427085c0(Object* apArg1)
{
    FUN_141b41ca0(apArg1);
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    FUN_141b41d70(&apArg1->m8, DAT_1458d4170);
    apArg1->m10 = 0x0; apArg1->m10_hi = 0x0;
    (&apArg1->m14)[0] = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    FUN_141b10d00(&apArg1->m38);
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    FUN_141b10d00(&apArg1->m58);
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m70 = 0;
    FUN_141b10d00(&apArg1->m78);
    apArg1->m80 = 0;
    apArg1->m88 = 0;
    apArg1->m90 = 0;
    FUN_141b10d00(&apArg1->m98);
    FUN_14278aa00(&apArg1->ma0, 0);
    return apArg1;
}
}   // namespace f4m_1427085c0

// @f4 0x1427086a0
namespace f4m_1427086a0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1427086a0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1427086a0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1427086a0

// @f4 0x1427086d0
namespace f4m_1427086d0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1427086d0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1427086d0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1427086d0

// @f4 0x142708700
namespace f4m_142708700 {
void FUN_142709080(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_142708700(void* apArg1)
{
    FUN_142709080(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace f4m_142708700

// @f4 0x142708740
namespace f4m_142708740 {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void FUN_142709680(Entry* entry, uint64_t* value);
void FUN_141b14580(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void FUN_142708740(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    FUN_142709680(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        FUN_141b14580(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace f4m_142708740

// @f4 0x142708810
namespace f4m_142708810 {
void FUN_142709080(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_142708810(void* apArg1)
{
    FUN_142709080(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace f4m_142708810

// @f4 0x142708850
namespace f4m_142708850 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// Frees the held block on the engine heap.
void FUN_142708850(void** holder)
{
    void* block = *holder;
    if (block) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(block, false);
    }
}
}   // namespace f4m_142708850

// @f4 0x1427088a0
namespace f4m_1427088a0 {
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
    void FUN_1427088a0();
};

void ObjectStub::FUN_1427088a0()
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
}   // namespace f4m_1427088a0

// @f4 0x142708940
namespace f4m_142708940 {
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
void FUN_142708940(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142708940

// @f4 0x1427089a0
namespace f4m_1427089a0 {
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
    void FUN_1427089a0();
};

void ObjectStub::FUN_1427089a0()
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
}   // namespace f4m_1427089a0

// @f4 0x1427089f0
namespace f4m_1427089f0 {
struct Array
{
    void* pad;
    void* data;
    uint64_t capacity;
    uint32_t size;
};

struct Function
{
    void* m0;
    unsigned char m8[0x18];
    Array arr20;
    Array arr40;
    Array arr60;
    Array arr80;
    unsigned char ma0;
};

void FUN_141b41e60(void* object);
void FUN_141b114b0(void* object);
void FUN_141b10fc0(void* object);
void FUN_14278abd0(void* object);

static inline void ClearArray(Array* arr)
{
    void** p = (void**)arr->data;
    if (p != 0)
    {
        if (arr->size != 0)
        {
            uint64_t count = arr->size;
            do
            {
                FUN_141b41e60(p);
                p = p + 1;
            } while (--count != 0);
        }
        FUN_141b114b0(arr);
        (&arr->size)[0] = 0;
    }
    FUN_141b10fc0(&arr->size);
}

void FUN_1427089f0(Function* a)
{
    FUN_14278abd0((uint8_t*)a + 0xa0);
    ClearArray(&a->arr80);
    ClearArray(&a->arr60);
    ClearArray(&a->arr40);
    ClearArray(&a->arr20);
    FUN_141b41e60((uint8_t*)a + 8);
    FUN_141b41e60(a);
}
}   // namespace f4m_1427089f0

// @f4 0x142708b60
namespace f4m_142708b60 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_142708b60(void* object)
{
    if (object != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
}
}   // namespace f4m_142708b60

// @f4 0x142708c90
namespace f4m_142708c90 {
struct Scratch;

struct Element_142708c90
{
    uint64_t unk00;    
    uint64_t unk08;    
};

struct ArrayLike_142708c90
{
    Element_142708c90* items;    
    uint16_t unk08;              
    uint16_t count;              
};

extern Element_142708c90 DAT_14671e6e8;
extern uint64_t DAT_14671e6f0;
extern uint32_t DAT_14671e6f8;
extern uint8_t DAT_142c074e0;
void FUN_141b41ca0(Scratch*);
void FUN_142936bcc(void* arg);

Element_142708c90* FUN_142708c90(ArrayLike_142708c90* array, uint32_t index)
{
    if (index < array->count)
        return &array->items[index];

    if ((DAT_14671e6f8 & 1) == 0)
    {
        DAT_14671e6f8 |= 1;
        FUN_141b41ca0((Scratch*)&DAT_14671e6e8);
        DAT_14671e6f0 = 0;
        *(uint32_t*)&DAT_14671e6f0 = 0;
        FUN_142936bcc(&DAT_142c074e0);
    }
    return &DAT_14671e6e8;
}
}   // namespace f4m_142708c90

// @f4 0x142708d40
namespace f4m_142708d40 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_14307b5b8[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink142708d40 {
    const void* const* vftable;

    EventSink142708d40* FUN_142708d40(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink142708d40* EventSink142708d40::FUN_142708d40(uint32_t flags)
{
    vftable = DAT_14307b5b8;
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
}   // namespace f4m_142708d40

// @f4 0x142708d90
namespace f4m_142708d90 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14307b5b8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142708d90(void** self, uint32_t flags) {
    *self = DAT_14307b5b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142708d90

// @f4 0x142708de0
namespace f4m_142708de0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c9bd48[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142708de0(void** self, uint32_t flags) {
    *self = DAT_142c9bd48;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142708de0

// @f4 0x142708e30
namespace f4m_142708e30 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143079ac8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142708e30(void** self, uint32_t flags) {
    *self = DAT_143079ac8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142708e30

// @f4 0x142708e80
namespace f4m_142708e80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_142708e80(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (apArg1 != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
        }
    }
    return apArg1;
}
}   // namespace f4m_142708e80

// @f4 0x142708ed0
namespace f4m_142708ed0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

Object* FUN_142708ed0(Object* apArg1, int apArg2)
{
    void* value3 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        void* value2 = apArg1->m0;
        if (DAT_1438cce00 != 2)
        {
            void* value = apArg1->m0;
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            value2 = value;
        }
        FUN_141b0f2e0(DAT_1438cc980, value2, 0);
        value3 = value2;
    }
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
}   // namespace f4m_142708ed0

// @f4 0x142708f90
namespace f4m_142708f90 {
// One page of script stack memory: a smart pointer to the page and the number of
// bytes still available in it.  src: PC_PDB_2019 0x142708f90
struct MemoryPageData {
    void* pPage;
    uint32_t uiAvailableMemoryInBytes;
};

// The array's small-block allocator.  The top bit of the capacity word marks that
// the storage is the inline buffer rather than a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlags;
    uint32_t pad0C;
    union {
        void* heapData;
        uint8_t inlineData[N];
    };
};

// A script stack's array of memory pages: the allocator, then the element count.
struct PageArray : BSTSmallArrayHeapAllocator<48>, BSTArrayBase {
    uint32_t FUN_142708f90(MemoryPageData&& amValue);
};

uint32_t PageArray::FUN_142708f90(MemoryPageData&& amValue) {
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48> > functor(this);
    uint32_t index = AddUninitialized(functor, capacityAndFlags & 0x7FFFFFFFu, sizeof(MemoryPageData));

    MemoryPageData* data = (capacityAndFlags & 0x80000000u)
        ? reinterpret_cast<MemoryPageData*>(inlineData)
        : static_cast<MemoryPageData*>(heapData);
    MemoryPageData* slot = data + index;
    if (slot) {
        void*& rPage = amValue.pPage;
        uint32_t& rAvail = amValue.uiAvailableMemoryInBytes;
        slot->pPage = rPage;
        rPage = nullptr;
        slot->uiAvailableMemoryInBytes = rAvail;
        rAvail = 0;
    }
    return index;
}
}   // namespace f4m_142708f90
