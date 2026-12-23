// src/f4staging/f4blk_141310000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x141316230
namespace f4m_141316230 {
void FUN_141317920(void*);

void* FUN_141316230(void* apArg1)
{
    *(uintptr_t*)apArg1 = 0;
    *(int*)apArg1 = 0;
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    FUN_141317920(apArg1);
    return apArg1;
}
}   // namespace f4m_141316230

// @f4 0x1413162b0
namespace f4m_1413162b0 {
// Pooled key handle: equality compares the pointers; destroyed out of line.  src: reasoned (layout from use)
struct ScatterTableKey1413162b0 {
    bool operator==(const ScatterTableKey1413162b0& other) const { return data == other.data; }
    const void* data;
};
extern void FUN_141318cf0(ScatterTableKey1413162b0* key);

struct ScatterTableEntry1413162b0
{
    ScatterTableKey1413162b0 key;
    uint64_t value;
    ScatterTableEntry1413162b0* next;
};

struct ScatterTable1413162b0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1413162b0* sentinel;
};

// src: reasoned name (BSTScatterTable remove keyed by a pooled handle: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_1413162b0(ScatterTable1413162b0* table, ScatterTableEntry1413162b0* entries, uint32_t hash, const ScatterTableKey1413162b0* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1413162b0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1413162b0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1413162b0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        FUN_141318cf0(&entry->key);
                    } else {
                        entry->next = 0;
                        FUN_141318cf0(&entry->key);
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
}   // namespace f4m_1413162b0

// @f4 0x1413163b0
namespace f4m_1413163b0 {
// Pooled key handle: equality compares the pointers; destroyed out of line.  src: reasoned (layout from use)
struct ScatterTableKey1413163b0 {
    bool operator==(const ScatterTableKey1413163b0& other) const { return data == other.data; }
    const void* data;
};
extern void FUN_141318db0(ScatterTableKey1413163b0* key);

struct ScatterTableEntry1413163b0
{
    ScatterTableKey1413163b0 key;
    uint64_t value;
    ScatterTableEntry1413163b0* next;
};

struct ScatterTable1413163b0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1413163b0* sentinel;
};

// src: reasoned name (BSTScatterTable remove keyed by a pooled handle: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_1413163b0(ScatterTable1413163b0* table, ScatterTableEntry1413163b0* entries, uint32_t hash, const ScatterTableKey1413163b0* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1413163b0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1413163b0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1413163b0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        FUN_141318db0(&entry->key);
                    } else {
                        entry->next = 0;
                        FUN_141318db0(&entry->key);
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
}   // namespace f4m_1413163b0

