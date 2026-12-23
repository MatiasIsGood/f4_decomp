// src/f4staging/f4blk_1412a0000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x1412ab480
namespace f4m_1412ab480 {
class InputEvent {
public:
  virtual ~InputEvent();
  virtual bool HasIDCode() const;
  virtual const BSFixedString &QUserEvent() const;
  unsigned device;
  int deviceID;
  int eventType;
  InputEvent *next;
  unsigned timeCode;
  enum HANDLED_RESULT { kUnhandled, kContinue, kStop };
  mutable HANDLED_RESULT handled;
};
class IDEvent : public InputEvent {
public:
  BSFixedString strUserEvent;
  unsigned idCode;
  bool disabled;
};
class ButtonEvent : public IDEvent {
public:
  float value;
  float heldDownSecs;
  bool Released() const { return value == 0.0f && heldDownSecs >= 0.0f; }
  bool JustPressed() const { return value != 0.0f && heldDownSecs == 0.0f; }
  bool Held(float threshold) const {
    return value != 0.0f && heldDownSecs >= threshold;
  }
};
class BSInputEventUser {
public:
  virtual ~BSInputEventUser();
  virtual void HandleEvent(const ButtonEvent *);
  bool inputEventHandlingEnabled;
};
class PipboyHandler : public BSInputEventUser {
public:
  virtual void HandleEvent(const ButtonEvent *apEvent);
  bool IsValidPipboyOpenEvent(const BSFixedString &);

protected:
  bool GetPipboyBlocked() const;
  bool bButtonHoldDebounce;
  bool bPressRegistered;
};
class BSInputEnableManager {
public:
  bool UserEventEnabled(unsigned) const;
  bool OtherEventEnabled(unsigned) const;
};
class UI {
public:
  bool GetMenuOpen(const BSFixedString &);
};
namespace InterfaceStrings {
const BSFixedString &QTerminalMenu();
const BSFixedString &QPipboyMenu();
} // namespace InterfaceStrings
namespace UserEvents {
const BSFixedString &QPipboy();
}
namespace SendHUDMessage {
void ShowHUDMessage(const char *, const char *, bool, bool);
}
class BGSKeyword;
class TESObjectREFR {
public:
  bool WornHasKeyword(BGSKeyword *) const;
};
class AIProcess;
class Actor : public TESObjectREFR {
public:
  char actorState[0x300];
  AIProcess *pCurrentProcess;
  void SetCommandState(bool, bool);
};
class PlayerCharacter : public Actor {
public:
  bool GetUnderAIControl();
  Actor *GetActorDoingPlayerCommand();
};
class TESPackage;
class TESTopic;
enum COMMAND_TYPE {};
enum DIALOGUE_TYPE {};
enum DIALOGUE_SUBTYPE {};
class AIProcess {
public:
  COMMAND_TYPE QCommandType();
  TESPackage *GetCommandPackage() const;
  void QueueDialogueToSay(Actor *, DIALOGUE_TYPE, DIALOGUE_SUBTYPE, TESTopic *,
                          TESObjectREFR *);
};
namespace PowerArmor {
bool QActorInPowerArmor(const Actor &);
}
extern BGSKeyword *FUN_1401e29f0();
class TaskQueueInterface {
public:
  void QueueTogglePipboyLight();
};
class BGSSaveLoadManager {
public:
  void BufferSceneScreenShot();
};
class PipboyMenu {
public:
  static void UpdateStoredPipboyPage(const BSFixedString &);
};
class PipboyManager {
public:
  void PlayPipboyOpenAnim(const BSFixedString &);
};
extern PlayerCharacter *DAT_145aa4388;
extern BSInputEnableManager *DAT_1458d0780;
extern UI *DAT_1458d0898;
extern const char *DAT_143730fa0;
extern float DAT_143809470;
extern TaskQueueInterface *DAT_145ac64f0;
extern BGSSaveLoadManager *DAT_145a735c8;
extern PipboyManager *DAT_1459d9dd0;

// src: PC_PDB_2019 0x1412ab480
void PipboyHandler::HandleEvent(const ButtonEvent *apEvent) {
  bool openingDisabled = false;
  if (apEvent->Released() && apEvent->eventType == 0 &&
      IsValidPipboyOpenEvent(apEvent->strUserEvent) &&
      !DAT_1458d0780->UserEventEnabled(0x100)) {
    UI *ui = DAT_1458d0898;
    if (!ui->GetMenuOpen(InterfaceStrings::QTerminalMenu())) {
      SendHUDMessage::ShowHUDMessage(DAT_143730fa0, 0, true, true);
      openingDisabled = true;
    }
  }
  if (!DAT_145aa4388 || DAT_145aa4388->GetUnderAIControl())
    return;
  if (apEvent->JustPressed()) {
    bButtonHoldDebounce = false;
    bPressRegistered = true;
    apEvent->handled = InputEvent::kContinue;
  }
  if (bPressRegistered && !bButtonHoldDebounce) {
    const BSFixedString &pipboy = UserEvents::QPipboy();
    if (apEvent->QUserEvent().pData == pipboy.pData &&
        apEvent->Held(DAT_143809470)) {
      if (DAT_1458d0780->OtherEventEnabled(0x40)) {
        bool allowLight = true;
        if (PowerArmor::QActorInPowerArmor(*DAT_145aa4388)) {
          PlayerCharacter *player = DAT_145aa4388;
          allowLight = player->WornHasKeyword(FUN_1401e29f0());
        }
        if (allowLight) {
          DAT_145ac64f0->QueueTogglePipboyLight();
          apEvent->handled = InputEvent::kStop;
        }
      }
      bButtonHoldDebounce = true;
    }
  }
  if (apEvent->Released()) {
    if (!bButtonHoldDebounce && bPressRegistered) {
      Actor *commanded = DAT_145aa4388->GetActorDoingPlayerCommand();
      if (commanded) {
        if (DAT_145aa4388->pCurrentProcess->QCommandType() != COMMAND_TYPE(9)) {
          commanded->SetCommandState(false, false);
          if (commanded->pCurrentProcess &&
              !commanded->pCurrentProcess->GetCommandPackage()) {
            DAT_145aa4388->pCurrentProcess->QueueDialogueToSay(
                DAT_145aa4388, DIALOGUE_TYPE(1), DIALOGUE_SUBTYPE(11), 0,
                commanded);
          }
        }
        apEvent->handled = InputEvent::kStop;
      } else if (!GetPipboyBlocked() && !openingDisabled) {
        DAT_145a735c8->BufferSceneScreenShot();
        PipboyMenu::UpdateStoredPipboyPage(apEvent->QUserEvent());
        PipboyManager *manager = DAT_1459d9dd0;
        manager->PlayPipboyOpenAnim(InterfaceStrings::QPipboyMenu());
        apEvent->handled = InputEvent::kStop;
      }
    }
    bButtonHoldDebounce = false;
    bPressRegistered = false;
  }
}
}   // namespace f4m_1412ab480

