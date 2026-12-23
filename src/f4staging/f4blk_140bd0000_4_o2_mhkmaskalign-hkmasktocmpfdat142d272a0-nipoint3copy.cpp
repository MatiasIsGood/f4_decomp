// src/f4staging/f4blk_140bd0000_4_o2_mhkmaskalign-hkmasktocmpfdat142d272a0-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F DAT_142d272a0
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "Actor.h"
#include "AIProcess.h"

// @f4 0x140bd4620
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140bd4620 {
#define HK_MASKTOCMP_F DAT_142d272a0
#define HKMASKALIGN_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class bhkNPCollisionObject {
public:
  bool GetAabb(hkAabb &arAabbOut) const;
};

// GetPoseBound takes the process as its only argument and returns the bound object.
extern bhkNPCollisionObject *FUN_140e78eb0(const AIProcess *self);

namespace VATSMenuPrivate {
static inline AIProcess *GetProcess(const Actor &actor) {
  return actor.pCurrentProcess;
}

static __forceinline void HavokToWorld(NiPoint3 &arPos, const hkVector4f &center) {
  const float worldScale = 69.9912491f;
  const float x = center.getComponent(0).getReal();
  arPos.x = x * worldScale;
  const float y = center.getComponent(1).getReal();
  arPos.y = y * worldScale;
  const float z = center.getComponent(2).getReal();
  arPos.z = z * worldScale;
}

// src: PC_PDB_2019 0x140bd4620
void GetTargetPosition(const TESObjectREFR &arTarget, NiPoint3 &arPos) {
  const TESObjectREFR *pActor = arTarget.cFormType == 0x41 ? &arTarget : 0;
  AIProcess *pProcess = pActor ? GetProcess(static_cast<const Actor &>(arTarget)) : 0;
  if (pProcess) {
    bhkNPCollisionObject *pBound = FUN_140e78eb0(pProcess);
    hkAabb aabb;
    if (pBound && pBound->GetAabb(aabb)) {
      hkVector4f center;
      center.setAdd(aabb.m_max, aabb.m_min);
      center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
      HavokToWorld(arPos, center);
      return;
    }
  }
  arPos = arTarget.data.Location;
}
} // namespace VATSMenuPrivate
}   // namespace f4m_140bd4620
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
