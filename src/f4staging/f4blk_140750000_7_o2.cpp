// src/f4staging/f4blk_140750000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>
#include <new>

// @f4 0x1407571c0
namespace f4m_1407571c0 {
// Private layouts until the shared headers define them.
struct TESObjectREFR {
    char pad[16];
    uint32_t flags;
    uint32_t formID;
    bool IsDisabled() const { return (flags >> 11) & 1; }
    bool IsDeleted() const { return (flags >> 5) & 1; }
};

struct BSReadWriteLock {
    void LockForWrite();
    void UnlockWrite();
};

struct RefArray {
    void* data;
    uint32_t capacity;
    uint32_t size;
};

struct NavMeshObstacleManager {
    bool bUpdateAllObstacles;
    char pad[55];
    RefArray QueuedRefsToAddA;
    void AddObstacleForReference(TESObjectREFR* apRef);
};

extern BSReadWriteLock DAT_145a06010;  // UpdateLock
uint32_t FUN_14021ef30(RefArray* arr, TESObjectREFR* const* item);  // AddUnique<TESObjectREFR*>

// src: PC_PDB_2019 0x1407571c0
void NavMeshObstacleManager::AddObstacleForReference(TESObjectREFR* apRef)
{
    if (apRef && !apRef->IsDisabled() && !apRef->IsDeleted() && apRef->formID) {
        uint32_t saved = DAT_146a8c9c0;
        DAT_146a8c9c0 = 75;
        DAT_145a06010.LockForWrite();
        FUN_14021ef30(&QueuedRefsToAddA, &apRef);
        DAT_145a06010.UnlockWrite();
        DAT_146a8c9c0 = saved;
    }
}
}   // namespace f4m_1407571c0

// @f4 0x140757260
namespace f4m_140757260 {
class TESObjectREFR {
public:
  char formData[0x14];
  unsigned formID;
};
class bhkNPCollisionObject;

class BSReadWriteLock {
public:
  void LockForWrite() throw();
  void UnlockWrite() throw();
};
struct BSAutoWriteLock {
  BSReadWriteLock *lock;
  explicit BSAutoWriteLock(BSReadWriteLock &arLock) throw() : lock(&arLock) { lock->LockForWrite(); }
  ~BSAutoWriteLock() throw() { lock->UnlockWrite(); }
};
extern BSReadWriteLock DAT_145a06010;
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContextScope {
  unsigned previous;
  explicit MemoryContextScope(unsigned context) throw() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
  ~MemoryContextScope() throw() { DAT_146a8c9c0 = previous; }
};

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long refCount;
  void DecRefCount() throw() {
    if (!_InterlockedDecrement(&refCount))
      DeleteThis();
  }
};
template <class T> struct NiPointer {
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
  void Set(T *next) throw() {
    if (ptr != next) {
      T *old = ptr;
      ptr = next;
      if (next)
        _InterlockedIncrement(&next->refCount);
      if (old)
        old->DecRefCount();
    }
  }
  T *operator->() const throw() { return ptr; }
};

struct BSNavmeshObstacleData;
struct ObstacleCollisionData {
  char data[0x10];
  const bhkNPCollisionObject *pCollisionObject;
};
class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
  char refData[0x4];
  ObstacleCollisionData **ObstacleA;
  unsigned capacity;
  char pad[4];
  unsigned size;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned i) throw() { return static_cast<T *>(data)[i]; }
  void RemoveFast(unsigned index) throw() {
    unsigned count = size - index - 1;
    if (count > 1) count = 1;
    MoveItems(data, index, size - count, count, sizeof(T));
    --size;
  }
  unsigned Find(const T &item) const throw() {
    unsigned index = -1;
    for (unsigned i = 0; i < size && index == -1; ++i)
      if (static_cast<T *>(data)[i] == item)
        index = i;
    return index;
  }
  void Add(const T &item) throw() {
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    unsigned index = AddUninitialized(functor, capacity, sizeof(T));
    if (index != -1)
      new (&(*this)[index]) T(item);
  }
};

