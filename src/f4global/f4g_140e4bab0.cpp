#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "Actor.h"
#include "AIProcess.h"
#include "BSScrapArray.h"
#include "NiPointer.h"
#include <float.h>
#include <math.h>
#include <intrin.h>

class BGSEquipSlot;
class BGSScene;
class BGSSoundOutput;
class BSFaceGenAnimationData;
class Calendar;
class DialogueResponse;
class ModelLoader;
class NiAVObject;
class PackageLocation;
class PackageTarget;
class TES;
class TESTopic;
class TESWorldSpace;
class BGSAIOperationsMeter;

// Stand-ins for types the kit does not carry: PDB names and offsets, only the fields the listing touches.
class TESBoundObject : public TESForm {};
class TESObjectWEAP : public TESBoundObject {};
class TESTopicInfo : public TESForm {
public:
    bool FUN_14042d1b0() const;                  // TESTopicInfo::QHasCustomOutputModel
    BGSSoundOutput* FUN_140622bf0() const;       // TESTopicInfo::GetSoundOutputModel
};
class BGSKeyword : public TESForm {};
class TESFurniture : public TESBoundObject {
public:
    char pad020[0x15c];
    unsigned int iFurnFlags; // 0x17c
};
class TESObjectCELL : public TESForm {
public:
    char pad020[0x24];
    unsigned char cCellState; // 0x44
};
class BSFaceGenNiNode {
public:
    char pad000[0x17c];
    unsigned short usFlags; // 0x17c
};
class BGSDefaultObjectManager : public TESForm {
public:
    TESForm* pObjectArray[394]; // 0x20
};
class MenuTopicManager {
public:
    char pad000[0x18];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLastSpeaker; // 0x18
    char pad01c[0x30];
    bool bMenuOpen; // 0x4c
};
class DialogueItem {
public:
    char pad000[0x18];
    TESTopicInfo* pInfo; // 0x18
};
class PlayerCharacter : public Actor {
public:
    char pad490[0x96d];
    bool bForceQuestTargetRepath : 1; // 0xdfd
    bool bSpeaking : 1;
    bool bIsSleeping : 1;
    bool bActorinSneakRange : 1;
    bool bGreetingPlayer : 1;
};
struct PACKAGE_DATA {
    unsigned int iPackFlags;              // 0x0
    char cPackType;                       // 0x4
    char cInterruptOverrideType;          // 0x5
    unsigned char ucMaxSpeed;             // 0x6
    unsigned short iFOBehaviorFlags;      // 0x8
    unsigned short iPackageSpecificFlags; // 0xa
};
struct PACK_SCHED_DATA {
    char eMonth;     // 0x0
    char eDayOfWeek; // 0x1
    char cDate;      // 0x2
    char cHour;      // 0x3
    char cMin;       // 0x4
    int iDuration;   // 0x8
};
class PackageSchedule {
public:
    PACK_SCHED_DATA PSData;
};
class TESPackageData {
public:
    virtual ~TESPackageData();
};
class TESFollowPackageData : public TESPackageData {
public:
    PackageLocation* pStartLocation; // 0x8
    float fTriggerRadius;            // 0x10
};
class TESPatrolPackageData : public TESPackageData {
public:
    bool bRepeatable;          // 0x8
    bool bStartAtNearestPoint; // 0x9
};
class TESPackage : public TESForm {
public:
    virtual bool IsActorAtLocation(Actor* apActor, bool bignoredistance, float afExtraRadius, bool bInfurniture); // +0x250
    PACKAGE_DATA PackData;     // 0x20
    TESPackageData* pPackData; // 0x30
    PackageLocation* pPackLoc; // 0x38
    PackageTarget* pPackTarg;  // 0x40
    char pad48[0x8];
    PackageSchedule packSched; // 0x50
    char pad5c[0x64];
    int ePROCEDURE_TYPE;       // 0xc0
    unsigned int uiRefCount;   // 0xc4
};
struct MiddleHighProcessData {
    char pad000[0x4b2];
    bool bStopIdleFailed; // 0x4b2
};
struct HighProcessData {
    char pad000[0x70];
    const void* pSandBoxLocation; // 0x70
    char pad078[0x1a8];
    int eFadeState;   // 0x220
    float fFadeAlpha; // 0x224
    char pad228[0xc];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > HeadTrackingTargets[6]; // 0x234
    bool HeadTrackingTargetFlags[6];                                                       // 0x24c
    char pad252[0x1a];
    unsigned int uiEyeTrackHandle; // 0x26c
    char pad270[0x4];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPathLookAtTarget; // 0x274
    char pad278[0xc8];
    unsigned int uiActivateTopicID; // 0x340
    float fDistanceSqFromPlayer;    // 0x344
    char pad348[0x20];
    float fDetectListTimer; // 0x368
    char pad36c[0xc];
    float fPackageEvalTimer; // 0x378
    char pad37c[0x8];
    float fCheckToTalkTimer;     // 0x384
    unsigned int uiRandomEventID; // 0x388
    char pad38c[0x50];
    float fGreetingTimer;  // 0x3dc
    float fExclusiveTimer; // 0x3e0
    float fIdleTimer;      // 0x3e4
    char pad3e8[0xc];
    float fDyingTimer;       // 0x3f4
    float fAwarePlayerTimer; // 0x3f8
    char pad3fc[0x34];
    TESPackage* pCommandPackage; // 0x430
    char pad438[0x18];
    float fScriptPackageEndTime; // 0x450
    char pad454[0x34];
    float fDetectionModifier;      // 0x488
    float fDetectionModifierTimer; // 0x48c
    char pad490[0x8];
    float fPCapVoiceFailsafeTimer; // 0x498
    char pad49c[0x10];
    float fActivateDoorFailedTimer; // 0x4ac
    char pad4b0[0x18];
    AITimer UpdateDetectionTimer; // 0x4c8
    char pad4d0[0x78];
    float fTryTalkIdleTimer; // 0x548
    char pad54c[0x14];
    TESForm* pRetrieveTarget;                                                 // 0x560
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hQueuedDialogueTarget; // 0x568
    char pad56c[0x2];
    bool bSkippedUpdate; // 0x56e
    char pad56f;
    bool bGreetingFlag;     // 0x570
    bool bPickNewIdle;      // 0x571
    char pad572;
    bool bWeaponAlertDrawn;  // 0x573
    bool bDialoguewithPlayer; // 0x574
    char pad575[0x2];
    bool bContinuingPackageforPC; // 0x577
    char pad578[0xa];
    bool bForceGreeting;    // 0x582
    bool bQueuedActivation; // 0x583
    char pad584[0x4];
    bool bProcedureDoesEquip; // 0x588
    char pad589[0x2];
    bool bFistsDrawn; // 0x58b
    char pad58c[0x4];
    bool bActivateDoor; // 0x590
    char pad591[0x5];
    bool bpCapLineFired; // 0x596
    char pad597[0x7];
    bool bpCapLineFailed; // 0x59e
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::Entry
struct HandleEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];
extern const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1438cce04; // the null handle

// BSPointerHandleManagerInterface<T,HandleManager>::GetSmartPointer is a template member in the PDB; the three
// instantiations are given as free functions because the listing keeps the target pointers in registers across calls
// and releases them without a reload (+0x2c2..+0x384, +0x71a..+0x7d0), which this cl only does when it sees the
// callee bodies. Same bodies as the proven ones in big/submitted/0x1403fbb00, 0x140e4ddd0 and 0x1409b9ac0.
// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle,
                   NiPointer<TESObjectREFR>& spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

// @f4-second-body 0x14000ab60
bool FUN_14000ab60(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle,
                   NiPointer<TESObjectREFR>& spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

// @f4-second-body 0x140023740
bool FUN_140023740(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<Actor>& spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<Actor*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

// bsmain/bspointerhandlesmartpointer.h:57 (PDB layout: NiPointer<TESObjectREFR> base, size 8). Stand-in for the PDB
// class with its const-handle constructor (out-of-line copy at 0x14000a0b0, inlined here): the handle argument is
// evaluated first, then the null store and the GetSmartPointer call, which is the listing's order at +0x2a3 and +0xd9b.
class HandleManager;
template <class T, class M> class BSPointerHandleManagerInterface;
template <class Interface> class BSPointerHandleSmartPointer;
template <>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >
    : public NiPointer<TESObjectREFR> {
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle) {
        FUN_14000ac90(ahHandle, *this);
    }
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long uiRefCount;
};
template <> class BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount> {
public:
    ~BSTSmartPointer() {
        TBO_InstanceData* pInstance = pPtr;
        if (pInstance && _InterlockedDecrement(&pInstance->uiRefCount) == 0)
            delete pInstance;
    }
    TBO_InstanceData* pPtr;
};
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount> spInstanceData;
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};
class EquippedItemData : public NiRefObject {};
class EquippedItem {
public:
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    unsigned int EquipIndex;
    NiPointer<EquippedItemData> spData;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void DestructItems(unsigned startIndex, unsigned count) {
        T* item = static_cast<T*>(data) + startIndex;
        for (unsigned i = 0; i < count; ++i, ++item)
            item->~T();
    }
    ~BSScrapArray() {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
    }
};
class ActorEquipManager;

