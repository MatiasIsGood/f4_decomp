// src/f4staging/f4blk_140590000_9_f4_mbsuntypedpointerhandle.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "OBJ_REFR.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "BSSimpleList.h"
#include "MagicTarget.h"
#include "NiPointer.h"

// @f4 0x1405997e0
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace f4m_1405997e0 {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

extern uint32_t DAT_1438cce04;
class TESObjectREFR;
class TESObjectCELL;
class Actor;
class BGSScene;
class TESTopic;
class TESTopicInfo;
class DialogueItem;
class TESQuest;
class BGSKeyword;
class BGSSoundOutput;
class BGSSoundCategory;
class BGSDialogueBranch;
class TESFile;
class BGSLoadFormBuffer;
class TESPackage;
class ExtraDataList;
class ExtraSayToTopicInfo;
class TESFurniture;
class ModelLoader;
class BGSStoryTeller;
class MenuTopicManager;
class PlayerCharacter;
class HandleManager;

enum DIALOGUE_TYPE {};
enum DIALOGUE_SUBTYPE {};
enum SCENE_ACTION_TYPE {};

class BSSoundHandle
{
public:
    BSSoundHandle() : uiSoundID(0xFFFFFFFF), bAssumeSuccess(false), cState(0) {}
    unsigned int uiSoundID;
    bool bAssumeSuccess;
    unsigned char cState;
    unsigned char pad06[2];
};


template <class T0, class T1> class BSPointerHandleManagerInterface;

class TESTopicInfo : public TESForm
{
public:
    TESTopic* pParentTopic;
    BGSScene* GetScene() const;
    BGSSoundOutput* GetSoundOutputModel() const;
};

class DialogueItem
{
public:
    uint8_t unknown000[0x18];
    TESTopicInfo* pInfo;
    TESTopic* pTopic;
    bool FirstResponse();
};

class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAliasedRef(unsigned int aliasID) const;
};

