// src/f4staging/f4blk_141ca0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <atomic>
#include <xmmintrin.h>
#include <DirectXMath.h>
#include <emmintrin.h>

// @f4 0x141ca8080
namespace f4m_141ca8080 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50;
};

struct Object2
{
    int m0;
    uint8_t pad4[0x4];
    unsigned int m8;
    uint8_t padc[0x2c];
    unsigned char m38;
};

struct Object3
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30;
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
Object2* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);
void FUN_141b10d00(void*);
void FUN_141ca8540(void*, void*);

void FUN_141ca8080(Object* apArg1, Object3* apArg2)
{
    void* tmp;
    if (apArg1->m50 == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        Object2* result2 = (Object2*)(FUN_141b0efd0(DAT_1438cc980, 0 + 0x40, 0, 0));
        Object2* value5;
        if (result2 != 0)
        {
            result2->m0 = 0;
            (&result2->m8)[0] = 0x80000000;
            FUN_141b10d00(&result2->m38);
            value5 = result2;
        }
        else
        {
            value5 = 0;
        }
        apArg1->m50 = (Object4*)value5;
    }
    tmp = apArg2;
    if (apArg2 != 0)
    {
        _InterlockedIncrement((long*)&apArg2->m30);
        FUN_141ca8540(&apArg1->m50->m8, &tmp);
        if (_InterlockedDecrement((long*)&apArg2->m30) == 0)
        {
            apArg2->vf0(1);
        }
    }
}
}   // namespace f4m_141ca8080

// @f4 0x141ca8140
namespace f4m_141ca8140 {
// An object with a 32-bit lock word at +0x58.
struct LockWord_141ca8140
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	volatile long m_lock;  // 58

	long FUN_141ca8140();
};

// Sets the lock word from 0 to 1 atomically; returns the value it held.
long LockWord_141ca8140::FUN_141ca8140()
{
	return _InterlockedCompareExchange(&m_lock, 1, 0);
}
}   // namespace f4m_141ca8140

// @f4 0x141ca8160
namespace f4m_141ca8160 {
struct Counter_141ca8160 {
    volatile long count;  // 00
};

struct Object_141ca8160 {
    char unk00[0x50];
    Counter_141ca8160* counter;  // 50
};

void FUN_141ca7db0(Object_141ca8160* object);

// src: reasoned; counts one more job, then FUN_141ca7db0. Name unknown.
void FUN_141ca8160(Object_141ca8160* object)
{
    _InterlockedIncrement(&object->counter->count);
    FUN_141ca7db0(object);
}
}   // namespace f4m_141ca8160

// @f4 0x141ca8180
namespace f4m_141ca8180 {
struct Counter_141ca8180 {
    unsigned int count;  // 00
};

struct Object_141ca8180 {
    char unk00[0x50];
    Counter_141ca8180* counter;  // 50
};

// src: reasoned; the counter value, or 0 without a counter. Name unknown.
unsigned int FUN_141ca8180(const Object_141ca8180* object)
{
    Counter_141ca8180* counter = object->counter;
    if (counter) {
        return counter->count;
    }
    return 0;
}
}   // namespace f4m_141ca8180

// @f4 0x141ca81a0
namespace f4m_141ca81a0 {
class AddCellGrassTask;

void FUN_141ca81a0(AddCellGrassTask*)
{
}
}   // namespace f4m_141ca81a0

// @f4 0x141ca81b0
namespace f4m_141ca81b0 {
class AddCellGrassTask;

void FUN_141ca81b0(AddCellGrassTask*)
{
}
}   // namespace f4m_141ca81b0

// @f4 0x141ca81c0
namespace f4m_141ca81c0 {
class AddCellGrassTask;

void FUN_141ca81c0(AddCellGrassTask*)
{
}
}   // namespace f4m_141ca81c0

// @f4 0x141ca81d0
namespace f4m_141ca81d0 {
uint64_t FUN_141b41e60(uint64_t);
uint64_t FUN_141ca7c70(uint64_t);

extern unsigned char DAT_142e2e558[];

uint64_t FUN_141ca81d0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x60) - 0x60) = reinterpret_cast<uintptr_t>(DAT_142e2e558);
    FUN_141b41e60((arg1 + 0x60));
    return FUN_141ca7c70(arg1);
}
}   // namespace f4m_141ca81d0

// @f4 0x141ca8220
namespace f4m_141ca8220 {
// QueuedNamedFile, virtual function slot 1.  src: RTTI
class QueuedNamedFile {
public:
    bool GetName(char* aDest, uint32_t aBufferSize);
};

extern "C" const char* FUN_141b41fe0(void* aObj);

bool QueuedNamedFile::GetName(char* aDest, uint32_t aBufferSize)
{
    bool named = true;
    const char* name = FUN_141b41fe0((char*)this + 0x60);
    if (!name) {
        name = "Unnamed QueuedNamedFile";
        named = false;
    }
    strncpy_s(aDest, (size_t)aBufferSize + 1, name, aBufferSize);
    return named;
}
}   // namespace f4m_141ca8220

