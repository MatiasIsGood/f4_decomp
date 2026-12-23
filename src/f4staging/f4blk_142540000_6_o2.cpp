// src/f4staging/f4blk_142540000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <atomic>
#include "BSScrapArray.h"
#include <new>
#include <float.h>
#include "NiPoint3.h"

// @f4 0x142546120
namespace f4m_142546120 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_142546120();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_142546120()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_142546120

// @f4 0x142546150
namespace f4m_142546150 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_142546150();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_142546150()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_142546150

// @f4 0x142546180
namespace f4m_142546180 {
struct AvoidActorInfo;  // AvoidActorInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>
struct AvoidActorInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_142546180();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void AvoidActorInfoArray::FUN_142546180()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_142546180

// @f4 0x1425462f0
namespace f4m_1425462f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1425462f0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_1425462f0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425462f0

// @f4 0x142546340
namespace f4m_142546340 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142546340(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_142546340(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142546340

// @f4 0x142546390
namespace f4m_142546390 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142546390(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_142546390(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142546390

// @f4 0x1425463e0
namespace f4m_1425463e0 {
class MovementAgent;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementAgentActorAvoider, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementAgentActorAvoider_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1425463e0

// @f4 0x142546430
namespace f4m_142546430 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_142546430(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_142546430

// @f4 0x142546480
namespace f4m_142546480 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1424ef0d0(void* object);

// src: RTTI (IMovementQueryActorAvoidance, vtable slot 0 is its scalar deleting destructor)
class IMovementQueryActorAvoidance
{
public:
	virtual ~IMovementQueryActorAvoidance() { FUN_1424ef0d0(this); }

	void* FUN_142546480(unsigned int flags);
};

void* IMovementQueryActorAvoidance::FUN_142546480(unsigned int flags)
{
	this->IMovementQueryActorAvoidance::~IMovementQueryActorAvoidance();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142546480

// @f4 0x1425464e0
namespace f4m_1425464e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142543c00(void*, int);

void* FUN_1425464e0(void* apArg1, int apArg2)
{
    FUN_142543c00(apArg1, apArg2);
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
}   // namespace f4m_1425464e0

// @f4 0x142546540
namespace f4m_142546540 {
class ScrapHeap;

// src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* allocator; // 0x00
    void*      data;      // 0x08
    uint32_t   capacity;  // 0x10
};

struct Item_142546540
{
    uint8_t unk00[0x40];
};

struct Array_142546540 : BSScrapArrayAllocator, BSTArrayBase
{
    void     FUN_1425453c0(uint32_t index, uint32_t count, const Item_142546540& item);
    uint32_t FUN_142546540(const Item_142546540& item);
};

// Appends a copy of the item and returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t Array_142546540::FUN_142546540(const Item_142546540& item)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(Item_142546540));
    if (index != 0xFFFFFFFF)
    {
        FUN_1425453c0(index, 1, item);
    }
    return index;
}
}   // namespace f4m_142546540

// @f4 0x1425465b0
namespace f4m_1425465b0 {
uint64_t FUN_1425456b0(uint64_t, uint32_t, uint32_t, uint64_t);

uint32_t FUN_1425465b0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value281 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocatorFunctor1(reinterpret_cast<BSTArrayHeapAllocator*>(arg1));
    const uint32_t callResult571 = reinterpret_cast<BSTArrayBase*>((arg1 + 16))->AddUninitialized(allocatorFunctor1, static_cast<uint32_t>(value281), static_cast<uint32_t>(0x40));
    if (!(callResult571 == 0xffffffffu)) {
        FUN_1425456b0(arg1, callResult571, 1, arg2);
    }
    return callResult571;
}
}   // namespace f4m_1425465b0

// @f4 0x142546620
namespace f4m_142546620 {
// Stand-in (Q5 flagged until include/ has the class): owner with a BSTArrayBase subobject at +0x10.
class Coll142546620 {
public:
    void* unk00;        // +0x00
    uint32_t f08;       // +0x08
    uint32_t unk0c;     // +0x0c
    BSTArrayBase f10;   // +0x10

    uint32_t FUN_142546620();
};

extern void FUN_142546860(Coll142546620*, uint32_t, int);

uint32_t Coll142546620::FUN_142546620()
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)this);
    uint32_t r = f10.AddUninitialized(functor, f08, 0x40);
    if (r != 0xFFFFFFFFu) {
        FUN_142546860(this, r, 1);
    }
    return r;
}
}   // namespace f4m_142546620

// @f4 0x142546680
namespace f4m_142546680 {
extern "C" void* FUN_142546b90(void* self);

struct Cls_142546680 {
    uint8_t unk00[0x38];
    uint32_t unk38;
};

struct Data_142546680 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

extern "C" uint32_t FUN_142546680(Cls_142546680* self, Data_142546680* src)
{
    uint32_t* dst = static_cast<uint32_t*>(FUN_142546b90(self));
    if (dst != nullptr) {
        dst[0] = src->unk00;
        dst[1] = src->unk04;
        dst[2] = src->unk08;
        dst[3] = src->unk0c;
        dst[4] = src->unk10;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        dst[5] = src->unk14;
        dst[6] = src->unk18;
    }
    return self->unk38 - 1;
}
}   // namespace f4m_142546680

// @f4 0x1425466e0
namespace f4m_1425466e0 {
struct AvoidActorInfo;  // AvoidActorInfo
class ScrapHeap;

// BSTArray<AvoidActorInfo, BSScrapArrayAllocator>
struct AvoidActorInfoArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t AvoidActorInfoArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(AvoidActorInfo) */);
}
}   // namespace f4m_1425466e0

