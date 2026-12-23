// src/f4staging/f4blk_140bd0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x140bd5720
namespace f4m_140bd5720 {
class BGSKeyword;
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};

// Partial declarations. Field names below describe inferred roles.
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
    void* SourceFiles; // TESFileContainer in the pdb
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESObject : public TESForm
{
};

// BoundData, ObjectTemplate, PreviewTransform and SoundTagComponent in the pdb; not used here.
class TESBoundObject : public TESObject
{
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    uint64_t uiUnknown30; // meaning unknown
    uint64_t uiUnknown38; // meaning unknown
    uint64_t uiUnknown40; // meaning unknown
    uint64_t uiUnknown48; // meaning unknown
    uint64_t uiUnknown50; // meaning unknown
    uint64_t uiUnknown58; // meaning unknown
    uint64_t uiUnknown60; // meaning unknown
};

class TESFullName : public BaseFormComponent
{
    uint64_t uiUnknown8; // meaning unknown
};

class BGSModelMaterialSwap : public BaseFormComponent
{
    uint64_t uiUnknown8; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    uint64_t uiUnknown30; // meaning unknown
    uint64_t uiUnknown38; // meaning unknown
};

class TESIcon : public BaseFormComponent
{
    uint64_t uiUnknown8; // meaning unknown
};

class TESEnchantableForm : public BaseFormComponent
{
    uint64_t uiUnknown8; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
    uint64_t uiUnknown8; // meaning unknown
};

class BGSEquipType : public BaseFormComponent
{
    uint64_t uiUnknown8; // meaning unknown
};

class BGSPreloadable : public BaseFormComponent
{
};

class BGSMessageIcon : public BaseFormComponent
{
    uint64_t uiUnknown8; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
};

class BGSPickupPutdownSounds : public BaseFormComponent
{
    uint64_t uiUnknown8; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
};

class BGSBlockBashData : public BaseFormComponent
{
    uint64_t uiUnknown8; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
};

class TESDescription : public BaseFormComponent
{
    uint64_t uiUnknown8; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
};

class BGSInstanceNamingRulesForm : public BaseFormComponent
{
    uint64_t uiUnknown8; // meaning unknown
};

class TESObjectWEAP :
    public TESBoundObject,
    public TESFullName,
    public BGSModelMaterialSwap,
    public TESIcon,
    public TESEnchantableForm,
    public BGSDestructibleObjectForm,
    public BGSEquipType,
    public BGSPreloadable,
    public BGSMessageIcon,
    public BGSPickupPutdownSounds,
    public BGSBlockBashData,
    public BGSKeywordForm,
    public TESDescription,
    public BGSInstanceNamingRulesForm
{
public:
    struct InstanceData : TBO_InstanceData
    {
        uint64_t uiUnknown10; // meaning unknown
        uint64_t uiUnknown18; // meaning unknown
        uint64_t uiUnknown20; // meaning unknown
        uint64_t uiUnknown28; // meaning unknown
        uint64_t uiUnknown30; // meaning unknown
        uint64_t uiUnknown38; // meaning unknown
        uint64_t uiUnknown40; // meaning unknown
        uint64_t uiUnknown48; // meaning unknown
        uint64_t uiUnknown50; // meaning unknown
        uint64_t uiUnknown58; // meaning unknown
        uint64_t uiUnknown60; // meaning unknown
        uint64_t uiUnknown68; // meaning unknown
        uint64_t uiUnknown70; // meaning unknown
        uint64_t uiUnknown78; // meaning unknown
        uint64_t uiUnknown80; // meaning unknown
        uint64_t uiUnknown88; // meaning unknown
        uint64_t uiUnknown90; // meaning unknown
        uint64_t uiUnknown98; // meaning unknown
        uint64_t uiUnknownA0; // meaning unknown
        uint64_t uiUnknownA8; // meaning unknown
        uint64_t uiUnknownB0; // meaning unknown
        uint64_t uiUnknownB8; // meaning unknown
        uint64_t uiUnknownC0; // meaning unknown
        uint64_t uiUnknownC8; // meaning unknown
        uint64_t uiUnknownD0; // meaning unknown
        uint64_t uiUnknownD8; // meaning unknown
        uint64_t uiUnknownE0; // meaning unknown
        uint64_t uiUnknownE8; // meaning unknown
        uint64_t uiUnknownF0; // meaning unknown
        uint64_t uiUnknownF8; // meaning unknown
        uint64_t uiUnknown100; // meaning unknown
        uint64_t uiUnknown108; // meaning unknown
        unsigned int flags;   // +0x110 in the complete class
        uint32_t uiUnknown114; // meaning unknown
        uint64_t uiUnknown118; // meaning unknown
        uint64_t uiUnknown120; // meaning unknown
        uint64_t uiUnknown128; // meaning unknown
        uint32_t uiUnknown130; // meaning unknown
        uint16_t uiUnknown134; // meaning unknown
        uint8_t uiUnknown136; // meaning unknown
        signed char weaponType; // +0x137 in the complete class

        bool IsAutomatic() const
        {
            return ((flags >> 15) & 1) != 0;
        }
    };

    InstanceData weaponData; // +0x198 in the complete class
};