// vftable stand-ins: the kit's Actor and TESObjectREFR carry no virtual list (slot names from public layouts)
#define VF1(p) virtual void p();
#define VF2(p) VF1(p##0) VF1(p##1)
#define VF4(p) VF2(p##0) VF2(p##1)
#define VF8(p) VF4(p##0) VF4(p##1)
#define VF16(p) VF8(p##0) VF8(p##1)
#define VF32(p) VF16(p##0) VF16(p##1)
#define VF64(p) VF32(p##0) VF32(p##1)
struct RefrVirt {
    VF64(a) VF8(b) VF4(c) VF2(d)
    virtual bool IsTalking() const; // slot 78 (+0x270)
    VF2(e) VF1(f)
    virtual bool SetDialoguewithPlayer(bool abFlag, bool abForceGreet, TESTopicInfo* apTopicInfo); // slot 82 (+0x290)
    VF8(g) VF1(h)
    virtual BGSScene* GetCurrentScene() const; // slot 92 (+0x2e0)
    VF32(i) VF4(j)
    virtual BSFaceGenNiNode* GetFaceNodeSkinned(); // slot 129 (+0x408)
    VF4(k) VF2(l)
    virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks); // slot 136 (+0x440)
    VF2(m) VF1(n)
    virtual NiAVObject* Get3D() const; // slot 140 (+0x460)
    VF32(o) VF16(p) VF2(q) VF1(r)
    virtual bool IsDead(bool abNotEssential) const; // slot 192 (+0x600)
    VF8(s)
    virtual void DrawWeaponMagicHands(bool abDraw);                         // slot 201 (+0x648)
    virtual void SetPosition(const NiPoint3& arPos, bool abUpdateCharController); // slot 202 (+0x650)
    VF1(t)
    virtual void Resurrect(bool abResetInventory, bool abAttach3D); // slot 204 (+0x660)
    VF32(u) VF8(v)
    virtual bool InitiateDialogue(Actor* apTarget, PackageLocation* apPackLoc, PackageLocation* apPackSecondLoc); // slot 245 (+0x7a8)
    VF4(w)
    virtual void PutCreatedPackage(TESPackage* apPack, bool abTempPack, bool abIsACreatedPackage,
                                   bool abAllowFromFurniture); // slot 250 (+0x7d0)
};
#define REFRVIRT(p) reinterpret_cast<RefrVirt*>(p)
// the kit's ActorState names slot 36 (+0x120) unresolved_vfunc_36 returning void; the listing reads its int result
struct ActorStateVirt {
    VF32(a) VF4(c)
    virtual int DoGetSitSleepState() const; // slot 36 (+0x120)
};
// the kit's IKeywordFormBase names slot 1 (+0x8) unresolved_vfunc_1; the listing passes a keyword and reads a bool
struct KeywordFormVirt {
    virtual ~KeywordFormVirt();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const; // slot 1 (+0x8)
};

// Methods that return a handle or an object instance by value: the listing passes this in rcx and the result address
// in rdx, which is the member-call order (a free function takes the result address first). The kit classes declare
// no methods, so these views of the same objects declare them by address.
class ActorCalls : public Actor {
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > FUN_140d89690();         // Actor::GetActorHandle
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > FUN_140d7f650(); // Actor::GetCurrentTarget
    BGSObjectInstanceT<TESObjectWEAP> FUN_1403ff8a0(int aeType, int aeWeaponType, bool abUseCanNotWear,
                                                    float* apfScore) const; // TESObjectREFR::GetBestWeapon
    bool FUN_140d7e0e0(TESTopicInfo* apTopicInfo, bool abActivated); // Actor::StartGreetingPlayer
};
#define ACTORCALLS(p) static_cast<ActorCalls*>(p)
class AIProcessCalls : public AIProcess {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > FUN_140e75370() const; // AIProcess::GetOccupiedFurniture
};

// Engine inlines (no out-of-line copy is called in the listing), written as static inline free functions.
static inline void SetQueuedDialogueTarget(AIProcess* apProcess,
                                           const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& ahTarget) {
    if (apProcess->pHigh)
        apProcess->pHigh->hQueuedDialogueTarget = ahTarget;
}
extern TESForm* FUN_140152c90(unsigned int aiSearchID); // TESForm::GetFormByNumericID
// TESForm::GetFormByNumericID cast to TESTopicInfo, inline
static inline TESTopicInfo* GetTopicInfo(unsigned int auiFormID) {
    return static_cast<TESTopicInfo*>(FUN_140152c90(auiFormID));
}
// Engine inline (no PDB copy): the target is a handle object initialised from the null handle object, as the PDB
// member types give them; written with unsigned ints the allocator puts the loop in REX registers (+0x116..+0x151).
static inline BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHeadTrackTarget(const AIProcess* apProcess) {
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > target = DAT_1438cce04;
    if (apProcess->pHigh) {
        for (int i = 5; i >= 0 && target.iBits == DAT_1438cce04.iBits; --i) {
            if (apProcess->pHigh->HeadTrackingTargetFlags[i])
                target = apProcess->pHigh->HeadTrackingTargets[i];
        }
    }
    return target;
}
extern ModelLoader* DAT_1458cee90;
static inline ModelLoader* GetModelLoader() { return DAT_1458cee90; }
static inline AIProcess* GetCurrentProcess(const Actor* apActor) { return apActor->pCurrentProcess; }
static inline float GetDyingTimer(const AIProcess* apProcess) {
    return apProcess->pHigh ? apProcess->pHigh->fDyingTimer : 0.0f;
}
extern float DAT_145ac7a08; // current game time
// AITimer::Start, inline
static inline void StartTimer(AITimer& arTimer, float afDuration) {
    arTimer.fStartTime = DAT_145ac7a08;
    arTimer.fTargetTime = afDuration;
}
static inline float GetGreetingTimer(const AIProcess* apProcess) {
    return apProcess->pHigh ? apProcess->pHigh->fGreetingTimer : 0.0f;
}
static inline unsigned int GetLastSpeakerBits(const MenuTopicManager* apManager) { return apManager->hLastSpeaker.iBits; }
static inline TESObjectCELL* GetParentCell(const TESObjectREFR* apRef) { return apRef->pParentCell; }
static inline bool IsHeadTracking(const Actor* apActor) { return apActor->bHeadTracking; }
static inline Actor* AsActor(TESObjectREFR* apRef) { return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0; }
static inline bool IsMount(const Actor* apActor) { return (apActor->uiFlags >> 1) & 1; }
static inline bool IsActorFlagSet(const Actor* apActor, int aiBit) {
    return (*reinterpret_cast<const unsigned int*>(apActor->m_uFlags) >> aiBit) & 1;
}
static inline bool IsModifiedFlagSet(const ActorPackage* apPackage, int aiBit) {
    return (apPackage->iModifiedPackageFlag >> aiBit) & 1;
}
static inline bool IsPackFlagSet(const TESPackage* apPackage, int aiBit) { return (apPackage->PackData.iPackFlags >> aiBit) & 1; }
// Actor::GetWeaponState, inline
static inline int GetWeaponState(const Actor* apActor) { return apActor->nWeaponState; }
static inline bool IsFurnFlagSet(const TESFurniture* apFurn, int aiBit) { return (apFurn->iFurnFlags >> aiBit) & 1; }
static inline bool IsActorStateFlagSet(const Actor* apActor, int aiBit) { return (apActor->uiFlags >> aiBit) & 1; }
static inline int GetIntSetting(const int& arValue) { return arValue; }
static inline int GetProcedureType(const TESPackage* apPackage) { return apPackage->ePROCEDURE_TYPE; }
static inline bool IsDeleted(const TESForm* apForm) { return (apForm->iFormFlags >> 5) & 1; }
static inline bool IsDisabled(const TESForm* apForm) { return (apForm->iFormFlags >> 11) & 1; }

// TESObjectREFR::HasKeyword, inline: asks the keyword form base (+0x50) with no instance data
static inline bool HasKeyword(Actor* apActor, const BGSKeyword* apKeyword) {
    return reinterpret_cast<KeywordFormVirt&>(static_cast<IKeywordFormBase&>(*apActor)).HasKeyword(apKeyword, 0);
}

