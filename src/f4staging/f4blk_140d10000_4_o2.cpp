// src/f4staging/f4blk_140d10000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTSingletonSDM.h"
#include "MemoryManager.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <string.h>
#include <intrin.h>

// @f4 0x140d14030
namespace f4m_140d14030 {
class BGSLoadGameBuffer {
public:
  unsigned int LoadVariableSizedValue();
};
class MagicItem;

namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

struct SetEntry {
  MagicItem *key;
  SetEntry *next;
  SetEntry(MagicItem *const &item, SetEntry *link) {
    key = item;
    next = link;
  }
};
struct NoOpPreviousValueFunctor {};
struct SetKernel;
// Array insertion passes the same item address for the set key and value.
extern bool FUN_140d16e60(SetKernel *self, SetEntry *apTable, unsigned int auiHashValue, MagicItem *const &aKey, MagicItem *const &aValue, NoOpPreviousValueFunctor &arPreviousValueHandler);
// Rehash takes the kernel immediately following the set policy.
extern void FUN_140d185e0(SetKernel *self);
struct Availability {
  unsigned int freeCount, freeIndex;
};
static __forceinline unsigned Hash(MagicItem *item) {
  unsigned crc;
  BSCRC32::GenerateCRC(crc, (unsigned __int64)item, 0);
  return crc;
}
struct SetKernel {
  __forceinline void Add(MagicItem *const &key) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, (unsigned __int64)key, 0);
    unsigned hashValue = crc;
    NoOpPreviousValueFunctor handler;
    while (!FUN_140d16e60(this, entries, hashValue, key, key, handler))
      FUN_140d185e0(this);
  }
  unsigned int flags, capacity;
  Availability availability;
  SetEntry *sentinel;
  void *allocator;
  SetEntry *entries;
  __forceinline SetEntry *FreeSlot(SetEntry *table, unsigned mask) {
    SetEntry *slot = 0;
    unsigned int free = availability.freeCount;
    if (!free)
      return 0;
    do {
      const unsigned previous = --availability.freeIndex;
      availability.freeIndex = previous & mask;
      SetEntry *candidate = table + availability.freeIndex;
      if (!candidate->next)
        slot = candidate;
    } while (!slot);
    availability.freeCount = free - 1;
    return slot;
  }
  // Q14: The two map walks use different widths for the initial bucket mask.
  template<class Index>
  __forceinline bool SetAt(SetEntry *table, unsigned int hashValue, MagicItem *const &key) {
    if (!table)
      return false;
    const Index &mask = capacity - 1;
    SetEntry *entry = table + (hashValue & mask);
    if (!entry->next) {
      new (entry) SetEntry(key, sentinel);
      --availability.freeCount;
      return true;
    }
    SetEntry *item = entry;
    do {
      if (item->key == key)
        return true;
      item = item->next;
    } while (item != sentinel);
    SetEntry *slot = FreeSlot(table, capacity - 1);
    if (!slot) return false;
    const unsigned &home = Hash(entry->key);
    unsigned homeMask = capacity - 1;
    const size_t &index = home & homeMask;
    SetEntry *homeEntry = table + index;
    if (entry == homeEntry) {
      new (slot) SetEntry(key, entry->next);
      entry->next = slot;
    } else {
      while (homeEntry->next != entry)
        homeEntry = homeEntry->next;
      memcpy_s(slot, sizeof(SetEntry), entry, sizeof(SetEntry));
      homeEntry->next = slot;
      new (entry) SetEntry(key, sentinel);
    }
    return true;
  }
  template<class Index>
  __forceinline void Insert(MagicItem *const &key) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, (unsigned __int64)key, 0);
    unsigned hashValue = crc;
    while (!SetAt<Index>(entries, hashValue, key))
      FUN_140d185e0(this);
  }
};
struct MagicItemSet {
  void *policy;
  SetKernel kernel;
};

struct CreatedMagicItemData {
  MagicItem *pCreatedItem;
  unsigned uiCount;
};
struct MapEntry {
  unsigned int key;
  CreatedMagicItemData value;
  MapEntry *next;
};
struct MapKernel {
  unsigned int flags, capacity;
  unsigned __int64 availability;  // Free count and search index clear together.
  void *sentinel;
  void *allocator;
  MapEntry *entries;
  struct Iterator {
    bool IsEmpty() const { return entry < last && !entry->next; }
    MapEntry *entry, *last;
    __forceinline void Next() {
      do {
        ++entry;
      } while (IsEmpty());
    }
  };
  __forceinline Iterator Begin() {
    Iterator it = {0, 0};
    if (entries) {
      it.entry = entries;
      it.last = entries + capacity;
      while (it.IsEmpty())
        ++it.entry;
    }
    return it;
  }
  __forceinline MapEntry *End() { return entries ? entries + capacity : 0; }
};
// The map visitor passes the key and mapped record to this shared no-op.
extern void FUN_140d183f0(const unsigned int &key, const CreatedMagicItemData &value);

