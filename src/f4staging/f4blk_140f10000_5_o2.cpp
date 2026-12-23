// src/f4staging/f4blk_140f10000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <type_traits>
#include "NiRefObject.h"
#include <new>

// @f4 0x140f153f0
namespace f4m_140f153f0 {
namespace
{
// src: PC_PDB_2019, with element size inferred from the iterator stride.
struct PackageLocationsAwaitingPaths
{
    std::aligned_storage<24, 8>::type storage;
};
}

// src: PC_PDB_2019
namespace BSContainer
{
enum ForEachResult
{
    Continue = 1
};
}

// src: PC_PDB_2019, with the iterator operations inferred from the array traversal.
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    BSTArrayIterator(void* const& buffer, uint32_t count)
        : item(count == 0 ? 0 : static_cast<T*>(buffer) + count) {}
    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }
    T& operator*() const { return *item; }
    void operator++() { ++item; }
    T* GetPointer() const { return item; }
    void Reset(T* next) { item = next; }

private:
    T* item;
};

// src: PC_PDB_2019, anonymous predicate with inferred arguments.
struct PackageLocationPredicate;
BSContainer::ForEachResult FUN_140f135f0(const PackageLocationPredicate&, PackageLocationsAwaitingPaths&, bool&);

// src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);

private:
    void DestructItems(uint32_t index, uint32_t count);
    T* GetBuffer() const { return static_cast<T*>(this->data); }
};

// src: PC_PDB_2019 0x140f153f0
template <>
template <>
void BSTArray<PackageLocationsAwaitingPaths, BSTArrayHeapAllocator>::ConditionalRemove(
    const PackageLocationPredicate& aFunctor, bool abRemoveFast)
{
    typedef PackageLocationsAwaitingPaths Item;
    BSTArrayIterator<Item> item(size == 0 ? 0 : GetBuffer());
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (item != BSTArrayIterator<Item>(this->data, size)
        && result == BSContainer::Continue)
    {
        bool bshouldDelete = false;
        result = FUN_140f135f0(aFunctor, *item, bshouldDelete);
        if (bshouldDelete)
        {
            if (abRemoveFast)
            {
                const uint32_t index = static_cast<uint32_t>(item.GetPointer() - GetBuffer());
                const uint32_t remaining = size - index - 1;
                const uint32_t count = remaining < 1 ? remaining : 1;
                DestructItems(index, 1);
                MoveItems(GetBuffer(), index, size - count, count, sizeof(Item));
                --size;
                item.Reset(size == 0 ? 0 : GetBuffer() + index);
            }
            else
            {
                const uint32_t index = static_cast<uint32_t>(item.GetPointer() - GetBuffer());
                if (size == 1)
                {
                    if (GetBuffer())
                    {
                        DestructItems(0, 1);
                        size = 0;
                    }
                }
                else
                {
                    DestructItems(index, 1);
                    MoveItems(GetBuffer(), index, index + 1, size - index - 1, sizeof(Item));
                    --size;
                }
                item.Reset(size == 0 ? 0 : GetBuffer() + index);
            }
        }
        else
        {
            ++item;
        }
    }
}
}   // namespace f4m_140f153f0

// @f4 0x140f155f0
namespace f4m_140f155f0 {
// src: PC_PDB_2019 0x140f155f0
class BSTempEffect : public NiRefObject {};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (pointer)
            pointer->DecRefCount();
    }

    T* pointer; // src: reasoned from the smart pointer's single stored reference
};

// src: PC_PDB_2019 0x140f155f0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: reasoned from the element pointer returned by the array
    class Iterator
    {
    public:
        Iterator() : item(0) {}
        explicit Iterator(T* item) : item(item) {}

        bool operator!=(const Iterator& other) const { return item != other.item; }
        T& operator*() const { return *item; }
        void operator++() { ++item; }

        T* item;
    };

    class IteratorRange
    {
    public:
        IteratorRange(const BSTArray& array, const Iterator& curr)
            : current(curr.item),
              end(array.size == 0 ? 0 : static_cast<T*>(array.data) + array.size)
        {}
        ~IteratorRange() {}

        bool HasMore() const { return current != end; }

        T* current;
        T* end;
    };

    Iterator GetIterator(uint32_t index, const Iterator* position = 0)
    {
        if (position)
            return *position;
        if (size == 0)
            return Iterator();
        return Iterator(static_cast<T*>(this->data) + index);
    }

    // src: PC_PDB_2019 0x140188550
    void Remove(uint32_t index, uint32_t count);

};

