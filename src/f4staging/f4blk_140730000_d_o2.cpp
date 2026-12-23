// src/f4staging/f4blk_140730000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>

// @f4 0x14073d020
namespace f4m_14073d020 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cfe3a0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14073d020(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cfe3a0;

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
}   // namespace f4m_14073d020

// @f4 0x14073d070
namespace f4m_14073d070 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	void** pVtable;
	NiRefObject* p8;
};
extern void* DAT_142cfe3a0[];

Object* FUN_14073d070(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p8 = apThis->p8)
	{
		if (_InterlockedDecrement(&p8->m_uiRefCount) == 0)
			p8->DeleteThis();
	}
	apThis->pVtable = DAT_142cfe3a0;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_14073d070

// @f4 0x14073d0e0
namespace f4m_14073d0e0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_14073d0e0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_14073d0e0

// @f4 0x14073d2c0
namespace f4m_14073d2c0 {
struct BSTEventSinkPositionPlayerEvent;  // BSTEventSink<PositionPlayerEvent>

// BSTArray<BSTEventSink<PositionPlayerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPositionPlayerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPositionPlayerEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPositionPlayerEvent*));
}
}   // namespace f4m_14073d2c0

// @f4 0x14073d300
namespace f4m_14073d300 {
struct BSTerrainEffect_BoneAdjustment;  // BSTerrainEffect::BoneAdjustment

// BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator>
struct BSTerrainEffect_BoneAdjustmentArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTerrainEffect_BoneAdjustmentArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(BSTerrainEffect::BoneAdjustment) */);
}
}   // namespace f4m_14073d300

// @f4 0x14073d370
namespace f4m_14073d370 {
struct BSTerrainEffect_BoneAdjustment;  // BSTerrainEffect::BoneAdjustment

// BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator>
struct BSTerrainEffect_BoneAdjustmentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTerrainEffect_BoneAdjustmentArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14073d370

// @f4 0x14073d3a0
namespace f4m_14073d3a0 {
class MemoryManager;
class BSTerrainEffect;
enum class TEMP_EFFECT_TYPE : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSTerrainEffect* FUN_14073acb0(void* storage);

template <class Effect, TEMP_EFFECT_TYPE Type>
class ConcreteTempEffectFactory;

template <>
class ConcreteTempEffectFactory<BSTerrainEffect, static_cast<TEMP_EFFECT_TYPE>(0)> {
public:
    virtual ~ConcreteTempEffectFactory();
    virtual BSTerrainEffect* Create();
};

// src: RTTI identifies the factory specialization. Create describes the guarded construction.
BSTerrainEffect* ConcreteTempEffectFactory<BSTerrainEffect, static_cast<TEMP_EFFECT_TYPE>(0)>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0xb8;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_14073acb0(storage);
    }
    return nullptr;
}
}   // namespace f4m_14073d3a0

// @f4 0x14073d450
namespace f4m_14073d450 {
class BSTerrainEffect;

int FUN_14073d450(const BSTerrainEffect*)
{
    return 0;
}
}   // namespace f4m_14073d450

// @f4 0x14073d460
namespace f4m_14073d460 {
struct Point{float x,y,z;};struct Matrix{void FUN_14027f2b0(float,float,float,float);void FUN_14073d460(float,const Point&);};void Matrix::FUN_14073d460(float angle,const Point& axis){FUN_14027f2b0(angle,axis.x,axis.y,axis.z);}
}   // namespace f4m_14073d460

// @f4 0x14073d490
namespace f4m_14073d490 {
struct BSTEventSinkPositionPlayerEvent;  // BSTEventSink<PositionPlayerEvent>

// BSTArray<BSTEventSink<PositionPlayerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPositionPlayerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPositionPlayerEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPositionPlayerEvent*));
}
}   // namespace f4m_14073d490

