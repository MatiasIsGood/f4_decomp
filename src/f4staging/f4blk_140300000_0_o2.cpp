// src/f4staging/f4blk_140300000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>
#include <intrin.h>
#include <string.h>
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x140300120
namespace f4m_140300120 {
struct VisitContext;

struct ListNode
{
    void* value;
    ListNode* previous;
    uint32_t flags;
    void* owner;
    ListNode* next;
};

struct ListVisitor
{
    const std::function<void(VisitContext*, ListNode&) >* callback;
};

uint32_t FUN_140300120(const ListVisitor* visitor, VisitContext* context, ListNode* node)
{
    while (node)
    {
        (*visitor->callback)(context, *node);
        node = node->next;
    }
    return 1;
}
}   // namespace f4m_140300120

// @f4 0x1403001a0
namespace f4m_1403001a0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1403001a0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403001a0

// @f4 0x140300220
namespace f4m_140300220 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140300220(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140300220

// @f4 0x1403002e0
namespace f4m_1403002e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1403002e0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1403002e0

// @f4 0x140300330
namespace f4m_140300330 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140300330(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140300330

// @f4 0x1403003b0
namespace f4m_1403003b0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1403003b0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1403003b0

// @f4 0x1403003d0
namespace f4m_1403003d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1403003d0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1403003d0

// @f4 0x140300400
namespace f4m_140300400 {
class MemoryManager;
class BSXFlags;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* FUN_141cade40(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* FUN_140300400()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_141cade40(storage);
    }
    return nullptr;
}
}   // namespace f4m_140300400

// @f4 0x140300460
namespace f4m_140300460 {
class MemoryManager;
class BSXFlags;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* FUN_141cade40(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* FUN_140300460()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_141cade40(storage);
    }
    return nullptr;
}
}   // namespace f4m_140300460

// @f4 0x1403004d0
namespace f4m_1403004d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager *, int *);
void *FUN_141b7db90(unsigned);
void FUN_141b7dbe0(void *);

