// src/f4staging/f4blk_140880000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x14088f360
namespace f4m_14088f360 {
class TESObjectCELL;
class BGSEquipIndex {
public:
  unsigned uiIndex;
  BGSEquipIndex(const BGSEquipIndex &r) throw() : uiIndex(r.uiIndex) {}
};

class BSFixedString;

class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
  const unsigned *Raw() const { return &this->value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
class ActorState {
public:
  virtual ~ActorState() throw();
  unsigned stateFlags1, stateFlags2;
  unsigned GetStance() const { return (stateFlags2 >> 11) & 7; }
  unsigned GetGunState() const { return (stateFlags2 >> 14) & 0xf; }
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x128 - 0xc0];
  ActorState state;
  bool IsAttacking(BGSEquipIndex aEquipIndex) const throw();
  bool IsMovementAnimationDriven() const throw();
  float GetAmmoClipPercentage(BGSEquipIndex aEquipIndex) const throw();
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle DAT_1438cce04;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

struct AITimeStamp {
  float fTime;
};
class CombatState {
public:
  void FUN_14108cd30() throw();
};
struct CombatController {
  char state[0x48];
  CombatState *pCombatState;
  char state50[0x68 - 0x50];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stack[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
static inline CombatController *CurrentController() throw() {
  return DAT_146a8c8f0->pController->pCombatController;
}

class TESObjectWEAP {
public:
  class InstanceData {
  public:
    char data[0x110];
    unsigned flags;
    bool GetFlag(unsigned bit) const { return (flags >> bit) & 1; }
  };
  char formData[0x198];
  InstanceData weaponData;
};
template <class T> class BGSObjectInstanceT {
public:
  T *pObject;
  typename T::InstanceData *pInstanceData;
  bool GetFlag(unsigned bit) const { return pInstanceData ? pInstanceData->GetFlag(bit) : pObject->weaponData.GetFlag(bit); }
  int GetFireType() const {
    if (GetFlag(15))
      return 1;
    return GetFlag(11) ? 2 : 0;
  }
};
template <class T> class CombatBehaviorContext {
public:
  static T *GetContext() throw();
};
class CombatProjectileAimController {
public:
  void FUN_140ff2e50() throw();
};
class ActionInput {
public:
  struct Data {
    unsigned value;
    Data(BGSEquipIndex i) throw() : value(i.uiIndex) {}
  };
};
class CombatAnimation {
public:
  enum ANIM {};
  static bool FUN_140ffa0d0(Actor *apActor, ANIM aeAnim, ActionInput::Data aActionData) throw();
};
class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun> {
public:
  float TargetUpdateTimer[2];
  float GunStateUpdateTimer[2];
  NiPointer<CombatProjectileAimController> *spAimController, *spSuppressionAimController;
  CombatProjectileAimController *pCurrentAimController;
  BGSObjectInstanceT<TESObjectWEAP> Weapon;
  BGSEquipIndex EquipIndex;
  bool StartFiring();
};

// src: PC_PDB_2019 0x14088f360
bool CombatBehaviorContextGun::StartFiring() {
  ActorRef spattacker(CurrentController()->Attacker());
  int eanim;
  int etype = Weapon.GetFireType();
  if (etype == 1)
    eanim = Weapon.GetFlag(9) ? 0x11 : 0xf;
  else
    eanim = etype == 0 ? 0xe : 0x13;
  bool bstarted = CombatAnimation::FUN_140ffa0d0(spattacker.actor, static_cast<CombatAnimation::ANIM>(eanim),
                                                 ActionInput::Data(EquipIndex));
  if (bstarted && pCurrentAimController) {
    CurrentController()->pCombatState->FUN_14108cd30();
    pCurrentAimController->FUN_140ff2e50();
  }
  return bstarted;
}
}   // namespace f4m_14088f360

// @f4 0x14088f500
namespace f4m_14088f500 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

// src: PC_PDB_2019 (ATTACK_STATE_ENUM; the bow states assumed)
enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_BOW_ATTACHED = 8,
    ATTACK_STATE_BOW_DRAWN = 9,
    ATTACK_STATE_BOW_RELEASING = 10
};

// src: PC_PDB_2019 (Actor: its BSHandleRefObject at 0x20)
class Actor
{
public:
    __declspec(noalias) ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex aEquipIndex) const throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

extern const BSPointerHandle<Actor> DAT_1438cce04;   // the invalid actor handle

// A combat actor given either directly or by its handle (the handle only when there is no pointer).
struct CombatTargetPtrProxy
{
    CombatTargetPtrProxy(Actor* apActor, BSPointerHandle<Actor> ahActor) : pActor(apActor), hActor(apActor ? DAT_1438cce04 : ahActor) {}

    Actor* pActor;
    BSPointerHandle<Actor> hActor;
};

// The actor of a proxy, held for the scope.
class CombatTargetPtr
{
public:
    explicit CombatTargetPtr(const CombatTargetPtrProxy& arProxy)
    {
        if (arProxy.hActor.kHandle.uiBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arProxy.hActor, spActor);
            pActor = spActor;
        }
        else
            pActor = arProxy.pActor;
    }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// src: PC_PDB_2019 (CombatController: the attacker handle at 0x68, the cached attacker at 0x178)
class CombatController
{
public:
    CombatTargetPtrProxy GetAttacker() const { return CombatTargetPtrProxy(pCachedAttacker, hAttacker); }

    char cControllerData[0x68];
    BSPointerHandle<Actor> hAttacker;       // 0x68
    char cControllerData2[0x178 - 0x6c];
    Actor* pCachedAttacker;                 // 0x178
};

// src: PC_PDB_2019 (the behavior tree's current context; its controller at 0x68)
struct CombatBehaviorTreeContext
{
    char cData[0x68];
    CombatController* pController;          // 0x68
};

// src: PC_PDB_2019 (CombatBehaviorThread: the tree context at 0x158)
struct CombatBehaviorThread
{
    char cData[0x158];
    CombatBehaviorTreeContext* pContext;    // 0x158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;   // the thread's current combat behavior thread



namespace ActionInput
{
    // The data an action input carries (here the equip slot it acts with).  src: PC_PDB_2019 (ActionInput::Data)
    struct Data
    {
        Data(const BGSEquipIndex& aIndex) : kEquipIndex(aIndex) {}

        BGSEquipIndex kEquipIndex;
    };
}

// src: PC_PDB_2019 (CombatAnimation::Execute)
class CombatAnimation
{
public:
    enum ANIM
    {
        ANIM_STOP_FIRING = 16
    };

    __declspec(noalias) static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data aData) throw();
};

// src: PC_PDB_2019 (CombatProjectileAimController::StopFiring)
class CombatProjectileAimController
{
public:
    void StopFiring() throw();
};

// src: PC_PDB_2019 (CombatBehaviorContextGun, 64 bytes: pCurrentAimController at 0x20, EquipIndex at 0x38)
class CombatBehaviorContextGun
{
public:
    enum ATTACK_TYPE
    {
        ATTACK_TYPE_NONE = 0
    };

    __declspec(noalias) ATTACK_TYPE GetAttackType() const throw();
    void StopFiring();

    char cContextData[0x20];
    CombatProjectileAimController* pCurrentAimController;   // 0x20
    char cContextData28[0x38 - 0x28];
    BGSEquipIndex EquipIndex;                               // 0x38
};

// Plays the attacker's stop-firing animation when it has an attack type, then stops the current aim controller firing.
// src: PC_PDB_2019 0x14088f500
void CombatBehaviorContextGun::StopFiring()
{
    CombatTargetPtr spattacker(DAT_146a8c8f0->pContext->pController->GetAttacker());
    if (spattacker.pActor)
    {
        if (GetAttackType() != ATTACK_TYPE_NONE)
            CombatAnimation::Execute(spattacker.pActor, CombatAnimation::ANIM_STOP_FIRING, EquipIndex);
        if (pCurrentAimController)
            pCurrentAimController->StopFiring();
    }
}
}   // namespace f4m_14088f500

// @f4 0x14088f600
namespace f4m_14088f600 {
// src: PC_PDB_2019 0x14088f600
// CombatBehaviorContextGun::StartCharge: plays the combat charge animation (CombatAnimation 0x12) for the weapon in
// this context's equip slot on the thread's current combat attacker.

// src: RTTI (BSHandleRefObject: NiRefObject whose low 10 count bits are the reference count)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();

    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long refCount;  // 08
};

// src: RTTI (Actor; its BSHandleRefObject base sits at +0x20)
class Actor
{
public:
    void* vtable;                  // 00
    void* formData[3];             // 08
    BSHandleRefObject handleRef;   // 20
};

// src: PC_PDB_2019 (BSPointerHandle<Actor>)
struct ActorHandle
{
    ActorHandle(const ActorHandle& rhs) : handle(rhs.handle) {}
    operator bool() const { return handle != 0; }

