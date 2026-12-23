// src/f4staging/f4blk_140120000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14012b0f0
namespace f4m_14012b0f0 {
// src: PC_PDB_2019 0x14012b0f0

class TESQuest
{
public:
    bool QRunning() const;

private:
    char m_kUnused00[0xf4];  // +0x00

    union
    {
        unsigned char ucFlags;           // +0xf4
        volatile unsigned char vcFlags;  // +0xf4
    };

    char m_kUnusedF5[0x2d0 - 0xf5];  // +0xf5
    void* spPromoteTask;             // +0x2d0
};

bool TESQuest::QRunning() const
{
    unsigned char ucStopped;

    return (ucFlags & 1) != 0 && ((ucStopped = vcFlags >> 7) & 1) == 0 && spPromoteTask == 0;
}
}   // namespace f4m_14012b0f0

// @f4 0x14012b120
namespace f4m_14012b120 {
extern uint8_t DAT_142e0f798;

uint32_t FUN_14012b120()
{
    return DAT_142e0f798;
}
}   // namespace f4m_14012b120

// @f4 0x14012b130
namespace f4m_14012b130 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14012b130 {
    uint8_t unknown0[40];
    int value;
};

// Reads the value through argument 1.
int FUN_14012b130(Owner_14012b130* p) { return p->value; }
}   // namespace f4m_14012b130

// @f4 0x14012b140
namespace f4m_14012b140 {
// Returns the object itself.
void* FUN_14012b140(void* self) { return self; }
}   // namespace f4m_14012b140

// @f4 0x14012b150
namespace f4m_14012b150 {
// src: reasoned name

extern unsigned char DAT_1436d5504[];

void* FUN_14012b150()
{
    return DAT_1436d5504;
}
}   // namespace f4m_14012b150

// @f4 0x14012b160
namespace f4m_14012b160 {
// src: reasoned name

extern unsigned char DAT_1436d5500[];

void* FUN_14012b160()
{
    return DAT_1436d5500;
}
}   // namespace f4m_14012b160

// @f4 0x14012b170
namespace f4m_14012b170 {
// src: reasoned name

extern unsigned char DAT_1436d5508[];

void* FUN_14012b170()
{
    return DAT_1436d5508;
}
}   // namespace f4m_14012b170

// @f4 0x14012b180
namespace f4m_14012b180 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14012b180 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int FUN_14012b180(Owner_14012b180* p) { return p->value; }
}   // namespace f4m_14012b180

// @f4 0x14012b190
namespace f4m_14012b190 {
struct RefObject_14012b190
{
    virtual void Release(int flags) = 0;

    long refCount;              
};

struct SourceObject_14012b190
{
    uint8_t unk00[0xB0];
    RefObject_14012b190* ref;             
};

void FUN_14012b190(SourceObject_14012b190* source, RefObject_14012b190** slot)
{
    RefObject_14012b190* incoming = source->ref;
    RefObject_14012b190* previous = *slot;

    if (incoming != previous)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        *slot = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release(1);
    }
}
}   // namespace f4m_14012b190

// @f4 0x14012b1d0
namespace f4m_14012b1d0 {
// Returns the address of the second pointer-sized field of the object.
void** FUN_14012b1d0(void** self)
{
    return &self[1];
}
}   // namespace f4m_14012b1d0

// @f4 0x14012b1e0
namespace f4m_14012b1e0 {
// Returns the address of the second pointer-sized field of the object.
void** FUN_14012b1e0(void** self)
{
    return &self[1];
}
}   // namespace f4m_14012b1e0

// @f4 0x14012b1f0
namespace f4m_14012b1f0 {
int32_t* FUN_14012b1f0(int32_t* value)
{
    return value + 1;
}
}   // namespace f4m_14012b1f0