// @f4 0x141ca82d0
namespace f4m_141ca82d0 {
extern "C" {
    void FUN_141b10d00(void* param);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint32_t unk_field_6;
};

TargetObject* FUN_141ca82d0(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    FUN_141b10d00((uint8_t*)self + 0x30);
    return self;
}
}   // namespace f4m_141ca82d0

// @f4 0x141ca8300
namespace f4m_141ca8300 {
extern "C" {
    void FUN_141b10d00(void* param);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint32_t unk_field_6;
};

TargetObject* FUN_141ca8300(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    FUN_141b10d00((uint8_t*)self + 0x30);
    return self;
}
}   // namespace f4m_141ca8300

// @f4 0x141ca8330
namespace f4m_141ca8330 {
void FUN_141b10d00(uint32_t* count);

struct InlineArray
{
    uint32_t capacityAndFlags;
    union
    {
        void* allocation;
        uint8_t inlineEntries[40];
    };
    uint32_t count;

    InlineArray() : capacityAndFlags(0x80000000u)
    {
        FUN_141b10d00(&count);
    }
};

struct ArrayOwner
{
    uint32_t state;
    InlineArray array;

    ArrayOwner() : state(0) {}
    ArrayOwner* FUN_141ca8330();
};

ArrayOwner* ArrayOwner::FUN_141ca8330()
{
    this->ArrayOwner::ArrayOwner();
    return this;
}
}   // namespace f4m_141ca8330

// @f4 0x141ca8360
namespace f4m_141ca8360 {
// src: PC_PDB_2019 0x141ca8360
// BSTArray<NiPointer<QueuedFile>, BSTSmallArrayHeapAllocator<40> >::~BSTArray() (BSMain/QueuedFiles.cpp): releases
// the queued files, frees the storage and the BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);

// src: PC_PDB_2019 (QueuedFile, reduced: reference count at +0x30)
class QueuedFile
{
public:
    virtual ~QueuedFile();

    char unk08[0x30 - 0x08];
    volatile long uiRefCount;   // 30
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object) {
            long count = _InterlockedDecrement(&object->uiRefCount);
            if (count == 0)
                delete object;
        }
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }
};

template class BSTArray<NiPointer<QueuedFile>, BSTSmallArrayHeapAllocator<40> >;
}   // namespace f4m_141ca8360

// @f4 0x141ca8410
namespace f4m_141ca8410 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141ca8360(void*, int);

