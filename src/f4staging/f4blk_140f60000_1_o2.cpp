// src/f4staging/f4blk_140f60000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x140f61050
namespace f4m_140f61050 {
// The two base constructors of the array pair are not declared in BSTArray.h yet;
// they are called here as free functions taking the object pointer.
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, uint32_t count, uint32_t itemSize);

// A container that owns its block through a heap allocator (0x00) and keeps the
// element count in the array base (0x10).
struct FUN_140f61050_Storage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

FUN_140f61050_Storage* FUN_140f61050(FUN_140f61050_Storage* storage, uint32_t count)
{
    FUN_141b10fd0(&storage->allocator);
    FUN_141b10d00(&storage->array);

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&storage->allocator);
    FUN_141b10d50(&storage->array, &functor, count, 8);

    return storage;
}
}   // namespace f4m_140f61050

// @f4 0x140f610b0
namespace f4m_140f610b0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140f610b0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140f610b0

// @f4 0x140f610e0
namespace f4m_140f610e0 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry_140f610e0
{
    void* value;
};

// BSTArray<PointerEntry_140f610e0, BSTArrayHeapAllocator>
struct PointerEntryArray_140f610e0 : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);
bool FUN_141b10d50(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray_140f610e0* FUN_140f610e0(PointerEntryArray_140f610e0* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry_140f610e0));
    return array;
}
}   // namespace f4m_140f610e0

// @f4 0x140f61140
namespace f4m_140f61140 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry_140f61140
{
    void* value;
};

// BSTArray<PointerEntry_140f61140, BSTArrayHeapAllocator>
struct PointerEntryArray_140f61140 : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);
bool FUN_141b10d50(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray_140f61140* FUN_140f61140(PointerEntryArray_140f61140* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry_140f61140));
    return array;
}
}   // namespace f4m_140f61140

// @f4 0x140f611a0
namespace f4m_140f611a0 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry_140f611a0
{
    void* value;
};

// BSTArray<PointerEntry_140f611a0, BSTArrayHeapAllocator>
struct PointerEntryArray_140f611a0 : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);
bool FUN_141b10d50(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray_140f611a0* FUN_140f611a0(PointerEntryArray_140f611a0* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry_140f611a0));
    return array;
}
}   // namespace f4m_140f611a0

// @f4 0x140f61200
namespace f4m_140f61200 {
struct RefBase_140f61200 {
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

struct Elem_140f61200 { RefBase_140f61200* obj; };

struct ScrapArr_140f61200 {
    Elem_140f61200* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_140f61200();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_140f61200::FUN_140f61200() {
    Elem_140f61200* p = data;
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
        FUN_141b111f0();
        size = 0;
    }
    FUN_141b10fc0(&size);
    FUN_141b11250();
}
}   // namespace f4m_140f61200

// @f4 0x140f612b0
namespace f4m_140f612b0 {
struct Member20
{
	char data[0x18];
};

struct Member38
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	Member20 k20;
	Member38 k38;
};
void FUN_140f61200(void* apThis);
void FUN_140f5ead0(Object* apThis);

void FUN_140f612b0(Object* apThis)
{
	FUN_140f61200(&apThis->k38);
	FUN_140f61200(&apThis->k20);
	FUN_140f5ead0(apThis);
}
}   // namespace f4m_140f612b0

// @f4 0x140f612e0
namespace f4m_140f612e0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_140f612e0(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace f4m_140f612e0

// @f4 0x140f61320
namespace f4m_140f61320 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_140f61320(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace f4m_140f61320

// @f4 0x140f613b0
namespace f4m_140f613b0 {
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
Holder* FUN_140f613b0(Holder* holder, uint32_t flags)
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
}   // namespace f4m_140f613b0

// @f4 0x140f61420
namespace f4m_140f61420 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member20
{
	char data[0x18];
};

struct Member38
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	Member20 k20;
	Member38 k38;
};
void FUN_140f61200(void* apThis);
void FUN_140f5ead0(Object* apThis);

Object* FUN_140f61420(Object* apThis, unsigned int auiFlags)
{
	FUN_140f61200(&apThis->k38);
	FUN_140f61200(&apThis->k20);
	FUN_140f5ead0(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140f61420

// @f4 0x140f61490
namespace f4m_140f61490 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class ActorKnowledge : public NiRefObject {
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

// BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator>
struct ActorKnowledgeNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<ActorKnowledge>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t ActorKnowledgeNiPtrArray::Add(const NiPointer<ActorKnowledge>& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<ActorKnowledge>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<ActorKnowledge>*>(data)[index]) NiPointer<ActorKnowledge>(item);
    }
    return index;
}
}   // namespace f4m_140f61490

// @f4 0x140f61500
namespace f4m_140f61500 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class DetectionState : public NiRefObject {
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

// BSTArray<NiPointer<DetectionState>, BSTArrayHeapAllocator>
struct DetectionStateNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<DetectionState>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t DetectionStateNiPtrArray::Add(const NiPointer<DetectionState>& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<DetectionState>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<DetectionState>*>(data)[index]) NiPointer<DetectionState>(item);
    }
    return index;
}
}   // namespace f4m_140f61500

