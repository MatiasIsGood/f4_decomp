// src/f4staging/f4blk_140280000_3_f5_mnipoint3a.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "BSReadWriteLock.h"
#include "IMovementState.h"
#include <math.h>
#include <xmmintrin.h>
#include "BSIntrusiveRefCounted.h"

// @f4 0x140283b00
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace f4m_140283b00 {
#define NIPOINT3A_SPECIAL_MEMBERS

// Packed vector fields and locals require sixteen-byte alignment.
typedef __declspec(align(16)) NiPoint3A AlignedPoint;

namespace Movement {
struct MaxSpeeds {
  float Speeds[28];
  MaxSpeeds() {
    for (int i = 0; i < 28; ++i)
      Speeds[i] = 0.0f;
  }
};
}

struct MovementData {
  AlignedPoint MovementRotation;
  AlignedPoint RotationSpeed;
  float fMovementSpeed;
  MovementData(const MovementData &data) {
    MovementRotation = data.MovementRotation;
    RotationSpeed = data.RotationSpeed;
    fMovementSpeed = data.fMovementSpeed;
  }
  MovementData() : MovementRotation(NiPoint3::ZERO), RotationSpeed(NiPoint3::ZERO), fMovementSpeed(0.0f) {}
};
struct PlayerControlsMovementData : MovementData {
  AlignedPoint TargetAngle_WS;
  PlayerControlsMovementData(const PlayerControlsMovementData &data) : MovementData(data) {
    TargetAngle_WS = data.TargetAngle_WS;
  }
  PlayerControlsMovementData() : TargetAngle_WS(NiPoint3::ZERO) {}
};
class MovementVector {
public:
  AlignedPoint EulerAngles;
  float fSpeed;
  MovementVector() : EulerAngles(NiPoint3::ZERO), fSpeed(0.0f) {}
  MovementVector(float afZAngle, float afSpeed) : fSpeed(afSpeed) {
    EulerAngles.x = 0.0f;
    EulerAngles.y = 0.0f;
    EulerAngles.z = afZAngle;
  }
};

struct MovementUpdateContext {
  char state[0xc4];
  float fDeltaTime;
};
struct MovementHandlerAgentUpdateDataSmallDelta {
  const MovementUpdateContext *pContext;
  MovementData *pOutput;
};

class MovementMessage : public BSIntrusiveRefCounted {
public:
  virtual ~MovementMessage();
};
class MovementMessageFreezeDirection : public MovementMessage {
public:
  MovementMessageFreezeDirection(unsigned int aeDirection, float afAngle);
  virtual ~MovementMessageFreezeDirection();
  unsigned int eFreeze;
  float fDirection;
};

// The controller supplies these interfaces. Slot names describe their uses here.
class IMovementPlayerControlsFilter {
public:
  virtual ~IMovementPlayerControlsFilter();
  virtual void FilterInput(const PlayerControlsMovementData &arPrevious, PlayerControlsMovementData &arInput,
                           float afDeltaTime);
  virtual bool AllowLargeDelta();
  virtual bool IsRunning();
  virtual bool LimitRotation();
  virtual bool GetDampening(float &arAcceleration, float &arDeceleration);
  virtual bool DelayStart();
  virtual void FilterOutput(const PlayerControlsMovementData &arPrevious, MovementData &arOutput);
  virtual bool IsAtFullSpeed();
  virtual float GetRotationAccelerationScale();
};
class IMovementPlayerControls {
public:
  virtual ~IMovementPlayerControls();
  virtual void GetInput(unsigned int auiId, PlayerControlsMovementData &arInput);
};
class IMovementMessageInterface {
public:
  virtual ~IMovementMessageInterface();
  virtual void Unk_01();
  virtual void Unk_02();
  virtual void SendMessage(const MovementMessageFreezeDirection &arMessage);
};
class IMovementControllerRegisterInterface {
public:
  virtual ~IMovementControllerRegisterInterface();
  virtual void Unk_01();
  virtual void Unk_02();
  virtual void *Query(const void *apId);
};
extern const char DAT_1458e1b18[];   // player controls filter interface id
extern const char DAT_1458e1b10[];   // player controls interface id
extern const char DAT_1465946a0[];   // message interface id
template <class T> static __forceinline T *GetInterface(IMovementControllerRegisterInterface *apRegister, const void *apId) {
  return apRegister ? static_cast<T *>(apRegister->Query(apId)) : 0;
}

// These calls pass the state as the first argument to slots with unspecified signatures.
struct IMovementStateVirtuals {
  void *destructor;
  unsigned int (*GetId)(const IMovementState *);                        // 0x08
  void *slots2[2];
  void (*GetOrientation)(const IMovementState *, NiPoint3 &);           // 0x20
  float (*GetSpeed)(const IMovementState *);                            // 0x28
  void *slots6[2];
  void (*GetRotationSpeed)(const IMovementState *, NiPoint3 &);         // 0x40
  void (*GetRotation)(const IMovementState *, NiPoint3 &);              // 0x48
  void (*GetMaxSpeeds)(const IMovementState *, Movement::MaxSpeeds &);  // 0x50
  void *slots11[20];
  bool (*IsSprinting)(const IMovementState *);                          // 0xf8
};
static __forceinline const IMovementStateVirtuals *Virtuals(const IMovementState *apState) {
  return *reinterpret_cast<const IMovementStateVirtuals *const *>(apState);
}

// GetMaxRotationSpeed takes an explicit state pointer in the direct call.
extern void FUN_1424cb7b0(const IMovementState *self, const Movement::MaxSpeeds &arMaxSpeeds,
                          NiPoint3 &arMaxRotationSpeed);
namespace MovementUtils {
extern void ComputeDirectionFromEulerAngles(const NiPoint3 &aAngles, NiPoint3 &arOutDirection);
extern float DenormalizeSpeed(float afSpeedC, const Movement::MaxSpeeds &arCurrentMaxSpeedsC, bool abSprintingC);
extern float ComputeCurrentSpeedForDirection(const NiPoint3 &arSpeedVector, const Movement::MaxSpeeds &arCurrentMaxSpeeds);
extern float LimitAngularVelocityComponent(float afRequestedAngularVelocityC, float afFrameDeltaTimeC, float afMaxAccelerationC,
                           float afAngularDistanceC);
extern void DampenMovementVector(const MovementVector &arCurrentVel, const MovementVector &arTargetVel, float afAcceleration,
                          float afDeceleration, float afTimeDelta, MovementVector &arOutVel);
}

extern float DAT_1436dec88, DAT_1436dec30, DAT_1436deca0, DAT_1436ded00, DAT_1436dece8, DAT_1458e1b00;
// Both the walk threshold and the deceleration factor are read from memory at each use.
extern const float DAT_142c4b1ac, DAT_142c4b1b8;

struct BSAutoReadLock {
  BSReadWriteLock *pLock;
  BSAutoReadLock(BSReadWriteLock &arLock) : pLock(&arLock) { pLock->LockForRead(); }
  ~BSAutoReadLock() {
    if (pLock)
      pLock->UnlockRead();
  }
};

extern const float DAT_142c49dd8;
static __forceinline float NormalizeAngle(float afAngle) {
  const float pi = DAT_142c49dd8;
  if (afAngle > pi)
    afAngle = fmodf(afAngle - -3.14159274f, 6.28318548f) - pi;
  else if (afAngle < -3.14159274f)
    afAngle = fmodf(afAngle - -3.14159274f, 6.28318548f) + pi;
  return afAngle;
}

namespace MovementLargeDelta {
struct IdleSelectionData {
  unsigned eFromSpeed, eFromDirection, eToSpeed, eToDirection;
};
}
struct MovementAgent {
  virtual ~MovementAgent();
  unsigned refCount;
  IMovementState *pState;
};
struct IMovementHandlerAgent {
  virtual ~IMovementHandlerAgent();
  virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &arUpdateData);
};
struct MovementHandlerAgent : MovementAgent, IMovementHandlerAgent {};
struct IMovementSetPlayerControls {
  enum PLAYER_CONTROLLED_INPUT { kAll, kRotation, kDirection };
  virtual ~IMovementSetPlayerControls();
};
struct IMovementQueryDesiredDeltas {
  virtual ~IMovementQueryDesiredDeltas();
};
struct IMovementTweenerAgent {
  virtual ~IMovementTweenerAgent();
};

