// src/f4staging/f4blk_140390000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140395010
namespace f4m_140395010 {
extern "C" void* FUN_140395d70(void* self);

struct RefCounted_140395010 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct Cls_140395010 {
    uint8_t unk00[0x38];
    uint32_t count;
};

extern "C" uint32_t FUN_140395010(Cls_140395010* self, RefCounted_140395010** src)
{
    void* p = FUN_140395d70(self);
    if (p != nullptr) {
        RefCounted_140395010* v = *src;
        *static_cast<RefCounted_140395010**>(p) = v;
        RefCounted_140395010* r = *src;
        if (r != nullptr) {
            _InterlockedIncrement(&r->refCount);
        }
        *static_cast<RefCounted_140395010**>(p) = r;
    }
    return self->count - 1;
}
}   // namespace f4m_140395010

// @f4 0x140395050
namespace f4m_140395050 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, NiPointer<CellLoaderTask>>: one slot of the hash table.
struct UintNiPointerCellLoaderTaskEntry {
    uint32_t key;
    void* value;
    UintNiPointerCellLoaderTaskEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, NiPointer<CellLoaderTask>>>
struct UintNiPointerCellLoaderTaskEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_140395050(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintNiPointerCellLoaderTaskEntryAllocator::FUN_140395050(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(UintNiPointerCellLoaderTaskEntry), 0, false);
}
}   // namespace f4m_140395050

// @f4 0x1403950e0
namespace f4m_1403950e0 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair FUN_1403950e0();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::FUN_1403950e0() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace f4m_1403950e0

// @f4 0x140395190
namespace f4m_140395190 {
extern "C" void FUN_141b138c0(void* q, void* page);

struct RefObj_140395190 {
    virtual void Destroy(uint32_t flags) = 0;
    uint64_t pad08[5];
    volatile long refCount;

    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&refCount);
        if (r == 0) {
            Destroy(1);
        }
        return r;
    }
};

struct Item_140395190 {
    RefObj_140395190* ptr;

    ~Item_140395190() {
        RefObj_140395190* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page_140395190 {
    Item_140395190 items[64];
    Page_140395190* next;
};

struct ChunkQueue_140395190 {
    uint64_t unk00;
    Page_140395190* head;
    Page_140395190** tailNext;
    Page_140395190* tail;
    Page_140395190* freeList;
    Item_140395190* headPtr;
    Item_140395190* curItem;
    uint32_t count;

    void PopFrontPage(Page_140395190* cur, Page_140395190* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            FUN_141b138c0(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Releases queued smart pointers and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue_140395190::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_140395190();
        Page_140395190* cur = head;
        ++curItem;
        if (curItem >= &cur->items[64]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_140395190* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_140395190

// @f4 0x1403952f0
namespace f4m_1403952f0 {
uint64_t FUN_140395ca0(uint64_t, uint32_t);
struct InterlockedWord4At30 {
    uint8_t precedingFields[48];
    volatile long value;
};
class DispatchInterface1403952f0_2a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t FUN_1403952f0(uint64_t arg1, uint8_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    const uint64_t value201 = *reinterpret_cast<const uint64_t*>(value101);
    if (!(value201 == 0)) {
        const uint32_t atomicValue281 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At30*>(value201)->value));
        if (!(atomicValue281 != 0)) {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(value201);
            reinterpret_cast<DispatchInterface1403952f0_2a*>(value201)->Invoke(1);
        }
    }
    const uint64_t value441 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x30) + 8);
    const uint64_t value591 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (value591 < (value441 + 0x200)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) - 1);
        return (value441 + 0x200);
    } else {
        const uint64_t callResult721 = FUN_140395ca0(arg1, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(arg2))));
        *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) - 1);
        return callResult721;
    }
}
}   // namespace f4m_1403952f0

