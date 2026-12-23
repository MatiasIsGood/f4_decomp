// src/f4staging/f4blk_141710000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x141714040
namespace f4m_141714040 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    uint8_t pad34[0x2c];
    void* m60; // +0x60
    uint8_t pad68[0x18];
    unsigned char m80; // +0x80
    uint8_t pad81[0x5f];
    void* me0; // +0xe0
};

struct Object3
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern int DAT_1438cce00;
extern unsigned char DAT_142dc1e18[];
extern unsigned char DAT_142dc1ed0[];
extern unsigned char DAT_1438cc980[];
void* FUN_1414a6f20(Object2*, int, void*);
Object2* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*);

void* FUN_141714040(Object* apArg1)
{
    if (apArg1->m8 == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        Object2* result2 = (Object2*)(FUN_141b0efd0(DAT_1438cc980, 0xe8, 0, 0));
        Object2* value5;
        if (result2 != 0)
        {
            FUN_1414a6f20(result2, apArg1->m18, apArg1->m10);
            result2->m0 = DAT_142dc1e18;
            result2->m60 = DAT_142dc1ed0;
            (&result2->me0)[0] = 0;
            result2->m80 = 0;
            value5 = result2;
        }
        else
        {
            value5 = 0;
        }
        if ((void*)value5 != (void*)apArg1->m8)
        {
            Object3* value7 = apArg1->m8;
            if (value5 != 0)
            {
                void* value6 = apArg1->m8;
                _InterlockedIncrement((long*)&value5->m30);
                value7 = (Object3*)value6;
            }
            apArg1->m8 = (Object3*)value5;
            if (value7 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value7->m30);
                if (count0 == 0)
                {
                    value7->vf0(1);
                }
            }
        }
    }
    return &apArg1->m8;
}
}   // namespace f4m_141714040

// @f4 0x141714b20
namespace f4m_141714b20 {
extern "C" void* DAT_142dc2020[];
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void FUN_141b0f2e0(void* mgr, void* ptr, bool zero);
extern "C" void FUN_141ca7d50(void* handles);

// Reference-counted handle block owned by a queued resource collection.
struct HandleBlock_141714b20 {
    virtual void DeleteThis(uint32_t freeMem);
    uint8_t pad08[0x28];
    volatile long refCount;
};

// Queued resource collection (QueuedSubBehaviorHandles of anon b32c14a7): vtable at 0, handle block at 8.
struct QueuedCollection_141714b20 {
    void* vtbl;
    HandleBlock_141714b20* handles;

    void* DeletingDtor(uint32_t flags);
};

static inline void* GetMemMgr_141714b20() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Releases the queued handles, drops the handle block reference and
// optionally frees the collection itself.
// src: reasoned name
void* QueuedCollection_141714b20::DeletingDtor(uint32_t flags)
{
    vtbl = DAT_142dc2020;
    if (handles) {
        FUN_141ca7d50(handles);
    }
    HandleBlock_141714b20* block = handles;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        block->DeleteThis(1);
    }
    if (flags & 1) {
        FUN_141b0f2e0(GetMemMgr_141714b20(), this, false);
    }
    return this;
}
}   // namespace f4m_141714b20

// @f4 0x141714bb0
namespace f4m_141714bb0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141714bb0(Object* apArg1, int apArg2)
{
    apArg1->m10 = 0;
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m30) == 0)
        {
            value->vf0(1);
        }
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
}   // namespace f4m_141714bb0

// @f4 0x141714c30
namespace f4m_141714c30 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);


struct ReferencedResource
{
    virtual void Destroy();
    virtual void* GetClass() const;
    virtual void CalculateStatistics() const;
    virtual void DeleteThis();

    union ReferenceState
    {
        long word;
        struct Counts
        {
            uint16_t references;
            uint16_t allocationSize;
        } counts;
        struct Bits
        {
            unsigned long references : 16;
            unsigned long allocationSize : 16;
        } bits;
    } state;

