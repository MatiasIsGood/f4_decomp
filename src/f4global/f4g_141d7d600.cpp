#include "f4_common.h"
#include "havok_base.h"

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
  volatile long value;
  void Lock() {
    SpinWait spin;
    while (_InterlockedCompareExchange(&value, 1, 0) != 0)
      spin.wait();
    _mm_mfence();
  }
  void Unlock() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};

struct BSNonReentrantAutoLock {
  BSNonReentrantSpinLock *pLock;
  BSNonReentrantAutoLock(BSNonReentrantSpinLock &lock) : pLock(&lock) { pLock->Lock(); }
  ~BSNonReentrantAutoLock() {
    if (pLock)
      pLock->Unlock();
  }
};

struct hkBlockStreamBase {
  struct Block {
    void *m_header;
    Block *m_next;
    char m_data[4096 - 16];
  };
};

namespace BSTLocklessQueue {
template <class T, unsigned N, unsigned M> class PtrMultiProdCons;
}
typedef BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0> BlockQueue;

extern hkBlockStreamBase::Block *FUN_141d7bcb0(BlockQueue *self) throw();
extern bool FUN_141d7c9c0(BlockQueue *self, hkBlockStreamBase::Block *apElement) throw();
extern void FUN_1414ae9c0(hkMemoryAllocator &b, void *p) throw();

class hkBlockStreamAllocator : public hkReferencedObject {
public:
  virtual hkBlockStreamBase::Block *blockAlloc() = 0;
  virtual void blockFree(hkBlockStreamBase::Block **blocks, int nblocks) = 0;
  virtual int getBytesUsed() = 0;
  virtual int getMaxBytesUsed() = 0;
  virtual void freeAllRemainingAllocations() = 0;
};

template <int N> class bhkBlockStreamAllocator : public hkBlockStreamAllocator {
public:
  virtual void freeAllRemainingAllocations();

  BlockQueue *pBlockQueue;
  hkBlockStreamBase::Block *pRootBlocks;
  hkBlockStreamBase::Block *pFreeRootBlocks;
  BSNonReentrantSpinLock FreeRootBlocksProtect;
  volatile int iAllocatedBytes;
  volatile int iMaxAllocatedBytes;
  volatile long iNonRootsOnQueue;
};

// src: PC_PDB_2019 0x141d7d600
template <> void bhkBlockStreamAllocator<2048>::freeAllRemainingAllocations() {
  hkBlockStreamBase::Block *proots = 0;
  int iRoots = 0;
  if (iNonRootsOnQueue > 0) {
    int iFreed = 0;
    for (hkBlockStreamBase::Block *pBlock = FUN_141d7bcb0(pBlockQueue); pBlock;
         pBlock = FUN_141d7bcb0(pBlockQueue)) {
      if (pBlock >= pRootBlocks && pBlock < pRootBlocks + 2048) {
        pBlock->m_next = proots;
        ++iRoots;
        proots = pBlock;
      } else {
        FUN_1414ae9c0(hkMemoryRouter::getInstance().heap(), pBlock);
        ++iFreed;
      }
    }
    long iOld = iNonRootsOnQueue;
    for (;;) {
      long iCmp = iOld;
      iOld = _InterlockedCompareExchange(&iNonRootsOnQueue, iCmp - iFreed, iCmp);
      if (iOld == iCmp)
        break;
    }
  }
  if (iRoots) {
    hkBlockStreamBase::Block **ppLink = &proots;
    hkBlockStreamBase::Block *pBlock = proots;
    do {
      hkBlockStreamBase::Block *pNext = pBlock->m_next;
      if (FUN_141d7c9c0(pBlockQueue, pBlock))
        *ppLink = pNext;
      else
        ppLink = &pBlock->m_next;
      pBlock = pNext;
    } while (--iRoots);
    if (proots) {
      BSNonReentrantAutoLock lock(FreeRootBlocksProtect);
      while (proots) {
        hkBlockStreamBase::Block *pNext = proots->m_next;
        proots->m_next = pFreeRootBlocks;
        pFreeRootBlocks = proots;
        proots = pNext;
      }
    }
  } else if (pFreeRootBlocks) {
    BSNonReentrantAutoLock lock(FreeRootBlocksProtect);
    hkBlockStreamBase::Block *pBlock = pFreeRootBlocks;
    bool bAdded = true;
    while (pBlock && bAdded) {
      hkBlockStreamBase::Block *pNext = pBlock->m_next;
      bAdded = FUN_141d7c9c0(pBlockQueue, pBlock);
      if (bAdded == true)
        pBlock = pNext;
    }
    pFreeRootBlocks = pBlock;
  }
}
