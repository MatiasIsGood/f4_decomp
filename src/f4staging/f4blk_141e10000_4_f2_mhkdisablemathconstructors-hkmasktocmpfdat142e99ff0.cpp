// src/f4staging/f4blk_141e10000_4_f2_mhkdisablemathconstructors-hkmasktocmpfdat142e99ff0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142e99ff0
#include "f4_common.h"
#include <float.h>
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
extern "C" {
extern __declspec(align(16)) const int HK_MASKTOCMP_F[64];
}

// @f4 0x141e14af0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141e14af0 {
#define HK_MASKTOCMP_F DAT_142e99ff0

#define HK_DISABLE_MATH_CONSTRUCTORS
class hknpCharacterMovementUtil {
public:
  struct hknpMovementUtilInput {
    enum DesiredVelocitySpace { SURFACE_SPACE, WORLD_SPACE };
    hknpMovementUtilInput() : m_desiredVelocitySpace(SURFACE_SPACE) {}
    hkVector4f m_forward, m_up, m_surfaceNormal, m_currentVelocity, m_desiredVelocity,
        m_surfaceVelocity;
    float m_gain, m_maxVelocityDelta;
    hkEnum<DesiredVelocitySpace, unsigned char> m_desiredVelocitySpace;
  };
  static void calculateMovement(const hknpMovementUtilInput &input, hkVector4f &velocityOut);
};

class bhkCharacterController;
class hknpCharacterState : public hkReferencedObject {
public:
  enum hknpCharacterStateType {
    HK_CHARACTER_ON_GROUND,
    HK_CHARACTER_JUMPING,
    HK_CHARACTER_IN_AIR,
    HK_CHARACTER_CLIMBING,
    HK_CHARACTER_FLYING,
    HK_CHARACTER_USER_STATE_0,
    HK_CHARACTER_USER_STATE_1,
    HK_CHARACTER_USER_STATE_2,
    HK_CHARACTER_USER_STATE_3,
    HK_CHARACTER_USER_STATE_4,
    HK_CHARACTER_USER_STATE_5,
    HK_CHARACTER_MAX_STATE_ID
  };
  virtual hknpCharacterStateType getType() const;
  virtual void update();
  virtual void change();
  virtual void enterState();
  virtual void leaveState();
};
class bhkCharacterState : public hknpCharacterState {
public:
  virtual void Update(bhkCharacterController &arInput);
};
class hknpCharacterContext {
public:
  char stateData[0x60];
};
struct hknpCharacterSurfaceInfo {
  bool isSurfaceDynamic;
  unsigned char supportedState;
  float surfaceDistanceExcess;
  hkVector4f surfaceNormal;
  hkVector4f surfaceVelocity;
};
struct hkStepInfo {
  float startTime, endTime, deltaTime, invDeltaTime;
};

class bhkNPCollisionObject {
public:
  virtual void v00();
  virtual void v01();
  virtual void v02();
  virtual void v03();
  virtual void v04();
  virtual void v05();
  virtual void v06();
  virtual void v07();
  virtual void v08();
  virtual void v09();
  virtual void v0a();
  virtual void v0b();
  virtual void v0c();
  virtual void v0d();
  virtual void v0e();
  virtual void v0f();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v1a();
  virtual void v1b();
  virtual void v1c();
  virtual void v1d();
  virtual void v1e();
  virtual void v1f();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void v26();
  virtual void v27();
  virtual void v28();
  virtual void v29();
  virtual void v2a();
  virtual void v2b();
  virtual void v2c();
  virtual void v2d();
  virtual void v2e();
  virtual void v2f();
  virtual void v30();
  char pad[0x28];
};

class bhkCharacterController : public bhkNPCollisionObject {
public:
  virtual float GetKeepDistanceImpl() const;
  virtual void InitPhysicsSystemImpl();
  virtual void GetPositionImpl(hkVector4f &arPos, bool abApplyCenterOffset) const;
  virtual void v34();
  virtual void v35();
  virtual void v36();
  virtual void v37();
  virtual void v38();
  virtual void v39();
  virtual void SetLinearVelocityImpl(const hkVector4f &);
  bool TestFlag(unsigned int aiBit) const { return (iFlags >> aiBit) & 1; }
  void UpdateState();