// @f4 0x140f61570
namespace f4m_140f61570 {
struct NiPointerDetectionState;  // NiPointer<DetectionState>

// BSTArray<NiPointer<DetectionState>, BSTArrayHeapAllocator>
struct NiPointerDetectionStateArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerDetectionStateArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<DetectionState>) */);
}
}   // namespace f4m_140f61570

// @f4 0x140f615c0
namespace f4m_140f615c0 {
struct Container
{
    uint8_t unknown000[0x10];
    uint32_t unknown010;
};

uint32_t FUN_140f61960();
void FUN_140f61820(Container* container, uint32_t index);

bool FUN_140f615c0(Container* container, uint32_t index)
{
    if (index < container->unknown010)
    {
        if (FUN_140f61960() == index)
            FUN_140f61820(container, index);
        return true;
    }
    return false;
}
}   // namespace f4m_140f615c0

// @f4 0x140f61610
namespace f4m_140f61610 {
// A pointer that keeps the object it holds alive.  src: RTTI
template <class T>
class NiPointer
{
public:
    T* m_pObject; // 0x00

    T* operator->() const { return m_pObject; }
};

// The value the knowledge heap is ordered by.  src: PDB 2019-10-20
class ActorKnowledgeValue
{
public:
    float m_fValue; // 0x00
};

// What the detection manager remembers about one actor.  src: PDB 2019-10-20
class ActorKnowledge
{
public:
    uint64_t m_unk00;             // 0x00
    uint64_t m_unk08;             // 0x08
    uint64_t m_unk10;             // 0x10
    uint64_t m_unk18;             // 0x18
    uint64_t m_unk20;             // 0x20
    uint64_t m_unk28;             // 0x28
    uint64_t m_unk30;             // 0x30
    uint64_t m_unk38;             // 0x38
    uint64_t m_unk40;             // 0x40
    uint32_t m_unk48;             // 0x48
    ActorKnowledgeValue m_kValue; // 0x4C
};

// The heap's ordering functor; it holds no state.  src: PDB 2019-10-20
class ActorKnowledgeCompare
{
};

// The engine's dynamic array over a heap block: data at 0, capacity at 8, size at 0x10.
template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t aiIndex) { return ((T*)data)[aiIndex]; }
};

// A binary heap over BSTArray, ordered by its Compare base.  src: PDB 2019-10-20
template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public Compare
{
public:
    BSTArray<T, Allocator> HeapArray; // 0x00

protected:
    bool AdjustPriorityImpl(const T& arElement);
    uint32_t MoveUp(uint32_t aiIndex);
    uint32_t MoveDown(uint32_t aiIndex);
};

// Moves the entry that matches arElement to the position its priority now calls for, and reports whether the entry was
// in the heap at all.  src: PC_PDB_2019 0x140f61610
bool BSTBinaryHeap<NiPointer<ActorKnowledge>, ActorKnowledgeCompare, BSTArrayHeapAllocator>::AdjustPriorityImpl(
    const NiPointer<ActorKnowledge>& arElement)
{
    uint32_t uiHeapSize = HeapArray.size;
    uint32_t uiIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < uiHeapSize && uiIndex == (uint32_t)-1; i++)
    {
        if (HeapArray[i].m_pObject == arElement.m_pObject)
            uiIndex = i;
    }

    if (uiIndex < uiHeapSize)
    {
        if (MoveUp(uiIndex) == uiIndex)
            MoveDown(uiIndex);
        return true;
    }
    return false;
}
}   // namespace f4m_140f61610

