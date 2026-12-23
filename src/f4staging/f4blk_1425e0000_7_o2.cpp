// src/f4staging/f4blk_1425e0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <algorithm>

// @f4 0x1425e7260
namespace f4m_1425e7260 {
extern "C" const char DAT_14304b090[];
extern "C" void FUN_1426426e0(const char* message, ...);

// src: REASONED converts a 32-byte digest to uppercase hexadecimal
bool FormatDigestHex(const unsigned char* digest, char* text, size_t capacity)
{
    const size_t digestSize = 32;
    if (capacity < 2 * digestSize + 1) {
        FUN_1426426e0(DAT_14304b090);
        return false;
    }

    // Q14: address each output pair from the second digit.
    char* secondDigitBase = text + 1;
    ptrdiff_t written = 0;
    for (size_t remaining = digestSize; remaining != 0; --remaining) {
        unsigned char low = *digest;
        unsigned char high = low;
        low &= 0x0F;
        high >>= 4;
        if (high < 10)
            high += '0';
        else
            high += 'A' - 10;
        secondDigitBase[written - 1] = static_cast<char>(high);

        // Q14: advance the output index within each low-digit branch.
        if (low < 10) {
            ++written;
            secondDigitBase[written - 1] = static_cast<char>(low + '0');
            ++written;
        } else {
            ++written;
            secondDigitBase[written - 1] = static_cast<char>(low + 'A' - 10);
            ++written;
        }
        ++digest;
    }
    text[written] = '\0';
    return true;
}
}   // namespace f4m_1425e7260

// @f4 0x1425e72e0
namespace f4m_1425e72e0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern "C" const char DAT_14304b090[];
extern "C" void FUN_1426426e0(const char* message, ...);

// src: REASONED converts a 20-byte digest to uppercase hexadecimal
bool FormatDigestHex_1425e72e0(const unsigned char* digest, char* text, size_t capacity)
{
    const size_t digestSize = 20;
    if (capacity < 2 * digestSize + 1) {
        FUN_1426426e0(DAT_14304b090);
        return false;
    }

    // Q14: address each output pair from the second digit.
    char* secondDigitBase = text + 1;
    ptrdiff_t written = 0;
    for (size_t remaining = digestSize; remaining != 0; --remaining) {
        unsigned char low = *digest;
        unsigned char high = low;
        low &= 0x0F;
        high >>= 4;
        if (high < 10)
            high += '0';
        else
            high += 'A' - 10;
        secondDigitBase[written - 1] = static_cast<char>(high);

        // Q14: advance the output index within each low-digit branch.
        if (low < 10) {
            ++written;
            secondDigitBase[written - 1] = static_cast<char>(low + '0');
            ++written;
        } else {
            ++written;
            secondDigitBase[written - 1] = static_cast<char>(low + 'A' - 10);
            ++written;
        }
        ++digest;
    }
    text[written] = '\0';
    return true;
}

}   // namespace f4m_1425e72e0

// @f4 0x1425e7360
namespace f4m_1425e7360 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern "C" const char DAT_14304b090[];
extern "C" void FUN_1426426e0(const char* message, ...);

// src: REASONED converts a 28-byte digest to uppercase hexadecimal
bool FUN_1425e7360(const unsigned char* digest, char* text, size_t capacity)
{
    const size_t digestSize = 28;
    if (capacity < 2 * digestSize + 1) {
        FUN_1426426e0(DAT_14304b090);
        return false;
    }

    // Q14: address each output pair from the second digit.
    char* secondDigitBase = text + 1;
    ptrdiff_t written = 0;
    for (size_t remaining = digestSize; remaining != 0; --remaining) {
        unsigned char low = *digest;
        unsigned char high = low;
        low &= 0x0F;
        high >>= 4;
        if (high < 10)
            high += '0';
        else
            high += 'A' - 10;
        secondDigitBase[written - 1] = static_cast<char>(high);

        // Q14: advance the output index within each low-digit branch.
        if (low < 10) {
            ++written;
            secondDigitBase[written - 1] = static_cast<char>(low + '0');
            ++written;
        } else {
            ++written;
            secondDigitBase[written - 1] = static_cast<char>(low + 'A' - 10);
            ++written;
        }
        ++digest;
    }
    text[written] = '\0';
    return true;
}

}   // namespace f4m_1425e7360

