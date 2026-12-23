// src/f4staging/f4blk_140800000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140808250
namespace f4m_140808250 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);
};



unsigned __int64 FUN_140808250(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, void*, unsigned __int64 auiArg5, unsigned __int64 auiArg6)
{
	apThis->V2(auiArg1, auiArg2, auiArg3, auiArg5, auiArg6);
	return auiArg1;
}
}   // namespace f4m_140808250

// @f4 0x1408084a0
namespace f4m_1408084a0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1408084a0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408084a0

// @f4 0x140808520
namespace f4m_140808520 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140808520(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140808520

// @f4 0x1408085b0
namespace f4m_1408085b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1408085b0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1408085b0

// @f4 0x140808600
namespace f4m_140808600 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140808600(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140808600

// @f4 0x140808680
namespace f4m_140808680 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140808680(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140808680

// @f4 0x1408086a0
namespace f4m_1408086a0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1408086a0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1408086a0

// @f4 0x1408086d0
namespace f4m_1408086d0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_1408086d0: hash a 64-bit value with the supplied seed.
uint32_t FUN_1408086d0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1408086d0

// @f4 0x1408086f0
namespace f4m_1408086f0 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_1408086f0(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_1408086f0

// @f4 0x140808710
namespace f4m_140808710 {
// One slot of the table's entry array; free slots have a null next.
struct Entry_140808710 {
    const void* key;
    uint32_t valueLow;
    uint32_t valueHigh;
    Entry_140808710* next;
};

// The two-word value stored in a slot.
struct Value_140808710 {
    uint32_t low;
    uint32_t high;
};

// A hash table over an array of entries.
struct Table_140808710 {
    uint32_t unk00;
    uint32_t slotCount;
    uint32_t count;
    uint32_t unk0c;
    Entry_140808710* end;
};

// Removes the entry for the key from the slot array and reports its value.
bool FUN_140808710(Table_140808710* table, Entry_140808710* slots, uint32_t hash, const void** key, Value_140808710** value)
{
    bool found = false;
    if (slots)
    {
        uint64_t index = (table->slotCount - 1) & hash;
        Entry_140808710* entry = &slots[index];
        if (entry->next)
        {
            const void* wanted = *key;
            Entry_140808710* prev = 0;
            do
            {
                if (entry->key == wanted)
                {
                    const Value_140808710* stored = (const Value_140808710*)&entry->valueLow;
                    Value_140808710* target = *value;
                    if (stored != target)
                    {
                        target->low = stored->low;
                        target->high = stored->high;
                    }
                    found = true;
                    Entry_140808710* moved = entry->next;
                    if (moved == table->end)
                    {
                        if (prev)
                            prev->next = table->end;
                        entry->next = 0;
                    }
                    else
                    {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(Entry_140808710), moved, sizeof(Entry_140808710));
                        moved->next = 0;
                    }
                    ++table->count;
                }
                else
                {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!found && entry != table->end);
        }
    }
    return found;
}
}   // namespace f4m_140808710

// @f4 0x140808800
namespace f4m_140808800 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern void* DAT_145b02e50;

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void** FUN_1416269a0(void* element);
int FUN_140809b90(void* visitor, void* element);

struct ContextSave_FUN_140808800
{
    explicit ContextSave_FUN_140808800(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct LockGuard_FUN_140808800
{
    explicit LockGuard_FUN_140808800(BSSpinLock* l) : lock(l) { FUN_1400244d0(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_FUN_140808800
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void FUN_140808800(Owner_FUN_140808800* owner, void** visitor)
{
    ContextSave_FUN_140808800 save(0x73);
    LockGuard_FUN_140808800 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *FUN_1416269a0(*slot) == DAT_145b02e50)
            result = FUN_140809b90(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace f4m_140808800

// @f4 0x140808920
namespace f4m_140808920 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern void* DAT_145b02e50;

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void** FUN_1416269a0(void* element);
int FUN_140809ce0(void* visitor, void* element);

struct ContextSave_FUN_140808920
{
    explicit ContextSave_FUN_140808920(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct LockGuard_FUN_140808920
{
    explicit LockGuard_FUN_140808920(BSSpinLock* l) : lock(l) { FUN_1400244d0(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_FUN_140808920
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void FUN_140808920(Owner_FUN_140808920* owner, void** visitor)
{
    ContextSave_FUN_140808920 save(0x73);
    LockGuard_FUN_140808920 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *FUN_1416269a0(*slot) == DAT_145b02e50)
            result = FUN_140809ce0(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace f4m_140808920

// @f4 0x140808a40
namespace f4m_140808a40 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern void* DAT_145b02e50;

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void** FUN_1416269a0(void* element);
int FUN_140809dc0(void* visitor, void* element);

struct ContextSave_FUN_140808a40
{
    explicit ContextSave_FUN_140808a40(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct LockGuard_FUN_140808a40
{
    explicit LockGuard_FUN_140808a40(BSSpinLock* l) : lock(l) { FUN_1400244d0(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_FUN_140808a40
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void FUN_140808a40(Owner_FUN_140808a40* owner, void** visitor)
{
    ContextSave_FUN_140808a40 save(0x73);
    LockGuard_FUN_140808a40 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *FUN_1416269a0(*slot) == DAT_145b02e50)
            result = FUN_140809dc0(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace f4m_140808a40

// @f4 0x140808b60
namespace f4m_140808b60 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern void* DAT_145b02e50;

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void** FUN_1416269a0(void* element);
int FUN_140809f00(void* visitor, void* element);

struct ContextSave_FUN_140808b60
{
    explicit ContextSave_FUN_140808b60(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct LockGuard_FUN_140808b60
{
    explicit LockGuard_FUN_140808b60(BSSpinLock* l) : lock(l) { FUN_1400244d0(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_FUN_140808b60
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void FUN_140808b60(Owner_FUN_140808b60* owner, void** visitor)
{
    ContextSave_FUN_140808b60 save(0x73);
    LockGuard_FUN_140808b60 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *FUN_1416269a0(*slot) == DAT_145b02e50)
            result = FUN_140809f00(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace f4m_140808b60

// @f4 0x140808c80
namespace f4m_140808c80 {
struct PairValue {
    uint32_t first;
    uint32_t second;
};

struct HashEntry {
    uint64_t key;
    PairValue value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field00;
    uint32_t capacity;
    uint64_t field08;
    HashEntry* sentinel;
};

bool FUN_140808c80(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, PairValue* out)
{
    HashEntry* base = entries;
    HashEntry* found = 0;
    if (base) {
        HashEntry* e = base + (size_t(hash) & (table->capacity - 1));
        if (e && e->next) {
            uint64_t wanted = *key;
            do {
                if (e->key == wanted) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != table->sentinel);
        }
    }
    bool ok = found != 0;
    if (ok) {
        const PairValue* src = &found->value;
        if (src != out) {
            out->first = src->first;
            out->second = src->second;
        }
    }
    return ok;
}
}   // namespace f4m_140808c80

// @f4 0x140808d00
namespace f4m_140808d00 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_140808d00(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140808d00

// @f4 0x140808f50
namespace f4m_140808f50 {
void FUN_141b10830(uint32_t& crc, uint64_t data, uint32_t seed);    // CRC32 of a 64-bit value

inline uint32_t CalculateCRC_140808f50(uint64_t data)
{
    uint32_t crc;
    FUN_141b10830(crc, data, 0);
    return crc;
}

struct Entry_140808f50;

// BSTScatterTable keyed by a 64-bit value.
class ScatterTable_140808f50
{
public:
    void FUN_140808f50(const uint64_t* key, void* first, void* second);

    bool FUN_140808dc0(Entry_140808f50* entries, uint32_t hash, const uint64_t* key, void* first, void* second);
    void FUN_14080a7c0();       // grows the table

    char pad00[0x20];
    Entry_140808f50* entries;   // 0x20
};

// Inserts the key, growing the table until the insert succeeds.
void ScatterTable_140808f50::FUN_140808f50(const uint64_t* key, void* first, void* second)
{
    uint32_t hash = CalculateCRC_140808f50(*key);
    while (!FUN_140808dc0(entries, hash, key, first, second))
        FUN_14080a7c0();
}
}   // namespace f4m_140808f50

// @f4 0x140808fe0
namespace f4m_140808fe0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140808fe0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140808fe0
