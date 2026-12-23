// src/f4staging/f4blk_142530000_b_f5_mbsintrusiverefcounted-nipoint3a-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "NiPoint3A.h"
#include "BSIntrusiveRefCounted.h"
#include "IMovementState.h"
#include <math.h>
#include <new>

// @f4 0x14253b9f0
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_14253b9f0 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

extern NiPoint3 DAT_1438487e0;

class MovementVector {
public:
  __declspec(align(16)) NiPoint3A Angle;
  float fSpeed;
  MovementVector() : Angle(NiPoint3::ZERO), fSpeed(0.0f) {}
  MovementVector(const NiPoint3 &arAngle, float afSpeed) : Angle(arAngle), fSpeed(afSpeed) {}
  MovementVector(const MovementVector &arRhs) { Angle = arRhs.Angle; fSpeed = arRhs.fSpeed; }
  void Set(const NiPoint3 &arAngle, float afSpeed) {
    Angle = arAngle;
    fSpeed = afSpeed;
  }
};

class IMovementParameters : public BSIntrusiveRefCounted {
public:
  virtual ~IMovementParameters();
};
template <class T> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *old = ptr;
    if (old && !old->DecRef())
      delete old;
  }
  void Reset() {
    T *old = ptr;
    if (old) {
      ptr = 0;
      if (!old->DecRef())
        delete old;
    }
  }
};

template <class T> struct WeightedModifier {
  float fWeight;
  T Value;
  WeightedModifier() : fWeight(0.0f) {}
};

struct MovementHandlerUpdateDataSmallDelta {
  char updateData[0x40];
  char updateDataTail[0x40];
  MovementVector Translation;
  NiPoint3 Angle;
  bool bHasPosition;
  float fPositionX, fPositionY;
  bool bPositionFlag;
  bool bHasHeading;
  float fHeadingA, fHeadingB;
  unsigned uiTime;
  float fAcceleration;
  float fDeceleration;
  NiPoint3 MaxRotationSpeed;
  float fAngleAcceleration;
};
struct MovementPlannerUpdateDataSmallDelta {
  unsigned uiTime;
};

struct __declspec(align(16)) MovementPlannerAgentReturnDataSmallDelta {
  WeightedModifier<MovementVector> Translation;
  WeightedModifier<NiPoint3> Angle;
  WeightedModifier<BSTSmartPointer<IMovementParameters> > Parameters;
  MovementHandlerUpdateDataSmallDelta *pUpdateData;
  void *pUpdateDataTail;
  float fPositionX, fPositionY;
  float fHeadingA, fHeadingB;
  bool bHasPosition;
  bool bPositionFlag;
  bool bHasHeading;
  MovementPlannerAgentReturnDataSmallDelta(MovementHandlerUpdateDataSmallDelta &arData) {
    pUpdateData = &arData;
    pUpdateDataTail = arData.updateDataTail;
    fPositionX = 0;
    fPositionY = 0;
    fHeadingA = 0;
    fHeadingB = 0;
    bHasPosition = false;
    bPositionFlag = false;
    bHasHeading = false;
  }
};

namespace MovementUtils {
void ComputeDirectionFromEulerAngles(const NiPoint3 &aAngles, NiPoint3 &arOutDirection);
}
static inline void GetVector(const MovementVector &v, NiPoint3 &direction) {
  if (v.fSpeed > 0.0f) {
    MovementUtils::ComputeDirectionFromEulerAngles(v.Angle, direction);
    direction.x *= v.fSpeed;
    direction.y *= v.fSpeed;
    direction.z *= v.fSpeed;
  } else {
    direction = NiPoint3::ZERO;
  }
}

extern const void *DAT_14302e0d8[];
extern const void *DAT_142c496c8[];
extern const void *DAT_143033958[];
extern const void *DAT_143033998[];
extern const void *DAT_1430339d8[];
extern const void *DAT_1430339b8[];
extern const void *DAT_143033978[];
extern const void *DAT_143033938[];