// @f4 0x14073d4e0
namespace f4m_14073d4e0 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_14073d4e0(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_14073d4e0

// @f4 0x14073d690
namespace f4m_14073d690 {
void FUN_14073d690(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_14073d690

// @f4 0x14073d6f0
namespace f4m_14073d6f0 {
void FUN_141d70d60(void* target, bool flag, void* extra);

// Reasoned: when the object at 0x08 is set, runs FUN_141d70d60 on the target (flag set).
struct FUN_14073d6f0_Owner
{
    void FUN_14073d6f0(void* target);

    uint64_t unk00;
    void*    object; // 0x08
};

void FUN_14073d6f0_Owner::FUN_14073d6f0(void* target)
{
    if (object)
        FUN_141d70d60(target, true, NULL);
}
}   // namespace f4m_14073d6f0

// @f4 0x14073d710
namespace f4m_14073d710 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_14073d710(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_14073d710(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 64);
}
}   // namespace f4m_14073d710

// @f4 0x14073d750
namespace f4m_14073d750 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_14073d690(ListedObjectArray* array, uint32_t index, uint32_t count);

void FUN_14073d750(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    FUN_1400244d0(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            FUN_14073d690(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_14073d750

// @f4 0x14073d9d0
namespace f4m_14073d9d0 {
extern "C" void FUN_140151e30(void* self);
extern "C" void FUN_1424ac7e0(void* self);
extern "C" void* DAT_142c85ec0;
extern "C" void* DAT_142cfe548;
extern "C" void* DAT_142cfe7c0;
extern "C" void* DAT_142cfe7d8;

struct NavMesh_14073d9d0 {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t unk1a;
    uint8_t unk1b[0x5];
    void* vtable20;
    void* vtable28;
};

extern "C" NavMesh_14073d9d0* FUN_14073d9d0(NavMesh_14073d9d0* self)
{
    FUN_140151e30(self);
    self->vtable20 = &DAT_142c85ec0;
    FUN_1424ac7e0(&self->vtable28);
    self->vtable = &DAT_142cfe548;
    self->unk1a = 0x4c;
    self->vtable20 = &DAT_142cfe7c0;
    self->vtable28 = &DAT_142cfe7d8;
    return self;
}
}   // namespace f4m_14073d9d0

// @f4 0x14073da30
namespace f4m_14073da30 {
extern "C" void FUN_14250ee20(void* self, uint32_t a);
extern "C" void FUN_1424aca20(void* self);
extern "C" void FUN_140152030(void* self);
extern "C" void* DAT_142cfe548;
extern "C" void* DAT_142cfe7c0;
extern "C" void* DAT_142cfe7d8;
extern "C" void* DAT_142c85ec0;

struct NavMesh_14073da30 {
    void* vtable;
    uint8_t unk08[0x18];
    void* vtable20;
    uint8_t unk28[0x1e8];
    void* unk210;
};

extern "C" void FUN_14073da30(NavMesh_14073da30* self)
{
    self->vtable = &DAT_142cfe548;
    void* rdi = reinterpret_cast<uint8_t*>(self) + 0x28;
    self->vtable20 = &DAT_142cfe7c0;
    void* rcx = self->unk210;
    *reinterpret_cast<void**>(rdi) = &DAT_142cfe7d8;
    if (rcx != nullptr && *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rcx) + 0x40) == rdi) {
        FUN_14250ee20(rcx, 0);
    }
    FUN_1424aca20(rdi);
    self->vtable20 = &DAT_142c85ec0;
    FUN_140152030(self);
}
}   // namespace f4m_14073da30

// @f4 0x14073dab0
namespace f4m_14073dab0 {
struct Object;

struct Member208_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x208];
	Member208_Object k208;
};

extern unsigned __int64 DAT_1458cd038;
void FUN_14076c840(unsigned __int64, void*);

void FUN_14073dab0(Object* apThis)
{
	FUN_14076c840(DAT_1458cd038, &apThis->k208);
}
}   // namespace f4m_14073dab0

// @f4 0x14073dad0
namespace f4m_14073dad0 {
struct Object;

struct Member1e8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x1e8];
	Member1e8_Object k1e8;
};

