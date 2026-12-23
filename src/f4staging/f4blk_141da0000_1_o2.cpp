// src/f4staging/f4blk_141da0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x141da1060
namespace f4m_141da1060 {
// src: PC_PDB_2019 0x141da1060
// Stores a pointer property for one body, creating or growing the property's buffer first when needed.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkContainerHeapAllocator
{
    class Allocator : public hkMemoryAllocator
    {
    };
};

extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc

template <typename T>
class hkArray
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBitField
{
public:
    void set(int index) { m_storage.m_words[index >> 5] |= (1 << (index & 0x1f)); }

    struct Storage
    {
        hkArray<uint32_t> m_words;
    };
    Storage m_storage;
};

struct hknpBodyId
{
    uint32_t value() const { return m_serialAndIndex; }

    uint32_t m_serialAndIndex;
};

template <typename KEY>
struct hkMapOperations
{
};

template <typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    VAL getWithDefault(KEY key, VAL def) const;
    unsigned int insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

struct hknpBody
{
    uint8_t data[0x90];
};

class hknpBodyManager
{
public:
    struct PropertyBuffer
    {
        static PropertyBuffer* construct(int propertySize, int capacity, const PropertyBuffer* source);
        static void destruct(PropertyBuffer* buffer);

        int m_bufferSize;
        int m_propertySize;
        hkBitField m_occupancy;
        uint32_t m_numBodies;
        uint32_t pad1c;
        void* m_properties;
    };

    template <typename T>
    void setProperty(hknpBodyId bodyId, unsigned short key, const T& value);

    void* m_world;
    void* m_motionManager;
    hkArray<hknpBody> m_bodies;
    uint8_t unk20[0x48 - 0x20];
    hkMapBase<unsigned short, PropertyBuffer*> m_propertyMap;
};

template <>
void hknpBodyManager::setProperty<void*>(hknpBodyId bodyId, unsigned short key, void* const& value)
{
    PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
    if (!buffer)
    {
        buffer = PropertyBuffer::construct(sizeof(void*), m_bodies.getCapacity(), 0);
        m_propertyMap.insert(DAT_14382a4d0, key, buffer);
    }
    else if (bodyId.value() >= buffer->m_numBodies)
    {
        PropertyBuffer* newBuffer = PropertyBuffer::construct(sizeof(void*), m_bodies.getCapacity(), buffer);
        PropertyBuffer::destruct(buffer);
        buffer = newBuffer;
        m_propertyMap.insert(DAT_14382a4d0, key, buffer);
    }
    buffer->m_occupancy.set(bodyId.value());
    ((void**)buffer->m_properties)[bodyId.value()] = value;
}
}   // namespace f4m_141da1060

// @f4 0x141da1140
namespace f4m_141da1140 {
class BSScrapArrayAllocator {
public:
    const void* vtable;
    void* owner;
    uint32_t scratch;
};

struct BSScrapArray {
    BSScrapArrayAllocator allocator;
    uint32_t size;
    uint32_t capacity;
};

void FUN_141b10d00(void* arrayBase);

void FUN_141b10d50(void* arrayBase, BSTArrayBase::IAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);

void* FUN_141da1140(BSScrapArray* array, uint32_t capacity)
{
    array->allocator.vtable = 0;
    array->allocator.owner = 0;
    array->allocator.scratch = 0;

    FUN_141b10d00(&array->size);

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase::IAllocatorFunctor* baseFunctor = &functor;
    FUN_141b10d50(&array->size, baseFunctor, capacity, 8);
    return array;
}
}   // namespace f4m_141da1140

