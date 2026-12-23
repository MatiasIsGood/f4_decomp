// src/f4staging/f4blk_140c40000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x140c4b020
namespace f4m_140c4b020 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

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

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_140c4b400(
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

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_140c4b020();
};

void BSTScatterTable::FUN_140c4b020() {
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
                FUN_141b10830(&hash, entry->key, 0);
                FUN_140c4b400(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140c4b020

// @f4 0x140c4b160
namespace f4m_140c4b160 {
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

extern ScatterEntry* FUN_140c4ab40(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140c4b160(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_140c4ab40(table, entries);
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
}   // namespace f4m_140c4b160

// @f4 0x140c4b2b0
namespace f4m_140c4b2b0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool FUN_140c4b2b0(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* FUN_140c4aba0(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::FUN_140c4b2b0(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = FUN_140c4aba0(this, entries);
            uint32_t existingHash;
            FUN_141b10830(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140c4b2b0

// @f4 0x140c4b400
namespace f4m_140c4b400 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool FUN_140c4b400(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* FUN_140c4ac00(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::FUN_140c4b400(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = FUN_140c4ac00(this, entries);
            uint32_t existingHash;
            FUN_141b10830(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140c4b400

// @f4 0x140c4b550
namespace f4m_140c4b550 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140c4b550
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140c49ba0(HashMap_140c4b550* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_140c4ae00(HashMap_140c4b550* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_140c4b550(HashMap_140c4b550* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140c49ba0(map, map->entries, hash, key, value, &existed))
    {
        FUN_140c4ae00(map);
    }
}
}   // namespace f4m_140c4b550

// @f4 0x140c4b5e0
namespace f4m_140c4b5e0 {
struct HashMap_140c4b5e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140c49d10(HashMap_140c4b5e0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140c4af10(HashMap_140c4b5e0* map);

void FUN_140c4b5e0(HashMap_140c4b5e0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140c49d10(map, map->entries, keyHash, key, value, &result))
        FUN_140c4af10(map);
}
}   // namespace f4m_140c4b5e0

// @f4 0x140c4b670
namespace f4m_140c4b670 {
struct HashMap_140c4b670
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140c49e80(HashMap_140c4b670* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140c4b020(HashMap_140c4b670* map);

void FUN_140c4b670(HashMap_140c4b670* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140c49e80(map, map->entries, keyHash, key, value, &result))
        FUN_140c4b020(map);
}
}   // namespace f4m_140c4b670

// @f4 0x140c4b790
namespace f4m_140c4b790 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// FUN_140c4b790: notify the optional object, then report success.
int FUN_140c4b790(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140c4b790

// @f4 0x140c4b7c0
namespace f4m_140c4b7c0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c4b7c0(char* arg0)
{
    if (arg0 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg0);
        (*reinterpret_cast<void (***)(char*)>(arg0))[6](arg0);
    }
    return 1;
}
}   // namespace f4m_140c4b7c0

// @f4 0x140c4b7f0
namespace f4m_140c4b7f0 {
// Does nothing (an empty override or callback).
void FUN_140c4b7f0()
{
}
}   // namespace f4m_140c4b7f0

// @f4 0x140c4b800
namespace f4m_140c4b800 {
struct RaceData {
    uint8_t unk00[0xf7];
    uint8_t type;
};

struct ActorData {
    void* unk00;
    RaceData* race;
};

struct StateCheck {
    bool FUN_140c4b800();

    ActorData* actor;
    uint32_t unk08;
    uint32_t state;
};

// True for the odd states the actor's race allows.
bool StateCheck::FUN_140c4b800() {
    uint32_t current = state;
    if ((current == 1 || current == 3 || current == 5 || current == 7) && current != 7) {
        if (actor->race->type == 6 && current - 2 <= 3) {
            return false;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140c4b800

// @f4 0x140c4b840
namespace f4m_140c4b840 {
typedef int QUEST_TYPE;

struct TESQuest {
    char pad_0000[0x50];
    unsigned int instanceId;   // +0x50
    char pad_0054[0xf4 - 0x54];
    unsigned short flags;      // +0xf4
    bool IsEnabled() const { return (flags & 1) != 0; }
    bool IsCompleted() const { return (flags >> 1) & 1; }
};

bool FUN_1405d6aa0(TESQuest* quest);                  // TESQuest::GetActive
void FUN_1405d6ac0(TESQuest* quest, bool active);     // TESQuest::SetActive
TESQuest* FUN_140c353f0(unsigned int questId);        // PipboyQuestData::GetQuestFromInfo

class QuestMenuUtils {
public:
    static void ToggleQuestActiveStatus(unsigned int auiQuestId, unsigned int auiInstanceId, QUEST_TYPE aeQuestType);
};

// src: PC_PDB_2019 0x140c4b840
void QuestMenuUtils::ToggleQuestActiveStatus(unsigned int auiQuestId, unsigned int auiInstanceId, QUEST_TYPE aeQuestType)
{
    TESQuest* quest = FUN_140c353f0(auiQuestId);
    if (quest && quest->instanceId == auiInstanceId && quest->IsEnabled() && !quest->IsCompleted()) {
        FUN_1405d6ac0(quest, !FUN_1405d6aa0(quest));
    }
}
}   // namespace f4m_140c4b840

// @f4 0x140c4b8a0
namespace f4m_140c4b8a0 {
struct PipboyObject;
struct PipboyDataGroupArg_FUN_140c05010;

class PipboyDataGroup {
public:
    PipboyDataGroup(PipboyDataGroupArg_FUN_140c05010* manager, PipboyObject* parent);
    virtual ~PipboyDataGroup();
    char groupData[0x90];
};

template <class Event> struct BSTEventSource;
template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source);
};

struct RadioManager { struct PipboyFrequencyDetectionEvent; struct PipboyRadioTuningEvent; };

// src: RTTI (PipboyRadioData and its event sink vtable)
class PipboyRadioData : public PipboyDataGroup,
                          public BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>,
                         public BSTEventSink<RadioManager::PipboyRadioTuningEvent> {
public:
    PipboyRadioData(PipboyDataGroupArg_FUN_140c05010* manager, PipboyObject* parent);
    virtual ~PipboyRadioData();
    PipboyObject* radioObject;
};

PipboyRadioData::PipboyRadioData(PipboyDataGroupArg_FUN_140c05010* manager, PipboyObject* parent)
    : PipboyDataGroup(manager, parent), radioObject(parent)
{
}
}   // namespace f4m_140c4b8a0

// @f4 0x140c4b900
namespace f4m_140c4b900 {
struct ScatterEntry { float freq; uint64_t state; };
struct ScatterTable {
    uint32_t field0; uint32_t count; uint32_t field2; uint32_t field3;
    const void* sentinel; uint8_t pad18[8]; ScatterEntry* entries;
};
struct BSTScatterTableDefaultHashPolicy {};
template <class T, class P> class BSTSet {
public:
    uint64_t header; ScatterTable table;
};
struct PipboyArray { public: void Clear(); };
namespace RadioManager {
void EnumeratePlayerDiscoveredStations(BSTSet<float, BSTScatterTableDefaultHashPolicy>&);
}
extern uint8_t DAT_1437861d4[];
void FUN_140cc3580(void*);
void FUN_140cc3600(void*);
void FUN_140c4c3b0(void*);

class PipboyRadioData {
public:
    uint8_t base[0x98]; uint8_t sink1[8]; uint8_t sink2[8]; PipboyArray& rRadioStations;
private:
    void AddStation(float);
public:
    friend void FUN_140c4b900(PipboyRadioData*, bool);
};

void FUN_140c4b900(PipboyRadioData* radio, bool)
{
    FUN_140cc3580(radio ? (void*)((char*)radio + 0x98) : nullptr);
    FUN_140cc3600(radio ? (void*)((char*)radio + 0xa0) : nullptr);
    radio->rRadioStations.Clear();

    BSTSet<float, BSTScatterTableDefaultHashPolicy> radioStations;
    radioStations.table.sentinel = DAT_1437861d4;
    radioStations.table.count = 0;
    radioStations.table.field2 = 0;
    radioStations.table.field3 = 0;
    radioStations.table.entries = 0;

    RadioManager::EnumeratePlayerDiscoveredStations(radioStations);

    ScatterEntry* block = radioStations.table.entries;
    ScatterEntry* cur = nullptr;
    ScatterEntry* last = nullptr;
    if (block != nullptr) {
        uint32_t count = radioStations.table.count;
        cur = block;
        last = block + count;
        while (block != nullptr) {
            if (cur >= last)
                break;
            if (cur->state != 0)
                break;
            ++cur;
        }
    }

    ScatterEntry* limit = nullptr;
    if (block != nullptr) {
        limit = block + radioStations.table.count;
    }
    if (cur == limit)
        goto done;

    for (;;) {
        radio->AddStation(cur->freq);
        do {
            ++cur;
        } while (cur < last && cur->state == 0);
        if (cur == limit)
            break;
    }

done:
    FUN_140c4c3b0(&radioStations.table);
}
}   // namespace f4m_140c4b900

// @f4 0x140c4ba10
namespace f4m_140c4ba10 {
// FUN_140c4ba10: passes the call on to the object held at +0xA8.
// src: reasoned (name unknown)
struct Inner_140c4ba10 {
    uint64_t unk00;  // 00

    void FUN_140c04300();
};

struct Object_140c4ba10 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    Inner_140c4ba10* inner;  // A8

    void FUN_140c4ba10();
};

void Object_140c4ba10::FUN_140c4ba10()
{
    inner->FUN_140c04300();
}
}   // namespace f4m_140c4ba10

// @f4 0x140c4ba30
namespace f4m_140c4ba30 {
extern "C" void FUN_140cc35a0(void* self);
extern "C" void FUN_140cc3620(void* self);

extern "C" void FUN_140c4ba30(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* first = (p != nullptr) ? p + 0x98 : (uint8_t*)nullptr;
    FUN_140cc35a0(first);
    void* second = (p != nullptr) ? p + 0xA0 : (uint8_t*)nullptr;
    FUN_140cc3620(second);
}
}   // namespace f4m_140c4ba30

// @f4 0x140c4ba80
namespace f4m_140c4ba80 {
struct ObjectWithValue28;
struct ArrayHolder {
    uint8_t pad0[0x18];
    void** items;
};
struct Owner {
    uint8_t pad0[0xa8];
    ArrayHolder* holder;
};

uint32_t ReadValue28(const ObjectWithValue28* obj);
uint32_t FUN_140c47b10(void* item);

void* FUN_140c4ba80(Owner* self, uint32_t key)
{
    void* result = 0;
    uint32_t i = 0;
    if (ReadValue28((const ObjectWithValue28*)self->holder) != 0)
    {
        do
        {
            void* item = self->holder->items[i];
            uint32_t v = FUN_140c47b10(item);
            if (v == key)
            {
                result = item;
            }
            ++i;
        } while (i < ReadValue28((const ObjectWithValue28*)self->holder));
    }
    return result;
}
}   // namespace f4m_140c4ba80
