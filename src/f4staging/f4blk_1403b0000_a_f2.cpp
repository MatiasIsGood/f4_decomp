// src/f4staging/f4blk_1403b0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <float.h>
#include <intrin.h>

// @f4 0x1403ba850
namespace f4m_1403ba850 {
struct NiPoint3 {
  float x, y, z;
  float squaredDistance(const NiPoint3 &other) const {
    float dx = x - other.x, dy = y - other.y, dz = z - other.z;
    return dx * dx + dy * dy + dz * dz;
  }
};
extern bool FUN_1400ad0e0(const NiPoint3 *, const NiPoint3 *);
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void retain() { _InterlockedIncrement(&refCount); }
  void release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
struct TESObjectREFR {
  char form[0x20];
  BSHandleRefObject handle;
  char referenceData[0xa0];
  NiPoint3 position;
};
struct RefPtr {
  TESObjectREFR *ref;
};
struct CellReferences : BSTArrayHeapAllocator, BSTArrayBase {};
inline void UnlockCell(BSSpinLock &spinLock) {
  long count = spinLock.lockCount;
  long *depth = (long*)&spinLock.lockCount;
  if (count - 1 == 0) {
    spinLock.owningThread = 0;
    _mm_mfence();
    _InterlockedCompareExchange(depth, 0, count);
  } else
    _InterlockedDecrement(depth);
}
struct TESObjectCELL {
  char formData[0x44];
  unsigned char state;
  char cellData[0x2b];
  CellReferences references;
  char objectLists[0x38];
  BSSpinLock spinLock;
};
extern void FUN_1403c4720(TESObjectCELL *);
typedef bool (*ReferenceVisitor)(TESObjectREFR *, void *);
bool FUN_1403ba850(TESObjectCELL *cell, const NiPoint3 &first,
                   float firstRadius, const NiPoint3 &second,
                   float secondRadius, ReferenceVisitor visit, void *context) {
  if (!visit)
    return false;
  FUN_1403c4720(cell);
  if (cell->state != 1 && cell->state != 2 && cell->state != 3) {
    for (int i = int(cell->references.size) - 1; i >= 0; --i) {
      TESObjectREFR *reference =
          static_cast<RefPtr *>(cell->references.data)[i].ref;
      if (!reference)
        continue;
      reference->handle.retain();
      if ((firstRadius == FLT_MAX || reference->position.squaredDistance(
                                         first) < firstRadius * firstRadius) &&
          (secondRadius == FLT_MAX ||
           (firstRadius == secondRadius && FUN_1400ad0e0(&first, &second)) ||
           reference->position.squaredDistance(second) <
               secondRadius * secondRadius) &&
          visit(reference, context)) {
        UnlockCell(cell->spinLock);
        reference->handle.release();
        return false;
      }
      reference->handle.release();
    }
  }
  UnlockCell(cell->spinLock);
  return true;
}
}   // namespace f4m_1403ba850
