// src/f4staging/f4blk_1407e0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1407e4030
namespace f4m_1407e4030 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_1407e4030(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1407e4030

// @f4 0x1407e4070
namespace f4m_1407e4070 {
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
RefCell42a* FUN_1407e4070(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_1407e4070

// @f4 0x1407e4270
namespace f4m_1407e4270 {
extern "C" void FUN_1407de5a0(void* a, void* b, void* c, float d, void* e, uint8_t f, uint8_t g);
extern "C" bool FUN_1407d3ef0(void* a, void* b);
extern "C" void FUN_1407d3920(void* a, void* b, void* c);
extern "C" void* DAT_1458d0ab0;
extern "C" void* DAT_145a57a20;
extern "C" uint8_t DAT_146723080;

struct Cls_1407e4270 {
    void* unk00;
    float unk08;
    uint8_t unk0c[0xc];
    uint8_t unk18;
    uint8_t unk19;
};

struct Vtbl_1407e4270 {
    uint8_t unk00[0x20];
    void* (*unk20)(void*);
    uint8_t unk28[0x28];
    void* (*unk50)(void*);
};

struct Obj_1407e4270 {
    Vtbl_1407e4270* vtbl;
};

struct Obj2_1407e4270 {
    uint8_t unk00[0x138];
    void* unk138;
};

struct Vtbl2_1407e4270 {
    uint8_t unk00[0x10];
    void* (*unk10)(void*);
};

extern "C" int FUN_1407e4270(Cls_1407e4270* self, Obj_1407e4270* obj)
{
    void* r = obj->vtbl->unk50(obj);
    void* rdi = r;
    if (r != nullptr) {
        void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x138);
        if (p != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(p);
            void* type = reinterpret_cast<void*(*)(void*)>(vtbl[2])(p);
            if (type == &DAT_146723080) {
                uint8_t b19 = self->unk19;
                void* r8 = self->unk00;
                void* rcx = DAT_1458d0ab0;
                float xmm3 = self->unk08;
                uint8_t b18 = self->unk18;
                void* rax = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10);
                FUN_1407de5a0(rcx, rdi, r8, xmm3, rax, b18, b19);
                return 0;
            }
        }
    } else {
        void* rax = self->unk00;
        if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0xa8) != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(obj);
            void* r = reinterpret_cast<void*(*)(void*)>(vtbl[4])(obj);
            void* rdi2 = r;
            if (FUN_1407d3ef0(DAT_145a57a20, r)) {
                void* r8 = self->unk00;
                void* rcx = DAT_145a57a20;
                r8 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r8) + 0xa8);
                FUN_1407d3920(rcx, rdi2, r8);
            }
        }
    }
    return 0;
}
}   // namespace f4m_1407e4270

// @f4 0x1407e4380
namespace f4m_1407e4380 {
class DispatchInterface1407e4380_f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1407e4380_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_1407d3ef0(uint64_t, uint64_t);
uint64_t FUN_1407d3c70(uint64_t, uint64_t);
uint64_t FUN_1407df1d0(uint64_t, uint64_t);

extern uint64_t DAT_145a57a20;
extern uint64_t DAT_1458d0ab0;

uint32_t FUN_1407e4380(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1407e4380_f*>(arg2)->Invoke();
    if (!(callResult1 == 0)) {
        const uint64_t value3 = DAT_1458d0ab0;
        const uint64_t callResult2 = FUN_1407df1d0(value3, callResult1);
        return 0;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface1407e4380_34*>(arg2)->Invoke();
    const uint64_t value5 = DAT_145a57a20;
    const uint64_t callResult3 = FUN_1407d3ef0(value5, callResult2);
    if (!(static_cast<uint8_t>(callResult3) == 0)) {
        const uint64_t value7 = DAT_145a57a20;
        FUN_1407d3c70(value7, callResult2);
        return 0;
    }
    return 0;
}
}   // namespace f4m_1407e4380

// @f4 0x1407e43f0
namespace f4m_1407e43f0 {
// Destroys a holder of one counted reference (releasing it) and, when bit 0 of the flags is set, frees the holder to
// the game heap; returns the holder.

class NiRefObject  // src: RTTI
{
public:
	virtual void Unk00();
	virtual void DeleteThis();