// @f4 0x142546720
namespace f4m_142546720 {
struct AvoidActorInfo;  // AvoidActorInfo

// BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>
struct AvoidActorInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t AvoidActorInfoArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(AvoidActorInfo) */);
}
}   // namespace f4m_142546720

// @f4 0x142546760
namespace f4m_142546760 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_142546760(bool enable);
};

void NiCamera::FUN_142546760(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_142546760

// @f4 0x142546790
namespace f4m_142546790 {
struct AvoidActorInfo;  // AvoidActorInfo

// BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>
struct AvoidActorInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void AvoidActorInfoArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_142546790

// @f4 0x1425467c0
namespace f4m_1425467c0 {
// BSTArray<AvoidActorInfo,BSScrapArrayAllocator>::ConstructDefaultItems
// src: PC_PDB_2019 0x1425467c0
class NiPoint3
{
public:
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};
extern const NiPoint3 DAT_145c08da0; // NiPoint3::ZERO

struct AvoidActorInfo
{
    NiPoint3 kPos;
    NiPoint3 kVelocity;
    char pad18[0xc];
    unsigned int uiHandle;   // +0x24
    void* pActor;            // +0x28
    unsigned int uiFlags;    // +0x30
    float fDistance;         // +0x34
    unsigned int uiPad38;    // +0x38
    bool bAvoid;             // +0x3c
    AvoidActorInfo() : kPos(DAT_145c08da0), kVelocity(DAT_145c08da0), uiHandle(0xFFFFFFFF), pActor(0), uiFlags(0), fDistance(3.402823466e+38f), uiPad38(0), bAvoid(false) {}
};

struct AvoidActorArray_1425467c0
{
    void* pHeap;
    AvoidActorInfo* pData;
    unsigned int uiCapacity;
    unsigned int pad14;
    unsigned int uiSize;

    void FUN_1425467c0(unsigned int aiStartIndex, unsigned int aiCount);
};

void AvoidActorArray_1425467c0::FUN_1425467c0(unsigned int aiStartIndex, unsigned int aiCount)
{
    AvoidActorInfo* p = pData + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++p)
        new (p) AvoidActorInfo();
}
}   // namespace f4m_1425467c0

// @f4 0x142546860
namespace f4m_142546860 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};
extern NiPoint3 DAT_145c08da0;
struct MovementAvoidancePriority {
    int priority;
    unsigned flags;
    MovementAvoidancePriority() : priority(-1), flags(0) {}
};
struct AvoidActorInfo {
    NiPoint3 CurrentLocation, AvoidNodeLocation, MovementDirection;
    MovementAvoidancePriority Priority;
    unsigned iActorID;
    float fActorRadius, fTimeSinceLastCheck, fMovementSpeed;
    bool bTriggerRepath;

