// src/f4staging/f4blk_141000000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14100e1d0
namespace f4m_14100e1d0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
  NiPoint3 &operator=(const NiPoint3 &pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
  NiPoint3 operator+(const NiPoint3 &pt) const {
    return NiPoint3(x + pt.x, y + pt.y, z + pt.z);
  }
  NiPoint3 operator*(float fScalar) const {
    return NiPoint3(x * fScalar, y * fScalar, z * fScalar);
  }
};

class ActorStance {
public:
  unsigned char ucStance, ucStanceModifier;
  bool bMirrored;
};

class BGSEquipIndex {
public:
  unsigned int uiIndex;
  BGSEquipIndex() : uiIndex(0) {}
};

class Actor {
public:
  BGSEquipIndex GetRangedWeaponEquipIndex() const;
  float GetFireLocationHorizontalOffset(BGSEquipIndex aEquipIndex,
                                        const ActorStance &arStance) const;
};
extern float FUN_140d86660(const Actor *self);
extern float FUN_140d86590(const Actor *self);

class CombatCoverEdge {
public:
  void *pNavmeshInfo;
  char Data[0x10];
  NiPoint3 VertexArray[2];
  NiPoint3 Normal;
  NiPoint3 EdgeVector;
  float fLength;
  unsigned int uiCoverKey;
  unsigned short usCoverEdgeIndexArray[2];
};

class CombatCoverEdgeSegment {
public:
  int eType;
  short sIndex;
  short sFlags;
  float fStart;
  float fEnd;
  float fOffsetArray[2];
  bool IsFlagSet(int iBit) const {
    return ((static_cast<unsigned int>(sFlags) >> iBit) & 1) != 0;
  }
};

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
  int eActorStance;
  int Flags;
  float fCoverOffset;
  float fAttackOffset;
  void GetLocation(float afOffset, NiPoint3 &arLocation) const {
    arLocation = CoverEdge.EdgeVector * (afOffset - fCoverOffset) + CoverLocation;
  }
};

class CombatCoverUtilities {
public:
  static float CalculateCoverAttackOffset(
      const CombatCoverEdge &arCoverEdge,
      const CombatCoverEdgeSegment &arCoverEdgeSegment,
      const NiPoint3 &arCoverLocation, float afCoverOffset,
      unsigned int auiDirection, float afActorAttackOffset,
      float afActorRadius, const NiPoint3 &arTargetLocation);
  static void CalculateCoverLocations(
      Actor &arActor, const CombatCoverLocation &arCombatCoverLocation,
      const ActorStance &arStance, const NiPoint3 &arThreatLocation,
      float &arfCoverOffset, float &arfAttackOffset, NiPoint3 &arCoverLocation,
      NiPoint3 &arAttackLocation);
};

// src: PC_PDB_2019 0x14100e1d0
void CombatCoverUtilities::CalculateCoverLocations(
    Actor &arActor, const CombatCoverLocation &arCombatCoverLocation,
    const ActorStance &arStance, const NiPoint3 &arThreatLocation,
    float &arfCoverOffset, float &arfAttackOffset, NiPoint3 &arCoverLocation,
    NiPoint3 &arAttackLocation) {
  float fForwardLength = FUN_140d86660(&arActor);
  float fActorRadius = FUN_140d86590(&arActor) * 0.5f;
  if (!(fActorRadius > fForwardLength))
    fActorRadius = fForwardLength;
  float fAttackOffset = fabsf(arActor.GetFireLocationHorizontalOffset(
      arActor.GetRangedWeaponEquipIndex(), arStance));
  const CombatCoverEdgeSegment &rSegment =
      arCombatCoverLocation.CoverEdgeSegment;
  float fOffset = arCombatCoverLocation.CoverEdgeSegment.fOffsetArray[!arStance.bMirrored];
  if (rSegment.IsFlagSet(2)) {
    fOffset = (rSegment.fEnd + rSegment.fStart) * 0.5f;
  } else if (arStance.bMirrored) {
    fOffset += fAttackOffset;
    float fMax = rSegment.fEnd - fActorRadius - 0.0001f;
    if (!(fOffset < fMax))
      fOffset = fMax;
  } else {
    fOffset -= fAttackOffset;
    float fMin = fActorRadius + rSegment.fStart + 0.0001f;
    if (!(fOffset > fMin))
      fOffset = fMin;
  }
  arfCoverOffset = fOffset;
  arCombatCoverLocation.GetLocation(arfCoverOffset, arCoverLocation);
  arfAttackOffset = CalculateCoverAttackOffset(
      arCombatCoverLocation.CoverEdge, rSegment, arCoverLocation,
      arfCoverOffset, !arStance.bMirrored, fAttackOffset, fActorRadius,
      arThreatLocation);
  arCombatCoverLocation.GetLocation(arfAttackOffset, arAttackLocation);
}
}   // namespace f4m_14100e1d0
