// src/f4staging/f4blk_140fe0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <new>

// @f4 0x140fe55d0
namespace f4m_140fe55d0 {
class TESForm;
class TESObjectWEAP;
class TESAmmo;
class SpellItem;
class NiAVObject;
class Projectile;
class BSLight;
class TESIdleForm;
class VATSCameraContext;
class VATSCommand;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess

    long uiRefCount;   // +0x08
};

class BSHandleRefObject : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BSIntrusiveRefCounted
{
public:
    void IncRef() { _InterlockedIncrement(&uiRefCount); }   // name is a guess
    long DecRef() { return _InterlockedDecrement(&uiRefCount); }   // name is a guess

    volatile long uiRefCount;   // +0x00, name is a guess
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr) { apPtr->IncRef(); }
    static void Release(T* apPtr);
};

template <class T>
void BSTSmartPointerIntrusiveRefCount<T>::Release(T* apPtr)
{
    if (apPtr && apPtr->DecRef() == 0)
        delete apPtr;
}

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }

    T* pPtr;
};

// The command keeps its own hit data, so its release is written in the command's unit.
template <>
void BSTSmartPointerIntrusiveRefCount<VATSCommand>::Release(VATSCommand* apPtr);

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

class BGSObjectInstance
{
public:
    BGSObjectInstance& operator=(const BGSObjectInstance& aRhs);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

class BGSEquipIndex
{
public:
    uint32_t uiIndex;   // name is a guess
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };

class TESForm
{
public:
    // Placeholders for virtual slots this function does not use (keep the slot offsets).
    virtual void Unused000(), Unused008(), Unused010(), Unused018(), Unused020(), Unused028();
    virtual void Unused030(), Unused038(), Unused040(), Unused048(), Unused050(), Unused058();
    virtual void Unused060(), Unused068(), Unused070(), Unused078(), Unused080(), Unused088();
    virtual void Unused090(), Unused098(), Unused0A0(), Unused0A8(), Unused0B0(), Unused0B8();
    virtual void Unused0C0(), Unused0C8(), Unused0D0(), Unused0D8(), Unused0E0(), Unused0E8();
    virtual void Unused0F0(), Unused0F8(), Unused100(), Unused108(), Unused110(), Unused118();
    virtual void Unused120(), Unused128(), Unused130(), Unused138(), Unused140(), Unused148();
    virtual void Unused150(), Unused158(), Unused160(), Unused168(), Unused170(), Unused178();
    virtual void Unused180(), Unused188(), Unused190(), Unused198(), Unused1A0(), Unused1A8();
    virtual void Unused1B0(), Unused1B8(), Unused1C0(), Unused1C8(), Unused1D0(), Unused1D8();
    virtual void Unused1E0(), Unused1E8(), Unused1F0(), Unused1F8(), Unused200(), Unused208();
    virtual void Unused210(), Unused218(), Unused220(), Unused228(), Unused230(), Unused238();
    virtual void Unused240(), Unused248();