  char eventSources[0x108];
  hkVector4f ForwardVec;
  hkStepInfo StepInfo;
  hkVector4f OutVelocity, InitialVelocity, VelocityMod, Direction, RotCenter, PushDelta,
      FakeSupportStart, hkUp, hkSupportNorm;
  char bounds[0x80];
  hknpCharacterSurfaceInfo SurfaceInfo;
  hknpCharacterContext Context;
  unsigned iFlags;
  hknpCharacterState::hknpCharacterStateType eWantState;
  float fVelocityTime, fRotMod, fRotModTime, fCalculatePitchTimer, fAcrobatics, fCenter, fWaterHeight,
      fJumpHeight, fFallStartHeight;
  float fFallTime, fGravity, fPitchAngle, fRollAngle, fPitchMult, fScale, fSwimFloatHeight;
  void GetPosition(NiPoint3 &) const;
  void GetLinearVelocity(NiPoint3 &) const;
  void ApplyVelocityMod();
};

class bhkCharacterStateFloating : public bhkCharacterState {
public:
  virtual void Update(bhkCharacterController &arInput);
};
extern hkVector4f DAT_146543e20;
extern float DAT_14386364c, DAT_146577220;

// src: PC_PDB_2019 0x141e14af0
void bhkCharacterStateFloating::Update(bhkCharacterController &arInput) {
  if (!arInput.TestFlag(15) || !arInput.TestFlag(8)) {
    hknpCharacterMovementUtil::hknpMovementUtilInput muInput;
    muInput.m_gain = 1.0f;
    muInput.m_forward = arInput.ForwardVec;
    muInput.m_up = DAT_146543e20;
    muInput.m_surfaceNormal = arInput.TestFlag(8) ? arInput.hkSupportNorm : DAT_146543e20;
    muInput.m_currentVelocity = arInput.OutVelocity;
    muInput.m_desiredVelocity.set(arInput.Direction.getComponent(1).getReal(),
                                  arInput.Direction.getComponent(0).getReal(),
                                  arInput.Direction.getComponent(2).getReal(), 0.0f);
    muInput.m_maxVelocityDelta = 100000.0f;
    muInput.m_surfaceVelocity = arInput.SurfaceInfo.surfaceVelocity;
    hknpCharacterMovementUtil::calculateMovement(muInput, arInput.OutVelocity);
    arInput.ApplyVelocityMod();
    if (arInput.eWantState != hknpCharacterState::HK_CHARACTER_MAX_STATE_ID)
      arInput.UpdateState();
    float waterHeight = DAT_14386364c * arInput.fWaterHeight;
    if (waterHeight > -FLT_MAX) {
      float heightDelta;
      {
        NiPoint3 controllerPosition;
        arInput.GetPosition(controllerPosition);
        heightDelta = waterHeight + arInput.fSwimFloatHeight - controllerPosition.z;
      }
      if (heightDelta > 0.0f) {
        NiPoint3 actorLinearVelocity;
        arInput.GetLinearVelocity(actorLinearVelocity);
        float rise = (actorLinearVelocity.z < 0.0f ? 0.0f : actorLinearVelocity.z) + heightDelta;
        hkVector4f velocity;
        velocity(0) = actorLinearVelocity.x * DAT_146577220;
        velocity(1) = actorLinearVelocity.y * DAT_146577220;
        velocity(2) = rise * DAT_146577220;
        velocity(3) = 0.0f;
        arInput.SetLinearVelocityImpl(velocity);
      }
    }
  } else {
    arInput.iFlags |= 1u << 7;
    arInput.eWantState = hknpCharacterState::HK_CHARACTER_ON_GROUND;
    arInput.fFallTime = 0.0f;
    arInput.UpdateState();
  }
}
}   // namespace f4m_141e14af0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
