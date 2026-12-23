// src/f4staging/f4blk_1405c0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1405c5110
namespace f4m_1405c5110 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1405c5110Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool FUN_141b10f40(BSTArrayBase* base, Unknown1405c5110Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in the array.
class Unknown1405c5110Iterator {
public:
    explicit Unknown1405c5110Iterator(float* item) : item(item) {}
    float& operator*() const { return *item; }
    Unknown1405c5110Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1405c5110Iterator& other) const { return item != other.item; }

    float* item;
};

class Unknown1405c5110Array;

// FloatArray::SetSize.  src: f4decomp_symbols.json
bool FUN_1400dd1f0(Unknown1405c5110Array* array, uint32_t size);

// A BSTArray<float> on the heap allocator.
class Unknown1405c5110Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1405c5110Iterator begin()
    {
        float* first = nullptr;
        if (size) {
            first = static_cast<float*>(data);
        }
        return Unknown1405c5110Iterator(first);
    }
    Unknown1405c5110Iterator end()
    {
        float* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<float*>(data) + size;
        }
        return Unknown1405c5110Iterator(last);
    }

    float& operator[](uint32_t index) { return static_cast<float*>(data)[index]; }

    // Copies every value of this array into arDestArray; false when arDestArray cannot grow.
    bool FUN_1405c5110(Unknown1405c5110Array& arDestArray);
};