// @f4 0x141da11b0
namespace f4m_141da11b0 {
struct InitializedOwner141da11b0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner141da11b0* FUN_141da11b0(InitializedOwner141da11b0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_141da11b0

// @f4 0x141da11e0
namespace f4m_141da11e0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141da11e0: construct the array allocator and base, then return it.
void* FUN_141da11e0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141da11e0

// @f4 0x141da1200
namespace f4m_141da1200 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141da1200: construct the array allocator and base, then return it.
void* FUN_141da1200(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141da1200

// @f4 0x141da1220
namespace f4m_141da1220 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141da1220: construct the array allocator and base, then return it.
void* FUN_141da1220(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141da1220

// @f4 0x141da1240
namespace f4m_141da1240 {
class BSScrapArrayAllocator {
public:
    const void* vtable;
    void* owner;
    uint32_t scratch;
};

struct BSScrapArray {
    BSScrapArrayAllocator allocator;
    uint32_t size;
    uint32_t capacity;
};

void FUN_141b10d00(void* arrayBase);

void FUN_141b10d50(void* arrayBase, BSTArrayBase::IAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);

void* FUN_141da1240(BSScrapArray* array, uint32_t capacity)
{
    array->allocator.vtable = 0;
    array->allocator.owner = 0;
    array->allocator.scratch = 0;

    FUN_141b10d00(&array->size);

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase::IAllocatorFunctor* baseFunctor = &functor;
    FUN_141b10d50(&array->size, baseFunctor, capacity, 8);
    return array;
}
}   // namespace f4m_141da1240

// @f4 0x141da12b0
namespace f4m_141da12b0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* FUN_141b10d00(BSTArrayBase* base);

PointerListB* FUN_141da12b0(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_141da12b0

// @f4 0x141da1300
namespace f4m_141da1300 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141DA1300 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141DA1300();
};

// Starts unlocked with empty lists.
LockedLists141DA1300::LockedLists141DA1300() : flag(false)
{
}
}   // namespace f4m_141da1300

// @f4 0x141da1370
namespace f4m_141da1370 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
};

struct ArraySize
{
    uint32_t count;
};

void FUN_141b10fd0(ArrayStorage* storage);
void FUN_141b10d00(ArraySize* size);

struct Array
{
    ArrayStorage storage;
    ArraySize size;

    Array()
    {
        FUN_141b10fd0(&storage);
        FUN_141b10d00(&size);
    }
};

struct UnlockedLockState {};

struct SpinLock
{
    volatile uint32_t owner;
    volatile uint32_t depth;

    SpinLock& operator=(const UnlockedLockState&)
    {
        owner = 0;
        depth = 0;
        return *this;
    }
};

struct WorkLists
{
    SpinLock lock;
    Array pending;
    Array current;
    Array completed;
    bool active;

    WorkLists* FUN_141da1370();
};

WorkLists* WorkLists::FUN_141da1370()
{
    UnlockedLockState unlocked;
    lock = unlocked;
    pending.Array::Array();
    current.Array::Array();
    completed.Array::Array();
    active = false;
    return this;
}
}   // namespace f4m_141da1370

// @f4 0x141da13e0
namespace f4m_141da13e0 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141DA13E0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141DA13E0();
};

// Starts unlocked with empty lists.
LockedLists141DA13E0::LockedLists141DA13E0() : flag(false)
{
}
}   // namespace f4m_141da13e0

// @f4 0x141da1690
namespace f4m_141da1690 {
// Initializes a BSTArrayBase's element count.  src: shared header note
extern "C" void* FUN_141b10d00(void* base);

// Sets the array's size through its allocator functor.  src: reasoned name
extern "C" bool FUN_141b10f40(void* base, const BSTArrayBase::IAllocatorFunctor& allocator,
                              uint32_t capacity, uint32_t count, uint32_t alignment);

// A scrap-array allocator whose block bookkeeping is shared with other threads: the scrap heap, the block,
// the capacity, the array base and two trailing link fields.  src: reasoned name
class BSScrapArrayAllocator {
public:
    void* heap;                  // 0x00
    void* data;                  // 0x08
    volatile uint32_t capacity;  // 0x10
    uint32_t pad14;              // 0x14
    BSTArrayBase base;           // 0x18
    volatile void* field20;      // 0x20
    volatile uint16_t field28;   // 0x28
};

// Builds the empty scrap array and reserves its initial storage.  src: reasoned name
void* ScrapArray_Init(BSScrapArrayAllocator* self)
{
    self->heap = NULL;
    self->data = NULL;
    self->capacity = 0;

    FUN_141b10d00(&self->base);

    self->field20 = NULL;
    self->field28 = 0;

    FUN_141b10f40(&self->base, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(self),
                  self->capacity, 15, 8);

    return self;
}
}   // namespace f4m_141da1690

