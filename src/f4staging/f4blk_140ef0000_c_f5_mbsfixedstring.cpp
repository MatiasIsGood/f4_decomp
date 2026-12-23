// src/f4staging/f4blk_140ef0000_c_f5_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "BSFixedString.h"
#include "BSTSingletonImplicit.h"

// @f4 0x140efce90
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_140efce90 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

extern const unsigned DAT_1458e2998;
class BGSEquipIndex {
public:
  unsigned uiIndex;
  BGSEquipIndex() : uiIndex(DAT_1458e2998) {}
};
class TESBoundObject : public TESForm {};
class TESAmmo : public TESBoundObject {
public:
  char formData[0x168 - sizeof(TESBoundObject)];
  unsigned uiHealth;
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class TESObjectWEAP : public TESBoundObject {
public:
  struct InstanceData : TBO_InstanceData {
    char properties[0x68 - sizeof(TBO_InstanceData)];
    TESAmmo *pAmmo;
    char modifiers[0x110 - 0x70];
    unsigned uiFlags;
    char values[0x130 - 0x114];
    unsigned short usAmmoCapacity;
    unsigned short usAttackDamage;
    unsigned short usRank;
    unsigned char cAccuracyBonus;
    char eType;
  };
  char formData[0x198 - sizeof(TESBoundObject)];
  InstanceData WeaponData;
};
template <class T> class BGSObjectInstanceT {
public:
  T *object;
  TBO_InstanceData *instanceData;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectRefHandle;

namespace BGSInventoryListEvent {
struct Event {
  unsigned short changeType;
  ObjectRefHandle owner;
  void *objAffected;
  unsigned count;
  unsigned stackID;
  Event(unsigned short t, const ObjectRefHandle &h)
      : changeType(t), owner(h), objAffected(0), count(0), stackID(0) {}
};
}

class BGSAction;
class BGSAnimationSequencer;
struct ActionQueue;
class TESIdleForm;
class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float fData;
      int iData;
      unsigned uiData;
    };
    Data(float value) : fData(value) {}
  };
  virtual ~ActionInput();
  virtual ActorState *GetActorState() const;
  virtual ActionQueue *GetActionQueue() const;
  virtual BGSAnimationSequencer *GetAnimationSequencer() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data);
};
class ActionOutput {
public:
  BSFixedString AnimEvent, TargetAnimEvent;
  int iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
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
  virtual ActorState *GetActorState() const;
  virtual ActionQueue *GetActionQueue() const;
  virtual BGSAnimationSequencer *GetAnimationSequencer() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data)
      : BGSActionData(priority, source, action, target, data) {}
};

class BGSDefaultObjectManager : public TESForm {
public:
  BGSAction *objects[394];
  BGSAction *GetReload() const { return objects[108]; }
};

class PlayerCharacter;

extern bool FUN_140ea3ba0();
extern unsigned FUN_140dfd890(Actor *self,
                              const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                              BGSEquipIndex aEquipIndex, unsigned auiShotCount);
extern bool FUN_140dfdf90(Actor *self, BGSEquipIndex aEquipIndex);
extern void FUN_140e9bde0(PlayerCharacter *self, unsigned auiCount,
                          BGSEquipIndex aEquipIndex);
extern bool FUN_14030d220(const TESAmmo *apAmmo);
// GetHandle receives the address of the return object after this.
extern ObjectRefHandle &FUN_140411410(TESObjectREFR *self, ObjectRefHandle &result);
extern void FUN_1401b0bb0(BGSInventoryList *self,
                          const BGSInventoryListEvent::Event &arEvent);
extern TESAmmo *FUN_140db4ea0(const Actor *self, BGSEquipIndex aEquipIndex);
namespace BGSEntryPoint { enum ENTRY_POINT { FillAmmo = 0x91 }; }
extern bool FUN_140560d00(BGSEntryPoint::ENTRY_POINT entryPoint, Actor *actor, ...);
extern float FUN_141b12ec0();
extern void FUN_140ec2130(void *self, bool a, bool b);
extern void FUN_140ec2180(void *self);

typedef BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> ExtraDataListPtr;
struct INSTANCE_FILTER;
// AddInventoryItem receives the smart pointer by address in its third argument.
extern void FUN_1403fbb00(TESObjectREFR *self, TESBoundObject *apObj,
                          const ExtraDataListPtr &aspExtra, unsigned auiCount,
                          TESObjectREFR *apOldContainer, const INSTANCE_FILTER *apInstanceFilter,
                          const TESObjectREFR *apOverrideRef);
