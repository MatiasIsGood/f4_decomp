// src/f4staging/f4blk_140fc0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "Actor.h"
#include "ActorValue.h"
#include "NiPointer.h"

// @f4 0x140fc1290
namespace f4m_140fc1290 {
class ActorValueInfo;
class TBO_InstanceData {
public:
  struct Methods {
    void (*destroy)(TBO_InstanceData *, unsigned);
  } *methods;
  long references;
  void Release() throw() {
    if (!_InterlockedDecrement(&references))
      methods->destroy(this, 1);
  }
};
class TESForm {
public:
  virtual ~TESForm();
  char identity[0x12];
  unsigned char formType;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *) throw();
  ~BGSObjectInstance() throw() {
    if (spInstanceData)
      spInstanceData->Release();
  }
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  long references;
  void Release() throw() {
    unsigned count = _InterlockedDecrement(&references);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
struct ActorValueOwner {
  struct Methods {
    void *first;
    float (*GetValue)(ActorValueOwner *, const ActorValueInfo &);
  } *methods;
  float Value(const ActorValueInfo &info) throw() {
    return methods->GetValue(this, info);
  }
};
struct ActorState {
  struct Methods {
    void *other[4];
    bool (*Check)(ActorState *);
  } *methods;
  bool Check() throw() { return methods->Check(this); }
};
struct CombatController {
  char state[0x88];
  float lastCombatTime;
};
struct CombatGroup {
  char state[0x98];
  unsigned targetCount;
  char data[0x110 - 0x9c];
  unsigned detectedCount;
};
struct TESRace {
  char raceData[0x1d8];
  unsigned flags;
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
class Actor : public TESForm, public BSHandleRefObject {
public:
  struct Methods {
    void *refMethods[192];
    bool (*IsDead)(Actor *, bool);
    void *actorMethods[49];
    CombatGroup *(*GetCombatGroup)(Actor *);
  };
  char refData[0x58 - 0x30];
  ActorValueOwner avOwner;
  char refState[0x110 - 0x60];
  ActorState state;
  char actorState[0x328 - 0x118];
  CombatController *combatController;
  char processData[0x418 - 0x330];
  TESRace *pRace;
  bool IsDead(bool check) throw() {
    return (*reinterpret_cast<Methods **>(this))->IsDead(this, check);
  }
  CombatGroup *GetCombatGroup() throw() {
    return (*reinterpret_cast<Methods **>(this))->GetCombatGroup(this);
  }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->Release();
  }
  __forceinline NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        _InterlockedIncrement(&apObject->references);
      m_pObject = apObject;
      if (pOld)
        pOld->Release();
    }
    return *this;
  }
  __forceinline NiPointer &operator=(const NiPointer &arPointer) {
    return *this = arPointer.m_pObject;
  }
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
};
template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {};
template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    DAT_1438cd030[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.m_pObject->references) >>
         11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(BSPointerHandle<T> aHandle) throw() {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle,
                                                                       *this);
  }
};
typedef BSPointerHandle<Actor> ActorHandle;
class TESObjectWEAP {
public:
  char data[0x2cf];
  unsigned char type;
};
struct WeaponInstance {
  TESObjectWEAP *pObject;
  TBO_InstanceData *spInstanceData;
};
struct VATSCommand {
  char data[0x118];
  float damageMult;
  char target[6];
  unsigned char flags;
};
class ActorValue {
public:
  char values[0x48];
  ActorValueInfo *attackDamageMult;
};
class HitData {
  char ImpactData[0x40];
  ActorHandle hAggressor, hTarget;
  char sourceAndAttack[0x10];
  WeaponInstance Weapon;
  void *pCriticalEffect, *pHitEffect;
  VATSCommand *spVATSCommand;
  void *pAmmo, *pDamageTypesA;
  float fHealthDamage, fTotalDamage, fPhysicalDamage, fTargetedLimbDamage;
  float fPercentBlocked, fResistedPhysicalDamage, fResistedTypedDamage;
  unsigned eStagger;
  float fSneakAttackBonus, fBonusHealthDamageMult, fPushBack, fReflectedDamage,
      fCriticalDamageMult;
  unsigned uiFlags;
  bool TestFlag(unsigned bit) const { return (uiFlags >> bit) & 1; }
  void AdjustAttackDamage();
};