// @f4 0x140f61690
namespace f4m_140f61690 {
struct RefBase_140f61690 {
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

struct Elem8_140f61690 {
    RefBase_140f61690* obj;
};
struct Elem16_140f61690 {
    RefBase_140f61690* obj;
    uint64_t unk08;
};

struct ScrapArr_140f61690 {
    Elem8_140f61690* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_140f61690(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_140f61690::FUN_140f61690(bool freeMem) {
    Elem8_140f61690* p = data;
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
}   // namespace f4m_140f61690

// @f4 0x140f61730
namespace f4m_140f61730 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_140f61730(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_140f61730

// @f4 0x140f617a0
namespace f4m_140f617a0 {
// FUN_140f617a0: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 8-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_140f617a0 {
    void FUN_140f617a0(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array_140f617a0::FUN_140f617a0(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 8);
}
}   // namespace f4m_140f617a0

// @f4 0x140f617e0
namespace f4m_140f617e0 {
// FUN_140f617e0: reserves room for a_capacity pointer-sized elements in a heap array.

bool FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor* a_functor, uint32_t a_capacity,
                   uint32_t a_valueSize);

struct HeapPointerArray
{
    bool FUN_140f617e0(uint32_t a_capacity);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool HeapPointerArray::FUN_140f617e0(uint32_t a_capacity)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    return FUN_141b10d50(&base, &functor, a_capacity, sizeof(void*));
}
}   // namespace f4m_140f617e0

// @f4 0x140f61930
namespace f4m_140f61930 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void FUN_140f61930(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_140f61930

// @f4 0x140f61960
namespace f4m_140f61960 {
// src: PC_PDB_2019 0x140f61960

// An entry's ordering key, at offset 0x4C of ActorKnowledge.  The heap orders entries by the float value.
union ActorKnowledgeKey
{
    float fValue;
    unsigned int uBits;
};

// One piece of actor knowledge held by the detection manager.
class ActorKnowledge
{
public:
    char m_pad[0x4C];
    ActorKnowledgeKey m_key;
};

// A reference counted pointer to an ActorKnowledge.  Only the raw pointer is modelled.
template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pPointer; }

    T* m_pPointer;
};

// Orders two knowledge entries by their key: both keys are copied whole, then their values compared.
class ActorKnowledgeCompare
{
public:
    bool operator()(const NiPointer<ActorKnowledge>& aLHS, const NiPointer<ActorKnowledge>& aRHS) const
    {
        ActorKnowledgeKey lhsKey;
        ActorKnowledgeKey rhsKey;
        lhsKey.uBits = aLHS->m_key.uBits;
        rhsKey.uBits = aRHS->m_key.uBits;
        return lhsKey.fValue > rhsKey.fValue;
    }
};

// The engine's dynamic array over a heap block: data at 0, capacity at 8, size at 0x10.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex)
    {
        return reinterpret_cast<T*>(data)[auiIndex];
    }
};

// A binary heap over BSTArray, ordered by its Compare base.  src: PC_PDB_2019 0x140f61960
template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public Compare
{
protected:
    unsigned int MoveUp(unsigned int aiIndex);

public:
    BSTArray<T, Allocator> HeapArray;
};

// Moves the entry at aiIndex up while its key orders before its parent's, and returns its new index.
template <class T, class Compare, class Allocator>
unsigned int BSTBinaryHeap<T, Compare, Allocator>::MoveUp(unsigned int aiIndex)
{
    if (aiIndex == 0)
    {
        return 0;
    }

    T tempBuffer;
    memcpy_s(&tempBuffer, sizeof(tempBuffer), &HeapArray[aiIndex], sizeof(tempBuffer));

    unsigned int uiOriginalIndex = aiIndex;

    while (aiIndex > 0)
    {
        unsigned int uiParentIndex = (aiIndex - 1) >> 1;
        if (!Compare()(HeapArray[uiParentIndex], tempBuffer))
        {
            break;
        }

        memcpy_s(&HeapArray[aiIndex], sizeof(T), &HeapArray[uiParentIndex], sizeof(T));
        aiIndex = uiParentIndex;
    }

    if (aiIndex != uiOriginalIndex)
    {
        memcpy_s(&HeapArray[aiIndex], sizeof(T), &tempBuffer, sizeof(T));
    }

    return aiIndex;
}

template class BSTBinaryHeap<NiPointer<ActorKnowledge>, ActorKnowledgeCompare, BSTArrayHeapAllocator>;
}   // namespace f4m_140f61960

// @f4 0x140f61a30
namespace f4m_140f61a30 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object3* m0;
    uint8_t pad8[0x8];
    int m10;
};

struct Object2
{
    Object5* m0;
};

struct Object3
{
    Object4* m0;
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1(void*, void*);
    int m8;
};

bool FUN_140f61a30(Object* arElement, Object2* apArg1)
{
    if (arElement->m10 == 0)
    {
        return false;
    }
    Object3* value3 = arElement->m0;
    if ((void*)apArg1->m0 != (void*)value3->m0)
    {
        void* value4 = value3->m0;
        Object5* value5 = apArg1->m0;
        if (value3->m0 != 0)
        {
            void* value2 = apArg1->m0;
            void* value6 = value3->m0;
            _InterlockedIncrement((long*)&value3->m0->m8);
            value4 = value6;
            value5 = (Object5*)value2;
        }
        apArg1->m0 = (Object5*)value4;
        if (value5 != 0)
        {
            long result = _InterlockedExchangeAdd((long*)&value5->m8, -1);
            if ((result - 1) == 0)
            {
                value5->vf1(value4, apArg1);
            }
        }
    }
    return true;
}
}   // namespace f4m_140f61a30