// FUN_140e67610 is not in the PDB mapping: the listing passes the address of a stack slot holding &weaponArray (a
// lambda capturing weaponArray by reference); declared as taking that pointer by const reference, so no closure type
extern void FUN_140e67610(AIProcess* self, unsigned char aeFormType, BSScrapArray<EquippedItem>* const& arpWeaponArray);

// the PDB names 0x140e2a1d0 AIProcess::SetEssentialDownTimer(float); the listing reads its float result (+0x38)
extern float FUN_140e2a1d0(AIProcess* self);
extern void FUN_140e2a1b0(AIProcess* self);
extern bool FUN_140da74b0(const Actor* self, bool abWhileDown);
extern void FUN_140e2add0(AIProcess* self, bool abFlag);
extern bool FUN_140e358c0(AIProcess* self, Actor& arActor, bool abInstant, bool abKillFlavor);
extern void FUN_140e35ef0(AIProcess* self, Actor* apActor);
extern float FUN_14040f6f0(const TESObjectREFR* self, const TESObjectREFR* apRef, bool abDisabled, bool abSameSpace,
                           bool abDiffZHeight); // TESObjectREFR::GetDistanceSquared
static inline bool IsCloserThan(const TESObjectREFR* apRef, const TESObjectREFR* apOther, float afDistance) {
    return FUN_14040f6f0(apRef, apOther, false, false, true) < afDistance * afDistance;
}
static inline bool IsFartherThan(const TESObjectREFR* apRef, const TESObjectREFR* apOther, float afDistance) {
    return FUN_14040f6f0(apRef, apOther, false, false, true) > afDistance * afDistance;
}
// false for a mount, or furniture without iFurnFlags bit 23, within afDistance of apActor
static inline bool IsFurnitureFree(TESObjectREFR* apFurniture, Actor* apActor, bool abMount, float afDistance) {
    if ((abMount || !IsFurnFlagSet(static_cast<TESFurniture*>(apFurniture->data.pObjectReference), 23)) &&
        FUN_14040f6f0(apFurniture, apActor, false, false, true) < afDistance * afDistance)
        return false;
    return true;
}
extern void FUN_1412b9d30();
extern void FUN_140d7f6f0(Actor* self, TESObjectREFR* apRef);
extern TESWorldSpace* FUN_14040f290(const TESObjectREFR* self);
extern void FUN_14040d170(TESObjectREFR* apRef, TESObjectCELL* apInterior, TESWorldSpace* apWorld);
extern void FUN_140e74960(AIProcess* self);
extern bool FUN_1400f73a0(TES* self, TESObjectCELL* apCell, bool abIgnorebuffered);
extern int FUN_1400f8b00(TES* self, const TESObjectCELL* apCell, NiPoint3* apPos);
extern void FUN_1400e3d80(ModelLoader* self, TESObjectREFR* apRef, int aePriority, bool abAllowQueueReferenceQueuing);
extern bool FUN_140daf800(const Actor* self);
extern void FUN_140daeec0(Actor* self);
extern void FUN_140e4a620(AIProcess* self, Actor* apActor);
extern DialogueItem* FUN_140e3ab30(AIProcess* self);
extern DialogueResponse* FUN_140ca0c20(const DialogueItem* self);
extern void FUN_140e495d0(AIProcess* self, DialogueResponse* apResponse, Actor* apActor, BGSSoundOutput* apOutputModel,
                          bool abPCapcall);
extern int FUN_140daa580(Actor* self, Actor* apTarget, int aePriority);
extern BSFaceGenAnimationData* FUN_140e703c0(AIProcess* self, Actor& arActor);
extern void FUN_140e63060(HighProcessData& arData, MiddleHighProcessData& arMHData, Actor* apForActor,
                          BSFaceGenAnimationData* apFaceAnimData);
extern void FUN_1409c0af0(unsigned int auiHandleC);
extern void FUN_1409c0b80(unsigned int auiHandleC);
extern void FUN_140e7c9a0(AIProcess* self, Actor& arActor, float afDeltaTime);
extern void FUN_140e7a670(AIProcess* self, Actor& arActor, float afDelta);
extern void FUN_140e2a6a0(AIProcess* self, int aiOffset);
// the PDB passes ahActor by value; the listing passes the address of the returned handle (+0x7b3), so it is taken
// by const reference
extern void FUN_140e39c40(AIProcess* self, const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& ahActor);
extern void FUN_140e4ac30(AIProcess* self, Actor* apActor);
extern void FUN_140da8870(Actor* self);
extern bool FUN_140d99110(Actor* self, bool abForceMove);
extern bool FUN_140e83950(AIProcess* self, Actor* apActor);
extern void FUN_140e4b420(AIProcess* self, Actor* apActor);
extern void FUN_140e29120(AIProcess* self);
extern void FUN_140e37930(AIProcess* self, Actor* apActor);
extern bool FUN_1406a2e80(BGSAIOperationsMeter* self);
extern void FUN_140e465d0(AIProcess* self, Actor* apOwner);
extern float FUN_141b12e50(float aMin, float aMax);
extern void FUN_140dafad0(Actor* self, const NiPoint3& arPoint, float afAngleTolerance, float afNormalizedRotationSpeed,
                          float afNormalizedRotationAcceleration);
extern bool FUN_140dff2b0(const Actor* self);
extern void FUN_140e2a4f0(AIProcess* self, bool abFlag);
extern TESPackage* FUN_140e2a710(AIProcess* self);
extern bool FUN_140e23070(const ActorState* self, unsigned short asBits);
extern bool FUN_140eb2e80(PlayerCharacter* self);
extern bool FUN_140e39e10(AIProcess* self, Actor* apActor);
extern void FUN_140e76f60(AIProcess* self, Actor* apActor);
extern void FUN_140e4b750(AIProcess* self, Actor* apActor);
extern float FUN_140d1dae0(const Calendar* self);
extern void FUN_140e2a800(AIProcess* self, Actor* apActor, int ainumb);
extern bool FUN_140717cc0(TESPackage* self);
// the PDB names 0x140d1dac0 Calendar::GetHour (medium tier, unproven) returning float; the listing takes its result
// from al (+0xb91), so it is declared with a char result
extern char FUN_140d1dac0(const Calendar* self);
extern void FUN_140da6e10(Actor* self, TESPackage* apPack, char acDay);
extern bool FUN_140717dd0(TESPackage* self);
extern bool FUN_14071c7d0(TESPackage* self);
extern bool FUN_140e28f80(AIProcess* self, Actor* apActor, bool abFlag);
extern TESPackage* FUN_140e72bb0(AIProcess* self);
extern bool FUN_140daf7c0(const Actor* self);
extern void FUN_140e77520(AIProcess* self, Actor* apActor);
extern int FUN_140729520(const PackageTarget* self);
extern int FUN_14071c730(TESPackage* self);
extern void FUN_140d904b0(Actor* self);
extern TESObjectREFR* FUN_140e29280(AIProcess* self, Actor* apActor, bool abSecondLoc);
extern void FUN_140e72c50(AIProcess* self, Actor& arActor);
extern void FUN_140e454a0(AIProcess* self, Actor* apForActor, bool abHoldDefault);
extern void FUN_140e2a310(AIProcess* self);
extern bool FUN_140e738e0(const AIProcess* self);
extern bool FUN_14047c9a0(const TESObjectREFR* self);
extern void FUN_140717950(TESPackage* self, bool abVal);
extern bool FUN_140e04080(const Actor* self);
extern BGSDefaultObjectManager& FUN_14006b2a0();
extern bool FUN_140e2adb0(const AIProcess* self);
extern void FUN_140e1c650(ActorEquipManager* self, Actor* apActor, const BSScrapArray<EquippedItem>& arEquippedItemArray,
                          bool abQueueEquip);
extern bool FUN_1403fb100(const TESObjectREFR* self, TESBoundObject* apObject, unsigned int* apuiStackIndex);
extern bool FUN_140e1bcd0(ActorEquipManager* self, Actor* apActor, const BGSObjectInstance& arObject,
                          unsigned int auiStackID, unsigned int auiNumber, const BGSEquipSlot* apSlot, bool abQueueEquip,
                          bool abForceEquip, bool abPlaySounds, bool abApplyNow, bool abLocked);