extern unsigned __int64 DAT_1458cd038;
void FUN_14076c840(unsigned __int64, void*);

void FUN_14073dad0(Object* apThis)
{
	FUN_14076c840(DAT_1458cd038, &apThis->k1e8);
}
}   // namespace f4m_14073dad0

// @f4 0x14073daf0
namespace f4m_14073daf0 {
uint64_t FUN_14076c840(uint64_t, uint64_t);

extern uint64_t DAT_1458cd038;

uint64_t FUN_14073daf0(uint64_t arg1)
{
    const uint64_t value131 = DAT_1458cd038;
    const uint64_t callResult231 = FUN_14076c840(value131, arg1 + 0x208);
    if (!(callResult231 == 0)) {
        const uint64_t value331 = DAT_1458cd038;
        const uint64_t callResult431 = FUN_14076c840(value331, arg1 + 0x208);
        const uint8_t value481 = *reinterpret_cast<const uint8_t*>(callResult431 + 0x40);
        if ((!((value481 & 1) != 0)) && (!((*reinterpret_cast<const uint64_t*>(callResult431 + 0xc8)) == 0))) {
            const uint64_t value641 = DAT_1458cd038;
            const uint64_t callResult741 = FUN_14076c840(value641, arg1 + 0x208);
            const uint8_t value791 = *reinterpret_cast<const uint8_t*>(callResult741 + 0x40);
            if (!((value791 & 1) != 0)) {
                const uint64_t value851 = *reinterpret_cast<const uint64_t*>(callResult741 + 0xc8);
                return value851;
            } else {
                return static_cast<uint64_t>(0);
            }
        } else {
            const uint64_t value981 = DAT_1458cd038;
            return FUN_14076c840(value981, arg1 + 0x208);
        }
    } else {
        return static_cast<uint64_t>(0);
    }
}
}   // namespace f4m_14073daf0

// @f4 0x14073db80
namespace f4m_14073db80 {
// Stand-in for the 0x14 bytes of object state that precede the field handed in.
struct NavMeshTrailingField {
    int unk00;
};

int FUN_14073db80(int* field)
{
    return field[-5];
}
}   // namespace f4m_14073db80

// @f4 0x14073db90
namespace f4m_14073db90 {
// Always true (a trivial override).
bool FUN_14073db90()
{
    return true;
}
}   // namespace f4m_14073db90

// @f4 0x14073dba0
namespace f4m_14073dba0 {
// Reasoned: calls virtual 0x148 with true.
class FUN_14073dba0_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();    virtual void Set(bool value); // 0x148

    void FUN_14073dba0();
};

void FUN_14073dba0_Object::FUN_14073dba0()
{
    Set(true);
}
}   // namespace f4m_14073dba0

// @f4 0x14073dbc0
namespace f4m_14073dbc0 {
// Does nothing (an empty override or callback).
void FUN_14073dbc0()
{
}
}   // namespace f4m_14073dbc0

// @f4 0x14073dbd0
namespace f4m_14073dbd0 {
extern "C" void FUN_1424ace00(void* self);
extern "C" void* FUN_1400fde70(void* self);
extern "C" void FUN_14074f7d0(void* self, uint32_t id);
extern "C" void* DAT_145aa4288;

struct Cls_14073dbd0 {
    uint8_t unk00[0x28];
    void* vtable28;
    uint8_t unk30[0x1e0];
    void* ptr210;
};

extern "C" void FUN_14073dbd0(Cls_14073dbd0* self)
{
    FUN_1424ace00(&self->unk00[0x28]);
    if (self->ptr210 != nullptr) {
        void* vtbl = self->vtable28;
        uint32_t id = reinterpret_cast<uint32_t(__fastcall*)(void*)>(
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + 8))(&self->unk00[0x28]);
        void* obj = FUN_1400fde70(DAT_145aa4288);
        FUN_14074f7d0(obj, id);
        self->ptr210 = nullptr;
    }
}
}   // namespace f4m_14073dbd0