void* FUN_141ca8410(void* apArg1, int apArg2)
{
    FUN_141ca8360((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_141ca8410

// @f4 0x141ca8470
namespace f4m_141ca8470 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141ca7c70(void*, int);

void* FUN_141ca8470(void* apArg1, int apArg2)
{
    FUN_141ca7c70(apArg1, apArg2);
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
}   // namespace f4m_141ca8470

// @f4 0x141ca84d0
namespace f4m_141ca84d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e2e558[];
void FUN_141b41e60(void* ptr);
void FUN_141ca7c70(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141ca84d0(void** self, uint32_t flags) {
    self[0] = DAT_142e2e558;
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 96);
    FUN_141ca7c70(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141ca84d0

// @f4 0x141ca8540
namespace f4m_141ca8540 {
extern void* DAT_142c54408;
extern uint32_t FUN_141b10d80(void*, void*, uint32_t, uint32_t);

struct Functor_141ca8540 {
    void* m_o0;
    void* m_o8;
};

uint32_t FUN_141ca8540(void* pThis, void** a2) {
    Functor_141ca8540 functor;
    functor.m_o0 = &DAT_142c54408;
    functor.m_o8 = pThis;
    uint32_t cap = *(uint32_t*)pThis & 0x7FFFFFFFU;
    uint32_t idx = FUN_141b10d80((char*)pThis + 0x30, &functor, cap, 8);
    if (idx != 0xFFFFFFFFU) {
        void** arr = (*(uint32_t*)pThis & 0x80000000U) ? (void**)((char*)pThis + 8) : *(void***)((char*)pThis + 8);
        void** slot = &arr[idx];
        if (slot) {
            *slot = *a2;
            void* obj = *a2;
            if (obj) {
                _InterlockedIncrement((long*)((char*)obj + 0x30));
            }
            *slot = obj;
        }
    }
    return idx;
}
}   // namespace f4m_141ca8540

// @f4 0x141ca85d0
namespace f4m_141ca85d0 {
extern "C" void FUN_141ca8540(void* self);

struct RefCounted_141ca85d0 {
    virtual void Release(uint32_t flags);
    uint8_t unk08[0x28];
    volatile long refCount;
};

extern "C" void FUN_141ca85d0(void* self, RefCounted_141ca85d0** slot)
{
    if (*slot != nullptr) {
        FUN_141ca8540(reinterpret_cast<uint8_t*>(self) + 8);
    }
    RefCounted_141ca85d0* obj = *slot;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            obj->Release(1);
        }
    }
}
}   // namespace f4m_141ca85d0

// @f4 0x141ca8620
namespace f4m_141ca8620 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x28>, public BSTArrayBase {
public:
    uint32_t FUN_141ca8620();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_141ca8620()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x28> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_141ca8620

// @f4 0x141ca8660
namespace f4m_141ca8660 {
// src: PC_PDB_2019 0x141ca8660
// void BSTArray<NiPointer<QueuedFile>, BSTSmallArrayHeapAllocator<40> >::Clear(bool abFreeMemory)
// (BSMain/QueuedFiles.cpp): releases the queued files and, when asked, frees the storage.

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (QueuedFile, reduced: reference count at +0x30)
class QueuedFile
{
public:
    virtual ~QueuedFile();

    char unk08[0x30 - 0x08];
    volatile long uiRefCount;   // 30
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object) {
            long count = _InterlockedDecrement(&object->uiRefCount);
            if (count == 0)
                delete object;
        }
    }

    T* m_pObject;
};

template void BSTArray<NiPointer<QueuedFile>, BSTSmallArrayHeapAllocator<40> >::Clear(bool abFreeMemory);
}   // namespace f4m_141ca8660

// @f4 0x141ca86f0
namespace f4m_141ca86f0 {
struct RefCountedObject
{
    virtual void unk00(int flags) = 0;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long refCount;
};

struct RefHandleArray_141ca86f0
{
    uint32_t flags;
    RefHandleArray_141ca86f0* unk04;
    RefCountedObject** items;
};

void FUN_141ca86f0(RefHandleArray_141ca86f0* array, uint32_t startIndex, uint32_t count)
{
    RefHandleArray_141ca86f0* storage = (array->flags & 0x80000000) ? (RefHandleArray_141ca86f0*)&array->unk04 : array->unk04;
    RefCountedObject** slot = (RefCountedObject**)((char*)storage + 0) + startIndex;
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCountedObject* object = slot[i];
        if (object != 0 && _InterlockedDecrement(&object->refCount) == 0)
            object->unk00(1);
    }
}
}   // namespace f4m_141ca86f0

// @f4 0x141ca87c0
namespace f4m_141ca87c0 {
struct Counted141ca87c0 {
    virtual ~Counted141ca87c0();

    uint8_t unk08[0x28];
    volatile long refCount;
};

struct Owner141ca87c0 {
    uint8_t unk00[0x48];
    Counted141ca87c0* object;
};

void FUN_141ca8080(Counted141ca87c0* object, Owner141ca87c0* owner);

// Replaces the owner's counted object and attaches the new one to the owner.
void FUN_141ca87c0(Owner141ca87c0* owner, Counted141ca87c0* object)
{
    Counted141ca87c0* old = owner->object;
    if (old != object) {
        if (object)
            _InterlockedIncrement(&object->refCount);
        owner->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    if (owner->object)
        FUN_141ca8080(owner->object, owner);
}
}   // namespace f4m_141ca87c0

// @f4 0x141ca8810
namespace f4m_141ca8810 {
extern "C" void FUN_141ca7bd0(void* self, int a, int b, bool c);
extern "C" void FUN_141b6d070(void* self);
extern "C" void* DAT_142e2e5e8;
extern "C" void* DAT_142e2e698;

struct BSQueuedResourceCollectionBase_141ca8810 {
    void* vtable;
    uint8_t unk08[0x58];
    void* vtable60;
    uint8_t unk68[0x10];
    uint32_t unk78;
    uint32_t unk7c;
    uint8_t unk80;
};

extern "C" BSQueuedResourceCollectionBase_141ca8810* FUN_141ca8810(BSQueuedResourceCollectionBase_141ca8810* self)
{
    FUN_141ca7bd0(self, 5, 0, true);
    FUN_141b6d070(&self->vtable60);
    self->vtable = &DAT_142e2e5e8;
    self->unk78 = 0;
    self->vtable60 = &DAT_142e2e698;
    self->unk7c = 5;
    self->unk80 = 1;
    return self;
}
}   // namespace f4m_141ca8810

// @f4 0x141ca8880
namespace f4m_141ca8880 {
extern "C" void FUN_141ca7bd0(void* self);
extern "C" void FUN_141b6d070(void* self);
extern "C" void FUN_141ca8140(void* self);
extern "C" void* DAT_142e2e5e8;
extern "C" void* DAT_142e2e698;

struct BSQueuedResourceCollectionBase_141ca8880 {
    void* vtable;
    uint8_t unk08[0x58];
    void* vtable60;
    uint8_t unk68[0x10];
    uint32_t unk78;
    uint32_t unk7c;
    uint8_t unk80;
};

extern "C" BSQueuedResourceCollectionBase_141ca8880* FUN_141ca8880(BSQueuedResourceCollectionBase_141ca8880* self)
{
    FUN_141ca7bd0(self);
    FUN_141b6d070(&self->vtable60);
    self->vtable = &DAT_142e2e5e8;
    self->unk78 = 0;
    self->unk7c = 5;
    self->unk80 = 1;
    self->vtable60 = &DAT_142e2e698;
    FUN_141ca8140(self);
    return self;
}
}   // namespace f4m_141ca8880

// @f4 0x141ca88f0
namespace f4m_141ca88f0 {
extern "C" bool FUN_141b6d0b0(void* self);
extern "C" void FUN_141ca7f90(void* self, uint32_t a, void* b);
extern "C" void FUN_141b6d0d0(void* self);

struct Cls_141ca88f0 {
    uint8_t unk00[0x60];
    uint8_t unk60[0x10];
};

extern "C" void FUN_141ca88f0(Cls_141ca88f0* self, uint32_t a, void* b)
{
    if (FUN_141b6d0b0(&self->unk60)) {
        FUN_141ca7f90(self, a, b);
        void** vtbl = *reinterpret_cast<void***>(self);
        reinterpret_cast<void(*)(void*)>(vtbl[0x11])(self);
        void** vtbl2 = *reinterpret_cast<void***>(self);
        reinterpret_cast<void(*)(void*)>(vtbl2[0xd])(self);
        FUN_141b6d0d0(&self->unk60);
    }
}
}   // namespace f4m_141ca88f0

// @f4 0x141ca8960
namespace f4m_141ca8960 {
void FUN_141ca7f00();

void FUN_141ca8960(void)
{
    FUN_141ca7f00();
    return;
}
}   // namespace f4m_141ca8960

// @f4 0x141ca8970
namespace f4m_141ca8970 {
extern int (__cdecl* DAT_142c178f8)(char* destination, unsigned long long size, const char* source, unsigned long long count);  // the strncpy_s import slot

extern const char DAT_142e2e6b0[];  // "Queued resource collection"

// src: string in the image (the fixed name "Queued resource collection"); copies it into the buffer and returns false. Name unknown.
bool FUN_141ca8970(void* object, char* buffer, unsigned int size)
{
    DAT_142c178f8(buffer, (unsigned long long)size + 1, DAT_142e2e6b0, size);
    return false;
}
}   // namespace f4m_141ca8970

// @f4 0x141ca89a0
namespace f4m_141ca89a0 {
extern "C" void FUN_141ca3220(void* manager, void* obj);
extern "C" void* DAT_145fff088;

struct FUN_141ca89a0_Struct {
    virtual void vfunc00();
    virtual void vfunc08();
    virtual void vfunc10();
    virtual void vfunc18();
    virtual void vfunc20();
    virtual void vfunc28();
    virtual void vfunc30();
    virtual void vfunc38();
    virtual void vfunc40();
    virtual void vfunc48();
    virtual void vfunc50();
    virtual void vfunc58();
    virtual void vfunc60();
    virtual void vfunc68();
    virtual void vfunc70();
    virtual void vfunc78();
    virtual void vfunc80();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    volatile long unk30;
    uint32_t unk34;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint32_t unk78;
};

extern "C" void FUN_141ca89a0(FUN_141ca89a0_Struct* self)
{
    self->vfunc78();
    if (self->unk78 != 0) {
        _InterlockedIncrement(&self->unk30);
        FUN_141ca3220(DAT_145fff088, self);
        self->vfunc80();
    } else {
        self->unk34 = 5;
    }
}
}   // namespace f4m_141ca89a0

// @f4 0x141ca89f0
namespace f4m_141ca89f0 {
class BGSArtObjectCloneTask;

void FUN_141ca89f0(BGSArtObjectCloneTask*)
{
}
}   // namespace f4m_141ca89f0

// @f4 0x141ca8a00
namespace f4m_141ca8a00 {
uint64_t FUN_141ca31c0(uint64_t, uint64_t, uint32_t);

extern uint64_t DAT_145fff088;

void FUN_141ca8a00(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x34);
    if (!(value1 > 1)) {
        uint32_t atomicValue2 = value1;
        const bool atomicSuccess3 = reinterpret_cast<std::atomic<uint32_t>*>(arg1 + 0x34)->compare_exchange_strong(atomicValue2, 3);
        if (!(!atomicSuccess3)) {
            _mm_mfence();
            const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0x78);
            if (!(value5 != 0)) {
                *reinterpret_cast<uint32_t*>(arg1 + 0x34) = 5;
                if (!(value1 != 1)) {
                    const uint64_t value7 = DAT_145fff088;
                    FUN_141ca31c0(value7, arg1, 3);
                    return;
                }
                return;
            }
            *reinterpret_cast<uint32_t*>(arg1 + 0x34) = value1;
            return;
        }
        return;
    }
    return;
}
}   // namespace f4m_141ca8a00

