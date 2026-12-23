// src/f4staging/f4blk_1427a0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <new>
#include "BSTArray_inst.h"
#include "BSNonReentrantSpinLock.h"
#include "BSTSingletonSDM.h"

// @f4 0x1427af040
namespace f4m_1427af040 {
namespace BSPrecomputedVisibility { class TomeCollection; }

class MemoryManager {
    friend class BSPrecomputedVisibility::TomeCollection;

protected:
    static void UpdateInitState(char* a_manager, uint32_t* a_state);

public:
    void Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern bool DAT_14671ec32;

namespace BSPrecomputedVisibility {
class TomeCollection {
public:
    ~TomeCollection();
    void operator delete(void* a_memory)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(a_memory, false);
    }

    volatile long refCount;   // +0x00
    uint32_t pad04;
    void* tomes;              // +0x08
};
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& a_other);
    void Reset()
    {
        T* old = ptr;
        if (old) {
            ptr = 0;
            if (_InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
    }

    T* ptr;
};

typedef BSTSmartPointer<BSPrecomputedVisibility::TomeCollection, BSTSmartPointerIntrusiveRefCount> TomePointer_1427af040;

namespace BSPrecomputedVisibility {
class MultiCellVisibilityData {
public:
    void TrySwapTomes();


    uint8_t unk000[0x30];
    BSSpinLock lock;                  // +0x30
    uint8_t unk038[0xe0 - 0x38];
    TomePointer_1427af040 tomes;      // +0xe0
    TomePointer_1427af040 pending;    // +0xe8
    uint8_t unk0f0[0x10];
    uint32_t busy;                    // +0x100
};
}

// src: PC_PDB_2019 0x1427af040
// When idle: takes the pending tome collection if it has tomes (under the lock) and flags the change.
void BSPrecomputedVisibility::MultiCellVisibilityData::TrySwapTomes()
{
    if (busy == 0) {
        BSAutoLock<BSSpinLock> guard(lock);
        if (pending.ptr && pending.ptr->tomes) {
            tomes = pending;
            TomeCollection* old = pending.ptr;
            if (old) {
                pending.ptr = 0;
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    delete old;
                }
            }
            DAT_14671ec32 = true;
        }
    }
}
}   // namespace f4m_1427af040

// @f4 0x1427af460
namespace f4m_1427af460 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

extern __declspec(thread) int32_t DAT_146a8c9c0;

struct MemoryContextGuard {
    int32_t previousContext;

    explicit MemoryContextGuard(int32_t context) {
        previousContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    ~MemoryContextGuard() {
        DAT_146a8c9c0 = previousContext;
    }
};

class NiAVObject : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer(T* object = 0) : m_pObject(object) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject) {
        T* object = m_pObject;
        if (object) {
            object->IncRefCount();
        }
        m_pObject = object;
    }

    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* object) {
        if (m_pObject != object) {
            if (object) {
                object->IncRefCount();
            }
            if (m_pObject) {
                m_pObject->DecRefCount();
            }
            m_pObject = object;
        }
        return *this;
    }

    T* m_pObject;
};

struct SpinWait {
    uint32_t uiSleepCount;

    SpinWait() : uiSleepCount(0) {}

    void Wait() {
        if (uiSleepCount < 10000) {
            ++uiSleepCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    void Lock() {
        SpinWait spinWait;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
            spinWait.Wait();
        }
        _mm_mfence();
    }

    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

    long uiLock;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Add(const T& item) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFFu) {
            T* slot = reinterpret_cast<T*>(data) + index;
            if (slot) {
                new (slot) T(item);
            }
        }
    }
};

struct BSCriticalSectionPlaceholder {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    uint64_t q3;
    uint64_t q4;
};

struct BitBufferPlaceholder {
    uint64_t q0;
    uint64_t q1;
};

struct BSTSetPlaceholder {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    uint64_t q3;
    uint64_t q4;
    uint64_t q5;
};

namespace BSPrecomputedVisibility {

class MultiCellVisibilityData {
public:
    struct PendingDynamicObjectUpdate {
        NiPointer<NiAVObject> sp3D;
        bool bUnregister;

        PendingDynamicObjectUpdate(NiAVObject* object, bool unregister)
            : sp3D(object)
            , bUnregister(unregister) {
        }
    };

    void RegisterDynamicObject(NiAVObject* ap3D);

