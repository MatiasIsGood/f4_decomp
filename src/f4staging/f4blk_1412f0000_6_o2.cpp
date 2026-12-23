// src/f4staging/f4blk_1412f0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x1412f6150
namespace f4m_1412f6150 {
namespace BSScript {
class Object;
}
namespace GameScript {
struct HitFilterSet {
  long references;
};
} // namespace GameScript
using GameScript::HitFilterSet;
struct HitFilterVisitor;
template <class T> struct FilterEntry {
  BSScript::Object *key;
  T *value;
  FilterEntry *next;
};
typedef FilterEntry<HitFilterSet> Entry;
extern unsigned FUN_1412eea80(const HitFilterVisitor *,
                              BSScript::Object *const &, HitFilterSet *const &,
                              bool &);
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned);
extern void *FUN_1412d07d0(BSScript::Object **, BSScript::Object *const *);
extern void *FUN_1413013b0(HitFilterSet *, unsigned);
extern void FUN_1412feeb0(Entry *);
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
struct BSTScatterTableDefaultKVStorage;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage> struct BSTScatterTableEntry;
template <class EntryType> struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Alloc,
          unsigned Alignment>
struct BSTScatterTableTraits;
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>
    ObjectPtr;
typedef BSTSmartPointer<HitFilterSet, BSTSmartPointerIntrusiveRefCount>
    FilterPtr;
typedef BSTScatterTableEntry<ObjectPtr, FilterPtr,
                             BSTScatterTableDefaultKVStorage>
    FilterTableEntry;
