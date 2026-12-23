// src/f4staging/f4blk_140ce0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <utility>
#include "MemoryManager.h"
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"

// @f4 0x140cea030
namespace f4m_140cea030 {
void FUN_140ce9c40(uint64_t, uint64_t);

void FUN_140cea030(uint64_t argument1,int64_t *argument2)



{

  int64_t value1;

  uint64_t value2;

  

  if (*(uint32_t *)(argument2 + 2) != 0) {

    value2 = (uint64_t)*(uint32_t *)(argument2 + 2);

    value1 = 0;

    do {

      FUN_140ce9c40((uint64_t)(argument1),(uint64_t)(*(uint64_t *)(*argument2 + value1)));

      value1 = value1 + 8;

      value2 = value2 - 1;

    } while (value2 != 0);

  }

  return;

}
}   // namespace f4m_140cea030

// @f4 0x140cea0a0
namespace f4m_140cea0a0 {
// The note array: a heap-allocated block plus its element count.
struct NoteArray {
    BSTArrayHeapAllocator allocator;
    uint32_t iSize;
};

// Swap the backing store of two note arrays.  // src: PDB 1.10.155
void FUN_140cea0a0(NoteArray* self, NoteArray* arRhs)
{
    std::swap(arRhs->iSize, self->iSize);
    std::swap(arRhs->allocator.capacity, self->allocator.capacity);
    std::swap(arRhs->allocator.data, self->allocator.data);
}
}   // namespace f4m_140cea0a0

// @f4 0x140cea0d0
namespace f4m_140cea0d0 {
// A BSTArray of pointers: the heap block, its capacity and the element count.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

bool FUN_141b10f40(uint32_t* count, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* allocator,
                  uint32_t capacity, uint32_t requested, uint32_t elementSize);

// Grows the array so that additionalCount more pointers fit, if they do not already.
void FUN_140cea0d0(PointerArray* array, uint32_t additionalCount)
{
    uint32_t requested = array->size + additionalCount;
    if (requested > array->capacity)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
        FUN_141b10f40(&array->size, &allocator, array->capacity, requested, sizeof(void*));
    }
}
}   // namespace f4m_140cea0d0

// @f4 0x140cea110
namespace f4m_140cea110 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline void ReleaseStorage(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

struct OwnedBuffer;

struct BufferArray
{
    OwnedBuffer** buffers;
    size_t storageCapacity;
    uint32_t count;

    OwnedBuffer** Begin() const
    {
        return count == 0 ? 0 : buffers;
    }

    OwnedBuffer** End() const
    {
        return count == 0 ? 0 : buffers + count;
    }

    void FUN_140cea110(bool releaseArray);
};

void FUN_141b111f0(BufferArray* array);

void BufferArray::FUN_140cea110(bool releaseArray)
{
    OwnedBuffer** cursor = Begin();
    OwnedBuffer** end = End();
    for (; cursor != end; ++cursor)
        ReleaseStorage(*cursor);

    if (buffers)
    {
        if (releaseArray)
            FUN_141b111f0(this);
        count = 0;
    }
}
}   // namespace f4m_140cea110

// @f4 0x140cea200
namespace f4m_140cea200 {
// FUN_140cea200: gives every item of an array of heap blocks back to the heap (the array itself is left as it is) and
// returns 1. The array uses include/ BSTArray.h (begin and end after CommonLibF4's BSTArray: null for an
// empty array); MemoryManager::Deallocate is bound by name; the owning struct is a private stand-in.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct BlockArray
{
    uint32_t FUN_140cea200();

    bool empty() const { return base.size == 0; }
    void** begin() { return empty() ? 0 : static_cast<void**>(allocator.data); }
    void** end() { return empty() ? 0 : static_cast<void**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BlockArray::FUN_140cea200()
{
    for (void* block : *this)
        GetMemoryManager().Deallocate(block, false);
    return 1;
}
}   // namespace f4m_140cea200

// @f4 0x140cea290
namespace f4m_140cea290 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140cea290(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140cea290

// @f4 0x140cea2d0
namespace f4m_140cea2d0 {
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140cea2d0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CharPtrArray::FUN_140cea2d0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140cea2d0

// @f4 0x140cea360
namespace f4m_140cea360 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

int FUN_140cea360(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
    return 1;
}
}   // namespace f4m_140cea360

// @f4 0x140cea3b0
namespace f4m_140cea3b0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140cea3b0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140cea3b0

// @f4 0x140cea410
namespace f4m_140cea410 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CharPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(char*));
}
}   // namespace f4m_140cea410

