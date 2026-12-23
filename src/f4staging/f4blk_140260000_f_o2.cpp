// src/f4staging/f4blk_140260000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "NiPoint3.h"

// @f4 0x14026f410
namespace f4m_14026f410 {
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<int, BSTArrayHeapAllocator>
struct IntArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14026f410();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void IntArray::FUN_14026f410()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14026f410

// @f4 0x14026f450
namespace f4m_14026f450 {
class NiAVObject {
public:
    void* unk00;
};

void FUN_14026ae90(NiAVObject* object);
void FUN_141b10fc0(void* arg);

void FUN_14026f450(NiAVObject* apArg1)
{
    if (apArg1->unk00) {
        FUN_14026ae90(apArg1);
        *((uint32_t*)apArg1 + 4) = 0;
    }
    FUN_141b10fc0((uint8_t*)apArg1 + 0x10);
}
}   // namespace f4m_14026f450

// @f4 0x14026f480
namespace f4m_14026f480 {
struct NVFlex_Simulation_Explosion;  // NVFlex::Simulation::Explosion
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::Simulation::Explosion, BSTArrayHeapAllocator>
struct NVFlex_Simulation_ExplosionArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14026f480();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_Simulation_ExplosionArray::FUN_14026f480()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14026f480

// @f4 0x14026f4c0
namespace f4m_14026f4c0 {
class NiAVObject {
public:
    void* unk00;
};

void FUN_14026ae90(NiAVObject* object);
void FUN_141b10fc0(void* arg);

void FUN_14026f4c0(NiAVObject* apArg1)
{
    if (apArg1->unk00) {
        FUN_14026ae90(apArg1);
        *((uint32_t*)apArg1 + 4) = 0;
    }
    FUN_141b10fc0((uint8_t*)apArg1 + 0x10);
}
}   // namespace f4m_14026f4c0

// @f4 0x14026f4f0
namespace f4m_14026f4f0 {
// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

class NVFlex
{
public:
    class Simulation
    {
    public:
        // An element of the array; its fields are not identified yet.
        struct Instance
        {
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
            NiPointer<NiRefObject> unk30;
            uint64_t unk38;
        };
    };
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x14026f4f0
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}

template BSTArray<NVFlex::Simulation::Instance, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace f4m_14026f4f0

// @f4 0x14026f570
namespace f4m_14026f570 {
struct NVFlex_Quaternion;  // NVFlex::Quaternion
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::Quaternion, BSTArrayHeapAllocator>
struct NVFlex_QuaternionArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14026f570();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_QuaternionArray::FUN_14026f570()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14026f570

// @f4 0x14026f5b0
namespace f4m_14026f5b0 {
struct HknpBodyId;  // hknpBodyId
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<hknpBodyId, BSTArrayHeapAllocator>
struct HknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14026f5b0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void HknpBodyIdArray::FUN_14026f5b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14026f5b0

// @f4 0x14026f5f0
namespace f4m_14026f5f0 {
struct NiPoint4;  // NiPoint4
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<NiPoint4, BSTArrayHeapAllocator>
struct NiPoint4Array : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14026f5f0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiPoint4Array::FUN_14026f5f0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14026f5f0

// @f4 0x14026f680
namespace f4m_14026f680 {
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
RefCell42a* FUN_14026f680(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_14026f680

// @f4 0x14026f6c0
namespace f4m_14026f6c0 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface14026f6c0_78 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_14026f6c0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value101;
    const uint32_t value201 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = value201;
    const uint32_t value261 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value261;
    const uint32_t value321 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = value321;
    const uint32_t value381 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value381;
    const uint32_t value441 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    *reinterpret_cast<uint32_t*>(arg1 + 0x14) = value441;
    const uint32_t value501 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value501;
    const uint32_t value561 = *reinterpret_cast<const uint32_t*>(arg2 + 0x1c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = value561;
    const uint32_t value621 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value621;
    const uint32_t value681 = *reinterpret_cast<const uint32_t*>(arg2 + 0x24);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value681;
    const uint32_t value741 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = value741;
    const uint64_t value801 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    const uint64_t value841 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    if (!(value801 == value841)) {
        if (!(value841 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value841)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x30) = value841;
        if (!(value801 == 0)) {
            const uint32_t atomicValue1111 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value801)->value));
            if (!(atomicValue1111 != 0)) {
                const uint64_t value1171 = *reinterpret_cast<const uint64_t*>(value801);
                reinterpret_cast<DispatchInterface14026f6c0_78*>(value801)->Invoke();
            }
        }
    }
    const uint64_t value1231 = *reinterpret_cast<const uint64_t*>(arg2 + 0x38);
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = value1231;
    return arg1;
}
}   // namespace f4m_14026f6c0

// @f4 0x14026f8e0
namespace f4m_14026f8e0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496c8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14026f8e0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496c8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14026f8e0

// @f4 0x14026f930
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_14026f930 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

uint8_t* FUN_14026f930(uint8_t* object, unsigned int flags)
{
    NiRefObject* referenced = *reinterpret_cast<NiRefObject**>(object + 0x30);
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14026f930
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x14026f9b0
namespace f4m_14026f9b0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    float x;
    float y;
    float z;
};

class BSPathingAvoidNode
{
public:
    enum AVOID_NODE_TYPE
    {
        AVOID_NODE_TYPE_DEFAULT = 0
    };

