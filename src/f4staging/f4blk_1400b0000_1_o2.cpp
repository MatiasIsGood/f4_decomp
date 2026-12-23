// src/f4staging/f4blk_1400b0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include <new>
#include <stdint.h>

// @f4 0x1400b1090
namespace f4m_1400b1090 {
extern "C" uint64_t DAT_1438cc980;
extern "C" int DAT_1438cce00;

extern "C" void* FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, int alignment, int flags);

struct Node_1400b1090
{
    uint32_t value;                      
    uint32_t unk04;                      
    Node_1400b1090* next;                
};

struct SourceValue_1400b1090
{
    uint32_t value;                      
};

typedef Node_1400b1090* (*Callback_1400b1090)(uint32_t* value, void* arg);

void FUN_1400b1090(Node_1400b1090* object, SourceValue_1400b1090* source, Callback_1400b1090 callback, void* arg)
{
    uint32_t initial = source->value;

    if (initial == 0)
        return;

    uint32_t currentValue = object->value;
    if (currentValue == 0)
    {
        object->value = source->value;
        return;
    }

    Node_1400b1090* node;
    if (callback != 0)
    {
        uint32_t local = currentValue;
        node = callback(&local, arg);
    }
    else
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        node = (Node_1400b1090*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
        if (node != 0)
        {
            node->value = object->value;
            (&node->next)[0] = 0;
        }
        else
            node = 0;
    }

    node->next = object->next;
    object->next = node;
    object->value = source->value;
}
}   // namespace f4m_1400b1090

// @f4 0x1400b1140
namespace f4m_1400b1140 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
void FUN_1400a4820(Object*, int, int, void*);
unsigned char FUN_141b10f40(void*, void*, int, int, int);

int FUN_1400b1140(Object* aValue, void* aiHowMany, int apArg1)
{
    StackObj30 tmp;
    int value = aValue->m10;
    int value2 = aValue->m10 + apArg1;
    int value3 = aValue->m8;
    tmp.m8 = aValue;
    tmp.m0 = DAT_142c4a948;
    int value4;
    if ((FUN_141b10f40(&aValue->m10, &tmp, value3, value2, 4)) == 0)
    {
        value4 = -1;
    }
    else
    {
        FUN_1400a4820(aValue, aValue->m10, apArg1, aiHowMany);
        aValue->m10 += apArg1;
        value4 = value;
    }
    return value4;
}
}   // namespace f4m_1400b1140

// @f4 0x1400b11d0
namespace f4m_1400b11d0 {
struct ByteArray : BSTArrayHeapAllocator, BSTArrayBase {};

bool FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t newCount, uint32_t itemSize);

// Appends count copies of one byte value; returns the index of the first new item, or -1.
uint32_t FUN_1400b11d0(ByteArray* self, const uint8_t* value, uint32_t count)
{
    uint32_t oldSize = self->size;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(self);
    if (!FUN_141b10f40(self, functor, self->capacity, oldSize + count, 1)) {
        return 0xffffffff;
    }
    uint8_t* dest = (uint8_t*)self->data + self->size;
    if (count) {
        size_t n = count;
        do {
            if (dest) {
                *dest = *value;
            }
            ++dest;
            --n;
        } while (n);
    }
    self->size += count;
    return oldSize;
}
}   // namespace f4m_1400b11d0

// @f4 0x1400b1280
namespace f4m_1400b1280 {
// Acquires the spin lock for the current thread.
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);

extern BSSpinLock DAT_1458d06f8;

// Array of object pointers.
struct ItemArray1400b1280 : BSTArrayHeapAllocator, BSTArrayBase {
    // Appends the item unless the array already holds it.
    void FUN_1400a3b90(void* const& item);
};

// Stand-in: the item array sits at +0x18.
struct Stand1400b1280 {
    void* unk00;
    void* unk08;
    void* unk10;
    ItemArray1400b1280 items;

    void FUN_1400b1280(void* item);
};

