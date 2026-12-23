// src/f4staging/f4blk_140cd0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <cstdint>
#include "BSTArray.h"

// @f4 0x140cd4080
namespace f4m_140cd4080 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_140cd5710(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_140cd4080();
};

void BSTScatterTable::FUN_140cd4080() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                FUN_140cd5710(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140cd4080

// @f4 0x140cd4190
namespace f4m_140cd4190 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_140cd5860(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_140cd4190();
};

void BSTScatterTable::FUN_140cd4190() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                FUN_140cd5860(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140cd4190

// @f4 0x140cd42a0
namespace f4m_140cd42a0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140cd42a0
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    void* value2;
    Entry_FUN_140cd42a0* next;
};

struct Table_FUN_140cd42a0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140cd42a0* entries;
};

void FUN_140cd59b0(Table_FUN_140cd42a0* table, Entry_FUN_140cd42a0* entries, unsigned int hash, Entry_FUN_140cd42a0* source);

void FUN_140cd42a0(Table_FUN_140cd42a0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140cd42a0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140cd42a0* entries = (Entry_FUN_140cd42a0*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140cd42a0), 0, false);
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
        Entry_FUN_140cd42a0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_140cd59b0(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140cd42a0

// @f4 0x140cd43b0
namespace f4m_140cd43b0 {
// The engine memory manager with its one-time-init state.  src: reasoned name
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* manager, int* state);

// A reference-counted object hanging off each pool slot.  src: reasoned name
struct RefCounted {
    long refs;  // +0x00
};

// Destroys a reference-counted object.  src: reasoned name
extern "C" void FUN_14000da30(RefCounted* object, int flags);

// The arena pool: inline slots, the slot bitmap and the live count.
// src: reasoned name
struct Pool {
    char slots[0x3FC0];      // +0x0000
    char tail[0x40];         // +0x3FC0 (last slot / sentinel)
    uint8_t bitmap[0x20];    // +0x4000
    uint32_t used;           // +0x4020
};

// Frees one 64-byte slot of the arena pool.  src: reasoned name
void FUN_140cd43b0(Pool* pool, char* object)
{
    char* first = reinterpret_cast<char*>(pool);

    if (object >= first && object <= first + 0x3FC0)
    {
        RefCounted* ref = *reinterpret_cast<RefCounted**>(object + 0x18);
        if (ref != NULL && _InterlockedDecrement(&ref->refs) == 0)
            FUN_14000da30(ref, 1);

        uint32_t index = static_cast<uint32_t>((object - first) >> 6);
        uint8_t bit = static_cast<uint8_t>(index & 7);
        index >>= 3;
        uint8_t mask = static_cast<uint8_t>(1u << (7 - static_cast<unsigned>(bit)));
        pool->bitmap[index] &= static_cast<uint8_t>(~mask);
    }
    else
    {
        if (object != NULL)
        {
            RefCounted* ref = *reinterpret_cast<RefCounted**>(object + 0x18);
            if (ref != NULL && _InterlockedDecrement(&ref->refs) == 0)
                FUN_14000da30(ref, 1);

            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            ((MemoryManager*)DAT_1438cc980)->Deallocate(object, false);
        }

        --pool->used;
    }
}
}   // namespace f4m_140cd43b0

// @f4 0x140cd4490
namespace f4m_140cd4490 {
struct Item96 {
    uint64_t pad00;
    uint8_t sub08[0x58];
};

extern "C" void FUN_140cc4400(Item96* item);
extern "C" void FUN_140ccec90(void* sub);

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* storage, uint32_t* state);
public:
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void Deallocate(void* ptr, bool aligned);
};

struct Pool96 {
    Item96 items[64];
    uint8_t bitmap[8];
    int32_t overflowCount;
};

void FUN_140cd4490(Pool96* self, Item96* item) {
    if (item >= &self->items[0] && item <= &self->items[63]) {
        FUN_140cc4400(item);
        FUN_140ccec90(item->sub08);
        uint32_t idx = static_cast<uint32_t>(item - &self->items[0]);
        uint8_t bit = static_cast<uint8_t>(idx) & 7;
        idx >>= 3;
        uint8_t mask = static_cast<uint8_t>(1 << (7 - bit));
        self->bitmap[idx] &= static_cast<uint8_t>(~mask);
        return;
    }
    if (item) {
        FUN_140cc4400(item);
        FUN_140ccec90(item->sub08);
        MemoryManager::GetSingleton()->Deallocate(item, false);
    }
    --self->overflowCount;
}
}   // namespace f4m_140cd4490

