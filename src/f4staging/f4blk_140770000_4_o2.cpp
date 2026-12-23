// src/f4staging/f4blk_140770000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140774090
namespace f4m_140774090 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cff5b8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140774090(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cff5b8;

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
}   // namespace f4m_140774090

// @f4 0x1407740e0
namespace f4m_1407740e0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

typedef void (*FUN_VTABLE_DTOR_1407740e0)(void*, int);

struct RefCounted_1407740e0 {
    void** vtable;
    volatile long refCount;
};

struct FUN_1407740e0_Struct {
    uint64_t unk00;
    RefCounted_1407740e0* ptr08;
    uint64_t unk10;
};

extern "C" FUN_1407740e0_Struct* FUN_1407740e0(FUN_1407740e0_Struct* self, int32_t flags)
{
    self->unk10 = 0;
    RefCounted_1407740e0* obj = self->ptr08;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_VTABLE_DTOR_1407740e0 dtor = reinterpret_cast<FUN_VTABLE_DTOR_1407740e0>(obj->vtable[0]);
            dtor(obj, 1);
        }
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1407740e0

// @f4 0x140774160
namespace f4m_140774160 {
// Releases a held reference-counted object and optionally frees the holder.

extern MemoryManager DAT_1438cc980;

struct RefCountedObject
{
    virtual void DeleteThis(unsigned int a_flags);
    long refCount;
};

struct RefHolder
{
    void* owner;
    RefCountedObject* object;
};

extern unsigned int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_manager, unsigned int* a_state);

RefHolder* FUN_140774160(RefHolder* a_this, unsigned int a_flags)
{
    RefCountedObject* object = a_this->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        object->DeleteThis(1);
    if (a_flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(a_this, false);
    }
    return a_this;
}
}   // namespace f4m_140774160

// @f4 0x1407741d0
namespace f4m_1407741d0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint8_t DAT_142cff558;
extern "C" uint64_t DAT_145a060e0;
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct BSPathingCellManager_1407741d0 {
    void* vtable;
};

extern "C" BSPathingCellManager_1407741d0* FUN_1407741d0(BSPathingCellManager_1407741d0* self, uint8_t flags)
{
    self->vtable = &DAT_142cff558;
    DAT_145a060e0 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1407741d0

// @f4 0x140774230
namespace f4m_140774230 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140768100(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140774230(void* apArg1, int apArg2)
{
    FUN_140768100(apArg1, apArg2);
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
}   // namespace f4m_140774230

// @f4 0x140774290
namespace f4m_140774290 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142cff6b0[];
void FUN_1424891c0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140774290(void** self, uint32_t flags) {
    self[0] = DAT_142cff6b0;
    FUN_1424891c0(self + 1);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140774290

// @f4 0x140774360
namespace f4m_140774360 {
struct Object;
struct Arg1;
struct Elem2_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Elem2_8
{
	unsigned __int64 u0;
};



unsigned int FUN_140774360(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 8);
	Elem2_8* v1 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = apArg1->u0;
	}
	return r0;
}
}   // namespace f4m_140774360

// @f4 0x1407743c0
namespace f4m_1407743c0 {
// src: modding community (Buffout 4 PDB)
class BSNavmeshInfo;

class ScrapHeap;

// BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>
struct BSNavmeshInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(BSNavmeshInfo*&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BSNavmeshInfoPtrArrayScrap::Add(BSNavmeshInfo*&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSNavmeshInfo*));
    new (&static_cast<BSNavmeshInfo**>(data)[index]) BSNavmeshInfo*(static_cast<BSNavmeshInfo*&&>(item));
    return index;
}
}   // namespace f4m_1407743c0

// @f4 0x140774420
namespace f4m_140774420 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t FUN_140774420(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_140774420

// @f4 0x140774480
namespace f4m_140774480 {
// ParentSpaceNode
struct ParentSpaceNode {
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
};

// BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>
struct ParentSpaceNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const ParentSpaceNode& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t ParentSpaceNodeArray::Add(const ParentSpaceNode& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ParentSpaceNode));
    if (index != (uint32_t)-1) {
        new (&static_cast<ParentSpaceNode*>(data)[index]) ParentSpaceNode(item);
    }
    return index;
}
}   // namespace f4m_140774480

// @f4 0x140774500
namespace f4m_140774500 {
// addr: 0x140774500
// src: public symbol PC_PDB_2019 0x140774500
// BSTArray<TeleportLink,BSTArrayHeapAllocator>::Add(aValue)

struct NiPoint3_140774500
{
    float x;  // 0x00
    float y;  // 0x04
    float z;  // 0x08