// @f4 0x14012b200
namespace f4m_14012b200 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14012b200(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14012b200

// @f4 0x14012b210
namespace f4m_14012b210 {
char* FUN_14012b210(char* block)
{
    return block + 8;
}
}   // namespace f4m_14012b210

// @f4 0x14012b220
namespace f4m_14012b220 {
struct Holder
{
    void* unk00;
    void* unk08;
};

void** FUN_14012b220(Holder* self)
{
    return &self->unk08;
}
}   // namespace f4m_14012b220

// @f4 0x14012b230
namespace f4m_14012b230 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14012b230(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14012b230

// @f4 0x14012b240
namespace f4m_14012b240 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* FUN_14012b240(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_14012b240

// @f4 0x14012b250
namespace f4m_14012b250 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14012b250(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14012b250

// @f4 0x14012b260
namespace f4m_14012b260 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14012b260(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14012b260

// @f4 0x14012b270
namespace f4m_14012b270 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14012b270(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14012b270

// @f4 0x14012b280
namespace f4m_14012b280 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14012b280(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14012b280

// @f4 0x14012b290
namespace f4m_14012b290 {
struct Obj {
    char m_pad_0x0[0x330];
    void* m_value;
};

void* FUN_14012b290(Obj* self) { return self->m_value; }
}   // namespace f4m_14012b290

// @f4 0x14012b2a0
namespace f4m_14012b2a0 {
struct Obj {
    char m_pad_0x0[0x2d0];
    void* m_value;
};

bool FUN_14012b2a0(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_14012b2a0

// @f4 0x14012b2b0
namespace f4m_14012b2b0 {
// An object with packed flags at +0xf4.  src: reasoned name
struct Flags {
    char unknown000[0xf4];
    uint16_t bits;

    uint32_t FUN_14012b2b0() const;
};

// The 1-bit field at bit 7.
uint32_t Flags::FUN_14012b2b0() const
{
    return (bits >> 7) & 1;
}
}   // namespace f4m_14012b2b0

// @f4 0x14012b2c0
namespace f4m_14012b2c0 {
struct Record_14012b2c0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
};
unsigned int FUN_14012b2c0(const Record_14012b2c0* record)
{
    return record->unk0c & 0x1u;
}
}   // namespace f4m_14012b2c0

// @f4 0x14012b2d0
namespace f4m_14012b2d0 {
// src: reasoned name

extern unsigned char DAT_1458d32e8[];

void* FUN_14012b2d0()
{
    return DAT_1458d32e8;
}
}   // namespace f4m_14012b2d0

// @f4 0x14012b2e0
namespace f4m_14012b2e0 {
// Reasoned: the size: 8 while flag 1 (at 0x0c) is set, else virtual 0x30.
class FUN_14012b2e0_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();    virtual uint64_t GetSize(); // 0x30

    uint64_t FUN_14012b2e0();

    uint32_t unk08;
    uint8_t  flags; // 0x0c
};

uint64_t FUN_14012b2e0_Object::FUN_14012b2e0()
{
    if (flags & 1)
        return 8;
    return GetSize();
}
}   // namespace f4m_14012b2e0

// @f4 0x14012b300
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14012b300 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_14012c160(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_14012b300(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 8> Slot;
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
                FUN_14012c160(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14012b300
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14012b410
namespace f4m_14012b410 {
struct Entry_14012b410 {
    uint32_t key;
    uint8_t pad_key[12];
    Entry_14012b410* next;
};

extern "C" Entry_14012b410* FUN_141b13f70(void* alloc, size_t size, size_t align);
extern "C" void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" void FUN_14012c2f0(void* table, Entry_14012b410* entries, uint32_t hash, Entry_14012b410* src);
extern "C" void FUN_141b14580(void* alloc, void* ptr);

struct ScatterTable_14012b410 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    void* sentinel;
    void* alloc;
    Entry_14012b410* entries;
    void Rehash();
};

static inline Entry_14012b410* AllocEntries_14012b410(void* alloc, uint32_t n) {
    return FUN_141b13f70(alloc, sizeof(Entry_14012b410) * n, 0x10);
}

// Doubles scatter table capacity, clears buckets, and re-inserts active entries.
// src: reasoned name
void ScatterTable_14012b410::Rehash()
{
    uint32_t oldCap = capacity;
    Entry_14012b410* oldEntries = entries;
    uint32_t newCap = oldCap ? oldCap * 2 : 8;
    Entry_14012b410* newEntries = AllocEntries_14012b410(alloc, newCap);
    capacity = newCap;
    freeCount = newCap;
    entries = newEntries;
    lastFree = newCap;
    if (newEntries != NULL && newCap != 0) {
        Entry_14012b410* p = newEntries;
        uint32_t n = newCap;
        do {
            p->next = NULL;
            ++p;
            --n;
        } while (n != 0);
    }
    if (oldEntries != NULL) {
        Entry_14012b410* cur = oldEntries;
        while (oldCap != 0) {
            --oldCap;
            if (cur->next != NULL) {
                uint32_t h;
                FUN_141b107a0(&h, cur->key, 0);
                FUN_14012c2f0(this, entries, h, cur);
            }
            ++cur;
        }
        FUN_141b14580(alloc, oldEntries);
    }
}
}   // namespace f4m_14012b410

// @f4 0x14012b4e0
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14012b4e0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_14012c440(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_14012b4e0(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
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
                FUN_141b10830(&hash, slot->key, 0);
                FUN_14012c440(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14012b4e0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14012b5f0
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14012b5f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_14012c590(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_14012b5f0(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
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
                FUN_141b10830(&hash, slot->key, 0);
                FUN_14012c590(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14012b5f0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14012b770
namespace f4m_14012b770 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void FUN_14012b960(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void FUN_14012b770(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (deleter)
                deleter(second, context);
            else
            {
                FUN_14012b960(second, 0);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (deleter)
            deleter(node, context);
        else
        {
            FUN_14012b960(node, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_14012b770

// @f4 0x14012b8a0
namespace f4m_14012b8a0 {
void FUN_14012b8a0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_14012b8a0

// @f4 0x14012b900
namespace f4m_14012b900 {
void FUN_14012b900(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_14012b900

// @f4 0x14012b960
namespace f4m_14012b960 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_14012b960(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    FUN_14012b960(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace f4m_14012b960

// @f4 0x14012ba60
namespace f4m_14012ba60 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct List_14012ba60 {
    void* head;
    void* unk08;
    uint32_t count;
};

struct Node_14012ba60 {
    Node_14012ba60* next;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_14012ba60(List_14012ba60* self)
{
    Node_14012ba60* node = static_cast<Node_14012ba60*>(self->head);
    if (node != nullptr) {
        do {
            Node_14012ba60* cur = node;
            node = node->next;
            cur->unk10 = 0;
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, cur, false);
        } while (node != nullptr);
    }
    self->count = 0;
    self->head = nullptr;
    self->unk08 = nullptr;
}
}   // namespace f4m_14012ba60

// @f4 0x14012baf0
namespace f4m_14012baf0 {
void FUN_14012bc10(void*, void*);

void* FUN_14012baf0(void* apArg1, void* apArg2)
{
    FUN_14012bc10(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_14012baf0

// @f4 0x14012bb10
namespace f4m_14012bb10 {
void FUN_14012bd10(void*, void*);

void* FUN_14012bb10(void* apArg1, void* apArg2)
{
    FUN_14012bd10(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_14012bb10

// @f4 0x14012bb30
namespace f4m_14012bb30 {
// FUN_14012bb30: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_14012bb30
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_14011fa60(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_14012bb30
{
	void*           vtbl;   // 00
	Table_14012bb30 table;  // 08

	void FUN_14012bb30(void* const& a_key, void* a_value);
};
void Owner_14012bb30::FUN_14012bb30(void* const& a_key, void* a_value)
{
	Table_14012bb30* t = &table;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_14011fa60(t->entries, hash, a_key, value);
}
}   // namespace f4m_14012bb30

// @f4 0x14012bb90
namespace f4m_14012bb90 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_14011fa60(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_14012bb90(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_14011fa60(a, b, c, d, &value);
}
}   // namespace f4m_14012bb90

// @f4 0x14012bc10
namespace f4m_14012bc10 {
void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);

struct Node {
    int key;
    void* payload;
    Node* next;
};

struct NodeRange {
    Node* first;
    Node* last;
};

struct Table {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t size;
    uint32_t unk0C;
    Node* sentinel;
    Node* unk18;
    Node* buckets;
};

NodeRange* FUN_14012bc10(Table* self, NodeRange* out, NodeRange* pos) {
    Node* node = pos->first;
    Node* owner;
    if (!node)
        goto finish;

    owner = node->next;
    if (!owner)
        goto scan;

    if (owner == self->sentinel) {
        uint32_t hash;
        FUN_141b107a0(&hash, (uint32_t)node->key, 0);
        size_t index = (size_t)hash & (size_t)(self->bucketCount - 1);
        Node* bucket = self->buckets + index;
        if (bucket != node) {
            Node* prev = bucket;
            while (prev->next != node)
                prev = prev->next;
            prev->next = self->sentinel;
        }
        owner = node;
        ++node;
        goto common;
    } else {
        node->key = owner->key;
        node->payload = owner->payload;
        node->next = owner->next;
        if (owner < node)
            ++node;
    }

common:
    owner->next = nullptr;
    ++self->size;

scan:
    if (node >= pos->last)
        goto finish;
    if (node->next != nullptr)
        goto finish;
    ++node;
    if (node == node) goto scan;

finish:
    Node* last = pos->last;
    out->first = node;
    out->last = last;
    return out;
}
}   // namespace f4m_14012bc10

// @f4 0x14012bd10
namespace f4m_14012bd10 {
struct Key14012bd10 { uint64_t bits; };
struct Val14012bd10 { uint64_t bits; };

struct Entry14012bd10
{
    Key14012bd10 key;
    Val14012bd10 val;
    Entry14012bd10* next;
};

struct Iter14012bd10
{
    Entry14012bd10* cur;
    Entry14012bd10* end;
};

extern "C" {
    void FUN_141b10830(uint32_t& out, uint64_t data, uint32_t len);
    void FUN_141b41ed0(Key14012bd10* dst, const Key14012bd10* src);
    void FUN_140125260(Val14012bd10* dst, const Val14012bd10* src);
    void FUN_140128110(Entry14012bd10* entry);
}

struct Table14012bd10
{
    uint8_t pad0[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t padC;
    Entry14012bd10* sentinel;
    uint8_t pad18[8];
    Entry14012bd10* table;
};

// src: PC_PDB_2019 0x14012bd10
Iter14012bd10* FUN_14012bd10(Table14012bd10* self, Iter14012bd10* result, const Iter14012bd10* where)
{
    Entry14012bd10* entry = where->cur;
    if (entry)
    {
        Entry14012bd10* next = entry->next;
        if (next)
        {
            Entry14012bd10* destruct;
            if (next == self->sentinel)
            {
                uint32_t crc;
                FUN_141b10830(crc, entry->key.bits, 0);
                uint64_t idx = (uint64_t)(self->capacity - 1) & (uint64_t)crc;
                Entry14012bd10* head = &self->table[idx];
                if (head != entry)
                {
                    Entry14012bd10* prev = head;
                    if (prev->next != entry)
                    {
                        do
                        {
                            prev = prev->next;
                        } while (prev->next != entry);
                    }
                    prev->next = self->sentinel;
                }
                destruct = entry;
                ++entry;
            }
            else
            {
                FUN_141b41ed0(&entry->key, &next->key);
                FUN_140125260(&entry->val, &next->val);
                entry->next = next->next;
                destruct = next;
                if (next < entry)
                    ++entry;
            }
            FUN_140128110(destruct);
            ++self->freeCount;
        }
        Entry14012bd10* end = where->end;
        while (entry < end ? !entry->next : false)
            ++entry;
    }
    result->end = where->end;
    result->cur = entry;
    return result;
}
}   // namespace f4m_14012bd10

// @f4 0x14012be10
namespace f4m_14012be10 {
// Owner record; the member read by the helper sits at +0x20.
struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

void FUN_141b10830(uint32_t* result, void* value, uint32_t mode);
int FUN_14011fa60(Owner* owner, void* member, uint32_t index, void** source, uint64_t* holder);

// Looks up an index from the value behind the source pointer and forwards it with a copy of the value.
int FUN_14012be10(Owner* owner, void** source, uint64_t value) {
    uint32_t index;
    FUN_141b10830(&index, *source, 0);
    uint64_t holder = value;
    return FUN_14011fa60(owner, owner->field_20, index, source, &holder);
}
}   // namespace f4m_14012be10

// @f4 0x14012be70
namespace f4m_14012be70 {
struct BSTEventSinkBGSHotloadCompletedEvent;  // BSTEventSink<BGSHotloadCompletedEvent>

// BSTArray<BSTEventSink<BGSHotloadCompletedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSHotloadCompletedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14012be70(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkBGSHotloadCompletedEventPtrArray::FUN_14012be70(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkBGSHotloadCompletedEvent*));
    size -= count;
}
}   // namespace f4m_14012be70

// @f4 0x14012bed0
namespace f4m_14012bed0 {
struct BSTEventSinkTESDataHandlerPostBuildFileListEvent;  // BSTEventSink<TESDataHandlerPostBuildFileListEvent>

// BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14012bed0(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray::FUN_14012bed0(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkTESDataHandlerPostBuildFileListEvent*));
    size -= count;
}
}   // namespace f4m_14012bed0

// @f4 0x14012bf30
namespace f4m_14012bf30 {
struct ScrapHeap;
struct ArrayEntry;

struct ScrapPointerArray
{
    ScrapHeap* heap;
    ArrayEntry** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    void FUN_14012bf30(uint32_t first, uint32_t removed);
};

void FUN_141b10d10(uint32_t* size, ArrayEntry** entries, uint32_t destination,
    uint32_t source, uint32_t moveCount, uint32_t elementSize);

void ScrapPointerArray::FUN_14012bf30(uint32_t first, uint32_t removed)
{
    const uint32_t trailingCount = count - first - removed;
    const uint32_t moveCount = trailingCount < removed ? trailingCount : removed;
    FUN_141b10d10(&count, entries, first, count - moveCount, moveCount, sizeof(ArrayEntry*));
    count -= removed;
}
}   // namespace f4m_14012bf30

// @f4 0x14012bf90
namespace f4m_14012bf90 {
extern bool FUN_1401225d0(void *collection, void **value);

// src: reasoned attempt to process a value in either of two collections.
bool TryProcessInEitherCollection(void *owner, void *value) {
  bool processed = FUN_1401225d0(owner, &value);
  if (!processed)
    processed = FUN_1401225d0(static_cast<uint8_t *>(owner) + 0x18, &value);
  return processed;
}
}   // namespace f4m_14012bf90

// @f4 0x14012bfc0
namespace f4m_14012bfc0 {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void FUN_14012b960(ListNode* node, int arg1, int arg2);
void FUN_141b0f450(NodePool* pool, int* initState);
void FUN_141b0f2e0(NodePool* pool, void* memory, int flags);

extern NodePool DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_14012bfc0(ItemList* list, NodeCallback callback, void* context)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (callback != NULL)
        {
            callback(node, context);
        }
        else
        {
            FUN_14012b960(node, 0, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace f4m_14012bfc0
