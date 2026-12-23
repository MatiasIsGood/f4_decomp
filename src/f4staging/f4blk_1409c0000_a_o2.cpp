// src/f4staging/f4blk_1409c0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <new>

// @f4 0x1409ca050
namespace f4m_1409ca050 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_1409ca050(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1409ca050

// @f4 0x1409ca0b0
namespace f4m_1409ca0b0 {
// src: RTTI
class BGSPerk : public TESForm {
};

struct Reader;
bool FUN_140d06bc0(Reader* reader, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form id and resolves it to a BGSPerk; returns whether the read worked.
bool FUN_1409ca0b0(Reader* reader, BGSPerk** out)
{
    uint32_t formID = 0;
    bool result = FUN_140d06bc0(reader, &formID);
    *out = dynamic_cast<BGSPerk*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_1409ca0b0

// @f4 0x1409ca110
namespace f4m_1409ca110 {
class ListedItem;

// A BSTArray of item pointers on the engine heap.
struct ListedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::Remove, one instance of the template). Removes the first occurrence of the
// item, keeping the order of the rest; returns whether it was there.
bool FUN_1409ca110(ListedItemArray* array, ListedItem* const* item)
{
    uint32_t index = static_cast<uint32_t>(-1);
    uint32_t count = array->size;
    for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i) {
        if (static_cast<ListedItem**>(array->data)[i] == *item) {
            index = i;
        }
    }
    if (index != static_cast<uint32_t>(-1)) {
        if (count == 1) {
            if (array->data) {
                array->size = 0;
            }
        } else {
            array->MoveItems(array->data, index, index + 1, count - index - 1, sizeof(ListedItem*));
            --array->size;
        }
    }
    return index != static_cast<uint32_t>(-1);
}
}   // namespace f4m_1409ca110

// @f4 0x1409ca1b0
namespace f4m_1409ca1b0 {
// ArrayRemovePointer: removes the pointer element equal to *value. // src: reasoned name
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool ArrayRemovePointer(PointerArray* array, void** value)
{
    uint32_t const count = array->base.size;
    uint32_t* const sizePtr = &array->base.size;
    uint32_t found = 0xFFFFFFFFu;
    void** const valuePtr = value;
    uint32_t index = 0;

    if (count > 0) {
        uintptr_t offset = 0;
        for (; index < count && found == 0xFFFFFFFFu; ++index) {
            if (*(void**)((char*)array->allocator.data + offset) == *valuePtr)
                found = index;
            offset += sizeof(void*);
        }
    }

    if (found != 0xFFFFFFFFu) {
        if (count == 1) {
            if (array->allocator.data != nullptr)
                *sizePtr = 0;
        } else {
            array->base.MoveItems(array->allocator.data, found, found + 1, count - found - 1, 8);
            --*sizePtr;
        }
    }

    return found != 0xFFFFFFFFu;
}
}   // namespace f4m_1409ca1b0

// @f4 0x1409ca250
namespace f4m_1409ca250 {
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
PointerEntryArray* FUN_1409ca250(PointerEntryArray* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_1409ca250

// @f4 0x1409ca2b0
namespace f4m_1409ca2b0 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry_1409ca2b0
{
    void* value;
};

// BSTArray<PointerEntry_1409ca2b0, BSTArrayHeapAllocator>
struct PointerEntryArray_1409ca2b0 : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);
bool FUN_141b10d50(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray_1409ca2b0* FUN_1409ca2b0(PointerEntryArray_1409ca2b0* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry_1409ca2b0));
    return array;
}
}   // namespace f4m_1409ca2b0

// @f4 0x1409ca310
namespace f4m_1409ca310 {
extern void FUN_141b10d00(BSTArrayBase*);
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern bool FUN_141b10d50(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries_1409ca310(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    FUN_141b10fd0(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    FUN_141b10d00(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    FUN_141b10d50(entries, &callback, count, 0x10);
    return fields;
}
}   // namespace f4m_1409ca310

// @f4 0x1409ca460
namespace f4m_1409ca460 {
struct PerkRankData;  // PerkRankData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<PerkRankData*, BSTArrayHeapAllocator>
struct PerkRankDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1409ca460();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void PerkRankDataPtrArray::FUN_1409ca460()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1409ca460

// @f4 0x1409ca4a0
namespace f4m_1409ca4a0 {
struct BGSPerk;  // BGSPerk
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSPerk*, BSTArrayHeapAllocator>
struct BGSPerkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1409ca4a0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSPerkPtrArray::FUN_1409ca4a0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1409ca4a0

// @f4 0x1409ca4e0
namespace f4m_1409ca4e0 {
struct ReferenceCountedPerk;  // ReferenceCountedPerk
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<ReferenceCountedPerk, BSTArrayHeapAllocator>
struct ReferenceCountedPerkArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1409ca4e0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void ReferenceCountedPerkArray::FUN_1409ca4e0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1409ca4e0

// @f4 0x1409ca680
namespace f4m_1409ca680 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_1409ca680(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1409ca680

// @f4 0x1409ca700
namespace f4m_1409ca700 {
// Memory manager singleton: its buffer and the initialisation fence.  src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// MemoryManager::UpdateInitState  // src: PDB 1.10.155
void FUN_141b0f450(unsigned char* apInitialized, unsigned int* apInitFence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
void FUN_141b0f2e0(void* apMemoryManager, void* apBlock, bool abAligned);
// BSTArrayBase::~BSTArrayBase  // src: PDB 1.10.155
void FUN_141b10fc0(BSTArrayBase* apBase);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: PDB 1.10.155
void FUN_141b11250(BSTArrayHeapAllocator* apAllocator);

// BSTArray<BGSPerk *, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct BSTArray_BGSPerk
{
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// BSTArray<BGSPerk *,BSTArrayHeapAllocator>::`scalar deleting destructor'  // src: PDB 1.10.155
BSTArray_BGSPerk* FUN_1409ca700(BSTArray_BGSPerk* this_, int aDestroy)
{
    if (this_->allocator.data != nullptr)
    {
        this_->allocator.Deallocate();
        this_->base.size = 0;
    }
    FUN_141b10fc0(&this_->base);
    FUN_141b11250(&this_->allocator);
    if ((aDestroy & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, this_, false);
    }
    return this_;
}
}   // namespace f4m_1409ca700

// @f4 0x1409ca780
namespace f4m_1409ca780 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_1409ca780(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1409ca780

// @f4 0x1409ca800
namespace f4m_1409ca800 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1409ca800(PointerArray* array, void* const& item) {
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
}   // namespace f4m_1409ca800

// @f4 0x1409ca860
namespace f4m_1409ca860 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1409ca860(PointerArray* array, void* const& item) {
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
}   // namespace f4m_1409ca860

// @f4 0x1409ca8c0
namespace f4m_1409ca8c0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_1409ca8c0(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_1409ca8c0

// @f4 0x1409ca900
namespace f4m_1409ca900 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_1409ca900(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_1409ca900

// @f4 0x1409ca940
namespace f4m_1409ca940 {
// A BSTArray of 0x10-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray10 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_1409ca940(HeapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace f4m_1409ca940

// @f4 0x1409ca980
namespace f4m_1409ca980 {
struct PerkRankData;  // PerkRankData

// BSTArray<PerkRankData*, BSTArrayHeapAllocator>
struct PerkRankDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void PerkRankDataPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1409ca980

// @f4 0x1409ca9b0
namespace f4m_1409ca9b0 {
struct BGSPerk;  // BGSPerk

// BSTArray<BGSPerk*, BSTArrayHeapAllocator>
struct BGSPerkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSPerkPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1409ca9b0

// @f4 0x1409ca9e0
namespace f4m_1409ca9e0 {
struct ReferenceCountedPerk;  // ReferenceCountedPerk

// BSTArray<ReferenceCountedPerk, BSTArrayHeapAllocator>
struct ReferenceCountedPerkArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ReferenceCountedPerkArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1409ca9e0

// @f4 0x1409caa90
namespace f4m_1409caa90 {
// A BSTArray on the engine heap, seen as its allocator and base parts.
struct HeapArrayParts {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T>::reserve, one instance of the template). Makes room for count items of 0x8 bytes
// through a temporary heap-allocator functor.
void FUN_1409caa90(HeapArrayParts* array, uint32_t count)
{
    FUN_141b10d50(&array->base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), count, 0x8);
}
}   // namespace f4m_1409caa90

// @f4 0x1409caad0
namespace f4m_1409caad0 {
// A BSTArray on the engine heap, seen as its allocator and base parts.
struct HeapArrayParts {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T>::reserve, one instance of the template). Makes room for count items of 0x8 bytes
// through a temporary heap-allocator functor.
void FUN_1409caad0(HeapArrayParts* array, uint32_t count)
{
    FUN_141b10d50(&array->base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), count, 0x8);
}
}   // namespace f4m_1409caad0

// @f4 0x1409cab10
namespace f4m_1409cab10 {
// A BSTArray on the engine heap, seen as its allocator and base parts.
struct HeapArrayParts {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T>::reserve, one instance of the template). Makes room for count items of 0x10 bytes
// through a temporary heap-allocator functor.
void FUN_1409cab10(HeapArrayParts* array, uint32_t count)
{
    FUN_141b10d50(&array->base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), count, 0x10);
}
}   // namespace f4m_1409cab10

// @f4 0x1409cab50
namespace f4m_1409cab50 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_1409cab50(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_1409cab50

// @f4 0x1409cab80
namespace f4m_1409cab80 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_1409cab80(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_1409cab80

// @f4 0x1409cabb0
namespace f4m_1409cabb0 {
// A BSTArray of 0x10-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray10 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::MoveItems, one instance of the template). Moves count 0x10-byte items from
// srcIndex to destIndex inside the block.
void FUN_1409cabb0(HeapArray10* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, 0x10);
}
}   // namespace f4m_1409cabb0

// @f4 0x1409cac60
namespace f4m_1409cac60 {
void FUN_1409cac60(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_1409cac60

// @f4 0x1409cacc0
namespace f4m_1409cacc0 {
void FUN_1409cacc0(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_1409cacc0

// @f4 0x1409cad20
namespace f4m_1409cad20 {
void FUN_1409cad20(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 16);
    array->elements.size -= count;
}
}   // namespace f4m_1409cad20

// @f4 0x1409cad80
namespace f4m_1409cad80 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_1409cad80 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_1409cad80(PointerArray_1409cad80* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_1409cad80

// @f4 0x1409cae10
namespace f4m_1409cae10 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_1409cae10 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_1409cae10(PointerArray_1409cae10* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_1409cae10

// @f4 0x1409caea0
namespace f4m_1409caea0 {
class BGSPerk;

// The element type named by the PDB declaration of SetSize (a struct). Its layout is inferred, not a
// PDB fact: 16 bytes, a perk pointer then a 32-bit reference count, both zeroed by the default
// constructor; the field names and the count's type are guesses.
struct ReferenceCountedPerk {
	ReferenceCountedPerk() : pPerk(NULL), uiRefCount(0) {}

	BGSPerk* pPerk;
	uint32_t uiRefCount;
};

// The heap allocator's grow functions (BSTArrayHeapAllocator::Allocate and ::Reallocate); the shared
// header does not declare them yet, so they are called as free functions taking the allocator.
bool FUN_141b10ff0(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
	uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x1409caea0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	bool SetSize(uint32_t aiNewSize);

private:
	// Default-constructs aiCount elements in place, starting at aiStartIndex.
	void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
	{
		T* pItem = static_cast<T*>(this->data) + aiStartIndex;
		for (uint32_t i = 0; i < aiCount; ++i, ++pItem) {
			new (pItem) T();
		}
	}

	// Runs the destructor of aiCount elements, starting at aiStartIndex.
	void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
	{
		T* pItem = static_cast<T*>(this->data) + aiStartIndex;
		for (uint32_t i = 0; i < aiCount; ++i, ++pItem) {
			pItem->~T();
		}
	}
};

typedef BSTArray<ReferenceCountedPerk, BSTArrayHeapAllocator> ReferenceCountedPerkArray;

// Resizes the array to aiNewSize elements: growing allocates or reallocates the block and
// default-constructs the new elements, shrinking destroys the extra ones. Returns false
// only when the block could not grow.
// src: PC_PDB_2019 0x1409caea0
template <>
bool ReferenceCountedPerkArray::SetSize(uint32_t aiNewSize)
{
	bool bResult = true;
	if (aiNewSize == 0) {
		if (data) {
			DestructItems(0, size);
			size = 0;
		}
	} else if (aiNewSize == size) {
		bResult = true;
	} else if (aiNewSize > capacity) {
		if (capacity == 0) {
			bResult = FUN_141b10ff0(this, aiNewSize, sizeof(ReferenceCountedPerk));
		} else {
			bResult = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(ReferenceCountedPerk));
		}
		if (bResult) {
			ConstructDefaultItems(size, aiNewSize - size);
		}
	} else if (aiNewSize < size) {
		DestructItems(aiNewSize, size - aiNewSize);
	} else {
		ConstructDefaultItems(size, aiNewSize - size);
	}
	if (bResult) {
		size = aiNewSize;
	}
	return bResult;
}
}   // namespace f4m_1409caea0