// @f4 0x141da1710
namespace f4m_141da1710 {
extern unsigned __int64 DAT_146543e80;

struct ReadWriteLock;
extern "C" ReadWriteLock* FUN_141b10910(ReadWriteLock* pLock);  // BSReadWriteLock::BSReadWriteLock
extern "C" void FUN_1416550c0(void* pDest, int value, unsigned int count); // hkString::memSet

struct ConvexKey
{
    float values[9];
};

struct CapsuleKey
{
    float values[7];
};

struct ShapeRef
{
    void* m_pntr;
};

#pragma pack(push, 4)
struct ReadWriteLock
{
    union
    {
        struct
        {
            unsigned int uiWriterThread;
            volatile unsigned int uiLock;
        };
        volatile unsigned __int64 mPair;
    };
};

struct ShapeManager
{
    unsigned int unused;
    ConvexKey ConvexShapeIndicesA[10];
    char pad168[4];
    ShapeRef ConvexShapesA[10];
    unsigned int uiCurrentConvexSlot;
    CapsuleKey CapsuleShapeIndicesA[10];
    char pad2dc[4];
    ShapeRef CapsuleShapesA[10];
    unsigned int uiCurrentCapsuleSlot;
    ReadWriteLock Lock;
};
#pragma pack(pop)

// bhkCharacterControllerShapeManager::bhkCharacterControllerShapeManager  // src: PDB 1.10.155
ShapeManager* FUN_141da1710(ShapeManager* self)
{
    DAT_146543e80 = (unsigned __int64)self;

    self->ConvexShapesA[0].m_pntr = nullptr;
    self->ConvexShapesA[1].m_pntr = nullptr;
    self->ConvexShapesA[2].m_pntr = nullptr;
    self->ConvexShapesA[3].m_pntr = nullptr;
    self->ConvexShapesA[4].m_pntr = nullptr;
    self->ConvexShapesA[5].m_pntr = nullptr;
    self->ConvexShapesA[6].m_pntr = nullptr;
    self->ConvexShapesA[7].m_pntr = nullptr;
    self->ConvexShapesA[8].m_pntr = nullptr;
    self->ConvexShapesA[9].m_pntr = nullptr;
    self->uiCurrentConvexSlot = 0;

    self->CapsuleShapesA[0].m_pntr = nullptr;
    self->CapsuleShapesA[1].m_pntr = nullptr;
    self->CapsuleShapesA[2].m_pntr = nullptr;
    self->CapsuleShapesA[3].m_pntr = nullptr;
    self->CapsuleShapesA[4].m_pntr = nullptr;
    self->CapsuleShapesA[5].m_pntr = nullptr;
    self->CapsuleShapesA[6].m_pntr = nullptr;
    self->CapsuleShapesA[7].m_pntr = nullptr;
    self->CapsuleShapesA[8].m_pntr = nullptr;
    self->CapsuleShapesA[9].m_pntr = nullptr;
    self->uiCurrentCapsuleSlot = 0;

    ReadWriteLock* pLock = FUN_141b10910(&self->Lock);
    void* dest = self->ConvexShapeIndicesA;
    int fill = 0;
    unsigned int count = 0x168;
    (void)pLock->mPair;
    FUN_1416550c0(dest, fill, count);
    FUN_1416550c0(self->CapsuleShapeIndicesA, 0, 0x118);
    return self;
}
}   // namespace f4m_141da1710

// @f4 0x141da1860
namespace f4m_141da1860 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned short u18;
	char pad1a[0x6];
	unsigned __int64 u20;
	unsigned int u28;
};
void FUN_142971eb0(Object* apThis);
extern void* DAT_142e3e2d8[];