// @f4 0x140cea450
namespace f4m_140cea450 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CharPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140cea450

// @f4 0x140cea4c0
namespace f4m_140cea4c0 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CharPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_140cea4c0

// @f4 0x140cea500
namespace f4m_140cea500 {
void FUN_140cea500(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140cea500

// @f4 0x140cea560
namespace f4m_140cea560 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140cea560(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140cea560(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140cea560

// @f4 0x140cea690
namespace f4m_140cea690 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140cea690(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cea690

// @f4 0x140cea6e0
namespace f4m_140cea6e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140cea6e0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140cea6e0

// @f4 0x140cea730
namespace f4m_140cea730 {
struct Src_140cea730
{
    uint16_t id;
    int8_t a;
    int8_t b;
    int32_t c;
};

struct Dst_140cea730
{
    int32_t result;
    int32_t a;
    int32_t b;
    int32_t c;
};

struct Mgr_140cea730 { char pad[0x30]; char table[1]; };
extern Mgr_140cea730* DAT_145a73360;

int FUN_140cdb310(void* table, uint32_t id);

void FUN_140cea730(Dst_140cea730* dst, const Src_140cea730* src)
{
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->result = FUN_140cdb310(DAT_145a73360->table, src->id);
}
}   // namespace f4m_140cea730

// @f4 0x140cea770
namespace f4m_140cea770 {
uint32_t FUN_140cdb310(char*, uint16_t);
extern char* DAT_145a73360;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cea770(char* arg0, char* arg1)
{
    int16_t value1 = *reinterpret_cast<int16_t*>((arg1 + 0x2));
    *reinterpret_cast<uint32_t*>((arg0 + 0x4)) = value1;
    int16_t value2 = *reinterpret_cast<int16_t*>((arg1 + 0x4));
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) = value2;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg1 + 0x6));
    *reinterpret_cast<uint32_t*>((arg0 + 0xC)) = value3;
    char* value4 = DAT_145a73360;
    uint16_t value5 = *reinterpret_cast<uint16_t*>(arg1);
    uint32_t result6 = FUN_140cdb310((value4 + 0x30), value5);
    *reinterpret_cast<uint32_t*>(arg0) = result6;
}
}   // namespace f4m_140cea770

// @f4 0x140cea7d0
namespace f4m_140cea7d0 {
uint32_t FUN_140cff490(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cea7d0(char* arg0, char* arg1)
{
    uint32_t result1 = FUN_140cff490(arg1);
    *reinterpret_cast<uint32_t*>(arg0) = result1;
    *reinterpret_cast<char**>((arg0 + 0x4)) = 0;
    *reinterpret_cast<char**>((arg0 + 0xC)) = 0;
    char* value2 = *reinterpret_cast<char**>((arg1 + 0x3));
    *reinterpret_cast<char**>((arg0 + 0x14)) = value2;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg1 + 0xB));
    *reinterpret_cast<uint32_t*>((arg0 + 0x1C)) = value3;
    char* value4 = *reinterpret_cast<char**>((arg1 + 0xF));
    *reinterpret_cast<char**>((arg0 + 0x20)) = value4;
    uint32_t value5 = *reinterpret_cast<uint32_t*>((arg1 + 0x17));
    *reinterpret_cast<uint32_t*>((arg0 + 0x28)) = value5;
    *reinterpret_cast<uint8_t*>((arg0 + 0x2C)) = 0;
}
}   // namespace f4m_140cea7d0

// @f4 0x140cea830
namespace f4m_140cea830 {
uint32_t FUN_140cff490(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cea830(char* arg0, char* arg1)
{
    uint32_t result1 = FUN_140cff490(arg1);
    *reinterpret_cast<uint32_t*>(arg0) = result1;
    uint32_t result2 = FUN_140cff490((arg1 + 0x1C));
    *reinterpret_cast<uint32_t*>((arg0 + 0x4)) = result2;
    *reinterpret_cast<char**>((arg0 + 0x8)) = 0;
    *reinterpret_cast<uint32_t*>((arg0 + 0x10)) = 0;
    char* value3 = *reinterpret_cast<char**>((arg1 + 0x3));
    *reinterpret_cast<char**>((arg0 + 0x14)) = value3;
    uint32_t value4 = *reinterpret_cast<uint32_t*>((arg1 + 0xB));
    *reinterpret_cast<uint32_t*>((arg0 + 0x1C)) = value4;
    char* value5 = *reinterpret_cast<char**>((arg1 + 0xF));
    *reinterpret_cast<char**>((arg0 + 0x20)) = value5;
    uint32_t value6 = *reinterpret_cast<uint32_t*>((arg1 + 0x17));
    *reinterpret_cast<uint32_t*>((arg0 + 0x28)) = value6;
    uint8_t value7 = *reinterpret_cast<uint8_t*>((arg1 + 0x1B));
    *reinterpret_cast<uint8_t*>((arg0 + 0x2C)) = value7;
}
}   // namespace f4m_140cea830

// @f4 0x140cea8a0
namespace f4m_140cea8a0 {
uint32_t FUN_140cff490(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cea8a0(char* arg0, char* arg1)
{
    uint32_t result1 = FUN_140cff490(arg1);
    *reinterpret_cast<uint32_t*>((arg0 + 0x4)) = 0;
    *reinterpret_cast<uint32_t*>(arg0) = result1;
    uint32_t result2 = FUN_140cff490((arg1 + 0x1B));
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) = result2;
    int16_t value3 = *reinterpret_cast<int16_t*>((arg1 + 0x1E));
    *reinterpret_cast<uint32_t*>((arg0 + 0xC)) = value3;
    int16_t value4 = *reinterpret_cast<int16_t*>((arg1 + 0x20));
    *reinterpret_cast<uint32_t*>((arg0 + 0x10)) = value4;
    char* value5 = *reinterpret_cast<char**>((arg1 + 0x3));
    *reinterpret_cast<char**>((arg0 + 0x14)) = value5;
    uint32_t value6 = *reinterpret_cast<uint32_t*>((arg1 + 0xB));
    *reinterpret_cast<uint32_t*>((arg0 + 0x1C)) = value6;
    char* value7 = *reinterpret_cast<char**>((arg1 + 0xF));
    *reinterpret_cast<char**>((arg0 + 0x20)) = value7;
    uint32_t value8 = *reinterpret_cast<uint32_t*>((arg1 + 0x17));
    *reinterpret_cast<uint32_t*>((arg0 + 0x28)) = value8;
    *reinterpret_cast<uint8_t*>((arg0 + 0x2C)) = 0;
}
}   // namespace f4m_140cea8a0

// @f4 0x140cea910
namespace f4m_140cea910 {
// src: PC_PDB_2019 0x140cea910

class TESBoundObject;
class TESObjectCELL;
class TESObjectLAND;
class TESObjectREFR;
class TESWorldSpace;
class NavMeshArray;
class LOADED_CELL_DATA;
class BGSLightingTemplate;
class ExtraDataList;
struct EXTERIOR_DATA;
struct INTERIOR_DATA;

namespace BGSWaterCollisionManager {
    class AutoWater;
    class BGSWaterUpdateI;
}

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase {
};

class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BSFixedString fullName;
};

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    void* m_allocData;
    uint64_t m_allocState;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef Allocator allocator_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    uint32_t m_size;
    uint32_t m_capacity;
    uint32_t m_freeCount;
    uint32_t m_freeIdx;
    typename Traits::entry_type* m_sentinel;
    typename Traits::allocator_type m_allocator;
    typename Traits::entry_type* m_entries;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
};

template <class K, class HashPolicy>
class BSTSet : public BSTScatterTableBase<
    BSTScatterTableTraits<
        K,
        void*,
        BSTScatterTableDefaultKVStorage,
        HashPolicy,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, void*, BSTScatterTableDefaultKVStorage> >,
        8
    >
> {
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    bool IsInteriorCell() const { return (sCellFlags & 1) != 0; }

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    union {
        void* pCellData;
        EXTERIOR_DATA* pCellDataExterior;
        INTERIOR_DATA* pCellDataInterior;
    };
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;
    BSTSmartPointer<BGSWaterCollisionManager::AutoWater, BSTSmartPointerIntrusiveRefCount> spAutoWater;
    BSTSet<
        BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI, BSTSmartPointerIntrusiveRefCount>,
        BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI, BSTSmartPointerIntrusiveRefCount> >
    > WaterSet;
    BSSpinLock kSpinLock;
    union {
        TESWorldSpace* pWorldSpace;
        uint32_t iTempDataOffset;
    };
    LOADED_CELL_DATA* pLoadedData;
    BGSLightingTemplate* pLightingTemplate;
    uint64_t hVisibilityData;
    uint32_t RootVisibilityCellID;
    uint16_t usVisCalcDate;
    uint16_t usPreCombineDate;
};

class TESWorldSpace {
public:
    TESObjectCELL* GetCellFromKey(uint32_t auiKey) const;
};

// TESForm::GetFormByNumericID (absent from shared TESForm.h)
extern TESForm* FUN_140152c90(uint32_t auiFormID);
bool GetLocationCellOrWorld(TESForm* apForm, TESObjectCELL*& arpCell, TESWorldSpace*& arpWorld);

struct ReferenceInitialData {
    bool GetLocationCellAndWorld(TESObjectCELL*& arpCell, TESWorldSpace*& arpWorld);

