#include "hkPlanarPrelude.h"
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "Actor.h"
#include "AIProcess.h"
#include "NiTransform.h"
#include <intrin.h>
#include <math.h>
#include <xmmintrin.h>

class VATS;

extern const __m128 DAT_142c4a520;  // Positive infinity in each lane

static __forceinline __m128 SqrLengthV(__m128 direction) {
  __m128 squares = _mm_mul_ps(direction, direction);
  __m128 yz = _mm_shuffle_ps(squares, squares, 0x99);
  squares = _mm_add_ss(squares, yz);
  yz = _mm_shuffle_ps(yz, yz, 0x55);
  squares = _mm_add_ss(squares, yz);
  squares = _mm_shuffle_ps(squares, squares, 0);
  return squares;
}

static __forceinline void Scale(NiPoint3A &point, float factor) {
  _mm_store_ps(&point.x, _mm_mul_ps(_mm_load_ps(&point.x), _mm_set1_ps(factor)));
}
static __forceinline NiPoint3A Scaled(const NiPoint3A &point, float factor) {
  return _mm_mul_ps(_mm_load_ps(&point.x), _mm_set1_ps(factor));
}

class NiQuaternion {
public:
  NiQuaternion(const hkQuaternionf &q) {
    m_fX = q.m_vec.m_quad.m128_f32[0];
    m_fY = q.m_vec.m_quad.m128_f32[1];
    m_fZ = q.m_vec.m_quad.m128_f32[2];
    m_fW = q.m_vec.m_quad.m128_f32[3];
  }
  float m_fW, m_fX, m_fY, m_fZ;
};
class BSTransformDeltaEvent {
public:
  const NiTransform nimTransformC;
  const hkQsTransformf StartTransformC;
  const hkQsTransformf EndTransformC;
};

struct __declspec(align(16)) MovementData {
  MovementData() : fMovementSpeed(0.0f) {
    static_cast<NiPoint3 &>(MovementRotation) = NiPoint3::ZERO;
    static_cast<NiPoint3 &>(RotationSpeed) = NiPoint3::ZERO;
  }
  __declspec(align(16)) NiPoint3A MovementRotation;
  __declspec(align(16)) NiPoint3A RotationSpeed;
  float fMovementSpeed;
};
struct MovementTweenerOutputData {
  MovementTweenerOutputData() : Velocity(NiPoint3::ZERO), RotationSpeed(NiPoint3::ZERO) {}
  NiPoint3 Velocity;
  NiPoint3 RotationSpeed;
};
struct __declspec(align(16)) ActorMovementData {
  MovementData HandlerData;
  MovementTweenerOutputData TweenerData;
};

class bhkCharacterController {
public:
  unsigned char pad_0000[0x300];
  unsigned int iFlags;
  bool Flag(unsigned int bit) const { return (iFlags >> bit) & 1; }
  unsigned char pad_0304[0x334 - 0x304];
  float fPitchAngle;
  float fRollAngle;
};
enum PROCESS_TYPE { PROCESS_TYPE_HIGH = 0 };
class BSAnimationGraphManager {
public:
  virtual ~BSAnimationGraphManager();
  volatile long uiRefCount;
};
class AnimationGraphManagerPtr {
public:
  AnimationGraphManagerPtr() : pPtr(0) {}
  ~AnimationGraphManagerPtr() {
    BSAnimationGraphManager *object = pPtr;
    if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
      delete object;
  }
  BSAnimationGraphManager *pPtr;
};
namespace RagdollSystemUtils {
struct HasRagdollFunctor {
  HasRagdollFunctor() : bHasRagdoll(false) {}
  bool bHasRagdoll;
};
}
extern void FUN_1401e4420(BSAnimationGraphManager *self, RagdollSystemUtils::HasRagdollFunctor &arFunctor);

