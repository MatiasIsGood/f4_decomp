// src/f4staging/f4blk_142810000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSSpinLock.h"

// @f4 0x142817040
namespace f4m_142817040 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_14280e4d0(void*, int);

void* FUN_142817040(void* apArg1, int apArg2)
{
    FUN_14280e4d0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_142817040

// @f4 0x1428170a0
namespace f4m_1428170a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_14280ebb0(void*, int);

void* FUN_1428170a0(void* apArg1, int apArg2)
{
    FUN_14280ebb0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_1428170a0

// @f4 0x142817100
namespace f4m_142817100 {
struct BSLight;  // BSLight

// BSTArray<BSLight*, BSTArrayHeapAllocator>
struct BSLightPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSLight* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSLightPtrArray::Add(BSLight* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSLight*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSLight**>(data)[index]) BSLight*(item);
    }
    return index;
}
}   // namespace f4m_142817100

// @f4 0x142817160
namespace f4m_142817160 {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A scrap array of pointer-sized items.
struct ScrapPointerArray_142817160 : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t FUN_142817160(void* const& a_item);
};

// Appends a copy of a_item and returns its index (the array grows through the scrap allocator's functor).
uint32_t ScrapPointerArray_142817160::FUN_142817160(void* const& a_item)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(void*));
    new (&static_cast<void**>(data)[index]) void*(a_item);
    return index;
}
}   // namespace f4m_142817160

// @f4 0x1428171c0
namespace f4m_1428171c0 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_1428171c0(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_1428171c0

// @f4 0x142817220
namespace f4m_142817220 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_142817220(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::FUN_142817220(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_142817220

// @f4 0x142817280
namespace f4m_142817280 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class BSLight : public NiRefObject {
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

// BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>
struct BSLightNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<BSLight>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t BSLightNiPtrArray::Add(const NiPointer<BSLight>& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<BSLight>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<BSLight>*>(data)[index]) NiPointer<BSLight>(item);
    }
    return index;
}
}   // namespace f4m_142817280

// @f4 0x1428172f0
namespace f4m_1428172f0 {
struct BSLight;  // BSLight

// BSTArray<BSLight*, BSTArrayHeapAllocator>
struct BSLightPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSLightPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSLight*));
}
}   // namespace f4m_1428172f0

// @f4 0x142817330
namespace f4m_142817330 {
struct BSMultiBoundNode;  // BSMultiBoundNode

// BSTArray<BSMultiBoundNode*, BSTArrayHeapAllocator>
struct BSMultiBoundNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSMultiBoundNodePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSMultiBoundNode*));
}
}   // namespace f4m_142817330

// @f4 0x142817370
namespace f4m_142817370 {
struct BSMultiBoundRoom;  // BSMultiBoundRoom
class ScrapHeap;

// BSTArray<BSMultiBoundRoom*, BSScrapArrayAllocator>
struct BSMultiBoundRoomPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSMultiBoundRoomPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSMultiBoundRoom*));
}
}   // namespace f4m_142817370

// @f4 0x1428173b0
namespace f4m_1428173b0 {
struct BSPortal;  // BSPortal

// BSTArray<BSPortal*, BSTArrayHeapAllocator>
struct BSPortalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPortalPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPortal*));
}
}   // namespace f4m_1428173b0

// @f4 0x1428173f0
namespace f4m_1428173f0 {
struct NiPointerBSDeferredDecal_BSDFDecal;  // NiPointer<BSDeferredDecal::BSDFDecal>

// BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>, BSTArrayHeapAllocator>
struct NiPointerBSDeferredDecal_BSDFDecalArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSDeferredDecal_BSDFDecalArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSDeferredDecal::BSDFDecal>) */);
}
}   // namespace f4m_1428173f0

// @f4 0x142817430
namespace f4m_142817430 {
struct NiPointerBSLight;  // NiPointer<BSLight>

// BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>
struct NiPointerBSLightArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSLightArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSLight>) */);
}
}   // namespace f4m_142817430