// @f4 0x140cd4570
namespace f4m_140cd4570 {
// A destruction helper for the small table embedded in each pool block.
extern "C" void FUN_140c2c9e0(void* table);
extern "C" void FUN_141b0f450(void* once, void* state);

extern "C" MemoryManager DAT_1438cc980;
extern "C" int DAT_1438cce00;

// Small table embedded in every pool block, starting at offset 8.
struct BlockTable
{
    unsigned char m_bytes[0x28];
};

// One block of the pool.
struct PoolBlock
{
    unsigned char m_header[8];  // 0x00
    BlockTable m_table;         // 0x08
};

// A pool of fixed blocks: sixteen inline blocks plus a bitmap that records
// which inline slots are in use.
struct BlockPool
{
    PoolBlock m_blocks[16];    // 0x000
    unsigned char m_used[2];   // 0x300
    unsigned int m_heapCount;  // 0x304
};

// Releases a block back to the pool: inline blocks only clear their bit, heap
// blocks go back to the memory manager first.
void FUN_140cd4570(BlockPool* self, PoolBlock* block)
{
    if (block >= self->m_blocks && block <= &self->m_blocks[15])
    {
        FUN_140c2c9e0(&block->m_table);
        unsigned int index = (unsigned int)(((char*)block - (char*)self) / 0x30);
        unsigned char bit = (unsigned char)index;
        bit &= 7;
        index >>= 3;
        self->m_used[index] &= (unsigned char)~(1 << (7 - bit));
    }
    else
    {
        if (block)
        {
            FUN_140c2c9e0(&block->m_table);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(block, false);
        }
        --self->m_heapCount;
    }
}
}   // namespace f4m_140cd4570

// @f4 0x140cd4640
namespace f4m_140cd4640 {
class MemoryManager {
    friend void FreeObject(void* p);
protected:
    static void UpdateInitState(char* manager, unsigned int* state);
public:
    void Deallocate(void* block, bool aligned);
};
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

void FUN_140ccbc70(void* member, void* result, bool flag);
void FUN_140ccefd0(void* member);

// The anonymous-namespace scene channel (0x40 bytes); its destructor tears down the member at +8.
struct SceneChannel {
    uint64_t unk00;
    struct Member {
        ~Member() { uint64_t result; FUN_140ccbc70(this, &result, true); FUN_140ccefd0(this); }
        uint8_t data[0x38];
    } member;
};

__forceinline void FreeObject(void* p)
{
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(p, false);
}

struct StaticObjectCache_SceneChannel_32 {
    struct BitPos { uint32_t byteIndex; uint8_t bit; };
    void ClearBit(uint32_t index) {
        BitPos p; p.bit = (uint8_t)index & 7; p.byteIndex = index >> 3;
        used[p.byteIndex] &= ~(uint8_t)(1 << (7 - p.bit));
    }
    void Release(SceneChannel* apObject);

    SceneChannel objects[32];
    uint8_t used[4];
    int32_t count;
};

// src: PC_PDB_2019 0x140cd4640 (`anonymous namespace'::StaticObjectCache<SceneChannel,32>::Release; the namespace hash cannot be reproduced)
void StaticObjectCache_SceneChannel_32::Release(SceneChannel* apObject)
{
    if (apObject >= objects && apObject <= &objects[31]) {
        apObject->~SceneChannel();
        ClearBit((uint32_t)(apObject - objects));
    } else {
        if (apObject) {
            apObject->~SceneChannel();
            FreeObject(apObject);
        }
        --count;
    }
}
}   // namespace f4m_140cd4640

// @f4 0x140cd4720
namespace f4m_140cd4720 {
struct Item64 {
    uint8_t data[0x40];
};

extern "C" void FUN_140cc3800(Item64* item);

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* storage, uint32_t* state);
public:
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void Deallocate(void* ptr, bool aligned);
};

struct Pool64 {
    Item64 items[64];
    uint8_t bitmap[8];
    int32_t overflowCount;
};

void FUN_140cd4720(Pool64* self, Item64* item) {
    if (item >= &self->items[0] && item <= &self->items[63]) {
        FUN_140cc3800(item);
        uint32_t idx = static_cast<uint32_t>(item - &self->items[0]);
        uint8_t bit = static_cast<uint8_t>(idx) & 7;
        idx >>= 3;
        uint8_t mask = static_cast<uint8_t>(1 << (7 - bit));
        self->bitmap[idx] &= static_cast<uint8_t>(~mask);
        return;
    }
    if (item) {
        FUN_140cc3800(item);
        MemoryManager::GetSingleton()->Deallocate(item, false);
    }
    --self->overflowCount;
}
}   // namespace f4m_140cd4720

