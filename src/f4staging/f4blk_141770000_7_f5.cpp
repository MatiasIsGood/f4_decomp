// src/f4staging/f4blk_141770000_7_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141777e60
namespace f4m_141777e60 {
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
struct hknpMotionId : hkHandle<unsigned int, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
struct hknpMotionPropertiesId
    : hkHandle<unsigned short, 65535, struct hknpMotionPropertiesIdBaseDiscriminant> {};
typedef hkHandle<unsigned, 0x7fffffff, struct hknpSolverIdDiscriminant> hknpSolverId;
class hknpMotion {
public:
  hkVector4f m_centerOfMassAndMassFactor;
  hkQuaternionf m_orientation;
  hkHalf m_inverseInertia[4];
  hknpBodyId m_firstAttachedBodyId;
  hknpSolverId m_solverId;
  hkHalf m_linearVelocityCage[3], m_integrationFactor;
  hknpMotionPropertiesId m_motionPropertiesId;
  hkHalf m_maxLinearAccelerationDistancePerStep, m_maxRotationToPreventTunneling;
  unsigned char m_cellIndex, m_spaceSplitterWeight;
  hkVector4f m_linearVelocity, m_angularVelocity, m_previousStepLinearVelocity,
      m_previousStepAngularVelocity;
};
class hknpSpaceSplitter : public hkBaseObject {
public:
  struct Link {
    unsigned char m_cellA, m_cellB;
  };
  hkArray<Link> m_linksSortedForMultithreadedSolving;
  hkPadSpu<unsigned> m_type;
  hkPadSpu<int> m_numGridCells, m_numLinks;
};

class hknpBodyManager;
class hknpMotionManager {
public:
  hknpBodyManager *m_bodyManager;
  hkArray<hknpMotion> m_motions;
  hkBool m_motionBufferIsUserOwned;
  hknpMotionId m_firstFreeMotionId, m_firstMarkedMotionId;
  unsigned m_numAllocatedMotions, m_numMarkedMotions;
  unsigned m_peakMotionIndex;
};
class hknpWorld : public hkReferencedObject {
public:
  unsigned char m_bodyManager[200];
  hknpMotionManager m_motionManager;
};
class hknpGridSpaceSplitter : public hknpSpaceSplitter {
public:
  hkVector4f m_origin;
  hkSimdFloat32 m_offsetX, m_offsetY;
  hkVector4f m_axisX, m_axisY;
  int m_gridSize, m_gridMask;
};
class hknpDynamicSpaceSplitter;
// Both cell queries take the splitter first and write the selected index through the last
// parameter.
extern void FUN_1417779c0(const hknpDynamicSpaceSplitter *, const hkVector4f &, int *);
extern void FUN_141777810(const hknpGridSpaceSplitter *, const hkVector4f &, int *);
class hknpDynamicSpaceSplitter : public hknpSpaceSplitter {
public:
  int m_totalPopulation;
  int m_populationCount[16];
  hkVector4f m_clusterCenters[16];
  void calcInitialCellPositionsImpl(hknpWorld *);
  int getCellIdx(const hkVector4f &pos) const {
    int cell = 0;
    if (m_type == 0) {
      cell = 0;
    } else if (m_type == 1)
      FUN_1417779c0(this, pos, &cell);
    else if (m_type == 2)
      FUN_141777810(reinterpret_cast<const hknpGridSpaceSplitter *>(this), pos, &cell);
    return cell;
  }
};
extern const hkVector4f DAT_143828660;

// @f4-second-body 0x141777810
void FUN_141777810(const hknpGridSpaceSplitter *self, const hkVector4f &pos, int *cellOut) {
  hkSimdFloat32 x, y;
  x.setAdd(self->m_axisX.dot<3>(pos), self->m_offsetX);
  y.setAdd(self->m_axisY.dot<3>(pos), self->m_offsetY);
  int ix = _mm_cvtsi128_si32(_mm_cvttps_epi32(x.m_real)) & self->m_gridMask;
  int iy = _mm_cvtsi128_si32(_mm_cvttps_epi32(y.m_real)) & self->m_gridMask;
  *cellOut = ix + self->m_gridSize * iy;
}

static __forceinline hkVector4f squaredDistances(const hkVector4f &center0,
                                                 const hkVector4f &center1,
                                                 const hkVector4f &center2,
                                                 const hkVector4f &center3, const hkVector4f &pos) {
  hkVector4f a, b, c, d, squared;
  a.setSub(center0, pos);
  b.setSub(center1, pos);
  c.setSub(center2, pos);
  d.setSub(center3, pos);
  hkVector4fUtil::dot3_4vs4(a, a, b, b, c, c, d, d, squared);
  return squared;
}
extern const __m128i DAT_142dccd30;
extern const hkIntVector DAT_142dccd40;
// @f4-second-body 0x1417779c0
void FUN_1417779c0(const hknpDynamicSpaceSplitter *self, const hkVector4f &pos, int *cellOut) {
  hkVector4f best = squaredDistances(self->m_clusterCenters[0], self->m_clusterCenters[1],
                                     self->m_clusterCenters[2], self->m_clusterCenters[3], pos);
  hkIntVector cells = DAT_142dccd40;
  hkIntVector ids = cells;
  for (int i = 4; i < self->m_numGridCells; i += 4) {
    hkIntVector step;
    step.m_quad = DAT_142dccd30;
    ids.setAddS32(ids, step);
    hkVector4f next =
        squaredDistances(self->m_clusterCenters[i], self->m_clusterCenters[i + 1],
                         self->m_clusterCenters[i + 2], self->m_clusterCenters[i + 3], pos);
    hkVector4fComparison keep = best.less(next);
    cells.setSelect(keep, cells, ids);
    best.setSelect(keep, best, next);
  }
  hkVector4f other;
  hkIntVector pair;
  other.setPermutation<hkVectorPermutation::ZWXY>(best);
  pair.setPermutation<hkVectorPermutation::ZWXY>(cells);
  hkVector4fComparison keep = best.less(other);
  cells.setSelect(keep, cells, pair);
  best.setSelect(keep, best, other);
  other.setPermutation<hkVectorPermutation::YZWX>(best);
  pair.setPermutation<hkVectorPermutation::YZWX>(cells);
  keep = best.less(other);
  cells.setSelect(keep, cells, pair);
  cells.store<1>(reinterpret_cast<hkUint32 *>(cellOut));
}

extern const hkVector4f DAT_143828530, DAT_143828540, DAT_143828680;

// Rebalance populated cells, then move empty centers out of range.
// @f4-second-body 0x141778230
void FUN_141778230(hknpDynamicSpaceSplitter *self, int count) {
  int least = 0x7fffffff, smallest = -1, largest = -1, empty = -1, total = 0, most = 0, used = 0;
  for (int i = count - 1; i >= 0; --i) {
    int n = self->m_populationCount[i];
    if (n > 0) {
      total += n;
      ++used;
      if (n > most) {
        most = n;
        largest = i;
      }
      if (n <= least) {
        least = n;
        smallest = i;
      }
    } else {
      empty = i;
    }
  }
  int target = hkMath::max2(hkMath::min2(total >> 3, count), 1);
  if (used > target) {
    int n = self->m_populationCount[smallest];
    self->m_populationCount[smallest] = 0;
    self->m_populationCount[largest] += n;
  } else if (used < target && most > 14) {
    hkVector4f delta;
    delta.setMul(DAT_143828680, DAT_143828530);
    self->m_clusterCenters[empty].setAdd(self->m_clusterCenters[largest], delta);
    self->m_populationCount[largest] = most >> 1;
    self->m_populationCount[empty] = most >> 1;
  }
  for (int i = 0; i < count; ++i)
    if (!self->m_populationCount[i])
      self->m_clusterCenters[i] = DAT_143828540;
}

// src: PC_PDB_2019 0x141777e60
void hknpDynamicSpaceSplitter::calcInitialCellPositionsImpl(hknpWorld *world) {
  hknpMotion *motions = world->m_motionManager.m_motions.begin();
  hkArray<hkVector4f> positions;
  hkArray<unsigned char> weights;
  hkVector4f lower = DAT_143828660, upper;
  upper.setNeg<4>(lower);
  unsigned peak = world->m_motionManager.m_peakMotionIndex;
  for (unsigned i = 0; i <= peak; ++i) {
    hknpMotion *m = motions + i;
    if (m->m_solverId.value() == 0 || m->m_solverId.value() == 0x7fffffff)
      continue;
    const hkVector4f &p = m->m_centerOfMassAndMassFactor;
    lower.setMin(lower, p);
    upper.setMax(upper, p);
    positions.pushBack(p);
    weights.pushBack(m->m_spaceSplitterWeight);
  }

  hkVector4f extent;
  extent.setSub(upper, lower);
  for (int i = 0; i < m_numGridCells; ++i) {
    hkVector4f factor;
    factor.set((i % 4) * 0.25f, (i / 4) * 0.25f, (i / 4) * 0.25f, 0);
    m_clusterCenters[i].setAddMul(lower, extent, factor);
  }

  const hkVector4f *pos = positions.begin();
  const unsigned char *weight = weights.begin();
  int numPositions = positions.getSize();
  m_totalPopulation = numPositions;

  for (int iter = 0; iter < 20; ++iter) {
    hkVector4f newKMeanCenters[16];
    for (int c = 0; c < m_numGridCells; ++c)
      newKMeanCenters[c].setZero();
    for (int c = 0; c < m_numGridCells; ++c)
      m_populationCount[c] = 0;
    for (int i = 0; i < numPositions; ++i) {
      int cell = getCellIdx(pos[i]);
      newKMeanCenters[cell].add(pos[i]);
      m_populationCount[cell] += weight[i];
    }
    for (int c = 0; c < m_numGridCells; ++c) {
      const int &population = m_populationCount[c];
      const hkVector4f &sum = newKMeanCenters[c];
      hkVector4f &center = m_clusterCenters[c];
      hkSimdFloat32 n = hkSimdFloat32::fromInt32(population);
      hkSimdFloat32 inv = n.reciprocal();
      center = sum;
      center.mul(inv);
    }
    FUN_141778230(this, m_numGridCells);
  }
}
}   // namespace f4m_141777e60
