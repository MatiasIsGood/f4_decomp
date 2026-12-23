// src/f4staging/f4blk_1400d0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include "BSScrapArray.h"

// @f4 0x1400d8060
namespace f4m_1400d8060 {
// The same machine code as BSTArray<BSTTuple<uint,uint>,BSTArrayHeapAllocator>::Add(BSTTuple<uint,uint>&) (0x1403890f0); the declarations below are named after that copy's types.

// BSTTuple<uint,uint>
struct BSTTupleUintUint {
    BSTTupleUintUint(const BSTTupleUintUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<uint,uint>, BSTArrayHeapAllocator>
struct BSTTupleUintUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1400d8060(const BSTTupleUintUint& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleUintUintArray::FUN_1400d8060(const BSTTupleUintUint& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleUintUint));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleUintUint*>(data)[index]) BSTTupleUintUint(item);
    }
    return index;
}
}   // namespace f4m_1400d8060

// @f4 0x1400d80d0
namespace f4m_1400d80d0 {
// One element of the array: two words.  src: reasoned name
struct PairEntry
{
    void* first;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_1400d80d0(PairEntryArray* array, const PairEntry& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry*>(array->data) + index) PairEntry(value);
    return index;
}
}   // namespace f4m_1400d80d0

// @f4 0x1400d8140
namespace f4m_1400d8140 {
// FUN_1400d8140: makes room for one more element at the end of a heap array of 24-byte elements and returns its
// index (-1 when the array cannot grow). The array uses include/ BSTArray.h; the element is a private stand-in.

struct Element
{
    uint8_t unknown00[0x18];
};

template <class T>
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t FUN_1400d8140();

    // Adds room for elements through this array's own allocator.
    uint32_t AddUninitialized(uint32_t capacity, uint32_t itemSize)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, capacity, itemSize);
    }
};

template <class T>
uint32_t HeapArray<T>::FUN_1400d8140()
{
    return AddUninitialized(capacity, sizeof(T));
}

template uint32_t HeapArray<Element>::FUN_1400d8140();
}   // namespace f4m_1400d8140

// @f4 0x1400d8180
namespace f4m_1400d8180 {
extern const void* DAT_142c543e0;
extern const void* DAT_142c496c8;

extern uint32_t FUN_141b10d80(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void FUN_140031370(void* a1, const void* a2);

struct Functor_1400d8180 {
    const void* vftable;
    void* allocator;
};

uint32_t FUN_1400d8180(void* a1, const void* a2) {
    Functor_1400d8180 functor;
    functor.vftable = &DAT_142c543e0;
    functor.allocator = a1;
    uint32_t cap = *reinterpret_cast<uint32_t*>(a1) & 0x7FFFFFFF;
    uint32_t idx = FUN_141b10d80(static_cast<char*>(a1) + 0x78, &functor, cap, 0x70);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        char* base = (*reinterpret_cast<uint32_t*>(a1) & 0x80000000) ? (static_cast<char*>(a1) + 8) : *reinterpret_cast<char**>(static_cast<char*>(a1) + 8);
        char* elem = base + static_cast<uint64_t>(idx) * 0x70;
        if (elem) {
            FUN_140031370(elem, a2);
        }
    }
    return idx;
}
}   // namespace f4m_1400d8180

// @f4 0x1400d8210
namespace f4m_1400d8210 {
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

typedef BSTSmallArrayHeapAllocator<8> SmallPointerStorage_1400d8210;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_1400d8210> SmallPointerAllocator_1400d8210;

// An array of up to 1 pointers held inline, growing to a heap block as needed.
class SmallPointerArray_1400d8210 : public SmallPointerStorage_1400d8210
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_1400d8210(SmallPointerArray_1400d8210* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_1400d8210 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_1400d8210

// @f4 0x1400d8290
namespace f4m_1400d8290 {
class Array_1400d8290 : public BSTArrayHeapAllocator
{
public:
    uint32_t FUN_1400d8290(const uint32_t* item);

    BSTArrayBase base;
};

uint32_t Array_1400d8290::FUN_1400d8290(const uint32_t* item)
{
    uint32_t cap = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, cap, sizeof(uint32_t));
    new ((uint32_t*)data + index) uint32_t(*item);
    return index;
}
}   // namespace f4m_1400d8290

// @f4 0x1400d82f0
namespace f4m_1400d82f0 {
struct UInt32Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t PushBack(const uint32_t& item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
		if (index != 0xFFFFFFFF)
			new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
		return index;
	}
};

// Appends one value to the array, growing it through the heap allocator when needed; returns the new index.
uint32_t FUN_1400d82f0(UInt32Array* array, const uint32_t* value)
{
	return array->PushBack(*value);
}
}   // namespace f4m_1400d82f0

