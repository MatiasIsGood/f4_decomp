// src/f4staging/f4blk_141ad0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x141adf120
namespace f4m_141adf120 {
struct FreeSoundInfoStack;
struct Object2;

struct FreeSoundInfoStack
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

Object2* FUN_141adf120(FreeSoundInfoStack* apThis)
{
    void* value = apThis->m0;
    Object2* cur = (Object2*)value;
    void* cur2 = value;
    while (cur != 0)
    {
        apThis->m0 = cur->m0;
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, cur2, 0);
        cur = (Object2*)apThis->m0;
        cur2 = apThis->m0;
    }
    return cur;
}
}   // namespace f4m_141adf120

// @f4 0x141adf1e0
namespace f4m_141adf1e0 {
struct Array_141adf1e0;
void FUN_141b11be0(Array_141adf1e0* array); // free
void FUN_141b10fc0(void* member);           // reset

// A small array: storage inline while bit 31 of the header is set.
struct Array_141adf1e0
{
    void* Data() { return (header & 0x80000000) ? (void*)&heap : heap; }

    void Clear()
    {
        if (Data())
        {
            FUN_141b11be0(this);
            count = 0;
        }
        FUN_141b10fc0(&count);
    }

    uint32_t header; // 0x00
    void*    heap;   // 0x08
    uint8_t  unk10[0x18];
    uint32_t count;  // 0x28
};

struct Object_141adf1e0
{
    void FUN_141adf1e0();

    uint8_t         unk00[0x10];
    Array_141adf1e0 array; // 0x10
};

void Object_141adf1e0::FUN_141adf1e0()
{
    array.Clear();
}
}   // namespace f4m_141adf1e0

// @f4 0x141adf220
namespace f4m_141adf220 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void FUN_141b10fc0(BSTArrayBase* apThis);
void FUN_141b11250(BSTArrayHeapAllocator* apThis);

void FUN_141adf220(char* apThis)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	if (pArray->kAlloc.data)
	{
		pArray->kAlloc.Deallocate();
		pArray->kBase.size = 0;
	}
	FUN_141b10fc0(&pArray->kBase);
	FUN_141b11250(&pArray->kAlloc);
}
}   // namespace f4m_141adf220

// @f4 0x141adf2a0
namespace f4m_141adf2a0 {
struct ReferenceBlock
{
    volatile long references;
};

struct SharedBuffer
{
    ReferenceBlock* block;

    void Assign(const SharedBuffer& other);
};

struct BufferView
{
    uint32_t count;
    SharedBuffer buffer;
    void* data;
};

struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline void SharedBuffer::Assign(const SharedBuffer& other)
{
    ReferenceBlock* incoming = other.block;
    ReferenceBlock* previous = block;
    if (incoming != previous)
    {
        if (incoming)
            _InterlockedIncrement(&incoming->references);
        block = incoming;
        if (previous && !_InterlockedDecrement(&previous->references))
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, previous, false);
        }
    }
}

BufferView* FUN_141adf2a0(BufferView* view, const BufferView* other)
{
    view->count = other->count;
    view->buffer.Assign(other->buffer);
    view->data = other->data;
    return view;
}
}   // namespace f4m_141adf2a0

// @f4 0x141adf330
namespace f4m_141adf330 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* status);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct SharedAllocation
{
    volatile long references;
};

struct AllocationRef
{
    SharedAllocation* allocation;

    void Assign(SharedAllocation* replacement)
    {
        SharedAllocation* previous = allocation;
        if (replacement != previous)
        {
            if (replacement)
                _InterlockedIncrement(&replacement->references);
            allocation = replacement;
            if (previous && !_InterlockedDecrement(&previous->references))
            {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, previous, false);
            }
        }
    }
};

struct SharedBuffer
{
    uint32_t size;
    AllocationRef owner;
    void* data;

    SharedBuffer& FUN_141adf330(const SharedBuffer& source);
};

SharedBuffer& SharedBuffer::FUN_141adf330(const SharedBuffer& source)
{
    size = source.size;
    owner.Assign(source.owner.allocation);
    data = source.data;
    return *this;
}
}   // namespace f4m_141adf330

// @f4 0x141adf3c0
namespace f4m_141adf3c0 {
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
// A 32-bit value, a reference-counted pointer at +8 and a pointer-sized value at +0x10; FUN_141adf3c0 is its copy
// assignment: the first value, the pointer as a counted assignment written out (new reference taken before the old
// one is dropped), then the last value; returns *this.
struct ValuePointerValuedf3c0
{
	unsigned int           m_first;   // 00
	NiPointer<NiRefObject> m_object;  // 08
	void*                  m_last;    // 10

	ValuePointerValuedf3c0& FUN_141adf3c0(const ValuePointerValuedf3c0& a_source);
};

ValuePointerValuedf3c0& ValuePointerValuedf3c0::FUN_141adf3c0(const ValuePointerValuedf3c0& a_source)
{
	m_first = a_source.m_first;
	NiRefObject* old = m_object.m_object;
	NiRefObject* object = a_source.m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_last = a_source.m_last;
	return *this;
}
}   // namespace f4m_141adf3c0

