#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "AIProcess.h"
#include "ActorPackage.h"
#include "BSPointerHandle.h"

// AIProcess::ProcessDialogue_MiddleHigh (AIProcess_MiddleHigh.obj)  // src: PC_PDB_2019 0x140e83100
// One middle-high dialogue step: when the actor's dialogue target is another actor, it resolves both
// talkers of the running dialogue package, keeps the scene flagged while they are close enough, and
// ends the dialogue otherwise; when the target is the player it either turns the actor toward the
// player or drops the dialogue.

class BGSScene;
class DialoguePackage;
class TESTopicInfo;
class TESPackage;
struct PACKAGE_DATA;

extern unsigned int DAT_145aa4390;   // hPlayer.iBits
extern const float DAT_142c9bdc0;    // the rotation speed the player-facing turn uses  // src: reasoned
extern float DAT_14371bc78;          // fSandBoxExtraDialogueRange

// src: PDB 1.10.155 (only the flag the player-facing branch reads)
struct MenuTopicManager
{
    unsigned char pad_0000[0x4c];
    bool bMenuOpen;   // 0x4c
};
extern MenuTopicManager* DAT_1458ceb30;

// src: PDB 1.10.155
struct PACKAGE_DATA
{
    unsigned int iPackFlags;   // 0x0
    char cPackType;            // 0x4
};

// src: PDB 1.10.155 (only the pack type the dialogue step compares)
class TESPackage
{
public:
    unsigned char pad_0000[0x20];
    PACKAGE_DATA PackData;   // 0x20
};

class DialoguePackage : public TESPackage
{
};

// src: PDB 1.10.155 (only the flags this dialogue step sets and clears)
class BGSScene
{
public:
    unsigned char pad_0000[0x28];
    unsigned int uiFlags;   // 0x28
};

// src: PDB 1.10.155 (the counted pointer the handle manager fills in; it holds one handle reference)
template <class T>
struct BSPointerHandleSmartPointer
{
    T* m_pObject;   // 0x0
};

// src: PDB 1.10.155 (the Actor virtual table slots this dialogue step calls; the shared header emits no virtual list for Actor)
struct ActorVtbl
{
    void* reserved[0x290 / 8];
    bool (*SetDialoguewithPlayer)(Actor* apActor, bool abFlag, bool abForceGreet, TESTopicInfo* apTopicInfo);   // slot 82 (+0x290)
    void* reserved2[(0x2e0 - 0x290) / 8 - 1];
    BGSScene* (*GetCurrentScene)(Actor* apActor);                                                              // slot 92 (+0x2e0)
    void* reserved3[(0x7b0 - 0x2e0) / 8 - 1];
    void (*EndDialogue)(Actor* apActor);                                                                       // slot 246 (+0x7b0)
};

// src: reasoned (a single flag bit, read the way the game's flag templates read them)
template <unsigned Bit>
inline bool TestFlag(unsigned int auiFlags)
{
    return ((auiFlags >> Bit) & 1) != 0;
}

__declspec(noalias) bool FUN_14000ab60(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> >* ahHandle, BSPointerHandleSmartPointer<TESObjectREFR>* aspResult);   // BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer  // src: PDB 1.10.155
__declspec(noalias) bool FUN_140023870(BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >* ahHandle, BSPointerHandleSmartPointer<Actor>* aspResult);                    // BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer  // src: PDB 1.10.155
float FUN_14040f6f0(const TESObjectREFR* apReference, const TESObjectREFR* apOther, bool abA, bool abB, bool abC);                                      // TESObjectREFR::GetDistanceSqFromReference  // src: PDB 1.10.155
float FUN_14071e7e0(TESPackage* apPackage, Actor* apActor, bool abA);                                                                                  // TESPackage::GetPackageRadiusActorToRefTarget  // src: PDB 1.10.155
bool FUN_140d89cd0(Actor* apActor);                                                                                                                    // Actor::CanRotate  // src: PDB 1.10.155
bool FUN_140dae940(Actor* apActor, NiPoint3 aTargetPoint, float afRotateSpeed);                                                                         // Actor::RequestRotate  // src: PDB 1.10.155
bool FUN_140daf860(Actor* apActor);                                                                                                                    // Actor::DidPathingFail  // src: PDB 1.10.155
TESPackage* FUN_140e2a710(AIProcess* apProcess);                                                                                                       // AIProcess::GetPackageThatIsRunning  // src: PDB 1.10.155
BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >* FUN_140f52fe0(DialoguePackage* apPackage, BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >* ahStarted);    // DialoguePackage::GetActorStartedConversation  // src: PDB 1.10.155
BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >* FUN_140f53000(DialoguePackage* apPackage, BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >* ahTarget);     // DialoguePackage::GetTargetOfConversation  // src: PDB 1.10.155

