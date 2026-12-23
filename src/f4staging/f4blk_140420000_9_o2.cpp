// src/f4staging/f4blk_140420000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x140429000
namespace f4m_140429000 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1401ab1c0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140429000(void* object, uint32_t flags)
{
    FUN_1401ab1c0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140429000

// @f4 0x140429060
namespace f4m_140429060 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised
extern long DAT_145c08e70;    // count of live reference-counted objects

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* object, bool aligned);

class NiRefObject
{
public:
    uint32_t refCount;

    virtual ~NiRefObject()
    {
        _InterlockedDecrement(&DAT_145c08e70);
    }
};

class BSHandleRefObject : public NiRefObject
{
public:
    virtual ~BSHandleRefObject()
    {
        refCount &= 0x3ff;
    }
};

BSHandleRefObject* FUN_140429060(BSHandleRefObject* object, unsigned int flags)
{
    object->BSHandleRefObject::~BSHandleRefObject();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140429060

// @f4 0x1404290c0
namespace f4m_1404290c0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);   // MemoryManager::Deallocate
void FUN_141b96670(void* object) throw();                            // NiExtraData destructor body

class __declspec(novtable) NiRefObject
{
public:
    virtual ~NiRefObject() {}
    virtual void DeleteThis() throw();

    long m_uiRefCount;  // 08
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object && _InterlockedDecrement(&object->m_uiRefCount) == 0)
            object->DeleteThis();
    }

    T* m_pObject;
};

class __declspec(novtable) NiExtraData : public NiRefObject
{
public:
    virtual ~NiExtraData() { FUN_141b96670(this); }

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    const char* m_kName;  // 10 (BSFixedString)
};

namespace
{
    // src: RTTI (BSTextureExtra in an anonymous namespace, derived from NiExtraData).
    class __declspec(novtable) BSTextureExtra : public NiExtraData
    {
    public:
        virtual ~BSTextureExtra() throw() {}

        void* ScalarDeletingDestructor(unsigned int flags);

        NiPointer<NiRefObject> texture;  // 18
    };
}

// src: RTTI. BSTextureExtra, virtual slot 0 (scalar deleting destructor).
void* BSTextureExtra::ScalarDeletingDestructor(unsigned int flags)
{
    this->BSTextureExtra::~BSTextureExtra();
    if (flags & 1)
        NiExtraData::operator delete(this);
    return this;
}
}   // namespace f4m_1404290c0

