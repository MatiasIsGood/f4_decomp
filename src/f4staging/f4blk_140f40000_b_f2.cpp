// src/f4staging/f4blk_140f40000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>
#include <math.h>

// @f4 0x140f4b080
namespace f4m_140f4b080 {
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  ~BGSObjectInstance() {
    TBO_InstanceData *data = spInstanceData;
    if (data && !_InterlockedDecrement(&data->refCount))
      delete data;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};
class BGSEquipIndex {
public:
  unsigned index;
};
class TESObjectWEAP : public TESForm {
public:
  class InstanceData : public TBO_InstanceData {
  public:
    char properties[0x110 - sizeof(TBO_InstanceData)];
    unsigned flags;
  };
  char components[0x198 - sizeof(TESForm)];
  InstanceData weaponData;
};
inline bool IsAutomatic(const TESObjectWEAP::InstanceData &data) {
  return ((data.flags >> 15) & 1) != 0;
}
namespace MagicSystem {
enum CastingSource { Left, Right };
}
class Actor;
struct ActorVTable {
  void *priorMethods[201];
  void (*DrawWeaponMagicHands)(Actor *, bool);
};
class Actor {
public:
  ActorVTable *methods;
  char actorStateData[0x134 - 8];
  union {
    unsigned actorStateFlags;
    struct {
      unsigned bReanimating : 1;
      unsigned nWeaponState : 3;
    };
  };
  bool IsSheathed() const { return static_cast<int>(nWeaponState) < 3; }
  bool WantsBlocking() const { return ((actorStateFlags >> 4) & 1) != 0; }
  BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex) const;
  BGSObjectInstance GetEquippedItem(BGSEquipIndex) const;
  bool GetGraphSprinting() const;
  bool GetWantSprinting() const;
  bool HasCastableSpell(MagicSystem::CastingSource) const;
  bool IsMeleeAttacking() const;
};
class PlayerCharacter : public Actor {
public:
  void ToggleControllerSprint();
};
enum DEFAULT_OBJECT { ReleaseRight = 39, StopSprint = 55 };
class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
};
class PlayerControls {
public:
  bool DoAction(DEFAULT_OBJECT, ActionInput::ACTIONPRIORITY);
};
class BGSEquipType {
public:
  static short GetEquipTypeID(TESForm *);
};
class BSInputDeviceManager;
extern bool FUN_141b2bf70(BSInputDeviceManager const *);
extern BSInputDeviceManager *DAT_145a5f668;
extern PlayerCharacter *DAT_145aa4388;
extern PlayerControls *DAT_1459da218;
extern BGSEquipIndex DAT_1458e2998;
extern float DAT_14379a930, DAT_14379a948, DAT_14379a960;
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();
namespace UserEvents {
const BSFixedString &QForceRelease();
}
inline bool operator==(const BSFixedString &lhs, const BSFixedString &rhs) {
  return lhs.pData == rhs.pData;
}
class ButtonEvent {
public:
  virtual ~ButtonEvent();
  virtual bool HasIDCode() const;
  virtual const BSFixedString &QUserEvent() const;
  char eventData[0x38 - 8];
  float fValue, fHeldDownSecs;
  bool QJustPressed() const { return fValue != 0 && fHeldDownSecs == 0; }
  bool QHeldDown() const { return fValue != 0 && fHeldDownSecs >= 0; }
  bool QReleased() const { return fValue == 0 && fHeldDownSecs >= 0; }
};
class HeldStateHandler {
public:
  virtual ~HeldStateHandler();
  char pad08[0x20];
};