    TESFileContainer SourceFiles;        // +0x08
    unsigned int iFormFlags;             // +0x10
    unsigned int iFormID;                // +0x14
    unsigned short sInGameFormFlags;     // +0x18
    unsigned char cFormType;             // +0x1A
};

class TESBoundObject : public TESForm
{
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // Placeholders for the TESObjectREFR virtual slots before IsDead (keep the slot offsets).
    virtual void Unused250(), Unused258(), Unused260(), Unused268(), Unused270(), Unused278();
    virtual void Unused280(), Unused288(), Unused290(), Unused298(), Unused2A0(), Unused2A8();
    virtual void Unused2B0(), Unused2B8(), Unused2C0(), Unused2C8(), Unused2D0(), Unused2D8();
    virtual void Unused2E0(), Unused2E8(), Unused2F0(), Unused2F8(), Unused300(), Unused308();
    virtual void Unused310(), Unused318(), Unused320(), Unused328(), Unused330(), Unused338();
    virtual void Unused340(), Unused348(), Unused350(), Unused358(), Unused360(), Unused368();
    virtual void Unused370(), Unused378(), Unused380(), Unused388(), Unused390(), Unused398();
    virtual void Unused3A0(), Unused3A8(), Unused3B0(), Unused3B8(), Unused3C0(), Unused3C8();
    virtual void Unused3D0(), Unused3D8(), Unused3E0(), Unused3E8(), Unused3F0(), Unused3F8();
    virtual void Unused400(), Unused408(), Unused410(), Unused418(), Unused420(), Unused428();
    virtual void Unused430(), Unused438(), Unused440(), Unused448(), Unused450(), Unused458();
    virtual void Unused460(), Unused468(), Unused470(), Unused478(), Unused480(), Unused488();
    virtual void Unused490(), Unused498(), Unused4A0(), Unused4A8(), Unused4B0(), Unused4B8();
    virtual void Unused4C0(), Unused4C8(), Unused4D0(), Unused4D8(), Unused4E0(), Unused4E8();
    virtual void Unused4F0(), Unused4F8(), Unused500(), Unused508(), Unused510(), Unused518();
    virtual void Unused520(), Unused528(), Unused530(), Unused538(), Unused540(), Unused548();
    virtual void Unused550(), Unused558(), Unused560(), Unused568(), Unused570(), Unused578();
    virtual void Unused580(), Unused588(), Unused590(), Unused598(), Unused5A0(), Unused5A8();
    virtual void Unused5B0(), Unused5B8(), Unused5C0(), Unused5C8(), Unused5D0(), Unused5D8();
    virtual void Unused5E0(), Unused5E8(), Unused5F0(), Unused5F8();
    virtual bool IsDead(bool abNotEssential) const;   // +0x600

    BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor : public TESObjectREFR
{
public:
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;
    void ApplySpell(SpellItem* apSpell, Actor* apCaster, TESBoundObject* apSource);
};

class PlayerCharacter;
extern PlayerCharacter* DAT_145aa4388;
class PlayerCharacter : public Actor
{
public:
    static PlayerCharacter* GetSingleton() { return DAT_145aa4388; }
};

class UI;
extern UI* DAT_1458d0898;
class UI
{
public:
    static UI* GetSingleton() { return DAT_1458d0898; }
    bool GetMenuOpen(const BSFixedString& arMenuName);
};

namespace InterfaceStrings
{
    const BSFixedString& QVATSMenu();
}

namespace ActionPoints
{
    enum Action
    {
        kActionUnknown12 = 12   // name unknown
    };
}

// Called by its address: ActionPoints::IsMeleeAttackAction.
bool FUN_140699530(ActionPoints::Action aeAction);
// Called by their addresses: `anonymous namespace'::IncreaseCriticalCharge and SpendCriticalCharge.
void FUN_140fe77b0();
void FUN_140fe7990();

// Three 16-byte vectors; only the layout matters here.
struct __declspec(align(16)) ImpactVector   // name is a guess
{
    float x;
    float y;
    float z;
    float w;
};

class bhkNPCollisionObject;
class BGSAttackData;

struct DamageImpactData
{
    ImpactVector unknown00;   // meaning unknown
    ImpactVector unknown10;   // meaning unknown
    ImpactVector unknown20;   // meaning unknown
    NiPointer<bhkNPCollisionObject> spCollisionObject;   // +0x30, name is a guess
};

typedef int STAGGER_MAGNITUDE;

namespace BGSBodyPartDefs
{
    typedef int LIMB_ENUM;
}

class HitData
{
public:
    DamageImpactData ImpactData;                       // +0x00
    BSPointerHandle<Actor> hAggressor;                 // +0x40
    BSPointerHandle<Actor> hTarget;                    // +0x44
    BSPointerHandle<TESObjectREFR> hSourceRef;         // +0x48
    NiPointer<BGSAttackData> spAttackData;             // +0x50
    BGSObjectInstanceT<TESObjectWEAP> Weapon;          // +0x58
    SpellItem* pCriticalEffect;                        // +0x68
    SpellItem* pHitEffect;                             // +0x70
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spVATSCommand;   // +0x78
    const TESAmmo* pAmmo;                              // +0x80
    void* pDamageTypesA;                               // +0x88, BSTArray of damage types (not used here)
    float fHealthDamage;                               // +0x90
    float fTotalDamage;                                // +0x94
    float fPhysicalDamage;                             // +0x98
    float fTargetedLimbDamage;                         // +0x9C
    float fPercentBlocked;                             // +0xA0
    float fResistedPhysicalDamage;                     // +0xA4
    float fResistedTypedDamage;                        // +0xA8
    STAGGER_MAGNITUDE eStagger;                        // +0xAC
    float fSneakAttackBonus;                           // +0xB0
    float fBonusHealthDamageMult;                      // +0xB4
    float fPushBack;                                   // +0xB8
    float fReflectedDamage;                            // +0xBC
    float fCriticalDamageMult;                         // +0xC0
    uint32_t uiFlags;                                  // +0xC4
    bool IsCritical() const { return (uiFlags >> 5) & 1; }
    BGSEquipIndex EquipIndex;                          // +0xC8
    uint32_t uiMaterial;                               // +0xCC
    BGSBodyPartDefs::LIMB_ENUM eDamageLimb;            // +0xD0
};

class VATSCommand : public BSIntrusiveRefCounted
{
public:
    VATSCommand();

