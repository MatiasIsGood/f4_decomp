// src/f4staging/f4blk_1412f0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1412f5070
namespace f4m_1412f5070 {
struct ScatterTableEntry1412f5070
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry1412f5070* next;
};

extern void FUN_1412ff160(ScatterTableEntry1412f5070* entry);   // entry destructor

struct ScatterTable1412f5070
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1412f5070* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_1412f5070(ScatterTable1412f5070* table, ScatterTableEntry1412f5070* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1412f5070* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1412f5070* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1412f5070* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        FUN_1412ff160(entry);
                    } else {
                        FUN_1412ff160(entry);
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1412f5070

// @f4 0x1412f5160
namespace f4m_1412f5160 {
struct ScatterTableEntry1412f5160
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry1412f5160* next;
};

extern void FUN_1412ff1d0(ScatterTableEntry1412f5160* entry);   // entry destructor

struct ScatterTable1412f5160
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1412f5160* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_1412f5160(ScatterTable1412f5160* table, ScatterTableEntry1412f5160* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1412f5160* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1412f5160* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1412f5160* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        FUN_1412ff1d0(entry);
                    } else {
                        FUN_1412ff1d0(entry);
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1412f5160

// @f4 0x1412f5250
namespace f4m_1412f5250 {
struct ScatterTableEntry1412f5250
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry1412f5250* next;
};

extern void FUN_1412ff240(ScatterTableEntry1412f5250* entry);   // entry destructor

struct ScatterTable1412f5250
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1412f5250* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_1412f5250(ScatterTable1412f5250* table, ScatterTableEntry1412f5250* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1412f5250* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1412f5250* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1412f5250* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        FUN_1412ff240(entry);
                    } else {
                        FUN_1412ff240(entry);
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1412f5250

// @f4 0x1412f5340
namespace f4m_1412f5340 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, uint64_t key, unsigned int seed); // src: PC_PDB_2019 0x141b10830
}

struct HitFilterEntry;
struct HitFilterValue;

struct HitFilterTable
{
    uint32_t growthSize;
    uint32_t capacity;
    uint32_t freeCount;
};

struct HitFilterFunctor
{
    uint64_t targetHandle;
};

void FUN_1412f5f50(HitFilterTable* table, const HitFilterFunctor& functor);
void FUN_1413033b0(HitFilterEntry* entry, HitFilterValue* value);
void FUN_1412f9b80(HitFilterTable* table, void (*destroy)(HitFilterEntry*, HitFilterValue*), bool freeStorage);

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 0x1412ffea0
        class HitRegistrationList
        {
        public:
            long refCount;
            uint32_t flags;
            void* context;
            HitFilterTable filters;

            void Release()
            {
                if (_InterlockedDecrement(&refCount) == 0)
                {
                    FUN_1412f9b80(&filters, FUN_1413033b0, true);
                    MemoryManager::Instance().Deallocate(this, false);
                }
            }
        };
    }
}

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& other);

    T* pObject;

    void Release()
    {
        T* old = pObject;
        if (old)
        {
            old->Release();
        }
    }
};

typedef BSTSmartPointer<GameScript::Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount>
    HitRegistrationListPtr;

struct HitRegistrationEntry
{
    uint64_t key;
    HitRegistrationListPtr value;
    HitRegistrationEntry* next;
};

struct HitRegistrationFunctor
{
    uint64_t targetHandle;

    uint32_t operator()(const uint64_t& key, const HitRegistrationListPtr& value, bool& shouldDelete) const
    {
        uint64_t target = targetHandle;
        shouldDelete = (key == target);
        if (!shouldDelete)
        {
            GameScript::Internal::HitRegistrationList* list = value.pObject;
            if (list)
            {
                HitFilterFunctor filter = { target };
                FUN_1412f5f50(&list->filters, filter);
                HitFilterTable& filters = value.pObject->filters;
                shouldDelete = (filters.capacity - filters.freeCount == 0);
            }
        }
        return 1;
    }
};

// src: PC_PDB_2019 0x1412f5340
struct HitRegistrationTable
{
    uint32_t growthSize;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    HitRegistrationEntry* sentinel;
    uint8_t minCapacity;
    HitRegistrationEntry* pTable;

