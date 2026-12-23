// src/f4staging/f4blk_140750000_9_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "BSTSingletonSDM.h"
#include <intrin.h>
#include <new>

// @f4 0x140759c60
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140759c60 {
#define BSTARRAY_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SafeSleep {
  unsigned spins;
  SafeSleep() : spins(0) {}
  void Wait() {
    if (spins < 10000) {
      ++spins;
      Sleep(0);
    } else
      Sleep(1);
  }
};
class BSTaskJobber {
public:
  void Flush();

  char data[0x58];
};

class ObstacleTaskData;
// The folded cleanup call receives the key and value addresses of this task map.
extern void FUN_140764bb0(const uint32_t &key, ObstacleTaskData *const &value);

class ObstacleTaskData {
public:
  virtual ~ObstacleTaskData();
  virtual void Release();
};

extern bool DAT_143744298;

class ObstacleTaskArray : public BSTArray<ObstacleTaskData *, BSTArrayHeapAllocator> {
public:
  __forceinline void Push(ObstacleTaskData *task) {
    uint32_t allocSize = capacity;
    uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this),
                                      allocSize, sizeof(task));
    if (index != 0xffffffff)
      new (&static_cast<ObstacleTaskData **>(data)[index]) ObstacleTaskData *(task);
  }
};

struct TaskEntry {
  uint32_t key;
  ObstacleTaskData *value;
  TaskEntry *next;
};

struct TaskIterator {
  TaskEntry *cur;
  TaskEntry *limit;
};
static __forceinline void Advance(TaskEntry **cursor, TaskEntry *limit) {
  TaskEntry *&cur = *cursor;
  do {
    ++cur;
  } while (cur < limit && !cur->next);
}
class TaskTable {
public:
  __forceinline TaskIterator Begin() const {
    TaskIterator iter = {0, 0};
    if (entries) {
      iter.limit = entries + capacity;
      iter.cur = entries;
      bool found = false;
      while (!found && iter.cur < iter.limit) {
        if (iter.cur->next)
          found = true;
        else
          ++iter.cur;
      }
    }
    return iter;
  }

  __forceinline TaskIterator End() const {
    TaskEntry *end = entries ? entries + capacity : 0;
    TaskIterator iter = {end, end};
    return iter;
  }

  __forceinline void Clear() {
    if (entries) {
      TaskEntry *entry = entries;
      uint32_t remaining = capacity;
      while (remaining) {
        --remaining;
        if (entry->next) {
          FUN_140764bb0(entry->key, entry->value);
          entry->next = 0;
        }
        ++entry;
      }
    } else {
      capacity = 0;
    }
    freeList = capacity;
    freeCount = capacity;
  }

  char tablePolicies[12];
  uint32_t capacity;
  uint32_t freeList;
  uint32_t freeCount;
  void *sentinel;
  void *allocator;
  TaskEntry *entries;
};

static __forceinline void Acquire(BSSpinLock &lock) {
  unsigned thread = GetCurrentThreadId();
  long *count = reinterpret_cast<long *>(const_cast<uint32_t *>(&lock.lockCount));
  if (lock.owningThread == thread) {
    _InterlockedIncrement(count);
  } else {
    SafeSleep backoff;
    while (_InterlockedCompareExchange(count, 1, 0))
      backoff.Wait();
    lock.owningThread = thread;
    _mm_mfence();
  }
}

class NavMeshObstacleManager
    : public BSTSingletonSDM<NavMeshObstacleManager, BSTSingletonSDMOpStaticBuffer> {
private:
  bool PushTask(ObstacleTaskData *apTaskData);
  void QueueTasks();

  bool bUpdateAllObstacles;
  char obstacleState[0x1e8 - 2];
  BSTaskJobber ObstacleTaskletJobber;
  TaskTable CurrentNavMeshTaskMap;
  ObstacleTaskArray BackgroundTasks;
  BSTArray<ObstacleTaskData *, BSTArrayHeapAllocator> ProcessedTasks;
  BSSpinLock ProcessedTaskLock;
};

// src: PC_PDB_2019 0x140759c60
void NavMeshObstacleManager::QueueTasks() {
  TaskIterator end = CurrentNavMeshTaskMap.End();
  ObstacleTaskData *task = 0;
  TaskIterator begin = CurrentNavMeshTaskMap.Begin();
  TaskIterator iter = {begin.cur, begin.limit};
  while (iter.cur != end.cur) {
    if (iter.cur)
      task = iter.cur->value;
    if (DAT_143744298) {
      PushTask(task);
    } else {
      Acquire(ProcessedTaskLock);
      BackgroundTasks.Push(task);
      ProcessedTaskLock.Unlock();
      task->Release();
    }
    Advance(&iter.cur, iter.limit);
  }
  ObstacleTaskletJobber.Flush();
  CurrentNavMeshTaskMap.Clear();
}
}   // namespace f4m_140759c60
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