typedef BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> EffectArray;

struct UpdateAndRemoveFunctor; // src: PC_PDB_2019 0x140f196a0
bool FUN_140f196a0(const UpdateAndRemoveFunctor* functor, BSTempEffect* effect);
void FUN_140d24370(NiPointer<BSTempEffect>& effect);

struct EffectRemovalPredicate // src: reasoned from the captured predicate
{
    const UpdateAndRemoveFunctor* functor;

    bool operator()(const NiPointer<BSTempEffect>& effect) const
    {
        return FUN_140f196a0(functor, effect.pointer);
    }
};

// src: PC_PDB_2019 0x140f155f0
void FUN_140f155f0(EffectArray* effects, const EffectRemovalPredicate& aFunctor, bool abRemoveFast)
{
    EffectArray::Iterator curr = effects->GetIterator(0);
    while (true && EffectArray::IteratorRange(*effects, effects->GetIterator(0, &curr)).HasMore())
    {
        if (aFunctor(*curr))
        {
            if ((*curr).pointer)
                FUN_140d24370(*curr);

            if (abRemoveFast)
            {
                NiPointer<BSTempEffect>* items = static_cast<NiPointer<BSTempEffect>*>(effects->data);
                uint32_t index = static_cast<uint32_t>(curr.item - items);
                uint32_t countFromEnd = effects->size - index - 1;
                countFromEnd = countFromEnd < 1 ? countFromEnd : 1;
                items[index].~NiPointer();
                effects->MoveItems(effects->data, index, effects->size - countFromEnd,
                    countFromEnd, sizeof(*items));
                --effects->size;
                curr = effects->GetIterator(index);
            }
            else
            {
                uint32_t index = static_cast<uint32_t>(
                    curr.item - static_cast<NiPointer<BSTempEffect>*>(effects->data));
                effects->Remove(index, 1);
                curr = effects->GetIterator(index);
            }
        }
        else
        {
            ++curr;
        }
    }
}
}   // namespace f4m_140f155f0

// @f4 0x140f15770
namespace f4m_140f15770 {
typedef uint32_t ReferenceHandle;
struct ActorUpdateVisitor;

enum VisitResult
{
    Stop = 0,
    Continue = 1
};

VisitResult FUN_140f13180(ActorUpdateVisitor* visitor, const ReferenceHandle* handle, bool* erase);
void FUN_141b10d10(uint32_t* count, ReferenceHandle* entries, uint32_t destination,
                   uint32_t source, uint32_t moveCount, uint32_t elementSize);

struct HandleIterator
{
    ReferenceHandle* current;

    explicit HandleIterator(ReferenceHandle* entry) throw() : current(entry) {}
    ~HandleIterator() throw() {}

    bool operator!=(const HandleIterator& other) const throw()
    {
        return current != other.current;
    }
};

struct ActorHandleArray
{
    ReferenceHandle* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    ReferenceHandle* At(uint32_t index)
    {
        if (!count)
            return 0;
        return entries + index;
    }

    bool EraseUnordered(uint32_t index)
    {
        const uint32_t tail = count - index - 1;
        const uint32_t moved = tail < 1 ? tail : 1;
        FUN_141b10d10(&count, entries, index, count - moved, moved, sizeof(*entries));
        return --count != 0;
    }

    bool EraseOrdered(uint32_t index)
    {
        if (count == 1)
        {
            if (entries)
                count = 0;
        }
        else
        {
            FUN_141b10d10(&count, entries, index, index + 1, count - index - 1, sizeof(*entries));
            --count;
        }
        return count != 0;
    }

    void FUN_140f15770(ActorUpdateVisitor* visitor, bool unordered);
};

void ActorHandleArray::FUN_140f15770(ActorUpdateVisitor* visitor, bool unordered)
{
    bool erase;
    HandleIterator iterator(At(0));
    VisitResult result = Continue;

    while (iterator != HandleIterator(At(count)) && result == Continue)
    {
        erase = false;
        result = FUN_140f13180(visitor, iterator.current, &erase);
        if (erase)
        {
            const uint32_t index = static_cast<uint32_t>(iterator.current - entries);
            if (unordered)
            {
                if (!EraseUnordered(index))
                {
                    iterator.current = 0;
                    continue;
                }
            }
            else if (!EraseOrdered(index))
            {
                iterator.current = 0;
                continue;
            }
            iterator.current = entries + index;
        }
        else
        {
            ++iterator.current;
        }
    }
}
}   // namespace f4m_140f15770

