// src/f4staging/f4blk_140e40000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "AITimer.h"
#include "ActorPackage.h"
#include "BSSimpleList.h"
#include "Actor.h"
#include "Setting.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"
#include <intrin.h>

// @f4 0x140e42180
namespace f4m_140e42180 {
class HandleManager;
class DetectionListener;
class QueuedItem;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefrHandle;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& aPointer)
    {
        if (aPointer.m_pObject)
            aPointer.m_pObject->IncRefCount();
        m_pObject = aPointer.m_pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

struct HandleEntry
{
    unsigned int uiBits;   // age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];   // the handle table of the handle manager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject)
    {
        unsigned int uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & 0x1fffff;
            unsigned int uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (static_cast<unsigned int>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > RefrSmartPointer;

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

class BGSLoadGameBuffer
{
public:
    unsigned char ucUnknown00[0x28];
};

class BGSLoadFormData
{
public:
    Actor* GetActor();
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

class PlayerCharacter : public Actor
{
public:
    unsigned char ucUnknown490[0xbc0 - 0x490];
    float fUnknownBC0;   // src: reasoned, cleared when a loaded actor is no longer sitting
};

extern PlayerCharacter* DAT_145aa4388;   // the player

class ActorKnowledge
{
public:
    unsigned char ucUnknown00[0x48];
    unsigned int uiFlags;   // 0x48

    void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    void ForceAddDetectionListener(DetectionListener* apListener);
};

enum SIT_SLEEP_STATE
{
};

class BGSListForm;
struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct HighProcessData;
class CachedValues;
struct ObjectstoAcquire;
class TESBoundObject;

class AIProcess
{
public:
    MiddleLowProcessData* pMiddleLow;   // 0x0
    MiddleHighProcessData* pMiddleHigh;   // 0x8
    HighProcessData* pHigh;   // 0x10
    ActorPackage CurrentPackage;   // 0x18
    float fHourLastProcessed;   // 0x48
    float fTimeAdjustmentsMade;   // 0x4c
    unsigned int iDateLastProcessed;   // 0x50
    CachedValues* pCachedValues;   // 0x58
    int iNumberItemsActivate;   // 0x60
    BSSimpleList<ObjectstoAcquire*> ObjectList;   // 0x68
    BSSimpleList<TESObjectREFR*> GenericLocationsList;   // 0x78
    ObjectstoAcquire* pAcquireObject;   // 0x88
    ObjectstoAcquire* pSavedAcquireObject;   // 0x90
    float fEssentialDownTimer;   // 0x98
    float fDeathTime;   // 0x9c
    float fTrackedDamage;   // 0xa0
    TESBoundObject* pItemBeingUsed;   // 0xa8
    AITimer fCombatDelayTimer;   // 0xb0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hFollowTarget;   // 0xb8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hTarget;   // 0xbc
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hGenericLocation;   // 0xc0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hGenericSecondLocation;   // 0xc4
    BGSListForm* pTargetFormList;   // 0xc8
    unsigned int CurrentSpeakingTopicID;   // 0xd0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hPatrolLocation;   // 0xd4
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hIdleTarget;   // 0xd8
    short sFormListNumb;   // 0xdc
    unsigned char ucLowProcessFlags;   // 0xde
    unsigned char ucProcessLevel;   // 0xdf
    bool bSkippedTimeStampForPathing;   // 0xe0
    bool bIgnoringCombat;   // 0xe1
    bool bEndAlarmOnActor;   // 0xe2
    bool bEscortingPlayer;   // 0xe3
    bool bUpdateEditorDeadModel;   // 0xe4
    bool bEditorDeadActive;   // 0xe5
    bool InitializingPosition;   // 0xe6

    void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    void InitLoadGameFurniture(Actor* apActor, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > aspFurniture, unsigned int auiMarkerId);
    void SetSitSleepState(Actor* apActor, SIT_SLEEP_STATE aeState);
    void CheckCachedValueFlags(Actor* apActor);
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct HighProcessData
{
    unsigned char ucUnknown000[0x2e8];
    BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge> >, BSTArrayHeapAllocator> KnowledgeA;   // 0x2e8
    unsigned char ucUnknown300[0x4c0 - 0x300];
    DetectionListener* pDetectionListener;   // 0x4c0
};

struct MiddleHighProcessData
{
    unsigned char ucUnknown000[0x60];
    ActorPackage RunOncePackage;   // 0x60
    unsigned char ucUnknown090[0x220 - 0x60 - sizeof(ActorPackage)];
    QueuedItem* pQueuedItems;   // 0x220
    unsigned char ucUnknown228[0x3a4 - 0x228];
    RefrHandle hCurrentFurniture;    // 0x3a4
    RefrHandle hOccupiedFurniture;   // 0x3a8
    unsigned char ucUnknown3ac[0x46c - 0x3ac];
    int iReservedMarker;   // 0x46c
    unsigned char ucUnknown470[0x478 - 0x470];
    unsigned int iCurrentFurnitureMarkerId;    // 0x478
    unsigned int iOccupiedFurnitureMarkerId;   // 0x47c
    unsigned char ucUnknown480[0x4b9 - 0x480];
    bool bUnknown4b9;   // 0x4b9
};

namespace MiddleHighUtil
{
    void InitLoadGame_QueuedItems(QueuedItem*& arpItems, BGSLoadFormBuffer* apLoadGameBuffer);
}

extern "C" {
bool FUN_14047c180(TESObjectREFR* apRef, unsigned int auiMarker, Actor* apActor, bool abReserve, bool abForce);
void FUN_140e22180(ActorPackage* apPackage, BGSLoadFormBuffer* apLoadGameBuffer);
void FUN_140e79d60(AIProcess* apProcess);
void FUN_140e437b0(AIProcess* apThis, Actor* apActor, TESObjectREFR* const& aspFurniture, unsigned int auiMarkerId);
}

// src: PC_PDB_2019 0x140e42180
void AIProcess::InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (pMiddleHigh)
        ucProcessLevel = (pHigh == 0);
    else
        ucProcessLevel = (pMiddleLow == 0) + 2;

    FUN_140e22180(&CurrentPackage, apLoadGameBuffer);

    if (pMiddleHigh)
    {
        AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(110), false, 0, 0);
        Actor* pActor = apLoadGameBuffer->GetActor();
        FUN_140e22180(&pMiddleHigh->RunOncePackage, apLoadGameBuffer);

        RefrSmartPointer sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
        RefrSmartPointer spcurrentFurniture;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
        RefrSmartPointer spoccupiedFurniture;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pMiddleHigh->hOccupiedFurniture, spoccupiedFurniture);

        if (spcurrentFurniture)
            spcurrentFurniture->IncRefCount();
        TESObjectREFR* pArg1;
        unsigned int uiM1 = pMiddleHigh->iCurrentFurnitureMarkerId;
        pArg1 = spcurrentFurniture;
        FUN_140e437b0(this, pActor, pArg1, uiM1);
        if (spoccupiedFurniture)
            spoccupiedFurniture->IncRefCount();
        TESObjectREFR* pArg2;
        unsigned int uiM2 = pMiddleHigh->iOccupiedFurnitureMarkerId;
        pArg2 = spoccupiedFurniture;
        FUN_140e437b0(this, pActor, pArg2, uiM2);

        if (!spoccupiedFurniture && pActor && pActor->nInteractingState)
        {
            SetSitSleepState(pActor, static_cast<SIT_SLEEP_STATE>(0));
            pMiddleHigh->bUnknown4b9 = true;
            if (pActor == DAT_145aa4388)
                DAT_145aa4388->fUnknownBC0 = 0.0f;
        }

        if (pMiddleHigh->iReservedMarker >= 0 && sptarget)
            FUN_14047c180(sptarget, pMiddleHigh->iReservedMarker, pActor, true, false);

        if (pActor)
        {
            CheckCachedValueFlags(pActor);
            if (static_cast<bool>((pActor->uiFlags >> 14) & 1))
                FUN_140e79d60(this);
        }

        MiddleHighUtil::InitLoadGame_QueuedItems(pMiddleHigh->pQueuedItems, apLoadGameBuffer);

        if (pHigh)
        {
            unsigned int uiSize = pHigh->KnowledgeA.size;
            for (unsigned int i = 0; i < uiSize; ++i)
            {
                BSTTuple<unsigned int, NiPointer<ActorKnowledge> >& rEntry =
                    static_cast<BSTTuple<unsigned int, NiPointer<ActorKnowledge> >*>(pHigh->KnowledgeA.data)[i];
                rEntry.second->InitLoadGame(apLoadGameBuffer);
                if (static_cast<bool>((rEntry.second->uiFlags >> 1) & 1))
                    rEntry.second->ForceAddDetectionListener(pHigh->pDetectionListener);
            }
        }
    }
}
}   // namespace f4m_140e42180
