// src/f4staging/f4blk_140e20000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include <string.h>

// @f4 0x140e27370
namespace f4m_140e27370 {
// src: RTTI
class ActorValueInfo : public TESForm {
};

struct Reader;
bool FUN_140d06bc0(Reader* reader, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form id and resolves it to a ActorValueInfo; returns whether the read worked.
bool FUN_140e27370(Reader* reader, ActorValueInfo** out)
{
    uint32_t formID = 0;
    bool result = FUN_140d06bc0(reader, &formID);
    *out = dynamic_cast<ActorValueInfo*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_140e27370

// @f4 0x140e273d0
namespace f4m_140e273d0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140e273d0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140e273d0

// @f4 0x140e274a0
namespace f4m_140e274a0 {
struct BSTTupleUintModifiers;  // BSTTuple<uint,Modifiers>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<uint,Modifiers>, BSTArrayHeapAllocator>
struct BSTTupleUintModifiersArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140e274a0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleUintModifiersArray::FUN_140e274a0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140e274a0

// @f4 0x140e275d0
namespace f4m_140e275d0 {
// BSTTuple<uint,Modifiers>
struct BSTTupleUintModifiers {
    BSTTupleUintModifiers(const BSTTupleUintModifiers& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
        value3 = other.value3;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
};

// BSTArray<BSTTuple<uint,Modifiers>, BSTArrayHeapAllocator>
struct BSTTupleUintModifiersArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleUintModifiers& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleUintModifiersArray::Add(const BSTTupleUintModifiers& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleUintModifiers));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleUintModifiers*>(data)[index]) BSTTupleUintModifiers(item);
    }
    return index;
}
}   // namespace f4m_140e275d0

// @f4 0x140e27650
namespace f4m_140e27650 {
struct BSTTupleUintModifiers;  // BSTTuple<uint,Modifiers>

// BSTArray<BSTTuple<uint,Modifiers>, BSTArrayHeapAllocator>
struct BSTTupleUintModifiersArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUintModifiersArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<uint,Modifiers>) */);
}
}   // namespace f4m_140e27650

// @f4 0x140e27690
namespace f4m_140e27690 {
struct BSTTupleUintModifiers;  // BSTTuple<uint,Modifiers>

// BSTArray<BSTTuple<uint,Modifiers>, BSTArrayHeapAllocator>
struct BSTTupleUintModifiersArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleUintModifiersArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140e27690

// @f4 0x140e27740
namespace f4m_140e27740 {
extern "C" void FUN_140d06e20(void* self, void* src, uint32_t a, uint32_t b);

extern "C" void FUN_140e27740(void* self, uint8_t* src)
{
    uint64_t count = 3;
    do {
        FUN_140d06e20(self, src, 4, 4);
        src += 4;
    } while (--count);
}
}   // namespace f4m_140e27740

// @f4 0x140e27790
namespace f4m_140e27790 {
struct BSTTupleUintModifiers;  // BSTTuple<uint,Modifiers>

// BSTArray<BSTTuple<uint,Modifiers>, BSTArrayHeapAllocator>
struct BSTTupleUintModifiersArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleUintModifiersArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BSTTuple<uint,Modifiers>) */);
}
}   // namespace f4m_140e27790