class PlayerCharacter : public Actor {
public:
  char pad[0xba0 - sizeof(Actor)];
  float fAutoReloadTimer;
  char padba4[0xda0 - 0xba4];
  TESObjectWEAP *pLastUsedThrownWeapon;
  char padda8[0xe01 - 0xda8];
  enum { AutoReload = 2, UsingScopeWithOverlay = 4 };
  unsigned char controlFlags;
  class ScopedInventoryChangeMessageContext {
  public:
    char data[8];
  };
  virtual unsigned UseAmmo(const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                           BGSEquipIndex aEquipIndex, unsigned auiShotCount);
};
extern PlayerCharacter *DAT_145aa4388;

static __forceinline bool HasFlagImpl(unsigned flags, unsigned bit) { return ((flags >> bit) & 1) != 0; }
static __forceinline bool WeaponBit3(const BGSObjectInstanceT<TESObjectWEAP> &w) {
  return w.instanceData
      ? HasFlagImpl(static_cast<TESObjectWEAP::InstanceData *>(w.instanceData)->uiFlags, 3)
      : HasFlagImpl(w.object->WeaponData.uiFlags, 3);
}

// src: PC_PDB_2019 0x140efce90
unsigned PlayerCharacter::UseAmmo(const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                                  BGSEquipIndex aEquipIndex,
                                  unsigned auiShotCount) {
  if (FUN_140ea3ba0())
    return 100;
  unsigned remaining;
  {
    ScopedInventoryChangeMessageContext scopedMessageContext;
    FUN_140ec2130(&scopedMessageContext, true, false);
    remaining = FUN_140dfd890(this, arWeapon, aEquipIndex, auiShotCount);
    FUN_140ec2180(&scopedMessageContext);
  }
  if (arWeapon.object && (unsigned char)(arWeapon.object->WeaponData.eType - 10) <= 1) {
    if (remaining == 0)
      pLastUsedThrownWeapon = arWeapon.object;
    return remaining;
  }
  FUN_140dfdf90(this, aEquipIndex);
  FUN_140e9bde0(this, remaining, aEquipIndex);
  if (arWeapon.object) {
    TESAmmo *weaponAmmo = arWeapon.instanceData
        ? static_cast<TESObjectWEAP::InstanceData *>(arWeapon.instanceData)->pAmmo
        : arWeapon.object->WeaponData.pAmmo;
    bool reloadsWithAmmoRef = FUN_14030d220(weaponAmmo);
    if (reloadsWithAmmoRef) {
      ObjectRefHandle owner;
      BGSInventoryListEvent::Event event(5, FUN_140411410(this, owner));
      FUN_1401b0bb0(pInventoryList, event);
    }
    TESAmmo *ammo = FUN_140db4ea0(this, BGSEquipIndex());
    if (aEquipIndex.uiIndex == BGSEquipIndex().uiIndex && remaining == 0 &&
        !reloadsWithAmmoRef && ammo && ammo->uiHealth == 0) {
      float ffillAmmoChance = 0;
      FUN_140560d00(BGSEntryPoint::FillAmmo, DAT_145aa4388, &arWeapon, &ffillAmmoChance);
      float chance = ffillAmmoChance;
      if (FUN_141b12ec0() <= chance) {
        unsigned short count = arWeapon.instanceData
            ? static_cast<TESObjectWEAP::InstanceData *>(arWeapon.instanceData)->usAmmoCapacity
            : arWeapon.object->WeaponData.usAmmoCapacity;
        ExtraDataListPtr extra = { 0 };
        FUN_1403fbb00(this, ammo, extra, count, 0, 0, 0);
      }
    }
    const unsigned char controls = controlFlags;
    if ((controls & AutoReload) && remaining == 0 && !WeaponBit3(arWeapon)) {
      if (controls & UsingScopeWithOverlay) {
        fAutoReloadTimer = 0;
      } else {
        TESActionData reloadAction(ActionInput::Normal, this,
            BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().GetReload(),
            0, 0.0f);
        reloadAction.DoIt();
      }
    }
  }
  return remaining;
}
}   // namespace f4m_140efce90
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