void Stand1400b1280::FUN_1400b1280(void* item)
{
    FUN_1400244d0(&DAT_1458d06f8, 0);
    items.FUN_1400a3b90(item);
    DAT_1458d06f8.Unlock();
}
}   // namespace f4m_1400b1280

// @f4 0x1400b12e0
namespace f4m_1400b12e0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode1400b12e0 {
    explicit ListNode1400b12e0(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode1400b12e0* next;  // 08

    void FUN_1400b12e0(void* const& value, ListNode1400b12e0* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode1400b12e0::FUN_1400b12e0(void* const& value, ListNode1400b12e0* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode1400b12e0* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(ListNode1400b12e0), 0, false);
        node->next = memory ? new (memory) ListNode1400b12e0(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_1400b12e0

// @f4 0x1400b13b0
namespace f4m_1400b13b0 {
// src: reasoned name
uint32_t AddUninitializedFourByteItem(BSTArrayHeapAllocator* allocator)
{
    const uint32_t capacity = allocator->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(allocator);
    BSTArrayBase* array = reinterpret_cast<BSTArrayBase*>(allocator + 1);
    return array->AddUninitialized(functor, capacity, 4);
}
}   // namespace f4m_1400b13b0

// @f4 0x1400b13f0
namespace f4m_1400b13f0 {
struct BGSLocationRefType;  // BGSLocationRefType

// BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>
struct BGSLocationRefTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSLocationRefTypePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSLocationRefType*));
}
}   // namespace f4m_1400b13f0

// @f4 0x1400b1430
namespace f4m_1400b1430 {
struct NiAVObject;  // NiAVObject

// BSTArray<NiAVObject*, BSTArrayHeapAllocator>
struct NiAVObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiAVObjectPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiAVObject*));
}
}   // namespace f4m_1400b1430

// @f4 0x1400b1470
namespace f4m_1400b1470 {
struct TESForm;  // TESForm

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESFormPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESForm*));
}
}   // namespace f4m_1400b1470

// @f4 0x1400b14b0
namespace f4m_1400b14b0 {
struct BGSKeyword;  // BGSKeyword

// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSKeywordPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSKeyword*));
}
}   // namespace f4m_1400b14b0

// @f4 0x1400b14f0
namespace f4m_1400b14f0 {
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

uint32_t FUN_1400b14f0(SmallArray* apThis)
{
	BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > kFunctor(&apThis->kAlloc);
	return apThis->kBase.AddUninitialized(kFunctor, apThis->kAlloc.capacity & 0x7fffffff, 8);
}
}   // namespace f4m_1400b14f0

// @f4 0x1400b1530
namespace f4m_1400b1530 {
struct ExtraPowerLinks_Element;  // ExtraPowerLinks::Element

// BSTArray<ExtraPowerLinks::Element, BSTArrayHeapAllocator>
struct ExtraPowerLinks_ElementArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ExtraPowerLinks_ElementArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(ExtraPowerLinks::Element) */);
}
}   // namespace f4m_1400b1530

// @f4 0x1400b1570
namespace f4m_1400b1570 {
struct ExtraFollower_FollowerInfo;  // ExtraFollower::FollowerInfo

// BSTArray<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator>
struct ExtraFollower_FollowerInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ExtraFollower_FollowerInfoArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(ExtraFollower::FollowerInfo) */);
}
}   // namespace f4m_1400b1570

// @f4 0x1400b15b0
namespace f4m_1400b15b0 {
struct ExtraLinkedRefChildren_LinkedRefChild;  // ExtraLinkedRefChildren::LinkedRefChild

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

// BSTArray<ExtraLinkedRefChildren::LinkedRefChild, BSTSmallArrayHeapAllocator<16>>
struct ExtraLinkedRefChildren_LinkedRefChildArraySmall16 : BSTSmallArrayHeapAllocator<16>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ExtraLinkedRefChildren_LinkedRefChildArraySmall16::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(ExtraLinkedRefChildren::LinkedRefChild) */);
}
}   // namespace f4m_1400b15b0

