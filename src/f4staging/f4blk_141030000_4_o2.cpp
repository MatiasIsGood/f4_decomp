// src/f4staging/f4blk_141030000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x141034050
namespace f4m_141034050 {
struct NiPoint3
{
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

struct NiPoint3A : NiPoint3
{
    float w;
};

class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    NiPoint3* data;             // 0x08
    uint32_t capacity;          // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    template <class U>
    void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, U aP0);

    BSTArrayBase base;          // 0x18
};

// src: PC_PDB_2019 0x141034050
template <class T, class Allocator>
template <class U>
void BSTArray<T, Allocator>::ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, U aP0)
{
    T* item = this->data + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        new (item) T(aP0);
        ++item;
    }
}

template void BSTArray<NiPoint3, BSScrapArrayAllocator>::ConstructItems<NiPoint3A>(uint32_t, uint32_t, NiPoint3A);
}   // namespace f4m_141034050

// @f4 0x141034140
namespace f4m_141034140 {
// 0x140742ec0: releases an array of small entries on "other" and then hands the
// repacked holder to a helper that works on the block at holder + 8.

struct Entry {
    void* first;
    void* second;
};

struct Holder {
    uint8_t pad00[0x08];
    uint32_t field08;
    uint32_t count;
    uint32_t field10;
    uint32_t field14;
    uint8_t pad18[0x10];
    Entry* entries;
};

void FUN_14103bcf0(void* left, void* right);
void FUN_141036330(void* target, void* context);

void FUN_141034140(Holder* holder, Holder* other)
{
    if (holder == other)
        return;

    Entry* entry = other->entries;
    if (entry != 0) {
        uint32_t remaining = other->count;
        while (remaining != 0) {
            --remaining;
            if (entry->second != 0) {
                FUN_14103bcf0(entry, entry);
                entry->second = 0;
            }
            ++entry;
        }
    } else {
        other->count = 0;
    }

    uint32_t total = other->count;
    other->field10 = total;
    other->field14 = total;

    Holder* source = other;
    Holder** slot = &source;
    FUN_141036330(&holder->field08, &slot);
}
}   // namespace f4m_141034140

// @f4 0x1410341e0
namespace f4m_1410341e0 {
struct CombatSearchDoor
{
    CombatSearchDoor& operator=(const CombatSearchDoor& arOther)
    {
        unk00 = arOther.unk00;
        unk04 = arOther.unk04;
        unk08 = arOther.unk08;
        unk09 = arOther.unk09;
        unk0A = arOther.unk0A;
        return *this;
    }

    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0A;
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

// src: PC_PDB_2019 0x1410341e0
template <>
template <>
bool BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::CopyTo<CombatSearchDoor, BSTArrayHeapAllocator>(BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>& arDestArray) const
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
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(CombatSearchDoor)))
        {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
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
}   // namespace f4m_1410341e0

// @f4 0x141034380
namespace f4m_141034380 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141034380Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown141034380Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown141034380Iterator {
public:
    explicit Unknown141034380Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown141034380Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown141034380Iterator& other) const { return item != other.item; }

    T* item;
};

// An item of the array: one 32-bit value.
struct Unknown141034380Item {
    Unknown141034380Item(const Unknown141034380Item& other) : value(other.value) {}
    Unknown141034380Item& operator=(const Unknown141034380Item& other)
    {
        value = other.value;
        return *this;
    }

    uint32_t value;
};

// A BSTArray of 32-bit values on the heap allocator.
class Unknown141034380 {
public:
    Unknown141034380Iterator<const Unknown141034380Item> begin() const
    {
        const Unknown141034380Item* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown141034380Iterator<const Unknown141034380Item>(first);
    }
    Unknown141034380Iterator<const Unknown141034380Item> end() const
    {
        const Unknown141034380Item* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown141034380Iterator<const Unknown141034380Item>(last);
    }

    Unknown141034380Item* Data() const { return static_cast<Unknown141034380Item*>(allocator.data); }
    Unknown141034380Item& operator[](uint32_t index) const { return Data()[index]; }

    void FUN_1400265b0(uint32_t count);