    ActionPoints::Action eAction;                    // +0x004
    BSPointerHandle<TESObjectREFR> hTarget;          // +0x008
    BGSBodyPartDefs::LIMB_ENUM eLimb;                // +0x00C
    NiPointer<NiAVObject> spAimAtObj;                // +0x010
    HitData hitData;                                 // +0x020
    SpellItem* pMeleeImpactEffect;                   // +0x100
    float fActionPointCost;                          // +0x108
    float fMinActionTime;                            // +0x10C
    float fActionExecuteDelay;                       // +0x110
    float fFakeShotFrequency;                        // +0x114
    float fDamageMult;                               // +0x118
    unsigned int uiLoadedAmmoCount;                  // +0x11C
    unsigned char ucFireShots;                       // +0x120
    bool bStranger : 1;                              // +0x121
    bool bParalyzingPalm : 1;
    bool bLeftHandCast : 1;
    bool bExecuteAction : 1;
    bool bActionExecuteSuccess : 1;
    bool bNextShotCausesCritical : 1;
    bool bSpendCriticalCharge : 1;
    bool bAttackChanceHit : 1;
    bool bShotFired : 1;                             // +0x122
    bool bCriticalAttack : 1;
    bool bSyncedAnim : 1;
    bool bAttemptChain : 1;
    bool bAllowWarp : 1;
    bool bMeleeSneakAttack : 1;
};

namespace VATSUtils
{
    void StopCommandAction(const VATSCommand& arCommand, Actor& arActor);
}

class TESHitEvent
{
public:
    TESObjectREFR* GetTarget() const;
    TESObjectREFR* GetCause() const;

    HitData HitData;                       // +0x00
    NiPointer<TESObjectREFR> spTarget;     // +0xE0
    NiPointer<TESObjectREFR> spCause;      // +0xE8
    BSFixedString Material;                // +0xF0
    unsigned int uiSourceFormID;           // +0xF8
    unsigned int uiProjectileFormID;       // +0xFC
    bool bUsesHitData;                     // +0x100
};

enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0,   // names are guesses
    BSEventNotifyControl_Stop = 1
};

template <class Event> class BSTEventSource;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& arEvent, BSTEventSource<Event>* apSource);
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};

class WeaponFiredEvent;
class ProjectileBeginUpdateEvent;
class TESDeathEvent;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

extern SettingT<INISettingCollection> bVATSCriticalDeathPlayback;
extern UI* DAT_1458d0898;                  // UI::pinstanceS (unbound in the map)
extern BGSEquipIndex DAT_1458e2998;        // the default equip index
extern Actor* DAT_1459d6fd0;               // guess: the player actor
extern PlayerCharacter* DAT_145aa4388;     // the player character singleton

