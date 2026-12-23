// src/f4staging/f4blk_142760000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>
#include "BSScrapArray.h"
#include <stdint.h>

// @f4 0x142761020
namespace f4m_142761020 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_fb99de77 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_fb99de77* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_fb99de77* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_fb99de77* CachedErrorMessageImpl_fb99de77::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142761020

// @f4 0x142761090
namespace f4m_142761090 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142761090(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142761090

// @f4 0x1427610e0
namespace f4m_1427610e0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_1426f0960(void*, int);

Object* FUN_1427610e0(Object* apArg1, int apArg2)
{
    void* value5 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        void* value = apArg1->m0;
        FUN_1426f0960(&apArg1->m0->m8, apArg2);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, value, 0);
        value5 = value;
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
}   // namespace f4m_1427610e0

// @f4 0x142761180
namespace f4m_142761180 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void*, int*);
void FUN_141b0f2e0(void*, void*, bool);
int FUN_1426ed210(void* object);
void FUN_1426ebfa0(void* object);

struct Holder_142761180
{
    uint64_t value;      
};

Holder_142761180* FUN_142761180(Holder_142761180* holder, int flags)
{
    holder->value &= ~(uint64_t)1;
    void* object = (void*)holder->value;
    int flagBits = flags;
    Holder_142761180* self = holder;

    if (object != 0)
    {
        if (FUN_1426ed210(object) == 0)
        {
            FUN_1426ebfa0(object);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, object, 0);
        }
    }

    if (flagBits & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_142761180

// @f4 0x142761230
namespace f4m_142761230 {
extern "C" int FUN_1426ed210(void* self);
extern "C" void FUN_1426ebfa0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_1412e9d00 {
    void* ptr;
};

extern "C" Cls_1412e9d00* FUN_142761230(Cls_1412e9d00* self, uint32_t flags)
{
    void* p = self->ptr;
    if (p != nullptr) {
        if (FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_142761230

// @f4 0x1427612e0
namespace f4m_1427612e0 {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_142767c00(void* member);
void FUN_142753550(void* members, void (*destroy)(void*), bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

void* FUN_1427612e0(ManagedObject* object, uint32_t flags)
{
    FUN_142753550(object->members, FUN_142767c00, true);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1427612e0

// @f4 0x142761350
namespace f4m_142761350 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14275c820(void*, int);

void* FUN_142761350(void* apArg1, int apArg2)
{
    FUN_14275c820(apArg1, apArg2);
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
}   // namespace f4m_142761350

// @f4 0x1427613b0
namespace f4m_1427613b0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14307d548[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1427613b0(void** self, uint32_t flags) {
    *self = DAT_14307d548;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1427613b0

// @f4 0x142761400
namespace f4m_142761400 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14307d578[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142761400(void** self, uint32_t flags) {
    *self = DAT_14307d578;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142761400

// @f4 0x142761450
namespace f4m_142761450 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1426f0960(void*, int);

void* FUN_142761450(void* apArg1, int apArg2)
{
    FUN_1426f0960((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_142761450

// @f4 0x1427614b0
namespace f4m_1427614b0 {
extern "C" int FUN_1426ed210(void* self);
extern "C" void FUN_1426ebfa0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_1412e9d00 {
    void* ptr;
};

extern "C" Cls_1412e9d00* FUN_1427614b0(Cls_1412e9d00* self, uint32_t flags)
{
    void* p = self->ptr;
    if (p != nullptr) {
        if (FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1427614b0

// @f4 0x142761560
namespace f4m_142761560 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14275cad0(void*, int);

void* FUN_142761560(void* apArg1, int apArg2)
{
    FUN_14275cad0(apArg1, apArg2);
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
}   // namespace f4m_142761560

// @f4 0x1427615c0
namespace f4m_1427615c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14275cb80(void*, int);

void* FUN_1427615c0(void* apArg1, int apArg2)
{
    FUN_14275cb80(apArg1, apArg2);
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
}   // namespace f4m_1427615c0

// @f4 0x142761620
namespace f4m_142761620 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14275cc00(void*, int);

void* FUN_142761620(void* apArg1, int apArg2)
{
    FUN_14275cc00(apArg1, apArg2);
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
}   // namespace f4m_142761620

// @f4 0x142761680
namespace f4m_142761680 {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1413033a0(void* member);
void FUN_1412f9a60(void* members, void (*destroy)(void*), bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

void* FUN_142761680(ManagedObject* object, uint32_t flags)
{
    FUN_1412f9a60(object->members, FUN_1413033a0, true);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_142761680

// @f4 0x1427616f0
namespace f4m_1427616f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142731200(void*, int);

void* FUN_1427616f0(void* apArg1, int apArg2)
{
    FUN_142731200(apArg1, apArg2);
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
}   // namespace f4m_1427616f0

// @f4 0x142761790
namespace f4m_142761790 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> HeapAllocatorFunctor;

// The engine's heap-backed array of pointers.  src: reasoned name
class EntryArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;    // 0x10
};

uint32_t FUN_142761790(EntryArray* array, void* const& entry)
{
    const uint32_t available = array->capacity;
    HeapAllocatorFunctor allocator(array);
    uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != UINT32_MAX)
    {
        void** slot = static_cast<void**>(array->data) + index;
        if (slot)
            *slot = entry;
    }
    return index;
}
}   // namespace f4m_142761790

// @f4 0x1427617f0
namespace f4m_1427617f0 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_1427617f0(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_1427617f0

// @f4 0x142761850
namespace f4m_142761850 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_142761850(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::FUN_142761850(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_142761850

// @f4 0x1427618b0
namespace f4m_1427618b0 {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_8;
struct Type4_10;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	Type3_8* p8;
	Type4_10* p10;
};

struct Elem2_0
{
	unsigned int u0;
	char pad04[0x4];
	Type3_8* p8;
	Type4_10* p10;
};

struct Type3_8
{
	volatile long u0;
};

struct Type4_10
{
	char pad00[0x8];
	volatile long u8;
};



unsigned int FUN_1427618b0(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x18);
	unsigned int v1 = (unsigned int)r0;
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)(v1)];
	if (v2)
	{
	v2->u0 = apArg1->u0;
	v2->p8 = apArg1->p8;
	Type3_8* v3 = (Type3_8*)apArg1->p8;
	if (v3)
	{
	_InterlockedIncrement(&v3->u0);
	}
	v2->p10 = apArg1->p10;
	Type4_10* v4 = (Type4_10*)apArg1->p10;
	if (v4)
	{
	_InterlockedIncrement(&v4->u8);
	}
	}
	return v1;
}
}   // namespace f4m_1427618b0

// @f4 0x142761940
namespace f4m_142761940 {
struct SharedName {
    volatile long refCount;
};

struct SharedObject {
    uint64_t unk00;
    volatile long refCount;
};

struct NamePointer {
    __forceinline NamePointer(const NamePointer& other) : name(other.name) {
        if (other.name) {
            _InterlockedIncrement(&other.name->refCount);
        }
    }

    SharedName* name;
};

struct ObjectPointer {
    __forceinline ObjectPointer(const ObjectPointer& other) : object(other.object) {
        if (other.object) {
            _InterlockedIncrement(&other.object->refCount);
        }
    }

    SharedObject* object;
};

struct Binding {
    __forceinline Binding(const Binding& other) : id(other.id), name(other.name), object(other.object) {}

    uint32_t id;
    uint32_t pad04;
    NamePointer name;
    ObjectPointer object;
};

struct BindingArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_142761940(const Binding& value);
};

// Appends value; returns its index (or -1).
uint32_t BindingArray::FUN_142761940(const Binding& value) {
    uint32_t cap = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, cap, sizeof(Binding));
    if (index != 0xffffffff) {
        new (&static_cast<Binding*>(data)[index]) Binding(value);
    }
    return index;
}
}   // namespace f4m_142761940

// @f4 0x1427619d0
namespace f4m_1427619d0 {
struct Object;
struct Arg1;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
};

struct Elem2_0
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
};

void FUN_1426ed160(unsigned __int64);

unsigned int FUN_1427619d0(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	Elem2_0* v1 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	unsigned int v2 = (unsigned int)r0;
	if (v1)
	{
	v1->u0 = apArg1->u0;
	unsigned __int64 v3 = apArg1->u0;
	if (v3)
	{
	FUN_1426ed160(v3);
	}
	v1->u8 = apArg1->u8;
	}
	return v2;
}
}   // namespace f4m_1427619d0

// @f4 0x142761a50
namespace f4m_142761a50 {
struct Object;
struct Arg1;
struct Elem2_8;
struct Type3_0;
struct Type4_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	Type3_0* p0;
	Type4_8* p8;
};

struct Elem2_8
{
	Type3_0* p0;
	Type4_8* p8;
};

struct Type3_0
{
	volatile long u0;
};

struct Type4_8
{
	char pad00[0x8];
	volatile long u8;
};



unsigned int FUN_142761a50(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 0x10);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_8* v2 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->p0 = apArg1->p0;
	Type3_0* v3 = (Type3_0*)apArg1->p0;
	if (v3)
	{
	_InterlockedIncrement(&v3->u0);
	}
	v2->p8 = apArg1->p8;
	Type4_8* v4 = (Type4_8*)apArg1->p8;
	if (v4)
	{
	_InterlockedIncrement(&v4->u8);
	}
	}
	}
	return v1;
}
}   // namespace f4m_142761a50

// @f4 0x142761ae0
namespace f4m_142761ae0 {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_0;
struct Type4_8;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	Type3_0* p0;
	Type4_8* p8;
};

struct Elem2_0
{
	Type3_0* p0;
	Type4_8* p8;
};

struct Type3_0
{
	volatile long u0;
};

struct Type4_8
{
	char pad00[0x8];
	volatile long u8;
};



unsigned int FUN_142761ae0(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	Elem2_0* v1 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	unsigned int v2 = (unsigned int)r0;
	if (v1)
	{
	v1->p0 = apArg1->p0;
	Type3_0* v3 = (Type3_0*)apArg1->p0;
	if (v3)
	{
	_InterlockedIncrement(&v3->u0);
	}
	v1->p8 = apArg1->p8;
	Type4_8* v4 = (Type4_8*)apArg1->p8;
	if (v4)
	{
	_InterlockedIncrement(&v4->u8);
	}
	}
	return v2;
}
}   // namespace f4m_142761ae0

// @f4 0x142761b60
namespace f4m_142761b60 {
struct RefA_142761b60
{
    volatile long refCount;     // 0x00
};

struct RefB_142761b60
{
    char pad00[8];
    volatile long refCount;     // 0x08
};

struct PtrA_142761b60
{
    PtrA_142761b60(const PtrA_142761b60& other) throw() : p(other.p)
    {
        if (other.p)
            _InterlockedIncrement(&other.p->refCount);
    }

    RefA_142761b60* p;
};

struct PtrB_142761b60
{
    PtrB_142761b60(const PtrB_142761b60& other) throw() : p(other.p)
    {
        if (other.p)
            _InterlockedIncrement(&other.p->refCount);
    }

    RefB_142761b60* p;
};

struct Elem_142761b60
{
    PtrA_142761b60 a;       // 0x00
    PtrB_142761b60 b;       // 0x08
};

class ElemArray_142761b60 : public BSTArrayHeapAllocator
{
public:
    uint32_t FUN_142761b60(const Elem_142761b60* value);

    BSTArrayBase base;      // 0x10
    Elem_142761b60* items() { return (Elem_142761b60*)data; }
};

uint32_t ElemArray_142761b60::FUN_142761b60(const Elem_142761b60* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(Elem_142761b60));
    if (index != 0xffffffff)
    {
        Elem_142761b60* item = items() + index;
        new (item) Elem_142761b60(*value);
    }
    return index;
}
}   // namespace f4m_142761b60

// @f4 0x142761bf0
namespace f4m_142761bf0 {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

namespace BSScript {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class Array : public BSIntrusiveRefCounted {
};
}

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount> BSScript_ArrayPtr;

// BSTArray<BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSScript_ArrayPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSScript_ArrayPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t BSScript_ArrayPtrArray::Add(const BSScript_ArrayPtr& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSScript_ArrayPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSScript_ArrayPtr*>(data)[index]) BSScript_ArrayPtr(item);
    }
    return index;
}
}   // namespace f4m_142761bf0

// @f4 0x142761c60
namespace f4m_142761c60 {
struct Counted {
    uint64_t field_00;
    uint32_t refCount;
};

struct CountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_142761c60(CountedArray* array, Counted** value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        Counted** slot = &static_cast<Counted**>(array->allocator.data)[index];
        if (slot) {
            *slot = *value;
            if (*value) {
                _InterlockedIncrement(reinterpret_cast<long*>(&(*value)->refCount));
            }
        }
    }
    return index;
}
}   // namespace f4m_142761c60

// @f4 0x142761cd0
namespace f4m_142761cd0 {
// An object whose first field is an intrusive reference count.
struct RefCounted {
    volatile long refCount;
};

// A reference-counting pointer to a RefCounted object.
struct SmartPointer_142761cd0 {
    SmartPointer_142761cd0(const SmartPointer_142761cd0& other) : ptr(other.ptr)
    {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }

    RefCounted* ptr;
};

// A BSTArray of reference-counting pointers.
struct SmartPointerArray_142761cd0 {
    uint32_t Push(const SmartPointer_142761cd0& item);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a copy of item, taking a reference on the object it points to.  src: reasoned name
uint32_t SmartPointerArray_142761cd0::Push(const SmartPointer_142761cd0& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(SmartPointer_142761cd0));
    if (index != 0xFFFFFFFF) {
        new (static_cast<SmartPointer_142761cd0*>(allocator.data) + index) SmartPointer_142761cd0(item);
    }
    return index;
}
}   // namespace f4m_142761cd0

// @f4 0x142761d40
namespace f4m_142761d40 {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

namespace BSScript {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class Struct : public BSIntrusiveRefCounted {
};
}

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount> BSScript_StructPtr;

// BSTArray<BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSScript_StructPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSScript_StructPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t BSScript_StructPtrArray::Add(const BSScript_StructPtr& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSScript_StructPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSScript_StructPtr*>(data)[index]) BSScript_StructPtr(item);
    }
    return index;
}
}   // namespace f4m_142761d40

// @f4 0x142761db0
namespace f4m_142761db0 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;

extern uint32_t FUN_141b10d80(void*, void*, uint32_t, uint32_t);
extern void FUN_1426f0fb0(void*, void*);

struct Functor_142761db0 {
    void* vftable;
    void* allocator;
};

struct Elem_142761db0 {
    uint64_t m_o0;
    uint64_t m_o8;
};

struct Obj_142761db0 {
    Elem_142761db0* m_o0;
    uint32_t m_o8;
    uint32_t m_oc;
    uint8_t m_o10[1];
};

uint32_t FUN_142761db0(Obj_142761db0* self, void* src) {
    Functor_142761db0 functor;
    functor.vftable = &DAT_142c4a948;
    functor.allocator = self;
    uint32_t idx = FUN_141b10d80(self->m_o10, &functor, self->m_o8, 0x10);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        Elem_142761db0* elem = self->m_o0 + idx;
        if (elem) {
            elem->m_o0 = 0;
            *(uint32_t*)&elem->m_o0 = 0;
            elem->m_o8 = 0;
            FUN_1426f0fb0(elem, src);
        }
    }
    return idx;
}
}   // namespace f4m_142761db0

// @f4 0x142761e40
namespace f4m_142761e40 {
void* FUN_1416fbf60(void*, void*);

int FUN_142761e40(void* apArg1, void* apArg2)
{
    void* result = FUN_1416fbf60(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace f4m_142761e40

// @f4 0x142761e70
namespace f4m_142761e70 {
extern "C" void* FUN_14276a8b0(void* self);

struct Cls_142761e70 {
    uint8_t unk00[0x38];
    uint32_t count38;
};

struct RefCounted_142761e70 {
    volatile long refCount;
};

struct RefCounted8_142761e70 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Src_142761e70 {
    uint32_t v0;
    uint8_t unk_field_1[4];
    RefCounted_142761e70* ptr08;
    RefCounted8_142761e70* ptr10;
};

struct Dst_142761e70 {
    uint32_t v0;
    uint8_t unk_field_2[4];
    RefCounted_142761e70* ptr08;
    RefCounted8_142761e70* ptr10;
};

extern "C" uint32_t FUN_142761e70(Cls_142761e70* self, Src_142761e70* src)
{
    Dst_142761e70* dst = static_cast<Dst_142761e70*>(FUN_14276a8b0(self));
    if (dst != nullptr) {
        dst->v0 = src->v0;
        dst->ptr08 = src->ptr08;
        if (src->ptr08 != nullptr) {
            _InterlockedIncrement(&src->ptr08->refCount);
        }
        dst->ptr10 = src->ptr10;
        if (src->ptr10 != nullptr) {
            _InterlockedIncrement(&src->ptr10->refCount);
        }
    }
    return self->count38 - 1;
}
}   // namespace f4m_142761e70

// @f4 0x142761ed0
namespace f4m_142761ed0 {
struct QueueItem;

struct RingCursor
{
    __declspec(align(128)) volatile long index;
};

struct ConcurrentRing
{
    QueueItem* slots[256];
    uint8_t counterSeparation[128];
    RingCursor consumed;
    RingCursor published;
    RingCursor reserved;
};

extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t milliseconds);

void FUN_142761ed0(ConcurrentRing* queue, QueueItem* item)
{
    long position = queue->reserved.index;
    for (;;)
    {
        const long next = position + 1;
        if (((queue->consumed.index ^ next) & 0xff) == 0)
        {
            Sleep(0);
        }
        else if (_InterlockedCompareExchange(&queue->reserved.index, next, position) == position)
        {
            break;
        }
        position = queue->reserved.index;
    }

    position &= 0xff;
    queue->slots[position] = item;
    long published = queue->published.index;
    uint32_t slot = published & 0xff;
    while (queue->slots[slot] && queue->published.index != queue->reserved.index &&
           _InterlockedCompareExchange(&queue->published.index, published + 1, published) == published)
    {
        published = queue->published.index;
        slot = published & 0xff;
    }
}
}   // namespace f4m_142761ed0

// @f4 0x142761f90
namespace f4m_142761f90 {
struct ScriptNode141761f90
{
    char pad00[0x10];
    ScriptNode141761f90** children;
    char pad18[0x8];
    uint32_t childCount;
};

struct SmartPointer141761f90
{
    ScriptNode141761f90* pPtr;
};

struct BuildReloadListFunctor141761f90;

extern void FUN_142761ff0(BuildReloadListFunctor141761f90* functor, void* script);

struct BuildReloadListFunctor141761f90
{
    void AddNodeAndChildrenToList(const SmartPointer141761f90& apNode);
};

// src: PC_PDB_2019 0x142761f90
void BuildReloadListFunctor141761f90::AddNodeAndChildrenToList(const SmartPointer141761f90& apNode)
{
    const SmartPointer141761f90* nodePtr = &apNode;
    ScriptNode141761f90* node = nodePtr->pPtr;
    if (node != nullptr)
    {
        FUN_142761ff0(this, reinterpret_cast<uint8_t*>(node) + 8);
        for (uint32_t index = 0; index < nodePtr->pPtr->childCount; ++index)
            AddNodeAndChildrenToList(reinterpret_cast<SmartPointer141761f90*>(nodePtr->pPtr->children)[index]);
    }
}
}   // namespace f4m_142761f90

// @f4 0x142761ff0
namespace f4m_142761ff0 {
struct BSFixedString;
void FUN_141b41d70(BSFixedString* string, const BSFixedString* source) throw();

// A pooled, shared string.  src: modding community
struct BSFixedString {
    BSFixedString(const BSFixedString& other) throw() { FUN_141b41d70(this, &other); }

    void* data;
};

// An arena of strings that hands out room for one more.
struct StringArena {
    void* FUN_140036a00() throw();

    void Add(const BSFixedString& string) { new (FUN_140036a00()) BSFixedString(string); }
};

// A node of the tree behind the string map.
struct StringTreeNode {
    bool FUN_142727610(const BSFixedString& key, uint32_t& index) const;
};

// A sorted map from string to string, kept as a tree.
struct StringMap {
    void FUN_142701850(const BSFixedString& key, const BSFixedString& value);

    bool Contains(const BSFixedString& key) const
    {
        uint32_t index;
        return root && root->FUN_142727610(key, index);
    }

    uint64_t unk00;
    uint64_t unk08;
    StringTreeNode* root;
};

// Collects script names, each of them once.  The name is the one an earlier attempt reported; it is not verified.
struct BuildReloadListFunctor {
    void FUN_142761ff0(const BSFixedString& scriptName);

    uint64_t unk00;
    uint64_t unk08;
    StringArena* scriptList;
    StringMap seen;
};

// Adds a script name to the list unless it has been added before.
void BuildReloadListFunctor::FUN_142761ff0(const BSFixedString& scriptName)
{
    if (!seen.Contains(scriptName)) {
        scriptList->Add(scriptName);
        seen.FUN_142701850(scriptName, scriptName);
    }
}
}   // namespace f4m_142761ff0
