// src/f4staging/f4blk_140e00000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include "TESForm.h"
#include "TESObjectREFR.h"

// @f4 0x140e04190
namespace f4m_140e04190 {
class BSFixedString {
public:
  const char *data;
  BSFixedString() throw();
  ~BSFixedString() throw();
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
    Data(unsigned value) : u(value) {}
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
  BSFixedString AnimEvent, TargetAnimEvent;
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
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

class BGSDefaultObjectManager {
public:
  char formData[32];
  BGSAction *objects[394];
};
extern BGSDefaultObjectManager &FUN_14006b2a0() throw();

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
};

class MovementTweenerInterface {
public:
  virtual void Method0();
  virtual void Method1();
  virtual void Method2();
  virtual void Method3();
  virtual bool IsTweenerActive() throw();
};
class MovementControllerNPC {
public:
  char controllerData[0x128];
  MovementTweenerInterface tweener;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> class BSTSmartPointer {
public:
  T *operator->() const { return pObject; }
  T *pObject;
};

enum ACTOR_STANCE { ACTOR_STANCE_NONE = 0 };

class ActorState {
public:
  virtual ~ActorState();
  unsigned moveMode : 14;
  unsigned flyState : 3;
  unsigned lifeState : 4;
  unsigned knockState : 4;
  unsigned meleeAttackState : 3;
  unsigned talkingToPlayer : 1;
  unsigned forceRun : 1;
  unsigned forceSneak : 1;
  unsigned headTracking : 1;
  unsigned reanimating : 1;
  unsigned weaponState : 3;
  unsigned wantBlocking : 1;
  unsigned flightBlocked : 1;
  unsigned recoil : 2;
  unsigned allowFlying : 1;
  unsigned staggered : 1;
  unsigned inWrongProcessLevel : 1;
  unsigned stance : 3;
  unsigned gunState : 4;
  unsigned interactingState : 2;
  ACTOR_STANCE GetStance() const { return static_cast<ACTOR_STANCE>(stance); }
};

class TESObjectREFR {
public:
  virtual ~TESObjectREFR();
  char refData[0x110 - 8];
};
class MagicTarget {
public:
  virtual ~MagicTarget();
  char data[0x10];
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
  bool EnterCover(ACTOR_STANCE aeCoverStance, bool abDirection, const NiPoint3 &arCoverLocation, float afCoverDirection);
  bool IsMirrored() const throw();
  bool SetupTweenerForNextIdleTargetLocAndOrient(const TESIdleForm &arIdle, const NiPoint3 &arTargetLocation, const NiPoint3 &arTargetOrient) throw();
  const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> &QMovementControllerNPC() const throw();
  void InitTweeningCorrection() throw();
  void ClearTweenerData() throw();
  void SetStance(ACTOR_STANCE aeStance) throw();
};

// src: PC_PDB_2019 0x140e04190
bool Actor::EnterCover(ACTOR_STANCE aeCoverStance, bool abDirection, const NiPoint3 &arCoverLocation, float afCoverDirection) {
  bool bresult = true;
  if (GetStance() != aeCoverStance || abDirection != IsMirrored()) {
    TESActionData actionData(ActionInput::Normal, this, FUN_14006b2a0().objects[119], 0,
                             ActionInput::Data(static_cast<unsigned>(aeCoverStance | (abDirection << 8))));
    actionData.uiFlags = 1;
    bresult = false;
    if (actionData.DoIt()) {
      if (afCoverDirection > -FLT_MAX) {
        SetupTweenerForNextIdleTargetLocAndOrient(*actionData.pAnimObjIdle, arCoverLocation, NiPoint3(0.0f, 0.0f, afCoverDirection));
        bresult = actionData.DoIt();
        if (bresult && !QMovementControllerNPC()->tweener.IsTweenerActive())
          InitTweeningCorrection();
        else if (!bresult)
          ClearTweenerData();
      } else {
        bresult = actionData.DoIt();
      }
      if (bresult)
        SetStance(aeCoverStance);
    }
  }
  return bresult;
}
}   // namespace f4m_140e04190

// @f4 0x140e04340
namespace f4m_140e04340 {
class TESObjectREFR {};
class BGSAction : public TESForm {};
class TESIdleForm;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> class BSTSmartPointer { T* object; };
namespace BSStringPool { struct Entry; }

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    BSStringPool::Entry* entry;
};

class ActionInput {
public:
    enum ACTIONPRIORITY { kTry = 2 };
    struct Data {
        Data() : weight(0.0f) {}
        union {
            float weight;
            uint32_t equipIndex;
        };
    };
    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR*, BGSAction*, TESObjectREFR*, Data);

private:
    BSTSmartPointer<TESObjectREFR, BSTSmartPointerIntrusiveRefCount> ref;
    BSTSmartPointer<TESObjectREFR, BSTSmartPointerIntrusiveRefCount> targetRef;
    BGSAction* action;
    ACTIONPRIORITY priority;
    Data data;
};

