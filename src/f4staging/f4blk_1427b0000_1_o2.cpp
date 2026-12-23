// src/f4staging/f4blk_1427b0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x1427b1150
namespace f4m_1427b1150 {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t FUN_1427b1150(FunctorArray* array, ScriptFunctor* const& entry)
{
    uint32_t found = array->Find(entry);
    if (found == UINT32_MAX)
        found = array->Append(entry);
    return found;
}
}   // namespace f4m_1427b1150

// @f4 0x1427b1200
namespace f4m_1427b1200 {
struct ScatterTableEntry1427b1200
{
    uint64_t key;
    ScatterTableEntry1427b1200* next;
};

struct ScatterTable1427b1200
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1427b1200* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove_1427b1200(ScatterTable1427b1200* table, ScatterTableEntry1427b1200* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1427b1200* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1427b1200* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1427b1200* next = entry->next;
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
}   // namespace f4m_1427b1200

// @f4 0x1427b15b0
namespace f4m_1427b15b0 {
struct Params {
    uint64_t* a;
    uint64_t* b;
    uint8_t* c;
    uint64_t* d;
    uint64_t* e;
};

int FUN_1427b09d0(Params* p, uint64_t key);

struct Entry {
    uint64_t key;
    Entry* next;
};

struct TableIterator {
    Entry* cur;
    Entry* end;

    TableIterator(Entry* c, Entry* e) : cur(c), end(e) {}

    TableIterator& operator++() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
        return *this;
    }

    bool operator!=(const TableIterator& rhs) const {
        return cur != rhs.cur;
    }
};

struct Table {
    uint32_t pad0[37];
    uint32_t capacity;
    uint32_t pad98[6];
    Entry* entries;

    TableIterator begin() const {
        TableIterator it(0, 0);
        if (entries) {
            it.cur = entries;
            it.end = entries + capacity;
            while (it.cur < it.end ? !it.cur->next : false) {
                ++it.cur;
            }
        }
        return it;
    }

    TableIterator end() const {
        if (!entries) {
            return TableIterator(0, 0);
        }
        Entry* last = entries + capacity;
        return TableIterator(last, last);
    }
};

int FUN_1427b15b0(Table* table, uint64_t a, uint64_t b, uint8_t c, uint64_t d, uint64_t e)
{
    Params p;
    p.a = &a;
    p.b = &b;
    p.c = &c;
    p.d = &d;
    p.e = &e;

    TableIterator it = table->begin();
    TableIterator last = table->end();
    int result = 1;
    while (it != last && result == 1) {
        result = FUN_1427b09d0(&p, it.cur->key);
        ++it;
    }
    return result;
}
}   // namespace f4m_1427b15b0

// @f4 0x1427b1670
namespace f4m_1427b1670 {
struct Params {
    uint64_t* a;
    uint64_t* b;
    uint8_t* c;
    uint64_t* d;
    uint64_t* e;
};

int FUN_1427b0aa0(Params* p, uint64_t key);

struct Entry {
    uint64_t key;
    Entry* next;
};

struct TableIterator {
    Entry* cur;
    Entry* end;

    TableIterator(Entry* c, Entry* e) : cur(c), end(e) {}

    TableIterator& operator++() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
        return *this;
    }

    bool operator!=(const TableIterator& rhs) const {
        return cur != rhs.cur;
    }
};

struct Table {
    uint32_t pad0[37];
    uint32_t capacity;
    uint32_t pad98[6];
    Entry* entries;

    TableIterator begin() const {
        TableIterator it(0, 0);
        if (entries) {
            it.cur = entries;
            it.end = entries + capacity;
            while (it.cur < it.end ? !it.cur->next : false) {
                ++it.cur;
            }
        }
        return it;
    }

    TableIterator end() const {
        if (!entries) {
            return TableIterator(0, 0);
        }
        Entry* last = entries + capacity;
        return TableIterator(last, last);
    }
};