class BGSObjectInstance
{
public:
    TESBoundObject* object;
    TBO_InstanceData* instanceData;

    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = instanceData;
        if (data && _InterlockedDecrement(&data->refCount) == 0)
            delete data;
    }
};

template<class T> class BGSObjectInstanceT : public BGSObjectInstance {};

extern BGSKeyword* DAT_1459dc478;
extern SettingT<INISettingCollection> uVATSNumAutoMeleeHits;
extern SettingT<INISettingCollection> uVATSNumLongBurstShots;
extern SettingT<INISettingCollection> uVATSNumAutoShots;

namespace VATSMenuPrivate
{
    // src: PC_PDB_2019 0x140bd5720
    unsigned int GetNumVATSRoundsToFire(BGSObjectInstanceT<TESObjectWEAP> aWeapon)
    {
        unsigned int rounds = 0;
        TESObjectWEAP* weapon = static_cast<TESObjectWEAP*>(aWeapon.object);
        if (weapon)
        {
            TESObjectWEAP::InstanceData* data =
                static_cast<TESObjectWEAP::InstanceData*>(aWeapon.instanceData);
            if (data ? data->IsAutomatic() : weapon->weaponData.IsAutomatic())
            {
                if (static_cast<unsigned int>(weapon->weaponData.weaponType + 1) <= 7)
                    rounds = uVATSNumAutoMeleeHits.uValue.u;
                else
                    rounds = weapon->HasKeyword(DAT_1459dc478, data)
                        ? uVATSNumLongBurstShots.uValue.u : uVATSNumAutoShots.uValue.u;
            }
            else
                rounds = 1;
        }
        return rounds;
    }
}
}   // namespace f4m_140bd5720

// @f4 0x140bd5860
namespace f4m_140bd5860 {
class Actor;
class ActorValueInfo;
class ActorValue {
public:
  char values[0x2b0];
  ActorValueInfo *pAP_RATE_MULT;
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const;
  virtual float GetPermanentActorValue(const ActorValueInfo &) const;
  virtual float GetBaseActorValue(const ActorValueInfo &) const;
  virtual void SetBaseActorValue(const ActorValueInfo &, float);
};
class ActorState {
public:
  struct Methods {
    void *movementQueries[37];
    bool (*SetInIronSightsImpl)(ActorState *, bool);
  };
  Methods *methods;
  unsigned moveFlags, weaponFlags;
};
class BGSEquipIndex {
public:
  unsigned index;
};
template <unsigned A, unsigned B> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &o) : value(o.value) {}
};
template <class T, class Base> class BSPointerHandle : public Base {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
};

class ActorPrimary : public TESForm {
public:
  struct Methods {
    void *actorMethods[201];
    void (*DrawWeaponMagicHands)(Actor *, bool);
  };
};
class Actor : public ActorPrimary, public BSHandleRefObject {
public:
  char referenceState[0x58 - 0x30];
  ActorValueOwner values;
  char animationState[0x128 - 0x60];
  ActorState state;
  char playerState[0xe01 - 0x138];
  unsigned char flags;
  void StopAttack(BGSEquipIndex);
  void Draw(bool value) {
    (*reinterpret_cast<Methods **>(this))->DrawWeaponMagicHands(this, value);
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  void Set(T *value) throw() {
    if (ptr != value) {
      T *old = ptr;
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old) {
        BSHandleRefObject *p = old;
        if (!(_InterlockedDecrement(&p->refCount) & 0x3ff))
          p->DeleteThis();
      }
    }
  }
  ~NiPointer() throw() {
    if (ptr) {
      BSHandleRefObject *p = ptr;
      if (!(_InterlockedDecrement(&p->refCount) & 0x3ff))
        p->DeleteThis();
    }
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &h, NiPointer<T> &out);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const H &h, NiPointer<T> &out) {
  if (h.value) {
    unsigned index = h.value & 0x1fffff;
    unsigned age = h.value & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[index];
    out.Set(static_cast<T *>(entry.object));
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (static_cast<unsigned>(out.ptr->refCount) >> 11) != index)
      out.Set(0);
  } else
    out.Set(0);
  return out.ptr != 0;
}

template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle) {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle,
                                                                       *this);
  }
};

