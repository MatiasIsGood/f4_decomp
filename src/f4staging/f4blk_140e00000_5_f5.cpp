// src/f4staging/f4blk_140e00000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSUntypedPointerHandle_21_5.h"
#include <intrin.h>

// @f4 0x140e05a30
#pragma push_macro("SLOT")
#pragma push_macro("SLOTS10")
namespace f4m_140e05a30 {
class Actor;
class PlayerCharacter;
class Projectile;
class EnchantmentItem;
class AlchemyItem;

#define SLOT(n) virtual void unresolved_vfunc_##n();
#define SLOTS10(n) SLOT(n##0) SLOT(n##1) SLOT(n##2) SLOT(n##3) SLOT(n##4) SLOT(n##5) SLOT(n##6) SLOT(n##7) SLOT(n##8) SLOT(n##9)

class TESBoundObject : public TESForm {};
class MagicItem : public TESBoundObject {};
class AlchemyItem : public MagicItem {};
class EnchantmentItem : public MagicItem {};

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    T *begin() { if (!size) return 0; else return static_cast<T *>(this->data); }
    T *end() { return size ? static_cast<T *>(this->data) + size : 0; }
};

class BGSEquipIndex {
public:
    unsigned int uiIndex;
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long iRefCount;
};

template <class T> struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T *apPtr);
};
template <class T, template <class> class R> class BSTSmartPointer;

template <> class BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> {
public:
    ~BSTSmartPointer()
    {
        TBO_InstanceData *p = pPtr;
        if (p && !_InterlockedDecrement(&p->iRefCount))
            delete p;
    }
    TBO_InstanceData *pPtr;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData);
    BGSObjectInstance &operator=(const BGSObjectInstance &arCopy);
    TESForm *pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};

class TESObjectWEAP : public TESBoundObject {
public:
    class InstanceData : public TBO_InstanceData {
    public:
        virtual void GetKeywordData();
        virtual void DeleteKeywordData();
        virtual void CreateKeywordData();
        virtual void GetBlockBashData();
        virtual void DeleteBlockBashData();
        virtual void CreateBlockBashData();
        virtual BSTArray<EnchantmentItem *, BSTArrayHeapAllocator> *GetEnchantmentArray() const;
    };
    char pad020[0x2cf - 0x20];
    char eType;
};

class TESEnchantableForm {
public:
    virtual ~TESEnchantableForm();
    EnchantmentItem *pFormEnchanting;
};

class TESRace : public TESForm {
public:
    char pad020[0x5f8 - 0x20];
    TESObjectWEAP *pUnarmedWeapon;
};

template <class T> class NiPointer {
public:
    NiPointer() : pObject(0) {}
    void Set(T *apObject)
    {
        T *pOld = pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
    }
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    T *pObject;
};

template <class T, class H> class BSPointerHandle : public H {
public:
    BSPointerHandle(const BSPointerHandle &arCopy) { this->iBits = arCopy.iBits; }
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct HandleEntry {
    unsigned int uiState;
    BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class M> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &arHandle,
                                NiPointer<T> &arSmartPointerOut)
    {
        if (arHandle.iBits) {
            unsigned int uiindex = arHandle.iBits & 0x1fffff;
            unsigned int uiage = arHandle.iBits & 0x3e00000;
            HandleEntry &entry = DAT_1438cd030[uiindex];
            arSmartPointerOut.Set(static_cast<T *>(entry.pObject));
            if (!(entry.uiState & 0x4000000) || (entry.uiState & 0x3e00000) != uiage ||
                (arSmartPointerOut.pObject->m_uiRefCount >> 11) != uiindex) {
                arSmartPointerOut.Set(0);
                arHandle.iBits = 0;
            }
        } else
            arSmartPointerOut.Set(0);
        return arSmartPointerOut.pObject != 0;
    }
};

class BGSInventoryList {
public:
    void ProcessWeaponStrikeMagic(TESBoundObject *apWeapon, EnchantmentItem *&arpEnchantmentOUT,
                                  AlchemyItem *&arpPoisonOUT);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    SLOTS10(8) SLOTS10(9) SLOTS10(10) SLOTS10(11)
    SLOT(74) SLOT(75) SLOT(76) SLOT(77) SLOT(78) SLOT(79)
    SLOT(120) SLOT(121) SLOT(122) SLOT(123) SLOT(124) SLOT(125)
    virtual bool IsChild() const;
    SLOT(127) SLOT(128) SLOT(129) SLOTS10(13) SLOT(140) SLOT(141) SLOT(142) SLOT(143) SLOT(144)
    virtual TESRace *GetVisualsRace() const;