// @f4 0x141ca8a50
namespace f4m_141ca8a50 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

class IOTask;

// InterlockedCompareExchange requires volatile long*; the state field itself is plain BS_TASK_STATE.
typedef volatile long VolatileLong;

enum IO_TASK_PRIORITY
{
};

enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_LOCKED = 3,
    BS_TASK_STATE_FINISHING = 4,
    BS_TASK_STATE_FINISHED = 5,
};

class IOManager
{
public:
    unsigned int GetThreadID() const;
    bool RemoveTask(IOTask* apTask);

    uint8_t unk0000[0x1420];
    unsigned int uiThreadID;
    uint8_t unk1424[0x1438 - 0x1424];
    bool bPaused;
};

// IOManager singleton pointer
extern IOManager* DAT_145fff088;

class IOTask
{
public:
    virtual ~IOTask();
    virtual bool GetName(char* apBuffer, unsigned int auiBufferSize);
    virtual void Vf10();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE aeState, void* apArg);
    virtual void Vf28();
    virtual void Vf30();
    virtual void Requeue(IO_TASK_PRIORITY aePriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    uint64_t uiKey;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    unsigned int uiRefCount;
    BS_TASK_STATE eTaskState;
    bool bRequiresMainThread;
};

class QueuedFile : public IOTask
{
public:
    virtual ~QueuedFile();
    virtual void Cancel(BS_TASK_STATE aeState, void* apArg);
    virtual void Requeue(IO_TASK_PRIORITY aePriority);
    virtual void Vf50();
    virtual void DoOnChildrenFinished();
    virtual void DoOnTaskFinished();
    virtual void Vf68();
    virtual void Vf70();
    virtual void Vf78();

