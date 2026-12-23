// src/f4staging/f4blk_140480000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x140486090
namespace f4m_140486090 {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

void FUN_1404869c0(void* entry, void* field);
void FUN_141b14580(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void FUN_140486090(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    FUN_1404869c0(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        FUN_141b14580(table->allocator, table->entries);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
        return;
    }
    table->count = 0;
    table->field_08 = 0;
    table->field_0c = 0;
}
}   // namespace f4m_140486090

// @f4 0x1404861c0
namespace f4m_1404861c0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_1404861c0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1404861c0

// @f4 0x140486250
namespace f4m_140486250 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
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

// BSTScatterTableEntry<TESObjectREFR*, bool>: one slot of the hash table.
struct TESObjectREFRBoolEntry {
    void* key;
    bool value;
    TESObjectREFRBoolEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    TESObjectREFRBoolEntry* FUN_140486250(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
TESObjectREFRBoolEntry* TESObjectREFRBoolEntry::FUN_140486250(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_140486250

// @f4 0x140486300
namespace f4m_140486300 {
extern "C" void FUN_1404869b0(void* a, void* b);
extern "C" void FUN_141b14580(void* a, void* b);

struct Cls_140486300 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x8];
    void* data;
    void* unk20;
};

struct Node_140486300 {
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
};

extern "C" uint32_t FUN_140486300(Cls_140486300* self, uint8_t flag)
{
    Node_140486300* node = static_cast<Node_140486300*>(self->unk20);
    uint32_t result;
    if (node != nullptr) {
        uint32_t count = self->count;
        if (count != 0) {
            do {
                --count;
                if (node->unk08 != nullptr) {
                    FUN_1404869b0(node, &node->unk04);
                    node->unk08 = nullptr;
                }
                node = reinterpret_cast<Node_140486300*>(reinterpret_cast<uint8_t*>(node) + 0x10);
            } while (count != 0);
        }
        if (flag != 0) {
            FUN_141b14580(self->data, self->unk20);
            self->count = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->count = 0;
    }
    result = self->count;
    self->unk08 = result;
    self->unk0c = result;
    return result;
}
}   // namespace f4m_140486300

// @f4 0x1404864b0
namespace f4m_1404864b0 {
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

    TableEntry* FUN_1404864b0(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1404864b0(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_1404864b0

// @f4 0x140486510
namespace f4m_140486510 {
// One entry of the hash bucket chain.  src: reasoned name
struct HashEntry
{
    int m_iKey;                 // +0x00
    unsigned char m_ucField4;   // +0x04
    char pad5[3];
    HashEntry* m_pNext;         // +0x08
};

// The hash map.  src: reasoned name
struct HashMap
{
    char pad0[0x04];
    unsigned int m_uiCount;     // +0x04
    char pad8[0x08];
    HashEntry* m_pSentinel;     // +0x10
    char pad18[0x08];
    HashEntry* m_pEntries;      // +0x20
};

// Computes the hash of the key.  src: reasoned name
extern "C" void FUN_141b107a0(unsigned int* aHash, int aKey, int aSeed);

// Looks the key up and returns its flag byte.
// src: reasoned name
bool FUN_140486510(HashMap* self, int* aKey, unsigned char* aOut, void* aUnused)
{
    unsigned int hash;
    FUN_141b107a0(&hash, *aKey, 0);

    HashEntry* found = NULL;
    if (self->m_pEntries != NULL)
    {
        unsigned long long index = (unsigned long long)(self->m_uiCount - 1) & hash;
        HashEntry* entry = (HashEntry*)((char*)self->m_pEntries + index * 16);
        if (entry != NULL && entry->m_pNext != NULL)
        {
            do
            {
                if (entry->m_iKey == *aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->m_pNext;
                if (entry == NULL)
                    break;
            } while (entry != self->m_pSentinel);
        }
    }

    bool result = found != NULL;
    if (result)
        *aOut = (unsigned char)found->m_ucField4;
    return result;
}
}   // namespace f4m_140486510

// @f4 0x1404865a0
namespace f4m_1404865a0 {
struct Form;
void FUN_141b10830(uint32_t* hash, const Form* form, uint32_t seed);

struct FormFlagEntry
{
    const Form* form;
    bool flag;
    FormFlagEntry* next;
};

struct FormFlagTable
{
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    FormFlagEntry* chainEnd;
    void* allocator;
    FormFlagEntry* entries;

    void Find(const FormFlagEntry*& found, const Form* const& key, uint32_t hash) const
    {
        FormFlagEntry* buckets = entries;
        found = 0;
        if (buckets)
        {
            const FormFlagEntry* entry = buckets + (static_cast<size_t>(capacity - 1) & hash);
            if (entry && entry->next)
            {
                do
                {
                    if (entry->form == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
    }

    bool FUN_1404865a0(const Form* const& key, bool& flag) const;
};

bool FormFlagTable::FUN_1404865a0(const Form* const& key, bool& flag) const
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    const FormFlagEntry* entry;
    Find(entry, key, hash);
    const bool found = entry != 0;
    if (found)
        flag = entry->flag;
    return found;
}
}   // namespace f4m_1404865a0

// @f4 0x140486670
namespace f4m_140486670 {
extern "C" bool FUN_14000ac90(const uint32_t* handle, void** out);

struct Obj_140486670 {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct RefCounted_140486670 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_140486670(void* self, void** slot)
{
    if (self != nullptr) {
        uint32_t handle = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 8);
        void* resolved = nullptr;
        FUN_14000ac90(&handle, &resolved);
        void* old = *slot;
        void* ptr = resolved;
        if (old != ptr) {
            if (ptr != nullptr) {
                Obj_140486670* obj = reinterpret_cast<Obj_140486670*>(ptr);
                _InterlockedIncrement(&obj->refCount);
                ptr = resolved;
            }
            *slot = ptr;
            if (old != nullptr) {
                RefCounted_140486670* rc = reinterpret_cast<RefCounted_140486670*>(reinterpret_cast<uint8_t*>(old) + 0x20);
                long prev = _InterlockedDecrement(&rc->refCount);
                long val = prev;
                if ((val & 0x3ff) == 0) {
                    void** vtbl = *reinterpret_cast<void***>(rc);
                    reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
                }
            }
            ptr = resolved;
        }
        if (ptr != nullptr) {
            RefCounted_140486670* rc = reinterpret_cast<RefCounted_140486670*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
            long prev = _InterlockedDecrement(&rc->refCount);
            long val = prev;
            if ((val & 0x3ff) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
            }
        }
    } else {
        void* old = *slot;
        if (old != nullptr) {
            RefCounted_140486670* rc = reinterpret_cast<RefCounted_140486670*>(reinterpret_cast<uint8_t*>(old) + 0x20);
            *slot = nullptr;
            long prev = _InterlockedDecrement(&rc->refCount);
            long val = prev;
            if ((val & 0x3ff) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
            }
        }
    }
}
}   // namespace f4m_140486670

// @f4 0x140486730
namespace f4m_140486730 {
class DoorTeleportData
{
public:
    void* pTransitionCell;
    uint32_t hLinkedDoor;
    float position[3];
    float rotation[3];
    uint8_t cFlags;
};

class TESObjectREFR;

class ExtraDataList
{
public:
    DoorTeleportData* GetTeleport() const;
};

class HandleRefObject
{
public:
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long refCount;
};

class TESObjectREFR
{
public:
    char pad00[0x20];
    HandleRefObject handleRefObject;
    char pad30[0xD0];
    ExtraDataList* extraDataList;
};

struct SmartPtr_14000ac90
{
    TESObjectREFR* ptr;
};

extern "C" bool FUN_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);
extern "C" DoorTeleportData* FUN_14008aee0(const ExtraDataList* list);

// src: PC_PDB_2019 0x140486730
DoorTeleportData* GetLinkedTeleportData(DoorTeleportData* apTel)
{
    DoorTeleportData* result = nullptr;
    if (apTel) {
        uint32_t handle = apTel->hLinkedDoor;
        SmartPtr_14000ac90 spdoorRef;
        spdoorRef.ptr = nullptr;
        FUN_14000ac90(&handle, spdoorRef);
        TESObjectREFR* spdoor = spdoorRef.ptr;
        if (spdoor) {
            DoorTeleportData* teleport = spdoor->extraDataList->GetTeleport();
            HandleRefObject* refObject = &spdoor->handleRefObject;
            long count = _InterlockedExchangeAdd(&refObject->refCount, -1) - 1;
            if ((count & 0x3FF) == 0)
                refObject->DeleteThis();
            result = teleport;
        }
    }
    return result;
}
}   // namespace f4m_140486730

// @f4 0x1404867c0
namespace f4m_1404867c0 {
struct HashEntry_1404867c0
{
    uint64_t value;     // 00
    HashEntry_1404867c0* next;    // 08
};

struct HashTable_1404867c0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1404867c0* FUN_1404867c0(HashTable_1404867c0* table, HashEntry_1404867c0* entries)
{
    HashEntry_1404867c0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1404867c0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1404867c0

// @f4 0x140486810
namespace f4m_140486810 {
// BSTScatterTableEntry<TESObjectREFR*, bool>: one slot of the hash table.
struct TESObjectREFRBoolEntry {
    void* key;
    bool value;
    TESObjectREFRBoolEntry* next;
};

// BSTScatterTableKernel for keys TESObjectREFR* and values bool: the counts of a hash table.
struct TESObjectREFRBoolEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESObjectREFRBoolEntry* FUN_140486810(TESObjectREFRBoolEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESObjectREFRBoolEntry* TESObjectREFRBoolEntryKernel::FUN_140486810(TESObjectREFRBoolEntry* entries)
{
    TESObjectREFRBoolEntry* entry = nullptr;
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
}   // namespace f4m_140486810

// @f4 0x140486970
namespace f4m_140486970 {
struct Object_140486970
{
    char pad00[0x10];
    uint32_t flags;                 // 0x10

    bool FUN_14040ee40();
    bool FUN_140486970();

    inline bool HasFlag() const { return (flags >> 13) & 1; }
};

bool Object_140486970::FUN_140486970()
{
    if (FUN_14040ee40() && HasFlag())
        return true;
    return false;
}
}   // namespace f4m_140486970

// @f4 0x1404869b0
namespace f4m_1404869b0 {
// Does nothing (an empty override or callback).
void FUN_1404869b0()
{
}
}   // namespace f4m_1404869b0

// @f4 0x1404869c0
namespace f4m_1404869c0 {
void FUN_1404869c0()
{
}
}   // namespace f4m_1404869c0

// @f4 0x1404869d0
namespace f4m_1404869d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

unsigned int FUN_1404869d0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404869d0

// @f4 0x1404869e0
namespace f4m_1404869e0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404869e0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404869e0

// @f4 0x1404869f0
namespace f4m_1404869f0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1404869f0 {
    uint8_t unknown0[16];
    int value;
};

// Reads the value through argument 1.
int FUN_1404869f0(Owner_1404869f0* p) { return p->value; }
}   // namespace f4m_1404869f0

// @f4 0x140486a00
namespace f4m_140486a00 {
struct Obj {
    char m_pad_0x0[0x2c0];
    void* m_value;
};

bool FUN_140486a00(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_140486a00

// @f4 0x140486a10
namespace f4m_140486a10 {
struct Obj {
    char m_pad_0x0[0x17c];
    unsigned m_value;
};

unsigned FUN_140486a10(Obj* self) { return (self->m_value >> 26) & 1; }
}   // namespace f4m_140486a10

// @f4 0x140486a20
namespace f4m_140486a20 {
// Returns the object itself.
void* FUN_140486a20(void* self) { return self; }
}   // namespace f4m_140486a20

// @f4 0x140486a30
namespace f4m_140486a30 {
// Returns the object itself.
void* FUN_140486a30(void* self) { return self; }
}   // namespace f4m_140486a30

// @f4 0x140486a40
namespace f4m_140486a40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

unsigned int FUN_140486a40(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_140486a40

// @f4 0x140486a50
namespace f4m_140486a50 {
struct Obj {
    char m_pad_0x0[0x98];
    void* m_value;
};

void* FUN_140486a50(Obj* self) { return self->m_value; }
}   // namespace f4m_140486a50

// @f4 0x140486a60
namespace f4m_140486a60 {
// src: reasoned name

extern unsigned char DAT_1436eae74[];

void* FUN_140486a60()
{
    return DAT_1436eae74;
}
}   // namespace f4m_140486a60

// @f4 0x140486a70
namespace f4m_140486a70 {
// src: reasoned name

extern unsigned char DAT_1436eae70[];

void* FUN_140486a70()
{
    return DAT_1436eae70;
}
}   // namespace f4m_140486a70

// @f4 0x140486a80
namespace f4m_140486a80 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140486a80(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140486a80

// @f4 0x140486a90
namespace f4m_140486a90 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140486a90(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140486a90

// @f4 0x140486aa0
namespace f4m_140486aa0 {
// Reasoned: runs the setup only while the 16-bit count at 0x44 is 0.
struct FUN_140486aa0_Object
{
    void FUN_140372d70();
    void FUN_140486aa0();

    uint8_t  unk00[0x44];
    volatile uint16_t count; // 0x44, updated by other threads
};

void FUN_140486aa0_Object::FUN_140486aa0()
{
    if (count == 0)
        FUN_140372d70();
}
}   // namespace f4m_140486aa0

// @f4 0x140486ab0
namespace f4m_140486ab0 {
struct HashEntry
{
    uint32_t key;
    void* chain;
};

struct HashAllocator;

struct HashTable
{
    uint32_t used;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    HashEntry* chainEnd;
    HashAllocator* allocator;
    HashEntry* entries;

    void FUN_140486ab0();
};

HashEntry* FUN_141b13f70(HashAllocator* allocator, size_t size, uint32_t alignment);
void FUN_141b14580(HashAllocator* allocator, HashEntry* entries);
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
void FUN_140486de0(HashTable* table, HashEntry* entries, uint32_t hash, HashEntry* entry);

void HashTable::FUN_140486ab0()
{
    uint32_t oldCapacity = capacity;
    HashEntry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    HashEntry* newEntries = FUN_141b13f70(allocator, sizeof(HashEntry) * newCapacity, 16);
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeHint = newCapacity;

    if (newEntries)
    {
        for (; newCapacity != 0; --newCapacity, ++newEntries)
            newEntries->chain = 0;
    }

    if (oldEntries)
    {
        HashEntry* entry = oldEntries;
        for (; oldCapacity != 0; ++entry)
        {
            --oldCapacity;
            if (entry->chain)
            {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                FUN_140486de0(this, entries, hash, entry);
            }
        }
        FUN_141b14580(allocator, oldEntries);
    }
}
}   // namespace f4m_140486ab0

// @f4 0x140486b80
namespace f4m_140486b80 {
// Element of the hashed array (0x18 bytes).
struct Node140486b80 {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls140486b80 {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node140486b80* f20;     // +0x20 data

    void FUN_140486b80();
};

extern void* FUN_141b13f70(void*, uint64_t, int);
extern void FUN_141b10830(int*, void*, int);
extern void FUN_140486f70(Cls140486b80*, Node140486b80*, int, Node140486b80*);
extern void FUN_141b14580(void*, void*);

void Cls140486b80::FUN_140486b80()
{
    uint32_t count = f04;
    Node140486b80* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node140486b80* data = (Node140486b80*)FUN_141b13f70(f18, (uint64_t)cap * sizeof(Node140486b80), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node140486b80* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node140486b80* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                FUN_141b10830(&h, p->key, 0);
                FUN_140486f70(this, f20, h, p);
            }
            ++p;
        }
        FUN_141b14580(f18, old);
    }
}
}   // namespace f4m_140486b80

// @f4 0x140486c70
namespace f4m_140486c70 {
struct UnkTable_140486c70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_140486c70
{
    uint64_t unk00;
    UnkTable_140486c70 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1404849f0(UnkTable_140486c70* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_140486c70(UnkOwner_140486c70* owner, uint64_t* key)
{
    UnkTable_140486c70* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_1404849f0(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_140486c70

// @f4 0x140486cc0
namespace f4m_140486cc0 {
uintptr_t FUN_1404849f0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_140486cc0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1404849f0(self, a, b, c, scratch);
}
}   // namespace f4m_140486cc0

// @f4 0x140486ce0
namespace f4m_140486ce0 {
struct ListNode
{
    void* value;
    ListNode* next;
};

typedef void (*NodeDisposer)(ListNode* node, void* context);

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);
void FUN_1400b4b70(ListNode* head, NodeDisposer dispose, void* context);

void FUN_140486ce0(ListNode* head, NodeDisposer dispose, void* context)
{
    ListNode* next = head->next;
    if (next)
    {
        head->next = next->next;
        head->value = next->value;
        next->next = 0;
        if (dispose)
            return dispose(next, context);

        FUN_1400b4b70(next, 0, 0);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0f2e0(&DAT_1438cc980, next, false);
    }
    head->value = 0;
}
}   // namespace f4m_140486ce0

// @f4 0x140486d70
namespace f4m_140486d70 {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void FUN_141b10830(unsigned* hashOut, const char* name, int flags);
extern void FUN_1404849f0(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName_140486d70(HashedNameTable* table, const char** name)
{
    unsigned hash;
    FUN_141b10830(&hash, *name, 0);
    bool inserted;
    FUN_1404849f0(table, table->buckets, hash, name, &inserted);
}
}   // namespace f4m_140486d70

// @f4 0x140486de0
namespace f4m_140486de0 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool FUN_140486de0(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    FUN_141b107a0(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_140486de0

// @f4 0x140486f70
namespace f4m_140486f70 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_140486810(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_140486f70(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_140486810(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_140486f70