// @f4 0x142817470
namespace f4m_142817470 {
struct BSMultiBoundNode;  // BSMultiBoundNode

// BSTArray<BSMultiBoundNode*, BSTArrayHeapAllocator>
struct BSMultiBoundNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSMultiBoundNodePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_142817470

// @f4 0x1428174a0
namespace f4m_1428174a0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1428174a0(bool enable);
};

void NiCamera::FUN_1428174a0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1428174a0

// @f4 0x1428174d0
namespace f4m_1428174d0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1428174d0(bool enable);
};

void NiCamera::FUN_1428174d0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1428174d0

// @f4 0x142817500
namespace f4m_142817500 {
struct BSPortal;  // BSPortal

// BSTArray<BSPortal*, BSTArrayHeapAllocator>
struct BSPortalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPortalPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_142817500

// @f4 0x142817530
namespace f4m_142817530 {
struct BSShadowLight;  // BSShadowLight

// BSTArray<BSShadowLight*, BSTArrayHeapAllocator>
struct BSShadowLightPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSShadowLightPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_142817530

// @f4 0x142817560
namespace f4m_142817560 {
struct RefBase_142817560 {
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

struct Elem8_142817560 {
    RefBase_142817560* obj;
};
struct Elem16_142817560 {
    RefBase_142817560* obj;
    uint64_t unk08;
};

struct ScrapArr_142817560 {
    Elem8_142817560* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_142817560(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_142817560::FUN_142817560(bool freeMem) {
    Elem8_142817560* p = data;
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
}   // namespace f4m_142817560

// @f4 0x1428175e0
namespace f4m_1428175e0 {
struct RefBase_1428175e0 {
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

struct Elem8_1428175e0 {
    RefBase_1428175e0* obj;
};
struct Elem16_1428175e0 {
    RefBase_1428175e0* obj;
    uint64_t unk08;
};

struct ScrapArr_1428175e0 {
    Elem8_1428175e0* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_1428175e0(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1428175e0::FUN_1428175e0(bool freeMem) {
    Elem8_1428175e0* p = data;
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
}   // namespace f4m_1428175e0

// @f4 0x1428176c0
namespace f4m_1428176c0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_1428176c0(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1428176c0

// @f4 0x142817710
namespace f4m_142817710 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_142817710(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_142817710

// @f4 0x142817800
namespace f4m_142817800 {
struct NiRTTI;
extern const NiRTTI DAT_146722300;

class ShadowSceneNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* ShadowSceneNode::GetRTTI() const
{
    return &DAT_146722300;
}
}   // namespace f4m_142817800

// @f4 0x142817810
namespace f4m_142817810 {
struct Obj { char m_pad[1]; };
Obj* FUN_142817810(Obj* self) { return (Obj*)((char*)self + 0x170); }
}   // namespace f4m_142817810

// @f4 0x142817820
namespace f4m_142817820 {
struct Obj { char m_pad[1]; };
Obj* FUN_142817820(Obj* self) { return (Obj*)((char*)self + 0xa0); }
}   // namespace f4m_142817820

// @f4 0x142817830
namespace f4m_142817830 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_142817830(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_142817830(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 8);
}
}   // namespace f4m_142817830

// @f4 0x142817880
namespace f4m_142817880 {
class Object_142817880 {
public:
    virtual void* Get();  // slot 0
};

// True when slot 0 returns the given pointer.
bool FUN_142817880(Object_142817880* object, void* expected)
{
    return object->Get() == expected;
}
}   // namespace f4m_142817880

// @f4 0x1428178a0
namespace f4m_1428178a0 {
class Object_1428178a0 {
public:
    virtual void* Get();  // slot 0
};

// True when the other object exists and slot 0 returns this one.
bool FUN_1428178a0(void* self, Object_1428178a0* other)
{
    if (!other) {
        return false;
    }
    return other->Get() == self;
}
}   // namespace f4m_1428178a0

// @f4 0x1428178d0
namespace f4m_1428178d0 {
struct BSMultiBoundNode;  // BSMultiBoundNode

// BSTArray<BSMultiBoundNode*, BSTArrayHeapAllocator>
struct BSMultiBoundNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSMultiBoundNodePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSMultiBoundNode*));
}
}   // namespace f4m_1428178d0

// @f4 0x142817900
namespace f4m_142817900 {
extern "C" {
    void FUN_141b10d10(BSTArrayBase* self, void* param_rdx, uint32_t param_r8, uint32_t param_r9, uint32_t param_rsp_20, uint32_t param_rsp_28);
}





void FUN_142817900(BSTArrayBase* param_rcx, uint32_t param_rdx, uint32_t param_r8, uint32_t param_r9)
{
    void* param_rax = (void*)param_rcx;
    void* param_rdx_deref = *(void**)((uint8_t*)param_rax + 8);
    
    
    
    
    
    
    
    
    
    uint32_t stack_28 = 8;
    uint32_t stack_20 = param_r9;
    uint32_t arg_r8 = param_r8;
    uint32_t arg_rdx = param_rdx;

    FUN_141b10d10(
        (BSTArrayBase*)((uint8_t*)param_rcx + 0x18),
        param_rdx_deref,
        arg_rdx,
        arg_r8,
        stack_20,
        stack_28
    );
}
}   // namespace f4m_142817900

// @f4 0x142817930
namespace f4m_142817930 {
struct BSPortal;  // BSPortal

// BSTArray<BSPortal*, BSTArrayHeapAllocator>
struct BSPortalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPortalPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSPortal*));
}
}   // namespace f4m_142817930

// @f4 0x142817960
namespace f4m_142817960 {
struct NiPointerBSDeferredDecal_BSDFDecal;  // NiPointer<BSDeferredDecal::BSDFDecal>

// BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>, BSTArrayHeapAllocator>
struct NiPointerBSDeferredDecal_BSDFDecalArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBSDeferredDecal_BSDFDecalArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<BSDeferredDecal::BSDFDecal>) */);
}
}   // namespace f4m_142817960

// @f4 0x142817990
namespace f4m_142817990 {
struct NiPointerBSLight;  // NiPointer<BSLight>

// BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>
struct NiPointerBSLightArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBSLightArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<BSLight>) */);
}
}   // namespace f4m_142817990