Object* FUN_141da1860(Object* apThis)
{
	FUN_142971eb0(apThis);
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->pVtable = DAT_142e3e2d8;
	apThis->u28 = 0xffffffff;
	return apThis;
}
}   // namespace f4m_141da1860

// @f4 0x141da1990
namespace f4m_141da1990 {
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

    void FUN_141da1990();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_141da1990()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_141da1990

// @f4 0x141da19d0
namespace f4m_141da19d0 {
struct BSTEventSinkBhkCharacterMoveFinishEvent;  // BSTEventSink<bhkCharacterMoveFinishEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterMoveFinishEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141da19d0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBhkCharacterMoveFinishEventPtrArray::FUN_141da19d0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141da19d0

// @f4 0x141da1a10
namespace f4m_141da1a10 {
struct BSTEventSinkBhkCharacterStateChangeEvent;  // BSTEventSink<bhkCharacterStateChangeEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<bhkCharacterStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141da1a10();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBhkCharacterStateChangeEventPtrArray::FUN_141da1a10()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141da1a10

// @f4 0x141da1a50
namespace f4m_141da1a50 {
struct BSTEventSinkBhkNonSupportContactEvent;  // BSTEventSink<bhkNonSupportContactEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<bhkNonSupportContactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkNonSupportContactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141da1a50();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBhkNonSupportContactEventPtrArray::FUN_141da1a50()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141da1a50

// @f4 0x141da1a90
namespace f4m_141da1a90 {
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

    void FUN_141da1a90();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_141da1a90()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_141da1a90

// @f4 0x141da1ac0
namespace f4m_141da1ac0 {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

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
class bhkNPCollisionObject : public NiRefObject {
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


// BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>
struct NiPointerbhkNPCollisionObjectArray : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_141da1ac0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: releases every item, frees the block, then runs the base destructor.
void NiPointerbhkNPCollisionObjectArray::FUN_141da1ac0()
{
    if (data) {
        NiPointer<bhkNPCollisionObject>* items = (NiPointer<bhkNPCollisionObject>*)data;
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<bhkNPCollisionObject>();
        }
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_141da1ac0

// @f4 0x141da1b40
namespace f4m_141da1b40 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_141da1b40(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_141da1b40

// @f4 0x141da1be0
namespace f4m_141da1be0 {
extern "C" void FUN_141b10fc0(void *base);
extern "C" void FUN_141b11250(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void DestroyArrays();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void ObjectStub::DestroyArrays()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_141da1be0

// @f4 0x141da1c80
namespace f4m_141da1c80 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_141da1c80(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_141da1c80

// @f4 0x141da1d50
namespace f4m_141da1d50 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_141da4ab0(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_141da1d50(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_141da4ab0(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_141da1d50

// @f4 0x141da1eb0
namespace f4m_141da1eb0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void FUN_141da1eb0(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_141da1eb0

// @f4 0x141da1f10
namespace f4m_141da1f10 {
struct FUN_141da1f10_Object {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Destroy();
    volatile long bits;
};

// Drops a reference held by the pointer: atomically decrements the low 16-bit count and destroys the object at zero.
void FUN_141da1f10(FUN_141da1f10_Object** pointer)
{
    FUN_141da1f10_Object* object = *pointer;
    if (object && *((uint16_t*)&object->bits + 1)) {
        long oldBits;
        long newBits;
        do {
            oldBits = object->bits;
            newBits = (oldBits & 0xffff0000) | ((oldBits - 1) & 0xffff);
        } while (_InterlockedCompareExchange(&object->bits, newBits, oldBits) != oldBits);
        if ((uint16_t)newBits == 0) {
            object->Destroy();
        }
    }
    *pointer = 0;
}
}   // namespace f4m_141da1f10

// @f4 0x141da1f70
namespace f4m_141da1f70 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void FUN_141da1f70(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_141da1f70

// @f4 0x141da1fd0
namespace f4m_141da1fd0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void FUN_141da1fd0(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_141da1fd0