class BSTAlignedScrapArrayAllocatorBase {
public:
  void *allocator;
  void *data;
  uint32_t capacity;
  void Deallocate();
};
extern void FUN_141b117a0(BSTAlignedScrapArrayAllocatorBase *self);
extern void FUN_141b11990(BSTAlignedScrapArrayAllocatorBase *self);
extern void FUN_141b10d00(BSTArrayBase *self);
extern void FUN_141b10fc0(BSTArrayBase *self);
struct AlignedScrapFunctor {
  const void *const *vtable;
  BSTAlignedScrapArrayAllocatorBase *allocator;
};

template <class T>
class BSTAlignedScrapArray : public BSTAlignedScrapArrayAllocatorBase, public BSTArrayBase {
public:
  __forceinline explicit BSTAlignedScrapArray(unsigned count) {
    FUN_141b117a0(this);
    FUN_141b10d00(this);
    AlignedScrapFunctor functor;
    functor.vtable = DAT_14302e0d8;
    functor.allocator = this;
    InitialReserve(reinterpret_cast<IAllocatorFunctor &>(functor), count, sizeof(T));
  }
  __forceinline ~BSTAlignedScrapArray() {
    if (data) {
      T *element = static_cast<T *>(data);
      const unsigned total = size;
      for (unsigned i = 0; i < total; ++i)
        element[i].~T();
      Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11990(this);
  }
  template <class A> __forceinline void Add(A &arg) {
    AlignedScrapFunctor functor;
    functor.vtable = DAT_14302e0d8;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(functor), capacity, sizeof(T));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff)
      new (&static_cast<T *>(data)[index]) T(arg);
  }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};
typedef BSTAlignedScrapArray<MovementPlannerAgentReturnDataSmallDelta> ReturnDataArray;

template <class T> struct VisitReturnData {
  const void *const *vtable;
  ReturnDataArray *pArray;
  int iCurrent;
  unsigned uiOffset;
  VisitReturnData(const void *const *apVtable, ReturnDataArray &arArray, unsigned auiOffset)
      : vtable(apVtable), pArray(&arArray), iCurrent(-1), uiOffset(auiOffset) {}
};

template <class T> class MovementArbitrationScheme {
public:
  virtual ~MovementArbitrationScheme();
  virtual bool Arbitrate(VisitReturnData<T> &arVisitor, T &arResult);
};

class IMovementPlannerAgent {
public:
  virtual ~IMovementPlannerAgent();
  virtual void vf1();
  virtual void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta &arUpdateData,
                                MovementPlannerAgentReturnDataSmallDelta &arReturnData);
};
class IMovementAgentDataTracker {
public:
  virtual void vf0();
  virtual void Track(IMovementPlannerAgent *apAgent,
                     MovementPlannerAgentReturnDataSmallDelta &arReturnData);
};
class IPathTangentInterface {
public:
  virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
  virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
  virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11();
  virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
  virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
  virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
  virtual void vf24(); virtual void vf25();
  virtual bool GetPathTangent(NiPoint3 &arTangent);
};
struct InterfaceID { char id; };
extern InterfaceID DAT_1465948e0;
class IMovementControllerRegisterInterface {
public:
  virtual void vf0(); virtual void vf1(); virtual void vf2();
  virtual IPathTangentInterface *QueryInterface(const InterfaceID &arID);
};

// The three calls use slots 4, 19 and 22, whose argument types are absent from the interface.
struct MovementStateQueries {
  void (*beforeAngles[4])();
  void (*GetEulerAngles)(const IMovementState *, NiPoint3 &);
  void (*beforeParameters[14])();
  const IMovementParameters *(*GetDefaultParameters)(const IMovementState *);
  void (*beforePath[2])();
  bool (*IsPathFollowing)(const IMovementState *);
};
static inline const MovementStateQueries &Queries(const IMovementState *state) {
  return **reinterpret_cast<const MovementStateQueries *const *>(state);
}
// Slot-independent state operations take the receiver as their first argument.
extern float FUN_1424cbc30(const IMovementState *state, float afSpeed);
extern void FUN_1424cb200(const IMovementState *state, NiPoint3 &arRetVector, bool abHeadingOnly);
extern void FUN_14253ce20(const IMovementState &arState, const IMovementParameters &arParameters,
                          const MovementVector &arDesiredMovementVector, float &arfOutAcceleration,
                          float &arfOutDeceleration, float &arfOutAngleAcceleration);
