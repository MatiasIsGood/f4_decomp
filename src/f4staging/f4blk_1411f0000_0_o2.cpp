// src/f4staging/f4blk_1411f0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"

// @f4 0x1411f0010
namespace f4m_1411f0010 {
struct Object
{
    const void* dispatch;
    uint32_t referenceCount;
    volatile uint32_t flags;
};

struct ObjectRegistry
{
    uint8_t storage;
};

struct RegistryOwner
{
    uint8_t ownerState[0x100];
    ObjectRegistry registry;
};

extern RegistryOwner* DAT_1438ccfd0;
void FUN_1400041b0(ObjectRegistry* registry, Object* object);

bool FUN_1411f0010(void*, Object* const& entry)
{
    Object* object = entry;
    RegistryOwner* owner = DAT_1438ccfd0;
    const uint32_t state = object->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(&owner->registry, object);
        (void)object->flags;
    }
    return true;
}
}   // namespace f4m_1411f0010

// @f4 0x1411f0060
namespace f4m_1411f0060 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1411f0060(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1411f0060

// @f4 0x1411f00e0
namespace f4m_1411f00e0 {
struct Result {
    uint64_t unknown000;
};

struct Value {
    int unknown000;
};

struct Object {
    Value* unknown000;
    uint64_t unknown008;
};

extern "C" int FUN_1411f0f50(void* context, Result* result);

int FUN_1411f00e0(Object* object, void* source, void* context)
{
    Result result;
    result.unknown000 = object->unknown008;
    object->unknown000->unknown000 = FUN_1411f0f50(context, &result);
    return object->unknown000->unknown000;
}
}   // namespace f4m_1411f00e0

// @f4 0x1411f0280
namespace f4m_1411f0280 {
extern "C" uint32_t FUN_1408b4e70(void* self);

struct FUN_1411f0280_Struct {
    uint32_t flags;
    uint32_t pad04;
    void* data;
};

extern "C" void FUN_1411f0280(FUN_1411f0280_Struct* self, uint16_t value, uint16_t value2)
{
    uint32_t index = FUN_1408b4e70(self);
    uint8_t* base;
    if ((self->flags & 0x80000000U) != 0) {
        base = reinterpret_cast<uint8_t*>(self) + 8;
    } else {
        base = static_cast<uint8_t*>(self->data);
    }
    uint64_t offset = static_cast<uint64_t>(index) * 0xA0;
    *reinterpret_cast<uint16_t*>(base + offset) = value2;
}
}   // namespace f4m_1411f0280

// @f4 0x1411f02d0
namespace f4m_1411f02d0 {
struct ItemArray;

uint32_t FUN_1408b4e70(ItemArray*, void*) throw();

struct GenericShape
{
    uint16_t usID;
    uint8_t field2;
    uint8_t flags;
};

struct CombatFlags
{
    unsigned char value;
};

struct SmallArray
{
    uint32_t size;
    uint32_t pad;

    GenericShape& operator[](uint32_t index)
    {
        uint8_t* base = (size & 0x80000000u)
            ? (uint8_t*)this + 8
            : *(uint8_t**)((uint8_t*)this + 8);
        return *(GenericShape*)(base + (uint64_t)index * 0xa0);
    }
};

struct ShapeCollection
{
    SmallArray ShapeArray;
};

void FUN_1411f02d0(ShapeCollection* self, const GenericShape& arShape, uint16_t ausID, CombatFlags aFlags)
{
    uint32_t index = FUN_1408b4e70((ItemArray*)self, (void*)(uintptr_t)&arShape);
    self->ShapeArray[index].usID = ausID;
    self->ShapeArray[index].flags |= aFlags.value;
}
}   // namespace f4m_1411f02d0

// @f4 0x1411f0340
namespace f4m_1411f0340 {
struct SmallEntryArray;

extern const void* DAT_142c496c8[];
extern const void* DAT_142d0ef30[];

struct ArrayAllocator
{
    const void* const* dispatch;
    SmallEntryArray* array;

    ArrayAllocator(SmallEntryArray* owner) : dispatch(DAT_142d0ef30), array(owner) {}
    void Reset() { dispatch = DAT_142c496c8; }
};

struct SmallEntryArray
{
    enum { EntrySize = 0xa0, InlineCapacity = 2 };
    uint32_t capacityAndStorage;
    union
    {
        void* heapStorage;
        unsigned char inlineStorage[InlineCapacity * EntrySize];
    };
    uint32_t count;

    uint32_t Capacity() const { return capacityAndStorage & 0x7fffffff; }

    const unsigned char* Data() const
    {
        if (capacityAndStorage & 0x80000000)
            return inlineStorage;
        return static_cast<const unsigned char*>(heapStorage);
    }

    const unsigned char* Begin() const
    {
        if (!count)
            return 0;
        return Data();
    }

    const unsigned char* End() const
    {
        if (!count)
            return 0;
        return Data() + static_cast<size_t>(count) * EntrySize;
    }
};

bool FUN_141b10f40(uint32_t* count, ArrayAllocator* allocator, uint32_t capacity, uint32_t required, uint32_t entrySize);
uint32_t FUN_141b10d80(uint32_t* count, ArrayAllocator* allocator, uint32_t capacity, uint32_t entrySize);
void FUN_1408b0ca0(SmallEntryArray* array, uint32_t index, uint32_t count, const unsigned char* source);

bool FUN_1411f0340(const SmallEntryArray* source, SmallEntryArray* destination)
{
    uint32_t required = source->count;
    const uint32_t capacity = destination->Capacity();
    required += destination->count;
    if (capacity < required)
    {
        ArrayAllocator allocator(destination);
        if (!FUN_141b10f40(&destination->count, &allocator, capacity, required, SmallEntryArray::EntrySize))
            return false;
    }

    const unsigned char* entry = source->Begin();
    const unsigned char* end = source->End();
    if (entry == end)
        return true;
    for (; entry != end; entry += SmallEntryArray::EntrySize)
    {
        uint32_t index;
        {
            ArrayAllocator allocator(destination);
            index = FUN_141b10d80(&destination->count, &allocator, destination->Capacity(), SmallEntryArray::EntrySize);
            allocator.Reset();
        }
        if (index != UINT32_MAX)
            FUN_1408b0ca0(destination, index, 1, entry);
    }
    return true;
}
}   // namespace f4m_1411f0340

// @f4 0x1411f0480
namespace f4m_1411f0480 {
struct Element;

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element** begin() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data); }
    Element** end() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data) + base.size; }
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_1411f28e0(Element* element);
void FUN_141b0f450(char* heap, int* state);
void FUN_141b0f2e0(char* heap, void* memory, bool aligned);

