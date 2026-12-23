// src/f4staging/f4blk_1401c0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include <Windows.h>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "NiPoint3.h"

// @f4 0x1401ca070
namespace f4m_1401ca070 {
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

struct AutoMemContext {
    uint32_t oldContext;
    explicit AutoMemContext(uint32_t ctx) : oldContext(DAT_146a8c9c0) { DAT_146a8c9c0 = ctx; }
    ~AutoMemContext() { DAT_146a8c9c0 = oldContext; }
};

class BSClonePools {
public:
    class ClonePool;

    struct PoolEntry {
        uint64_t key;
        ClonePool* value;
        PoolEntry* next;
    };

    struct PoolMap {
        uint64_t pad00;
        uint32_t pad08;
        uint32_t size;
        uint32_t freeCount;
        uint32_t lastFree;
        PoolEntry* sentinel;
        uint64_t pad20;
        PoolEntry* entries;

        struct Iterator {
            PoolEntry* cur;
            PoolEntry* end;

            Iterator() : cur(0), end(0) {}
            Iterator(PoolEntry* c, PoolEntry* e) : cur(c), end(e) {}

            Iterator& operator++() {
                do {
                    ++cur;
                } while (cur < end && !cur->next);
                return *this;
            }

            bool operator!=(const Iterator& o) const { return cur != o.cur; }
        };

        Iterator Begin() const {
            Iterator it;
            if (entries) {
                it.cur = entries;
                it.end = entries + size;
                bool found = false;
                while (!found && it.cur < it.end) {
                    if (it.cur->next) {
                        found = true;
                    } else {
                        ++it.cur;
                    }
                }
            }
            return it;
        }

        Iterator End() const {
            if (entries) {
                return Iterator(entries + size, entries + size);
            }
            return Iterator(0, 0);
        }
    };

    struct UpdateFunctor {
        uint32_t FUN_1401caaa0(uint64_t key, ClonePool*& pool);
    };

    void Update();

private:
    uint64_t pad00;
    PoolMap pools;
    BSNonReentrantSpinLock lock;
};

// src: PC_PDB_2019 0x1401ca070
void BSClonePools::Update()
{
    AutoMemContext ctx(0x6a);
    BSAutoLock<BSNonReentrantSpinLock> guard(lock);
    UpdateFunctor fn;
    uint32_t res = 1;
    for (PoolMap::Iterator it = pools.Begin(), end = pools.End(); it != end && res == 1; ++it)
    {
        res = fn.FUN_1401caaa0(it.cur->key, it.cur->value);
    }
}
}   // namespace f4m_1401ca070

// @f4 0x1401ca1b0
namespace f4m_1401ca1b0 {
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

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned value) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = value;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
class MemoryManager;
extern void FUN_141b10830(unsigned int &aiCRC, unsigned __int64 auiData,
                          unsigned int aInitialValue);
template <class T> struct BSTSmartPointerIntrusiveRefCount {
  static void Release(T *);
};
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize,
                           unsigned int auiAlignment, bool abAlignmentRequired);
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  long refCount;
};
template <class T> class NiPointer {
public:
  T *ptr;
  ~NiPointer() {
    if (ptr && !_InterlockedDecrement(&ptr->refCount))
      ptr->DeleteThis();
  }
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  ~BSTArray();
};