    void QuickRelease(MagicItem *apSpell, TESObjectREFR *apTarget, TESBoundObject *apSource);
    ObjectRefHandle GetHandle();
    bool IsDisabled() const { return ((iFormFlags >> 11) & 1) != 0; }
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }

    char pad030[0xf8 - 0x30];
    BGSInventoryList *pInventoryList;
    char pad100[0x10];
};

class CombatGroup {
public:
    bool IsTarget(Actor *apActor) const;
};

class CombatController {
public:
    bool IsActoraCombatTarget(Actor *apActor) const;
};

class AIProcess;

class Actor : public TESObjectREFR {
public:
    SLOT(146) SLOT(147) SLOT(148) SLOT(149) SLOTS10(15) SLOTS10(16) SLOTS10(17) SLOTS10(18)
    SLOTS10(19) SLOTS10(20) SLOTS10(21) SLOTS10(22) SLOTS10(23) SLOT(240) SLOT(241)
    virtual CombatGroup *GetCombatGroup() const;

    bool GetGhost() const;
    bool IsInActiveCombat() const;
    bool QIgnoresHitEvents() const { return ((uiFlags >> 14) & 1) != 0; }
    bool DoDamage(float afHealthDamage, Actor *apSource);
    template <class T, int TYPE> BGSObjectInstanceT<T> GetCurrentItem(BGSEquipIndex aEquipIndex) const;
    __forceinline bool IsTargetOfCombatGroup(Actor *apActor) const
    {
        CombatGroup *pGroup = GetCombatGroup();
        return pGroup && pGroup->IsTarget(apActor);
    }

protected:
    void CombatHit(Actor *apTarget, BGSEquipIndex aEquipIndex, Projectile *apProjectile);

public:
    char magicTarget[0x20];
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    char pad134[0x300 - 0x134];
    AIProcess *pCurrentProcess;
    char pad308[0x20];
    CombatController *pCombatController;
    char pad330[0x43c - 0x330];
    unsigned int uiFlags;
};

template <class T> inline T Max(T aA, T aB) { return aA > aB ? aA : aB; }

class PlayerCharacter : public Actor {
public:
    void SetVATSCriticalCharge(float afCharge);
    void AddActorToPlayerCombatList(Actor *apActor);
    char pad440[0xd48 - 0x440];
    float fVATSCriticalCharge;
};

class Projectile : public TESObjectREFR {
public:
    char pad110[0x260 - 0x110];
    unsigned __int64 uiFlags;
    bool QNoDamage() const { return ((uiFlags >> 17) & 1) != 0; }
    bool QOnlyDamagesInCombat() const { return ((uiFlags >> 33) & 1) != 0; }
};

class VATSCommand {
public:
    char pad000[0x60];
    ActorHandle hAggressor;
    ActorHandle hTarget;
};

template <> class BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { BSTSmartPointerIntrusiveRefCount<VATSCommand>::Release(pPtr); }
    VATSCommand *operator->() const { return pPtr; }
    VATSCommand *pPtr;
};

class VATS {
public:
    bool GetCurrentAction(BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> &arspCommand) const;
    char pad000[0x40];
    int eMode;
};

class __declspec(align(16)) HitData {
public:
    HitData();
    ~HitData();
    void InitializeHitData(Actor *apAggressor, Actor *apTarget, Projectile *apProjectile);
    void InitializeHitData(Actor *apAggressor, Actor *apTarget,
                           const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, BGSEquipIndex aEquipIndex,
                           bool abMeleeAttack);
    void SetAllDamageToZero();
    bool QRicochet() const { return ((uiFlags >> 19) & 1) != 0; }
    char pad000[0x90];
    float fHealthDamage;
    char pad094[0x28];
    float fReflectedDamage;
    float fCriticalDamageMult;
    unsigned int uiFlags;
    char pad0c8[0x18];

protected:
    void SetVATSCommand(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> &arspVATSCommand);
    friend class Actor;
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT {
        APPLY_COMBAT_HIT_SPELL = 0x33,
        APPLY_BASHING_SPELL = 0x34,
        MOD_VATS_CRITICAL_CHARGE_ON_RICOCHET = 0x59
    };
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor *apActor, ...);
};

