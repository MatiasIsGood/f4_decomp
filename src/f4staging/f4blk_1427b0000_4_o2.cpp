// src/f4staging/f4blk_1427b0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1427b4010
namespace f4m_1427b4010 {
extern "C" void FUN_141b0f450(void* self, void* arg);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, uint8_t flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void FUN_1427b4010(void** self)
{
    if (*self != nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, *self, 1);
    }
}
}   // namespace f4m_1427b4010

// @f4 0x1427b40c0
namespace f4m_1427b40c0 {
class MemoryManager;
void FUN_1427b40c0(uint8_t *self);
class MemoryManager {
    friend void FUN_1427b40c0(uint8_t *self);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b10fc0(uint8_t *);
void FUN_141b111f0(uint8_t *);
void FUN_141b11250(uint8_t *);
void FUN_141ca4c30(uint8_t *);
void FUN_1427ad340(uint8_t *);
void FUN_1427b5400(uint8_t *, uint32_t, uint32_t);

void FUN_1427b40c0(uint8_t *self)
{
    struct { uint8_t *v; } w_v1;

    if (*(int64_t *)(self + 0x50) != 0) {
        FUN_1427b5400((uint8_t *)(self + 0x50),0,*(uint32_t *)(self + 0x60));
        FUN_141b111f0((uint8_t *)(self + 0x50));
        *(uint32_t *)(self + 0x60) = 0;
    }
    FUN_141b10fc0((uint8_t *)(self + 0x60));
    FUN_141b11250((uint8_t *)(self + 0x50));
    w_v1.v = *(uint8_t **)(self + 0x48);
    if (w_v1.v != (uint8_t *)0x0) {
        if (_InterlockedDecrement((long *)&*(int *)w_v1.v) == 0) {
            FUN_1427ad340(w_v1.v);
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(w_v1.v), false);
        }
    }
    w_v1.v = *(uint8_t **)(self + 0x40);
    if (w_v1.v != (uint8_t *)0x0) {
        if (_InterlockedDecrement((long *)&*(int *)w_v1.v) == 0) {
            FUN_1427ad340(w_v1.v);
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(w_v1.v), false);
        }
    }
    FUN_141ca4c30((uint8_t *)self);
    return;
}
}   // namespace f4m_1427b40c0

