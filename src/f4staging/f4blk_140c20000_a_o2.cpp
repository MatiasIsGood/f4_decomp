// src/f4staging/f4blk_140c20000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include <new>

// @f4 0x140c2a060
namespace f4m_140c2a060 {
// Predicate applied to one array element; returns 1 on success.
extern int FUN_140c24cf0(void* context, int32_t* item);

// The game's dynamic array: heap allocator block followed by the base count.
struct ItemArray
{
    BSTArrayHeapAllocator allocator;  // data @ 0x00, capacity @ 0x08
    BSTArrayBase base;                // size @ 0x10

    int32_t* begin() const { return base.size == 0 ? 0 : static_cast<int32_t*>(allocator.data); }
    int32_t* end() const { return base.size == 0 ? 0 : static_cast<int32_t*>(allocator.data) + base.size; }
};

// FUN_140c2a060: walks the array until the predicate reports a failure.
int FUN_140c2a060(ItemArray* items, void* context)
{
    int32_t* it = items->begin();
    int32_t* end = items->end();
    int result = 1;
    while (it != end && (result = FUN_140c24cf0(context, it)) == 1)
        ++it;
    return result;
}
}   // namespace f4m_140c2a060

// @f4 0x140c2a0d0
namespace f4m_140c2a0d0 {
extern "C" void* FUN_1401d2d00(void* self, uint32_t a, uint32_t b);
extern "C" void FUN_1403badd0(void* self, void* a);

struct Cls_140223c40 {
    uint8_t unk00[0x10];
    uint32_t count;
};

extern "C" int FUN_140c2a0d0(Cls_140223c40* self, void** a, void* b)
{
    uint32_t eax = self->count;
    uint32_t ebp = 0;
    if (eax != 0) {
        do {
            uint32_t ebx = 0;
            if (eax != 0) {
                do {
                    void* rax = FUN_1401d2d00(self, ebp, ebx);
                    void* rcx = *static_cast<void**>(rax);
                    if (rcx != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(rcx) + 0x44) == 8) {
                        if (b != nullptr) {
                            if (b != rcx) {
                                goto next;
                            }
                            b = nullptr;
                        }
                        FUN_1403badd0(rcx, *a);
                    }
                next:
                    ++ebx;
                } while (ebx < self->count);
            }
            eax = self->count;
            ++ebp;
        } while (ebp < eax);
    }
    return 1;
}
}   // namespace f4m_140c2a0d0

// @f4 0x140c2a170
namespace f4m_140c2a170 {
extern "C" uint32_t FUN_140c28430(void* visitor, uint64_t key, uint64_t val);

struct _140c2a170_Entry {
    uint64_t key;
    uint64_t val;
    _140c2a170_Entry* next;
};

struct _140c2a170_Iter {
    _140c2a170_Entry* cur;
    _140c2a170_Entry* end;