bool Unknown1405c5110Array::FUN_1405c5110(Unknown1405c5110Array& arDestArray)
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        FUN_1400dd1f0(&arDestArray, size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown1405c5110Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &arDestArray;
            if (!FUN_141b10f40(&arDestArray, functor, arDestArray.capacity, size, sizeof(float))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++] = item;
            } else {
                Unknown1405c5110Functor functor;
                functor.vtable = DAT_142c4a948;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(float));
                functor.vtable = DAT_142c496c8;
                if (added != 0xffffffff) {
                    new (&arDestArray[added]) float(item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_1405c5110

// @f4 0x1405c5290
namespace f4m_1405c5290 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1405c5290Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown1405c5290Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown1405c5290Iterator {
public:
    explicit Unknown1405c5290Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown1405c5290Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown1405c5290Iterator& other) const { return item != other.item; }

    T* item;
};

class Unknown1405c5290Item;

// A BSTArray of pointers on the heap allocator.
class Unknown1405c5290Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown1405c5290Item* T;

    Unknown1405c5290Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown1405c5290Iterator<const T>(first);
    }
    Unknown1405c5290Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown1405c5290Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown1405c5290Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown1405c5290Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        return FUN_141b10f40(this, functor, capacity, count, sizeof(T));
    }

    void FUN_1405d3820(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool FUN_1405c5290(const Unknown1405c5290Array* source, Unknown1405c5290Array* target)
{
    bool result = true;
    if (target->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            target->Data()[i++] = item;
        }
        target->FUN_1405d3820(source->size);
    } else if (target->capacity >= source->size || target->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = target->size;
        for (auto& item : *source) {
            if (i < count) {
                target->Data()[i] = item;
                ++i;
            } else {
                target->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace f4m_1405c5290

// @f4 0x1405c5420
namespace f4m_1405c5420 {
// The 16-byte element walked by the clear loop.
struct Entry {
    uint32_t field00;
    uint32_t field04;
    void*    field08;
};

// The array that the loop clears: size at +4, two range fields after it and
// the element block at +0x20.
struct Inner {
    uint32_t unk00;
    uint32_t count;      // +0x04
    uint32_t count10;    // +0x08
    uint32_t count14;    // +0x0c
    uint8_t  unk18[0x10];
    Entry*   data;       // +0x20
};

struct Container {
    uint8_t vtablePad[8];
    Inner   inner;       // +0x08
};

extern void FUN_1405d0a20(void* object, void* field);
extern void FUN_1405c6cc0(Inner* inner, Container** source);

void FUN_1405c5420(Container* self, Container* source)
{
    if (self == source)
        return;

    Entry* entry = source->inner.data;
    if (entry != 0) {
        uint32_t count = source->inner.count;
        while (count != 0) {
            --count;
            if (entry->field08 != 0) {
                FUN_1405d0a20(entry, &entry->field04);
                entry->field08 = 0;
            }
            ++entry;
        }
    } else {
        source->inner.count = 0;
    }

    uint32_t count = source->inner.count;
    source->inner.count10 = count;
    source->inner.count14 = count;
    Container* temp = source;
    FUN_1405c6cc0(&self->inner, &temp);
}
}   // namespace f4m_1405c5420

// @f4 0x1405c54c0
namespace f4m_1405c54c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc];
    int mc;
    int m10;
    int m14;
    uint8_t pad18[0x10];
    void* m28;
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28;
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

struct StackObj40
{
    void* m0;
};

void FUN_1405d0a30(void*, void*);
void FUN_1405c6de0(void*, void*);

void FUN_1405c54c0(Object3* arRhs, Object* apArg1)
{
    StackObj40 tmp;
    if ((void*)arRhs != (void*)apArg1)
    {
        if (apArg1->m28 != 0)
        {
            if (apArg1->mc != 0)
            {
                Object2* cur = (Object2*)apArg1->m28;
                int i = apArg1->mc;
                do
                {
                    --i;
                    if (cur->m28 != 0)
                    {
                        FUN_1405d0a30(cur, (uint8_t*)cur + 4);
                        cur->m28 = 0;
                    }
                    cur = (Object2*)((uint8_t*)cur + 0x30);
                } while (i != 0);
            }
        }
        else
        {
            apArg1->mc = 0;
        }
        apArg1->m10 = apArg1->mc;
        apArg1->m14 = apArg1->mc;
        tmp.m0 = apArg1;
        FUN_1405c6de0((uint8_t*)arRhs + 8, &tmp);
    }
}
}   // namespace f4m_1405c54c0

// @f4 0x1405c5560
namespace f4m_1405c5560 {
struct Object;

struct ObjectArray
{
    Object** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

int32_t FUN_1405c5560(const ObjectArray* array, Object* const& object, uint32_t first)
{
    const uint32_t count = array->count;
    int32_t found = -1;
    for (uint32_t index = first; index < count && found == -1; ++index)
    {
        if (array->entries[index] == object)
            found = static_cast<int32_t>(index);
    }
    return found;
}
}   // namespace f4m_1405c5560

// @f4 0x1405c55b0
namespace f4m_1405c55b0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_1405c55b0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1405c55b0

// @f4 0x1405c5600
namespace f4m_1405c5600 {
int32_t FUN_1405c5600(const void* self, const uint64_t* val, uint32_t startIdx) {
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
}   // namespace f4m_1405c5600

// @f4 0x1405c5650
namespace f4m_1405c5650 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_1405c5650(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1405c5650

// @f4 0x1405c56a0
namespace f4m_1405c56a0 {
struct Entry;

struct EntryList
{
    const void* dispatchTable;
    Entry** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

uint32_t FUN_1405c56a0(const EntryList* list, Entry* const& key)
{
    const uint32_t count = list->count;
    uint32_t found = uint32_t(-1);
    uint32_t index = 0;
    if (count)
    {
        size_t offset = 0;
        do
        {
            if (found != uint32_t(-1))
                break;
            Entry* const* entry = reinterpret_cast<Entry* const*>(
                reinterpret_cast<const uint8_t*>(list->entries) + offset);
            if (*entry == key)
                found = index;
            ++index;
            offset += sizeof(Entry*);
        } while (index < count);
    }
    return found;
}
}   // namespace f4m_1405c56a0

// @f4 0x1405c56f0
namespace f4m_1405c56f0 {
int32_t FUN_1405c56f0(const void* self, const uint64_t* val, uint32_t startIdx) {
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
}   // namespace f4m_1405c56f0

// @f4 0x1405c5740
namespace f4m_1405c5740 {
struct PointerArray
{
    void** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    uint32_t FUN_1405c5740(void* const& value, uint32_t first) const;
};

uint32_t PointerArray::FUN_1405c5740(void* const& value, uint32_t first) const
{
    uint32_t found = uint32_t(-1);
    for (uint32_t index = first; index < count && found == uint32_t(-1); ++index)
    {
        if (entries[index] == value)
            found = index;
    }
    return found;
}
}   // namespace f4m_1405c5740

// @f4 0x1405c5790
namespace f4m_1405c5790 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_1405c5790(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1405c5790

// @f4 0x1405c57e0
namespace f4m_1405c57e0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_1405c57e0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1405c57e0

// @f4 0x1405c5830
namespace f4m_1405c5830 {
// Segmented array: blocks of 6 elements, the next block's address stored right after the last slot.
// src: reasoned layout (block walk, cursors at +0x28/+0x30)
struct Block1405c5830 {
    void* items[6];
    Block1405c5830* next;
};

struct SegmentIterator1405c5830 {
    void** current;
    Block1405c5830* block;

    SegmentIterator1405c5830(void** position, Block1405c5830* owner) : current(position), block(owner) {}
    SegmentIterator1405c5830(const SegmentIterator1405c5830& other) : current(other.current), block(other.block) {}
};

struct SegmentedArray1405c5830 {
    void* unk00;
    Block1405c5830* readBlock;
    void* unk10;
    Block1405c5830* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        Block1405c5830* block = lastBlock;
        if (block && position >= block->items + 6) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator1405c5830 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator1405c5830(Normalize(writeCursor), 0)
                                         : SegmentIterator1405c5830(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element matching *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf_1405c5830(SegmentedArray1405c5830* array, const void** value)
{
    int index = 0;
    SegmentIterator1405c5830 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    Block1405c5830* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 6) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace f4m_1405c5830

// @f4 0x1405c5900
namespace f4m_1405c5900 {
// Segmented array: blocks of 6 elements, the next block's address stored right after the last slot.
// src: reasoned layout (block walk, cursors at +0x28/+0x30)
struct Block1405c5900 {
    void* items[6];
    Block1405c5900* next;
};

struct SegmentIterator1405c5900 {
    void** current;
    Block1405c5900* block;

    SegmentIterator1405c5900(void** position, Block1405c5900* owner) : current(position), block(owner) {}
    SegmentIterator1405c5900(const SegmentIterator1405c5900& other) : current(other.current), block(other.block) {}
};

struct SegmentedArray1405c5900 {
    void* unk00;
    Block1405c5900* readBlock;
    void* unk10;
    Block1405c5900* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        Block1405c5900* block = lastBlock;
        if (block && position >= block->items + 6) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator1405c5900 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator1405c5900(Normalize(writeCursor), 0)
                                         : SegmentIterator1405c5900(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element matching *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf_1405c5900(SegmentedArray1405c5900* array, const void** value)
{
    int index = 0;
    SegmentIterator1405c5900 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    Block1405c5900* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 6) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace f4m_1405c5900

// @f4 0x1405c59f0
namespace f4m_1405c59f0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_1405c59f0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1405c59f0

// @f4 0x1405c5b40
namespace f4m_1405c5b40 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 (class and member names)
class BGSRelationship {
public:
    enum RELATIONSHIP_LEVEL {
        RELATIONSHIP_LEVEL_LOVER = 0
    };

    RELATIONSHIP_LEVEL GetRelationshipLevel() const;
    static int GetRelationshipValue(RELATIONSHIP_LEVEL aeLevel);
};

// src: PC_PDB_2019 (class and field names)
struct FindMinMaxRelationships {
    BSContainer::ForEachResult operator()(BGSRelationship* apRelationship)
    {
        if (apRelationship) {
            const int iValue = BGSRelationship::GetRelationshipValue(apRelationship->GetRelationshipLevel());
            if (iValue > iBest) {
                iBest = iValue;
                pBest = apRelationship;
            }
            if (iValue < iWorst) {
                iWorst = iValue;
                pWorst = apRelationship;
            }
        }
        return BSContainer::Continue;
    }

    const BGSRelationship* pBest;
    int iBest;
    const BGSRelationship* pWorst;
    int iWorst;
};

// src: PC_PDB_2019 0x1405c5b40
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSRelationship*, BSTArrayHeapAllocator>::ForEach(FindMinMaxRelationships&);
}   // namespace f4m_1405c5b40

// @f4 0x1405c5bd0
namespace f4m_1405c5bd0 {
namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class TESNPC;

class BGSRelationship
{
public:
    enum RELATIONSHIP_LEVEL { kLevel6 = 6 };
    RELATIONSHIP_LEVEL GetRelationshipLevel() const;
    static BGSRelationship* SetRelationshipLevel(TESNPC* apNPC1, TESNPC* apNPC2, RELATIONSHIP_LEVEL aeLevel);

    char pad[0x28];
    TESNPC* pNPC;   // 0x28
};

class Actor
{
public:
    TESNPC* GetNPC() const;
};

extern Actor* DAT_145aa4388;

struct MakeFriendanEnemyofPlayerfunctor
{
    BSContainer::ForEachResult operator()(BGSRelationship* apRelationship)
    {
        if (apRelationship && apRelationship->GetRelationshipLevel() <= 3)
        {
            TESNPC* pNPC = apRelationship->pNPC;
            BGSRelationship::SetRelationshipLevel(pNPC, DAT_145aa4388->GetNPC(), (BGSRelationship::RELATIONSHIP_LEVEL)6);
        }
        return BSContainer::kContinue;
    }
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? 0 : (T*)data; }
    T* end() { return size == 0 ? 0 : (T*)data + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 0x1405c5bd0
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSRelationship*, BSTArrayHeapAllocator>::ForEach<MakeFriendanEnemyofPlayerfunctor>(MakeFriendanEnemyofPlayerfunctor& functor)
{
    BGSRelationship** it = begin();
    BGSRelationship** last = end();
    for (; it != last; ++it)
    {
        if (functor(*it) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1405c5bd0

// @f4 0x1405c5c60
namespace f4m_1405c5c60 {
class Item;

class ItemVisitor
{
public:
    uint32_t FUN_1405cd410(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t FUN_1405c5c60(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::FUN_1405c5c60(ItemVisitor* visitor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = visitor->FUN_1405cd410(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1405c5c60

// @f4 0x1405c5cd0
namespace f4m_1405c5cd0 {
struct Item;
struct Context;

uint32_t FUN_1405cd410(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_1405c5cd0(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_1405cd410(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_1405c5cd0

// @f4 0x1405c5d40
namespace f4m_1405c5d40 {
class Item;

class ItemVisitor
{
public:
    uint32_t FUN_1405cd510(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t FUN_1405c5d40(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::FUN_1405c5d40(ItemVisitor* visitor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = visitor->FUN_1405cd510(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1405c5d40

// @f4 0x1405c5db0
namespace f4m_1405c5db0 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool FUN_1401a6c20(Element* element, int flags);
extern int FUN_1405c2980(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (FUN_1401a6c20(element, 0)) {
        return FUN_1405c2980(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int FUN_1405c5db0(ElementList* list, void** context) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, context);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1405c5db0

// @f4 0x1405c5e40
namespace f4m_1405c5e40 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1405c5e40 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock1405c5e40* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock1405c5e40* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1405c5e40 {
    explicit ReadLockGuard1405c5e40(ReadWriteLock1405c5e40* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard1405c5e40() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock1405c5e40* lock;
};

struct Collection1405c5e40 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1405c5e40 lock;  // 78

    void FUN_1405c5e40(void* argument);
};
// Work on the items with `argument`.
void FUN_1405c5db0(void* items, void* argument) throw();

// Run FUN_1405c5db0 on the items under the read lock.
void Collection1405c5e40::FUN_1405c5e40(void* argument)
{
    ReadLockGuard1405c5e40 guard(&lock);
    FUN_1405c5db0(items, argument);
}
}   // namespace f4m_1405c5e40

// @f4 0x1405c5f50
namespace f4m_1405c5f50 {
// Each element is tested against two values carried by the caller's context.
int FUN_1405c62d0(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_1405c5f50(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_1405c62d0(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1405c5f50

// @f4 0x1405c5fd0
namespace f4m_1405c5fd0 {
class Node;

extern "C" void FUN_1405b5560(void* object, Node* element, uint8_t flag);

class NodeArray
{
public:
    uint32_t FUN_1405c5fd0(NodeArray* target);

    Node** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t NodeArray::FUN_1405c5fd0(NodeArray* target)
{
    Node** current = count == 0 ? 0 : items;
    Node** end = count == 0 ? 0 : items + count;
    for (; current != end; ++current)
        FUN_1405b5560(*(void**)target, *current, 1);
    return 1;
}
}   // namespace f4m_1405c5fd0