    AvoidActorInfo() : CurrentLocation(DAT_145c08da0), AvoidNodeLocation(DAT_145c08da0),
        iActorID(0), fActorRadius(0), fTimeSinceLastCheck(FLT_MAX), fMovementSpeed(0), bTriggerRepath(false) {}
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned, unsigned);
};

template<>
// src: PC_PDB_2019 0x142546860
void BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    AvoidActorInfo* next = static_cast<AvoidActorInfo*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) AvoidActorInfo;
}
}   // namespace f4m_142546860

// @f4 0x142546900
namespace f4m_142546900 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAgent;

class MovementAgentActorAvoider;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* FUN_142543b70(void* memory);  // MovementAgentActorAvoider's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementAgentActorAvoider, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementAgentActorAvoider on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementAgentActorAvoider, MovementAgent>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x70, 0, false);
    if (memory) {
        return FUN_142543b70(memory);
    }
    return 0;
}
}   // namespace f4m_142546900

// @f4 0x142546950
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_142546950 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void FUN_142546950(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_142546950
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142546970
namespace f4m_142546970 {
// Does nothing (an empty override or callback).
void FUN_142546970()
{
}
}   // namespace f4m_142546970

// @f4 0x142546980
namespace f4m_142546980 {
// Does nothing (an empty override or callback).
void FUN_142546980()
{
}
}   // namespace f4m_142546980

// @f4 0x142546990
namespace f4m_142546990 {
// FUN_142546990: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 64-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_142546990 {
    void FUN_142546990(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_142546990::FUN_142546990(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 64);
}
}   // namespace f4m_142546990

// @f4 0x142546a00
namespace f4m_142546a00 {
// src: reasoned name

void FUN_142546aa0(void*, void*);

bool FUN_142546a00(char* rcx, char* rdx)
{
    FUN_142546aa0(rdx, rcx);
    return 1;
}
}   // namespace f4m_142546a00

// @f4 0x142546a20
namespace f4m_142546a20 {
class DispatchInterface142546a20_1d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t FUN_142546d00(uint64_t, uint32_t);
uint64_t FUN_142546aa0(uint64_t, uint64_t);

uint8_t FUN_142546a20(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    reinterpret_cast<DispatchInterface142546a20_1d*>(arg1)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value321 = outputValue1;
    FUN_142546d00(arg2, value321);
    const uint32_t value461 = outputValue1;
    uint32_t loopValue1 = 0;
    if (!(value461 <= 0)) {
        for (;;) {
            const uint64_t value611 = *reinterpret_cast<const uint64_t*>(arg2);
            FUN_142546aa0(((static_cast<uint64_t>(loopValue1) << 6) + value611), arg1);
            loopValue1 = (loopValue1 + 1);
            const uint32_t value711 = outputValue1;
            if (!(loopValue1 < value711)) {
                break;
            }
        }
    }
    return 1;
}
}   // namespace f4m_142546a20

// @f4 0x142546a80
namespace f4m_142546a80 {
// src: reasoned name

void FUN_14253a260(void*, void*);

bool FUN_142546a80(char* rcx, char* rdx)
{
    FUN_14253a260(rdx, rcx);
    return 1;
}
}   // namespace f4m_142546a80

// @f4 0x142546aa0
namespace f4m_142546aa0 {
// src: PC_PDB_2019 (BSPathingStreamRead: one reader per value type; the float is slot 1, the bool slot 10, a 4-byte
// id slot 12)
class BSPathingStreamRead
{
public:
    virtual void unresolved_vfunc_0();
    virtual void ReadFloat(float& afValue);         // slot 1 (+0x08)
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void ReadBool(bool& abValue);           // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();
    virtual void ReadID(unsigned int& auiID);       // slot 12 (+0x60)
};

// Reads a point's three coordinates.
inline void ReadPoint(BSPathingStreamRead& arStream, NiPoint3& arPoint)
{
    arStream.ReadFloat(arPoint.x);
    arStream.ReadFloat(arPoint.y);
    arStream.ReadFloat(arPoint.z);
}

// src: PC_PDB_2019 (MovementAvoidancePriority)
class MovementAvoidancePriority
{
public:
    void Read(BSPathingStreamRead& arStream);

    char cData[8];
};

// src: PC_PDB_2019 (AvoidActorInfo, 64 bytes)
struct AvoidActorInfo
{
    void Read(BSPathingStreamRead& arStream);

    NiPoint3 CurrentLocation;               // 0x00
    NiPoint3 AvoidNodeLocation;             // 0x0c
    NiPoint3 MovementDirection;             // 0x18
    MovementAvoidancePriority Priority;     // 0x24
    unsigned int iActorID;                  // 0x2c
    float fActorRadius;                     // 0x30
    float fTimeSinceLastCheck;              // 0x34
    float fMovementSpeed;                   // 0x38
    bool bTriggerRepath;                    // 0x3c
};

// Reads the avoided actor's id, the actor's location and the node it avoids, its radius and the time since the last
// check, its movement direction and speed, its priority and whether to repath.
// src: PC_PDB_2019 0x142546aa0
void AvoidActorInfo::Read(BSPathingStreamRead& arStream)
{
    arStream.ReadID(iActorID);
    ReadPoint(arStream, CurrentLocation);
    ReadPoint(arStream, AvoidNodeLocation);
    arStream.ReadFloat(fActorRadius);
    arStream.ReadFloat(fTimeSinceLastCheck);
    ReadPoint(arStream, MovementDirection);
    arStream.ReadFloat(fMovementSpeed);
    Priority.Read(arStream);
    arStream.ReadBool(bTriggerRepath);
}
}   // namespace f4m_142546aa0

// @f4 0x142546b90
namespace f4m_142546b90 {
struct Pool_142546b90;

extern "C" void* FUN_141b138a0(Pool_142546b90* pool, unsigned int size);

struct Block_142546b90
{
    unsigned char data[0x380];
    Block_142546b90* next;
};

struct Pool_142546b90
{
    unsigned char pad_0[0x10];
    Block_142546b90** tail;
    Block_142546b90* current;
    Block_142546b90* recycled;
    unsigned char* cursor;
    Block_142546b90* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc_142546b90(Pool_142546b90* pool)
{
    Block_142546b90* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x380)
    {
        Block_142546b90* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block_142546b90*)FUN_141b138a0(pool, 0x388);
        }
        if (fresh != 0)
        {
            Block_142546b90** link = &fresh->next;
            *link = 0;
            Block_142546b90** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x1c;
    return result;
}
}   // namespace f4m_142546b90

// @f4 0x142546c20
namespace f4m_142546c20 {
struct AvoidActorInfo;  // AvoidActorInfo
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<AvoidActorInfo, BSScrapArrayAllocator>
struct AvoidActorInfoArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void AvoidActorInfoArrayScrap::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 64  /* sizeof(AvoidActorInfo) */);
}
}   // namespace f4m_142546c20

