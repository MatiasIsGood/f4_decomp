// src/f4staging/f4blk_140f50000_8_o2_mbsuntypedpointerhandle.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include <float.h>
#include <intrin.h>

// @f4 0x140f582a0
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace f4m_140f582a0 {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
class TESForm;
class ExtraDataList;
struct HandleBase {
  virtual ~HandleBase();
  virtual void deleteThis();
  long refs;
  void release() {
    if (!(_InterlockedDecrement(&refs) & 0x3ff))
      deleteThis();
  }
};
class TESObjectREFR {
public:
  char form[0x20];
  HandleBase handle;
  char objectData[0xa0];
  NiPoint3 position;
  char referenceData[0x24];
  ExtraDataList *extra;
};
struct ObjectPtr {
  TESObjectREFR *ptr;
  ObjectPtr() : ptr(0) {}
  void release() {
    if (ptr)
      ptr->handle.release();
  }
  void operator=(const ObjectPtr &rhs) {
    TESObjectREFR *incoming = rhs.ptr;
    if (ptr != incoming) {
      TESObjectREFR *old = ptr;
      if (incoming)
        _InterlockedIncrement(&incoming->handle.refs);
      ptr = rhs.ptr;
      if (old)
        old->handle.release();
    }
  }
};
struct ScopedObjectPtr : ObjectPtr {
  ~ScopedObjectPtr() { release(); }
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
extern unsigned DAT_1438cce04;
bool FUN_140023740(unsigned &, ObjectPtr &);
bool FUN_14000ac90(RefHandle &, ObjectPtr &);
bool FUN_14000ac90(unsigned &, ObjectPtr &);
TESForm *FUN_14040f1d0(TESObjectREFR *);
bool FUN_140094320(ExtraDataList *, TESObjectREFR *);
struct PatrolActorPackageData {
  void StartAtNearestPoint(const NiPoint3 &aActorPos, bool abRepeatable,
                           bool abWaitForOccupiedPoints);
  void *vtable;  // ActorPackageData base
  int eState;
  float fCurrentTimeAtReference;
  unsigned hActor;
  unsigned *References;  // BSTArray data
  unsigned uiReferencesCapacity;
  unsigned uiReferencesPad;
  unsigned uiReferencesSize;
  unsigned uiReferencesPad2;
  unsigned iLoopAroundIndex;
  bool bCircularArray, bPatrolDirection;
  unsigned iCurrentReference;
};
bool FUN_140f58190(PatrolActorPackageData *, unsigned, bool);
// Stand-in for a compiled-out trace condition: the game still reserves and
// zeroes the flag word of a conditional temporary at function entry.
static inline bool TraceEnabled() { return false; }
// src: PC_PDB_2019 0x140f582a0
void PatrolActorPackageData::StartAtNearestPoint(const NiPoint3 &aActorPos,
                                                 bool abRepeatable,
                                                 bool abWaitForOccupiedPoints) {
  if (TraceEnabled() && ScopedObjectPtr().ptr) {
  }
  ObjectPtr spactor;
  FUN_140023740(hActor, spactor);
  if (!spactor.ptr)
    return;
  int iCount = uiReferencesSize;
  TESForm *pActorSpace = FUN_14040f1d0(spactor.ptr);
  unsigned hRef =
      *(uiReferencesSize ? &References[iCurrentReference] : &DAT_1438cce04);
  ObjectPtr spsegmentEndRef;
  FUN_14000ac90(hRef, spsegmentEndRef);
  if (spsegmentEndRef.ptr) {
    const NiPoint3 &point = spsegmentEndRef.ptr->position;
    float nearest = FLT_MAX;

    unsigned best = 0;
    bool bestForward = true, found = false;
    for (int i = 0; i < iCount; ++i) {
      unsigned iPrevious = iCurrentReference;
      bool bPreviousDirection = bPatrolDirection;
      TESObjectREFR *previous = spsegmentEndRef.ptr;
      unsigned iNext = iCurrentReference;
      if (bPatrolDirection) {
        if (++iNext == uiReferencesSize) {
          if (abRepeatable) {
            if (bCircularArray)
              iNext = iLoopAroundIndex;
            else {
              iNext = uiReferencesSize == 1 ? 0 : iNext - 2;
              bPatrolDirection = false;
            }
          } else
            iNext = iCurrentReference;
        }
      } else if (--iNext == ~0u) {
        if (abRepeatable) {
          if (!bCircularArray) {
            iNext = uiReferencesSize == 1 ? 0 : 1;
            bPatrolDirection = true;
          }
        } else
          iNext = 0;
      }
      iCurrentReference = iNext;
      unsigned nextHandle =
          *(uiReferencesSize ? &References[iCurrentReference] : &DAT_1438cce04);
      ObjectPtr spnewRef;
      FUN_14000ac90(nextHandle, spnewRef);
      ExtraDataList *extra = spnewRef.ptr ? spnewRef.ptr->extra : 0;
      if (!spnewRef.ptr || FUN_140094320(extra, spactor.ptr)) {
        {
          unsigned selected =
              *(uiReferencesSize ? &References[iCurrentReference] : &DAT_1438cce04);
          ObjectPtr replacement;
          FUN_14000ac90(selected, replacement);
          spsegmentEndRef = replacement;
          replacement.release();
        }
        if (!spsegmentEndRef.ptr) {
          spnewRef.release();
          break;
        }
        if (pActorSpace == FUN_14040f1d0(previous)) {
          float x = point.x - aActorPos.x, y = point.y - aActorPos.y;
          float distance = x * x + y * y;
          if (!(distance >= nearest)) {
            nearest = distance;
            best = iPrevious;
            bestForward = bPreviousDirection;
            found = true;
          }
        }
      }
      spnewRef.release();
    }
    if (found) {
      FUN_140f58190(this, best, abWaitForOccupiedPoints);
      bPatrolDirection = bestForward;
    }
    bPatrolDirection = true;
    spsegmentEndRef.release();
  }
  spactor.ptr->handle.release();
}
}   // namespace f4m_140f582a0
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