// @f4 0x1400d8350
namespace f4m_1400d8350 {
class ScrapHeap;

// BSTArray<bool, BSScrapArrayAllocator>
struct BoolArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const bool& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BoolArrayScrap::Add(const bool& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(bool));
    if (index != (uint32_t)-1) {
        new (&static_cast<bool*>(data)[index]) bool(item);
    }
    return index;
}
}   // namespace f4m_1400d8350

// @f4 0x1400d83b0
namespace f4m_1400d83b0 {
// BSTArray<float, BSTArrayHeapAllocator>
struct FloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FloatArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(float) */);
}
}   // namespace f4m_1400d83b0

// @f4 0x1400d83f0
namespace f4m_1400d83f0 {
struct BSMagicShaderParticles;  // BSMagicShaderParticles

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<BSMagicShaderParticles*, BSTSmallArrayHeapAllocator<40>>
struct BSMagicShaderParticlesPtrArraySmall40 : BSTSmallArrayHeapAllocator<40>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSMagicShaderParticlesPtrArraySmall40::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<40>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSMagicShaderParticles*));
}
}   // namespace f4m_1400d83f0

// @f4 0x1400d8430
namespace f4m_1400d8430 {
struct DismemberedLimb;  // DismemberedLimb

// BSTArray<DismemberedLimb*, BSTArrayHeapAllocator>
struct DismemberedLimbPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t DismemberedLimbPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(DismemberedLimb*));
}
}   // namespace f4m_1400d8430

// @f4 0x1400d8470
namespace f4m_1400d8470 {
struct BhkNPCollisionObject;  // bhkNPCollisionObject
class ScrapHeap;

// BSTArray<bhkNPCollisionObject*, BSScrapArrayAllocator>
struct BhkNPCollisionObjectPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BhkNPCollisionObjectPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_1400d8470

// @f4 0x1400d84b0
namespace f4m_1400d84b0 {
struct IKeywordFormBase;  // IKeywordFormBase
class ScrapHeap;

// BSTArray<IKeywordFormBase*, BSScrapArrayAllocator>
struct IKeywordFormBasePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IKeywordFormBasePtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(IKeywordFormBase*));
}
}   // namespace f4m_1400d84b0

// @f4 0x1400d84f0
namespace f4m_1400d84f0 {
struct BSTTupleBGSKeywordBool;  // BSTTuple<BGSKeyword*,bool>

// BSTArray<BSTTuple<BGSKeyword*,bool>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordBoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBGSKeywordBoolArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BGSKeyword*,bool>) */);
}
}   // namespace f4m_1400d84f0

// @f4 0x1400d8530
namespace f4m_1400d8530 {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Uint;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>, BSTArrayHeapAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>) */);
}
}   // namespace f4m_1400d8530

// @f4 0x1400d8570
namespace f4m_1400d8570 {
struct BSTTupleBSFixedStringTESForm;  // BSTTuple<BSFixedString,TESForm*>

// BSTArray<BSTTuple<BSFixedString,TESForm*>, BSTArrayHeapAllocator>
struct BSTTupleBSFixedStringTESFormArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSFixedStringTESFormArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BSFixedString,TESForm*>) */);
}
}   // namespace f4m_1400d8570