    uint32_t iLocationID;
    uint32_t iBoundID;
    uint32_t iOriginalLocationID;
    int32_t iOriginalCellX;
    int32_t iOriginalCellY;
    NiPoint3 Location;
    NiPoint3 Angle;
    uint8_t cCreatedReferenceFlags;
};

static inline int32_t FastFloor(float afVal) {
    float fInt = static_cast<float>(static_cast<int32_t>(afVal));
    return static_cast<int32_t>((afVal - fInt >= 0.0f) ? fInt : (fInt - 1.0f));
}

bool ReferenceInitialData::GetLocationCellAndWorld(TESObjectCELL*& arpCell, TESWorldSpace*& arpWorld) {
    TESForm* pForm = FUN_140152c90(iLocationID);
    bool bFound = GetLocationCellOrWorld(pForm, arpCell, arpWorld);
    if (arpWorld) {
        int32_t iX = FastFloor(Location.x) >> 12;
        int32_t iY = FastFloor(Location.y) >> 12;
        uint32_t uiKey = static_cast<uint16_t>(iY) | (static_cast<int16_t>(iX) << 16);
        arpCell = arpWorld->GetCellFromKey(uiKey);
    }
    if (arpCell && (static_cast<uint8_t>(arpCell->iFormFlags >> 13) & 1)) {
        arpWorld = arpCell->IsInteriorCell() ? 0 : arpCell->pWorldSpace;
    }
    return bFound;
}
}   // namespace f4m_140cea910

