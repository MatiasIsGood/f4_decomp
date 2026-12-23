// src/f4staging/f4blk_140c20000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x140c2e0a0
namespace f4m_140c2e0a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_140c2e0a0(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_140c2e0a0

// @f4 0x140c2e0f0
namespace f4m_140c2e0f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140c2e0f0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c2e0f0

// @f4 0x140c2e140
namespace f4m_140c2e140 {
extern "C" void FUN_141b0f450(void* lock, void* name);
extern "C" void* FUN_141b0e470(void* memoryManager);
extern "C" void FUN_141b14580(void* scrapHeap, void* ptr);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

extern "C" void FUN_140c2e140(void** self)
{
    void* ptr = *self;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* scrapHeap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(scrapHeap, ptr);
    *self = nullptr;
}
}   // namespace f4m_140c2e140

// @f4 0x140c2e2f0
namespace f4m_140c2e2f0 {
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

    TableEntry* FUN_140c2e2f0(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140c2e2f0(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_140c2e2f0

// @f4 0x140c2e350
namespace f4m_140c2e350 {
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

    TableEntry* FUN_140c2e350(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140c2e350(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace f4m_140c2e350

// @f4 0x140c2e400
namespace f4m_140c2e400 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

bool FUN_140c2e400(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace f4m_140c2e400

// @f4 0x140c2e490
namespace f4m_140c2e490 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_140c2e490
{
    uint64_t key;
    uint64_t value;
    HashEntry_140c2e490* next;
};

struct HashMap_140c2e490
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_140c2e490* sentinel;
    uint64_t unk18;
    HashEntry_140c2e490* entries;
};

bool FUN_140c2e490(HashMap_140c2e490* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_140c2e490* found = nullptr;
    if (map->entries) {
        HashEntry_140c2e490* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_140c2e490

// @f4 0x140c2e530
namespace f4m_140c2e530 {
void FUN_141b107a0(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140c2e530
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140c2e530* next;
};

struct HashMap_140c2e530
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140c2e530* sentinel;
    uint64_t unk18;
    HashMapEntry_140c2e530* entries;
};

bool FUN_140c2e530(const HashMap_140c2e530* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, a_key, 0);

    const HashMapEntry_140c2e530* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140c2e530* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_140c2e530

// @f4 0x140c2e5c0
namespace f4m_140c2e5c0 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

bool FUN_140c2e5c0(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x0);
    }
    return ok;
}
}   // namespace f4m_140c2e5c0

// @f4 0x140c2e650
namespace f4m_140c2e650 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_140c2e650 { uint32_t key; Entry_140c2e650* next; };

struct Table_140c2e650 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140c2e650* sentinel;
    uint8_t pad18[0x8];
    Entry_140c2e650* entries;

    __forceinline Entry_140c2e650* find(const uint32_t& key)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        Entry_140c2e650* result = 0;
        if (entries) {
            Entry_140c2e650* e = &entries[hash & (capacity - 1)];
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

struct Owner_140c2e650 {
    uint8_t pad0[0x8];
    Table_140c2e650 table;
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains_140c2e650(Owner_140c2e650* table, const uint32_t& key)
{
    return table->table.find(key) ? true : false;
}
}   // namespace f4m_140c2e650

// @f4 0x140c2e6f0
namespace f4m_140c2e6f0 {
// BSTScatterTableEntry<MapMarkerData*, PipboyObject*>: one slot of the hash table.
struct MapMarkerDataPipboyObjectEntry {
    void* key;
    void* value;
    MapMarkerDataPipboyObjectEntry* next;
};

// BSTScatterTableKernel for keys MapMarkerData* and values PipboyObject*: the counts of a hash table.
struct MapMarkerDataPipboyObjectEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    MapMarkerDataPipboyObjectEntry* GetNewEntry(MapMarkerDataPipboyObjectEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
MapMarkerDataPipboyObjectEntry* MapMarkerDataPipboyObjectEntryKernel::GetNewEntry(MapMarkerDataPipboyObjectEntry* entries)
{
    MapMarkerDataPipboyObjectEntry* entry = nullptr;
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
}   // namespace f4m_140c2e6f0

// @f4 0x140c2e750
namespace f4m_140c2e750 {
// reasoned name: hands out the next free slot of a scatter (hash) table, scanning down from the free offset
struct ScatterEntry {
    void* key;
    void* value;
    ScatterEntry* next;
};

struct ScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t freeOffset;
};

ScatterEntry* FUN_140c2e750(ScatterTable* table, ScatterEntry* entries)
{
    ScatterEntry* entry = 0;
    if (table->free) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            ScatterEntry* candidate = &entries[table->freeOffset];
            if (!candidate->next) {
                entry = candidate;
            }
        } while (!entry);
        table->free--;
    }
    return entry;
}
}   // namespace f4m_140c2e750

// @f4 0x140c2e7b0
namespace f4m_140c2e7b0 {
struct HashEntry_140c2e7b0
{
    uint64_t value;     // 00
    HashEntry_140c2e7b0* next;    // 08
};

struct HashTable_140c2e7b0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140c2e7b0* FUN_140c2e7b0(HashTable_140c2e7b0* table, HashEntry_140c2e7b0* entries)
{
    HashEntry_140c2e7b0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140c2e7b0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140c2e7b0

// @f4 0x140c2e800
namespace f4m_140c2e800 {
unsigned char FUN_140c2e800(void* self)
{
    return 2;
}
}   // namespace f4m_140c2e800

// @f4 0x140c2e810
namespace f4m_140c2e810 {
// Returns the constant byte value.
uint8_t FUN_140c2e810()
{
    return 6;
}
}   // namespace f4m_140c2e810

// @f4 0x140c2e820
namespace f4m_140c2e820 {
// PipboyPrimitiveValue<BGSLocalizedString>, virtual function slot 4 (// src: RTTI):
// returns the primitive value type tag; a localized string value is type 6.

unsigned char FUN_140c2e820()
{
    return 6;
}
}   // namespace f4m_140c2e820

// @f4 0x140c2e830
namespace f4m_140c2e830 {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void FUN_140c2e830(uint64_t* a, StandInStruct* b, uint64_t* c)
{
    uint64_t* ptr = (uint64_t*)b->field0;
    if (ptr != 0)
    {
        *c = ptr[1];
    }
}
}   // namespace f4m_140c2e830

// @f4 0x140c2e850
namespace f4m_140c2e850 {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void FUN_140c2e850(uint64_t* a, StandInStruct* b, uint64_t* c)
{
    uint64_t* ptr = (uint64_t*)b->field0;
    if (ptr != 0)
    {
        *c = ptr[1];
    }
}
}   // namespace f4m_140c2e850

// @f4 0x140c2e870
namespace f4m_140c2e870 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_140c2e870(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_140c2e870

// @f4 0x140c2ea00
namespace f4m_140c2ea00 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a697b0;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void FUN_140c2ea00() {
    if (DAT_145a697b0) {
        DAT_145a697b0->Destroy(false);
        DAT_145a697b0 = nullptr;
    }
}
}   // namespace f4m_140c2ea00

// @f4 0x140c2ea30
namespace f4m_140c2ea30 {
// BSTGlobalEvent::EventSource<PlayerUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerUpdateEvent();
};

extern BSTGlobalEvent_EventSourcePlayerUpdateEvent* g_145a697b0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerUpdateEvent>>>>
struct BSTGlobalEvent_EventSourcePlayerUpdateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerUpdateEventSDMBase::KillSDM()
{
    if (g_145a697b0) {
        g_145a697b0->~BSTGlobalEvent_EventSourcePlayerUpdateEvent();
        g_145a697b0 = nullptr;
    }
}
}   // namespace f4m_140c2ea30

// @f4 0x140c2ea60
namespace f4m_140c2ea60 {
struct BSTEventSinkBGSActorCellEvent;  // BSTEventSink<BGSActorCellEvent>

// BSTArray<BSTEventSink<BGSActorCellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorCellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBGSActorCellEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBGSActorCellEvent*));
}
}   // namespace f4m_140c2ea60

// @f4 0x140c2ea90
namespace f4m_140c2ea90 {
struct BSTEventSinkPlayerUpdateEvent;  // BSTEventSink<PlayerUpdateEvent>

// BSTArray<BSTEventSink<PlayerUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPlayerUpdateEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPlayerUpdateEvent*));
}
}   // namespace f4m_140c2ea90

// @f4 0x140c2eac0
namespace f4m_140c2eac0 {
// Does nothing (an empty override or callback).
void FUN_140c2eac0()
{
}
}   // namespace f4m_140c2eac0

// @f4 0x140c2ead0
namespace f4m_140c2ead0 {
void FUN_140c47bb0();

void FUN_140c2ead0(void)
{
    FUN_140c47bb0();
    return;
}
}   // namespace f4m_140c2ead0

// @f4 0x140c2eae0
namespace f4m_140c2eae0 {
void FUN_140c47bb0();

void FUN_140c2eae0(void)
{
    FUN_140c47bb0();
    return;
}
}   // namespace f4m_140c2eae0

// @f4 0x140c2eaf0
namespace f4m_140c2eaf0 {
void FUN_140c47bb0();

void FUN_140c2eaf0(void)
{
    FUN_140c47bb0();
    return;
}
}   // namespace f4m_140c2eaf0

// @f4 0x140c2eb00
namespace f4m_140c2eb00 {
void FUN_140c47b80();

void FUN_140c2eb00(void)
{
    FUN_140c47b80();
    return;
}
}   // namespace f4m_140c2eb00

// @f4 0x140c2eb10
namespace f4m_140c2eb10 {
void FUN_140c47b80();

void FUN_140c2eb10(void)
{
    FUN_140c47b80();
    return;
}
}   // namespace f4m_140c2eb10

// @f4 0x140c2eb20
namespace f4m_140c2eb20 {
void FUN_140c47b80();

void FUN_140c2eb20(void)
{
    FUN_140c47b80();
    return;
}
}   // namespace f4m_140c2eb20

// @f4 0x140c2eb30
namespace f4m_140c2eb30 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct PlayerUpdateEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void FUN_14002fe80(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<PlayerUpdateEvent >* g_145a697b0;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<PlayerUpdateEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->FUN_14002fe80(this);
    if (g_145a697b0) {
        g_145a697b0->~EventSource();
        g_145a697b0 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140c2eb30

// @f4 0x140c2eb90
namespace f4m_140c2eb90 {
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

bool FUN_140c2eb90(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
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
}   // namespace f4m_140c2eb90

// @f4 0x140c2ebf0
namespace f4m_140c2ebf0 {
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

bool FUN_140c2ebf0(HashTable* table, const unsigned int* key)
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
}   // namespace f4m_140c2ebf0

// @f4 0x140c2ed60
namespace f4m_140c2ed60 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_140c2ed60(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_140c2ed60

// @f4 0x140c2ef10
namespace f4m_140c2ef10 {
// BSTEventSource<PlayerUpdateEvent>::RegisterSink  // src: PDB 1.10.155

void FUN_1400244d0(void* lock, void* param);  // BSSpinLock::Lock  // src: PDB 1.10.155

// BSTArray<BSTEventSink<PlayerUpdateEvent> *,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct PlayerUpdateSinkArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// BSSpinLock  // src: PDB 1.10.155
struct PlayerUpdateSpinLock {
    unsigned int OwningThread;
    volatile long uiLockCount;
};

// BSTEventSource<PlayerUpdateEvent>  // src: PDB 1.10.155
struct PlayerUpdateEventSource {
    PlayerUpdateSpinLock mLock;                  // +0x00
    PlayerUpdateSinkArray pSinksA;               // +0x08
    PlayerUpdateSinkArray pPendingRegistersA;    // +0x20
    PlayerUpdateSinkArray pPendingUnregistersA;  // +0x38
    unsigned char cNotifying;                    // +0x50
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct PlayerUpdateAllocatorFunctor {
    const void* vftable;
    BSTArrayHeapAllocator* pAllocator;
};

// `vftable' of BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
extern const unsigned char DAT_142c4a948[];

void FUN_140c2ef10(PlayerUpdateEventSource* pThis, void* pSink)
{
    if (pSink == nullptr)
        return;

    FUN_1400244d0(&pThis->mLock, nullptr);

    PlayerUpdateSinkArray* pArray;
    if (pThis->cNotifying > 0) {
        pArray = &pThis->pPendingRegistersA;
        uint32_t index = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < pArray->size && index == 0xFFFFFFFFu; ++i) {
            if (((void**)pArray->data)[i] == pSink)
                index = i;
        }
        if (index == 0xFFFFFFFFu) {
            PlayerUpdateAllocatorFunctor functor;
            functor.pAllocator = pArray;
            functor.vftable = DAT_142c4a948;
            uint32_t newIndex = pArray->AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), pArray->capacity, 8u);
            if (newIndex != 0xFFFFFFFFu) {
                void** pSlot = &((void**)pArray->data)[newIndex];
                if (pSlot != nullptr)
                    *pSlot = pSink;
            }
        }
    } else {
        pArray = &pThis->pSinksA;
        uint32_t index = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < pArray->size && index == 0xFFFFFFFFu; ++i) {
            if (((void**)pArray->data)[i] == pSink)
                index = i;
        }
        if (index == 0xFFFFFFFFu) {
            PlayerUpdateAllocatorFunctor functor;
            functor.pAllocator = pArray;
            functor.vftable = DAT_142c4a948;
            uint32_t newIndex = pArray->AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), pArray->capacity, 8u);
            if (newIndex != 0xFFFFFFFFu) {
                void** pSlot = &((void**)pArray->data)[newIndex];
                if (pSlot != nullptr)
                    *pSlot = pSink;
            }
        }
    }

    uint32_t unregisterCount = pThis->pPendingUnregistersA.size;
    uint32_t unregisterIndex = 0xFFFFFFFFu;
    for (uint32_t i = 0; i < unregisterCount && unregisterIndex == 0xFFFFFFFFu; ++i) {
        if (((void**)pThis->pPendingUnregistersA.data)[i] == pSink)
            unregisterIndex = i;
    }
    if (unregisterIndex != 0xFFFFFFFFu) {
        uint32_t moveCount = unregisterCount - unregisterIndex - 1;
        moveCount = moveCount < 1 ? moveCount : 1;
        pThis->pPendingUnregistersA.MoveItems(pThis->pPendingUnregistersA.data, unregisterIndex,
            unregisterCount - moveCount, moveCount, 8u);
        --pThis->pPendingUnregistersA.size;
    }

    long lockCount = pThis->mLock.uiLockCount;
    if (lockCount - 1 == 0) {
        pThis->mLock.OwningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&pThis->mLock.uiLockCount, 0, lockCount);
    } else {
        _InterlockedDecrement(&pThis->mLock.uiLockCount);
    }
}
}   // namespace f4m_140c2ef10