// @f4 0x1400d85b0
namespace f4m_1400d85b0 {
struct BSTTupleBSFixedStringBSFixedString;  // BSTTuple<BSFixedString,BSFixedString>

// BSTArray<BSTTuple<BSFixedString,BSFixedString>, BSTArrayHeapAllocator>
struct BSTTupleBSFixedStringBSFixedStringArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSFixedStringBSFixedStringArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BSFixedString,BSFixedString>) */);
}
}   // namespace f4m_1400d85b0

// @f4 0x1400d85f0
namespace f4m_1400d85f0 {
struct BreakableFXManager_ActiveFX;  // BreakableFXManager::ActiveFX

// BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>
struct BreakableFXManager_ActiveFXArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BreakableFXManager_ActiveFXArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(BreakableFXManager::ActiveFX) */);
}
}   // namespace f4m_1400d85f0

// @f4 0x1400d8630
namespace f4m_1400d8630 {
struct FACTION_RANK;  // FACTION_RANK

// BSTArray<FACTION_RANK, BSTArrayHeapAllocator>
struct FACTION_RANKArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FACTION_RANKArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(FACTION_RANK) */);
}
}   // namespace f4m_1400d8630

// @f4 0x1400d8670
namespace f4m_1400d8670 {
struct ExtraGuardedRefData_GuardInfo;  // ExtraGuardedRefData::GuardInfo

// BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator>
struct ExtraGuardedRefData_GuardInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ExtraGuardedRefData_GuardInfoArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(ExtraGuardedRefData::GuardInfo) */);
}
}   // namespace f4m_1400d8670

// @f4 0x1400d86b0
namespace f4m_1400d86b0 {
struct ExtraLinkedRef_LinkedRef;  // ExtraLinkedRef::LinkedRef

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>>
struct ExtraLinkedRef_LinkedRefArraySmall16 : BSTSmallArrayHeapAllocator<16>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ExtraLinkedRef_LinkedRefArraySmall16::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(ExtraLinkedRef::LinkedRef) */);
}
}   // namespace f4m_1400d86b0

// @f4 0x1400d86f0
namespace f4m_1400d86f0 {
struct MarkerUsedData;  // MarkerUsedData

// BSTArray<MarkerUsedData, BSTArrayHeapAllocator>
struct MarkerUsedDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t MarkerUsedDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(MarkerUsedData) */);
}
}   // namespace f4m_1400d86f0

// @f4 0x1400d8730
namespace f4m_1400d8730 {
struct SubGraphData;  // SubGraphData

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112>>
struct SubGraphDataArraySmall112 : BSTSmallArrayHeapAllocator<112>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t SubGraphDataArraySmall112::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 112  /* sizeof(SubGraphData) */);
}
}   // namespace f4m_1400d8730

// @f4 0x1400d8770
namespace f4m_1400d8770 {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
	uint32_t capacity;
	char pad04[4];
	char local[N];
};

struct SmallArray
{
	BSTSmallArrayHeapAllocator<8> kAlloc;
	BSTArrayBase kBase;
};

uint32_t FUN_1400d8770(SmallArray* apThis)
{
	BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > kFunctor(&apThis->kAlloc);
	return apThis->kBase.AddUninitialized(kFunctor, apThis->kAlloc.capacity & 0x7fffffff, 8);
}
}   // namespace f4m_1400d8770

// @f4 0x1400d87b0
namespace f4m_1400d87b0 {
struct BSStaticStringT260;  // BSStaticStringT<260>
class ScrapHeap;

// BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>
struct BSStaticStringT260ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSStaticStringT260ArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 280  /* sizeof(BSStaticStringT<260>) */);
}
}   // namespace f4m_1400d87b0

// @f4 0x1400d87f0
namespace f4m_1400d87f0 {
struct AITimeStamp;  // AITimeStamp

// BSTArray<AITimeStamp, BSTArrayHeapAllocator>
struct AITimeStampArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t AITimeStampArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(AITimeStamp) */);
}
}   // namespace f4m_1400d87f0

// @f4 0x1400d8830
namespace f4m_1400d8830 {
class ScrapHeap;

// BSTArray<bool, BSScrapArrayAllocator>
struct BoolArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BoolArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 1  /* sizeof(bool) */);
}
}   // namespace f4m_1400d8830

