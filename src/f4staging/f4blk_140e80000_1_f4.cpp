// src/f4staging/f4blk_140e80000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "BSPointerHandle.h"
#include "ActorPackage.h"
#include "AITimer.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"

// @f4 0x140e81200
namespace f4m_140e81200 {
// src: PC_PDB_2019 0x140e81200

struct ObjectstoAcquire;
template<> class BSSimpleList<ObjectstoAcquire*>
{
public:
    typedef void (*DeallocateFunction)(BSSimpleList* apNode, void* apArgument);
    void Remove(ObjectstoAcquire* const& arItem, DeallocateFunction apDeallocateFunction = nullptr, void* apArgument = nullptr);
    bool IsEmpty() const { return !m_pkNext && !m_item; }
    ObjectstoAcquire* m_item;
    BSSimpleList* m_pkNext;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

enum PACKAGE_OBJECT_TYPE
{
    PACKAGE_OBJECT_WORN_ITEMS = 17
};
enum ACQUIRE_OBJECT_TYPE
{
    ACQUIRE_TYPE_PICKPOCKET = 5
};
struct PACKAGE_DATA
{
    unsigned int iPackFlags;
    char cPackType;
};

class Actor : public TESObjectREFR
{
public:
    int FUN_140d73dd0();
    int FUN_140d8c710();
};

class PackageTarget
{
public:
    int FUN_140729550();
    ObjectRefHandle* FUN_14072a210(ObjectRefHandle* apResult);
};

class TESPackage : public TESForm
{
public:
    virtual bool IsActorAtLocation(Actor* apActor, bool abCheckRadius, float afRadius, bool abUnknown);
    int FUN_14071c730();
    PACKAGE_DATA PackData;
    unsigned char pad_0028[0x18];
    PackageTarget* pPackTarg;
    unsigned char pad_0048[0x78];
    int ePROCEDURE_TYPE;
};

struct ObjectstoAcquire
{
    ObjectRefHandle hRef;
    unsigned char pad_0004[0x1c];
    ACQUIRE_OBJECT_TYPE eType;
};

struct MiddleHighProcessData
{
    unsigned char pad_0000[0x60];
    ActorPackage RunOncePackage;
};

class BGSListForm;
class CachedValues;
class TESBoundObject;
struct MiddleLowProcessData;
struct HighProcessData;

class AIProcess
{
public:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    float fHourLastProcessed;
    float fTimeAdjustmentsMade;
    unsigned int iDateLastProcessed;
    CachedValues* pCachedValues;
    int iNumberItemsActivate;
    BSSimpleList<ObjectstoAcquire*> ObjectList;
    BSSimpleList<TESObjectREFR*> GenericLocationsList;
    ObjectstoAcquire* pAcquireObject;
    ObjectstoAcquire* pSavedAcquireObject;
    float fEssentialDownTimer;
    float fDeathTime;
    float fTrackedDamage;
    TESBoundObject* pItemBeingUsed;
    AITimer fCombatDelayTimer;
    ObjectRefHandle hFollowTarget;
    ObjectRefHandle hTarget;
    ObjectRefHandle hGenericLocation;
    ObjectRefHandle hGenericSecondLocation;
    BGSListForm* pTargetFormList;
    unsigned int CurrentSpeakingTopicID;
    ObjectRefHandle hPatrolLocation;
    ObjectRefHandle hIdleTarget;
    short sFormListNumb;
    unsigned char ucLowProcessFlags;
    unsigned char ucProcessLevel;
    bool bSkippedTimeStampForPathing;
    bool bIgnoringCombat;
    bool bEndAlarmOnActor;
    bool bEscortingPlayer;
    bool bUpdateEditorDeadModel;
    bool bEditorDeadActive;
    bool InitializingPosition;

    TESPackage* FUN_140e2a710();
    bool FUN_140e80ba0(Actor* apActor, bool abActivate);
    int FUN_140e2a740();
    void FUN_140e2a800(Actor* apActor, int aiIndex);
    void FUN_140e2a2a0(Actor* apActor, ObjectRefHandle* apTarget);
    bool FUN_140e83600(Actor* apActor, int aiCount);
    void FUN_140e6fe70(Actor* apActor);
    void FUN_140e82bc0(Actor* apActor);
    void FUN_140e2a770(int aiIndex);
private:
    void ProcessAcquire_MiddleHigh(Actor* apActor);
};

template <unsigned Bit>
inline bool TestFlag(unsigned int auiFlags)
{
    return ((auiFlags >> Bit) & 1) != 0;
}

extern const float DAT_142c4b1f0;
void *FUN_1403fe5f0(TESObjectREFR* apRef, bool abA, bool abB);

struct BSHandleEntry {
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};
extern BSHandleEntry DAT_1438cd030[];
class HandleManager {};
template<class T0, class T1> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T0, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T0>& arPointer);
    static bool GetSmartPointer(const BSPointerHandle<T0, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T0>& arPointer);
};
template<class T0, class T1>
bool BSPointerHandleManagerInterface<T0, T1>::GetSmartPointer(
    BSPointerHandle<T0, BSUntypedPointerHandle<21, 5> >& arHandle,
    NiPointer<T0>& arPointer)
{
    uint32_t uiHandle = arHandle.iBits;
    if (uiHandle != 0)
    {
        uint32_t uiIndex = uiHandle & 0x1FFFFF;
        uint32_t uiAge = uiHandle & 0x3E00000;
        BSHandleEntry& rEntry = DAT_1438cd030[uiIndex];
        BSHandleRefObject* pObj = rEntry.pObject;
        arPointer = pObj ? static_cast<T0*>(pObj) : 0;
        uint32_t uiEntryFlags = rEntry.uiFlags;
        if (!(uiEntryFlags & 0x04000000) || (uiEntryFlags & 0x3E00000) != uiAge
            || (arPointer->BSHandleRefObject::GetRefCount() >> 11) != uiIndex)
        {
            arHandle.iBits = 0;
            arPointer = 0;
        }
    }
    else
    {
        arPointer = 0;
    }
    return arPointer != 0;
}
template<class T0, class T1>
bool BSPointerHandleManagerInterface<T0, T1>::GetSmartPointer(
    const BSPointerHandle<T0, BSUntypedPointerHandle<21, 5> >& arHandle,
    NiPointer<T0>& arPointer)
{
    uint32_t uiHandle = arHandle.iBits;
    if (uiHandle != 0)
    {
        uint32_t uiIndex = uiHandle & 0x1FFFFF;
        uint32_t uiAge = uiHandle & 0x3E00000;
        BSHandleEntry& rEntry = DAT_1438cd030[uiIndex];
        BSHandleRefObject* pObj = rEntry.pObject;
        arPointer = pObj ? static_cast<T0*>(pObj) : 0;
        uint32_t uiEntryFlags = rEntry.uiFlags;
        if (!(uiEntryFlags & 0x04000000) || (uiEntryFlags & 0x3E00000) != uiAge
            || (arPointer->BSHandleRefObject::GetRefCount() >> 11) != uiIndex)
        {
            arPointer = 0;
        }
    }
    else
    {
        arPointer = 0;
    }
    return arPointer != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandleManager;

inline Actor* AsActor(TESForm* apForm)
{
    return apForm->cFormType == 0x41 ? static_cast<Actor*>(apForm) : nullptr;
}

void AIProcess::ProcessAcquire_MiddleHigh(Actor* apActor)
{
    TESPackage* pPackage = FUN_140e2a710();
    if (pPackage != nullptr)
    {
        int iTargetCount = 1;
        if (pPackage->pPackTarg != nullptr)
            iTargetCount = pPackage->FUN_14071c730();
        PackageTarget* pPackTarg = pPackage->pPackTarg;
        NiPointer<TESObjectREFR> spTarget;
        ObjectRefHandleManager::GetSmartPointer(this->hTarget, spTarget);
        if (pPackage->PackData.cPackType == 0 && pPackTarg != nullptr
            && pPackTarg->FUN_140729550() == PACKAGE_OBJECT_WORN_ITEMS)
        {
            FUN_140e80ba0(apActor, true);
            if (FUN_140e2a740() > 1)
            {
                if (!this->ObjectList.IsEmpty())
                {
                    FUN_140e2a800(apActor, -1);
                    this->pAcquireObject = this->ObjectList.m_item;
                    this->ObjectList.Remove(this->pAcquireObject);
                    ObjectRefHandle ahRef = this->pAcquireObject->hRef;
                    FUN_140e2a2a0(apActor, &ahRef);
                }
                else
                {
                    FUN_1403fe5f0(apActor, true, true);
                }
            }
            return;
        }
        if (FUN_140e83600(apActor, iTargetCount))
        {
            MiddleHighProcessData* pMiddleHigh = this->pMiddleHigh;
            if (pMiddleHigh != nullptr && pMiddleHigh->RunOncePackage.pPackage != nullptr)
            {
                if (pPackage->ePROCEDURE_TYPE == 0x18)
                    FUN_140e2a800(apActor, 2);
                else
                    FUN_140e2a800(apActor, 1);
            }
            else if (pPackage->IsActorAtLocation(apActor, false, DAT_142c4b1f0, false)
                || pPackage->PackData.cPackType == 2)
            {
                if (pPackage->ePROCEDURE_TYPE == 0x18)
                    FUN_140e2a800(apActor, 2);
                else
                    FUN_140e2a800(apActor, 1);
            }
            else
            {
                FUN_140e2a770(0);
            }
        }
        else
        {
            if (spTarget == nullptr || TestFlag<5>(spTarget->iFormFlags) || TestFlag<11>(spTarget->iFormFlags))
            {
                FUN_140e6fe70(apActor);
                ObjectRefHandleManager::GetSmartPointer(this->hTarget, spTarget);
            }
            if (spTarget == nullptr)
            {
                FUN_140e2a800(apActor, 1);
                return;
            }
            Actor* pTargetActor = AsActor(spTarget);
            if (pTargetActor != nullptr)
            {
                if (this->pAcquireObject != nullptr)
                {
                    if (this->pAcquireObject->eType == ACQUIRE_TYPE_PICKPOCKET)
                        FUN_140e80ba0(apActor, false);
                    else
                        FUN_140e82bc0(apActor);
                }
            }
            else if (this->pAcquireObject != nullptr)
            {
                FUN_140e80ba0(apActor, false);
            }
            else
            {
                PackageTarget* pTarget = pPackage->pPackTarg;
                ObjectRefHandle result;
                const ObjectRefHandle& hPackTarget = *pTarget->FUN_14072a210(&result);
                NiPointer<TESObjectREFR> spPackTarget;
                ObjectRefHandleManager::GetSmartPointer(hPackTarget, spPackTarget);
                if (pTarget && spPackTarget && spPackTarget == spTarget)
                    FUN_140e80ba0(apActor, true);
                else
                {
                    FUN_140e2a800(apActor, 1);
                    // Q14: this path leaves through the shared release of sptarget at the end of the block; a return
                    // here gets a release of its own.
                    goto Done;
                }
            }
            if (apActor->FUN_140d73dd0() != 1 || apActor->FUN_140d8c710() != 1)
                return;
            if (FUN_140e83600(apActor, iTargetCount))
            {
                MiddleHighProcessData* pMiddleHigh = this->pMiddleHigh;
                if (pMiddleHigh != nullptr && pMiddleHigh->RunOncePackage.pPackage != nullptr)
                {
                    if (pPackage->ePROCEDURE_TYPE == 0x18)
                        FUN_140e2a800(apActor, 2);
                    else
                        FUN_140e2a800(apActor, 1);
                }
                else if (pPackage->IsActorAtLocation(apActor, false, DAT_142c4b1f0, false)
                    || pPackage->PackData.cPackType == 2)
                {
                    if (pPackage->ePROCEDURE_TYPE == 0x18)
                        FUN_140e2a800(apActor, 2);
                    else
                        FUN_140e2a800(apActor, 1);
                }
                else
                {
                    FUN_140e2a770(0);
                }
            }
        Done:
            ;
        }
    }
}
}   // namespace f4m_140e81200