    _140c2a170_Iter(_140c2a170_Entry* entries, uint32_t cap) : cur(0), end(0) {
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

struct _140c2a170_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _140c2a170_Entry* entries;

    _140c2a170_Iter Begin() const {
        return _140c2a170_Iter(entries, cap);
    }

    _140c2a170_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied key/value hash-table entries until visitor returns 0.
// src: reasoned name
void _140c2a170_TraverseEntries(_140c2a170_Table* table, void* visitor) {
    _140c2a170_Iter it = table->Begin();
    _140c2a170_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_140c28430(visitor, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_140c2a170

// @f4 0x140c2a250
namespace f4m_140c2a250 {
struct Item
{
    uint64_t first;
    uint32_t second;
    uint32_t third;
    uint32_t fourth;
};

struct Pair
{
    uint64_t first;
    uint32_t second;
    uint32_t third;
};

struct ItemList
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    Item& operator[](uint32_t index) const { return static_cast<Item*>(allocator.data)[index]; }
};

struct PairList
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    Pair* begin() const { return base.size == 0 ? 0 : static_cast<Pair*>(allocator.data); }
    Pair* end() const { return base.size == 0 ? 0 : static_cast<Pair*>(allocator.data) + base.size; }
};

struct Container
{
    uint8_t gap0[0x80];
    ItemList items;
    uint8_t gap1[0x38];
    PairList pairs;
};

extern int FUN_140c28250(void* context, const void* item);

// Passes every element of two lists to a callee, stopping at the first result that is not 1.
int FUN_140c2a250(Container* container, void* context)
{
    int result = 1;
    uint32_t count = container->items.base.size;
    for (uint32_t index = 0; index < count && result == 1; ++index) {
        Item* entries = static_cast<Item*>(container->items.allocator.data);
        result = FUN_140c28250(context, entries + index);
    }
    if (result == 1) {
        Item item = { 0, 0, 0, 0x7fff7fff };
        for (Pair* pair = container->pairs.begin(), *end = container->pairs.end(); pair != end; ++pair) {
            item.first = pair->first;
            item.second = pair->second;
            result = FUN_140c28250(context, &item);
            if (result != 1)
                break;
        }
    }
    return result;
}
}   // namespace f4m_140c2a250

// @f4 0x140c2a340
namespace f4m_140c2a340 {
struct Item
{
    uint64_t first;
    uint32_t second;
    uint32_t third;
    uint32_t fourth;
};

struct Pair
{
    uint64_t first;
    uint32_t second;
    uint32_t third;
};

struct ItemList
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    Item& operator[](uint32_t index) const { return static_cast<Item*>(allocator.data)[index]; }
};

struct PairList
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    Pair* begin() const { return base.size == 0 ? 0 : static_cast<Pair*>(allocator.data); }
    Pair* end() const { return base.size == 0 ? 0 : static_cast<Pair*>(allocator.data) + base.size; }
};

struct Container
{
    uint8_t gap0[0x80];
    ItemList items;
    uint8_t gap1[0x38];
    PairList pairs;
};

extern int FUN_140c28560(void* context, const void* item);

// Passes every element of two lists to a callee, stopping at the first result that is not 1.
int FUN_140c2a340(Container* container, void* context)
{
    int result = 1;
    uint32_t count = container->items.base.size;
    for (uint32_t index = 0; index < count && result == 1; ++index) {
        Item* entries = static_cast<Item*>(container->items.allocator.data);
        result = FUN_140c28560(context, entries + index);
    }
    if (result == 1) {
        Item item = { 0, 0, 0, 0x7fff7fff };
        for (Pair* pair = container->pairs.begin(), *end = container->pairs.end(); pair != end; ++pair) {
            item.first = pair->first;
            item.second = pair->second;
            result = FUN_140c28560(context, &item);
            if (result != 1)
                break;
        }
    }
    return result;
}
}   // namespace f4m_140c2a340

// @f4 0x140c2a430
namespace f4m_140c2a430 {
struct HandlerInterface {
    virtual void Unk00();
    virtual bool Unk01(void* target, uint32_t flags);
};

struct FormStandIn {
    void* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    HandlerInterface handler;
};

struct Entry {
    void* key;
    uint32_t formID;
    uint32_t unk0C;
    int16_t minValue;
    int16_t maxValue;
    uint32_t unk14;
};

struct VisitContext {
    void** target;
    bool* found;
};

struct EntryVisitor {
    Entry* entry;
    uint32_t* result;
    VisitContext* context;
};

struct EntryList {
    void* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
};

extern void* DAT_1459dd780;
FormStandIn* FUN_140152c90(uint32_t formID);
void FUN_140c29e60(EntryList* list, EntryVisitor* visitor);

static inline uint32_t VisitEntry(const Entry& entry, VisitContext* context)
{
    uint32_t result = 1;
    if (DAT_1459dd780 && entry.key == DAT_1459dd780) {
        FormStandIn* form = FUN_140152c90(entry.formID);
        if (form && form->formType == 0x40) {
            if (form->handler.Unk01(*context->target, 0)) {
                *context->found = true;
            }
        }
        result = 0;
    }
    return result;
}

struct Owner {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    Entry* entries;
    uint32_t entryCapacity;
    uint32_t pad8C;
    uint32_t entryCount;
    uint32_t pad94;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    EntryList list;