extern bool FUN_140560d00(int, Actor *, ...) throw();
extern bool FUN_1400243e0(const Actor *) throw();
extern bool FUN_140dff960(const Actor *, Actor *) throw();
extern int FUN_140daa580(Actor *, Actor *, int) throw();
extern float FUN_14034d040(const TESObjectWEAP *) throw();
extern bool FUN_140e03e20(const Actor *) throw();
extern ActorValue &FUN_14006b1f0() throw();
extern unsigned FUN_140661790(const Actor &) throw();
extern Actor *DAT_1459d6fd0;
extern float DAT_145ac7a08, DAT_1437282e0, DAT_143728418, DAT_143728340,
    DAT_143728328;

// src: PC_PDB_2019 0x140fc1290
void HitData::AdjustAttackDamage() {
  BSPointerHandleSmartPointer<Actor> sptarget(hTarget);
  BSPointerHandleSmartPointer<Actor> spaggressor(hAggressor);
  Actor *target = sptarget.m_pObject;
  if (target && target->state.Check() && !TestFlag(14))
    return;
  Actor *aggressor = spaggressor.m_pObject;
  BGSObjectInstance aggressorInstance(aggressor, 0);
  BGSObjectInstance targetInstance(target, 0);
  if (aggressor &&
      !(TestFlag(18) && Weapon.pObject && Weapon.pObject->type == 9)) {
    FUN_140560d00(35, aggressor, &Weapon, &targetInstance, &fHealthDamage);
    FUN_140560d00(35, aggressor, &Weapon, &targetInstance, &fPhysicalDamage);
  }
  if (target) {
    FUN_140560d00(36, target, &aggressorInstance, &Weapon, &fHealthDamage);
    FUN_140560d00(36, target, &aggressorInstance, &Weapon, &fPhysicalDamage);
    if (TestFlag(19)) {
      FUN_140560d00(45, aggressor, &Weapon, &targetInstance, &fHealthDamage);
      FUN_140560d00(45, aggressor, &Weapon, &targetInstance, &fPhysicalDamage);
    }
  }
  if (!TestFlag(12) && !TestFlag(14) && !TestFlag(20) && aggressor &&
      aggressor == DAT_1459d6fd0 && target &&
      (target->formType == 0x41 ? target : 0) && !target->IsDead(false) &&
      FUN_1400243e0(aggressor)) {
    CombatController *controller = target->combatController;
    CombatGroup *group = target->GetCombatGroup();
    bool hasTargets = group && group->targetCount > 0;
    bool inCombat =
        controller &&
        DAT_145ac7a08 - controller->lastCombatTime >= DAT_1437282e0 &&
        FUN_140dff960(target, aggressor);
    if (hasTargets || !inCombat ||
        (group && !(group->detectedCount > 0u) &&
         FUN_140daa580(target, aggressor, 1) <= 0)) {
      bool ranged = Weapon.pObject && Weapon.pObject->type >= 7 &&
                    Weapon.pObject->type <= 9;
      if ((hasTargets && inCombat && !ranged) ||
          (spVATSCommand && (spVATSCommand->flags & 0x20)) ||
          FUN_140daa580(target, aggressor, 3) <= 0) {
        fSneakAttackBonus =
            Weapon.pObject ? FUN_14034d040(Weapon.pObject) : 1.0f;
        FUN_140560d00(18, aggressor, &Weapon, &targetInstance,
                      &fSneakAttackBonus);
        fHealthDamage *= fSneakAttackBonus;
        fPhysicalDamage *= fSneakAttackBonus;
        if (fSneakAttackBonus > 1.0f)
          uiFlags |= 0x800;
      }
    }
  }
  float mult = 1.0f;
  if (target && FUN_140e03e20(target) && !TestFlag(14))
    mult = DAT_143728418;
  if (aggressor) {
    ActorValueOwner &owner = aggressor->avOwner;
    mult *= owner.Value(*FUN_14006b1f0().attackDamageMult);
  }
  if (TestFlag(18) && aggressor && aggressor->pRace->HasFlag(19)) {
    unsigned count = FUN_140661790(*aggressor);
    mult *= count > 1 ? DAT_143728340 : count ? DAT_143728328 : 1.0f;
  }
  if (spVATSCommand)
    mult *= spVATSCommand->damageMult;
  mult *= fBonusHealthDamageMult;
  fHealthDamage *= mult;
  fPhysicalDamage *= mult;
}
}   // namespace f4m_140fc1290

// @f4 0x140fc17e0
namespace f4m_140fc17e0 {
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
class HandleManager;

struct ActorHandleEntry {
    unsigned int flags;
    BSHandleRefObject* reference;
};
extern "C" ActorHandleEntry DAT_1438cd030[];

template<class T, class Manager>
class BSPointerHandleManagerInterface {
    static const unsigned indexMask = 0x1fffff;
    static const unsigned ageMask = 0x3e00000;
    static const unsigned activeMask = 0x4000000;

