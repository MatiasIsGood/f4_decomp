// src/f4staging/f4blk_141020000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <math.h>
#include <new>

// @f4 0x141029010
namespace f4m_141029010 {
struct TESForm;
struct BGSWorldLocation {
    NiPoint3 Point;
    TESForm* pSpace;
};
struct DetectionLevels {
    short sVisualLevel;
    short sSoundLevel;
};
struct CombatFlagsT {
    int value;
    bool IsSet(int bit) const { return ((unsigned)value >> bit) & 1; }
};
struct CombatActor {
    unsigned hActor;
    float fWeightedDPS;
    float fCombatStrength;
    CombatFlagsT Flags;
};
struct CombatTarget : CombatActor {
    DetectionLevels DetectionLevel;
    float fStealthPoints;
    BGSWorldLocation LastKnownLocation;
    BGSWorldLocation LastDetectedLocation;
    BGSWorldLocation LastSeenLocation;
    BGSWorldLocation LastVisibleLocation;
    BGSWorldLocation LastAttackLocation;
    BGSWorldLocation LastDetectedEventLocation;
    float fLastSeenTimeStamp;
    float fLastDetectedTimeStamp;
    float fLastKnownTimeStamp;
    float fLastAttackTimeStamp;
    float fLastDetectedEventTimeStamp;
    float fSuspectedTimeStamp;
    float fLostTimeStamp;
    unsigned hDetectingMember;
    unsigned short usAttackerCount;
};

struct CombatTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    const CombatTarget& operator[](unsigned i) const { return ((const CombatTarget*)data)[i]; }
};

class CombatGroup {
public:
    unsigned uiGroupID;
    unsigned uiGroupNum;
    CombatTargetArray TargetArray;

    int GetMaxTargetDetectionLevel() const;
};

// src: PC_PDB_2019 0x141029010
int CombatGroup::GetMaxTargetDetectionLevel() const
{
    int best = -1000;
    for (unsigned i = 0; i < TargetArray.size; i++) {
        const CombatTarget& t = TargetArray[i];
        int level = (t.DetectionLevel.sVisualLevel > 0 && (0.0f < t.fStealthPoints || t.Flags.IsSet(17))) ? 0 : t.DetectionLevel.sVisualLevel;
        best = (best > level) ? best : level;
    }
    return best;
}
}   // namespace f4m_141029010

// @f4 0x141029a80
namespace f4m_141029a80 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() throw() {}
  NiPoint3(float a, float b, float c) throw() : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &p) throw() : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator+(const NiPoint3 &p) const throw() {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  NiPoint3 operator-(const NiPoint3 &p) const throw() {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator*(float f) const throw() {
    return NiPoint3(x * f, y * f, z * f);
  }
  float SqrLength() const throw() { return x * x + y * y + z * z; }
};
extern float DAT_143725da8;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class MemoryManager;
extern void FUN_141b0f450(char *, unsigned *) throw();
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool) throw();
extern void FUN_141b10fd0(BSTArrayHeapAllocator *) throw();
extern void FUN_141b10d00(BSTArrayBase *) throw();

class BSPathingAvoidNode {
public:
  NiPoint3 Point1, Point2;
  float fRadius, fCost;
  int eType;
  BSPathingAvoidNode(const NiPoint3 &p, float r, float c) throw()
      : Point1(p), fRadius(r), fCost(c), eType(0) {}
};
template <class T, class Allocator> struct BSTArray {
  Allocator allocator;
  BSTArrayBase array;
};
template <class T, class Allocator>
struct BSTArrayRefCounted : public BSTArray<T, Allocator> {
  unsigned m_uiRefCount;
};
class BSPathingAvoidNodeArray
    : public BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator> {
public:
  BSPathingAvoidNodeArray() throw() {
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&array);
    m_uiRefCount = 0;
  }
  void push_back(const BSPathingAvoidNode &n) throw() {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f(&allocator);
    unsigned index = array.AddUninitialized(f, allocator.capacity, sizeof(n));
    new (static_cast<BSPathingAvoidNode *>(allocator.data) + index)
        BSPathingAvoidNode(n);
  }
};
class Actor;
class CombatGroup {
public:
  BSPathingAvoidNodeArray *
  CreateFlankingAvoidNodeArray(Actor *, const NiPoint3 &, float,
                               BSPathingAvoidNodeArray *) const;
  void ComputeTargetBoundingBox(NiPoint3 *apCorners,
                                bool abAlreadyInitialized) const throw();
};
// src: PC_PDB_2019 0x141029a80
BSPathingAvoidNodeArray *CombatGroup::CreateFlankingAvoidNodeArray(
    Actor *, const NiPoint3 &, float,
    BSPathingAvoidNodeArray *apExistingAvoidNodeArray) const {
  float fRadius = 1024.0f;
  NiPoint3 corners[8];
  ComputeTargetBoundingBox(corners, false);
  NiPoint3 center = (corners[0] + corners[7]) * 0.5f;
  float fLengthSq = (corners[0] - corners[7]).SqrLength();
  if (fLengthSq > 1048576.0f)
    fRadius = sqrtf(fLengthSq);
  BSPathingAvoidNodeArray *result = apExistingAvoidNodeArray;
  if (!result) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    void *storage = FUN_141b0efd0(
        reinterpret_cast<MemoryManager *>(DAT_1438cc980), 32, 0, false);
    result = new (storage) BSPathingAvoidNodeArray;
  }
  result->push_back(BSPathingAvoidNode(center, fRadius, DAT_143725da8 * 4.0f));
  return result;
}
}   // namespace f4m_141029a80