// @f4 0x142817b30
namespace f4m_142817b30 {
void FUN_142817b30(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_142817b30

// @f4 0x142817b90
namespace f4m_142817b90 {
void FUN_142817b90(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x8);
        base->size -= count;
    }
}
}   // namespace f4m_142817b90

// @f4 0x142817c00
namespace f4m_142817c00 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls142817c00 {
public:
    void* data;             // +0x00
    uint32_t unk08;         // Q4 debt
    uint32_t unk0c;         // Q4 debt
    BSTArrayBase f10;       // +0x10 (size at +0x10)

    void FUN_142817c00(uint32_t p2, uint32_t p3);
};

void Cls142817c00::FUN_142817c00(uint32_t p2, uint32_t p3)
{
    if (p3 == f10.size) {
        if (data != 0) {
            f10.size = 0;
        }
    } else {
        f10.MoveItems(data, p2, p2 + p3, f10.size - p2 - p3, 8);
        f10.size -= p3;
    }
}
}   // namespace f4m_142817c00

// @f4 0x142817c60
namespace f4m_142817c60 {
extern "C" long _InterlockedDecrement(long volatile* value);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        const unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }

private:
    long refCount;
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

class BSDeferredDecal {
public:
    class BSDFDecal : public NiRefObject {};
};
template <class T, class Allocator> class BSTArray;
template <> class BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Remove(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x142817c60
void BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>, BSTArrayHeapAllocator>::Remove(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef NiPointer<BSDeferredDecal::BSDFDecal> Item;
    if (aiHowMany == size) {
        Item* item = static_cast<Item*>(data);
        if (item) {
            const unsigned total = size;
            for (unsigned i = 0; i < total; ++i)
                item[i].~Item();
            size = 0;
        }
    } else {
        Item* item = static_cast<Item*>(data) + aiIndex;
        if (aiHowMany) {
            size_t count = aiHowMany;
            do {
                item->~Item();
                ++item;
            } while (--count);
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(Item));
        size -= aiHowMany;
    }
}
}   // namespace f4m_142817c60