class MovementHandlerAgentPlayerControls : public MovementHandlerAgent,
                                           public IMovementSetPlayerControls,
                                           public IMovementQueryDesiredDeltas,
                                           public IMovementTweenerAgent {
public:
  virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &arUpdateData);

private:
  bool CheckIdleState();
  bool PlayLargeDelta(bool abPlayingIdleC, const PlayerControlsMovementData &arPreviousFrameMovementData,
                      const PlayerControlsMovementData &arInputData, float afInputTargetAngleC, bool abMovementChangeC);

  MovementLargeDelta::IdleSelectionData LastSelectedEnum;   // 0x38
  float LastSelectedIdleToDirection;                        // 0x48
  float CurrentFrameToDirection;                            // 0x4c
  float NewIdleSelectionDelay;                              // 0x50
  float DisableLargeDeltaTimer;                             // 0x54
  IMovementControllerRegisterInterface *pRegisterInterface; // 0x58
  BSReadWriteLock Lock;                                     // 0x60
  PLAYER_CONTROLLED_INPUT eInputType;                       // 0x68
  float DelayRunToWalkTime;                                 // 0x6c
  bool DampenOutput;                                        // 0x70
  float DampenAccelerationMultiplier;                       // 0x74
  float StartMovementDelayTime;                             // 0x78
  float DampenTimeReducedTime;                              // 0x7c
  float LastFrozenTime;                                     // 0x80
  float TimeUntilRun;                                       // 0x84
  float TimeSinceRun;                                       // 0x88
  bool WaitingForAnimation;                                 // 0x8c
  bool LargeDeltaAnimFailed;                                // 0x8d
};