    bool QQueueing() const;
    void CheckFinished();

    uint8_t unk40[0x48 - 0x40];
    QueuedFile* pParent;
    void* pChildren;
    long eQueueState;
    uint8_t unk5C[0x60 - 0x5C];
};

namespace BSResource {
    class IEntryDB
    {
    public:
        class PostFlushNotify
        {
        public:
            virtual ~PostFlushNotify();
            virtual bool DoOnNotify() = 0;
            virtual void DecRef() = 0;

            long eNotifyState;
            void* pNextNotify;
        };
    };
}

class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify
{
public:
    virtual void Vf80() = 0;
    virtual void Vf88() = 0;
    virtual unsigned int Vf90(IO_TASK_PRIORITY aePrevPriority, IO_TASK_PRIORITY aeNewPriority) = 0;
    virtual unsigned int DoGetBusyHandleCount() = 0;
    virtual void VfA0() = 0;

protected:
    virtual bool DoOnNotify();

    unsigned int uiBusyCount;
    IO_TASK_PRIORITY ePreviousPriority;
    bool bWarnOnError;
};

// src: PC_PDB_2019 0x141ca8a50
bool BSQueuedResourceCollectionBase::DoOnNotify()
{
    auto CanCompleteOnCurrentThread = [this]() -> bool {
        if (bRequiresMainThread) {
            unsigned long uiThreadID = GetCurrentThreadId();
            if (uiThreadID == DAT_145fff088->GetThreadID() && DAT_145fff088->bPaused)
                return false;
        }
        return true;
    };

    BS_TASK_STATE ePrevState = eTaskState;
    bool bKeepNotifying = QQueueing();
    if (!bKeepNotifying &&
        (ePrevState == BS_TASK_STATE_PENDING || ePrevState == BS_TASK_STATE_QUEUED) &&
        _InterlockedCompareExchange((VolatileLong*)&eTaskState, BS_TASK_STATE_LOCKED, ePrevState) == ePrevState) {
        _mm_mfence();
        if (DoGetBusyHandleCount() == 0 && CanCompleteOnCurrentThread()) {
            uiBusyCount = 0;
            eTaskState = BS_TASK_STATE_FINISHING;
            CheckFinished();
            eTaskState = BS_TASK_STATE_FINISHED;
            if (ePrevState == BS_TASK_STATE_QUEUED)
                DAT_145fff088->RemoveTask(this);
        } else {
            eTaskState = ePrevState;
            bKeepNotifying = true;
        }
    }
    return bKeepNotifying;
}
}   // namespace f4m_141ca8a50

// @f4 0x141ca8b50
namespace f4m_141ca8b50 {
struct RefCounted_141ca8b50 {
    void** vtable;
    uint8_t unk08[0x28];
    long refCount;
};

extern "C" void FUN_141ca8b50_Destructor(RefCounted_141ca8b50* self);

extern "C" void FUN_141ca8b50(void* rcx)
{
    RefCounted_141ca8b50* self = (RefCounted_141ca8b50*)rcx;
    RefCounted_141ca8b50* obj = (RefCounted_141ca8b50*)((uintptr_t)self - 0x60);

    if (_InterlockedDecrement(&obj->refCount) == 0)
    {
        if (obj != nullptr)
        {
            void** vtable = obj->vtable;
            void (*dtor)(RefCounted_141ca8b50*, int) = (void (*)(RefCounted_141ca8b50*, int))vtable[0];
            dtor(obj, 1);
        }
    }
}
}   // namespace f4m_141ca8b50

