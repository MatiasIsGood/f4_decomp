// src/f4staging/f4blk_140db0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "NiPoint3.h"

// @f4 0x140db14b0
namespace f4m_140db14b0 {
// src: PC_PDB_2019 0x140db14b0
struct MovementState {
    uint8_t unknown_00[0xdf];
    uint8_t blocked;
};
struct Actor {
    uint8_t unknown_00[0x300];
    MovementState* state;
};
extern void FUN_140d81060(Actor* self);

int FUN_140db14b0(Actor* self)
{
    MovementState* state = self->state;
    if (state != 0) {
        int f = state->blocked;
        if (f == 0) FUN_140d81060(self);
        return (f == 0) ? (f | 1) : 1;
    }
    return 1;
}
}   // namespace f4m_140db14b0

// @f4 0x140db14e0
namespace f4m_140db14e0 {
namespace BSStringPool { class Entry; }
class BSFixedString {
public:
  BSStringPool::Entry* pData;
  BSFixedString& operator=(const BSFixedString&);
  BSFixedString() throw();
  ~BSFixedString() throw();
};
class TESIdleForm;
class BGSAction;

class ActorState;
struct ActionQueue;
class BGSAnimationSequencer;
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
  virtual ActorState *GetActorState() const;
  virtual ActionQueue *GetActionQueue() const;
  virtual BGSAnimationSequencer *GetAnimationSequencer() const;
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
  virtual ActorState *GetActorState() const;
  virtual ActionQueue *GetActionQueue() const;
  virtual BGSAnimationSequencer *GetAnimationSequencer() const;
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


class TESIdleForm : public TESForm {
public:
    char idleData[0x30];
    BSFixedString AnimEventName;
};
class MagicTarget { public: virtual ~MagicTarget(); void* pPostUpdateDispelList; unsigned char ucFlags; };
class MovementCorrection {
public:
    int eCorrectionType;
    NiPoint3 Parameters[10];
    float fCorrectionStartTime, fCorrectionEndTime, fCorrectionStartRotateTime, fCorrectionEndRotateTime, fTotalTime;
};
class IMovementPlayIdleResult {
public:
    virtual ~IMovementPlayIdleResult();
    virtual void OnPlayIdleResult(unsigned idleID, bool played);
};
class MovementMessagePlayIdle {
public:
    char messageHeader[0x10];
    MovementCorrection Correction;
    BSFixedString DynamicAnimationFilename;
    IMovementPlayIdleResult* spRequester;
    unsigned IdleFormID;
};
class IMovementMotionDrivenControl {
public:
    virtual ~IMovementMotionDrivenControl();
    virtual void SetCorrection(const MovementCorrection&);
    virtual void slot2();
    virtual void Start();
    virtual bool IsActive() const;
};
class IMovementSelectIdle {
public:
    virtual ~IMovementSelectIdle();
    virtual void slot1(); virtual void slot2(); virtual void slot3(); virtual void slot4();
    virtual void IdleFailed();
};
class MovementControllerAI {
public:
    virtual ~MovementControllerAI();
    virtual void slot1();
    virtual void slot2();
    virtual void* QueryInterface(const BSFixedString&);
    char movementComponents[0x120];
};
class MovementControllerNPC : public MovementControllerAI, public IMovementMotionDrivenControl {};
extern BSFixedString DAT_146594698, DAT_146594690;
class BGSSaveLoadGame {
public:
    char state[0x360];
    unsigned flags;
    bool TestFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
extern BGSSaveLoadGame* DAT_145a73360;
class AIProcess {
public:
    char processData[0xdf];
    unsigned char ucProcessLevel;
};
class ActorState {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual unsigned DoGetSitSleepState() const;
    unsigned movementFlags;
    unsigned int lowerState : 18;
    unsigned int nInteractingState : 2;
};
class Actor;
extern void FUN_140e749c0(AIProcess*, Actor*, int);
extern TESForm* FUN_140152c90(unsigned);
extern bool FUN_140f92450(Actor&, TESActionData&, const BSFixedString&);
namespace BSContainer { enum ForEachResult { Stop, Continue }; }
class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    char actorData[0x300-0x138];
    AIProcess* pCurrentProcess;
    char actorMovement[0x10];
    MovementControllerNPC* spMovementController;
    BSContainer::ForEachResult OnPlayIdle(const MovementMessagePlayIdle& arPlayIdleMessage) throw();
};

// src: PC_PDB_2019 0x140db14e0
BSContainer::ForEachResult Actor::OnPlayIdle(const MovementMessagePlayIdle& arPlayIdleMessage) throw() {
    BGSDefaultObjectManager& defaults = FUN_14006b2a0();
    TESActionData actionData(ActionInput::Normal, this, defaults.objects[53], 0, ActionInput::Data(0.0f));
    TESForm* form = FUN_140152c90(arPlayIdleMessage.IdleFormID);
    if (form && form->cFormType == 0x51) {
        TESIdleForm* idle = static_cast<TESIdleForm*>(form);
        actionData.pAnimObjIdle = idle;
        actionData.AnimEvent = idle->AnimEventName;
    }
    if (pCurrentProcess && nInteractingState == 2 && !pCurrentProcess->ucProcessLevel && !DAT_145a73360->TestFlag(1)) {
        FUN_140e749c0(pCurrentProcess, this, DoGetSitSleepState() == 3 ? 4 : 8);
    }
    bool played = FUN_140f92450(*this, actionData, arPlayIdleMessage.DynamicAnimationFilename);
    IMovementMotionDrivenControl* motion = spMovementController ?
        static_cast<IMovementMotionDrivenControl*>(spMovementController->QueryInterface(DAT_146594698)) : 0;
    if (played && motion) {
        motion->SetCorrection(arPlayIdleMessage.Correction);
        if (!spMovementController->IsActive()) motion->Start();
    }
    if (arPlayIdleMessage.spRequester)
        arPlayIdleMessage.spRequester->OnPlayIdleResult(arPlayIdleMessage.IdleFormID, played);
    IMovementSelectIdle* select = spMovementController ?
        static_cast<IMovementSelectIdle*>(spMovementController->QueryInterface(DAT_146594690)) : 0;
    if (!played && select) select->IdleFailed();
    return BSContainer::Continue;
}
}   // namespace f4m_140db14e0

