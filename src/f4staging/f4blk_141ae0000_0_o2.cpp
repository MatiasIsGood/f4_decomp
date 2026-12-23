// src/f4staging/f4blk_141ae0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141ae0000
namespace f4m_141ae0000 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141add660(void*, void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

int FUN_141ae0000(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        FUN_141add660(apArg3, apArg2, apArg3);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg3, 0);
    }
    return 1;
}
}   // namespace f4m_141ae0000

// @f4 0x141ae0050
namespace f4m_141ae0050 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*, void*);

int FUN_141ae0050(void* apArg1, void* apArg2, void* apArg3)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00, apArg3);
    }
    FUN_141b0f2e0(DAT_1438cc980, apArg3, 0);
    return 1;
}
}   // namespace f4m_141ae0050

// @f4 0x141ae00a0
namespace f4m_141ae00a0 {
// src: reasoned layout: a float at +0xa4
struct Sound_141ae00a0 {
    char unk00[0xa4];
    float volume;  // a4
};

void FUN_141aef530(Sound_141ae00a0* sound, float value);

// src: reasoned; reapplies the +0xa4 value of the sound the argument points to; returns 1. Name unknown.
int FUN_141ae00a0(void* unused, Sound_141ae00a0** sound)
{
    FUN_141aef530(*sound, (*sound)->volume);
    return 1;
}
}   // namespace f4m_141ae00a0

// @f4 0x141ae00f0
namespace f4m_141ae00f0 {
// A reference-counted object; the count is the first word of the block.
// src: reasoned name
struct RefCountedObject
{
    long m_lRefCount;   // 0x00
};

// A holder whose first field points at the destination slot.  src: reasoned name
struct SlotHolder
{
    RefCountedObject** m_ppSlot;   // 0x00
};

// The holder whose first field is the new object.  src: reasoned name
struct SourceHolder
{
    RefCountedObject* m_pValue;    // 0x00
};

// Destroys an object whose count reached zero.  src: reasoned name
extern "C" void FUN_141ae1100(RefCountedObject* object, int flags);

// src: reasoned name — assigns the source object into the destination slot with
// the intrusive reference-count protocol.
bool FUN_141ae00f0(SlotHolder* dst, void* unused, SourceHolder* src)
{
    RefCountedObject** slot = dst->m_ppSlot;
    RefCountedObject* pNew = src->m_pValue;
    RefCountedObject* pOld = *slot;
    if (pNew != pOld)
    {
        if (pNew != NULL)
            _InterlockedIncrement(&pNew->m_lRefCount);
        *slot = pNew;
        if (pOld != NULL)
        {
            if (_InterlockedDecrement(&pOld->m_lRefCount) == 0)
                FUN_141ae1100(pOld, 1);
        }
    }
    return true;
}
}   // namespace f4m_141ae00f0

// @f4 0x141ae0130
namespace f4m_141ae0130 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_141ae0130 {
    volatile long refCount;
};

struct Cls_141ae0130 {
    RefCounted_141ae0130** unk00;
};

extern "C" bool FUN_141ae0130(Cls_141ae0130* self, void* a2, RefCounted_141ae0130** a3)
{
    RefCounted_141ae0130** rdx = self->unk00;
    RefCounted_141ae0130* rax = *a3;
    RefCounted_141ae0130* rbx = *rdx;
    if (rax != rbx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        *rdx = rax;
        if (rbx != nullptr) {
            long old = _InterlockedExchangeAdd(&rbx->refCount, -1);
            if (old - 1 == 0) {
                if (DAT_1438cce00 != 2U) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
            }
        }
    }
    return true;
}
}   // namespace f4m_141ae0130

// @f4 0x141ae01a0
namespace f4m_141ae01a0 {
struct RefCountedObject_141ae01a0 {
    virtual void unk00();
    virtual void Release();

    long refCount;     
};

struct RefHandle_141ae01a0 {
    RefCountedObject_141ae01a0* object;
};

bool FUN_141ae01a0(RefHandle_141ae01a0** handle, void* unused, RefCountedObject_141ae01a0** source)
{
    RefHandle_141ae01a0* holder = *handle;
    RefCountedObject_141ae01a0* incoming = *source;
    RefCountedObject_141ae01a0* current = holder->object;

    if (current != incoming) {
        if (incoming != 0) {
            _InterlockedIncrement(&incoming->refCount);
        }
        holder->object = incoming;
        if (current != 0) {
            if (_InterlockedDecrement(&current->refCount) == 0) {
                current->Release();
            }
        }
    }
    return true;
}
}   // namespace f4m_141ae01a0

