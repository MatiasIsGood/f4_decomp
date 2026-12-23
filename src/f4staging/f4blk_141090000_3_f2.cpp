// src/f4staging/f4blk_141090000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>

// @f4 0x141093540
namespace f4m_141093540 {
extern const float DAT_1437200a8; // upper factor
extern const float DAT_143720090; // lower factor
extern float       DAT_145ad85b0; // scale

// The ratio a / b clamped to [lower * scale, upper * scale].
float FUN_141093540(float a, float b)
{
    float ratio = a / b;
    float upper = DAT_145ad85b0 * DAT_1437200a8;
    float lower = DAT_145ad85b0 * DAT_143720090;
    if (ratio > upper)
    {
        return upper;
    }
    if (ratio < lower)
    {
        return lower;
    }
    return ratio;
}
}   // namespace f4m_141093540

// @f4 0x141093f40
namespace f4m_141093f40 {
class Actor;
template <unsigned int Bits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {
public:
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};

extern const float DAT_145ad85c4;
extern const float DAT_1437c99c8;

extern const float DAT_142c49dd8;
static inline float WrapAngle(float angle) {
  float result = fmodf(angle, DAT_145ad85c4);
  if (result < 0.0f)
    result += DAT_145ad85c4;
  return result;
}

class CombatTargetLocationAngle {
public:
  float fAngle, fWidth, fStart, fEnd;
  float AngularDistance(float angle, float &direction) const {
    float difference = angle - fAngle;
    direction = 0.0f;
    if (difference != 0.0f) {
      direction = 1.0f;
      if (difference < 0.0f) {
        if (difference > -3.14159265f) {
          direction = -1.0f;
          difference = -difference;
        } else {
          difference += DAT_1437c99c8;
        }
      } else if (difference > DAT_142c49dd8) {
        direction = -1.0f;
        difference = DAT_1437c99c8 - difference;
      }
    }
    return difference;
  }
};

struct CombatArcReservation {
  CombatTargetLocationAngle angle;
  BSPointerHandle<Actor> actor;
};
class CombatTargetArc : public CombatTargetLocationAngle {
public:
  CombatArcReservation *reservation;
};
class BSScrapArrayAllocator {
public:
  void *pScrapHeap;
  CombatTargetArc *pBuffer;
  unsigned uiAllocSize;
  BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}
};
extern void FUN_141b10d00(BSTArrayBase *);
extern void FUN_141b10fc0(BSTArrayBase *);
extern void FUN_141b114b0(BSScrapArrayAllocator *);
struct ArcScratchArray : BSScrapArrayAllocator, BSTArrayBase {
  ArcScratchArray() { FUN_141b10d00(this); }
  void Destroy() {
    if (pBuffer) {
      FUN_141b114b0(this);
      size = 0;
    }
    FUN_141b10fc0(this);
  }
};

struct CombatArcArray : BSTArrayHeapAllocator, BSTArrayBase {};

struct ArrayFunctor {
  const void *vtable;
  BSScrapArrayAllocator *allocator;
};
extern char DAT_142c49db8[], DAT_142c496c8[];
extern bool FUN_141b10f40(BSTArrayBase &, void *, unsigned, unsigned, unsigned);
extern void FUN_141097680(void *, unsigned, unsigned, float, float);
template <class T> class BSScrapArray : public BSScrapArrayAllocator {
public:
  BSTArrayBase contents;
  void Prepare(unsigned count) {
    ArrayFunctor func = {DAT_142c49db8, this};
    FUN_141b10f40(contents, &func, uiAllocSize, count, sizeof(T));
    if (pBuffer)
      contents.size = 0;
  }
  unsigned AddAngle() {
    ArrayFunctor func = {DAT_142c49db8, this};
    unsigned index = contents.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(func), uiAllocSize,
        sizeof(T));
    func.vtable = DAT_142c496c8;
    return index;
  }
  void Append(float angle, float width) {
    unsigned index = AddAngle();
    if (index != ~0u)
      FUN_141097680(this, index, 1, angle, width);
  }
};
class CombatTargetReservation {
public:
  unsigned uiTargetID;
  CombatArcArray ArcArray;
  bool FindTargetReservations(BSPointerHandle<Actor>, unsigned,
                              BSScrapArray<CombatTargetLocationAngle> &) const;
};
extern bool FUN_141097780(const void *, void *);
extern void FUN_141096b30(void *, unsigned);
inline float CeilAngleIndex(float value) {
  float whole = float(int(value));
  return whole - value < 0.0f ? whole + 1.0f : whole;
}
inline float FloorAngleIndex(float value) {
  float whole = float(int(value));
  return value - whole < 0.0f ? whole - 1.0f : whole;
}
// src: PC_PDB_2019 0x141093f40
bool CombatTargetReservation::FindTargetReservations(
    BSPointerHandle<Actor> ahActor, unsigned auiCount,
    BSScrapArray<CombatTargetLocationAngle> &arAngleArray) const {
  float step = DAT_145ad85c4 / auiCount;
  arAngleArray.Prepare(auiCount);
  ArcScratchArray tempArray;
  FUN_141097780(&ArcArray, &tempArray);
  const BSPointerHandle<Actor> actor = ahActor;
  for (unsigned i = 0; i < tempArray.size; ++i) {
    CombatTargetArc &arc = tempArray.pBuffer[static_cast<int>(i)];
    if (arc.reservation && arc.reservation->actor.value == actor.value) {
      FUN_141096b30(&tempArray, i);
      break;
    }
  }
  if (!tempArray.size) {
    for (unsigned i = 0; i < auiCount; ++i)
      arAngleArray.Append(i * step, DAT_145ad85c4);
  } else {
    for (unsigned i = 0; i < tempArray.size; ++i) {
      const CombatTargetArc &arc = tempArray.pBuffer[i];
      if (arc.reservation)
        continue;
      int start = int(CeilAngleIndex(arc.fStart * auiCount / DAT_145ad85c4));
      int end = int(FloorAngleIndex(arc.fEnd * auiCount / DAT_145ad85c4));
      if (arc.fStart >= arc.fEnd)
        start -= auiCount;
      for (int j = start; j <= end; ++j) {
        float angle = WrapAngle(j * step);
        float width = arc.fWidth;
        float direction;
        float distance = arc.AngularDistance(angle, direction);
        unsigned index = arAngleArray.AddAngle();
        if (index != ~0u)
          FUN_141097680(&arAngleArray, index, 1, angle,
                        width - 2.0f * fabsf(distance * direction));
      }
    }
  }
  bool result = arAngleArray.contents.size != 0;
  tempArray.Destroy();
  return result;
}
}   // namespace f4m_141093f40