// Slots 4 and 17 supply the graph manager and the Boolean variable reader.
class GraphAccess {
public:
  virtual ~GraphAccess();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual bool GetAnimationGraphManagerImpl(AnimationGraphManagerPtr &arspOut) const;
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, bool &arOut) const;
  template <class Functor> void ForEachAnimationGraph(Functor &arFunctor) const {
    AnimationGraphManagerPtr spmanager;
    if (GetAnimationGraphManagerImpl(spmanager))
      FUN_1401e4420(spmanager.pPtr, arFunctor);
  }
  bool GetGraphVariableBool(unsigned int aGraphVarId) const {
    bool bvalue = false;
    GetGraphVariableImpl(aGraphVarId, bvalue);
    return bvalue;
  }
};

class IMovementMotionDrivenControl : public IMovementInterface {
public:
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual bool IsNonMotionDriven() const;
  virtual bool IsAllowingRotation() const;
};
class MovementControllerNPC {
public:
  virtual ~MovementControllerNPC();
  virtual void Slot1();
  virtual void Slot2();
  virtual IMovementMotionDrivenControl *GetInterfaceByName(const BSFixedString &arName);
};

enum BSEventNotifyControl { kContinue };
extern float FUN_140fe3da0(VATS const *self, class TESObjectREFR const *apUpdatingRef);
extern bhkCharacterController *FUN_140e72d50(AIProcess *self);
extern void FUN_1401a27b0(NiQuaternion const *self, NiMatrix3 &rot);
extern void FUN_140e483f0(AIProcess *self, NiPoint3 const &arAnimDelta, float afTimeDelta);
extern void FUN_140e48510(AIProcess *self, NiPoint3 const &arAnimAngleMod);
extern void FUN_140e48450(AIProcess *self, float afAnimationHeadingMod);
extern void FUN_140e48490(AIProcess *self, float afAnimationPitchMod);
extern void FUN_140e484d0(AIProcess *self, float afAnimationRollMod);
extern float FUN_1403f8540(TESObjectREFR const *self);
extern void FUN_141d985e0(bhkCharacterController *self, NiPoint3 const &arPos);
extern void FUN_14040bf90(TESObjectREFR *self, float afz);
extern void FUN_14040c060(TESObjectREFR *self, NiPoint3 const &arPoint);
extern void FUN_14081a1c0(bhkCharacterController const *self, NiPoint3 &arPos);
extern bool FUN_140e49310(AIProcess const *self, ActorMovementData &arOutOutputData);
extern void FUN_1424e9b50(NiPoint3 const &aAngles, NiPoint3 &arOutDirection);
extern void FUN_140e739d0(AIProcess *self, float afSpeedC);

// Movement callbacks occupy slots 173 and 293 of the primary table.
struct ActorMethods {
  void *beforeMoveDelta[173];
  void (*ApplyMovementDelta)(Actor *, float, const NiPoint3A &, const NiPoint3 &);
  void *beforeModifyDelta[293 - 174];
  void (*ModifyMovementDelta)(Actor *, float, NiPoint3A &, NiPoint3 &);
};

static inline bhkCharacterController *GetCharController(const Actor &actor) {
  return actor.pCurrentProcess ? FUN_140e72d50(actor.pCurrentProcess) : 0;
}
static inline int GetProcessLevel(const Actor &actor) {
  return actor.pCurrentProcess ? actor.pCurrentProcess->ucProcessLevel : -1;
}
static inline void ActorLocation(const Actor &actor, NiPoint3 &arOut) {
  arOut.x = actor.data.Location.x;
  arOut.y = actor.data.Location.y;
  arOut.z = actor.data.Location.z;
}
static inline ActorMethods *Methods(Actor &actor) {
  return *reinterpret_cast<ActorMethods **>(&actor);
}

extern bool FUN_140d7d8a0(Actor const *self);
extern bool FUN_140d8a160(Actor const *self);
extern NiPoint3 &FUN_140d70650(Actor const *self, NiPoint3 &arRotation);
extern void FUN_140dc25b0(Actor *self, float &arfSpeedToAdjust);
extern void FUN_140dc6c20(Actor const &arActor, float afTimeDelta, NiPoint3 const &arMoveDelta,
                          NiPoint3 const &arAngleDelta);

