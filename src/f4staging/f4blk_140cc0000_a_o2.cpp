// src/f4staging/f4blk_140cc0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <xmmintrin.h>
#include <new>

// @f4 0x140cca120
namespace f4m_140cca120 {
struct Entry {
    uint32_t key;
    void* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t field_08[0x18];
    Entry* entries;
};

struct Key {
    uint32_t id;
};

extern int FUN_140cc6e50(void* visitor, Key* key, void* value);

static inline bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Visits every occupied entry of the table until the visitor returns anything but 1.
int FUN_140cca120(Table* table, void* visitor)
{
    Entry* last = 0;
    Entry* current = last;
    Entry* end = last;
    if (table->entries) {
        current = table->entries;
        end = current + table->count;
        while (IsEmpty(current, end))
            ++current;
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (current != last && result == 1) {
        Key key;
        key.id = current->key;
        result = FUN_140cc6e50(visitor, &key, current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
    return result;
}
}   // namespace f4m_140cca120

// @f4 0x140cca1d0
namespace f4m_140cca1d0 {
// One 24-byte slot of the entry array. A null link marks a free slot.
struct VisitEntry {
    uint64_t kind;
    void*    payload;
    uint64_t link;
};

struct VisitArray {
    uint32_t objectId;
    uint32_t count;
    uint64_t reserved[3];
    VisitEntry* entries;
};

int FUN_140cc79a0(void* context, void* out, void* payload);

static bool IsEmpty(const VisitEntry* cur, const VisitEntry* end)
{
    return cur < end && cur->link == 0;
}

int FUN_140cca1d0(VisitArray* list, void* context)
{
    VisitEntry* it = 0;
    VisitEntry* last = 0;

    if (list->entries != 0)
    {
        it = list->entries;
        last = list->entries + list->count;

        while (IsEmpty(it, last))
            ++it;
    }

    VisitEntry* end = list->entries != 0 ? list->entries + list->count : 0;

    int result = 1;
    while (it != end && result == 1)
    {
        uint64_t out;
        result = FUN_140cc79a0(context, &out, it->payload);

        do
        {
            ++it;
        } while (it < last && it->link == 0);
    }

    return result;
}
}   // namespace f4m_140cca1d0

// @f4 0x140cca270
namespace f4m_140cca270 {
// src: PC_PDB_2019 0x140cca270

struct Entry_140cca270 {
    uint64_t key;
    void* val;
    Entry_140cca270* next;
};

struct Iter_140cca270 {
    Entry_140cca270* cur;
    Entry_140cca270* end;

    Iter_140cca270(Entry_140cca270* entries, uint32_t cap) : cur(0), end(0) {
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

struct Table_140cca270 {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry_140cca270* entries;

    Iter_140cca270 Begin() const {
        return Iter_140cca270(entries, cap);
    }

    Entry_140cca270* End() const {
        return entries ? entries + cap : 0;
    }
};

struct Visitor_140cca270 {
    void** f00;
    void** out;
};

extern "C" bool __fastcall FUN_140cc3a70(void* v, void* arg);

void FUN_140cca270(Table_140cca270* table, Visitor_140cca270* vis) {
    Iter_140cca270 it = table->Begin();
    Entry_140cca270* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        void* v = it.cur->val;
        if (FUN_140cc3a70(v, *vis->f00)) {
            *vis->out = v;
        }
        cont = (*vis->out == 0);
        it.Advance();
    }
}
}   // namespace f4m_140cca270

// @f4 0x140cca340
namespace f4m_140cca340 {
// One 24-byte slot of the entry array. A null link marks a free slot.
struct VisitEntry {
    uint64_t kind;
    void*    payload;
    uint64_t link;
};

struct VisitArray {
    uint32_t objectId;
    uint32_t count;
    uint64_t reserved[3];
    VisitEntry* entries;
};

int FUN_140cc4c30(void* context, void* out, void* payload);

static bool IsEmpty(const VisitEntry* cur, const VisitEntry* end)
{
    return cur < end && cur->link == 0;
}

int FUN_140cca340(VisitArray* list, void* context)
{
    VisitEntry* it = 0;
    VisitEntry* last = 0;

    if (list->entries != 0)
    {
        it = list->entries;
        last = list->entries + list->count;

        while (IsEmpty(it, last))
            ++it;
    }

    VisitEntry* end = list->entries != 0 ? list->entries + list->count : 0;

    int result = 1;
    while (it != end && result == 1)
    {
        uint64_t out;
        result = FUN_140cc4c30(context, &out, it->payload);

        do
        {
            ++it;
        } while (it < last && it->link == 0);
    }

    return result;
}
}   // namespace f4m_140cca340

// @f4 0x140cca3e0
namespace f4m_140cca3e0 {
struct Entry {
    uint32_t key;
    void* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t field_08[0x18];
    Entry* entries;
};

struct Key {
    uint32_t id;
};

extern int FUN_140cc5860(void* visitor, Key* key, void* value);

static inline bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Visits every occupied entry of the table until the visitor returns anything but 1.
int FUN_140cca3e0(Table* table, void* visitor)
{
    Entry* last = 0;
    Entry* current = last;
    Entry* end = last;
    if (table->entries) {
        current = table->entries;
        end = current + table->count;
        while (IsEmpty(current, end))
            ++current;
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (current != last && result == 1) {
        Key key;
        key.id = current->key;
        result = FUN_140cc5860(visitor, &key, current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
    return result;
}
}   // namespace f4m_140cca3e0

// @f4 0x140cca490
namespace f4m_140cca490 {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

struct Visitor {
    uint64_t field_00;
};

int FUN_140cc4e40(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int FUN_140cca490(EntryTable* table, Visitor* visitor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = FUN_140cc4e40(visitor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace f4m_140cca490

// @f4 0x140cca530
namespace f4m_140cca530 {
struct TableValue;

struct ValueOwner
{
    bool FUN_140cc3a70(TableValue* value);
    bool FUN_140cc4f00(TableValue* value);
};

struct TableEntry
{
    uint64_t key;        // 00
    TableValue* value;   // 08
    TableEntry* next;    // 10
};

struct ChangeVisitor
{
    ValueOwner* owner;  // 00
    bool* changed;      // 08

    void operator()(TableValue* value) const
    {
        if (owner->FUN_140cc3a70(value))
            *changed = owner->FUN_140cc4f00(value) || *changed;
    }
};

struct ValueTable
{
    struct iterator
    {
        TableEntry* entry;
        TableEntry* last;

        iterator() : entry(0), last(0) {}
        // Advances to the first occupied entry.
        void SkipEmpty()
        {
            bool found = false;
            while (!found && entry < last)
            {
                if (entry->next)
                    found = true;
                else
                    ++entry;
            }
        }
        explicit iterator(TableEntry* end) : entry(end), last(end) {}
        iterator& operator++()
        {
            do
                ++entry;
            while (entry < last && !entry->next);
            return *this;
        }
        bool operator!=(const iterator& other) const { return entry != other.entry; }
        TableEntry& operator*() const { return *entry; }
    };

    uint32_t unk00;          // 00
    uint32_t capacity;       // 04
    uint8_t unk08[0x18];     // 08
    TableEntry* entries;     // 20

    iterator begin()
    {
        iterator it;
        if (entries)
        {
            it.entry = entries;
            it.last = entries + capacity;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() { return iterator(entries ? entries + capacity : 0); }

    void FUN_140cca530(const ChangeVisitor& visitor);
};

// Runs the visitor on the value of every occupied entry.
void ValueTable::FUN_140cca530(const ChangeVisitor& visitor)
{
    for (TableEntry& entry : *this)
        visitor(entry.value);
}
}   // namespace f4m_140cca530

// @f4 0x140cca610
namespace f4m_140cca610 {
struct Entry {
    uint32_t key;
    void* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t field_08[0x18];
    Entry* entries;
};

struct Key {
    uint32_t id;
};

extern int FUN_140cc87b0(void* visitor, Key* key, void* value);

static inline bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Visits every occupied entry of the table until the visitor returns anything but 1.
int FUN_140cca610(Table* table, void* visitor)
{
    Entry* last = 0;
    Entry* current = last;
    Entry* end = last;
    if (table->entries) {
        current = table->entries;
        end = current + table->count;
        while (IsEmpty(current, end))
            ++current;
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (current != last && result == 1) {
        Key key;
        key.id = current->key;
        result = FUN_140cc87b0(visitor, &key, current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
    return result;
}
}   // namespace f4m_140cca610

// @f4 0x140cca6c0
namespace f4m_140cca6c0 {
struct Entry {
    uint32_t key;
    void* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t field_08[0x18];
    Entry* entries;
};

struct Key {
    uint32_t id;
};

extern int FUN_140cc7e40(void* visitor, Key* key, void* value);

static inline bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Visits every occupied entry of the table until the visitor returns anything but 1.
int FUN_140cca6c0(Table* table, void* visitor)
{
    Entry* last = 0;
    Entry* current = last;
    Entry* end = last;
    if (table->entries) {
        current = table->entries;
        end = current + table->count;
        while (IsEmpty(current, end))
            ++current;
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (current != last && result == 1) {
        Key key;
        key.id = current->key;
        result = FUN_140cc7e40(visitor, &key, current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
    return result;
}
}   // namespace f4m_140cca6c0

// @f4 0x140cca770
namespace f4m_140cca770 {
// addr: 0x140cca770
// src: reasoned from PC_PDB_2019 0x140cca770

class BSScrapArrayAllocator;

struct ReceiveEntry_140cca770
{   static bool IsUnused(const ReceiveEntry_140cca770* cur, const ReceiveEntry_140cca770* last) { return cur < last && cur->link == nullptr; }
    void* reserved;
    void* receiver;
    void* link;
};

struct ReceiveQueue_140cca770 {
    uint8_t reserved0[4];
    uint32_t count;
    uint8_t reserved1[0x18];
    ReceiveEntry_140cca770* entries;
};

struct ReceiverPtrArray_140cca770 {
    void* reserved;
    void* data;
    uint32_t capacity;
    uint32_t pad;
    BSTArrayBase base;
};

struct ReceiveContext_140cca770 {
    void* query;
    ReceiverPtrArray_140cca770* receivers;
};

extern char DAT_142c496c8[];

bool FUN_140cc3a70(void* receiver, void* query);

void FUN_140cca770(ReceiveQueue_140cca770* queue, ReceiveContext_140cca770* context)
{
    ReceiveEntry_140cca770* begin = queue->entries;
    ReceiveEntry_140cca770* end = nullptr;
    ReceiveEntry_140cca770* it = nullptr;
    ReceiveEntry_140cca770* scanEnd = nullptr;
    if (begin) {
        it = begin;
        scanEnd = begin + queue->count;
        while (ReceiveEntry_140cca770::IsUnused(it, scanEnd))
            ++it;
    }
    if (queue->entries)
        end = queue->entries + queue->count;
    while (it != end) {
        void* receiver = it->receiver;
        if (FUN_140cc3a70(receiver, context->query)) {
            ReceiverPtrArray_140cca770* array = context->receivers;
            uint32_t cap = array->capacity;
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(reinterpret_cast<BSScrapArrayAllocator*>(array));
            uint32_t index = array->base.AddUninitialized(functor, cap, sizeof(void*));
            *reinterpret_cast<void**>(&functor) = DAT_142c496c8;
            if (index != 0xFFFFFFFF) {
                void** slot = static_cast<void**>(array->data) + index;
                if (slot)
                    *slot = receiver;
            }
        }
        do {
            ++it;
        } while (it < scanEnd && it->link == nullptr);
    }
}
}   // namespace f4m_140cca770

// @f4 0x140cca880
namespace f4m_140cca880 {
struct Entry {
    uint32_t key;
    void* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t field_08[0x18];
    Entry* entries;
};

struct Key {
    uint32_t id;
};

extern int FUN_140cc5ba0(void* visitor, Key* key, void* value);

static inline bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Visits every occupied entry of the table until the visitor returns anything but 1.
int FUN_140cca880(Table* table, void* visitor)
{
    Entry* last = 0;
    Entry* current = last;
    Entry* end = last;
    if (table->entries) {
        current = table->entries;
        end = current + table->count;
        while (IsEmpty(current, end))
            ++current;
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (current != last && result == 1) {
        Key key;
        key.id = current->key;
        result = FUN_140cc5ba0(visitor, &key, current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
    return result;
}
}   // namespace f4m_140cca880

// @f4 0x140cca930
namespace f4m_140cca930 {
// One 24-byte slot of the entry array. A null link marks a free slot.
struct VisitEntry {
    uint64_t kind;
    void*    payload;
    uint64_t link;
};

struct VisitArray {
    uint32_t objectId;
    uint32_t count;
    uint64_t reserved[3];
    VisitEntry* entries;
};

int FUN_140cc7f30(void* context, void* out, void* payload);

static bool IsEmpty(const VisitEntry* cur, const VisitEntry* end)
{
    return cur < end && cur->link == 0;
}

int FUN_140cca930(VisitArray* list, void* context)
{
    VisitEntry* it = 0;
    VisitEntry* last = 0;

    if (list->entries != 0)
    {
        it = list->entries;
        last = list->entries + list->count;

        while (IsEmpty(it, last))
            ++it;
    }

    VisitEntry* end = list->entries != 0 ? list->entries + list->count : 0;

    int result = 1;
    while (it != end && result == 1)
    {
        uint64_t out;
        result = FUN_140cc7f30(context, &out, it->payload);

        do
        {
            ++it;
        } while (it < last && it->link == 0);
    }

    return result;
}
}   // namespace f4m_140cca930

// @f4 0x140cca9d0
namespace f4m_140cca9d0 {
struct EntryValue {
    float data[4];
};

struct InnerMap;

struct InnerEntry {
    int key;
    EntryValue value;
    InnerEntry* next;
};

struct OuterEntry {
    uint64_t key;
    InnerMap* value;
    OuterEntry* next;
};

template <class Entry>
static bool IsEmptySlot(const Entry* cur, const Entry* last)
{
    return cur < last && cur->next == 0;
}

template <class Entry>
class SlotIterator {
public:
    SlotIterator(Entry* cur, Entry* last) : m_cur(cur), m_last(last) {}
    bool operator!=(const SlotIterator& other) const { return m_cur != other.m_cur; }
    Entry& operator*() const { return *m_cur; }
    SlotIterator& operator++()
    {
        do {
            ++m_cur;
        } while (IsEmptySlot(m_cur, m_last));
        return *this;
    }
    Entry* m_cur;
    Entry* m_last;
};

template <class Entry>
struct HashMap {
    uint8_t pad00[4];
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;

    SlotIterator<Entry> begin()
    {
        Entry* first = 0;
        Entry* last = 0;
        if (entries) {
            first = entries;
            last = entries + capacity;
            while (IsEmptySlot(first, last))
                ++first;
        }
        return SlotIterator<Entry>(first, last);
    }
    SlotIterator<Entry> end()
    {
        Entry* last;
        if (entries)
            last = entries + capacity;
        else
            last = 0;
        return SlotIterator<Entry>(last, last);
    }
};

struct InnerMap {
    uint8_t pad00[8];
    HashMap<InnerEntry> map;
};

struct VisitorState {
    void* pFirst;
    void* pSecond;
};

struct InnerVisitor {
    void* pFirst;
    void* pSecond;
    InnerMap** ppInner;
};

int FUN_140cc5040(const InnerVisitor& aVisitor, int& arKey, __m128 aValue);

void FUN_140cca9d0(HashMap<OuterEntry>& arMap, const VisitorState& arState)
{
    for (OuterEntry& rOuter : arMap) {
        InnerMap* pInner = rOuter.value;
        InnerVisitor visitor = { arState.pFirst, arState.pSecond, &pInner };
        SlotIterator<InnerEntry> it = pInner->map.begin();
        SlotIterator<InnerEntry> last = pInner->map.end();
        int eResult = 1;
        for (; it != last; ++it) {
            if (eResult != 1)
                break;
            int iKey = (*it).key;
            eResult = FUN_140cc5040(visitor, iKey, _mm_loadu_ps((*it).value.data));
        }
    }
}
}   // namespace f4m_140cca9d0

// @f4 0x140ccab50
namespace f4m_140ccab50 {
struct Entry {
    uint32_t key;
    void* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t field_08[0x18];
    Entry* entries;
};

struct Key {
    uint32_t id;
};

extern int FUN_140cc8c50(void* visitor, Key* key, void* value);

static inline bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Visits every occupied entry of the table until the visitor returns anything but 1.
int FUN_140ccab50(Table* table, void* visitor)
{
    Entry* last = 0;
    Entry* current = last;
    Entry* end = last;
    if (table->entries) {
        current = table->entries;
        end = current + table->count;
        while (IsEmpty(current, end))
            ++current;
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (current != last && result == 1) {
        Key key;
        key.id = current->key;
        result = FUN_140cc8c50(visitor, &key, current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
    return result;
}
}   // namespace f4m_140ccab50

// @f4 0x140ccac00
namespace f4m_140ccac00 {
struct Entry {
    uint32_t key;
    uint32_t field_4;
    void* value;
};

struct Table {
    uint32_t field_0;
    uint32_t bucket_count;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

static bool IsEmpty(const Entry* entry, const Entry* scan_end) { return entry < scan_end && entry->value == nullptr; }

struct Sub {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};

struct Node {
    uint64_t field_0;
    Sub sub;
};

struct Holder {
    Node* node;
};

void FUN_141b107a0(int* result, uint32_t key, int flag);
bool FUN_140ccc440(Sub* sub, uint64_t field, int index, Entry* entry, Entry* entry_copy, uint8_t* out);
void FUN_140cd3d50(Sub* sub);

// Walks the occupied entries of a table and retries a step for each one until it succeeds.
void FUN_140ccac00(Table* table, Holder* const& holder) {
    Entry* entry = nullptr;
    Entry* scan_end = nullptr;
    if (table->entries != nullptr) {
        entry = table->entries;
        scan_end = table->entries + table->bucket_count;
        while (IsEmpty(entry, scan_end))
            ++entry;
    }
    Entry* end = nullptr;
    if (table->entries != nullptr) {
        end = table->entries + table->bucket_count;
    }
    while (entry != end) {
        Sub* sub = &holder->node->sub;
        int slot;
        FUN_141b107a0(&slot, entry->key, 0);
        int index = slot;
        uint8_t out;
        while (!FUN_140ccc440(sub, sub->field_20, index, entry, entry, &out)) {
            FUN_140cd3d50(sub);
        }
        do {
            ++entry;
        } while (entry < scan_end && entry->value == nullptr);
    }
}
}   // namespace f4m_140ccac00

// @f4 0x140ccad10
namespace f4m_140ccad10 {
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

// src: RTTI
class TESObjectREFR;

// A handle to a game object: an index and a use count in 32 bits.  src: modding community (CommonLibF4); layout src:
// reasoned
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

// A handle to an object of one type.  src: modding community (CommonLibF4)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : untyped(other.untyped) {}

    bool operator==(const BSPointerHandle& other) const { return untyped.handle == other.untyped.handle; }

    Handle untyped;
};


// A hash table: a set of reference handles.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ReferenceSet {
public:
    struct Entry {
        BSPointerHandle<TESObjectREFR> key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<2  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_140ccad10(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_11b8970e0ab5f4dae8c401eabbfe8380_: the work done on each reference (its type has no name in C++).
struct Work11b8970e {
    // _lambda_11b8970e0ab5f4dae8c401eabbfe8380_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult FUN_140cc7a80(BSPointerHandle<TESObjectREFR> handle) const;

    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR> handle) const { return FUN_140cc7a80(handle); }
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls a set functor and passes on what it says.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachConstShimFunctor {
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR> const& key)
    {
        return functor(key);
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void ReferenceSet::FUN_140ccad10<SetForEachConstShimFunctor<Work11b8970e>>(SetForEachConstShimFunctor<Work11b8970e>& functor)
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
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_140ccad10

// @f4 0x140ccaeb0
namespace f4m_140ccaeb0 {
// addr: 0x140ccaeb0
// src: reasoned from PC_PDB_2019 0x140ccaeb0 (BSTScatterTableBase ForEachImpl, RadioManager)
// Visits the used slots of a set of reference handles and applies a
// const shim functor that stops once a transmitter detects the player.


struct Handle_140ccaeb0
{
    unsigned int uiBits;
    bool operator==(const Handle_140ccaeb0& aRhs) const { return uiBits == aRhs.uiBits; }
};

struct HandleEntry_140ccaeb0
{
    static bool IsSlotUnused(const HandleEntry_140ccaeb0* apEntry, const HandleEntry_140ccaeb0* apEnd) { return apEntry < apEnd && apEntry->pNext == nullptr; }
    Handle_140ccaeb0 hHandle;         // +0x00
    unsigned int uiPad04;             // +0x04
    HandleEntry_140ccaeb0* pNext;     // +0x08
};

struct TransmitterData_140ccaeb0
{
    unsigned char pad[0x3e];
    bool bPlayerDetected;             // +0x3E
};

struct TransmitterMap_140ccaeb0
{
    bool FUN_140cd1d70(const Handle_140ccaeb0& aKey, TransmitterData_140ccaeb0*& arData) const;
};

extern TransmitterMap_140ccaeb0 DAT_1437895d8;

struct Lambda_140ccaeb0
{
    bool& rDetected;
    const Handle_140ccaeb0& rQueryHandle;
    TransmitterData_140ccaeb0*& rpData;

    int operator()(const Handle_140ccaeb0& aHandle) const
    {
        Handle_140ccaeb0 hKey = aHandle;
        rDetected = !(hKey == rQueryHandle)
            && DAT_1437895d8.FUN_140cd1d70(hKey, rpData)
            && rpData->bPlayerDetected;
        return !rDetected;
    }
};

struct ShimFunctor_140ccaeb0
{
    Lambda_140ccaeb0* pLambda;

    int operator()(const HandleEntry_140ccaeb0& aEntry) const
    {
        return (*pLambda)(aEntry.hHandle);
    }
};

struct HandleTable_140ccaeb0
{
    unsigned int uiPad00;             // +0x00
    unsigned int uiSize;              // +0x04
    unsigned int uiFree;              // +0x08
    unsigned int uiGood;              // +0x0C
    void* pEOL;                       // +0x10
    void* pAllocPad;                  // +0x18
    const HandleEntry_140ccaeb0* pTable; // +0x20

    void FUN_140ccaeb0(ShimFunctor_140ccaeb0& aFunctor) const;
};

void HandleTable_140ccaeb0::FUN_140ccaeb0(ShimFunctor_140ccaeb0& aFunctor) const
{
    const HandleEntry_140ccaeb0* pEntry = nullptr;
    const HandleEntry_140ccaeb0* pEnd = nullptr;
    if (pTable)
    {
        pEntry = pTable;
        pEnd = pTable + uiSize;
        while (HandleEntry_140ccaeb0::IsSlotUnused(pEntry, pEnd))
            ++pEntry;
    }
    const HandleEntry_140ccaeb0* pLast = pTable ? pTable + uiSize : nullptr;
    int eResult = 1;
    while (pEntry != pLast && eResult == 1)
    {
        eResult = aFunctor(*pEntry);
        do
        {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->pNext);
    }
}
}   // namespace f4m_140ccaeb0

// @f4 0x140ccafa0
namespace f4m_140ccafa0 {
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

// src: RTTI
class TESObjectREFR;

// A handle to a game object: an index and a use count in 32 bits.  src: modding community (CommonLibF4); layout src:
// reasoned
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

// A handle to an object of one type.  src: modding community (CommonLibF4)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : untyped(other.untyped) {}

    bool operator==(const BSPointerHandle& other) const { return untyped.handle == other.untyped.handle; }

    Handle untyped;
};


// A hash table: a set of reference handles.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ReferenceSet {
public:
    struct Entry {
        BSPointerHandle<TESObjectREFR> key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<2  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_140ccafa0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_689284be504bbd642c9dafbdc451cec8_: the work done on each reference (its type has no name in C++).
struct Work689284be {
    // _lambda_689284be504bbd642c9dafbdc451cec8_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult FUN_140cc6ca0(BSPointerHandle<TESObjectREFR> handle) const;

    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR> handle) const { return FUN_140cc6ca0(handle); }
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls a set functor and passes on what it says.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachConstShimFunctor {
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR> const& key)
    {
        return functor(key);
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void ReferenceSet::FUN_140ccafa0<SetForEachConstShimFunctor<Work689284be>>(SetForEachConstShimFunctor<Work689284be>& functor)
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
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_140ccafa0