// @f4 0x140ceaa00
namespace f4m_140ceaa00 {
char* FUN_140152c90(uint32_t);
bool FUN_1401cfa70(char*, char*, char*);
char* FUN_140066950(char*, uint32_t, uint16_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140ceaa00(char* arg0, char* arg1, char* arg2)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
    char* result2 = FUN_140152c90(value1);
    bool result3 = FUN_1401cfa70(result2, arg1, arg2);
    char* value4 = *reinterpret_cast<char**>(arg2);
    if (value4 != 0) {
        int16_t value5 = *reinterpret_cast<int16_t*>((arg0 + 0xC));
        uint16_t value6 = *reinterpret_cast<uint16_t*>((arg0 + 0x10));
        uint32_t value7 = value5 << 0x10;
        uint32_t value8 = value7 | value6;
        char* result9 = FUN_140066950(value4, value8, value6);
        *reinterpret_cast<char**>(arg1) = result9;
    }
    return result3;
}
}   // namespace f4m_140ceaa00

// @f4 0x140ceaa80
namespace f4m_140ceaa80 {
// A form type id.  src: modding community (Buffout 4 PDB)
enum ENUM_FORM_ID {
};

// Which parts of a form changed.  src: modding community (Buffout 4 PDB)
struct BGSChangeFlags {
    uint32_t flags;
};

// The game's form records.  src: modding community (Buffout 4 PDB)
class TESForm {
public:
    uint8_t pad00[0x14];
    uint32_t formID;  // src: modding community
    uint8_t pad18[2];
    uint8_t formType;  // src: modding community
};

// src: modding community (Buffout 4 PDB)
class BGSSaveLoadInitialData {
public:
    static uint32_t GetInitialDataType(TESForm* form, BGSChangeFlags flags);