class VATS : public BSTSingletonSDM<VATS, BSTSingletonSDMOpStaticBuffer>,
             public BSTEventSink<WeaponFiredEvent>,
             public BSTEventSink<ProjectileBeginUpdateEvent>,
             public BSTEventSink<TESHitEvent>,
             public BSTEventSink<TESDeathEvent>
{
public:
    enum VATS_MODE_ENUM
    {
        kModeUnknown0 = 0   // values unknown
    };

    virtual BSEventNotifyControl ProcessEvent(const TESHitEvent& arEvent, BSTEventSource<TESHitEvent>*);

    __declspec(noalias) bool GetCurrentAction(BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& arspCommand) const;
    void DoVATSPlayback(VATSCommand& arCommand, bool abStranger);
    static void InitializeCommand(VATSCommand& arCommand, BSPointerHandle<TESObjectREFR> ahTarget, ActionPoints::Action aeAction);

    BSTArray<BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> CommandsA;   // +0x28
    VATS_MODE_ENUM eMode;                            // +0x40
    VATSCameraContext* pCameraContext;               // +0x48 (a reference in the source)
    float fCastingAfterKillDelay;                    // +0x50
    NiPointer<Projectile> spFirstProjectile;         // +0x58
    NiPointer<Projectile> spLastProjectile;          // +0x60
    float fFakeShotCounter;                          // +0x68
    TESIdleForm* pMeleeAttack;                       // +0x70
    NiPointer<BSLight> spVATSLight;                  // +0x78
    int iKillCount;                                  // +0x80
    float fMagicTimeSlowdown;                        // +0x84
    float fPlayerMagicTimeSlowdown;                  // +0x88
    NiPointer<TESObjectREFR> spVATSTarget;           // +0x90
    NiPointer<Actor> spVATSAttacker;                 // +0x98
    NiPointer<Actor> spStranger;                     // +0xA0
    NiPointer<Projectile> spPredictionProjectile;    // +0xA8
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spReloadCommand;    // +0xB0
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spSightedCommand;   // +0xB8
    float fVATSPlaybackTimer;                        // +0xC0
    float fVATSCommandTimer;                         // +0xC4
    bool bProjectileNearTarget;                      // +0xC8
    bool bApplyCritical;                             // +0xC9
    bool bFirstAttackExecuted;                       // +0xCA
    bool bFirstAttackFired;                          // +0xCB
    bool bReadyForShutdown;                          // +0xCC
    bool bWantsStranger;                             // +0xCD
};