extern void FUN_141b107a0(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue) throw();
template <class K, class V> class ObstacleTable {
  struct Entry {
    K key;
    V value;
    Entry *next;
  };
  char policy[12];
  unsigned capacity;
  unsigned freeCount, freeOffset;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

public:
  bool GetAt(const K &key, V &out) throw() {
    unsigned crc;
    FUN_141b107a0(crc, key, 0);
    Entry *found = 0;
    if (entries) {
      Entry *entry = &entries[crc & (capacity - 1)];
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
    bool success = found != 0;
    if (success)
      out.Set(found->value.ptr);
    return success;
  }
};

template <class T, class A, class U>
bool RemoveFirstEqualFast(BSTArray<T, A> &arArray, const U &arValue) throw() {
  unsigned index = arArray.Find(arValue);
  if (index != -1)
    arArray.RemoveFast(index);
  return index != -1;
}

class NavMeshObstacleManager {
  char state[8];
  ObstacleTable<unsigned, NiPointer<BSNavmeshReferenceObstacleArray> > FormIDMap;
  BSTArray<TESObjectREFR *> QueuedRefsToAddA;
  BSTArray<unsigned> QueuedRefsToRemoveA;

  void RemoveActivationListener(const bhkNPCollisionObject *apColObj) throw();

public:
  void RemoveObstacleForReference(TESObjectREFR *apRef);
};

// src: PC_PDB_2019 0x140757260
void NavMeshObstacleManager::RemoveObstacleForReference(TESObjectREFR *apRef) {
  if (!apRef)
    return;
  BSAutoWriteLock lock(DAT_145a06010);
  MemoryContextScope scope(0x4b);
  RemoveFirstEqualFast(QueuedRefsToAddA, apRef);
  unsigned formID = apRef->formID;
  if (QueuedRefsToRemoveA.Find(formID) == -1) {
    NiPointer<BSNavmeshReferenceObstacleArray> spArray;
    if (FormIDMap.GetAt(formID, spArray)) {
      for (unsigned i = 0; i < spArray->size; ++i)
        RemoveActivationListener(spArray->ObstacleA[i]->pCollisionObject);
      QueuedRefsToRemoveA.Add(formID);
    }
  }
}
}   // namespace f4m_140757260

// @f4 0x140757710
namespace f4m_140757710 {
class TESBoundObject {
public:
  char formData[0x1a];
  unsigned char formType;
  char objectData[0x130 - 0x1b];
  unsigned char doorFlags;
};
class TESObjectREFR {
public:
  char formData[0x14];
  unsigned formID;
  unsigned GetFormID() const throw() { return formID; }
  char refData[0xe0 - 0x18];
  TESBoundObject *pObjectReference;
};
class bhkNPCollisionObject;

class BSReadWriteLock {
public:
  void LockForWrite() throw();
  void UnlockWrite() throw();
};
struct BSAutoWriteLock {
  BSReadWriteLock *lock;
  explicit BSAutoWriteLock(BSReadWriteLock &arLock) throw() : lock(&arLock) { lock->LockForWrite(); }
  ~BSAutoWriteLock() throw() { lock->UnlockWrite(); }
};
extern BSReadWriteLock DAT_145a06010;
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContextScope {
  unsigned previous;
  explicit MemoryContextScope(unsigned context) throw() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
  ~MemoryContextScope() throw() { DAT_146a8c9c0 = previous; }
};

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long refCount;
  void DecRefCount() throw() {
    if (!_InterlockedDecrement(&refCount))
      DeleteThis();
  }
};
template <class T> struct NiPointer {
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
  void Set(T *next) throw() {
    if (ptr != next) {
      T *old = ptr;
      ptr = next;
      if (next)
        _InterlockedIncrement(&next->refCount);
      if (old)
        old->DecRefCount();
    }
  }
  T *operator->() const throw() { return ptr; }
};

struct BSNavmeshObstacleData;
struct ObstacleCollisionData {
  char data[0x10];
  const bhkNPCollisionObject *pCollisionObject;
};
class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
  char refData[0x4];
  ObstacleCollisionData **ObstacleA;
  unsigned capacity;
  char pad[4];
  unsigned size;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned i) throw() { return static_cast<T *>(data)[i]; }
  void RemoveFast(unsigned index) throw() {
    unsigned count = (size - index - 1 < 1) ? size - index - 1 : 1;
    MoveItems(data, index, size - count, count, sizeof(T));
    --size;
  }
  unsigned Find(const T &item) const throw() {
    unsigned index = -1;
    for (unsigned i = 0; i < size && index == -1; ++i)
      if (static_cast<T *>(data)[i] == item)
        index = i;
    return index;
  }
  __forceinline void Add(const T &item) throw() {
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    unsigned index = AddUninitialized(functor, capacity, sizeof(T));
    if (index != -1)
      new (&(*this)[index]) T(item);
  }
};