// @f4 0x140429130
namespace f4m_140429130 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_1401c85b0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140429130(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[1]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    FUN_1401c85b0(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140429130

// @f4 0x1404291a0
namespace f4m_1404291a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_140c7cf30(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1404291a0(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[3]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    FUN_140c7cf30(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1404291a0

// @f4 0x140429210
namespace f4m_140429210 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140429210(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_140429210

// @f4 0x140429260
namespace f4m_140429260 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1403eb410(void*, int);
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);

void* FUN_140429260(void* apArg1, int apArg2)
{
    FUN_1403eb410(apArg1, apArg2);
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
}   // namespace f4m_140429260

// @f4 0x1404292c0
namespace f4m_1404292c0 {
struct ReferenceFactory
{
    const void* vtable;
};
struct MemoryManager;

extern const void* const DAT_142c884e8[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_140151c30(uint8_t formType);
void FUN_140151af0(ReferenceFactory* factory);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

ReferenceFactory* FUN_1404292c0(ReferenceFactory* factory, uint32_t deleteFlags)
{
    factory->vtable = DAT_142c884e8;
    FUN_140151c30(0x40);
    FUN_140151af0(factory);

    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_1404292c0

// @f4 0x140429350
namespace f4m_140429350 {
struct Item;

// A BSTArray of item pointers: the heap block, its capacity and the element count.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a pointer to the array; returns its index, or UINT32_MAX when no slot could be added.
uint32_t FUN_140429350(ItemArray* array, Item* const& item)
{
    uint32_t index = array->AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(array), array->capacity,
                                             sizeof(Item*));
    if (index != UINT32_MAX)
    {
        Item** slot = static_cast<Item**>(array->data) + index;
        if (slot)
        {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140429350

// @f4 0x1404293b0
namespace f4m_1404293b0 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1404293b0(BSTEventSinkBSAnimationGraphEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSAnimationGraphEventPtrArray::FUN_1404293b0(BSTEventSinkBSAnimationGraphEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSAnimationGraphEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSAnimationGraphEvent**>(data)[index]) BSTEventSinkBSAnimationGraphEvent*(item);
    }
    return index;
}
}   // namespace f4m_1404293b0

// @f4 0x140429410
namespace f4m_140429410 {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140429410(BSTEventSinkInventoryInterface_CountChangedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkInventoryInterface_CountChangedEventPtrArray::FUN_140429410(BSTEventSinkInventoryInterface_CountChangedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkInventoryInterface_CountChangedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkInventoryInterface_CountChangedEvent**>(data)[index]) BSTEventSinkInventoryInterface_CountChangedEvent*(item);
    }
    return index;
}
}   // namespace f4m_140429410

// @f4 0x140429470
namespace f4m_140429470 {
struct BSTEventSinkActivation_Event;  // BSTEventSink<Activation::Event>

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActivation_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140429470(BSTEventSinkActivation_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkActivation_EventPtrArray::FUN_140429470(BSTEventSinkActivation_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkActivation_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkActivation_Event**>(data)[index]) BSTEventSinkActivation_Event*(item);
    }
    return index;
}
}   // namespace f4m_140429470

// @f4 0x1404294d0
namespace f4m_1404294d0 {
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
uint32_t FUN_1404294d0(ScrapPointerArray* array, void* const& value)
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
}   // namespace f4m_1404294d0

// @f4 0x140429530
namespace f4m_140429530 {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<512> SmallPointerStorage_140429530;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_140429530> SmallPointerAllocator_140429530;

// An array of up to 64 pointers held inline, growing to a heap block as needed.
class SmallPointerArray_140429530 : public SmallPointerStorage_140429530
{
public:
    BSTArrayBase base;  // 0x208
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140429530(SmallPointerArray_140429530* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_140429530 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_140429530

// @f4 0x1404295b0
namespace f4m_1404295b0 {
// src: RTTI (class key)
class TESBoundObject;

class ScrapHeap;

// BSTArray<TESBoundObject*, BSScrapArrayAllocator>
struct TESBoundObjectPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(TESBoundObject*&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t TESBoundObjectPtrArrayScrap::Add(TESBoundObject*&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESBoundObject*));
    new (&static_cast<TESBoundObject**>(data)[index]) TESBoundObject*(static_cast<TESBoundObject*&&>(item));
    return index;
}
}   // namespace f4m_1404295b0

// @f4 0x140429610
namespace f4m_140429610 {
// BSTTuple<bhkNPCollisionObject*,bhkNPCollisionObject*>
struct BSTTupleBhkNPCollisionObjectBhkNPCollisionObject {
    BSTTupleBhkNPCollisionObjectBhkNPCollisionObject(const BSTTupleBhkNPCollisionObjectBhkNPCollisionObject& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint64_t value1;
};
class ScrapHeap;

// BSTArray<BSTTuple<bhkNPCollisionObject*,bhkNPCollisionObject*>, BSScrapArrayAllocator>
struct BSTTupleBhkNPCollisionObjectBhkNPCollisionObjectArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(BSTTupleBhkNPCollisionObjectBhkNPCollisionObject&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BSTTupleBhkNPCollisionObjectBhkNPCollisionObjectArrayScrap::Add(BSTTupleBhkNPCollisionObjectBhkNPCollisionObject&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBhkNPCollisionObjectBhkNPCollisionObject));
    new (&static_cast<BSTTupleBhkNPCollisionObjectBhkNPCollisionObject*>(data)[index]) BSTTupleBhkNPCollisionObjectBhkNPCollisionObject(static_cast<BSTTupleBhkNPCollisionObjectBhkNPCollisionObject&&>(item));
    return index;
}
}   // namespace f4m_140429610

// @f4 0x140429670
namespace f4m_140429670 {
struct Object;
struct Arg1;
struct Elem2_8;
struct Type3_0;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	Type3_0* p0;
	unsigned int u8;
};

struct Elem2_8
{
	Type3_0* p0;
	unsigned int u8;
	char pad0c[0x4];
};

struct Type3_0
{
	char pad00[0x8];
	volatile long u8;
};



unsigned int FUN_140429670(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 0x10);
	Elem2_8* v1 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	unsigned int v2 = (unsigned int)r0;
	if (v1)
	{
	v1->p0 = apArg1->p0;
	Type3_0* v3 = (Type3_0*)apArg1->p0;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	v1->p0 = v3;
	v1->u8 = apArg1->u8;
	}
	return v2;
}
}   // namespace f4m_140429670

// @f4 0x1404296f0
namespace f4m_1404296f0 {
struct Entry
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
};

// A scrap-heap array of 0x28-byte entries.
struct EntryStorage
{
	uint32_t FUN_1404296f0(const Entry& a_value);

	BSScrapArrayAllocator allocator;  // 00
	BSTArrayBase          base;       // 18
};

void ConstructScrapArrayEntries(EntryStorage* a_storage, uint32_t a_index, uint32_t a_count, const Entry& a_value);

// src: reasoned - appends a copy of a_value; returns its index, or -1 when the array could not grow.
uint32_t EntryStorage::FUN_1404296f0(const Entry& a_value)
{
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
	uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(Entry));
	if (index != (uint32_t)-1)
		ConstructScrapArrayEntries(this, index, 1, a_value);
	return index;
}
}   // namespace f4m_1404296f0

// @f4 0x140429760
namespace f4m_140429760 {
class ScrapHeap; // src: PDB 1.10.155

// The object held by an intrusive smart pointer; its first word is the ref count.  // src: PDB 1.10.155
struct BipedAnim
{
    volatile long refCount;
};

// BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct BipedAnimPtr
{
    BipedAnim* pPtr;
};

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct BSScrapArrayAllocator
{
    ScrapHeap* pScrapHeap;
    BipedAnimPtr* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142c49db8[];

// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
uint32_t FUN_141b10d80(BSTArrayBase* base, ScrapAllocatorFunctor* functor, uint32_t allocSize, uint32_t itemSize);

// BSTArray<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>  // src: PDB 1.10.155
struct BipedAnimScrapArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::Add  // src: PDB 1.10.155
uint32_t FUN_140429760(BipedAnimScrapArray* array, const BipedAnimPtr* value)
{
    ScrapAllocatorFunctor functor;
    functor.vftable = DAT_142c49db8;
    functor.pAllocator = &array->allocator;
    uint32_t index = FUN_141b10d80(&array->base, &functor, array->allocator.uiAllocSize, 8u);
    if (index != 0xFFFFFFFFu)
    {
        BipedAnimPtr* dest = &array->allocator.pBuffer[index];
        if (dest != nullptr)
        {
            dest->pPtr = value->pPtr;
            if (value->pPtr != nullptr)
                _InterlockedIncrement(&value->pPtr->refCount);
        }
    }
    return index;
}
}   // namespace f4m_140429760

// @f4 0x1404297d0
namespace f4m_1404297d0 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** FUN_140305650(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t FUN_1404297d0(PointerBlockPool* pool, void* const* value)
{
    void** slot = FUN_140305650(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_1404297d0

// @f4 0x140429800
namespace f4m_140429800 {
// Ten values copied as one block.
struct EntryData {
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
};

// Three flag bytes copied as one block.
struct EntryFlags {
    uint8_t unk0;
    uint8_t unk1;
    uint8_t unk2;
};

// A 0x38-byte record kept in a pooled list.
struct PoolEntry {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    EntryData data;
    uint8_t unk34;
    EntryFlags flags;
};

// A list of records allocated from fixed-size blocks.
struct PoolList {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    uint32_t count;

    PoolEntry* FUN_14042e540();
    uint32_t FUN_140429800(const PoolEntry& entry);
};

// Appends a copy of the entry to the list and returns the new entry's index.
uint32_t PoolList::FUN_140429800(const PoolEntry& entry)
{
    PoolEntry* slot = FUN_14042e540();
    if (slot) {
        slot->unk00 = entry.unk00;
        slot->unk04 = entry.unk04;
        slot->unk08 = entry.unk08;
        slot->data = entry.data;
        slot->unk34 = entry.unk34;
        slot->flags = entry.flags;
    }
    return count - 1;
}
}   // namespace f4m_140429800

// @f4 0x1404298a0
namespace f4m_1404298a0 {
// src: PC_PDB_2019 0x1404298a0
class TESQuest;
class TESGlobal;
class TESObjectCELL;
class BGSKeyword;
class BGSPreviewTransformData;
class ScrapHeap;
class BSExtraData;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;

namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

enum FormType : unsigned char {
    kLeveledItem = 0x38,
    kActorReference = 0x41
};  // src: modding community

// src: modding community
class TESForm {
public:
    virtual ~TESForm();

    void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFlags;
    FormType formType;
};

// src: modding community
class TESObject : public TESForm {};

// src: RTTI
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

namespace BGSMod {
namespace Template {
class Items : public BaseFormComponent {
    BSTArrayHeapAllocator itemAllocator;
    BSTArrayBase items;
};
}
}

// src: RTTI
class BGSPreviewTransform : public BaseFormComponent {
    BGSPreviewTransformData* transform;
};

// The tag set is indexed separately from the form component.
// src: PC_PDB_2019 0x140055080
class BGSSoundTagComponent : public BaseFormComponent {};

// src: PC_PDB_2019 0x1404298a0
class TESBoundObject : public TESObject {
public:
    struct BOUND_DATA {
        short minX, minY, minZ;
        short maxX, maxY, maxZ;
    };

    BOUND_DATA BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};

// src: modding community
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    long refCount;
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class BGSInventoryListEvent {
public:
    struct Event;
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

// src: modding community
template <class Event>
class BSTEventSource {
    struct SinkArray {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase base;
    };

    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community
struct __declspec(align(16)) NiPoint3A {
    float x;
    float y;
    float z;
};

// src: modding community
struct OBJ_REFR {
    NiPoint3A angle;
    NiPoint3A location;
    TESBoundObject* objectReference;
};

class Actor;
class ExtraDataList;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : ptr(other.ptr) {
        if (ptr)
            ptr->IncRef();
    }
    ~BSTSmartPointer() {
        if (ptr)
            ptr->DecRef();
    }
    BSTSmartPointer& operator=(T* value) {
        if (value != ptr) {
            if (value)
                value->IncRef();
            if (ptr)
                ptr->DecRef();
            ptr = value;
        }
        return *this;
    }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};  // src: PC_PDB_2019 0x1403fbb00

struct INSTANCE_FILTER;

// src: modding community
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    Actor* AsActor();
    TESBoundObject* GetObjectReference() const { return data.objectReference; }
    unsigned short GetCalcLevel(bool) const throw();  // src: PC_PDB_2019 0x14047f570
    void AddInventoryItem(TESBoundObject*, BSTSmartPointer<ExtraDataList>, unsigned int,
        TESObjectREFR*, const INSTANCE_FILTER*, const TESObjectREFR*) throw();  // src: PC_PDB_2019 0x1403fbb00

    TESObjectCELL* parentCell;
    OBJ_REFR data;
};

class Actor : public TESObjectREFR {};  // src: modding community

inline Actor* TESObjectREFR::AsActor() {
    return formType == kActorReference ? static_cast<Actor*>(this) : 0;
}  // src: reasoned name from the actor form type

class TESActorBaseData : public BaseFormComponent {
public:
    unsigned short GetLevel() const throw();  // src: PC_PDB_2019 0x1401497f0
};

class TESActorBase : public TESBoundObject, public TESActorBaseData {};  // src: RTTI

static_assert(sizeof(TESBoundObject) == 0x68, "TESBoundObject layout");
static_assert(offsetof(TESObjectREFR, data) + offsetof(OBJ_REFR, objectReference) == 0xe0,
    "Reference base object layout");

class MemoryManager;
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;

// src: PC_PDB_2019 0x141b0efd0
class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager&>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned) throw();
    void Deallocate(void* block, bool aligned) throw();

protected:
    static void UpdateInitState(char*, unsigned int*) throw();
};

// src: RTTI
struct BSIntrusiveRefCounted {
    long refCount;
};

// src: PC_PDB_2019 0x140080410
class BaseExtraList {
    BSExtraData* head;
    BSExtraData** tail;
    void* presence;
};

// src: PC_PDB_2019 0x141b10910
class BSReadWriteLock {
    unsigned int writerThread;
    unsigned int lockState;
};

// src: PC_PDB_2019 0x140080750
class ExtraDataList : public BSIntrusiveRefCounted {
public:
    ExtraDataList() throw();
    ~ExtraDataList() throw();
    void SetFromAlias(TESQuest*, unsigned int) throw();  // src: PC_PDB_2019 0x14008a750

    void IncRef() { _InterlockedIncrement(&refCount); }

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0)
            delete this;
    }

    static void* operator new(size_t size) throw() { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) throw() { MemoryManager::GetSingleton().Deallocate(block, false); }

private:
    BaseExtraList extraData;
    BSReadWriteLock lock;
};

static_assert(sizeof(ExtraDataList) == 0x28, "ExtraDataList layout");

// src: PC_PDB_2019 0x1404298a0
class ContainerItemExtra {
public:
    ~ContainerItemExtra() throw();
    bool IsDefault() const throw();
    void AddToExtraDataList(BSTSmartPointer<ExtraDataList>, TESBoundObject*) const throw();

    TESForm* pOwnerForm;
    union {
        TESGlobal* pOwnerGlobal;
        int iOwnerRank;
        void* pUnion;
    };
    float fHealthMult;
};

// src: PC_PDB_2019 0x141b114b0
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate() throw();

    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

void FUN_141b10d00(BSTArrayBase*) throw();
bool FUN_141b10d50(BSTArrayBase*, const BSTArrayBase::IAllocatorFunctor&, unsigned int, unsigned int) throw();
void FUN_141b10fc0(BSTArrayBase*) throw();

// src: PC_PDB_2019 0x14015bdb0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    explicit BSTArray(unsigned int reserve) {
        FUN_141b10d00(this);
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        FUN_141b10d50(this, allocator, reserve, sizeof(T));
    }

    ~BSTArray() {
        if (this->data) {
            const unsigned int count = size;
            T* items = static_cast<T*>(this->data);
            for (unsigned int index = 0; count > index; ++index)
                items[index].~T();
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(unsigned int reserve) : BSTArray<T, BSScrapArrayAllocator>(reserve) {}
};

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};  // src: PC_PDB_2019 0x1404298a0

struct INSTANCE_FILTER {
    unsigned int uiLevelOverride;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<BSTTuple<BGSKeyword*, unsigned int> > KeywordChanceA;
};

struct CALCED_OBJECT {
    TESBoundObject* object;
    TESForm* source;
    int count;
    ContainerItemExtra itemExtra;
    INSTANCE_FILTER instanceFilter;
};  // src: reasoned names from the calculated object passed to inventory

static_assert(sizeof(CALCED_OBJECT) == 0x58, "CALCED_OBJECT layout");

enum LeveledListAllBelowForce {
    kUseListFlags
};  // src: reasoned name from the default leveled-list calculation

class TESLeveledList : public BaseFormComponent {
public:
    void CalculateCurrentFormList(unsigned short, unsigned short, BSScrapArray<CALCED_OBJECT>&,
        LeveledListAllBelowForce, bool, INSTANCE_FILTER*, const char*) throw();  // src: PC_PDB_2019 0x14015bdb0
};

class TESLevItem : public TESBoundObject, public TESLeveledList {};  // src: RTTI

class AddAliasContainerListFunctor {
public:
    void AddAliasContainerObject(TESBoundObject* apObject, int aiCount, ContainerItemExtra* apItemExtra,
        TESQuest* apQuest, unsigned int auiAliasID, const INSTANCE_FILTER* apInstanceFilter) throw();

    TESObjectREFR& rRef;
    TESQuest* pQuest;
    unsigned int uiAliasID;
};

// src: PC_PDB_2019 0x1404298a0
void AddAliasContainerListFunctor::AddAliasContainerObject(TESBoundObject* apObject, int aiCount,
    ContainerItemExtra* apItemExtra, TESQuest* apQuest, unsigned int auiAliasID,
    const INSTANCE_FILTER* apInstanceFilter) throw() {
    if (!apObject)
        return;

    if (apObject->formType == kLeveledItem) {
        BSScrapArray<CALCED_OBJECT> calcobjA(16);
        TESObjectREFR* ref = &rRef;
        Actor* actor = ref->AsActor();
        TESActorBase* actorBase = actor ? static_cast<TESActorBase*>(ref->GetObjectReference()) : 0;
        unsigned short level = actorBase ? actorBase->GetLevel() : ref->GetCalcLevel(true);
        static_cast<TESLevItem*>(apObject)->CalculateCurrentFormList(
            level, static_cast<unsigned short>(abs(aiCount)), calcobjA, kUseListFlags, true, 0, 0);

        unsigned int index = 0;
        if (calcobjA.size) {
            do {
                CALCED_OBJECT& entry = calcobjA[index];
                AddAliasContainerObject(entry.object, entry.count, &entry.itemExtra, apQuest, auiAliasID,
                    &entry.instanceFilter);
            } while (++index < calcobjA.size);
        }
    } else {
        if (apItemExtra && apItemExtra->IsDefault())
            apItemExtra = 0;

        BSTSmartPointer<ExtraDataList> extraList;
        if (apItemExtra || apQuest) {
            extraList = new ExtraDataList;
            if (apItemExtra)
                apItemExtra->AddToExtraDataList(extraList, apObject);
            if (apQuest)
                extraList->SetFromAlias(apQuest, auiAliasID);
        }
        rRef.AddInventoryItem(apObject, extraList, aiCount, 0, apInstanceFilter, 0);
    }
}
}   // namespace f4m_1404298a0

// @f4 0x140429ba0
namespace f4m_140429ba0 {
// Does nothing (an empty override or callback).
void FUN_140429ba0()
{
}
}   // namespace f4m_140429ba0

// @f4 0x140429bb0
namespace f4m_140429bb0 {
struct BSTEventSinkActorValueEvents_ActorValueChangedEvent;  // BSTEventSink<ActorValueEvents::ActorValueChangedEvent>

// BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkActorValueEvents_ActorValueChangedEvent*));
}
}   // namespace f4m_140429bb0

// @f4 0x140429bf0
namespace f4m_140429bf0 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSAnimationGraphEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSAnimationGraphEvent*));
}
}   // namespace f4m_140429bf0