    NiPoint3 Point1;          // 00
    NiPoint3 Point2;          // 0C
    float fRadius;            // 18
    float fCost;              // 1C
    AVOID_NODE_TYPE eType;    // 20

};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:

    unsigned int Add_14026f9b0(const T& aValue);
};

// src: PC_PDB_2019 0x14026f9b0
template <>
unsigned int BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::Add_14026f9b0(const BSPathingAvoidNode& aValue)
{
    unsigned int currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int index = AddUninitialized(functor, currentCapacity, sizeof(BSPathingAvoidNode));
    if (index != 0xFFFFFFFF)
        new (static_cast<BSPathingAvoidNode*>(data) + index) BSPathingAvoidNode(aValue);
    return index;
}
}   // namespace f4m_14026f9b0

// @f4 0x14026fa50
namespace f4m_14026fa50 {
// Appends a copy of a force field to an array kept in pinned memory.

namespace NVFlex {

// A BSTArray block in memory pinned for the Flex solver.  src: RTTI (class key)
class PinnedArrayAllocator {
public:
    // src: PC_PDB_2019 0x14026ad40
    bool Allocate(uint32_t count, uint32_t itemSize);

    void* data;
    uint32_t capacity;
};

}

// A force field applied to Flex particles.  src: PC_PDB_2019 (class name)
struct FlexExtForceField {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
};

// src: PC_PDB_2019 0x14026fa50
template <class T, class Allocator>
uint32_t BSTArray<T, Allocator>::Add(const T& item)
{
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
    if (index != 0xFFFFFFFF) {
        new (static_cast<T*>(this->data) + index) T(item);
    }
    return index;
}

template uint32_t BSTArray<FlexExtForceField, NVFlex::PinnedArrayAllocator>::Add(const FlexExtForceField& item);
}   // namespace f4m_14026fa50

// @f4 0x14026faf0
namespace f4m_14026faf0 {
uint64_t FUN_14026e6d0(uint64_t, uint32_t, uint32_t, uint64_t);

uint32_t FUN_14026faf0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value281 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocatorFunctor1(reinterpret_cast<BSTArrayHeapAllocator*>(arg1));
    const uint32_t callResult571 = reinterpret_cast<BSTArrayBase*>((arg1 + 16))->AddUninitialized(allocatorFunctor1, static_cast<uint32_t>(value281), static_cast<uint32_t>(0x40));
    if (!(callResult571 == 0xffffffffu)) {
        FUN_14026e6d0(arg1, callResult571, 1, arg2);
    }
    return callResult571;
}
}   // namespace f4m_14026faf0

// @f4 0x14026fb60
namespace f4m_14026fb60 {
struct UInt32Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t PushBack(const uint32_t& item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
		if (index != 0xFFFFFFFF)
			new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
		return index;
	}
};

// Appends one value to the array, growing it through the heap allocator when needed; returns the new index.
uint32_t FUN_14026fb60(UInt32Array* array, const uint32_t* value)
{
	return array->PushBack(*value);
}
}   // namespace f4m_14026fb60

// @f4 0x14026fbc0
namespace f4m_14026fbc0 {
struct NVFlex_Simulation_Explosion;  // NVFlex::Simulation::Explosion

// BSTArray<NVFlex::Simulation::Explosion, BSTArrayHeapAllocator>
struct NVFlex_Simulation_ExplosionArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_Simulation_ExplosionArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 36  /* sizeof(NVFlex::Simulation::Explosion) */);
}
}   // namespace f4m_14026fbc0

// @f4 0x14026fc00
namespace f4m_14026fc00 {
uint64_t FUN_141b10d80(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142c67f28[];

uint64_t FUN_14026fc00(uint64_t arg1)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c67f28);
    const uint64_t callResult1 = FUN_141b10d80((arg1 + 16), reinterpret_cast<uintptr_t>(&localState1), value1, 0x2c);
    return callResult1;
}
}   // namespace f4m_14026fc00

// @f4 0x14026fc40
namespace f4m_14026fc40 {
struct NVFlex_Simulation_Instance;  // NVFlex::Simulation::Instance

// BSTArray<NVFlex::Simulation::Instance, BSTArrayHeapAllocator>
struct NVFlex_Simulation_InstanceArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_Simulation_InstanceArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(NVFlex::Simulation::Instance) */);
}
}   // namespace f4m_14026fc40