template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) {
    return _InterlockedCompareExchange((long *)&value, desired, expected);
  }
  void releaseWriter(T desired) {
    _mm_mfence();
    _InterlockedExchange((long *)&value, desired);
  }
  void decrement() { _InterlockedDecrement((long *)&value); }
  void increment() { _InterlockedIncrement((long *)&value); }
};
struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool FUN_141b71b00(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void FUN_141b6cfb0(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { FUN_141b6cfb0(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> struct Entry : EntryBase {
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> struct EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> struct REntryCache {
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
class NiNode;
template <class T> struct NiPointer {
  T *ptr;
  NiPointer() : ptr(0) {}
};
namespace BSModelDB {
struct DBTraits;
}
namespace BSResource {
typedef EntryCacheTraits<
    NiPointer<NiNode>,
    EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
template <class E> struct CursorInitializer {
  SDirectory2::Cursor *&cursor;
  void operator()(E &entry) const {
    SDirectory2::FUN_141b71b00(*cursor, entry.pStream);
  }
};
extern ResourceEntry DAT_1436d4100;
ResourceEntry **FUN_140198660(Cache *, const ID &, ResourceEntry *);
ResourceEntry *FUN_140196950(Cache *, const ID &);
void FUN_140198020(Cache *);

// src: PC_PDB_2019 0x1403004d0
template <>
template <>
ResourceEntry *Cache::Acquire<CursorInitializer<ResourceEntry>>(
    const ID &arID, const CursorInitializer<ResourceEntry> &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = FUN_140198660(this, arID, &DAT_1436d4100);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &DAT_1436d4100;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = FUN_140196950(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        FUN_140198020(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          FUN_141b7db90(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *const &old = ppTable[i];
        if (old && old != &DAT_1436d4100)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      FUN_141b7dbe0(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace f4m_1403004d0

// @f4 0x140300890
namespace f4m_140300890 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_140300890: hash a 64-bit value with the supplied seed.
uint32_t FUN_140300890(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140300890

// @f4 0x1403008b0
namespace f4m_1403008b0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_1403008b0(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_1403008b0

// @f4 0x140300910
namespace f4m_140300910 {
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
bool ScatterTable64_Remove_140300910(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_140300910

// @f4 0x140300aa0
namespace f4m_140300aa0 {
struct Item;
struct Context;

uint32_t FUN_1402ffd80(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_140300aa0(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_1402ffd80(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140300aa0

// @f4 0x140300ba0
namespace f4m_140300ba0 {
class ScrapHeap;

// The collision layer and group bits of a collision object.  src: PC_PDB_2019 (CFilter layout)
class CFilter {
public:
    CFilter() : uiFilter(0) {}

    uint32_t GetLayer() const { return uiFilter & 0x7f; }

    uint32_t uiFilter;
};

// A collision object of the physics system.  src: f4decomp_symbols.json (bhkNPCollisionObject::GetCollisionFilterInfo)
class bhkNPCollisionObject {
public:
    CFilter GetCollisionFilterInfo() const;
};

// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140300ba0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<bhkNPCollisionObject*> on the heap allocator.
class Unknown140300ba0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(bhkNPCollisionObject* const& item)
    {
        Unknown140300ba0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(bhkNPCollisionObject*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<bhkNPCollisionObject**>(data) + index) bhkNPCollisionObject*(item);
        }
    }
};

// The lambda visited on every object: collects the objects on one collision layer.
struct Unknown140300ba0Lambda {
    BSContainer::ForEachResult operator()(bhkNPCollisionObject* const& apObject) const
    {
        bhkNPCollisionObject* pObject = apObject;
        if (pObject) {
            CFilter filter = pObject->GetCollisionFilterInfo();
            if (filter.GetLayer() == *layer) {
                objects->Add(pObject);
            }
        }
        return BSContainer::kContinue;
    }

    const uint32_t* layer;
    Unknown140300ba0Array* objects;
};

// The scrap-heap allocator of an object arena.  src: PC_PDB_2019 BSTObjectArenaScrapAllocBase
class BSTObjectArenaScrapAllocBase {
public:
    ScrapHeap* pScrapHeap;
};

// src: PC_PDB_2019 BSTObjectArenaScrapAlloc
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
};

// BSTObjectArena<bhkNPCollisionObject*, BSTObjectArenaScrapAlloc, 32>: objects kept in pages of 32.
// src: PC_PDB_2019 0x140300ba0
class Unknown140300ba0Arena : public BSTObjectArenaScrapAlloc {
public:
    // src: PC_PDB_2019 (BSTObjectArena<...>::Page)
    struct Page {
        bhkNPCollisionObject* cBuffer[32];
        Page* pNext;
    };

    // Visits every object from the head on; stops when the functor does not continue.
    BSContainer::ForEachResult FUN_140300ba0(const Unknown140300ba0Lambda& aFunctor) const;

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    bhkNPCollisionObject** pCurrAddPos;
    bhkNPCollisionObject** pCurrHeadPos;
    uint32_t Size;
};

BSContainer::ForEachResult Unknown140300ba0Arena::FUN_140300ba0(const Unknown140300ba0Lambda& aFunctor) const
{
    Page* pPage = pHead;
    uint32_t count = Size;
    bhkNPCollisionObject** pPos = pCurrHeadPos;
    bhkNPCollisionObject** pEnd = pPage->cBuffer + 32;
    while (count) {
        --count;
        aFunctor(*pPos);
        ++pPos;
        if (pPos >= pEnd) {
            pPage = pPage->pNext;
            if (pPage) {
                pPos = pPage->cBuffer;
                pEnd = pPage->cBuffer + 32;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140300ba0

// @f4 0x140300ca0
namespace f4m_140300ca0 {
// Pushes one value through the consumer.  src: reasoned name
extern "C" int FUN_1402ff190(void* aDestination, unsigned int aValue);

// One 0x80-byte bucket of values, followed by the next bucket.
// src: reasoned name
struct ValueBucket
{
    unsigned int m_uiValues[0x20];  // +0x00
    ValueBucket* m_pNext;           // +0x80
};

// The cursor the values are read from.
// src: reasoned name
struct ValueCursor
{
    char pad0[0x08];
    ValueBucket* m_pNode;          // +0x08
    char pad10[0x30 - 0x10];
    unsigned int* m_pCurrent;      // +0x30
    unsigned int m_uiCount;        // +0x38
};

// Feeds the pending values to the consumer, stopping on the first failure.
// src: reasoned name
int FUN_140300ca0(ValueCursor* self, void* aDestination)
{
    ValueBucket* node = self->m_pNode;
    unsigned int count = self->m_uiCount;
    unsigned int* current = self->m_pCurrent;
    unsigned int* end = node->m_uiValues + 0x20;

    int result = 1;
    while (count != 0)
    {
        --count;
        if (result != 1)
            break;

        result = FUN_1402ff190(aDestination, *current);
        ++current;

        if (current >= end)
        {
            node = node->m_pNext;
            if (node)
            {
                current = node->m_uiValues;
                end = node->m_uiValues + 0x20;
            }
        }
    }
    return result;
}
}   // namespace f4m_140300ca0

// @f4 0x140300d50
namespace f4m_140300d50 {
// src: PC_PDB_2019 0x140300d50
// Walks every occupied entry of the static-collection reference table and hands each
// (base object, reference data) pair to a std::function-style callback.

struct TESBoundObject;

struct REF_COL_DATA
{
    uint8_t placement[0x20];
};

struct RefColNode
{
    REF_COL_DATA item;
    RefColNode* next;
};

// Callable implementation object held by the callback (VC++ 2012 std::function layout).
struct CallbackImpl
{
    virtual void Copy() = 0;
    virtual void Move() = 0;
    virtual void Call(TESBoundObject*& object, REF_COL_DATA& data) = 0;
};



struct RefCallback
{
    uint8_t space[0x18];
    CallbackImpl* impl;

    void operator()(TESBoundObject* object, REF_COL_DATA& data) const
    {
        if (!impl)
            std::_Xbad_function_call();
        impl->Call(object, data);
    }
};

struct ForEachRefFunctor
{
    const RefCallback& callback;

    void operator()(TESBoundObject* object, RefColNode* list) const
    {
        for (RefColNode* node = list; node; node = node->next)
            callback(object, node->item);
    }
};

struct RefTableEntry
{
    TESBoundObject* key;
    RefColNode* value;
    RefTableEntry* next;
};

struct RefCollectionTable
{
    uint32_t pad0;
    uint32_t capacity;
    uint32_t free;
    uint32_t pad0c;
    RefTableEntry* sentinel;
    uint64_t pad18;
    RefTableEntry* entries;

    struct Iterator
    {
        RefTableEntry* current;
        RefTableEntry* end;
        Iterator() : current(0), end(0) {}
        void Start(RefTableEntry* a, RefTableEntry* b)
        {
            current = a;
            end = b;
            bool found = false;
            while (!found && current < end)
            {
                if (current->next)
                    found = true;
                else
                    ++current;
            }
        }
        void Advance()
        {
            do
                ++current;
            while (current < end && !current->next);
        }
    };

    void FUN_140300d50(const ForEachRefFunctor& functor) const;
};

void RefCollectionTable::FUN_140300d50(const ForEachRefFunctor& functor) const
{
    Iterator it;
    if (entries)
        it.Start(entries, entries + capacity);
    RefTableEntry* stop = 0;
    if (entries)
        stop = entries + capacity;
    for (; it.current != stop; it.Advance())
        functor(it.current->key, it.current->value);
}
}   // namespace f4m_140300d50

// @f4 0x140300e30
#pragma push_macro("ArgsType_140300e30")
#pragma push_macro("BSModelDB_140300e30")
#pragma push_macro("DBTraits_140300e30")
#pragma push_macro("TESBoundObject_140300e30")
#pragma push_macro("TESForm_140300e30")
#pragma push_macro("TESModelDB_140300e30")
#pragma push_macro("TESModel_140300e30")
#pragma push_macro("TESObjectSTAT_140300e30")
#pragma push_macro("TESQueuedHandles_140300e30")
namespace f4m_140300e30 {
// addr: 0x140300e30
// src: public symbol PC_PDB_2019 0x140300e30

#define TESForm_140300e30 TESForm
#define TESBoundObject_140300e30 TESBoundObject
#define TESModel_140300e30 TESModel
#define TESObjectSTAT_140300e30 TESObjectSTAT
#define DBTraits_140300e30 DBTraits
#define ArgsType_140300e30 ArgsType
#define TESQueuedHandles_140300e30 TESQueuedHandles
#define BSModelDB_140300e30 BSModelDB
#define TESModelDB_140300e30 TESModelDB

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm_140300e30
{
public:
    virtual ~TESForm_140300e30();
    unsigned char auc08[0x1a - 0x08];
    unsigned char formType;
    unsigned char auc1b[0x20 - 0x1b];
};

// src: PC_PDB_2019 (TESBoundObject, reduced)
class TESBoundObject_140300e30 : public TESForm_140300e30
{
public:
    unsigned char auc20[0x68 - 0x20];
};

// src: PC_PDB_2019 (TESModel, reduced)
class TESModel_140300e30
{
public:
    virtual ~TESModel_140300e30();
};

// src: PC_PDB_2019 (TESObjectSTAT, reduced)
class TESObjectSTAT_140300e30 : public TESBoundObject_140300e30, public TESModel_140300e30
{
};

namespace BSModelDB_140300e30
{
// src: PC_PDB_2019 (BSModelDB::DBTraits)
struct DBTraits_140300e30
{
    struct ArgsType_140300e30;
};
}

namespace TESModelDB_140300e30
{
// src: PC_PDB_2019 (TESModelDB::TESQueuedHandles)
class TESQueuedHandles_140300e30
{
public:
    void AddRequest(TESModel_140300e30* apModel, const BSModelDB_140300e30::DBTraits_140300e30::ArgsType_140300e30& arArgs);
};
}

struct HandlesSource_140300e30;
struct HandlesOwner_140300e30
{
    TESModelDB_140300e30::TESQueuedHandles_140300e30* pHandles;
};
extern HandlesOwner_140300e30& FUN_1403032d0(HandlesSource_140300e30* apSource);

// src: PC_PDB_2019 (BSTScatterTableEntry)
struct Entry_140300e30
{
    TESBoundObject_140300e30* pKey;   // 0x00
    void* pValue;                     // 0x08
    Entry_140300e30* pNext;           // 0x10
};

// src: PC_PDB_2019 (BSTScatterTableBase)
struct Table_140300e30
{
    unsigned int pad00;               // 0x00
    unsigned int uiSize;              // 0x04
    unsigned char pad08[0x18];        // 0x08
    Entry_140300e30* pTable;          // 0x20
};

struct Functor_140300e30
{
    HandlesSource_140300e30* pSource;
    const BSModelDB_140300e30::DBTraits_140300e30::ArgsType_140300e30* pArgs;
};

static inline bool IsSlotUnused_140300e30(const Entry_140300e30* apEntry, const Entry_140300e30* apEnd) // src: public symbol PC_PDB_2019 0x140300e30
{
    return apEntry < apEnd && !apEntry->pNext;
}

void FUN_140300e30(const Table_140300e30* apTable, const Functor_140300e30& arFunctor)
{
    const Entry_140300e30* pEntry = 0;
    const Entry_140300e30* pEnd = 0;
    if (apTable->pTable)
    {
        pEntry = apTable->pTable;
        pEnd = pEntry + apTable->uiSize;
        while (IsSlotUnused_140300e30(pEntry, pEnd))
            ++pEntry;
    }
    const Entry_140300e30* pLast;
    if (apTable->pTable)
        pLast = apTable->pTable + apTable->uiSize;
    else
        pLast = 0;
    while (pEntry != pLast)
    {
        TESBoundObject_140300e30* pObject = pEntry->pKey;
        TESModel_140300e30* pModel;
        if (pObject->formType == 0x24)
            pModel = static_cast<TESObjectSTAT_140300e30*>(pObject);
        else
            pModel = dynamic_cast<TESModel_140300e30*>(pObject);
        if (pModel)
            FUN_1403032d0(arFunctor.pSource).pHandles->AddRequest(pModel, *arFunctor.pArgs);
        do
        {
            ++pEntry;
        } while (IsSlotUnused_140300e30(pEntry, pEnd));
    }
}
}   // namespace f4m_140300e30
#pragma pop_macro("ArgsType_140300e30")
#pragma pop_macro("BSModelDB_140300e30")
#pragma pop_macro("DBTraits_140300e30")
#pragma pop_macro("TESBoundObject_140300e30")
#pragma pop_macro("TESForm_140300e30")
#pragma pop_macro("TESModelDB_140300e30")
#pragma pop_macro("TESModel_140300e30")
#pragma pop_macro("TESObjectSTAT_140300e30")
#pragma pop_macro("TESQueuedHandles_140300e30")

// @f4 0x140300f10
namespace f4m_140300f10 {
extern "C" uint32_t FUN_1402fe8f0(void* visitor, uint64_t key, uint64_t val);

struct _140300f10_Entry {
    uint64_t key;
    uint64_t val;
    _140300f10_Entry* next;
};

struct _140300f10_Iter {
    _140300f10_Entry* cur;
    _140300f10_Entry* end;

    _140300f10_Iter(_140300f10_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _140300f10_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _140300f10_Entry* entries;

    _140300f10_Iter Begin() const {
        return _140300f10_Iter(entries, cap);
    }

    _140300f10_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied key/value hash-table entries until visitor returns 0.
// src: reasoned name
void _140300f10_TraverseEntries(_140300f10_Table* table, void* visitor) {
    _140300f10_Iter it = table->Begin();
    _140300f10_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_1402fe8f0(visitor, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_140300f10

// @f4 0x140300fb0
namespace f4m_140300fb0 {
extern "C" uint32_t FUN_1402feba0(void* visitor, uint64_t key, uint64_t val);

struct _140300fb0_Entry {
    uint64_t key;
    uint64_t val;
    _140300fb0_Entry* next;
};

struct _140300fb0_Iter {
    _140300fb0_Entry* cur;
    _140300fb0_Entry* end;

    _140300fb0_Iter(_140300fb0_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _140300fb0_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _140300fb0_Entry* entries;

    _140300fb0_Iter Begin() const {
        return _140300fb0_Iter(entries, cap);
    }

    _140300fb0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied key/value hash-table entries until visitor returns 0.
// src: reasoned name
void _140300fb0_TraverseEntries(_140300fb0_Table* table, void* visitor) {
    _140300fb0_Iter it = table->Begin();
    _140300fb0_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_1402feba0(visitor, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_140300fb0