struct HitImpactEvent {
    HitData *pHitData;
};
struct ImpactManagerBase {
    virtual ~ImpactManagerBase();
};
struct HitImpactEventSink {
    virtual ~HitImpactEventSink();
    virtual int ProcessEvent(const HitImpactEvent &arEvent, void *apSource);
};
class BGSImpactManager : public ImpactManagerBase, public HitImpactEventSink {};

class TaskQueueInterface {
public:
    void QueueActorHitMe(Actor *__restrict apTarget, const HitData &arHitData);
};

namespace RicochetHit {
void NotifyOfRicochetHit();
}

class BGSSynchronizedAnimationManager {
public:
    bool IsReferenceInSynchronizedScene(ObjectRefHandle ahRef) const;
};

class TESImageSpaceModifier;
class NiAVObject;
class ImageSpaceModifierInstanceForm {
public:
    static ImageSpaceModifierInstanceForm *Trigger(TESImageSpaceModifier *apMod, float afStrength,
                                                   NiAVObject *apTarget);
    char pad000[0x24];
    unsigned int uiFlags;
};

struct CastEnchantmentClosure {
    Actor *pThis;
    BGSEquipIndex &rEquipIndex;
    Actor *&rpTarget;
    BGSObjectInstanceT<TESObjectWEAP> &rCurrentWeapon;
};
extern int FUN_140e07cc0(CastEnchantmentClosure *apClosure, EnchantmentItem *apEnch);

extern TESObjectWEAP *DAT_1459d6f70;
extern VATS *DAT_1458e2a30;
extern Actor *DAT_1459d6fd0;
extern PlayerCharacter *DAT_145aa4388;
extern BGSImpactManager *DAT_1459da120;
extern TaskQueueInterface *DAT_145ac64f0;
extern BGSSynchronizedAnimationManager *DAT_1459d7608;
extern TESImageSpaceModifier *DAT_1459dc290;
extern float DAT_14372fae8;
extern float DAT_142c48d60;