    NiPoint3_140774500(const NiPoint3_140774500& arOther)
        : x(arOther.x), y(arOther.y), z(arOther.z) // member-wise copy
    { }
};

struct TeleportLink_140774500
{
    void* pDoor;                     // 0x00
    NiPoint3_140774500 position;     // 0x08
};

struct TeleportLinkArray_140774500 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

uint32_t FUN_140774500(TeleportLinkArray_140774500* arr, const TeleportLink_140774500& aValue)
{
    uint32_t capacity = arr->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(arr);
    uint32_t index = arr->base.AddUninitialized(functor, capacity, sizeof(TeleportLink_140774500));
    if (index != 0xffffffff)
    {
        TeleportLink_140774500* element = (TeleportLink_140774500*)arr->data + index;
        if (element)
            new (element) TeleportLink_140774500(aValue);
    }
    return index;
}
}   // namespace f4m_140774500

// @f4 0x140774580
namespace f4m_140774580 {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// An object with an intrusive reference count at +8.
struct RefCountedEntry8 {
    void* m_unk00;
    volatile long m_refCount;
};

// A smart pointer to such an object: copying it takes a reference.
struct EntryPointer8 {
    RefCountedEntry8* m_object;

    EntryPointer8(const EntryPointer8& a_rhs) :
        m_object(a_rhs.m_object)
    {
        if (a_rhs.m_object)
            _InterlockedIncrement(&a_rhs.m_object->m_refCount);
    }
};

// A scrap array of smart pointers.
struct EntryPointerScrapArray_140774580 : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t FUN_140774580(const EntryPointer8& a_item);
};

// Appends a copy of a_item; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t EntryPointerScrapArray_140774580::FUN_140774580(const EntryPointer8& a_item)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(EntryPointer8));
    if (index != 0xFFFFFFFF)
        new (&static_cast<EntryPointer8*>(data)[index]) EntryPointer8(a_item);
    return index;
}
}   // namespace f4m_140774580

// @f4 0x1407745f0
namespace f4m_1407745f0 {
struct Counted {
    uint64_t field_00;
    uint32_t refCount;
};

struct CountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_1407745f0(CountedArray* array, Counted** value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        Counted** slot = &static_cast<Counted**>(array->allocator.data)[index];
        if (slot) {
            *slot = *value;
            if (*value) {
                _InterlockedIncrement(reinterpret_cast<long*>(&(*value)->refCount));
            }
        }
    }
    return index;
}
}   // namespace f4m_1407745f0

// @f4 0x140774660
namespace f4m_140774660 {
struct RefCounted
{
    uint8_t unknown000[8];
    long refCount;
};

struct TargetObject
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
};

struct Wrapper
{
    RefCounted* unknown000;
};

Wrapper* FUN_140775990(TargetObject* object, RefCounted** source);

extern "C" long _InterlockedIncrement(long* addend);

uint32_t FUN_140774660(TargetObject* object, RefCounted** source)
{
    Wrapper* wrapper = FUN_140775990(object, source);
    if (wrapper != NULL)
    {
        wrapper->unknown000 = *source;
        if (*source != NULL)
            _InterlockedIncrement(&(*source)->refCount);
    }
    return object->unknown038 - 1;
}
}   // namespace f4m_140774660

// @f4 0x1407746a0
namespace f4m_1407746a0 {
// Element type of the array; only its pointer is ever stored.
struct BSNavmeshInfo;

// A BSTArray of BSNavmeshInfo pointers: the heap block followed by the element count.
struct BSNavmeshInfoArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FUN_1407746a0(BSNavmeshInfoArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BSNavmeshInfo*));
}
}   // namespace f4m_1407746a0

// @f4 0x1407746e0
namespace f4m_1407746e0 {
struct BSTTupleUInt64BSTSmartPointerPathingCellBSTSmartPointerIntrusiveRefCount;  // BSTTuple<unsigned___int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>>

// BSTArray<BSTTuple<unsigned___int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator>
struct BSTTupleUInt64BSTSmartPointerPathingCellBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUInt64BSTSmartPointerPathingCellBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<unsigned___int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>>) */);
}
}   // namespace f4m_1407746e0

// @f4 0x140774720
namespace f4m_140774720 {
struct ParentSpaceNode;  // ParentSpaceNode

// BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>
struct ParentSpaceNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ParentSpaceNodeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(ParentSpaceNode) */);
}
}   // namespace f4m_140774720