// @f4 0x1400d8870
namespace f4m_1400d8870 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_1400d8870(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 40); }
}   // namespace f4m_1400d8870

// @f4 0x1400d8880
namespace f4m_1400d8880 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_1400d8880(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 112); }
}   // namespace f4m_1400d8880

// @f4 0x1400d8890
namespace f4m_1400d8890 {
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

// BSTScatterTableEntry<BGSMaterialType*, BSTSmallArray<BSMagicShaderParticles*,5>*>: one slot of the hash table.
struct BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry {
    void* key;
    void* value;
    BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType*, BSTSmallArray<BSMagicShaderParticles*,5>*>>
struct BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5EntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1400d8890(uint32_t count);
};

// Allocates the entry block for count entries.
void* BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5EntryAllocator::FUN_1400d8890(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry), 0, false);
}
}   // namespace f4m_1400d8890

// @f4 0x1400d88e0
namespace f4m_1400d88e0 {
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

// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>>>
struct BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1400d88e0(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntryAllocator::FUN_1400d88e0(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry), 0, false);
}
}   // namespace f4m_1400d88e0

// @f4 0x1400d8a00
namespace f4m_1400d8a00 {
// Two-pointer value handed back by the cursor walk below.
struct PointerPair {
    void* first;
    void* second;

    PointerPair() {}
    PointerPair(const PointerPair& other)
    {
        first = other.first;
        second = other.second;
    }
};

// Cursor storage: seven pointer slots, of which the walk reads the four at
// 0x08, 0x18, 0x28 and 0x30.
struct UnkCursor {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
};

// The two markers are equal, so the walk stays on the current block: report
// the block's position, or the link stored at the end of the block when the
// position has reached it.
static PointerPair AtEnd(UnkCursor* cursor)
{
    PointerPair pair;
    void* position = cursor->unk28;

    if (cursor->unk18) {
        char* blockEnd = (char*)cursor->unk18 + 0xe00;
        if (position >= (void*)blockEnd) {
            void* link = *(void**)blockEnd;
            if (link)
                position = link;
        }
    }
    pair.first = position;
    pair.second = 0;
    return pair;
}

// The two markers differ, so the walk reports the element marker together
// with the pointer the cursor holds at 0x08; a null element yields a null
// position.
static PointerPair AtElement(UnkCursor* cursor)
{
    PointerPair pair;
    void* element = cursor->unk08;

    pair.second = element;
    pair.first = element ? cursor->unk30 : 0;
    return pair;
}

// Writes the current cursor position to out and returns out.
PointerPair* FUN_1400d8a00(UnkCursor* cursor, PointerPair* out)
{
    *out = (cursor->unk30 == cursor->unk28) ? AtEnd(cursor) : AtElement(cursor);
    return out;
}
}   // namespace f4m_1400d8a00

// @f4 0x1400d8a70
namespace f4m_1400d8a70 {
struct Chunk_1400d8a70
{
    char items[0x100];
    char* next;                 // 0x100
};

struct Iterator_1400d8a70
{
    char* current;              // 0x00
    void* owner;                // 0x08

    Iterator_1400d8a70(char* current, void* owner) : current(current), owner(owner) {}
    Iterator_1400d8a70(const Iterator_1400d8a70& other) : current(other.current), owner(other.owner) {}
};

struct ChunkList_1400d8a70
{
    char pad00[0x8];
    void* owner;                // 0x08
    char pad10[0x8];
    Chunk_1400d8a70* chunk;     // 0x18
    char pad20[0x8];
    char* first;                // 0x28
    char* last;                 // 0x30

    Iterator_1400d8a70 FUN_1400d8a70();
};

static inline char* Advance_1400d8a70(Chunk_1400d8a70* chunk, char* position)
{
    if (chunk && position >= (char*)&chunk->next)
    {
        char* next = chunk->next;
        if (next)
            position = next;
    }
    return position;
}

// Returns the list's starting iterator.
Iterator_1400d8a70 ChunkList_1400d8a70::FUN_1400d8a70()
{
    return last == first ? Iterator_1400d8a70(Advance_1400d8a70(chunk, first), 0) : Iterator_1400d8a70(owner ? last : 0, owner);
}
}   // namespace f4m_1400d8a70

