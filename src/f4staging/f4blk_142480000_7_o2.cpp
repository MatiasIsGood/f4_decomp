// src/f4staging/f4blk_142480000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1424871e0
namespace f4m_1424871e0 {
extern void* DAT_146593c70;

void* FUN_1424871e0()
{
    return DAT_146593c70;
}
}   // namespace f4m_1424871e0

// @f4 0x1424871f0
namespace f4m_1424871f0 {
struct FUN_1424871f0_Item
{
    uint8_t unk00[0xc];
    uint8_t priority; // 0x0c
};

// Reasoned: orders items by priority (higher first; a missing item first, a missing other last).
struct FUN_1424871f0_Compare
{
    bool FUN_1424871f0(const FUN_1424871f0_Item* a, const FUN_1424871f0_Item* b) const;
};

bool FUN_1424871f0_Compare::FUN_1424871f0(const FUN_1424871f0_Item* a, const FUN_1424871f0_Item* b) const
{
    if (!a)
        return true;
    if (!b)
        return false;
    return a->priority > b->priority ? true : false;
}
}   // namespace f4m_1424871f0

// @f4 0x1424875a0
namespace f4m_1424875a0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_1424875a0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1424875a0

// @f4 0x1424875f0
namespace f4m_1424875f0 {
struct BSTEventSinkBSMusicEvent;  // BSTEventSink<BSMusicEvent>

// BSTArray<BSTEventSink<BSMusicEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMusicEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkBSMusicEventPtrArray& array, BSTEventSinkBSMusicEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSMusicEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1424875f0

// @f4 0x142487640
namespace f4m_142487640 {
struct Cls_142487640 {
    void** data;
    uint8_t unk08[8];
    uint32_t size;
};

extern "C" bool FUN_142487640(Cls_142487640* self, void** key)
{
    uint32_t count = self->size;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t off = 0;
        do {
            if (idx != 0xFFFFFFFF) {
                break;
            }
            void** items = self->data;
            void** k = static_cast<void**>(*key);
            void* item = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(items) + off);
            if (*k == item) {
                idx = i;
            }
            ++i;
            off += 8;
        } while (i < count);
    }
    return idx != 0xFFFFFFFF;
}
}   // namespace f4m_142487640

// @f4 0x1424876a0
namespace f4m_1424876a0 {
struct TrackPriorityFindLambda
{
    void** m_ptr;   // 0x00
};

struct MusicPriorityHeap
{
    void** m_data;       // 0x00
    int unk08;           // 0x08
    int unk0c;           // 0x0c
    unsigned int m_size; // 0x10
};

// src: PC_PDB_2019 0x1424876a0 (BSTPriorityQueue::Find)
bool FUN_1424876a0(MusicPriorityHeap* self, const TrackPriorityFindLambda* arFunctor, void** arElement)
{
    unsigned int numElements = self->m_size;
    unsigned int index = (unsigned int)-1;
    unsigned int i = 0;
    while (i < numElements)
    {
        if (index != (unsigned int)-1)
            break;
        if (*arFunctor->m_ptr == self->m_data[i])
            index = i;
        ++i;
    }
    bool found = index != (unsigned int)-1;
    if (found)
    {
        *arElement = self->m_data[index];
    }
    return found;
}
}   // namespace f4m_1424876a0

// @f4 0x142487710
namespace f4m_142487710 {
struct Cls_142487710 {
    void** data;
    uint8_t unk08[8];
    uint32_t count;
};

extern "C" bool FUN_142487710(Cls_142487710* self, void** key, void** out)
{
    uint32_t count = self->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t off = i;
        do {
            if (idx != 0xFFFFFFFF) {
                break;
            }
            void** data = self->data;
            void* val = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(data) + off);
            if (*reinterpret_cast<void**>(*key) == val) {
                idx = i;
            }
            ++i;
            off += 8;
        } while (i < count);
    }
    bool found = idx != 0xFFFFFFFF;
    if (found) {
        void** data = self->data;
        *out = data[idx];
    }
    return found;
}
}   // namespace f4m_142487710

// @f4 0x142487780
namespace f4m_142487780 {
// A dynamic array of pointers: the allocator block, its capacity, and the live element count.
struct PointerArray {
    BSTArrayHeapAllocator alloc;  // block at 0x00, capacity at 0x08
    uint32_t size;                // 0x10
};

// Index of the element equal to the pointer held in *key, or -1 when it is absent.
int FUN_142487780(PointerArray* list, void* const* const* key)
{
    int index = -1;
    for (uint32_t i = 0; i < list->size; ++i) {
        if (index != -1)
            break;
        if (**key == ((void**)list->alloc.data)[i])
            index = (int)i;
    }
    return index;
}
}   // namespace f4m_142487780

