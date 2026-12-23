// src/f4staging/f4blk_140fb0000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140fbb520
namespace f4m_140fbb520 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
  NiPoint3 UnitCross(const NiPoint3 &) const throw();
  bool operator==(const NiPoint3 &v) const {
    return x == v.x && y == v.y && z == v.z;
  }
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  float w;
  NiPoint3A(const NiPoint3 &p) : NiPoint3(p) {}
};
class NiMatrix3 {
public:
  float entry[3][4];
};
class TESObjectCELL;
class ActorCause;
struct BGSHazardData {
  char settings[20];
  unsigned flags;
  bool IsFlagSet(unsigned bit) const { return (flags >> bit) & 1; }
};
class BGSHazard {
public:
  char formState[196];
  float fRadius;
  BGSHazardData *GetData() throw();
};
struct SpawnData {
  BGSHazard *pHazard;
  TESObjectCELL *pCell;
  NiPoint3 Location, ImpactNormal, ForwardVector;
  ActorCause *pActorCause;
  float fDuration, fRadius, fMagnitude;
  bool bMustSpawn, bPersistent, bIgnoreRadiusCheck;
};
class ProcessLists {
public:
  float GetSystemTimeClock() throw();
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
class MemoryContext {
  unsigned previous;

public:
  MemoryContext(unsigned context) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = context;
  }
  ~MemoryContext() throw() { DAT_146a8c9c0 = previous; }
};
extern const NiPoint3 DAT_145c08da0;
extern float DAT_145ad6db0;
extern ProcessLists *DAT_1458cee98;
extern bool FUN_140fbc840(const SpawnData &) throw();
extern void FUN_141c93da0(const NiPoint3A &, NiMatrix3 &) throw();
class TESObjectREFR {
public:
  static void *operator new(size_t) throw();
  void SetOrientation(const NiMatrix3 &) throw();
  char refData[272];
};
class Hazard : public TESObjectREFR {
public:
  char hazardState[16];
  float fLifetime, fTargetTimer, fRadius, fMagnitude;
  char remaining[32];
  Hazard(BGSHazard *, TESObjectCELL *, const NiPoint3 &, ActorCause *) throw();
  void Initialize() throw();
  class Manager {
  public:
    void CheckHazardLimit(const SpawnData &) throw();
    void Add(Hazard *) throw();
  };
  static Hazard *Spawn(const SpawnData &) throw();
};
extern Hazard::Manager *DAT_145a6bd90;
// src: PC_PDB_2019 0x140fbb520
Hazard *Hazard::Spawn(const SpawnData &arSpawnData) throw() {
  MemoryContext context(0x5b);
  Hazard *result = 0;
  if (arSpawnData.pHazard && arSpawnData.pCell) {
    bool canSpawn = arSpawnData.bMustSpawn;
    if (!canSpawn)
      canSpawn = DAT_1458cee98->GetSystemTimeClock() - DAT_145ad6db0 >= 0.1f;
    if (canSpawn && !FUN_140fbc840(arSpawnData)) {
      DAT_145a6bd90->CheckHazardLimit(arSpawnData);
      if (arSpawnData.pHazard)
        result = new Hazard(arSpawnData.pHazard, arSpawnData.pCell,
                            arSpawnData.Location, arSpawnData.pActorCause);
      if (result) {
        if (arSpawnData.pHazard->GetData()->IsFlagSet(2)) {
          const float nx = arSpawnData.ImpactNormal.x;
          if (!(nx == DAT_145c08da0.x &&
                arSpawnData.ImpactNormal.y == DAT_145c08da0.y &&
                arSpawnData.ImpactNormal.z == DAT_145c08da0.z)) {
            NiMatrix3 rotation;
            if (DAT_145c08da0 == arSpawnData.ForwardVector)
              FUN_141c93da0(arSpawnData.ImpactNormal, rotation);
            else {
              NiPoint3 LeftVec =
                  arSpawnData.ImpactNormal.UnitCross(arSpawnData.ForwardVector);
              NiPoint3 newForwardVec =
                  LeftVec.UnitCross(arSpawnData.ImpactNormal);
              rotation.entry[0][1] = -LeftVec.y;
              rotation.entry[0][2] = -LeftVec.z;
              rotation.entry[0][0] = -LeftVec.x;
              rotation.entry[0][3] = 0;
              rotation.entry[1][0] = newForwardVec.x;
              rotation.entry[1][1] = newForwardVec.y;
              rotation.entry[1][2] = newForwardVec.z;
              rotation.entry[1][3] = 0;
              rotation.entry[2][0] = nx;
              rotation.entry[2][1] = arSpawnData.ImpactNormal.y;
              rotation.entry[2][2] = arSpawnData.ImpactNormal.z;
              rotation.entry[2][3] = 0;
            }
            result->SetOrientation(rotation);
          }
        }
        result->Initialize();
        float now = DAT_1458cee98->GetSystemTimeClock();
        if (arSpawnData.bPersistent) {
          DAT_145ad6db0 = now;
          result->fLifetime = -1.f;
        } else {
          DAT_145ad6db0 = now;
          if (arSpawnData.fDuration > 0)
            result->fLifetime = arSpawnData.fDuration;
        }
        result->fRadius = arSpawnData.fRadius > 0
                              ? arSpawnData.fRadius
                              : arSpawnData.pHazard->fRadius;
        result->fMagnitude = arSpawnData.fMagnitude;
        DAT_145a6bd90->Add(result);
      }
    }
  }
  return result;
}
}   // namespace f4m_140fbb520
