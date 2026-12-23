// src/f4staging/f4blk_142500000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x1425098c0
namespace f4m_1425098c0 {
struct BSPathingLocation;
class IMovementSelectIdle;
class IMovementQueryPathFollowing {
public:
  virtual ~IMovementQueryPathFollowing();
};
struct IMovementState {
  virtual ~IMovementState();
  virtual unsigned DoGetNumericID() const;
  virtual void DoGetPathingLocation(BSPathingLocation &) const;
  virtual void DoGetLocation(NiPoint3 &) const;
  virtual void DoGetEulerAngles(NiPoint3 &) const;
  virtual float DoGetMovementSpeed() const;
  virtual float DoGetAnimationSpeed() const;
  virtual float DoGetCurrentSpeed() const;
  virtual void DoGetRotationSpeed(NiPoint3 &) const;
  virtual void DoGetMovementRotation(NiPoint3 &) const;
  virtual void unresolved_vfunc_10();
  virtual float GetRadius() const throw();
  float DenormalizeSpeed(float) const throw();
  float DenormalizeAcceleration(float) const throw();
};
struct IMovementControllerRegisterInterface {
  virtual ~IMovementControllerRegisterInterface();
  virtual void Register();
  virtual void Unregister();
  virtual void *GetInterface(const BSFixedString &) const throw();
};
struct ObstacleQuery {
  virtual ~ObstacleQuery();
  virtual bool HasObstacle() const throw();
};
extern const BSFixedString DAT_146594690, DAT_146594918, DAT_146594d48;
extern const float DAT_1438a60d8;
extern __declspec(align(16)) const float DAT_142c4a520[4];
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  __m128 Vector() const { return _mm_load_ps(&x); }
};
struct IdleMovementData {
  NiPoint3A Translation, Rotation, StartVelocity, EndVelocity, StartRotSpeed,
      EndRotSpeed, AverageRotSpeed;
  NiPoint3A TranslationUntilAllowRotation, VelocityAtAllowRotation,
      RotSpeedAtAllowRotation;
  float fDuration, fTweenStart, fTweenEnd, fRotationTweenStart,
      fRotationTweenEnd;
  float SyncAnimTimes[4];
  bool bUsesAllowRotation;
  IdleMovementData() throw();
  IdleMovementData &operator=(const IdleMovementData &) throw();
};
extern void FUN_141b41ca0(BSFixedString *) throw();
extern void FUN_141b41e60(BSFixedString *) throw();
extern BSFixedString &FUN_141b41ed0(BSFixedString *,
                                    const BSFixedString &) throw();