// @f4 0x1424877d0
namespace f4m_1424877d0 {
struct BSTEventSinkBSMusicEvent;  // BSTEventSink<BSMusicEvent>

// BSTArray<BSTEventSink<BSMusicEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMusicEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSMusicEvent>*, BSTEventSink<BSMusicEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSMusicEventEqualFunctor {
    bool operator()(const BSTEventSinkBSMusicEvent* a, const BSTEventSinkBSMusicEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSMusicEventPtrArray& array, BSTEventSinkBSMusicEvent*& key, BSTEventSinkBSMusicEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSMusicEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1424877d0

// @f4 0x142487830
namespace f4m_142487830 {
struct BSTEventSinkBSMusicEvent;  // BSTEventSink<BSMusicEvent>

// BSTArray<BSTEventSink<BSMusicEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMusicEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSMusicEventPtrArray& array, BSTEventSinkBSMusicEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSMusicEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_142487830

// @f4 0x142487890
namespace f4m_142487890 {
class BSIMusicType;

namespace InternalBinaryHeapAlg
{
    // src: PC_PDB_2019 (InternalBinaryHeapAlg::FindFunctor<T>: matches one item)
    template <class T>
    struct FindFunctor
    {
        bool operator()(const T& arCandidate) const { return arCandidate == rItem; }

        const T& rItem;
    };
}

namespace
{
    // src: PC_PDB_2019 (the music tracks' priority order)
    struct TrackPriorityCompareFunctor
    {
    };
}

// src: PC_PDB_2019 (BSTBinaryHeap<T, Compare, Allocator>: a heap kept in a BSTArray)
template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public Allocator, public BSTArrayBase
{
};

typedef BSTBinaryHeap<BSIMusicType*, TrackPriorityCompareFunctor, BSTArrayHeapAllocator> MusicTypeHeap;

void FUN_142488230(MusicTypeHeap* apHeap, unsigned int auiIndex) throw();   // BSTBinaryHeap<...>::MoveDown (the heap is its first parameter)

// BSTBinaryHeap<BSIMusicType*, TrackPriorityCompareFunctor>::RemoveAtImpl<FindFunctor<BSIMusicType*>> (the heap is its
// first parameter): removes the first item the functor matches by moving the last item into its place; true when one
// was removed.
// src: PC_PDB_2019 0x142487890
bool FUN_142487890(MusicTypeHeap* apHeap, const InternalBinaryHeapAlg::FindFunctor<BSIMusicType*>& arFunctor)
{
    bool bRemoved = false;
    unsigned int uiSize = apHeap->size;
    for (unsigned int i = 0; i < uiSize; ++i)
    {
        BSIMusicType** pItems = static_cast<BSIMusicType**>(apHeap->data);
        if (arFunctor(pItems[i]))
        {
            const unsigned int uiLast = --uiSize;
            if (i == uiLast)
                apHeap->size = uiLast;
            else
            {
                BSIMusicType*& rRemoved = pItems[i];
                BSIMusicType*& rLast = pItems[uiLast];
                BSIMusicType* const pRemoved = rRemoved;
                rRemoved = rLast;
                rLast = pRemoved;
                --apHeap->size;
                FUN_142488230(apHeap, i);
            }
            bRemoved = true;
            uiSize = apHeap->size;
            i = uiSize;
        }
    }
    return bRemoved;
}
}   // namespace f4m_142487890

// @f4 0x142487910
namespace f4m_142487910 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_142487910(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_142487910

// @f4 0x142487930
namespace f4m_142487930 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);
bool FUN_141b10d50(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* FUN_142487930(PointerEntryArray* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_142487930

// @f4 0x1424879b0
namespace f4m_1424879b0 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry_1424879b0
{
    void* value;
};

// BSTArray<PointerEntry_1424879b0, BSTArrayHeapAllocator>
struct PointerEntryArray_1424879b0 : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);
bool FUN_141b10d50(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray_1424879b0* FUN_1424879b0(PointerEntryArray_1424879b0* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry_1424879b0));
    return array;
}
}   // namespace f4m_1424879b0

// @f4 0x142487a10
namespace f4m_142487a10 {
// BSTArray<BSIMusicType *,BSTArrayHeapAllocator> held by the default binary heap.  src: PDB 1.10.155
struct MusicTypeArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// The allocator functor passed to BSTArrayBase::InitialReserve.  src: PDB 1.10.155
struct AllocatorFunctor
{
    const void* vftable;               // 0x00
    BSTArrayHeapAllocator* allocator;  // 0x08
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142c4a948[];

// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: PDB 1.10.155
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);

// BSTArrayBase::BSTArrayBase  // src: PDB 1.10.155
void FUN_141b10d00(BSTArrayBase* base);

// BSTArrayBase::InitialReserve  // src: PDB 1.10.155
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   unsigned int aiReserveSize, unsigned int aiItemSize);

// BSTDefaultBinaryHeap<BSIMusicType *,TrackPriorityCompareFunctor>::BSTDefaultBinaryHeap  // src: PDB 1.10.155
MusicTypeArray* FUN_142487a10(MusicTypeArray* array, unsigned int aiReserveSize)
{
    AllocatorFunctor functor;

    FUN_141b10fd0(&array->allocator);
    FUN_141b10d00(&array->base);
    functor.vftable = DAT_142c4a948;
    functor.allocator = &array->allocator;
    FUN_141b10d50(&array->base, (BSTArrayBase::IAllocatorFunctor*)&functor, aiReserveSize, 8);
    return array;
}
}   // namespace f4m_142487a10

// @f4 0x142487a80
namespace f4m_142487a80 {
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
struct LockedLists142487A80 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists142487A80();
};

// Starts unlocked with empty lists.
LockedLists142487A80::LockedLists142487A80() : flag(false)
{
}
}   // namespace f4m_142487a80