	long refCount;  // 08
};

struct MemoryManager
{
	void FUN_141b0f450(int32_t* a_state);
	void FUN_141b0f2e0(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct RefHolder
{
	RefHolder* FUN_1407e43f0(uint32_t a_flags);

	NiRefObject* object;  // 00
};

RefHolder* RefHolder::FUN_1407e43f0(uint32_t a_flags)
{
	NiRefObject* held = object;
	if (held && _InterlockedDecrement(&held->refCount) == 0)
		held->DeleteThis();
	if (a_flags & 1) {
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
		DAT_1438cc980.FUN_141b0f2e0(this, false);
	}
	return this;
}
}   // namespace f4m_1407e43f0

// @f4 0x1407e4460
namespace f4m_1407e4460 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct RefCounted {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct Holder {
    RefCounted* object;
};

// Releases the held object, then frees the holder when the low flag bit is set.
Holder* FUN_1407e4460(Holder* holder, uint32_t flags)
{
    RefCounted* object = holder->object;
    if (object) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            object->DeleteThis();
    }

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, holder, 0);
    }

    return holder;
}
}   // namespace f4m_1407e4460

// @f4 0x1407e44d0
namespace f4m_1407e44d0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct RefCounted {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct Holder {
    RefCounted* object;
};

// Releases the held object, then frees the holder when the low flag bit is set.
Holder* FUN_1407e44d0(Holder* holder, uint32_t flags)
{
    RefCounted* object = holder->object;
    if (object) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            object->DeleteThis();
    }

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, holder, 0);
    }

    return holder;
}
}   // namespace f4m_1407e44d0

// @f4 0x1407e4540
namespace f4m_1407e4540 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct RefCounted {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct Holder {
    RefCounted* object;
};

// Releases the held object, then frees the holder when the low flag bit is set.
Holder* FUN_1407e4540(Holder* holder, uint32_t flags)
{
    RefCounted* object = holder->object;
    if (object) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            object->DeleteThis();
    }

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, holder, 0);
    }

    return holder;
}
}   // namespace f4m_1407e4540