    uint32_t handle;
};

extern const ActorHandle DAT_1438cce04;   // the empty handle

// src: PC_PDB_2019 (NiPointer<Actor>, released through the handle ref count)
struct ActorPtr
{
    ActorPtr() throw() : ptr(0) {}
    ActorPtr& operator=(ActorPtr&& rhs) throw() { Actor* p = rhs.ptr; rhs.ptr = 0; ptr = p; return *this; }
    ~ActorPtr() throw()
    {
        if (ptr)
            ptr->handleRef.DecRefCount();
    }

    Actor* ptr;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer)
bool FUN_140023870(const ActorHandle& ahHandle, ActorPtr& aspSmartPointerOut) throw();

// Reasoned: a cached actor pointer, or the handle to look it up through when nothing is cached.
struct CachedActorReference
{
    CachedActorReference(Actor* apActor, ActorHandle ahActor) : pActor(apActor), hActor(apActor ? DAT_1438cce04 : ahActor) {}

    Actor* pActor;          // 00
    ActorHandle hActor;     // 08
};

// Reasoned: resolves a CachedActorReference: the looked-up actor (kept alive) or the cached one.
struct ActorLookup
{
    ActorLookup(const CachedActorReference& arReference)
    {
        if (arReference.hActor) {
            FUN_140023870(arReference.hActor, spActor);
            pActor = spActor.ptr;
        } else {
            pActor = arReference.pActor;
        }
    }

