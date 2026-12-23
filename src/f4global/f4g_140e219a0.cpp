#include "f4_common.h"
#include "ActorPackage.h"
#include "BSSpinLock.h"
#include "BSPointerHandle.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <intrin.h>

class Actor;
class Calendar;
class ActorPackageData;

// src: PC_PDB_2019 (TESPackage::PackData)
struct PACKAGE_DATA
{
    unsigned int iPackFlags;           // 0x00
    unsigned int iPackageType;         // 0x04
    unsigned short iFOBehaviorFlags;   // 0x08
    unsigned short iPackageSpecificFlags; // 0x0a
    unsigned int iInterruptFlags;      // 0x0c
};

// src: PC_PDB_2019 (TESPackage, size 0xc8)
class TESPackage : public TESForm
{
public:
    PACKAGE_DATA PackData;             // 0x20
    unsigned char packageBody[0x94];   // 0x30
    volatile long uiRefCount;          // 0xc4
};

// src: PC_PDB_2019 (PlayerCharacter conversation link)
class PlayerCharacter
{
public:
    unsigned char playerData[0x9f8];
    TESPackage* pClosestConversation;  // 0x9f8
};

// src: PC_PDB_2019 (BGSProcedureCleanUpContext)
struct BGSProcedureCleanUpContext
{
    Actor* rActor;                     // 0x00
    ActorPackage* rActorPackage;       // 0x08
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual void CleanUp(BGSProcedureCleanUpContext* arContext);   // slot 0
};

extern unsigned int DAT_1438cce04;     // BSUntypedPointerHandle<21,5>::hNull.iBits
extern Calendar* DAT_1458d0ac0;        // Calendar::pinstanceS
extern PlayerCharacter* DAT_145aa4388; // PlayerCharacter::pPlayer

float FUN_140d1dae0(Calendar* apCalendar);
void FUN_14000a8a0(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* apHandle, TESObjectREFR* apTarget);
bool FUN_140717cf0(TESPackage* apPackage);
unsigned char FUN_140718fc0(TESPackage* apPackage);
void FUN_140e217d0(ActorPackage* apPackage, Actor& arActor);
void FUN_140e22530(ActorPackage* apPackage, ActorPackageData* apData);
ActorPackageData* FUN_140e228f0(TESPackage* apPackage);

// ActorPackage::ClearPackage: notifies the old exec state, then releases the package.
inline void ClearPackage(ActorPackage* apThis, IProcedureTreeExecState* apOldExecState, BGSProcedureCleanUpContext* arContext)
{
    if (apOldExecState != nullptr)
        apOldExecState->CleanUp(arContext);
    apThis->PackageLock.Lock();
    if (apThis->pPackage != nullptr)
    {
        PlayerCharacter* pPlayer = DAT_145aa4388;
        if (pPlayer != nullptr && apThis->pPackage == pPlayer->pClosestConversation)
            pPlayer->pClosestConversation = nullptr;
        TESPackage* pPkg = apThis->pPackage;
        long lRemaining = _InterlockedDecrement(&pPkg->uiRefCount);
        if (lRemaining == 0 && FUN_140717cf0(apThis->pPackage))
        {
            TESPackage* pOldPackage = apThis->pPackage;
            apThis->pPackage = nullptr;
            delete pOldPackage;
        }
    }
    apThis->pPackage = nullptr;
    apThis->PackageLock.Unlock();
}

// ActorPackage::InitFromPackage  // src: PC_PDB_2019 0x140e219a0
void FUN_140e219a0(ActorPackage* apThis, TESPackage* apPackage, TESObjectREFR* apTarget, Actor& arActor)
{
    apThis->PackageLock.Lock();
    if (apPackage != apThis->pPackage)
    {
        FUN_140e217d0(apThis, arActor);
        if (apPackage != nullptr)
        {
            apThis->fPackageStartTime = FUN_140d1dae0(DAT_1458d0ac0);
            BGSProcedureCleanUpContext cleanUpContext;
            cleanUpContext.rActor = &arActor;
            cleanUpContext.rActorPackage = apThis;
            if (apPackage != apThis->pPackage)
            {
                ClearPackage(apThis, nullptr, &cleanUpContext);
                _InterlockedIncrement(&apPackage->uiRefCount);
                apThis->pPackage = apPackage;
            }
            ActorPackageData* pData = FUN_140e228f0(apPackage);
            FUN_140e22530(apThis, pData);
            TESPackage* pPackage = apThis->pPackage;
            apThis->iModifiedPackageFlag = pPackage->PackData.iPackFlags;
            apThis->iModifiedInterruptFlag = pPackage->PackData.iFOBehaviorFlags;
            unsigned char ucMaxSpeed = FUN_140718fc0(pPackage);
            apThis->iCurrentProcedureIndex = 0;
            apThis->ucPreferredSpeed = ucMaxSpeed;
            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
            if (apTarget == nullptr || (apTarget->m_uiRefCount & 0x3ff) != 0)
                FUN_14000a8a0(&hTarget, apTarget);
            else
                hTarget.iBits = DAT_1438cce04;
            BSUntypedPointerHandle<21, 5>* pDestHandle = &apThis->hTarget;
            pDestHandle->iBits = hTarget.iBits;
            TESPackage* pFinalPackage = apThis->pPackage;
            apThis->iModifiedPackageFlag = pFinalPackage->PackData.iPackFlags;
            apThis->iModifiedInterruptFlag = pFinalPackage->PackData.iFOBehaviorFlags;
        }
    }
    apThis->PackageLock.Unlock();
}
