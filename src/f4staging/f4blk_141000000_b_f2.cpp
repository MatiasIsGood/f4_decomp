// src/f4staging/f4blk_141000000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x14100bba0
namespace f4m_14100bba0 {
class NiPoint3 {
public:
  float x, y, z;
  bool operator==(const NiPoint3 &pt) const {
    return x == pt.x && y == pt.y && z == pt.z;
  }
};

enum ACTOR_STANCE { ACTOR_STANCE_COUNT = 5 };

template <class T> class CombatFlagsT {
public:
  T Flags;
  bool IsFlagSet(int iBit) const {
    return ((static_cast<unsigned int>(Flags) >> iBit) & 1) != 0;
  }
  void SetFlag(T mask, bool bSet) {
    if (bSet)
      Flags |= mask;
    else
      Flags &= ~mask;
  }
};

class CombatCoverSearchData {
public:
  unsigned int hActor;
  CombatFlagsT<int> Flags;
  float OptimalRange[2];
  float MaximumRange[2];
  float fActorRadius;
  float fActorHighAttackOffset;
  float fActorLowAttackOffset;
};

class CombatCoverEdge {
public:
  char pad[88];
};

class CombatCoverEdgeSegment {
public:
  int eType;
  short sIndex;
  short sFlags;
  float fStart[2];
  float fMinOffset;
  float fMaxOffset;
  bool IsFlagSet(int iBit) const {
    return ((static_cast<unsigned int>(sFlags) >> iBit) & 1) != 0;
  }
  bool IsBlocked(bool bLeft) const {
    return bLeft ? IsFlagSet(4) : IsFlagSet(3);
  }
};

extern unsigned int DAT_145ad750c, DAT_145ad7508;

static inline bool IsOffsetFlagSet(float fOffset) {
  unsigned int uiIndex;
  if (!(DAT_145ad750c & 1)) {
    DAT_145ad750c |= 1;
    uiIndex = DAT_145ad7508 = 0;
  } else
    uiIndex = DAT_145ad7508;
  return (reinterpret_cast<unsigned char *>(&fOffset)[uiIndex] & 2) != 0;
}

class CombatObject {
public:
  virtual ~CombatObject();
  unsigned int uiRefCount;
};

class CombatCoverLocation : public CombatObject {
public:
  CombatCoverEdge CoverEdge;
  CombatCoverEdgeSegment CoverEdgeSegment;
  NiPoint3 CoverLocation;
  NiPoint3 AttackLocation;
  NiPoint3 ThreatLocation;
  unsigned int hActor;
  ACTOR_STANCE eActorStance;
  CombatFlagsT<int> Flags;
  float fCoverOffset;
  float fAttackOffset;
  unsigned char ucMinHeight;
  unsigned char ucMaxHeight;
  void Initialize(const CombatCoverSearchData &arSearchData,
                  const NiPoint3 &arCoverLocation,
                  const NiPoint3 &arAttackLocation, float afAttackOffset,
                  ACTOR_STANCE aeActorStance);
};

// src: PC_PDB_2019 0x14100bba0
void CombatCoverLocation::Initialize(const CombatCoverSearchData &arSearchData,
                                     const NiPoint3 &arCoverLocation,
                                     const NiPoint3 &arAttackLocation,
                                     float afAttackOffset,
                                     ACTOR_STANCE aeActorStance) {
  CoverLocation = arCoverLocation;
  AttackLocation = arAttackLocation;
  eActorStance = aeActorStance;
  fAttackOffset = afAttackOffset > -FLT_MAX ? afAttackOffset : fCoverOffset;

  int eType = CoverEdgeSegment.eType;
  bool bCanAttack =
      eType == 2 ||
      (CoverEdgeSegment.IsFlagSet(2) &&
       !CoverEdgeSegment.IsBlocked(Flags.IsFlagSet(3))) ||
      (eType == 1 && CoverLocation == AttackLocation);
  Flags.SetFlag(0x400, bCanAttack);

  float fOffset = fCoverOffset;
  bool bInRange =
      IsOffsetFlagSet(fOffset) ||
      (Flags.IsFlagSet(3)
           ? CoverEdgeSegment.IsFlagSet(0) &&
                 !(fOffset - arSearchData.fActorLowAttackOffset >
                   CoverEdgeSegment.fMinOffset)
           : CoverEdgeSegment.IsFlagSet(1) &&
                 fOffset + arSearchData.fActorLowAttackOffset >=
                     CoverEdgeSegment.fMaxOffset);
  Flags.SetFlag(0x10, bInRange);

  bool bCanPeek;
  if (bInRange || eType <= 4)
    bCanPeek = true;
  else
    bCanPeek = (Flags.Flags & 0x60) && eActorStance != 4;
  Flags.SetFlag(0x800, bCanPeek);

  bool bCanStand = false;
  switch (eType) {
  case 3:
  case 4:
    bCanStand = bInRange;
    break;
  case 5:
    bCanStand = (Flags.Flags & 0xe0) != 0;
    break;
  case 6:
    bCanStand = true;
    break;
  }
  Flags.SetFlag(0x100, bCanStand);
}
}   // namespace f4m_14100bba0
