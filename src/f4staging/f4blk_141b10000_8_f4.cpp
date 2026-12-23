// src/f4staging/f4blk_141b10000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141b18490
namespace f4m_141b18490 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern long DAT_145b5bbf0;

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

class BSNonReentrantSpinLock {
public:
  long value;
  void Lock() {
    SpinWait spin;
    while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
      spin.wait();
    }
    _mm_mfence();
  }
  void Unlock() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};

struct LockGuard {
  BSNonReentrantSpinLock *lock;
  LockGuard(BSNonReentrantSpinLock &mutex) : lock(&mutex) { lock->Lock(); }
  ~LockGuard() {
    if (lock)
      lock->Unlock();
  }
};

template <class T, unsigned N>
class BSTObjectArena {
public:
  struct Page {
    T entries[N];
    Page *next;
  };
  void *alloc;
  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  T *endPos;
  T *beginPos;
  unsigned size;
  struct Iterator {
    T *value;
    Page *page;
    Iterator(T *value, Page *page) : value(value), page(page) {}
    T &operator*() const { return *value; }
    bool operator!=(const Iterator &rhs) const { return value != rhs.value; }
    void operator++() {
      ++value;
      if (value >= page->entries + N) {
        page = page->next;
        if (page)
          value = page->entries;
      }
    }
  };
  Iterator end() const {
    T *current = endPos;
    if (tail && current >= tail->entries + N && tail->next)
      current = tail->next->entries;
    return Iterator(current, 0);
  }
  Iterator begin() const {
    return beginPos == endPos ? end() : Iterator(head ? beginPos : 0, head);
  }
};

class IMemoryTracker;

namespace CompactingStore {
struct BlockHeader;
struct FreeBlock;
struct StoreBlock;

class BatchDeallocateOperation {
public:
  BSTObjectArena<StoreBlock *, 32> BlocksA;
  char pad40[8];
  IMemoryTracker *pTrack;
  bool bTrack;
};

class IMemoryStoreBase {
public:
  virtual ~IMemoryStoreBase();
};

class Store : public IMemoryStoreBase {
  BSNonReentrantSpinLock Lock;
  void *pAllocBase;
  void *pAllocEndMin;
  void *pAllocEnd;
  void *pStoreEnd;
  BlockHeader *pLastBlock;
  FreeBlock *pSmallFreeA[66];
  FreeBlock *pCurrentFree;
  FreeBlock *pNextMerge;
  StoreBlock *pStoreBlockMin;
  StoreBlock *pNextStoreBlock;
  StoreBlock *pFreeStoreBlockList;
  unsigned CurrentThread;
  unsigned __int64 uiAllocated;
  unsigned uiNumAllocatedBlocks;
  unsigned __int64 uiFree;
  unsigned uiNumFreeBlocks;
  unsigned uiCompacted;
  unsigned uiBatchDeallocateTlsSlot;

  void DeallocateBlock(IMemoryTracker *apTrack, bool abTrack, StoreBlock *apStoreBlock);
  void ProcessBatchDeallocate(BatchDeallocateOperation &arBatch);
};

// src: PC_PDB_2019 0x141b18490
void Store::ProcessBatchDeallocate(BatchDeallocateOperation &arBatch) {
  if (arBatch.BlocksA.size) {
    _InterlockedIncrement(&DAT_145b5bbf0);
    LockGuard lock(Lock);
    BSTObjectArena<StoreBlock *, 32>::Iterator it = arBatch.BlocksA.begin();
    BSTObjectArena<StoreBlock *, 32>::Iterator end = arBatch.BlocksA.end();
    IMemoryTracker *pTrack = arBatch.pTrack;
    bool bTrack = arBatch.bTrack;
    CurrentThread = GetCurrentThreadId();
    for (; it != end; ++it)
      DeallocateBlock(pTrack, bTrack, *it);
    CurrentThread = 0;
    _InterlockedDecrement(&DAT_145b5bbf0);
  }
}
}
}   // namespace f4m_141b18490