int FUN_1427b1670(Table* table, uint64_t a, uint64_t b, uint8_t c, uint64_t d, uint64_t e)
{
    Params p;
    p.a = &a;
    p.b = &b;
    p.c = &c;
    p.d = &d;
    p.e = &e;

    TableIterator it = table->begin();
    TableIterator last = table->end();
    int result = 1;
    while (it != last && result == 1) {
        result = FUN_1427b0aa0(&p, it.cur->key);
        ++it;
    }
    return result;
}
}   // namespace f4m_1427b1670

// @f4 0x1427b1730
namespace f4m_1427b1730 {
struct Object1427b1730
{
    void*    vtable;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t flags;
};

bool FUN_1427b1e90(void* a_arg, Object1427b1730* a_obj, void* a_data, bool a_update, void* a_extra1, void* a_extra2);
void FUN_142809ce0(Object1427b1730* a_obj);

bool FUN_1427b1730(Object1427b1730* a_this, void* a_arg, void* a_data, bool a_update, bool a_notify, void* a_extra1, void* a_extra2)
{
    bool result = FUN_1427b1e90(a_arg, a_this, a_data, a_update, a_extra1, a_extra2);
    if (a_update) {
        if (result) {
            a_this->flags |= 1ull << 42;
        } else {
            a_this->flags &= ~(1ull << 42);
        }
    }
    if (result && a_notify) {
        FUN_142809ce0(a_this);
    }
    return result;
}
}   // namespace f4m_1427b1730

// @f4 0x1427b17e0
namespace f4m_1427b17e0 {
struct Object1427b1730_1427b17e0
{
    void*    vtable;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t flags;
};

bool FUN_1427b2210(void* a_arg, Object1427b1730_1427b17e0* a_obj, void* a_data, bool a_update, void* a_extra1, void* a_extra2);
void FUN_142809ce0(Object1427b1730_1427b17e0* a_obj);

bool FUN_1427b17e0(Object1427b1730_1427b17e0* a_this, void* a_arg, void* a_data, bool a_update, bool a_notify, void* a_extra1, void* a_extra2)
{
    bool result = FUN_1427b2210(a_arg, a_this, a_data, a_update, a_extra1, a_extra2);
    if (a_update) {
        if (result) {
            a_this->flags |= 1ull << 42;
        } else {
            a_this->flags &= ~(1ull << 42);
        }
    }
    if (result && a_notify) {
        FUN_142809ce0(a_this);
    }
    return result;
}
}   // namespace f4m_1427b17e0

// @f4 0x1427b1890
namespace f4m_1427b1890 {
// FUN_1427b1890
struct Object_1427b1890 {
    char pad[0x108];
    uint64_t flags;
};

bool FUN_1427b2560(void* a, Object_1427b1890* self, void* c, bool flag, void* d, void* e);
void FUN_142809ce0(Object_1427b1890* self);

bool FUN_1427b1890(Object_1427b1890* self, void* a, void* c, bool flag, bool notify, void* d, void* e)
{
    bool result = FUN_1427b2560(a, self, c, flag, d, e);
    if (flag) {
        if (result)
            self->flags |= 0x40000000000ULL;
        else {
            self->flags &= 0xfffffbffffffffffULL;
        }
    }
    if (result && notify)
        FUN_142809ce0(self);
    return result;
}
}   // namespace f4m_1427b1890

// @f4 0x1427b1940
namespace f4m_1427b1940 {
struct Object1427b1730_1427b1940
{
    void*    vtable;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t flags;
};

bool FUN_1427b28d0(void* a_arg, Object1427b1730_1427b1940* a_obj, void* a_data, bool a_update, void* a_extra1, void* a_extra2);
void FUN_142809ce0(Object1427b1730_1427b1940* a_obj);

bool FUN_1427b1940(Object1427b1730_1427b1940* a_this, void* a_arg, void* a_data, bool a_update, bool a_notify, void* a_extra1, void* a_extra2)
{
    bool result = FUN_1427b28d0(a_arg, a_this, a_data, a_update, a_extra1, a_extra2);
    if (a_update) {
        if (result) {
            a_this->flags |= 1ull << 42;
        } else {
            a_this->flags &= ~(1ull << 42);
        }
    }
    if (result && a_notify) {
        FUN_142809ce0(a_this);
    }
    return result;
}
}   // namespace f4m_1427b1940

