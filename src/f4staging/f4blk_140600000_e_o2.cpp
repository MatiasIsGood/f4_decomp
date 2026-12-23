// src/f4staging/f4blk_140600000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <stddef.h>

// @f4 0x14060e010
namespace f4m_14060e010 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*);

void* FUN_14060e010(void* apArg1, int apArg2)
{
    FUN_141b41e60((char*)apArg1 + 0x18);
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
}   // namespace f4m_14060e010

// @f4 0x14060e070
namespace f4m_14060e070 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);
void FUN_141b427e0(void*);

void* FUN_14060e070(void* apArg1, int apArg2)
{
    FUN_141b41e60((char*)apArg1 + 8, apArg2);
    FUN_141b427e0(apArg1);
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
}   // namespace f4m_14060e070

// @f4 0x14060e0e0
namespace f4m_14060e0e0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1405fe110(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14060e0e0(void* object, uint32_t flags)
{
    FUN_1405fe110(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14060e0e0

// @f4 0x14060e140
namespace f4m_14060e140 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_14060e140(PointerArray* array, void* const& item) {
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
}   // namespace f4m_14060e140

// @f4 0x14060e1a0
namespace f4m_14060e1a0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_14060e1a0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_14060e1a0

// @f4 0x14060e200
namespace f4m_14060e200 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t FUN_14060e200(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_14060e200

// @f4 0x14060e260
namespace f4m_14060e260 {
// BSTArray<BGSKeyword *, BSScrapArrayAllocator>::Add  // src: PDB 1.10.155

extern const unsigned char DAT_142c49db8[];

class ScrapHeap;        // src: PDB 1.10.155
struct BGSKeyword;      // src: PDB 1.10.155

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct ScrapArrayAllocator {
    ScrapHeap* pScrapHeap;
    BGSKeyword** pBuffer;
    uint32_t uiAllocSize;
};

// BSTArray<BGSKeyword *, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct KeywordScrapArray {
    ScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor {
    const void* __vftable;
    ScrapArrayAllocator* pAllocator;
};

int FUN_141b10d80(BSTArrayBase* array, ScrapAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);

uint32_t FUN_14060e260(KeywordScrapArray* self, BGSKeyword** amValue)
{
    ScrapAllocatorFunctor functor;
    functor.__vftable = (const void*)DAT_142c49db8;
    functor.pAllocator = &self->allocator;
    uint32_t uiAllocSize = self->allocator.uiAllocSize;
    uint32_t result = FUN_141b10d80(&self->base, &functor, uiAllocSize, 8);
    BGSKeyword** dest = &self->allocator.pBuffer[result];
    if (dest != nullptr)
        *dest = *amValue;
    return result;
}
}   // namespace f4m_14060e260

// @f4 0x14060e2c0
namespace f4m_14060e2c0 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray_14060e2c0
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t FUN_14060e2c0(KeywordPointerArray_14060e2c0* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_14060e2c0

// @f4 0x14060e320
namespace f4m_14060e320 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_14060e320(PointerArray* array, void* const& item) {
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
}   // namespace f4m_14060e320

// @f4 0x14060e380
namespace f4m_14060e380 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_14060e380(PointerArray* array, void* const& item) {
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
}   // namespace f4m_14060e380

// @f4 0x14060e3e0
namespace f4m_14060e3e0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_14060e3e0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_14060e3e0

// @f4 0x14060e440
namespace f4m_14060e440 {
// addr: 0x14060e440
// src: PC_PDB_2019 0x14060e440
// src: reasoned from disassembly and shared BSTArray RTTI

struct M14060e440 { void* pMoveType; float s[7][4]; };
struct A14060e440 : public BSTArrayHeapAllocator { BSTArrayBase base; };

uint32_t FUN_14060e440(A14060e440* arr, M14060e440 const* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(arr);
    uint32_t index = arr->base.AddUninitialized(functor, arr->capacity, sizeof(M14060e440));
    if (index != 0xffffffff)
    {
        M14060e440* pEntry = (M14060e440*)arr->data + index;
        if (pEntry)
        {
            pEntry->pMoveType = aValue->pMoveType;
            float (*d)[4] = pEntry->s;
            for (int i = 0; i < 7; ++i)
                for (int j = 0; j < 4; ++j)
                    d[i][j] = aValue->s[i][j];
        }
    }
    return index;
}
}   // namespace f4m_14060e440

// @f4 0x14060e4f0
namespace f4m_14060e4f0 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;

extern uint32_t FUN_141b10d80(void* pArrayBase, void* pFunctor, uint32_t uiCapacity, uint32_t uiElemSize);
extern void FUN_141b42770(void* pDst, const void* pSrc);
extern void FUN_141b41d70(void* pDst, const void* pSrc);

struct BSTArrayAllocatorFunctor_Heap_14060e4f0 {
    void* m_o00;
    void* m_o08;
};

struct Elem_14060e4f0 {
    uint64_t m_o00;
    uint64_t m_o08;
    uint64_t m_o10;
    uint8_t m_o18;
    uint8_t m_o19[3];
    uint32_t m_o1c;
};

struct Array_14060e4f0 {
    Elem_14060e4f0* m_o00;
    uint32_t m_o08;
    uint32_t m_o0c;
    uint8_t m_o10[8];
};

uint32_t FUN_14060e4f0(Array_14060e4f0* pThis, const Elem_14060e4f0* pItem) {
    BSTArrayAllocatorFunctor_Heap_14060e4f0 functor;
    functor.m_o00 = &DAT_142c4a948;
    functor.m_o08 = pThis;
    uint32_t idx = FUN_141b10d80(pThis->m_o10, &functor, pThis->m_o08, 0x20);
    functor.m_o00 = &DAT_142c496c8;
    if (idx != (uint32_t)-1) {
        Elem_14060e4f0* pElem = &pThis->m_o00[(uint64_t)idx];
        if (pElem) {
            FUN_141b42770(&pElem->m_o00, &pItem->m_o00);
            FUN_141b41d70(&pElem->m_o08, &pItem->m_o08);
            pElem->m_o10 = pItem->m_o10;
            pElem->m_o18 = pItem->m_o18;
            pElem->m_o1c = pItem->m_o1c;
        }
    }
    return idx;
}
}   // namespace f4m_14060e4f0

// @f4 0x14060e5b0
namespace f4m_14060e5b0 {
struct Array_14060e5b0 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

struct Owner_14060e5b0
{
    char pad00[0x70];
    Array_14060e5b0 values;     // 0x70

    void FUN_14060e5b0(uint32_t value);
};

void Owner_14060e5b0::FUN_14060e5b0(uint32_t value)
{
    Array_14060e5b0* array = &values;
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(uint32_t));
    if (index != 0xffffffff)
    {
        uint32_t* item = (uint32_t*)array->data + index;
        if (item)
            *item = value;
    }
}
}   // namespace f4m_14060e5b0

// @f4 0x14060e610
namespace f4m_14060e610 {
struct BGSCharacterMorph_Group;  // BGSCharacterMorph::Group

// BSTArray<BGSCharacterMorph::Group*, BSTArrayHeapAllocator>
struct BGSCharacterMorph_GroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCharacterMorph_GroupPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterMorph_Group*));
}
}   // namespace f4m_14060e610