    void Release()
    {
        ReferenceState before;
        ReferenceState after;
        do
        {
            before.word = state.word;
            after.word = before.word;
            --after.bits.references;
        } while (_InterlockedCompareExchange(&state.word, after.word, before.word) != before.word);
        if (!after.counts.references)
            DeleteThis();
    }
};

struct ResourceOwner;
void FUN_141b41e60(ResourceOwner* owner);

struct ResourceOwner
{
    const void* dispatch;
    ReferencedResource* resource;
    void* data;

    ResourceOwner* FUN_141714c30(uint32_t deletionFlags);
};

ResourceOwner* ResourceOwner::FUN_141714c30(uint32_t deletionFlags)
{
    ReferencedResource* previous = resource;
    data = 0;
    if (previous && previous->state.counts.allocationSize)
        previous->Release();
    FUN_141b41e60(this);

    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141714c30

// @f4 0x141714cd0
namespace f4m_141714cd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141713920(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141714cd0(void* apArg1, int apArg2)
{
    FUN_141713920(apArg1, apArg2);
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
}   // namespace f4m_141714cd0

// @f4 0x141714d30
namespace f4m_141714d30 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141714d30(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 48)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141714d30

// @f4 0x141714da0
namespace f4m_141714da0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x27];
    void* m38; // +0x38
    uint8_t pad40[0x8];
    int m48; // +0x48
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145b03590;
void* FUN_141713670(void*);
void* FUN_141b0f2e0(void*, Object*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*, int);
void* FUN_141b11250(void*);

Object* FUN_141714da0(Object* apArg1, int apArg2)
{
    if (apArg1->m38 != 0)
    {
        FUN_141b111f0(&apArg1->m38, apArg2);
        apArg1->m48 = 0;
    }
    FUN_141b10fc0(&apArg1->m48);
    FUN_141b11250(&apArg1->m38);
    FUN_141713670(&apArg1->m10);
    DAT_145b03590 = 0;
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
}   // namespace f4m_141714da0

// @f4 0x141714e40
namespace f4m_141714e40 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSSubBehaviorGraphSingletonData;

void FUN_141713b50(BSSubBehaviorGraphSingletonData* object);  // BSSubBehaviorGraphSingletonData's destructor

// src: RTTI (slot 0 of BSSubBehaviorGraphSingletonData's vtable, .?AVBSSubBehaviorGraphSingletonData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSSubBehaviorGraphSingletonData* object, unsigned int flags)
{
    FUN_141713b50(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141714e40

// @f4 0x141714ea0
namespace f4m_141714ea0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask;

void FUN_141713c60(BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask* object);  // BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask's destructor

// src: RTTI (slot 0 of BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask's vtable, .?AVBSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask* object, unsigned int flags)
{
    FUN_141713c60(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141714ea0

// @f4 0x141714f00
namespace f4m_141714f00 {
// The refcounted member object with a virtual destructor.
struct Member
{
    virtual ~Member();
    unsigned char pad08[0x28];
    volatile long refCount;   // 0x30
};

// The owning object.
struct Self
{
    unsigned char pad[0xe0];
    Member* member;           // 0xe0
};

extern "C" MemoryManager DAT_1438cc980;
extern "C" int32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(MemoryManager* manager, int32_t* state);
extern "C" void FUN_1414a6fa0(void* self);

// Destroys the object and, when deleting is set, frees its storage.
extern "C" void* FUN_141714f00(Self* self, uint32_t deleting)
{
    Member* member = self->member;
    if (member != 0)
    {
        if (_InterlockedDecrement(&member->refCount) == 0)
            delete member;
    }

    FUN_1414a6fa0(self);

    if ((deleting & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(self, false);
    }
    return self;
}
}   // namespace f4m_141714f00

// @f4 0x141714fc0
namespace f4m_141714fc0 {
// BSTArray<uchar, BSTArrayHeapAllocator>
struct UcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const uint8_t& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t UcharArray::Add(const uint8_t& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(uint8_t));
    if (index != (uint32_t)-1) {
        new (&static_cast<uint8_t*>(data)[index]) uint8_t(item);
    }
    return index;
}
}   // namespace f4m_141714fc0