struct CreatedMapTable {
  void *policy;
  MapKernel kernel;
};

struct MagicArray : BSTArrayHeapAllocator, BSTArrayBase {
  __forceinline void Clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};

class BGSCreatedObjectManager : public BSTSingletonSDM<BGSCreatedObjectManager, BSTSingletonSDMOpStaticBuffer> {
public:
  MagicArray WeaponEnchantmentsA;
  MagicArray ArmorEnchantmentsA;
  CreatedMapTable Potions;
  CreatedMapTable Poisons;
  MagicItemSet QueuedDeleteMagicItems;
  BSSpinLock DataLock;

protected:
  void LoadEnchantment(BGSLoadGameBuffer *apLoadGameBuffer, bool abWeapon);
  void LoadPotion(BGSLoadGameBuffer *apLoadGameBuffer, bool abPoison);
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
};

// src: PC_PDB_2019 0x140d14030
void BGSCreatedObjectManager::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  unsigned int weaponCount = WeaponEnchantmentsA.size;
  for (unsigned int i = 0; i < weaponCount; ++i) {
    CreatedMagicItemData *data = (CreatedMagicItemData *)WeaponEnchantmentsA.data + i;
    QueuedDeleteMagicItems.kernel.Add(data->pCreatedItem);
  }
  WeaponEnchantmentsA.Clear();
  unsigned int armorCount = ArmorEnchantmentsA.size;
  for (unsigned int i = 0; i < armorCount; ++i) {
    CreatedMagicItemData *data = (CreatedMagicItemData *)ArmorEnchantmentsA.data + i;
    QueuedDeleteMagicItems.kernel.Add(data->pCreatedItem);
  }
  ArmorEnchantmentsA.Clear();
  {
    for (MapKernel::Iterator it = Potions.kernel.Begin(); it.entry != Potions.kernel.End(); it.Next()) {
      CreatedMagicItemData createdData = {0, 0};
      if (it.entry)
        createdData = it.entry->value;
      QueuedDeleteMagicItems.kernel.Insert<unsigned>(createdData.pCreatedItem);
    }
    MapEntry *entry = Potions.kernel.entries;
    if (entry) {
      for (unsigned int remaining = Potions.kernel.capacity; remaining--; ++entry) {
        if (entry->next) {
          FUN_140d183f0(entry->key, entry->value);
          entry->next = 0;
        }
      }
      MapEntry *table = Potions.kernel.entries;
      MemoryManager::Instance().Deallocate(table, false);
      Potions.kernel.entries = 0;
    }
    Potions.kernel.capacity = 0;
    Potions.kernel.availability = 0;
  }

  {
    for (MapKernel::Iterator it = Poisons.kernel.Begin(); it.entry != Poisons.kernel.End(); it.Next()) {
      CreatedMagicItemData createdData = {0, 0};
      if (it.entry)
        createdData = it.entry->value;
      QueuedDeleteMagicItems.kernel.Insert<size_t>(createdData.pCreatedItem);
    }
    MapEntry *entry = Poisons.kernel.entries;
    if (entry) {
      for (unsigned int remaining = Poisons.kernel.capacity; remaining--; ++entry) {
        if (entry->next) {
          FUN_140d183f0(entry->key, entry->value);
          entry->next = 0;
        }
      }
      MapEntry *table = Poisons.kernel.entries;
      MemoryManager::Instance().Deallocate(table, false);
      Poisons.kernel.entries = 0;
    }
    Poisons.kernel.capacity = 0;
    Poisons.kernel.availability = 0;
  }
  for (unsigned i = 0, count = apLoadGameBuffer->LoadVariableSizedValue(); i < count; ++i)
    LoadEnchantment(apLoadGameBuffer, true);
  for (unsigned i = 0, count = apLoadGameBuffer->LoadVariableSizedValue(); i < count; ++i)
    LoadEnchantment(apLoadGameBuffer, false);
  for (unsigned i = 0, count = apLoadGameBuffer->LoadVariableSizedValue(); i < count; ++i)
    LoadPotion(apLoadGameBuffer, false);
  for (unsigned i = 0, count = apLoadGameBuffer->LoadVariableSizedValue(); i < count; ++i)
    LoadPotion(apLoadGameBuffer, true);
}
}   // namespace f4m_140d14030