// @f4 0x1412ab6f0
namespace f4m_1412ab6f0 {
// src: PC_PDB_2019 0x1412ab6f0 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_145a735c8;
extern uint64_t DAT_145aa4388;
bool FUN_140cee3d0(uint8_t*);
bool FUN_140cee590(uint8_t*);
int32_t FUN_140eb06b0(uint8_t*);
uint8_t* FUN_1412ac4a0();
uint8_t* FUN_1412ac500();
uint8_t* FUN_14292d0e0();
void FUN_140cf1220(uint8_t*, int32_t);

void FUN_1412ab6f0(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* r0;
    uint64_t t1;
    uint64_t r2;
    uint8_t* r3;
    uint64_t t4;
    uint64_t r5;
    uint64_t t6;
    bool r7;
    uint64_t t8;
    int32_t r9;
    uint8_t* r10;
    uint64_t t11;
    uint64_t r12;
    uint64_t t13;
    bool r14;
    uint8_t* r15;
    uint64_t t16;
    uint64_t r17;
    uint64_t t18;
    bool r19;
    uint8_t* r20;
    uint64_t t21;
    uint64_t r22;
    uint64_t t23;
    bool r24;
    if ((0.0f == *(float*)(a1 + 0x38))) {
        if (!(0.0f > *(float*)(a1 + 0x3c))) {
            r0 = FUN_14292d0e0();
            t1 = *(uint64_t*)(r0);
            r2 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x28))(r0);
            if (((uint8_t)r2 != (uint8_t)0x0)) {
                r3 = FUN_1412ac500();
                t4 = *(uint64_t*)(a1);
                r5 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t4 + 0x10))(a1);
                if ((*(uint64_t*)((uint8_t*)(uint8_t*)r5) == *(uint64_t*)(r3))) {
                    t6 = DAT_145a735c8;
                    r7 = FUN_140cee3d0((uint8_t*)t6);
                    if (((uint8_t)r7 != (uint8_t)0x0)) {
                        t8 = DAT_145aa4388;
                        r9 = FUN_140eb06b0((uint8_t*)t8);
                        if (((uint32_t)r9 != 6)) {
                            FUN_140cf1220((uint8_t*)DAT_145a735c8, 8);
                            FUN_140cf1220((uint8_t*)DAT_145a735c8, 0x2000);
                            v0 = r3;
                        } else {
                            r10 = FUN_1412ac4a0();
                            t11 = *(uint64_t*)(a1);
                            r12 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t11 + 0x10))(a1);
                            if ((*(uint64_t*)((uint8_t*)(uint8_t*)r12) == *(uint64_t*)(r10))) {
                                t13 = DAT_145a735c8;
                                r14 = FUN_140cee590((uint8_t*)t13);
                                if (((uint8_t)r14 != (uint8_t)0x0)) {
                                    FUN_140cf1220((uint8_t*)DAT_145a735c8, 0x10);
                                }
                            }
                            v0 = r10;
                        }
                        v1 = v0;
                    } else {
                        r15 = FUN_1412ac4a0();
                        t16 = *(uint64_t*)(a1);
                        r17 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t16 + 0x10))(a1);
                        if ((*(uint64_t*)((uint8_t*)(uint8_t*)r17) == *(uint64_t*)(r15))) {
                            t18 = DAT_145a735c8;
                            r19 = FUN_140cee590((uint8_t*)t18);
                            if (((uint8_t)r19 != (uint8_t)0x0)) {
                                FUN_140cf1220((uint8_t*)DAT_145a735c8, 0x10);
                            }
                        }
                        v1 = r15;
                    }
                    v2 = v1;
                } else {
                    r20 = FUN_1412ac4a0();
                    t21 = *(uint64_t*)(a1);
                    r22 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t21 + 0x10))(a1);
                    if ((*(uint64_t*)((uint8_t*)(uint8_t*)r22) == *(uint64_t*)(r20))) {
                        t23 = DAT_145a735c8;
                        r24 = FUN_140cee590((uint8_t*)t23);
                        if (((uint8_t)r24 != (uint8_t)0x0)) {
                            FUN_140cf1220((uint8_t*)DAT_145a735c8, 0x10);
                        }
                    }
                    v2 = r20;
                }
                *(uint32_t*)(a1 + 0x24) = 2;
                return;
            } else {
                *(uint32_t*)(a1 + 0x24) = 2;
                return;
            }
        } else {
            *(uint32_t*)(a1 + 0x24) = 2;
            return;
        }
    } else {
        *(uint32_t*)(a1 + 0x24) = 2;
        return;
    }
}
}   // namespace f4m_1412ab6f0