// @f4 0x142546c60
namespace f4m_142546c60 {
class BSScrapArrayAllocator
{
public:
    unsigned int QAllocSize() const { return uiAllocSize; }
    void* QBuffer() { return pBuffer; }
    bool Allocate(unsigned int auiMinNewSize, unsigned int auiElemSize);
    bool Reallocate(unsigned int aMinNewSizeInItems, unsigned int aFrontCopyCount, unsigned int aShiftCount,
                    unsigned int aBackCopyCount, unsigned int aElemSize);
    void Deallocate();

protected:
    void* pHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

struct AvoidActorInfo
{
    ~AvoidActorInfo() {}
    uint64_t unk00[8];
};

template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int aiNewSize);

    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            item->~T();
            ++item;
        }
    }

private:
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x142546c60
template <>
bool BSTArray<AvoidActorInfo, BSScrapArrayAllocator>::SetSize(unsigned int aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0)
    {
        Clear(false);
    }
    else if (aiNewSize == size)
    {
        result = true;
    }
    else if (aiNewSize > QAllocSize())
    {
        if (QAllocSize() == 0)
            result = Allocate(aiNewSize, sizeof(AvoidActorInfo));
        else
            result = Reallocate(aiNewSize, size, 0, 0, sizeof(AvoidActorInfo));
        if (result)
            ConstructDefaultItems(size, aiNewSize - size);
    }
    else if (aiNewSize < size)
    {
        DestructItems(aiNewSize, size - aiNewSize);
    }
    else
    {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result)
        size = aiNewSize;
    return result;
}
}   // namespace f4m_142546c60