class PlayerControls {
public:
  char state[0x88];
  bool bAutoMove;
  void ForceReleaseHeldStateHandlers();
};
class PlayerCamera {
public:
  virtual ~PlayerCamera();
  virtual void Update();
  virtual void SetEnabled(bool);
  char cameraState[0x168 - 8];
  float fWorldFOV;
  char cameraFlags[0x1a9 - 0x16c];
  bool bAdjustFOV;
};
class NiNode {
public:
  struct Methods {
    void *sceneUpdates[45];
    void (*SetAppCulled)(NiNode *, bool);
  };
  Methods *methods;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
class ProcessLists {
public:
  char timers[64];
  struct : BSTArrayHeapAllocator, BSTArrayBase {
  } HighActorHandleArray;
};
extern Actor *DAT_145aa4388;
extern PlayerControls *DAT_1459da218;
extern PlayerCamera *DAT_1458ceb28;
extern ProcessLists *DAT_1458cee98;
extern NiNode *DAT_1458def90;
extern BGSEquipIndex DAT_1436e000c;
extern float DAT_14372faa0;
class TaskQueueInterface {
public:
  void QueueShow1stPerson(bool);
  void QueueCullPlayerGeometry(bool, bool);
};
extern TaskQueueInterface *DAT_145ac64f0;
namespace ActorSounds {
void StopAllLoopingFireSounds(const Actor &);
}
namespace UIUtils {
void KillScreenEffects();
}
template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance();
};
enum HUDMeterType {};
namespace SendHUDMessage {
void SetForceShowMeter(HUDMeterType, bool);
}
namespace VATSMenuPrivate {
enum MenuStateIndex {
  EnterTargeting = 2,
  CommitTargets = 3,
  RestoreFirstPerson = 6,
  ExitTargeting = 8
};
class GameState {
  float fWorldFOV, fActionPointRestoreMult;
  bool bCullFirstPerson, bCullBloodSplatter;

public:
  void ChangeState(MenuStateIndex aeNewState);
};
} // namespace VATSMenuPrivate
// src: PC_PDB_2019 0x140bd5860
void VATSMenuPrivate::GameState::ChangeState(MenuStateIndex aeNewState) {
  switch (aeNewState) {
  case EnterTargeting:
    DAT_1458ceb28->bAdjustFOV = false;
    DAT_1458ceb28->SetEnabled(false);
    DAT_145ac64f0->QueueShow1stPerson(true);
    DAT_145ac64f0->QueueCullPlayerGeometry(true, true);
    SendHUDMessage::SetForceShowMeter(static_cast<HUDMeterType>(4), true);
    SendHUDMessage::SetForceShowMeter(static_cast<HUDMeterType>(0), true);
    SendHUDMessage::SetForceShowMeter(static_cast<HUDMeterType>(2), true);
    SendHUDMessage::SetForceShowMeter(static_cast<HUDMeterType>(1), true);
    DAT_145aa4388->flags &= ~1;
    DAT_145aa4388->flags &= ~2;
    {
      Actor *player = DAT_145aa4388;
      float mult = DAT_14372faa0;
      ActorValueInfo &info =
          *BSTSingletonImplicit<ActorValue>::QInstance().pAP_RATE_MULT;
      player->values.SetBaseActorValue(info, mult * 100.0f);
    }
    DAT_1459da218->bAutoMove = false;
    if (((DAT_145aa4388->state.weaponFlags >> 1) & 7) != 3)
      DAT_145aa4388->Draw(true);
    break;
  case CommitTargets: {
    DAT_1459da218->ForceReleaseHeldStateHandlers();
    DAT_145aa4388->StopAttack(DAT_1436e000c);
    ProcessLists *lists = DAT_1458cee98;
    for (unsigned i = 0; i < lists->HighActorHandleArray.size; ++i) {
      BSPointerHandleSmartPointer<Actor> actor(
          static_cast<ActorHandle *>(lists->HighActorHandleArray.data)[i]);
      if (actor.ptr)
        ActorSounds::StopAllLoopingFireSounds(*actor.ptr);
    }
    UIUtils::KillScreenEffects();
    break;
  }
  case RestoreFirstPerson:
    DAT_145ac64f0->QueueShow1stPerson(!bCullFirstPerson);
    break;
  case ExitTargeting:
    if (DAT_1458def90)
      DAT_1458def90->methods->SetAppCulled(DAT_1458def90, bCullBloodSplatter);
    DAT_1458ceb28->SetEnabled(true);
    DAT_1458ceb28->bAdjustFOV = true;
    DAT_1458ceb28->fWorldFOV = fWorldFOV;
    SendHUDMessage::SetForceShowMeter(static_cast<HUDMeterType>(4), false);
    SendHUDMessage::SetForceShowMeter(static_cast<HUDMeterType>(0), false);
    SendHUDMessage::SetForceShowMeter(static_cast<HUDMeterType>(2), false);
    SendHUDMessage::SetForceShowMeter(static_cast<HUDMeterType>(1), false);
    DAT_145aa4388->flags |= 1;
    DAT_145aa4388->flags |= 2;
    DAT_145aa4388->state.methods->SetInIronSightsImpl(&DAT_145aa4388->state,
                                                      false);
    {
      Actor *player = DAT_145aa4388;
      ActorValueInfo &info =
          *BSTSingletonImplicit<ActorValue>::QInstance().pAP_RATE_MULT;
      player->values.SetBaseActorValue(info, fActionPointRestoreMult);
    }
    break;
  }
}
}   // namespace f4m_140bd5860