// @f4 0x140774760
namespace f4m_140774760 {
struct TeleportLink;  // TeleportLink

// BSTArray<TeleportLink, BSTArrayHeapAllocator>
struct TeleportLinkArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TeleportLinkArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(TeleportLink) */);
}
}   // namespace f4m_140774760

// @f4 0x1407747a0
namespace f4m_1407747a0 {
struct BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>
class ScrapHeap;

// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>
struct BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1407747a0

// @f4 0x1407747e0
namespace f4m_1407747e0 {
struct BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1407747e0

// @f4 0x140774820
namespace f4m_140774820 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140774820(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140774820

// @f4 0x140774890
namespace f4m_140774890 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140774890(bool enable);
};

void NiCamera::FUN_140774890(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140774890

// @f4 0x1407748c0
namespace f4m_1407748c0 {
// FUN_1407748c0: empties a heap array of keyed entries: when it has a buffer, releases each entry's counted object
// (the last release deletes it), gives the buffer back when asked, and sets the size to 0. The array uses include/
// BSTArray.h; the entry, its counted pointer and the counted object are private stand-ins in own words.

struct CountedObject
{
    virtual ~CountedObject();

    long refCount;
};

// A pointer that holds one reference to its object.
struct CountedPointer
{
    ~CountedPointer()
    {
        CountedObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0)
            delete released;
    }

    CountedObject* object;
};

struct KeyedEntry
{
    void* key;
    CountedPointer value;
};

struct KeyedEntryArray
{
    void FUN_1407748c0(bool release);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void KeyedEntryArray::FUN_1407748c0(bool release)
{
    KeyedEntry* entries = static_cast<KeyedEntry*>(allocator.data);
    if (entries)
    {
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size; ++i)
            entries[i].~KeyedEntry();
        if (release)
            allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_1407748c0

// @f4 0x140774940
namespace f4m_140774940 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140774940(bool enable);
};

void NiCamera::FUN_140774940(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140774940

// @f4 0x140774970
namespace f4m_140774970 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140774970(bool enable);
};

void NiCamera::FUN_140774970(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140774970

// @f4 0x140774a30
namespace f4m_140774a30 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140774a30(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140774a30

// @f4 0x140774ac0
namespace f4m_140774ac0 {
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

struct Entry
{
    uint64_t key;
    RefCountedObject* object;
};

struct EntryArray
{
    Entry* data;
};

void FUN_140774ac0(EntryArray* array, uint32_t start, uint32_t count)
{
    Entry* entries = array->data + start;
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCountedObject* object = entries[i].object;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
}
}   // namespace f4m_140774ac0

// @f4 0x140774b70
namespace f4m_140774b70 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_1407718c0(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_1407718c0(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool FUN_140774b70(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_140774b70

// @f4 0x140774bd0
namespace f4m_140774bd0 {
struct FormPair {
    __forceinline bool operator==(const FormPair& rhs) const { return first == rhs.first && second == rhs.second; }

    uint32_t first;
    uint32_t second;
};

struct PairEntry {
    FormPair key;
    void* value;
    PairEntry* next;
};

struct PairMap {
    PairEntry* FUN_140774bd0(PairEntry* entries, uint32_t hash, const FormPair* key);

    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    PairEntry* sentinel;
};

// Finds the entry for key in its hash chain.
PairEntry* PairMap::FUN_140774bd0(PairEntry* entries, uint32_t hash, const FormPair* key) {
    PairEntry* result = 0;
    if (entries) {
        PairEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140774bd0

// @f4 0x140774c40
namespace f4m_140774c40 {
// FUN_140774c40: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140774c40
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1407718c0(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void FUN_140774c40(void* const& a_key, void* a_value);
};

void Table_140774c40::FUN_140774c40(void* const& a_key, void* a_value)
{
	Table_140774c40* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	t->FUN_1407718c0(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_140774c40

// @f4 0x140774da0
namespace f4m_140774da0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_140774da0(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140774da0

// @f4 0x140774e00
namespace f4m_140774e00 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_140774e00(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140774e00

// @f4 0x140774eb0
namespace f4m_140774eb0 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_140774eb0(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_140774eb0

// @f4 0x140774f50
namespace f4m_140774f50 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_140774f50(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140774f50(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 4);
}
}   // namespace f4m_140774f50

// @f4 0x140774f90
namespace f4m_140774f90 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_140774f90(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140774f90(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 16);
}
}   // namespace f4m_140774f90

// @f4 0x140774fd0
namespace f4m_140774fd0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_140774fd0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140774fd0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 24);
}
}   // namespace f4m_140774fd0
