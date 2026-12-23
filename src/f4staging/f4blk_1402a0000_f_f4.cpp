// src/f4staging/f4blk_1402a0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSUntypedPointerHandle_21_5.h"
#include <Windows.h>
#include "BSTArray.h"

// @f4 0x1402af400
namespace f4m_1402af400 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

struct BSNonReentrantSpinLock {
  long value;
  void acquire() {
    SpinWait spin;
    while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
      spin.wait();
    }
    _mm_mfence();
  }
  void release() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};

struct QueueGuard {
  BSNonReentrantSpinLock *lock;
  QueueGuard(BSNonReentrantSpinLock &mutex) : lock(&mutex) { lock->acquire(); }
  ~QueueGuard() {
    if (lock) {
      lock->release();
    }
  }
};

class TESObjectREFR;
template <unsigned Bits, unsigned Age> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
  BSPointerHandle(const BSPointerHandle &h) : Handle(h) {}
  bool operator==(const BSPointerHandle &other) const {
    return this->value == other.value;
  }
};
typedef BSPointerHandle<TESObjectREFR> ActorHandle;
class NiAVObject {
public:
  struct Dispatch {
    void (*destructor)(NiAVObject *, unsigned);
    void (*DeleteThis)(NiAVObject *);
    void *other[43];
    void (*setCulled)(NiAVObject *, bool);
  } *vtable;
  long refCount;
  char sceneState[0xfc];
  unsigned __int64 m_uFlags;
  void IncRefCount() { _InterlockedIncrement(&refCount); }
  void DecRefCount() {
    if (!_InterlockedDecrement(&refCount))
      vtable->DeleteThis(this);
  }
};
template <class T> class NiPointer {
public:
  T *object;
  NiPointer() : object(0) {}
  NiPointer(T *value) : object(value) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &other) : object(other.object) {
    T *incoming = other.object;
    if (incoming)
      incoming->IncRefCount();
    object = incoming;
  }
  ~NiPointer() {
    if (object)
      object->DecRefCount();
  }
  NiPointer &operator=(T *value) {
    if (value != object) {
      if (value)
        value->IncRefCount();
      if (object)
        object->DecRefCount();
      object = value;
    }
    return *this;
  }
};
template <class T, class U> struct BSTTuple {
  T first;
  U second;
};
typedef BSTTuple<NiPointer<NiAVObject>, bool> DetachObject;