// @f4 0x140e277e0
namespace f4m_140e277e0 {
void FUN_140e277e0(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140e277e0

// @f4 0x140e27840
namespace f4m_140e27840 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

void FUN_140e27840(ArrayStorage* array, uint32_t first, uint32_t count)
{
    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140e27840

// @f4 0x140e278a0
namespace f4m_140e278a0 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_140e278a0(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_140e278a0(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_140e278a0

// @f4 0x140e27940
namespace f4m_140e27940 {
// Modifiers  // src: PDB 1.10.155
struct Modifiers {
    float fModifiers[3];
};

// BSTTuple<unsigned int, Modifiers>  // src: PDB 1.10.155
struct BSTTuple {
    unsigned int First;
    Modifiers Second;
};

// BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {};

// BSTArrayIterator<BSTTuple<unsigned int, Modifiers>>  // src: PDB 1.10.155
struct BSTArrayIterator {
    BSTTuple* pCurrent;
};

// Element index from iterator and array.  // src: reasoned
struct ElementIndex {
    __int64 value;
    ElementIndex(const BSTArrayIterator& where, const BSTArray* array)
        : value(((char*)where.pCurrent - (char*)array->data) >> 4) {}
};

// BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator>::RemoveAt  // src: PDB 1.10.155
// Removes the element at the given position and writes the position of its successor to the result,
// or null when the array became empty, and returns that result.
BSTArrayIterator* FUN_140e27940(BSTArray* array, BSTArrayIterator* result, const BSTArrayIterator& where)
{
    ElementIndex index(where, array);
    uint32_t iSize = array->size;

    if (iSize == 1) {
        if (array->data) array->size = 0;
    } else {
        array->MoveItems(array->data, (uint32_t)index.value, (uint32_t)index.value + 1u, iSize - (uint32_t)index.value - 1u, 16u);
        --array->size;
    }
    if (array->size == 0)
        result->pCurrent = nullptr;
    else
        result->pCurrent = (BSTTuple*)((char*)array->data + 16 * (uint64_t)(uint32_t)index.value);
    return result;
}
}   // namespace f4m_140e27940

// @f4 0x140e279e0
namespace f4m_140e279e0 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_140e279e0(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_140e279e0(Iterator pos)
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
}   // namespace f4m_140e279e0

// @f4 0x140e27a70
namespace f4m_140e27a70 {
struct Modifiers {
    float fModifiers[3];
};
template<class A, class B> struct BSTTuple { A first; B second; };
typedef BSTTuple<unsigned, Modifiers> ModifierEntry;

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<ModifierEntry, BSTArrayHeapAllocator> ModifierEntryArray;
typedef BSTArrayIterator<ModifierEntry> ModifierEntryIterator;

template<>
// src: PC_PDB_2019 0x140e27a70
ModifierEntryIterator ModifierEntryArray::RemoveFast(ModifierEntryIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(ModifierEntry));
    --size;
    return ModifierEntryIterator(*this, index);
}
}   // namespace f4m_140e27a70

// @f4 0x140e27b00
namespace f4m_140e27b00 {
void FUN_140e27b00(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140e27b00

// @f4 0x140e27b80
namespace f4m_140e27b80 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140e27b80(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140e27b80(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140e27b80

// @f4 0x140e27bc0
namespace f4m_140e27bc0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140e27bc0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140e27bc0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_140e27bc0

// @f4 0x140e27c00
namespace f4m_140e27c00 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_140e27c00 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_140e27c00(PointerArray_140e27c00* array, uint32_t count)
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
}   // namespace f4m_140e27c00

// @f4 0x140e27c90
namespace f4m_140e27c90 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* a, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* a, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

struct Modifiers
{
    Modifiers() throw() { for (int i = 0; i < 3; ++i) afModifiers[i] = 0.0f; }
    float afModifiers[3];
};
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);
};

typedef BSTTuple<uint32_t, Modifiers> Entry;

// src: PC_PDB_2019 0x140e27c90
template <>
bool BSTArray<Entry, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0)
    {
        if (data)
            size = 0;
    }
    else if (aiNewSize == size)
    {
        ok = true;
    }
    else
    {
        if (aiNewSize > capacity)
        {
            if (capacity == 0)
                ok = FUN_141b10ff0(this, aiNewSize, sizeof(Entry));
            else
                ok = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(Entry));
            if (ok)
            {
                uint32_t count = aiNewSize - size;
                Entry* item = static_cast<Entry*>(data) + size;
                if (count)
                {
                    size_t i = count;
                    do
                    {
                        new (item) Entry;
                        ++item;
                    } while (--i);
                }
            }
        }
        else if (aiNewSize >= size)
        {
                uint32_t count = aiNewSize - size;
                Entry* item = static_cast<Entry*>(data) + size;
                if (count)
                {
                    size_t i = count;
                    do
                    {
                        new (item) Entry;
                        ++item;
                    } while (--i);
                }
        }
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace f4m_140e27c90

// @f4 0x140e27ec0
namespace f4m_140e27ec0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e27ec0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e27ec0

// @f4 0x140e27f10
namespace f4m_140e27f10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e27f10(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140e27f10

// @f4 0x140e27f60
namespace f4m_140e27f60 {
// Unlocks a door reference for an AI actor and, when the door has a teleport
// partner, makes the connected cells public as well.
// Real name: AIProcessUtils::UnLockDoorsatLocation  // src: PDB 1.10.155

struct BSExtraData;
struct TESObjectREFR;
struct Actor;

// src: PDB 1.10.155
struct ActorVTable
{
    unsigned char pad0[0x600];
    bool (*IsDead)(Actor* apActor, bool abKill);
};

struct Actor
{
    ActorVTable* vtable;
};

struct IKeywordFormBase;

// src: PDB 1.10.155
struct IKeywordFormBaseVTable
{
    unsigned char pad0[8];
    bool (*HasKeyword)(IKeywordFormBase* apBase, unsigned __int64 aKeyword, void* apUnk);
};

struct IKeywordFormBase
{
    IKeywordFormBaseVTable* vtable;
};

// src: PDB 1.10.155
struct ObjectReferenceData
{
    unsigned char pad0[0x1a];
    unsigned char cFormType;
};

// src: PDB 1.10.155
struct TESObjectREFR
{
    unsigned char pad0[0x50];
    IKeywordFormBase keywordFormBase;
    unsigned char pad1[0x88];
    ObjectReferenceData* data;
};

extern "C"
{
    extern unsigned __int64 DAT_1458e3bb8;

    BSExtraData* FUN_14047fc20(TESObjectREFR* apSelf);
    bool FUN_14047f770(TESObjectREFR* apRef, Actor* apActor, bool aIsTeleport, bool aBool);
    void* FUN_14047fee0(TESObjectREFR* apRef);
    void FUN_14047ffe0(TESObjectREFR* apRef);
    void FUN_1400e0260(BSExtraData* apTeleport, TESObjectREFR* apRef, bool aBool);
}

bool FUN_140e27f60(TESObjectREFR* apRef, Actor* aiFilterData)
{
    if (aiFilterData != nullptr
        && !aiFilterData->vtable->IsDead(aiFilterData, false)
        && apRef != nullptr
        && apRef->data->cFormType == 32)
    {
        BSExtraData* teleport = FUN_14047fc20(apRef);
        if (FUN_14047f770(apRef, aiFilterData, teleport != nullptr, true))
        {
            void* lock = FUN_14047fee0(apRef);
            unsigned __int64 noPackageKeyword = DAT_1458e3bb8;
            if (lock != nullptr
                && (noPackageKeyword == 0
                    || !apRef->keywordFormBase.vtable->HasKeyword(
                           &apRef->keywordFormBase, noPackageKeyword, nullptr)))
            {
                FUN_14047ffe0(apRef);
                if (teleport != nullptr)
                    FUN_1400e0260(teleport, apRef, true);
            }
        }
    }
    return false;
}
}   // namespace f4m_140e27f60