template <class T, template <class> class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer(const BSTSmartPointer &p) : ptr(p.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~BSTSmartPointer() { Policy<T>::Release(ptr); }
  void assign(T *p) {
    T *old = ptr;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      ptr = p;
      Policy<T>::Release(old);
    }
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &p) {
    if (ptr != p.ptr) {
      BSTSmartPointer copy(p);
      T *old = ptr;
      ptr = copy.ptr;
      copy.ptr = old;
    }
    return *this;
  }
  BSTSmartPointer &operator=(T *p) {
    assign(p);
    return *this;
  }
  T *operator->() const { return ptr; }
};

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S> struct BSTScatterTableEntry {
  K key;
  V pool;
  BSTScatterTableEntry *next;
  BSTScatterTableEntry(const K &k, const V &value, BSTScatterTableEntry *n)
      : key(k), pool(value), next(n) {}
  void Init(const K &k, const V &value, BSTScatterTableEntry *n) {
    new (this) BSTScatterTableEntry(k, value, n);
  }
};
template <class K, class V, class S, class H, class A, unsigned N>
struct BSTScatterTableTraits {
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
  static unsigned Hash(size_t key) {
    unsigned hash;
    FUN_141b10830(hash, key, 0);
    return hash;
  }
  Entry *GetNewEntry(Entry *);
  __forceinline bool find(size_t key, Entry *&found) const {
    unsigned hash = Hash(key);
    found = 0;
    if (entries) {
      Entry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found != 0;
  }
  __forceinline bool get(size_t key, V &pool) const {
    Entry *entry;
    bool found = find(key, entry);
    if (found)
      pool = entry->pool;
    return found;
  }

  template <class Previous>
  bool SetAt(Entry *table, unsigned hash, const size_t &key, const V &value,
             Previous &previous) {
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
        entry->pool = value;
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

public:
  __forceinline void set(const size_t &key,
                         const typename Traits::Value &value) {
    unsigned hash = Kernel::Hash(key);
    typename Kernel::NoOpPreviousValueFunctor previous;
    while (!this->SetAt(this->entries, hash, key, value, previous))
      Rehash();
  }
};
class BSClonePools {
public:
  class ClonePool;
  typedef BSTSmartPointer<ClonePool, BSTSmartPointerIntrusiveRefCount> PoolPtr;
  typedef BSTScatterTableEntry<size_t, PoolPtr, BSTScatterTableDefaultKVStorage>
      Entry;
  typedef BSTScatterTableTraits<size_t, PoolPtr,
                                BSTScatterTableDefaultKVStorage,
                                BSTScatterTableDefaultHashPolicy<size_t>,
                                BSTScatterTableHeapAllocator<Entry>, 8>
      Traits;
  typedef BSTScatterTableBase<Traits> Table;
  char singleton[8];
  struct {
    char policy[8];
    Table table;
  } Pools;
  BSNonReentrantSpinLock Lock;
  void MakeClones(NiAVObject *apKey, unsigned auiCloneCount);
};
class BSClonePools::ClonePool {
public:
  long refCount;
  BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> AvailableClones,
      UsedClones;
  NiPointer<NiAVObject> spBaseObject;
  unsigned uiDesiredClones;
  ClonePool(NiAVObject *, unsigned);
  static void *operator new(size_t n) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), n, 0,
                         false);
  }
};
// src: PC_PDB_2019 0x1401ca1b0
void BSClonePools::MakeClones(NiAVObject *apKey, unsigned auiCloneCount) {
  if (apKey && auiCloneCount) {
    MemoryContext context(106);
    QueueGuard guard(Lock);
    size_t poolKey = reinterpret_cast<size_t>(apKey);
    PoolPtr sppool;
    if (Pools.table.get(poolKey, sppool))
      sppool->uiDesiredClones += auiCloneCount;
    else {
      sppool = new ClonePool(apKey, auiCloneCount);
      Pools.table.set(poolKey, sppool);
    }
  }
}
}   // namespace f4m_1401ca1b0

// @f4 0x1401caaa0
namespace f4m_1401caaa0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1401caaa0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class NiCloningProcess;

// The base of every scene object.  src: PC_PDB_2019 NiObject (base NiRefObject: refcount at 0x08)
class NiObject {
public:
    virtual ~NiObject();

    NiObject* Clone(NiCloningProcess& arCloning);
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }

    uint32_t m_uiRefCount;
};

// Holds a reference to a NiObject.  src: PC_PDB_2019 NiPointer<NiObject>
class Unknown1401caaa0ObjectPtr {
public:
    Unknown1401caaa0ObjectPtr(NiObject* apObject) : m_pObject(apObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    NiObject* m_pObject;
};

// A BSTArray<NiPointer<NiObject> >.
class Unknown1401caaa0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(NiObject* apObject)
    {
        Unknown1401caaa0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1401caaa0ObjectPtr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown1401caaa0ObjectPtr*>(data) + index) Unknown1401caaa0ObjectPtr(apObject);
        }
    }
};

// The empty-chain markers of the two cloning tables.
extern const uint32_t DAT_1436d8ca8;
extern const uint32_t DAT_1436d8cac;

// The default copy type and name suffix of a clone.  src: PC_PDB_2019 NiObjectNET
extern int32_t DAT_145c08ea0;
extern char DAT_1438488fc;

// The scatter table of a BSTHashMap.  src: PC_PDB_2019 BSTScatterTableBase
struct Unknown1401caaa0Table {
    explicit Unknown1401caaa0Table(const void* apSentinel) : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(apSentinel), pEntries(nullptr) {}

    uint32_t unk00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    void* pAllocator;
    void* pEntries;
};

// src: f4decomp_symbols.json (~BSTScatterTableBase<NiObject*,NiObject*> and ~BSTScatterTableBase<NiObject*,bool>)
void FUN_140195230(Unknown1401caaa0Table* apTable) throw();
void FUN_1401952f0(Unknown1401caaa0Table* apTable) throw();

// src: PC_PDB_2019 BSTHashMap<NiObject*,NiObject*,NiCloningProcess::TableType>
struct Unknown1401caaa0CloneMap {
    Unknown1401caaa0CloneMap() : kTable(&DAT_1436d8ca8) {}
    ~Unknown1401caaa0CloneMap() { FUN_140195230(&kTable); }

    uint64_t unk00;
    Unknown1401caaa0Table kTable;
};