    struct Iterator
    {
        HitRegistrationEntry* current;
        HitRegistrationEntry* end;

        Iterator() : current(0), end(0) {}

        void SkipEmpty()
        {
            bool occupied = false;
            while (!occupied && current < end)
            {
                if (current->next)
                    occupied = true;
                else
                    ++current;
            }
        }
    };

    Iterator Begin()
    {
        Iterator it;
        if (pTable)
        {
            it.current = pTable;
            it.end = pTable + capacity;
            it.SkipEmpty();
        }
        return it;
    }

    HitRegistrationEntry* EndPtr() const
    {
        return pTable ? pTable + capacity : 0;
    }

    void ConditionalRemoveImpl(const HitRegistrationFunctor& aFunctor);
};

// src: PC_PDB_2019 0x1412f5340
void HitRegistrationTable::ConditionalRemoveImpl(const HitRegistrationFunctor& aFunctor)
{
    Iterator initial = Begin();
    Iterator curr;
    curr.current = initial.current;
    HitRegistrationEntry* tableEnd = initial.end;
    HitRegistrationEntry* endPtr = EndPtr();
    uint32_t result = 1;

    while (curr.current != endPtr && result == 1)
    {
        HitRegistrationEntry* const& currentEntry = curr.current;
        bool bshouldDelete = false;
        result = aFunctor(currentEntry->key, currentEntry->value, bshouldDelete);
        if (bshouldDelete)
        {
            HitRegistrationEntry* entry = curr.current;
            HitRegistrationEntry* next = entry->next;
            if (next)
            {
                HitRegistrationEntry* toClear;
                if (next == sentinel)
                {
                    uint32_t hash;
                    BSCRC32::GenerateCRC(hash, entry->key, 0);
                    HitRegistrationEntry* bucket = pTable + (hash & (capacity - 1));
                    if (bucket != entry)
                    {
                        while (bucket->next != entry)
                        {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toClear = entry;
                    ++entry;
                }
                else
                {
                    *entry = *next;
                    if (next < entry)
                    {
                        ++entry;
                    }
                    toClear = next;
                }
                toClear->next = 0;
                toClear->value.Release();
                ++freeCount;
            }
            bool occupied = false;
            while (!occupied && entry < tableEnd)
            {
                if (entry->next)
                    occupied = true;
                else
                    ++entry;
            }
            curr.current = entry;
        }
        else
        {
            do
            {
                ++curr.current;
            } while (curr.current < tableEnd ? !curr.current->next : false);
        }
    }
}
}   // namespace f4m_1412f5340

// @f4 0x1412f5530
namespace f4m_1412f5530 {
namespace GameScript {
namespace Internal {
struct MagicEffectApplyRegistrationList;
}
} // namespace GameScript
using GameScript::Internal::MagicEffectApplyRegistrationList;
struct Entry {
  unsigned __int64 key;
  MagicEffectApplyRegistrationList *value;
  Entry *next;
};
struct MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned);
extern bool FUN_1412f4f70(void *, Entry *, unsigned, const unsigned __int64 *,
                          void *);
extern void *FUN_141300020(void *, void *);
extern void FUN_1412f9d00(void *, void (*)(void *, void *), bool);
extern void FUN_1413033c0(void *, void *);
extern void FUN_141b0f450(char *, unsigned *);
extern void FUN_141b0f2e0(char *, void *, bool);
struct InnerTable {
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  bool Remove(const unsigned __int64 &k) {
    unsigned hash;
    FUN_141b10830(hash, k, 0);
    char always;
    return FUN_1412f4f70(this, pTable, hash, &k, &always);
  }
  unsigned size() const { return capacity - freeCount; }
  bool empty() const { return size() == 0; }
};
namespace GameScript {
namespace Internal {
struct MagicEffectApplyRegistrationList {
  long references;
  long pad[3];
  InnerTable table;
};
} // namespace Internal
} // namespace GameScript
struct RemoveKey {
  const unsigned __int64 &key;
  bool operator()(const unsigned __int64 &, MagicEffectApplyRegistrationList *const &value) const {
    if (!value)
      return true;
    value->table.Remove(key);
    return value->table.empty();
  }
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
struct Table {
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
};
void FUN_1412f5530(Table *table, const RemoveKey &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (table->pTable) {
    bound = table->pTable + table->capacity;
    first = Seek(table->pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = table->pTable ? table->pTable + table->capacity : 0;
  while (curr != end) {
    if (aFunctor(curr->key, curr->value)) {
      Entry *following = curr;
      if (curr) {
        Entry *next = curr->next;
        if (next) {
          Entry *removed;
          if (next == table->sentinel) {
            unsigned hash;
            FUN_141b10830(hash, curr->key, 0);
            Entry *chain = table->pTable + (hash & (table->capacity - 1));
            if (chain != curr) {
              while (chain->next != curr)
                chain = chain->next;
              chain->next = table->sentinel;
            }
            removed = curr;
          } else {
            curr->key = next->key;
            FUN_141300020(&curr->value, &next->value);
            curr->next = next->next;
            removed = next;
            if (next >= curr)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->next = 0;
          MagicEffectApplyRegistrationList *old = removed->value;
          if (old) {
            if (!_InterlockedDecrement(&old->references)) {
              FUN_1412f9d00(&old->table, FUN_1413033c0, true);
              if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
              FUN_141b0f2e0(DAT_1438cc980, old, false);
            }
          }
          ++table->freeCount;
        }
        following = Seek(following, limit);
      }
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace f4m_1412f5530

// @f4 0x1412f5760
namespace f4m_1412f5760 {
namespace GameScript {
namespace Internal {
struct RadiationDamageRegistrationList;
}
} // namespace GameScript
using GameScript::Internal::RadiationDamageRegistrationList;
struct Entry {
  unsigned __int64 key;
  RadiationDamageRegistrationList *value;
  Entry *next;
};
struct MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned);
extern bool FUN_1412f4d80(void *, Entry *, unsigned, const unsigned __int64 *,
                          void *);
extern void *FUN_141300120(void *, void *);
extern void FUN_1412f9a60(void *, void (*)(void *, void *), bool);
extern void FUN_1413033a0(void *, void *);
extern void FUN_141b0f450(char *, unsigned *);
extern void FUN_141b0f2e0(char *, void *, bool);
struct InnerTable {
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  bool Remove(const unsigned __int64 &k) {
    unsigned hash;
    FUN_141b10830(hash, k, 0);
    char always;
    return FUN_1412f4d80(this, pTable, hash, &k, &always);
  }
  unsigned size() const { return capacity - freeCount; }
  bool empty() const { return size() == 0; }
};
namespace GameScript {
namespace Internal {
struct RadiationDamageRegistrationList {
  long references;
  long pad[3];
  InnerTable table;
};
} // namespace Internal
} // namespace GameScript
struct RemoveKey {
  const unsigned __int64 &key;
  bool operator()(const unsigned __int64 &, RadiationDamageRegistrationList *const &value) const {
    if (!value)
      return true;
    value->table.Remove(key);
    return value->table.empty();
  }
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
struct Table {
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
};
void FUN_1412f5760(Table *table, const RemoveKey &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (table->pTable) {
    bound = table->pTable + table->capacity;
    first = Seek(table->pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = table->pTable ? table->pTable + table->capacity : 0;
  while (curr != end) {
    if (aFunctor(curr->key, curr->value)) {
      Entry *following = curr;
      if (curr) {
        Entry *next = curr->next;
        if (next) {
          Entry *removed;
          if (next == table->sentinel) {
            unsigned hash;
            FUN_141b10830(hash, curr->key, 0);
            Entry *chain = table->pTable + (hash & (table->capacity - 1));
            if (chain != curr) {
              while (chain->next != curr)
                chain = chain->next;
              chain->next = table->sentinel;
            }
            removed = curr;
          } else {
            curr->key = next->key;
            FUN_141300120(&curr->value, &next->value);
            curr->next = next->next;
            removed = next;
            if (next >= curr)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->next = 0;
          RadiationDamageRegistrationList *old = removed->value;
          if (old) {
            if (!_InterlockedDecrement(&old->references)) {
              FUN_1412f9a60(&old->table, FUN_1413033a0, true);
              if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
              FUN_141b0f2e0(DAT_1438cc980, old, false);
            }
          }
          ++table->freeCount;
        }
        following = Seek(following, limit);
      }
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace f4m_1412f5760

// @f4 0x1412f5990
namespace f4m_1412f5990 {
namespace BSScript {
class Object;
}
namespace GameScript {
struct MagicEffectApplyFilterSet {
  long references;
};
} // namespace GameScript
using GameScript::MagicEffectApplyFilterSet;
struct MagicEffectApplyFilterVisitor;
template <class T> struct FilterEntry {
  BSScript::Object *key;
  T *value;
  FilterEntry *next;
};
typedef FilterEntry<MagicEffectApplyFilterSet> Entry;
extern unsigned FUN_1412ef700(const MagicEffectApplyFilterVisitor *,
                              BSScript::Object *const &,
                              MagicEffectApplyFilterSet *const &, bool &);
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned);
extern void *FUN_1412d07d0(BSScript::Object **, BSScript::Object *const *);
extern void *FUN_1413014b0(MagicEffectApplyFilterSet *, unsigned);
extern void FUN_1412fef30(Entry *);
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
class MagicEffectFilterTable {
public:
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
};
void FUN_1412f5990(MagicEffectFilterTable *table,
                   const MagicEffectApplyFilterVisitor &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (table->pTable) {
    bound = table->pTable + table->capacity;
    first = Seek(table->pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = table->pTable ? table->pTable + table->capacity : 0;
  unsigned result = 1;
  while (curr != end && result == 1) {
    bool bshouldDelete = false;
    result = FUN_1412ef700(&aFunctor, curr->key, curr->value, bshouldDelete);
    if (bshouldDelete) {
      Entry *following = curr;
      if (curr) {
        Entry *next = curr->next;
        if (next) {
          Entry *removed;
          if (next == table->sentinel) {
            unsigned hash;
            FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(curr->key),
                          0);
            Entry *chain = table->pTable + (hash & (table->capacity - 1));
            if (chain != curr) {
              while (chain->next != curr)
                chain = chain->next;
              chain->next = table->sentinel;
            }
            removed = curr;
          } else {
            FUN_1412d07d0(&curr->key, &next->key);
            MagicEffectApplyFilterSet *replacement = next->value;
            MagicEffectApplyFilterSet *old = curr->value;
            if (replacement != old) {
              if (replacement)
                _InterlockedIncrement(&replacement->references);
              curr->value = replacement;
              if (old && !_InterlockedDecrement(&old->references))
                FUN_1413014b0(old, 1);
            }
            curr->next = next->next;
            removed = next;
            if (next >= curr)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->next = 0;
          FUN_1412fef30(removed);
          ++table->freeCount;
        }
        following = Seek(following, limit);
      }
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace f4m_1412f5990

// @f4 0x1412f5ba0
namespace f4m_1412f5ba0 {
namespace BSScript {
class Object;
}
namespace GameScript {
struct MagicEffectApplyFilterSet {
  long references;
  char pad[0x14];
  unsigned size;
};
} // namespace GameScript
using GameScript::MagicEffectApplyFilterSet;
template <class T> struct FilterEntry {
  BSScript::Object *key;
  T *value;
  FilterEntry *next;
};
typedef FilterEntry<MagicEffectApplyFilterSet> Entry;
extern void FUN_1412ee0c0(MagicEffectApplyFilterSet *, unsigned __int64);
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned);
extern void *FUN_1412d07d0(BSScript::Object **, BSScript::Object *const *);
extern void *FUN_1413014b0(MagicEffectApplyFilterSet *, unsigned);
extern void FUN_1412fef30(Entry *);
struct ForceReleaseFilter {
  unsigned __int64 aObject;
  bool operator()(BSScript::Object *const &, MagicEffectApplyFilterSet *const &aspFilterSet) const {
    if (aspFilterSet) {
      FUN_1412ee0c0(aspFilterSet, aObject);
      return aspFilterSet->size == 0;
    }
    return false;
  }
};
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
class MagicEffectFilterTable {
public:
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
};
// src: PC_PDB_2019 0x1412f5ba0
void FUN_1412f5ba0(MagicEffectFilterTable *table,
                   const ForceReleaseFilter &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (table->pTable) {
    bound = table->pTable + table->capacity;
    first = Seek(table->pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = table->pTable ? table->pTable + table->capacity : 0;
  while (curr != end) {
    if (aFunctor(curr->key, curr->value)) {
      Entry *following = curr;
      if (curr) {
        Entry *next = curr->next;
        if (next) {
          Entry *removed;
          if (next == table->sentinel) {
            unsigned hash;
            FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(curr->key),
                          0);
            Entry *chain = table->pTable + (hash & (table->capacity - 1));
            if (chain != curr) {
              while (chain->next != curr)
                chain = chain->next;
              chain->next = table->sentinel;
            }
            removed = curr;
          } else {
            FUN_1412d07d0(&curr->key, &next->key);
            MagicEffectApplyFilterSet *replacement = next->value;
            MagicEffectApplyFilterSet *old = curr->value;
            if (replacement != old) {
              if (replacement)
                _InterlockedIncrement(&replacement->references);
              curr->value = replacement;
              if (old && !_InterlockedDecrement(&old->references))
                FUN_1413014b0(old, 1);
            }
            curr->next = next->next;
            removed = next;
            if (next >= curr)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->next = 0;
          FUN_1412fef30(removed);
          ++table->freeCount;
        }
        following = Seek(following, limit);
      }
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace f4m_1412f5ba0

// @f4 0x1412f5da0
namespace f4m_1412f5da0 {
struct BSTSmartPointerIntrusiveRefCount;
struct BSTScatterTableDefaultKVStorage;
template <class T, class Policy> class BSTSmartPointer;
namespace GameScript {
namespace Internal {
class RadiationDamageRegistrationList;
}
} // namespace GameScript
using GameScript::Internal::RadiationDamageRegistrationList;
template <> class BSTSmartPointer<RadiationDamageRegistrationList, BSTSmartPointerIntrusiveRefCount> {
public:
  const BSTSmartPointer &operator=(const BSTSmartPointer &aRhs);
  RadiationDamageRegistrationList *pPtr;
};
typedef BSTSmartPointer<RadiationDamageRegistrationList, BSTSmartPointerIntrusiveRefCount> ListPtr;
struct Entry {
  unsigned __int64 key;
  ListPtr value;
  Entry *next;
};
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned);
extern void FUN_1412f9a60(void *, void (*)(void *, void *), bool);
extern void FUN_1413033a0(void *, void *);
namespace GameScript {
namespace Internal {
class RadiationDamageRegistrationList {
public:
  long references;
  long pad[3];
  char table[0x30];
};
} // namespace Internal
} // namespace GameScript
struct RemoveKey {
  unsigned __int64 key;
  bool operator()(const unsigned __int64 &akKey, const ListPtr &) const { return akKey == key; }
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
struct ScatterTable {
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
};
// src: PC_PDB_2019 0x1412f5da0
void FUN_1412f5da0(ScatterTable *self, const RemoveKey &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (self->pTable) {
    bound = self->pTable + self->capacity;
    first = Seek(self->pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = self->pTable ? self->pTable + self->capacity : 0;
  while (curr != end) {
    if (aFunctor(curr->key, curr->value)) {
      Entry *following = curr;
      if (curr) {
        Entry *next = curr->next;
        if (next) {
          Entry *removed;
          if (next == self->sentinel) {
            unsigned hash;
            FUN_141b10830(hash, curr->key, 0);
            Entry *chain = self->pTable + (hash & (self->capacity - 1));
            if (chain != curr) {
              while (chain->next != curr)
                chain = chain->next;
              chain->next = self->sentinel;
            }
            removed = curr;
          } else {
            curr->key = next->key;
            curr->value = next->value;
            curr->next = next->next;
            removed = next;
            if (next >= curr)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->next = 0;
          RadiationDamageRegistrationList *old = removed->value.pPtr;
          if (old) {
            if (!_InterlockedDecrement(&old->references)) {
              FUN_1412f9a60(old->table, FUN_1413033a0, true);
              MemoryManager::Instance().Deallocate(old, false);
            }
          }
          ++self->freeCount;
        }
        following = Seek(following, limit);
      }
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace f4m_1412f5da0