// @f4 0x140429c30
namespace f4m_140429c30 {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkInventoryInterface_CountChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkInventoryInterface_CountChangedEvent*));
}
}   // namespace f4m_140429c30

// @f4 0x140429c70
namespace f4m_140429c70 {
struct BSTEventSinkActivation_Event;  // BSTEventSink<Activation::Event>

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActivation_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkActivation_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkActivation_Event*));
}
}   // namespace f4m_140429c70

// @f4 0x140429cb0
namespace f4m_140429cb0 {
struct BSTEventSourceBSAnimationGraphEvent;  // BSTEventSource<BSAnimationGraphEvent>
class ScrapHeap;

// BSTArray<BSTEventSource<BSAnimationGraphEvent>*, BSScrapArrayAllocator>
struct BSTEventSourceBSAnimationGraphEventPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSourceBSAnimationGraphEventPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSourceBSAnimationGraphEvent*));
}
}   // namespace f4m_140429cb0

// @f4 0x140429cf0
namespace f4m_140429cf0 {
struct NiAVObject;  // NiAVObject
class ScrapHeap;

// BSTArray<NiAVObject*, BSScrapArrayAllocator>
struct NiAVObjectPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiAVObjectPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiAVObject*));
}
}   // namespace f4m_140429cf0

// @f4 0x140429d30
namespace f4m_140429d30 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x200>, public BSTArrayBase {
public:
    uint32_t FUN_140429d30();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_140429d30()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x200> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_140429d30

// @f4 0x140429d70
namespace f4m_140429d70 {
struct TESBoundObject;  // TESBoundObject
class ScrapHeap;

// BSTArray<TESBoundObject*, BSScrapArrayAllocator>
struct TESBoundObjectPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESBoundObjectPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESBoundObject*));
}
}   // namespace f4m_140429d70

