#include "NiPoint3.h"
#include "Actor.h"
#include "AIProcess.h"
#include "MemoryManager.h"
#include <math.h>

class BSFaceGenAnimationData;
class BSPathingAvoidNodeArray;
class Calendar;
class PackageLocation;
class PlayerCharacter;
class TESPackageData;
class TESWorldSpace;

// Stand-ins for types the kit does not carry: PDB names and offsets, only the fields the listing touches.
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
    PACK_SCHED_DATA psData;
};
class TESPackage : public TESForm {
public:
    virtual bool IsActorAtLocation(Actor* apActor, bool bignoredistance, float afExtraRadius, bool bInfurniture); // +0x250
    virtual bool IsActorAtSecondLocation(Actor* apMobileObject, Actor* apPackageowner, bool bignoredistance,
                                         float afOtherRadius, bool bInfurniture);                                 // +0x258
    virtual bool IsActorAtRefTarget(Actor* apMobileObject, int aiExtraRadius);                                    // +0x260
    const NiPoint3 GetLocationCoord(Actor* apActor);
    bool GetFlag1() const { return (PackData.iPackFlags >> 1) & 1; }
    bool GetFlag2() const { return (PackData.iPackFlags >> 2) & 1; }
    PACKAGE_DATA PackData;     // 0x20
    TESPackageData* pPackData; // 0x30
    PackageLocation* pPackLoc; // 0x38
    char pad40[0x10];
    PackageSchedule packSched; // 0x50
    char pad5c[0x64];
    int ePROCEDURE_TYPE;       // 0xc0
    unsigned int uiRefCount;   // 0xc4
};
// TESBoundObject is only forward-declared in the kit; the listing calls TESForm::IsHeadingMarker on it (+0x511)
class TESBoundObject : public TESForm {};
struct HighProcessData {
    char pad000[0x368];
    float fDetectListTimer;       // 0x368
    char pad36c[0xc];
    float fPackageEvalTimer;      // 0x378
    char pad37c[0x1c];
    float fDelayTimer;            // 0x398
    char pad39c[0x40];
    float fGreetingTimer;         // 0x3dc
    char pad3e0[0x14];
    float fDyingTimer;            // 0x3f4
    char pad3f8[0x58];
    float fScriptPackageEndTime;  // 0x450
    char pad454[0x123];
    bool bContinuingPackageforPC; // 0x577
};

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* pObject) {
        if (m_pObject != pObject) {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

struct HandleEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer is a template member in the PDB; it
// is given here as the free function FUN_14000ab60 because the listing keeps the target pointers in rbx across
// calls and releases them without a reload (+0x30c, +0x82f), which this cl only does when it sees the callee body.
// EQUAL at its own address (big/tried/0x14080ec30).
// @f4-second-body 0x14000ab60
bool FUN_14000ab60(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle,
                   NiPointer<TESObjectREFR>& spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

// vftable stand-ins: the kit's Actor and TESObjectREFR carry no virtual list
#define VF4(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3();
#define VF8(p) VF4(p##x) VF4(p##y)
#define VF32(p) VF8(p##a) VF8(p##b) VF8(p##c) VF8(p##d)
struct RefrVirt {
    VF32(a) VF32(b) VF32(c) VF8(d)
    virtual void e0();
    virtual NiPoint3 GetStartingAngle(); // slot 105 (+0x348)
    VF32(f) VF32(g) VF8(h) VF8(i)
    virtual void j0(); virtual void j1(); virtual void j2(); virtual void j3(); virtual void j4(); virtual void j5();
    virtual bool IsDead(bool abNotEssential) const; // slot 192 (+0x600)
};
#define REFRVIRT(p) reinterpret_cast<RefrVirt*>(p)
// the kit's ActorState names slot 36 (+0x120) unresolved_vfunc_36 returning void; the listing reads its int
// result (+0x4e), so the slot is called through a stand-in (ActorState::DoGetSitSleepState in public layouts)
struct ActorStateVirt {
    VF32(a)
    virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3();
    virtual int DoGetSitSleepState() const; // slot 36 (+0x120)
};
// View of Actor with its ActorState base at +0x128, so the call is a member call on the actor: converting Actor*
// to the base pointer adds a null test that the listing does not have (+0x15)
struct ActorViewPad {
    virtual void pad_v0(); // keeps this base first
    char pad[0x120];
};
struct ActorView : ActorViewPad, ActorStateVirt {};

extern TESPackage* FUN_140e2a710(AIProcess* self);
extern void FUN_140da8870(Actor* self);
extern void FUN_140e3c000(AIProcess* self, Actor* apActor);
extern void FUN_140ea6970(PlayerCharacter* self);
extern BSFaceGenAnimationData* FUN_140e703c0(AIProcess* self, Actor& arActor);
extern void FUN_140e63060(HighProcessData& arData, MiddleHighProcessData& arMHData, Actor* apForActor,
                          BSFaceGenAnimationData* apFaceAnimData);
extern bool FUN_1403f4da0(const TESObjectREFR* self);
extern float FUN_140d1dae0(const Calendar* self);
extern void FUN_140e2a800(AIProcess* self, Actor* apActor, int ainumb);
extern bool FUN_140717cc0(TESPackage* self);
// the PDB names 0x140d1dac0 Calendar::GetHour (medium tier, unproven) returning float; the listing takes its
// result from al (+0x182), so it is declared with a char result
extern char FUN_140d1dac0(const Calendar* self);
extern void FUN_140da6e10(Actor* self, TESPackage* apPack, char acDay);
extern bool FUN_140e28f80(AIProcess* self, Actor* apActor, bool abFlag);
extern int FUN_14071c730(TESPackage* self);
extern bool FUN_140e2cc80(const AIProcess* self, Actor* apActor, TESPackage* apPackage);
extern int FUN_140e2a740(const AIProcess* self);
extern bool FUN_140e360d0(AIProcess* self, Actor* apActor);
extern void FUN_140e5aea0(AIProcess* self, Actor* apActor);
extern bool FUN_140e6fe70(AIProcess* self, Actor* apActor);
extern int FUN_140eb1840(PlayerCharacter* self);
extern unsigned int FUN_14071a940(TESPackage* self, Actor* apActor);
extern bool FUN_140e601b0(AIProcess* self, Actor* apActor);
extern bool FUN_140e59ac0(AIProcess* self, Actor* apActor);
extern void FUN_140e72ea0(AIProcess* self, Actor* apActor);
extern bool FUN_140e50090(AIProcess* self, Actor* apActor, bool abInterateIndex);
extern bool FUN_140e58840(AIProcess* self, Actor* apActor);
extern void FUN_140717de0(TESPackage* self, TESObjectREFR* pref, bool abVal);
extern int FUN_140726610(const PackageLocation* self);
extern bool FUN_140daf860(const Actor* self);
extern void FUN_140d720c0(Actor* self, float afAngle);
extern bool FUN_140daf7c0(const Actor* self);
extern TESObjectREFR* FUN_140726700(const PackageLocation* self);
extern TESPackage* FUN_140e72bb0(AIProcess* self);
extern TESPackage* FUN_140da8e60(const Actor* self);
extern float FUN_14071e690(TESPackage* self, Actor* apMobileObject, bool abSecondLoc);
extern TESWorldSpace* FUN_14071a150(TESPackage* self, Actor* apActor);
extern TESObjectCELL* FUN_14071a3c0(TESPackage* self, Actor* apActor);
extern bool FUN_140dae3f0(Actor* self, const NiPoint3& aGoalLocation, TESObjectCELL* apCell,
                          TESWorldSpace* apWorldSpace, float afTargetRadius, BSPathingAvoidNodeArray* apAvoidNodes);
extern int FUN_140db8920(const Actor* self);
extern void FUN_140e5b800(AIProcess* self, Actor* apActor);
extern void FUN_140e700a0(AIProcess* self, Actor* apActor, bool abInterateIndex);
extern void FUN_140e2f020(AIProcess* self, Actor* apActor, int emovemode);
extern void FUN_140e30080(AIProcess* self, Actor* apActor);
extern void FUN_140e36910(AIProcess* self, Actor* apActor);
extern void FUN_140e37560(AIProcess* self, Actor* apActor);
extern void FUN_140e58310(AIProcess* self, Actor* apActor);
extern void FUN_140e2fb20(AIProcess* self, Actor* apActor);
extern void FUN_140e5ebc0(AIProcess* self, Actor* apActor);
extern bool FUN_140e5fa00(AIProcess* self, Actor* apActor);
extern void FUN_140e307b0(AIProcess* self, Actor* apActor, bool abNewPackage, bool abPackageDone, float afSeconds);
extern int FUN_140d73dd0(const Actor* self);
extern void FUN_140e2a1f0(AIProcess* self, bool abValue);
extern void FUN_140e2a310(AIProcess* self);
extern void FUN_140e72c50(AIProcess* self, Actor& arActor);
extern bool FUN_140717cf0(const TESPackage* self);
extern bool FUN_14071c7d0(TESPackage* self);
extern void FUN_140e2bcb0(AIProcess* self, Actor* apMob);
extern void FUN_140e2a670(AIProcess* self, Actor& arActor);
extern void* FUN_140e33e70(ObjectstoAcquire* self, unsigned int arg0);
extern void FUN_140e34610(BSSimpleList<ObjectstoAcquire*>* self, ObjectstoAcquire* const& item, void* apDeallocateFn,
                          void* apArg);
extern void FUN_1400b4b70(BSSimpleList<TESObjectREFR*>* self, void* apDeallocateFn, void* apArg);
extern void FUN_140e29120(AIProcess* self);
extern void FUN_140db5fd0(Actor* self);

extern PlayerCharacter* DAT_145aa4388;
extern Calendar* DAT_1458d0ac0;
extern int DAT_14371af28;
// procedure lists per package procedure type
extern int* DAT_143797790[];

static inline bool IsDeleted(const TESForm* apForm) { return (apForm->iFormFlags >> 5) & 1; }
static inline bool IsDisabled(const TESForm* apForm) { return (apForm->iFormFlags >> 11) & 1; }
static inline void SetGreetingTimer(AIProcess* self, float afTimer) {
    if (self->pHigh)
        self->pHigh->fGreetingTimer = afTimer;
}
static inline bool GetContinuingPackageforPC(const AIProcess* self) {
    return self->pHigh && self->pHigh->bContinuingPackageforPC;
}
// faces the actor along the reference's heading, or along its own starting angle without one (+0x546, +0x6e3).
// __forceinline: this cl leaves the helper out of line otherwise; the listing has both sites inline, with the
// fallback call shared between them (+0x702 jumps to +0x56d).
static __forceinline void SetHeadingFromRef(Actor* apActor, TESObjectREFR* apRef) {
    FUN_140d720c0(apActor, apRef ? apRef->data.Angle.z : REFRVIRT(apActor)->GetStartingAngle().z);
}
// BSSimpleList<TESObjectREFR*>::RemoveAll(0, 0) as the listing has it inline at +0xb04 (the kit list is data only).
// __forceinline: this cl leaves the helper out of line otherwise, and the listing has the loop inline.
static __forceinline void RemoveAll(BSSimpleList<TESObjectREFR*>& arList) {
    while (arList.m_pkNext) {
        BSSimpleList<TESObjectREFR*>* pNext = arList.m_pkNext->m_pkNext;
        arList.m_pkNext->m_pkNext = 0;
        BSSimpleList<TESObjectREFR*>* pNode = arList.m_pkNext;
        if (pNode) {
            FUN_1400b4b70(pNode, 0, 0);
            MemoryManager::Instance().Deallocate(pNode, false);
        }
        arList.m_pkNext = pNext;
    }
    arList.m_item = 0;
}

// AIProcess::UpdateHigh as a free function taking this (departs from the PDB member): the kit AIProcess declares
// no member functions; the bytes are the same.
// src: PC_PDB_2019 0x140e4ddd0
void FUN_140e4ddd0(AIProcess* self, Actor* apActor, float afTimeDelta) {
    // Q14: the listing sign-extends the state once (+0x4e), copies it to another register in front of the loop
    // (+0x20b) and tests the 64-bit copy (+0x3d0); an int local with a 64-bit conversion at each test gives that,
    // a 64-bit local or a plain int test does not
    int eSitSleepState = reinterpret_cast<ActorView*>(apActor)->DoGetSitSleepState();
    self->pHigh->fGreetingTimer = 0.0f;
    self->pHigh->fDyingTimer = 0.0f;
    self->pHigh->fDelayTimer = 0.0f;
    TESPackage* pPackage = FUN_140e2a710(self);
    if (apActor->nLifeState != 1) {
        SetGreetingTimer(self, 0.0f);
    } else {
        FUN_140da8870(apActor);
        FUN_140e3c000(self, apActor);
    }
    FUN_140ea6970(DAT_145aa4388);
    bool bContinue = true;
    FUN_140e63060(*self->pHigh, *self->pMiddleHigh, apActor, FUN_140e703c0(self, *apActor));
    if (FUN_1403f4da0(apActor)) {
        if (self->pHigh->fScriptPackageEndTime != 0.0f) {
            if (fabsf(FUN_140d1dae0(DAT_1458d0ac0) - self->CurrentPackage.fPackageStartTime) * 100.0f >=
                self->pHigh->fScriptPackageEndTime) {
                self->pHigh->fPackageEvalTimer = 0.0f;
                FUN_140e2a800(self, apActor, 3);
                if (pPackage && FUN_140717cc0(pPackage))
                    FUN_140da6e10(apActor, pPackage, FUN_140d1dac0(DAT_1458d0ac0));
            }
        }
        bool bNewPackage = FUN_140e28f80(self, apActor, true);
        pPackage = FUN_140e2a710(self);
        if (pPackage) {
            if (bNewPackage)
                self->iNumberItemsActivate = FUN_14071c730(pPackage);
            if (pPackage->ePROCEDURE_TYPE != -1 && FUN_140e2cc80(self, apActor, pPackage)) {
                NiPointer<TESObjectREFR> spgeneric;
                FUN_14000ab60(self->hGenericLocation, spgeneric);
                while (bContinue) {
                    TESPackage* pRunning = FUN_140e2a710(self);
                    if (!pRunning)
                        break;
                    int eProcedureType = pRunning->ePROCEDURE_TYPE;
                    switch (DAT_143797790[eProcedureType][FUN_140e2a740(self)]) {
                    case 2:
                        bContinue = FUN_140e360d0(self, apActor);
                        break;
                    case 30:
                        FUN_140e5aea0(self, apActor);
                        break;
                    case 12: {
                        NiPointer<TESObjectREFR> sptarget;
                        FUN_14000ab60(self->hTarget, sptarget);
                        if (!sptarget) {
                            FUN_140e6fe70(self, apActor);
                            FUN_14000ab60(self->hTarget, sptarget);
                        }
                        if (sptarget) {
                            if (pRunning->PackData.cPackType == 1) {
                                int iMaxFollowers = DAT_14371af28;
                                if (FUN_140eb1840(DAT_145aa4388) < iMaxFollowers)
                                    FUN_140e2a800(self, apActor, 1);
                                else
                                    bContinue = false;
                            } else if (!IsDeleted(sptarget) && !IsDisabled(sptarget)) {
                                if (REFRVIRT(sptarget.m_pObject)->IsDead(true)) {
                                    FUN_140717de0(pRunning, sptarget, true);
                                    return;
                                }
                                int iExtraRadius = FUN_14071a940(pRunning, apActor) < 1 ? 400 : 0;
                                if (pRunning->IsActorAtRefTarget(apActor, iExtraRadius))
                                    FUN_140e2a800(self, apActor, 1);
                                else
                                    bContinue = false;
                            } else {
                                if (IsDeleted(sptarget))
                                    FUN_140717de0(pRunning, sptarget, true);
                                FUN_140e2a800(self, apActor, 1);
                                return;
                            }
                        } else {
                            FUN_140e2a800(self, apActor, 1);
                        }
                        break;
                    }
                    case 4:
                        bContinue = FUN_140e601b0(self, apActor);
                        break;
                    case 5:
                        bContinue = FUN_140e59ac0(self, apActor);
                        break;
                    case 6:
                        if (static_cast<__int64>(eSitSleepState))
                            FUN_140e72ea0(self, apActor);
                        bContinue = FUN_140e50090(self, apActor, true);
                        break;
                    case 7:
                        if (static_cast<__int64>(eSitSleepState))
                            FUN_140e72ea0(self, apActor);
                        bContinue = FUN_140e58840(self, apActor);
                        break;
                    case 21:
                        FUN_140e72ea0(self, apActor);
                        FUN_140e2a800(self, apActor, 1);
                        break;
                    case 0: {
                        TESObjectREFR* pLocRef = spgeneric;
                        if (pRunning->IsActorAtLocation(apActor, false, -1.0f, false)) {
                            FUN_140e2a800(self, apActor, 1);
                            if ((pLocRef && pLocRef->data.pObjectReference->IsHeadingMarker()) ||
                                (pRunning->pPackLoc && FUN_140726610(pRunning->pPackLoc) == 3 &&
                                 !FUN_140daf860(apActor))) {
                                SetHeadingFromRef(apActor, spgeneric);
                            }
                            bContinue = false;
                            break;
                        }
                        if (FUN_140daf7c0(apActor)) {
                            if (pRunning->pPackLoc)
                                pLocRef = FUN_140726700(pRunning->pPackLoc);
                            if (spgeneric && !FUN_140e72bb0(self))
                                pLocRef = spgeneric;
                            if (static_cast<__int64>(eSitSleepState) &&
                                !FUN_140da8e60(apActor)->IsActorAtLocation(apActor, false, -1.0f, false))
                                FUN_140e72ea0(self, apActor);
                            FUN_140dae3f0(apActor, pRunning->GetLocationCoord(apActor), FUN_14071a3c0(pRunning, apActor),
                                          FUN_14071a150(pRunning, apActor), FUN_14071e690(pRunning, apActor, false), 0);
                            if (FUN_140db8920(apActor) == 0 &&
                                pRunning->IsActorAtLocation(apActor, false, -1.0f, false)) {
                                FUN_140e2a800(self, apActor, 1);
                                if (((pLocRef && pLocRef->data.pObjectReference->IsHeadingMarker()) ||
                                     (pRunning->pPackLoc && FUN_140726610(pRunning->pPackLoc) == 3)) &&
                                    !FUN_140daf860(apActor)) {
                                    SetHeadingFromRef(apActor, pLocRef);
                                }
                            }
                        }
                        bContinue = false;
                        break;
                    }
                    case 26:
                        FUN_140e50090(self, apActor, true);
                        bContinue = false;
                        break;
                    case 38:
                        FUN_140e5b800(self, apActor);
                        bContinue = false;
                        break;
                    case 34:
                        FUN_140e700a0(self, apActor, true);
                        bContinue = false;
                        break;
                    case 14:
                        FUN_140e2f020(self, apActor, 0x41);
                        bContinue = false;
                        break;
                    case 3:
                        if (static_cast<__int64>(eSitSleepState))
                            FUN_140e72ea0(self, apActor);
                        FUN_140e30080(self, apActor);
                        bContinue = false;
                        break;
                    case 28:
                        FUN_140e36910(self, apActor);
                        bContinue = false;
                        break;
                    case 51:
                        FUN_140e37560(self, apActor);
                        bContinue = false;
                        break;
                    case 29:
                        FUN_140e58310(self, apActor);
                        bContinue = false;
                        break;
                    case 53:
                        FUN_140e2fb20(self, apActor);
                        bContinue = false;
                        break;
                    case 16:
                        FUN_140e5ebc0(self, apActor);
                        bContinue = false;
                        break;
                    case 13: {
                        NiPointer<TESObjectREFR> sptarget;
                        FUN_14000ab60(self->hTarget, sptarget);
                        if (!sptarget) {
                            FUN_140e6fe70(self, apActor);
                            FUN_14000ab60(self->hTarget, sptarget);
                            if (!sptarget) {
                                FUN_140e2a800(self, apActor, 1);
                                FUN_140daf7c0(apActor);
                            }
                        }
                        FUN_140e360d0(self, apActor);
                        bContinue = false;
                        break;
                    }
                    case 1:
                        FUN_140e5fa00(self, apActor);
                        bContinue = false;
                        break;
                    case 8:
                        if (static_cast<__int64>(eSitSleepState))
                            FUN_140e72ea0(self, apActor);
                        bContinue = false;
                        break;
                    case 52:
                        FUN_140e307b0(self, apActor, bNewPackage, false, afTimeDelta);
                        bContinue = false;
                        break;
                    case 55:
                        FUN_140e307b0(self, apActor, bNewPackage, true, afTimeDelta);
                        bContinue = false;
                        break;
                    case 11:
                    case 24:
                    case 25:
                    case 27:
                    case 32:
                    case 46:
                    case 49:
                        bContinue = false;
                        break;
                    default:
                        bContinue = false;
                        break;
                    }
                }
            }
        }
    }
    if (FUN_140d73dd0(apActor) == 0) {
        TESPackage* pDone = FUN_140e2a710(self);
        if (pDone && FUN_140e2cc80(self, apActor, pDone)) {
            int eDoneType = pDone->ePROCEDURE_TYPE;
            if (DAT_143797790[eDoneType][FUN_140e2a740(self)] == 0x37) {
                if (!FUN_140e72bb0(self))
                    self->pHigh->fScriptPackageEndTime = 0.0f;
                if (pDone->ePROCEDURE_TYPE == 0) {
                    if (!pDone->IsActorAtLocation(apActor, false, -1.0f, false)) {
                        FUN_140e2a800(self, apActor, -1);
                        return;
                    }
                } else if (pDone->ePROCEDURE_TYPE == 3 || pDone->PackData.cPackType == 3 ||
                           pDone->PackData.cPackType == 4) {
                    FUN_140e2a800(self, apActor, -1);
                    return;
                }
                if (self->pHigh->bContinuingPackageforPC) {
                    FUN_140e2a800(self, apActor, -1);
                    FUN_140e2a1f0(self, false);
                    return;
                }
                if (FUN_140717cc0(pDone))
                    FUN_140da6e10(apActor, pDone, FUN_140d1dac0(DAT_1458d0ac0));
                if (pDone->packSched.psData.iDuration == 0) {
                    FUN_140e2a310(self);
                    if (FUN_140e72bb0(self) && !GetContinuingPackageforPC(self)) {
                        FUN_140e72c50(self, *apActor);
                    } else if (FUN_140717cf0(self->CurrentPackage.pPackage)) {
                        if (FUN_14071c7d0(self->CurrentPackage.pPackage))
                            FUN_140e2bcb0(self, apActor);
                        else
                            FUN_140e2a670(self, *apActor);
                        FUN_140daf7c0(apActor);
                    }
                    if (self->CurrentPackage.pPackage &&
                        (FUN_140717cc0(self->CurrentPackage.pPackage) || self->CurrentPackage.pPackage->GetFlag1() ||
                         self->CurrentPackage.pPackage->GetFlag2()))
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
                    RemoveAll(self->GenericLocationsList);
                }
            }
        }
    }
    FUN_140e29120(apActor->pCurrentProcess);
    FUN_140db5fd0(apActor);
}