// @f4 0x14026fc80
namespace f4m_14026fc80 {
struct HknpBodyId;  // hknpBodyId

// BSTArray<hknpBodyId, BSTArrayHeapAllocator>
struct HknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HknpBodyIdArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(hknpBodyId) */);
}
}   // namespace f4m_14026fc80

// @f4 0x14026fcc0
namespace f4m_14026fcc0 {
class PinnedArrayAllocator;
void FUN_14026ad40(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_14026fcc0();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_14026fcc0()
{
    FUN_14026ad40(allocator);
}
}   // namespace f4m_14026fcc0

// @f4 0x14026fcd0
namespace f4m_14026fcd0 {
// BSTArray<int, BSTArrayHeapAllocator>
struct IntArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void IntArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14026fcd0

// @f4 0x14026fd00
namespace f4m_14026fd00 {
void FUN_14026ae90(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void FUN_14026fd00(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            FUN_14026ae90(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_14026fd00

// @f4 0x14026fd30
namespace f4m_14026fd30 {
struct NVFlex_Simulation_Explosion;  // NVFlex::Simulation::Explosion

// BSTArray<NVFlex::Simulation::Explosion, BSTArrayHeapAllocator>
struct NVFlex_Simulation_ExplosionArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_Simulation_ExplosionArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14026fd30

// @f4 0x14026fd60
namespace f4m_14026fd60 {
void FUN_14026ae90(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void FUN_14026fd60(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            FUN_14026ae90(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_14026fd60

// @f4 0x14026fd90
namespace f4m_14026fd90 {
struct NVFlexQuaternion
{
    float x;
    float y;
    float z;
    float w;
};

// Scene object whose reference count sits after the vtable; the second virtual
// slot drops a reference. // src: PDB 1.10.155
class NiAVObject
{
public:
    virtual void FirstVirtual() {}
    virtual void Release() {}
    long uiRefCount; // 0x08
};

struct NiPointer
{
    NiAVObject* pObject; // 0x00
};

// One vertex-simulation instance, 0x40 bytes; the node pointer sits at 0x30. // src: PDB 1.10.155
struct NVFlexSimulationInstance
{
    NVFlexQuaternion rotation; // 0x00
    NiPoint3 translation;      // 0x10
    int group;                 // 0x1c
    int particleOffset;        // 0x20
    int sleepCounter;          // 0x24
    float lifetime;            // 0x28
    NiPointer node;            // 0x30
    void* debris;              // 0x38
};

// BSTArray<NVFlex::Simulation::Instance,BSTArrayHeapAllocator> // src: PDB 1.10.155
struct NVFlexInstanceArray
{
    NVFlexSimulationInstance* pBuffer; // 0x00
    unsigned __int64 reserved;         // 0x08
    unsigned int iSize;                // 0x10
};

// BSTArrayHeapAllocator::Deallocate // src: PDB 1.10.155
void FUN_141b111f0(NVFlexInstanceArray* apArray);

// BSTArray<NVFlex::Simulation::Instance,BSTArrayHeapAllocator>::Clear // src: PDB 1.10.155
void FUN_14026fd90(NVFlexInstanceArray* this_, bool abFreeMemory)
{
    NVFlexSimulationInstance* pBuffer = this_->pBuffer;
    if (pBuffer != nullptr)
    {
        if (this_->iSize != 0)
        {
            unsigned __int64 i = this_->iSize;
            do
            {
                NiAVObject* pObject = pBuffer->node.pObject;
                if (pObject != nullptr)
                {
                    long oldCount = _InterlockedDecrement(&pObject->uiRefCount);
                    if (oldCount == 0)
                        pObject->Release();
                }
                ++pBuffer;
            } while (--i != 0);
        }
        if (abFreeMemory)
            FUN_141b111f0(this_);
        this_->iSize = 0;
    }
}
}   // namespace f4m_14026fd90

// @f4 0x14026fe10
namespace f4m_14026fe10 {
struct NVFlex_Quaternion;  // NVFlex::Quaternion

// BSTArray<NVFlex::Quaternion, BSTArrayHeapAllocator>
struct NVFlex_QuaternionArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_QuaternionArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14026fe10

// @f4 0x14026fe40
namespace f4m_14026fe40 {
struct HknpBodyId;  // hknpBodyId

// BSTArray<hknpBodyId, BSTArrayHeapAllocator>
struct HknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void HknpBodyIdArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14026fe40

// @f4 0x14026fe70
namespace f4m_14026fe70 {
struct NiPoint4;  // NiPoint4

// BSTArray<NiPoint4, BSTArrayHeapAllocator>
struct NiPoint4Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiPoint4Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14026fe70
