// src/f4staging/f4blk_140380000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "TESForm.h"

// @f4 0x140384080
namespace f4m_140384080 {
struct ScatterTableEntry140384080
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140384080* next;
};

struct ScatterTable140384080
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140384080* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_140384080(ScatterTable140384080* table, ScatterTableEntry140384080* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140384080* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140384080* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140384080* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140384080

// @f4 0x140384150
namespace f4m_140384150 {
struct ScatterTableEntry140384150
{
    uint32_t key;
    ScatterTableEntry140384150* next;
};

struct ScatterTable140384150
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140384150* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_140384150(ScatterTable140384150* table, ScatterTableEntry140384150* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140384150* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140384150* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140384150* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140384150

// @f4 0x140384380
namespace f4m_140384380 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140384380Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Unknown140384380Array;

bool FUN_141b10f40(BSTArrayBase* base, Unknown140384380Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void FUN_14038ca20(Unknown140384380Array* array, uint32_t count);

// A pair of 32-bit values.
struct Unknown140384380Item {
    Unknown140384380Item(const Unknown140384380Item& other) : first(other.first), second(other.second) {}
    Unknown140384380Item& operator=(const Unknown140384380Item& other)
    {
        if (&other != this) {
            first = other.first;
            second = other.second;
        }
        return *this;
    }

    uint32_t first;
    uint32_t second;
};

// A position in an array.
template <class T>
class Unknown140384380Iterator {
public:
    explicit Unknown140384380Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140384380Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140384380Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pairs on the heap allocator.
class Unknown140384380Array {
public:
    typedef Unknown140384380Item Item;

    Item* Data() const { return static_cast<Item*>(allocator.data); }

    Unknown140384380Iterator<Item> begin() const
    {
        Item* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown140384380Iterator<Item>(first);
    }
    Unknown140384380Iterator<Item> end() const
    {
        Item* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown140384380Iterator<Item>(last);
    }

    void Push(const Item& item)
    {
        Unknown140384380Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) Item(item);
        }
    }

    bool CopyTo(Unknown140384380Array& other) const;

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies this array into the other one, growing the other one when it is shorter.
bool Unknown140384380Array::CopyTo(Unknown140384380Array& other) const
{
    if (other.base.size >= base.size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            other.Data()[i++] = item;
        }
        FUN_14038ca20(&other, base.size);
        return true;
    }
    if (other.allocator.capacity < base.size) {
        Unknown140384380Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &other.allocator;
        if (!FUN_141b10f40(&other.base, functor, other.allocator.capacity, base.size, 8)) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = other.base.size;
    for (auto& item : *this) {
        if (i < count) {
            other.Data()[i++] = item;
        } else {
            other.Push(item);
        }
    }
    return true;
}
}   // namespace f4m_140384380

// @f4 0x140384520
namespace f4m_140384520 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140384520Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown140384520Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown140384520Iterator {
public:
    explicit Unknown140384520Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140384520Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140384520Iterator& other) const { return item != other.item; }

    T* item;
};

// An item of the array: one 32-bit value.
struct Unknown140384520Item {
    Unknown140384520Item(const Unknown140384520Item& other) : value(other.value) {}
    Unknown140384520Item& operator=(const Unknown140384520Item& other)
    {
        value = other.value;
        return *this;
    }

    uint32_t value;
};

// A BSTArray of 32-bit values on the heap allocator.
class Unknown140384520 {
public:
    Unknown140384520Iterator<const Unknown140384520Item> begin() const
    {
        const Unknown140384520Item* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown140384520Iterator<const Unknown140384520Item>(first);
    }
    Unknown140384520Iterator<const Unknown140384520Item> end() const
    {
        const Unknown140384520Item* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown140384520Iterator<const Unknown140384520Item>(last);
    }

    Unknown140384520Item* Data() const { return static_cast<Unknown140384520Item*>(allocator.data); }
    Unknown140384520Item& operator[](uint32_t index) const { return Data()[index]; }

    void FUN_140029ca0(uint32_t count);

    void Push(const Unknown140384520Item& item)
    {
        Unknown140384520Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 4);
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (Data() + index) Unknown140384520Item(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies source into dest, reusing dest's items and growing its block first when it is too small; false when the
// block could not grow.
bool FUN_140384520(const Unknown140384520& source, Unknown140384520& dest)
{
    if (dest.base.size >= source.base.size) {
        uint32_t i = 0;
        for (auto& item : source) {
            dest[i++] = item;
        }
        dest.FUN_140029ca0(source.base.size);
        return true;
    }
    if (dest.allocator.capacity < source.base.size) {
        Unknown140384520Functor functor;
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
}   // namespace f4m_140384520

// @f4 0x1403846b0
namespace f4m_1403846b0 {
struct BSTEventSinkLocationCleared_Event;  // BSTEventSink<LocationCleared::Event>

// BSTArray<BSTEventSink<LocationCleared::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationCleared_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<LocationCleared::Event>*, BSTEventSink<LocationCleared::Event>*>: tells whether two items are the same.
struct BSTEventSinkLocationCleared_EventEqualFunctor {
    bool operator()(const BSTEventSinkLocationCleared_Event* a, const BSTEventSinkLocationCleared_Event* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_1403846b0(BSTEventSinkLocationCleared_EventPtrArray& array, BSTEventSinkLocationCleared_Event*& key, uint32_t start, BSTEventSinkLocationCleared_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkLocationCleared_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1403846b0

// @f4 0x140384700
namespace f4m_140384700 {
struct BSTEventSinkLocationCleared_Event;  // BSTEventSink<LocationCleared::Event>

// BSTArray<BSTEventSink<LocationCleared::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationCleared_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_140384700(BSTEventSinkLocationCleared_EventPtrArray& array, BSTEventSinkLocationCleared_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkLocationCleared_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140384700

// @f4 0x140384750
namespace f4m_140384750 {
struct BSTEventSinkLocationLinked_Event;  // BSTEventSink<LocationLinked::Event>

// BSTArray<BSTEventSink<LocationLinked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationLinked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<LocationLinked::Event>*, BSTEventSink<LocationLinked::Event>*>: tells whether two items are the same.
struct BSTEventSinkLocationLinked_EventEqualFunctor {
    bool operator()(const BSTEventSinkLocationLinked_Event* a, const BSTEventSinkLocationLinked_Event* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_140384750(BSTEventSinkLocationLinked_EventPtrArray& array, BSTEventSinkLocationLinked_Event*& key, uint32_t start, BSTEventSinkLocationLinked_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkLocationLinked_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140384750

// @f4 0x1403847a0
namespace f4m_1403847a0 {
struct BSTEventSinkLocationLinked_Event;  // BSTEventSink<LocationLinked::Event>

// BSTArray<BSTEventSink<LocationLinked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationLinked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_1403847a0(BSTEventSinkLocationLinked_EventPtrArray& array, BSTEventSinkLocationLinked_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkLocationLinked_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1403847a0

// @f4 0x1403847f0
namespace f4m_1403847f0 {
struct Entry
{
    uint32_t first;
    uint32_t second;
};

struct SearchArray
{
    Entry* entries;
    uint8_t unknown008[8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t first;
    uint32_t second;
};

int FUN_1403847f0(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int found = -1;
    for (uint64_t index = startIndex; startIndex < count; ++startIndex, ++index)
    {
        if (found != -1)
            break;
        Entry* entry = &object->entries[index];
        if (entry->first == target->first && entry->second == target->second)
            found = (int)startIndex;
    }
    return found;
}
}   // namespace f4m_1403847f0

// @f4 0x140384850
namespace f4m_140384850 {
struct Entry_140384850 {
    uint64_t key;
    uint32_t value;
    uint32_t pad0c;
};

struct Container_140384850 {
    Entry_140384850* data;
    uint64_t unk08;
    uint32_t size;
};

extern "C" uint32_t FUN_140384850(Container_140384850* self, const Entry_140384850* key, uint32_t start)
{
    uint32_t count = self->size;
    uint32_t idx = 0xFFFFFFFFU;
    uint32_t i = start;
    if (start < count) {
        uint64_t offset = static_cast<uint64_t>(start) << 4;
        do {
            if (idx != 0xFFFFFFFFU) {
                break;
            }
            Entry_140384850* data = self->data;
            if (data[i].key == key->key && data[i].value == key->value) {
                idx = i;
            }
            ++i;
            offset += 0x10;
        } while (i < count);
    }
    return idx;
}
}   // namespace f4m_140384850

// @f4 0x1403848a0
namespace f4m_1403848a0 {
// A 16-byte key.
struct Key_1403848a0
{
    uint64_t first;  // 0x00
    uint32_t second; // 0x08
    uint32_t unk0C;
};

struct List_1403848a0
{
    uint32_t FUN_1403848a0(const Key_1403848a0& key) const;

    Key_1403848a0* keys;  // 0x00
    uint64_t       unk08;
    uint32_t       count; // 0x10
};

// The index of the key, or 0xFFFFFFFF.
uint32_t List_1403848a0::FUN_1403848a0(const Key_1403848a0& key) const
{
    uint32_t found = 0xFFFFFFFF;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i)
    {
        if (keys[i].first == key.first && keys[i].second == key.second)
        {
            found = i;
        }
    }
    return found;
}
}   // namespace f4m_1403848a0

// @f4 0x1403848f0
namespace f4m_1403848f0 {
struct Entry {
    void* node;
    uint32_t count;
};

struct Cursor {
    void* node;
    uint32_t count;
};

struct Visitor;

int FUN_140382ce0(Visitor* visitor, Cursor* cursor);

struct VisitClosure {
    Cursor* cursor;
    int* result;
    Visitor* visitor;

    int operator()(Entry& entry) const
    {
        cursor->node = entry.node;
        cursor->count = entry.count;
        *result = FUN_140382ce0(visitor, cursor);
        return *result;
    }
};

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    Entry* begin() { Entry* first = 0; if (size) first = static_cast<Entry*>(data); return first; }
    Entry* end() { Entry* last = 0; if (size) last = static_cast<Entry*>(data) + size; return last; }

    int FUN_1403848f0(VisitClosure& closure);
};

// Visits every entry through the closure until the visitor stops.
int EntryArray::FUN_1403848f0(VisitClosure& closure)
{
    int result = 1;
    for (Entry& entry : *this) {
        result = closure(entry);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1403848f0

// @f4 0x140384980
#pragma push_macro("TESFile_140384980")
#pragma push_macro("TESForm_140384980")
namespace f4m_140384980 {
// addr: 0x140384980
// src: public symbol name, PC_PDB_2019 0x140384980
// BSTArray<BGSLocationRefType*,BSTArrayHeapAllocator>::ForEach with the form-ID check lambda

#define TESForm_140384980 TESForm
#define TESFile_140384980 TESFile

class TESFile_140384980;

class TESForm_140384980
{
public:
    TESFile_140384980* GetFile(int aiIndex);
    static void AddCompileIndex(uint32_t& auiFormID, TESFile_140384980* apFile);
};

class BGSLocationRefType_140384980;

enum ForEachResult_140384980
{
    kStop_140384980 = 0,
    kContinue_140384980 = 1
};

struct LocationRefLambda_140384980
{
    TESForm_140384980** ppForm;                                 // 0x00
    bool* pbContinue;                                           // 0x08
    uint32_t* puiFormID;                                        // 0x10

    ForEachResult_140384980 operator()(BGSLocationRefType_140384980* apRefType) const
    {
        uint32_t uiFormID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(apRefType));
        TESForm_140384980::AddCompileIndex(uiFormID, (*ppForm)->GetFile(-1));
        *pbContinue = (uiFormID != *puiFormID);
        return *pbContinue ? kContinue_140384980 : kStop_140384980;
    }
};

struct RefTypeArray_140384980 : public BSTArrayHeapAllocator, public BSTArrayBase
{
    struct iterator_140384980
    {
        BGSLocationRefType_140384980** p;
        BGSLocationRefType_140384980*& operator*() const { return *p; }
        iterator_140384980& operator++() { ++p; return *this; }
        bool operator!=(BGSLocationRefType_140384980** o) const { return p != o; }
    };
    iterator_140384980 begin()
    {
        iterator_140384980 r;
        r.p = size == 0 ? 0 : static_cast<BGSLocationRefType_140384980**>(data);
        return r;
    }
    BGSLocationRefType_140384980** end()
    {
        return size == 0 ? 0 : static_cast<BGSLocationRefType_140384980**>(data) + size;
    }

    ForEachResult_140384980 FUN_140384980(const LocationRefLambda_140384980& arFunctor);
};

ForEachResult_140384980 RefTypeArray_140384980::FUN_140384980(const LocationRefLambda_140384980& arFunctor)
{
    iterator_140384980 it = begin();
    BGSLocationRefType_140384980** itEnd = end();
    ForEachResult_140384980 eResult = kContinue_140384980;
    for (; it != itEnd; ++it)
    {
        eResult = arFunctor(*it);
        if (eResult != kContinue_140384980)
            break;
    }
    return eResult;
}
}   // namespace f4m_140384980
#pragma pop_macro("TESFile_140384980")
#pragma pop_macro("TESForm_140384980")

// @f4 0x140384a40
namespace f4m_140384a40 {
struct Entry {
    uint64_t first;
    uint32_t second;
};

struct EntryArray {
    Entry* entries;
    uint32_t pad8;
    uint32_t padc;
    uint32_t count;
};

struct Out {
    Entry* cur;
    int* result;
    void* target;
};

extern "C" int FUN_140388a30(void* target, Entry* e);

int FUN_140384a40(EntryArray* arr, Out* holder)
{
    Entry* end = nullptr;
    Entry* it = nullptr;
    if (arr->count != 0) {
        it = arr->entries;
        end = it + arr->count;
    }
    int r = 1;
    while (it != end) {
        holder->cur->first = it->first;
        holder->cur->second = it->second;
        *holder->result = FUN_140388a30(holder->target, holder->cur);
        r = *holder->result;
        if (r != 1)
            break;
        ++it;
    }
    return r;
}
}   // namespace f4m_140384a40

// @f4 0x140384ad0
namespace f4m_140384ad0 {
struct IdArray_140384ad0
{
    uint32_t* data;          
    uint64_t unk08;          
    uint32_t count;          

    uint32_t* begin() const
    {
        if (!count)
            return 0;
        return data;
    }
    uint32_t* end() const
    {
        if (!count)
            return 0;
        return data + count;
    }
};

struct GameObject_140384ad0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void* unk198();
};

struct Holder_140384ad0
{
    uint8_t unk00[0x78];     
    void* item;              
};

extern void* DAT_145a73360;
extern void* DAT_1458d0888;

GameObject_140384ad0* FUN_140152c90(uint32_t id);
void FUN_140cdc9b0(void* global, uint32_t id);
void FUN_14018bf80(void* global, GameObject_140384ad0* object, void* item);

int FUN_140384ad0(IdArray_140384ad0* array, Holder_140384ad0** holder)
{
    uint32_t* it = array->begin();
    uint32_t* last = array->end();
    for (; it != last; ++it)
    {
        uint32_t id = *it;
        GameObject_140384ad0* object = FUN_140152c90(id);
        if (object == 0)
        {
            FUN_140cdc9b0(DAT_145a73360, id);
            object = FUN_140152c90(id);
            if (object == 0)
                continue;
        }
        if (object->unk198() == 0)
            continue;
        FUN_14018bf80(DAT_1458d0888, object, (*holder)->item);
    }
    return 1;
}
}   // namespace f4m_140384ad0

// @f4 0x140384b90
#pragma push_macro("BGSLocation_140384b90")
#pragma push_macro("TESQuest_140384b90")
#pragma push_macro("begin_140384b90")
#pragma push_macro("end_140384b90")
namespace f4m_140384b90 {
// addr: 0x140384b90
// src: public symbol name, PC_PDB_2019 0x140384b90
// BSTArray<BSTTuple<BGSLocationRefType*,unsigned int>,BSTArrayHeapAllocator>::ForEach
// with the lambda that checks a location ref type against reserved, disabled and dead refs

#define TESQuest_140384b90 TESQuest
#define BGSLocation_140384b90 BGSLocation

class TESQuest_140384b90
{
public:
    static bool IsFormReserved(uint32_t auiFormID);
};

class BGSLocation_140384b90
{
public:
    static bool IsRefDisabled(uint32_t auiFormID);
    static bool IsRefDead(uint32_t auiFormID);
};

class BGSLocationRefType_140384b90;

struct BSTTuple_140384b90
{
    BGSLocationRefType_140384b90* pType;                         // 0x00
    uint32_t uiFormID;                                           // 0x08
    uint32_t pad;                                                // 0x0c
};

struct Captures_140384b90
{
    BGSLocationRefType_140384b90** ppType;                       // 0x00
    bool* pbFound;                                               // 0x08
    int** ppCount;                                               // 0x10
};

enum ForEachResult_140384b90
{
    kStop_140384b90 = 0,
    kContinue_140384b90 = 1
};

#define begin_140384b90(p) ((p)->size == 0 ? 0 : static_cast<BSTTuple_140384b90*>((p)->data))
#define end_140384b90(p) ((p)->size == 0 ? 0 : static_cast<BSTTuple_140384b90*>((p)->data) + (p)->size)

struct RefTypeLambda_140384b90
{
    BSTTuple_140384b90* pCur;                                    // 0x00
    ForEachResult_140384b90* pResult;                            // 0x08
    Captures_140384b90* pCaptures;                               // 0x10
};

struct RefTypeArray_140384b90 : public BSTArrayHeapAllocator, public BSTArrayBase
{
    struct iterator_140384b90
    {
        BSTTuple_140384b90* p;
        BSTTuple_140384b90& operator*() const { return *p; }
        iterator_140384b90& operator++() { ++p; return *this; }
        bool operator!=(BSTTuple_140384b90* o) const { return p != o; }
    };

};

ForEachResult_140384b90 FUN_140384b90(const RefTypeArray_140384b90* apArray, const RefTypeLambda_140384b90* apFunctor)
{
    RefTypeArray_140384b90::iterator_140384b90 it;
    it.p = begin_140384b90(const_cast<RefTypeArray_140384b90*>(apArray));
    BSTTuple_140384b90* itEnd = end_140384b90(const_cast<RefTypeArray_140384b90*>(apArray));
    ForEachResult_140384b90 eResult = kContinue_140384b90;
    for (; it != itEnd; ++it)
    {
        apFunctor->pCur->pType = (*it).pType;
        apFunctor->pCur->uiFormID = (*it).uiFormID;
        Captures_140384b90* pCap = apFunctor->pCaptures;
        if (apFunctor->pCur->pType == *pCap->ppType)
        {
            uint32_t uiFormID = apFunctor->pCur->uiFormID;
            if (!TESQuest::IsFormReserved(uiFormID) &&
                !BGSLocation::IsRefDisabled(uiFormID) &&
                !BGSLocation::IsRefDead(uiFormID))
                *pCap->pbFound = true;
            if (*pCap->ppCount)
                ++**pCap->ppCount;
        }
        *apFunctor->pResult = (*pCap->pbFound && !*pCap->ppCount) ? kStop_140384b90 : kContinue_140384b90;
        eResult = *apFunctor->pResult;
        if (eResult != kContinue_140384b90)
            break;
    }
    return eResult;
}
}   // namespace f4m_140384b90
#pragma pop_macro("BGSLocation_140384b90")
#pragma pop_macro("TESQuest_140384b90")
#pragma pop_macro("begin_140384b90")
#pragma pop_macro("end_140384b90")

// @f4 0x140384cb0
namespace f4m_140384cb0 {
// BSTArray<unsigned int, BSTArrayHeapAllocator>::ForEach, the form of it that
// demotes every reference still loaded: the array holds form IDs, each ID is
// resolved to its form and a reference that reports one is demoted.

class BGSDynamicPersistenceManager;

// The first seven vtable slots of a form, inherited from its base component.
// src: CommonLibF4 BaseFormComponent
class FormBase_140384cb0 {
public:
    virtual void Dtor();
    virtual void DeletingDtor();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void UnknownSlot04();
    virtual void UnknownSlot05();
    virtual void CopyComponent();
};

// The form vtable up to slot 0x198, the constant IsReference() the loop tests.
// src: CommonLibF4 TESForm
class TESForm_140384cb0 : public FormBase_140384cb0 {
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load();
    virtual bool LoadPartial();
    virtual bool LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual bool FindInFileFast();
    virtual bool CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual bool GetKnown();
    virtual bool GetRandomAnim();
    virtual bool GetPlayable();
    virtual bool IsHeadingMarker();
    virtual bool IsHeadtrackMarker();
    virtual bool GetDangerous();
    virtual bool QHasCurrents();
    virtual bool GetObstacle();
    virtual bool QIsLODLandObject();
    virtual bool GetOnLocalMap();
    virtual bool GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual bool GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual bool IsBoundObject();
    virtual bool IsObject();
    virtual bool IsMagicItem();
    virtual bool IsWater();
    virtual void* IsReference();
    virtual const void* IsReference() const;
};

// The closure the loop runs with; it captured one pointer.  src: PDB 1.10.155
struct DemoteFunctor_140384cb0 {
    void* owner;  // 0
};

// A dynamic array of form IDs: the heap block at 0, the count at 0x10.
// src: PDB 1.10.155 BSTArray<unsigned int, BSTArrayHeapAllocator>
struct FormIDArray_140384cb0 : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t* begin() {
        if (size == 0)
            return nullptr;
        return static_cast<uint32_t*>(data);
    }

    uint32_t* end() {
        uint32_t* p = nullptr;
        if (size != 0)
            p = static_cast<uint32_t*>(data) + size;
        return p;
    }
};

// The persistence manager, reached through its only instance.  src: PDB 1.10.155
extern BGSDynamicPersistenceManager* DAT_1458d0888;

extern TESForm_140384cb0* FUN_140152c90(uint32_t formID);                                             // src: PDB 1.10.155 TESForm::GetFormByNumericID
extern void FUN_14018c160(BGSDynamicPersistenceManager* manager, TESForm_140384cb0* form, void* owner, bool force);  // src: PDB 1.10.155 BGSDynamicPersistenceManager::DemoteReference

// src: PC_PDB_2019 0x140384cb0
int32_t FUN_140384cb0(FormIDArray_140384cb0* array, const DemoteFunctor_140384cb0* functor) {
    for (uint32_t* it = array->begin(), *itEnd = array->end(); it != itEnd; ++it) {
        TESForm_140384cb0* form = FUN_140152c90(*it);
        if (form != nullptr && form->IsReference() != nullptr) {
            FUN_14018c160(DAT_1458d0888, form, functor->owner, false);
        }
    }
    return 1;
}
}   // namespace f4m_140384cb0

// @f4 0x140384d40
namespace f4m_140384d40 {
// addr: 0x140384d40
// src: public symbol name, PC_PDB_2019 0x140384d40

namespace BSCRC32
{
    void GenerateCRC(uint32_t& auiCRC, uint32_t auiValue, uint32_t auiSeed) throw();
}

extern "C" bool FUN_14038c720(void* apTable, const uint32_t& akKey, const uint32_t& akValue) throw();

struct TableEntry_140384d40
{
    uint32_t key;
    uint32_t value;
    TableEntry_140384d40* next;
};

struct TableBase_140384d40
{
    char reserved0[4];
    uint32_t bucketCount;
    char reserved1[8];
    TableEntry_140384d40* endEntry;
    char reserved2[8];
    TableEntry_140384d40* buckets;
};

struct Table_140384d40
{
    void* allocator;
    TableBase_140384d40 base;
};

struct Functor_140384d40
{
    Table_140384d40* table;
};

struct Tuple_140384d40
{
    uint32_t first;
    uint32_t second;
};

struct Array_140384d40 : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

int FUN_140384d40(const Array_140384d40* apArray, const Functor_140384d40& arFunctor)
{
    Tuple_140384d40* it = apArray->size == 0 ? 0 : static_cast<Tuple_140384d40*>(apArray->data);
    Tuple_140384d40* itEnd = apArray->size == 0 ? 0 : static_cast<Tuple_140384d40*>(apArray->data) + apArray->size;
    for (; it != itEnd; ++it)
    {
        {
            Table_140384d40* pTable = arFunctor.table;
            uint32_t uiCRC;
            BSCRC32::GenerateCRC(uiCRC, it->first, 0);
            TableEntry_140384d40* pBuckets = pTable->base.buckets;
            if (pBuckets)
            {
                uint32_t uiIndex = (pTable->base.bucketCount - 1) & uiCRC;
                TableEntry_140384d40* pEntry = &pBuckets[uiIndex];
                if (pEntry && pEntry->next)
                {
                    uint32_t uiKey = it->first;
                    do
                    {
                        if (pEntry->key == uiKey)
                        {
                            FUN_14038c720(&arFunctor.table->base, it->second, it->second);
                            goto advance;
                        }
                        pEntry = pEntry->next;
                    } while (pEntry && pEntry != pTable->base.endEntry);
                }
            }
        }
        {
            Table_140384d40* pTable = arFunctor.table;
            uint32_t uiCRC;
            BSCRC32::GenerateCRC(uiCRC, it->second, 0);
            TableEntry_140384d40* pBuckets = pTable->base.buckets;
            if (pBuckets)
            {
                uint32_t uiIndex = (pTable->base.bucketCount - 1) & uiCRC;
                TableEntry_140384d40* pEntry = &pBuckets[uiIndex];
                if (pEntry && pEntry->next)
                {
                    uint32_t uiKey = it->second;
                    do
                    {
                        if (pEntry->key == uiKey)
                        {
                            FUN_14038c720(&arFunctor.table->base, it->first, it->first);
                            break;
                        }
                        pEntry = pEntry->next;
                    } while (pEntry && pEntry != pTable->base.endEntry);
                }
            }
        }
    advance: ;
    }
    return 1;
}
}   // namespace f4m_140384d40

// @f4 0x140384e50
namespace f4m_140384e50 {
void FUN_1403851a0(void* self, void** value);

void FUN_140384e50(void* self, void* value)
{
    void* saved = value;
    FUN_1403851a0((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140384e50

// @f4 0x140384ee0
namespace f4m_140384ee0 {
enum ENUM_FORM_ID {};
namespace BSContainer {enum ForEachResult {Stop,Continue};}
 class BGSLocation;
class TESQuest:public TESForm {public:BGSLocation* NonDormantLocation()const{return *reinterpret_cast<BGSLocation*const*>(reinterpret_cast<const char*>(this)+216);}void SetWantDormant(bool);};
class WakeLocationQuests {public:BGSLocation* location;};template<class T>class BSTArrayConstIterator {const T* item;public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T*p):item(p){}const T& operator*()const{return *item;}bool operator!=(const T*end)const{return item!=end;}BSTArrayConstIterator& operator++(){++item;return *this;}};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}const T*end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}};
class TESDataHandler {public:
 const BSTArray<TESForm*>& Forms(ENUM_FORM_ID type)const{return reinterpret_cast<const BSTArray<TESForm*>*>(reinterpret_cast<const char*>(this)+104)[type];}
 template<class F>void ForEachFormOfType(ENUM_FORM_ID,const F&);
};
// src: PC_PDB_2019 0x140384ee0
// lambda_765fab1f215d6c99b4bdf070f7c880b2 capture equivalent WakeLocationQuests.
template<>void TESDataHandler::ForEachFormOfType<WakeLocationQuests>(ENUM_FORM_ID type,const WakeLocationQuests&functor){
 auto callback=[&functor](TESForm*form)->BSContainer::ForEachResult {
  TESQuest*quest=static_cast<TESQuest*>(form);
  if(quest&&quest->NonDormantLocation()==functor.location)quest->SetWantDormant(false);
  return BSContainer::Continue;
 };
 const BSTArray<TESForm*>& forms=Forms(type);BSTArrayConstIterator<TESForm*> current=forms.begin();TESForm*const*finish=forms.end();
 for(;current!=finish;++current){if(callback(*current)==BSContainer::Stop)break;}
}
}   // namespace f4m_140384ee0

// @f4 0x140384f60
namespace f4m_140384f60 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI; layout src: modding community (TESForm, form type at +0x1a)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t formType;
    uint8_t pad1B[0x5];
};

// Form types.  src: modding community (CommonLibF4 ENUM_FORM_ID values)
enum ENUM_FORM_ID {
    kRACE = 0x11,
    kLCTN = 0x6b
};

// A location.  src: RTTI
class BGSLocation;

// An encounter zone.  src: RTTI; layout src: modding community (CommonLibF4 ENCOUNTER_ZONE_DATA, location at +0x28)
class BGSEncounterZone : public TESForm {
public:
    // BGSEncounterZone::SetDetachTime  // src: modding community (Buffout 4 PDB)
    void FUN_140372c90(uint32_t time);

    TESForm* zoneOwner;
    BGSLocation* location;
};

// _lambda_870b872366caba6ac3437610975fd924_: resets the detach time of the encounter zones of one location (its type
// has no name in C++).
struct ResetZones870b8723 {
    BSContainer::ForEachResult operator()(TESForm* form)
    {
        BGSEncounterZone* zone = static_cast<BGSEncounterZone*>(form);
        if (zone->location == location) {
            zone->FUN_140372c90(0xFFFFFFFF);
        }
        return BSContainer::kContinue;
    }

    BGSLocation* location;
};

// The game's form tables.  src: RTTI; layout src: reasoned (one array of forms per form type at +0x68)
class TESDataHandler {
public:
    // TESDataHandler::ForEachFormOfType<_lambda_870b872366caba6ac3437610975fd924_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_140384f60(ENUM_FORM_ID type, F& functor);

    uint8_t pad00[0x68];
    BSTArray<TESForm*, BSTArrayHeapAllocator> formArrays[0x9f];
};

// Calls the functor on each form of one type until it says to stop.
template <>
void TESDataHandler::FUN_140384f60<ResetZones870b8723>(ENUM_FORM_ID type, ResetZones870b8723& functor)
{
    for (TESForm*& form : formArrays[type]) {
        if (form && functor(form) == BSContainer::kStop) {
            break;
        }
    }
}
}   // namespace f4m_140384f60

// @f4 0x140384fe0
namespace f4m_140384fe0 {
enum ENUM_FORM_ID : int32_t {};

struct TESQuest140384fe0
{
    uint8_t unk00[0xd8];
    void* field_d8;
};

struct Lambda140384fe0
{
    void* value;
};

struct FormArray140384fe0
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TESDataHandler140384fe0
{
    uint8_t unk00[0x68];
    FormArray140384fe0 formArrays[1];
};

void FUN_1405d6600(TESQuest140384fe0* quest, bool value);

// src: PC_PDB_2019 0x140384fe0
void FUN_140384fe0(TESDataHandler140384fe0* handler, ENUM_FORM_ID aeType, Lambda140384fe0 const& arFunc)
{
    FormArray140384fe0& array = handler->formArrays[static_cast<int32_t>(aeType)];
    TESQuest140384fe0** current = array.base.size == 0 ? nullptr : static_cast<TESQuest140384fe0**>(array.allocator.data);
    TESQuest140384fe0** end = array.base.size == 0 ? nullptr : static_cast<TESQuest140384fe0**>(array.allocator.data) + array.base.size;
    for (; current != end; ++current) {
        TESQuest140384fe0* form = *current;
        if (form && form->field_d8 == arFunc.value)
            FUN_1405d6600(form, true);
    }
}
}   // namespace f4m_140384fe0