    ActorPtr spActor;   // 00
    Actor* pActor;      // 08
};

// Reasoned: keeps the actor of a CachedActorReference alive while it is used.
struct ActorReferenceLock
{
    ActorReferenceLock(const CachedActorReference& arReference)
    {
        ActorLookup lookup(arReference);
        pActor = lookup.pActor;
        spActor = static_cast<ActorPtr&&>(lookup.spActor);
    }

    ActorPtr spActor;   // 00
    Actor* pActor;      // 08
};

// Reasoned: the combat controller of the actor whose behavior tree runs on this thread.
struct CombatController
{
    CachedActorReference GetAttacker() const { return CachedActorReference(pAttacker, hAttacker); }

    char unk000[0x68];
    ActorHandle hAttacker;      // 068
    char unk06c[0x178 - 0x6c];
    Actor* pAttacker;           // 178
};

struct CombatBehaviorTreeData
{
    char unk00[0x68];
    CombatController* pCombatController;   // 68
};

struct CombatBehaviorThread
{
    char unk000[0x158];
    CombatBehaviorTreeData* pTreeData;     // 158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;   // the thread's current behavior-tree run

// src: PC_PDB_2019 (BGSEquipIndex)
struct BGSEquipIndex
{
    unsigned int uiIndex;
};

// src: PC_PDB_2019 (ActionInput::Data)
class ActionInput
{
public:
    struct Data
    {
        union
        {
            float fData;
            int iData;
            unsigned int uiData;
        };
    };
};

// src: PC_PDB_2019 (CombatAnimation::Execute)
class CombatAnimation
{
public:
    enum ANIM
    {
        ANIM_CHARGE = 0x12
    };

    static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data aData) throw();
};

class CombatBehaviorContextGun
{
public:
    bool StartCharge() throw();

    char unk00[0x38];
    BGSEquipIndex EquipIndex;   // 38
};

bool CombatBehaviorContextGun::StartCharge() throw()
{
    ActorReferenceLock spattacker(DAT_146a8c8f0->pTreeData->pCombatController->GetAttacker());
    ActionInput::Data data;
    data.uiData = EquipIndex.uiIndex;
    ActionInput::Data& rData = data;   // passed on through a reference, which keeps data in memory
    return CombatAnimation::Execute(spattacker.pActor, CombatAnimation::ANIM_CHARGE, rData);
}
}   // namespace f4m_14088f600