// @f4 0x1413168e0
namespace f4m_1413168e0 {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct Table {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t count;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    Slot* slots;
};

extern int FUN_141315440(void* context, Slot* slot);
int FUN_1413168e0(Table* table, void* context) {
    Slot* begin = table->slots;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->count;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->count;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = FUN_141315440(context, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace f4m_1413168e0

// @f4 0x141316990
namespace f4m_141316990 {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct Table {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t count;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    Slot* slots;
};

extern int FUN_1413158a0(void* context, Slot* slot);
int FUN_141316990(Table* table, void* context) {
    Slot* begin = table->slots;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->count;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->count;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = FUN_1413158a0(context, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace f4m_141316990

// @f4 0x141316a40
namespace f4m_141316a40 {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct Table {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t count;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    Slot* slots;
};

extern int FUN_141314cf0(void* context, Slot* slot);
int FUN_141316a40(Table* table, void* context) {
    Slot* begin = table->slots;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->count;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->count;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = FUN_141314cf0(context, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace f4m_141316a40

// @f4 0x141316b10
namespace f4m_141316b10 {
void FUN_141317110(void* self, void** value);

void FUN_141316b10(void* self, void* value)
{
    void* saved = value;
    FUN_141317110((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_141316b10

// @f4 0x141316b30
namespace f4m_141316b30 {
int FUN_141315260(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void FUN_141316b30(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = FUN_141315260(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_141316b30

// @f4 0x141316bd0
namespace f4m_141316bd0 {
// One entry of the array: a value plus the object it publishes.  src: reasoned name
struct Entry {
    unsigned char unknown00[0x10];
    void* object;  // +0x10
};

// The array the entries live in.  src: reasoned name
class EntryArray {
public:
    unsigned char unknown00[4];
    uint32_t count;    // +0x04
    unsigned char unknown08[0x18];
    Entry* entries;    // +0x20
};

// The object the entries are handed to; the target is its twentieth virtual
// function.  src: reasoned name
struct EntrySinkVtbl {
    void* pUnk00[0x14];                    // 0x00
    void* (*GetTarget)(void* apSink);      // 0xa0
};

struct EntrySink {
    EntrySinkVtbl* vtbl;  // +0x00
};

struct EntryVisitor {
    EntrySink* sink;  // +0x00
};

extern "C" void FUN_14270e710(void* apTarget, Entry* apEntry);

// True while there is more of the array to scan and the entry is unset.
// src: reasoned name
inline bool EntryArray_MoreToSkip(Entry* apEntry, Entry* apEnd)
{
    return apEntry < apEnd && !apEntry->object;
}

// Hands every published entry to the visitor's current target.  src: reasoned name
void EntryArray_Publish(EntryArray* self, EntryVisitor* apVisitor)
{
    Entry* end = 0;
    Entry* it = 0;
    Entry* skipEnd = 0;
    if (self->entries)
    {
        it = self->entries;
        skipEnd = self->entries + self->count;
        while (EntryArray_MoreToSkip(it, skipEnd))
            ++it;
    }
    if (self->entries)
        end = self->entries + self->count;
    while (it != end)
    {
        FUN_14270e710(apVisitor->sink->vtbl->GetTarget(apVisitor->sink), it);
        ++it;
        while (EntryArray_MoreToSkip(it, skipEnd))
            ++it;
    }
}
}   // namespace f4m_141316bd0

// @f4 0x141316c80
namespace f4m_141316c80 {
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

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
struct BSTSmartPointerIntrusiveRefCount;

// A pointer that holds a reference on its object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

    T* ptr;
};

namespace BSScript {
// A script object.  src: RTTI
class Object;
// The save and load interface of the script machine.  src: RTTI
class IVMSaveLoadInterface;
}

namespace GameScript {
namespace Internal {
// The relay of a custom script event.  src: RTTI
class CustomEventRelay {
public:
    // GameScript::Internal::CustomEventRelay::PreSave  // src: modding community (Buffout 4 PDB)
    void FUN_141314120(BSScript::IVMSaveLoadInterface& saveLoad);
};
}
}

// A hash table: script objects to custom event relays.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class RelayTable {
public:
    struct Entry {
        BSTSmartPointer<BSScript::Object> key;
        BSTSmartPointer<GameScript::Internal::CustomEventRelay> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_72a093e9e23d85592e027e0a0107e4e1_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_141316c80(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_72a093e9e23d85592e027e0a0107e4e1_: gets each relay ready to save (its type has no name in C++).
struct PreSave72a093e9 {
    BSContainer::ForEachResult operator()(BSTSmartPointer<BSScript::Object>& object,
                                          BSTSmartPointer<GameScript::Internal::CustomEventRelay>& relay)
    {
        relay->FUN_141314120(saveLoad);
        return BSContainer::kContinue;
    }

    BSScript::IVMSaveLoadInterface& saveLoad;
};

// Calls the functor on each used entry until it says to stop.
template <>
void RelayTable::FUN_141316c80<PreSave72a093e9>(PreSave72a093e9& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_141316c80

// @f4 0x141316d20
namespace f4m_141316d20 {
int FUN_141315ae0(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void FUN_141316d20(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = FUN_141315ae0(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_141316d20

// @f4 0x141316dc0
namespace f4m_141316dc0 {
int FUN_141315770(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void FUN_141316dc0(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = FUN_141315770(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_141316dc0

// @f4 0x141316e60
namespace f4m_141316e60 {
struct Entry_141316e60 {
    uint64_t key;
    uint8_t* val;
    Entry_141316e60* next;
};

struct Iter_141316e60 {
    Entry_141316e60* cur;
    Entry_141316e60* end;

    Iter_141316e60(Entry_141316e60* entries, uint32_t cap) : cur(0), end(0) {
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

struct Table_141316e60 {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry_141316e60* entries;

    Iter_141316e60 Begin() const {
        return Iter_141316e60(entries, cap);
    }

    Entry_141316e60* End() const {
        return entries ? entries + cap : 0;
    }
};

struct Visitor_141316e60 {
    void* a;
    void* b;
};
struct SubCtx_141316e60 {
    void* a;
    void* b;
    Entry_141316e60* entry;
};
extern "C" void __fastcall FUN_141317110(void* target, SubCtx_141316e60** ppCtx);

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x141316e60
void Traverse_141316e60(Table_141316e60* table, Visitor_141316e60* vis) {
    Iter_141316e60 it = table->Begin();
    Entry_141316e60* end = table->End();
    while (it.cur != end) {
        uint8_t* v = it.cur->val;
        if (v) {
            SubCtx_141316e60 ctx;
            ctx.a = vis->a;
            ctx.b = vis->b;
            ctx.entry = it.cur;
            SubCtx_141316e60* pCtx = &ctx;
            FUN_141317110(v + 0x10, &pCtx);
        }
        it.Advance();
    }
}
}   // namespace f4m_141316e60

// @f4 0x141316f30
namespace f4m_141316f30 {
int FUN_141315d60(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void FUN_141316f30(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = FUN_141315d60(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_141316f30

// @f4 0x141316fd0
namespace f4m_141316fd0 {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int FUN_1413158a0(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void FUN_141316fd0(SlotTable* table, void** context)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = FUN_1413158a0(*context, iterator.current);
    }
}
}   // namespace f4m_141316fd0