struct IdleResultMovementData {
  IdleMovementData MovementData;
  BSFixedString DynamicAnimationFilename;
  unsigned IdleFormID;
  IdleResultMovementData() throw() {
    FUN_141b41ca0(&DynamicAnimationFilename);
    IdleFormID = 0;
  }
  ~IdleResultMovementData() throw() {
    FUN_141b41e60(&DynamicAnimationFilename);
  }
  IdleResultMovementData &operator=(const IdleResultMovementData &idle) {
    MovementData = idle.MovementData;
    FUN_141b41ed0(&DynamicAnimationFilename, idle.DynamicAnimationFilename);
    IdleFormID = idle.IdleFormID;
    return *this;
  }
};
class MovementCorrection {
public:
  int eCorrectionType;
  NiPoint3 Parameters[10];
  float fCorrectionStartTime, fCorrectionEndTime, fCorrectionStartRotateTime,
      fCorrectionEndRotateTime, fTotalTime;
  MovementCorrection() throw();
  ~MovementCorrection() throw();
  const MovementCorrection &operator=(const MovementCorrection &) throw();
};
class PathIdleData {
public:
  long refCount;
  MovementCorrection Correction;
  IdleResultMovementData IdleData;
  float StrafingZAngle;
  bool UsingGoalAngle, StrafingIdle;
  PathIdleData() throw();
};
extern void FUN_14250c270(PathIdleData *) throw();
struct BSPathingSolution {
  float ComputeDistanceBetweenParameters(float, float) const throw();
  float FindMinimumTurnRadius(float, float) throw();
};
template <class T> class BSTSmartPointer {
public:
  T *pPtr;
  T *operator->() const { return pPtr; }
  operator T *() const { return pPtr; }
};
struct IMovementParameters {
  virtual ~IMovementParameters();
  virtual float GetSpeed() const throw();
  virtual void GetAcceleration();
  virtual float GetDeceleration() const throw();
};
struct BSPathingRequest {
  char pathState[0x100];
  BSTSmartPointer<IMovementParameters> spDefaultParameters;
  char optionalStartState[0x30];
  bool bShouldMotionCorrectStartIdle, bRequiresPathStartIdle;
};
namespace MovementSelectIdleUtils {
bool PickPathStartIdle(const IMovementState &, IMovementSelectIdle &,
                       const IMovementQueryPathFollowing &, float, float, float,
                       float, bool, IdleResultMovementData &,
                       MovementCorrection &, bool) throw();
}
class MovementAgent {
public:
  virtual ~MovementAgent();
  void *pMovementController;
  IMovementState *pMovementState;
  const IMovementState &GetMovementState() const { return *pMovementState; }
};
class IMovementPlannerAgent {
public:
  virtual ~IMovementPlannerAgent();
};
class IMovementPathManagerAgent {
public:
  virtual ~IMovementPathManagerAgent();
};
class IMovementSetPathFollowing {
public:
  virtual ~IMovementSetPathFollowing();
};
class IMovementPlayIdleResult {
public:
  virtual ~IMovementPlayIdleResult();
};
class IMovementHandlerAgent {
public:
  virtual ~IMovementHandlerAgent();
};
class IMovementTweenerAgent {
public:
  virtual ~IMovementTweenerAgent();
};
class MovementAgentPathFollowerStandard : public MovementAgent,
                                          public IMovementPlannerAgent,
                                          public IMovementPathManagerAgent,
                                          public IMovementQueryPathFollowing,
                                          public IMovementSetPathFollowing,
                                          public IMovementPlayIdleResult,
                                          public IMovementHandlerAgent,
                                          public IMovementTweenerAgent {
  char followState[0x190 - 0x50];
  float fLastParameter;
  unsigned MyID;
  IMovementControllerRegisterInterface *pRegisterInterface;
  char lockAndState[0x10];
  BSTSmartPointer<BSPathingRequest> spRequest;
  BSTSmartPointer<BSPathingSolution> spPath;
  BSTSmartPointer<PathIdleData> spStoredIdle;
  char debugState[0x1e4 - 0x1c8];
  float fNextActionParameter, fNextActionSpeed;
  bool PickPathStartIdle() throw();
};
static inline float Length(__m128 displacement) {
  __m128 sq = _mm_mul_ps(displacement, displacement);
  __m128 rest = _mm_shuffle_ps(sq, sq, 0x66);
  sq = _mm_add_ss(sq, rest);
  rest = _mm_shuffle_ps(rest, rest, 0x55);
  sq = _mm_add_ss(sq, rest);
  __m128 len = _mm_sqrt_ps(_mm_shuffle_ps(sq, sq, 0));
  return _mm_cvtss_f32(
      _mm_and_ps(_mm_cmpneq_ps(_mm_load_ps(DAT_142c4a520), len), len));
}
// src: PC_PDB_2019 0x1425098c0
bool MovementAgentPathFollowerStandard::PickPathStartIdle() throw() {
  bool result = pRegisterInterface != 0;
  if (result) {
    IMovementSelectIdle *select = static_cast<IMovementSelectIdle *>(
        pRegisterInterface->GetInterface(DAT_146594690));
    IMovementState *state = static_cast<IMovementState *>(
        pRegisterInterface->GetInterface(DAT_146594918));
    ObstacleQuery *obstacles = static_cast<ObstacleQuery *>(
        pRegisterInterface->GetInterface(DAT_146594d48));
    result = select && state;
    if (result) {
      fLastParameter = 0;
      IdleResultMovementData idleData;
      MovementCorrection correction;
      IMovementParameters *parameters = spRequest->spDefaultParameters;
      float distance = fLastParameter < fNextActionParameter
                           ? spPath->ComputeDistanceBetweenParameters(
                                 fLastParameter, fNextActionParameter)
                           : 0.0f;
      float radius = spPath->FindMinimumTurnRadius(
          fLastParameter, Length(idleData.MovementData.Translation.Vector()));
      float actorRadius = GetMovementState().GetRadius();
      bool tightTurn = radius <= DAT_1438a60d8 * actorRadius;
      bool blocked = obstacles && obstacles->HasObstacle();
      float speed = 0;
      if (!tightTurn && !blocked) {
        const IMovementState &motion = GetMovementState();
        speed = motion.DenormalizeSpeed(parameters->GetSpeed());
      }
      const bool required = spRequest->bRequiresPathStartIdle;
      const bool correct = spRequest->bShouldMotionCorrectStartIdle;
      const IMovementState &motion = GetMovementState();
      bool picked = MovementSelectIdleUtils::PickPathStartIdle(
          *state, *select, *this, speed,
          motion.DenormalizeAcceleration(parameters->GetDeceleration()),
          distance, fNextActionSpeed, correct, idleData, correction, required);
      if (picked) {
        void *storage =
            MemoryManager::Instance().Allocate(sizeof(PathIdleData), 0, false);
        PathIdleData *idle = storage ? ::new (storage) PathIdleData : 0;
        PathIdleData *previous = spStoredIdle;
        if (idle != previous) {
          if (idle)
            _InterlockedIncrement(&idle->refCount);
          spStoredIdle.pPtr = idle;
          FUN_14250c270(previous);
        }
        spStoredIdle->IdleData = idleData;
        spStoredIdle->Correction = correction;
      }
      result = picked;
    }
  }
  return result;
}
}   // namespace f4m_1425098c0
