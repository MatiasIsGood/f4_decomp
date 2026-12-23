// src/f4staging/f4blk_142750000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <functional>

// @f4 0x14275d010
namespace f4m_14275d010 {
// Intrusive ref-counted smart pointer assignment (refcount at offset 0); frees the old object when its count reaches zero.

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

struct RefCountedObject
{
    volatile long refCount;
};

void FUN_142718050(RefCountedObject* a_object);

struct RefCountedPtr_14275d010
{
    RefCountedObject* ptr;
};

RefCountedPtr_14275d010* FUN_14275d010(RefCountedPtr_14275d010* a_this, RefCountedObject* a_rhs)
{
    RefCountedObject* old = a_this->ptr;
    if (a_rhs != old) {
        if (a_rhs) {
            _InterlockedIncrement(&a_rhs->refCount);
        }
        a_this->ptr = a_rhs;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            FUN_142718050(old);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(old, false);
        }
    }
    return a_this;
}
}   // namespace f4m_14275d010

// @f4 0x14275d080
namespace f4m_14275d080 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** FUN_14275d080(RefCounted** apThis, RefCounted* apObject)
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
}   // namespace f4m_14275d080

// @f4 0x14275d0e0
namespace f4m_14275d0e0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t FUN_142767c00;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void FUN_142753550(void* payload, void* info, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** FUN_14275d0e0(SharedBlock** self, SharedBlock** source)
{
    SharedBlock* block = *source;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            FUN_142753550(previous->payload, &FUN_142767c00, true);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, previous, 0);
        }
    }
    return self;
}
}   // namespace f4m_14275d0e0

// @f4 0x14275d180
namespace f4m_14275d180 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted14275d180 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer14275d180 {
    RefCounted14275d180* object;

    SmartPointer14275d180* FUN_14275d180(const SmartPointer14275d180& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer14275d180* SmartPointer14275d180::FUN_14275d180(const SmartPointer14275d180& other)
{
    RefCounted14275d180* newObject = other.object;
    RefCounted14275d180* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_14275d180

// @f4 0x14275d1c0
namespace f4m_14275d1c0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** FUN_14275d1c0(RefCounted** apThis, RefCounted* apObject)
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
}   // namespace f4m_14275d1c0

// @f4 0x14275d240
namespace f4m_14275d240 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_14275cb80(Counted* object);
void FUN_141b0f450(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* FUN_14275d240(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            FUN_14275cb80(previous);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_14275d240

// @f4 0x14275d2c0
namespace f4m_14275d2c0 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_142703a20(Counted* object);
void FUN_141b0f450(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* FUN_14275d2c0(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            FUN_142703a20(previous);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_14275d2c0

// @f4 0x14275d340
namespace f4m_14275d340 {
// Intrusive ref-counted smart pointer assignment (refcount at offset 0); frees the old object when its count reaches zero.

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

struct RefCountedObject
{
    volatile long refCount;
};

void FUN_142703a20(RefCountedObject* a_object);

struct RefCountedPtr_14275d340
{
    RefCountedObject* ptr;
};

RefCountedPtr_14275d340* FUN_14275d340(RefCountedPtr_14275d340* a_this, RefCountedObject* a_rhs)
{
    RefCountedObject* old = a_this->ptr;
    if (a_rhs != old) {
        if (a_rhs) {
            _InterlockedIncrement(&a_rhs->refCount);
        }
        a_this->ptr = a_rhs;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            FUN_142703a20(old);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(old, false);
        }
    }
    return a_this;
}
}   // namespace f4m_14275d340

// @f4 0x14275d3b0
namespace f4m_14275d3b0 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_14271b7e0(Counted* object);
void FUN_141b0f450(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* FUN_14275d3b0(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            FUN_14271b7e0(previous);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_14275d3b0

// @f4 0x14275d430
namespace f4m_14275d430 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

class Shared_14275d430
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    volatile long refCount;
};

void FUN_14271b7e0(Shared_14275d430* p);

struct Holder_14275d430
{
    Shared_14275d430* shared;
};

Holder_14275d430* FUN_14275d430(Holder_14275d430* self, Shared_14275d430* newShared)
{
    Shared_14275d430* old = self->shared;
    if (newShared != old) {
        if (newShared)
            _InterlockedIncrement(&newShared->refCount);
        self->shared = newShared;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            FUN_14271b7e0(old);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, old, false);
        }
    }
    return self;
}
}   // namespace f4m_14275d430

// @f4 0x14275d4a0
namespace f4m_14275d4a0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** FUN_14275d4a0(RefCounted** apThis, RefCounted* apObject)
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
}   // namespace f4m_14275d4a0

// @f4 0x14275d4f0
namespace f4m_14275d4f0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
};

struct Object
{
	unsigned __int64 u0;
};

void FUN_141334e10(Object*, unsigned __int64);

Object* FUN_14275d4f0(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apArg1->u0;
	apThis->u0 = apThis->u0 & 0xfffffffffffffffe;
	FUN_141334e10(apThis, v0 & 0xfffffffffffffffe);
	apThis->u0 = v0;
	return apThis;
}
}   // namespace f4m_14275d4f0

// @f4 0x14275d530
namespace f4m_14275d530 {
void FUN_1412d07d0(void* apThis);

void* FUN_14275d530(void* apThis)
{
	FUN_1412d07d0(apThis);
	return apThis;
}
}   // namespace f4m_14275d530