extern bool FUN_140315370(const TESObjectREFR& arRefrC);
extern bool FUN_140024370(const Actor* self);
extern const BGSKeyword* FUN_14019bef0();
extern bool FUN_140726f10(PackageLocation* self);
extern int FUN_140e2a740(const AIProcess* self);
extern void FUN_140e2a770(AIProcess* self, int ainumb);
extern TESObjectREFR* FUN_140726700(const PackageLocation* self);
extern int FUN_140726610(const PackageLocation* self);
extern bool FUN_140daf860(const Actor* self);
extern bool FUN_140daea10(Actor* self, float afTargetAngle, float afAngleTolerance);
extern bool FUN_140e2cc80(const AIProcess* self, Actor* apActor, TESPackage* apPackage);
extern bool FUN_140d71d40(const Actor* self);
extern TESObjectREFR* FUN_140d7f140(Actor* self, const NiPoint3& arLocation, bool abLand, bool abCrash);
extern void FUN_140d812f0(Actor* self, TESObjectREFR* apLandingMarker, bool abAllowSearch, bool abAllowSearchNearDest,
                          bool abUseFlightHeightOffset, bool abProceduralCrashLandC);
extern void FUN_140e2ad80(AIProcess* self, Actor* apActor, bool abNewpackage, bool abIterateindex, int aeMoveMode,
                          bool abSecondLoc);
extern bool FUN_140e57110(AIProcess* self, Actor* apActor);
extern bool FUN_140e5a200(AIProcess* self, Actor* apActor);
extern void FUN_140e5aa80(AIProcess* self, Actor* apActor);
extern void FUN_140e700a0(AIProcess* self, Actor* apActor, bool abInterateIndex);
extern void FUN_140e5b050(AIProcess* self, Actor* apActor);
extern void FUN_140e5b800(AIProcess* self, Actor* apActor);
extern void FUN_140e5bbe0(AIProcess* self, Actor* apActor);
extern void FUN_140e5d180(AIProcess* self, Actor* apActor, TESObjectREFR* apRef);
extern bool FUN_140e55980(AIProcess* self, Actor* apActor, bool abInterateindex);
extern bool FUN_140e3cd00(AIProcess* self, Actor* apActor);
extern void FUN_140e5c830(AIProcess* self, Actor* apActor);
extern void FUN_140e7c950(AIProcess* self, Actor* apActor);
extern void FUN_140e2cd70(AIProcess* self, Actor* apActor);
extern void FUN_140e5d4b0(AIProcess* self, Actor* apActor, TESObjectREFR* apTarget);
extern void FUN_140e5d640(AIProcess* self, Actor* apActor);
extern void FUN_140e5d6f0(AIProcess* self, Actor* apActor);
extern void FUN_140e54a30(AIProcess* self, Actor* apActor);
extern void FUN_140e5dcd0(AIProcess* self, Actor* apActor);
extern void FUN_140e36910(AIProcess* self, Actor* apActor);
extern void FUN_140e37560(AIProcess* self, Actor* apActor);
extern void FUN_140e58310(AIProcess* self, Actor* apActor);
extern void FUN_140e5e190(AIProcess* self, Actor* apActor);
extern void FUN_140e817d0(AIProcess* self, Actor* apActor);
extern bool FUN_140e6fe70(AIProcess* self, Actor* apActor);
// the PDB names 0x14071b690 TESPackage::GetGuardPackageData (a folded body); the listing reads a float at +0x10
// (+0x187e), TESFollowPackageData::fTriggerRadius
extern const TESFollowPackageData* FUN_14071b690(const TESPackage* self);
extern PackageLocation* FUN_140717ee0(TESPackage* self);
extern bool FUN_14071c510(TESPackage* self, Actor* apActor, float afRadius);
extern int FUN_140eb1840(PlayerCharacter* self);
extern void FUN_140717de0(TESPackage* self, TESObjectREFR* pref, bool abVal);
extern TESPackage* FUN_140da8e60(const Actor* self);
extern int FUN_1407295d0(const PackageTarget* self);
extern void FUN_140daeda0(Actor* self, float afDecelerationMult);
extern void FUN_140e83100(AIProcess* self, Actor* apActor);
extern bool FUN_140e2aaa0(AIProcess* self, Actor* apActor, TESTopic* apGreetTopic, TESTopicInfo* apGreetTopicInfo,
                          bool abForceSub, bool abStop, bool abQue, bool abSayCallBack);
extern void FUN_140e5e6f0(AIProcess* self, Actor* apActor);
extern bool FUN_140e73480(AIProcess* self, Actor* apActor);
extern void FUN_140e7b970(AIProcess* self, short aivalue);
extern void FUN_140e5ebc0(AIProcess* self, Actor* apActor);
extern void FUN_140e5ef50(AIProcess* self, Actor* apActor, const NiPoint3* apCenter, float afRadius);
extern void FUN_140e5fc50(AIProcess* self, Actor* apActor);
extern void FUN_140e3abd0(AIProcess* self, Actor* apActor);
extern void FUN_140e590c0(AIProcess* self, Actor* apActor, TESObjectREFR* apLocRef);
extern void FUN_140e2a9e0(AIProcess* self, Actor* apActor, bool abFlag, int aeMovemode, bool abPursuit);
extern void FUN_140e57da0(AIProcess* self, Actor* apActor);
extern bool FUN_140d96030(Actor* self);
extern TESObjectREFR* FUN_140ca3110(MenuTopicManager* self);
extern bool FUN_140e3a4d0(AIProcess* self, Actor* apActor, int aeType, int aeSubtype, TESObjectREFR* apTarget,
                          BGSDialogueBranch* apBranch, bool abForceSub, bool abStop, bool abQue, bool abSayCallBack);
extern void FUN_140e2aa10(AIProcess* self, Actor* apActor, int aeMoveMode);
extern void FUN_140e2aa30(AIProcess* self, Actor* apActor);
extern void FUN_140e47d80(AIProcess* self, Actor* apActor);
extern bool FUN_1404de3d0(const Actor* self);
extern void FUN_140e307b0(AIProcess* self, Actor* apActor, bool abNewPackage, bool abPackageDone, float afSeconds);
extern void FUN_140e55020(AIProcess* self, Actor* apActor);
extern void FUN_140e5b540(AIProcess* self, Actor* apActor);
extern void FUN_140d73df0(Actor* self, bool abflag);
extern bool FUN_140e2ba80(const AIProcess* self);
extern bool FUN_140717cf0(const TESPackage* self);
extern void FUN_140e43b10(AIProcess* self, Actor* apActor, TESPackage* apPack);
extern void FUN_140e2baa0(AIProcess* self, bool abFlag);
extern const TESPatrolPackageData* FUN_14071b670(const TESPackage* self);
extern void FUN_140e2a1f0(AIProcess* self, bool abValue);
extern void FUN_140e2a670(AIProcess* self, Actor& arActor);
extern void FUN_140e2bcb0(AIProcess* self, Actor* apMob);
extern void* FUN_140e33e70(ObjectstoAcquire* self, unsigned int arg0);
extern void FUN_140e34610(BSSimpleList<ObjectstoAcquire*>* self, ObjectstoAcquire* const& item, void* apDeallocateFn,
                          void* apArg);
extern void FUN_1400b4b70(BSSimpleList<TESObjectREFR*>* self, void* apDeallocateFn, void* apArg);
extern bool FUN_140e2a210(const AIProcess* self);
extern void FUN_140e3b170(AIProcess* self, TESForm* apTarget, Actor* apActor);
extern void FUN_140e796e0(AIProcess* self, Actor* apActor, bool abFade);

extern float DAT_145ac7444;   // fSpecialIdleTime
extern float DAT_143794de0;
extern int DAT_145aa4258;
extern PlayerCharacter* DAT_145aa4388;
extern MenuTopicManager* DAT_1458ceb30;
extern float DAT_14371aa18;
extern float DAT_145b5b6d0;
extern TES* DAT_145aa4288;
extern BGSAIOperationsMeter* DAT_145a01710;
extern float DAT_143719c08;
extern float DAT_143719c20;
extern float DAT_143719c38;
extern float DAT_143719c50;
extern float DAT_1437193a8;
extern Actor* DAT_1459d6fd0;
extern Calendar* DAT_1458d0ac0;
extern float DAT_14371c338;
extern float DAT_14371af40;
extern ActorEquipManager* DAT_1459d75c8;
extern float DAT_145ac74d8; // DEG_1
extern float DAT_14371c2c0;
extern float DAT_143794ca0;
extern int DAT_14371af28;
extern float DAT_14371b5b8;
extern float DAT_14371b1b0;
extern TESPackage* DAT_1459dba98;
// procedure lists per package procedure type
extern int* DAT_143797790[];
// literal-pool constants the listing loads, bound at their addresses
// (FLT_MAX, 1.0f, -1.0f and the fabsf mask are written as literals: the listing keeps them in xmm6, xmm10, xmm7 and
// xmm8 across the function, which a load from a named global cannot give)
extern const float DAT_142c9bdc0; // FLT_MIN
extern const float DAT_142c4b7a8; // 100.0f