struct BSTObjectArenaHeapAlloc {};
template <class T, class A = BSTObjectArenaHeapAlloc, unsigned Count = 16>
class BSTObjectArena {
  struct Page;
  Page *pHead;
  Page **ppTail;
  Page *pCurr, *pAvail;
  char *pCurrAddPos, *pCurrHeadPos;
  unsigned Size;
  void *Reserve();

public:
  BSTObjectArena()
      : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0),
        pCurrHeadPos(0), Size(0) {}
  template <class Arg> void Add(const Arg &value) {
    void *slot = Reserve();
    if (slot)
      new (slot) T(value);
  }
};
struct HavokBodySaveLoad;
struct FinalizeDismembermentData {
  BSTObjectArena<DetachObject> DetachObjects;
  BSTObjectArena<NiPointer<NiAVObject>> UncullObjects;
  BSTObjectArena<HavokBodySaveLoad> CachedHavokPhysicsSaveLoadData;
};
extern void FUN_141b107a0(unsigned &, unsigned, unsigned);
struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry *next;
  BSTScatterTableEntry(const K &k, const V &v, BSTScatterTableEntry *n)
      : key(k), value(v), next(n) {}
  void Init(const K &k, const V &value, BSTScatterTableEntry *n) {
    new (this) BSTScatterTableEntry(k, value, n);
  }
};
template <class K, class V, class S, class H, class A, unsigned N>
struct BSTScatterTableTraits {
  typedef K Key;
  typedef V Value;
  typedef BSTScatterTableEntry<K, V, S> Entry;
};
template <class Traits> class BSTScatterTableKernel {
public:
  typedef typename Traits::Entry Entry;
  typedef typename Traits::Value V;
  struct NoOpPreviousValueFunctor {};
  unsigned traits, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned Hash(const typename Traits::Key &key) {
    unsigned hash;
    FUN_141b107a0(hash, key.value, 0);
    return hash;
  }
  Entry *GetNewEntry(Entry *);
  __forceinline Entry *FindEntry(const typename Traits::Key &key) const {
    unsigned hash = Hash(key);
    Entry *match = 0;
    if (entries) {
      Entry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            match = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return match;
  }
  __forceinline bool get(const typename Traits::Key &key, V &value) const {
    Entry *result = FindEntry(key);
    if (result)
      value = result->value;
    return result != 0;
  }
  template <class Previous>
  bool SetAt(Entry *table, unsigned hash, const typename Traits::Key &key,
             const V &value, Previous &previous) {
    if (!table)
      return false;
    Entry *target = &table[hash & (capacity - 1)];
    if (!target->next) {
      target->Init(key, value, sentinel);
      --freeCount;
      return true;
    }
    for (Entry *entry = target; entry != sentinel; entry = entry->next) {
      if (entry->key == key) {
        entry->value = value;
        return true;
      }
    }
    Entry *fresh = GetNewEntry(table);
    if (!fresh)
      return false;
    Entry *home = &table[Hash(target->key) & (capacity - 1)];
    if (home == target) {
      fresh->Init(key, value, target->next);
      target->next = fresh;
    } else {
      while (home->next != target)
        home = home->next;
      memcpy_s(fresh, sizeof(*fresh), target, sizeof(*target));
      home->next = fresh;
      target->Init(key, value, sentinel);
    }
    return true;
  }
};
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
  typedef BSTScatterTableKernel<Traits> Kernel;
  void Rehash();

protected:
  bool QContainsKeyImpl(const typename Traits::Key &) const;

public:
  bool contains(const typename Traits::Key &key) const {
    return QContainsKeyImpl(key);
  }
  __forceinline void set(const typename Traits::Key &key,
                         const typename Traits::Value &value) {
    unsigned hash = Kernel::Hash(key);
    typename Kernel::NoOpPreviousValueFunctor previous;
    while (!this->SetAt(this->entries, hash, key, value, previous))
      Rehash();
  }
};
typedef BSTScatterTableEntry<ActorHandle, FinalizeDismembermentData *,
                             BSTScatterTableDefaultKVStorage>
    MapEntry;
typedef BSTScatterTableTraits<ActorHandle, FinalizeDismembermentData *,
                              BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<ActorHandle>,
                              BSTScatterTableHeapAllocator<MapEntry>, 8>
    MapTraits;
typedef BSTScatterTableBase<MapTraits> FinalizeTable;
class BGSDismembermentManager {
public:
  char managerState[0x8400];
  BSNonReentrantSpinLock FinalizeDismembermentMapLock;
  struct FinalizeMap {
    void *hashPolicy;
    FinalizeTable table;
  } FinalizeDismembermentMap;
  void AddFinalizeDismembermentObject(ActorHandle, NiAVObject *, bool, bool);
};
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class BSGeometry : public NiAVObject {};
struct MarkGeometry {
  int operator()(BSGeometry *geometry) const {
    geometry->m_uFlags |= 0x100000;
    return 0;
  }
};
extern int FUN_1402bab30(NiAVObject *, const MarkGeometry &);

extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize,
                           unsigned int auiAlignment, bool abAlignmentRequired);

// src: PC_PDB_2019 0x1402af400
void BGSDismembermentManager::AddFinalizeDismembermentObject(
    ActorHandle ahActor, NiAVObject *apObject, bool abRetarget3D,
    bool abDetach) {
  FinalizeDismembermentData *pfinalizeData = 0;
  QueueGuard guard(FinalizeDismembermentMapLock);
  FinalizeTable &map = FinalizeDismembermentMap.table;
  if (map.contains(ahActor)) {
    map.get(ahActor, pfinalizeData);
  } else {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    void *mem = FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980),
                              sizeof(FinalizeDismembermentData), 0, false);
    pfinalizeData = mem ? new (mem) FinalizeDismembermentData : 0;
    map.set(ahActor, pfinalizeData);
  }
  if (abDetach) {
    FUN_1402bab30(apObject, MarkGeometry());
    DetachObject detachObj;
    detachObj.first = apObject;
    detachObj.second = abRetarget3D;
    pfinalizeData->DetachObjects.Add(detachObj);
  } else {
    apObject->vtable->setCulled(apObject, true);
    pfinalizeData->UncullObjects.Add(apObject);
  }
}
}   // namespace f4m_1402af400