    static bool Valid(const ActorHandleEntry& entry, const NiPointer<T>& pointer,
                      const unsigned int index, unsigned int age)
    {
        return (entry.flags & activeMask) && (entry.flags & ageMask) == age &&
               (pointer->m_uiRefCount >> 11) == index;
    }

public:
    // src: PC_PDB_2019 0x140023870
    // Reading a const handle leaves stale handles intact.
    static bool GetSmartPointer(const ActorHandle& handle, NiPointer<T>& pointer)
    {
        if (handle.iBits) {
            const unsigned int index = handle.iBits & indexMask;
            const unsigned int age = handle.iBits & ageMask;
            ActorHandleEntry& entry = DAT_1438cd030[index];
            pointer = static_cast<T*>(entry.reference);
            if (!Valid(entry, pointer, index, age))
                pointer = 0;
        } else {
            pointer = 0;
        }
        return pointer != 0;
    }

    // A mutable handle is cleared if its slot has been recycled.
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(ActorHandle& handle, NiPointer<T>& pointer)
    {
        if (handle.iBits) {
            const unsigned int index = handle.iBits & indexMask;
            const unsigned int age = handle.iBits & ageMask;
            ActorHandleEntry& entry = DAT_1438cd030[index];
            pointer = static_cast<T*>(entry.reference);
            if (!Valid(entry, pointer, index, age)) {
                handle.iBits = 0;
                pointer = 0;
            }
        } else {
            pointer = 0;
        }
        return pointer != 0;
    }
};

typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandleManager;

class TESObjectWEAP;

template<class T>
class BGSObjectInstanceT {
public:
    T* object;
    void* instanceData;
};

// These fields are not yet exposed by the shared headers.
static inline ActorValue::AVType GetValueType(const ActorValueInfo* info)
{
    return *reinterpret_cast<const ActorValue::AVType*>(reinterpret_cast<const unsigned char*>(info) + 0x170);
}

namespace BGSBodyPartDefs {
enum LIMB_ENUM { kNone = -1, kTorso = 0 };
}

class BGSBodyPart {
public:
    enum Flag { kExplodable = 8, kChanceIsAbsolute = 64 };

    ActorValueInfo* Condition() const
    {
        return *reinterpret_cast<ActorValueInfo* const*>(reinterpret_cast<const unsigned char*>(this) + 0x100);
    }
    unsigned char Flags() const { return reinterpret_cast<const unsigned char*>(this)[0x114]; }
    unsigned char ExplosionChance() const { return reinterpret_cast<const unsigned char*>(this)[0x118]; }
};

class BGSBodyPartData {
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM limb) const;
};

class CombatFormulas {
public:
    static void CheckDismemberOrExplode(Actor* target, const BGSObjectInstanceT<TESObjectWEAP>& weapon,
        int chance, int, int, bool absolute, float scale, bool& dismember, bool& explode);
};

// The shared Actor and TESObjectREFR declarations lack these members.
// src: PC_PDB_2019 Actor::GetBodyPartData
extern "C" BGSBodyPartData* Actor_GetBodyPartData_FUN_140d6fdc0(const Actor* target);
// src: PC_PDB_2019 Actor::DifficultyLevelAdjustHealthModifier
extern "C" float Actor_DifficultyLevelAdjustHealthModifier_FUN_140d8cd20(Actor* target, float damage);
// src: PC_PDB_2019 TESObjectREFR::pPlayerRefr
extern "C" TESObjectREFR* pPlayerRefr_DAT_1459d6fd0;

namespace {
// The shared virtual declarations lack signatures for these two slots.
bool IsInvulnerable(const MagicTarget* target)
{
    typedef bool (*Query)(const MagicTarget*);
    return (*reinterpret_cast<const Query* const*>(target))[4](target);
}

Actor* AsActor(TESForm* form)
{
    return form->cFormType == 0x41 ? static_cast<Actor*>(form) : 0;
}

bool IsDead(const Actor* actor)
{
    typedef bool (*Query)(const Actor*, bool);
    return (*reinterpret_cast<const Query* const*>(actor))[192](actor, false);
}
}

class BGSAttackData;
class SpellItem;
class TESAmmo;
class VATSCommand;

static inline const ActorValueInfo& BloodyMess() { return *ActorValue::QInstance().pBLOODY_MESS; }