class ActionOutput {
public:
    ActionOutput() : sequenceType(kNoSequence), idleSequence(nullptr), selectedIdle(nullptr), sequenceIndex(0) {}

private:
    enum SequenceType { kNoSequence };
    BSFixedString animEvent;
    BSFixedString targetAnimEvent;
    SequenceType sequenceType;
    TESIdleForm* idleSequence;
    TESIdleForm* selectedIdle;
    uint32_t sequenceIndex;
};

class BGSActionData : public ActionInput, public ActionOutput {
public:
    ~BGSActionData() override {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();

protected:
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR* actor, BGSAction* action, TESObjectREFR* target, Data data)
        : ActionInput(priority, actor, action, target, data), flags(0) {}

private:
    uint32_t flags;
};

class __declspec(align(16)) TESActionData : public BGSActionData {
public:
    TESActionData(ACTIONPRIORITY priority, TESObjectREFR* actor, BGSAction* action, TESObjectREFR* target = nullptr,
        Data data = Data()) : BGSActionData(priority, actor, action, target, data) {}
    BGSActionData* CreateCopy() const override;
    bool DoIt() override;
};

static_assert(sizeof(TESActionData) == 0x60, "TESActionData layout");

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

enum DEFAULT_OBJECT { kActionGunDown = 0x6f, kActionExitCover = 0x78 };

class BGSDefaultObjectManager : public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
    char formFields[0x20];
    TESForm* objects[0x18a];
};

enum ACTOR_STANCE { kStanding = 0, kFirstCoverStance = 2, kLastCoverStance = 5 };
enum GUN_STATE { kGunRaised = 6, kGunRaisedAlternate = 8 };

class Actor : public TESObjectREFR {
public:
    bool ExitCover();
    void SetStance(ACTOR_STANCE);

private:
    char precedingState[0x134];
    uint32_t : 11;
    uint32_t stance : 3;
    uint32_t gunState : 4;
};

// src: PC_PDB_2019 0x140e04340
bool Actor::ExitCover()
{
    if (stance < kFirstCoverStance || stance > kLastCoverStance)
        return true;

    if (gunState == kGunRaised || gunState == kGunRaisedAlternate) {
        TESActionData gunDown(ActionInput::kTry, this,
            static_cast<BGSAction*>(BGSDefaultObjectManager::QInstance().objects[kActionGunDown]));
        gunDown.DoIt();
    }

    TESActionData exitCover(ActionInput::kTry, this,
        static_cast<BGSAction*>(BGSDefaultObjectManager::QInstance().objects[kActionExitCover]));
    const bool result = exitCover.DoIt();
    SetStance(kStanding);
    return result;
}
}   // namespace f4m_140e04340

// @f4 0x140e04fb0
namespace f4m_140e04fb0 {
class BGSAction;
class BSFixedString {public:const char* data;BSFixedString();~BSFixedString();};
class ActionInput {
public:
 enum ACTIONPRIORITY {kNormal=2};
 struct Data {union{float floatValue;unsigned int intValue;};explicit Data(float value=0):floatValue(value){}};
 virtual ~ActionInput();
 void* spRef;void* spTargetRef;BGSAction* pAction;ACTIONPRIORITY ePriority;Data ActionData;
protected:ActionInput(ACTIONPRIORITY,TESObjectREFR*,BGSAction*,TESObjectREFR*,Data);
};
class TESIdleForm;
class ActionOutput {
public:BSFixedString AnimEvent,TargetAnimEvent;int iResult;TESIdleForm* pSequence;const TESIdleForm* pAnimObjIdle;unsigned int uiSequenceIndex;
 ActionOutput():iResult(0),pSequence(0),pAnimObjIdle(0),uiSequenceIndex(0){}
};
class BGSActionData:public ActionInput,public ActionOutput {
public:unsigned int uiFlags;
 BGSActionData(ACTIONPRIORITY priority,TESObjectREFR* ref,BGSAction* action,TESObjectREFR* target,Data data):ActionInput(priority,ref,action,target,data),uiFlags(0){}
 virtual ~BGSActionData(){}
 virtual bool DoIt()=0;
};
class TESActionData:public BGSActionData {
public:TESActionData(ACTIONPRIORITY priority,TESObjectREFR* ref,BGSAction* action,TESObjectREFR* target,Data data):BGSActionData(priority,ref,action,target,data){}
 virtual ~TESActionData(){}
 virtual bool DoIt();
};
class Actor:public TESObjectREFR {public:bool PerformAction(BGSAction*,TESObjectREFR*);};
// src: PC_PDB_2019 0x140e04fb0
bool Actor::PerformAction(BGSAction* apAction,TESObjectREFR* apTargetRef) {
 TESActionData action(ActionInput::kNormal,this,apAction,apTargetRef,ActionInput::Data());
 return action.DoIt();
}
}   // namespace f4m_140e04fb0