// src: PC_PDB_2019 0x140fe55d0
BSEventNotifyControl VATS::ProcessEvent(const TESHitEvent& arEvent, BSTEventSource<TESHitEvent>*)
{
    if (spVATSAttacker) {
        TESObjectREFR* pCause = arEvent.GetCause();
        if (pCause && pCause == spVATSAttacker) {
            BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spcommand;
            if (GetCurrentAction(spcommand) && arEvent.HitData.spVATSCommand.pPtr == spcommand.pPtr
                && FUN_140699530(spcommand->eAction)) {
                TESObjectREFR* pTarget = arEvent.GetTarget();
                if (pTarget && pTarget == spVATSTarget) {
                    // A melee hit applies the command's impact spell once.
                    if (spcommand->pMeleeImpactEffect && !spcommand->bSyncedAnim) {
                        Actor* pTargetActor = pTarget->cFormType == 0x41 ? static_cast<Actor*>(pTarget) : 0;
                        if (pTargetActor) {
                            {
                                Actor* pAttacker = spVATSAttacker;
                                BGSObjectInstanceT<TESObjectWEAP> weapon = pAttacker->GetCurrentWeapon(DAT_1458e2998);
                                if (!weapon.pObject)
                                    weapon = pAttacker->GetUnarmedWeapon();
                                pTargetActor->ApplySpell(spcommand->pMeleeImpactEffect, spVATSAttacker,
                                                         static_cast<TESBoundObject*>(weapon.pObject));
                            }
                            spcommand->pMeleeImpactEffect = 0;
                        }
                    }

                    if (spVATSAttacker == DAT_1459d6fd0 && !spcommand->bShotFired) {
                        if (spcommand->bCriticalAttack && spcommand->bSpendCriticalCharge)
                            FUN_140fe7990();
                        else if (!spcommand->bCriticalAttack && spcommand->bAttackChanceHit && spcommand->bActionExecuteSuccess)
                            FUN_140fe77b0();
                    }

                    if (spcommand->ucFireShots)
                        --spcommand->ucFireShots;
                    spcommand->bShotFired = true;
                    bFirstAttackFired = true;
                    if (spcommand->ucFireShots == 0)
                        VATSUtils::StopCommandAction(*spcommand, *spVATSAttacker);
                }
            }
        }
    } else if (bVATSCriticalDeathPlayback.uValue.b && !UI::GetSingleton()->GetMenuOpen(InterfaceStrings::QVATSMenu())
               && arEvent.GetCause() == PlayerCharacter::GetSingleton() && arEvent.GetTarget() && arEvent.GetTarget() != PlayerCharacter::GetSingleton()
               && !arEvent.GetTarget()->IsDead(false) && arEvent.bUsesHitData && arEvent.HitData.IsCritical()) {
        // The player killed someone outside VATS: play the kill back as a critical shot.
        BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spcommand(new VATSCommand);
        InitializeCommand(*spcommand, arEvent.GetTarget()->GetHandle(), ActionPoints::kActionUnknown12);
        spcommand->bActionExecuteSuccess = true;
        spcommand->bAttackChanceHit = true;
        spcommand->bCriticalAttack = true;
        spcommand->bExecuteAction = false;
        spcommand->bShotFired = true;
        DoVATSPlayback(*spcommand, true);
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140fe55d0

// @f4 0x140fe5f50
#pragma push_macro("AllocateDefaultAlignedBytes")
#pragma push_macro("FindCommand")
#pragma push_macro("GetCurrentAmmo")
#pragma push_macro("GetCurrentAmmoCount")
#pragma push_macro("GetInventoryAmmoTotal")
#pragma push_macro("IsAttackAction")
#pragma push_macro("IsMeleeAttackAction")
#pragma push_macro("ReleaseCommand")
#pragma push_macro("SetupReloadCommand")
#pragma push_macro("SetupSightedCommand")
namespace f4m_140fe5f50 {
#define IsAttackAction FUN_140699520
#define IsMeleeAttackAction FUN_140699530
#define FindCommand FUN_140fea3a0
#define GetCurrentAmmoCount FUN_140d8ea40
#define GetCurrentAmmo FUN_140db4ea0
#define GetInventoryAmmoTotal FUN_14030d110
#define AllocateDefaultAlignedBytes FUN_1400030d0
#define SetupReloadCommand FUN_140fe05b0
#define SetupSightedCommand FUN_140fe04d0
#define ReleaseCommand FUN_1402bfcd0

class TESObjectREFR {};
class TESAmmo {
public:
  char formData[0x16c];
  unsigned char cFlags;
  bool IsPlayable() const { return ((cFlags >> 1) & 1) == 0; }
};
struct BGSEquipIndex {
  unsigned int uiIndex;
};
class Actor : public TESObjectREFR {};
extern Actor *DAT_145aa4388;
extern BGSEquipIndex DAT_1458e2998;

class ObjectRefHandle {
public:
  unsigned int handle;
  ObjectRefHandle(const ObjectRefHandle &other) : handle(other.handle) {}
};
class NiAVObject;
template <class T> class NiPointer {
public:
  T *m_pObject;
};
class VATSCommand {
public:
  VATSCommand(const VATSCommand &);
  long uiRefCount;
  int eAction;
  ObjectRefHandle hTarget;
  unsigned eLimb;
  NiPointer<NiAVObject> spAimAtObj;
  char hitAndEffect[0x108 - 0x18];
  float fActionPointCost;
  char actionSettings[0x120 - 0x10c];
  unsigned char ucFireShots;
  bool bStranger : 1;
  char playbackState[14];
};
extern void ReleaseCommand(VATSCommand *);
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  explicit BSTSmartPointer(T *cmd) : ptr(cmd) {
    if (cmd)
      _InterlockedIncrement(&cmd->uiRefCount);
  }
  BSTSmartPointer(const BSTSmartPointer &other) : ptr(other.ptr) {
    if (other.ptr)
      _InterlockedIncrement(&other.ptr->uiRefCount);
  }
  ~BSTSmartPointer() { ReleaseCommand(ptr); }
  BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    T *next = rhs.ptr;
    T *old = ptr;
    if (next != old) {
      if (next)
        _InterlockedIncrement(&next->uiRefCount);
      ptr = next;
      ReleaseCommand(old);
    }
    return *this;
  }
  T *operator->() const { return ptr; }
};
typedef BSTSmartPointer<VATSCommand> CommandPtr;
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  bool Insert(unsigned, const T &);
};
// @f4-second-body 0x140fec8a0
template <class T, class Allocator>
bool BSTArray<T, Allocator>::Insert(unsigned index, const T &value) {
  bool inserted =
      this->InsertUninitialized(BSTArrayAllocatorFunctor<Allocator>(this),
                                this->data, this->capacity, index, sizeof(T));
  if (inserted)
    new (static_cast<T *>(this->data) + index) T(value);
  return inserted;
}
typedef BSTArray<CommandPtr, BSTArrayHeapAllocator> CommandArray;
extern unsigned FindCommand(const CommandArray &, const CommandPtr &);
extern bool IsAttackAction(int);
extern bool IsMeleeAttackAction(int);
extern unsigned GetCurrentAmmoCount(const Actor *, BGSEquipIndex);
extern TESAmmo *GetCurrentAmmo(const Actor *, BGSEquipIndex);
extern unsigned GetInventoryAmmoTotal(TESObjectREFR &, TESAmmo *);
extern void *AllocateDefaultAlignedBytes(size_t);
extern void SetupReloadCommand(const CommandPtr &, ObjectRefHandle,
                               const NiPointer<NiAVObject> &);