// AIProcess::UpdateHigh as a free function taking this (departs from the PDB member): the kit AIProcess declares
// no member functions; the bytes are the same.
// src: PC_PDB_2019 0x140e4bab0
void FUN_140e4bab0(AIProcess* self, Actor* apActor) {
    DAT_145ac7444 = DAT_143794de0;
    if (FUN_140e2a1d0(self) > 0.0f && apActor->nLifeState != 7) {
        FUN_140e2a1b0(self);
        if (FUN_140da74b0(apActor, true) && FUN_140e2a1d0(self) < 0.0f)
            FUN_140e2add0(self, false);
    }
    if (self->pMiddleHigh->bStopIdleFailed)
        FUN_140e358c0(self, *apActor, true, true);
    if (!apActor || !REFRVIRT(apActor)->Get3D() || IsDeleted(apActor) || IsDisabled(apActor))
        return;
    bool bGlobalFlag = DAT_145aa4258 != 0;
    BSFaceGenNiNode* pFaceNode = REFRVIRT(apActor)->GetFaceNodeSkinned();
    if (pFaceNode) {
        if (GetHeadTrackTarget(self).iBits != DAT_1438cce04.iBits)
            pFaceNode->usFlags |= 0x400;
        else
            pFaceNode->usFlags &= ~0x400;
        FUN_140e35ef0(self, apActor);
    }
    self->pHigh->fDistanceSqFromPlayer = FUN_14040f6f0(apActor, DAT_145aa4388, false, false, true);
    if (self->pHigh->bQueuedActivation) {
        if (GetLastSpeakerBits(DAT_1458ceb30) != ACTORCALLS(apActor)->FUN_140d89690().iBits) {
            if (!DAT_1458ceb30->bMenuOpen && !(DAT_14371aa18 * DAT_14371aa18 > self->pHigh->fDistanceSqFromPlayer)) {
                FUN_1412b9d30();
                DAT_1458ceb30->bMenuOpen = false;
                self->pHigh->bQueuedActivation = false;
                self->pHigh->uiActivateTopicID = 0;
            } else if (REFRVIRT(apActor)->GetCurrentScene()) {
                self->pHigh->bQueuedActivation = false;
                self->pHigh->uiActivateTopicID = 0;
            } else if (ACTORCALLS(apActor)->FUN_140d7e0e0(GetTopicInfo(self->pHigh->uiActivateTopicID),
                                                          self->pHigh->bForceGreeting == false)) {
                self->pHigh->bQueuedActivation = false;
                self->pHigh->uiActivateTopicID = 0;
            }
        } else {
            if (!REFRVIRT(apActor)->IsTalking()) {
                self->pHigh->fAwarePlayerTimer -= DAT_145b5b6d0;
                if (self->pHigh->fAwarePlayerTimer < 0.0f) {
                    TESForm* pTopicInfo = FUN_140152c90(self->pHigh->uiActivateTopicID);
                    if (REFRVIRT(apActor)->SetDialoguewithPlayer(true, self->pHigh->bForceGreeting,
                                                                 static_cast<TESTopicInfo*>(pTopicInfo))) {
                        self->pHigh->bQueuedActivation = false;
                        self->pHigh->uiActivateTopicID = 0;
                    }
                }
                return;
            }
            if (DAT_1458ceb30->bMenuOpen) {
                if (FUN_140daf800(apActor))
                    FUN_140daeec0(apActor);
                return;
            }
        }
    } else {
        self->pHigh->bQueuedActivation = false;
        self->pHigh->uiActivateTopicID = 0;
    }
    TESObjectCELL* pParentCell = apActor->pParentCell;
    int eSitSleepState = reinterpret_cast<ActorStateVirt&>(static_cast<ActorState&>(*apActor)).DoGetSitSleepState();
    if (!pParentCell || pParentCell->cCellState != 8 || static_cast<unsigned int>(self->pHigh->eFadeState - 3) <= 1)
        return;
    if (apActor->nLifeState == 5) {
        if (self->pHigh->fFadeAlpha > 0.0f)
            return;
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptargetRef(
            ACTORCALLS(apActor)->FUN_140d7f650());
        FUN_140d7f6f0(apActor, 0);
        if (sptargetRef) {
            REFRVIRT(apActor)->SetPosition(sptargetRef->data.Location, true);
            FUN_14040d170(apActor, GetParentCell(sptargetRef), FUN_14040f290(sptargetRef));
        }
        self->pHigh->eFadeState = 1;
        REFRVIRT(apActor)->Resurrect(true, true);
        FUN_140e74960(self);
        TESObjectCELL* pCell = apActor->pParentCell;
        if (pCell && FUN_1400f73a0(DAT_145aa4288, pCell, false)) {
            REFRVIRT(apActor)->Set3D(0, true);
            FUN_1400e3d80(GetModelLoader(), apActor, FUN_1400f8b00(DAT_145aa4288, pCell, 0), false);
        }
        return;
    }
    if (!bGlobalFlag)
        FUN_140e4a620(self, apActor);
    if (!self->pHigh->bpCapLineFailed && !self->pHigh->bpCapLineFired) {
        if (self->pHigh->fPCapVoiceFailsafeTimer == FLT_MAX)
            self->pHigh->fPCapVoiceFailsafeTimer = 0.0f;
        self->pHigh->fPCapVoiceFailsafeTimer += DAT_145b5b6d0;
        if (self->pHigh->fPCapVoiceFailsafeTimer >= 1.0f) {
            if (!REFRVIRT(apActor)->IsTalking()) {
                DialogueItem* pGreeting = FUN_140e3ab30(self);
                if (pGreeting) {
                    DialogueResponse* pResponse = FUN_140ca0c20(pGreeting);
                    if (pResponse) {
                        BGSSoundOutput* pOutputModel = 0;
                        TESTopicInfo* pInfo = pGreeting->pInfo;
                        if (pInfo->FUN_14042d1b0())
                            pOutputModel = pInfo->FUN_140622bf0();
                        FUN_140e495d0(self, pResponse, apActor, pOutputModel, true);
                    }
                }
            }
            self->pHigh->bpCapLineFired = true;
            self->pHigh->fPCapVoiceFailsafeTimer = FLT_MAX;
            self->pHigh->bpCapLineFailed = false;
        }
    }
    if (!self->pHigh->bGreetingFlag && FUN_140daa580(apActor, DAT_145aa4388, 3) > 0) {
        self->pHigh->fGreetingTimer -= DAT_145b5b6d0;
        self->pHigh->fExclusiveTimer -= DAT_145b5b6d0;
    }
    if (apActor->nLifeState == 1 && REFRVIRT(apActor)->Get3D())
        self->pHigh->fDyingTimer -= DAT_145b5b6d0;
    bool bSkippedUpdate = self->pHigh->bSkippedUpdate;
    self->pHigh->bSkippedUpdate = false;
    FUN_140e63060(*self->pHigh, *self->pMiddleHigh, apActor, FUN_140e703c0(self, *apActor));
    if (!IsHeadTracking(apActor))
        FUN_1409c0af0(self->pHigh->uiEyeTrackHandle);
    else
        FUN_1409c0b80(self->pHigh->uiEyeTrackHandle);
    FUN_140e7c9a0(self, *apActor, DAT_145b5b6d0);
    FUN_140e7a670(self, *apActor, DAT_145b5b6d0);
    if (self->pHigh->hQueuedDialogueTarget.iBits != DAT_1438cce04.iBits) {
        NiPointer<Actor> spact;
        FUN_140023740(self->pHigh->hQueuedDialogueTarget, spact);
        if (spact && spact->pCurrentProcess) {
            TESPackage* pTargetPackage = spact->pCurrentProcess->CurrentPackage.pPackage;
            if (pTargetPackage && pTargetPackage->PackData.cPackType == 0x1c) {
                REFRVIRT(apActor)->PutCreatedPackage(pTargetPackage, false, true, false);
                FUN_140e2a6a0(self, 2);
            } else {
                REFRVIRT(apActor)->InitiateDialogue(spact, 0, 0);
                SetQueuedDialogueTarget(GetCurrentProcess(spact), ACTORCALLS(apActor)->FUN_140d89690());
            }
            FUN_140e39c40(self, ACTORCALLS(static_cast<Actor*>(spact))->FUN_140d89690());
        }
        self->pHigh->hQueuedDialogueTarget.iBits = DAT_1438cce04.iBits;
    }
    if (!REFRVIRT(apActor)->GetCurrentScene() && self->pHigh->uiRandomEventID == 0xffffffff)
        self->pHigh->fCheckToTalkTimer -= DAT_145b5b6d0;
    if (apActor->nLifeState == 1) {
        if (!bGlobalFlag || (self->pHigh && self->pHigh->bGreetingFlag))
            FUN_140e4ac30(self, apActor);
        if (!(GetDyingTimer(self) != FLT_MAX && GetDyingTimer(self) > 0.0f))
            FUN_140da8870(apActor);
        return;
    }
    if (bSkippedUpdate)
        FUN_140d99110(apActor, false);
    if (apActor->nLifeState == 3) {
        if (FUN_140e83950(self, apActor))
            FUN_140e4b420(self, apActor);
        else if (self->pHigh->bPickNewIdle)
            FUN_140e37930(self, apActor);
        FUN_140e29120(apActor->pCurrentProcess);
        return;
    }
    if (DAT_145ac7a08 - self->pHigh->UpdateDetectionTimer.fStartTime >= self->pHigh->UpdateDetectionTimer.fTargetTime &&
        FUN_1406a2e80(DAT_145a01710)) {
        FUN_140e465d0(self, apActor);
        StartTimer(self->pHigh->UpdateDetectionTimer, DAT_145aa4258 ? FUN_141b12e50(DAT_143719c38, DAT_143719c50)
                                                                    : FUN_141b12e50(DAT_143719c08, DAT_143719c20));
    }
    if (self->pHigh->fDetectionModifierTimer > 0.0f)
        self->pHigh->fDetectionModifierTimer -= DAT_145b5b6d0;
    else
        self->pHigh->fDetectionModifier = 0.0f;
    {
        NiPointer<TESObjectREFR> sppathlookattarg;
        FUN_14000ab60(self->pHigh->hPathLookAtTarget, sppathlookattarg);
        if (sppathlookattarg)
            FUN_140dafad0(apActor, sppathlookattarg->data.Location, DAT_142c9bdc0, 1.0f, 1.0f);
        bool bInCombat = FUN_140dff2b0(apActor);
        if (!apActor->pCombatController)
            FUN_140e2a4f0(self, false);
        TESPackage* pPackage = FUN_140e2a710(self);
        NiPointer<TESObjectREFR> sptarget;
        FUN_14000ab60(self->hTarget, sptarget);
        if (apActor != DAT_1459d6fd0) {
            if (!bInCombat && !FUN_140e23070(&static_cast<ActorState&>(*apActor), 0x400)) {
                FUN_140e4ac30(self, apActor);
                if (!bGlobalFlag) {
                    if (!REFRVIRT(apActor)->GetCurrentScene() && !FUN_140eb2e80(DAT_145aa4388) &&
                        !IsFartherThan(DAT_145aa4388, apActor, DAT_1437193a8))
                        FUN_140e39e10(self, apActor);
                    FUN_140e76f60(self, apActor);
                }
            }
            FUN_140e4b750(self, apActor);
        }
        if (self->pHigh)
            self->pHigh->pSandBoxLocation = 0;
        bool bNewPackage = false;
        bool bForceNewPackage = false;
        pPackage = FUN_140e2a710(self);
        if (self->pHigh->fScriptPackageEndTime != 0.0f &&
            fabsf(FUN_140d1dae0(DAT_1458d0ac0) - self->CurrentPackage.fPackageStartTime) * DAT_142c4b7a8 >=
                self->pHigh->fScriptPackageEndTime) {
            self->pHigh->fPackageEvalTimer = 0.0f;
            bForceNewPackage = true;
            FUN_140e2a800(self, apActor, 3);
            if (pPackage && FUN_140717cc0(pPackage))
                FUN_140da6e10(apActor, pPackage, FUN_140d1dac0(DAT_1458d0ac0));
        }
        if (self->CurrentPackage.pPackage)
            bForceNewPackage = FUN_140717dd0(self->CurrentPackage.pPackage);
        if (!(self->pHigh && self->pHigh->pCommandPackage) &&
            !(self->CurrentPackage.pPackage && FUN_14071c7d0(self->CurrentPackage.pPackage))) {
            bNewPackage = FUN_140e28f80(self, apActor, bForceNewPackage);
            if (FUN_140e72bb0(self))
                bNewPackage = false;
        }
        pPackage = FUN_140e2a710(self);
        if (apActor != DAT_145aa4388 && !bInCombat && (bNewPackage || (!pPackage && !FUN_140daf7c0(apActor)))) {
            FUN_140e77520(self, apActor);
            TESPackage* pNewPackage = FUN_140e2a710(self);
            if (pNewPackage) {
                PackageTarget* pPackTarget = pNewPackage->pPackTarg;
                if (pPackTarget && FUN_140729520(pPackTarget) != 0 && FUN_140729520(pPackTarget) != 3)
                    self->iNumberItemsActivate = FUN_14071c730(pNewPackage);
            }
        }
        pPackage = FUN_140e2a710(self);
        if (bNewPackage) {
            FUN_140d904b0(apActor);
            FUN_140e29280(self, apActor, false);
        }
        if (!(self->pHigh && self->pHigh->pCommandPackage)) {
            if (self->pHigh->fAwarePlayerTimer >= 0.0f ||
                (FUN_140e72bb0(self) && FUN_140e72bb0(self)->PackData.cPackType == 1)) {
                if (self->pHigh->fAwarePlayerTimer <= 0.0f && !REFRVIRT(DAT_145aa4388)->IsTalking() &&
                    !(self->pHigh && self->pHigh->bDialoguewithPlayer) && FUN_140e72bb0(self) &&
                    FUN_140e72bb0(self)->PackData.cPackType == 1) {
                    self->pHigh->fAwarePlayerTimer = 0.0f;
                    FUN_140e72c50(self, *apActor);
                    FUN_140e454a0(self, apActor, true);
                    FUN_140e2a310(self);
                    pPackage = FUN_140e2a710(self);
                } else {
                    self->pHigh->fAwarePlayerTimer -= DAT_145b5b6d0;
                }
            }
        }
        FUN_14000ab60(self->hTarget, sptarget);
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spfurn(
            static_cast<AIProcessCalls*>(self)->FUN_140e75370());
        TESPackage* pRunningPackage = pPackage;
        ActorPackage* pActorPackage = self->CurrentPackage.pPackage ? &self->CurrentPackage : 0;
        if (FUN_140e738e0(self))
            pRunningPackage = self->CurrentPackage.pPackage;
        bool bFurnitureFree = true;
        if (spfurn) {
            bool bMount = AsActor(spfurn) && IsMount(AsActor(spfurn));
            if (FUN_14047c9a0(spfurn) || bMount)
                bFurnitureFree = IsFurnitureFree(spfurn, apActor, bMount, DAT_14371c338);
        }
        if (pRunningPackage && ((pRunningPackage->PackData.iPackFlags >> 16) & 1))
            FUN_140717950(pRunningPackage, false);
        if (apActor->nLifeState != 7 && FUN_140e04080(apActor)) {
            if (!bInCombat &&
                ((bFurnitureFree &&
                  ((IsActorFlagSet(apActor, 26) &&
                    HasKeyword(apActor, static_cast<BGSKeyword*>(FUN_14006b2a0().pObjectArray[250])) &&
                    GetWeaponState(DAT_145aa4388) >= 3 &&
                    IsCloserThan(apActor, DAT_145aa4388, DAT_14371af40)) ||
                   (pActorPackage && IsModifiedFlagSet(pActorPackage, 23)))) ||
                 FUN_140e2adb0(self) || self->pHigh->bWeaponAlertDrawn || self->pHigh->bFistsDrawn)) {
                if (eSitSleepState == 0) {
                    if (pRunningPackage && pRunningPackage->PackData.cPackType == 0x1c && apActor == sptarget) {
                        if (pActorPackage && IsModifiedFlagSet(pActorPackage, 23)) {
                            BSScrapArray<EquippedItem> weaponArray;
                            FUN_140e67610(self, 0x2b, &weaponArray);
                            if (self->pHigh->bFistsDrawn && !self->pHigh->bProcedureDoesEquip && weaponArray.size) {
                                FUN_140e1c650(DAT_1459d75c8, apActor, weaponArray, true);
                            } else if (!weaponArray.size && !self->pHigh->bProcedureDoesEquip) {
                                TESForm* pBestWeapon = ACTORCALLS(apActor)->FUN_1403ff8a0(7, -1, false, 0).pObject;
                                if (pBestWeapon && !FUN_1403fb100(apActor, static_cast<TESBoundObject*>(pBestWeapon), 0)) {
                                    BGSObjectInstance BestWeapon(pBestWeapon, 0);
                                    FUN_140e1bcd0(DAT_1459d75c8, apActor, BestWeapon, 0, 1, 0, true, false, true, false,
                                                  false);
                                }
                            }
                            REFRVIRT(apActor)->DrawWeaponMagicHands(true);
                        } else {
                            REFRVIRT(apActor)->DrawWeaponMagicHands(false);
                        }
                    } else if (GetWeaponState(apActor) < 3) {
                        BSScrapArray<EquippedItem> weaponArray;
                        FUN_140e67610(self, 0x2b, &weaponArray);
                        if (self->pHigh->bFistsDrawn && !self->pHigh->bProcedureDoesEquip && weaponArray.size) {
                            FUN_140e1c650(DAT_1459d75c8, apActor, weaponArray, true);
                        } else if (!weaponArray.size && !self->pHigh->bProcedureDoesEquip) {
                            TESForm* pBestWeapon = ACTORCALLS(apActor)->FUN_1403ff8a0(7, -1, false, 0).pObject;
                            if (pBestWeapon && !FUN_1403fb100(apActor, static_cast<TESBoundObject*>(pBestWeapon), 0)) {
                                BGSObjectInstance BestWeapon(pBestWeapon, 0);
                                FUN_140e1bcd0(DAT_1459d75c8, apActor, BestWeapon, 0, 1, 0, true, false, true, false,
                                              false);
                            }
                        }
                        REFRVIRT(apActor)->DrawWeaponMagicHands(true);
                    }
                }
            } else if (apActor != DAT_145aa4388 && !FUN_140e2adb0(self) && !bInCombat) {
                if ((!spfurn || !FUN_140315370(*spfurn) ||
                     (FUN_140024370(apActor) &&
                      !HasKeyword(apActor, FUN_14019bef0()))) &&
                    GetWeaponState(apActor) >= 3)
                    REFRVIRT(apActor)->DrawWeaponMagicHands(false);
            }
        }
        if (pPackage && pPackage->ePROCEDURE_TYPE != -1) {
            if (!REFRVIRT(apActor)->IsDead(true)) {
                NiPointer<TESObjectREFR> sploc;
                FUN_14000ab60(self->hGenericLocation, sploc);
                if (pPackage->pPackLoc && FUN_140726f10(pPackage->pPackLoc) &&
                    DAT_143797790[GetProcedureType(pPackage)][FUN_140e2a740(self)] != 0x37) {
                    if (!sploc) {
                        FUN_140e29280(self, apActor, false);
                        FUN_140e2a770(self, 0);
                    } else if (FUN_14047c9a0(sploc) && eSitSleepState == 0) {
                        FUN_140e2a770(self, 0);
                    }
                }
                if (!bInCombat && FUN_140daf7c0(apActor) && pPackage->pPackLoc &&
                    pPackage->IsActorAtLocation(apActor, false, -1.0f, false)) {
                    char cPackType = pPackage->PackData.cPackType;
                    if (cPackType != 12 && cPackType != 14 && cPackType != 16 && cPackType != 36 &&
                        !(self->pHigh && self->pHigh->bGreetingFlag)) {
                        TESObjectREFR* pLocRef = FUN_140726700(pPackage->pPackLoc);
                        if (sploc)
                            pLocRef = sploc;
                        if (pLocRef &&
                            (pLocRef->data.pObjectReference->IsHeadingMarker() ||
                             FUN_140726610(pPackage->pPackLoc) == 3) &&
                            !FUN_140daf860(apActor) && eSitSleepState == 0 &&
                            fabsf(pLocRef->data.Angle.z - apActor->data.Angle.z) > DAT_145ac74d8)
                            FUN_140daea10(apActor, pLocRef->data.Angle.z, DAT_143794ca0 * DAT_14371c2c0);
                    }
                }
                int eProcedure = DAT_143797790[GetProcedureType(pPackage)][FUN_140e2a740(self)];
                if (!FUN_140e2cc80(self, apActor, pPackage))
                    eProcedure = -1;
                if (apActor->nFlyState != 0 && apActor->nFlyState != 5 && eProcedure != -1 && FUN_140d71d40(apActor) &&
                    eProcedure != 0x35) {
                    TESObjectREFR* pLandingZone = FUN_140d7f140(apActor, DAT_145aa4388->data.Location, true, true);
                    if (pLandingZone) {
                        FUN_140d812f0(apActor, pLandingZone, false, false, false, false);
                        return;
                    }
                }
                switch (eProcedure) {
                case 0:
                    FUN_140e2ad80(self, apActor, bNewPackage, true, -1, false);
                    break;
                case 27:
                    FUN_140e57110(self, apActor);
                    break;
                case 48:
                    FUN_140e5a200(self, apActor);
                    break;
                case 30:
                    FUN_140e5aa80(self, apActor);
                    break;
                case 34:
                    FUN_140e700a0(self, apActor, true);
                    break;
                case 36:
                    FUN_140e5b050(self, apActor);
                    break;
                case 38:
                    FUN_140e5b800(self, apActor);
                    break;
                case 44:
                    FUN_140e5bbe0(self, apActor);
                    break;
                case 42:
                    FUN_140e5d180(self, apActor, sptarget);
                    break;
                case 2:
                    FUN_140e55980(self, apActor, true);
                    break;
                case 19:
                    FUN_140e5c830(self, apActor);
                    break;
                case 25:
                    FUN_140e7c950(self, apActor);
                    break;
                case 22:
                    FUN_140e2cd70(self, apActor);
                    FUN_140e5d4b0(self, apActor, sptarget);
                    break;
                case 23:
                    FUN_140e5d640(self, apActor);
                    break;
                case 3:
                    FUN_140e5d6f0(self, apActor);
                    break;
                case 33:
                    FUN_140e54a30(self, apActor);
                    break;
                case 26:
                    FUN_140e5dcd0(self, apActor);
                    break;
                case 28:
                    FUN_140e36910(self, apActor);
                    break;
                case 51:
                    FUN_140e37560(self, apActor);
                    break;
                case 29:
                    FUN_140e58310(self, apActor);
                    break;
                case 40:
                    FUN_140e5e190(self, apActor);
                    break;
                case 50:
                    FUN_140e817d0(self, apActor);
                    break;
                case 12:
                    if (bInCombat) {
                        FUN_140e2a800(self, apActor, 1);
                    } else {
                        if (!sptarget) {
                            FUN_140e6fe70(self, apActor);
                            FUN_140e2a800(self, apActor, 1);
                        } else if (pPackage->PackData.cPackType == 1) {
                            const TESFollowPackageData* pFollowData = FUN_14071b690(pPackage);
                            if (pPackage->ePROCEDURE_TYPE == 7 && FUN_140717ee0(pPackage)) {
                                if (FUN_14071c510(pPackage, apActor, pFollowData->fTriggerRadius))
                                    FUN_140e2a800(self, apActor, 1);
                            } else {
                                if (FUN_140eb1840(DAT_145aa4388) < GetIntSetting(DAT_14371af28))
                                    FUN_140e2a800(self, apActor, 1);
                            }
                        } else if (!IsDeleted(sptarget) && !IsDisabled(sptarget)) {
                            if (REFRVIRT(static_cast<TESObjectREFR*>(sptarget))->IsDead(true)) {
                                FUN_140717de0(pPackage, sptarget, true);
                                return;
                            }
                            if (pPackage->PackData.cPackType == 0xf) {
                                FUN_140e2a800(self, apActor, -1);
                                return;
                            }
                            if (pPackage->PackData.cPackType != 0x1c && !((pPackage->PackData.iPackFlags >> 16) & 1)) {
                                if (FUN_140da8e60(apActor)->PackData.cPackType == 1) {
                                    if (IsFartherThan(apActor, sptarget,
                                                      static_cast<float>(FUN_1407295d0(pPackage->pPackTarg))))
                                        FUN_140e2a800(self, apActor, 1);
                                } else if (pPackage->ePROCEDURE_TYPE == 0x14) {
                                    float fHour = FUN_140d1dae0(DAT_1458d0ac0);
                                    if (fHour >= self->pHigh->fDetectListTimer + DAT_14371b5b8) {
                                        self->pHigh->fDetectListTimer = fHour;
                                        FUN_140e2a800(self, apActor, -1);
                                    }
                                }
                            }
                        } else {
                            if (IsDeleted(sptarget))
                                FUN_140717de0(pPackage, sptarget, true);
                            FUN_140e2a800(self, apActor, 1);
                        }
                        FUN_140daeda0(apActor, 1.0f);
                    }
                    break;
                case 11:
                    FUN_140e83100(self, apActor);
                    break;
                case 15:
                    FUN_140e2aaa0(self, apActor, 0, 0, false, false, true, false);
                    break;
                case 20:
                    FUN_140e5e6f0(self, apActor);
                    break;
                case 21:
                    if (!FUN_140e73480(self, apActor))
                        FUN_140e7b970(self, 0);
                    break;
                case 16:
                    FUN_140e5ebc0(self, apActor);
                    break;
                case 13:
                    FUN_140e55980(self, apActor, false);
                    break;
                case 1:
                    FUN_140e5ef50(self, apActor, 0, -1.0f);
                    break;
                case 4:
                    FUN_140e5fc50(self, apActor);
                    break;
                case 17:
                    FUN_140e3abd0(self, apActor);
                    break;
                case 5:
                    FUN_140e590c0(self, apActor, 0);
                    break;
                case 6:
                    FUN_140e2a9e0(self, apActor, true, -1, false);
                    break;
                case 8:
                    FUN_140e57da0(self, apActor);
                    break;
                case 14:
                    if (!FUN_140d96030(apActor) && GetGreetingTimer(self) < 0.0f) {
                        if (!DAT_145aa4388->bGreetingPlayer && !FUN_140ca3110(DAT_1458ceb30)) {
                            NiPointer<TESObjectREFR> sptarget2;
                            FUN_14000ab60(self->hTarget, sptarget2);
                            if (sptarget2)
                                FUN_140e3a4d0(self, apActor, 7, 0x62, sptarget2, 0, true, false, false, false);
                        }
                        if (self->pHigh)
                            self->pHigh->fGreetingTimer = DAT_14371b1b0;
                    }
                    FUN_140e2aa10(self, apActor, 0);
                    break;
                case 9:
                    FUN_140e2aa30(self, apActor);
                    break;
                case 46:
                    FUN_140e47d80(self, apActor);
                    break;
                case 24:
                    if (IsMount(apActor) && !FUN_1404de3d0(apActor) && !IsActorStateFlagSet(apActor, 3))
                        FUN_140e2a800(self, apActor, 1);
                    break;
                case 31:
                case 45:
                    FUN_140e2a800(self, apActor, 1);
                    break;
                case 52:
                    FUN_140e307b0(self, apActor, bNewPackage, false, DAT_145b5b6d0);
                    break;
                case 53:
                    FUN_140e55020(self, apActor);
                    break;
                case 54:
                    FUN_140e5b540(self, apActor);
                    break;
                case 55: {
                    ActorPackage* pDoneActorPackage = self->CurrentPackage.pPackage ? &self->CurrentPackage : 0;
                    if (pDoneActorPackage && IsModifiedFlagSet(pDoneActorPackage, 23))
                        FUN_140d73df0(apActor, false);
                    if (!FUN_140e72bb0(self))
                        self->pHigh->fScriptPackageEndTime = 0.0f;
                    if (!FUN_140e2ba80(self) && !FUN_140717cf0(pPackage) && !FUN_14071c7d0(pPackage)) {
                        FUN_140e43b10(self, apActor, pPackage);
                        FUN_140e2baa0(self, true);
                    }
                    int eType = pPackage->ePROCEDURE_TYPE;
                    if (eType == 1 || eType == 4 || eType == 5 || eType == 39 || eType == 43) {
                        FUN_140e2a800(self, apActor, -1);
                        return;
                    }
                    if (eType == 33 || eType == 46 || eType == 48 || eType == 49)
                        FUN_140e307b0(self, apActor, bNewPackage, true, DAT_145b5b6d0);
                    if (pPackage->ePROCEDURE_TYPE == 36) {
                        const TESPatrolPackageData* pPatrolData = FUN_14071b670(pPackage);
                        bool bRepeatable = pPatrolData && pPatrolData->bRepeatable;
                        const PackageSchedule* pSchedule = &pPackage->packSched;
                        if ((pSchedule && static_cast<float>(pSchedule->PSData.iDuration) > 0.0f) || bRepeatable) {
                            if (bRepeatable)
                                FUN_140e2a800(self, apActor, -1);
                        } else {
                            FUN_140e2a1f0(self, true);
                            FUN_140e77520(self, apActor);
                            FUN_140e2a670(self, *apActor);
                            FUN_140e28f80(self, apActor, true);
                        }
                        return;
                    }
                    if (pPackage->ePROCEDURE_TYPE == 26 && pPackage->pPackTarg && FUN_14071c730(pPackage) == 0) {
                        FUN_140e2a800(self, apActor, -3);
                        return;
                    }
                    if (pPackage->PackData.cPackType == 3 || pPackage->PackData.cPackType == 4) {
                        FUN_140e2a800(self, apActor, -1);
                        return;
                    }
                    if (self->pHigh->bContinuingPackageforPC) {
                        FUN_140e2a800(self, apActor, -1);
                        FUN_140e2a1f0(self, false);
                        return;
                    }
                    if (FUN_140717cc0(pPackage))
                        FUN_140da6e10(apActor, pPackage, FUN_140d1dac0(DAT_1458d0ac0));
                    if (pPackage->ePROCEDURE_TYPE == 2 || pPackage->ePROCEDURE_TYPE == 24) {
                        if (FUN_140e2a210(self)) {
                            if (!sptarget) {
                                FUN_140e6fe70(self, apActor);
                                FUN_14000ab60(self->hTarget, sptarget);
                                if (!sptarget)
                                    return;
                            }
                            if (!FUN_14047c9a0(sptarget) || eSitSleepState != 0)
                                return;
                        }
                        FUN_140e2a800(self, apActor, -1);
                        return;
                    }
                    if (pPackage->packSched.PSData.iDuration != 0)
                        break;
                    if (!(self->pHigh && self->pHigh->bContinuingPackageforPC)) {
                        if (FUN_140e72bb0(self) && pPackage == FUN_140e72bb0(self)) {
                            FUN_140e72c50(self, *apActor);
                            pPackage = FUN_140e2a710(self);
                        } else if (FUN_140717cf0(pPackage)) {
                            if (FUN_14071c7d0(pPackage)) {
                                FUN_140e2a670(self, *apActor);
                                FUN_140e2bcb0(self, apActor);
                                pPackage = FUN_140e2a710(self);
                            }
                            FUN_140daf7c0(apActor);
                        }
                    }
                    if (pPackage && (FUN_140717cc0(pPackage) || IsPackFlagSet(pPackage, 1) || IsPackFlagSet(pPackage, 2)))
                        self->pHigh->fPackageEvalTimer = 0.0f;
                    if (self->pAcquireObject)
                        FUN_140e33e70(self->pAcquireObject, 1);
                    self->pAcquireObject = 0;
                    self->pItemBeingUsed = 0;
                    while (self->ObjectList.m_pkNext || self->ObjectList.m_item) {
                        ObjectstoAcquire* pobj = self->ObjectList.m_item;
                        if (pobj)
                            FUN_140e33e70(pobj, 1);
                        FUN_140e34610(&self->ObjectList, pobj, 0, 0);
                    }
                    self->pHigh->fDetectListTimer = 0.0f;
                    self->hGenericLocation.iBits = 0;
                    FUN_1400b4b70(&self->GenericLocationsList, 0, 0);
                    break;
                }
                }
                if (pPackage == FUN_140e2a710(self)) {
                    if (FUN_140e83950(self, apActor))
                        FUN_140e4b420(self, apActor);
                    if (self->pHigh->bPickNewIdle &&
                        (!self->pHigh || self->pHigh->fTryTalkIdleTimer == -1.0f ||
                         self->pHigh->fTryTalkIdleTimer > 1.0f)) {
                        if (!FUN_140e3cd00(self, apActor)) {
                            if (DAT_145aa4258 && self->pHigh->fIdleTimer > 0.0f)
                                self->pHigh->fIdleTimer -= DAT_145b5b6d0;
                            else
                                FUN_140e37930(self, apActor);
                        }
                    } else if (self->pHigh->bActivateDoor) {
                        FUN_140e3cd00(self, apActor);
                    }
                    if (self->pHigh->fActivateDoorFailedTimer > 0.0f) {
                        self->pHigh->fActivateDoorFailedTimer -= DAT_145b5b6d0;
                        if (self->pHigh->fActivateDoorFailedTimer <= 0.0f)
                            FUN_140e3cd00(self, apActor);
                    }
                }
            }
            if (apActor->pCurrentProcess && pPackage && self->pHigh->pRetrieveTarget && pPackage != DAT_1459dba98)
                FUN_140e3b170(apActor->pCurrentProcess, 0, apActor);
        }
    }
    FUN_140e29120(apActor->pCurrentProcess);
    FUN_140e796e0(self, apActor, true);
}