// @f4 0x14060e650
namespace f4m_14060e650 {
struct BGSColorForm;  // BGSColorForm

// BSTArray<BGSColorForm*, BSTArrayHeapAllocator>
struct BGSColorFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSColorFormPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSColorForm*));
}
}   // namespace f4m_14060e650

// @f4 0x14060e690
namespace f4m_14060e690 {
struct BGSTextureSet;  // BGSTextureSet

// BSTArray<BGSTextureSet*, BSTArrayHeapAllocator>
struct BGSTextureSetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSTextureSetPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSTextureSet*));
}
}   // namespace f4m_14060e690

// @f4 0x14060e6d0
namespace f4m_14060e6d0 {
struct BGSCharacterMorph_FacialBoneRegion;  // BGSCharacterMorph::FacialBoneRegion

// BSTArray<BGSCharacterMorph::FacialBoneRegion*, BSTArrayHeapAllocator>
struct BGSCharacterMorph_FacialBoneRegionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCharacterMorph_FacialBoneRegionPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterMorph_FacialBoneRegion*));
}
}   // namespace f4m_14060e6d0

// @f4 0x14060e710
namespace f4m_14060e710 {
struct TESNPC;  // TESNPC

// BSTArray<TESNPC*, BSTArrayHeapAllocator>
struct TESNPCPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESNPCPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESNPC*));
}
}   // namespace f4m_14060e710