extern VATS *DAT_1458e2a30;
extern float DAT_145b5b6d0;
extern BSFixedString DAT_1465946b8;
extern Actor *DAT_1459d6fd0;
extern float DAT_1438457d0;
extern float DAT_1437925fc;

// The transform event enters through the sink at 0x140. Its virtual callback
// is missing from the shared sink, so declare the dispatch prefix separately.
class TransformSink : public BSTEventSink<BSTransformDeltaEvent> {
public:
  virtual BSEventNotifyControl ProcessEvent(const BSTransformDeltaEvent &, BSTEventSource<BSTransformDeltaEvent> *) = 0;
};
// Preserve the reference base order through the graph holder. Slot 4
// has no signature in the shared declaration.
class ReferenceDispatch : public TESForm, public BSHandleRefObject,
                          public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                          public BSTEventSink<BSAnimationGraphEvent>,
                          public BSTEventSink<BGSInventoryListEvent::Event>, public GraphAccess {
  unsigned char pad_0050[sizeof(TESObjectREFR) - 0x50];
};
class ActorTransformSink : public ReferenceDispatch, public MagicTarget, public ActorState,
                           public BSTEventSink<BSMovementDataChangedEvent>, public TransformSink {
  Actor *AsActor() { return reinterpret_cast<Actor *>(this); }
protected:
  virtual BSEventNotifyControl ProcessEvent(const BSTransformDeltaEvent &arEventC,
                                            BSTEventSource<BSTransformDeltaEvent> *source);
};

