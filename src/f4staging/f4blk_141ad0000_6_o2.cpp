// src/f4staging/f4blk_141ad0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include "NiRefObject.h"
#include "BSTArray.h"

// @f4 0x141ad60a0
namespace f4m_141ad60a0 {
struct ScatterTableEntry141ad60a0
{
    uint32_t key;
    uint64_t value[2];
    ScatterTableEntry141ad60a0* next;
};

struct ScatterTable141ad60a0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141ad60a0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove_141ad60a0(ScatterTable141ad60a0* table, ScatterTableEntry141ad60a0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141ad60a0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141ad60a0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry141ad60a0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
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
}   // namespace f4m_141ad60a0

// @f4 0x141ad6160
namespace f4m_141ad6160 {
extern "C" {
    void FUN_141ae1100(void* p, int flag);
}

struct Entry_141ad6160 {
    uint32_t key;
    uint32_t pad04;
    void* val;
    Entry_141ad6160* next;
};

struct Table_141ad6160 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    Entry_141ad6160* sentinel;
    bool ConditionalRemoveAt(Entry_141ad6160* entries, uint32_t hash, const uint32_t& key, void* matchFn);
};

// Removes the first entry matching key from the bucket list and releases its ref-counted value.
// src: PC_PDB_2019 0x141ad6160
bool Table_141ad6160::ConditionalRemoveAt(Entry_141ad6160* entries, uint32_t hash, const uint32_t& key, void* matchFn) {
    (void)matchFn;
    bool removed = false;
    if (entries) {
        uint32_t mask = capacity - 1;
        Entry_141ad6160* cur = &entries[hash & mask];
        if (cur->next) {
            uint32_t k = key;
            Entry_141ad6160* prev = 0;
            do {
                if (cur->key == k) {
                    removed = true;
                    Entry_141ad6160* next = cur->next;
                    Entry_141ad6160* sentinel_val = sentinel;
                    if (next == sentinel_val) {
                        if (prev) {
                            prev->next = sentinel_val;
                        }
                        cur->next = 0;
                        void* val = cur->val;
                        if (val) {
                            long* ref = reinterpret_cast<long*>(val);
                            if (_InterlockedDecrement(ref) == 0) {
                                FUN_141ae1100(val, 1);
                            }
                        }
                    } else {
                        cur->next = 0;
                        void* val = cur->val;
                        if (val) {
                            long* ref = reinterpret_cast<long*>(val);
                            if (_InterlockedDecrement(ref) == 0) {
                                FUN_141ae1100(val, 1);
                            }
                        }
                        memcpy_s(cur, sizeof(Entry_141ad6160), next, sizeof(Entry_141ad6160));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141ad6160

// @f4 0x141ad6280
namespace f4m_141ad6280 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_141ad6280(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141ad6280

// @f4 0x141ad6350
namespace f4m_141ad6350 {
struct ScatterTableEntry141ad6350
{
    uint64_t key;
    uint64_t value[2];
    ScatterTableEntry141ad6350* next;
};

struct ScatterTable141ad6350
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141ad6350* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove_141ad6350(ScatterTable141ad6350* table, ScatterTableEntry141ad6350* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141ad6350* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141ad6350* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry141ad6350* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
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
}   // namespace f4m_141ad6350

// @f4 0x141ad6410
namespace f4m_141ad6410 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned int key, unsigned int seed);
}

struct CategoryFadeDesc
{
    long refCount;
};

struct CategoryFadePtr
{
    CategoryFadeDesc* ptr;

    explicit CategoryFadePtr(CategoryFadeDesc* p) : ptr(p)
    {
        if (ptr)
        {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    CategoryFadePtr(const CategoryFadePtr& other) : ptr(other.ptr)
    {
        if (ptr)
        {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    void Release()
    {
        CategoryFadeDesc* old = ptr;
        if (old)
        {
            if (_InterlockedDecrement(&old->refCount) == 0)
            {
                MemoryManager::Instance().Deallocate(old, false);
            }
        }
    }
};

struct FadeTableEntry
{
    uint32_t key;
    CategoryFadePtr value;
    FadeTableEntry* next;

    FadeTableEntry& FUN_141adf2a0(const FadeTableEntry& other);
};

struct ConditionalRemoveFunctor
{
    uint32_t FUN_141ad43e0(uint32_t key, const CategoryFadePtr& value, bool& shouldDelete) const;
};

struct FadeScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    FadeTableEntry* sentinel;
    uint64_t pad18;
    FadeTableEntry* entries;

    struct Iterator
    {
        FadeTableEntry* current;
        FadeTableEntry* end;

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
        if (entries)
        {
            it.current = entries;
            it.end = entries + capacity;
            it.SkipEmpty();
        }
        return it;
    }

    FadeTableEntry* EndPtr() const
    {
        return entries ? entries + capacity : 0;
    }

    void FUN_141ad6410(const ConditionalRemoveFunctor& aFunctor);
};

// src: PC_PDB_2019 0x141ad6410 (the by-reference functor sibling of 0x141ad6bc0)
void FadeScatterTable::FUN_141ad6410(const ConditionalRemoveFunctor& aFunctor)
{
    Iterator initial = Begin();
    Iterator curr;
    curr.current = initial.current;
    FadeTableEntry* tableEnd = initial.end;
    FadeTableEntry* endPtr = EndPtr();
    uint32_t result = 1;

    while (curr.current != endPtr && result == 1)
    {
        FadeTableEntry* const& currentEntry = curr.current;
        uint32_t key = currentEntry->key;
        const CategoryFadePtr& value = currentEntry->value;
        bool bshouldDelete = false;
        result = aFunctor.FUN_141ad43e0(key, value, bshouldDelete);
        if (bshouldDelete)
        {
            FadeTableEntry* entry = curr.current;
            FadeTableEntry* next = entry->next;
            if (next)
            {
                FadeTableEntry* toClear;
                if (next == sentinel)
                {
                    uint32_t hash;
                    BSCRC32::GenerateCRC(hash, entry->key, 0);
                    FadeTableEntry* bucket = entries + (hash & (capacity - 1));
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
                    entry->FUN_141adf2a0(*next);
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
            FadeTableEntry* entry = curr.current;
            do
            {
                ++entry;
            } while (entry < tableEnd && !entry->next);
            curr.current = entry;
        }
    }
}
}   // namespace f4m_141ad6410

// @f4 0x141ad65d0
namespace f4m_141ad65d0 {
namespace BSCRC32 {
void GenerateCRC(uint32_t& outHash, uint32_t key, uint32_t seed);
}

struct NiPointer_141ad65d0 {
    NiRefObject* m_pObject;

    ~NiPointer_141ad65d0() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer_141ad65d0& operator=(const NiPointer_141ad65d0& rhs) {
        NiRefObject* pOld = m_pObject;
        NiRefObject* pNew = rhs.m_pObject;
        if (pOld != pNew) {
            if (pNew) {
                pNew->IncRefCount();
            }
            m_pObject = pNew;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
};

extern "C" {
uint32_t __fastcall FUN_141ad4950(void* visitor, uint32_t key, NiPointer_141ad65d0* val, bool* outErase);
}

struct ScatterEntry_141ad65d0 {
    uint32_t key;
    uint32_t pad04;
    NiPointer_141ad65d0 val;
    ScatterEntry_141ad65d0* next;
};

struct ScatterTable_141ad65d0 {
    struct iterator {
        ScatterEntry_141ad65d0* cur;
        ScatterEntry_141ad65d0* end;
    };

    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry_141ad65d0* sentinel;
    uint64_t pad18;
    ScatterEntry_141ad65d0* entries;

    void VisitAndPrune(void* visitor);
};

struct ScatterEraser_141ad65d0 {
    ScatterTable_141ad65d0::iterator* pIt;

    void EraseAndAdvance(ScatterTable_141ad65d0* tbl, ScatterEntry_141ad65d0* end) {
        ScatterEntry_141ad65d0* next = pIt->cur->next;
        ScatterEntry_141ad65d0* ret = pIt->cur;
        if (next) {
            if (next == tbl->sentinel) {
                uint32_t h;
                BSCRC32::GenerateCRC(h, pIt->cur->key, 0);
                ScatterEntry_141ad65d0* bucket = &tbl->entries[h & (tbl->capacity - 1)];
                if (bucket != pIt->cur) {
                    while (bucket->next != pIt->cur) {
                        bucket = bucket->next;
                    }
                    bucket->next = tbl->sentinel;
                }
                next = pIt->cur;
                ret = pIt->cur + 1;
            } else {
                pIt->cur->key = next->key;
                pIt->cur->val = next->val;
                pIt->cur->next = next->next;
                if (next < pIt->cur) {
                    ret = pIt->cur + 1;
                }
            }
            NiRefObject* pVal = next->val.m_pObject;
            next->next = 0;
            if (pVal) {
                pVal->DecRefCount();
            }
            ++tbl->freeCount;
        }
        ScatterEntry_141ad65d0* c = ret;
        bool go = true;
        while (go) {
            if (c >= end || c->next) {
                go = false;
            } else {
                ++c;
            }
        }
        pIt->cur = c;
    }
};

// src: reasoned (BSTScatterTable visit-and-prune loop over NiRefObject entries)
void ScatterTable_141ad65d0::VisitAndPrune(void* visitor) {
    ScatterEntry_141ad65d0* c = 0;
    ScatterEntry_141ad65d0* end = 0;
    if (entries) {
        c = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (c >= end || c->next) {
                go = false;
            } else {
                ++c;
            }
        }
    }
    iterator it;
    it.cur = c;
    ScatterEntry_141ad65d0* end2 = entries ? entries + capacity : 0;
    uint32_t st = 1;
    while (it.cur != end2) {
        if (st != 1) {
            break;
        }
        uint32_t k = it.cur->key;
        NiPointer_141ad65d0* pVal = &it.cur->val;
        bool doErase = false;
        st = FUN_141ad4950(visitor, k, pVal, &doErase);
        if (doErase) {
            ScatterEraser_141ad65d0 eraser = { &it };
            eraser.EraseAndAdvance(this, end);
        } else {
            ScatterEntry_141ad65d0* c2 = it.cur;
            do {
                ++c2;
            } while (c2 < end && !c2->next);
            it.cur = c2;
        }
    }
}
}   // namespace f4m_141ad65d0

// @f4 0x141ad67d0
namespace f4m_141ad67d0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned int key, unsigned int seed);
}

class MemoryManager
{
public:
    void Deallocate(void* ptr, bool aligned);

    static void Free(void* ptr)
    {
        if (DAT_1438cce00 != 2)
        {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(ptr, false);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

struct CategoryFadeDesc
{
    long refCount;
};

struct CategoryFadePtr
{
    CategoryFadeDesc* ptr;

    explicit CategoryFadePtr(CategoryFadeDesc* p) : ptr(p)
    {
        if (ptr)
        {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    CategoryFadePtr(const CategoryFadePtr& other) : ptr(other.ptr)
    {
        if (ptr)
        {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    void Release()
    {
        CategoryFadeDesc* old = ptr;
        if (old)
        {
            if (_InterlockedDecrement(&old->refCount) == 0)
            {
                MemoryManager::Free(old);
            }
        }
    }
};

struct FadeTableEntry
{
    uint32_t key;
    CategoryFadePtr value;
    FadeTableEntry* next;

    FadeTableEntry& FUN_141adf330(const FadeTableEntry& other);
};

struct ConditionalRemoveFunctor
{
    uint32_t FUN_141ad41e0(uint32_t key, CategoryFadePtr value, bool& shouldDelete) const;
};

struct FadeScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    FadeTableEntry* sentinel;
    uint64_t pad18;
    FadeTableEntry* entries;

    struct Iterator
    {
        FadeTableEntry* current;
        FadeTableEntry* end;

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
        if (entries)
        {
            it.current = entries;
            it.end = entries + capacity;
            it.SkipEmpty();
        }
        return it;
    }

    FadeTableEntry* EndPtr() const
    {
        return entries ? entries + capacity : 0;
    }

    void FUN_141ad67d0(const ConditionalRemoveFunctor& aFunctor);
};

void FadeScatterTable::FUN_141ad67d0(const ConditionalRemoveFunctor& aFunctor)
{
    Iterator initial = Begin();
    Iterator curr;
    curr.current = initial.current;
    FadeTableEntry* tableEnd = initial.end;
    FadeTableEntry* endPtr = EndPtr();
    uint32_t result = 1;

    while (curr.current != endPtr && result == 1)
    {
        FadeTableEntry* const& currentEntry = curr.current;
        CategoryFadeDesc* fadeDesc = currentEntry->value.ptr;
        bool bshouldDelete = false;
        result = aFunctor.FUN_141ad41e0(currentEntry->key, CategoryFadePtr(fadeDesc), bshouldDelete);
        if (bshouldDelete)
        {
            FadeTableEntry* entry = curr.current;
            FadeTableEntry* next = entry->next;
            if (next)
            {
                FadeTableEntry* toClear;
                if (next == sentinel)
                {
                    uint32_t hash;
                    BSCRC32::GenerateCRC(hash, entry->key, 0);
                    FadeTableEntry* bucket = entries + (hash & (capacity - 1));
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
                    entry->FUN_141adf330(*next);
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
            FadeTableEntry* entry = curr.current;
            do
            {
                ++entry;
            } while (entry < tableEnd && !entry->next);
            curr.current = entry;
        }
    }
}
}   // namespace f4m_141ad67d0

// @f4 0x141ad69a0
namespace f4m_141ad69a0 {
struct BSISoundCategory;
struct Entry {
  BSISoundCategory *key;
  struct CategoryFadeEntry *value;
  Entry *next;
};
struct MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned);
extern void *FUN_141adf640(void *, void *);
extern void FUN_141ad94f0(void *, void (*)(void *, void *), bool);
extern void FUN_141ae5850(void *, void *);
extern void FUN_141b0f450(char *, unsigned *);
extern void FUN_141b0f2e0(char *, void *, bool);
struct InnerTable {
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  unsigned size() const { return capacity - freeCount; }
  bool empty() const { return size() == 0; }
};
struct CategoryFadeEntry {
  long references;
  long pad[3];
  InnerTable table;
};
struct InnerFunctor {
  void *a;
  BSISoundCategory *const *key;
  const unsigned __int64 *b;
  void *c;
};
extern void FUN_141ad6bc0(void *, const InnerFunctor &);
struct RemoveKey {
  void *a;
  unsigned __int64 b;
  void *c;
  bool operator()(BSISoundCategory *const &k0,
                  CategoryFadeEntry *const &value) const {
    BSISoundCategory *key = k0;
    if (!value)
      return true;
    InnerFunctor f = {a, &key, &b, c};
    FUN_141ad6bc0(&value->table, f);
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
struct BSTScatterTableDefaultKVStorage;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage> struct BSTScatterTableEntry;
template <class EntryType> struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Alloc,
          unsigned Alignment>
struct BSTScatterTableTraits;
typedef BSTSmartPointer<CategoryFadeEntry, BSTSmartPointerIntrusiveRefCount>
    EntryPtr;
typedef BSTScatterTableEntry<BSISoundCategory *, EntryPtr,
                             BSTScatterTableDefaultKVStorage>
    TableEntry;
typedef BSTScatterTableTraits<BSISoundCategory *, EntryPtr,
                              BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSISoundCategory *>,
                              BSTScatterTableHeapAllocator<TableEntry>, 8>
    TableTraits;
template <class Traits> class BSTScatterTableBase {
public:
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  template <class Predicate>
  void ConditionalRemoveImpl(const Predicate &aFunctor);
};
template <>
template <>
// src: PC_PDB_2019 0x141ad69a0
void BSTScatterTableBase<TableTraits>::ConditionalRemoveImpl(
    const RemoveKey &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (pTable) {
    bound = pTable + capacity;
    first = Seek(pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = pTable ? pTable + capacity : 0;
  while (curr != end) {
    if (aFunctor(curr->key, curr->value)) {
      Entry *following = curr;
      Entry *next = curr->next;
      if (next) {
        Entry *removed;
        if (next == sentinel) {
          unsigned hash;
          FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(curr->key), 0);
          Entry *chain = pTable + (hash & (capacity - 1));
          if (chain != curr) {
            while (chain->next != curr)
              chain = chain->next;
            chain->next = sentinel;
          }
          removed = curr;
        } else {
          curr->key = next->key;
          FUN_141adf640(&curr->value, &next->value);
          curr->next = next->next;
          removed = next;
          if (next >= curr)
            goto clearEntry;
        }
        ++following;
      clearEntry:
        removed->next = 0;
        CategoryFadeEntry *entry = removed->value;
        if (entry) {
          if (!_InterlockedDecrement(&entry->references)) {
            FUN_141ad94f0(&entry->table, FUN_141ae5850, true);
            if (DAT_1438cce00 != 2)
              FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, entry, false);
          }
        }
        ++freeCount;
      }
      following = Seek(following, limit);
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace f4m_141ad69a0

// @f4 0x141ad6bc0
namespace f4m_141ad6bc0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned int key, unsigned int seed);
}

class MemoryManager
{
public:
    void Deallocate(void* ptr, bool aligned);

    static void Free(void* ptr)
    {
        if (DAT_1438cce00 != 2)
        {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(ptr, false);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

struct CategoryFadeDesc
{
    long refCount;
};

struct CategoryFadePtr
{
    CategoryFadeDesc* ptr;

    explicit CategoryFadePtr(CategoryFadeDesc* p) : ptr(p)
    {
        if (ptr)
        {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    CategoryFadePtr(const CategoryFadePtr& other) : ptr(other.ptr)
    {
        if (ptr)
        {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    void Release()
    {
        CategoryFadeDesc* old = ptr;
        if (old)
        {
            if (_InterlockedDecrement(&old->refCount) == 0)
            {
                MemoryManager::Free(old);
            }
        }
    }
};

struct FadeTableEntry
{
    uint32_t key;
    CategoryFadePtr value;
    FadeTableEntry* next;

    FadeTableEntry& FUN_141adf460(const FadeTableEntry& other);
};

struct ConditionalRemoveFunctor
{
    uint32_t FUN_141ad4580(uint32_t key, CategoryFadePtr value, bool& shouldDelete) const;
};

struct FadeScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    FadeTableEntry* sentinel;
    uint64_t pad18;
    FadeTableEntry* entries;

    struct Iterator
    {
        FadeTableEntry* current;
        FadeTableEntry* end;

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
        if (entries)
        {
            it.current = entries;
            it.end = entries + capacity;
            it.SkipEmpty();
        }
        return it;
    }

    FadeTableEntry* EndPtr() const
    {
        return entries ? entries + capacity : 0;
    }

    void FUN_141ad6bc0(const ConditionalRemoveFunctor& aFunctor);
};

void FadeScatterTable::FUN_141ad6bc0(const ConditionalRemoveFunctor& aFunctor)
{
    Iterator initial = Begin();
    Iterator curr;
    curr.current = initial.current;
    FadeTableEntry* tableEnd = initial.end;
    FadeTableEntry* endPtr = EndPtr();
    uint32_t result = 1;

    while (curr.current != endPtr && result == 1)
    {
        FadeTableEntry* const& currentEntry = curr.current;
        CategoryFadeDesc* fadeDesc = currentEntry->value.ptr;
        bool bshouldDelete = false;
        result = aFunctor.FUN_141ad4580(currentEntry->key, CategoryFadePtr(fadeDesc), bshouldDelete);
        if (bshouldDelete)
        {
            FadeTableEntry* entry = curr.current;
            FadeTableEntry* next = entry->next;
            if (next)
            {
                FadeTableEntry* toClear;
                if (next == sentinel)
                {
                    uint32_t hash;
                    BSCRC32::GenerateCRC(hash, entry->key, 0);
                    FadeTableEntry* bucket = entries + (hash & (capacity - 1));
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
                    entry->FUN_141adf460(*next);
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
            FadeTableEntry* entry = curr.current;
            do
            {
                ++entry;
            } while (entry < tableEnd && !entry->next);
            curr.current = entry;
        }
    }
}
}   // namespace f4m_141ad6bc0

// @f4 0x141ad6e60
namespace f4m_141ad6e60 {
struct IdArray {
    uint32_t flags;
    uint32_t pad04;
    union {
        uint32_t* heapData;
        uint32_t inlineData[2];
    };
    uint32_t count;
};

struct IdQuery {
    const uint32_t* currentId;
    void* lookupTable;
    uint32_t* outValue;
};

struct LookupEntry {
    uint32_t pad00[0x24];
    uint32_t value;
    uint32_t unknown94;
    uint32_t flags98;
};

LookupEntry* FUN_141ac8ba0(void* table, uint32_t id);

uint32_t FUN_141ad6e60(IdArray* ids, uint32_t, uint32_t start, IdQuery* query)
{
    const uint32_t count = ids->count;
    int32_t found = -1;
    for (uint32_t i = start; i < count && found == -1; ++i) {
        const uint32_t* data = (ids->flags & 0x80000000u) ? ids->inlineData : ids->heapData;
        uint32_t id = data[i];
        if (id != *query->currentId) {
            LookupEntry* entry = FUN_141ac8ba0(query->lookupTable, id);
            if ((bool)((entry->flags98 >> 7) & 1u)) {
                *query->outValue = entry->value;
                found = i;
            }
        }
    }
    return found;
}
}   // namespace f4m_141ad6e60

// @f4 0x141ad6f00
namespace f4m_141ad6f00 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141ad6f00(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141ad6f00

// @f4 0x141ad6f50
namespace f4m_141ad6f50 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_141ad6f50(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141ad6f50

// @f4 0x141ad6fa0
namespace f4m_141ad6fa0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141ad6fa0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141ad6fa0

// @f4 0x141ad6ff0
namespace f4m_141ad6ff0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_141ad6ff0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141ad6ff0