    // BGSSaveLoadInitialData::GetInitialDataType(uint,ENUM_FORM_ID,BGSChangeFlags)  // src: modding community (Buffout 4
    // PDB)
    static uint32_t FUN_140ceaaa0(uint32_t formID, ENUM_FORM_ID formType, BGSChangeFlags flags);
};

// The kind of initial data a changed form saves.  src: modding community (Buffout 4 PDB)
uint32_t BGSSaveLoadInitialData::GetInitialDataType(TESForm* form, BGSChangeFlags flags)
{
    ENUM_FORM_ID formType = static_cast<ENUM_FORM_ID>(form->formType);
    return FUN_140ceaaa0(form->formID, formType, flags);
}
}   // namespace f4m_140ceaa80

// @f4 0x140ceaaa0
namespace f4m_140ceaaa0 {
// src: PC_PDB_2019 0x140ceaaa0
// Picks which initial-data payload type a form/change-flags pair needs.

enum ENUM_FORM_ID {
	FORM_CELL = 0x3f
};

enum INITIAL_DATA_TYPE {
	INITIAL_DATA_NONE = 0,
	INITIAL_DATA_EXTERIOR_CELL_CHAR = 1,
	INITIAL_DATA_EXTERIOR_CELL_SHORT = 2,
	INITIAL_DATA_INTERIOR_CELL = 3,
	INITIAL_DATA_REFERENCE_LOCATION = 4,
	INITIAL_DATA_CREATED_REFERENCE = 5,
	INITIAL_DATA_MOVED_REFERENCE = 6
};

class BGSChangeFlags {
public:
	unsigned int iFlags;

	bool CheckFlags(unsigned int auiMask) const
	{
		return (iFlags & auiMask) != 0;
	}

