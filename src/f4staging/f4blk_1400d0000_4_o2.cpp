// src/f4staging/f4blk_1400d0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1400d4020
namespace f4m_1400d4020 {
extern "C" void FUN_1400b2340(void* a);
class ExtraRoomRefData { public: virtual void f() {} char pad[8]; };
class BSExtraData { public: virtual void g() {} char pad[8]; };
void FUN_1400d4020(char* self)
{
    ((ExtraRoomRefData*)self)->ExtraRoomRefData::ExtraRoomRefData();
    FUN_1400b2340(self);
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
}
}   // namespace f4m_1400d4020

// @f4 0x1400d4080
namespace f4m_1400d4080 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Extra data attached to a form reference.  src: RTTI (vtable)
class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint8_t type;
};

// A BSTArray whose element type needs no destruction.
struct FUN_1400d4080_Array_1400d4080 {
    ~FUN_1400d4080_Array_1400d4080()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An extra data entry holding a BSTArray.
class FUN_1400d4080_ExtraData_1400d4080 : public BSExtraData {
public:
    FUN_1400d4080_Array_1400d4080 array;
};

void FUN_1400d4080(FUN_1400d4080_ExtraData_1400d4080* data)
{
    data->array.~FUN_1400d4080_Array_1400d4080();
    data->BSExtraData::~BSExtraData();
}
}   // namespace f4m_1400d4080

// @f4 0x1400d40d0
namespace f4m_1400d40d0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two reference-counted pointers; FUN_1400d40d0 releases them last to first.
struct PointerSetd40d0
{
	NiPointer<NiRefObject> m_first;  // 00
	NiPointer<NiRefObject> m_second;  // 08

	void FUN_1400d40d0();
};

void PointerSetd40d0::FUN_1400d40d0()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_1400d40d0

// @f4 0x1400d4120
namespace f4m_1400d4120 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* FUN_1400d4120(uint64_t size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 16, true);
}
}   // namespace f4m_1400d4120

// @f4 0x1400d41d0
namespace f4m_1400d41d0 {
struct RefObject {
    void** vtable;
    int field_08;
};

struct RefHolder {
    RefObject* object;
};

// Assigns a reference-counted pointer, releasing the previous target.
RefHolder* FUN_1400d41d0(RefHolder* holder, RefObject* value) {
    RefObject* old = holder->object;
    if (value != old) {
        if (value) {
            _InterlockedIncrement(reinterpret_cast<long*>(&value->field_08));
        }
        holder->object = value;
        if (old) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&old->field_08)) == 0) {
                reinterpret_cast<void (*)(RefObject*, int)>(old->vtable[0])(old, 1);
            }
        }
    }
    return holder;
}
}   // namespace f4m_1400d41d0

// @f4 0x1400d4210
namespace f4m_1400d4210 {
extern "C" {
uint32_t FUN_141b22460(void* object);
void FUN_141b0f450(void* manager, uint32_t* state);
void FUN_141b0f2e0(void* manager, void* object, uint32_t flags);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

// src: reasoned name from the reference count update and zero-count cleanup.
void** AssignIntrusiveReference(void** reference, void* replacement)
{
    void* previous = *reference;
    if (replacement != previous) {
        if (replacement) {
            _InterlockedIncrement(reinterpret_cast<long*>(
                static_cast<unsigned char*>(replacement) + 4));
        }

        *reference = replacement;
        if (previous && FUN_141b22460(previous) == 0) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, previous, 0);
        }
    }

    return reference;
}
}   // namespace f4m_1400d4210

// @f4 0x1400d4280
namespace f4m_1400d4280 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** FUN_1400d4280(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (apObject != pOld)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_1400d4280

// @f4 0x1400d42c0
namespace f4m_1400d42c0 {
// Intrusive ref-counted smart pointer assignment (refcount at offset 0); frees the old object when its count reaches zero.

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

struct RefCountedObject
{
    volatile long refCount;
};

void FUN_1401bdc10(RefCountedObject* a_object);

struct RefCountedPtr
{
    RefCountedObject* ptr;
};

RefCountedPtr* FUN_1400d42c0(RefCountedPtr* a_this, RefCountedObject* a_rhs)
{
    RefCountedObject* old = a_this->ptr;
    if (a_rhs != old) {
        if (a_rhs) {
            _InterlockedIncrement(&a_rhs->refCount);
        }
        a_this->ptr = a_rhs;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            FUN_1401bdc10(old);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(old, false);
        }
    }
    return a_this;
}
}   // namespace f4m_1400d42c0

