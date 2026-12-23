// src/f4staging/f4blk_142740000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x14274f010
namespace f4m_14274f010 {
extern void* FUN_14275d0e0(void* dst, const void* src);
extern void FUN_14275bba0(void* entry);

struct SmartPtr_14274f010 {
    void* ptr;
    __forceinline SmartPtr_14274f010& operator=(const SmartPtr_14274f010& o) {
        FUN_14275d0e0(this, &o);
        return *this;
    }
};

struct ScatterEntry_14274f010 {
    uint64_t key;
    SmartPtr_14274f010 value;
    ScatterEntry_14274f010* next;

    __forceinline ~ScatterEntry_14274f010() {
        FUN_14275bba0(this);
    }
};

struct ExtractFunctor_14274f010 {
    SmartPtr_14274f010* outValue;
};

struct ScatterTable_14274f010 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14274f010* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_14274f010* entries, uint32_t hash, const uint64_t* key, ExtractFunctor_14274f010* pred);
};

// src: PC_PDB_2019 0x14274f010
bool ScatterTable_14274f010::ConditionalRemoveAt(ScatterEntry_14274f010* entries, uint32_t hash, const uint64_t* key, ExtractFunctor_14274f010* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_14274f010* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_14274f010* prev = 0;
            do {
                if (cur->key == *key) {
                    *pred->outValue = cur->value;
                    ScatterEntry_14274f010* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_14274f010();
                    } else {
                        cur->~ScatterEntry_14274f010();
                        memcpy_s(cur, sizeof(ScatterEntry_14274f010), next, sizeof(ScatterEntry_14274f010));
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
}   // namespace f4m_14274f010

// @f4 0x14274f120
namespace f4m_14274f120 {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void FUN_14275fa30(HandleMapEntry* entry, int flags);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntryByKey_14274f120(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        HandleMapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        FUN_14275fa30(entry, 0);
                    } else {
                        FUN_14275fa30(entry, 0);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14274f120

// @f4 0x14274f210
namespace f4m_14274f210 {
extern void FUN_142761180(void* elem, unsigned int flags);

struct SmallSharedArray_14274f210 {
    uint32_t size;
    uint32_t unk04;
    uint64_t data;

    __forceinline ~SmallSharedArray_14274f210() {
        if (size == 1) {
            FUN_142761180(&data, 0);
        }
    }
};

struct ScatterEntry_14274f210 {
    uint64_t key;
    SmallSharedArray_14274f210 value;
    ScatterEntry_14274f210* next;

    __forceinline ~ScatterEntry_14274f210() {
        next = 0;
    }
};

struct AlwaysMatch_14274f210 {};

struct ScatterTable_14274f210 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14274f210* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_14274f210* entries, uint32_t hash, const uint64_t* key, AlwaysMatch_14274f210* pred);
};

// src: PC_PDB_2019 0x14274f210
bool ScatterTable_14274f210::ConditionalRemoveAt(ScatterEntry_14274f210* entries, uint32_t hash, const uint64_t* key, AlwaysMatch_14274f210* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_14274f210* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_14274f210* prev = 0;
            do {
                if (cur->key == *key) {
                    ScatterEntry_14274f210* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_14274f210();
                    } else {
                        cur->~ScatterEntry_14274f210();
                        memcpy_s(cur, sizeof(ScatterEntry_14274f210), next, sizeof(ScatterEntry_14274f210));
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
}   // namespace f4m_14274f210

// @f4 0x14274f310
namespace f4m_14274f310 {
struct ScatterTableEntry14274f310
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry14274f310* next;
};

extern void FUN_14275bba0(ScatterTableEntry14274f310* entry);   // entry destructor

struct ScatterTable14274f310
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry14274f310* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_14274f310(ScatterTable14274f310* table, ScatterTableEntry14274f310* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry14274f310* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry14274f310* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry14274f310* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        FUN_14275bba0(entry);
                    } else {
                        FUN_14275bba0(entry);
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
}   // namespace f4m_14274f310

// @f4 0x14274f400
namespace f4m_14274f400 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_14274f460(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_14274f460(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool FUN_14274f400(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_14274f400

// @f4 0x14274f460
namespace f4m_14274f460 {
extern "C" {
    void __fastcall FUN_141b41e60(void* str);
}

struct RefObj_14274f460 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct Owner_14274f460 {
    uint8_t pad00[0x228];
    RefObj_14274f460** arr;
};

struct MatchFn_14274f460 {
    Owner_14274f460* owner;
    uint32_t idx;
};

struct Entry_14274f460 {
    uint64_t key;
    RefObj_14274f460* val;
    Entry_14274f460* next;

    __forceinline void DestroyEntry() {
        RefObj_14274f460* v = val;
        next = 0;
        if (v) {
            if (_InterlockedExchangeAdd(&v->refCount, -1) - 1 == 0) {
                v->Destroy(1);
            }
        }
        FUN_141b41e60(&key);
    }
};

struct Table_14274f460 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry_14274f460* sentinel;

    // Removes a scatter-table entry whose value matches the functor target and releases its references.
    // src: PC_PDB_2019 0x14274f460
    bool ConditionalRemoveAt(Entry_14274f460* entries, uint32_t hash, const uint64_t& key, MatchFn_14274f460& matchFn);
};

bool Table_14274f460::ConditionalRemoveAt(Entry_14274f460* entries, uint32_t hash, const uint64_t& key, MatchFn_14274f460& matchFn) {
    bool removed = false;
    if (entries) {
        Entry_14274f460* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint64_t k = key;
            Entry_14274f460* prev = 0;
            do {
                if (cur->key == k) {
                    removed = (cur->val == matchFn.owner->arr[matchFn.idx]);
                    if (removed) {
                        Entry_14274f460* sent = sentinel;
                        Entry_14274f460* next = cur->next;
                        if (next == sent) {
                            if (prev) {
                                prev->next = sent;
                            }
                            cur->DestroyEntry();
                        } else {
                            cur->DestroyEntry();
                            memcpy_s(cur, sizeof(Entry_14274f460), next, sizeof(Entry_14274f460));
                            next->next = 0;
                        }
                        ++freeCount;
                    } else {
                        cur = sentinel;
                    }
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14274f460

// @f4 0x14274f5c0
namespace f4m_14274f5c0 {
struct Entry;
struct LookupOwner;

struct LookupKey
{
    LookupOwner* owner;
    uint32_t index;
};

struct PointerTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    bool FUN_14274f460(Entry* storage, uint32_t hash, const void* const& key,
                       const LookupKey& lookup);
    bool FUN_14274f5c0(const void* const& key, const LookupKey& lookup);
};

void FUN_141b10830(uint32_t* hash, const void* key, uint32_t seed);

bool PointerTable::FUN_14274f5c0(const void* const& key, const LookupKey& lookup)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return FUN_14274f460(entries, hash, key, lookup);
}
}   // namespace f4m_14274f5c0

// @f4 0x14274f620
namespace f4m_14274f620 {
struct Entry {
  unsigned __int64 key;
  struct EventRelay *value;
  Entry *next;
};
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned);
extern void *FUN_14275d0e0(void *, void *);
extern void FUN_142753550(void *, void (*)(void *, void *), bool);
extern void FUN_142767c00(void *, void *);
extern void FUN_142795360(void *, const void *);

struct InnerTable {
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  unsigned size() const { return capacity - freeCount; }
  bool empty() const { return size() == 0; }
};
struct EventRelay {
  long references;
  long pad[3];
  InnerTable table;
};
struct BSTSmartPointerObject;
struct RemoveAllEventRelaysFunctor {
  const BSTSmartPointerObject &kDestObj;
  bool operator()(const unsigned __int64 &, EventRelay *const &value) {
    if (value)
      FUN_142795360(value, &kDestObj);
    return !value || value->table.empty();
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
typedef BSTSmartPointer<EventRelay, BSTSmartPointerIntrusiveRefCount> EntryPtr;
typedef BSTScatterTableEntry<unsigned __int64, EntryPtr,
                             BSTScatterTableDefaultKVStorage>
    TableEntry;
typedef BSTScatterTableTraits<unsigned __int64, EntryPtr,
                              BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<unsigned __int64>,
                              BSTScatterTableHeapAllocator<TableEntry>, 8>
    TableTraits;
template <class Traits> class BSTScatterTableBase {
public:
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  template <class Predicate> void ConditionalRemoveImpl(Predicate &aFunctor);
};
template <>
template <>
// src: PC_PDB_2019 0x14274f620
void BSTScatterTableBase<TableTraits>::ConditionalRemoveImpl(
    RemoveAllEventRelaysFunctor &aFunctor) {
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
            FUN_14275d0e0(&curr->value, &next->value);
            curr->next = next->next;
            removed = next;
            if (next >= curr)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->next = 0;
          EventRelay *entry = removed->value;
          if (entry) {
            if (!_InterlockedDecrement(&entry->references)) {
              FUN_142753550(&entry->table, FUN_142767c00, true);
              MemoryManager::Instance().Deallocate(entry, false);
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
}   // namespace f4m_14274f620

// @f4 0x14274fad0
namespace f4m_14274fad0 {
namespace BSScript {
class Variable;
}
extern void FUN_1426f0fb0(BSScript::Variable*, const BSScript::Variable&);

namespace BSScript {
class Variable {
    union TypeInfo {
        unsigned __int64 raw;
        unsigned kind;
        TypeInfo() : raw(0) { kind = 0; }
    } type;
    unsigned __int64 value;

public:
    Variable() : value(0) {}
};
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

template<> template<>
// src: PC_PDB_2019 0x14274fad0
void BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::ConstructItems<const BSScript::Variable&>(
    unsigned aiStartIndex, unsigned aiCount, const BSScript::Variable& aP0)
{
    BSScript::Variable* next = static_cast<BSScript::Variable*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next) {
        if (next) {
            new (next) BSScript::Variable;
            FUN_1426f0fb0(next, aP0);
        }
    }
}
}   // namespace f4m_14274fad0

// @f4 0x14274fb70
namespace f4m_14274fb70 {
namespace BSScript { class Object; }
extern void FUN_1426ed160(BSScript::Object* object) throw();
struct BSTSmartPointerIntrusiveRefCount;

template<class T, class Policy>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* object) : ptr(object) {
        if (ptr)
            FUN_1426ed160(ptr);
    }
private:
    T* ptr;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x14274fb70
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;
template void BSTArray<ObjectPtr, BSTArrayHeapAllocator>::ConstructItems(unsigned, unsigned, BSScript::Object*);
}   // namespace f4m_14274fb70

// @f4 0x14274fbd0
namespace f4m_14274fbd0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown14274fbd0Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14274fbd0Functor {
    const void* const* vtable;
    Unknown14274fbd0Allocator* allocator;
};

class Unknown14274fbd0ScrapArray;

bool FUN_141b10f40(BSTArrayBase* base, Unknown14274fbd0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void FUN_14276c200(Unknown14274fbd0ScrapArray* array, uint32_t count);

// A position in an array.
template <class T>
class Unknown14274fbd0Iterator {
public:
    explicit Unknown14274fbd0Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown14274fbd0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown14274fbd0Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSScrapArray of pointers.
class Unknown14274fbd0ScrapArray {
public:
    void** Data() const { return static_cast<void**>(allocator.data); }

    void Push(void* const& item)
    {
        Unknown14274fbd0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) void*(item);
        }
    }

    Unknown14274fbd0Allocator allocator;
    BSTArrayBase base;
};

// A BSTArray of pointers on the heap allocator.
class Unknown14274fbd0Array {
public:
    void** Data() const { return static_cast<void**>(allocator.data); }

    Unknown14274fbd0Iterator<void*> begin() const
    {
        void** first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown14274fbd0Iterator<void*>(first);
    }
    Unknown14274fbd0Iterator<void*> end() const
    {
        void** last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown14274fbd0Iterator<void*>(last);
    }

    bool CopyTo(Unknown14274fbd0ScrapArray& other) const;

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies this array into the other one, growing the other one when it is shorter.
bool Unknown14274fbd0Array::CopyTo(Unknown14274fbd0ScrapArray& other) const
{
    if (other.base.size >= base.size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            other.Data()[i++] = item;
        }
        FUN_14276c200(&other, base.size);
        return true;
    }
    if (other.allocator.capacity < base.size) {
        Unknown14274fbd0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &other.allocator;
        if (!FUN_141b10f40(&other.base, functor, other.allocator.capacity, base.size, 8)) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = other.base.size;
    for (auto& item : *this) {
        if (i < count) {
            other.Data()[i++] = item;
        } else {
            other.Push(item);
        }
    }
    return true;
}
}   // namespace f4m_14274fbd0

// @f4 0x14274fd60
namespace f4m_14274fd60 {
struct Node_14274fd60
{
    uint64_t pad;
    uint64_t member;
};

void FUN_142767bc0(void* member);
void FUN_142753160(void* member, void (*callback)(void*), bool flag);
void FUN_142751610(void* member, Node_14274fd60** other);

void FUN_14274fd60(Node_14274fd60* dest, Node_14274fd60* src)
{
    if (dest != src)
    {
        FUN_142753160(&src->member, FUN_142767bc0, true);
        Node_14274fd60* source = src;
        FUN_142751610(&dest->member, &source);
    }
}
}   // namespace f4m_14274fd60

// @f4 0x14274fdb0
namespace f4m_14274fdb0 {
namespace BSScript {
    // A script value: its type and its data.
    class Variable {
    public:
        Variable& operator=(const Variable& arRHS)
        {
            Assign(arRHS);
            return *this;
        }

    private:
        void Assign(const Variable& arRHS);

        uint64_t uiType;
        uint64_t uiValue;
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x14274fdb0
template <>
template <>
bool BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::CopyTo<BSScript::Variable, BSScrapArrayAllocator>(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size) {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    } else {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size ||
            arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arDestArray), uiCapacity, size, sizeof(BSScript::Variable))) {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (auto& rItem : *this) {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_14274fdb0

// @f4 0x14274ff00
namespace f4m_14274ff00 {
// Segmented dword array: blocks of 32 dwords, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct DwordBlock14274ff00 {
    uint32_t items[32];
    DwordBlock14274ff00* next;
};

struct SegmentIterator14274ff00 {
    uint32_t* current;
    DwordBlock14274ff00* block;

    SegmentIterator14274ff00(uint32_t* position, DwordBlock14274ff00* owner) : current(position), block(owner) {}
    SegmentIterator14274ff00(const SegmentIterator14274ff00& other) : current(other.current), block(other.block) {}
};

struct SegmentedDwordArray14274ff00 {
    void* unk00;
    DwordBlock14274ff00* readBlock;
    void* unk10;
    DwordBlock14274ff00* lastBlock;
    void* unk20;
    uint32_t* writeCursor;
    uint32_t* readCursor;

    inline uint32_t* Normalize(uint32_t* position) const
    {
        DwordBlock14274ff00* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (uint32_t*)block->next;
        }
        return position;
    }

    inline SegmentIterator14274ff00 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator14274ff00(Normalize(writeCursor), 0)
                                         : SegmentIterator14274ff00(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedDwordArray_IndexOf_14274ff00(SegmentedDwordArray14274ff00* array, const uint32_t* value)
{
    int index = 0;
    SegmentIterator14274ff00 it = array->Begin();
    uint32_t* end = array->Normalize(array->writeCursor);
    uint32_t* current = it.current;
    DwordBlock14274ff00* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (uint32_t*)block;
        }
    }
    return -1;
}
}   // namespace f4m_14274ff00

// @f4 0x14274ffe0
namespace f4m_14274ffe0 {
struct SearchArray
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

int FUN_14274ffe0(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex] == target->value)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace f4m_14274ffe0