// @f4 0x140f61a80
namespace f4m_140f61a80 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
struct Object_140f61a80;
struct Object2_140f61a80;
struct Object3_140f61a80;
struct Object4_140f61a80;
struct Object5_140f61a80;

struct Object_140f61a80
{
    Object3_140f61a80* m0;
    uint8_t pad8[0x8];
    int m10;
};

struct Object2_140f61a80
{
    Object5_140f61a80* m0;
};

struct Object3_140f61a80
{
    Object4_140f61a80* m0;
};

struct Object4_140f61a80
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object5_140f61a80
{
    virtual void vf0();
    virtual void vf1(void*, void*);
    int m8;
};

// BSTBinaryHeap<NiPointer<ActorKnowledge>,ActorKnowledgeCompare,BSTArrayHeapAllocator>::PeekImpl in the 2019 PC symbols; placeholder name kept (template: BSTBinaryHeap<NiPointer<ActorKnowledge>,ActorKnowledgeCompare,BSTArrayHeapAllocator>::PeekImpl)
bool FUN_140f61a80(Object_140f61a80* arElement, Object2_140f61a80* apArg1)
{
    if (arElement->m10 == 0)
    {
        return false;
    }
    Object3_140f61a80* value3 = arElement->m0;
    if ((void*)apArg1->m0 != (void*)value3->m0)
    {
        void* value4 = value3->m0;
        Object5_140f61a80* value5 = apArg1->m0;
        if (value3->m0 != 0)
        {
            void* value2 = apArg1->m0;
            void* value6 = value3->m0;
            _InterlockedIncrement((long*)&value3->m0->m8);
            value4 = value6;
            value5 = (Object5_140f61a80*)value2;
        }
        apArg1->m0 = (Object5_140f61a80*)value4;
        if (value5 != 0)
        {
            long result = _InterlockedExchangeAdd((long*)&value5->m8, -1);
            if ((result - 1) == 0)
            {
                value5->vf1(value4, apArg1);
            }
        }
    }
    return true;
}
}   // namespace f4m_140f61a80

// @f4 0x140f61ae0
namespace f4m_140f61ae0 {
// What the detection manager remembers about one actor.  src: PDB 2019-10-20
class ActorKnowledge
{
public:
    virtual ~ActorKnowledge();
    virtual void DeleteThis();

    long DecRefCount() { return _InterlockedDecrement(&m_uiRefCount); }

private:
    long m_uiRefCount; // 0x08
};

// A pointer that keeps the object it holds alive.  src: RTTI
template <class T>
class NiPointer
{
public:
    T* m_pObject; // 0x00

    T* operator->() const { return m_pObject; }