// @f4 0x1400d8b70
namespace f4m_1400d8b70 {
// FUN_1400d8b70: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1400d8b70 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
};

struct SmallArray_1400d8b70 {
    void FUN_1400d8b70(bool a_freeMemory);

    SmallArrayAllocator_1400d8b70 allocator;  // 00
    BSTArrayBase              base;       // 30
};

void SmallArray_1400d8b70::FUN_1400d8b70(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_1400d8b70

// @f4 0x1400d8bb0
namespace f4m_1400d8bb0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1400d8bb0(bool enable);
};

void NiCamera::FUN_1400d8bb0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1400d8bb0

// @f4 0x1400d8be0
namespace f4m_1400d8be0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1400d8be0(bool enable);
};

void NiCamera::FUN_1400d8be0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1400d8be0

// @f4 0x1400d8c10
namespace f4m_1400d8c10 {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Uint;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>, BSTArrayHeapAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400d8c10

// @f4 0x1400d8c40
namespace f4m_1400d8c40 {
struct BreakableFXManager_ActiveFX;  // BreakableFXManager::ActiveFX

// BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>
struct BreakableFXManager_ActiveFXArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BreakableFXManager_ActiveFXArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400d8c40

// @f4 0x1400d8c70
namespace f4m_1400d8c70 {
struct BGSRefAliasInstanceData;  // BGSRefAliasInstanceData

// BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>
struct BGSRefAliasInstanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSRefAliasInstanceDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400d8c70

// @f4 0x1400d8ca0
namespace f4m_1400d8ca0 {
// FUN_1400d8ca0: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1400d8ca0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

struct SmallArray_1400d8ca0 {
    void FUN_1400d8ca0(bool a_freeMemory);

