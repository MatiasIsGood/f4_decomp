// src/f4staging/f4blk_140f20000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x140f26060
namespace f4m_140f26060 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140f26060Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool FUN_141b10f40(BSTArrayBase* base, Unknown140f26060Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A point.  src: PC_PDB_2019 (NiPoint3)
struct Unknown140f26060Point {
    Unknown140f26060Point& operator=(const Unknown140f26060Point& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// The priority of an avoiding actor.  src: PC_PDB_2019 (MovementAvoidancePriority layout)
struct Unknown140f26060Priority {
    Unknown140f26060Priority& operator=(const Unknown140f26060Priority& other)
    {
        iPriority = other.iPriority;
        iTieBreaker = other.iTieBreaker;
        return *this;
    }

    uint32_t iPriority;
    uint32_t iTieBreaker;
};

// One actor to avoid.  src: PC_PDB_2019 (IMovementAvoidanceManager::AvoidanceData layout)
struct Unknown140f26060AvoidanceData {
    Unknown140f26060Point Location;
    Unknown140f26060Point MovementDirection;
    Unknown140f26060Priority Priority;
    uint32_t ActorID;
    float ActorRadius;
    float MovementSpeed;
};

// A position in an array.
class Unknown140f26060Iterator {
public:
    explicit Unknown140f26060Iterator(const Unknown140f26060AvoidanceData* item) : item(item) {}
    const Unknown140f26060AvoidanceData*& Get() { return item; }
    const Unknown140f26060AvoidanceData& operator*() const { return *item; }
    Unknown140f26060Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140f26060Iterator& other) const { return item != other.item; }

    const Unknown140f26060AvoidanceData* item;
};

class Unknown140f26060HeapArray;

// BSTArray<AvoidanceData, BSTArrayHeapAllocator>::SetSize and ::ConstructItems.  src: f4decomp_symbols.json
bool FUN_140f27240(Unknown140f26060HeapArray* array, uint32_t size);
void FUN_140f25c20(Unknown140f26060HeapArray* array, uint32_t index, uint32_t count, const Unknown140f26060AvoidanceData& item);

// A BSTArray<AvoidanceData> on the heap allocator.
class Unknown140f26060HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140f26060AvoidanceData& operator[](uint32_t index) { return static_cast<Unknown140f26060AvoidanceData*>(data)[index]; }
};

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown140f26060ScrapAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArray<AvoidanceData> on the scrap allocator.
class Unknown140f26060ScrapArray {
public:
    Unknown140f26060Iterator begin() const
    {
        const Unknown140f26060AvoidanceData* first = nullptr;
        if (base.size) {
            first = static_cast<const Unknown140f26060AvoidanceData*>(allocator.data);
        }
        return Unknown140f26060Iterator(first);
    }
    Unknown140f26060Iterator end() const
    {
        const Unknown140f26060AvoidanceData* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown140f26060AvoidanceData*>(allocator.data) + base.size;
        }
        return Unknown140f26060Iterator(last);
    }

    // CopyTo: copies every entry of this array into arDestArray; false when arDestArray cannot grow.
    bool FUN_140f26060(Unknown140f26060HeapArray& arDestArray) const;

    Unknown140f26060ScrapAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 0x140f26060
bool Unknown140f26060ScrapArray::FUN_140f26060(Unknown140f26060HeapArray& arDestArray) const
{
    if (arDestArray.size >= base.size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        FUN_140f27240(&arDestArray, base.size);
        return true;
    } else {
        if (arDestArray.capacity < base.size) {
            Unknown140f26060Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &arDestArray;
            if (!FUN_141b10f40(&arDestArray, functor, arDestArray.capacity, base.size, sizeof(Unknown140f26060AvoidanceData))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++] = item;
            } else {
                Unknown140f26060Functor functor;
                functor.vtable = DAT_142c4a948;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(Unknown140f26060AvoidanceData));
                functor.vtable = DAT_142c496c8;
                if (added != 0xffffffff) {
                    FUN_140f25c20(&arDestArray, added, 1, item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_140f26060

// @f4 0x140f26280
namespace f4m_140f26280 {
extern "C" bool FUN_140f26960(void* self, uint32_t* value);

struct Cls_140838e50 {
    uint8_t unk00[0x40];
    uint32_t* data;
    uint8_t unk48[0x8];
    uint32_t count;
};

extern "C" void FUN_140f26280(Cls_140838e50* self, void* arg)
{
    uint32_t i = 0;
    bool ok = true;
    if (self->count > 0) {
        do {
            if (!ok) {
                break;
            }
            uint32_t value = self->data[i];
            ok = FUN_140f26960(arg, &value);
            ++i;
        } while (i < self->count);
    }
}
}   // namespace f4m_140f26280

// @f4 0x140f262e0
namespace f4m_140f262e0 {
// The array whose elements are being sorted: the element buffer sits at +0x08 and
// the element count at +0x18.  A partition/search context is threaded through the
// helper calls in the second argument.
struct SortableArray {
    void*       reserved0;
    void*       elements;
    void*       reserved10;
    uint32_t    count;
};

struct SortContext;

uint32_t FUN_140f25a20(SortableArray* array, SortContext* context, uint32_t begin, uint32_t end);
void FUN_140f25b90(SortableArray* array, SortContext* context, uint32_t begin, uint32_t end);

// Top level sort driver: partition the whole range, then sort the two sides.
void FUN_140f262e0(SortableArray* array, SortContext* context)
{
    uint32_t n = array->count;
    if (n <= 1)
        return;

    uint32_t last = n - 1;
    if (last == 0)
        return;

    uint32_t pivot = FUN_140f25a20(array, context, 0, last);
    if (pivot != 0)
        FUN_140f25b90(array, context, 0, pivot - 1);
    if (pivot < array->count - 1)
        FUN_140f25b90(array, context, pivot + 1, last);
}
}   // namespace f4m_140f262e0

// @f4 0x140f26360
namespace f4m_140f26360 {
struct InitializedOwner140f26360 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner140f26360* FUN_140f26360(InitializedOwner140f26360* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_140f26360

// @f4 0x140f26390
namespace f4m_140f26390 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<IMovementAvoidanceManager::AvoidanceData>: a BSTArray<IMovementAvoidanceManager::AvoidanceData, BSScrapArrayAllocator>.
class IMovementAvoidanceManager_AvoidanceDataScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    IMovementAvoidanceManager_AvoidanceDataScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
IMovementAvoidanceManager_AvoidanceDataScrapArray* IMovementAvoidanceManager_AvoidanceDataScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 44  /* sizeof(IMovementAvoidanceManager::AvoidanceData) */);
    return this;
}
}   // namespace f4m_140f26390

// @f4 0x140f26400
namespace f4m_140f26400 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* FUN_141b10d00(BSTArrayBase* base);

PointerListB* FUN_140f26400(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140f26400

// @f4 0x140f26430
namespace f4m_140f26430 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<IMovementAvoidanceManager::AvoidanceData, BSScrapArrayAllocator>
class IMovementAvoidanceManager_AvoidanceDataScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    IMovementAvoidanceManager_AvoidanceDataScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
IMovementAvoidanceManager_AvoidanceDataScrapBSTArray* IMovementAvoidanceManager_AvoidanceDataScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 44  /* sizeof(IMovementAvoidanceManager::AvoidanceData) */);
    return this;
}
}   // namespace f4m_140f26430

// @f4 0x140f264a0
namespace f4m_140f264a0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140f264a0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140f264a0

// @f4 0x140f266c0
namespace f4m_140f266c0 {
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

    void FUN_140f266c0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140f266c0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140f266c0

// @f4 0x140f266f0
namespace f4m_140f266f0 {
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

    void FUN_140f266f0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140f266f0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140f266f0

// @f4 0x140f26720
namespace f4m_140f26720 {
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

    void FUN_140f26720();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140f26720()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140f26720

// @f4 0x140f26750
namespace f4m_140f26750 {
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

    void FUN_140f26750();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140f26750()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140f26750

// @f4 0x140f26780
namespace f4m_140f26780 {
struct IMovementAvoidanceManager_AvoidanceData;  // IMovementAvoidanceManager::AvoidanceData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<IMovementAvoidanceManager::AvoidanceData, BSTArrayHeapAllocator>
struct IMovementAvoidanceManager_AvoidanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140f26780();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void IMovementAvoidanceManager_AvoidanceDataArray::FUN_140f26780()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140f26780

// @f4 0x140f26d20
namespace f4m_140f26d20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140f26d20(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_140f26d20

// @f4 0x140f26d70
namespace f4m_140f26d70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140f26d70(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_140f26d70

// @f4 0x140f26dc0
namespace f4m_140f26dc0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

extern char DAT_142d473e8[];
extern char* DAT_145ad2fc0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140f26dc0(char* arg0, uint8_t arg1)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d473e8;
    DAT_145ad2fc0 = 0;
    if ((arg1 & 1) != 0) {
        int value1 = DAT_1438cce00;
        if (value1 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(arg0, false);
    }
    return arg0;
}
}   // namespace f4m_140f26dc0

// @f4 0x140f26e20
namespace f4m_140f26e20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAvoidanceManager;

void FUN_140f24da0(MovementAvoidanceManager* object);  // MovementAvoidanceManager's destructor

// src: RTTI (slot 0 of MovementAvoidanceManager's vtable, .?AVMovementAvoidanceManager@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MovementAvoidanceManager* object, unsigned int flags)
{
    FUN_140f24da0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f26e20

// @f4 0x140f26e80
namespace f4m_140f26e80 {
class ScrapHeap;

// IMovementAvoidanceManager::AvoidanceData  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct AvoidanceData {
    AvoidanceData() : index(0xFFFFFFFF), count(0) {}

    uint8_t unset00[0x18];  // src: reasoned (not set by the constructor)
    uint32_t index;  // src: reasoned (-1: none)
    uint32_t count;  // src: reasoned (0)
    uint8_t unset20[0xC];  // src: reasoned (not set by the constructor)
};

// BSTArray<IMovementAvoidanceManager::AvoidanceData, BSScrapArrayAllocator>
struct AvoidanceDataArray : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t AvoidanceDataArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(AvoidanceData));
    if (index != (uint32_t)-1) {
        new (&static_cast<AvoidanceData*>(data)[index]) AvoidanceData;
    }
    return index;
}
}   // namespace f4m_140f26e80

// @f4 0x140f26ee0
namespace f4m_140f26ee0 {
extern void FUN_140f25c20(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSize2C(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0x2c);
    if (index != UINT32_MAX) {
        FUN_140f25c20(fields, index, 1, value);
    }
    return index;
}
}   // namespace f4m_140f26ee0

// @f4 0x140f26f50
namespace f4m_140f26f50 {
struct BSTTupleIMovementAvoidanceManager_AvoidanceDataFloat;  // BSTTuple<IMovementAvoidanceManager::AvoidanceData,float>
class ScrapHeap;

// BSTArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData,float>, BSScrapArrayAllocator>
struct BSTTupleIMovementAvoidanceManager_AvoidanceDataFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleIMovementAvoidanceManager_AvoidanceDataFloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(BSTTuple<IMovementAvoidanceManager::AvoidanceData,float>) */);
}
}   // namespace f4m_140f26f50

// @f4 0x140f26f90
namespace f4m_140f26f90 {
struct IMovementAvoidanceManager_AvoidanceData;  // IMovementAvoidanceManager::AvoidanceData
class ScrapHeap;

// BSTArray<IMovementAvoidanceManager::AvoidanceData, BSScrapArrayAllocator>
struct IMovementAvoidanceManager_AvoidanceDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IMovementAvoidanceManager_AvoidanceDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 44  /* sizeof(IMovementAvoidanceManager::AvoidanceData) */);
}
}   // namespace f4m_140f26f90

// @f4 0x140f26fd0
namespace f4m_140f26fd0 {
struct IMovementAvoidanceManager_AvoidanceData;  // IMovementAvoidanceManager::AvoidanceData

// BSTArray<IMovementAvoidanceManager::AvoidanceData, BSTArrayHeapAllocator>
struct IMovementAvoidanceManager_AvoidanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IMovementAvoidanceManager_AvoidanceDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 44  /* sizeof(IMovementAvoidanceManager::AvoidanceData) */);
}
}   // namespace f4m_140f26fd0