    // Drops this pointer's reference, destroying the object when it was the last one.
    void Release()
    {
        T* pObject = m_pObject;
        if (pObject) {
            if (pObject->DecRefCount() == 0)
                pObject->DeleteThis();
        }
    }
};

// The heap's ordering functor; it holds no state.  src: PDB 2019-10-20
class ActorKnowledgeCompare
{
public:
};

// The engine's dynamic array over a heap block: data at 0, capacity at 8, size at 0x10.
template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t aiIndex) { return ((T*)data)[aiIndex]; }

    // Removes aiCount elements starting at aiFirst and closes the gap.  0x140f61c50
    void RemoveFast(uint32_t aiFirst, uint32_t aiCount);
};

// A binary heap over BSTArray, ordered by its Compare base.  src: PDB 2019-10-20
template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public Compare
{
protected:
    uint32_t MoveDown(uint32_t aiIndex); // 0x140f61820
    bool PopImpl();

public:
    BSTArray<T, Allocator> HeapArray; // 0x00
};

// Removes the top of the heap: the last element takes its place and sinks to where it belongs, and the heap
// gives up its reference to the element it removed.
// src: PC_PDB_2019 0x140f61ae0
bool BSTBinaryHeap<NiPointer<ActorKnowledge>, ActorKnowledgeCompare, BSTArrayHeapAllocator>::PopImpl()
{
    if (HeapArray.size == 0)
        return false;

    if (HeapArray.size == 1) {
        HeapArray.RemoveFast(0, 1);
        return true;
    }

    NiPointer<ActorKnowledge>* pBottom = &HeapArray[HeapArray.size - 1];
    ActorKnowledge* pTop = HeapArray[0].m_pObject;
    HeapArray[0].m_pObject = HeapArray[HeapArray.size - 1].m_pObject;
    pBottom->m_pObject = pTop;
    HeapArray[HeapArray.size - 1].Release();
    --HeapArray.size;
    MoveDown(0);
    return true;
}
}   // namespace f4m_140f61ae0

// @f4 0x140f61b70
namespace f4m_140f61b70 {
// Vtables the array's growth callback carries: the heap allocator's functor and its base.  // src: PDB 1.10.155
extern const unsigned char DAT_142c4a948[];
extern const unsigned char DAT_142c496c8[];

// BSTBinaryHeap<NiPointer<ActorKnowledge>,ActorKnowledgeCompare,BSTArrayHeapAllocator>::MoveUp  // src: PDB 1.10.155
extern void FUN_140f61960(void * apHeap, uint32_t auiIndex);

// ActorKnowledge: what the detection manager remembers about one actor.  Only its reference count is used here.
// src: PDB 1.10.155
class ActorKnowledge
{
public:
    void * pVtbl;         // 0x00
    long m_uiRefCount;    // 0x08
};

// NiPointer<T>: the engine's reference-counted pointer.  Copying one takes a reference on the object it names.
// src: PDB 1.10.155
template <class T>
class NiPointer
{
public:
    NiPointer & operator=(const NiPointer & arOther)
    {
        m_pObject = arOther.m_pObject;
        T * pObject = arOther.m_pObject;
        if (pObject != nullptr)
            _InterlockedIncrement(&pObject->m_uiRefCount);
        m_pObject = pObject;
        return *this;
    }

    T * m_pObject;
};

// ActorKnowledgeCompare: orders the heap's entries.  src: PDB 1.10.155
class ActorKnowledgeCompare
{
};

// BSTArray<T,TAllocator>: the heap block, then the element count.  src: PDB 1.10.155
template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
};

// BSTBinaryHeap<T,TCompare,TAllocator>: a comparer and the heap's array.  src: PDB 1.10.155
template <class T, class TCompare, class TAllocator>
class BSTBinaryHeap : public TCompare
{
public:
    bool PushImpl(const T & arElement);

protected:
    BSTArray<T, TAllocator> HeapArray;
};

// The callback BSTArrayBase::AddUninitialized grows the heap's array through: the functor's vtable and the
// allocator it grows.  // src: PDB 1.10.155
class ArrayAllocatorFunctor
{
public:
    const void * pVftable;               // 0x00
    BSTArrayHeapAllocator * pAllocator;  // 0x08
};