// @f4 0x140cd47d0
namespace f4m_140cd47d0 {
struct UnkMap_140cd47d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_140cd47d0
{
    uint64_t unk00;
    UnkMap_140cd47d0 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_140cc90e0(UnkMap_140cd47d0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_140cd47d0(UnkOwner_140cd47d0* a_this, const uint32_t* a_key)
{
    UnkMap_140cd47d0* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_140cc90e0(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_140cd47d0

// @f4 0x140cd4820
namespace f4m_140cd4820 {
struct UnkMap_140cd4820
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_140cd4820
{
    uint64_t unk00;
    UnkMap_140cd4820 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_140cc91b0(UnkMap_140cd4820* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_140cd4820(UnkOwner_140cd4820* a_this, const uint32_t* a_key)
{
    UnkMap_140cd4820* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_140cc91b0(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_140cd4820

// @f4 0x140cd4870
namespace f4m_140cd4870 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_140cc90e0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_140cd4870(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_140cc90e0(table, entries, count, key, &removed);
}
}   // namespace f4m_140cd4870

// @f4 0x140cd4890
namespace f4m_140cd4890 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_140cc91b0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_140cd4890(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_140cc91b0(table, entries, count, key, &removed);
}
}   // namespace f4m_140cd4890

// @f4 0x140cd48b0
namespace f4m_140cd48b0 {
// FUN_140cd48b0: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_140cd48b0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140cc8e60(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_140cd48b0
{
	void*           vtbl;   // 00
	Table_140cd48b0 table;  // 08

	void FUN_140cd48b0(const uint32_t& a_key, void* a_value);
};
void Owner_140cd48b0::FUN_140cd48b0(const uint32_t& a_key, void* a_value)
{
	Table_140cd48b0* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140cc8e60(t->entries, hash, a_key, value);
}
}   // namespace f4m_140cd48b0

// @f4 0x140cd4910
namespace f4m_140cd4910 {
// FUN_140cd4910: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_140cd4910
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140cc8f30(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_140cd4910
{
	void*           vtbl;   // 00
	Table_140cd4910 table;  // 08

	void FUN_140cd4910(const uint32_t& a_key, void* a_value);
};
void Owner_140cd4910::FUN_140cd4910(const uint32_t& a_key, void* a_value)
{
	Table_140cd4910* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140cc8f30(t->entries, hash, a_key, value);
}
}   // namespace f4m_140cd4910

// @f4 0x140cd4970
namespace f4m_140cd4970 {
// FUN_140cd4970: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_140cd4970
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140cc9000(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_140cd4970
{
	void*           vtbl;   // 00
	Table_140cd4970 table;  // 08

	void FUN_140cd4970(const uint32_t& a_key, void* a_value);
};
void Owner_140cd4970::FUN_140cd4970(const uint32_t& a_key, void* a_value)
{
	Table_140cd4970* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140cc9000(t->entries, hash, a_key, value);
}
}   // namespace f4m_140cd4970

// @f4 0x140cd49d0
namespace f4m_140cd49d0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_140cc8e60(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_140cd49d0(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_140cc8e60(a, b, c, d, &value);
}
}   // namespace f4m_140cd49d0

// @f4 0x140cd4a00
namespace f4m_140cd4a00 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_140cc8f30(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_140cd4a00(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_140cc8f30(a, b, c, d, &value);
}
}   // namespace f4m_140cd4a00

// @f4 0x140cd4a30
namespace f4m_140cd4a30 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_140cc9000(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_140cd4a30(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_140cc9000(a, b, c, d, &value);
}
}   // namespace f4m_140cd4a30

// @f4 0x140cd4a60
namespace f4m_140cd4a60 {
struct HashEntry {
    uint32_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t field_0c;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

struct HashIterator {
    HashEntry* current;
    HashEntry* end;
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, int flags);

static bool IsEmpty(const HashEntry* current, const HashEntry* end)
{
    return current < end && current->next == 0;
}

// Removes the entry at a position of a chained hash table and returns the next occupied position.
HashIterator* FUN_140cd4a60(HashTable* table, HashIterator* result, HashIterator* position)
{
    HashEntry* entry = position->current;
    if (entry) {
        HashEntry* link = entry->next;
        if (link) {
            if (link == table->sentinel) {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                HashEntry* slot = &table->entries[(table->capacity - 1) & hash];
                if (slot != entry) {
                    while (slot->next != entry)
                        slot = slot->next;
                    slot->next = table->sentinel;
                }
                link = entry;
                ++entry;
            } else {
                entry->key = link->key;
                entry->value = link->value;
                entry->next = link->next;
                if (link < entry)
                    ++entry;
            }
            link->next = 0;
            ++table->freeCount;
        }
        while (IsEmpty(entry, position->end))
            ++entry;
    }
    HashEntry* end = position->end;
    result->current = entry;
    result->end = end;
    return result;
}
}   // namespace f4m_140cd4a60

// @f4 0x140cd4b60
namespace f4m_140cd4b60 {
// FUN_140cd4b60: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140cd4b60
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140cc8e60(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void FUN_140cd4b60(const uint32_t& a_key, void* a_value);
};

void Table_140cd4b60::FUN_140cd4b60(const uint32_t& a_key, void* a_value)
{
	Table_140cd4b60* t = this;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140cc8e60(t->entries, hash, a_key, value);
}
}   // namespace f4m_140cd4b60

// @f4 0x140cd4bc0
namespace f4m_140cd4bc0 {
// FUN_140cd4bc0: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140cd4bc0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140cc8f30(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void FUN_140cd4bc0(const uint32_t& a_key, void* a_value);
};

void Table_140cd4bc0::FUN_140cd4bc0(const uint32_t& a_key, void* a_value)
{
	Table_140cd4bc0* t = this;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140cc8f30(t->entries, hash, a_key, value);
}
}   // namespace f4m_140cd4bc0

// @f4 0x140cd4c20
namespace f4m_140cd4c20 {
extern "C" {
    void __fastcall FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct Entry_140cd4c20 {
    uint32_t key;
    uint32_t v0;
    uint32_t v1;
    uint32_t v2;
    uint32_t v3;
    uint32_t pad14;
    Entry_140cd4c20* next;
};

struct Iter_140cd4c20 {
    Entry_140cd4c20* cur;
    Entry_140cd4c20* end;
    __forceinline Iter_140cd4c20(Entry_140cd4c20* c, Entry_140cd4c20* e) : cur(c), end(e) {}
};

struct Table_140cd4c20 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry_140cd4c20* sentinel;
    uint64_t pad18;
    Entry_140cd4c20* entries;

    // Removes the scatter-table entry at the given iterator and returns the next valid iterator.
    // src: PC_PDB_2019 0x140cd4c20
    Iter_140cd4c20 RemoveAtImpl(const Iter_140cd4c20& it);
};

Iter_140cd4c20 Table_140cd4c20::RemoveAtImpl(const Iter_140cd4c20& it) {
    Entry_140cd4c20* cur = it.cur;
    if (cur) {
        Entry_140cd4c20* next = cur->next;
        if (next) {
            Entry_140cd4c20* toFree;
            if (next == sentinel) {
                uint32_t h;
                FUN_141b107a0(&h, cur->key, 0);
                Entry_140cd4c20* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    while (bucket->next != cur) {
                        bucket = bucket->next;
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                cur->key = next->key;
                cur->v0 = next->v0;
                cur->v1 = next->v1;
                cur->v2 = next->v2;
                cur->v3 = next->v3;
                cur->next = next->next;
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->next = 0;
            ++freeCount;
        }
        Entry_140cd4c20* end = it.end;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    return Iter_140cd4c20(cur, it.end);
}
}   // namespace f4m_140cd4c20

// @f4 0x140cd4d30
namespace f4m_140cd4d30 {
// FUN_140cd4d30: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140cd4d30
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140cc9000(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void FUN_140cd4d30(const uint32_t& a_key, void* a_value);
};

void Table_140cd4d30::FUN_140cd4d30(const uint32_t& a_key, void* a_value)
{
	Table_140cd4d30* t = this;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140cc9000(t->entries, hash, a_key, value);
}
}   // namespace f4m_140cd4d30

// @f4 0x140cd4d90
namespace f4m_140cd4d90 {
void FUN_140cd4d90(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140cd4d90

// @f4 0x140cd4df0
namespace f4m_140cd4df0 {
void FUN_140cd4df0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140cd4df0

// @f4 0x140cd4e50
namespace f4m_140cd4e50 {
void FUN_140cd4e50(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140cd4e50

// @f4 0x140cd4eb0
namespace f4m_140cd4eb0 {
struct UnkMap_140cd4eb0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_140cc90e0(UnkMap_140cd4eb0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_140cd4eb0(UnkMap_140cd4eb0* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_140cc90e0(map, map->entries, hash, key, &found);
}
}   // namespace f4m_140cd4eb0

// @f4 0x140cd4f00
namespace f4m_140cd4f00 {
struct UnkMap_140cd4f00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_140cc91b0(UnkMap_140cd4f00* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_140cd4f00(UnkMap_140cd4f00* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_140cc91b0(map, map->entries, hash, key, &found);
}
}   // namespace f4m_140cd4f00
