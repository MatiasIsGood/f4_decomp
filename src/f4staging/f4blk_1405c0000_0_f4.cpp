// src/f4staging/f4blk_1405c0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1405c0390
namespace f4m_1405c0390 {
class BGSHeadPart;
class TESNPC {
public:
  static void SetAlternateHeadPartList(const TESNPC *apNPC,
                                       BGSHeadPart **apList, unsigned auiCount);
};
extern void FUN_141b10fd0(BSTArrayHeapAllocator *);
extern void FUN_141b10d00(BSTArrayBase *);
struct Allocation : BSTArrayHeapAllocator {
  Allocation() { FUN_141b10fd0(this); }
};
struct Count : BSTArrayBase {
  Count() { FUN_141b10d00(this); }
};
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);

struct HeadParts : Allocation, Count {
  static void *operator new(size_t n) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, n, 0, false);
  }
};
struct Entry {
  const TESNPC *key;
  HeadParts *value;
  Entry *next;
};
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned);
__declspec(noalias) extern bool FUN_1405c9ee0(void *, Entry *, unsigned, const TESNPC *const &,
                          HeadParts *const &, void *);
extern void FUN_1405d1780(void *);
extern void *FUN_1405cd830(HeadParts *, unsigned);
struct HeadPartTable {
  unsigned allocator, capacity;
  struct Availability {
    unsigned freeCount, freeIndex;
  } availability;
  Entry *sentinel;
  void *context;
  Entry *entries;
  static unsigned Hash(const TESNPC *key) {
    unsigned hash;
    FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(key), 0);
    return hash;
  }
  bool Get(const TESNPC *key, HeadParts *&value) const {
    unsigned hash = Hash(key);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        while (e && e->key != key) {
          e = e->next;
          if (!e)
            break;
          if (e == sentinel) {
            e = 0;
            break;
          }
        }
        found = e;
      }
    }
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};
extern HeadPartTable DAT_143715308;
// src: PC_PDB_2019 0x1405c0390
void TESNPC::SetAlternateHeadPartList(const TESNPC *apNPC, BGSHeadPart **apList,
                                      unsigned auiCount) {
  if (!apNPC)
    return;
  const TESNPC *const npc = apNPC;
  HeadPartTable &table = DAT_143715308;
  HeadParts *parray = 0;
  table.Get(npc, parray);
  if (auiCount) {
    if (!parray) {
      parray = new HeadParts;
      HeadParts *value = parray;
      const TESNPC *const &key = apNPC;
      unsigned crc;
      struct NoOpPreviousValueFunctor {
      } previous;
      FUN_141b10830(crc, reinterpret_cast<size_t>(npc), 0);
      unsigned hash = crc;
      while (!FUN_1405c9ee0(&table, table.entries, hash, key, value, &previous))
        FUN_1405d1780(&table);
    } else if (parray->data) {
      parray->Deallocate();
      parray->size = 0;
    }
    for (unsigned i = 0; i < auiCount; ++i, ++apList) {
      struct Functor {
        const void *vtable;
        BSTArrayHeapAllocator *allocator;
      };
      extern char DAT_142c4a948[], DAT_142c496c8[];
      Functor f = {DAT_142c4a948, parray};
      unsigned slot = parray->AddUninitialized(
          reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
          parray->capacity, sizeof(*apList));
      f.vtable = DAT_142c496c8;
      if (slot != ~0u)
        new (static_cast<BGSHeadPart **>(parray->data) + slot)
            BGSHeadPart *(*apList);
    }
  } else if (parray) {
    unsigned hash = HeadPartTable::Hash(npc);
    if (table.entries) {
      Entry *cursor = table.entries + (hash & (table.capacity - 1));
      if (cursor->next) {
        Entry *previous = 0;
        do {
          if (cursor->key == npc) {
            parray = cursor->value;
            Entry *next = cursor->next;
            if (next == table.sentinel) {
              if (previous)
                previous->next = table.sentinel;
              cursor->next = 0;
            } else {
              cursor->next = 0;
              memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
              next->next = 0;
            }
            ++table.availability.freeCount;
            break;
          }
          previous = cursor;
          cursor = cursor->next;
        } while (cursor != table.sentinel);
      }
    }
    if (parray)
      FUN_1405cd830(parray, 1);
  }
}
}   // namespace f4m_1405c0390

// @f4 0x1405c0fc0
namespace f4m_1405c0fc0 {
// src: PC_PDB_2019 0x1405c0fc0
// Returns the NPC's creature sounds, creating an empty set (and marking the NPC as having its own) when needed.

class MemoryManager
{
public:
    void* Allocate(size_t aSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);

    friend class CreatureSounds;
};

extern MemoryManager DAT_1438cc980;   // the engine memory manager
extern unsigned int DAT_1438cce00;    // its initialisation state

void FUN_141b10fd0(BSTArrayHeapAllocator* apAllocator);   // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* apBase);                 // BSTArrayBase's constructor

class CreatureSounds
{
public:
    static void* operator new(size_t aSize)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(aSize, 0, false);
    }

    CreatureSounds()
    {
        FUN_141b10fd0(&kSoundsAlloc);
        FUN_141b10d00(&kSoundsBase);
        bInheritedSounds = false;
    }

    BSTArrayHeapAllocator kSoundsAlloc;
    BSTArrayBase kSoundsBase;
    uint32_t pad14;
    bool bInheritedSounds;
};

class TESActorBaseData
{
public:
    void SetFlag(unsigned int auiFlag, bool abSet, bool abChanged);
    bool GetUsesOwnSounds() const { return (iActorBaseFlags >> 8) & 1; }

    void* vtable;
    uint32_t iActorBaseFlags;
};

class TESNPC
{
public:
    CreatureSounds* GetOrCreateCreatureSounds();
    bool HasOwnCreatureSounds() const { return actorData.GetUsesOwnSounds() && pCreatureSounds != 0; }

    uint8_t unk000[0x68];
    TESActorBaseData actorData;
    uint8_t unk078[0x290 - 0x78];
    CreatureSounds* pCreatureSounds;
};

CreatureSounds* TESNPC::GetOrCreateCreatureSounds()
{
    if (!actorData.GetUsesOwnSounds() || !pCreatureSounds)
    {
        actorData.SetFlag(0x100, true, true);
        pCreatureSounds = new CreatureSounds;
    }
    return pCreatureSounds;
}
}   // namespace f4m_1405c0fc0