// @f4 0x1427b41b0
namespace f4m_1427b41b0 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_1427ad340(Counted* object);
void FUN_141b0f450(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* FUN_1427b41b0(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            FUN_1427ad340(previous);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_1427b41b0

// @f4 0x1427b4230
namespace f4m_1427b4230 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_1427ad340(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void** FUN_1427b4230(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            FUN_1427ad340(old);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace f4m_1427b4230

// @f4 0x1427b42a0
namespace f4m_1427b42a0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** FUN_1427b42a0(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_1427b42a0

// @f4 0x1427b42e0
namespace f4m_1427b42e0 {
struct SharedRefObject
{
    long refCount;
};

struct RefHolder
{
    SharedRefObject* object;
    uint32_t flags;
};

void FUN_140003650(SharedRefObject* object, int destroy);

RefHolder* FUN_1427b42e0(RefHolder* self, RefHolder* source)
{
    SharedRefObject* previous = self->object;
    SharedRefObject* incoming = source->object;

    if (incoming != previous)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        self->object = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            FUN_140003650(previous, 1);
    }

    self->flags = source->flags;
    return self;
}
}   // namespace f4m_1427b42e0

// @f4 0x1427b4500
namespace f4m_1427b4500 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
void FUN_141b0f450(void*,int*);
void FUN_141b0f2e0(void*,void*,bool);

struct Object_1427b4500
{
    uint8_t unk00[0x19200];
    void* unk19200;
    void* unk19208;
    uint8_t unk19210[0x10];
};

struct Header_1427b4500
{
    int32_t count;
    int32_t unk04;
};

void FUN_1428a8a70(Object_1427b4500* object);
void FUN_1427b3f20(Object_1427b4500* objects, uint32_t flags);

static inline void EnsureAllocator_1427b4500()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450((void*)(reinterpret_cast<uint64_t*>(&DAT_1438cc980)), &DAT_1438cce00);
}

void* FUN_1427b4500(Object_1427b4500* objects, uint32_t flags)
{
    if (flags & 2)
    {
        int32_t count = ((Header_1427b4500*)objects)[-1].count;
        Header_1427b4500* header = (Header_1427b4500*)objects - 1;
        Object_1427b4500* object = objects + count;
        while (--count >= 0)
        {
            --object;
            void* second = object->unk19208;
            EnsureAllocator_1427b4500();
            FUN_141b0f2e0((void*)(reinterpret_cast<uint64_t*>(&DAT_1438cc980)), second, false);
            EnsureAllocator_1427b4500();
            FUN_141b0f2e0((void*)(reinterpret_cast<uint64_t*>(&DAT_1438cc980)), object->unk19200, true);
            FUN_1428a8a70(object);
        }
        if (flags & 1)
        {
            EnsureAllocator_1427b4500();
            FUN_141b0f2e0((void*)(reinterpret_cast<uint64_t*>(&DAT_1438cc980)), header, false);
        }
        return header;
    }
    FUN_1427b3f20(objects, flags);
    if (flags & 1)
    {
        EnsureAllocator_1427b4500();
        FUN_141b0f2e0((void*)(reinterpret_cast<uint64_t*>(&DAT_1438cc980)), objects, false);
    }
    return objects;
}
}   // namespace f4m_1427b4500

// @f4 0x1427b47c0
namespace f4m_1427b47c0 {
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

void* FUN_1427b47c0(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1427b47c0

// @f4 0x1427b4810
namespace f4m_1427b4810 {
extern "C" void FUN_140003650(void* self, int flag);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_141472ad0_Struct
{
    long* refCount;
};

extern "C" FUN_141472ad0_Struct* FUN_1427b4810(FUN_141472ad0_Struct* self, int flags)
{
    long* rc = self->refCount;
    if (rc != nullptr) {
        if (_InterlockedDecrement(rc) == 0) {
            FUN_140003650(rc, 1);
        }
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1427b4810

// @f4 0x1427b4880
namespace f4m_1427b4880 {
extern "C" {
void FUN_1427adbf0(void* self, uint32_t flags);
void FUN_141b0f450(void* a, uint32_t* b);
void FUN_141b0f2e0(void* a, void* sink, uint32_t c);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

// FUN_1427b4880: constructor with optional event registration.
void* FUN_1427b4880(void* self, uint32_t flags)
{
    FUN_1427adbf0(self, flags);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1427b4880

// @f4 0x1427b48e0
namespace f4m_1427b48e0 {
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

void* FUN_1427b48e0(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1427b48e0

// @f4 0x1427b4950
namespace f4m_1427b4950 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428a8a70(void*, int);

void* FUN_1427b4950(void* apArg1, int apArg2)
{
    FUN_1428a8a70(apArg1, apArg2);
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
}   // namespace f4m_1427b4950

// @f4 0x1427b49b0
namespace f4m_1427b49b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1427ad340(void*, int);

void* FUN_1427b49b0(void* apArg1, int apArg2)
{
    FUN_1427ad340(apArg1, apArg2);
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
}   // namespace f4m_1427b49b0

// @f4 0x1427b4a10
namespace f4m_1427b4a10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428a31c0(void*, int);

void* FUN_1427b4a10(void* apArg1, int apArg2)
{
    FUN_1428a31c0(apArg1, apArg2);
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
}   // namespace f4m_1427b4a10

// @f4 0x1427b4a70
namespace f4m_1427b4a70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1427b40c0(void*, int);

void* FUN_1427b4a70(void* apArg1, int apArg2)
{
    FUN_1427b40c0(apArg1, apArg2);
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
}   // namespace f4m_1427b4a70

// @f4 0x1427b4af0
namespace f4m_1427b4af0 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t FUN_1427b4af0(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_1427b4af0

// @f4 0x1427b4b50
namespace f4m_1427b4b50 {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	Type3_0* p0;
	unsigned int u8;
};

struct Elem2_0
{
	Type3_0* p0;
	unsigned int u8;
	char pad0c[0x4];
};

struct Type3_0
{
	volatile long u0;
};



unsigned int FUN_1427b4b50(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->p0 = apArg1->p0;
	Type3_0* v3 = (Type3_0*)apArg1->p0;
	if (v3)
	{
	_InterlockedIncrement(&v3->u0);
	}
	v2->u8 = apArg1->u8;
	}
	}
	return v1;
}
}   // namespace f4m_1427b4b50

// @f4 0x1427b4bd0
namespace f4m_1427b4bd0 {
// BSPrecomputedVisibility::CellVisibilityDataRecord  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct CellVisibilityDataRecord {
    CellVisibilityDataRecord() : data(0) {}

    void* data;  // src: reasoned (cleared by the constructor)
    uint64_t unset08;  // src: reasoned (not set by the constructor)
};

// BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>
struct CellVisibilityDataRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t CellVisibilityDataRecordArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CellVisibilityDataRecord));
    if (index != (uint32_t)-1) {
        new (&static_cast<CellVisibilityDataRecord*>(data)[index]) CellVisibilityDataRecord;
    }
    return index;
}
}   // namespace f4m_1427b4bd0

// @f4 0x1427b4c20
namespace f4m_1427b4c20 {
// One element of the array: two words.  src: reasoned name
struct PairEntry
{
    void* first;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_1427b4c20(PairEntryArray* array, const PairEntry& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry*>(array->data) + index) PairEntry(value);
    return index;
}
}   // namespace f4m_1427b4c20

// @f4 0x1427b4c90
namespace f4m_1427b4c90 {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	Type3_0* p0;
	unsigned char u8;
};

struct Elem2_0
{
	Type3_0* p0;
	unsigned char u8;
	char pad09[0x7];
};

struct Type3_0
{
	char pad00[0x8];
	volatile long u8;
};



unsigned int FUN_1427b4c90(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->p0 = apArg1->p0;
	Type3_0* v3 = (Type3_0*)apArg1->p0;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	v2->p0 = v3;
	v2->u8 = (unsigned char)apArg1->u8;
	}
	}
	return v1;
}
}   // namespace f4m_1427b4c90

// @f4 0x1427b4d10
namespace f4m_1427b4d10 {
// Umbra::Vector3
struct Umbra_Vector3 {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};
class ScrapHeap;

// BSTArray<Umbra::Vector3, BSScrapArrayAllocator>
struct Umbra_Vector3ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const Umbra_Vector3& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t Umbra_Vector3ArrayScrap::Add(const Umbra_Vector3& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Umbra_Vector3));
    if (index != (uint32_t)-1) {
        new (&static_cast<Umbra_Vector3*>(data)[index]) Umbra_Vector3(item);
    }
    return index;
}
}   // namespace f4m_1427b4d10

// @f4 0x1427b4d90
namespace f4m_1427b4d90 {
// Umbra::Vector3
struct Umbra_Vector3 {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>
struct Umbra_Vector3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const Umbra_Vector3& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t Umbra_Vector3Array::Add(const Umbra_Vector3& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Umbra_Vector3));
    if (index != (uint32_t)-1) {
        new (&static_cast<Umbra_Vector3*>(data)[index]) Umbra_Vector3(item);
    }
    return index;
}
}   // namespace f4m_1427b4d90