extern void FUN_141b107a0(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue) throw();
template <class K, class V> class ObstacleTable {
  struct Entry {
    K key;
    V value;
    Entry *next;
  };
  char policy[12];
  unsigned capacity;
  unsigned freeCount, freeOffset;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

public:
  bool GetAt(const K &key, V &out) throw() {
    unsigned crc;
    FUN_141b107a0(crc, key, 0);
    Entry *found = 0;
    if (entries) {
      Entry *entry = &entries[crc & (capacity - 1)];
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
    bool success = found != 0;
    if (success)
      out.Set(found->value.ptr);
    return success;
  }
};

template <class T, class A, class U>
bool RemoveFirstEqualFast(BSTArray<T, A> &arArray, const U &arValue) throw() {
  unsigned index = arArray.Find(arValue);
  if (index != -1)
    arArray.RemoveFast(index);
  return index != -1;
}

class NavMeshObstacleManager {
  char state[8];
  ObstacleTable<unsigned, NiPointer<BSNavmeshReferenceObstacleArray> > FormIDMap;
  BSTArray<TESObjectREFR *> QueuedRefsToAddA;
  BSTArray<unsigned> QueuedRefsToRemoveA;
  char obstacleState[0x140 - 0x68];
  BSTArray<TESObjectREFR *> QueuedClosedDoorA;
  BSTArray<unsigned> QueuedOpenDoorA;
  BSTArray<unsigned> QueuedRemovedDoorA;

public:
  void RemoveObstacleForReference(TESObjectREFR *apRef) throw();
  void OnDoorRemove(TESObjectREFR *apDoorRef);
};

// src: PC_PDB_2019 0x140757710
void NavMeshObstacleManager::OnDoorRemove(TESObjectREFR *apDoorRef) {
  MemoryContextScope scope(0x4b);
  BSAutoWriteLock lock(DAT_145a06010);
  TESBoundObject *pDoor = apDoorRef->pObjectReference;
  if (pDoor->formType == 0x20) {
    if (!(pDoor->doorFlags & 0x10))
      RemoveObstacleForReference(apDoorRef);
    RemoveFirstEqualFast(QueuedRefsToAddA, apDoorRef);
    RemoveFirstEqualFast(QueuedClosedDoorA, apDoorRef);
    unsigned index = QueuedOpenDoorA.Find(apDoorRef->GetFormID());
    if (index != -1)
      QueuedOpenDoorA.RemoveFast(index);
    if (QueuedRemovedDoorA.Find(apDoorRef->GetFormID()) == -1)
      QueuedRemovedDoorA.Add(apDoorRef->GetFormID());
  }
}
}   // namespace f4m_140757710

// @f4 0x1407578d0
namespace f4m_1407578d0 {
struct UnkObject {
    uint8_t unk00;
    uint8_t unk01;
};

void FUN_1407578d0(UnkObject* self) {
    self->unk01 = 1;
}
}   // namespace f4m_1407578d0