// Destroys and frees every element, then optionally releases the array's storage.
void FUN_1411f0480(ElementList* list, bool freeStorage)
{
    for (Element* element : *list) {
        if (element) {
            FUN_1411f28e0(element);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, element, false);
        }
    }
    if (list->allocator.data) {
        if (freeStorage)
            list->allocator.Deallocate();
        list->base.size = 0;
    }
}
}   // namespace f4m_1411f0480

// @f4 0x1411f0550
namespace f4m_1411f0550 {
void FUN_142488de0(void* dest, void* src);

struct Entry64
{
    uint8_t unk00[0x30];
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
};

struct Owner64
{
    Entry64* entries;
};

void FUN_1411f0550(Owner64* owner, uint32_t index, uint32_t count, Entry64* source)
{
    Entry64* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (entry != 0)
        {
            FUN_142488de0(entry, source);
            entry->unk30 = source->unk30;
            entry->unk38 = source->unk38;
        }
        ++entry;
    }
}
}   // namespace f4m_1411f0550

// @f4 0x1411f05b0
namespace f4m_1411f05b0 {
class BSPathingLocation
{
public:
    BSPathingLocation& operator=(const BSPathingLocation& arSource);

    char cData[0x30];
};

struct __declspec(align(8)) GoalWeight_1411f05b0
{
    GoalWeight_1411f05b0& operator=(const GoalWeight_1411f05b0& arSource)
    {
        fValue = arSource.fValue;
        return *this;
    }

