// src/f4staging/f4blk_141c90000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141c946d0
namespace f4m_141c946d0 {
class ScrapHeap {
public:
  void *Allocate(unsigned __int64 aSize, unsigned __int64 aAlignment);
  void Deallocate(void *apMem);
};

template <class T> class BSTPointDefaultOps {};

template <class T, class Ops = BSTPointDefaultOps<T>> class BSTPoint2 {
public:
  T x;
  T y;
};

template <class T, class Ops = BSTPointDefaultOps<T>> class BSTPoint3 {
public:
  T x;
  T y;
  T z;
};

namespace {
struct QuickHullList {
  unsigned int uiPoint;
  unsigned int uiNext;
};

static inline float SignedDistance(const BSTPoint3<float> &line,
                                   const BSTPoint2<int> &point) {
  return line.x * float(point.x) + line.y * float(point.y) - line.z;
}

// @f4-second-body 0x141c953e0
void QuickHull2D(ScrapHeap *apScrapHeap, unsigned auiInCount,
                 const BSTPoint2<int> *apIn, unsigned &auiFreeHull,
                 QuickHullList *apHull, unsigned auiPt0, unsigned auiPt1,
                 const BSTPoint3<float> &aLine, unsigned &auiSetCount,
                 unsigned *apuiSet) {
  unsigned farthest = 0;
  if (auiSetCount) {
    float maxDistance = fabsf(SignedDistance(aLine, apIn[apuiSet[0]]));
    for (unsigned i = 1; i < auiSetCount; ++i) {
      float distance = fabsf(SignedDistance(aLine, apIn[apuiSet[i]]));
      if (distance > maxDistance) {
        farthest = i;
        maxDistance = distance;
      }
    }
  }
  const QuickHullList &lastHull = apHull[auiPt1];
  const unsigned newHull = auiFreeHull++;
  apHull[newHull].uiPoint = apuiSet[farthest];
  apHull[newHull].uiNext = auiPt1;
  QuickHullList &firstHull = apHull[auiPt0];
  firstHull.uiNext = newHull;
  if (auiSetCount > 1) {
    const unsigned lastIndex = lastHull.uiPoint;
    const BSTPoint2<int> &first = apIn[firstHull.uiPoint];
    const BSTPoint2<int> &point = apIn[apuiSet[farthest]];
    BSTPoint3<float> klineA, klineB;

    {
      const int firstY = first.y;
      const float normalX = float(firstY) - float(point.y);
      const float firstX = float(first.x);
      klineA.x = normalX;
      const float normalY = float(point.x) - firstX;
      klineA.y = normalY;
      klineA.z = firstX * normalX + float(firstY) * normalY;
    }

    {
      const int lastY = apIn[lastIndex].y;
      const float normalX = float(point.y) - float(lastY);
      const float lastX = float(apIn[lastIndex].x);
      klineB.x = normalX;
      const float normalY = lastX - float(point.x);
      klineB.y = normalY;
      klineB.z = lastX * normalX + float(lastY) * normalY;
    }

    unsigned *setA = static_cast<unsigned *>(
        apScrapHeap->Allocate(sizeof(unsigned) * auiSetCount, 8));
    unsigned *setB = static_cast<unsigned *>(
        apScrapHeap->Allocate(sizeof(unsigned) * auiSetCount, 8));
    unsigned uisetCountA = 0, uisetCountB = 0;
    for (unsigned i = 0; i < auiSetCount; ++i) {
      if (i != farthest) {
        const unsigned index = apuiSet[i];
        if (SignedDistance(klineA, apIn[index]) > 0.f)
          setA[uisetCountA++] = index;
        else if (SignedDistance(klineB, apIn[index]) > 0.f)
          setB[uisetCountB++] = index;
      }
    }
    if (uisetCountA)
      QuickHull2D(apScrapHeap, auiInCount, apIn, auiFreeHull, apHull, auiPt0,
                  newHull, klineA, uisetCountA, setA);
    if (uisetCountB)
      QuickHull2D(apScrapHeap, auiInCount, apIn, auiFreeHull, apHull, newHull,
                  auiPt1, klineB, uisetCountB, setB);
    apScrapHeap->Deallocate(setA);
    apScrapHeap->Deallocate(setB);
  }
}
} // namespace

class BSUtilities {
public:
  static void GenerateConvexHull2D(ScrapHeap *apScrapHeap,
                                   unsigned int auiInCount,
                                   const BSTPoint2<int> *apIn,
                                   unsigned int &auiOutCount,
                                   unsigned int *apOut);
};

// src: PC_PDB_2019 0x141c946d0
void BSUtilities::GenerateConvexHull2D(ScrapHeap *apScrapHeap,
                                       unsigned int auiInCount,
                                       const BSTPoint2<int> *apIn,
                                       unsigned int &auiOutCount,
                                       unsigned int *apOut) {
  auiOutCount = 0;
  if (auiInCount <= 3) {
    for (unsigned int i = 0; i < auiInCount; ++i)
      apOut[i] = i;
    return;
  }
  QuickHullList *freehull = static_cast<QuickHullList *>(
      apScrapHeap->Allocate(auiInCount * sizeof(QuickHullList), 8));
  freehull[0].uiPoint = 0;
  freehull[1].uiPoint = 0;
  for (unsigned int i = 1; i < auiInCount; ++i) {
    if (apIn[i].x < apIn[freehull[0].uiPoint].x)
      freehull[0].uiPoint = i;
    if (apIn[i].x > apIn[freehull[1].uiPoint].x)
      freehull[1].uiPoint = i;
    if (i > 1)
      freehull[i].uiPoint = 0xffff;
  }
  freehull[0].uiNext = 1;
  freehull[1].uiNext = 0;
  const BSTPoint2<int> &p0 = apIn[freehull[0].uiPoint];
  const BSTPoint2<int> &p1 = apIn[freehull[1].uiPoint];
  BSTPoint3<float> kline;
  kline.x = float(p0.y) - float(p1.y);
  kline.y = float(p1.x) - float(p0.x);
  kline.z = float(p0.x) * kline.x + float(p0.y) * kline.y;
  unsigned int *set0 = static_cast<unsigned int *>(
      apScrapHeap->Allocate(auiInCount * sizeof(unsigned int), 8));
  unsigned int *set1 = static_cast<unsigned int *>(
      apScrapHeap->Allocate(auiInCount * sizeof(unsigned int), 8));
  unsigned int uisetCount0 = 0;
  unsigned int uisetCount1 = 0;
  for (unsigned int i = 0; i < auiInCount; ++i) {
    if (i == freehull[0].uiPoint || i == freehull[1].uiPoint)
      continue;
    float d = float(apIn[i].y) * kline.y + float(apIn[i].x) * kline.x - kline.z;
    if (d > 0.0f)
      set0[uisetCount0++] = i;
    else if (d < 0.0f)
      set1[uisetCount1++] = i;
  }
  unsigned int uifreehull = 2;
  if (uisetCount0)
    QuickHull2D(apScrapHeap, auiInCount, apIn, uifreehull, freehull, 0, 1,
                kline, uisetCount0, set0);
  if (uisetCount1)
    QuickHull2D(apScrapHeap, auiInCount, apIn, uifreehull, freehull, 1, 0,
                kline, uisetCount1, set1);
  apOut[auiOutCount] = freehull[0].uiPoint;
  ++auiOutCount;
  for (unsigned int idx = freehull[0].uiNext; idx; idx = freehull[idx].uiNext) {
    apOut[auiOutCount] = freehull[idx].uiPoint;
    ++auiOutCount;
  }
  apScrapHeap->Deallocate(set0);
  apScrapHeap->Deallocate(set1);
  apScrapHeap->Deallocate(freehull);
}
}   // namespace f4m_141c946d0
