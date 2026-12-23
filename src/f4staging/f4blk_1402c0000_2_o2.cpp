// src/f4staging/f4blk_1402c0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <new>

// @f4 0x1402c2010
namespace f4m_1402c2010 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1402c2010(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1402c2010

// @f4 0x1402c2060
namespace f4m_1402c2060 {
extern float DAT_142c4b1f0;

float FUN_1402c2060()
{
    return DAT_142c4b1f0;
}
}   // namespace f4m_1402c2060

// @f4 0x1402c2070
namespace f4m_1402c2070 {
// BSTScatterTableEntry<TESTopic*, BGSScene*>: one slot of the hash table.
struct TESTopicBGSSceneEntry {
    void* key;
    void* value;
    TESTopicBGSSceneEntry* next;
};

// BSTScatterTableKernel for keys TESTopic* and values BGSScene*: the counts of a hash table.
struct TESTopicBGSSceneEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESTopicBGSSceneEntry* FUN_1402c2070(TESTopicBGSSceneEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESTopicBGSSceneEntry* TESTopicBGSSceneEntryKernel::FUN_1402c2070(TESTopicBGSSceneEntry* entries)
{
    TESTopicBGSSceneEntry* entry = nullptr;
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
}   // namespace f4m_1402c2070

// @f4 0x1402c2130
namespace f4m_1402c2130 {
// Does nothing (an empty override or callback).
void FUN_1402c2130()
{
}
}   // namespace f4m_1402c2130

// @f4 0x1402c2140
namespace f4m_1402c2140 {
struct Record_1402c2140
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char FUN_1402c2140(const Record_1402c2140* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 19);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1402c2140

// @f4 0x1402c2150
namespace f4m_1402c2150 {
struct Owner;

bool FUN_1402c21f0(void* object);

struct StateObject
{
    uint8_t unk00[0xB0];
    void* owner;            
    uint32_t flags;         
};

uint32_t FUN_1402c2150(StateObject* self)
{
    bool flag;
    if (self->owner != 0)
        flag = FUN_1402c21f0(self->owner);
    else
        flag = ((self->flags >> 5) & 1) != 0;

    if (flag)
    {
        uint8_t inverted = (uint8_t)~(uint8_t)(self->flags >> 11);
        return inverted & 1;
    }
    return (self->flags >> 11) & 1;
}
}   // namespace f4m_1402c2150

// @f4 0x1402c21f0
namespace f4m_1402c21f0 {
class Parent_1402c21f0;
bool FUN_1402c21f0(Parent_1402c21f0* p);

class Node_1402c21f0
{
public:
    bool FUN_1402c21f0();
    bool Bit5() const { return (flags >> 5) & 1; }

    char pad00[0xb0];
    Parent_1402c21f0* parent;         // 0xb0
    uint32_t flags;                   // 0xb8
};

bool Node_1402c21f0::FUN_1402c21f0()
{
    if (parent)
        return f4m_1402c21f0::FUN_1402c21f0(parent);
    return (flags & 0x20) ? true : false;
}
}   // namespace f4m_1402c21f0

// @f4 0x1402c2210
namespace f4m_1402c2210 {
struct Object_1402c2210
{
    void* FUN_1402c2210(int32_t index) const;

    uint8_t unk00[0x40];
    void* items[1]; // 0x40
};

// Returns the item at the index.
void* Object_1402c2210::FUN_1402c2210(int32_t index) const
{
    return items[index];
}
}   // namespace f4m_1402c2210

// @f4 0x1402c2220
namespace f4m_1402c2220 {
struct Object_1402c2220
{
    void* FUN_1402c2220(int32_t index) const;

    uint8_t unk00[0x20];
    void* items[1]; // 0x20
};

// Returns the item at the index.
void* Object_1402c2220::FUN_1402c2220(int32_t index) const
{
    return items[index];
}
}   // namespace f4m_1402c2220

// @f4 0x1402c2230
namespace f4m_1402c2230 {
struct Object_1402c2230
{
    uint8_t unk00[0x60];
    uint64_t value; // 0x60
};

// Returns the 64-bit field at offset 0x60.
uint64_t FUN_1402c2230(const Object_1402c2230* object)
{
    return object->value;
}
}   // namespace f4m_1402c2230

// @f4 0x1402c2240
namespace f4m_1402c2240 {
struct Obj {
    char m_pad_0x0[0xb0];
    void* m_value;
};

void* FUN_1402c2240(Obj* self) { return self->m_value; }
}   // namespace f4m_1402c2240

// @f4 0x1402c2250
namespace f4m_1402c2250 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1402c2250(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402c2250

// @f4 0x1402c2260
namespace f4m_1402c2260 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1402c2260(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402c2260

// @f4 0x1402c2270
namespace f4m_1402c2270 {
extern unsigned int DAT_1438cce00;      // pool state word
extern unsigned char DAT_1438cc980[];   // pool lock storage

// Private stand-ins (Q5 debt): scatter table cells — 24 bytes, the chain
// link at +0x10, the entry stored tagged in the first word.
struct ScatterCell {
    unsigned long long entry;    // 0x00
    char pad0008[0x08];
    ScatterCell* next;           // 0x10
};

// Private stand-in (Q5 debt): scatter table header.
struct ScatterMap {
    char pad0000[4];
    unsigned int bucketCount;   // 0x04
    unsigned int field8;        // 0x08
    unsigned int growAt;        // 0x0C
    char pad0010[0x10];
    ScatterCell* buckets;       // 0x20
};

void  FUN_141b0f450(void* lock, void* state);
void* FUN_141b0efd0(void* lock, unsigned long long size, void* a3, void* a4);
void  FUN_141b0f2e0(void* lock, void* data, unsigned int flags);
void  FUN_1402c2410(ScatterMap* self, ScatterCell* table,
                    unsigned long long key, ScatterCell* cell);

// Doubles the bucket table (minimum 8 cells of 24 bytes), taking it from the
// guarded pool, clears the chain links, re-inserts the still-linked cells of
// the old table under their untagged key, then hands the old block back.
void FUN_1402c2270(ScatterMap* self)
{
    unsigned int oldCount = self->bucketCount;
    ScatterCell* oldTable = self->buckets;
    unsigned int newCount;
    if (oldCount != 0) {
        newCount = oldCount + oldCount;
    } else {
        newCount = 8;
    }

    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    ScatterCell* newTable = (ScatterCell*)FUN_141b0efd0(
        &DAT_1438cc980, static_cast<unsigned long long>(newCount) * 0x18,
        NULL, NULL);

    self->bucketCount = newCount;
    self->field8 = newCount;
    self->buckets = newTable;
    self->growAt = newCount;

    if (newTable != NULL && newCount != 0) {
        ScatterCell* cell = newTable;
        do {
            cell->next = NULL;
            ++cell;
            --newCount;
        } while (newCount != 0);
    }

    if (oldTable != NULL) {
        ScatterCell* s = oldTable;
        if (oldCount != 0) {
            while (oldCount != 0) {
                --oldCount;
                if (s->next != NULL) {
                    FUN_1402c2410(self, self->buckets, s->entry >> 3, s);
                }
                ++s;
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, oldTable, 0);
    }
}
}   // namespace f4m_1402c2270

// @f4 0x1402c2380
namespace f4m_1402c2380 {
void FUN_1402c1900(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void FUN_1402c2380(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	char* pBase = apThis + 8;
	FUN_1402c1900(pBase, *reinterpret_cast<void**>(pBase + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_1402c2380

// @f4 0x1402c23b0
namespace f4m_1402c23b0 {
uintptr_t FUN_1402c1900(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_1402c23b0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1402c1900(self, a, b, c, scratch);
}
}   // namespace f4m_1402c23b0

// @f4 0x1402c23d0
namespace f4m_1402c23d0 {
struct Holder
{
    uint8_t unknown000[0x20];
    void* unknown020;
};

void FUN_1402c1900(Holder* object, void* source, uint32_t index, const uint64_t& key, uint64_t* result);

void FUN_1402c23d0(Holder* object, const uint64_t& key)
{
    uint32_t index = static_cast<uint32_t>(key >> 3);
    uint64_t result;
    FUN_1402c1900(object, object->unknown020, index, key, &result);
}
}   // namespace f4m_1402c23d0

// @f4 0x1402c2410
namespace f4m_1402c2410 {
struct Item_1402c2410 {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry_1402c2410 {
    uint64_t key;
    uint64_t val;
    Entry_1402c2410* next;
};

extern "C" {
    Entry_1402c2410* FUN_1402c2070(void* table, Entry_1402c2410* entries);
}

struct Table_1402c2410 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry_1402c2410* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert_1402c2410(Entry_1402c2410* entries, uint32_t hash, const Item_1402c2410& item);
};

bool Table_1402c2410::Insert_1402c2410(Entry_1402c2410* entries, uint32_t hash, const Item_1402c2410& item) {
    bool inserted = false;
    if (entries) {
        Entry_1402c2410* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry_1402c2410), &item, sizeof(Item_1402c2410));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry_1402c2410* spare = FUN_1402c2070(this, entries);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry_1402c2410* home = &entries[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry_1402c2410), &item, sizeof(Item_1402c2410));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry_1402c2410* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry_1402c2410), slot, sizeof(Entry_1402c2410));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry_1402c2410), &item, sizeof(Item_1402c2410));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1402c2410

// @f4 0x1402c2560
namespace f4m_1402c2560 {
struct Table {
    char header[0x20];
    void* entries;
};

bool FUN_1402c1af0(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void FUN_1402c2270(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void FUN_1402c2560(Table* table, const uint64_t* key, void* value)
{
    void* slot;
    uint32_t hash = (uint32_t)(*key >> 3);
    while (!FUN_1402c1af0(table, table->entries, hash, key, value, &slot)) {
        FUN_1402c2270(table);
    }
}
}   // namespace f4m_1402c2560

// @f4 0x1402c2600
namespace f4m_1402c2600 {
// Does nothing (an empty override or callback).
void FUN_1402c2600()
{
}
}   // namespace f4m_1402c2600

// @f4 0x1402c2610
namespace f4m_1402c2610 {
typedef uint64_t code_t(...);

uint8_t FUN_1402c21f0(int64_t a1);
uint64_t FUN_140411410(uint64_t, uint64_t);

struct Bits
{
    uint32_t low : 11;
    uint32_t bit11 : 1;
    uint32_t high : 20;
};

static inline uint8_t SecondFlag(int64_t p, uint32_t u)
{
    if (p != 0) {
        return FUN_1402c21f0(p);
    }
    return (uint8_t)(u >> 5u) & 1;
}

void FUN_1402c2610(uint64_t a1,uint64_t a2)
{
  int64_t l2;
  uint32_t u1;
  uint32_t *pu4;
  uint8_t b3;
  uint8_t h8 [8];

  l2 = *(uint64_t *)(a1 + 0xb0);
  if (l2 != 0) {
    b3 = FUN_1402c21f0(l2);
  } else {
    b3 = (uint8_t)(*(uint32_t *)(a1 + 0xb8) >> 5) & 1;
  }
  u1 = *(uint32_t *)(a1 + 0xb8);
  if (((uint8_t)((b3 != 0) ? (!((uint8_t)((Bits*)&u1)->bit11)) : (((uint8_t)((Bits*)&u1)->bit11) != 0))) != 0 ||
      (SecondFlag(l2, u1) != 0)) {
    pu4 = (uint32_t *)FUN_140411410(a2,(uint64_t)(h8));
    *(uint32_t *)(a1 + 0xdc) = *pu4;
  }
  return;
}
}   // namespace f4m_1402c2610

// @f4 0x1402c26e0
namespace f4m_1402c26e0 {
struct MapKey;
struct MapValue;
template <class T> struct PointerMap {
  struct Payload {
    MapKey *key;
    T value;
  };
  struct Entry : Payload {
    Entry *next;
    Entry(MapKey *source, T data, Entry *link) : Payload(), next(link) {
      this->key = source;
      this->value = data;
    }
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  unsigned bucketMask() const { return capacity - 1; }
  Entry *bucketFromHash(unsigned hash, unsigned mask) const {
    return entries + (static_cast<size_t>(hash) & mask);
  }
  Entry *bucket(MapKey *key) const {
    unsigned hash =
        static_cast<unsigned>(reinterpret_cast<uintptr_t>(key) >> 3);
    return entries + (static_cast<size_t>(hash) & (capacity - 1));
  }
  bool updateExisting(Entry *entry, MapKey *key, T value) {
    do {
      if (entry->key == key) {
        entry->value = value;
        return true;
      }
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
};
extern PointerMap<MapValue *> DAT_1437177c8;
extern void FUN_1402c2270(PointerMap<MapValue *> *);

void FUN_1402c26e0(MapKey *key, MapValue *value) {
  PointerMap<MapValue *> &table = DAT_1437177c8;
  typedef PointerMap<MapValue *>::Entry Entry;
  if (!value) {
    if (table.entries) {

      Entry *entry = table.bucket(key);
      if (entry->next) {
        Entry *previous = 0;
        do {
          if (entry->key == key) {
            Entry *next = entry->next;
            if (next == table.sentinel) {
              if (previous)
                previous->next = table.sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
              next->next = 0;
            }
            ++table.freeCount;
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != table.sentinel);
      }
    }
  } else {
    const unsigned hash =
        static_cast<unsigned>(reinterpret_cast<uintptr_t>(key) >> 3);

    for (;;) {
      if (table.entries) {
        const unsigned mask = table.capacity - 1;
        Entry *entry = table.bucketFromHash(hash, table.bucketMask());
        if (!entry->next) {
          new (entry) Entry(key, value, table.sentinel);
          --table.freeCount;
          break;
        }
        if (table.updateExisting(entry, key, value))
          break;
        Entry *slot = 0;
        if (!table.freeCount) {
          goto growTable;
        }
        do {
          --table.freeIndex;
          table.freeIndex &= mask;
          if (!table.entries[table.freeIndex].next)
            slot = table.entries + table.freeIndex;
        } while (!slot);
        --table.freeCount;
        Entry *home = table.bucket(entry->key);
        if (entry == home) {
          new (slot) Entry(key, value, entry->next);
          entry->next = slot;
        } else {
          while (home->next != entry)
            home = home->next;
          memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
          home->next = slot;
          entry->next = table.sentinel;
          entry->key = key;
          entry->value = value;
        }

        break;
      }
    growTable:
      FUN_1402c2270(&table);
    }
  }
}
}   // namespace f4m_1402c26e0

// @f4 0x1402c29d0
namespace f4m_1402c29d0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402c29d0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402c29d0

// @f4 0x1402c2a20
namespace f4m_1402c2a20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402c2a20(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402c2a20

// @f4 0x1402c2a70
namespace f4m_1402c2a70 {
enum ChunkID
{
    CHUNK_ANAM = 0x4D414E41,
};

class TESFile
{
public:
    bool NextChunk();
    ChunkID FUN_1401316e0();                                      // type of the current chunk
};

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);                             // slot 1

    bool FUN_1405975e0(TESFile* file);                            // BGSSceneAction::Load (slot 1), called directly

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (BGSSceneActionConversationBase)
class BGSSceneActionConversationBase : public BGSSceneAction
{
public:
    bool FUN_1402c0dc0(TESFile* file);                            // loads the chunks shared by the conversation actions

    uint8_t pad20[0x90 - 0x20];
};

// src: RTTI (BGSSceneActionNPCResponseDialogue)
class BGSSceneActionNPCResponseDialogue : public BGSSceneActionConversationBase
{
public:
    virtual bool Load(TESFile* file);                             // slot 1
};

// src: RTTI (vtable slot 1 of BGSSceneActionNPCResponseDialogue)
bool BGSSceneActionNPCResponseDialogue::Load(TESFile* file)
{
    bool result = FUN_1405975e0(file);
    bool done = false;
    while (!done && result) {
        file->NextChunk();
        if (!FUN_1402c0dc0(file) && file->FUN_1401316e0() == CHUNK_ANAM)
            done = true;
    }
    return result;
}
}   // namespace f4m_1402c2a70

// @f4 0x1402c2ae0
namespace f4m_1402c2ae0 {
class BGSSceneActionNPCResponseDialogue;

unsigned int FUN_1402c2ae0(const BGSSceneActionNPCResponseDialogue*)
{
    return 0x5u;
}
}   // namespace f4m_1402c2ae0