// @f4 0x1425e7680
namespace f4m_1425e7680 {
struct Object;
void FUN_1425e95c0(Object* object);

// The library's replaceable free routine.
extern void (*DAT_1465a34c0)(void* block);

// Destroys the object and frees its memory; a null pointer is ignored.
void FUN_1425e7680(Object* object)
{
    if (object) {
        FUN_1425e95c0(object);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425e7680

// @f4 0x1425e76b0
namespace f4m_1425e76b0 {
// The allocation hook installed by the online services library.
typedef void* (*AllocateFunction)(size_t size);
extern AllocateFunction DAT_1465a34b8;

namespace FUN_1425e8f00 {
    class ServiceState {
    public:
        ServiceState();

        uint8_t data[0xd520];
    };
}

FUN_1425e8f00::ServiceState* FUN_1425e76b0()
{
    return new (DAT_1465a34b8(sizeof(FUN_1425e8f00::ServiceState))) FUN_1425e8f00::ServiceState;
}
}   // namespace f4m_1425e76b0

// @f4 0x1425e76f0
namespace f4m_1425e76f0 {
extern void* (*DAT_1465a34b8)(size_t);
extern void FreeDefaultAlignedAllocation(void*);
extern void FUN_1425ddfa0(void*);
extern void FUN_1425ddfc0(void*);
namespace bnet { namespace _impl {
class RefCount {
public:
 long count; unsigned int reserved;
 RefCount(long initial) { _InterlockedExchange(&count,0); _InterlockedExchange(&count,initial); }
 virtual ~RefCount() { _InterlockedOr(&count,0); }
static void operator delete(void* p) { FreeDefaultAlignedAllocation(p); }
};
class MutexStorage { public: unsigned __int64 fields[5]; MutexStorage(){FUN_1425ddfa0(this);} ~MutexStorage(){FUN_1425ddfc0(this);} };
class SharedMutex:public RefCount { public: MutexStorage mutex; SharedMutex():RefCount(1),mutex(){} virtual ~SharedMutex(){} };
}}
bnet::_impl::SharedMutex* FUN_1425e76f0() { return ::new(DAT_1465a34b8(sizeof(bnet::_impl::SharedMutex))) bnet::_impl::SharedMutex; }
}   // namespace f4m_1425e76f0

// @f4 0x1425e77b0
namespace f4m_1425e77b0 {
struct EntryRoot;
void FUN_1425e8d60(EntryRoot* root);

// src: RTTI ConfigurationEntryBoolean
extern void* DAT_14304b758[];

// src: reasoned name
struct EntryRoot {
    void** vtable;
    char unknown008[0x78];
    EntryRoot() { FUN_1425e8d60(this); }
};

// src: reasoned name
struct ConfigurationEntry : EntryRoot {
    void* name;
    void* section;
    ConfigurationEntry(void* name, void* section) : name(name), section(section) {}
};

// src: RTTI ConfigurationEntryBoolean
struct BooleanHead : ConfigurationEntry {
    BooleanHead(void* name, void* section) : ConfigurationEntry(name, section)
    {
        vtable = DAT_14304b758;
    }
};

// src: RTTI ConfigurationEntryBoolean
struct ConfigurationEntryBoolean : BooleanHead {
    bool value;
    ConfigurationEntryBoolean(void* name, bool value, void* section)
        : BooleanHead(name, section), value(value)
    {
    }
};

// Constructs a boolean entry in place.  src: reasoned name
ConfigurationEntryBoolean* FUN_1425e77b0(void* memory, void* const& name, const bool& value,
                                         void* const& section)
{
    return new (memory) ConfigurationEntryBoolean(name, value, section);
}
}   // namespace f4m_1425e77b0

// @f4 0x1425e7830
namespace f4m_1425e7830 {
extern void FUN_1425e8d60(void*);
namespace bnet {
class EntryAllocator { public: virtual void* Allocate(); };
class IDynamicVariableDeleter { public: virtual ~IDynamicVariableDeleter(); EntryAllocator allocator; };
class __declspec(novtable) ConfigurationEntryStorage { public:  unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; ConfigurationEntryStorage(){FUN_1425e8d60(this);} virtual ~ConfigurationEntryStorage(); };
class __declspec(novtable) ConfigurationEntry:public ConfigurationEntryStorage { public: const char* name; IDynamicVariableDeleter* deleter; ConfigurationEntry(const char* n,IDynamicVariableDeleter* d):name(n),deleter(d){} virtual ~ConfigurationEntry(){} };
class ConfigurationEntryFloat:public ConfigurationEntry { public: float value; ConfigurationEntryFloat(const char* n,float v,IDynamicVariableDeleter* d):ConfigurationEntry(n,d),value(v){} virtual ~ConfigurationEntryFloat(){} };
}
bnet::ConfigurationEntryFloat* FUN_1425e7830(bnet::ConfigurationEntryFloat* storage,const char* const& name,const float& value,bnet::IDynamicVariableDeleter* const& deleter) { return new(storage) bnet::ConfigurationEntryFloat(name,value,deleter); }
}   // namespace f4m_1425e7830

// @f4 0x1425e78b0
namespace f4m_1425e78b0 {
struct EntryRoot;
void FUN_1425e8d60(EntryRoot* root);

// src: RTTI ConfigurationEntryInteger
extern void* DAT_14304b7b8[];

// src: reasoned name
struct EntryRoot {
    void** vtable;
    char unknown008[0x78];
    EntryRoot() { FUN_1425e8d60(this); }
};

// src: reasoned name
struct ConfigurationEntry : EntryRoot {
    void* name;
    void* section;
    ConfigurationEntry(void* name, void* section) : name(name), section(section) {}
};

// src: RTTI ConfigurationEntryInteger
struct IntegerHead : ConfigurationEntry {
    IntegerHead(void* name, void* section) : ConfigurationEntry(name, section)
    {
        vtable = DAT_14304b7b8;
    }
};

// src: RTTI ConfigurationEntryInteger
struct ConfigurationEntryInteger : IntegerHead {
    int32_t value;
    ConfigurationEntryInteger(void* name, int32_t value, void* section)
        : IntegerHead(name, section), value(value)
    {
    }
};

// Constructs an integer entry in place.  src: reasoned name
ConfigurationEntryInteger* FUN_1425e78b0(void* memory, void* const& name, const int32_t& value,
                                         void* const& section)
{
    return new (memory) ConfigurationEntryInteger(name, value, section);
}
}   // namespace f4m_1425e78b0

// @f4 0x1425e7930
namespace f4m_1425e7930 {
struct EntryRoot;
void FUN_1425e8d60(EntryRoot* root);

// src: RTTI ConfigurationEntryLong
extern void* DAT_14304b878[];

// src: reasoned name
struct EntryRoot {
    void** vtable;
    char unknown008[0x78];
    EntryRoot() { FUN_1425e8d60(this); }
};

// src: reasoned name
struct ConfigurationEntry : EntryRoot {
    void* name;
    void* section;
    ConfigurationEntry(void* name, void* section) : name(name), section(section) {}
};

// src: RTTI ConfigurationEntryLong
struct LongHead : ConfigurationEntry {
    LongHead(void* name, void* section) : ConfigurationEntry(name, section)
    {
        vtable = DAT_14304b878;
    }
};

// src: RTTI ConfigurationEntryLong
struct ConfigurationEntryLong : LongHead {
    int64_t value;
    ConfigurationEntryLong(void* name, int64_t value, void* section)
        : LongHead(name, section), value(value)
    {
    }
};

// Constructs a 64-bit integer entry in place.  src: reasoned name
ConfigurationEntryLong* FUN_1425e7930(void* memory, void* const& name, const int64_t& value,
                                      void* const& section)
{
    return new (memory) ConfigurationEntryLong(name, value, section);
}
}   // namespace f4m_1425e7930

// @f4 0x1425e79b0
namespace f4m_1425e79b0 {
namespace bnet {
class IDynamicVariableDeleter;
class ConfigurationEntryString { public: ConfigurationEntryString(char*, const char*, IDynamicVariableDeleter*); };
}
bnet::ConfigurationEntryString* FUN_1425e79b0(bnet::ConfigurationEntryString* storage, char* const& name, const char* const& value, bnet::IDynamicVariableDeleter* const& deleter) {
 return new(storage) bnet::ConfigurationEntryString(name,value,deleter);
}
}   // namespace f4m_1425e79b0

// @f4 0x1425e79f0
namespace f4m_1425e79f0 {
typedef bool (*HeapCompare)(void* left, void* right);

// std::_Adjust_heap<bnet::ConfigurationEntry**>  // src: PDB 1.10.155
void FUN_1425e79f0(void** heap, int64_t hole, int64_t count, void** value, HeapCompare compare)
{
    int64_t top = hole;
    int64_t child = hole * 2 + 2;
    int64_t parent;

    while (child < count) {
        if (compare(heap[child], heap[child - 1]))
            child--;
        heap[hole] = heap[child];
        hole = child;
        child = child * 2 + 2;
    }

    if (child == count) {
        heap[hole] = heap[count - 1];
        hole = count - 1;
    }

    parent = (hole - 1) / 2;
    while (top < hole && compare(heap[parent], *value)) {
        heap[hole] = heap[parent];
        hole = parent;
        parent = (parent - 1) / 2;
    }

    heap[hole] = *value;
}
}   // namespace f4m_1425e79f0

// @f4 0x1425e7bb0
namespace f4m_1425e7bb0 {
class SortedItem;

// Insertion-sorts [first, last) by less (the standard library's insertion sort for pointer ranges).
void FUN_1425e7bb0(SortedItem** first, SortedItem** last, bool (*less)(SortedItem*, SortedItem*)) {
    if (first != last) {
        for (SortedItem** next = first; ++next != last;) {
            SortedItem** next1 = next;
            SortedItem* value = *next;
            if (less(value, *first)) {
                std::move_backward(first, next, ++next1);
                *first = value;
            } else {
                for (SortedItem** first1 = next1; less(value, *--first1); next1 = first1) {
                    *next1 = *first1;
                }
                *next1 = value;
            }
        }
    }
}
}   // namespace f4m_1425e7bb0

// @f4 0x1425e7cb0
namespace f4m_1425e7cb0 {
struct SortedRecord;
typedef bool (*RecordLess)(const SortedRecord* entry, const SortedRecord* key);

SortedRecord* const* FUN_1425e7cb0(SortedRecord* const* first, SortedRecord* const* last,
                                   SortedRecord* const& key, RecordLess less)
{
    ptrdiff_t count = last - first;
    while (count > 0)
    {
        const ptrdiff_t half = count / 2;
        SortedRecord* const* middle = first + half;
        if (less(*middle, key))
        {
            first = middle + 1;
            count -= half + 1;
        }
        else
        {
            count = half;
        }
    }
    return first;
}
}   // namespace f4m_1425e7cb0

// @f4 0x1425e7d40
namespace f4m_1425e7d40 {
// Configuration entry managed by the Bethesda.net configuration heap.
struct ConfigurationEntry;

typedef bool (*PredFn)(ConfigurationEntry*, ConfigurationEntry*);

// Move the hole at _Hole toward _Bottom, then push _Val into it.
static void adjustHeap(ConfigurationEntry** first, __int64 hole, __int64 bottom,
                       ConfigurationEntry* val, PredFn pred)
{
    __int64 top = hole;
    __int64 idx = 2 * hole + 2;
    for (; idx < bottom; idx = 2 * idx + 2)
    {
        if (pred(first[idx], first[idx - 1]))
            --idx;
        first[hole] = first[idx];
        hole = idx;
    }
    if (idx == bottom)
    {
        first[hole] = first[bottom - 1];
        hole = bottom - 1;
    }
    for (__int64 parent = (hole - 1) / 2; top < hole; parent = (parent - 1) / 2)
    {
        if (!pred(first[parent], val))
            break;
        first[hole] = first[parent];
        hole = parent;
    }
    first[hole] = val;
}

// Rearrange the range [first, last) into a heap using the supplied predicate.
// src: PDB 1.10.155 (std::_Make_heap<ConfigurationEntry**, __int64, ...>)
void MakeConfigurationHeap(ConfigurationEntry** first, ConfigurationEntry** last,
                   bool (*pred)(ConfigurationEntry*, ConfigurationEntry*),
                   __int64* formalDiff, ConfigurationEntry** formalVal)
{
    __int64 bottom = last - first;
    for (__int64 hole = bottom / 2; hole > 0; )
    {
        --hole;
        ConfigurationEntry* val = first[hole];
        adjustHeap(first, hole, bottom, val, pred);
    }
}
}   // namespace f4m_1425e7d40

// @f4 0x1425e7e60
namespace f4m_1425e7e60 {
struct Item_1425e7e60;

typedef bool (*Less_1425e7e60)(Item_1425e7e60* left, Item_1425e7e60* right);

inline void Swap_1425e7e60(Item_1425e7e60*& left, Item_1425e7e60*& right)
{
    Item_1425e7e60* temp = left;
    left = right;
    right = temp;
}

// Sorts three items in place with the given ordering.
void FUN_1425e7e60(Item_1425e7e60** first, Item_1425e7e60** second, Item_1425e7e60** third, Less_1425e7e60 less)
{
    if (less(*second, *first))
    {
        Swap_1425e7e60(*second, *first);
    }
    if (less(*third, *second))
    {
        Swap_1425e7e60(*third, *second);
        if (less(*second, *first))
        {
            Swap_1425e7e60(*second, *first);
        }
    }
}
}   // namespace f4m_1425e7e60

// @f4 0x1425e7ee0
namespace f4m_1425e7ee0 {
typedef void* Predicate;
struct Entry;
typedef Entry* EP;
void FUN_1425e7e60(EP*, EP*, EP*, Predicate);
void FUN_1425e7ee0(EP* first, EP* middle, EP* last, Predicate pred) {
    if (40 < last-first) {
        ptrdiff_t step=(last-first+1)/8;
        FUN_1425e7e60(first,first+step,first+2*step,pred);
        FUN_1425e7e60(middle-step,middle,middle+step,pred);
        FUN_1425e7e60(last-2*step,last-step,last,pred);
        FUN_1425e7e60(first+step,middle,last-step,pred);
    } else FUN_1425e7e60(first,middle,last,pred);
}
}   // namespace f4m_1425e7ee0

// @f4 0x1425e7fd0
namespace f4m_1425e7fd0 {
// Copies [first, last) of 8-byte elements so the range ends at dest (overlap-safe); returns the new start.
uint64_t* FUN_1425e7fd0(uint64_t* first, uint64_t* last, uint64_t* dest)
{
    ptrdiff_t count = last - first;
    memmove(dest - count, first, count * sizeof(*first));
    return dest - count;
}
}   // namespace f4m_1425e7fd0