// @f4 0x140395380
namespace f4m_140395380 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140395380(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140395380

// @f4 0x140395490
namespace f4m_140395490 {
// FUN_140395490: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140395490
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140394040(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner_140395490
{
	void*           vtbl;   // 00
	Table_140395490 table;  // 08

	void FUN_140395490(const uint32_t& a_key, void* a_value);
};
void Owner_140395490::FUN_140395490(const uint32_t& a_key, void* a_value)
{
	Table_140395490* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	t->FUN_140394040(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_140395490

// @f4 0x1403954f0
namespace f4m_1403954f0 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1403954f0(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1403954f0(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1403954f0

// @f4 0x140395550
namespace f4m_140395550 {
// FUN_140395550: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140395550
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140394040(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
	void FUN_140395550(const uint32_t& a_key, void* a_value);
};

void Table_140395550::FUN_140395550(const uint32_t& a_key, void* a_value)
{
	Table_140395550* t = this;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	t->FUN_140394040(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_140395550

// @f4 0x1403955a0
namespace f4m_1403955a0 {
// BSTScatterTableEntry<uint, NiPointer<CellLoaderTask>>: one slot of the hash table.
struct UintNiPointerCellLoaderTaskEntry {
    uint32_t key;
    void* value;
    UintNiPointerCellLoaderTaskEntry* next;
};

// BSTScatterTableKernel for keys uint and values NiPointer<CellLoaderTask>: the counts of a hash table.
struct UintNiPointerCellLoaderTaskEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintNiPointerCellLoaderTaskEntry* FUN_1403955a0(UintNiPointerCellLoaderTaskEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintNiPointerCellLoaderTaskEntry* UintNiPointerCellLoaderTaskEntryKernel::FUN_1403955a0(UintNiPointerCellLoaderTaskEntry* entries)
{
    UintNiPointerCellLoaderTaskEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1403955a0

// @f4 0x140395730
namespace f4m_140395730 {
// Does nothing (an empty override or callback).
void FUN_140395730()
{
}
}   // namespace f4m_140395730

// @f4 0x140395740
namespace f4m_140395740 {
void* FUN_140395740(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace f4m_140395740

// @f4 0x140395750
namespace f4m_140395750 {
void* FUN_140395750(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace f4m_140395750

// @f4 0x140395760
namespace f4m_140395760 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1403957d0(void*);

void FUN_140395760(Object* apArg1)
{
    FUN_1403957d0(&apArg1->m8);
}
}   // namespace f4m_140395760

// @f4 0x140395770
namespace f4m_140395770 {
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

bool FUN_140395770(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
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
}   // namespace f4m_140395770

// @f4 0x1403957d0
namespace f4m_1403957d0 {
void FUN_141b107a0(unsigned int* hash, unsigned int key, int unused);

struct HashEntry
{
    unsigned int key;     // 0x00
    void* value;          // 0x08
    HashEntry* next;      // 0x10
};

struct HashTable
{
    unsigned int pad;     // 0x00
    unsigned int capacity; // 0x04
    unsigned int free;    // 0x08
    unsigned int grow;    // 0x0C
    HashEntry* eol;       // 0x10
    void* allocator;      // 0x18
    HashEntry* entries;   // 0x20
};

bool FUN_1403957d0(HashTable* table, const unsigned int* key)
{
    unsigned int hash;
    FUN_141b107a0(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->eol);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1403957d0

// @f4 0x1403958f0
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1403958f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_140395ec0(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_1403958f0(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                FUN_141b107a0(&hash, slot->key, 0);
                FUN_140395ec0(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1403958f0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140395a20
namespace f4m_140395a20 {
struct UnkMap_140395a20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_140395a20
{
    uint64_t unk00;
    UnkMap_140395a20 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_140393b50(UnkMap_140395a20* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_140395a20(UnkOwner_140395a20* a_this, const uint32_t* a_key)
{
    UnkMap_140395a20* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_140393b50(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_140395a20

// @f4 0x140395a70
namespace f4m_140395a70 {
uintptr_t FUN_140393b50(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_140395a70(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_140393b50(self, a, b, c, scratch);
}
}   // namespace f4m_140395a70

// @f4 0x140395a90
namespace f4m_140395a90 {
void FUN_140395b40(void*, void*);

void* FUN_140395a90(void* apArg1, void* apArg2)
{
    FUN_140395b40(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_140395a90

// @f4 0x140395ab0
namespace f4m_140395ab0 {
void FUN_141b107a0(uint32_t& crc, uint32_t key, uint32_t seed);

struct RefCounted;

struct RefPointer {
    RefCounted* object;
};

struct ScatterEntry {
    uint32_t key;
    RefPointer value;
    ScatterEntry* next;
};

struct CopyValue {
    RefPointer* out;
};

struct RefScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t unk0C;
    ScatterEntry* sentinel;
    uint64_t unk18;
    ScatterEntry* entries;

    bool FUN_1403939f0(ScatterEntry* table, uint32_t hash, const uint32_t& key, const CopyValue& copy);
};

struct RefScatterOwner {
    const void* const* vtable;
    RefScatterTable table;

    bool FUN_140395ab0(const uint32_t& key, RefPointer& out);
};

bool RefScatterOwner::FUN_140395ab0(const uint32_t& key, RefPointer& out)
{
    RefScatterTable& map = table;
    uint32_t hash;
    FUN_141b107a0(hash, key, 0);
    CopyValue copy = {&out};
    return map.FUN_1403939f0(map.entries, hash, key, copy);
}
}   // namespace f4m_140395ab0

// @f4 0x140395b10
namespace f4m_140395b10 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_1403939f0(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_140395b10(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_1403939f0(a, b, c, d, &value);
}
}   // namespace f4m_140395b10

// @f4 0x140395b40
namespace f4m_140395b40 {
extern "C" {
    void FUN_141b107a0(uint32_t* outHash, uint32_t key, int seed);
    void FUN_140394c20(void* dst, const void* src);
}

struct ValObj_140395b40 {
    void (**vtbl)(...);
    uint8_t pad08[0x28];
    volatile long uiRefCount;
    void Destroy(uint32_t flag) {
        reinterpret_cast<void (*)(ValObj_140395b40*, uint32_t)>(vtbl[0])(this, flag);
    }
};
struct Entry_140395b40 {
    uint32_t key;
    uint32_t pad04;
    ValObj_140395b40* val;
    Entry_140395b40* next;
};

struct Iter_140395b40 {
    Entry_140395b40* cur;
    Entry_140395b40* end;
};

struct Table_140395b40 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry_140395b40* sentinel;
    uint64_t pad18;
    Entry_140395b40* entries;

    Iter_140395b40 RemoveAtImpl(Iter_140395b40 pos);
};

// Erases an occupied entry from the scatter table and returns the next valid iterator.
// src: PC_PDB_2019 0x140395b40
Iter_140395b40 Table_140395b40::RemoveAtImpl(Iter_140395b40 pos)
{
    Entry_140395b40* cur = pos.cur;
    if (cur) {
        Entry_140395b40* next = cur->next;
        if (next) {
            Entry_140395b40* toFree;
            if (next == sentinel) {
                uint32_t h;
                FUN_141b107a0(&h, cur->key, 0);
                Entry_140395b40* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    if (bucket->next != cur) {
                        do {
                            bucket = bucket->next;
                        } while (bucket->next != cur);
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                FUN_140394c20(cur, next);
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            ValObj_140395b40* v = toFree->val;
            toFree->next = 0;
            if (v && _InterlockedDecrement(&v->uiRefCount) == 0) {
                v->Destroy(1);
            }
            ++freeCount;
        }
        bool go = true;
        Entry_140395b40* end = pos.end;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Iter_140395b40 ret;
    ret.cur = cur;
    ret.end = pos.end;
    return ret;
}
}   // namespace f4m_140395b40

// @f4 0x140395c40
namespace f4m_140395c40 {
// FUN_140395c40: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140395c40
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1403939f0(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void FUN_140395c40(const uint32_t& a_key, void* a_value);
};

void Table_140395c40::FUN_140395c40(const uint32_t& a_key, void* a_value)
{
	Table_140395c40* t = this;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_1403939f0(t->entries, hash, a_key, value);
}
}   // namespace f4m_140395c40

// @f4 0x140395ca0
namespace f4m_140395ca0 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void FUN_141b138c0(Object* object, Node* node);

void FUN_140395ca0(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        FUN_141b138c0(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_140395ca0

// @f4 0x140395d20
namespace f4m_140395d20 {
struct UnkMap_140395d20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_140393b50(UnkMap_140395d20* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_140395d20(UnkMap_140395d20* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_140393b50(map, map->entries, hash, key, &found);
}
}   // namespace f4m_140395d20

// @f4 0x140395d70
namespace f4m_140395d70 {
extern "C" void* FUN_141b138a0(void*, uint32_t sz);
struct Block {
    char data[0x200];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* FUN_140395d70(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)FUN_141b138a0(q, 0x208);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace f4m_140395d70

// @f4 0x140395ec0
namespace f4m_140395ec0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_1403955a0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140395ec0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_1403955a0(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140395ec0