// @f4 0x140f15a80
namespace f4m_140f15a80 {
extern "C" int FUN_140f137e0(void* ctx, uint32_t* item, bool* removeFlag);

struct UInt32Array_140f15a80 : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint32_t* Data() const { return static_cast<uint32_t*>(data); }

    uint32_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint32_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint32_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint32_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt32EndIter_140f15a80 {
    uint32_t* ptr;
    UInt32EndIter_140f15a80(const UInt32Array_140f15a80* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt32EndIter_140f15a80() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt32Array_140f15a80::ForEachRemovable(void* ctx, bool fastRemove) {
    bool removeItem = false;
    uint32_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt32EndIter_140f15a80(this).ptr && result == 1) {
        removeItem = false;
        result = FUN_140f137e0(ctx, it, &removeItem);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_140f15a80

// @f4 0x140f15dc0
namespace f4m_140f15dc0 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride4_140f15dc0(const BSTArrayHeapAllocator* entries, const uint32_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140f15dc0

// @f4 0x140f15e10
namespace f4m_140f15e10 {
int32_t FUN_140f15e10(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_140f15e10

// @f4 0x140f15e60
namespace f4m_140f15e60 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int FUN_140f15e60(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140f15e60

// @f4 0x140f15eb0
namespace f4m_140f15eb0 {
struct SearchArray
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

int FUN_140f15eb0(SearchArray* array, SearchValue* target)
{
    int found = -1;
    for (uint32_t i = 0; i < array->count && found == -1; ++i)
    {
        if (array->entries[i] == target->value)
            found = (int)i;
    }
    return found;
}
}   // namespace f4m_140f15eb0

// @f4 0x140f15f00
namespace f4m_140f15f00 {
// A searchable registry: an array of tracked pointers plus the entry count.
struct Registry {
    void** entries;         // +0x00
    void* pad08;            // +0x08
    unsigned int count;     // +0x10
};

// Finds the first entry equal to *keyPtr, searching from start; returns its index or -1.
int FUN_140f15f00(Registry* self, void** keyPtr, unsigned int start) {
    int result = -1;
    for (unsigned int i = start; i < self->count && result == -1; i++) {
        if (self->entries[i] == *keyPtr) {
            result = (int)i;
        }
    }
    return result;
}
}   // namespace f4m_140f15f00

// @f4 0x140f15f50
namespace f4m_140f15f50 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140f15f50(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140f15f50

// @f4 0x140f15fa0
namespace f4m_140f15fa0 {
struct Item_FUN_140f15fa0 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual void UnkF8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Update();  // +0x150
};

extern void* DAT_145ac64f0;
void FUN_140d5d630(void* manager, Item_FUN_140f15fa0* item);

struct ItemIterator_FUN_140f15fa0 {
    ItemIterator_FUN_140f15fa0(Item_FUN_140f15fa0** item) : item(item) {}
    bool operator!=(const ItemIterator_FUN_140f15fa0& other) const { return item != other.item; }
    void operator++() { ++item; }
    Item_FUN_140f15fa0* operator*() const { return *item; }

    Item_FUN_140f15fa0** item;
};

struct ItemArray_FUN_140f15fa0 : BSTArrayHeapAllocator, BSTArrayBase {
    ItemIterator_FUN_140f15fa0 begin() { return size == 0 ? 0 : (Item_FUN_140f15fa0**)data; }
    ItemIterator_FUN_140f15fa0 end() { return size == 0 ? 0 : (Item_FUN_140f15fa0**)data + size; }
};

uint32_t FUN_140f15fa0(ItemArray_FUN_140f15fa0* items, bool* direct)
{
    ItemIterator_FUN_140f15fa0 it = items->begin();
    ItemIterator_FUN_140f15fa0 last = items->end();
    for (; it != last; ++it) {
        Item_FUN_140f15fa0* item = *it;
        if (item) {
            if (*direct) {
                item->Update();
            } else {
                FUN_140d5d630(DAT_145ac64f0, item);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140f15fa0