// Pushes one entry onto the heap and restores the heap order; false when the array cannot grow.
// src: PC_PDB_2019 0x140f61b70
template <class T, class TCompare, class TAllocator>
bool BSTBinaryHeap<T, TCompare, TAllocator>::PushImpl(const T & arElement)
{
    ArrayAllocatorFunctor arrayFunctor;
    arrayFunctor.pVftable = (const void *)DAT_142c4a948;
    arrayFunctor.pAllocator = &this->HeapArray;
    uint32_t uiIndex = this->HeapArray.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(arrayFunctor), this->HeapArray.capacity, 8);
    arrayFunctor.pVftable = (const void *)DAT_142c496c8;

    if (uiIndex != 0xFFFFFFFFu)
    {
        T * pSlot = static_cast<T *>(this->HeapArray.data) + uiIndex;
        if (pSlot != nullptr)
            *pSlot = arElement;
    }

    bool bPushed = uiIndex != 0xFFFFFFFFu;
    if (bPushed)
        FUN_140f61960(this, uiIndex);
    return bPushed;
}

template class BSTBinaryHeap<NiPointer<ActorKnowledge>, ActorKnowledgeCompare, BSTArrayHeapAllocator>;
}   // namespace f4m_140f61b70

// @f4 0x140f61c50
namespace f4m_140f61c50 {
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

class ActorKnowledge : public NiRefObject {};
template <class T, class Allocator> class BSTArray;
template <> class BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x140f61c50
void BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator>::RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef NiPointer<ActorKnowledge> Item;
    const unsigned remaining = size - aiIndex - aiHowMany;
    const unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    Item* item = static_cast<Item*>(data) + aiIndex;
    for (unsigned int i = 0; i < aiHowMany; ++i)
        item[i].~Item();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(Item));
    size -= aiHowMany;
}
}   // namespace f4m_140f61c50

// @f4 0x140f61cf0
namespace f4m_140f61cf0 {
// A reference-counted engine object with the count at +0x08.  src: reasoned name
struct RefCounted
{
    virtual void Unknown0();  // +0x00
    virtual void Destroy();   // +0x08
    volatile long refCount;   // +0x08
};

// A count-prefixed array of reference-counted pointers.  src: reasoned name
struct PointerArray
{
    RefCounted** m_pData;   // +0x00
    uint32_t m_uiUnused08;  // +0x08
    uint32_t m_uiUnused0c;  // +0x0c
    uint32_t m_uiCount;     // +0x10

    void Pop();
};

// Releases the last element and shrinks the array by one.  src: reasoned name
void PointerArray::Pop()
{
    RefCounted* p = m_pData[m_uiCount - 1];
    if (p)
    {
        if (_InterlockedDecrement(&p->refCount) == 0)
            p->Destroy();
    }
    --m_uiCount;
}
}   // namespace f4m_140f61cf0

// @f4 0x140f61d20
namespace f4m_140f61d20 {
struct Element
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Container
{
    Element** elements;
    uint8_t unknown008[8];
    uint32_t count;
};

void FUN_140f61d20(Container* container)
{
    uint32_t index = container->count - 1;
    Element* element = container->elements[index];
    if (element != NULL)
    {
        if (_InterlockedDecrement(&element->refCount) == 0)
            element->unknown008();
    }
    --container->count;
}
}   // namespace f4m_140f61d20

// @f4 0x140f61d50
namespace f4m_140f61d50 {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void FUN_141b10f40(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t count, uint32_t itemSize);  // sets the capacity for count items

// src: reasoned name (one instance of a BSTArray template). Passes the current capacity and the wanted count of
// 0x8-byte items to 0x141b10f40 with a heap-allocator functor.
void FUN_140f61d50(HeapArrayForResize* array, uint32_t count)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    FUN_141b10f40(&static_cast<BSTArrayBase&>(*array), allocator, capacity, count, 0x8);
}
}   // namespace f4m_140f61d50

// @f4 0x140f61e20
namespace f4m_140f61e20 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    float m10; // +0x10
    float m14; // +0x14
    float m18; // +0x18
    float m1c; // +0x1c
    float m20; // +0x20
    float m24; // +0x24
    float m28; // +0x28
    float m2c; // +0x2c
    float m30; // +0x30
    float m34; // +0x34
    float m38; // +0x38
    float m3c; // +0x3c
    unsigned int m40; // +0x40
    unsigned int m44; // +0x44
    unsigned int m48; // +0x48
    unsigned int m4c; // +0x4c
    int m50; // +0x50
};


extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142d4b7e0[];