// @f4 0x141ae0240
namespace f4m_141ae0240 {
extern "C" void FUN_141aef4f0(void* obj, bool flag);

struct Obj { uint8_t g[0x98]; volatile uint32_t m_uField98; };

int FUN_141ae0240(void* self, void* a2, Obj* a3)
{
    FUN_141aef4f0(a3, true);
    uint32_t v = a3->m_uField98;
    v = (v & ~0x800u) | 0x400u;
    a3->m_uField98 = v;
    return 1;
}
}   // namespace f4m_141ae0240

// @f4 0x141ae0430
namespace f4m_141ae0430 {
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

void* FUN_141ae0430(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141ae0430

// @f4 0x141ae0480
namespace f4m_141ae0480 {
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

void* FUN_141ae0480(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141ae0480

// @f4 0x141ae04d0
namespace f4m_141ae04d0 {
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

void* FUN_141ae04d0(OwnedObject* object, uint32_t flags)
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
}   // namespace f4m_141ae04d0

// @f4 0x141ae0520
namespace f4m_141ae0520 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* FUN_141ae0520(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apObject, 0);
    }
    return apObject;
}
}   // namespace f4m_141ae0520

// @f4 0x141ae0570
namespace f4m_141ae0570 {
// A reference-counted block whose count is the first dword.  src: reasoned name
struct RefCountedBlock {
    volatile long refCount;  // +0x00
};

// The object holding the block and a slot cleared on destruction.
// src: reasoned name
struct RefOwner {
    char pad00[8];              // +0x00
    RefCountedBlock* block;     // +0x08
    void* cleared;              // +0x10
};

// The engine memory manager and its one-time-init state.  src: reasoned name
extern "C" int32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* manager, int32_t* state);

// Releases a block through the manager.  src: symbol
// (?Deallocate@MemoryManager@@QEAAXPEAX_N@Z)
extern "C" void FUN_141b0f2e0(void* manager, void* block, bool aligned);

// Releases the referenced block and frees the owner when requested.
// src: reasoned name
RefOwner* DestroyRefOwner(RefOwner* self, uint32_t flags)
{
    RefCountedBlock* block = self->block;
    self->cleared = NULL;

    if (block != NULL) {
        if (_InterlockedDecrement(&block->refCount) == 0) {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, block, false);
        }
    }

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }

    return self;
}
}   // namespace f4m_141ae0570