// @f4 0x141ca8b80
namespace f4m_141ca8b80 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
};


void FUN_141ca8b80(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s14();
    return;
}
}   // namespace f4m_141ca8b80

// @f4 0x141ca8b90
namespace f4m_141ca8b90 {
class BGSQueuedGrassModelHandles;

void FUN_141ca8b90(BGSQueuedGrassModelHandles*)
{
}
}   // namespace f4m_141ca8b90

// @f4 0x141ca8ba0
namespace f4m_141ca8ba0 {
class BGSQueuedGrassModelHandles;

void FUN_141ca8ba0(BGSQueuedGrassModelHandles*)
{
}
}   // namespace f4m_141ca8ba0

// @f4 0x141ca8bb0
namespace f4m_141ca8bb0 {
class LODController {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual int32_t Decrease(int32_t from, int32_t to);
    virtual int32_t Refresh(int32_t level);

    bool FUN_141ca8bb0();

    uint8_t unk08[7];
    uint8_t targetLevel;
    uint8_t unk10[0x68];
    int32_t result;
    int32_t currentLevel;
};

// Moves toward the target level; returns whether it succeeded.
bool LODController::FUN_141ca8bb0() {
    int32_t target = targetLevel;
    int32_t current = currentLevel;
    if (target < current) {
        result = Decrease(current, target);
        currentLevel = target;
    } else {
        result = Refresh(current);
    }
    return result == 0;
}
}   // namespace f4m_141ca8bb0

// @f4 0x141ca8c00
namespace f4m_141ca8c00 {
struct BSQueuedResourceCollectionBaseVtbl141ca8c00
{
    uint8_t pad00[0x90];
    uint32_t (*fn90)(void* self, uint32_t old, uint32_t arg);
    uint8_t pad98[8];
    void (*fnA0)(void* self);
};

class BSQueuedResourceCollectionBase
{
public:
    BSQueuedResourceCollectionBaseVtbl141ca8c00* vtbl;
    uint8_t pad08[7];
    uint8_t field0F;
    uint8_t pad10[0x68];
    uint32_t field78;
    uint32_t field7C;

    bool RunRequeueOrForce();
};

// src: PC_PDB_2019 0x141ca8c00
bool BSQueuedResourceCollectionBase::RunRequeueOrForce()
{
    uint32_t value = (uint32_t)field0F;
    uint32_t old = field7C;
    if ((int)value < (int)old)
    {
        uint32_t result = vtbl->fn90(this, old, value);
        field7C = value;
        field78 = result;
    }
    else
    {
        vtbl->fnA0(this);
    }
    return field78 == 0;
}
}   // namespace f4m_141ca8c00

// @f4 0x141ca8c60
namespace f4m_141ca8c60 {
// src: PC_PDB_2019 (IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0
};

// src: PC_PDB_2019 (QueuedFile, reduced to the slots and fields used here)
class QueuedFile
{
public:
    virtual ~QueuedFile();                  // 00
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual bool TryCompleteTask();         // 09
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual unsigned int UpdatePriority(IO_TASK_PRIORITY aeOld, IO_TASK_PRIORITY aeNew);   // 12
    virtual void Unk13();
    virtual void ProcessCompletedTasks();   // 14

    volatile long uiRefCount;               // 08
    char cState[3];                         // 0c
    unsigned char cPriority;                // 0f
};

// src: PC_PDB_2019 (BSQueuedResourceCollectionBase, reduced)
class BSQueuedResourceCollectionBase : public QueuedFile
{
public:
    virtual bool TryCompleteTask();

    char m_queuedFileData[0x78 - 0x10];
    unsigned int uiBusyCount;               // 78
    IO_TASK_PRIORITY ePreviousPriority;     // 7c
    bool bWarnOnError;                      // 80
};

// src: PC_PDB_2019 0x141ca8c60
// When the task's priority rose, re-queues the busy entries at the new priority; otherwise finishes completed
// entries. Done once nothing is busy.
bool BSQueuedResourceCollectionBase::TryCompleteTask()
{
    IO_TASK_PRIORITY ePriority = (IO_TASK_PRIORITY)cPriority;
    if (ePriority < ePreviousPriority) {
        uiBusyCount = UpdatePriority(ePreviousPriority, ePriority);
        ePreviousPriority = ePriority;
    } else {
        ProcessCompletedTasks();
    }
    return uiBusyCount == 0;
}
}   // namespace f4m_141ca8c60

// @f4 0x141ca8cd0
namespace f4m_141ca8cd0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// src: reasoned (the renderer: a busy flag at 0x1438)
struct Renderer_141ca8cd0
{
    uint8_t unk0000[0x1438];
    bool    busy; // 0x1438
};

extern Renderer_141ca8cd0* DAT_145fff088;

unsigned long FUN_141ca4150(Renderer_141ca8cd0* renderer); // the render thread's id

// src: reasoned
struct Settings_141ca8cd0
{
    uint8_t unk00[0x38];
    bool    deferred; // 0x38
};

