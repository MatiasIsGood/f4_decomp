// src/f4staging/f4blk_1405d0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1405d9090
namespace f4m_1405d9090 {
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
static __forceinline void FreeBlock(void *p) {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
  DAT_1438cc980.Deallocate(p, false);
}

class BGSLoadFormBuffer {
public:
  char pad[0x44];
  unsigned flags;
  bool Test(unsigned bit) const { return (flags >> bit) & 1; }
};

struct BSReadWriteLock {
  unsigned uiWriterThread;
  volatile unsigned uiLock;
  void LockForWrite();
  void UnlockWrite();
};
struct WriteLock {
  BSReadWriteLock *lock;
  explicit WriteLock(BSReadWriteLock *l) : lock(l) { lock->LockForWrite(); }
  ~WriteLock() {
    if (lock)
      lock->UnlockWrite();
  }
};

class BSTArrayIteratorBase {
public:
  ~BSTArrayIteratorBase() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *ptr;
  BSTArrayIterator(T *p) : ptr(p) {}
  T &operator*() const { return *ptr; }
  BSTArrayIterator &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(T *o) const { return ptr != o; }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  typedef BSTArrayIterator<T> iterator;
  T *items() const { return static_cast<T *>(data); }
  iterator begin() const {
    if (!size)
      return iterator(0);
    return iterator(items());
  }
  T *end() const {
    if (!size)
      return 0;
    return items() + size;
  }
  void clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};

class TESQuestStage {
public:
  char pad[0x1a];
  unsigned char flags;
};
class BGSQuestObjective {
public:
  char pad[0x1f];
  bool flag;
};
class BGSQuestInstanceText;
extern void FUN_140574810(BGSQuestInstanceText *);

class BGSStoryEvent {
public:
  static void operator delete(void *p) { FreeBlock(p); }
};

class IOTask {
public:
  virtual ~IOTask();
  char pad[0x28];
  long refCount;
};
class QueuedPromoteQuestTask : public IOTask {};
class IOManager;
extern IOManager *DAT_145fff088;
extern void FUN_141ca3420(IOManager *self, IOTask *apTask, void *apTaskOwner);

class BGSLocation;
struct LocEntry {
  unsigned key;
  BGSLocation *value;
  LocEntry *next;
};
extern void FUN_14049d660(unsigned const &, BGSLocation *const &);
struct LocMap {
  unsigned long long allocatorState;
  unsigned state, capacity;
  unsigned long long freeSlots;
  LocEntry *sentinel;
  void *allocator;
  LocEntry *entries;
  __forceinline void clear() {
    if (entries) {
      LocEntry *e = entries;
      for (unsigned remaining = capacity; remaining--; ++e) {
        if (e->next) {
          FUN_14049d660(e->key, e->value);
          e->next = 0;
        }
      }
      FreeBlock(entries);
      entries = 0;
    }
    capacity = 0;
    freeSlots = 0;
  }
};

class BSTSmallArrayHeapAllocatorCore {
public:
  void Deallocate();
};
struct HandleList : BSTSmallArrayHeapAllocatorCore {
  unsigned capacity, pad;
  union {
    unsigned local[2];
    unsigned *heap;
  };
  unsigned size, pad2;
  unsigned *items() { return (capacity & 0x80000000) ? local : heap; }
  void clear() {
    if (items()) {
      Deallocate();
      size = 0;
    }
  }
};

class TESForm;
class TESQuest;
extern void FUN_140152bb0(TESForm *self, BGSLoadFormBuffer *);

class TESQuest {
public:
  virtual ~TESQuest();
  virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer);
  char pad08[0x30];
  BSTArray<BGSQuestInstanceText *> InstanceDataA;
  unsigned uiCurrentInstanceID;
  char pad54[0x34];
  LocMap pAliasedLocMap;
  BSTArray<HandleList> hAliasedHandlesA;
  BSReadWriteLock AliasAccessLock;
  char padd8[0x18];
  unsigned padf0[4];
  BSTArray<TESQuestStage *> m_listStages;
  BSTArray<BGSQuestObjective *> m_listObjectives;
  char pad130[0x2b0 - 0x130];
  unsigned uiTotalRefsAliased;
  unsigned short usCurrentStage;
  bool bAlreadyRun;
  char pad2b7[0x2c8 - 0x2b7];
  BGSStoryEvent *pStartEventData;
  QueuedPromoteQuestTask *spPromoteTask;
  BSTArray<unsigned> PromotedRefsArray;
};

// src: PC_PDB_2019 0x1405d9090
void TESQuest::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
  WriteLock lock(&AliasAccessLock);
  FUN_140152bb0(reinterpret_cast<TESForm *>(this), apLoadGameBuffer);
  if (apLoadGameBuffer->flags & 0x80000000) {
    BSTArray<TESQuestStage *>::iterator it = m_listStages.begin();
    TESQuestStage **end = m_listStages.end();
    for (; it != end; ++it)
      (*it)->flags &= 0xfe;
    usCurrentStage = 0;
  }
  if (apLoadGameBuffer->Test(29)) {
    BSTArray<BGSQuestObjective *>::iterator it = m_listObjectives.begin();
    BGSQuestObjective **end = m_listObjectives.end();
    for (; it != end; ++it)
      (*it)->flag = false;
  }
  if (apLoadGameBuffer->Test(28)) {
    delete pStartEventData;
    pStartEventData = 0;
  }
  if (apLoadGameBuffer->Test(27)) {
    uiCurrentInstanceID = 0;
    BSTArray<BGSQuestInstanceText *>::iterator it = InstanceDataA.begin();
    BGSQuestInstanceText **end = InstanceDataA.end();
    for (; it != end; ++it) {
      BGSQuestInstanceText *instance = *it;
      if (instance) {
        FUN_140574810(instance);
        FreeBlock(instance);
      }
    }
    InstanceDataA.clear();
  }
  if (apLoadGameBuffer->Test(26))
    bAlreadyRun = false;
  if (spPromoteTask) {
    FUN_141ca3420(DAT_145fff088, spPromoteTask, 0);
    QueuedPromoteQuestTask *task = spPromoteTask;
    if (task) {
      spPromoteTask = 0;
      if (_InterlockedDecrement(&task->refCount) == 0)
        delete task;
    }
  }
  PromotedRefsArray.clear();
  pAliasedLocMap.clear();
  {
    BSTArray<HandleList>::iterator it = hAliasedHandlesA.begin();
    HandleList *end = hAliasedHandlesA.end();
    for (; it != end; ++it)
      (*it).clear();
  }
  uiTotalRefsAliased = 0;
}
}   // namespace f4m_1405d9090