// @f4 0x142546da0
namespace f4m_142546da0 {
struct EventTarget;
struct EventData;

void FUN_142546e40(EventData* data, EventTarget* target);

// Forwards the event to the handler with the arguments swapped; always succeeds.
bool FUN_142546da0(EventTarget* target, EventData* data)
{
    FUN_142546e40(data, target);
    return true;
}
}   // namespace f4m_142546da0

// @f4 0x142546dc0
namespace f4m_142546dc0 {
// Saves an array of 0x40-byte records: writes the count through the stream, then each record.  Always succeeds.

class SaveStream
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void WriteCount(uint32_t a_count);  // slot 4
};

struct SavedRecord
{
	void FUN_142546e40(SaveStream* a_stream);  // save

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
};

struct SavedRecordArray
{
	SavedRecord* data;  // 00
	uint32_t capacity;  // 08
	uint32_t unk0C;     // 0C
	uint32_t size;      // 10
};

bool FUN_142546dc0(SaveStream* a_stream, SavedRecordArray* a_records)
{
	uint32_t count = a_records->size;
	a_stream->WriteCount(count);
	for (uint32_t i = 0; i < count; ++i)
		a_records->data[i].FUN_142546e40(a_stream);
	return true;
}
}   // namespace f4m_142546dc0

// @f4 0x142546e20
namespace f4m_142546e20 {
// src: reasoned name

void FUN_14253a220(void*, void*);

bool FUN_142546e20(char* rcx, char* rdx)
{
    FUN_14253a220(rdx, rcx);
    return 1;
}
}   // namespace f4m_142546e20

// @f4 0x142546e40
namespace f4m_142546e40 {
class Arg1;
struct Object;

class Arg1
{

public:
	virtual void V0();
	virtual void V1(float);
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10(unsigned int);
	virtual void V11(unsigned int);
};

struct Member24_Object
{
	char data[0x8];
};

struct Object
{
	float f0;
	float f4;
	float f8;
	float fc;
	float f10;
	float f14;
	float f18;
	float f1c;
	float f20;
	Member24_Object k24;
	unsigned int u2c;
	float f30;
	float f34;
	float f38;
	unsigned char u3c;
};

void FUN_14253a220(void*, Arg1*);

void FUN_142546e40(Object* apThis, Arg1* apArg1)
{
	apArg1->V11(apThis->u2c);
	apArg1->V1(apThis->f0);
	apArg1->V1(apThis->f4);
	apArg1->V1(apThis->f8);
	apArg1->V1(apThis->fc);
	apArg1->V1(apThis->f10);
	apArg1->V1(apThis->f14);
	apArg1->V1(apThis->f30);
	apArg1->V1(apThis->f34);
	apArg1->V1(apThis->f18);
	apArg1->V1(apThis->f1c);
	apArg1->V1(apThis->f20);
	apArg1->V1(apThis->f38);
	FUN_14253a220(&apThis->k24, apArg1);
	apArg1->V10(apThis->u3c);
}
}   // namespace f4m_142546e40

// @f4 0x142546f70
namespace f4m_142546f70 {
extern void* DAT_143034598[];
extern void* DAT_143034610[];
void FUN_1424e8480(void* apThis);

void** FUN_142546f70(void** apThis)
{
	FUN_1424e8480(apThis);
	apThis[0] = DAT_143034598;
	apThis[3] = DAT_143034610;
	return apThis;
}
}   // namespace f4m_142546f70

// @f4 0x142546fb0
namespace f4m_142546fb0 {
// MovementHandlerAgentAngleGain: returns the lazily created "Angle Gain" handler name.
// src: RTTI, virtual function slot 1.
inline void* operator new(size_t, void* aPlace) { return aPlace; }
inline void operator delete(void*, void*) {}

struct BSFixedString {
    __declspec(nothrow) BSFixedString(const char* aText);
};

extern "C" {
extern BSFixedString DAT_146594d88;
extern int DAT_146594d90;
extern char DAT_142c039d0;
void FUN_142936bcc(char* aRegistry);
}

BSFixedString& MovementHandlerAgentAngleGain()
{
    const int guard = DAT_146594d90;
    if ((guard & 1) == 0) {
        DAT_146594d90 = guard | 1;
        new (&DAT_146594d88) BSFixedString("Angle Gain");
        FUN_142936bcc(&DAT_142c039d0);
    }
    return DAT_146594d88;
}
}   // namespace f4m_142546fb0