// src: PC_PDB_2019 0x140283b00
void MovementHandlerAgentPlayerControls::UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &arUpdateData) {
  BSAutoReadLock lock(Lock);
  Movement::MaxSpeeds maxSpeeds;
  Virtuals(pState)->GetMaxSpeeds(pState, maxSpeeds);
  AlignedPoint currentMaxRotationSpeed;
  FUN_1424cb7b0(pState, maxSpeeds, currentMaxRotationSpeed);
  PlayerControlsMovementData previousFrameData;
  float angleThreshold = DAT_1436dec30 * DAT_1436dec88;
  float speedThreshold = maxSpeeds.Speeds[9] * DAT_1436deca0;
  Virtuals(pState)->GetRotation(pState, previousFrameData.MovementRotation);
  previousFrameData.fMovementSpeed = Virtuals(pState)->GetSpeed(pState);
  Virtuals(pState)->GetRotationSpeed(pState, previousFrameData.RotationSpeed);
  AlignedPoint lastFrameOrientation_WS;
  Virtuals(pState)->GetOrientation(pState, lastFrameOrientation_WS);
  bool playingIdle = CheckIdleState();
  PlayerControlsMovementData inputData(previousFrameData);
  inputData.fMovementSpeed = 0.0f;
  _mm_store_ps(&inputData.TargetAngle_WS.x, lastFrameOrientation_WS);

  IMovementPlayerControlsFilter *pFilter =
      GetInterface<IMovementPlayerControlsFilter>(pRegisterInterface, DAT_1458e1b18);
  IMovementPlayerControls *pControls = GetInterface<IMovementPlayerControls>(pRegisterInterface, DAT_1458e1b10);
  if (pControls) {
    PlayerControlsMovementData normalizedInput;
    unsigned int id = Virtuals(pState)->GetId(pState);
    pControls->GetInput(id, normalizedInput);
    if (normalizedInput.fMovementSpeed > 0.0f && previousFrameData.fMovementSpeed == 0.0f && !playingIdle &&
        pFilter && pFilter->DelayStart()) {
      if (StartMovementDelayTime > 0.0f) {
        StartMovementDelayTime -= arUpdateData.pContext->fDeltaTime;
        if (normalizedInput.fMovementSpeed < DAT_142c4b1ac) {
          normalizedInput.fMovementSpeed = 0.0f;
          normalizedInput.TargetAngle_WS = lastFrameOrientation_WS;
        } else {
          StartMovementDelayTime = 0.0f;
        }
      }
    } else {
      StartMovementDelayTime = 0.2f;
    }
    inputData.RotationSpeed = _mm_mul_ps(normalizedInput.RotationSpeed, currentMaxRotationSpeed);
    AlignedPoint speedVec;
    MovementUtils::ComputeDirectionFromEulerAngles(normalizedInput.MovementRotation, speedVec);
    float speed = MovementUtils::DenormalizeSpeed(normalizedInput.fMovementSpeed, maxSpeeds, false);
    if (pFilter && pFilter->AllowLargeDelta() && !pFilter->IsRunning()) {
      float walkSpeed = MovementUtils::DenormalizeSpeed(DAT_142c4b1ac, maxSpeeds, false);
      if (normalizedInput.fMovementSpeed == 0.0f && DelayRunToWalkTime > 0.0f)
        DelayRunToWalkTime *= 0.5f;
      if (normalizedInput.fMovementSpeed < DAT_142c4b1ac && previousFrameData.fMovementSpeed > walkSpeed) {
        if (DelayRunToWalkTime > 0.0f) {
          speed = previousFrameData.fMovementSpeed;
          DelayRunToWalkTime -= arUpdateData.pContext->fDeltaTime;
          normalizedInput.TargetAngle_WS = lastFrameOrientation_WS;
        } else {
          DelayRunToWalkTime = 0.0f;
        }
      } else {
        DelayRunToWalkTime = 0.15f;
      }
    }
    speedVec = _mm_mul_ps(speedVec, _mm_set1_ps(speed));
    if (speed > 0.0f && Virtuals(pState)->IsSprinting(pState))
      inputData.fMovementSpeed = maxSpeeds.Speeds[11];
    else
      inputData.fMovementSpeed = MovementUtils::ComputeCurrentSpeedForDirection(speedVec, maxSpeeds);
    if (normalizedInput.fMovementSpeed == 0.0f) {
      inputData.MovementRotation = previousFrameData.MovementRotation;
    } else {
      inputData.MovementRotation = normalizedInput.MovementRotation;
    }
    inputData.TargetAngle_WS = normalizedInput.TargetAngle_WS;
  }
  if (pFilter)
    pFilter->FilterInput(previousFrameData, inputData, arUpdateData.pContext->fDeltaTime);

  const float targetDirection = inputData.TargetAngle_WS.z;
  const float pi = 3.14159274f;
  DampenOutput = true;
  float angleDelta = targetDirection - lastFrameOrientation_WS.z;
  CurrentFrameToDirection = targetDirection;
  if (angleDelta > pi)
    angleDelta = fmodf(angleDelta - -3.14159274f, 6.28318548f) - pi;
  else if (angleDelta < -3.14159274f)
    angleDelta = fmodf(angleDelta - -3.14159274f, 6.28318548f) + pi;
  bool played = false;
  if (pFilter && pFilter->AllowLargeDelta() && eInputType == kAll && !LargeDeltaAnimFailed) {
    bool movementChange = fabsf(angleDelta) > angleThreshold ||
                          (inputData.fMovementSpeed > speedThreshold && previousFrameData.fMovementSpeed < speedThreshold);
    played = PlayLargeDelta(playingIdle, previousFrameData, inputData, angleDelta, movementChange);
    NewIdleSelectionDelay -= arUpdateData.pContext->fDeltaTime;
    DisableLargeDeltaTimer -= arUpdateData.pContext->fDeltaTime;
    if (!played && pFilter->IsRunning()) {
      float turn = fabsf(NormalizeAngle(previousFrameData.MovementRotation.z - inputData.MovementRotation.z));
      IMovementMessageInterface *pMessages;
      if (!playingIdle && !WaitingForAnimation &&
          (pMessages = GetInterface<IMovementMessageInterface>(pRegisterInterface, DAT_1465946a0)) != 0 &&
          LastFrozenTime <= 0.0f && turn > 0.707f) {
        pMessages->SendMessage(MovementMessageFreezeDirection(0, previousFrameData.MovementRotation.z));
        pMessages->SendMessage(MovementMessageFreezeDirection(1, inputData.MovementRotation.z));
        DampenOutput = false;
        DampenTimeReducedTime = 0.05f;
        LastFrozenTime = 0.3f;
      }
    }
  } else {
    LargeDeltaAnimFailed = false;
  }
  LastFrozenTime -= arUpdateData.pContext->fDeltaTime;

  MovementData dampenedOutput(inputData);
  if (pFilter && pFilter->LimitRotation()) {
    if (fabsf(inputData.RotationSpeed.z) > DAT_1458e1b00) {
      float lastAngle = lastFrameOrientation_WS.z;
      float rotationAcceleration = DAT_1436ded00;
      float angularDistance = lastAngle + angleDelta - lastAngle;
      dampenedOutput.RotationSpeed.z =
          MovementUtils::LimitAngularVelocityComponent(inputData.RotationSpeed.z, arUpdateData.pContext->fDeltaTime,
                        pFilter->GetRotationAccelerationScale() * currentMaxRotationSpeed.z * rotationAcceleration,
                        angularDistance);
    } else {
      dampenedOutput.RotationSpeed.z = 0.0f;
    }
  } else {
    dampenedOutput.RotationSpeed.z = inputData.RotationSpeed.z;
  }

  float acceleration = 0.0f;
  float deceleration = 0.0f;
  if (DampenOutput && pFilter && pFilter->GetDampening(acceleration, deceleration) && acceleration > 0.0f &&
      deceleration > 0.0f && DampenAccelerationMultiplier > 0.0f && !WaitingForAnimation && !played) {
    MovementVector currentVector(previousFrameData.MovementRotation.z, previousFrameData.fMovementSpeed);
    MovementVector desiredVector(dampenedOutput.MovementRotation.z, dampenedOutput.fMovementSpeed);
    acceleration *= DampenAccelerationMultiplier;
    deceleration *= DampenAccelerationMultiplier;
    if (DampenTimeReducedTime > 0.0f) {
      const float reduced = DampenTimeReducedTime - arUpdateData.pContext->fDeltaTime;
      deceleration *= DAT_142c4b1b8;
      DampenTimeReducedTime = reduced;
    }
    if (pFilter->IsAtFullSpeed() && dampenedOutput.fMovementSpeed >= maxSpeeds.Speeds[9] &&
        previousFrameData.fMovementSpeed >= maxSpeeds.Speeds[9])
      acceleration *= DAT_1436dece8;
    MovementVector outVec;
    MovementUtils::DampenMovementVector(currentVector, desiredVector, acceleration, deceleration, arUpdateData.pContext->fDeltaTime, outVec);
    dampenedOutput.MovementRotation = outVec.EulerAngles;
    dampenedOutput.fMovementSpeed = outVec.fSpeed;
  }
  if (pFilter)
    pFilter->FilterOutput(previousFrameData, dampenedOutput);

  if (!WaitingForAnimation && !played) {
    arUpdateData.pOutput->MovementRotation = NiPoint3::ZERO;
    arUpdateData.pOutput->RotationSpeed = NiPoint3::ZERO;
    arUpdateData.pOutput->fMovementSpeed = 0.0f;
    switch (eInputType) {
    case kAll:
      arUpdateData.pOutput->fMovementSpeed = dampenedOutput.fMovementSpeed >= DAT_142c4b1b8 ? dampenedOutput.fMovementSpeed : 0.0f;
      // Full input also updates both rotation components.
    case kRotation:
      arUpdateData.pOutput->MovementRotation.z = dampenedOutput.MovementRotation.z;
      arUpdateData.pOutput->RotationSpeed.z = dampenedOutput.RotationSpeed.z;
      // Rotation includes direction.
    case kDirection:
      MovementData &output = *arUpdateData.pOutput;
      output.MovementRotation.x = dampenedOutput.MovementRotation.x;
      output.RotationSpeed.x = dampenedOutput.RotationSpeed.x;
      break;
    }
  } else {
    _mm_store_ps(&arUpdateData.pOutput->MovementRotation.x, previousFrameData.MovementRotation);
    _mm_store_ps(&arUpdateData.pOutput->RotationSpeed.x, previousFrameData.RotationSpeed);
    arUpdateData.pOutput->fMovementSpeed = previousFrameData.fMovementSpeed;
  }
}
}   // namespace f4m_140283b00
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
