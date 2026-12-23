// src/f4staging/f4blk_140db0000_e_f4_mhkdisablemathconstructors-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"

// @f4 0x140dbe530
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140dbe530 {
#define NIPOINT3_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
extern void FUN_141b41ca0(BSFixedString *) throw();
extern void FUN_141b41e60(BSFixedString *) throw();
struct ActionEventName : BSFixedString {
  ActionEventName() throw() { FUN_141b41ca0(this); }
  ~ActionEventName() throw() { FUN_141b41e60(this); }
};
class TESIdleForm;
class BGSAction;
class TESObjectREFR;

class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float f;
      unsigned u;
    };
    Data(float value) : f(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class ActionOutput {
public:
  ActionEventName AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput() throw()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() throw() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

class BGSDefaultObjectManager {
public:
  char formData[32];
  BGSAction *objects[394];
};
extern BGSDefaultObjectManager &FUN_14006b2a0() throw();

enum BSEventNotifyControl { kContinue };
template <class T> class BSTEventSource;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class NiAVObject;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceData[0x110 - 0x30];
  static TESObjectREFR *FindReferenceFor3D(NiAVObject *) throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(T *target) : ptr(target) {
    if (ptr)
      ptr->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) : ptr(rhs.ptr) { Attach(rhs.ptr); }
  void Attach(T *object) {
    if (object)
      object->IncRefCount();
    ptr = object;
  }
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
};
class hknpBSWorld;
struct hknpBodyId {
  unsigned value;
};
class bhkNPCollisionObject {
public:
  char collisionData[16];
  NiAVObject *target;
  NiAVObject *GetTarget() const { return target; }
  static bhkNPCollisionObject *Getbhk(const hknpBSWorld *,
                                      const hknpBodyId &) throw();
};
class bhkNonSupportContactEvent {
public:
  hkVector4f m_contactPoint;
  hknpBodyId m_obstacleId;
  const hknpBSWorld *m_pWorld;
};
extern const __m128 DAT_142d3f0b0, DAT_142d3f0c0, DAT_142d3f0e0;
extern float DAT_143792610;
inline float MaskedComponent(const __m128 &mask, __m128 v) {
  __m128 a = _mm_and_ps(mask, v);
  __m128 b = _mm_or_ps(_mm_shuffle_ps(a, a, 0x4e), a);
  __m128 c = _mm_or_ps(_mm_shuffle_ps(b, b, 0xb1), b);
  return _mm_cvtss_f32(c);
}
template <class T> class CombatEventT {};
class CombatNonSupportContactEvent
    : public CombatEventT<CombatNonSupportContactEvent> {
public:
  NiPoint3 ContactPoint;
  NiPointer<TESObjectREFR> spObstacle;
  CombatNonSupportContactEvent(const NiPoint3 &direction,
                               NiPointer<TESObjectREFR> ref)
      : ContactPoint(direction.x, direction.y, direction.z), spObstacle(ref) {}
};
class CombatEventSource {
public:
  template <class T> bool Notify(T &event) throw() {
    return NotifyInternal(event);
  }

protected:
  template <class T> bool NotifyInternal(T &) throw();
};
class CombatController : public CombatEventSource {};
class MagicTarget {
  public:
  virtual ~MagicTarget();
  char magicData[0x18 - 8];
};
class ActorState {
  public:
  virtual ~ActorState();
  char movementState[0x10 - 8];
};
class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent> {
  char actorData[0x328 - 0x160];
  CombatController *pCombatController;

protected:
  virtual BSEventNotifyControl
  ProcessEvent(const bhkNonSupportContactEvent &,
               BSTEventSource<bhkNonSupportContactEvent> *);
};

// src: PC_PDB_2019 0x140dbe530
BSEventNotifyControl
Actor::ProcessEvent(const bhkNonSupportContactEvent &arEventC,
                    BSTEventSource<bhkNonSupportContactEvent> *) {
  if (pCombatController) {
    const __m128 contact = arEventC.m_contactPoint.m_quad;
    NiPoint3 ContactPoint;
    ContactPoint.x = MaskedComponent(DAT_142d3f0b0, contact) * DAT_143792610;
    ContactPoint.y = MaskedComponent(DAT_142d3f0c0, contact) * DAT_143792610;
    ContactPoint.z = MaskedComponent(DAT_142d3f0e0, contact) * DAT_143792610;
    bhkNPCollisionObject *collision =
        bhkNPCollisionObject::Getbhk(arEventC.m_pWorld, arEventC.m_obstacleId);
    NiAVObject *target = collision ? collision->GetTarget() : 0;
    NiPointer<TESObjectREFR> ref(target ? FindReferenceFor3D(target) : 0);
    const CombatNonSupportContactEvent event(ContactPoint, ref);
    pCombatController->Notify(event);
  }
  BGSDefaultObjectManager &defaults = FUN_14006b2a0();
  TESActionData actionData(ActionInput::Normal, this, defaults.objects[137], 0,
                           ActionInput::Data(0));
  actionData.DoIt();
  return kContinue;
}
}   // namespace f4m_140dbe530
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