// @f4 0x1407e45b0
namespace f4m_1407e45b0 {
// Deleting destructor of the actor-handle to wading-water-data map: removes all entries, frees the bucket table and
// frees the map to the game heap when asked to.  src: RTTI (vtable name)

class Actor;            // src: RTTI
class WadingWaterData;  // src: RTTI

template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle;  // src: RTTI

template <class T, class Handle>
class BSPointerHandle;  // src: RTTI

template <class T>
class NiTPointerAllocator;  // src: RTTI

struct MemoryManager
{
	void FUN_141b0f450(int32_t* a_state);
	void FUN_141b0f2e0(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b3d920(void* a_memory);  // NiFree

template <class Allocator, class Key, class Value>
class NiTMapBase  // src: RTTI
{
public:
	NiTMapBase() {}

	virtual ~NiTMapBase()
	{
		FUN_1407e5aa0();
		FUN_141b3d920(hashTable);
	}

	static void operator delete(void* a_memory)
	{
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
		DAT_1438cc980.FUN_141b0f2e0(a_memory, false);
	}

	void FUN_1407e5aa0();  // RemoveAll

	uint32_t hashSize;   // 08
	uint32_t unk0C;      // 0C
	void** hashTable;    // 10
	uint32_t count;      // 18
	uint32_t unk1C;      // 1C
};

// Instantiating the constructor emits the vtable and with it the deleting destructor.
template NiTMapBase<NiTPointerAllocator<uint64_t>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >,
                    WadingWaterData*>::NiTMapBase();
}   // namespace f4m_1407e45b0

// @f4 0x1407e4620
namespace f4m_1407e4620 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d02ae8[];
extern unsigned char DAT_142d02b28[];
extern unsigned char DAT_1438cc980[];
void* FUN_1407e5aa0(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b3d920(void*);

void* FUN_1407e4620(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d02b28;
    FUN_1407e5aa0(apArg1);
    apArg1->m0 = DAT_142d02ae8;
    FUN_1407e5aa0(apArg1);
    FUN_141b3d920(apArg1->m10);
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
}   // namespace f4m_1407e4620

// @f4 0x1407e46a0
namespace f4m_1407e46a0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1407d3210(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1407e46a0(void* object, uint32_t flags)
{
    FUN_1407d3210(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407e46a0

// @f4 0x1407e4700
namespace f4m_1407e4700 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1407dc230(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1407e4700(void* object, uint32_t flags)
{
    FUN_1407dc230(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407e4700

// @f4 0x1407e4760
namespace f4m_1407e4760 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1407dc5d0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1407e4760(void* object, uint32_t flags)
{
    FUN_1407dc5d0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407e4760

// @f4 0x1407e47c0
namespace f4m_1407e47c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1407db690(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1407e47c0(void* object, uint32_t flags)
{
    FUN_1407db690(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407e47c0

// @f4 0x1407e4820
namespace f4m_1407e4820 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1407db9b0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1407e4820(void* object, uint32_t flags)
{
    FUN_1407db9b0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407e4820

// @f4 0x1407e4880
namespace f4m_1407e4880 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1407e4880(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_1407e4880

// @f4 0x1407e4930
namespace f4m_1407e4930 {
// The same machine code as BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>::Add(NiPointer<NiAVObject>&) (0x140174a10); the declarations below are named after that copy's types.

// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class NiAVObject : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : object(other.object)
    {
        T* pointer = other.object;
        if (pointer) {
            pointer->IncRefCount();
        }
        object = pointer;
    }

    T* object;
};

// BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>
struct NiAVObjectNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1407e4930(const NiPointer<NiAVObject>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t NiAVObjectNiPtrArray::FUN_1407e4930(const NiPointer<NiAVObject>& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<NiAVObject>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<NiAVObject>*>(data)[index]) NiPointer<NiAVObject>(item);
    }
    return index;
}
}   // namespace f4m_1407e4930

// @f4 0x1407e49a0
namespace f4m_1407e49a0 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class TESWaterDisplacement : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : object(other.object)
    {
        T* pointer = other.object;
        if (pointer) {
            pointer->IncRefCount();
        }
        object = pointer;
    }

    T* object;
};

// BSTArray<NiPointer<TESWaterDisplacement>, BSTArrayHeapAllocator>
struct TESWaterDisplacementNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<TESWaterDisplacement>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t TESWaterDisplacementNiPtrArray::Add(const NiPointer<TESWaterDisplacement>& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<TESWaterDisplacement>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<TESWaterDisplacement>*>(data)[index]) NiPointer<TESWaterDisplacement>(item);
    }
    return index;
}
}   // namespace f4m_1407e49a0

// @f4 0x1407e4a10
namespace f4m_1407e4a10 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class TESWaterNormals : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : object(other.object)
    {
        T* pointer = other.object;
        if (pointer) {
            pointer->IncRefCount();
        }
        object = pointer;
    }

    T* object;
};

// BSTArray<NiPointer<TESWaterNormals>, BSTArrayHeapAllocator>
struct TESWaterNormalsNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<TESWaterNormals>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t TESWaterNormalsNiPtrArray::Add(const NiPointer<TESWaterNormals>& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<TESWaterNormals>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<TESWaterNormals>*>(data)[index]) NiPointer<TESWaterNormals>(item);
    }
    return index;
}
}   // namespace f4m_1407e4a10

// @f4 0x1407e4a80
namespace f4m_1407e4a80 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class TESWaterReflections : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : object(other.object)
    {
        T* pointer = other.object;
        if (pointer) {
            pointer->IncRefCount();
        }
        object = pointer;
    }

    T* object;
};

// BSTArray<NiPointer<TESWaterReflections>, BSTArrayHeapAllocator>
struct TESWaterReflectionsNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<TESWaterReflections>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t TESWaterReflectionsNiPtrArray::Add(const NiPointer<TESWaterReflections>& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<TESWaterReflections>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<TESWaterReflections>*>(data)[index]) NiPointer<TESWaterReflections>(item);
    }
    return index;
}
}   // namespace f4m_1407e4a80

// @f4 0x1407e4af0
namespace f4m_1407e4af0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1407e4af0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1407e4af0

// @f4 0x1407e4b50
namespace f4m_1407e4b50 {
extern void* DAT_142c4a948;
extern uint32_t __fastcall FUN_141b10d80(void* pBase, void* pFunctor, uint32_t capacity, uint32_t elemSize);

struct Functor_1407e4b50 {
    void* m_o0;
    void* m_o8;
};

struct RefObj_1407e4b50 {
    uint8_t m_o0[8];
    long m_o8;
};

struct Array_1407e4b50 {
    RefObj_1407e4b50** m_o0;
    uint32_t m_o8;
    uint32_t m_oC;
    uint8_t m_o10[8];
};

struct Obj_1407e4b50 {
    uint8_t m_o0[0x1a0];
    Array_1407e4b50 m_o1a0;
};

void __fastcall FUN_1407e4b50(Obj_1407e4b50* pThis, RefObj_1407e4b50* pItem) {
    Array_1407e4b50* pArr = &pThis->m_o1a0;
    Functor_1407e4b50 functor;
    functor.m_o0 = &DAT_142c4a948;
    functor.m_o8 = pArr;
    uint32_t idx = FUN_141b10d80(pArr->m_o10, &functor, pArr->m_o8, 8);
    if (idx != 0xFFFFFFFF) {
        RefObj_1407e4b50** pDst = pArr->m_o0 + idx;
        if (pDst) {
            *pDst = pItem;
            if (pItem) {
                _InterlockedIncrement(&pItem->m_o8);
            }
        }
    }
}
}   // namespace f4m_1407e4b50

// @f4 0x1407e4bc0
namespace f4m_1407e4bc0 {
struct NiPointerTESWaterDisplacement;  // NiPointer<TESWaterDisplacement>

// BSTArray<NiPointer<TESWaterDisplacement>, BSTArrayHeapAllocator>
struct NiPointerTESWaterDisplacementArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerTESWaterDisplacementArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<TESWaterDisplacement>) */);
}
}   // namespace f4m_1407e4bc0