// @f4 0x1400b15f0
namespace f4m_1400b15f0 {
struct SubgraphHandle;  // SubgraphHandle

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

// BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16>>
struct SubgraphHandleArraySmall16 : BSTSmallArrayHeapAllocator<16>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t SubgraphHandleArraySmall16::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(SubgraphHandle) */);
}
}   // namespace f4m_1400b15f0

// @f4 0x1400b1630
namespace f4m_1400b1630 {
struct BSTSmartPointerRefrInteractionBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerRefrInteractionBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerRefrInteractionBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1400b1630

// @f4 0x1400b1670
namespace f4m_1400b1670 {
// A record filled from one entry of a table.
struct ResultRecord {
    uint32_t value;  // offset 0
    uint64_t link;   // offset 8
};

// Table of four-byte codes followed, at offset 0x20, by an array of links.
struct LinkTable {
    uint32_t codes[8];  // offset 0x00
    uint64_t links[1];  // offset 0x20
};

// Copy a code and the following link from the table into a result record.
void FUN_1400b1670(ResultRecord* out, const LinkTable* table, uint32_t index)
{
    memcpy_s(out, sizeof(out->value), &table->codes[index], sizeof(out->value));
    out->link = table->links[index + 1];
}
}   // namespace f4m_1400b1670

// @f4 0x1400b16c0
namespace f4m_1400b16c0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_1400b16c0(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 16); }
}   // namespace f4m_1400b16c0

// @f4 0x1400b16d0
namespace f4m_1400b16d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* FUN_1400b16d0(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, static_cast<uint64_t>(count) * 16, 0, false);
}
}   // namespace f4m_1400b16d0