// src: PC_PDB_2019 BSTHashMap<NiObject*,bool,NiCloningProcess::TableType>
struct Unknown1401caaa0ProcessMap {
    Unknown1401caaa0ProcessMap() : kTable(&DAT_1436d8cac) {}
    ~Unknown1401caaa0ProcessMap() { FUN_1401952f0(&kTable); }

    uint64_t unk00;
    Unknown1401caaa0Table kTable;
};

// The state of one cloning.  src: PC_PDB_2019 NiCloningProcess
class NiCloningProcess {
public:
    NiCloningProcess() : m_eCopyType(DAT_145c08ea0), m_cAppendChar(DAT_1438488fc) { Scale.x = Scale.y = Scale.z = 1.0f; }

    Unknown1401caaa0CloneMap m_kCloneMap;
    Unknown1401caaa0ProcessMap m_kProcessMap;
    int32_t m_eCopyType;
    char m_cAppendChar;
    NiPoint3 Scale;
};

// A pool of clones of one object.
class Unknown1401caaa0Pool {
public:
    uint64_t unk00;
    Unknown1401caaa0Array kAvailable;
    Unknown1401caaa0Array kInUse;
    NiObject* spSource;
    uint32_t uiPoolSize;
};

// Holds a reference to a pool.  src: PC_PDB_2019 BSTSmartPointer
struct Unknown1401caaa0PoolPtr {
    Unknown1401caaa0Pool* operator->() const { return pObject; }

    Unknown1401caaa0Pool* pObject;
};

class Unknown1401caaa0Key;

// The lambda that fills a clone pool up to its size.  src: PC_PDB_2019 0x1401caaa0 (a lambda's operator())
struct Unknown1401caaa0Lambda {
    uint32_t FUN_1401caaa0(const Unknown1401caaa0Key& akKey, const Unknown1401caaa0PoolPtr& aspPool) const;
};

uint32_t Unknown1401caaa0Lambda::FUN_1401caaa0(const Unknown1401caaa0Key&, const Unknown1401caaa0PoolPtr& aspPool) const
{
    uint32_t uiCount = aspPool->kInUse.size + aspPool->kAvailable.size;
    while (uiCount < aspPool->uiPoolSize) {
        NiCloningProcess kCloning;
        Unknown1401caaa0Pool* pPool = aspPool.pObject;
        pPool->kAvailable.Add(pPool->spSource->Clone(kCloning));
        ++uiCount;
    }
    return 1;
}
}   // namespace f4m_1401caaa0

// @f4 0x1401cafe0
namespace f4m_1401cafe0 {
extern void FUN_140173900(void* p);
extern void FUN_141b0f450(void* mgr, uint32_t* initState);
extern void FUN_141b0f2e0(void* mgr, void* ptr, bool aligned);

extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

__forceinline void BSFree_1401cafe0(void* p) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, p, false);
}

struct NiObj_1401cafe0 {
    virtual ~NiObj_1401cafe0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_1401cafe0 {
    NiObj_1401cafe0* ptr;
    __forceinline ~NiPtr_1401cafe0() {
        NiObj_1401cafe0* p = ptr;
        if (p) {
            long c = _InterlockedDecrement(&p->refCount);
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }
};

struct SubList_1401cafe0 {
    uint8_t unk00[0x18];
    __forceinline ~SubList_1401cafe0() {
        FUN_140173900(this);
    }
};

struct ClonePool_1401cafe0 {
    volatile long refCount;
    uint32_t unk04;
    SubList_1401cafe0 listA;
    SubList_1401cafe0 listB;
    NiPtr_1401cafe0 niObj;
};

struct SmartPtr_1401cafe0 {
    ClonePool_1401cafe0* ptr;
    __forceinline ~SmartPtr_1401cafe0() {
        ClonePool_1401cafe0* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->~ClonePool_1401cafe0();
            BSFree_1401cafe0(p);
        }
    }
};

struct ScatterEntry_1401cafe0 {
    uint64_t key;
    SmartPtr_1401cafe0 value;
    ScatterEntry_1401cafe0* next;
    __forceinline ~ScatterEntry_1401cafe0() {
        next = 0;
    }
};

typedef void (*Callback_1401cafe0)(const uint64_t&, const SmartPtr_1401cafe0&);

struct ScatterTableBase_1401cafe0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1401cafe0* sentinel;
    uint64_t unk18;
    ScatterEntry_1401cafe0* entries;

    void KillTable(Callback_1401cafe0 fn, bool freeMem);
};

// src: PC_PDB_2019 0x1401cafe0
void ScatterTableBase_1401cafe0::KillTable(Callback_1401cafe0 fn, bool freeMem) {
    ScatterEntry_1401cafe0* cur = entries;
    if (cur) {
        uint32_t rem = capacity;
        while (rem) {
            --rem;
            if (cur->next) {
                fn(cur->key, cur->value);
                cur->~ScatterEntry_1401cafe0();
            }
            ++cur;
        }
        if (freeMem) {
            BSFree_1401cafe0(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    lastFreeIndex = capacity;
}
}   // namespace f4m_1401cafe0