typedef BSTScatterTableTraits<ObjectPtr, FilterPtr,
                              BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<ObjectPtr>,
                              BSTScatterTableHeapAllocator<FilterTableEntry>, 8>
    FilterTableTraits;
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
// src: PC_PDB_2019 0x1412f6150
void BSTScatterTableBase<FilterTableTraits>::ConditionalRemoveImpl(
    const HitFilterVisitor &aFunctor) {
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
  unsigned result = 1;
  while (curr != end && result == 1) {
    bool bshouldDelete = false;
    result = FUN_1412eea80(&aFunctor, curr->key, curr->value, bshouldDelete);
    if (bshouldDelete) {
      Entry *following = curr;
      if (curr) {
        Entry *next = curr->next;
        if (next) {
          Entry *removed;
          if (next == sentinel) {
            unsigned hash;
            FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(curr->key),
                          0);
            Entry *chain = pTable + (hash & (capacity - 1));
            if (chain != curr) {
              while (chain->next != curr)
                chain = chain->next;
              chain->next = sentinel;
            }
            removed = curr;
          } else {
            FUN_1412d07d0(&curr->key, &next->key);
            HitFilterSet *replacement = next->value;
            HitFilterSet *old = curr->value;
            if (replacement != old) {
              if (replacement)
                _InterlockedIncrement(&replacement->references);
              curr->value = replacement;
              if (old && !_InterlockedDecrement(&old->references))
                FUN_1413013b0(old, 1);
            }
            curr->next = next->next;
            removed = next;
            if (next >= curr)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->next = 0;
          FUN_1412feeb0(removed);
          ++freeCount;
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
}   // namespace f4m_1412f6150

// @f4 0x1412f6360
namespace f4m_1412f6360 {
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
extern bool FUN_1412f4e70(void *, Entry *, unsigned, const unsigned __int64 *,
                          void *);
extern void *FUN_1412ffea0(void *, void *);
extern void FUN_1412f9b80(void *, void (*)(void *, void *), bool);
extern void FUN_1413033b0(void *, void *);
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
    return FUN_1412f4e70(this, pTable, hash, &k, &always);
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
struct BSTScatterTableDefaultKVStorage;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage> struct BSTScatterTableEntry;
template <class EntryType> struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Alloc,
          unsigned Alignment>
struct BSTScatterTableTraits;
typedef BSTSmartPointer<MagicEffectApplyRegistrationList,
                        BSTSmartPointerIntrusiveRefCount>
    ListPtr;
typedef BSTScatterTableEntry<unsigned __int64, ListPtr,
                             BSTScatterTableDefaultKVStorage>
    ListTableEntry;
typedef BSTScatterTableTraits<unsigned __int64, ListPtr,
                              BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<unsigned __int64>,
                              BSTScatterTableHeapAllocator<ListTableEntry>, 8>
    ListTableTraits;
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
// src: PC_PDB_2019 0x1412f6360
void BSTScatterTableBase<ListTableTraits>::ConditionalRemoveImpl(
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
      if (curr) {
        Entry *next = curr->next;
        if (next) {
          Entry *removed;
          if (next == sentinel) {
            unsigned hash;
            FUN_141b10830(hash, curr->key, 0);
            Entry *chain = pTable + (hash & (capacity - 1));
            if (chain != curr) {
              while (chain->next != curr)
                chain = chain->next;
              chain->next = sentinel;
            }
            removed = curr;
          } else {
            curr->key = next->key;
            FUN_1412ffea0(&curr->value, &next->value);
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
              FUN_1412f9b80(&old->table, FUN_1413033b0, true);
              if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
              FUN_141b0f2e0(DAT_1438cc980, old, false);
            }
          }
          ++freeCount;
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
}   // namespace f4m_1412f6360

// @f4 0x1412f6590
namespace f4m_1412f6590 {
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

void FUN_1412f5ba0(HitFilterTable* table, const HitFilterFunctor& functor);
void FUN_1413033c0(HitFilterEntry* entry, HitFilterValue* value);
void FUN_1412f9d00(HitFilterTable* table, void (*destroy)(HitFilterEntry*, HitFilterValue*), bool freeStorage);

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 0x141300020
        class MagicEffectApplyRegistrationList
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
                    FUN_1412f9d00(&filters, FUN_1413033c0, true);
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

typedef BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount>
    MagicEffectApplyRegistrationListPtr;

struct EffectRegistrationEntry
{
    uint64_t key;
    MagicEffectApplyRegistrationListPtr value;
    EffectRegistrationEntry* next;
};

struct RemoveTargetFunctor
{
    uint64_t targetHandle;

    uint32_t operator()(const uint64_t& key, const MagicEffectApplyRegistrationListPtr& value, bool& shouldDelete) const
    {
        uint64_t target = targetHandle;
        shouldDelete = (key == target);
        if (!shouldDelete)
        {
            GameScript::Internal::MagicEffectApplyRegistrationList* list = value.pObject;
            if (list)
            {
                HitFilterFunctor filter = { target };
                FUN_1412f5ba0(&list->filters, filter);
                HitFilterTable& filters = value.pObject->filters;
                shouldDelete = (filters.capacity - filters.freeCount == 0);
            }
        }
        return 1;
    }
};

// src: PC_PDB_2019 0x1412f6590
struct EffectRegistrationTable
{
    uint32_t growthSize;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    EffectRegistrationEntry* sentinel;
    uint8_t minCapacity;
    EffectRegistrationEntry* pTable;

    struct Iterator
    {
        EffectRegistrationEntry* current;
        EffectRegistrationEntry* end;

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

    EffectRegistrationEntry* EndPtr() const
    {
        return pTable ? pTable + capacity : 0;
    }

    void ConditionalRemoveImpl(const RemoveTargetFunctor& aFunctor);
};

// src: PC_PDB_2019 0x1412f6590
void EffectRegistrationTable::ConditionalRemoveImpl(const RemoveTargetFunctor& aFunctor)
{
    Iterator initial = Begin();
    Iterator curr;
    curr.current = initial.current;
    EffectRegistrationEntry* tableEnd = initial.end;
    EffectRegistrationEntry* endPtr = EndPtr();
    uint32_t result = 1;

    while (curr.current != endPtr && result == 1)
    {
        EffectRegistrationEntry* const& currentEntry = curr.current;
        bool bshouldDelete = false;
        result = aFunctor(currentEntry->key, currentEntry->value, bshouldDelete);
        if (bshouldDelete)
        {
            EffectRegistrationEntry* entry = curr.current;
            EffectRegistrationEntry* next = entry->next;
            if (next)
            {
                EffectRegistrationEntry* toClear;
                if (next == sentinel)
                {
                    uint32_t hash;
                    BSCRC32::GenerateCRC(hash, entry->key, 0);
                    EffectRegistrationEntry* bucket = pTable + (hash & (capacity - 1));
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
}   // namespace f4m_1412f6590

// @f4 0x1412f6800
namespace f4m_1412f6800 {
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable>&),
//     lambda_5d8681848633998c5ca861884ca1c57f>  // src: PC_PDB_2019 0x1412f6b60

extern "C"
{
    extern const unsigned char DAT_142d8ecb8[];
    extern unsigned char DAT_1438cc980[];
    extern unsigned DAT_1438cce00;
}

extern void FUN_141b0f450(void* cbuffer, unsigned* fence);
extern void* FUN_141b0e470(void* cbuffer);
extern void* FUN_141b13f70(void* heap, unsigned __int64 size, unsigned alignment);

// Guard whose zeroed state must be published before the init check.
struct Guard
{
    volatile int state;
};

// The captured functor copied into the scrap function.
struct Lambda_5d8681848633998c5ca861884ca1c57f
{
    unsigned char data[0x50];     // 0x00
};

// Result std::function object; the implementation pointer sits at 0x18.
struct ScrapFunctionResult
{
    unsigned char pad0[0x18];     // 0x00
    void* pImpl;                  // 0x18
};

ScrapFunctionResult* FUN_1412f6800(
    ScrapFunctionResult* result,
    const Lambda_5d8681848633998c5ca861884ca1c57f* arFunctor)
{
    Guard guard;
    guard.state = 0;

    // 16-byte aligned local copy of the functor.
    __declspec(align(16)) Lambda_5d8681848633998c5ca861884ca1c57f v10 = *arFunctor;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    void* heap = FUN_141b0e470(DAT_1438cc980);
    void* impl = FUN_141b13f70(heap, 0x60, 8);
    if (impl != nullptr)
    {
        *(const void**)impl = (const void*)DAT_142d8ecb8;
        *(Lambda_5d8681848633998c5ca861884ca1c57f*)((unsigned char*)impl + 8) = v10;
        result->pImpl = impl;
    }
    else
    {
        result->pImpl = nullptr;
    }
    return result;
}
}   // namespace f4m_1412f6800

// @f4 0x1412f6b60
namespace f4m_1412f6b60 {
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable>&),
//     lambda_5d8681848633998c5ca861884ca1c57f>  // src: PC_PDB_2019 0x1412f6b60

extern "C"
{
    extern const unsigned char DAT_142d8ebf8[];
    extern unsigned char DAT_1438cc980[];
    extern unsigned DAT_1438cce00;
}

extern void FUN_141b0f450(void* cbuffer, unsigned* fence);
extern void* FUN_141b0e470(void* cbuffer);
extern void* FUN_141b13f70(void* heap, unsigned __int64 size, unsigned alignment);

// Guard whose zeroed state must be published before the init check.
struct Guard
{
    volatile int state;
};

// The captured functor copied into the scrap function.
struct Lambda_5d8681848633998c5ca861884ca1c57f
{
    unsigned char data[0x50];     // 0x00
};

// Result std::function object; the implementation pointer sits at 0x18.
struct ScrapFunctionResult
{
    unsigned char pad0[0x18];     // 0x00
    void* pImpl;                  // 0x18
};

ScrapFunctionResult* FUN_1412f6b60(
    ScrapFunctionResult* result,
    const Lambda_5d8681848633998c5ca861884ca1c57f* arFunctor)
{
    Guard guard;
    guard.state = 0;

    // 16-byte aligned local copy of the functor.
    __declspec(align(16)) Lambda_5d8681848633998c5ca861884ca1c57f v10 = *arFunctor;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    void* heap = FUN_141b0e470(DAT_1438cc980);
    void* impl = FUN_141b13f70(heap, 0x60, 8);
    if (impl != nullptr)
    {
        *(const void**)impl = (const void*)DAT_142d8ebf8;
        *(Lambda_5d8681848633998c5ca861884ca1c57f*)((unsigned char*)impl + 8) = v10;
        result->pImpl = impl;
    }
    else
    {
        result->pImpl = nullptr;
    }
    return result;
}
}   // namespace f4m_1412f6b60

// @f4 0x1412f6c40
namespace f4m_1412f6c40 {
// An array entry of 0x28 bytes compared field by field.
struct Entry1412f6c40 {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint8_t unk20;

    bool operator==(const Entry1412f6c40& rhs) const {
        return unk00 == rhs.unk00 && unk08 == rhs.unk08 && unk0c == rhs.unk0c && unk10 == rhs.unk10 &&
               unk14 == rhs.unk14 && unk18 == rhs.unk18 && unk1c == rhs.unk1c && unk20 == rhs.unk20;
    }
};

// A BSTArray-shaped container of entries: heap block {data, capacity}, size at +0x10.
struct Array1412f6c40 {
    Entry1412f6c40* data;
    uint32_t capacity;
    uint32_t unk0c;
    uint32_t size;
};

// src: reasoned name unknown; kept as the placeholder.
// Returns the index of the first entry at or after start that equals key, or -1.
uint32_t FUN_1412f6c40(Array1412f6c40* array, const Entry1412f6c40& key, uint32_t start)
{
    uint32_t result = 0xffffffff;
    for (uint32_t i = start; i < array->size && result == 0xffffffff; ++i) {
        if (array->data[i] == key)
            result = i;
    }
    return result;
}
}   // namespace f4m_1412f6c40

// @f4 0x1412f6cf0
namespace f4m_1412f6cf0 {
// One record of the array; two records are the same when every field is.
struct Record {
    bool operator==(const Record& other) const throw()
    {
        return key == other.key && value0 == other.value0 && value1 == other.value1 && value2 == other.value2
            && value3 == other.value3 && value4 == other.value4 && value5 == other.value5 && flag == other.flag;
    }

    uint64_t key;
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
    uint32_t value4;
    uint32_t value5;
    uint8_t flag;
};

struct RecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    Record& operator[](uint32_t index) throw() { return static_cast<Record*>(data)[index]; }

    uint32_t FUN_1412f6cf0(const Record& record) throw();
};

// Returns the index of the first record equal to the given one, or 0xFFFFFFFF when there is none.
uint32_t RecordArray::FUN_1412f6cf0(const Record& record) throw()
{
    uint32_t result = 0xFFFFFFFF;
    uint32_t count = size;
    for (uint32_t i = 0; i < count && result == 0xFFFFFFFF; ++i) {
        if ((*this)[i] == record) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_1412f6cf0

// @f4 0x1412f6d90
namespace f4m_1412f6d90 {
struct Entry_1412f6d90
{
    void* unk00;      
    uint32_t unk08;   
    uint8_t unk0c;    
};

struct List_1412f6d90
{
    Entry_1412f6d90* data;   
    uint64_t unk08;          
    uint32_t size;           
};

uint32_t FUN_1412f6d90(List_1412f6d90* list, const Entry_1412f6d90* key, uint32_t start)
{
    uint32_t found = ~0u;
    uint32_t count = list->size;
    for (uint32_t i = start; i < count && found == ~0u; ++i)
    {
        const Entry_1412f6d90& entry = list->data[i];
        if (entry.unk00 == key->unk00 && entry.unk08 == key->unk08 && entry.unk0c == key->unk0c)
            found = i;
    }
    return found;
}
}   // namespace f4m_1412f6d90

// @f4 0x1412f6df0
namespace f4m_1412f6df0 {
// Array element: an object, a count and a flag, compared field by field.
struct KeyedEntry
{
    void* object;
    uint32_t count;  // 0x08
    uint8_t flag;    // 0x0c

    bool operator==(const KeyedEntry& other) const
    {
        return object == other.object && count == other.count && flag == other.flag;
    }
};

// BSTArray<KeyedEntry>.
struct KeyedEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    static const uint32_t NOT_FOUND = 0xffffffff;

    KeyedEntry* items() const { return (KeyedEntry*)data; }

    uint32_t FUN_1412f6df0(const KeyedEntry& entry) const;
};

// Returns the index of the first element equal to entry, or NOT_FOUND.
uint32_t KeyedEntryArray::FUN_1412f6df0(const KeyedEntry& entry) const
{
    uint32_t index = NOT_FOUND;
    for (uint32_t i = 0; i < size && index == NOT_FOUND; ++i)
    {
        if (items()[i] == entry)
            index = i;
    }
    return index;
}
}   // namespace f4m_1412f6df0

// @f4 0x1412f6e60
namespace f4m_1412f6e60 {
struct Elem_1412f6e60 {
    char pad[0x28];
};

struct List_1412f6e60 {
    Elem_1412f6e60* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;

    Elem_1412f6e60* begin() { return size == 0 ? 0 : data; }
    Elem_1412f6e60* end() { return size == 0 ? 0 : data + size; }
};

struct Visitor_1412f6e60 {
    uint8_t* found;
    void* a;
    void* b;
};

uint8_t FUN_1412ec9e0(Elem_1412f6e60* e, void* a, void* b);

int FUN_1412f6e60(List_1412f6e60* list, Visitor_1412f6e60* v)
{
    Elem_1412f6e60* it = list->begin();
    Elem_1412f6e60* last = list->end();
    int result = 1;
    for (; it != last; ++it) {
        *v->found = FUN_1412ec9e0(it, v->a, v->b);
        result = *v->found != 0;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1412f6e60

// @f4 0x1412f6f70
namespace f4m_1412f6f70 {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct Table {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t count;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    Slot* slots;
};

extern int FUN_1412f0080(void* context, Slot* slot);
int FUN_1412f6f70(Table* table, void* context) {
    Slot* begin = table->slots;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->count;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->count;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = FUN_1412f0080(context, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace f4m_1412f6f70