// @f4 0x1427b19f0
namespace f4m_1427b19f0 {
int32_t FUN_1427b19f0(const void* self, const uint64_t* val, uint32_t startIdx) {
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
}   // namespace f4m_1427b19f0

// @f4 0x1427b1a40
namespace f4m_1427b1a40 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int FUN_1427b1a40(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_1427b1a40

// @f4 0x1427b1a90
namespace f4m_1427b1a90 {
extern "C" uint32_t FUN_1427b09d0(void* visitor, uint64_t key);

struct _1427b1a90_Entry {
    uint64_t key;
    _1427b1a90_Entry* next;
};

struct _1427b1a90_Iter {
    _1427b1a90_Entry* cur;
    _1427b1a90_Entry* end;

    _1427b1a90_Iter(_1427b1a90_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _1427b1a90_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _1427b1a90_Entry* entries;

    _1427b1a90_Iter Begin() const {
        return _1427b1a90_Iter(entries, cap);
    }

    _1427b1a90_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until visitor returns 0.
// src: reasoned name
void _1427b1a90_TraverseEntries(_1427b1a90_Table* table, void* visitor) {
    _1427b1a90_Iter it = table->Begin();
    _1427b1a90_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_1427b09d0(visitor, it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_1427b1a90

// @f4 0x1427b1b30
namespace f4m_1427b1b30 {
// src: modding community (BSTScatterTable layout)
struct ScatterTableEntry {
    void* value;
    ScatterTableEntry* next;
};

struct ScatterTableAllocator {
    uintptr_t state;
    ScatterTableEntry* entries;
};

struct ScatterTable {
    uintptr_t allocatorState;
    uint32_t sizePolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    const ScatterTableEntry* sentinel;
    ScatterTableAllocator allocator;

    ScatterTableEntry* End() const
    {
        return allocator.entries ? allocator.entries + capacity : nullptr;
    }
};

// src: modding community (container traversal result)
enum ForEachResult {
    kStop,
    kContinue
};

// src: reasoned name (receives the value in each occupied entry)
struct EntryVisitor;
ForEachResult FUN_1427b0aa0(EntryVisitor& visitor, void* value);

// src: reasoned name (visits occupied entries until the visitor stops)
ForEachResult ForEachOccupiedEntry(const ScatterTable& table, EntryVisitor& visitor)
{
    ScatterTableEntry* entry = nullptr;
    ScatterTableEntry* entryLimit = nullptr;
    if (table.allocator.entries) {
        entry = table.allocator.entries;
        entryLimit = entry + table.capacity;
        while (entry < entryLimit ? entry->next == nullptr : false)
            ++entry;
    }

    ScatterTableEntry* end = table.End();
    ForEachResult result = kContinue;
    for (; entry != end && result == kContinue;) {
        result = FUN_1427b0aa0(visitor, entry->value);
        do {
            ++entry;
        } while (entry < entryLimit && !entry->next);
    }
    return result;
}
}   // namespace f4m_1427b1b30

// @f4 0x1427b1bd0
namespace f4m_1427b1bd0 {
struct Element
{
    uint8_t unknown000[0x20];
};

class Visitor
{
public:
    bool FUN_1427b0e80(Element* element);
};

class ElementArray
{
public:
    void FUN_1427b1bd0(Visitor* visitor);

    uint8_t unknown000[0x168];
    Element* data;
    uint8_t unknown170[0x8];
    uint32_t count;
};

void ElementArray::FUN_1427b1bd0(Visitor* visitor)
{
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        if (!visitor->FUN_1427b0e80(element))
            break;
    }
}
}   // namespace f4m_1427b1bd0

// @f4 0x1427b1c30
namespace f4m_1427b1c30 {
struct Element
{
    uint8_t unknown000[0x20];
};

class Visitor
{
public:
    bool FUN_1427b0fe0(Element* element);
};

class ElementArray
{
public:
    void FUN_1427b1c30(Visitor* visitor);

    uint8_t unknown000[0x168];
    Element* data;
    uint8_t unknown170[0x8];
    uint32_t count;
};

void ElementArray::FUN_1427b1c30(Visitor* visitor)
{
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        if (!visitor->FUN_1427b0fe0(element))
            break;
    }
}
}   // namespace f4m_1427b1c30

// @f4 0x1427b1c90
namespace f4m_1427b1c90 {
struct Element
{
    uint8_t unknown000[0x20];
};

class Visitor
{
public:
    bool FUN_1427b0ce0(Element* element);
};

class ElementArray
{
public:
    void FUN_1427b1c90(Visitor* visitor);

    uint8_t unknown000[0x168];
    Element* data;
    uint8_t unknown170[0x8];
    uint32_t count;
};

void ElementArray::FUN_1427b1c90(Visitor* visitor)
{
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        if (!visitor->FUN_1427b0ce0(element))
            break;
    }
}
}   // namespace f4m_1427b1c90

// @f4 0x1427b1cf0
namespace f4m_1427b1cf0 {
struct Element
{
    uint8_t unknown000[0x20];
};

class Visitor
{
public:
    bool FUN_1427b0b70(Element* element);
};

class ElementArray
{
public:
    void FUN_1427b1cf0(Visitor* visitor);

    uint8_t unknown000[0x168];
    Element* data;
    uint8_t unknown170[0x8];
    uint32_t count;
};

void ElementArray::FUN_1427b1cf0(Visitor* visitor)
{
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        if (!visitor->FUN_1427b0b70(element))
            break;
    }
}
}   // namespace f4m_1427b1cf0

// @f4 0x1427b1d50
namespace f4m_1427b1d50 {
extern "C" uint32_t FUN_1427b09d0(void* visitor, uint64_t key);

struct _1427b1d50_Entry {
    uint64_t key;
    _1427b1d50_Entry* next;
};

struct _1427b1d50_Iter {
    _1427b1d50_Entry* cur;
    _1427b1d50_Entry* end;

    _1427b1d50_Iter(_1427b1d50_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _1427b1d50_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _1427b1d50_Entry* entries;

    _1427b1d50_Iter Begin() const {
        return _1427b1d50_Iter(entries, cap);
    }

    _1427b1d50_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until indirect visitor returns 0.
// src: reasoned name
void _1427b1d50_TraverseEntries(_1427b1d50_Table* table, void** visitorPtr) {
    _1427b1d50_Iter it = table->Begin();
    _1427b1d50_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_1427b09d0(*visitorPtr, it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_1427b1d50

// @f4 0x1427b1df0
namespace f4m_1427b1df0 {
extern "C" uint32_t FUN_1427b0aa0(void* visitor, uint64_t key);

struct _1427b1df0_Entry {
    uint64_t key;
    _1427b1df0_Entry* next;
};

struct _1427b1df0_Iter {
    _1427b1df0_Entry* cur;
    _1427b1df0_Entry* end;

    _1427b1df0_Iter(_1427b1df0_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _1427b1df0_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _1427b1df0_Entry* entries;

    _1427b1df0_Iter Begin() const {
        return _1427b1df0_Iter(entries, cap);
    }

    _1427b1df0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until indirect visitor returns 0.
// src: reasoned name
void _1427b1df0_TraverseEntries(_1427b1df0_Table* table, void** visitorPtr) {
    _1427b1df0_Iter it = table->Begin();
    _1427b1df0_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_1427b0aa0(*visitorPtr, it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_1427b1df0
