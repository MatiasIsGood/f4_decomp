// src/f4staging/f4blk_140d10000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <string.h>

// @f4 0x140d14a80
namespace f4m_140d14a80 {
// src: PC_PDB_2019 0x140d14a80

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint32_t val, uint32_t seed);
}

namespace BGSCreatedObjectManager {
struct CreatedMagicItemData {
    uint64_t m_unk00;
    uint32_t m_count;
    uint32_t m_pad0C;
};
}

struct BSTScatterTableDefaultKVStorage {};
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class T> struct BSTScatterTableHeapAllocator {};

template <class K, class V, class S>
struct BSTScatterTableEntry {
    K key;
    uint32_t pad04;
    V val;
    BSTScatterTableEntry* next;
};

template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits {};

typedef BSTScatterTableTraits<
    unsigned int,
    BGSCreatedObjectManager::CreatedMagicItemData,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<
        BSTScatterTableEntry<unsigned int, BGSCreatedObjectManager::CreatedMagicItemData, BSTScatterTableDefaultKVStorage>
    >,
    8
> CreatedMagicItemTraits;

typedef BSTScatterTableEntry<unsigned int, BGSCreatedObjectManager::CreatedMagicItemData, BSTScatterTableDefaultKVStorage> CreatedMagicItemEntry;

template <class Traits>
class BSTScatterTableBase {
private:
    void Rehash();
public:
    uint8_t m_unk00[0x28];
    void DoRehash() { Rehash(); }
};

template <class Traits>
class BSTScatterTableKernel {
public:
    struct NoOpPreviousValueFunctor {};

    template <class F>
    bool SetAt(CreatedMagicItemEntry* entries, unsigned int hash, const unsigned int& key, const BGSCreatedObjectManager::CreatedMagicItemData& val, F& functor);

    uint32_t m_unk00;
    uint32_t m_capacity;
    uint32_t m_freeCount;
    uint32_t m_pad0C;
    CreatedMagicItemEntry* m_sentinel;
    uint64_t m_unk18;
    CreatedMagicItemEntry* m_entries;

    bool FindEntry(uint32_t key, CreatedMagicItemEntry*& out) const {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        CreatedMagicItemEntry* found = 0;
        if (m_entries) {
            CreatedMagicItemEntry* cur = &m_entries[crc & (m_capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key) {
                        found = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != m_sentinel);
            }
        }
        bool ok = (found != 0);
        if (ok) {
            out = found;
        }
        return ok;
    }

    void InsertOrUpdate(uint32_t key, const BGSCreatedObjectManager::CreatedMagicItemData& val) {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        uint32_t hash = crc;
        NoOpPreviousValueFunctor functor;
        if (!SetAt(m_entries, hash, key, val, functor)) {
            do {
                reinterpret_cast<BSTScatterTableBase<Traits>*>(this)->DoRehash();
            } while (!SetAt(m_entries, hash, key, val, functor));
        }
    }
};

struct TableWrapper_140d14a80 {
    uint64_t m_unk00;
    BSTScatterTableKernel<CreatedMagicItemTraits> m_base;
};

class TESForm_140d14a80 {
public:
    virtual ~TESForm_140d14a80();
    virtual void vf01(); virtual void vf02(); virtual void vf03(); virtual void vf04();
    virtual void vf05(); virtual void vf06(); virtual void vf07(); virtual void vf08();
    virtual void vf09(); virtual void vf10(); virtual void vf11(); virtual void vf12();
    virtual void vf13(); virtual void vf14(); virtual void vf15(); virtual void vf16();
    virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20();
    virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24();
    virtual void vf25(); virtual void vf26(); virtual void vf27(); virtual void vf28();
    virtual void vf29(); virtual void vf30(); virtual void vf31(); virtual void vf32();
    virtual void vf33(); virtual void vf34(); virtual void vf35(); virtual void vf36();
    virtual void vf37(); virtual void vf38(); virtual void vf39(); virtual void vf40();
    virtual void vf41(); virtual void vf42(); virtual void vf43(); virtual void vf44();
    virtual void vf45(); virtual void vf46(); virtual void vf47(); virtual void vf48();
    virtual void vf49(); virtual void vf50(); virtual void vf51(); virtual void vf52();
    virtual void vf53(); virtual void vf54(); virtual void vf55(); virtual void vf56();
    virtual void vf57(); virtual void vf58(); virtual void vf59(); virtual void vf60();
    virtual void vf61(); virtual void vf62(); virtual void vf63(); virtual void vf64();
    virtual void vf65(); virtual void vf66(); virtual void vf67(); virtual void vf68();
    virtual void vf69(); virtual void vf70(); virtual void vf71(); virtual void vf72();
    virtual void vf73(); virtual void vf74(); virtual void vf75(); virtual void vf76();
    virtual void vf77(); virtual void vf78(); virtual void vf79(); virtual void vf80();
    virtual void vf81(); virtual void vf82(); virtual void vf83(); virtual void vf84();
    virtual void vf85(); virtual void vf86(); virtual void vf87(); virtual void vf88();
    virtual void vf89(); virtual void vf90(); virtual void vf91(); virtual void vf92();
    virtual void vf93(); virtual void vf94(); virtual void vf95(); virtual void vf96();
    virtual void vf97(); virtual void vf98(); virtual void vf99(); virtual void vf100();
    virtual void vf101(); virtual void vf102(); virtual void vf103(); virtual void vf104();
    virtual void vf105(); virtual void vf106(); virtual void vf107(); virtual void vf108();
    virtual void vf109(); virtual void vf110(); virtual void vf111(); virtual void vf112();
    virtual void vf113(); virtual void vf114(); virtual void vf115(); virtual void vf116();
    virtual bool IsEnchantment();
    uint8_t m_unk08[0x14 - 0x08];
    uint32_t m_formID;
};