extern void SetupSightedCommand(const CommandPtr &, ObjectRefHandle,
                                const NiPointer<NiAVObject> &);
template <class T> inline T Minimum(T a, T b) { return a > b ? b : a; }
class VATS {
protected:
  char eventSinks[0x28];
  CommandArray CommandsA;
  char cameraAndPlayback[0xb0 - 0x40];
  CommandPtr spReloadCommand, spSightedCommand;
  char timersAndFlags[16];
  BSSpinLock kSpinLock;
  void PrepareCommandQueue(CommandPtr &aspCommand);
};

// src: PC_PDB_2019 0x140fe5f50
void VATS::PrepareCommandQueue(CommandPtr &aspCommand) {
  if (!aspCommand.ptr || !IsAttackAction(aspCommand->eAction) ||
      IsMeleeAttackAction(aspCommand->eAction) || aspCommand->bStranger)
    return;
  BSAutoLock<BSSpinLock> lock(kSpinLock);
  unsigned index = FindCommand(CommandsA, aspCommand);
  if (index == ~0u)
    return;
  unsigned loaded = GetCurrentAmmoCount(DAT_145aa4388, DAT_1458e2998);
  if (!loaded) {
    SetupReloadCommand(spReloadCommand, aspCommand->hTarget,
                       aspCommand->spAimAtObj);
    CommandsA.Insert(index, spReloadCommand);
    if (aspCommand->eAction == 4) {
      SetupSightedCommand(spSightedCommand, aspCommand->hTarget,
                          aspCommand->spAimAtObj);
      CommandsA.Insert(index + 1, spSightedCommand);
    }
    aspCommand = spReloadCommand;
  } else {
    TESAmmo *ammo = GetCurrentAmmo(DAT_145aa4388, DAT_1458e2998);
    unsigned available = ~0u;
    if (!ammo || ammo->IsPlayable())
      available = GetInventoryAmmoTotal(*DAT_145aa4388, ammo);
    unsigned shots =
        ammo ? Minimum(available, unsigned(aspCommand->ucFireShots)) : 1;
    int originalShots = aspCommand->ucFireShots;
    float totalCost = aspCommand->fActionPointCost;
    aspCommand->ucFireShots =
        Minimum(static_cast<unsigned char>(loaded), aspCommand->ucFireShots);
    float costPerShot = totalCost / originalShots;
    aspCommand->fActionPointCost = aspCommand->ucFireShots * costPerShot;
    if (loaded < shots) {
      unsigned char remaining = static_cast<unsigned char>(shots - loaded);
      void *storage = AllocateDefaultAlignedBytes(sizeof(VATSCommand));
      CommandPtr spsplitAttack(
          storage ? new (storage) VATSCommand(*aspCommand.ptr) : 0);
      spsplitAttack->ucFireShots = remaining;
      spsplitAttack->fActionPointCost = remaining * costPerShot;
      CommandsA.Insert(index + 1, spsplitAttack);
    }
  }
}
}   // namespace f4m_140fe5f50
#pragma pop_macro("AllocateDefaultAlignedBytes")
#pragma pop_macro("FindCommand")
#pragma pop_macro("GetCurrentAmmo")
#pragma pop_macro("GetCurrentAmmoCount")
#pragma pop_macro("GetInventoryAmmoTotal")
#pragma pop_macro("IsAttackAction")
#pragma pop_macro("IsMeleeAttackAction")
#pragma pop_macro("ReleaseCommand")
#pragma pop_macro("SetupReloadCommand")
#pragma pop_macro("SetupSightedCommand")