    uint64_t singletonPad;
    BSCriticalSectionPlaceholder kUpdateAllLock;
    BSSpinLock kUpdateTomeLock;
    BSNonReentrantSpinLock kUpdateDynamicLock;
    uint32_t lockPad;
    uint64_t QueryDoneEvent;
    void* pQueryJobList;
    uint64_t ShadowQueryDoneEvent;
    void* pShadowQueryJobList;
    BitBufferPlaceholder DuplicateMask;
    BSTArray<uint64_t> ActiveCellVisibilityDataA;
    BSTSetPlaceholder DynamicObjectsA;
    BSTArray<PendingDynamicObjectUpdate> PendingDynamicObjectUpdatesA;
};

// src: PC_PDB_2019 0x1427af460
void MultiCellVisibilityData::RegisterDynamicObject(NiAVObject* ap3D) {
    MemoryContextGuard memoryContext(0x27);
    if (ap3D) {
        PendingDynamicObjectUpdate update(ap3D, false);
        BSAutoLock<BSNonReentrantSpinLock> lock(kUpdateDynamicLock);
        PendingDynamicObjectUpdatesA.Add(update);
    }
}

}
}   // namespace f4m_1427af460

// @f4 0x1427af590
namespace f4m_1427af590 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

extern __declspec(thread) int32_t DAT_146a8c9c0;

struct MemoryContextGuard {
    int32_t previousContext;

    explicit MemoryContextGuard(int32_t context) {
        previousContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    ~MemoryContextGuard() {
        DAT_146a8c9c0 = previousContext;
    }
};

class NiAVObject : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer(T* object = 0) : m_pObject(object) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject) {
        T* object = m_pObject;
        if (object) {
            object->IncRefCount();
        }
        m_pObject = object;
    }

    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* object) {
        if (m_pObject != object) {
            if (object) {
                object->IncRefCount();
            }
            if (m_pObject) {
                m_pObject->DecRefCount();
            }
            m_pObject = object;
        }
        return *this;
    }

    T* m_pObject;
};

struct SpinWait {
    uint32_t uiSleepCount;

    SpinWait() : uiSleepCount(0) {}

    void Wait() {
        if (uiSleepCount < 10000) {
            ++uiSleepCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    void Lock() {
        SpinWait spinWait;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
            spinWait.Wait();
        }
        _mm_mfence();
    }

    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

    volatile long uiLock;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Add(const T& item) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFFu) {
            T* slot = reinterpret_cast<T*>(data) + index;
            if (slot) {
                new (slot) T(item);
            }
        }
    }
};

struct BSCriticalSectionPlaceholder {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    uint64_t q3;
    uint64_t q4;
};

struct BitBufferPlaceholder {
    uint64_t q0;
    uint64_t q1;
};

struct BSTSetPlaceholder {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    uint64_t q3;
    uint64_t q4;
    uint64_t q5;
};

namespace BSPrecomputedVisibility {

class MultiCellVisibilityData {
public:
    struct PendingDynamicObjectUpdate {
        NiPointer<NiAVObject> sp3D;
        bool bUnregister;

        PendingDynamicObjectUpdate(NiAVObject* object, bool unregister)
            : sp3D(object)
            , bUnregister(unregister) {
        }
    };

    void UnregisterDynamicObject(NiAVObject* ap3D);

    uint64_t singletonPad;
    BSCriticalSectionPlaceholder kUpdateAllLock;
    BSSpinLock kUpdateTomeLock;
    BSNonReentrantSpinLock kUpdateDynamicLock;
    uint32_t lockPad;
    uint64_t QueryDoneEvent;
    void* pQueryJobList;
    uint64_t ShadowQueryDoneEvent;
    void* pShadowQueryJobList;
    BitBufferPlaceholder DuplicateMask;
    BSTArray<uint64_t> ActiveCellVisibilityDataA;
    BSTSetPlaceholder DynamicObjectsA;
    BSTArray<PendingDynamicObjectUpdate> PendingDynamicObjectUpdatesA;
};

// src: PC_PDB_2019 0x1427af590
void MultiCellVisibilityData::UnregisterDynamicObject(NiAVObject* ap3D) {
    MemoryContextGuard memoryContext(0x27);
    if (ap3D) {
        PendingDynamicObjectUpdate update(ap3D, true);
        BSAutoLock<BSNonReentrantSpinLock> lock(kUpdateDynamicLock);
        PendingDynamicObjectUpdatesA.Add(update);
    }
}

}
}   // namespace f4m_1427af590