    SmallArrayAllocator_1400d8ca0 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_1400d8ca0::FUN_1400d8ca0(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_1400d8ca0

// @f4 0x1400d8ce0
namespace f4m_1400d8ce0 {
struct MarkerUsedData;  // MarkerUsedData

// BSTArray<MarkerUsedData, BSTArrayHeapAllocator>
struct MarkerUsedDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void MarkerUsedDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400d8ce0

// @f4 0x1400d8d10
namespace f4m_1400d8d10 {
// FUN_1400d8d10: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1400d8d10 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

struct SmallArray_1400d8d10 {
    void FUN_1400d8d10(bool a_freeMemory);

    SmallArrayAllocator_1400d8d10 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_1400d8d10::FUN_1400d8d10(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_1400d8d10

// @f4 0x1400d8d50
namespace f4m_1400d8d50 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1400d8d50(bool enable);
};

void NiCamera::FUN_1400d8d50(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1400d8d50

// @f4 0x1400d8d80
namespace f4m_1400d8d80 {
// addr: 0x1400d8d80
// src: reasoned

extern void FUN_141b114b0(void*);

struct Element_1400d8d80 {
    char pad[0x108];
    void* ptr;
    char pad110[8];

    ~Element_1400d8d80() {
        if (ptr)
            ptr = 0;
    }
};

struct BSScrapArrayAllocator_1400d8d80 {
    void* heap;
    void* data;
    uint32_t capacity;
};

struct ScrapArray_1400d8d80 : BSScrapArrayAllocator_1400d8d80 {
    BSTArrayBase base;
};

void FUN_1400d8d80(ScrapArray_1400d8d80* array, bool deallocate) {
    if (array->data) {
        Element_1400d8d80* e = (Element_1400d8d80*)array->data;
        uint32_t n = array->base.size;
        for (uint32_t i = 0; i < n; ++i) {
            e[i].~Element_1400d8d80();
        }
        if (deallocate)
            FUN_141b114b0(array);
        array->base.size = 0;
    }
}
}   // namespace f4m_1400d8d80

// @f4 0x1400d8de0
namespace f4m_1400d8de0 {
// BSTSmallArrayHeapAllocatorCore::<unnamed_type_Buffer>  // src: PDB 1.10.155
union SmallArrayBuffer
{
    unsigned char internal[8];
    void* pExternal;
};

// BSTSmallArrayHeapAllocatorCore  // src: PDB 1.10.155
struct SmallArrayCore
{
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    SmallArrayBuffer Buffer;
};

// BSTSmallArray<SubgraphHandle,2> element layout.  // src: PDB 1.10.155
struct SmallSubgraphArray
{
    SmallArrayCore Core;
    unsigned char pad[8];
    unsigned int size;
    unsigned char pad2[4];
};

// BSTArray<BSTSmallArray<SubgraphHandle,2>,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct SubgraphArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// BSTSmallArrayHeapAllocatorCore::Deallocate  // src: PDB 1.10.155
extern "C" void FUN_141b11be0(void* self);
// BSTArrayBase::~BSTArrayBase  // src: PDB 1.10.155
extern "C" void FUN_141b10fc0(void* self);
// BSTArrayHeapAllocator::Deallocate  // src: PDB 1.10.155
extern "C" void FUN_141b111f0(void* self);

// BSTArray<BSTSmallArray<SubgraphHandle,2>,BSTArrayHeapAllocator>::Clear  // src: PDB 1.10.155
void FUN_1400d8de0(SubgraphArray* self, bool abFreeMemory)
{
    char* pBuffer = (char*)self->data;
    if (pBuffer != nullptr)
    {
        unsigned int iSize = self->size;
        if (iSize != 0)
        {
            unsigned __int64 i = iSize;
            do
            {
                SmallSubgraphArray* elem = (SmallSubgraphArray*)pBuffer;
                void* pData;
                if (elem->Core.uiUsingInternalBuffer != 0)
                    pData = &elem->Core.Buffer;
                else
                    pData = elem->Core.Buffer.pExternal;
                if (pData != nullptr)
                {
                    FUN_141b11be0(pBuffer);
                    *(unsigned int*)(pBuffer + 0x18) = 0;
                }
                FUN_141b10fc0(pBuffer + 0x18);
                pBuffer += 0x20;
            } while (--i != 0);
        }
        if (abFreeMemory)
            FUN_141b111f0(self);
        self->size = 0;
    }
}
}   // namespace f4m_1400d8de0

// @f4 0x1400d8e80
namespace f4m_1400d8e80 {
struct NiPoint3;  // NiPoint3

// BSTArray<NiPoint3, BSTArrayHeapAllocator>
struct NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiPoint3Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400d8e80

// @f4 0x1400d8eb0
namespace f4m_1400d8eb0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1400d8eb0(bool enable);
};

void NiCamera::FUN_1400d8eb0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1400d8eb0

// @f4 0x1400d8f00
namespace f4m_1400d8f00 {
struct BSFixedString {
    const char* data;
    ~BSFixedString();
};
struct QueueElem_1400d8f00 {
    BSFixedString name;
    uint64_t payload[2];
};

struct QueuePage_1400d8f00 {
    QueueElem_1400d8f00 items[32];
    QueuePage_1400d8f00* next;
};

struct PagedQueue_1400d8f00 {
    QueuePage_1400d8f00* headPage;
    QueuePage_1400d8f00** tailNextPtr;
    QueuePage_1400d8f00* tailPage;
    QueuePage_1400d8f00* freePages;
    QueueElem_1400d8f00* writePtr;
    QueueElem_1400d8f00* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_1400d8f00* queue, QueuePage_1400d8f00* page);

inline void PagedQueue_1400d8f00::ReleaseHeadPage(bool freeMem) {
    QueuePage_1400d8f00* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        FUN_141b137e0(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear BSFixedString-keyed paged queue entries and optionally release page pool)
void ClearPagedQueue_1400d8f00(PagedQueue_1400d8f00* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_1400d8f00();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 32) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_1400d8f00* next = q->freePages->next;
            FUN_141b137e0(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_1400d8f00
