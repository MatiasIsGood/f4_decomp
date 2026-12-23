#define NIPOINT3_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "AIProcess.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "BSPathingLocation.h"

class TESIdleForm;
class BGSAction;
class TESObjectREFR;

class ActionInput {
public:
  enum ACTIONPRIORITY { Immediate = 0, Normal = 2 };
  struct Data {
    union {
      float f;
      unsigned u;
    };
    Data(float value) : f(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data);

public:
  virtual ~ActionInput();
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
  BSFixedString AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data)
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data)
      : BGSActionData(priority, source, action, target, data) {}
};

class BGSDefaultObjectManager {
public:
  char formData[32];
  BGSAction *objects[394];
};
extern BGSDefaultObjectManager &FUN_14006b2a0();

class ActorMediator {
public:
  bool DoAction(BGSActionData &);
};
extern ActorMediator *DAT_145aa4710;
extern Actor *DAT_145aa4388;

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}

  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  void Set(T *value) {
    if (m_pObject != value) {
      T *old = m_pObject;
      if (value)
        value->IncRefCount();
      m_pObject = value;
      if (old)
        old->DecRefCount();
    }
  }
};

struct HandleEntry {
  unsigned iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;
// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const ObjectHandle &handle,
                   NiPointer<TESObjectREFR> &out) {
  if (handle.iBits) {
    unsigned index = handle.iBits & 0x1fffff;
    unsigned age = handle.iBits & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[index];
    out.Set(static_cast<TESObjectREFR *>(entry.spPointer.m_pObject));
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (static_cast<unsigned>(out.m_pObject->BSHandleRefObject::GetRefCount()) >>
         11) != index) {
      out.Set(0);
    }
  } else
    out.Set(0);
  return out.m_pObject != 0;
}
// GetOccupiedFurniture returns the handle in caller storage passed after the
// process.
extern ObjectHandle *FUN_140e75370(const AIProcess *, ObjectHandle *);
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  virtual unsigned GetType() const;
  long uiRefCount;
};

extern const float DAT_142c48d68;
class BSPathingGoal {
public:
  float GetZAngle(const NiPoint3 &arLocation, float afOnFailureValue) const;
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float Heading() const { return GetZAngle(Location.Location, DAT_142c48d68); }
};

extern unsigned FUN_140795140();

struct LandAction {
  char actionRecord[0x50];
  BSFixedString animEvent;
};

class PathingRequestFlyLand : public BSPathingRequest {
public:
  char requestState[0x48 - 0x10];
  BSPathingGoal Goal;
  char landingState[0x148 - 0x48 - sizeof(BSPathingGoal)];
  LandAction *pLandAction;
  char approachState[0x164 - 0x150];
  NiPoint3 TargetLocation;
};

template <class T,
          template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    T *p = pObject;
    if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
      delete p;
  }
  T *operator->() const { return pObject; }
  operator T *() const { return pObject; }
  T *pObject;
};

class ActorMover {
public:
  bool GetCurrentRequest(
      BSTSmartPointer<BSPathingRequest> &aspRetPathingRequest) const;
};

enum FLY_STATE { Grounded = 0, Landing = 4 };
// The shared classes expose the fields. These calls pass the object in their
// first argument.
extern bool FUN_140db8230(Actor *, FLY_STATE);
extern ActorMover *FUN_140dadfb0(const Actor *);
extern bool FUN_140db4ff0(const Actor *, Actor *);
extern void FUN_140dc4f30(Actor *, const NiPoint3 &, const NiPoint3 &);
extern void FUN_140e7ac10(AIProcess *, Actor &, TESObjectREFR *);
extern void FUN_14040bd70(TESObjectREFR *, const NiPoint3 &);
extern void FUN_14040c060(TESObjectREFR *, const NiPoint3 &);
extern void FUN_140be97b0();

// The actor arrives first and the Boolean second. Actor has no declaration for
// this method in the shared class.
// src: PC_PDB_2019 0x140dac8e0
void StopFlight(Actor *actor, bool abImmediate) {
  Actor &self = *actor;
  ObjectHandle handle;
  FUN_140db8230(&self, abImmediate ? Grounded : Landing);
  BGSDefaultObjectManager &defaults = FUN_14006b2a0();
  TESActionData actionData(ActionInput::Immediate, &self, defaults.objects[78],
                           0, ActionInput::Data(0.0f));
  BSTSmartPointer<BSPathingRequest> sprequest;
  FUN_140dadfb0(actor)->GetCurrentRequest(sprequest);
  if (sprequest && sprequest->GetType() == FUN_140795140()) {
    PathingRequestFlyLand *landing =
        static_cast<PathingRequestFlyLand *>(sprequest.pObject);
    if (landing->pLandAction)
      actionData.AnimEvent = landing->pLandAction->animEvent;
    PathingRequestFlyLand *current =
        static_cast<PathingRequestFlyLand *>(sprequest.pObject);
    float heading = (current->Goal.Location.uiClientData & 12) == 4
                        ? current->Goal.Heading()
                        : self.data.Angle.z;
    FUN_140dc4f30(actor, landing->TargetLocation, NiPoint3(0, 0, heading));
    AIProcess *process = self.pCurrentProcess;
    if (process) {
      const ObjectHandle *ref = FUN_140e75370(process, &handle);
      NiPointer<TESObjectREFR> spfurniture;
      FUN_14000ac90(*ref, spfurniture);
      TESObjectREFR *furniture = spfurniture.m_pObject;
      if (furniture) {
        FUN_140e7ac10(process, self, furniture);
        if ((landing->Goal.Location.uiClientData & 12) == 4) {
          FUN_14040bd70(actor, NiPoint3(0, 0, landing->Goal.Heading()));
          FUN_14040c060(actor, landing->Goal.Location.Location);
        }
      }
    }
  }
  DAT_145aa4710->DoAction(actionData);
  if (FUN_140db4ff0(actor, DAT_145aa4388))
    FUN_140be97b0();
}