// @f4 0x142817d40
namespace f4m_142817d40 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class BSLight : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>
struct NiPointerBSLightArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x142817d40
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerBSLightArray::Remove(uint32_t index, uint32_t count)
{
    if (count == size) {
        if (data) {
            NiPointer<BSLight>* items = (NiPointer<BSLight>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<BSLight>();
            }
            size = 0;
        }
    } else {
        NiPointer<BSLight>* items = (NiPointer<BSLight>*)data + index;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<BSLight>();
        }
        MoveItems(data, index, index + count, size - index - count, sizeof(NiPointer<BSLight>));
        size -= count;
    }
}
}   // namespace f4m_142817d40

// @f4 0x142817e20
namespace f4m_142817e20 {
// A reference-counted light pointer: the element of the light array.
struct LightPtr {
    void* pObject;
};

// A light array: its heap block, then the element count at offset 0x10.
struct LightArray {
    LightPtr* pBuffer;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t iSize;
};

// A position in the array.
struct LightIterator {
    const LightPtr* pCurrent;
};

// An element index, narrowed to 32 bits where it is used.
struct ArrayIndex {
    __int64 value;

    operator unsigned int() const { return (unsigned int)value; }
};

void FUN_142817d40(LightArray* array, unsigned int index, unsigned int count);

// BSTArray<NiPointer<BSLight>,BSTArrayHeapAllocator>::RemoveAt  // src: PDB 1.10.155
// Removes the element at the given position and writes the position of its successor to the result,
// or null when the array became empty, and returns that result.
LightIterator* FUN_142817e20(LightArray* array, LightIterator* result, const LightIterator* aWhere)
{
    ArrayIndex index = { aWhere->pCurrent - array->pBuffer };
    FUN_142817d40(array, index, 1u);
    if (array->iSize == 0) {
        result->pCurrent = nullptr;
    } else {
        result->pCurrent = array->pBuffer + index;
    }
    return result;
}
}   // namespace f4m_142817e20

// @f4 0x142817e90
namespace f4m_142817e90 {
class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    virtual void DeleteThis();

    volatile long refCount;
};

struct SmartPtr_142817e90 {
    ~SmartPtr_142817e90()
    {
        BSIntrusiveRefCounted* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }

    BSIntrusiveRefCounted* ptr;
};

struct Iterator {
    Iterator(SmartPtr_142817e90* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    SmartPtr_142817e90* ptr;
};

struct SmartPtrArray {
    Iterator FUN_142817e90(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    SmartPtr_142817e90* Data() { return static_cast<SmartPtr_142817e90*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator SmartPtrArray::FUN_142817e90(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    Data()[index].~SmartPtr_142817e90();
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(SmartPtr_142817e90));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_142817e90

// @f4 0x142817f50
namespace f4m_142817f50 {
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

// A BSTArray of counted pointers.
struct PointerArray_142817f50 : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void FUN_142817f50(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray_142817f50::FUN_142817f50(uint32_t a_index, uint32_t a_count)
{
	uint32_t tail = size - a_index - a_count;
	uint32_t moveCount = tail < a_count ? tail : a_count;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + a_index;
	for (uint32_t i = 0; i < a_count; ++i)
		items[i].Release();
	MoveItems(data, a_index, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= a_count;
}
}   // namespace f4m_142817f50