Object* FUN_140f61e20(Object* apArg1)
{
    apArg1->m8 = 0;
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedIncrement((long*)&DAT_145c08e70);
    apArg1->m0 = DAT_142d4b7e0;
    apArg1->m10 = DAT_145c08da0;
    apArg1->m14 = DAT_145c08da4;
    apArg1->m18 = DAT_145c08da8;
    apArg1->m1c = DAT_145c08da0;
    apArg1->m20 = DAT_145c08da4;
    apArg1->m24 = DAT_145c08da8;
    apArg1->m28 = DAT_145c08da0;
    apArg1->m2c = DAT_145c08da4;
    apArg1->m30 = DAT_145c08da8;
    apArg1->m34 = DAT_145c08da0;
    apArg1->m38 = DAT_145c08da4;
    (&apArg1->m3c)[0] = DAT_145c08da8;
    apArg1->m40 = 0xff7fffff;
    apArg1->m44 = 0xff7fffff;
    apArg1->m48 = 0xff7fffff;
    apArg1->m4c = 0xfc18fc18;
    (&apArg1->m50)[0] &= -0x80;
    return apArg1;
}
}   // namespace f4m_140f61e20

// @f4 0x140f61f10
namespace f4m_140f61f10 {
struct Obj {
    void* m_vt;
};
extern "C" char DAT_142c4cc38;
extern "C" long DAT_145c08e70;
extern "C" long __cdecl _InterlockedDecrement(long volatile*);
void FUN_140f61f10(Obj* self) { self->m_vt = &DAT_142c4cc38; _InterlockedDecrement(&DAT_145c08e70); }
}   // namespace f4m_140f61f10

// @f4 0x140f61f30
namespace f4m_140f61f30 {
// The default value the game stores into the entry's float slots when it refreshes them.
extern float DAT_145ac7a08;

// One registry entry: position triplets for the base/alternate/active/inactive states, three
// float slots, a short pair, and a 7-bit mode field whose high bits are kept across updates.
struct Entry {
    unsigned int pad00[4];      // +0x00
    unsigned int base[3];       // +0x10
    unsigned int alt[3];        // +0x1c
    unsigned int active[3];     // +0x28
    unsigned int inactive[3];   // +0x34
    unsigned int v40;           // +0x40
    unsigned int v44;           // +0x44
    unsigned int v48;           // +0x48
    union {
        int pair;               // +0x4c as a dword
        struct {
            short countLo;      // +0x4c
            short countHi;      // +0x4e
        };
    };
    union {
        unsigned int modeRaw;   // +0x50
        struct {
            unsigned int m_a : 2;   // bits 0-1
            unsigned int m_b : 1;   // bit 2
            unsigned int m_c : 1;   // bit 3
            unsigned int m_d : 3;   // bits 4-6
        };
    };
};

// A 4-byte flagged-float argument: byte 0 is the flag, the dword view carries the value.
union FlaggedFloat {
    bool flag;
    float value;
    unsigned int bits;
};

void FUN_140f61f30(Entry* a1, int a2, unsigned int a3, bool a4, FlaggedFloat a5, int a6, const unsigned int* a7, const unsigned int* a8, const unsigned int* a9) {
    a1->modeRaw &= 0xFFFFFF80u;
    a1->pair = a2;
    unsigned int packed = (unsigned int)(a5.flag & 1) | ((a6 & 7) << 1);
    packed = (packed << 1) | (unsigned int)(a4 & 1);
    packed = (packed << 2) | (a3 & 3);
    a1->modeRaw |= packed;
    if (a1->m_c) {
        a5.value = DAT_145ac7a08;
        a1->v40 = a5.bits;
        a1->base[0] = a7[0];
        a1->base[1] = a7[1];
        a1->base[2] = a7[2];
        a1->alt[0] = a9[0];
        a1->alt[1] = a9[1];
        a1->alt[2] = a9[2];
    }
    int m = (a1->countLo > a1->countHi) ? a1->countLo : a1->countHi;
    if (m > 0) {
        a5.value = DAT_145ac7a08;
        a1->v44 = a5.bits;
        a1->active[0] = a8[0];
        a1->active[1] = a8[1];
        a1->active[2] = a8[2];
    } else if (m == 0) {
        a1->inactive[0] = a8[0];
        a1->inactive[1] = a8[1];
        a1->inactive[2] = a8[2];
    }
    a5.value = DAT_145ac7a08;
    a1->v48 = a5.bits;
}
}   // namespace f4m_140f61f30
