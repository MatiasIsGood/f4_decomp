// src/f4staging/f4blk_1426e0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x1426ea030
namespace f4m_1426ea030 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int*) throw();
void FUN_141324470(void* p, void* x) throw();
void FUN_1426ff320(void* p) throw();

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* data;
};

struct Elem {
    long refCount;
    BSFixedString name;
};

struct Variant {
    int state;
    Elem** items;
};

void FUN_1426ea030(Variant* v)
{
    if (v->state == 1) {
        FUN_141324470(&v->items, 0);
        v->state = 0;
    } else if ((uint32_t)v->state > 1) {
        for (uint32_t i = 0; i < (uint32_t)v->state; ++i) {
            Elem* e = v->items[i];
            if (e && _InterlockedDecrement(&e->refCount) == 0) {
                FUN_1426ff320(e);
                e->name.~BSFixedString();
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                DAT_1438cc980.Deallocate(e, false);
            }
        }
        Elem** items = v->items;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(items, false);
        v->state = 0;
    } else {
        v->state = 0;
    }
}
}   // namespace f4m_1426ea030

// @f4 0x1426ea120
namespace f4m_1426ea120 {
// FUN_1426ea120: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void FUN_1426ea120(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void FUN_141b138c0(SlotPool* pool, SlotBlock* block);

void SlotPool::FUN_1426ea120(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            FUN_141b138c0(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_1426ea120

// @f4 0x1426ea1e0
namespace f4m_1426ea1e0 {
struct Entry_1426ea1e0 {
    uint32_t kind;  // 00
    char pad04[4];
    void* a;        // 08
    void* b;        // 10
};
struct Vector_1426ea1e0 {
    char pad00[8];
    Entry_1426ea1e0* data;  // 08
};

// Constructs count entries (kind 0x10000, both pointers null) from position index.
void FUN_1426ea1e0(Vector_1426ea1e0* vector, uint32_t index, uint32_t count)
{
    Entry_1426ea1e0* entry = vector->data + index;
    if (count) {
        size_t n = count;
        do {
            if (entry) {
                entry->kind = 0x10000;
                entry->b = 0;
                entry->a = 0;
            }
            ++entry;
        } while (--n);
    }
}
}   // namespace f4m_1426ea1e0

// @f4 0x1426ea220
namespace f4m_1426ea220 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void FUN_141b41d70(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void FUN_1426ea220(TargetObject* object, void* value, void* context, void** source)
{
    if (object == NULL)
        return;
    FUN_141b41d70(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    object->unknown010 = value;
}
}   // namespace f4m_1426ea220

// @f4 0x1426ea270
namespace f4m_1426ea270 {
uint64_t FUN_141b41d70(uint64_t, uint64_t);
struct InterlockedWord4At0 {
    volatile long value;
};

void FUN_1426ea270(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        FUN_141b41d70(arg1, arg3);
        const uint64_t value371 = *reinterpret_cast<const uint64_t*>(arg4);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value371;
        const uint64_t value441 = *reinterpret_cast<const uint64_t*>(arg4);
        if (!(value441 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At0*>(value441)->value);
        }
        const uint64_t value551 = *reinterpret_cast<const uint64_t*>(arg4 + 0x8);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value551;
        const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg4 + 0x8);
        if (!(value631 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At0*>(value631)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg2;
    }
}
}   // namespace f4m_1426ea270

// @f4 0x1426ea2d0
namespace f4m_1426ea2d0 {
extern "C" void FUN_141b41d70(void* self, const void* other);
extern "C" void FUN_1426fd360(void* self, void* arg);

extern "C" void FUN_1426ea2d0(void* self, void* a2, void* a3, void* a4)
{
    if (self == nullptr)
        return;
    FUN_141b41d70(self, a3);
    FUN_1426fd360(reinterpret_cast<uint8_t*>(self) + 8, a4);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20) = a2;
}
}   // namespace f4m_1426ea2d0

// @f4 0x1426ea320
namespace f4m_1426ea320 {
struct RefCounted_1426ea320
{
    long refCount;   
};

struct Source_1426ea320
{
    uint32_t kind;                   
    uint32_t unk04;                  
    RefCounted_1426ea320* ptr;       
};

struct Dest_1426ea320
{
    uint64_t unk00;                  
    uint32_t kind;                   
    uint32_t unk0c;                  
    RefCounted_1426ea320* ptr;       
    void* extra;                     
};

void FUN_1426ea320(Dest_1426ea320* dest, void* arg, uint64_t* srcA, Source_1426ea320* srcB)
{
    if (!dest)
        return;

    dest->unk00 = *srcA;
    dest->kind = srcB->kind;

    if (dest->kind == 1)
    {
        RefCounted_1426ea320** slot = &dest->ptr;
        if (slot != 0)
        {
            *slot = srcB->ptr;
            if (srcB->ptr != 0)
                _InterlockedIncrement(&srcB->ptr->refCount);
        }
    }
    else
    {
        dest->ptr = srcB->ptr;
    }

    dest->extra = arg;
}
}   // namespace f4m_1426ea320

// @f4 0x1426ea370
namespace f4m_1426ea370 {
void FUN_141b14580(void*);

void FUN_1426ea370(void* apArg1)
{
    FUN_141b14580(*(void**)apArg1);
}
}   // namespace f4m_1426ea370

// @f4 0x1426ea380
namespace f4m_1426ea380 {
void FUN_141b14580(void*);

void FUN_1426ea380(void* apArg1)
{
    FUN_141b14580(*(void**)apArg1);
}
}   // namespace f4m_1426ea380

// @f4 0x1426ea390
namespace f4m_1426ea390 {
void FUN_1426e93b0(void*);

class TESObjectREFR {
public:
    void ClearExtraDataList();
};

void TESObjectREFR::ClearExtraDataList()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x10) = nullptr;
    FUN_1426e93b0(this);
}
}   // namespace f4m_1426ea390

// @f4 0x1426ea3a0
namespace f4m_1426ea3a0 {
extern "C" {
    void FUN_140cf8360(void* param);
    void FUN_141b41e60(void* self);
}

struct BSFixedStringTarget {
    uint64_t unk_field_0;
    uint64_t unk_field_8;
    uint64_t unk_field_10;
    uint64_t unk_field_18;
};

void FUN_1426ea3a0(BSFixedStringTarget* self) {
    self->unk_field_18 = 0;

    void* arg_rcx = static_cast<void*>(reinterpret_cast<uint8_t*>(self) + 0x8);
    FUN_140cf8360(arg_rcx);

    FUN_141b41e60(self);
}
}   // namespace f4m_1426ea3a0

// @f4 0x1426ea450
namespace f4m_1426ea450 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1426ea450(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1426ea450(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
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
}   // namespace f4m_1426ea450

// @f4 0x1426ea500
namespace f4m_1426ea500 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1412dcc10(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool FUN_1426ea500(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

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
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        FUN_1412dcc10(destination, &found->value);
    return result;
}
}   // namespace f4m_1426ea500

// @f4 0x1426ea5a0
namespace f4m_1426ea5a0 {
extern "C" void FUN_141b10830(void* out, void* data, uint32_t len);
extern "C" void FUN_1426e9520(void* self, void* value);

struct Cls_1426ea5a0 {
    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08[0x8];
    void* unk10;
    uint8_t unk18[0x8];
    void* unk20;
};

struct Node_1426ea5a0 {
    void* key;
    uint8_t unk08[0x10];
    Node_1426ea5a0* next;
};

extern "C" bool FUN_1426ea5a0(Cls_1426ea5a0* self, void** keyPtr, void* out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *keyPtr, 0);
    Node_1426ea5a0* found = nullptr;
    void* table = self->unk20;
    if (table != nullptr) {
        uint32_t mask = self->unk04 - 1;
        Node_1426ea5a0* node = reinterpret_cast<Node_1426ea5a0*>(
            reinterpret_cast<uint8_t*>(table) + (static_cast<uint64_t>(mask & hash) << 5));
        if (node != nullptr && node->next != nullptr) {
            void* key = *keyPtr;
            do {
                if (node->key == key) {
                    found = node;
                    break;
                }
                node = node->next;
                if (node == nullptr) {
                    break;
                }
            } while (node != self->unk10);
        }
    }
    bool result = found != nullptr;
    if (result) {
        FUN_1426e9520(out, reinterpret_cast<uint8_t*>(found) + 8);
    }
    return result;
}
}   // namespace f4m_1426ea5a0

// @f4 0x1426ea640
namespace f4m_1426ea640 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_1426ea640

// @f4 0x1426ea6a0
namespace f4m_1426ea6a0 {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* FUN_1426ea6a0(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace f4m_1426ea6a0

// @f4 0x1426ea6f0
namespace f4m_1426ea6f0 {
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[0x20];
        Entry* next;
    };

    Entry* FUN_1426ea6f0(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::FUN_1426ea6f0(Entry* entries)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1426ea6f0

// @f4 0x1426ea750
namespace f4m_1426ea750 {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* FUN_1426ea750(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace f4m_1426ea750

// @f4 0x1426ea7a0
namespace f4m_1426ea7a0 {
// FUN_1426ea7a0: the first entry in [a_begin, a_end) whose pointer at +0x18 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1426ea7a0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1426ea7a0(const Entry_1426ea7a0* a_it, const Entry_1426ea7a0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1426ea7a0* FUN_1426ea7a0(Entry_1426ea7a0* a_begin, Entry_1426ea7a0* a_end)
{
    while (IsEmpty_1426ea7a0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1426ea7a0

// @f4 0x1426ea7c0
namespace f4m_1426ea7c0 {
// FUN_1426ea7c0: the first entry in [a_begin, a_end) whose pointer at +0x18 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1426ea7c0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1426ea7c0(const Entry_1426ea7c0* a_it, const Entry_1426ea7c0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1426ea7c0* FUN_1426ea7c0(Entry_1426ea7c0* a_begin, Entry_1426ea7c0* a_end)
{
    while (IsEmpty_1426ea7c0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1426ea7c0

// @f4 0x1426ea7e0
namespace f4m_1426ea7e0 {
struct Holder
{
    void* value;
};

void* FUN_1426ea7e0(const Holder* holder)
{
    return holder->value;
}
}   // namespace f4m_1426ea7e0

// @f4 0x1426ea7f0
namespace f4m_1426ea7f0 {
extern "C" uint64_t FUN_1426ea7f0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1426ea7f0

// @f4 0x1426ea810
namespace f4m_1426ea810 {
extern "C" uint64_t FUN_1426ea810(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1426ea810

// @f4 0x1426ea830
namespace f4m_1426ea830 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t FUN_1426ea830(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace f4m_1426ea830

// @f4 0x1426ea850
namespace f4m_1426ea850 {
extern "C" uint64_t FUN_1426ea850(void* a1, uint64_t a2, uint32_t a3)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(a1) + 4);
    uint64_t masked = static_cast<uint64_t>(val - 1) & a3;
    uint64_t offset = masked + (masked * 4);
    return a2 + (offset * 8);
}
}   // namespace f4m_1426ea850

// @f4 0x1426ea870
namespace f4m_1426ea870 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t FUN_1426ea870(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace f4m_1426ea870

// @f4 0x1426ea890
namespace f4m_1426ea890 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t FUN_1426ea890(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace f4m_1426ea890

// @f4 0x1426ea8b0
namespace f4m_1426ea8b0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_1426ea8b0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1426ea8b0

// @f4 0x1426ea8c0
namespace f4m_1426ea8c0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_1426ea8c0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1426ea8c0

// @f4 0x1426ea8d0
namespace f4m_1426ea8d0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_1426ea8d0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1426ea8d0

// @f4 0x1426ea8e0
namespace f4m_1426ea8e0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_1426ea8e0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1426ea8e0

// @f4 0x1426ea8f0
namespace f4m_1426ea8f0 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1426ea8f0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_1426ea8f0(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1426ea8f0::FUN_1426ea8f0(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1426ea8f0

// @f4 0x1426ea930
namespace f4m_1426ea930 {
struct AttenIndexArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct AttenIndexPair
{
    uint32_t uiIndex;
    float fVolume;
};

struct ScrapFunctor
{
    const void* vftable;
    BSScrapArrayAllocator* allocator;
};

extern "C" {
extern const unsigned char DAT_142c49db8[];
bool FUN_141b10d50(BSTArrayBase* base, ScrapFunctor* functor, uint32_t count, uint32_t elemSize);
}

// BSTArray<AttenIndexPair,BSScrapArrayAllocator>::InitialSetup  // src: PDB 1.10.155
bool AttenIndexArrayInitialSetup_1426ea930(AttenIndexArray* this_, uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    this_->base.size = 0;
    uint32_t initial = aiInitialSize;
    if (aiReserveSize > aiInitialSize)
        aiInitialSize = aiReserveSize;

    ScrapFunctor functor;
    functor.allocator = &this_->allocator;
    functor.vftable = DAT_142c49db8;

    bool result = FUN_141b10d50(&this_->base, &functor, aiInitialSize, sizeof(AttenIndexPair));
    if (result && initial != 0)
    {
        uint64_t* pBuffer = (uint64_t*)this_->allocator.data;
        for (uint64_t i = initial; i != 0; --i)
        {
            if (pBuffer != nullptr)
                *pBuffer = 0;
            ++pBuffer;
        }
        this_->base.size = initial;
    }
    return result;
}
}   // namespace f4m_1426ea930

// @f4 0x1426eaa30
namespace f4m_1426eaa30 {
// Does nothing (an empty override or callback).
void FUN_1426eaa30()
{
}
}   // namespace f4m_1426eaa30

// @f4 0x1426eaa40
namespace f4m_1426eaa40 {
// Does nothing (an empty override or callback).
void FUN_1426eaa40()
{
}
}   // namespace f4m_1426eaa40

// @f4 0x1426eaa50
namespace f4m_1426eaa50 {
void* FUN_1426eaa50(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1426eaa50

// @f4 0x1426eaa60
namespace f4m_1426eaa60 {
void* FUN_1426eaa60(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1426eaa60

// @f4 0x1426eaa70
namespace f4m_1426eaa70 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

unsigned int FUN_1426eaa70(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1426eaa70

// @f4 0x1426eaa80
namespace f4m_1426eaa80 {
struct Object_1426eaa80 {
    char pad00[0x10];
    int32_t mode : 3;  // 10
};

// Returns the signed 3-bit field at +0x10.
int32_t FUN_1426eaa80(Object_1426eaa80* object)
{
    return object->mode;
}
}   // namespace f4m_1426eaa80

// @f4 0x1426eaa90
namespace f4m_1426eaa90 {
class NiAVObject {
public:
    bool FUN_1426eaa90();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::FUN_1426eaa90()
{
    return flags == 0;
}
}   // namespace f4m_1426eaa90

// @f4 0x1426eaaa0
namespace f4m_1426eaaa0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

unsigned int FUN_1426eaaa0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1426eaaa0

// @f4 0x1426eaab0
namespace f4m_1426eaab0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int FUN_1426eaab0(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1426eaab0

// @f4 0x1426eaac0
namespace f4m_1426eaac0 {
// Returns the object it is handed unchanged.
void* FUN_1426eaac0(void* object)
{
    return object;
}
}   // namespace f4m_1426eaac0

// @f4 0x1426eaad0
namespace f4m_1426eaad0 {
// Returns the object it is handed unchanged.
void* FUN_1426eaad0(void* object)
{
    return object;
}
}   // namespace f4m_1426eaad0

// @f4 0x1426eaae0
namespace f4m_1426eaae0 {
// Returns the object it is handed unchanged.
void* FUN_1426eaae0(void* object)
{
    return object;
}
}   // namespace f4m_1426eaae0

// @f4 0x1426eaaf0
namespace f4m_1426eaaf0 {
// Returns the object it is handed unchanged.
void* FUN_1426eaaf0(void* object)
{
    return object;
}
}   // namespace f4m_1426eaaf0

// @f4 0x1426eab00
namespace f4m_1426eab00 {
void* FUN_1426eab00(void* rcx)
{
    if (*(uint32_t*)rcx > 1) {
        return *(void**)((uintptr_t)rcx + 8);
    } else {
        return (void*)((uintptr_t)rcx + 8);
    }
}
}   // namespace f4m_1426eab00

// @f4 0x1426eab10
namespace f4m_1426eab10 {
void* FUN_1426eab10(void* rcx)
{
    if (*(uint32_t*)rcx > 1) {
        return *(void**)((uintptr_t)rcx + 8);
    } else {
        return (void*)((uintptr_t)rcx + 8);
    }
}
}   // namespace f4m_1426eab10

// @f4 0x1426eab20
namespace f4m_1426eab20 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int FUN_1426eab20(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_1426eab20

// @f4 0x1426eab30
namespace f4m_1426eab30 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int FUN_1426eab30(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_1426eab30

// @f4 0x1426eab40
namespace f4m_1426eab40 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int FUN_1426eab40(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_1426eab40

// @f4 0x1426eab50
namespace f4m_1426eab50 {
// An object with a dword field at 0x38.
struct DwordOwner
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    uint32_t unk38;   // 0x38
};

// Reads the dword at 0x38.
uint32_t FUN_1426eab50(DwordOwner* owner)
{
    return owner->unk38;
}
}   // namespace f4m_1426eab50

// @f4 0x1426eab60
namespace f4m_1426eab60 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1426eab60 {
    int value;
};

// Returns the object's value field.
int FUN_1426eab60(Owner_1426eab60* self) { return self->value; }
}   // namespace f4m_1426eab60

// @f4 0x1426eab70
namespace f4m_1426eab70 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1426eab70 {
    int value;
};

// Returns the object's value field.
int FUN_1426eab70(Owner_1426eab70* self) { return self->value; }
}   // namespace f4m_1426eab70

// @f4 0x1426eab80
namespace f4m_1426eab80 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1426eab80 {
    int value;
};

// Returns the object's value field.
int FUN_1426eab80(Owner_1426eab80* self) { return self->value; }
}   // namespace f4m_1426eab80

// @f4 0x1426eab90
namespace f4m_1426eab90 {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8_1426eab90(const uint32_t* fields) {
    return fields[1] - fields[2];
}
}   // namespace f4m_1426eab90

// @f4 0x1426eaba0
namespace f4m_1426eaba0 {
struct Object_1426eaba0
{
    uint32_t FUN_1426eaba0() const;

    uint8_t unk00[0x4];
    uint32_t total; // 0x04
    uint32_t used; // 0x08
};

// The difference of the two counts.
uint32_t Object_1426eaba0::FUN_1426eaba0() const
{
    return total - used;
}
}   // namespace f4m_1426eaba0

// @f4 0x1426eabb0
namespace f4m_1426eabb0 {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8_1426eabb0(const uint32_t* fields) {
    return fields[1] - fields[2];
}
}   // namespace f4m_1426eabb0

// @f4 0x1426eabc0
namespace f4m_1426eabc0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int FUN_1426eabc0(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1426eabc0

// @f4 0x1426eabd0
namespace f4m_1426eabd0 {
extern char DAT_1438bced0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1426eabd0() const;
};

const void* BGSProcedureRangeExecState::FUN_1426eabd0() const
{
    return &DAT_1438bced0;
}
}   // namespace f4m_1426eabd0

// @f4 0x1426eabe0
namespace f4m_1426eabe0 {
extern char DAT_1438bced4;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1426eabe0() const;
};

const void* BGSProcedureRangeExecState::FUN_1426eabe0() const
{
    return &DAT_1438bced4;
}
}   // namespace f4m_1426eabe0

// @f4 0x1426eabf0
namespace f4m_1426eabf0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1426eabf0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1426eabf0

// @f4 0x1426eac00
namespace f4m_1426eac00 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1426eac00(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1426eac00

// @f4 0x1426eac10
namespace f4m_1426eac10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1426eac10(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1426eac10

// @f4 0x1426eac20
namespace f4m_1426eac20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1426eac20(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1426eac20

// @f4 0x1426eac30
namespace f4m_1426eac30 {
// Doubles the entry array of a scatter table (8 entries the first time) and inserts the used entries of the old
// array again; its arrays come from a scrap heap.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

class ScrapHeap  // src: CommonLibF4 (RE/Bethesda/MemoryManager.h); a private stand-in
{
public:
    void* FUN_141b13f70(uint64_t size, uint32_t alignment);  // ScrapHeap::Allocate (src: CommonLibF4 id 1085394)
    void FUN_141b14580(void* block);                          // ScrapHeap::Deallocate (src: CommonLibF4 id 923307)
};

// A BSTScatterTable on a scrap heap (field names after CommonLibF4); a private stand-in until include/ has it.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    void FUN_1426eb380(Entry* table, uint32_t hash, const Entry& item);  // inserts a key and value
    void FUN_1426eac30();

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;
    ScrapHeap* allocator;
    Entry* entries;
};

void ScatterTable::FUN_1426eac30()
{
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    Entry* newEntries = static_cast<Entry*>(allocator->FUN_141b13f70(newCapacity * sizeof(Entry), 16));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries)
    {
        Entry* entry = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count)
        {
            entry->next = 0;
            ++entry;
        }
    }

    if (oldEntries)
    {
        Entry* entry = oldEntries;
        uint32_t count = oldCapacity;
        while (count--)
        {
            if (entry->next)
                FUN_1426eb380(entries, HashKey(entry->key), *entry);
            ++entry;
        }
        allocator->FUN_141b14580(oldEntries);
    }
}
}   // namespace f4m_1426eac30

// @f4 0x1426ead00
namespace f4m_1426ead00 {
struct HashEntry
{
    unsigned long long key;
    unsigned long long value[2];
    HashEntry* next;
};

void* FUN_141b13f70(void* allocator, unsigned long long size, unsigned int alignment);
void FUN_141b14580(void* allocator, void* memory);
void FUN_141b10830(unsigned int* hash, unsigned long long key, unsigned int seed);

struct HashTable
{
    unsigned int pad0;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    unsigned long long pad10;
    void* allocator;
    HashEntry* entries;

    void FUN_1426eb4d0(HashEntry* table, unsigned int hash, HashEntry* entry);
    void FUN_1426ead00();
};

void HashTable::FUN_1426ead00()
{
    unsigned int oldCapacity = capacity;
    HashEntry* oldEntries = entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    HashEntry* newEntries = (HashEntry*)FUN_141b13f70(allocator, (unsigned long long)newCapacity * sizeof(HashEntry), 16);
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries) {
        for (unsigned int i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }

    if (oldEntries) {
        HashEntry* entry = oldEntries;
        while (oldCapacity) {
            --oldCapacity;
            if (entry->next) {
                unsigned int hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_1426eb4d0(entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b14580(allocator, oldEntries);
    }
}
}   // namespace f4m_1426ead00

// @f4 0x1426eadd0
namespace f4m_1426eadd0 {
struct Entry_1426eadd0 {
    uint64_t key;
    uint8_t pad_key[24];
    Entry_1426eadd0* next;
};

extern "C" Entry_1426eadd0* FUN_141b13f70(void* alloc, size_t size, size_t align);
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
extern "C" void FUN_1426eb670(void* table, Entry_1426eadd0* entries, uint32_t hash, Entry_1426eadd0* src);
extern "C" void FUN_141b14580(void* alloc, void* ptr);

struct ScatterTable_1426eadd0 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    void* sentinel;
    void* alloc;
    Entry_1426eadd0* entries;
    void Rehash();
};

static inline Entry_1426eadd0* AllocEntries_1426eadd0(void* alloc, uint32_t n) {
    return FUN_141b13f70(alloc, sizeof(Entry_1426eadd0) * n, 0x10);
}

// Doubles scatter table capacity, clears buckets, and re-inserts active entries.
// src: reasoned name
void ScatterTable_1426eadd0::Rehash()
{
    uint32_t oldCap = capacity;
    Entry_1426eadd0* oldEntries = entries;
    uint32_t newCap = oldCap ? oldCap * 2 : 8;
    Entry_1426eadd0* newEntries = AllocEntries_1426eadd0(alloc, newCap);
    capacity = newCap;
    freeCount = newCap;
    entries = newEntries;
    lastFree = newCap;
    if (newEntries != NULL && newCap != 0) {
        Entry_1426eadd0* p = newEntries;
        uint32_t n = newCap;
        do {
            p->next = NULL;
            ++p;
            --n;
        } while (n != 0);
    }
    if (oldEntries != NULL) {
        Entry_1426eadd0* cur = oldEntries;
        while (oldCap != 0) {
            --oldCap;
            if (cur->next != NULL) {
                uint32_t h;
                FUN_141b10830(&h, cur->key, 0);
                FUN_1426eb670(this, entries, h, cur);
            }
            ++cur;
        }
        FUN_141b14580(alloc, oldEntries);
    }
}
}   // namespace f4m_1426eadd0

// @f4 0x1426eaea0
namespace f4m_1426eaea0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b10830(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_1426eaea0
{
    unsigned __int64 key;
    void* value;
    void* value2;
    Entry_FUN_1426eaea0* next;
};

struct Table_FUN_1426eaea0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_1426eaea0* entries;
};

void FUN_1426eb7c0(Table_FUN_1426eaea0* table, Entry_FUN_1426eaea0* entries, unsigned int hash, Entry_FUN_1426eaea0* source);

void FUN_1426eaea0(Table_FUN_1426eaea0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_1426eaea0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_1426eaea0* entries = (Entry_FUN_1426eaea0*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_1426eaea0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_1426eaea0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b10830(&hash, e->key, 0);
                FUN_1426eb7c0(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1426eaea0

// @f4 0x1426eafb0
namespace f4m_1426eafb0 {
struct UnkTable_1426eafb0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1426eafb0
{
    uint64_t unk00;
    UnkTable_1426eafb0 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1426e69f0(UnkTable_1426eafb0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_1426eafb0(UnkOwner_1426eafb0* owner, uint64_t* key)
{
    UnkTable_1426eafb0* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_1426e69f0(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1426eafb0