// @f4 0x141adf420
namespace f4m_141adf420 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void FUN_141adf640(uint64_t* destination, uint64_t* source);

Object* FUN_141adf420(Object* object, Object* source)
{
    object->unknown000 = source->unknown000;
    FUN_141adf640(&object->unknown008, &source->unknown008);
    object->unknown010 = source->unknown010;
    return object;
}
}   // namespace f4m_141adf420

// @f4 0x141adf460
namespace f4m_141adf460 {
// FUN_141adf460: assigns one record to another, member by member: a 32-bit value, a counted pointer (the new block
// gains a reference first; a block that loses its last reference goes back to the heap) and a 64-bit value. The record,
// the pointer and the block are private stand-ins (the count at +0; fields that are only copied are named by offset);
// MemoryManager::Deallocate is bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct CountedBlock
{
    long refCount;
};

class CountedPointer
{
public:
    CountedPointer& operator=(const CountedPointer& other)
    {
        CountedBlock* ptr = other._ptr;
        CountedBlock* old = _ptr;
        if (ptr != old)
        {
            if (ptr)
                _InterlockedIncrement(&ptr->refCount);
            _ptr = ptr;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                GetMemoryManager().Deallocate(old, false);
        }
        return *this;
    }

    CountedBlock* _ptr;
};

struct SharedRecord
{
    SharedRecord& FUN_141adf460(const SharedRecord& other);

    uint32_t unknown000;
    CountedPointer pointer;
    uint64_t unknown010;
};

SharedRecord& SharedRecord::FUN_141adf460(const SharedRecord& other)
{
    unknown000 = other.unknown000;
    pointer = other.pointer;
    unknown010 = other.unknown010;
    return *this;
}
}   // namespace f4m_141adf460

// @f4 0x141adf4f0
namespace f4m_141adf4f0 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void FUN_141b0f450(MemoryManager* manager, int* state);

Reference* FUN_141adf4f0(Reference* reference, RefCounted** source)
{
    RefCounted* newObject = *source;
    RefCounted* oldObject = reference->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        reference->object = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->refCount) == 0)
            {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                DAT_1438cc980.Deallocate(oldObject, false);
            }
        }
    }
    return reference;
}
}   // namespace f4m_141adf4f0

// @f4 0x141adf560
namespace f4m_141adf560 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void FUN_141b0f450(MemoryManager* manager, int* state);

Reference* FUN_141adf560(Reference* reference, RefCounted** source)
{
    RefCounted* newObject = *source;
    RefCounted* oldObject = reference->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        reference->object = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->refCount) == 0)
            {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                DAT_1438cc980.Deallocate(oldObject, false);
            }
        }
    }
    return reference;
}
}   // namespace f4m_141adf560

// @f4 0x141adf5d0
namespace f4m_141adf5d0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_141adf5d0 {
    volatile long refCount;
};

extern "C" void** FUN_141adf5d0(void** self, RefCounted_141adf5d0* ptr)
{
    RefCounted_141adf5d0* old = reinterpret_cast<RefCounted_141adf5d0*>(*self);
    if (ptr != old) {
        if (ptr != nullptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
        *self = ptr;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, old, false);
            }
        }
    }
    return self;
}
}   // namespace f4m_141adf5d0

// @f4 0x141adf640
namespace f4m_141adf640 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t FUN_141ae5850;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void FUN_141ad94f0(void* payload, void* info, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** FUN_141adf640(SharedBlock** self, SharedBlock** source)
{
    SharedBlock* block = *source;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            FUN_141ad94f0(previous->payload, &FUN_141ae5850, true);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, previous, 0);
        }
    }
    return self;
}
}   // namespace f4m_141adf640

// @f4 0x141adf6c0
namespace f4m_141adf6c0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);


struct SharedPayload;
struct SharedContents
{
    volatile long references;
    uint32_t flags;
    void* allocator;

    SharedPayload* GetPayload()
    {
        return reinterpret_cast<SharedPayload*>(this + 1);
    }
};

struct SharedPointer
{
    SharedContents* contents;
};

void FUN_141ae5850(void* element);
void FUN_141ad94f0(SharedPayload* payload, void (*destroyElement)(void*), bool releaseStorage);

SharedPointer* FUN_141adf6c0(SharedPointer* pointer, SharedContents* replacement)
{
    SharedContents* previous = pointer->contents;
    if (replacement != previous)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->references);
        pointer->contents = replacement;
        if (previous && !_InterlockedDecrement(&previous->references))
        {
            FUN_141ad94f0(previous->GetPayload(), FUN_141ae5850, true);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, previous, false);
        }
    }
    return pointer;
}
}   // namespace f4m_141adf6c0