// Actor::ProcessEvent overrides the secondary sink. The incoming receiver
// points to that base, so the override must use the same base order.
// src: PC_PDB_2019 0x140dbd750
BSEventNotifyControl ActorTransformSink::ProcessEvent(const BSTransformDeltaEvent &arEventC,
                                                      BSTEventSource<BSTransformDeltaEvent> *__formal) {
  NiPoint3 niprotation;
  arEventC.nimTransformC.m_Rotate.ToEulerAnglesZXY(niprotation.z, niprotation.x, niprotation.y);
  __declspec(align(16)) NiPoint3A delta(NiPoint3::ZERO);
  const float fsecondsDelta = DAT_145b5b6d0;
  const float ftimeDelta = FUN_140fe3da0(DAT_1458e2a30, AsActor()) * fsecondsDelta;
  if (fabsf(arEventC.nimTransformC.m_Translate.x) > 1000.0f || fabsf(arEventC.nimTransformC.m_Translate.y) > 1000.0f ||
      fabsf(arEventC.nimTransformC.m_Translate.z) > 1000.0f)
    delta = NiPoint3::UNIT_Z;
  bhkCharacterController *pcontroller = GetCharController(*AsActor());
  if (GetProcessLevel(*AsActor()) == PROCESS_TYPE_HIGH) {
    float fpitch = 0.0f;
    float froll = 0.0f;
    const unsigned int flyState = nFlyState;
    if (flyState != 0 && flyState != 5) {
      NiQuaternion startQuat(arEventC.StartTransformC.m_rotation);
      NiQuaternion endQuat(arEventC.EndTransformC.m_rotation);
      NiMatrix3 startRot;
      FUN_1401a27b0(&startQuat, startRot);
      NiMatrix3 endRot;
      FUN_1401a27b0(&endQuat, endRot);
      NiPoint3 startAngles;
      startRot.ToEulerAnglesZXY(startAngles.z, startAngles.x, startAngles.y);
      NiPoint3 endAngles;
      endRot.ToEulerAnglesZXY(endAngles.z, endAngles.x, endAngles.y);
      niprotation.z = endAngles.z - startAngles.z;
      niprotation.y = endAngles.y - startAngles.y;
      niprotation.x = endAngles.x - startAngles.x;
      fpitch = niprotation.x;
      froll = niprotation.y;
    }
    delta = arEventC.nimTransformC.m_Translate;
    FUN_140e483f0(AsActor()->pCurrentProcess, delta, ftimeDelta);
    if (pcontroller && pcontroller->Flag(17)) {
      FUN_140e48510(AsActor()->pCurrentProcess, niprotation);
      pcontroller->iFlags |= 0x40;
    } else {
      FUN_140e48450(AsActor()->pCurrentProcess, niprotation.z);
      FUN_140e48490(AsActor()->pCurrentProcess, fpitch);
      FUN_140e484d0(AsActor()->pCurrentProcess, froll);
    }
  }
  IMovementMotionDrivenControl *pmotionControl = AsActor()->spMovementController.pPtr->GetInterfaceByName(DAT_1465946b8);
  const bool bgraphDrivenRotation = FUN_140d7d8a0(AsActor());
  AnimationGraphManagerPtr spanimGraphMgr;
  RagdollSystemUtils::HasRagdollFunctor hasRagdollFunc;
  ForEachAnimationGraph(hasRagdollFunc);
  bool bsupportedDeathAnim = false;
  if (FUN_140d8a160(AsActor()) && hasRagdollFunc.bHasRagdoll && GetAnimationGraphManagerImpl(spanimGraphMgr) &&
      !(GetGraphVariableImpl(0x21, bsupportedDeathAnim) && bsupportedDeathAnim)) {
    NiTransform curTransf;
    curTransf.m_fScale = 1.0f;
    NiPoint3 actorRotation;
    FUN_140d70650(AsActor(), actorRotation);
    curTransf.m_Rotate.FromEulerAnglesZXY(actorRotation.z, actorRotation.x, actorRotation.y);
    ActorLocation(*AsActor(), curTransf.m_Translate);
    curTransf.m_fScale = FUN_1403f8540(AsActor());
    NiTransform newTransf = curTransf * arEventC.nimTransformC;
    NiPoint3 newRotEuler;
    newTransf.m_Rotate.ToEulerAnglesZXY(newRotEuler.z, newRotEuler.x, newRotEuler.y);
    if (pcontroller) {
      FUN_141d985e0(pcontroller, newTransf.m_Translate);
      pcontroller->fPitchAngle = newRotEuler.x;
      pcontroller->fRollAngle = newRotEuler.y;
    }
    FUN_14040bf90(AsActor(), newRotEuler.z);
    FUN_14040c060(AsActor(), newTransf.m_Translate);
  } else if (bgraphDrivenRotation && pmotionControl) {
    if (nKnockState == 6 && pcontroller) {
      NiPoint3 pos;
      FUN_14081a1c0(pcontroller, pos);
      FUN_14040c060(AsActor(), pos);
    }
    // Each normalization updates delta and returns its previous length.
    // Keep the masks local. The last pass can consume the zero vector.
    {
      __m128 direction = _mm_load_ps(&delta.x);
      __m128 squares = SqrLengthV(direction);
      __m128 length = _mm_sqrt_ps(squares);
      __m128 mask = _mm_cmpneq_ps(_mm_setzero_ps(), length);
      squares = _mm_cmpneq_ps(DAT_142c4a520, length);
      __m128 unit = _mm_div_ps(direction, length);
      unit = _mm_and_ps(unit, mask);
      length = _mm_and_ps(length, squares);
      unit = _mm_and_ps(unit, squares);
      _mm_store_ps(&delta.x, unit);
      Scale(delta, _mm_cvtss_f32(length) * FUN_1403f8540(AsActor()));
    }
    ActorMovementData moveData;
    if (AsActor()->pCurrentProcess)
      FUN_140e49310(AsActor()->pCurrentProcess, moveData);
    const bool ballowRotation = pmotionControl->IsAllowingRotation();
    NiPoint3 handlerDelta;
    FUN_1424e9b50(moveData.HandlerData.MovementRotation, handlerDelta);
    handlerDelta *= moveData.HandlerData.fMovementSpeed * ftimeDelta;
    __declspec(align(16)) NiPoint3A rotationDelta = Scaled(moveData.HandlerData.RotationSpeed, ftimeDelta);
    const bool bnonMotionDriven = pmotionControl->IsNonMotionDriven();
    bool bgraphVariable = false;
    GetGraphVariableImpl(6, bgraphVariable);
    if (!bnonMotionDriven && !bgraphVariable) {
      niprotation.x = rotationDelta.x;
      niprotation.y = rotationDelta.y;
      niprotation.z = rotationDelta.z;
    } else if (ballowRotation) {
      niprotation += rotationDelta;
    } else if (AsActor() == DAT_1459d6fd0) {
      niprotation.x += rotationDelta.x;
    }
    float fspeed;
    if (ftimeDelta > 0.0f) {
      __m128 direction = _mm_load_ps(&delta.x);
      __m128 squares = SqrLengthV(direction);
      __m128 length = _mm_sqrt_ps(squares);
      __m128 mask = _mm_cmpneq_ps(_mm_setzero_ps(), length);
      squares = _mm_cmpneq_ps(DAT_142c4a520, length);
      __m128 unit = _mm_div_ps(direction, length);
      unit = _mm_and_ps(unit, mask);
      length = _mm_and_ps(length, squares);
      unit = _mm_and_ps(unit, squares);
      _mm_store_ps(&delta.x, unit);
      fspeed = _mm_cvtss_f32(length) / ftimeDelta;
    } else {
      fspeed = 0.0f;
    }
    FUN_140dc25b0(AsActor(), fspeed);
    bool bupdatedAnimationDriven = false;
    Scale(delta, fspeed * ftimeDelta);
    if ((GetGraphVariableImpl(1, bupdatedAnimationDriven) && bupdatedAnimationDriven) ||
        (GetGraphVariableImpl(0, bupdatedAnimationDriven) && bupdatedAnimationDriven) ||
        (GetGraphVariableImpl(7, bupdatedAnimationDriven) && bupdatedAnimationDriven) || GetGraphVariableBool(8))
      FUN_140dc6c20(*AsActor(), ftimeDelta, delta, niprotation);
    Methods(*AsActor())->ModifyMovementDelta(AsActor(), ftimeDelta, delta, niprotation);
    static_cast<NiPoint3 &>(delta) += moveData.TweenerData.Velocity * ftimeDelta;
    niprotation += moveData.TweenerData.RotationSpeed * ftimeDelta;
    if (_mm_cvtss_f32(SqrLengthV(delta)) < DAT_1437925fc * DAT_1438457d0)
      delta = NiPoint3::ZERO;
    Methods(*AsActor())->ApplyMovementDelta(AsActor(), ftimeDelta, delta, niprotation);
    if (AsActor()->pCurrentProcess) {
      float fanimationSpeed;
      if (ftimeDelta > 0.0f) {
        __m128 direction = _mm_load_ps(&delta.x);
        __m128 squares = SqrLengthV(direction);
        __m128 length = _mm_sqrt_ps(squares);
        __m128 mask = _mm_cmpneq_ps(_mm_setzero_ps(), length);
        squares = _mm_cmpneq_ps(DAT_142c4a520, length);
        __m128 unit = _mm_div_ps(direction, length);
        unit = _mm_and_ps(unit, mask);
        length = _mm_and_ps(length, squares);
        unit = _mm_and_ps(unit, squares);
        _mm_store_ps(&delta.x, unit);
        fanimationSpeed = _mm_cvtss_f32(length) / ftimeDelta;
      } else {
        fanimationSpeed = 0.0f;
      }
      FUN_140e739d0(AsActor()->pCurrentProcess, fanimationSpeed);
    }
  }
  return kContinue;
}