// @f4 0x140429db0
namespace f4m_140429db0 {
struct BSTTupleTESBoundObjectTESObjectREFR_HandleOutfitItemsFunctor_SecondData;  // BSTTuple<TESBoundObject*,TESObjectREFR::HandleOutfitItemsFunctor::SecondData>

// BSTArray<BSTTuple<TESBoundObject*,TESObjectREFR::HandleOutfitItemsFunctor::SecondData>, BSTArrayHeapAllocator>
struct BSTTupleTESBoundObjectTESObjectREFR_HandleOutfitItemsFunctor_SecondDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleTESBoundObjectTESObjectREFR_HandleOutfitItemsFunctor_SecondDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<TESBoundObject*,TESObjectREFR::HandleOutfitItemsFunctor::SecondData>) */);
}
}   // namespace f4m_140429db0

// @f4 0x140429df0
namespace f4m_140429df0 {
struct BSTTupleBhkNPCollisionObjectBhkNPCollisionObject;  // BSTTuple<bhkNPCollisionObject*,bhkNPCollisionObject*>
class ScrapHeap;

// BSTArray<BSTTuple<bhkNPCollisionObject*,bhkNPCollisionObject*>, BSScrapArrayAllocator>
struct BSTTupleBhkNPCollisionObjectBhkNPCollisionObjectArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBhkNPCollisionObjectBhkNPCollisionObjectArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<bhkNPCollisionObject*,bhkNPCollisionObject*>) */);
}
}   // namespace f4m_140429df0