// @f4 0x142487af0
namespace f4m_142487af0 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry_142487af0
{
    void* value;
};

// BSTArray<PointerEntry_142487af0, BSTArrayHeapAllocator>
struct PointerEntryArray_142487af0 : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);
bool FUN_141b10d50(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray_142487af0* FUN_142487af0(PointerEntryArray_142487af0* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry_142487af0));
    return array;
}
}   // namespace f4m_142487af0

// @f4 0x142487b70
namespace f4m_142487b70 {
struct Object
{
	void** pVtable;
	char pad08[0x4];
	unsigned char uiValue;
};
extern void* DAT_14302dca8[];
void FUN_1404bc060(Object* apThis);

Object* FUN_142487b70(Object* apThis)
{
	FUN_1404bc060(apThis);
	apThis->pVtable = DAT_14302dca8;
	apThis->uiValue = 0x64;
	return apThis;
}
}   // namespace f4m_142487b70

// @f4 0x142487ba0
namespace f4m_142487ba0 {
struct BSTEventSinkBSMusicEvent;  // BSTEventSink<BSMusicEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSMusicEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMusicEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_142487ba0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSMusicEventPtrArray::FUN_142487ba0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_142487ba0

// @f4 0x142487be0
namespace f4m_142487be0 {
struct BSIMusicType;  // BSIMusicType
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSIMusicType*, BSTArrayHeapAllocator>
struct BSIMusicTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_142487be0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSIMusicTypePtrArray::FUN_142487be0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_142487be0

// @f4 0x142487c40
namespace f4m_142487c40 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_142487c40();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::FUN_142487c40()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_142487c40

// @f4 0x142487c80
namespace f4m_142487c80 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_142487c80();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::FUN_142487c80()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_142487c80

// @f4 0x142487cd0
namespace f4m_142487cd0 {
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
void FUN_142487cd0(Object* object) {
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
}   // namespace f4m_142487cd0

// @f4 0x142487d70
namespace f4m_142487d70 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_142487d70();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::FUN_142487d70()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_142487d70

// @f4 0x142487e50
namespace f4m_142487e50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct BSMusicEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBSMusicEvent@@@@)
template <>
class BSTEventSink<BSMusicEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSMusicEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSMusicEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BSMusicEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_142487e50

// @f4 0x142487ea0
namespace f4m_142487ea0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct BSMusicEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBSMusicEvent@@@@)
template <>
class BSTEventSink<BSMusicEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVMusicEventSink@?A0x82383a1f@@; in an anonymous namespace in the original)
class MusicEventSink : public BSTEventSink<BSMusicEvent> {
public:
    virtual ~MusicEventSink() {}
};

// src: RTTI (slot 0 of MusicEventSink's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MusicEventSink* object, unsigned int flags)
{
    object->MusicEventSink::~MusicEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_142487ea0

// @f4 0x142487ef0
namespace f4m_142487ef0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1404bc130(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_142487ef0(void* apArg1, int apArg2)
{
    FUN_1404bc130(apArg1, apArg2);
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
}   // namespace f4m_142487ef0

// @f4 0x142487f50
namespace f4m_142487f50 {
struct BSTEventSinkBSMusicEvent;  // BSTEventSink<BSMusicEvent>

// BSTArray<BSTEventSink<BSMusicEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMusicEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBSMusicEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSMusicEventPtrArray::Add(BSTEventSinkBSMusicEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSMusicEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSMusicEvent**>(data)[index]) BSTEventSinkBSMusicEvent*(item);
    }
    return index;
}
}   // namespace f4m_142487f50

// @f4 0x142487fb0
namespace f4m_142487fb0 {
struct BSIMusicType;  // BSIMusicType

// BSTArray<BSIMusicType*, BSTArrayHeapAllocator>
struct BSIMusicTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSIMusicType* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSIMusicTypePtrArray::Add(BSIMusicType* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSIMusicType*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSIMusicType**>(data)[index]) BSIMusicType*(item);
    }
    return index;
}
}   // namespace f4m_142487fb0