// @f4 0x1402af6d0
namespace f4m_1402af6d0 {
class TESObjectREFR;

struct HavokBodySaveLoad {
    char data[0x38];
};

template <class T0, class T1>
class BSPointerHandle : public T1 {
public:
    BSPointerHandle(const BSPointerHandle& other) : T1(other) {}
    bool operator==(const BSPointerHandle& other) const { return this->iBits == other.iBits; }
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& out, uint32_t val, uint32_t seed);
}

class BSNonReentrantSpinLock {
public:
    struct SpinWait {
        uint32_t count;
        SpinWait() : count(0) {}
        void Wait() {
            if (count < 10000) {
                ++count;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
    };

    void Lock() {
        SpinWait wait;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
            wait.Wait();
        }
        _mm_mfence();
    }

    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

    volatile long uiLock;
};

struct BSTObjectArenaHeapAlloc {
    void Deallocate(void* p) const;
};

struct BSTObjectArenaScrapAlloc {};

template <class T, class Alloc, uint32_t PageSize>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        T items[PageSize];
        Page* next;
    };

    BSTObjectArena()
        : head(0), nextPage(&head), current(0), freePages(0), currAlloc(0), currFront(0), count(0) {}

    void RemoveHeadPage(bool bFreePages) {
        Page* next = head->next;
        if (head == current) {
            currAlloc = 0;
            currFront = 0;
            nextPage = &head;
            current = 0;
        } else {
            currFront = next->items;
        }
        if (bFreePages) {
            Alloc::Deallocate(head);
        } else {
            head->next = freePages;
            freePages = head;
        }
        head = next;
    }

    void ClearFront(bool bFreePages) {
        ++currFront;
        if (currFront >= &head->items[PageSize]) {
            RemoveHeadPage(bFreePages);
        }
        --count;
    }

    void Clear(bool bFreePages) {
        while (count != 0) {
            ClearFront(bFreePages);
        }
        while (head != 0) {
            RemoveHeadPage(bFreePages);
        }
        nextPage = &head;
        current = 0;
        currAlloc = 0;
        currFront = 0;
        if (bFreePages) {
            while (freePages != 0) {
                Page* next = freePages->next;
                Alloc::Deallocate(freePages);
                freePages = next;
            }
        }
    }

    template <class DstAlloc, uint32_t DstPageSize>
    void CopyTo(BSTObjectArena<T, DstAlloc, DstPageSize>& dst) const;

    Page* head;
    Page** nextPage;
    Page* current;
    Page* freePages;
    T* currAlloc;
    T* currFront;
    uint32_t count;
};

struct FinalizeObjectEntry {
    char data[0x10];
};

struct FinalizePartEntry {
    char data[0x08];
};

struct FinalizeDismembermentData {
    static void* operator new(size_t sz) { return MemoryManager::Instance().Allocate(sz, 0, false); }
    BSTObjectArena<FinalizeObjectEntry, BSTObjectArenaHeapAlloc, 16> objects;
    BSTObjectArena<FinalizePartEntry, BSTObjectArenaHeapAlloc, 16> parts;
    BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16> havokBodies;
};

struct BSTScatterTableDefaultKVStorage {};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    uint32_t pad04;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
struct BSTScatterTableKernel {
    struct NoOpPreviousValueFunctor {};

    template <class Functor>
    bool SetAt(
        typename Traits::EntryType* table,
        uint32_t hash,
        const typename Traits::KeyType& key,
        const typename Traits::ValueType& val,
        Functor& prevFunctor);
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::KeyType KeyType;
    typedef typename Traits::ValueType ValueType;
    typedef typename Traits::EntryType EntryType;

    uint32_t pad00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    EntryType* sentinel;
    uint64_t pad18;
    EntryType* entries;