// @f4 0x140429e30
namespace f4m_140429e30 {
struct BSTTupleNiPointerBhkNPCollisionObjectBaseUint;  // BSTTuple<NiPointer<bhkNPCollisionObjectBase>,uint>
class ScrapHeap;

// BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>,uint>, BSScrapArrayAllocator>
struct BSTTupleNiPointerBhkNPCollisionObjectBaseUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleNiPointerBhkNPCollisionObjectBaseUintArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<NiPointer<bhkNPCollisionObjectBase>,uint>) */);
}
}   // namespace f4m_140429e30

// @f4 0x140429e70
namespace f4m_140429e70 {
struct Anonymous_namespace_ColObjSaveLoad;  // `anonymous_namespace'::ColObjSaveLoad
class ScrapHeap;

// BSTArray<`anonymous_namespace'::ColObjSaveLoad, BSScrapArrayAllocator>
struct Anonymous_namespace_ColObjSaveLoadArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_ColObjSaveLoadArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(`anonymous_namespace'::ColObjSaveLoad) */);
}
}   // namespace f4m_140429e70

// @f4 0x140429eb0
namespace f4m_140429eb0 {
struct BSTSmartPointerBipedAnimBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>
class ScrapHeap;

// BSTArray<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>
struct BSTSmartPointerBipedAnimBSTSmartPointerIntrusiveRefCountArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBipedAnimBSTSmartPointerIntrusiveRefCountArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_140429eb0

// @f4 0x140429ef0
namespace f4m_140429ef0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_140429ef0(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 512); }
}   // namespace f4m_140429ef0

// @f4 0x140429f00
namespace f4m_140429f00 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* FUN_140429f00(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, static_cast<uint64_t>(count) * 16, 0, false);
}
}   // namespace f4m_140429f00

// @f4 0x140429f50
namespace f4m_140429f50 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerRefrAudioUtils_RefrLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerRefrAudioUtils_RefrLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerRefrAudioUtils_RefrLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_140429f50(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerRefrAudioUtils_RefrLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntryAllocator::FUN_140429f50(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerRefrAudioUtils_RefrLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry), 0, false);
}
}   // namespace f4m_140429f50

// @f4 0x140429fb0
namespace f4m_140429fb0 {
struct EmptyPairStorage
{
    void* context;
    void* value;
};

extern unsigned int DAT_1438cce00;
extern unsigned char DAT_1438cc980;
extern void FUN_141b0f450(void* allocator, unsigned int* state);
extern void* FUN_141b0efd0(void* allocator, size_t size, unsigned int alignment, bool enabled);

// src: reasoned name; allocates a two-pointer record and initializes its value to null.
EmptyPairStorage* AllocateNullPairRecord()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    EmptyPairStorage* object = static_cast<EmptyPairStorage*>(
        FUN_141b0efd0(&DAT_1438cc980, 16, 0, false));
    if (object) {
        object->value = 0;
        return object;
    }
    return 0;
}
}   // namespace f4m_140429fb0
