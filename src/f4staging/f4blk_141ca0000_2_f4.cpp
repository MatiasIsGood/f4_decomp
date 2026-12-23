// src/f4staging/f4blk_141ca0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141ca2820
namespace f4m_141ca2820 {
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

class IOTask {
public:
  virtual ~IOTask();
  char taskData[0x28];
  volatile long iRefCount;
  void DecRef() {
    unsigned int uiNewCount = _InterlockedDecrement(&iRefCount);
    if (uiNewCount == 0)
      delete this;
  }
};

namespace BSTLocklessQueue {
template <class T, unsigned N, unsigned M> class PtrMultiProdCons {
public:
  T *Next();
  char queueData[0x1200];
};
}  // namespace BSTLocklessQueue

class IOManager {
public:
  struct ProcessQueue {
    BSTLocklessQueue::PtrMultiProdCons<IOTask, 512, 1> AddQueue;
    unsigned int IndexQueueA[7][2];
    void *pMemoryRoot;
    IOTask **TaskA;
    unsigned int *LinkA;
    BSNonReentrantSpinLock Lock;
    unsigned int uiTableSize;
    unsigned int uiTableAlloc;
    volatile unsigned int uiCount;
    void RemoveAll();
  };
};

// src: PC_PDB_2019 0x141ca2820
void IOManager::ProcessQueue::RemoveAll() {
  while (uiCount) {
    {
      QueueGuard guard(Lock);
      for (unsigned int i = 0; i < 6; ++i) {
        unsigned int uiIndex = IndexQueueA[i][0];
        while (uiIndex != 0xffffffff) {
          unsigned int uiCurrent = uiIndex;
          uiIndex = LinkA[uiCurrent];
          IOTask *pTask = TaskA[uiCurrent];
          if (pTask) {
            TaskA[uiCurrent] = 0;
            pTask->DecRef();
          }
          _InterlockedDecrement((long *)&uiCount);
        }
        IndexQueueA[i][0] = 0xffffffff;
        IndexQueueA[i][1] = 0xffffffff;
      }
      IndexQueueA[6][0] = 0xffffffff;
      IndexQueueA[6][1] = 0xffffffff;
      uiTableAlloc = 0;
    }
    for (IOTask *pTask = AddQueue.Next(); pTask; pTask = AddQueue.Next()) {
      pTask->DecRef();
      _InterlockedDecrement((long *)&uiCount);
    }
  }
}
}   // namespace f4m_141ca2820