// @f4 0x140db1d90
namespace f4m_140db1d90 {
void FUN_140dee380(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140db1d90(char* arg0)
{
    FUN_140dee380((arg0 + 0x170));
    return 1;
}
}   // namespace f4m_140db1d90

// @f4 0x140db1f10
namespace f4m_140db1f10 {
extern "C" void* DAT_145ad3b60;
extern "C" void* DAT_145aa4700;
extern "C" void FUN_142532d60(void* a, void* b, void* c);

struct Cls_140db1f10 {
    uint8_t unk00[0x318];
    void* ptr318;
};

struct Arg_140db1f10 {
    uint8_t unk00[0x10];
    void* ptr10;
    void* ptr18;
};

extern "C" uint32_t FUN_140db1f10(Cls_140db1f10* self, Arg_140db1f10* arg)
{
    void* obj = self->ptr318;
    void** vtbl = *reinterpret_cast<void***>(obj);
    typedef void* (__fastcall *Fn18)(void*, void*);
    void* result = reinterpret_cast<Fn18>(vtbl[3])(obj, &DAT_145ad3b60);
    if (result != nullptr) {
        void** vtbl2 = *reinterpret_cast<void***>(result);
        typedef void (__fastcall *Fn8)(void*, void*, void*);
        reinterpret_cast<Fn8>(vtbl2[1])(result, &arg->ptr10, &arg->ptr18);
    }
    FUN_142532d60(DAT_145aa4700, arg->ptr10, nullptr);
    return 1;
}
}   // namespace f4m_140db1f10