// src: PC_PDB_2019 0x140e05a30
void Actor::CombatHit(Actor *apTarget, BGSEquipIndex aEquipIndex, Projectile *apProjectile)
{
    if (!apTarget || apTarget->GetGhost() || apTarget->IsDisabled() || apTarget->IsDeleted() || !pCurrentProcess)
        return;

    BGSObjectInstanceT<TESObjectWEAP> currentWeapon = GetCurrentItem<TESObjectWEAP, 43>(aEquipIndex);
    if (!currentWeapon.pObject) {
        TESRace *pRace = GetVisualsRace();
        TESObjectWEAP *pUnarmed = pRace->pUnarmedWeapon ? pRace->pUnarmedWeapon : DAT_1459d6f70;
        BGSObjectInstance unarmedInstance(pUnarmed, 0);
        static_cast<BGSObjectInstance &>(currentWeapon) = unarmedInstance;
    }

    HitData hitData;
    {
        BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spcommand;
        if (DAT_1458e2a30->eMode == 1 && DAT_1458e2a30->GetCurrentAction(spcommand)) {
            NiPointer<Actor> spvatsAggressor;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(spcommand->hAggressor,
                                                                                  spvatsAggressor);
            NiPointer<Actor> spvatsTarget;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(spcommand->hTarget,
                                                                                  spvatsTarget);
            if (spvatsAggressor.pObject && spvatsTarget.pObject && spvatsAggressor.pObject == this &&
                spvatsTarget.pObject == apTarget)
                hitData.SetVATSCommand(spcommand);
        }
    }

    if (apProjectile) {
        hitData.InitializeHitData(this, apTarget, apProjectile);
        if (apProjectile->QNoDamage() || (apProjectile->QOnlyDamagesInCombat() && !IsInActiveCombat()))
            hitData.SetAllDamageToZero();
    } else {
        hitData.InitializeHitData(this, apTarget, currentWeapon, aEquipIndex, true);
    }

    if (this == DAT_1459d6fd0 && hitData.QRicochet() && !apTarget->IsChild() &&
        hitData.fHealthDamage > 0.0f) {
        float mult = 0.0f;
        BGSObjectInstance targetInstance(apTarget, 0);
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_VATS_CRITICAL_CHARGE_ON_RICOCHET, DAT_145aa4388,
                                        &targetInstance, &mult);
        if (mult != 0.0f) {
            PlayerCharacter *pPlayer = DAT_145aa4388;
            pPlayer->SetVATSCriticalCharge(Max(mult * DAT_14372fae8, pPlayer->fVATSCriticalCharge));
        }
        RicochetHit::NotifyOfRicochetHit();
    }

    if (!QIgnoresHitEvents()) {
        HitImpactEvent impactEvent = {&hitData};
        DAT_1459da120->ProcessEvent(impactEvent, 0);
    }

    if (this == DAT_1459d6fd0 || !IsInActiveCombat() ||
        (pCombatController && pCombatController->IsActoraCombatTarget(apTarget))) {
        DAT_145ac64f0->QueueActorHitMe(apTarget, hitData);
        if (hitData.fReflectedDamage > 0.0f)
            DoDamage(hitData.fReflectedDamage, apTarget);
        if (this == DAT_1459d6fd0 && apTarget->IsTargetOfCombatGroup(DAT_145aa4388))
            DAT_145aa4388->AddActorToPlayerCombatList(apTarget);

        {
            MagicItem *pspell = 0;
            BGSObjectInstance targetInstance(apTarget, 0);
            if (nMeleeAttackState == 6)
                BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::APPLY_BASHING_SPELL, this, &targetInstance, &pspell);
            else
                BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::APPLY_COMBAT_HIT_SPELL, this, &currentWeapon,
                                                &targetInstance, &pspell);
            if (pspell)
                QuickRelease(pspell, apTarget, static_cast<TESBoundObject *>(currentWeapon.pObject));
        }

        if (currentWeapon.pObject && !apProjectile) {
            if (static_cast<TESObjectWEAP *>(currentWeapon.pObject)->eType != 9) {
                CastEnchantmentClosure castenchfunc = {this, aEquipIndex, apTarget, currentWeapon};
                if (pInventoryList) {
                    EnchantmentItem *penchantment = 0;
                    AlchemyItem *ppoison = 0;
                    pInventoryList->ProcessWeaponStrikeMagic(
                        static_cast<TESBoundObject *>(currentWeapon.pObject), penchantment, ppoison);
                    if (penchantment)
                        FUN_140e07cc0(&castenchfunc, penchantment);
                    if (ppoison)
                        QuickRelease(ppoison, apTarget, static_cast<TESBoundObject *>(currentWeapon.pObject));
                }
                TESObjectWEAP::InstanceData *pInstanceData =
                    static_cast<TESObjectWEAP::InstanceData *>(currentWeapon.spInstanceData.pPtr);
                TESEnchantableForm *pEnchantable = dynamic_cast<TESEnchantableForm *>(currentWeapon.pObject);
                if (pEnchantable) {
                    if (pInstanceData) {
                        BSTArray<EnchantmentItem *, BSTArrayHeapAllocator> *pArray =
                            pInstanceData->GetEnchantmentArray();
                        if (pArray) {
                            for (EnchantmentItem **it = pArray->begin(), **itEnd = pArray->end(); it != itEnd; ++it) {
                                if (FUN_140e07cc0(&castenchfunc, *it) != 1)
                                    break;
                            }
                        }
                    }
                    FUN_140e07cc0(&castenchfunc, pEnchantable->pFormEnchanting);
                }
            } else if (this == DAT_1459d6fd0) {
                BGSSynchronizedAnimationManager *pSyncManager = DAT_1459d7608;
                if (!pSyncManager->IsReferenceInSynchronizedScene(DAT_145aa4388->GetHandle())) {
                    ImageSpaceModifierInstanceForm *pInstance =
                        ImageSpaceModifierInstanceForm::Trigger(DAT_1459dc290, DAT_142c48d60, 0);
                    if (pInstance)
                        pInstance->uiFlags |= 8;
                }
            }
        }
    }
}
}   // namespace f4m_140e05a30
#pragma pop_macro("SLOT")
#pragma pop_macro("SLOTS10")