class AttackBlockHandler : public HeldStateHandler {
public:
  enum POWER_ATTACK_STATE { kNone, kState1, kState2, kCheck };
  unsigned __int64 uiDualAttackStartTime;
  BSFixedString strDebounceEvent;
  POWER_ATTACK_STATE eCheckForPowerAttack;
  unsigned uiNumPowerAttacks;
  SettingT<INISettingCollection> *pInitialDelay;
  SettingT<INISettingCollection> *pSubsequentDelay;
  float fAttackTimer;
  unsigned __int64 uiRightAttackTimestamp;
  float fRightAttackHeldSeconds;
  float fRightAttackLastHeldSeconds;
  float fRightAttackLatchEngage;
  float fRightAttackLatchRelease;
  bool bDebounce;
  bool bCastAttemptMade;
  bool bLeftAttackButtonHeld;
  bool bRightAttackButtonHeld;
  bool bRightAttackQueued;
  bool bRightAttackPrevFrame;
  bool bSetAttackTimer;
  bool bCheckPostMeleeActions;
  bool bCheckPostThrowActions;
  bool IsPlayerThrowingWeapon();

protected:
  void DoRightAttack();
  void HandleMagicEvent(const ButtonEvent &, MagicSystem::CastingSource);
  void HandlePowerAttacks(float);
  void HandleRightAttackEvent(const ButtonEvent &arEvent) throw();
};
// src: PC_PDB_2019 0x140f4b080
void AttackBlockHandler::HandleRightAttackEvent(
    const ButtonEvent &arEvent) throw() {
  if (FUN_141b2bf70(DAT_145a5f668)) {
    float pressure = arEvent.fValue;
    fRightAttackLatchRelease = fRightAttackLatchRelease < pressure
                                   ? fRightAttackLatchRelease
                                   : pressure;
    if (arEvent.fValue - fRightAttackLatchRelease > DAT_14379a930 &&
        (fRightAttackLatchRelease == 0 ||
         fRightAttackLatchEngage - fRightAttackLatchRelease >= DAT_14379a948)) {
      bRightAttackQueued = true;
      fRightAttackLatchEngage = arEvent.fValue;
      fRightAttackLatchRelease = arEvent.fValue;
    }
  } else if (arEvent.QJustPressed())
    bRightAttackQueued = true;
  BGSObjectInstanceT<TESObjectWEAP> playerWeapon =
      DAT_145aa4388->GetCurrentWeapon(DAT_1458e2998);
  TESObjectWEAP *weapon = static_cast<TESObjectWEAP *>(playerWeapon.pObject);
  TESObjectWEAP::InstanceData *instance =
      static_cast<TESObjectWEAP::InstanceData *>(playerWeapon.spInstanceData);
  bool automatic = weapon && (instance ? IsAutomatic(*instance)
                                       : IsAutomatic(weapon->weaponData));
  BGSObjectInstance rightHandObject =
      DAT_145aa4388->GetEquippedItem(DAT_1458e2998);
  if (DAT_145aa4388->GetGraphSprinting() &&
      BGSEquipType::GetEquipTypeID(rightHandObject.pObject) == 9) {
    if (DAT_145aa4388->GetWantSprinting()) {
      DAT_1459da218->DoAction(StopSprint, ActionInput::Normal);
      DAT_145aa4388->ToggleControllerSprint();
    }
  } else {
    if (fAttackTimer > DAT_14379a960)
      bRightAttackQueued = false;
    if (DAT_145aa4388->IsSheathed() && bRightAttackQueued)
      DAT_145aa4388->methods->DrawWeaponMagicHands(DAT_145aa4388, true);
    else if (DAT_145aa4388->HasCastableSpell(MagicSystem::Right) &&
             !DAT_145aa4388->WantsBlocking())
      HandleMagicEvent(arEvent, MagicSystem::Right);
    else if (bRightAttackQueued) {
      DoRightAttack();
      fRightAttackHeldSeconds = 0;
    } else if (arEvent.QHeldDown()) {
      if (eCheckForPowerAttack == kState2)
        HandlePowerAttacks(arEvent.fHeldDownSecs);
      fRightAttackHeldSeconds = arEvent.fHeldDownSecs;
      if (automatic &&
          ((bCheckPostMeleeActions && !DAT_145aa4388->IsMeleeAttacking()) ||
           (bCheckPostThrowActions && !IsPlayerThrowingWeapon())))
        bRightAttackQueued = true;
    }
  }
  if (arEvent.QReleased()) {
    DAT_1459da218->DoAction(ReleaseRight, ActionInput::Normal);
    if (eCheckForPowerAttack == kState2) {
      eCheckForPowerAttack = kNone;
      uiNumPowerAttacks = 0;
    }
    if (fRightAttackLastHeldSeconds < 0)
      fRightAttackLastHeldSeconds =
          static_cast<float>(GetTickCount64() - uiRightAttackTimestamp) *
          0.001f;
    fRightAttackHeldSeconds = 0;
    if (fAttackTimer >= DAT_14379a960 || automatic ||
        arEvent.QUserEvent() == UserEvents::QForceRelease())
      bRightAttackQueued = false;
  }
}
}   // namespace f4m_140f4b080

// @f4 0x140f4bc80
namespace f4m_140f4bc80 {
// LookHandler::PerFrameUpdate: while a gamepad is the input device (FUN_141b2bf70 on DAT_145a5f668), counts how long
// the look stick has been held all the way over (its length within 0.0001 of 1), adding this frame's time
// (DAT_145b5b6d4); otherwise the count starts again from zero.
// src: modding community (CommonLibF4: PlayerInputHandler::PerFrameUpdate is vtable slot 9)

// The player controls' shared input state.  src: modding community (PlayerControlsData)
struct PlayerControlsData_140f4bc80 {
    uint64_t unk00;  // 00
    float    lookX;  // 08
    float    lookY;  // 0C
};

struct InputDeviceManager_140f4bc80 {
    bool FUN_141b2bf70();  // (reasoned) whether the gamepad is the active device
};

extern InputDeviceManager_140f4bc80* DAT_145a5f668;
extern float                         DAT_145b5b6d4;  // this frame's time in seconds (reasoned)

// Handles the look controls.  src: RTTI
class LookHandler {
public:
    virtual void PerFrameUpdate();

    uint64_t                      unk08;          // 08
    PlayerControlsData_140f4bc80* data;           // 10
    uint64_t                      unk18;          // 18
    float                         fullTiltTime;   // 20 (reasoned)
};

void LookHandler::PerFrameUpdate()
{
    if (DAT_145a5f668->FUN_141b2bf70()) {
        PlayerControlsData_140f4bc80* d = data;
        if (fabsf(d->lookX * d->lookX + d->lookY * d->lookY - 1.0f) <= 0.0001f) {
            fullTiltTime += DAT_145b5b6d4;
            return;
        }
    }
    fullTiltTime = 0.0f;
}
}   // namespace f4m_140f4bc80
