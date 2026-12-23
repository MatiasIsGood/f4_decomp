// src/f4staging/f4blk_1416e0000_c_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include <math.h>

// @f4 0x1416ec0b0
namespace f4m_1416ec0b0 {
namespace AnimationSpeedInformationTypes {
struct RequestedSpeed {
  float fSpeed;
};
} // namespace AnimationSpeedInformationTypes
template <class First, class Second> struct BSTTuple {
  First first;
  Second second;
};
namespace TupleUtils {
template <class First, class Second> struct FirstObjectSortingFunctor {};
} // namespace TupleUtils
using AnimationSpeedInformationTypes::RequestedSpeed;
typedef BSTTuple<float, RequestedSpeed> Entry;
typedef BSTArray<Entry, BSTArrayHeapAllocator> HeapDirections;
typedef BSTArray<Entry, BSScrapArrayAllocator> ScrapDirections;
typedef TupleUtils::FirstObjectSortingFunctor<float, RequestedSpeed> SpeedOrder;

extern const float DAT_142c49dd8, DAT_142c49ddc, DAT_142c54430, DAT_145b031f0;
// AreDirectionsAligned uses the tighter angle tolerance.
// @f4-second-body 0x1416ec020
bool FUN_1416ec020(float afDirection1C, float afDirection2C) {
  float difference = afDirection1C - afDirection2C;
  if (difference > DAT_142c49dd8)
    difference = fmodf(difference - DAT_142c49ddc, DAT_142c54430) - DAT_142c49dd8;
  else if (difference < DAT_142c49ddc)
    difference = fmodf(difference - DAT_142c49ddc, DAT_142c54430) + DAT_142c49dd8;
  return fabsf(difference) < DAT_145b031f0;
}

extern const float DAT_145b031f8;
// AreDirectionsCloseEnough uses the interpolation tolerance.
// @f4-second-body 0x1416ebf90
bool FUN_1416ebf90(float afDirection1C, float afDirection2C) {
  float difference = afDirection1C - afDirection2C;
  if (difference > DAT_142c49dd8)
    difference = fmodf(difference - DAT_142c49ddc, DAT_142c54430) - DAT_142c49dd8;
  else if (difference < DAT_142c49ddc)
    difference = fmodf(difference - DAT_142c49ddc, DAT_142c54430) + DAT_142c49dd8;
  return fabsf(difference) < DAT_145b031f8;
}

// The copy constructor takes the destination scrap array first.
extern void FUN_1416ec580(ScrapDirections *, const HeapDirections &);
// The final destructor call receives the array base subobject.
extern void FUN_141b10fc0(BSTArrayBase *);
template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A> &, const F &, unsigned, unsigned);
template <class T, class F, class A>
void ArrayQuickSortRecursive(BSTArray<T, A> &, const F &, unsigned, unsigned);

class SortedDirections : public ScrapDirections {
public:
  SortedDirections(const HeapDirections &original) { FUN_1416ec580(this, original); }
  ~SortedDirections() {
    if (data) {
      Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
  }
  bool empty() const { return size == 0; }
  __forceinline void sort() {
    if (size > 1) {
      const unsigned high = size - 1;
      if (high) {
        SpeedOrder order;
        unsigned pivot = ArrayPartitionRecursive(*this, order, 0, high);
        if (pivot > 0)
          ArrayQuickSortRecursive(*this, order, 0, pivot - 1);
        if (pivot < size - 1)
          ArrayQuickSortRecursive(*this, order, pivot + 1, high);
      }
    }
  }
  unsigned lowerBound(float angle) const {
    unsigned result = unsigned(-1);
    if (!size)
      return 0;
    int low = 0, high = size - 1;
    while (low <= high && result == unsigned(-1)) {
      unsigned mid = low + ((high - low) >> 1);
      float key = static_cast<const Entry *>(data)[mid].first;
      if (!(angle > key)) {
        if (key > angle)
          high = mid - 1;
        else
          result = mid;
      } else
        low = mid + 1;
    }
    if (result == unsigned(-1))
      result = low;
    return result;
  }
};
extern const float DAT_14382ccb0, DAT_145b031fc, DAT_142c4b18c, DAT_142c48d60;
static inline void wrapPositive(float &angle, float period) {
  if (period >= 0) {
    if (angle > period)
      angle = fmodf(angle, period);
    else if (angle < 0)
      angle = fmodf(angle, period) + period;
  }
}

// External linkage retains the standalone computation used by the contour.
// src: PC_PDB_2019 0x1416ec0b0
bool ComputeSpeedForDirection(const HeapDirections &arDirectionAC, float afDirectionC,
                              RequestedSpeed &arDirectionalSpeed) {
  bool found = false;
  if (arDirectionAC.size == 1) {
    const Entry &only = *static_cast<const Entry *>(arDirectionAC.data);
    if (FUN_1416ec020(afDirectionC, only.first)) {
      arDirectionalSpeed = only.second;
      found = true;
    }
  } else if (arDirectionAC.size) {
    if (afDirectionC > DAT_142c49dd8)
      afDirectionC = fmodf(afDirectionC - DAT_142c49ddc, DAT_142c54430) - DAT_142c49dd8;
    else if (afDirectionC < DAT_142c49ddc)
      afDirectionC = fmodf(afDirectionC - DAT_142c49ddc, DAT_142c54430) + DAT_142c49dd8;
    SortedDirections directionA(arDirectionAC);
    Entry *buffer = static_cast<Entry *>(directionA.data);
    const float period = DAT_14382ccb0;
    if (fabsf(afDirectionC) > DAT_145b031fc) {
      for (Entry *it = directionA.empty() ? 0 : buffer,
                 *end = directionA.empty() ? 0 : buffer + directionA.size;
           it != end; ++it)
        wrapPositive(it->first, period);
      directionA.sort();
      buffer = static_cast<Entry *>(directionA.data);
      wrapPositive(afDirectionC, period);
    }
    const unsigned count = directionA.size;
    unsigned upper = directionA.lowerBound(afDirectionC);
    int previous = upper - 1;
    const Entry *entries = buffer;
    if (upper == count) {
      const Entry &last = entries[unsigned(previous)];
      if (FUN_1416ec020(afDirectionC, last.first)) {
        arDirectionalSpeed = last.second;
        found = true;
      }
    } else if (previous < 0 && FUN_1416ec020(afDirectionC, entries[upper].first)) {
      arDirectionalSpeed = entries[upper].second;
      found = true;
    } else {
      unsigned lower = unsigned(previous) % count;
      bool lowerClose = FUN_1416ebf90(afDirectionC, entries[lower].first);
      float upperDirection = entries[upper].first;
      bool upperClose = FUN_1416ebf90(afDirectionC, upperDirection);
      if (lowerClose && upperClose) {
        float span = upperDirection - entries[lower].first;
        wrapPositive(span, period);
        float offset = afDirectionC - entries[lower].first;
        wrapPositive(offset, period);
        float weight = span > DAT_142c4b18c ? offset / span : DAT_142c48d60;
        arDirectionalSpeed.fSpeed =
            entries[lower].second.fSpeed +
            (entries[upper].second.fSpeed - entries[lower].second.fSpeed) * weight;
        found = true;
      } else if (lowerClose) {
        arDirectionalSpeed = entries[lower].second;
        found = true;
      } else if (upperClose) {
        arDirectionalSpeed = entries[upper].second;
        found = true;
      }
    }
  }
  return found;
}
}   // namespace f4m_1416ec0b0