void FUN_140e83100(AIProcess* this_, Actor* apActor)
{
    BSPointerHandleSmartPointer<TESObjectREFR> ptarg;
    ptarg.m_pObject = nullptr;
    FUN_14000ab60(&this_->hTarget, &ptarg);

    if (this_->hTarget.iBits == DAT_145aa4390)
    {
        // the dialogue target is the player: with the topic menu closed the dialogue is dropped,
        // with it open the actor turns toward the player
        if (!DAT_1458ceb30->bMenuOpen)
        {
            (*reinterpret_cast<const ActorVtbl* const*>(apActor))->EndDialogue(apActor);
            (*reinterpret_cast<const ActorVtbl* const*>(apActor))->SetDialoguewithPlayer(apActor, true, true, nullptr);
        }
        else if (FUN_140d89cd0(apActor))
        {
            if (ptarg.m_pObject == nullptr)
                return;

            FUN_140dae940(apActor, ptarg.m_pObject->data.Location, DAT_142c9bdc0);
        }
    }
    else
    {
        DialoguePackage* pPackage = static_cast<DialoguePackage*>(FUN_140e2a710(this_));
        if (pPackage != nullptr)
        {
            BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > hTargetOfConversation;
            BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >* pTargetOfConversation =
                FUN_140f53000(pPackage, &hTargetOfConversation);

            BSPointerHandleSmartPointer<Actor> sptargettalker;
            sptargettalker.m_pObject = nullptr;
            FUN_140023870(pTargetOfConversation, &sptargettalker);

            BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > hStartedConversation;
            BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >* pStartedConversation =
                FUN_140f52fe0(pPackage, &hStartedConversation);

            BSPointerHandleSmartPointer<Actor> spstartedconversation;
            spstartedconversation.m_pObject = nullptr;
            FUN_140023870(pStartedConversation, &spstartedconversation);

            Actor* pStarted = spstartedconversation.m_pObject;
            Actor* pTalker = sptargettalker.m_pObject;
            if (pStarted != nullptr && pTalker != nullptr)
            {
                float fRadius = FUN_14071e7e0(pPackage, pStarted, false);
                BGSScene* pScene = (*reinterpret_cast<const ActorVtbl* const*>(apActor))->GetCurrentScene(apActor);
                AIProcess* pStartedProcess = pStarted->pCurrentProcess;
                if (pStartedProcess != nullptr)
                {
                    AIProcess* pTalkerProcess = pTalker->pCurrentProcess;
                    if (pTalkerProcess != nullptr)
                    {
                        // a talk package keeps the scene going; any other running package ends the dialogue
                        TESPackage* pCurrentPackage;
                        if (pStarted != apActor)
                            pCurrentPackage = pStartedProcess->CurrentPackage.pPackage;
                        else
                            pCurrentPackage = pTalkerProcess->CurrentPackage.pPackage;

                        if (pCurrentPackage != nullptr && pCurrentPackage->PackData.cPackType != 28)
                        {
                            if (pScene != nullptr)
                            {
                                unsigned int uiFlags = pScene->uiFlags;
                                if (TestFlag<5>(uiFlags) && TestFlag<2>(uiFlags))
                                    pScene->uiFlags = uiFlags | 0x100000;
                            }
                            (*reinterpret_cast<const ActorVtbl* const*>(apActor))->EndDialogue(apActor);
                        }
                        else if (pScene != nullptr && TestFlag<2>(pScene->uiFlags))
                        {
                            float fSandboxRange = DAT_14371bc78;
                            if (!(FUN_14040f6f0(pStarted, pTalker, false, false, true) > fRadius * fRadius + fSandboxRange))
                            {
                                pScene->uiFlags &= ~4;
                            }
                            else if (FUN_140daf860(pStarted))
                            {
                                pScene->uiFlags |= 0x100000;
                                (*reinterpret_cast<const ActorVtbl* const*>(apActor))->EndDialogue(apActor);
                            }
                        }
                    }
                }
            }
            else
            {
                (*reinterpret_cast<const ActorVtbl* const*>(apActor))->EndDialogue(apActor);
            }

            if (spstartedconversation.m_pObject != nullptr)
                spstartedconversation.m_pObject->DecRefCount();
            if (sptargettalker.m_pObject != nullptr)
                sptargettalker.m_pObject->DecRefCount();
        }
        else
        {
            (*reinterpret_cast<const ActorVtbl* const*>(apActor))->EndDialogue(apActor);
        }
    }

    if (ptarg.m_pObject != nullptr)
        ptarg.m_pObject->DecRefCount();
}
