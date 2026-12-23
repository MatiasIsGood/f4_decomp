// src/f4staging/f4blk_141470000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x141478090
namespace f4m_141478090 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_141478090(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_141478090

// @f4 0x141478190
namespace f4m_141478190 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void FUN_141b41d70(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* FUN_141478190(TargetObject* object, void* context, void** source)
{
    FUN_141b41d70(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    return object;
}
}   // namespace f4m_141478190

// @f4 0x1414781d0
namespace f4m_1414781d0 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_14016f0e0 {
    void* data;
};

struct RefCounted_14016f0e0 {
    volatile long refCount;
};

struct Result_14016f0e0 {
    BSFixedString_14016f0e0 str;
    RefCounted_14016f0e0* ref;
    void* unk10;
};

extern "C" Result_14016f0e0* FUN_1414781d0(Result_14016f0e0* self, void* param_rdx, const void* param_r8, RefCounted_14016f0e0** param_r9)
{
    FUN_141b41d70(&self->str, param_r8);
    self->ref = *param_r9;
    RefCounted_14016f0e0* ref = *param_r9;
    if (ref != nullptr) {
        _InterlockedIncrement(&ref->refCount);
    }
    self->unk10 = param_rdx;
    return self;
}
}   // namespace f4m_1414781d0

// @f4 0x141478340
namespace f4m_141478340 {
void FUN_1426ed160(void* object);

struct Record_141478340 {
    void* object;        // 00
    unsigned int value;  // 08
};

// src: reasoned; copies the object (with a reference, FUN_1426ed160) and the value into the record. Name unknown.
Record_141478340* FUN_141478340(Record_141478340* record, void* const* object, const unsigned int* value)
{
    record->object = *object;
    if (*object) {
        FUN_1426ed160(*object);
    }
    record->value = *value;
    return record;
}
}   // namespace f4m_141478340

// @f4 0x141478380
namespace f4m_141478380 {
extern char DAT_142db5ca8;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_141478380(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142db5ca8;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141478380

// @f4 0x1414783c0
namespace f4m_1414783c0 {
extern char DAT_142db5c78;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_1414783c0(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142db5c78;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1414783c0

// @f4 0x141478400
namespace f4m_141478400 {
extern char DAT_142db5c90;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_141478400(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142db5c90;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141478400

// @f4 0x1414784c0
namespace f4m_1414784c0 {
// The BSTArray constructors, called by placeholder as BSTArray.h says (not declared there yet).
void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);
void FUN_141b10d00(BSTArrayBase* a_array);

// A BSTArray: its heap block and its count, each built by its own constructor.
struct Array_1414784c0
{
	BSTArrayHeapAllocator m_allocator;  // 00
	BSTArrayBase          m_base;       // 10

	Array_1414784c0* Init()
	{
		FUN_141b10fd0(&m_allocator);
		FUN_141b10d00(&m_base);
		return this;
	}
};

// A 32-bit value followed by a BSTArray.
struct CountedArray_1414784c0
{
	int32_t         m_value;  // 00
	Array_1414784c0 m_array;  // 08

	CountedArray_1414784c0* FUN_1414784c0();
};

// Constructor: the value cleared, then the empty array.
CountedArray_1414784c0* CountedArray_1414784c0::FUN_1414784c0()
{
	m_value = 0;
	m_array.Init();
	return this;
}
}   // namespace f4m_1414784c0

// @f4 0x141478500
namespace f4m_141478500 {
void FUN_141478f00(void*, unsigned char);
void FUN_141b10fc0(unsigned char*);
void FUN_141b11250(void*);

void FUN_141478500(void* apArg1)
{
    FUN_141478f00(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_141478500

// @f4 0x1414785c0
namespace f4m_1414785c0 {
// src: reasoned layout: a pointer member at +8 released first
struct Owner_1414785c0 {
    void* unk00;   // 00
    void* member;  // 08
};

void FUN_1414797b0(void* member);
void FUN_141b41e60(Owner_1414785c0* owner);

// src: reasoned; FUN_1414797b0 on the +8 member, then FUN_141b41e60 on the object. Name unknown.
void FUN_1414785c0(Owner_1414785c0* owner)
{
    FUN_1414797b0(owner->member);
    FUN_141b41e60(owner);
}
}   // namespace f4m_1414785c0

// @f4 0x1414785e0
namespace f4m_1414785e0 {
extern "C" {
    void FUN_1414797b0(void* param);
    void FUN_141b41e60(void* self);
}

struct BSFixedStringTarget {
    uint64_t unk_field_0;
    void* unk_field_8;
    uint64_t unk_field_10;
};

void FUN_1414785e0(BSFixedStringTarget* self) {
    self->unk_field_10 = 0;
    
    void* arg_rcx = self->unk_field_8;
    FUN_1414797b0(arg_rcx);

    FUN_141b41e60(self);
}
}   // namespace f4m_1414785e0

// @f4 0x141478680
namespace f4m_141478680 {
extern "C" int FUN_1426ed210(void* self);
extern "C" void FUN_1426ebfa0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_1412d0420_Struct
{
    void* unk00;
};

extern "C" void FUN_141478680(FUN_1412d0420_Struct* self)
{
    void* ptr = self->unk00;
    if (ptr == nullptr) {
        return;
    }
    if (FUN_1426ed210(ptr) != 0) {
        return;
    }
    FUN_1426ebfa0(ptr);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
}
}   // namespace f4m_141478680

// @f4 0x1414786e0
namespace f4m_1414786e0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1414786e0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1414786e0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1414786e0

// @f4 0x141478700
namespace f4m_141478700 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_141478700();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_141478700()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_141478700

// @f4 0x141478720
namespace f4m_141478720 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_141478720();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_141478720()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_141478720

// @f4 0x141478770
namespace f4m_141478770 {
void FUN_141478f00(void* array, bool flag);
void FUN_141b10fc0(void* base);       // BSTArrayBase's destructor
void FUN_141b11250(void* allocator);  // BSTArrayHeapAllocator's destructor

struct Array_141478770 {
    char allocator[0x10];  // 00
    char base[8];          // 10
};

struct Object_141478770 {
    void* unk00;            // 00
    Array_141478770 array;  // 08
};

// src: reasoned; clears the +8 array (FUN_141478f00), then destroys its parts. Name unknown.
void FUN_141478770(Object_141478770* object)
{
    Array_141478770* array = &object->array;
    FUN_141478f00(array, true);
    FUN_141b10fc0(array->base);
    FUN_141b11250(array);
}
}   // namespace f4m_141478770

// @f4 0x1414787b0
namespace f4m_1414787b0 {
uint64_t FUN_141b41ed0();
uint64_t FUN_1414797b0(uint64_t);
struct InterlockedWord4At0 {
    volatile long value;
};

uint64_t FUN_1414787b0(uint64_t arg1, uint64_t arg2)
{
    FUN_141b41ed0();
    const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    const uint64_t value251 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value211 == value251)) {
        if (!(value211 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At0*>(value211)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value211;
        FUN_1414797b0(value251);
    }
    const uint64_t value511 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value511;
    return arg1;
}
}   // namespace f4m_1414787b0

// @f4 0x141478800
namespace f4m_141478800 {
struct Counted_141478800 {
    volatile long refCount;  // 00
};

void FUN_1414797b0(void* member);

struct Pointer_141478800 {
    Counted_141478800* object;  // 00
};

// src: reasoned; assigns the other pointer (taking a reference, releasing the old one through FUN_1414797b0). Name unknown.
Pointer_141478800* FUN_141478800(Pointer_141478800* pointer, const Pointer_141478800* other)
{
    Counted_141478800* incoming = other->object;
    Counted_141478800* old = pointer->object;
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        pointer->object = incoming;
        FUN_1414797b0(old);
    }
    return pointer;
}
}   // namespace f4m_141478800

// @f4 0x141478830
namespace f4m_141478830 {
struct RefObject
{
    long refCount;
};

struct RefPtr
{
    RefObject* object;
};

void FUN_1414797b0(RefObject* object);

RefPtr* FUN_141478830(RefPtr* self, RefObject* source)
{
    RefObject* previous = self->object;
    if (source != previous)
    {
        if (source != NULL)
            _InterlockedIncrement(&source->refCount);
        self->object = source;
        FUN_1414797b0(previous);
    }
    return self;
}
}   // namespace f4m_141478830

// @f4 0x141478990
namespace f4m_141478990 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_1414797b0(void*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);

void* FUN_141478990(Object* apArg1, int apArg2)
{
    apArg1->m10 = 0;
    FUN_1414797b0(apArg1->m8, apArg2);
    FUN_141b41e60(apArg1);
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
}   // namespace f4m_141478990

// @f4 0x141478a00
namespace f4m_141478a00 {
extern "C" int FUN_1426ed210(void* self);
extern "C" void FUN_1426ebfa0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_1412e9d00 {
    void* ptr;
};

extern "C" Cls_1412e9d00* FUN_141478a00(Cls_1412e9d00* self, uint32_t flags)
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
}   // namespace f4m_141478a00

// @f4 0x141478ab0
namespace f4m_141478ab0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_1a42f860 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_1a42f860* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_1a42f860* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_1a42f860* CachedErrorMessageImpl_1a42f860::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_141478ab0

// @f4 0x141478b20
namespace f4m_141478b20 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_256019cf {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_256019cf* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_256019cf* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_256019cf* CachedErrorMessageImpl_256019cf::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_141478b20

// @f4 0x141478b90
namespace f4m_141478b90 {
// Scalar deleting destructor of CachedErrorMessageImpl<lambda>.  // src: PDB 1.10.155
// Layout of the cached error message object.  // src: PDB 1.10.155
struct CachedErrorMessage
{
    const void* vftable;      // +0x00
    const char* Message;      // +0x08
    void* sCachedValue;       // +0x10 - BSFixedString is one pointer wide
};

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern "C" {
void FUN_141b41e60(void* self);                        // BSFixedString destructor  // src: PDB 1.10.155
void FUN_14270a140(CachedErrorMessage* self);          // ICachedErrorMessage destructor  // src: PDB 1.10.155
void FUN_141b0f450(void* buffer, unsigned* fence);     // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void FUN_141b0f2e0(void* buffer, void* p, bool free);  // MemoryManager::Deallocate  // src: PDB 1.10.155
}

CachedErrorMessage* FUN_141478b90(CachedErrorMessage* self, int flags)
{
    FUN_141b41e60(&self->sCachedValue);
    FUN_14270a140(self);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141478b90

// @f4 0x141478c00
namespace f4m_141478c00 {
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

void* FUN_141478c00(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141478c00

// @f4 0x141478c50
namespace f4m_141478c50 {
extern "C" void FUN_141478f00(void* self, uint8_t flag);
extern "C" void FUN_141b10fc0(void* self);
extern "C" void FUN_141b11250(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, uint8_t flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void* FUN_141478c50(void* self, uint32_t flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_141478f00(p + 8, 1);
    FUN_141b10fc0(p + 0x18);
    FUN_141b11250(p + 8);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141478c50

// @f4 0x141478cd0
namespace f4m_141478cd0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
    uint8_t pad18[0x10];
    unsigned char m28; // +0x28
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142d2a260[];
extern unsigned char DAT_142db5ba8[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145add3c8;
void* FUN_141477500(void*, void (*)(), unsigned char);
void FUN_141479610();
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_141478cd0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142db5ba8;
    FUN_141477500(&apArg1->m28, FUN_141479610, 1);
    if (apArg1->m10 != 0)
    {
        Object2* value2 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value2->vf0(1);
        }
    }
    apArg1->m0 = DAT_142d2a260;
    DAT_145add3c8 = 0;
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
}   // namespace f4m_141478cd0

// @f4 0x141478d80
namespace f4m_141478d80 {
// src: reasoned name (BSTArray<T, BSTArrayHeapAllocator>::push_back(T&&) shape): appends a 16-byte entry by moving
// it out of the source (its owning pointer is cleared; the 32-bit value is copied).

struct OwnedObject141478d80;

// An owning pointer that moves (the source is cleared).
struct OwnedPtr141478d80
{
    OwnedPtr141478d80(OwnedPtr141478d80&& rhs) : ptr(rhs.ptr) { rhs.ptr = 0; }

    OwnedObject141478d80* ptr;
};

struct Entry141478d80
{
    Entry141478d80(Entry141478d80&& rhs)
        : object(static_cast<OwnedPtr141478d80&&>(rhs.object)), value(rhs.value) {}

    OwnedPtr141478d80 object;   // 00
    uint32_t value;             // 08
};

class EntryArray141478d80 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t push_back(Entry141478d80&& entry);
};

uint32_t EntryArray141478d80::push_back(Entry141478d80&& entry)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(Entry141478d80));
    ::new ((void*)&((Entry141478d80*)data)[index]) Entry141478d80(static_cast<Entry141478d80&&>(entry));
    return index;
}
}   // namespace f4m_141478d80

// @f4 0x141478df0
namespace f4m_141478df0 {
struct BSTTupleBSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountInt;  // BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>

// BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>, BSTArrayHeapAllocator>
struct BSTTupleBSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountIntArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountIntArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>) */);
}
}   // namespace f4m_141478df0

// @f4 0x141478e30
namespace f4m_141478e30 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct EntryAllocator
{
    void* FUN_141478e30(uint32_t count);
};

void* EntryAllocator::FUN_141478e30(uint32_t count)
{
    const size_t entrySize = 24;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, count * entrySize, 0, false);
}
}   // namespace f4m_141478e30

// @f4 0x141478f00
namespace f4m_141478f00 {
struct Entry {
    void* ptr;
    uint64_t unk08;
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_141478f00(bool freeMem);
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
int FUN_1426ed210(void* p);
void FUN_1426ebfa0(void* p);
void FUN_141b0f450(void* a, void* b);

static inline void FreeMemory(void* ptr)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(ptr, false);
}

void EntryArray::FUN_141478f00(bool freeMem)
{
    Entry* e = (Entry*)data;
    if (e) {
        uint32_t count = size;
        if (count) {
            uint64_t n = count;
            do {
                void* p = e->ptr;
                if (p) {
                    if (FUN_1426ed210(p) == 0) {
                        FUN_1426ebfa0(p);
                        FreeMemory(p);
                    }
                }
                ++e;
                --n;
            } while (n != 0);
        }
        if (freeMem) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141478f00

// @f4 0x141478ff0
namespace f4m_141478ff0 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void FUN_141b41d70(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void FUN_141478ff0(TargetObject* object, void* value, void* context, void** source)
{
    if (object == NULL)
        return;
    FUN_141b41d70(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    object->unknown010 = value;
}
}   // namespace f4m_141478ff0