// src: PC_PDB_2019 HitData
class HitData {
    enum Flag { kFatal = 0x20, kDismember = 0x40, kExplode = 0x80, kCripple = 0x100 };
    bool SkipOutcome() const { return (uiFlags >> 14) & 1; }

    __declspec(align(16)) unsigned char ImpactData[0x40];   // DamageImpactData
    ActorHandle hAggressor;
    ActorHandle hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSourceRef;
    NiPointer<BGSAttackData> spAttackData;
    BGSObjectInstanceT<TESObjectWEAP> Weapon;
    SpellItem* pCriticalEffect;
    SpellItem* pHitEffect;
    VATSCommand* spVATSCommand;   // BSTSmartPointer storage
    const TESAmmo* pAmmo;
    void* pDamageTypesA;
    float fHealthDamage;
    float fTotalDamage;
    float fPhysicalDamage;
    float fTargetedLimbDamage;
    float fPercentBlocked;
    float fResistedPhysicalDamage;
    float fResistedTypedDamage;
    unsigned int eStagger;
    float fSneakAttackBonus;
    float fBonusHealthDamageMult;
    float fPushBack;
    float fReflectedDamage;
    float fCriticalDamageMult;
    unsigned int uiFlags;
    unsigned int EquipIndex;
    unsigned int uiMaterial;
    BGSBodyPartDefs::LIMB_ENUM eDamageLimb;

    void DetermineOutcome();
};

static_assert(sizeof(HitData) == 0xe0, "HitData size");
static_assert(sizeof(ActorHandleEntry) == 16, "Handle table stride");

// src: PC_PDB_2019 0x140fc17e0
void HitData::DetermineOutcome()
{
    // The target lookup leaves the recorded hit handle unchanged.
    const ActorHandle targetHandle = hTarget;
    NiPointer<Actor> sptarget;
    ActorHandleManager::GetSmartPointer(targetHandle, sptarget);
    if (!sptarget || !AsActor(sptarget) || SkipOutcome() || IsInvulnerable(sptarget))
        return;

    bool absolute = false;
    bool alwaysExplode = false;
    int chance = 0;

    if (eDamageLimb != BGSBodyPartDefs::kNone) {
        BGSBodyPartData* parts = Actor_GetBodyPartData_FUN_140d6fdc0(sptarget);
        if (parts) {
            BGSBodyPart* part = parts->GetBodyPart(eDamageLimb);
            if (part) {
                const unsigned char flags = part->Flags();
                if (flags & BGSBodyPart::kExplodable) {
                    chance = part->ExplosionChance();
                    absolute = (flags & BGSBodyPart::kChanceIsAbsolute) != 0;
                    alwaysExplode = absolute && chance >= 100;
                }
                ActorValueInfo* condition = part->Condition();
                if (condition && GetValueType(condition) == static_cast<ActorValue::AVType>(5)) {
                    const float value = sptarget->GetActorValue(*condition);
                    if (value > 0.0f && !(value - fTargetedLimbDamage > 0.0f))
                        uiFlags |= kCripple;
                }
            }
        }
    }

    const ActorValueInfo& healthInfo = *ActorValue::QInstance().pHEALTH;
    const float health = sptarget->GetActorValue(healthInfo);
    NiPointer<Actor> spaggressor;
    ActorHandleManager::GetSmartPointer(hAggressor, spaggressor);

    const float damage =
        sptarget == pPlayerRefr_DAT_1459d6fd0 || (spaggressor && spaggressor == pPlayerRefr_DAT_1459d6fd0)
            ? Actor_DifficultyLevelAdjustHealthModifier_FUN_140d8cd20(sptarget, fHealthDamage)
            : fHealthDamage;

    // A positive remainder still requires an explicit death check.
    if (!(health - damage > 0.0f) || IsDead(sptarget)) {
        uiFlags |= kFatal;
        // Torso hits need Bloody Mess unless the explosion is guaranteed.
        if (eDamageLimb != BGSBodyPartDefs::kNone &&
            (alwaysExplode || eDamageLimb != BGSBodyPartDefs::kTorso ||
             (spaggressor && spaggressor->GetActorValue(BloodyMess()) > 0.0f))) {
            bool bdismember = false;
            bool bexplode = alwaysExplode;
            if (!alwaysExplode)
                CombatFormulas::CheckDismemberOrExplode(
                    sptarget, Weapon, chance, 0, 0, absolute, 1.0f, bdismember, bexplode);
            if (bdismember)
                uiFlags |= kDismember;
            if (bexplode)
                uiFlags |= kExplode;
        }
    }
}
}   // namespace f4m_140fc17e0