// @f4 0x140d14740
namespace f4m_140d14740 {
void FUN_140d16c00(uint64_t*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140d14740(char* arg0)
{
    uint64_t out1;
    FUN_140d16c00(&out1, (arg0 + 0x98));
}
}   // namespace f4m_140d14740

// @f4 0x140d14760
namespace f4m_140d14760 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_140d14760 {
    uint8_t unk00[8];
    uint8_t sub8[0xc0];
    BSSpinLock lock;
};

extern "C" {
void FUN_140d15a60();
void* FUN_140d16310(void* sub8, void* arg, void (*cb)(), uint8_t flag);
}

void* FUN_140d14760(Obj_140d14760* self, void* arg) {
    LockGuard guard(&self->lock);
    return FUN_140d16310(self->sub8, arg, FUN_140d15a60, 1);
}
}   // namespace f4m_140d14760

// @f4 0x140d147f0
namespace f4m_140d147f0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_140d147f0 {
    uint8_t unk00[0x20];
    uint8_t sub20[0xa8];
    BSSpinLock lock;
};

extern "C" {
void FUN_140d15a60();
void* FUN_140d16310(void* sub20, void* arg, void (*cb)(), uint8_t flag);
}

void* FUN_140d147f0(Obj_140d147f0* self, void* arg) {
    LockGuard guard(&self->lock);
    return FUN_140d16310(self->sub20, arg, FUN_140d15a60, 0);
}
}   // namespace f4m_140d147f0

// @f4 0x140d14880
namespace f4m_140d14880 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_140d14880 {
    uint8_t unk00[0x38];
    uint8_t sub38[0x90];
    BSSpinLock lock;
};

extern "C" {
void FUN_140d15b00();
void FUN_140d15db0(void* arg1, void* sub38, void* arg2, void (*cb)(), bool flag);
}

void FUN_140d14880(Obj_140d14880* self, void* arg1, void* arg2) {
    LockGuard guard(&self->lock);
    FUN_140d15db0(arg1, self->sub38, arg2, FUN_140d15b00, false);
}
}   // namespace f4m_140d14880

// @f4 0x140d14910
namespace f4m_140d14910 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_140d14910 {
    uint8_t unk00[0x68];
    uint8_t sub68[0x60];
    BSSpinLock lock;
};

extern "C" {
void FUN_140d15b00();
void FUN_140d15db0(void* arg1, void* sub68, void* arg2, void (*cb)(), bool flag);
}

void FUN_140d14910(Obj_140d14910* self, void* arg1, void* arg2) {
    LockGuard guard(&self->lock);
    FUN_140d15db0(arg1, self->sub68, arg2, FUN_140d15b00, true);
}
}   // namespace f4m_140d14910

// @f4 0x140d149a0
namespace f4m_140d149a0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_140d149a0
{
    explicit BSAutoLock_140d149a0(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_140d149a0() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Entry_140d149a0
{
    void* a;
    void* b;
};

struct EntryArray_140d149a0
{
    Entry_140d149a0* data;      // 0x0
    uint32_t capacity;          // 0x8
    uint32_t pad0c;
    uint32_t size;              // 0x10
};

bool FUN_140d15970(Entry_140d149a0* entry, void* key) throw();
void FUN_140d15ce0(EntryArray_140d149a0* array, uint32_t index) throw();

struct Owner_140d149a0
{
    char pad00[8];
    EntryArray_140d149a0 first;     // 0x08
    EntryArray_140d149a0 second;    // 0x20
    char pad38[0xc8 - 0x38];
    BSSpinLock lock;                // 0xc8

    void FUN_140d149a0(void* key, bool useFirst);
};

void Owner_140d149a0::FUN_140d149a0(void* key, bool useFirst)
{
    if (!key)
        return;
    BSAutoLock_140d149a0 guard(&lock);
    EntryArray_140d149a0* array = useFirst ? &first : &second;
    uint32_t count = array->size;
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < count && found == 0xffffffff; ++i)
    {
        if (FUN_140d15970(&array->data[i], key))
            found = i;
    }
    FUN_140d15ce0(array, found);
}
}   // namespace f4m_140d149a0

