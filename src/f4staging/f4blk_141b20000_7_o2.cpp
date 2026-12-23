// src/f4staging/f4blk_141b20000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x141b27120
namespace f4m_141b27120 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_141b27120(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::FUN_141b27120(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_141b27120

// @f4 0x141b27180
namespace f4m_141b27180 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_141b27180(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::FUN_141b27180(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_141b27180

// @f4 0x141b271e0
namespace f4m_141b271e0 {
// `anonymous_namespace'::Pattern
struct Anonymous_namespace_Pattern {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
    uint32_t value4;
};

// BSTArray<`anonymous_namespace'::Pattern, BSTArrayHeapAllocator>
struct Anonymous_namespace_PatternArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const Anonymous_namespace_Pattern& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t Anonymous_namespace_PatternArray::Add(const Anonymous_namespace_Pattern& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Anonymous_namespace_Pattern));
    if (index != (uint32_t)-1) {
        new (&static_cast<Anonymous_namespace_Pattern*>(data)[index]) Anonymous_namespace_Pattern(item);
    }
    return index;
}
}   // namespace f4m_141b271e0

// @f4 0x141b27260
namespace f4m_141b27260 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FUN_141b27260(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_141b27260

// @f4 0x141b272a0
namespace f4m_141b272a0 {
struct Anonymous_namespace_Discrete;  // `anonymous_namespace'::Discrete

// BSTArray<`anonymous_namespace'::Discrete, BSTArrayHeapAllocator>
struct Anonymous_namespace_DiscreteArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_DiscreteArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(`anonymous_namespace'::Discrete) */);
}
}   // namespace f4m_141b272a0

// @f4 0x141b272e0
namespace f4m_141b272e0 {
struct Anonymous_namespace_Pattern;  // `anonymous_namespace'::Pattern

// BSTArray<`anonymous_namespace'::Pattern, BSTArrayHeapAllocator>
struct Anonymous_namespace_PatternArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_PatternArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 20  /* sizeof(`anonymous_namespace'::Pattern) */);
}
}   // namespace f4m_141b272e0

// @f4 0x141b27320
namespace f4m_141b27320 {
struct Anonymous_namespace_Continuous;  // `anonymous_namespace'::Continuous

// BSTArray<`anonymous_namespace'::Continuous, BSTArrayHeapAllocator>
struct Anonymous_namespace_ContinuousArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Anonymous_namespace_ContinuousArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b27320

// @f4 0x141b27350
namespace f4m_141b27350 {
struct Anonymous_namespace_Discrete;  // `anonymous_namespace'::Discrete

// BSTArray<`anonymous_namespace'::Discrete, BSTArrayHeapAllocator>
struct Anonymous_namespace_DiscreteArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Anonymous_namespace_DiscreteArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b27350

// @f4 0x141b27380
namespace f4m_141b27380 {
struct Anonymous_namespace_Pattern;  // `anonymous_namespace'::Pattern

// BSTArray<`anonymous_namespace'::Pattern, BSTArrayHeapAllocator>
struct Anonymous_namespace_PatternArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Anonymous_namespace_PatternArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b27380

// @f4 0x141b273b0
namespace f4m_141b273b0 {
// Does nothing (an empty override or callback).
void FUN_141b273b0()
{
}
}   // namespace f4m_141b273b0

// @f4 0x141b273c0
namespace f4m_141b273c0 {
// Does nothing (an empty override or callback).
void FUN_141b273c0()
{
}
}   // namespace f4m_141b273c0

// @f4 0x141b273d0
namespace f4m_141b273d0 {
// Does nothing (an empty override or callback).
void FUN_141b273d0()
{
}
}   // namespace f4m_141b273d0

// @f4 0x141b273e0
namespace f4m_141b273e0 {
int64_t FUN_141b273e0(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace f4m_141b273e0

// @f4 0x141b273f0
namespace f4m_141b273f0 {
struct FUN_141b273f0_Element
{
    uint8_t data[20];
};

// Reasoned: the number of 20-byte elements between two iterators.
ptrdiff_t FUN_141b273f0(FUN_141b273f0_Element* const* first, FUN_141b273f0_Element* const* last)
{
    return *last - *first;
}
}   // namespace f4m_141b273f0

// @f4 0x141b27420
namespace f4m_141b27420 {
struct Anonymous_namespace_Discrete;  // `anonymous_namespace'::Discrete

// BSTArray<`anonymous_namespace'::Discrete, BSTArrayHeapAllocator>
struct Anonymous_namespace_DiscreteArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_DiscreteArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(`anonymous_namespace'::Discrete) */);
}
}   // namespace f4m_141b27420

// @f4 0x141b27450
namespace f4m_141b27450 {
struct Anonymous_namespace_Pattern;  // `anonymous_namespace'::Pattern

// BSTArray<`anonymous_namespace'::Pattern, BSTArrayHeapAllocator>
struct Anonymous_namespace_PatternArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_PatternArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 20  /* sizeof(`anonymous_namespace'::Pattern) */);
}
}   // namespace f4m_141b27450

// @f4 0x141b27480
namespace f4m_141b27480 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_141b27480(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_141b27480(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_141b27480

// @f4 0x141b27510
namespace f4m_141b27510 {
void FUN_141b27510(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_141b27510

// @f4 0x141b27570
namespace f4m_141b27570 {
struct Item_141b27570 {
    uint8_t unk00[0x14];
};

struct Arr_141b27570 {
    Item_141b27570* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

Item_141b27570** FUN_141b27570(Arr_141b27570* arr, Item_141b27570** out, Item_141b27570** pos) {
    uint32_t size = arr->base.size;
    intptr_t idx = *pos - arr->data;
    uint32_t moveCount = 1;
    if (size - (uint32_t)idx - 1 < moveCount) {
        moveCount = size - (uint32_t)idx - 1;
    }
    arr->base.MoveItems(arr->data, (uint32_t)idx, size - moveCount, moveCount, sizeof(Item_141b27570));
    arr->base.size--;
    if (arr->base.size == 0) {
        *out = 0;
    } else {
        *out = &arr->data[(uint32_t)idx];
    }
    return out;
}
}   // namespace f4m_141b27570

// @f4 0x141b27620
namespace f4m_141b27620 {
void FUN_141b27620(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 20);
    array->elements.size -= count;
}
}   // namespace f4m_141b27620

// @f4 0x141b27770
namespace f4m_141b27770 {
struct Entry {
    int flag; // +0x0
    const char* str; // +0x8
};

extern int DAT_145b5be68;
extern Entry DAT_142e0b6b0[];
extern unsigned char DAT_145b5be60[];
extern unsigned char DAT_142bfd6e0[];
void FUN_141b41d40(void*, const char*);
void FUN_141b41ed0(void*, void*);
void FUN_141b41e70(void*, const char*);
extern "C" int __cdecl atexit(void (*)());

bool FUN_141b27770(int aeFlag, void* arsString)
{
    int initState;
    initState = DAT_145b5be68;
    if ((initState & 1) == 0)
    {
        DAT_145b5be68 = initState | 1;
        FUN_141b41d40(&DAT_145b5be60, "<UNKNOWN>");
        atexit((void (*)())&DAT_142bfd6e0);
    }
    FUN_141b41ed0(arsString, &DAT_145b5be60);
    bool found = false;
    uint32_t i = 0;
    do
    {
        if (i >= 0xc)
        {
            goto tail_p2;
        }
        found = (DAT_142e0b6b0[i].flag == aeFlag);
        if (found)
        {
            FUN_141b41e70(arsString, DAT_142e0b6b0[i].str);
        }
        ++i;
    } while (!found);
    tail_p2:
    return found;
}
}   // namespace f4m_141b27770

// @f4 0x141b27830
namespace f4m_141b27830 {
class ControlMap;

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern ControlMap* DAT_1459da210;
extern const char DAT_142e0b7e0[];

extern "C" void FUN_141b10fd0(void* allocator);
extern "C" void FUN_141b10d00(void* array);
extern "C" bool FUN_141b10f40(void* array, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize, uint32_t growth);

class ControlMap {
public:
    class InputContext;
    struct ArrayStorage {
        BSTArrayHeapAllocator heap;
        BSTArrayBase base;
    };
    ControlMap() throw();
    void LoadRemappingsFromFile();
    void RefreshLinkedMappings();
protected:
    void DoLoadControlMapFile(const char* fileName);
public:
    uint64_t singletonBase;
    InputContext* pControlMapA[33];
    ArrayStorage LinkedMappingsA;
    ArrayStorage ContextPriorityStack;
    unsigned char byTextEntryCount;
    bool bIgnoreKeyboardMouse;
    bool bIgnoreActivateDisabledEvents;
    int pcGamePadMapType;
};

// Saves the thread-local context word and restores it at end of scope.
class ControlMapContextGuard {
public:
    ControlMapContextGuard() : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x56; }
    ~ControlMapContextGuard() throw() { DAT_146a8c9c0 = m_saved; }
private:
    uint32_t m_saved;
};

// src: PC_PDB_2019 0x141b27830
ControlMap::ControlMap() throw()
{
    DAT_1459da210 = this;
    FUN_141b10fd0(&LinkedMappingsA.heap);
    FUN_141b10d00(&LinkedMappingsA.base);
    ArrayStorage* contextStack = &ContextPriorityStack;
    FUN_141b10fd0(&contextStack->heap);
    FUN_141b10d00(&contextStack->base);
    byTextEntryCount = 0;
    bIgnoreKeyboardMouse = false;
    bIgnoreActivateDisabledEvents = false;
    ControlMapContextGuard guard;
    memset(pControlMapA, 0, sizeof(pControlMapA));
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&contextStack->heap);
    FUN_141b10f40(&contextStack->base, functor, contextStack->heap.capacity, 0x10, 4);
    DoLoadControlMapFile(DAT_142e0b7e0);
    if (pControlMapA[0]) {
        LoadRemappingsFromFile();
    }
    RefreshLinkedMappings();
    pcGamePadMapType = 0;
}
}   // namespace f4m_141b27830

// @f4 0x141b27960
namespace f4m_141b27960 {
// Destructor of a singleton manager (class name unknown): shuts it down (FUN_141b28e60), destroys its array (+0x128)
// and its member at +0x110 (FUN_141b2afb0), then the singleton base clears the instance pointer (DAT_1459da210).

void FUN_141b10fc0(BSTArrayBase* base) throw();                     // ~BSTArrayBase
void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw();       // ~BSTArrayHeapAllocator

struct Manager141b27960;
extern Manager141b27960* DAT_1459da210;   // the singleton instance

// src: modding community (BSTSingletonSDM-style base: forgets the instance when destroyed)
struct SingletonBase141b27960
{
    ~SingletonBase141b27960() throw() { DAT_1459da210 = 0; }
};

struct Member141b27960
{
    ~Member141b27960() throw() { FUN_141b2afb0(); }
    void FUN_141b2afb0() throw();

    char unk00[0x18];
};

struct PodArray141b27960
{
    ~PodArray141b27960() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

struct Manager141b27960 : SingletonBase141b27960
{
    ~Manager141b27960();
    void FUN_141b28e60() throw();

    char unk000[0x110];
    Member141b27960 member;   // 110
    PodArray141b27960 items;  // 128
};

Manager141b27960::~Manager141b27960()
{
    FUN_141b28e60();
}
}   // namespace f4m_141b27960

// @f4 0x141b27d50
namespace f4m_141b27d50 {
struct Scratch_141b27d50
{
    uint64_t unk00;
    uint64_t unk08;
};

void     FUN_141b41ca0(Scratch_141b27d50* scratch); // constructor
void     FUN_141b41e60(Scratch_141b27d50* scratch); // destructor
uint32_t FUN_141b42170(Scratch_141b27d50* scratch);

struct Source_141b27d50;

struct Owner_141b27d50
{
    bool FUN_141b29e90(const void* source, uint32_t pass, uint32_t limit, Scratch_141b27d50* scratch, uint32_t* next);
    bool FUN_141b27d50(Source_141b27d50* source, uint32_t pass, uint32_t limit);
};

// Runs one pass over the source.  For passes 0 and 1 a successful run is followed by the opposite pass, and
// then by a pass over whatever that left in the scratch buffer.
bool Owner_141b27d50::FUN_141b27d50(Source_141b27d50* source, uint32_t pass, uint32_t limit)
{
    Scratch_141b27d50 scratch;
    FUN_141b41ca0(&scratch);
    uint32_t next = 0xFF;
    bool result;
    if (pass > 1)
    {
        result = FUN_141b29e90(source, pass, limit, &scratch, &next);
    }
    else
    {
        uint32_t other = pass == 0;
        result = FUN_141b29e90(source, pass, limit, &scratch, &next);
        if (result)
        {
            FUN_141b29e90(source, other, 0xFF, &scratch, &next);
            if (FUN_141b42170(&scratch) && next != 0xFF)
            {
                FUN_141b29e90(&scratch, other, next, &scratch, &next);
            }
        }
    }
    FUN_141b41e60(&scratch);
    return result;
}
}   // namespace f4m_141b27d50
