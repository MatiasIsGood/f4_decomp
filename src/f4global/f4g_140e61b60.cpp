#include "f4_common.h"
#include <intrin.h>
#include "Actor.h"
#include "AIProcess.h"
#include "BSPointerHandle.h"

class BGSLocation;
class BGSScene;
class IAIWorldLocation;

// src: reasoned (a container walk continues on 0 and stops on 1)
namespace BSContainer
{
    enum ForEachResult { kContinue = 0, kStop = 1 };
}

template <unsigned Bit>
inline bool TestFlag(unsigned int auiFlags)
{
    return ((auiFlags >> Bit) & 1) != 0;
}

// src: PDB 1.10.155 (the counted pointer the pointer handle manager hands back)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}

    T* m_pObject;   // 0x0
};

// src: reasoned (the dialogue target handle: built from the raw handle bits and copied by value)
class DialogueHandle : public BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >
{
public:
    DialogueHandle() {}
    DialogueHandle(unsigned int auiBits) { iBits = auiBits; }
    DialogueHandle(const BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >& ahSource) { iBits = ahSource.iBits; }
    DialogueHandle(const DialogueHandle& aOther) { iBits = aOther.iBits; }
    DialogueHandle& operator=(DialogueHandle aOther) { iBits = aOther.iBits; return *this; }
};

// src: PDB 1.10.155 (only the members the dialogue walk reads and writes)
struct HighProcessData
{
    unsigned char pad_0000[0x70];
    const IAIWorldLocation* pSandBoxLocation;   // 0x70
    unsigned char pad_0078[0x2f8];
    float fClearTalkToListTimer;   // 0x370
    unsigned char pad_0374[0x14];
    unsigned int uiRandomEventID;   // 0x388
    unsigned char pad_038c[0xb4];
    DialogueHandle hDialogTarget;   // 0x440
    unsigned char pad_0444[0x14d];
    bool bStartedDialogue;   // 0x591
};

// src: PDB 1.10.155 (only sCellFlags)
class TESObjectCELL
{
public:
    unsigned char pad_0000[0x40];
    unsigned short sCellFlags;   // 0x40
};

// src: PDB 1.10.155 (the Actor virtual table slot the walk calls)
struct ActorVTbl
{
    unsigned char pad_0000[0x2e0];
    BGSScene* (*GetCurrentScene)(Actor*);   // 0x2e0
};

// src: reasoned (the virtual table slot of IAIWorldLocation the walk calls)
struct IAIWorldLocationVTbl
{
    unsigned char pad_0000[0x28];
    bool (*Contains)(const IAIWorldLocation*, Actor*);   // 0x28
};

// src: reasoned (the virtual table pointer of a type Actor.h does not spell out)
struct ActorVtableHead
{
    ActorVTbl* vtable;   // 0x0
};

class IAIWorldLocation
{
public:
    IAIWorldLocationVTbl* vtable;   // 0x0
};

// src: PDB 1.10.155
struct BGSDialogueEvent
{
    BGSLocation* pLocation;   // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hActor1;   // 0x8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hActor2;   // 0xc
};

extern Actor* DAT_145aa4388;          // pPlayer.m_pObject
extern float DAT_14371a928;           // fAISocialRadiusToTriggerConversation
extern float DAT_143719360;           // fAISocialRadiusToTriggerConversationInterior
extern float DAT_14371b060;           // fAItalktosameNPCtimer
extern float DAT_145b5b6d0;           // appTimer.fDelta
extern unsigned int DAT_14374ab74;    // BGSDialogueEvent::uiIndex
extern unsigned char DAT_143794e28[]; // the event processor object
extern unsigned char DAT_143794e30;   // its registered flag

bool FUN_140023740(const BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >& ahActor, NiPointer<Actor>& aspObject);
bool FUN_140e399a0(AIProcess* apProcess, Actor* apActor, Actor* apOther, bool abCheckOnly);
float FUN_14040f6f0(TESObjectREFR* apReference, TESObjectREFR* apOther, bool abA, bool abB, bool abC);
void FUN_140e39cd0(AIProcess* apProcess);
bool FUN_140e39d10(AIProcess* apProcess, Actor* apActor);
BGSLocation* FUN_14040eff0(TESObjectREFR* apReference);
void FUN_1407e72e0(BGSDialogueEvent* apEvent, BGSLocation* apLocation, TESObjectREFR* apActor1, TESObjectREFR* apActor2);
void FUN_1404347b0(void* apEventProcessor);
void* FUN_14038ad70();
unsigned int FUN_1407ed840(void* apManager, unsigned int auiEventIndex, const BGSDialogueEvent* apEvent);
BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >* FUN_140d89690(Actor* apActor, BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >* apHandle);