    void Push(const Unknown141034380Item& item)
    {
        Unknown141034380Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 4);
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (Data() + index) Unknown141034380Item(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies source into dest, reusing dest's items and growing its block first when it is too small; false when the
// block could not grow.
bool FUN_141034380(const Unknown141034380& source, Unknown141034380& dest)
{
    if (dest.base.size >= source.base.size) {
        uint32_t i = 0;
        for (auto& item : source) {
            dest[i++] = item;
        }
        dest.FUN_1400265b0(source.base.size);
        return true;
    }
    if (dest.allocator.capacity < source.base.size) {
        Unknown141034380Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &dest.allocator;
        bool grown = FUN_141b10f40(&dest.base, functor, dest.allocator.capacity, source.base.size, 4);
        functor.vtable = DAT_142c496c8;
        if (!grown) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = dest.base.size;
    for (auto& item : source) {
        if (i < count) {
            dest[i++] = item;
        } else {
            dest.Push(item);
        }
    }
    return true;
}
}   // namespace f4m_141034380

// @f4 0x141034510
namespace f4m_141034510 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141034510Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool FUN_141b10f40(BSTArrayBase* base, Unknown141034510Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A point.  src: PC_PDB_2019 (NiPoint3)
struct Unknown141034510Point {
    Unknown141034510Point& operator=(const Unknown141034510Point& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// A position in a worldspace or cell.  src: PC_PDB_2019 (BGSWorldLocation layout)
struct Unknown141034510WorldLocation {
    Unknown141034510Point Location;
    void* pSpace;
};

// A place a combat group searches.  src: PC_PDB_2019 (CombatSearchLocation layout)
struct CombatSearchLocation {
    Unknown141034510WorldLocation WorldLoc;
    uint32_t hActor;
    int32_t eType;
    float fTimeStamp;
    float fRadius;
    int32_t Flags;
};

// A position in the array.
class Unknown141034510Iterator {
public:
    explicit Unknown141034510Iterator(const CombatSearchLocation* item) : item(item) {}
    const CombatSearchLocation& operator*() const { return *item; }
    Unknown141034510Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown141034510Iterator& other) const { return item != other.item; }

    const CombatSearchLocation* item;
};

class Unknown141034510Array;

// CombatSearchLocationArray::SetSize and BSTArray<CombatSearchLocation>::ConstructItems.  src: f4decomp_symbols.json
bool FUN_14103ce70(Unknown141034510Array* array, uint32_t size);
void FUN_141033830(Unknown141034510Array* array, uint32_t index, uint32_t count, const CombatSearchLocation& item);

// A BSTArray<CombatSearchLocation> on the heap allocator.
class Unknown141034510Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown141034510Iterator begin() const
    {
        const CombatSearchLocation* first = nullptr;
        if (size) {
            first = static_cast<const CombatSearchLocation*>(data);
        }
        return Unknown141034510Iterator(first);
    }
    Unknown141034510Iterator end() const
    {
        const CombatSearchLocation* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const CombatSearchLocation*>(data) + size;
        }
        return Unknown141034510Iterator(last);
    }

    CombatSearchLocation& operator[](uint32_t index) { return static_cast<CombatSearchLocation*>(data)[index]; }

    // Copies every location of this array into arDestArray; false when arDestArray cannot grow.
    bool FUN_141034510(Unknown141034510Array& arDestArray) const;
};

// src: PC_PDB_2019 0x141034510
bool Unknown141034510Array::FUN_141034510(Unknown141034510Array& arDestArray) const
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        FUN_14103ce70(&arDestArray, size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown141034510Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &arDestArray;
            if (!FUN_141b10f40(&arDestArray, functor, arDestArray.capacity, size, sizeof(CombatSearchLocation))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++] = item;
            } else {
                Unknown141034510Functor functor;
                functor.vtable = DAT_142c4a948;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(CombatSearchLocation));
                functor.vtable = DAT_142c496c8;
                if (added != 0xffffffff) {
                    FUN_141033830(&arDestArray, added, 1, item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_141034510

// @f4 0x1410348b0
namespace f4m_1410348b0 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride18FromIndex(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 6 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_1410348b0

// @f4 0x141034900
namespace f4m_141034900 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride18FromIndex_141034900(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 6 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_141034900

// @f4 0x141034a60
namespace f4m_141034a60 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0StrideD0FromIndex(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 52 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_141034a60

// @f4 0x141034ab0
namespace f4m_141034ab0 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0StrideD0FromIndex_141034ab0(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 52 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_141034ab0