// @f4 0x14088fd20
namespace f4m_14088fd20 {
extern "C" void FUN_140fef510(void* self);

struct FUN_14088fd20_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

extern "C" void FUN_14088fd20(FUN_14088fd20_Struct* self)
{
    void* p10 = self->unk10;
    if (p10 != nullptr && self->unk18 != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p10) + 0x34) &= 0xFFFFBFFFU;
        void* p18 = self->unk18;
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p18) + 0x34) |= 2U;
        FUN_140fef510(p18);
        self->unk20 = self->unk10;
    }
}
}   // namespace f4m_14088fd20

// @f4 0x14088fd90
namespace f4m_14088fd90 {
class CombatState {
public:
    char precedingStateData[0x26];
    bool targetDetected;
};

class CombatController {
public:
    char precedingControllerData[0x48];
    CombatState* state;
};

class CombatBehaviorController {
public:
    char precedingControllerData[0x68];
    CombatController* combatController;
};

class CombatBehaviorThread {
public:
    char precedingThreadData[0x158];
    CombatBehaviorController* behaviorController;
};

extern "C" __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class ActorStance;
class NiPoint3;
class TESObjectREFR;
class NiAVObject;

class CombatProjectileAimController {
public:
    virtual ~CombatProjectileAimController();
    virtual void DeleteThis();
    virtual unsigned GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer*) const;
    virtual void LoadGame(BGSLoadGameBuffer*);
    virtual bool CheckAim(float tolerance);
    virtual bool CheckAim(const NiPoint3&);
    virtual bool CheckAim(const NiPoint3&, const NiPoint3&);
    virtual bool CheckAim(const ActorStance&, TESObjectREFR&);
    virtual bool CheckAim(const ActorStance&, TESObjectREFR&, const NiPoint3&);
    virtual bool CheckAim(const ActorStance&, const NiPoint3&, TESObjectREFR&);

    bool CheckRange();
};

class CombatBehaviorContextGun {
public:
    bool ShouldStartSuppression() const;
    float CalcSuppressiveFireTime() const;

private:
    float firingTimes[4];
    CombatProjectileAimController* aimController;
    CombatProjectileAimController* suppressionAimController;
    CombatProjectileAimController* currentAimController;
};

// src: PC_PDB_2019 0x14088fd90
bool CombatBehaviorContextGun::ShouldStartSuppression() const
{
    return suppressionAimController && currentAimController == aimController &&
           !DAT_146a8c8f0->behaviorController->combatController->state->targetDetected &&
           CalcSuppressiveFireTime() > 0.0f && suppressionAimController->CheckRange() &&
           suppressionAimController->CheckAim(45.0f);
}
}   // namespace f4m_14088fd90

// @f4 0x14088fe30
namespace f4m_14088fe30 {
class CombatState
{
public:
    char precedingStateData[0x26];
    bool targetDetected;
};

class CombatController
{
public:
    char precedingControllerData[0x48];
    CombatState* state;
};

class CombatBehaviorController
{
public:
    char precedingControllerData[0x68];
    CombatController* combatController;
};

class CombatBehaviorThread
{
public:
    char precedingThreadData[0x158];
    CombatBehaviorController* behaviorController;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatProjectileAimController
{
public:
    bool CheckRange();
    bool CheckAim(float tolerance) { return vtable->checkAim(this, tolerance); }

private:
    struct VTable
    {
        void* precedingMethods[0x50 / sizeof(void*)];
        bool (*checkAim)(CombatProjectileAimController*, float);
    };
    const VTable* vtable;
};

class CombatBehaviorContextGun
{
public:
    bool ShouldStopSuppression() const;

private:
    float firingTimes[4];
    CombatProjectileAimController* aimController;
    CombatProjectileAimController* suppressionAimController;
    CombatProjectileAimController* currentAimController;
};

// src: PC_PDB_2019 0x14088fe30
bool CombatBehaviorContextGun::ShouldStopSuppression() const
{
    return currentAimController != aimController &&
           DAT_146a8c8f0->behaviorController->combatController->state->targetDetected &&
           aimController->CheckRange() && aimController->CheckAim(30.0f);
}
}   // namespace f4m_14088fe30
