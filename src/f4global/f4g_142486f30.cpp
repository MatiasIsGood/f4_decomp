#include "BSSpinLock.h"
#include "BSTArray.h"

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
inline bool BSSpinLock::TryLock() {
  unsigned thread = GetCurrentThreadId();
  if (owningThread == thread) {
    _InterlockedIncrement((long *)&lockCount);
    return true;
  }
  bool acquired = _InterlockedCompareExchange((long *)&lockCount, 1, 0) == 0;
  if (acquired) {
    owningThread = thread;
    _mm_mfence();
  }
  return acquired;
}
class BSIMusicType {
public:
  virtual void DoUpdate();
  virtual void DoPlay();
  virtual void DoPause();
  virtual void DoFinish(bool);
  virtual void Duck(unsigned short);
  virtual void ClearDucking();
  virtual void DoPrepare();
  unsigned uiFlags;
  unsigned char ucPriority, ucPadding;
  unsigned short usDucksOtherMusicBy;
  float fFadeTime;
  unsigned uiCurrentTrackIndex;
  struct TrackArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
  } TrackHistoryA, TracksA;
  unsigned eTypeStatus;
  bool IsFlagSet(unsigned bit) const { return (uiFlags >> bit) & 1; }
};
extern BSIMusicType *DAT_146593c70;
extern BSIMusicType DAT_1438a3180;
extern BSSpinLock DAT_146593c80;
extern unsigned FUN_142488230(void *, unsigned);
struct MusicHeap {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  void RemoveAt(unsigned i) {
    if (i == count.size - 1)
      --count.size;
    else {
      BSIMusicType *&item = Items()[i];
      BSIMusicType *&last = Items()[count.size - 1];
      BSIMusicType *tmp = item;
      item = last;
      last = tmp;
      --count.size;
      FUN_142488230(this, i);
    }
  }
  BSIMusicType **Items() const {
    return static_cast<BSIMusicType **>(allocator.data);
  }
};
extern MusicHeap DAT_146593c88;
namespace BSMusicManager {
// src: PC_PDB_2019 0x142486f30
void Update() {
  if (!DAT_146593c80.TryLock())
    return;
  if (DAT_146593c70) {
    BSIMusicType *next = 0;
    if (DAT_146593c88.count.size)
      next = DAT_146593c88.Items()[0];
    if (next != DAT_146593c70) {
      bool bduckCurrent = DAT_146593c70->eTypeStatus == 2;
      bool duck = next->IsFlagSet(5);
      if (duck)
        DAT_146593c70->Duck(next->usDucksOtherMusicBy);
      else {
        if (DAT_146593c70->eTypeStatus != 3 && DAT_146593c70->eTypeStatus != 4)
          DAT_146593c70->DoFinish(next->IsFlagSet(1));
      }
      if (!duck && DAT_146593c70->eTypeStatus != 4)
        goto update;
      if (DAT_146593c70->IsFlagSet(4)) {
        DAT_146593c70->uiFlags &= ~16u;
        for (unsigned i = 0; i < DAT_146593c88.count.size; ++i) {
          if (DAT_146593c88.Items()[i] == DAT_146593c70) {
            DAT_146593c88.RemoveAt(i);
            i = DAT_146593c88.count.size;
          }
        }
      }
      DAT_146593c70 = next;
      if (DAT_146593c70->eTypeStatus != 1) {
        DAT_146593c70->DoPrepare();
        DAT_146593c70->DoPlay();
      }
      DAT_146593c70->ClearDucking();
      if (bduckCurrent)
        DAT_146593c70->DoPause();
    } else if (DAT_146593c70->eTypeStatus == 4 && DAT_146593c70->IsFlagSet(4)) {
      DAT_146593c70->uiFlags &= ~16u;
      for (unsigned i = 0; i < DAT_146593c88.count.size; ++i) {
        if (DAT_146593c88.Items()[i] == DAT_146593c70) {
          DAT_146593c88.RemoveAt(i);
          i = DAT_146593c88.count.size;
        }
      }
      DAT_146593c70 = &DAT_1438a3180;
    } else if (DAT_146593c70->eTypeStatus == 0)
      DAT_146593c70->DoPlay();
  update:
    DAT_146593c70->DoUpdate();
  }
  DAT_146593c80.Unlock();
}
} // namespace BSMusicManager
