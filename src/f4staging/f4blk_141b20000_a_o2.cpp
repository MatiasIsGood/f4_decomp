// src/f4staging/f4blk_141b20000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"
#include <stdint.h>

// @f4 0x141b2a170
namespace f4m_141b2a170 {
class NiObject {
public:
    bool FUN_141b2a170(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_141b2a170(const NiObject* other)
{
    return vtable == other->vtable;
}
}   // namespace f4m_141b2a170

// @f4 0x141b2a180
namespace f4m_141b2a180 {
struct Record_141b2a180
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
};
bool FUN_141b2a180(const Record_141b2a180* record, unsigned char expected)
{
    return record->unk0c == expected;
}
}   // namespace f4m_141b2a180

// @f4 0x141b2a190
namespace f4m_141b2a190 {
// src: reasoned layout: an ordering key at +8
struct Item_141b2a190 {
    void* unk00;  // 00
    int key;      // 08
};

// src: reasoned; three-way comparison of the two keys (-1, 0, 1). Name unknown.
int FUN_141b2a190(const Item_141b2a190* a, const Item_141b2a190* b)
{
    int result = 0;
    if (a->key < b->key) {
        result = -1;
    } else if (a->key > b->key) {
        result = 1;
    }
    return result;
}
}   // namespace f4m_141b2a190

// @f4 0x141b2a1c0
namespace f4m_141b2a1c0 {
// Does nothing (an empty override or callback).
void FUN_141b2a1c0()
{
}
}   // namespace f4m_141b2a1c0

// @f4 0x141b2a730
namespace f4m_141b2a730 {
class BSFixedString { const char* data; };

class ControlMap {
public:
    struct UserEventMapping {
        BSFixedString eventID;
        int inputKey;
        signed char byIndexInContext;
        bool remappable;
        bool linked;
        int userEventGroupFlag;
    };
};

typedef ControlMap::UserEventMapping Mapping;

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

extern void FUN_141b11260(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, const F&, unsigned, unsigned);

typedef int (*MappingOrder)(const Mapping&, const Mapping&);

template <>
// src: PC_PDB_2019 0x141b2a730
unsigned ArrayPartitionRecursive(BSTArray<Mapping, BSTArrayHeapAllocator>& arArray,
                                 const MappingOrder& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const Mapping& pivot = arArray[aiLowIndex];
    unsigned char temporary[sizeof(Mapping)];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last)
            FUN_141b11260(&arArray[left], &arArray[last], temporary, sizeof(temporary));
    }
    FUN_141b11260(&arArray[aiLowIndex], &arArray[last], temporary, sizeof(temporary));
    return last;
}
}   // namespace f4m_141b2a730

// @f4 0x141b2a820
namespace f4m_141b2a820 {
struct SortRecord {
    uint64_t sortData[3];
};

typedef int (*CompareRecords)(const SortRecord*, const SortRecord*);

struct RecordArray {
    SortRecord* records;
    uint64_t allocation;
    uint32_t count;

    uint32_t FUN_141b2a730(CompareRecords compare, uint32_t first, uint32_t last);
    void FUN_141b2a820(CompareRecords compare, uint32_t first, uint32_t last);
};

void RecordArray::FUN_141b2a820(CompareRecords compare, uint32_t first, uint32_t last)
{
    while (first < last) {
        uint32_t pivot = FUN_141b2a730(compare, first, last);
        if (pivot)
            FUN_141b2a820(compare, first, pivot - 1);
        if (pivot >= count - 1)
            break;
        first = pivot + 1;
    }
}
}   // namespace f4m_141b2a820

// @f4 0x141b2a8b0
namespace f4m_141b2a8b0 {
class BSFixedString;
extern void FUN_141b41d70(BSFixedString* destination, const BSFixedString& source) throw();

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) { FUN_141b41d70(this, other); }
private:
    const char* data;
};