// @f4 0x141adf740
namespace f4m_141adf740 {
struct RefObject
{
    long refCount;
};

struct RefPointer
{
    RefObject* pointer;
};

void FUN_141ae1100(RefObject* object, int decrement);

RefPointer* FUN_141adf740(RefPointer* target, RefPointer* source)
{
    RefObject* newPointer = source->pointer;
    RefObject* oldPointer = target->pointer;
    if (newPointer != oldPointer)
    {
        if (newPointer != NULL)
            _InterlockedIncrement(&newPointer->refCount);
        target->pointer = newPointer;
        if (oldPointer != NULL)
        {
            if (_InterlockedDecrement(&oldPointer->refCount) == 0)
                FUN_141ae1100(oldPointer, 1);
        }
    }
    return target;
}
}   // namespace f4m_141adf740

// @f4 0x141adf780
namespace f4m_141adf780 {
void FUN_141ae1100(void* obj, int mode);

struct RefPtr {
    void* target;
};

RefPtr* FUN_141adf780(RefPtr* self, void* rdx)
{
    void* rcx = self->target;
    if (rdx != rcx) {
        if (rdx != 0) {
            _InterlockedIncrement((long*)rdx);
        }
        self->target = rdx;
        if (rcx != 0) {
            if (_InterlockedDecrement((long*)rcx) == 0) {
                FUN_141ae1100(rcx, 1);
            }
        }
    }
    return self;
}
}   // namespace f4m_141adf780

// @f4 0x141adf7c0
namespace f4m_141adf7c0 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void FUN_141b0f450(MemoryManager* manager, int* state);

Reference* FUN_141adf7c0(Reference* reference, RefCounted** source)
{
    RefCounted* newObject = *source;
    RefCounted* oldObject = reference->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        reference->object = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->refCount) == 0)
            {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                DAT_1438cc980.Deallocate(oldObject, false);
            }
        }
    }
    return reference;
}
}   // namespace f4m_141adf7c0

// @f4 0x141adf830
namespace f4m_141adf830 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_141adf5d0 {
    volatile long refCount;
};

extern "C" void** FUN_141adf830(void** self, RefCounted_141adf5d0* ptr)
{
    RefCounted_141adf5d0* old = reinterpret_cast<RefCounted_141adf5d0*>(*self);
    if (ptr != old) {
        if (ptr != nullptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
        *self = ptr;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, old, false);
            }
        }
    }
    return self;
}
}   // namespace f4m_141adf830

// @f4 0x141adf8b0
namespace f4m_141adf8b0 {
struct Arg1;
struct Object;

struct Member18_Arg1
{
	char data[0x8];
};

struct Member20_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	Member18_Arg1 k18;
	Member20_Arg1 k20;
	unsigned __int64 u28;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned char u48;
	unsigned char u49;
	unsigned char u4a;
};

struct Member18_Object
{
	char data[0x8];
};

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	Member18_Object k18;
	Member20_Object k20;
	unsigned __int64 u28;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned char u48;
	unsigned char u49;
	unsigned char u4a;
};

void FUN_141b41ed0(void*, void*);

Object* FUN_141adf8b0(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	apThis->u10 = apArg1->u10;
	FUN_141b41ed0(&apThis->k18, &apArg1->k18);
	FUN_141b41ed0(&apThis->k20, &apArg1->k20);
	apThis->u28 = apArg1->u28;
	apThis->u30 = apArg1->u30;
	apThis->u34 = apArg1->u34;
	apThis->u38 = apArg1->u38;
	apThis->u3c = apArg1->u3c;
	apThis->u40 = apArg1->u40;
	apThis->u44 = apArg1->u44;
	apThis->u48 = (unsigned char)apArg1->u48;
	apThis->u49 = (unsigned char)apArg1->u49;
	apThis->u4a = (unsigned char)apArg1->u4a;
	return apThis;
}
}   // namespace f4m_141adf8b0

// @f4 0x141adf940
namespace f4m_141adf940 {
struct Flags_141adf940 {
    uint32_t low31 : 31;
    uint32_t high : 1;
};

struct Node_141adf940 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t field10;
    uint64_t field18;
    uint64_t sub20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t field38;
    Flags_141adf940 field3c;
};

void FUN_141aeabc0(Node_141adf940* self, uint64_t* sub);

Node_141adf940* FUN_141adf940(Node_141adf940* self, Node_141adf940* other)
{
    self->field3c.low31 = other->field3c.low31;
    self->field3c.high = other->field3c.high;
    self->field38 = other->field38;
    self->field10 = other->field10;
    self->field18 = other->field18;
    FUN_141aeabc0(self, &other->sub20);
    memcpy_s(self, 12, other, 12);
    return self;
}
}   // namespace f4m_141adf940

// @f4 0x141adff60
namespace f4m_141adff60 {
extern "C" void FUN_141b11be0(void* self);
extern "C" void FUN_141b10fc0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141adff60 {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint32_t unk10;
};

extern "C" int FUN_141adff60(void* self, Cls_141adff60* obj)
{
    if (obj != nullptr) {
        void* rax;
        if (obj->flags & 0x80000000U) {
            rax = &obj->data;
        } else {
            rax = obj->data;
        }
        if (rax != nullptr) {
            FUN_141b11be0(obj);
            obj->unk10 = 0;
        }
        FUN_141b10fc0(&obj->unk10);
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, obj, false);
    }
    return 1;
}
}   // namespace f4m_141adff60