// @f4 0x1400b1740
namespace f4m_1400b1740 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_1400b1740(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1400b1740

// @f4 0x1400b17b0
namespace f4m_1400b17b0 {
// BSTArray<float, BSTArrayHeapAllocator>
struct FloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void FloatArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400b17b0

// @f4 0x1400b17e0
namespace f4m_1400b17e0 {
struct CellGrassData;  // CellGrassData

// BSTArray<CellGrassData*, BSTArrayHeapAllocator>
struct CellGrassDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CellGrassDataPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400b17e0

// @f4 0x1400b1810
namespace f4m_1400b1810 {
struct Workshop_DeletedItemInfo;  // Workshop::DeletedItemInfo

// BSTArray<Workshop::DeletedItemInfo*, BSTArrayHeapAllocator>
struct Workshop_DeletedItemInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Workshop_DeletedItemInfoPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400b1810

// @f4 0x1400b1840
namespace f4m_1400b1840 {
struct BGSLocationRefType;  // BGSLocationRefType

// BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>
struct BGSLocationRefTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSLocationRefTypePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400b1840

// @f4 0x1400b1870
namespace f4m_1400b1870 {
struct DECAL_CREATION_DATA;  // DECAL_CREATION_DATA

// BSTArray<DECAL_CREATION_DATA*, BSTArrayHeapAllocator>
struct DECAL_CREATION_DATAPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void DECAL_CREATION_DATAPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400b1870

// @f4 0x1400b18a0
namespace f4m_1400b18a0 {
struct DismemberedLimb;  // DismemberedLimb

// BSTArray<DismemberedLimb*, BSTArrayHeapAllocator>
struct DismemberedLimbPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void DismemberedLimbPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400b18a0

// @f4 0x1400b18d0
namespace f4m_1400b18d0 {
struct NiAVObject;  // NiAVObject

// BSTArray<NiAVObject*, BSTArrayHeapAllocator>
struct NiAVObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiAVObjectPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400b18d0

// @f4 0x1400b1900
namespace f4m_1400b1900 {
struct PowerUtils_PowerGrid;  // PowerUtils::PowerGrid

// BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator>
struct PowerUtils_PowerGridPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void PowerUtils_PowerGridPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400b1900

// @f4 0x1400b1930
namespace f4m_1400b1930 {
struct TESForm;  // TESForm

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESFormPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400b1930

// @f4 0x1400b1960
namespace f4m_1400b1960 {
struct BGSKeyword;  // BGSKeyword

// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSKeywordPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400b1960

// @f4 0x1400b1990
namespace f4m_1400b1990 {
struct BSTTupleBGSKeywordBool;  // BSTTuple<BGSKeyword*,bool>

// BSTArray<BSTTuple<BGSKeyword*,bool>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordBoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBGSKeywordBoolArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400b1990

// @f4 0x1400b19c0
namespace f4m_1400b19c0 {
extern "C" void FUN_141b41e60(void* element);

// src: reasoned name; destroys each pair and optionally releases the array storage.
void ClearArrayOfPairs(BSTArrayHeapAllocator* allocator, bool releaseStorage)
{
    uint64_t* item = static_cast<uint64_t*>(allocator->data);
    if (item)
    {
        BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(allocator + 1);
        uint32_t count = base->size;
        if (count)
        {
            size_t remaining = count;
            do
            {
                FUN_141b41e60(item + 1);
                FUN_141b41e60(item);
                item += 2;
            } while (--remaining);
        }

        if (releaseStorage)
            allocator->Deallocate();

        base->size = 0;
    }
}
}   // namespace f4m_1400b19c0

// @f4 0x1400b1a40
namespace f4m_1400b1a40 {
// FUN_1400b1a40: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1400b1a40 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
};

struct SmallArray_1400b1a40 {
    void FUN_1400b1a40(bool a_freeMemory);

    SmallArrayAllocator_1400b1a40 allocator;  // 00
    BSTArrayBase              base;       // 10
};

void SmallArray_1400b1a40::FUN_1400b1a40(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_1400b1a40

// @f4 0x1400b1a80
namespace f4m_1400b1a80 {
struct ExtraPowerLinks_Element;  // ExtraPowerLinks::Element

// BSTArray<ExtraPowerLinks::Element, BSTArrayHeapAllocator>
struct ExtraPowerLinks_ElementArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ExtraPowerLinks_ElementArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400b1a80

// @f4 0x1400b1ab0
namespace f4m_1400b1ab0 {
struct FACTION_RANK;  // FACTION_RANK

// BSTArray<FACTION_RANK, BSTArrayHeapAllocator>
struct FACTION_RANKArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void FACTION_RANKArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400b1ab0

// @f4 0x1400b1ae0
namespace f4m_1400b1ae0 {
struct ExtraFollower_FollowerInfo;  // ExtraFollower::FollowerInfo

// BSTArray<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator>
struct ExtraFollower_FollowerInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ExtraFollower_FollowerInfoArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400b1ae0

// @f4 0x1400b1b10
namespace f4m_1400b1b10 {
struct ExtraGuardedRefData_GuardInfo;  // ExtraGuardedRefData::GuardInfo

// BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator>
struct ExtraGuardedRefData_GuardInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ExtraGuardedRefData_GuardInfoArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400b1b10

// @f4 0x1400b1b40
namespace f4m_1400b1b40 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x8];
    uint32_t value;
};

void FUN_141b11be0(Object* object);

void FUN_1400b1b40(Object* object, bool notify)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        if (notify)
        {
            FUN_141b11be0(object);
        }
        object->value = 0;
    }
}
}   // namespace f4m_1400b1b40

// @f4 0x1400b1b80
namespace f4m_1400b1b80 {
struct SmallArray_1400b1b80;
void FUN_1400b2a20(SmallArray_1400b1b80* array, uint32_t first, uint32_t count); // destroys a range of items

// src: reasoned (a small array: inline storage when bit 31 of the header is set, size at 0x78)
struct SmallArray_1400b1b80
{
    void FUN_1400b1b80(bool freeMemory);
    void FUN_141b11be0(); // frees the heap storage

    uint32_t header;    // 0x00
    uint32_t unk04;
    void*    storage;   // 0x08, or the start of the inline items
    uint8_t  unk10[0x68];
    uint32_t size;      // 0x78
};

// Destroys every item, optionally frees the storage, and empties the array.
void SmallArray_1400b1b80::FUN_1400b1b80(bool freeMemory)
{
    void* items = (header & 0x80000000) ? &storage : storage;
    if (items)
    {
        FUN_1400b2a20(this, 0, size);
        if (freeMemory)
            FUN_141b11be0();
        size = 0;
    }
}
}   // namespace f4m_1400b1b80

// @f4 0x1400b1bd0
namespace f4m_1400b1bd0 {
// FUN_1400b1bd0: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1400b1bd0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
};

struct SmallArray_1400b1bd0 {
    void FUN_1400b1bd0(bool a_freeMemory);

    SmallArrayAllocator_1400b1bd0 allocator;  // 00
    BSTArrayBase              base;       // 10
};

void SmallArray_1400b1bd0::FUN_1400b1bd0(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_1400b1bd0

// @f4 0x1400b1c10
namespace f4m_1400b1c10 {
// FUN_1400b1c10: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1400b1c10 {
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

struct SmallArray_1400b1c10 {
    void FUN_1400b1c10(bool a_freeMemory);

    SmallArrayAllocator_1400b1c10 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_1400b1c10::FUN_1400b1c10(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_1400b1c10

// @f4 0x1400b1c50
namespace f4m_1400b1c50 {
// Ref-counted base with the intrusive count at offset 8 // src: PDB 1.10.155
struct BSIntrusiveRefCounted
{
    virtual ~BSIntrusiveRefCounted() {}
    long uiRefCount;
};

struct SyncQueueObj : BSIntrusiveRefCounted {};   // src: PDB 1.10.155
struct RefrInteraction : SyncQueueObj {};        // src: PDB 1.10.155

// BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct BSTSmartPointer_RefrInteraction
{
    RefrInteraction* pPtr;
};

// BSTArray<BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct BSTArray_RefrInteraction
{
    BSTSmartPointer_RefrInteraction* pBuffer;
    unsigned __int64 reserved;
    unsigned int iSize;
};

// BSTArrayHeapAllocator::Deallocate  // src: PDB 1.10.155
void FUN_141b111f0(BSTArray_RefrInteraction* apArray);

// BSTArray<BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear  // src: PDB 1.10.155
void FUN_1400b1c50(BSTArray_RefrInteraction* this_, bool abFreeMemory)
{
    BSTSmartPointer_RefrInteraction* pBuffer = this_->pBuffer;
    if (pBuffer != nullptr)
    {
        if (this_->iSize != 0)
        {
            unsigned __int64 i = this_->iSize;
            do
            {
                RefrInteraction* pObject = pBuffer->pPtr;
                if (pObject != nullptr && _InterlockedDecrement(&pObject->uiRefCount) == 0)
                    delete pObject;
                ++pBuffer;
            } while (--i != 0);
        }
        if (abFreeMemory)
            FUN_141b111f0(this_);
        this_->iSize = 0;
    }
}
}   // namespace f4m_1400b1c50

// @f4 0x1400b1cd0
namespace f4m_1400b1cd0 {
struct AITimeStamp;  // AITimeStamp

// BSTArray<AITimeStamp, BSTArrayHeapAllocator>
struct AITimeStampArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void AITimeStampArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400b1cd0

// @f4 0x1400b1d00
namespace f4m_1400b1d00 {
// FUN_1400b1d00: empties a heap array of keyed entries: when it has a buffer, releases each entry's counted object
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
    void FUN_1400b1d00(bool release);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void KeyedEntryArray::FUN_1400b1d00(bool release)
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
}   // namespace f4m_1400b1d00

// @f4 0x1400b1d80
namespace f4m_1400b1d80 {
// BSFixedString (8 bytes)
struct BSFixedString {
    // BSFixedString::~BSFixedString  // src: modding community (Buffout 4 PDB)
    void FUN_141b41e60();

    uint8_t bytes[8];
};

// BSTArray<BSFixedString, BSTArrayHeapAllocator>
struct BSFixedStringArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array: destroys every item; frees the block too when freeMemory is set.
void BSFixedStringArray::Clear(bool freeMemory)
{
    if (data) {
        BSFixedString* items = static_cast<BSFixedString*>(data);
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].FUN_141b41e60();
        }
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400b1d80

// @f4 0x1400b1df0
namespace f4m_1400b1df0 {
struct RefBase_1400b1df0 {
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

struct Elem24_1400b1df0 {
    RefBase_1400b1df0* obj;
    uint64_t unk08;
    uint64_t unk10;
};

struct ScrapArr_1400b1df0 {
    Elem24_1400b1df0* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_1400b1df0(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1400b1df0::FUN_1400b1df0(bool freeMem) {
    Elem24_1400b1df0* p = data;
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
}   // namespace f4m_1400b1df0

// @f4 0x1400b1e70
namespace f4m_1400b1e70 {
// BSTArray<bool, BSTArrayHeapAllocator>
struct BoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BoolArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400b1e70

// @f4 0x1400b1ec0
namespace f4m_1400b1ec0 {
struct FixedName {
  const char *entry;
};
void FUN_141b41e60(FixedName *);
void FUN_141b10fc0(BSTArrayBase *);
struct SmallAllocator {
  unsigned flags;
  union {
    void *heap;
    void *embedded;
  };
  void FUN_141b11be0();
  void *data() { return flags >> 31 ? &embedded : heap; }
};
template <class T> struct SmallArray : SmallAllocator, BSTArrayBase {
  void dispose() {
    if (data()) {
      unsigned active = size;
      T *item = static_cast<T *>(data());
      if (active) {
        size_t remaining = active;
        do {
          item->~T();
          ++item;
        } while (--remaining);
      }
      FUN_141b11be0();
      size = 0;
    }
    FUN_141b10fc0(this);
  }
};
struct Name : FixedName {
  ~Name() { FUN_141b41e60(this); }
};
struct Record {
  void *type;
  SmallArray<unsigned> indices;
  SmallArray<void *> objects;
  SmallArray<Name> names;
  void *owner;
  FixedName label;
  void *context[2];
  void dispose() {
    FUN_141b41e60(&label);
    names.dispose();
    objects.dispose();
    indices.dispose();
  }
};
struct Page {
  Record entries[32];
  Page *next;
};
struct RecordQueue {
  void *allocator;
  Page *head, **tailLink, *tail, *spare;
  Record *write, *read;
  unsigned count;
  void FUN_141b138c0(Page *);
  void removePage(bool freePage) {
    Page *next = head->next;
    if (head == tail) {
      write = 0;
      read = 0;
      tailLink = &head;
      tail = 0;
    } else {
      read = reinterpret_cast<Record *>(next);
    }
    if (freePage)
      FUN_141b138c0(head);
    else {
      head->next = spare;
      spare = head;
    }
    head = next;
  }
  void FUN_1400b1ec0(bool freePages);
};
void RecordQueue::FUN_1400b1ec0(bool freePages) {
  while (count) {
    read->dispose();
    if (++read >= head->entries + 32)
      removePage(freePages);
    --count;
  }
  while (head)
    removePage(freePages);
  tail = 0;
  write = 0;
  read = 0;
  tailLink = &head;
  if (freePages)
    while (spare) {
      Page *next = spare->next;
      FUN_141b138c0(spare);
      spare = next;
    }
}
}   // namespace f4m_1400b1ec0