class ControlMap {
public:
    struct LinkedMapping {
        BSFixedString linkedMappingName;
        int linkedMappingContext;
        int device;
        int linkFromContext;
        BSFixedString linkFromName;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x141b2a8b0
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

template void BSTArray<ControlMap::LinkedMapping, BSTArrayHeapAllocator>::ConstructItems<const ControlMap::LinkedMapping&>(
    unsigned, unsigned, const ControlMap::LinkedMapping&);
}   // namespace f4m_141b2a8b0

// @f4 0x141b2a9d0
namespace f4m_141b2a9d0 {
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BSFixedString { const char* data; };

class ControlMap {
public:
    struct UserEventMapping {
        BSFixedString eventID;
        int inputKey;
        signed char byIndexInContext;
        bool remappable;
        bool linked;
        int userEventGroupFlag;
    };
};

template<class T, class Predicate, class Allocator, class Value>
// src: PC_PDB_2019 0x141b2a9d0
unsigned Find(const BSTArray<T, Allocator>& arArray, const Value& arValue,
              unsigned aiStartIndex, const Predicate& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        const T* entries = static_cast<const T*>(arArray.data);
        if (arFunctor(entries[i], arValue))
            found = i;
    }
    return found;
}

typedef bool (*MappingPredicate)(const ControlMap::UserEventMapping&, const BSFixedString&);
template unsigned Find<ControlMap::UserEventMapping, MappingPredicate, BSTArrayHeapAllocator, BSFixedString>(
    const BSTArray<ControlMap::UserEventMapping, BSTArrayHeapAllocator>&, const BSFixedString&, unsigned, const MappingPredicate&);
}   // namespace f4m_141b2a9d0

// @f4 0x141b2aa40
namespace f4m_141b2aa40 {
// A 0x18-byte array element.
struct ArrayRecord
{
    uint8_t recordData[0x18];
};

typedef bool (*RecordMatch)(ArrayRecord* record, bool value);

// BSTArray<ArrayRecord>.
struct RecordArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ArrayRecord* items() const { return static_cast<ArrayRecord*>(data); }

    uint32_t FUN_141b2aa40(const bool& value, uint32_t start, const RecordMatch& match) const;
};

// Index of the first record from start on that matches, or 0xffffffff.
uint32_t RecordArray::FUN_141b2aa40(const bool& value, uint32_t start, const RecordMatch& match) const
{
    uint32_t index = 0xffffffff;
    uint32_t count = size;
    for (uint32_t i = start; i < count && index == 0xffffffff; ++i)
    {
        if (match(&items()[i], value))
            index = i;
    }
    return index;
}
}   // namespace f4m_141b2aa40

// @f4 0x141b2aab0
namespace f4m_141b2aab0 {
namespace UserEvents {
    // Which group of user events a mapping belongs to.  src: PC_PDB_2019 (name)
    enum USER_EVENT_FLAG {
    };
}

class ControlMap {
public:
    // One user event bound to an input key.  src: PC_PDB_2019 (layout)
    struct UserEventMapping {
        BSFixedString EventID;                          // 00
        int iInputKey;                                  // 08
        unsigned char byIndexInContext;                 // 0C
        bool bRemappable;                               // 0D
        bool bLinked;                                   // 0E
        UserEvents::USER_EVENT_FLAG eUserEventGroupFlag; // 10
    };
};

// The engine's dynamic array: the allocator holds the buffer, BSTArrayBase the element count.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    const T* QData() const { return static_cast<const T*>(this->data); }
};

template <class T, class Functor, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& arValue, const Functor& arFunctor);

typedef int (*UserEventMappingCompare)(const ControlMap::UserEventMapping&, const ControlMap::UserEventMapping&);

// Binary search of a sorted array: the index of an element equal to arValue, otherwise the index of the first
// element greater than arValue (the array's size when there is none). The result doubles as the found index while
// the search runs.
// src: PC_PDB_2019 0x141b2aab0
template <>
unsigned int FindFirstGreaterEqualSorted<ControlMap::UserEventMapping, UserEventMappingCompare, BSTArrayHeapAllocator, ControlMap::UserEventMapping>(
    const BSTArray<ControlMap::UserEventMapping, BSTArrayHeapAllocator>& arArray, const ControlMap::UserEventMapping& arValue,
    const UserEventMappingCompare& arFunctor)
{
    unsigned int uiResult = (unsigned int)-1;
    int iLow = 0;
    if (arArray.GetSize() == 0) {
        uiResult = iLow;
    } else {
        int iHigh = arArray.GetSize() - 1;
        while (iLow <= iHigh && uiResult == (unsigned int)-1) {
            unsigned int uiMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = arFunctor(arValue, arArray.QData()[uiMid]);
            if (iCmp > 0) {
                iLow = uiMid + 1;
            } else if (iCmp < 0) {
                iHigh = uiMid - 1;
            } else {
                uiResult = uiMid;
            }
        }
        if (uiResult == (unsigned int)-1) {
            uiResult = iLow;
        }
    }
    return uiResult;
}
}   // namespace f4m_141b2aab0