extern void FUN_14253cf60(const IMovementState &arState, const IMovementParameters &arParameters,
                          const MovementVector &arDesiredMovementVector, NiPoint3 &arOutMaxRotationSpeed);

// The heading call receives X before Y and completes before the speed is cleared.
extern "C" float FUN_142936e22(float y, float x);
static inline void ComputeEulerAngles(const NiPoint3 &arDirection, NiPoint3 &arAngles) {
  arAngles.x = -atan2f(arDirection.z, sqrtf(arDirection.y * arDirection.y + arDirection.x * arDirection.x));
  arAngles.y = 0.0f;
  arAngles.z = FUN_142936e22(arDirection.x, arDirection.y);
}

class MovementArbiter {
public:
  virtual ~MovementArbiter();
  void *unknown08;
  IMovementState *pMovementState;
};
class IMovementPlannerSetArbitration {
public:
  virtual ~IMovementPlannerSetArbitration();
};
class MovementPlannerArbiter : public MovementArbiter, public IMovementPlannerSetArbitration {
  struct StateData {
    unsigned uiFlags;
    bool bInitialized;
  } State;
  unsigned MyID;
  BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator> pAgentsA;
  MovementArbitrationScheme<MovementVector> *spTranslationArbitrationScheme;
  MovementArbitrationScheme<NiPoint3> *spAngleArbitrationScheme;
  MovementArbitrationScheme<BSTSmartPointer<IMovementParameters> > *spParametersArbitrationScheme;
  IMovementControllerRegisterInterface *pRegisterInterface;
  IMovementAgentDataTracker *pDataTracker;

  void ModifyTranslationForObstacles(MovementHandlerUpdateDataSmallDelta &arRetUpdateData,
                                     const MovementVector &arPathVector);
  void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta &arUpdateData,
                        MovementHandlerUpdateDataSmallDelta &arRetUpdateData);
};