	bool TestBit(unsigned int auiBit) const
	{
		return ((iFlags >> auiBit) & 1) != 0;
	}
};

class TESObjectREFR {
public:
	static bool IsReferenceFormType(ENUM_FORM_ID aeFormType);
};

class TESDataHandler {
public:
	bool IsFormIDCreated(unsigned int aiFormID);
};

extern TESDataHandler* g_1458cf080;

class BGSSaveLoadInitialData {
public:
	static INITIAL_DATA_TYPE GetInitialDataType(
		unsigned int aiFormID,
		ENUM_FORM_ID aeFormType,
		BGSChangeFlags aiChangeFlags);
};

INITIAL_DATA_TYPE BGSSaveLoadInitialData::GetInitialDataType(
	unsigned int aiFormID,
	ENUM_FORM_ID aeFormType,
	BGSChangeFlags aiChangeFlags)
{
	if (TESObjectREFR::IsReferenceFormType(aeFormType)) {
		if (g_1458cf080->IsFormIDCreated(aiFormID)) {
			return INITIAL_DATA_CREATED_REFERENCE;
		} else if (aiChangeFlags.CheckFlags(0x2000008)) {
			return INITIAL_DATA_MOVED_REFERENCE;
		} else if (aiChangeFlags.CheckFlags(6)) {
			return INITIAL_DATA_REFERENCE_LOCATION;
		}
	} else if (aeFormType == FORM_CELL && aiChangeFlags.TestBit(30)) {
		if (aiChangeFlags.TestBit(29)) {
			return INITIAL_DATA_EXTERIOR_CELL_CHAR;
		} else if (aiChangeFlags.TestBit(28)) {
			return INITIAL_DATA_EXTERIOR_CELL_SHORT;
		} else {
			return INITIAL_DATA_INTERIOR_CELL;
		}
	}
	return INITIAL_DATA_NONE;
}
}   // namespace f4m_140ceaaa0

// @f4 0x140ceab70
namespace f4m_140ceab70 {
extern "C" {
    extern uint8_t DAT_143789ac0[];
}

uint8_t FUN_140ceab70(int32_t index) {
    int64_t offset = static_cast<int64_t>(index);
    offset = offset + (offset * 2);
    return DAT_143789ac0[offset];
}
}   // namespace f4m_140ceab70

// @f4 0x140ceab90
namespace f4m_140ceab90 {
// src: PC_PDB_2019 0x140ceab90
// Reads (and optionally decompresses) an initial-data blob from a save file, then dispatches it.

enum INITIAL_DATA_TYPE {
	INITIAL_DATA_NONE = 0
};

struct InitialDataTypeData {
	unsigned char ucDataSize;
	unsigned char unk01;
	unsigned char unk02;
};

class BGSSaveLoadFile {
public:
	unsigned __int64 Read(void* apBuffer, unsigned __int64 auiSize);
};

class ScrapHeap {
public:
	void* Allocate(unsigned __int64 aSize, unsigned __int64 aAlignment);
	void Deallocate(void* apMem);
};

class BGSSaveLoadInitialData;

class MemoryManager {
public:
	ScrapHeap* GetThreadScrapHeap();

protected:
	static void UpdateInitState(char* apInstanceBuffer, unsigned* apuiInitFence);
	friend class BGSSaveLoadInitialData;
};

namespace BGSSaveLoadUtilities {
bool DecompressBuffer(
	void* apInputBuffer,
	unsigned int auiInputBufferSize,
	void* apOutputBuffer,
	unsigned int auiOutputBufferSize,
	bool abPartial);
}

class BGSSaveLoadInitialData {
public:
	static unsigned int LoadInitialDataStruct(
		BGSSaveLoadFile* apFile,
		unsigned int auiCompressedSize,
		INITIAL_DATA_TYPE aeType,
		void* apInitialDataBuffer);
	static unsigned int LoadInitialDataStruct(
		char* apBuffer,
		INITIAL_DATA_TYPE aeType,
		void* apInitialDataBuffer);
};

extern MemoryManager g_1438cc980;
extern unsigned g_1438cce00;
extern InitialDataTypeData g_143789ac0[];

unsigned int BGSSaveLoadInitialData::LoadInitialDataStruct(
	BGSSaveLoadFile* apFile,
	unsigned int auiCompressedSize,
	INITIAL_DATA_TYPE aeType,
	void* apInitialDataBuffer)
{
	char pbuffer[0x80];
	struct CompressedBuffer {
		char stack[0x1000];
		char* pData;
	} compressedBuffer;

	if (aeType == INITIAL_DATA_NONE) {
		return 0;
	}

	unsigned int uiDataSize = g_143789ac0[aeType].ucDataSize;
	unsigned int uiResult = uiDataSize;

	if (auiCompressedSize != 0) {
		if (auiCompressedSize > 0x1000) {
			if (g_1438cce00 != 2) {
				MemoryManager::UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
			}
			compressedBuffer.pData = static_cast<char*>(
				g_1438cc980.GetThreadScrapHeap()->Allocate(auiCompressedSize, 8));
		} else {
			compressedBuffer.pData = compressedBuffer.stack;
		}

		apFile->Read(compressedBuffer.pData, auiCompressedSize);
		BGSSaveLoadUtilities::DecompressBuffer(
			compressedBuffer.pData,
			auiCompressedSize,
			pbuffer,
			uiDataSize,
			true);
		uiResult = auiCompressedSize;

		if (compressedBuffer.pData != compressedBuffer.stack) {
			if (g_1438cce00 != 2) {
				MemoryManager::UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
			}
			g_1438cc980.GetThreadScrapHeap()->Deallocate(compressedBuffer.pData);
		}
	} else {
		apFile->Read(pbuffer, uiDataSize);
	}

	LoadInitialDataStruct(pbuffer, aeType, apInitialDataBuffer);
	return uiResult;
}
}   // namespace f4m_140ceab90