// @f4 0x1407578e0
namespace f4m_1407578e0 {
class BSReadWriteLock {
public:
  unsigned owner, count;
};
extern BSReadWriteLock DAT_145a06010;
extern void FUN_141b109b0(BSReadWriteLock *) throw();
extern void FUN_141b10c00(BSReadWriteLock *) throw();
extern void FUN_141b107a0(unsigned &, unsigned, unsigned) throw();
struct WriteGuard {
  BSReadWriteLock *lock;
  WriteGuard(BSReadWriteLock &l) : lock(&l) { FUN_141b109b0(lock); }
  ~WriteGuard() throw() {
    if (lock)
      FUN_141b10c00(lock);
  }
};
class BSNavmeshInfo {
public:
  unsigned NavMeshID;
};
class ObstacleTaskData {
public:
  virtual ~ObstacleTaskData() throw();
  static void dispose(ObstacleTaskData *task) throw() { delete task; }
  char taskState[0x10];
  const BSNavmeshInfo *pInfo;
};
class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long refCount;
  void release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!count)
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  T *operator->() const { return ptr; }
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->release();
  }
  __forceinline void set(T *next) throw() {
    if (ptr != next) {
      T *old = ptr;
      ptr = next;
      if (next)
        _InterlockedIncrement(&next->refCount);
      if (old)
        old->release();
    }
  }
};
template <class T> struct ObstacleArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
  template <class U> unsigned find(const U &value) const {
    unsigned index = ~0u;
    for (unsigned i = 0; i < size && index == ~0u; ++i)
      if ((*this)[i] == value)
        index = i;
    return index;
  }
  __forceinline void removeAt(unsigned index) throw() {
    if (size == 1) {
      if (data)
        size = 0;
    } else {
      MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
      --size;
    }
  }
  __forceinline void removeUnordered(unsigned i) throw() {
    unsigned remaining = size - i - 1;
    unsigned count = remaining < 1 ? remaining : 1;
    MoveItems(data, i, size - count, count, sizeof(T));
    --size;
  }
};
class BSNavmeshObstacleData : public NiRefObject {
public:
  char shapeState[0x110];
  bool bActive;
  ObstacleArray<BSNavmeshInfo *> Navmeshes;
};
class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
  unsigned SourceFormID;
  float SourceScale;
  ObstacleArray<NiPointer<BSNavmeshObstacleData>> Obstacles;
};
template <class T> struct ObstacleMap {
  struct Entry {
    unsigned key;
    T value;
    Entry *next;
  };
  char state[12];
  unsigned capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline Entry *find(unsigned key) const throw() {
    unsigned crc;
    FUN_141b107a0(crc, key, 0);
    if (entries) {
      Entry *entry = entries + ((capacity - 1) & size_t(crc));
      if (entry && entry->next) {
        do {
          if (entry->key == key)
            return entry;
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return 0;
  }
  __forceinline void erase(unsigned key) throw() {
    unsigned crc;
    FUN_141b107a0(crc, key, 0);
    if (!entries)
      return;
    Entry *entry = entries + ((capacity - 1) & size_t(crc));
    if (entry->next) {
      Entry *previous = 0;
      do {
        if (entry->key == key) {
          Entry *next = entry->next;
          if (next == sentinel) {
            if (previous)
              previous->next = sentinel;
            entry->next = 0;
          } else {
            entry->next = 0;
            memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
            next->next = 0;
          }
          ++freeCount;
          break;
        }
        previous = entry;
        entry = entry->next;
      } while (entry != sentinel);
    }
  }
  struct ConstIterator {
    Entry *pCurr;
    const Entry *pEnd;
    ConstIterator(Entry *first, const Entry *last) throw()
        : pCurr(first), pEnd(last) {}
    ConstIterator &operator++() throw() {
      do {
        ++pCurr;
      } while (pCurr < pEnd && !pCurr->next);
      return *this;
    }
    bool operator!=(const ConstIterator &other) const {
      return pCurr != other.pCurr;
    }
    void get(T &out) const throw() {
      if (pCurr)
        out.set(pCurr->value.ptr);
    }
  };
  struct Iterator : ConstIterator {
    Iterator(Entry *first, const Entry *last) throw()
        : ConstIterator(first, last) {}
  };
  __forceinline Iterator begin() throw() {
    Entry *first = 0;
    const Entry *last = 0;
    if (entries) {
      first = entries;
      last = entries + capacity;
      bool found = false;
      while (!found && first < last) {
        if (first->next)
          found = true;
        else
          ++first;
      }
    }
    return Iterator(first, last);
  }
  __forceinline Iterator end() throw() {
    Entry *last = entries ? entries + capacity : 0;
    return Iterator(last, last);
  }
};
class NavMeshObstacleManager {
public:
  char managerState[8];
  typedef ObstacleMap<NiPointer<BSNavmeshReferenceObstacleArray>> FormMap;
  FormMap FormIDMap;
  char obstacleState[0x240 - 0x38];
  ObstacleMap<ObstacleTaskData *> CurrentNavMeshTaskMap;
  ObstacleArray<ObstacleTaskData *> BackgroundTasks, ProcessedTasks;
  void RemoveTasksForNavmesh(BSNavmeshInfo const *const apNavmeshInfo);
};
// src: PC_PDB_2019 0x1407578e0
void NavMeshObstacleManager::RemoveTasksForNavmesh(
    BSNavmeshInfo const *const apNavmeshInfo) {
  unsigned id = apNavmeshInfo->NavMeshID;
  WriteGuard guard(DAT_145a06010);
  if (CurrentNavMeshTaskMap.find(id))
    CurrentNavMeshTaskMap.erase(id);
  FormMap::Iterator end = FormIDMap.end();
  NiPointer<BSNavmeshReferenceObstacleArray> obstacles;
  for (auto &&iter = FormIDMap.begin(); iter != end; ++iter) {
    iter.get(obstacles);
    if (obstacles.ptr)
      for (unsigned i = 0; i < obstacles.ptr->Obstacles.size; ++i) {
        const NiPointer<BSNavmeshObstacleData> &obstacle =
            obstacles->Obstacles[i];
        if (obstacle->bActive) {
          unsigned index = obstacle->Navmeshes.find(apNavmeshInfo);
          if (index != ~0u)
            obstacle->Navmeshes.removeAt(index);
        }
      }
  }
  for (unsigned i = 0; i < BackgroundTasks.size; ++i) {
    ObstacleTaskData *task = BackgroundTasks[i];
    if (task && task->pInfo == apNavmeshInfo) {
      if (ProcessedTasks.find(task) == ~0u)
        ObstacleTaskData::dispose(task);
      BackgroundTasks.removeUnordered(i--);
    }
  }
  for (unsigned i = 0; i < ProcessedTasks.size; ++i) {
    ObstacleTaskData *task = ProcessedTasks[i];
    if (task && task->pInfo == apNavmeshInfo) {
      ObstacleTaskData::dispose(task);
      ProcessedTasks.removeUnordered(i--);
    }
  }
}
}   // namespace f4m_1407578e0