// @f4 0x1427af6c0
namespace f4m_1427af6c0 {
struct CRITICAL_SECTION {
  void *debug;
  long count, recursion;
  void *owner;
  void *semaphore;
  size_t spin;
};
extern "C" __declspec(dllimport) void EnterCriticalSection(CRITICAL_SECTION *);
extern "C" __declspec(dllimport) void LeaveCriticalSection(CRITICAL_SECTION *);
extern "C" __declspec(dllimport) void Sleep(unsigned long);

extern __declspec(thread) unsigned DAT_146a8c9c0;
namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}
// Rehash takes the table base following the set policy.
struct DynamicSetTable;
extern void FUN_1427b5ba0(DynamicSetTable *self);
template <class T> class NiPointer {
public:
  T *m_pObject;
  template <class U> NiPointer(const NiPointer<U> &src) : m_pObject(src.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  operator T *() const { return m_pObject; }
};

class NiObjectGarbage {
public:
  static bool Add(const NiPointer<NiRefObject> &apObject);
};

struct BSCriticalSection {
  CRITICAL_SECTION section;
  void Lock() { EnterCriticalSection(&section); }
  void Unlock() { LeaveCriticalSection(&section); }
};
template <class T> struct DynamicLockPolicy {
  static void Lock(T &lock) {
    unsigned attempts = 0;
    while (_InterlockedCompareExchange(reinterpret_cast<long *>(&lock.uiLock), 1, 0)) {
      if (attempts < 10000) {
        ++attempts;
        Sleep(0);
      } else
        Sleep(1);
    }
    _mm_mfence();
  }
  static void Unlock(T &lock) {
    _mm_mfence();
    _InterlockedExchange(reinterpret_cast<long *>(&lock.uiLock), 0);
  }
};

class NiAVObject : public NiRefObject {};

struct DynamicSetTable {
  struct Entry {
    NiAVObject *value;
    Entry *next;
    bool Equals(NiAVObject *key) const { return value == key; }
    bool IsFree() const { return next == 0; }
    __forceinline void Init(NiAVObject *obj, Entry *link) {
      value = obj;
      next = link;
    }
  };
  unsigned policy, capacity, freeCount, freeOffset;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  static unsigned Hash(NiAVObject *const &key) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(key), 0);
    return crc;
  }
  __forceinline void Erase(NiAVObject *key) {
    unsigned hash = Hash(key);
    if (!entries)
      return;
    Entry *current = entries + (hash & (capacity - 1));
    if (current->IsFree())
      return;
    Entry *previous = 0;
    do {
      if (current->Equals(key)) {
        Entry *next = current->next;
        if (next == sentinel) {
          if (previous)
            previous->next = sentinel;
          current->next = 0;
        } else {
          current->next = 0;
          memcpy_s(current, sizeof(Entry), next, sizeof(Entry));
          next->next = 0;
        }
        ++freeCount;
        return;
      }
      previous = current;
      current = current->next;
    } while (current != sentinel);
  }
  __forceinline Entry *GetNewEntry(Entry *table, unsigned mask) {
    Entry *vacant = 0;
    unsigned available = freeCount;
    if (!available)
      return 0;
    // The probe advances the shared offset before testing the slot.
    unsigned cursor = freeOffset;
    do {
      freeOffset = (cursor - 1) & mask;
      cursor = freeOffset;
      Entry *probe = table + freeOffset;
      if (probe->IsFree())
        vacant = probe;
    } while (!vacant);
    freeCount = available - 1;
    return vacant;
  }
  __forceinline bool SetAt(Entry *table, unsigned hash, NiAVObject *key) {
    if (!table)
      return false;
    Entry *home = table + (hash & (capacity - 1));
    if (home->IsFree()) {
      home->Init(key, sentinel);
      --freeCount;
      return true;
    }
    Entry *current = home;
    do {
      if (current->Equals(key))
        return true;
      current = current->next;
    } while (current != sentinel);
    Entry *vacant = GetNewEntry(table, capacity - 1);
    if (!vacant)
      return false;
    Entry *owner = table + (Hash(home->value) & (capacity - 1));
    if (home == owner) {
      vacant->Init(key, home->next);
      home->next = vacant;
    } else {
      while (owner->next != home)
        owner = owner->next;
      memcpy_s(vacant, sizeof(Entry), home, sizeof(Entry));
      owner->next = vacant;
      home->Init(key, sentinel);
    }
    return true;
  }
  __forceinline void Insert(NiAVObject *const &input) {
    // Keep the same key reference through hashing and any rehash retries.
    NiAVObject *const &key = input;
    unsigned hash = Hash(key);
    while (!SetAt(entries, hash, key))
      FUN_1427b5ba0(this);
  }
};
namespace BSPrecomputedVisibility {
struct AutoMemContext {
  unsigned previous;
  AutoMemContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 39; }
  ~AutoMemContext() { DAT_146a8c9c0 = previous; }
};