// src: PC_PDB_2019 0x14253b9f0
void MovementPlannerArbiter::UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta &arUpdateData,
                                              MovementHandlerUpdateDataSmallDelta &arRetUpdateData) {
  const unsigned count = pAgentsA.size;
  if (count) {
    ReturnDataArray returnData(count);
    for (unsigned i = 0; i < count; ++i) {
      returnData.Add(arRetUpdateData);
      IMovementPlannerAgent *agent = static_cast<IMovementPlannerAgent **>(pAgentsA.data)[i];
      agent->UpdateSmallDelta(arUpdateData, returnData[i]);
      pDataTracker->Track(agent, returnData[i]);
      const WeightedModifier<MovementVector> &translation = returnData[i].Translation;
      if (translation.fWeight != 0.0f) {
        NiPoint3 vec;
        GetVector(translation.Value, vec);
        vec *= returnData[i].Translation.fWeight;
      }
    }
    arRetUpdateData.uiTime = arUpdateData.uiTime;
    if (State.bInitialized) {
      BSTSmartPointer<IMovementParameters> spparameters;
      VisitReturnData<BSTSmartPointer<IMovementParameters> > parametersVisitor(DAT_143033958, returnData, 0x40);
      if (spParametersArbitrationScheme &&
          !spParametersArbitrationScheme->Arbitrate(parametersVisitor, spparameters))
        spparameters.Reset();
      MovementVector pathVector(NiPoint3::ZERO, 0.0f);
      VisitReturnData<MovementVector> translationVisitor(DAT_143033998, returnData, 0);
      bool noTranslation = !spTranslationArbitrationScheme ||
                            !spTranslationArbitrationScheme->Arbitrate(translationVisitor, pathVector);
      VisitReturnData<NiPoint3> angleVisitor(DAT_1430339d8, returnData, 0x30);
      if (!spAngleArbitrationScheme ||
          !spAngleArbitrationScheme->Arbitrate(angleVisitor, arRetUpdateData.Angle))
        Queries(pMovementState).GetEulerAngles(pMovementState, arRetUpdateData.Angle);
      if (noTranslation)
        pathVector.Set(arRetUpdateData.Angle, 0.0f);
      arRetUpdateData.Translation.Set(pathVector.Angle, FUN_1424cbc30(pMovementState, pathVector.fSpeed));
      FUN_14253ce20(*pMovementState,
                    spparameters.ptr ? *spparameters.ptr : *Queries(pMovementState).GetDefaultParameters(pMovementState),
                    arRetUpdateData.Translation, arRetUpdateData.fAcceleration,
                    arRetUpdateData.fDeceleration, arRetUpdateData.fAngleAcceleration);
      FUN_14253cf60(*pMovementState,
                    spparameters.ptr ? *spparameters.ptr : *Queries(pMovementState).GetDefaultParameters(pMovementState),
                    arRetUpdateData.Translation, arRetUpdateData.MaxRotationSpeed);
      if (Queries(pMovementState).IsPathFollowing(pMovementState)) {
        MovementVector normalizedTranslation = arRetUpdateData.Translation;
        if (pRegisterInterface) {
          IPathTangentInterface *path = pRegisterInterface->QueryInterface(DAT_1465948e0);
          NiPoint3A pathTangent;
          if (path && path->GetPathTangent(pathTangent))
            ComputeEulerAngles(pathTangent, normalizedTranslation.Angle);
        }
        ModifyTranslationForObstacles(arRetUpdateData, normalizedTranslation);
      }
      if (arRetUpdateData.Angle == DAT_1438487e0)
        arRetUpdateData.Angle = arRetUpdateData.Translation.Angle;
      for (unsigned i = 0; i < count; ++i) {
        if (returnData[i].bHasPosition) {
          arRetUpdateData.bHasPosition = returnData[i].bHasPosition;
          arRetUpdateData.fPositionX = returnData[i].fPositionX;
          arRetUpdateData.fPositionY = returnData[i].fPositionY;
          arRetUpdateData.bPositionFlag = returnData[i].bPositionFlag;
        }
        if (returnData[i].bHasHeading) {
          arRetUpdateData.bHasHeading = returnData[i].bHasHeading;
          arRetUpdateData.fHeadingA = returnData[i].fHeadingA;
          arRetUpdateData.fHeadingB = returnData[i].fHeadingB;
        }
      }
      angleVisitor.vtable = DAT_1430339b8;
      translationVisitor.vtable = DAT_143033978;
      parametersVisitor.vtable = DAT_143033938;
    } else {
      NiPoint3 vec;
      Queries(pMovementState).GetEulerAngles(pMovementState, vec);
      arRetUpdateData.Translation.Set(vec, 0.0f);
      arRetUpdateData.Angle.x = vec.x;
      arRetUpdateData.Angle.y = vec.y;
      arRetUpdateData.Angle.z = vec.z;
      const auto *accelerationParams = Queries(pMovementState).GetDefaultParameters(pMovementState);
      FUN_14253ce20(*pMovementState, *accelerationParams,
                    arRetUpdateData.Translation, arRetUpdateData.fAcceleration,
                    arRetUpdateData.fDeceleration, arRetUpdateData.fAngleAcceleration);
      const auto *rotationParams = Queries(pMovementState).GetDefaultParameters(pMovementState);
      FUN_14253cf60(*pMovementState, *rotationParams,
                    arRetUpdateData.Translation, arRetUpdateData.MaxRotationSpeed);
      State.bInitialized = true;
    }
  } else {
    arRetUpdateData.uiTime = arUpdateData.uiTime;
    NiPoint3 direction;
    FUN_1424cb200(pMovementState, direction, true);
    NiPoint3 &eulerAngles = arRetUpdateData.Translation.Angle;
    eulerAngles.x = -atan2f(direction.z, sqrtf(direction.y * direction.y + direction.x * direction.x));
    eulerAngles.y = 0.0f;
    const float heading = FUN_142936e22(direction.x, direction.y);
    arRetUpdateData.Translation.fSpeed = 0.0f;
    eulerAngles.z = heading;
    NiPoint3 vec;
    Queries(pMovementState).GetEulerAngles(pMovementState, vec);
    arRetUpdateData.Angle.x = vec.x;
    arRetUpdateData.Angle.y = vec.y;
    arRetUpdateData.Angle.z = vec.z;
  }
}
}   // namespace f4m_14253b9f0
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