// @f4 0x140cead00
namespace f4m_140cead00 {
extern uint8_t DAT_143789ac0[];
void FUN_140d06e20(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_140ceadf0(uint64_t, uint32_t, uint64_t);

uint64_t FUN_140cead00(uint64_t argument1,int argument2,uint64_t argument3)

{
  uint64_t value1;
  uint8_t value2 [128];
  
  if (argument2 == 0) {
    return 0;
  }
  FUN_140d06e20((uint64_t)(argument1),(uint64_t)(value2),(uint64_t)(*(uint8_t *)((int64_t)argument2 * 3 + reinterpret_cast<uintptr_t>(DAT_143789ac0))),(uint64_t)(1));
  value1 = FUN_140ceadf0((uint64_t)(value2),(uint32_t)(argument2),(uint64_t)(argument3));
  return value1;
}
}   // namespace f4m_140cead00

// @f4 0x140cead80
namespace f4m_140cead80 {
extern uint8_t DAT_143789ac0[];
void FUN_140d0ab10(uint64_t, uint64_t, uint64_t);
uint64_t FUN_140ceadf0(uint64_t, uint32_t, uint64_t);

uint64_t FUN_140cead80(uint64_t argument1,int argument2,uint64_t argument3)

{
  uint64_t value1;
  uint8_t value2 [128];
  
  if (argument2 == 0) {
    return 0;
  }
  FUN_140d0ab10((uint64_t)(argument1),(uint64_t)(value2),(uint64_t)(*(uint8_t *)((int64_t)argument2 * 3 + reinterpret_cast<uintptr_t>(DAT_143789ac0))));
  value1 = FUN_140ceadf0((uint64_t)(value2),(uint32_t)(argument2),(uint64_t)(argument3));
  return value1;
}
}   // namespace f4m_140cead80

// @f4 0x140ceadf0
namespace f4m_140ceadf0 {
struct RecordFormat {
  unsigned char size;
  unsigned char hasTransform;
  unsigned char hasIndex;
};
extern RecordFormat DAT_143789ac0[];

struct ReferenceTable {
  unsigned FUN_140cdb310(unsigned index);
};
struct ReferenceManager {
  char state[0x30];
  ReferenceTable table;
};
extern ReferenceManager *DAT_145a73360;

#pragma pack(push, 1)
struct PackedReference {
  unsigned char bytes[3];
  PackedReference() {
    bytes[0] = 0;
    bytes[1] = 0;
    bytes[2] = 0;
  }
};
struct RecordPoint {
  float x, y, z;
  RecordPoint &operator=(const RecordPoint &p) {
    memcpy(this, &p, sizeof(*this));
    return *this;
  }
};
struct ShortRecord {
  unsigned short index;
  signed char x, y;
  int value;
};
struct WideRecord {
  unsigned short index;
  short x, y;
  int value;
};
struct TransformRecord {
  PackedReference reference;
  RecordPoint position, rotation;
};
struct AttachedRecord {
  TransformRecord transform;
  unsigned char flags;
  PackedReference parent;
};
struct GridRecord {
  TransformRecord transform;
  PackedReference grid;
  short x, y;
};
#pragma pack(pop)
extern unsigned FUN_140cff490(const PackedReference *);
struct DecodedCell {
  unsigned reference;
  int gridX, gridY, value;
};
struct DecodedRecord {
  unsigned reference, parent, grid;
  int x, y;
  RecordPoint position, rotation;
  unsigned char flags;
};

unsigned FUN_140ceadf0(const void *data, int type, void *destination) {

  const unsigned size = DAT_143789ac0[type].size;
  switch (type) {
  case 1: {
    DecodedCell *out = static_cast<DecodedCell *>(destination);
    ShortRecord r;
    memcpy(&r, data, size);
    out->gridX = r.x;
    out->gridY = r.y;
    out->value = r.value;
    ReferenceTable &refs = DAT_145a73360->table;
    out->reference = refs.FUN_140cdb310(r.index);
    break;
  }
  case 2: {
    DecodedCell *out = static_cast<DecodedCell *>(destination);
    WideRecord r;
    memcpy(&r, data, size);
    out->gridX = r.x;
    out->gridY = r.y;
    out->value = r.value;
    ReferenceTable &refs = DAT_145a73360->table;
    out->reference = refs.FUN_140cdb310(r.index);
    break;
  }
  case 3: {
    DecodedCell *out = static_cast<DecodedCell *>(destination);
    int value;
    memcpy(&value, data, size);
    out->gridX = 0;
    out->value = value;
    out->gridY = 0;
    out->reference = 0;
    break;
  }
  case 4: {
    DecodedRecord *out = static_cast<DecodedRecord *>(destination);
    TransformRecord r;
    memcpy(&r, data, size);
    out->reference = FUN_140cff490(&r.reference);
    out->parent = 0;
    out->grid = 0;
    out->x = 0;
    out->y = 0;
    out->position = r.position;
    out->rotation = r.rotation;
    out->flags = 0;
    break;
  }
  case 5: {
    DecodedRecord *out = static_cast<DecodedRecord *>(destination);
    AttachedRecord r;
    memcpy(&r, data, size);
    out->reference = FUN_140cff490(&r.transform.reference);
    out->parent = FUN_140cff490(&r.parent);
    out->grid = 0;
    out->x = 0;
    out->y = 0;
    out->position = r.transform.position;
    out->rotation = r.transform.rotation;
    out->flags = r.flags;
    break;
  }
  case 6: {
    DecodedRecord *out = static_cast<DecodedRecord *>(destination);
    GridRecord r;
    memcpy(&r, data, size);
    out->reference = FUN_140cff490(&r.transform.reference);
    out->parent = 0;
    out->grid = FUN_140cff490(&r.grid);
    out->x = r.x;
    out->y = r.y;
    out->position = r.transform.position;
    out->rotation = r.transform.rotation;
    out->flags = 0;
    break;
  }
  }
  return DAT_143789ac0[type].size;
}
}   // namespace f4m_140ceadf0