class CreatedObjectManager_140d14a80 {
public:
    void IncrementRef_140d14a80(TESForm_140d14a80* form);

    uint8_t m_unk00[0x38];
    TableWrapper_140d14a80 m_tableA;
    TableWrapper_140d14a80 m_tableB;
    uint8_t m_unk98[0xc8 - 0x98];
    BSSpinLock m_lock;
};

void CreatedObjectManager_140d14a80::IncrementRef_140d14a80(TESForm_140d14a80* form) {
    if (!form) {
        return;
    }
    BSAutoLock<BSSpinLock> guard(m_lock);
    TableWrapper_140d14a80* wrapper = form->IsEnchantment() ? &m_tableB : &m_tableA;
    BSTScatterTableKernel<CreatedMagicItemTraits>* table = &wrapper->m_base;
    CreatedMagicItemEntry* found;
    if (table->FindEntry(form->m_formID, found)) {
        BGSCreatedObjectManager::CreatedMagicItemData val = found->val;
        ++val.m_count;
        table->InsertOrUpdate(form->m_formID, val);
    }
}
}   // namespace f4m_140d14a80

// @f4 0x140d14c30
namespace f4m_140d14c30 {
class MagicItem;
class TESBoundObject;

extern void FUN_141b107a0(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue);
extern void FUN_140d242f0(TESBoundObject *apObject);

struct CreatedMagicItemData {
  MagicItem *createdItem;
  union {
    unsigned int count;
    unsigned long long tail;
  };
};
struct MapEntry {
  unsigned int key;
  CreatedMagicItemData value;
  MapEntry *next;
};
struct NoOpPreviousValueFunctor {};
struct MapKernel {
  unsigned int flags, capacity, freeCount, freeIndex;
  MapEntry *sentinel;
  void *allocator;
  MapEntry *entries;
};
extern bool FUN_140d16cc0(MapKernel *self, MapEntry *apTable, unsigned int auiHashValue, unsigned int const &aKey, CreatedMagicItemData const &aValue, NoOpPreviousValueFunctor &arPreviousValueHandler);
extern void FUN_140d184d0(MapKernel *self);

struct MapTable {
  void *pad;
  MapKernel kernel;
};

struct AlchemyItem {
  void **vtbl;
  char pad[0xc];
  unsigned int formID;
  bool IsPoison() { return ((bool (*)(AlchemyItem *))vtbl[0x3a8 / 8])(this); }
};

class BGSCreatedObjectManager {
public:
  void *singleton;
  char arrays[0x30];
  MapTable Potions;
  MapTable Poisons;
  char QueuedDeleteMagicItems[0x30];
  BSSpinLock DataLock;

  void DecrementRef(AlchemyItem *apAlchItem);
};

static __forceinline bool Find(MapKernel *k, unsigned int key, CreatedMagicItemData &out) {
  unsigned int hash;
  FUN_141b107a0(hash, key, 0);
  MapEntry *found = 0;
  if (k->entries) {
    MapEntry *e = k->entries + (hash & (k->capacity - 1));
    if (e && e->next) {
      do {
        if (e->key == key) {
          found = e;
          break;
        }
        e = e->next;
      } while (e && e != k->sentinel);
    }
  }
  bool valid = found != 0;
  if (valid)
    { unsigned long long t = found->value.tail; MagicItem *i = found->value.createdItem; out.tail = t; out.createdItem = i; }
  return valid;
}

static __forceinline void Remove(MapKernel *k, unsigned int key, CreatedMagicItemData &out, MagicItem *&item) {
  unsigned int hash;
  FUN_141b107a0(hash, key, 0);
  if (!k->entries)
    return;
  MapEntry *e = k->entries + (hash & (k->capacity - 1));
  if (!e->next)
    return;
  MapEntry *prev = 0;
  do {
    if (e->key == key) {
      MapEntry *next = e->next;
      unsigned long long t = e->value.tail;
      MagicItem *i = e->value.createdItem;
      out.tail = t;
      out.createdItem = i;
      item = i;
      if (next == k->sentinel) {
        if (prev)
          prev->next = k->sentinel;
        e->next = 0;
        ++k->freeCount;
      } else {
        e->next = 0;
        memcpy_s(e, sizeof(MapEntry), next, sizeof(MapEntry));
        next->next = 0;
        ++k->freeCount;
      }
      return;
    }
    prev = e;
    e = e->next;
  } while (e != k->sentinel);
}

// src: PC_PDB_2019 0x140d14c30
void BGSCreatedObjectManager::DecrementRef(AlchemyItem *apAlchItem) {
  if (!apAlchItem)
    return;
  BSAutoLock<BSSpinLock> lock(DataLock);
  MapTable *table = apAlchItem->IsPoison() ? &Poisons : &Potions;
  MapKernel *kernel = &table->kernel;
  CreatedMagicItemData createdData;
  if (Find(kernel, apAlchItem->formID, createdData)) {
    MagicItem *item = createdData.createdItem;
    if (--createdData.count == 0) {
      Remove(kernel, apAlchItem->formID, createdData, item);
      FUN_140d242f0((TESBoundObject *)item);
    } else {
      unsigned int key = apAlchItem->formID;
      unsigned int hash;
      FUN_141b107a0(hash, key, 0);
      unsigned int hashValue = hash;
      NoOpPreviousValueFunctor handler;
      while (!FUN_140d16cc0(kernel, kernel->entries, hashValue, key, createdData, handler))
        FUN_140d184d0(kernel);
    }
  }
}
}   // namespace f4m_140d14c30