    static uint32_t ComputeHash(const KeyType& key) {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, key.iBits, 0);
        return hash;
    }

    EntryType* FindEntry(const KeyType& key, uint32_t hash) const {
        EntryType* found = 0;
        if (entries) {
            EntryType* e = &entries[hash & (size - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return found;
    }

    bool GetAt(const KeyType& key, ValueType& outVal) const {
        EntryType* e = FindEntry(key, ComputeHash(key));
        if (e) {
            outVal = e->value;
            return true;
        }
        return false;
    }

    bool SetAt(const KeyType& key, const ValueType& val) {
        uint32_t hash = ComputeHash(key);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor prevFunctor;
        while (!BSTScatterTableKernel<Traits>::SetAt(entries, hash, key, val, prevFunctor)) {
            Rehash();
        }
        return true;
    }

    bool Contains(const KeyType& key) const { return QContainsKeyImpl(key); }

protected:
    bool QContainsKeyImpl(const KeyType& key) const;

private:
    void Rehash();
};

class BGSDismembermentManager {
public:
    typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
    typedef BSTScatterTableEntry<ObjectRefHandle, FinalizeDismembermentData*, BSTScatterTableDefaultKVStorage> FinalizeEntry;
    typedef BSTScatterTableTraits<
        ObjectRefHandle,
        FinalizeDismembermentData*,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<ObjectRefHandle>,
        BSTScatterTableHeapAllocator<FinalizeEntry>,
        8> FinalizeTraits;

    struct FinalizeMap {
        uint64_t pad00;
        BSTScatterTableBase<FinalizeTraits> table;
    };

    void AddFinalizeDismembermentPhysicsLoad(
        ObjectRefHandle actorHandle,
        BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>& havokBodies);

private:
    char pad00[0x8400];
    BSNonReentrantSpinLock FinalizeDismembermentMapLock;
    FinalizeMap FinalizeDismembermentMap;
};

// src: PC_PDB_2019 0x1402af6d0
void BGSDismembermentManager::AddFinalizeDismembermentPhysicsLoad(
    ObjectRefHandle actorHandle,
    BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>& havokBodies)
{
    FinalizeDismembermentData* found = 0;
    FinalizeDismembermentData* data;
    BSAutoLock<BSNonReentrantSpinLock> lock(FinalizeDismembermentMapLock);
    if (FinalizeDismembermentMap.table.Contains(actorHandle))
    {
        FinalizeDismembermentMap.table.GetAt(actorHandle, found);
        data = found;
    }
    else
    {
        data = new FinalizeDismembermentData();
        found = data;
        FinalizeDismembermentMap.table.SetAt(actorHandle, found);
    }
    BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>& dst = data->havokBodies;
    dst.Clear(true);
    havokBodies.CopyTo(dst);
}
}   // namespace f4m_1402af6d0

// @f4 0x1402afa50
namespace f4m_1402afa50 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

template <class T>
class BSTArray
{
public:
    ~BSTArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        CheckDelete(lCount);
    }

    void CheckDelete(const long& lCount)
    {
        if (lCount == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

class NiNode : public NiRefObject
{
};

class BSSubIndexTriShape;

// BSTArray<NiPointer<BSSubIndexTriShape> >: its destructor is out of line in the game.
class BSSubIndexTriShapePtrArray;
void FUN_1402bc4b0(BSSubIndexTriShapePtrArray* array);

class BSSubIndexTriShapePtrArray
{
public:
    ~BSSubIndexTriShapePtrArray() { FUN_1402bc4b0(this); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace BSDismember {
struct DismemberCSData;
}

struct DISMEMBERMENT_CREATION_DATA
{
    ~DISMEMBERMENT_CREATION_DATA();

    char creationData[0xA0];
};

class BGSDismembermentManager
{
public:
    struct DismemberState
    {
        ~DismemberState();

        DISMEMBERMENT_CREATION_DATA CreationData;
        BSTArray<BSDismember::DismemberCSData*> PostProcessShapeDataArray;
        BSSubIndexTriShapePtrArray PostProcessDecalArray;
        NiPointer<NiNode> spPrevLimb;
        NiNode* pLimbRoot;
    };
};

// src: PC_PDB_2019 0x1402afa50
BGSDismembermentManager::DismemberState::~DismemberState()
{
}
}   // namespace f4m_1402afa50