// src: PDB 1.10.155 (class template, its nested class Entry: the members, IsValid, QAge and IsInUse); the
// bodies as the game's own copies of the 21 / 5 instance have them
template <class TUntypedHandle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the body of the game's own copy of this instance (the const overload the target calls): the
// handle's entry gives the object, kept only while the entry is in use, of the handle's age, and still names
// that entry
template <class THandledObject, class THandleManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<THandledObject, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<THandledObject>& spSmartPointerOut)
    {
        if (ahHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = ahHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = ahHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<THandledObject*>(rentry.spPointer.operator->());
            if (!rentry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
    static BSPointerHandle<THandledObject, BSUntypedPointerHandle<21, 5> > CreateHandle(THandledObject* apObject);
};

template <class T0>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer() {}
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& handle)
    {
        T0::GetSmartPointer(handle, *this);
    }
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > TESObjectRefSmartPtr;

class AIProcess
{
public:
    enum HEAD_TRACK_TYPE {};
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentHeadTrackTarget(HEAD_TRACK_TYPE type) const;
    DialogueItem* GetGreetingInfo();
    bool ProcessGreet(Actor* actor, TESTopic* topic, TESTopicInfo* topicInfo, bool a4, bool a5, bool a6, bool a7);
    void SetTalkingtoPC(bool talking);
    bool GetGreetingFlag() const;
    bool GetSkippingRestofGreeting() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > FUN_140e75370() const;
};

class ActorState
{
public:
    virtual ~ActorState();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual unsigned int unknown120();
    uint32_t unknown008Bits;
    uint8_t unknown00c[4];
};

struct TESObjectRefMiddleGap
{
    uint8_t unknown030[0x88];
};
struct ActorMiddleGap
{
    uint8_t unknown138[0x198];
};

class ExtraDataList
{
public:
    ExtraSayToTopicInfo* GetSayToExtra() const;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public TESObjectRefMiddleGap
{
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    void* pLoadedData;
    void* pInventoryList;
    ExtraDataList* spExtraList;
    uint8_t unknown108[8];
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual bool IsTalking() const;
    virtual void unknown278();
    virtual void unknown280();
    virtual void UpdateSoundCallBack(bool flag);
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void StopCurrentDialogue(bool flag);
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual bool IsDead(bool flag) const;
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    TESObjectREFR* GetLinkedRef(BGSKeyword* keyword);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > CreateRefHandle()
    {
        if ((m_uiRefCount & 0x3ff) == 0)
        {
            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > h;
            h.iBits = DAT_1438cce04;
            return h;
        }
        return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
    }
    bool VoiceSoundFunction(BSSoundHandle& handle, TESTopic* topic, Actor* actor, const BGSSoundOutput* outputModel, const BGSSoundCategory* category);
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public ActorMiddleGap
{
public:
    uint32_t m_uFlags;
    float fUpdateTargetTimer;
    uint8_t unknown2d8[0x28];
    AIProcess* pCurrentProcess;
    uint8_t unknown308[0x17c];
    uint32_t unknown484;
    virtual void unknown630();
    virtual void unknown638();
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6a0();
    virtual void unknown6a8();
    virtual void unknown6b0();
    virtual void unknown6b8();
    virtual void unknown6c0();
    virtual void unknown6c8();
    virtual void unknown6d0();
    virtual void unknown6d8();
    virtual void unknown6e0();
    virtual void unknown6e8();
    virtual void unknown6f0();
    virtual void unknown6f8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738();
    virtual void unknown740();
    virtual void unknown748();
    virtual void unknown750();
    virtual void unknown758();
    virtual void unknown760();
    virtual void unknown768();
    virtual void unknown770();
    virtual void unknown778();
    virtual void unknown780();
    virtual void unknown788();
    virtual void unknown790();
    virtual void unknown798();
    virtual void unknown7a0();
    virtual void unknown7a8();
    virtual void unknown7b0();
    virtual void unknown7b8();
    virtual void unknown7c0();
    virtual void InitiateGetUpPackage();
    bool IsInSittingSleepingState(bool flag);
    bool IsTryingToEnterFurniture() const;
    bool CanHeadTrack(const TESObjectREFR& target, bool flag);
    bool ShouldRotateToTrack();
    bool CalculateIsFacingActor(TESObjectREFR* target) const;
};

class TESFurniture
{
public:
    bool QMustExitToTalk();
};

struct DialogueData
{
    uint16_t unknown030;
    uint16_t type;
};
class TESTopic : public TESForm
{
public:
    uint8_t unknown020[0x10];
    DialogueData m_Data;
    uint8_t unknown034[0x2c];
    uint32_t uiNumTopicInfos;
    TESTopicInfo* GetMatchingInfo(TESObjectREFR* actor, TESObjectREFR* target) const;
    DialogueItem* CreateDialogueItem(TESObjectREFR* actor, TESObjectREFR* target, TESTopicInfo* info, TESTopic* topic, BSSimpleList<DialogueItem*>* list);
};

class BGSScene : public TESForm
{
public:
    uint8_t unknown020[8];
    uint32_t m_uFlags;
    uint8_t unknown02c[0x7c];
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
    uint32_t uiFlags;
    bool QAllowDialogueCamera() const;
    void SetLastSpeakerID(unsigned int speakerID);
    void SetLastTarget(TESObjectREFR* target);
};

class ModelLoader
{
public:
    bool IsReferenceQueued(const TESObjectREFR* refr) const;
};

class BGSStoryTeller
{
public:
    TESTopicInfo* GetRunningQuestTopicInfo(DIALOGUE_TYPE type, DIALOGUE_SUBTYPE subtype, TESObjectREFR* actor, TESObjectREFR* target, TESTopic* topic, BGSDialogueBranch* branch, BGSKeyword* keyword);
};

class MenuTopicManager
{
public:
    uint8_t unknown000[0x14];
    uint32_t unknown014;
    uint8_t unknown018[0x34];
    uint8_t unknown04c;
    void SetSpeaker(TESObjectREFR* speaker);
};

class PlayerCharacter : public TESObjectREFR
{
public:
    void StartDialogueRotation(TESObjectREFR* target, bool flag);
    bool UpdateDialogueMenuFOV(bool flag);
    void UpdateDialogueRotation();
};

class BGSSceneActionDialogue;
class PlayerCamera
{
    friend class BGSSceneActionDialogue;
private:
    bool QCameraEquals(unsigned int camera) const;
};

extern uint32_t DAT_1438cce04;
extern MenuTopicManager* DAT_1458ceb30;
extern PlayerCamera* DAT_1458ceb28;
extern ModelLoader* DAT_1458cee90;
extern BGSStoryTeller* DAT_1458d0778;
extern PlayerCharacter* DAT_145aa4388;
extern BGSKeyword* DAT_1459dbb40;
extern TESObjectREFR* DAT_1459d6fd0;
extern float DAT_145b5b6d0;

void FUN_14047f6e0(TESObjectREFR* refr, TESTopic* topic);  // TESObjectREFR::SetSayToTopic
void FUN_14047f6b0(TESObjectREFR* refr, DialogueItem* item, const BGSSoundOutput* outputModel, const BGSSoundCategory* category);  // TESObjectREFR::SetSayToTopicInfo
bool FUN_1402c21f0(BGSScene* scene);  // BGSScene::QPlayerDialogueScene
bool FUN_140daf800(Actor* actor);  // Actor::IsPathing

void SetDwordBitAt43CMask400000(unsigned int* value, bool flag);  // Actor::SetSceneRotationHeadTrack

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);
    virtual void InitItem(BGSScene* scene);
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy(BGSSceneAction* action);
    virtual bool QIsLooping() const;
    virtual bool QFaceHeadTrackTarget(const BGSScene* scene) const;
    virtual SCENE_ACTION_TYPE GetActionType() const;
    virtual bool QActionCanEnd() const;
    virtual bool IsPackageActive(BGSScene* scene, TESPackage* package, Actor* actor) const;
    virtual void LoadGame(BGSScene* scene, BGSLoadFormBuffer* buffer);
    virtual void SaveGame(BGSLoadFormBuffer* buffer);
    virtual void Revert(BGSLoadFormBuffer* buffer);
    virtual void InitLoadGame(BGSScene* scene, BGSLoadFormBuffer* buffer);
    virtual void ResetActionData(BGSScene* scene);
    virtual void SetInput();
    virtual float GetActionPercentDone(const BGSScene* scene);
    virtual void StartAction(BGSScene* scene);
    virtual void EndAction(BGSScene* scene);
    virtual void CleanUpActionActor(BGSScene* scene);
    virtual void UpdateAction(BGSScene* apParentScene);
    unsigned int iActorID;
    uint8_t unknown00c[4];
    unsigned int iFlags;
    uint8_t unknown014;
    uint8_t unknown015[0xb];
};

class BGSSceneActionDialogue : public BGSSceneAction
{
public:
    virtual bool QIsLooping() const;
    virtual bool QFaceHeadTrackTarget(const BGSScene* scene) const;
    virtual void StartAction(BGSScene* scene);
    virtual void EndAction(BGSScene* scene);
    virtual void UpdateAction(BGSScene* apParentScene);
    void ComputeCurrentHeadtrackTarget(BGSScene* scene, Actor* actor);
    TESTopic* pTopic;
    float fMaxLoopTime;
    float fMinLoopTime;
    BSTArray<unsigned int, BSTArrayHeapAllocator> iHeadTrackTargetA;
    float fCurrentLoopTimer;
    uint8_t unknown04c[4];
    BGSKeyword* pAnimFaceArchType;
    BGSKeyword* pSubtypeKeyword;
    BGSSoundOutput* pOutputModel;
    uint8_t unknown068[8];
    unsigned int iHeadTargetValue;
    float fHeadTrackChangeTimer;
};

// src: PC_PDB_2019 0x1405997e0
void BGSSceneActionDialogue::UpdateAction(BGSScene* apParentScene)
{
    TESQuest* pQuest = apParentScene->pParentQuest;
    TESObjectRefSmartPtr spref(pQuest->GetAliasedRef(iActorID));
    if (spref)
    {
        Actor* actor = spref->cFormType == 0x41 ? static_cast<Actor*>((TESObjectREFR*)spref) : 0;

        if (!actor)
        {
            if (spref->spExtraList->GetSayToExtra())
            {
                BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle = spref->CreateRefHandle();
                if (DAT_1458ceb30->unknown014 != handle.iBits)
                    spref->UpdateSoundCallBack(true);
            }
            else
            {
                EndAction(apParentScene);
            }
        }
        else if (((uint8_t)(iFlags >> 14) & 1) == 0)
        {
            TESObjectRefSmartPtr sptarget(actor->pCurrentProcess ? actor->pCurrentProcess->GetCurrentHeadTrackTarget(static_cast<AIProcess::HEAD_TRACK_TYPE>(4)) : actor->pCurrentProcess->GetCurrentHeadTrackTarget(static_cast<AIProcess::HEAD_TRACK_TYPE>(3)));

            bool bSkipDialogue = false;
            if (actor->IsTalking() && actor->pCurrentProcess)
            {
                DialogueItem* greeting = actor->pCurrentProcess->GetGreetingInfo();
                if (greeting)
                {
                    uint16_t topicType = greeting->pTopic->m_Data.type;
                    if (topicType == 0x58 || topicType == 0x11 || topicType == 0x76)
                        bSkipDialogue = true;
                }
                if (!bSkipDialogue)
                    actor->StopCurrentDialogue(false);
            }

            if (!bSkipDialogue)
            {
                bool bProceed;
                {
                    TESObjectRefSmartPtr spfurniture(actor->pCurrentProcess->FUN_140e75370());
                    if (spfurniture && reinterpret_cast<TESFurniture*>(spfurniture->data.pObjectReference)->QMustExitToTalk() && (actor->IsInSittingSleepingState(false) || actor->IsTryingToEnterFurniture()))
                    {
                        if (!actor->IsTryingToEnterFurniture())
                            actor->InitiateGetUpPackage();
                        bProceed = false;
                    }
                    else if (sptarget && ((actor->unknown484 & 7) == 7 || DAT_1458ceb28->QCameraEquals(12)) && actor->CanHeadTrack(*sptarget, false) && QFaceHeadTrackTarget(apParentScene) && actor->unknown120() == 0)
                    {
                        if (actor->ShouldRotateToTrack())
                            actor->m_uFlags |= 0x400000;
                        else
                            actor->m_uFlags &= 0xffbfffff;
                        if (((uint8_t)(iFlags >> 22) & 1) != 0)
                            bProceed = actor->CalculateIsFacingActor(sptarget);
                        else
                            bProceed = true;
                    }
                    else
                    {
                        bProceed = true;
                    }
                }

                if (bProceed && !actor->IsTalking())
                {
                    AIProcess* pProcess = actor->pCurrentProcess;
                    if (!DAT_1458cee90->IsReferenceQueued(actor))
                    {
                        TESTopic* topic = pTopic;
                        TESTopicInfo* topicInfo = 0;
                        if (((uint8_t)(iFlags >> 10) & 1) != 0)
                        {
                            topicInfo = DAT_1458d0778->GetRunningQuestTopicInfo(static_cast<DIALOGUE_TYPE>(0), pSubtypeKeyword ? static_cast<DIALOGUE_SUBTYPE>(0) : static_cast<DIALOGUE_SUBTYPE>(2), actor, DAT_145aa4388, 0, 0, pSubtypeKeyword);
                            if (topicInfo)
                                topic = topicInfo->pParentTopic;
                        }
                        else if (topic && topic->uiNumTopicInfos > 0)
                        {
                            topicInfo = topic->GetMatchingInfo(actor, sptarget);
                        }

                        if (topicInfo && pProcess && pProcess->ProcessGreet(actor, topic, topicInfo, false, false, false, false))
                        {
                            SetDwordBitAt43CMask400000(reinterpret_cast<unsigned int*>(actor), false);

                            BGSKeyword* pKeyword = DAT_1459dbb40;
                            if (pKeyword)
                            {
                                TESObjectREFR* linkedRef = actor->GetLinkedRef(pKeyword);
                                DialogueItem* greeting = actor->pCurrentProcess->GetGreetingInfo();
                                TESObjectREFR* firstLinkedRef = linkedRef;
                                while (linkedRef && greeting && greeting->pInfo)
                                {
                                    DialogueItem* dialogueItem = topic->CreateDialogueItem(actor, sptarget, greeting->pInfo, 0, 0);
                                    if (dialogueItem)
                                    {
                                        FUN_14047f6e0(linkedRef, topic);
                                        FUN_14047f6b0(linkedRef, dialogueItem, greeting->pInfo->GetSoundOutputModel(), 0);
                                        dialogueItem->FirstResponse();
                                        BSSoundHandle handle;
                                        Actor* voiceTarget = 0;
                                        if (sptarget)
                                            voiceTarget = (sptarget->cFormType == 0x41) ? static_cast<Actor*>((TESObjectREFR*)sptarget) : 0;
                                        linkedRef->VoiceSoundFunction(handle, topic, voiceTarget, greeting->pInfo->GetSoundOutputModel(), 0);
                                    }
                                    linkedRef = linkedRef->GetLinkedRef(pKeyword);
                                    if (linkedRef == firstLinkedRef || !linkedRef)
                                        break;
                                }
                            }

                            if (topicInfo->GetScene() == apParentScene)
                            {
                                iFlags |= 0x2000;
                                apParentScene->m_uFlags |= 0x400;
                            }
                            iFlags |= 0x4000;
                            if ((((unsigned char)~(unsigned char)(iFlags >> 21)) & 1) != 0)
                            {
                                bool allowCamera = apParentScene->QAllowDialogueCamera();
                                if (!allowCamera)
                                {
                                    if (apParentScene->pTemplateScene)
                                        allowCamera = FUN_1402c21f0(apParentScene->pTemplateScene);
                                    else
                                        allowCamera = ((uint8_t)(apParentScene->uiFlags >> 5) & 1) != 0;
                                }
                                if (allowCamera)
                                {
                                    apParentScene->SetLastSpeakerID(iActorID);
                                    apParentScene->SetLastTarget(sptarget);
                                }
                            }
                        }
                        else if (actor == DAT_1459d6fd0 && (static_cast<TESObjectREFR*>((TESObjectREFR*)spref) == reinterpret_cast<TESObjectREFR*>(DAT_145aa4388) || iHeadTrackTargetA.size >= 1))
                        {
                            TESObjectRefSmartPtr sphead(actor->pCurrentProcess->GetCurrentHeadTrackTarget(static_cast<AIProcess::HEAD_TRACK_TYPE>(4)));
                            if (!sphead)
                            {
                                EndAction(apParentScene);
                            }
                            else
                            {
                                Actor* headActor = sphead->cFormType == 0x41 ? static_cast<Actor*>((TESObjectREFR*)sphead) : 0;
                                if (headActor && !FUN_140daf800(headActor))
                                {
                                    if (DAT_1458ceb30->unknown04c != 0)
                                    {
                                        if (headActor->pCurrentProcess)
                                            headActor->pCurrentProcess->SetTalkingtoPC(true);
                                        DAT_1458ceb30->SetSpeaker(headActor);
                                        DAT_145aa4388->StartDialogueRotation(headActor, false);
                                    }
                                    if (DAT_1458ceb28->QCameraEquals(12) || DAT_145aa4388->UpdateDialogueMenuFOV(false))
                                    {
                                        if (!QIsLooping())
                                            unknown014 |= 2;
                                    }
                                }
                            }
                        }
                        else
                        {
                            EndAction(apParentScene);
                        }
                    }
                }
            }
        }
        else
        {
            if (actor->IsDead(true) || ((uint8_t)(actor->iFormFlags >> 11) & 1) != 0 || (!actor->IsTalking() && (!actor->pCurrentProcess || !actor->pCurrentProcess->GetGreetingFlag() || actor->pCurrentProcess->GetSkippingRestofGreeting())))
            {
                EndAction(apParentScene);
            }
            else
            {
                if (actor == DAT_1459d6fd0)
                {
                    if (iHeadTrackTargetA.size > 0)
                    {
                        TESObjectRefSmartPtr spdialogHeadTarget(pQuest->GetAliasedRef(static_cast<unsigned int*>(iHeadTrackTargetA.data)[iHeadTargetValue]));
                        if (spdialogHeadTarget)
                        {
                            DAT_145aa4388->UpdateDialogueRotation();
                            DAT_145aa4388->UpdateDialogueMenuFOV(false);
                        }
                    }
                }
                else if (iHeadTrackTargetA.size > 1)
                {
                    fHeadTrackChangeTimer -= DAT_145b5b6d0;
                    if (!(fHeadTrackChangeTimer > 0.0f))
                        ComputeCurrentHeadtrackTarget(apParentScene, actor);
                }
            }
        }
        if (QIsLooping() && (!actor || !actor->IsTalking()))
            StartAction(apParentScene);
    }
    else
    {
        if (iActorID & 1) { if (iFlags & 1) EndAction(apParentScene); else EndAction(apParentScene); }
        else EndAction(apParentScene);
    }
}
}   // namespace f4m_1405997e0
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