// @f4 0x14275d550
namespace f4m_14275d550 {
void FUN_1412d07d0(void*);
void* FUN_14275d550(void* apArg1, void* apArg2)
{
    FUN_1412d07d0(apArg1);
    void* value = *(void**)((uintptr_t)apArg2 + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_14275d550

// @f4 0x14275d580
namespace f4m_14275d580 {
extern "C" void FUN_14275d2c0(void* self, void* other);

struct RefCounted_14275d580 {
    void* vtable;
    volatile long refCount;
};

struct Cls_14275d580 {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    RefCounted_14275d580* unk10;
};

extern "C" Cls_14275d580* FUN_14275d580(Cls_14275d580* self, Cls_14275d580* other)
{
    self->unk00 = other->unk00;
    FUN_14275d2c0(&self->unk08, &other->unk08);
    RefCounted_14275d580* rax = other->unk10;
    RefCounted_14275d580* rcx = self->unk10;
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        self->unk10 = rax;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&rcx->refCount) == 0) {
                typedef void(*Fn_14275d580)(RefCounted_14275d580*, int);
                Fn_14275d580 fn = *reinterpret_cast<Fn_14275d580*>(rcx->vtable);
                fn(rcx, 1);
            }
        }
    }
    return self;
}
}   // namespace f4m_14275d580

// @f4 0x14275d640
namespace f4m_14275d640 {
void FUN_14275cf90(void*, void*);

void* FUN_14275d640(void* apArg1, void* apArg2)
{
    FUN_14275cf90(apArg1, apArg2);
    int32_t value = *(int32_t*)((uint8_t*)apArg2 + 8);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_14275d640

// @f4 0x14275d720
namespace f4m_14275d720 {
extern "C" void FUN_14275d2c0(void* self);

struct RefCounted_14275d720 {
    void* vtable;
    volatile long refCount;
};

struct Cls_14275d720 {
    uint8_t unk00[8];
    RefCounted_14275d720* ptr;
};

extern "C" Cls_14275d720* FUN_14275d720(Cls_14275d720* self, Cls_14275d720* other)
{
    FUN_14275d2c0(self);
    RefCounted_14275d720* rax = other->ptr;
    RefCounted_14275d720* rcx = self->ptr;
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        self->ptr = rax;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&rcx->refCount) == 0) {
                void** vt = static_cast<void**>(rcx->vtable);
                typedef void (*DtorFn)(RefCounted_14275d720*, int);
                DtorFn fn = reinterpret_cast<DtorFn>(vt[0]);
                fn(rcx, 1);
            }
        }
    }
    return self;
}
}   // namespace f4m_14275d720

// @f4 0x14275de00
namespace f4m_14275de00 {
void FUN_14276bc00(void*);

int FUN_14275de00(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    FUN_14276bc00(v1);
    return 1;
}
}   // namespace f4m_14275de00

// @f4 0x14275de20
namespace f4m_14275de20 {
struct Object;
struct Arg1;
struct Type2_0;
struct Type3_0;
class Type4_98;

struct Object
{
	Type2_0* p0;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Type2_0
{
	Type3_0* p0;
};

struct Type3_0
{
	char pad00[0x98];
	Type4_98* p98;
};

class Type4_98
{

public:
	virtual void V0();
	virtual void V1(unsigned __int64);
};



unsigned int FUN_14275de20(Object* apThis, Arg1* apArg1)
{
	apThis->p0->p0->p98->V1(apArg1->u0);
	return 1;
}
}   // namespace f4m_14275de20

// @f4 0x14275de50
namespace f4m_14275de50 {
void FUN_14274baa0(void* target);

int32_t FUN_14275de50(void** owner)
{
    FUN_14274baa0(*owner);
    return true;
}
}   // namespace f4m_14275de50

// @f4 0x14275de70
namespace f4m_14275de70 {
// The callable behind a std::function: slot 2 invokes it with the argument by reference.
struct Callable_14275de70
{
    virtual void unk00();
    virtual void unk01();
    virtual void Invoke(void*& argument); // slot 2
};

struct Function_14275de70
{
    void FUN_14275de70(void* argument);

    uint8_t             unk00[0x18];
    Callable_14275de70* impl; // 0x18
};

// std::function call operator: throws bad_function_call when empty.
void Function_14275de70::FUN_14275de70(void* argument)
{
    if (!impl)
    {
        std::_Xbad_function_call();
    }
    impl->Invoke(argument);
}
}   // namespace f4m_14275de70

// @f4 0x14275dea0
namespace f4m_14275dea0 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void FUN_14275dea0(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace f4m_14275dea0

// @f4 0x14275dec0
namespace f4m_14275dec0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct Object_14275dec0 {
    char pad00[8];
    char member[8];  // 08
};
void FUN_1426f0960(void* member);

// Deletes the object: destroys its member at +8 (FUN_1426f0960), then frees it on the engine heap.
void FUN_14275dec0(void* self, Object_14275dec0* object)
{
    if (object) {
        FUN_1426f0960(object->member);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
}
}   // namespace f4m_14275dec0

// @f4 0x14275df10
namespace f4m_14275df10 {
void FUN_14275d2c0(void*, void*);

bool FUN_14275df10(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_14275d2c0(*(void**)apArg1, apArg3);
    return true;
}
}   // namespace f4m_14275df10

// @f4 0x14275df30
namespace f4m_14275df30 {
void FUN_14275cef0(void*, void*);

bool FUN_14275df30(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_14275cef0(*(void**)apArg1, apArg3);
    return true;
}
}   // namespace f4m_14275df30

// @f4 0x14275df50
namespace f4m_14275df50 {
void FUN_14275d0e0(void*, void*);

bool FUN_14275df50(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_14275d0e0(*(void**)apArg1, apArg3);
    return true;
}
}   // namespace f4m_14275df50