// @f4 0x1400d4330
namespace f4m_1400d4330 {
struct RefObject
{
    virtual void unknown000(uint32_t decrement) = 0;
    uint8_t unknown008[0x28];
    long refCount;
};

struct RefPointerSlot
{
    RefObject* pointer;
};

RefPointerSlot* FUN_1400d4330(RefPointerSlot* self, RefObject* next)
{
    RefObject* previous = self->pointer;
    if (next != previous)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->refCount);
        self->pointer = next;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->refCount) == 0)
                previous->unknown000(1);
        }
    }
    return self;
}
}   // namespace f4m_1400d4330

// @f4 0x1400d4370
namespace f4m_1400d4370 {
struct SharedPayload
{
    void* data;
};

struct SharedAllocation
{
    long references;
    SharedPayload payload;
};

struct SharedPointer
{
    SharedAllocation* allocation;

    SharedPointer& FUN_1400d4370(const SharedPointer& source);
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b41e60(SharedPayload* payload);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

SharedPointer& SharedPointer::FUN_1400d4370(const SharedPointer& source)
{
    SharedAllocation* incoming = source.allocation;
    SharedAllocation* previous = allocation;
    if (incoming != previous)
    {
        if (incoming)
        {
            _InterlockedIncrement(&incoming->references);
        }
        allocation = incoming;
        if (previous && _InterlockedDecrement(&previous->references) == 0)
        {
            FUN_141b41e60(&previous->payload);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, previous, false);
        }
    }
    return *this;
}
}   // namespace f4m_1400d4370

// @f4 0x1400d43f0
namespace f4m_1400d43f0 {
extern "C" {
void FUN_141b41e60(void* payload);
void FUN_141b0f450(void* allocator, uint32_t* state);
void FUN_141b0f2e0(void* allocator, void* block, uint32_t flags);

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

// src: reasoned name from reference counting and allocator calls
long** AssignRefCountedBlock(long** slot, long* replacement)
{
    long* previous = *slot;
    if (replacement != previous) {
        if (replacement)
            _InterlockedIncrement(replacement);

        *slot = replacement;

        if (previous && _InterlockedDecrement(previous) == 0) {
            FUN_141b41e60(previous + 2);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

            FUN_141b0f2e0(&DAT_1438cc980, previous, 0);
        }
    }
    return slot;
}
}   // namespace f4m_1400d43f0

// @f4 0x1400d4460
namespace f4m_1400d4460 {
struct Counted { void* vtbl; volatile long refs; };
struct Holder { Counted* ptr; };
Holder* FUN_1400d4460(Holder* self, Holder* src) {
    Counted* n = src->ptr;
    Counted* o = self->ptr;
    if (n == o) return self;
    if (n) _InterlockedIncrement(&n->refs);
    self->ptr = n;
    if (o && _InterlockedDecrement(&o->refs) == 0) {
        void** vt = (void**)o->vtbl;
        ((void(*)(Counted*, int))vt[0])(o, 1);
    }
    return self;
}
}   // namespace f4m_1400d4460

// @f4 0x1400d44c0
namespace f4m_1400d44c0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_1400d44c0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1400d44c0

// @f4 0x1400d4500
namespace f4m_1400d4500 {
struct Counted { void* vtbl; char pad[0x28]; volatile long refs; };
struct Holder { Counted* ptr; };
Holder* FUN_1400d4500(Holder* self, Counted* n) {
    Counted* o = self->ptr;
    if (o == n) return self;
    if (n) _InterlockedIncrement(&n->refs);
    self->ptr = n;
    if (o && _InterlockedDecrement(&o->refs) == 0) {
        void** vt = (void**)o->vtbl;
        ((void(*)(Counted*, int))vt[0])(o, 1);
    }
    return self;
}
}   // namespace f4m_1400d4500