    float fValue;
};

class CombatPathingLocationWeightedGoal
{
public:
    BSPathingLocation Location;
    float fWeight;
    GoalWeight_1411f05b0 Goal;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

class ElementArray64
{
public:
    bool Resize(uint32_t auiSize);
};

template <>
inline bool BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>::SetSize(uint32_t auiSize)
{
    return reinterpret_cast<ElementArray64*>(this)->Resize(auiSize);
}

// src: PC_PDB_2019 0x1411f05b0
template <>
template <>
bool BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>::CopyTo<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>(BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(CombatPathingLocationWeightedGoal)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1411f05b0

// @f4 0x1411f0a10
namespace f4m_1411f0a10 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex_1411f0a10(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_1411f0a10

// @f4 0x1411f0a60
namespace f4m_1411f0a60 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex_1411f0a60(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_1411f0a60

// @f4 0x1411f0cc0
namespace f4m_1411f0cc0 {
struct Entry_1411f0cc0 {
    uint16_t id;
    char pad[0xa0 - 2];
};

struct Holder_1411f0cc0 {
    uint32_t capacity;     // 0x00: high bit = inline storage
    uint32_t pad04;
    Entry_1411f0cc0* heap; // 0x08
    char pad10[0x148 - 0x10];
    uint32_t size;         // 0x148

    int FUN_1411f0cc0(const uint16_t* key, uint32_t start);
};

int Holder_1411f0cc0::FUN_1411f0cc0(const uint16_t* key, uint32_t start)
{
    int result = -1;
    for (uint32_t i = start; i < size && result == -1; ++i) {
        Entry_1411f0cc0* data = (capacity & 0x80000000) ? (Entry_1411f0cc0*)&heap : heap;
        if (data[i].id == *key)
            result = i;
    }
    return result;
}
}   // namespace f4m_1411f0cc0

// @f4 0x1411f0d20
namespace f4m_1411f0d20 {
// FUN_1411f0d20: destroys every item an array points to with FUN_1411f28e0 and returns its memory to the heap;
// empty slots are passed over. Returns 1. The array and its items are private stand-ins; MemoryManager::Deallocate is
// bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class Item;

void FUN_1411f28e0(Item* item);

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_1411f0d20(ItemArray* items)
{
    for (Item* item : *items)
    {
        if (item)
        {
            FUN_1411f28e0(item);
            GetMemoryManager().Deallocate(item, false);
        }
    }
    return 1;
}
}   // namespace f4m_1411f0d20

// @f4 0x1411f0db0
namespace f4m_1411f0db0 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** DAT_145a5cf50;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_1856b3b620f0707cf6117bd8bc4a5821_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTest1856b3b620f0707cf6117bd8bc4a5821 {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (!shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = DAT_145a5cf50[shape.type][other.type](shape, other);
        if (hit == shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_1856b3b620f0707cf6117bd8bc4a5821_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult FUN_1411f0db0(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::FUN_1411f0db0<ShapeTest1856b3b620f0707cf6117bd8bc4a5821>(ShapeTest1856b3b620f0707cf6117bd8bc4a5821& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1411f0db0

// @f4 0x1411f0e80
namespace f4m_1411f0e80 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** DAT_145a5cf50;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_3763d2dd6e8c9375ffa99844776858f3_: stops at the first tested shape whose test result equals its inverted bit (its type has no name in C++).
struct ShapeTest3763d2dd6e8c9375ffa99844776858f3 {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = DAT_145a5cf50[shape.type][other.type](shape, other);
        if (hit != shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_3763d2dd6e8c9375ffa99844776858f3_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult FUN_1411f0e80(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::FUN_1411f0e80<ShapeTest3763d2dd6e8c9375ffa99844776858f3>(ShapeTest3763d2dd6e8c9375ffa99844776858f3& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1411f0e80