// @f4 0x1407e4c00
namespace f4m_1407e4c00 {
struct NiPointerTESWaterNormals;  // NiPointer<TESWaterNormals>

// BSTArray<NiPointer<TESWaterNormals>, BSTArrayHeapAllocator>
struct NiPointerTESWaterNormalsArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerTESWaterNormalsArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<TESWaterNormals>) */);
}
}   // namespace f4m_1407e4c00

// @f4 0x1407e4c40
namespace f4m_1407e4c40 {
struct NiPointerTESWaterObject;  // NiPointer<TESWaterObject>

// BSTArray<NiPointer<TESWaterObject>, BSTArrayHeapAllocator>
struct NiPointerTESWaterObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerTESWaterObjectArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<TESWaterObject>) */);
}
}   // namespace f4m_1407e4c40

// @f4 0x1407e4c80
namespace f4m_1407e4c80 {
struct NiPointerTESWaterReflections;  // NiPointer<TESWaterReflections>

// BSTArray<NiPointer<TESWaterReflections>, BSTArrayHeapAllocator>
struct NiPointerTESWaterReflectionsArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerTESWaterReflectionsArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<TESWaterReflections>) */);
}
}   // namespace f4m_1407e4c80

// @f4 0x1407e4cc0
namespace f4m_1407e4cc0 {
struct NiPoint2;  // NiPoint2

// BSTArray<NiPoint2, BSTArrayHeapAllocator>
struct NiPoint2Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPoint2Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPoint2) */);
}
}   // namespace f4m_1407e4cc0

