// src/f4staging/f4blk_1403b0000_e_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include <intrin.h>

// @f4 0x1403be790
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1403be790 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

class TESObjectREFR;
template <class T>
class NiPointer {
public:
  T *ptr;
};

class TESObjectCELL;
class TES {
public:
  char pad00[0x68];
  TESObjectCELL **pInteriorBuffer;
};
extern TES *DAT_145aa4288;
extern unsigned int FUN_1400fcf00(TES const *self); // TES::GetInteriorBufferSize

struct LOADED_CELL_DATA {
  char pad00[0x1f8];
  unsigned __int64 uiVisibleDistantFadeInTime;
  char pad200[8];
  int iQueuedDistantRefCount;
};

extern int FUN_1403ca1d0(NiPointer<TESObjectREFR> &aspRef);

struct BSSafeSleep {
  unsigned uiAttempts;
  BSSafeSleep() : uiAttempts(0) {}
  void Wait() {
    if (uiAttempts < 10000) {
      ++uiAttempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

// BSSpinLock::Lock as the game inlines it here (BSSpinLock.h declares it out of line).
static inline void LockCell(BSSpinLock &lock) {
  unsigned thread = GetCurrentThreadId();
  long *count = (long *)&lock.lockCount;
  if (lock.owningThread == thread) {
    _InterlockedIncrement(count);
  } else {
    BSSafeSleep sleeper;
    while (_InterlockedCompareExchange(count, 1, 0))
      sleeper.Wait();
    lock.owningThread = thread;
    _mm_mfence();
  }
}

class TESObjectCELL {
public:
  char pad00[0x70];
  BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;
  char pad88[0xc0 - 0x88];
  BSSpinLock kSpinLock;
  void *pWorldSpace;
  LOADED_CELL_DATA *pLoadedData;
  static void SkipVisibleDistantFadeForLoadedCells();

private:
  void CellRefLockEnter();
};

// src: PC_PDB_2019 0x1403be790
void TESObjectCELL::SkipVisibleDistantFadeForLoadedCells() {
  for (unsigned i = 0; i < FUN_1400fcf00(DAT_145aa4288); ++i) {
    TESObjectCELL *pCell = DAT_145aa4288->pInteriorBuffer[i];
    if (pCell) {
      pCell->pLoadedData->uiVisibleDistantFadeInTime = 0;
      pCell->pLoadedData->iQueuedDistantRefCount = 0;
      pCell->CellRefLockEnter();
      LockCell(pCell->kSpinLock);
      int result = 1;
      for (int j = pCell->ReferencesA.size - 1; j >= 0 && result == 1; --j)
        result = FUN_1403ca1d0(static_cast<NiPointer<TESObjectREFR> *>(pCell->ReferencesA.QBuffer())[static_cast<unsigned>(j)]);
      pCell->kSpinLock.Unlock();
      pCell->kSpinLock.Unlock();
    }
  }
}
}   // namespace f4m_1403be790
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