// @f4 0x140d14ea0
namespace f4m_140d14ea0 {
// Thread-local tag applied while a localized string is interned.
extern "C" __declspec(thread) int DAT_146a8c9c0;

extern "C" void* FUN_14006b2a0();  // BGSDefaultObjectManager::QInstance  // src: PDB 1.10.155

struct EffectItem;

// BSTArray<EffectItem *, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct EffectItemArray : BSTArrayHeapAllocator, BSTArrayBase {};

extern "C" void FUN_140d14fa0(const EffectItemArray* arEffectDataA, void* arEnchantment);  // BGSCreatedObjectManager::SetEffectItemData  // src: PDB 1.10.155
extern "C" void FUN_1401b2e60(void* arString, const char* apText);                        // BGSLocalizedString::SetString  // src: PDB 1.10.155

// The default-object table of BGSDefaultObjectManager.  // src: PDB 1.10.155
struct BGSDefaultObjectManager {
    uint8_t pad00[0x20];        // TESForm
    void* pObjectArray[394];    // 0x20
};

// An effect's effect setting.  // src: PDB 1.10.155
struct EffectSetting {
    uint8_t pad00[0x20];
    void* fullNameVftable;          // 0x20  TESFullName
};

// An enchantment's effect entry.  // src: PDB 1.10.155
struct EffectItem {
    uint8_t pad00[0x10];
    EffectSetting* pEffectSetting;  // 0x10
};

// The enchantment being initialized; only the fields used here.  // src: PDB 1.10.155
struct EnchantmentItem {
    void* vftable;                  // 0x00
    uint8_t pad08[0x60];
    void* fullNameVftable;          // 0x68  TESFullName
    uint8_t strFullName[0x28];      // 0x70  BGSLocalizedString
    EffectItemArray listOfEffects;  // 0x98
    int iHostileCount;              // 0xb0
};

typedef void (*CopyFormFn)(void* self, void* apForm);
typedef void (*SetCastingFn)(void* self, int aeValue);
typedef unsigned int (*GetNameLengthFn)(void* self);
typedef const char* (*GetNameFn)(void* self);

// BGSCreatedObjectManager::InitEnchantment  // src: PDB 1.10.155
void FUN_140d14ea0(EnchantmentItem* arEnchantment, const EffectItemArray* arEffectDataA, bool abWeapon)
{
    void* pDefaultObjects = FUN_14006b2a0();
    void* pCastingForm = ((BGSDefaultObjectManager*)pDefaultObjects)->pObjectArray[240 + (abWeapon ? -1 : 0)];

    void** vtable = *(void***)arEnchantment;
    if (pCastingForm != nullptr) {
        ((CopyFormFn)vtable[54])(arEnchantment, pCastingForm);
    } else {
        int weapon = abWeapon != 0;
        ((SetCastingFn)vtable[104])(arEnchantment, weapon);
        ((SetCastingFn)(*(void***)arEnchantment)[106])(arEnchantment, weapon);
    }

    if (arEffectDataA->size != 0) {
        FUN_140d14fa0(arEffectDataA, arEnchantment);
    }

    void** fullNameVtable = *(void***)&arEnchantment->fullNameVftable;
    unsigned int nameLength = ((GetNameLengthFn)fullNameVtable[7])(&arEnchantment->fullNameVftable);
    if (nameLength != 0) {
        return;
    }
    if (arEnchantment->listOfEffects.size <= nameLength) {
        return;
    }

    EffectItem* pFirstEffect = *(EffectItem**)arEnchantment->listOfEffects.data;
    if (pFirstEffect == nullptr) {
        return;
    }

    EffectSetting* pEffectSetting = pFirstEffect->pEffectSetting;
    void** effectNameVtable = *(void***)&pEffectSetting->fullNameVftable;
    const char* pName = ((GetNameFn)effectNameVtable[8])(&pEffectSetting->fullNameVftable);

    int savedTag = DAT_146a8c9c0;
    DAT_146a8c9c0 = 98;
    FUN_1401b2e60(arEnchantment->strFullName, pName);
    DAT_146a8c9c0 = savedTag;
}
}   // namespace f4m_140d14ea0

// @f4 0x140d14fa0
namespace f4m_140d14fa0 {
struct Element_140d14fa0
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
};

struct Source_140d14fa0
{
    Element_140d14fa0* elements; 
    uint64_t unk08;              
    uint32_t count;              
};

struct Destination_140d14fa0
{
    uint8_t unk00[0x98]; 
    void** items;        
    uint64_t unkA0;      
    uint32_t count;      
};

extern "C" {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
}

extern "C" {
void FUN_141b0f450(void* allocator, void* state);
void FUN_14006cea0(void* item, Element_140d14fa0* element);
void* FUN_14006cc70(void* storage, Element_140d14fa0* element);
void FUN_14006d420(void* item, int flags);
void FUN_140078680(Destination_140d14fa0* destination, void* item);
void FUN_140078740(Destination_140d14fa0* destination, void* item);
}

void FUN_140d14fa0(Source_140d14fa0* source, Destination_140d14fa0* destination)
{
    uint32_t index = 0;

    for (; index < source->count; ++index)
    {
        if (index < destination->count)
        {
            void* existing = destination->items[index];
            if (existing != 0)
            {
                FUN_14006cea0(existing, &source->elements[index]);
                continue;
            }
        }

        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        void* storage = DAT_1438cc980.Allocate(0x28, 0, false);
        void* item;
        if (storage != 0)
        {
            Element_140d14fa0* base = source->elements;
            item = FUN_14006cc70(storage, &base[index]);
        }
        else
        {
            item = 0;
        }

        FUN_14006d420(item, 0);
        FUN_140078680(destination, item);
    }

    for (; index < destination->count; ++index)
        FUN_140078740(destination, destination->items[index]);
}
}   // namespace f4m_140d14fa0
