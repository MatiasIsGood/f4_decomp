// src/f4staging/f4blk_140d40000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140d43170
namespace f4m_140d43170 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_140d43060(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_140d43170(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_140d43060(range, items, low, high);
        if (split != 0) {
            FUN_140d43170(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140d43170

// @f4 0x140d43440
namespace f4m_140d43440 {
extern "C" void* FUN_140f01910(void* a, void* b);
extern "C" char DAT_145ac6370;

struct Cls_140d43440 {
    void* unk00;
};

struct RefCounted_140d43440 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void* FUN_140d43440(Cls_140d43440* self)
{
    void* rax = self->unk00;
    void* rdx;
    if (rax != nullptr) {
        rdx = reinterpret_cast<uint8_t*>(rax) + 0x4c8;
    } else {
        rdx = nullptr;
    }
    void* rbx = FUN_140f01910(&DAT_145ac6370, rdx);
    void* rcx = self->unk00;
    if (rcx != nullptr) {
        RefCounted_140d43440* rc = reinterpret_cast<RefCounted_140d43440*>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return rbx;
}
}   // namespace f4m_140d43440

// @f4 0x140d434d0
namespace f4m_140d434d0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140d434d0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140d434d0

// @f4 0x140d43520
namespace f4m_140d43520 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140d43520(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140d43520

// @f4 0x140d43570
namespace f4m_140d43570 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140d43570(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140d43570

// @f4 0x140d435c0
namespace f4m_140d435c0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140d435c0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140d435c0

// @f4 0x140d43610
namespace f4m_140d43610 {
struct KeyPair {
    uint32_t first;
    uint32_t second;
};

struct KeyCollection {
    char prefix[8];
    const KeyPair* keys;
    char state[8];
    uint32_t count;
};

int FUN_140d43610(const KeyCollection* collection, const KeyPair* key, uint32_t start)
{
    int result = -1;
    for (uint32_t i = start; i < collection->count && result == -1; ++i) {
        const KeyPair& candidate = collection->keys[i];
        if (candidate.first == key->first && candidate.second == key->second)
            result = i;
    }
    return result;
}
}   // namespace f4m_140d43610

// @f4 0x140d43670
namespace f4m_140d43670 {
struct SearchArray
{
    uint8_t unknown000[0x8];
    uint32_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t first;
    uint32_t second;
};

int FUN_140d43670(SearchArray* array, const SearchValue* target)
{
    int found = -1;
    uint32_t index = 0;
    uint32_t count = array->count;
    if (count != 0)
    {
        uint64_t offset = 0;
        do
        {
            if (found != -1)
                break;
            uint32_t* entry = array->entries;
            if (entry[offset] == target->first && entry[offset + 1] == target->second)
                found = index;
            ++index;
            offset += 2;
        } while (index < count);
    }
    return found;
}
}   // namespace f4m_140d43670

// @f4 0x140d436d0
namespace f4m_140d436d0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140d41dc0(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_140d436d0(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140d41dc0(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140d436d0

// @f4 0x140d43740
namespace f4m_140d43740 {
class Visitor
{
public:
    uint32_t FUN_140d41ab0(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t FUN_140d43740(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::FUN_140d43740(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->FUN_140d41ab0(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140d43740

// @f4 0x140d437c0
namespace f4m_140d437c0 {
class Visitor
{
public:
    uint32_t FUN_140d41c00(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t FUN_140d437c0(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::FUN_140d437c0(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->FUN_140d41c00(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140d437c0

// @f4 0x140d43840
namespace f4m_140d43840 {
struct BSFixedString {
    void* data;
};

const char* FUN_141b41fe0(BSFixedString** str);
void FUN_14011d180(const char* text);

struct StringArray : BSTArrayHeapAllocator, BSTArrayBase {
};

class StringOwner {
public:
    int Process();

    StringArray strings;
};

int StringOwner::Process()
{
    BSFixedString** it = 0;
    if (strings.size)
        it = static_cast<BSFixedString**>(strings.data);
    BSFixedString** end = 0;
    if (strings.size)
        end = static_cast<BSFixedString**>(strings.data) + strings.size;
    for (; it != end; ++it) {
        FUN_14011d180(FUN_141b41fe0(it));
    }
    return 1;
}
}   // namespace f4m_140d43840

// @f4 0x140d43890
namespace f4m_140d43890 {
extern "C" int FUN_1400fcf10(void* self);
extern "C" int FUN_1400fcf00(void* self);
extern "C" int FUN_1403c2110(void* self);

struct Cls_140d43890 {
    uint8_t unk00[0x60];
    void** unk60;
    void** unk68;
};

extern "C" int FUN_140d43890(Cls_140d43890* self, int** out)
{
    uint32_t i = 0;
    if (FUN_1400fcf10(self) != 0) {
        do {
            void* p = self->unk60[i];
            if (p != nullptr) {
                int* counter = *out;
                *counter += FUN_1403c2110(p);
            }
            ++i;
        } while (i < static_cast<uint32_t>(FUN_1400fcf10(self)));
    }
    uint32_t j = 0;
    if (FUN_1400fcf00(self) != 0) {
        do {
            void* p = self->unk68[j];
            if (p != nullptr) {
                int* counter = *out;
                *counter += FUN_1403c2110(p);
            }
            ++j;
        } while (j < static_cast<uint32_t>(FUN_1400fcf00(self)));
    }
    return 1;
}
}   // namespace f4m_140d43890

// @f4 0x140d439f0
namespace f4m_140d439f0 {
class Sink
{
public:
    virtual bool unknown000(uint32_t* value);
};

struct Source
{
    uint8_t unknown000[0x40];
    uint32_t* values;
    uint8_t unknown048[0x8];
    uint32_t count;
};

void FUN_140d439f0(Source* object, Sink* sink)
{
    bool keepGoing = true;
    for (uint32_t index = 0; index < object->count && keepGoing; ++index)
    {
        uint32_t value = object->values[index];
        keepGoing = sink->unknown000(&value);
    }
}
}   // namespace f4m_140d439f0

// @f4 0x140d43af0
namespace f4m_140d43af0 {
struct HandleRef_140d43af0
{
    virtual void Reserved();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Object_140d43af0
{
    char pad00[0x20];
    HandleRef_140d43af0 handleRef;      // 0x20
};

struct Smart_140d43af0
{
    Object_140d43af0* ptr;
};

extern void* DAT_1458d3300;

void* FUN_140d43440(Smart_140d43af0* arg);

void FUN_140d43af0(Smart_140d43af0* self)
{
    if (!DAT_1458d3300)
    {
        Object_140d43af0* obj = self->ptr;
        if (obj)
            _InterlockedIncrement(&obj->handleRef.refCount);
        Smart_140d43af0 copy;
        copy.ptr = obj;
        DAT_1458d3300 = FUN_140d43440(&copy);
    }
    Object_140d43af0* obj = self->ptr;
    if (obj)
    {
        HandleRef_140d43af0* ref = &obj->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace f4m_140d43af0

// @f4 0x140d43b60
namespace f4m_140d43b60 {
extern unsigned char DAT_145ac61d0[];
extern void* DAT_145a6bda0;
void* FUN_141b62e60(void*, int);

void FUN_140d43b60(int apArg1)
{
    if (DAT_145a6bda0 == 0)
    {
        DAT_145a6bda0 = FUN_141b62e60(DAT_145ac61d0, apArg1);
    }
}
}   // namespace f4m_140d43b60

// @f4 0x140d43b90
namespace f4m_140d43b90 {
extern unsigned char DAT_145ac61d0[];
extern void* DAT_145a6bda0;
void* FUN_141b62e60(void*, int);

void FUN_140d43b90(int apArg1)
{
    if (DAT_145a6bda0 == 0)
    {
        DAT_145a6bda0 = FUN_141b62e60(DAT_145ac61d0, apArg1);
    }
}
}   // namespace f4m_140d43b90

// @f4 0x140d43bc0
namespace f4m_140d43bc0 {
extern void* DAT_1458d0780;
extern unsigned char DAT_145ac61f0[];

void* FUN_141b20510(void*, uint32_t);

void FUN_140d43bc0(uint8_t value)
{
    if (DAT_1458d0780 == 0) {
        DAT_1458d0780 = FUN_141b20510(DAT_145ac61f0, value);
    }
}
}   // namespace f4m_140d43bc0

// @f4 0x140d43bf0
namespace f4m_140d43bf0 {
extern void* DAT_1458d0780;
extern unsigned char DAT_145ac61f0[];

void* FUN_141b20510(void*, uint32_t);

void FUN_140d43bf0(uint8_t value)
{
    if (DAT_1458d0780 == 0) {
        DAT_1458d0780 = FUN_141b20510(DAT_145ac61f0, value);
    }
}
}   // namespace f4m_140d43bf0

// @f4 0x140d43c20
namespace f4m_140d43c20 {
// Private type for FUN_140d43c20 (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool FUN_140d43c20(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace f4m_140d43c20

// @f4 0x140d43c80
namespace f4m_140d43c80 {
struct BSTEventSinkBGSFootstepEvent;  // BSTEventSink<BGSFootstepEvent>

// BSTArray<BSTEventSink<BGSFootstepEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSFootstepEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBGSFootstepEventPtrArray& array, BSTEventSinkBGSFootstepEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSFootstepEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140d43c80

// @f4 0x140d43ce0
namespace f4m_140d43ce0 {
struct BSTEventSinkMainStatus_StageEvent;  // BSTEventSink<MainStatus::StageEvent>

// BSTArray<BSTEventSink<MainStatus::StageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMainStatus_StageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MainStatus::StageEvent>*, BSTEventSink<MainStatus::StageEvent>*>: tells whether two items are the same.
struct BSTEventSinkMainStatus_StageEventEqualFunctor {
    bool operator()(const BSTEventSinkMainStatus_StageEvent* a, const BSTEventSinkMainStatus_StageEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkMainStatus_StageEventPtrArray& array, BSTEventSinkMainStatus_StageEvent*& key, BSTEventSinkMainStatus_StageEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMainStatus_StageEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140d43ce0

// @f4 0x140d43d40
namespace f4m_140d43d40 {
struct BSTEventSinkMainStatus_StageEvent;  // BSTEventSink<MainStatus::StageEvent>

// BSTArray<BSTEventSink<MainStatus::StageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMainStatus_StageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkMainStatus_StageEventPtrArray& array, BSTEventSinkMainStatus_StageEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMainStatus_StageEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140d43d40

// @f4 0x140d43da0
namespace f4m_140d43da0 {
struct Entry
{
    uint32_t first;
    uint32_t second;
};

struct SearchArray
{
    uint8_t unknown000[0x8];
    Entry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

bool FUN_140d43da0(SearchArray* array, Entry* target)
{
    uint32_t count = array->count;
    int found = -1;
    uint32_t index = 0;
    if (count != 0)
    {
        do
        {
            if (found != -1)
                break;
            if (array->entries[index].first == target->first &&
                array->entries[index].second == target->second)
                found = (int)index;
            ++index;
        } while (index < count);
    }
    return found != -1;
}
}   // namespace f4m_140d43da0

// @f4 0x140d43e00
namespace f4m_140d43e00 {
struct Entry
{
    uint32_t first;
    uint32_t second;
};

struct SearchArray
{
    uint8_t unknown000[0x8];
    Entry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

bool FUN_140d43e00(SearchArray* array, Entry* target)
{
    uint32_t count = array->count;
    int found = -1;
    uint32_t index = 0;
    if (count != 0)
    {
        do
        {
            if (found != -1)
                break;
            if (array->entries[index].first == target->first &&
                array->entries[index].second == target->second)
                found = (int)index;
            ++index;
        } while (index < count);
    }
    return found != -1;
}
}   // namespace f4m_140d43e00

// @f4 0x140d43e60
namespace f4m_140d43e60 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void FUN_140d43e60(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140d43e60

// @f4 0x140d43f20
namespace f4m_140d43f20 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void FUN_140d43f20(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140d43f20

// @f4 0x140d43fe0
namespace f4m_140d43fe0 {
struct Manager140d43fe0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140d43fe0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140d43fe0* DAT_145a642f8;
extern Source140d43fe0* DAT_1458cec18;
extern char DAT_145a64400[];
Manager140d43fe0* FUN_140a56e00(void* storage, void* source);
void FUN_140d50940(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140d43fe0(void* item)
{
    Manager140d43fe0* manager = DAT_145a642f8;
    if (manager == NULL)
    {
        manager = FUN_140a56e00(DAT_145a64400, DAT_1458cec18->data);
        DAT_145a642f8 = manager;
    }
    FUN_140d50940(manager->items, item);
}
}   // namespace f4m_140d43fe0
