// src/f4staging/f4blk_140dc0000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x140dc4520
namespace f4m_140dc4520 {
struct BSAnimationUpdateData {
  float fDeltaTime;
  const NiPoint3 *pOptionalEyePosition;
  void *pUpdateFunctor;
  unsigned short usMinUpdateBones;
  bool bForceUpdate, bCanInterpolate, bVisible, bEnableFootIK;
};
class NiCamera {
public:
  char object[0xa0];
  NiPoint3 worldTranslate;
};
class NiAVObject {
public:
  char object[0x108];
  unsigned __int64 m_uFlags;
};
class BSLightingShaderProperty {
public:
  char shaderData[0x60];
  unsigned lastRenderPass;
};
class bhkNPCollisionObject {
public:
  bool IsBodyStatic() const;
  bool IsBodyStaticOrKeyframed() const;
};
class bhkCharacterController {
public:
  bhkNPCollisionObject *GetSupportBody() const;
};
class AIProcess {
public:
  float QMaxAlpha() const;
  BSLightingShaderProperty *GetLightingShaderProperty();
  bhkCharacterController *GetCharController();
};
class PlayerCamera {
public:
  bool FUN_14124e7f0(unsigned) const;
};
class ActorValueInfo;
class ActorValue {
public:
  char actorValues[0x30];
  ActorValueInfo *pANIMATION_MULT;
};
extern ActorValue &FUN_14006b1f0();
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &);
};
class TESRace {
public:
  char raceData[0x1a0];
  unsigned flags;
};
class Actor;
struct ProcessLists {
  char processes[0x90];
  Actor *detectedActor;
};
extern ProcessLists *DAT_1458e2a30;
extern unsigned DAT_145ac6af4;
extern float DAT_143792b08, DAT_145ac6af0, DAT_146721ba8;
extern bool DAT_143792b68;
extern unsigned short DAT_143792b20, DAT_143792b38;
extern PlayerCamera *DAT_1458ceb28;
extern NiCamera *FUN_140d3c6b0();
class Actor {
public:
  struct Methods {
    void *beforeGet3D[140];
    NiAVObject *(*Get3D)(Actor *);
    void *betweenQueries[150];
    bool (*CanInterpolate)(Actor *);
  } *methods;
  char referenceData[0x50];
  ActorValueOwner actorValues;
  char movementData[0x130 - 0x60];
  unsigned state, actionState;
  char eventSinks[0x168 - 0x138];
  void *postAnimationFunctor;
  char actorData[0x300 - 0x170];
  AIProcess *pCurrentProcess;
  char processData[0x418 - 0x308];
  TESRace *pRace;
  char animationData[0x43c - 0x420];
  unsigned uiFlags;
  bool ShouldBeRagdolled() const;

protected:
  void ModifyAnimationUpdateData(BSAnimationUpdateData &);
};
template <class T> inline bool HasBit(T flags, unsigned bit) {
  return ((flags >> bit) & 1) != 0;
}
// src: PC_PDB_2019 0x140dc4520
void Actor::ModifyAnimationUpdateData(BSAnimationUpdateData &arUpdateData) {
  if (!(DAT_145ac6af4 & 1)) {
    DAT_145ac6af4 |= 1;
    DAT_145ac6af0 = DAT_143792b08;
  }
  NiAVObject *root = methods->Get3D(this);
  arUpdateData.bVisible =
      root && (!pCurrentProcess || pCurrentProcess->QMaxAlpha() != 0.0f) &&
      (HasBit(pRace->flags, 7) || !HasBit(root->m_uFlags, 39) ||
       DAT_1458e2a30->detectedActor == this);
  if (!arUpdateData.bVisible) {
    BSLightingShaderProperty *property =
        pCurrentProcess ? pCurrentProcess->GetLightingShaderProperty() : 0;
    arUpdateData.bVisible =
        property ? DAT_146721ba8 - property->lastRenderPass < DAT_145ac6af0
                 : false;
  }
  arUpdateData.pOptionalEyePosition =
      FUN_140d3c6b0() ? &FUN_140d3c6b0()->worldTranslate : 0;
  arUpdateData.pUpdateFunctor = &postAnimationFunctor;
  arUpdateData.bForceUpdate =
      arUpdateData.bForceUpdate || HasBit(uiFlags, 17) || HasBit(uiFlags, 29);
  arUpdateData.usMinUpdateBones = 0;
  if (!DAT_143792b68 || DAT_1458ceb28->FUN_14124e7f0(12) ||
      ShouldBeRagdolled() || (state & 0x1e00000) == 0xc00000)
    arUpdateData.usMinUpdateBones = 0xffff;
  else if (actionState & 0xc0000)
    arUpdateData.usMinUpdateBones = DAT_143792b20;
  else if (HasBit(uiFlags, 23))
    arUpdateData.usMinUpdateBones = DAT_143792b38;
  uiFlags &= ~(1u << 17);
  arUpdateData.bCanInterpolate = methods->CanInterpolate(this);
  bool onMovingBody = false;
  if (pCurrentProcess) {
    bhkCharacterController *controller = pCurrentProcess->GetCharController();
    if (controller) {
      bhkNPCollisionObject *support = controller->GetSupportBody();
      if (support)
        onMovingBody =
            !support->IsBodyStatic() && support->IsBodyStaticOrKeyframed();
    }
  }
  arUpdateData.bEnableFootIK =
      !(actionState & 0xc0000) && !HasBit(actionState, 21) && !onMovingBody;
  ActorValueInfo *info = FUN_14006b1f0().pANIMATION_MULT;
  float value = actorValues.GetActorValue(*info);
  float speed = (value < 0.0f ? -value : value) * 0.01f;
  if (speed == 0.0f)
    speed = 1.0f;
  arUpdateData.fDeltaTime *= speed;
}
}   // namespace f4m_140dc4520