// @f4 0x141b2ab50
namespace f4m_141b2ab50 {
// Types used by ControlMap::UserEventMapping that the shared headers do not declare.
class BSFixedString
{
public:
    const char* data; // 0x00
};

namespace UserEvents
{
    enum USER_EVENT_FLAG
    {
        kFlag_None = 0
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

namespace ControlMap
{
    struct UserEventMapping
    {
        BSFixedString EventID;                           // 0x00
        int iInputKey;                                   // 0x08
        unsigned char byIndexInContext;                  // 0x0C
        bool bRemappable;                                // 0x0D
        bool bLinked;                                    // 0x0E
        UserEvents::USER_EVENT_FLAG eUserEventGroupFlag; // 0x10
    };
}

typedef int (*UserEventMappingCompare)(const ControlMap::UserEventMapping&, const ControlMap::UserEventMapping&);

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return static_cast<unsigned int>(iLow);
    }
    int iHigh = static_cast<int>(arArray.QSize()) - 1;
    while (iLow <= iHigh) {
        if (iFound != -1) return static_cast<unsigned int>(iFound);
        const T* items = static_cast<const T*>(arArray.data);
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        int comparison = arFunctor(arValue, items[static_cast<uint32_t>(iMid)]);
        if (comparison > 0) {
            iLow = iMid + 1;
        } else if (comparison < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }
    if (iFound != -1) {
        return static_cast<unsigned int>(iFound);
    }
    return static_cast<unsigned int>(iLow);
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}

// src: PC_PDB_2019 0x141b2ab50
template <>
unsigned int FindFirstGreaterEqualSorted<ControlMap::UserEventMapping, UserEventMappingCompare, BSTArrayHeapAllocator, ControlMap::UserEventMapping>(
    const BSTArray<ControlMap::UserEventMapping, BSTArrayHeapAllocator>& arArray,
    const ControlMap::UserEventMapping& arValue,
    UserEventMappingCompare const& arFunctor,
    bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}
}   // namespace f4m_141b2ab50

// @f4 0x141b2ac00
namespace f4m_141b2ac00 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_141b2a730(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_141b2a820(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_141b2ac00(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_141b2a730(list, key, 0, last);
            if (found != 0) {
                FUN_141b2a820(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_141b2a820(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_141b2ac00

// @f4 0x141b2ac80
namespace f4m_141b2ac80 {
struct UserEventMapping {
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

class MappingArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

typedef int (__cdecl* CompareFunc)(const UserEventMapping&, const UserEventMapping&);

static inline bool SortedFindIndex(const MappingArray& arr, const UserEventMapping& key, const CompareFunc& cmp, uint32_t& outIndex)
{
    bool found = false;
    outIndex = 0xffffffff;
    int32_t low = 0;
    if (arr.size == 0) {
        outIndex = 0;
    } else {
        int32_t high = (int32_t)arr.size - 1;
        while (low <= high && outIndex == 0xffffffff) {
            int32_t mid = ((high - low) >> 1) + low;
            const UserEventMapping* data = static_cast<const UserEventMapping*>(arr.data);
            int res = cmp(key, data[(uint32_t)mid]);
            if (res > 0) {
                low = mid + 1;
            } else if (res < 0) {
                high = mid - 1;
            } else {
                outIndex = (uint32_t)mid;
                found = true;
            }
        }
        if (outIndex == 0xffffffff) {
            outIndex = (uint32_t)low;
        }
    }
    return found;
}

uint32_t FUN_141b2ac80(const MappingArray& arr, const UserEventMapping& key, const CompareFunc& cmp)
{
    uint32_t index;
    return SortedFindIndex(arr, key, cmp, index) ? index : 0xffffffff;
}
}   // namespace f4m_141b2ac80

// @f4 0x141b2ad40
namespace f4m_141b2ad40 {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FUN_141b2aab0(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void FUN_141b2b7b0(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t FUN_141b2ad40(SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare)
{
    const int32_t index = FUN_141b2aab0(entries, entry, compare);
    if (index != -1)
        FUN_141b2b7b0(entries, index, entry);
    return index;
}
}   // namespace f4m_141b2ad40

// @f4 0x141b2ad80
namespace f4m_141b2ad80 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141b2ad80: construct the array allocator and base, then return it.
void* FUN_141b2ad80(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141b2ad80

// @f4 0x141b2ada0
namespace f4m_141b2ada0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141b2ada0: construct the array allocator and base, then return it.
void* FUN_141b2ada0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141b2ada0

// @f4 0x141b2adc0
namespace f4m_141b2adc0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141b2adc0: construct the array allocator and base, then return it.
void* FUN_141b2adc0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141b2adc0

// @f4 0x141b2ae70
namespace f4m_141b2ae70 {
void FUN_141b10fd0(uint8_t* field);
void FUN_141b10d00(uint8_t* field);

struct Item
{
    uint8_t unknown000[0x10];
    uint8_t unknown010[8];
};

Item* FUN_141b2ae70(Item* object)
{
    Item* current = object;
    for (int count = 2; count >= 0; --count)
    {
        FUN_141b10fd0(current->unknown000);
        FUN_141b10d00(current->unknown010);
        ++current;
    }
    return object;
}
}   // namespace f4m_141b2ae70

// @f4 0x141b2aec0
namespace f4m_141b2aec0 {
struct StringEntry;

struct FixedString
{
    StringEntry* entry;
};

void FUN_141b41d70(FixedString* destination, const FixedString* source);

struct NamedRecord
{
    FixedString name;
    uint32_t category;
    uint32_t flags;
    uint32_t priority;
    FixedString description;

    NamedRecord* FUN_141b2aec0(const NamedRecord& source);
};

NamedRecord* NamedRecord::FUN_141b2aec0(const NamedRecord& source)
{
    FUN_141b41d70(&name, &source.name);
    category = source.category;
    flags = source.flags;
    priority = source.priority;
    FUN_141b41d70(&description, &source.description);
    return this;
}
}   // namespace f4m_141b2aec0

// @f4 0x141b2af10
namespace f4m_141b2af10 {
// FUN_141b2af10: runs FUN_141b41ca0 on itself and FUN_141b41ca0 on its part at +0x18; returns itself.
// src: reasoned (name unknown)
struct Part_141b2af10 {
    uint64_t unk00;  // 00

    void FUN_141b41ca0();
};

struct Object_141b2af10 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    Part_141b2af10 part;  // 18

    void FUN_141b41ca0();
    Object_141b2af10* FUN_141b2af10();
};

Object_141b2af10* Object_141b2af10::FUN_141b2af10()
{
    FUN_141b41ca0();
    part.FUN_141b41ca0();
    return this;
}
}   // namespace f4m_141b2af10

// @f4 0x141b2af30
namespace f4m_141b2af30 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_141b2af30 {
    void* unk00;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t pad0f;
    uint32_t unk10;
};

extern "C" BSFixedString_141b2af30* FUN_141b2af30(BSFixedString_141b2af30* self, const BSFixedString_141b2af30* other)
{
    FUN_141b41d70(self, other);
    self->unk08 = other->unk08;
    self->unk0c = other->unk0c;
    self->unk0d = other->unk0d;
    self->unk0e = other->unk0e;
    self->unk10 = other->unk10;
    return self;
}
}   // namespace f4m_141b2af30

// @f4 0x141b2af80
namespace f4m_141b2af80 {
extern "C" void FUN_141b41ca0(void* string);

struct Self
{
    void*    m_pString;    // 0x00
    uint32_t m_uField08;   // 0x08
    uint8_t  m_b0c;        // 0x0c
    uint8_t  m_b0d;        // 0x0d
    uint8_t  m_b0e;        // 0x0e
    uint8_t  m_auGap0f[1];
    uint32_t m_uField10;   // 0x10
};

Self* FUN_141b2af80(Self* self)
{
    FUN_141b41ca0(self);
    self->m_uField08 = 0xffffffff;
    self->m_b0c = 0;
    self->m_b0d = 0;
    self->m_b0e = 0;
    self->m_uField10 = 0xffffffff;
    return self;
}
}   // namespace f4m_141b2af80

// @f4 0x141b2afb0
namespace f4m_141b2afb0 {
void FUN_141b41e60(uint64_t);
void FUN_141b111f0(uint64_t);
void FUN_141b10fc0(uint64_t);
void FUN_141b11250(uint64_t);

void FUN_141b2afb0(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        FUN_141b41e60((uint64_t)(value1 + 0x18));
        FUN_141b41e60((uint64_t)(value1));
        value1 = value1 + 0x20;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    FUN_141b111f0((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 2));
  FUN_141b11250((uint64_t)(argument1));
  return;
}
}   // namespace f4m_141b2afb0