// @f4 0x1427b4e10
namespace f4m_1427b4e10 {
struct Pair_1427b4e10
{
    uint64_t first;
    uint64_t second;
};

struct Container_1427b4e10
{
    char pad00[0x38];
    uint32_t count;         // 0x38

    uint32_t FUN_1427b4e10(const Pair_1427b4e10* value);
};

Pair_1427b4e10* FUN_1427b5e70(Container_1427b4e10* self);

uint32_t Container_1427b4e10::FUN_1427b4e10(const Pair_1427b4e10* value)
{
    Pair_1427b4e10* slot = FUN_1427b5e70(this);
    if (slot)
    {
        slot->first = value->first;
        slot->second = value->second;
    }
    return count - 1;
}
}   // namespace f4m_1427b4e10

// @f4 0x1427b4e60
namespace f4m_1427b4e60 {
struct Umbra_Tome;  // Umbra::Tome
class ScrapHeap;

// BSTArray<Umbra::Tome*, BSScrapArrayAllocator>
struct Umbra_TomePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Umbra_TomePtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Umbra_Tome*));
}
}   // namespace f4m_1427b4e60

// @f4 0x1427b4ea0
namespace f4m_1427b4ea0 {
struct BSPrecomputedVisibility_CellVisibilityDataRecord;  // BSPrecomputedVisibility::CellVisibilityDataRecord

// BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>
struct BSPrecomputedVisibility_CellVisibilityDataRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPrecomputedVisibility_CellVisibilityDataRecordArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSPrecomputedVisibility::CellVisibilityDataRecord) */);
}
}   // namespace f4m_1427b4ea0

// @f4 0x1427b4ee0
namespace f4m_1427b4ee0 {
struct BSPreCulledObjects_ObjectRecord;  // BSPreCulledObjects::ObjectRecord

// BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>
struct BSPreCulledObjects_ObjectRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPreCulledObjects_ObjectRecordArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSPreCulledObjects::ObjectRecord) */);
}
}   // namespace f4m_1427b4ee0

// @f4 0x1427b4f20
namespace f4m_1427b4f20 {
struct BSPrecomputedVisibility_MultiCellVisibilityData_PendingDynamicObjectUpdate;  // BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate

// BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate, BSTArrayHeapAllocator>
struct BSPrecomputedVisibility_MultiCellVisibilityData_PendingDynamicObjectUpdateArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPrecomputedVisibility_MultiCellVisibilityData_PendingDynamicObjectUpdateArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate) */);
}
}   // namespace f4m_1427b4f20

// @f4 0x1427b4f60
namespace f4m_1427b4f60 {
struct Umbra_Vector3;  // Umbra::Vector3
class ScrapHeap;

// BSTArray<Umbra::Vector3, BSScrapArrayAllocator>
struct Umbra_Vector3ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Umbra_Vector3ArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(Umbra::Vector3) */);
}
}   // namespace f4m_1427b4f60

// @f4 0x1427b4fa0
namespace f4m_1427b4fa0 {
struct Umbra_Vector3;  // Umbra::Vector3

// BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>
struct Umbra_Vector3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Umbra_Vector3Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(Umbra::Vector3) */);
}
}   // namespace f4m_1427b4fa0

// @f4 0x1427b4fe0
namespace f4m_1427b4fe0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1427b4fe0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1427b4fe0