// src: PC_PDB_2019 0x140e61b60  (Game/AI/AIProcess_High.cpp)
struct RandomDialogueFunctor
{
    Actor* pStartActor;   // 0x0

    BSContainer::ForEachResult operator()(const BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >& ahActor);
};

BSContainer::ForEachResult RandomDialogueFunctor::operator()(const BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >& ahActor)
{
    BGSDialogueEvent actordialogueevent;
    DialogueHandle hDialogTarget;
    NiPointer<Actor> sptalkactor;
    FUN_140023740(ahActor, sptalkactor);

    Actor* pTalkActor = sptalkactor.m_pObject;
    Actor* pStartActor = this->pStartActor;
    BSContainer::ForEachResult result = BSContainer::kStop;
    if (pTalkActor == nullptr)
        return result;
    if (pStartActor != nullptr)
    {
        AIProcess* pStartProcess = pStartActor->pCurrentProcess;
        AIProcess* pTalkProcess = pTalkActor->pCurrentProcess;
        if (((ActorVtableHead*)pTalkActor)->vtable->GetCurrentScene(pTalkActor) == nullptr)
        {
            HighProcessData* pTalkData = pTalkProcess->pHigh;
            if (pTalkData == nullptr || pTalkData->uiRandomEventID == 0xffffffffu)
            {
                unsigned int iFormFlags = pTalkActor->iFormFlags;
                if (!TestFlag<11>(iFormFlags) && !TestFlag<5>(iFormFlags) &&
                    pTalkActor != pStartActor && pTalkActor != DAT_145aa4388 &&
                    FUN_140e399a0(pTalkProcess, pTalkActor, pStartActor, false) &&
                    FUN_140e399a0(pStartProcess, pStartActor, pTalkActor, false))
                {
                    const IAIWorldLocation* pSandBox =
                        pStartProcess->pHigh != nullptr ? pStartProcess->pHigh->pSandBoxLocation : nullptr;
                    float fRadius = DAT_14371a928;
                    if ((pStartActor->pParentCell->sCellFlags & 1) != 0)
                        fRadius = DAT_143719360;
                    if (pSandBox != nullptr)
                    {
                        if (!pSandBox->vtable->Contains(pSandBox, pTalkActor))
                            goto Done;
                    }
                    else if (FUN_14040f6f0(pTalkActor, pStartActor, false, false, true) > fRadius * fRadius)
                    {
                        goto Done;
                    }
                    if (pStartProcess->pHigh != nullptr && pStartProcess->pHigh->fClearTalkToListTimer > 0.0f)
                    {
                        pStartProcess->pHigh->fClearTalkToListTimer =
                            pStartProcess->pHigh->fClearTalkToListTimer - DAT_145b5b6d0;
                    }
                    else
                    {
                        FUN_140e39cd0(pStartProcess);
                        if (pStartProcess->pHigh != nullptr)
                            pStartProcess->pHigh->fClearTalkToListTimer = DAT_14371b060;
                    }
                    if (!FUN_140e39d10(pStartProcess, pTalkActor))
                    {
                        BGSLocation* pLocation = FUN_14040eff0(pStartActor);
                        FUN_1407e72e0(&actordialogueevent, pLocation, pStartActor, pTalkActor);
                        if (DAT_143794e30 == 0)
                        {
                            FUN_1404347b0(DAT_143794e28);
                            DAT_143794e30 = 1;
                        }
                        void* pManager = FUN_14038ad70();
                        unsigned int uiEventID = FUN_1407ed840(pManager, DAT_14374ab74, &actordialogueevent);
                        if (pTalkProcess->pHigh != nullptr)
                            pTalkProcess->pHigh->uiRandomEventID = uiEventID;
                        if (pStartProcess->pHigh != nullptr)
                            pStartProcess->pHigh->uiRandomEventID = uiEventID;
                        pStartActor->uiFlags |= 0x10;
                        if (pStartProcess->pHigh != nullptr)
                            pStartProcess->pHigh->bStartedDialogue = true;
                        pTalkActor->uiFlags |= 0x10;
                        if (pTalkProcess->pHigh != nullptr)
                            pTalkProcess->pHigh->bStartedDialogue = false;
                        hDialogTarget = ahActor;
                        if (pStartProcess->pHigh != nullptr)
                            pStartProcess->pHigh->hDialogTarget = hDialogTarget;
                        BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > hStartHandle;
                        BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >* pActorHandle =
                            FUN_140d89690(this->pStartActor, &hStartHandle);
                        if (pTalkProcess->pHigh != nullptr)
                            pTalkProcess->pHigh->hDialogTarget.iBits = pActorHandle->iBits;
                        result = BSContainer::kContinue;
                    }
                }
            }
        }
    }
Done:
    pTalkActor->DecRefCount();
    return result;
}