// @f4 0x14060e750
namespace f4m_14060e750 {
struct EquipSlotData;  // EquipSlotData

// BSTArray<EquipSlotData, BSTArrayHeapAllocator>
struct EquipSlotDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t EquipSlotDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(EquipSlotData) */);
}
}   // namespace f4m_14060e750

// @f4 0x14060e790
namespace f4m_14060e790 {
struct TESRace_MOVEMENT_SPEED_OVERRIDE;  // TESRace::MOVEMENT_SPEED_OVERRIDE

// BSTArray<TESRace::MOVEMENT_SPEED_OVERRIDE, BSTArrayHeapAllocator>
struct TESRace_MOVEMENT_SPEED_OVERRIDEArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESRace_MOVEMENT_SPEED_OVERRIDEArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 120  /* sizeof(TESRace::MOVEMENT_SPEED_OVERRIDE) */);
}
}   // namespace f4m_14060e790

// @f4 0x14060e7d0
namespace f4m_14060e7d0 {
struct BGSCharacterMorph_Preset;  // BGSCharacterMorph::Preset

// BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator>
struct BGSCharacterMorph_PresetArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCharacterMorph_PresetArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BGSCharacterMorph::Preset) */);
}
}   // namespace f4m_14060e7d0

// @f4 0x14060e810
namespace f4m_14060e810 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14060e810(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14060e810

// @f4 0x14060e860
namespace f4m_14060e860 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14060e860(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14060e860

// @f4 0x14060e8b0
namespace f4m_14060e8b0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14060e8b0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14060e8b0

// @f4 0x14060e900
namespace f4m_14060e900 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14060e900(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14060e900

// @f4 0x14060e950
namespace f4m_14060e950 {
struct BGSCharacterMorph_Group;  // BGSCharacterMorph::Group

// BSTArray<BGSCharacterMorph::Group*, BSTArrayHeapAllocator>
struct BGSCharacterMorph_GroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSCharacterMorph_GroupPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14060e950

// @f4 0x14060e980
namespace f4m_14060e980 {
struct BGSColorForm;  // BGSColorForm

// BSTArray<BGSColorForm*, BSTArrayHeapAllocator>
struct BGSColorFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSColorFormPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14060e980

// @f4 0x14060e9b0
namespace f4m_14060e9b0 {
struct BGSTextureSet;  // BGSTextureSet

// BSTArray<BGSTextureSet*, BSTArrayHeapAllocator>
struct BGSTextureSetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSTextureSetPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14060e9b0

// @f4 0x14060e9e0
namespace f4m_14060e9e0 {
struct BGSCharacterMorph_FacialBoneRegion;  // BGSCharacterMorph::FacialBoneRegion

// BSTArray<BGSCharacterMorph::FacialBoneRegion*, BSTArrayHeapAllocator>
struct BGSCharacterMorph_FacialBoneRegionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSCharacterMorph_FacialBoneRegionPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14060e9e0

// @f4 0x14060ea10
namespace f4m_14060ea10 {
struct TESNPC;  // TESNPC

// BSTArray<TESNPC*, BSTArrayHeapAllocator>
struct TESNPCPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESNPCPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14060ea10

// @f4 0x14060ea40
namespace f4m_14060ea40 {
extern "C" void FUN_1416afed0(void* member);

struct _14060ea40_Elem {
    uint8_t pad00[0x4];
    uint8_t member[0x24];
    ~_14060ea40_Elem() { FUN_1416afed0(member); }
};

struct _ElementArray_14060ea40 : BSTArrayHeapAllocator, BSTArrayBase {
    static __forceinline void DestroyItems(_14060ea40_Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_14060ea40_Elem();
            ++p;
        }
    }

    void ClearElements_14060ea40(bool dealloc);
};

// Destroys all array elements via FUN_1416afed0 and optionally frees the buffer.
// src: reasoned name
void _ElementArray_14060ea40::ClearElements_14060ea40(bool dealloc) {
    if (data) {
        if (size) {
            DestroyItems((_14060ea40_Elem*)data, size);
        }
        if (dealloc) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14060ea40

// @f4 0x14060eab0
namespace f4m_14060eab0 {
extern "C" void FUN_141b41e60(void* member);

struct _14060eab0_Elem {
    uint8_t pad00[0x8];
    uint8_t member[0x8];
    ~_14060eab0_Elem() { FUN_141b41e60(member); }
};

struct _ElementArray_14060eab0 : BSTArrayHeapAllocator, BSTArrayBase {
    static __forceinline void DestroyItems(_14060eab0_Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_14060eab0_Elem();
            ++p;
        }
    }

    void ClearElements_14060eab0(bool dealloc);
};

// Destroys all array elements via FUN_141b41e60 and optionally frees the buffer.
// src: reasoned name
void _ElementArray_14060eab0::ClearElements_14060eab0(bool dealloc) {
    if (data) {
        if (size) {
            DestroyItems((_14060eab0_Elem*)data, size);
        }
        if (dealloc) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14060eab0

// @f4 0x14060eb20
namespace f4m_14060eb20 {
struct FixedString
{
    const char* text;
};

struct Entry
{
    uint64_t recordKey;
    void* record;
    uint64_t recordFlags;
    FixedString name;
    uint64_t recordState;
};

struct ScrapEntryArray
{
    void* heap;
    Entry* entries;
    uint32_t capacity;
    uint32_t countPadding;
    uint32_t count;

    void FUN_14060eb20(bool releaseStorage);
};

void FUN_141b41e60(FixedString* name);
void FUN_141b114b0(ScrapEntryArray* array);

void ScrapEntryArray::FUN_14060eb20(bool releaseStorage)
{
    Entry* entry = entries;
    if (entry)
    {
        const uint32_t entryCount = count;
        if (entryCount)
        {
            size_t remaining = entryCount;
            do
            {
                FUN_141b41e60(&entry->name);
                ++entry;
            } while (--remaining);
        }
        if (releaseStorage)
        {
            FUN_141b114b0(this);
        }
        count = 0;
    }
}
}   // namespace f4m_14060eb20

// @f4 0x14060eb90
namespace f4m_14060eb90 {
struct TESRace_MOVEMENT_SPEED_OVERRIDE;  // TESRace::MOVEMENT_SPEED_OVERRIDE

// BSTArray<TESRace::MOVEMENT_SPEED_OVERRIDE, BSTArrayHeapAllocator>
struct TESRace_MOVEMENT_SPEED_OVERRIDEArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESRace_MOVEMENT_SPEED_OVERRIDEArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14060eb90

// @f4 0x14060ebc0
namespace f4m_14060ebc0 {
void FUN_141b41e60(uint64_t);
void FUN_141b427e0(uint64_t);
void FUN_141b111f0(uint64_t);

void FUN_14060ebc0(int64_t *argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        FUN_141b41e60((uint64_t)(value1 + 8));
        FUN_141b427e0((uint64_t)(value1));
        value1 = value1 + 0x20;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      FUN_141b111f0((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_14060ebc0

// @f4 0x14060ec60
namespace f4m_14060ec60 {
extern "C" {
void __fastcall FUN_141b138c0(void* q, void* page);
void __fastcall FUN_141b114b0(void* alloc);
extern const char DAT_142c4bb83[];
void* __fastcall FUN_141b41e70(void* s, const char* rhs);
void __fastcall FUN_141b41e60(void* s);
}

struct FStrItem {
    const char* s;
    __forceinline ~FStrItem() { FUN_141b41e60(this); }
};
struct FStrPage {
    FStrItem items[32];
    FStrPage* next;
};
struct FStrArena {
    uint64_t unk00;
    FStrPage* head;
    FStrPage** tailNext;
    FStrPage* tail;
    FStrPage* freeList;
    FStrItem* headPtr;
    FStrItem* curItem;
    uint32_t count;
    void PopFrontPage(FStrPage* cur, FStrPage* next) {
        if (cur == tail) {
            headPtr = 0; curItem = 0; tailNext = &head; tail = 0;
        } else {
            curItem = next->items;
        }
        FUN_141b138c0(this, cur);
        head = next;
    }
    __forceinline void ClearAll() {
        while (count != 0) {
            curItem->~FStrItem();
            FStrPage* cur = head;
            ++curItem;
            if (curItem >= &cur->items[32]) {
                PopFrontPage(cur, cur->next);
            }
            --count;
        }
        while (head != 0) {
            PopFrontPage(head, head->next);
        }
        tail = 0; headPtr = 0; curItem = 0; tailNext = &head;
        while (freeList != 0) {
            FStrPage* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
};
struct LocalScrapArr {
    void* scrapHeap;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;
    uint32_t pad1c;
};
struct ArenaOwner {
    LocalScrapArr arr0;
    LocalScrapArr arr1;
    const char* label;
    FStrArena arena;
    // src: PC_PDB_2019 0x14060ec60
    void ResetOwner();
};
void ArenaOwner::ResetOwner() {
    if (arr0.data) {
        FUN_141b114b0(&arr0);
        arr0.size = 0;
    }
    if (arr1.data) {
        FUN_141b114b0(&arr1);
        arr1.size = 0;
    }
    FUN_141b41e70(&label, DAT_142c4bb83);
    arena.ClearAll();
}
}   // namespace f4m_14060ec60

// @f4 0x14060edf0
namespace f4m_14060edf0 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void FUN_141b41d70(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void FUN_14060edf0(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    FUN_141b41d70(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_14060edf0

// @f4 0x14060ee40
namespace f4m_14060ee40 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_14060ee40 {
    void* data;
};

struct Target_14060ee40 {
    BSFixedString_14060ee40 str;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_14060ee40(Target_14060ee40* self, uint64_t a2, const void* a3, const uint64_t* a4)
{
    if (self == nullptr) {
        return;
    }
    FUN_141b41d70(&self->str, a3);
    uint64_t v = *a4;
    self->unk10 = a2;
    self->unk08 = v;
}
}   // namespace f4m_14060ee40

// @f4 0x14060ee90
namespace f4m_14060ee90 {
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

class TESForm;

// TESRace: a form class (0x6D8 bytes).
class TESRace {
public:
    // TESRace::TESRace  // src: modding community (Buffout 4 PDB)
    TESForm* FUN_1405fde60();
};

// ConcreteFormFactory<TESRace, 17>: makes the forms of type 17.
class TESRaceFormFactory {
public:
    // ConcreteFormFactory::Create  // src: modding community (Buffout 4 PDB)
    TESForm* Create();
};

// Allocates and constructs a new TESRace.
TESForm* TESRaceFormFactory::Create()
{
    void* memory = GetMemoryManager().FUN_141b0efd0(0x6D8, 0, false);  // sizeof(TESRace)
    if (memory) {
        return static_cast<TESRace*>(memory)->FUN_1405fde60();
    }
    return nullptr;
}
}   // namespace f4m_14060ee90

// @f4 0x14060eee0
namespace f4m_14060eee0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14060eee0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14060eee0

// @f4 0x14060ef20
namespace f4m_14060ef20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14060ef20(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14060ef20

// @f4 0x14060ef60
namespace f4m_14060ef60 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14060ef60(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14060ef60

// @f4 0x14060efa0
namespace f4m_14060efa0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14060efa0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14060efa0