// src: reasoned
struct Owner_141ca8cd0
{
    bool FUN_141ca8cd0() const;

    Settings_141ca8cd0* settings; // 0x00
};

// Whether the work may run now: not when deferring on the render thread while the renderer is busy.
bool Owner_141ca8cd0::FUN_141ca8cd0() const
{
    if (settings->deferred)
    {
        unsigned long thread = GetCurrentThreadId();
        if (thread == FUN_141ca4150(DAT_145fff088) && DAT_145fff088->busy)
            return false;
    }
    return true;
}
}   // namespace f4m_141ca8cd0

// @f4 0x141ca8d30
namespace f4m_141ca8d30 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b6d090(void* ptr);
void FUN_141ca7c70(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141ca8d30(uint8_t* self, uint32_t flags) {
    FUN_141b6d090(self + 96);
    FUN_141ca7c70(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141ca8d30

// @f4 0x141ca8de0
namespace f4m_141ca8de0 {
extern const __m128 DAT_142e2e730;

// src: reasoned; keeps the masked lanes of *target and takes the others from *source (a lane select). Name unknown.
void FUN_141ca8de0(const __m128* source, __m128* target)
{
    *target = _mm_or_ps(_mm_andnot_ps(DAT_142e2e730, *source), _mm_and_ps(*target, DAT_142e2e730));
}
}   // namespace f4m_141ca8de0

// @f4 0x141ca8e10
namespace f4m_141ca8e10 {
namespace BSCurrent {
class Velocities {
    __m128 Linear, Angular;
protected:
    static void SetWAsFloat(__m128& arDest, float afFloat);
};

// src: PC_PDB_2019 0x141ca8e10
void Velocities::SetWAsFloat(__m128& arDest, float afFloat)
{
    arDest = DirectX::XMVectorPermute(arDest, DirectX::XMLoadFloat(&afFloat), 0, 1, 2, 4);
}
}
}   // namespace f4m_141ca8e10

// @f4 0x141ca8e50
namespace f4m_141ca8e50 {
extern "C" {
    extern __m128 DAT_142e2e720;
}

struct FUN_141ca8e50_Struct {
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
};

extern "C" FUN_141ca8e50_Struct* FUN_141ca8e50(FUN_141ca8e50_Struct* self, void* a2, const __m128* a3, const __m128* a4)
{
    __m128 v0 = *a3;
    _mm_store_ps(reinterpret_cast<float*>(&self->unk10), v0);
    __m128 v1 = *a4;
    _mm_store_ps(reinterpret_cast<float*>(&self->unk20), v1);
    __m128 v2 = _mm_load_ps(reinterpret_cast<const float*>(a2));
    v2 = _mm_and_ps(v2, DAT_142e2e720);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk00), v2);
    return self;
}
}   // namespace f4m_141ca8e50

// @f4 0x141ca8e80
namespace f4m_141ca8e80 {
using namespace DirectX;
extern XMVECTORI32 DAT_142e2e700; // ZeroC

namespace BSCurrent {
class Velocities {
public:
    XMVECTOR Linear, Angular;
};
class Point {
    XMVECTOR Position, FinalLinear, FinalAngular;
public:
    void Finalize(bool abApplied, const Velocities& arVels);
};

// src: PC_PDB_2019 0x141ca8e80
void Point::Finalize(bool abApplied, const Velocities& arVels)
{
    if (abApplied) {
        XMVECTOR scale = XMVectorSplatW(FinalLinear);
        XMVECTOR linear = arVels.Linear;
        XMVECTOR angular = arVels.Angular;
        XMVECTOR linearZero = XMVectorEqual(linear, DAT_142e2e700);
        XMVECTOR angularZero = XMVectorEqual(angular, DAT_142e2e700);
        FinalLinear = XMVectorSelect(XMVectorMultiply(XMVectorSubtract(linear, FinalLinear), scale), DAT_142e2e700, linearZero);
        FinalAngular = XMVectorSelect(XMVectorMultiply(XMVectorSubtract(angular, FinalAngular), scale), DAT_142e2e700, angularZero);
    } else {
        FinalLinear = DAT_142e2e700;
        FinalAngular = DAT_142e2e700;
    }
}
}
}   // namespace f4m_141ca8e80

// @f4 0x141ca8f20
namespace f4m_141ca8f20 {
extern __m128 DAT_142e2e700;

namespace BSCurrent {
struct Velocities {
    __m128 linear; // +0x0
    __m128 angular; // +0x10
};
struct Params {
    uint32_t x; // +0x0
    uint32_t y; // +0x4
    uint32_t z; // +0x8
    volatile uint32_t w; // +0xc
    volatile __m128 home; // +0x10
};
struct Action {
    float base[8]; // +0x0
    __m128 ParamA; // +0x20
    Action* FUN_141ca8f20(const Velocities& arVelocities);
};

Action* Action::FUN_141ca8f20(const Velocities& arVelocities)
{
    uint32_t zeroBits = 0;
    __m128 first = (&arVelocities.linear)[0];
    _mm_storeu_ps(this->base, first);
    __m128 second = (&arVelocities.angular)[0];
    _mm_storeu_ps(this->base + 4, second);
    (&this->ParamA)[0] = DAT_142e2e700;
    __m128 z = _mm_load_ss((const float*)&zeroBits);
    Params p;
    _mm_store_ps((float*)&p.home, z);
    (&p.w)[0] = (uint32_t)_mm_cvtsi128_si32(_mm_castps_si128(z));
    (&p.x)[0] = *(uint32_t*)((uint8_t*)&this->ParamA + 0);
    (&p.y)[0] = *(uint32_t*)((uint8_t*)&this->ParamA + 4);
    (&p.z)[0] = *(uint32_t*)((uint8_t*)&this->ParamA + 8);
    (&this->ParamA)[0] = *(__m128*)&p;
    return this;
}
}
}   // namespace f4m_141ca8f20

// @f4 0x141ca8f80
namespace f4m_141ca8f80 {
namespace BSCurrent {
struct Velocities {
    __m128 linear;
    __m128 angular;
};
struct Params {
    uint32_t x;
    uint32_t y;
    uint32_t z;
    volatile uint32_t w;
    volatile __m128 home;
};
struct Action {
    float base[8];
    __m128 ParamA;
    void* FUN_141ca8f80(const Velocities& arVelocities, const __m128& arSphere);
};

void* Action::FUN_141ca8f80(const Velocities& arVelocities, const __m128& arSphere)
{
    uint32_t oneBits = 1;
    __m128 first = (&arVelocities.linear)[0];
    _mm_storeu_ps(this->base, first);
    __m128 second = (&arVelocities.angular)[0];
    _mm_storeu_ps(this->base + 4, second);
    (&this->ParamA)[0] = (&arSphere)[0];
    __m128 z = _mm_load_ss((const float*)&oneBits);
    Params p;
    _mm_store_ps((float*)&p.home, z);
    (&p.w)[0] = (uint32_t)_mm_cvtsi128_si32(_mm_castps_si128(z));
    (&p.x)[0] = *(uint32_t*)((uint8_t*)&this->ParamA + 0);
    (&p.y)[0] = *(uint32_t*)((uint8_t*)&this->ParamA + 4);
    (&p.z)[0] = *(uint32_t*)((uint8_t*)&this->ParamA + 8);
    (&this->ParamA)[0] = *(__m128*)&p;
    return this;
}
}
}   // namespace f4m_141ca8f80

// @f4 0x141ca8fe0
namespace f4m_141ca8fe0 {
// DirectX::g_XMZero (XMVECTORI32 ZeroC)
extern const __m128 DAT_142e2e700;

// Returns V with its W lane replaced by the integer w: a permute of (V, w) picking x, y, z of V and w.
static __forceinline __m128 SetIntW(const __m128& V, unsigned int w)
{
    __m128 vW = _mm_load_ss(reinterpret_cast<const float*>(&w));
    const unsigned int* aPtr[2];
    aPtr[0] = reinterpret_cast<const unsigned int*>(&V);
    aPtr[1] = reinterpret_cast<const unsigned int*>(&vW);
    __m128 vResult;
    unsigned int* pResult = reinterpret_cast<unsigned int*>(&vResult);
    pResult[0] = aPtr[0][0];
    pResult[1] = aPtr[0][1];
    pResult[2] = aPtr[0][2];
    pResult[3] = aPtr[1][0];
    return vResult;
}

namespace BSCurrent {

// src: PC_PDB_2019 (BSCurrent::Velocities)
class Velocities
{
public:
    __m128 Linear;    // 00
    __m128 Angular;   // 10
};

// src: PC_PDB_2019 (BSCurrent::Action)
class Action : public Velocities
{
public:
    enum TYPE
    {
        TYPE_NONE,
        TYPE_ONE,
        TYPE_TWO,
        TYPE_THREE
    };

    Action(const Velocities& arVelocities, const __m128& arValue0, const __m128& arValue1, TYPE aeType);

    __m128 ParamA[2];   // 20
};

// src: PC_PDB_2019 0x141ca8fe0
Action::Action(const Velocities& arVelocities, const __m128& arValue0, const __m128& arValue1, TYPE aeType)
    : Velocities(arVelocities)
{
    switch (aeType)
    {
    case TYPE_NONE:
        ParamA[0] = DAT_142e2e700;
        break;
    case TYPE_ONE:
        ParamA[0] = arValue0;
        break;
    case TYPE_TWO:
        ParamA[0] = arValue0;
        ParamA[1] = arValue1;
        break;
    case TYPE_THREE:
        ParamA[0] = arValue0;
        ParamA[1] = arValue1;
        break;
    }

    ParamA[0] = SetIntW(ParamA[0], aeType);
}

}
}   // namespace f4m_141ca8fe0