    uint32_t FUN_140c2a430(VisitContext* context);
};

uint32_t Owner::FUN_140c2a430(VisitContext* context)
{
    uint32_t result = 1;
    uint32_t count = entryCount;
    for (uint32_t i = 0; i < count && result == 1; ++i) {
        result = VisitEntry(entries[i], context);
    }
    if (result == 1) {
        Entry temp;
        temp.key = 0;
        temp.formID = 0;
        temp.unk0C = 0;
        temp.minValue = 0x7fff;
        temp.maxValue = 0x7fff;
        EntryVisitor visitor;
        visitor.entry = &temp;
        visitor.result = &result;
        visitor.context = context;
        FUN_140c29e60(&list, &visitor);
    }
    return result;
}
}   // namespace f4m_140c2a430

// @f4 0x140c2a560
namespace f4m_140c2a560 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool FUN_140c2a560(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_140c2a560(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_140c2a560

// @f4 0x140c2a5d0
namespace f4m_140c2a5d0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_140c2a5d0(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140c2a5d0

// @f4 0x140c2a640
namespace f4m_140c2a640 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool FUN_140c2a640(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140c2a640

// @f4 0x140c2a760
namespace f4m_140c2a760 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140c2a760 { uint64_t key; void* value; ScatterEntry_140c2a760* next; };

struct ScatterTable_140c2a760 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140c2a760* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140c2a760* entries;

    __forceinline ScatterEntry_140c2a760* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_140c2a760* result = 0;
        if (entries) {
            ScatterEntry_140c2a760* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140c2a760 {
    uint8_t pad0[0x20];
    ScatterTable_140c2a760 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140c2a760(Owner_140c2a760* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140c2a760* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140c2a760

// @f4 0x140c2a7f0
namespace f4m_140c2a7f0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140c2a7f0 { uint64_t key; void* value; ScatterEntry_140c2a7f0* next; };

struct ScatterTable_140c2a7f0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140c2a7f0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140c2a7f0* entries;

    __forceinline ScatterEntry_140c2a7f0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_140c2a7f0* result = 0;
        if (entries) {
            ScatterEntry_140c2a7f0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140c2a7f0 {
    uint8_t pad0[0x20];
    ScatterTable_140c2a7f0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140c2a7f0(Owner_140c2a7f0* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140c2a7f0* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140c2a7f0

// @f4 0x140c2a880
namespace f4m_140c2a880 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140c2a880 { uint64_t key; void* value; ScatterEntry_140c2a880* next; };

struct ScatterTable_140c2a880 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140c2a880* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140c2a880* entries;

    __forceinline ScatterEntry_140c2a880* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_140c2a880* result = 0;
        if (entries) {
            ScatterEntry_140c2a880* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140c2a880 {
    uint8_t pad0[0x20];
    ScatterTable_140c2a880 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140c2a880(Owner_140c2a880* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140c2a880* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140c2a880

// @f4 0x140c2a910
namespace f4m_140c2a910 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140c2a910 { uint64_t key; void* value; ScatterEntry_140c2a910* next; };

struct ScatterTable_140c2a910 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140c2a910* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140c2a910* entries;

    __forceinline ScatterEntry_140c2a910* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_140c2a910* result = 0;
        if (entries) {
            ScatterEntry_140c2a910* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140c2a910 {
    uint8_t pad0[0x20];
    ScatterTable_140c2a910 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140c2a910(Owner_140c2a910* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140c2a910* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140c2a910

// @f4 0x140c2a9a0
namespace f4m_140c2a9a0 {
extern unsigned char DAT_145a697c0[];
extern void* DAT_145a697b0;
void* FUN_140c2bf30(void*, void*);

void FUN_140c2a9a0(void* apArg1)
{
    if (DAT_145a697b0 == 0)
    {
        DAT_145a697b0 = FUN_140c2bf30(DAT_145a697c0, apArg1);
    }
}
}   // namespace f4m_140c2a9a0

// @f4 0x140c2a9d0
namespace f4m_140c2a9d0 {
extern unsigned char DAT_145a697c0[];
extern void* DAT_145a697b0;
void* FUN_140c2bf30(void*, void*);

void FUN_140c2a9d0(void* apArg1)
{
    if (DAT_145a697b0 == 0)
    {
        DAT_145a697b0 = FUN_140c2bf30(DAT_145a697c0, apArg1);
    }
}
}   // namespace f4m_140c2a9d0

// @f4 0x140c2aa00
namespace f4m_140c2aa00 {
struct BSTEventSinkBGSActorCellEvent;  // BSTEventSink<BGSActorCellEvent>

// BSTArray<BSTEventSink<BGSActorCellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorCellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSActorCellEvent>*, BSTEventSink<BGSActorCellEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSActorCellEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSActorCellEvent* a, const BSTEventSinkBGSActorCellEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBGSActorCellEventPtrArray& array, BSTEventSinkBGSActorCellEvent*& key, BSTEventSinkBGSActorCellEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSActorCellEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c2aa00

// @f4 0x140c2aa60
namespace f4m_140c2aa60 {
struct BSTEventSinkBGSActorCellEvent;  // BSTEventSink<BGSActorCellEvent>

// BSTArray<BSTEventSink<BGSActorCellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorCellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBGSActorCellEventPtrArray& array, BSTEventSinkBGSActorCellEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSActorCellEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c2aa60

// @f4 0x140c2aac0
namespace f4m_140c2aac0 {
struct BSTEventSinkPlayerUpdateEvent;  // BSTEventSink<PlayerUpdateEvent>

// BSTArray<BSTEventSink<PlayerUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PlayerUpdateEvent>*, BSTEventSink<PlayerUpdateEvent>*>: tells whether two items are the same.
struct BSTEventSinkPlayerUpdateEventEqualFunctor {
    bool operator()(const BSTEventSinkPlayerUpdateEvent* a, const BSTEventSinkPlayerUpdateEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPlayerUpdateEventPtrArray& array, BSTEventSinkPlayerUpdateEvent*& key, BSTEventSinkPlayerUpdateEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPlayerUpdateEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c2aac0

// @f4 0x140c2ab20
namespace f4m_140c2ab20 {
struct BSTEventSinkPlayerUpdateEvent;  // BSTEventSink<PlayerUpdateEvent>

// BSTArray<BSTEventSink<PlayerUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPlayerUpdateEventPtrArray& array, BSTEventSinkPlayerUpdateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPlayerUpdateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c2ab20

// @f4 0x140c2ab80
namespace f4m_140c2ab80 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void FUN_140c2ab80(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140c2ab80

// @f4 0x140c2ac40
namespace f4m_140c2ac40 {
struct Manager140c2ac40 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140c2ac40 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140c2ac40* DAT_145a697b0;
extern Source140c2ac40* DAT_1458cec18;
extern char DAT_145a697c0[];
Manager140c2ac40* FUN_140c2bf30(void* storage, void* source);
void FUN_140c2ef10(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140c2ac40(void* item)
{
    Manager140c2ac40* manager = DAT_145a697b0;
    if (manager == NULL)
    {
        manager = FUN_140c2bf30(DAT_145a697c0, DAT_1458cec18->data);
        DAT_145a697b0 = manager;
    }
    FUN_140c2ef10(manager->items, item);
}
}   // namespace f4m_140c2ac40

// @f4 0x140c2ac90
namespace f4m_140c2ac90 {
void FUN_141b0a730(void* target, void* argument, uint32_t mode);

// src: reasoned name (passes the object held at offset 0 and its argument to FUN_141b0a730 with mode 1, then answers 1).
uint32_t FUN_140c2ac90(void** holder, void* argument)
{
    FUN_141b0a730(*holder, argument, 1);
    return 1;
}
}   // namespace f4m_140c2ac90

// @f4 0x140c2acb0
namespace f4m_140c2acb0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_140c2e6f0(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_140c2acb0(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_140c2acb0(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_140c2e6f0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140c2acb0

// @f4 0x140c2ae20
namespace f4m_140c2ae20 {
struct ScatterEntry_140c2ae20 {
    uint32_t key;
    uint64_t value;
    ScatterEntry_140c2ae20* next;

    ScatterEntry_140c2ae20(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry_140c2ae20* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140c2ae20;
extern ScatterEntry_140c2ae20* FUN_140c2e750(ScatterTable_140c2ae20* table, ScatterEntry_140c2ae20* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140c2ae20 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140c2ae20* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_140c2ae20* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable_140c2ae20::InsertEntry(ScatterEntry_140c2ae20* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140c2ae20* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140c2ae20(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140c2ae20* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140c2ae20* freeEntry = FUN_140c2e750(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_140c2ae20* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140c2ae20(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140c2ae20), entry, sizeof(ScatterEntry_140c2ae20));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140c2ae20(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140c2ae20

// @f4 0x140c2af90
namespace f4m_140c2af90 {
struct HandleKey_140c2af90 {
    uint32_t raw;
    HandleKey_140c2af90() : raw(0) {}
    HandleKey_140c2af90(const HandleKey_140c2af90& o) : raw(o.raw) {}
};

struct ScatterEntry_140c2af90 {
    HandleKey_140c2af90 key;
    ScatterEntry_140c2af90* next;
    ScatterEntry_140c2af90(const HandleKey_140c2af90& newKey, ScatterEntry_140c2af90* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_140c2af90;
extern ScatterEntry_140c2af90* FUN_140c2e7b0(ScatterTable_140c2af90* table, ScatterEntry_140c2af90* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140c2af90 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140c2af90* sentinel;
    bool SetAt(ScatterEntry_140c2af90* entries, uint32_t hash, const HandleKey_140c2af90* key);
};

// src: PC_PDB_2019 0x140c2af90
bool ScatterTable_140c2af90::SetAt(ScatterEntry_140c2af90* entries, uint32_t hash, const HandleKey_140c2af90* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_140c2af90* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140c2af90(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140c2af90* cur = entry;
            do {
                if (cur->key.raw == key->raw) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140c2af90* freeEntry = FUN_140c2e7b0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key.raw, 0);
                    ScatterEntry_140c2af90* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140c2af90(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140c2af90), entry, sizeof(ScatterEntry_140c2af90));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140c2af90(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140c2af90