// @f4 0x141ae0610
namespace f4m_141ae0610 {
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
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141ae1100(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141ae0610(Object* apArg1, int apArg2)
{
    apArg1->m10 = 0;
    if (apArg1->m8 != 0)
    {
        void* value = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m0) == 0)
        {
            FUN_141ae1100(value, 1);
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
}   // namespace f4m_141ae0610

// @f4 0x141ae0690
namespace f4m_141ae0690 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980[];

void FUN_141b0f450(void* heap, int32_t* initState);
void FUN_141b0f2e0(void* heap, void* block, int32_t zero);

void* FUN_141ae0690(void* self, int flags) {
    void** fields = static_cast<void**>(self);
    long* ref = static_cast<long*>(fields[1]);

    fields[2] = NULL;
    if (ref != NULL && _InterlockedDecrement(ref) == 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, ref, 0);
    }

    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141ae0690

// @f4 0x141ae0730
namespace f4m_141ae0730 {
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

void* FUN_141ae0730(void** self, uint32_t flags) {
    self[2] = nullptr;
    void** ref = static_cast<void**>(self[1]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141ae0730

// @f4 0x141ae07a0
namespace f4m_141ae07a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141adea20(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141ae07a0(void* apArg1, int apArg2)
{
    FUN_141adea20(apArg1, apArg2);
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
}   // namespace f4m_141ae07a0

// @f4 0x141ae0850
namespace f4m_141ae0850 {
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

void* FUN_141ae0850(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141ae0850

// @f4 0x141ae08a0
namespace f4m_141ae08a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* FUN_141ae08a0(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apObject, 0);
    }
    return apObject;
}
}   // namespace f4m_141ae08a0

// @f4 0x141ae08f0
namespace f4m_141ae08f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_141ae08f0(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_141ae08f0

// @f4 0x141ae0950
namespace f4m_141ae0950 {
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
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

Object* FUN_141ae0950(Object* apArg1, int apArg2)
{
    Object2* value = apArg1->m8;
    apArg1->m10 = 0;
    if (value != 0)
    {
        if (_InterlockedDecrement((long*)&value->m0) == 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value, 0);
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
}   // namespace f4m_141ae0950

// @f4 0x141ae09f0
namespace f4m_141ae09f0 {
struct OwnedObject;

struct InnerArray_141ae09f0
{
    uint32_t size;                   
    uint32_t unk04;                  
    void* data;                      
};

struct DataOwner_141ae09f0
{
    uint32_t flags;                  
    uint32_t unk04;                  
    void* data;                      
    InnerArray_141ae09f0 array;      
};

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void FUN_141b11be0(DataOwner_141ae09f0*);
void FUN_141b10fc0(InnerArray_141ae09f0*);
void FUN_141b0f450(uint64_t*,int*);
void FUN_141b0f2e0(uint64_t*,OwnedObject*,int);

DataOwner_141ae09f0* FUN_141ae09f0(DataOwner_141ae09f0* object, uint32_t flags)
{
    void* data = (object->flags & 0x80000000u) ? (void*)&object->data : object->data;
    if (data != nullptr) {
        FUN_141b11be0(object);
        object->array.size = 0;
    }
    FUN_141b10fc0(&object->array);

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450((uint64_t*)(reinterpret_cast<uint8_t*>(&DAT_1438cc980)), &DAT_1438cce00);
        FUN_141b0f2e0((uint64_t*)(reinterpret_cast<uint8_t*>(&DAT_1438cc980)), (OwnedObject*)object, false);
    }

    return object;
}
}   // namespace f4m_141ae09f0

// @f4 0x141ae0a70
namespace f4m_141ae0a70 {
// A queued audio load task; only its vtable slot is touched here.  src: RTTI
struct AudioLoadTask
{
    void* m_pVtable;  // +0x00
};

extern "C" unsigned char DAT_142e09198[];   // ??_7AudioLoadTask@?A0xc58fb183@@6B@
extern "C" volatile long DAT_145b0d21c;     // live task count
extern "C" uint32_t DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[];

extern "C" void FUN_141b0f450(void* heap, uint32_t* state);
extern "C" void FUN_141b0f2e0(void* heap, void* p, bool aFlag);
extern "C" void FUN_141ca7c70(AudioLoadTask* self);

// Scalar deleting destructor: publishes the task's vtable, drops the live-task
// count, runs the teardown and, when flag bit 0 is set, frees the task.
// src: RTTI (??_7AudioLoadTask@@6B@) + reasoned name
AudioLoadTask* AudioLoadTask_Delete(AudioLoadTask* self, uint32_t aFlags)
{
    *(void**)self = DAT_142e09198;
    _InterlockedDecrement(&DAT_145b0d21c);
    FUN_141ca7c70(self);
    if (aFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141ae0a70

// @f4 0x141ae0ae0
namespace f4m_141ae0ae0 {
extern "C" void FUN_141ca7c70(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142e09198;
extern "C" volatile long DAT_145b0d21c;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct AudioLoadTask_141ae0ae0 {
    void* vtable;
};

extern "C" void* FUN_141ae0ae0(AudioLoadTask_141ae0ae0* self, uint32_t flags)
{
    self->vtable = &DAT_142e09198;
    _InterlockedDecrement(&DAT_145b0d21c);
    FUN_141ca7c70(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141ae0ae0

// @f4 0x141ae0b50
namespace f4m_141ae0b50 {
extern "C" void FUN_141ca7c70(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142e09198;
extern "C" volatile long DAT_145b0d21c;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct AudioLoadTask_141ae0ae0 {
    void* vtable;
};

extern "C" void* FUN_141ae0b50(AudioLoadTask_141ae0ae0* self, uint32_t flags)
{
    self->vtable = &DAT_142e09198;
    _InterlockedDecrement(&DAT_145b0d21c);
    FUN_141ca7c70(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141ae0b50

// @f4 0x141ae0bc0
namespace f4m_141ae0bc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141acdbd0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141ae0bc0(void* apArg1, int apArg2)
{
    FUN_141acdbd0(apArg1, apArg2);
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
}   // namespace f4m_141ae0bc0

// @f4 0x141ae0c20
namespace f4m_141ae0c20 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    void* m50; // +0x50
    void* m58; // +0x58
    unsigned char m60; // +0x60
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e09308[];
extern unsigned char DAT_1438cc980[];
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b159c0(void*);

void* FUN_141ae0c20(Object* apArg1, int apArg2)
{
    apArg1->m60 = 1;
    apArg1->m0 = DAT_142e09308;
    CloseHandle(apArg1->m58);
    CloseHandle(apArg1->m50);
    FUN_141b159c0(apArg1);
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
}   // namespace f4m_141ae0c20

// @f4 0x141ae0ca0
namespace f4m_141ae0ca0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141add660(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141ae0ca0(void* apArg1, int apArg2)
{
    FUN_141add660(apArg1, apArg2);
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
}   // namespace f4m_141ae0ca0

// @f4 0x141ae0d00
namespace f4m_141ae0d00 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);
void FUN_141b10fc0(uint32_t* count) throw();

struct InlineArrayStorage
{
    uint32_t capacityAndFlags;
    union
    {
        void* heapEntries;
        void* inlineEntries[3];
    };

    void FUN_141b11be0() throw();

    void* Data()
    {
        return capacityAndFlags & 0x80000000u ? inlineEntries : heapEntries;
    }
};

struct EntryValues
{
    InlineArrayStorage storage;
    uint32_t count;

    __forceinline ~EntryValues() throw()
    {
        if (storage.Data())
        {
            storage.FUN_141b11be0();
            count = 0;
        }
        FUN_141b10fc0(&count);
    }
};

struct TableEntry
{
    uint64_t payload[6];
    EntryValues values;

    TableEntry* FUN_141ae0d00(uint32_t flags);
};

TableEntry* TableEntry::FUN_141ae0d00(uint32_t flags)
{
    values.EntryValues::~EntryValues();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141ae0d00

// @f4 0x141ae0d90
namespace f4m_141ae0d90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSNullImplAudio;

void FUN_141aee3d0(BSNullImplAudio* object);  // BSNullImplAudio's destructor

// src: RTTI (slot 0 of BSNullImplAudio's vtable, .?AVBSNullImplAudio@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSNullImplAudio* object, unsigned int flags)
{
    FUN_141aee3d0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141ae0d90

// @f4 0x141ae0df0
namespace f4m_141ae0df0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141ae0df0(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_141ae0df0

// @f4 0x141ae0e40
namespace f4m_141ae0e40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141ae0e40(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_141ae0e40

// @f4 0x141ae0e90
namespace f4m_141ae0e90 {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141ae5850(void* member);
void FUN_141ad94f0(void* members, void (*destroy)(void*), bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

void* FUN_141ae0e90(ManagedObject* object, uint32_t flags)
{
    FUN_141ad94f0(object->members, FUN_141ae5850, true);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141ae0e90

// @f4 0x141ae0f00
namespace f4m_141ae0f00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141ae0f00(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_141ae0f00

// @f4 0x141ae0f50
namespace f4m_141ae0f50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141adf120(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141ae0f50(void* apArg1, int apArg2)
{
    FUN_141adf120(apArg1, apArg2);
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
}   // namespace f4m_141ae0f50

// @f4 0x141ae0fb0
namespace f4m_141ae0fb0 {
// The scalar deleting destructor of the anonymous-namespace PendingAudioIO record
// (BSAudio/BSAudioManager.cpp): destroys the small array of pending entries, then frees
// the record through the engine's memory manager when bit 0 of the flags is set.

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);
void FUN_141b10fc0(uint32_t* count) throw();

struct PendingEntryStorage
{
    uint32_t capacityAndFlags;
    union
    {
        void* heapEntries;
        void* inlineEntries[4];
    };

    void FUN_141b11be0() throw();

    void* Data()
    {
        return capacityAndFlags & 0x80000000u ? inlineEntries : heapEntries;
    }
};

struct PendingEntries
{
    PendingEntryStorage storage;
    uint32_t count;

    __forceinline ~PendingEntries() throw()
    {
        if (storage.Data())
        {
            storage.FUN_141b11be0();
            count = 0;
        }
        FUN_141b10fc0(&count);
    }
};

struct PendingAudioIORecord
{
    uint64_t header[2];
    PendingEntries entries;

    PendingAudioIORecord* FUN_141ae0fb0(uint32_t flags);
};

// src: PC_PDB_2019 0x141ae0fb0
PendingAudioIORecord* PendingAudioIORecord::FUN_141ae0fb0(uint32_t flags)
{
    entries.PendingEntries::~PendingEntries();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141ae0fb0