struct MultiCellVisibilityData
    : BSTSingletonSDM<MultiCellVisibilityData, BSTSingletonSDMOpStaticBuffer> {
  struct BuildResult {
    char collection[40];
    unsigned error;
  };

  struct TomeCollectionBuildTask {
    virtual ~TomeCollectionBuildTask();
    char taskData[40];
    long refCount;
    enum State { Completed = 5, Cancelled = 6 };
    unsigned state;
    void *collection;
    BuildResult *result;
  };

  struct PendingDynamicObjectUpdate {
    NiPointer<NiAVObject> object;
    bool remove;
  };

  struct IteratorBase {
    ~IteratorBase() {}
  };

  struct UpdateIterator : IteratorBase {
    PendingDynamicObjectUpdate *value;
    explicit UpdateIterator(PendingDynamicObjectUpdate *p) : value(p) {}
    bool operator!=(const UpdateIterator &rhs) const { return value != rhs.value; }
    UpdateIterator &operator++() {
      ++value;
      return *this;
    }
    PendingDynamicObjectUpdate &operator*() const { return *value; }
  };

  struct UpdateArray : BSTArray<PendingDynamicObjectUpdate, BSTArrayHeapAllocator> {
    UpdateIterator begin() const {
      return UpdateIterator(size == 0 ? 0 : static_cast<PendingDynamicObjectUpdate *>(data));
    }
    UpdateIterator end() const {
      return UpdateIterator(size == 0 ? 0 : static_cast<PendingDynamicObjectUpdate *>(data) + size);
    }
    void Clear() {
      PendingDynamicObjectUpdate *item = static_cast<PendingDynamicObjectUpdate *>(data);
      if (item) {
        unsigned count = size;
        if (count) {
          size_t remaining = count;
          do {
            item->~PendingDynamicObjectUpdate();
            ++item;
          } while (--remaining);
        }
        Deallocate();
        size = 0;
      }
    }
  };

  BSCriticalSection kUpdateAllLock;
  BSSpinLock kUpdateTomeLock;
  BSNonReentrantSpinLock kUpdateDynamicLock;
  void *QueryDoneEvent;
  void *pQueryJobList;
  void *ShadowQueryDoneEvent;
  void *pShadowQueryJobList;
  struct {
    void *data;
    unsigned capacity;
  } DuplicateMask;
  struct CellVisibilityDataRecord;
  BSTArray<CellVisibilityDataRecord, BSTArrayHeapAllocator> ActiveCellVisibilityDataA;
  // DynamicObjectsA stores its set policy immediately before the table base.
  void *setPolicy;
  DynamicSetTable DynamicObjectsA;
  UpdateArray PendingDynamicObjectUpdatesA;
  TomeCollectionBuildTask *spTomeCollectionBuildTask;
  void *pSingleCellUmbraTome;
  void *spUmbraTomeCollection;
  void *spPendingUmbraTomeCollection;
  void *pShadowCuller;
  void *pRainCuller;
  unsigned CurrentQueryMode;
  bool bIsPaused, bNeedsBuild;

  __forceinline void DiscardTask() {
    TomeCollectionBuildTask *old = spTomeCollectionBuildTask;
    spTomeCollectionBuildTask = 0;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
    bNeedsBuild = true;
  }
private:
  void StageTomeBuildJobResult();
  void SubmitTomeCollectionBuildJob(bool aBuildImmediately);
public:
  void TrySwapTomes();
  void Update(bool abImmediate);
};

// src: PC_PDB_2019 0x1427af6c0
void MultiCellVisibilityData::Update(bool abImmediate) {
  AutoMemContext context;
  if (!bIsPaused) {
    BSAutoLock<BSCriticalSection> all(kUpdateAllLock);
    {
      BSAutoLock<BSNonReentrantSpinLock, DynamicLockPolicy> dynamic(kUpdateDynamicLock);
      for (auto &update : PendingDynamicObjectUpdatesA) {
        if (update.remove)
          DynamicObjectsA.Erase(update.object);
        else
          DynamicObjectsA.Insert(update.object);
        NiObjectGarbage::Add(update.object);
      }
      PendingDynamicObjectUpdatesA.Clear();
    }
    if (!spPendingUmbraTomeCollection) {
      TomeCollectionBuildTask *task = spTomeCollectionBuildTask;
      if (task) {
        if (task->state == TomeCollectionBuildTask::Completed) {
          if (!task->result->error)
            StageTomeBuildJobResult();
          else
            DiscardTask();
        } else if (task->state == TomeCollectionBuildTask::Cancelled)
          DiscardTask();
      } else if (bNeedsBuild) {
        SubmitTomeCollectionBuildJob(abImmediate);
        bNeedsBuild = false;
      }
    }
    if (spPendingUmbraTomeCollection)
      TrySwapTomes();
  }
}
} // namespace BSPrecomputedVisibility
}   // namespace f4m_1427af6c0