// @f4 0x1407e4d40
namespace f4m_1407e4d40 {
struct RefBase_1407e4d40 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_1407e4d40 {
    RefBase_1407e4d40* obj;
};
struct Elem16_1407e4d40 {
    RefBase_1407e4d40* obj;
    uint64_t unk08;
};

struct ScrapArr_1407e4d40 {
    Elem8_1407e4d40* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_1407e4d40(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1407e4d40::FUN_1407e4d40(bool freeMem) {
    Elem8_1407e4d40* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            FUN_141b111f0();
        }
        size = 0;
    }
}
}   // namespace f4m_1407e4d40

// @f4 0x1407e4dc0
namespace f4m_1407e4dc0 {
struct RefBase_1407e4dc0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_1407e4dc0 {
    RefBase_1407e4dc0* obj;
};
struct Elem16_1407e4dc0 {
    RefBase_1407e4dc0* obj;
    uint64_t unk08;
};

struct ScrapArr_1407e4dc0 {
    Elem8_1407e4dc0* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_1407e4dc0(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1407e4dc0::FUN_1407e4dc0(bool freeMem) {
    Elem8_1407e4dc0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            FUN_141b111f0();
        }
        size = 0;
    }
}
}   // namespace f4m_1407e4dc0

// @f4 0x1407e4e40
namespace f4m_1407e4e40 {
struct RefBase_1407e4e40 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_1407e4e40 {
    RefBase_1407e4e40* obj;
};
struct Elem16_1407e4e40 {
    RefBase_1407e4e40* obj;
    uint64_t unk08;
};

struct ScrapArr_1407e4e40 {
    Elem8_1407e4e40* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_1407e4e40(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1407e4e40::FUN_1407e4e40(bool freeMem) {
    Elem8_1407e4e40* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            FUN_141b111f0();
        }
        size = 0;
    }
}
}   // namespace f4m_1407e4e40

// @f4 0x1407e4ec0
namespace f4m_1407e4ec0 {
struct RefBase_1407e4ec0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_1407e4ec0 {
    RefBase_1407e4ec0* obj;
};
struct Elem16_1407e4ec0 {
    RefBase_1407e4ec0* obj;
    uint64_t unk08;
};

struct ScrapArr_1407e4ec0 {
    Elem8_1407e4ec0* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_1407e4ec0(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1407e4ec0::FUN_1407e4ec0(bool freeMem) {
    Elem8_1407e4ec0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            FUN_141b111f0();
        }
        size = 0;
    }
}
}   // namespace f4m_1407e4ec0

// @f4 0x1407e4f40
namespace f4m_1407e4f40 {
// Empty stub: performs no work and returns to the caller.
void __stdcall FUN_1407e4f40() {}
}   // namespace f4m_1407e4f40

// @f4 0x1407e4f50
namespace f4m_1407e4f50 {
extern uint8_t DAT_145a57b40;
void* FUN_1407d3150(void*);

void* FUN_1407e4f50(void) {
    return FUN_1407d3150(&DAT_145a57b40);
}
}   // namespace f4m_1407e4f50

// @f4 0x1407e4f60
namespace f4m_1407e4f60 {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

void FUN_141bb7480(unsigned __int64);

void FUN_1407e4f60(unsigned __int64 auiArg0, Arg1* apArg1)
{
	apArg1->u10 = 0;
	FUN_141bb7480(auiArg0 + 0x10);
}
}   // namespace f4m_1407e4f60

// @f4 0x1407e4f70
namespace f4m_1407e4f70 {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void FUN_141bb7480(unsigned __int64);

void FUN_1407e4f70(unsigned __int64 auiArg0, Arg1* apArg1)
{
	apArg1->u10 = 0;
	FUN_141bb7480(auiArg0 + 0x18);
}
}   // namespace f4m_1407e4f70

// @f4 0x1407e4f90
namespace f4m_1407e4f90 {
void FUN_1407d3210();

void FUN_1407e4f90(void)
{
    FUN_1407d3210();
    return;
}
}   // namespace f4m_1407e4f90

// @f4 0x1407e4fa0
namespace f4m_1407e4fa0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_1407e4fa0(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1407e4fa0

// @f4 0x1407e4ff0
namespace f4m_1407e4ff0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_1407e4ff0(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1407e4ff0
