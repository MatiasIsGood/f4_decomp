// src/f4staging/f4blk_140ec0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "BSSimpleList.h"
#include <intrin.h>

// @f4 0x140ec01a0
namespace f4m_140ec01a0 {
class BSAnimationGraphManager;
class IKeywordFormBase;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return pPtr; }

private:
    T* pPtr;
};

extern "C" void FUN_141b10d00(BSTArrayBase*);
extern "C" void FUN_141b10fc0(BSTArrayBase*);
extern "C" bool FUN_141b10d50(BSTArrayBase*, const BSTArrayBase::IAllocatorFunctor&, unsigned int, unsigned int);

class BSScrapArrayAllocator {
protected:
    BSScrapArrayAllocator() : scrapHeap(nullptr), data(nullptr), capacity(0) {}

    void* scrapHeap;
    void* data;
    unsigned int capacity;

public:
    void Deallocate();
};

template <class T>
class BSScrapArray : private BSScrapArrayAllocator, private BSTArrayBase {
public:
    explicit BSScrapArray(unsigned int count) : BSScrapArrayAllocator()
    {
        FUN_141b10d00(this);
        FUN_141b10d50(this, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), count, sizeof(T));
    }

    ~BSScrapArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

class BSTSmallArrayHeapAllocatorCore {
protected:
    enum : unsigned int { kLocal = 0x80000000u };
    unsigned int capacityAndFlags;

public:
    void Deallocate();
};

template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator : private BSTSmallArrayHeapAllocatorCore {
protected:
    union {
        T* heap;
        unsigned char storage[sizeof(T) * N];
    };

    BSTSmallArrayHeapAllocator()
    {
        capacityAndFlags &= kLocal;
        capacityAndFlags |= kLocal;
    }

    const void* GetData() const { return capacityAndFlags & kLocal ? static_cast<const void*>(storage) : heap; }
    using BSTSmallArrayHeapAllocatorCore::Deallocate;
};

template <class T, unsigned int N>
class BSTSmallArray : private BSTSmallArrayHeapAllocator<T, N>, private BSTArrayBase {
public:
    BSTSmallArray() { FUN_141b10d00(this); }

    ~BSTSmallArray()
    {
        if (this->GetData()) {
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    unsigned int GetSize() const { return size; }
};

struct SubgraphHandle { uint64_t value; };
struct SubgraphIdentifier { uint64_t value; };

class BGSAnimationSubGraphDataSingleton {
public:
    enum Role { kPipboy = 4 };
};

enum IO_TASK_PRIORITY { kImmediate = 0 };

class TESForm {
protected:
    virtual ~TESForm();

private:
    unsigned char formData[0x40];
};

class IAnimationGraphManagerHolder {
protected:
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager>& arspAnimGraphMgr);
};

class TESObjectREFR : public TESForm, public IAnimationGraphManagerHolder {};

class Actor : public TESObjectREFR {
protected:
    bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager>& arspAnimGraphMgr) override;

private:
    unsigned char actorData[0x490 - 0x50];
};

class PlayerCharacter : public Actor {
protected:
    bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager>& arspAnimGraphMgr) override;

private:
    unsigned char playerData[0x8C8 - 0x490];
    BSTSmallArray<SubgraphHandle, 2> PipboyAnimSubGraph;
};

namespace BGSAnimationSystemUtils {
bool RequestAnimationSubGraph(const Actor&, const BSAnimationGraphManager&, const BGSAnimationSubGraphDataSingleton::Role&,
                              const BSScrapArray<const IKeywordFormBase*>&, const IO_TASK_PRIORITY&,
                              BSTSmallArray<SubgraphHandle, 2>&, BSTSmallArray<SubgraphIdentifier, 2>&);
void ReleaseSubGraph(const Actor&, BSTSmallArray<SubgraphHandle, 2>&, bool);
}

// src: PC_PDB_2019 0x140ec01a0
bool PlayerCharacter::SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager>& arspAnimGraphMgr)
{
    if (arspAnimGraphMgr.get()) {
        BSScrapArray<const IKeywordFormBase*> keywords(0);
        BSTSmallArray<SubgraphIdentifier, 2> subGraphID;
        BGSAnimationSystemUtils::RequestAnimationSubGraph(*this, *arspAnimGraphMgr.get(),
            BGSAnimationSubGraphDataSingleton::kPipboy, keywords, kImmediate, PipboyAnimSubGraph, subGraphID);
    } else if (PipboyAnimSubGraph.GetSize()) {
        BGSAnimationSystemUtils::ReleaseSubGraph(*this, PipboyAnimSubGraph, true);
    }
    return Actor::SetAnimationGraphManagerImpl(arspAnimGraphMgr);
}
}   // namespace f4m_140ec01a0

// @f4 0x140ec0c60
namespace f4m_140ec0c60 {
class TESObjectREFR; class Actor; class PlayerCharacter; class BGSScene;
class TESTopic; class TESTopicInfo; class DialogueItem; class DialogueResponse;
class TESQuest; class AIProcess; class HandleManager;
enum PLAYER_ACTION : int;
template<class T> class NiPointer;

template<class T,class Allocator=BSTArrayHeapAllocator> class BSTArray : public Allocator,public BSTArrayBase {};

template<unsigned int IndexBits,unsigned int AgeBits> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iBits(other.iBits) {}
    unsigned int iBits;
};
template<class T,class Base=BSUntypedPointerHandle<21,5> > class BSPointerHandle : public Base
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : Base(other) {}
    NiPointer<T> get() const;
};
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        const unsigned int newRefCount=_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if((newRefCount&0x3ff)==0) DeleteThis();
    }
};
template<class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject) { if(m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if(m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* object)
    {
        T* old=m_pObject;
        if(old!=object)
        {
            if(object) object->IncRefCount();
            m_pObject=object;
            if(old) old->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};
// Reasoned handle-table entry layout, used by the original resolver body.
struct PointerHandleEntry
{
    unsigned int flags;
    unsigned int unaccessedEntryState;
    BSHandleRefObject* object;
};
extern PointerHandleEntry DAT_1438cd030[2097152];
template<class T,class Manager> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle,NiPointer<T>& result)
    {
        const unsigned int bits=handle.iBits;
        if(bits!=0)
        {
            const unsigned int index=bits&0x1fffff;
            const unsigned int age=bits&0x3e00000;
            PointerHandleEntry& entry=DAT_1438cd030[index];
            result=static_cast<T*>(entry.object);
            if(!(entry.flags&0x4000000) || (entry.flags&0x3e00000)!=age || (result.m_pObject->m_uiRefCount>>11)!=index)
                result=0;
        }
        else result=0;
        return result.m_pObject!=0;
    }
};

template<class T,class Base> NiPointer<T> BSPointerHandle<T,Base>::get() const
{
    NiPointer<T> result;
    BSPointerHandleManagerInterface<T,HandleManager>::GetSmartPointer(*this,result);
    return result;
}

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};
class TESForm : public BaseFormComponent
{
public:
    unsigned char unaccessedSourceFiles[8];
    unsigned int iFormFlags,iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class TESObjectREFR : public TESForm,public BSHandleRefObject
{
public:
    // Unaccessed virtual slots are retained until the complete shared interface is available.
    virtual void ReservedReferenceVirtual01();
    virtual void ReservedReferenceVirtual02();
    virtual void ReservedReferenceVirtual03();
    virtual void ReservedReferenceVirtual04();
    virtual void ReservedReferenceVirtual05();
    virtual void ReservedReferenceVirtual06();
    virtual void ReservedReferenceVirtual07();
    virtual void ReservedReferenceVirtual08();
    virtual void ReservedReferenceVirtual09();
    virtual void ReservedReferenceVirtual10();
    virtual void ReservedReferenceVirtual11();
    virtual void ReservedReferenceVirtual12();
    virtual void ReservedReferenceVirtual13();
    virtual void ReservedReferenceVirtual14();
    virtual void ReservedReferenceVirtual15();
    virtual void ReservedReferenceVirtual16();
    virtual void ReservedReferenceVirtual17();
    virtual void ReservedReferenceVirtual18();
    virtual void ReservedReferenceVirtual19();
    virtual void ReservedReferenceVirtual20();
    virtual void ReservedReferenceVirtual21();
    virtual void ReservedReferenceVirtual22();
    virtual void ReservedReferenceVirtual23();
    virtual void ReservedReferenceVirtual24();
    virtual void ReservedReferenceVirtual25();
    virtual void ReservedReferenceVirtual26();
    virtual void ReservedReferenceVirtual27();
    virtual void ReservedReferenceVirtual28();
    virtual void ReservedReferenceVirtual29();
    virtual void ReservedReferenceVirtual30();
    virtual void ReservedReferenceVirtual31();
    virtual void ReservedReferenceVirtual32();
    virtual void ReservedReferenceVirtual33();
    virtual void ReservedReferenceVirtual34();
    virtual void ReservedReferenceVirtual35();
    virtual void ReservedReferenceVirtual36();
    virtual void ReservedReferenceVirtual37();
    virtual void ReservedReferenceVirtual38();
    virtual void ReservedReferenceVirtual39();
    virtual void ReservedReferenceVirtual40();
    virtual void ReservedReferenceVirtual41();
    virtual void ReservedReferenceVirtual42();
    virtual void ReservedReferenceVirtual43();
    virtual void ReservedReferenceVirtual44();
    virtual void ReservedReferenceVirtual45();
    virtual void ReservedReferenceVirtual46();
    virtual void ReservedReferenceVirtual47();
    virtual void ReservedReferenceVirtual48();
    virtual void ReservedReferenceVirtual49();
    virtual void ReservedReferenceVirtual50();
    virtual void ReservedReferenceVirtual51();
    virtual void ReservedReferenceVirtual52();
    virtual void ReservedReferenceVirtual53();
    virtual void ReservedReferenceVirtual54();
    virtual void ReservedReferenceVirtual55();
    virtual void ReservedReferenceVirtual56();
    virtual void ReservedReferenceVirtual57();
    virtual void ReservedReferenceVirtual58();
    virtual void ReservedReferenceVirtual59();
    virtual void ReservedReferenceVirtual60();
    virtual void ReservedReferenceVirtual61();
    virtual void ReservedReferenceVirtual62();
    virtual void ReservedReferenceVirtual63();
    virtual void ReservedReferenceVirtual64();
    virtual void ReservedReferenceVirtual65();
    virtual void ReservedReferenceVirtual66();
    virtual void ReservedReferenceVirtual67();
    virtual void ReservedReferenceVirtual68();
    virtual void ReservedReferenceVirtual69();
    virtual void ReservedReferenceVirtual70();
    virtual void ReservedReferenceVirtual71();
    virtual void ReservedReferenceVirtual72();
    virtual void ReservedReferenceVirtual73();
    virtual void ReservedReferenceVirtual74();
    virtual void ReservedReferenceVirtual75();
    virtual void ReservedReferenceVirtual76();
    virtual void ReservedReferenceVirtual77();
    virtual bool IsTalking() const;
    virtual void ReservedReferenceVirtual79();
    virtual void ReservedReferenceVirtual80();
    virtual void UpdateSoundCallBack(bool);
    virtual bool SetDialoguewithPlayer(bool,bool,TESTopicInfo*);
    virtual void ReservedReferenceVirtual83();
    virtual void ReservedReferenceVirtual84();
    virtual void ReservedReferenceVirtual85();
    virtual void ReservedReferenceVirtual86();
    virtual void ReservedReferenceVirtual87();
    virtual void ReservedReferenceVirtual88();
    virtual void ReservedReferenceVirtual89();
    virtual void ReservedReferenceVirtual90();
    virtual void ReservedReferenceVirtual91();
    virtual BGSScene* GetCurrentScene() const;
    TESTopicInfo* GetTopicInfoForPlayerGreeting();
    unsigned char unaccessedReferenceState[224];
};
class Actor : public TESObjectREFR
{
public:
    bool CanTalk();
    bool ReadMoreFlag(unsigned int bit) const { return (uiMoreFlags>>bit)&1; }
    bool StartGreetingPlayer(TESTopicInfo*,bool);
    void ForceDetect(Actor*,bool,float);
    void InterruptAttack();
    void InterruptCast(bool);
    unsigned char unaccessedActorBases[448];
    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    unsigned char unaccessedEditorState[40];
    AIProcess* pCurrentProcess;
    unsigned char unaccessedActorStateBeforeDialogue[116];
    BSPointerHandle<TESObjectREFR> hDialogueItemTarget;
    unsigned char unaccessedActorStateBeforeMoreFlags[192];
    unsigned int uiMoreFlags;
    unsigned char unaccessedActorTail[76];
};
class PlayerCharacter : public Actor
{
public:
    struct PlayerActionObject
    {
        float fTimer;
        BSPointerHandle<TESObjectREFR> hRefObj;
        PLAYER_ACTION eNext;
    };
    unsigned char unaccessedPlayerStateBeforeActions[1492];
    PlayerActionObject PlayerActionObjectsA[15];
    PLAYER_ACTION eMostRecentAction;
    unsigned char unaccessedPlayerStateBeforeFlags[740];
    bool bStaminaTutorialShown:1;
    bool bGoToJailQueued:1;
    bool bDoorAutosaveQueued:1;
    bool bSprintToggled:1;
    bool bUseHighSpeedLoading:1;
    bool bSceneActionActive:1;
    bool bSayingHello:1;
    bool bDisabledRadio:1;
    unsigned char unaccessedPlayerTail[15];
protected:
    void UpdatePlayerActions();
};
class DialogueItem
{
public:
    DialogueItem();
    ~DialogueItem();
    bool FirstResponse();
    bool NextResponse();
    BSTArray<DialogueResponse*> lResponses;
    TESTopicInfo* pInfo;
    TESTopic* pTopic;
    TESQuest* pQuest;
    TESObjectREFR* pSpeaker;
    unsigned int CurrentResponse;
    bool bEndResponse,bCanSkip,bSubtitle;
};
class TESTopicInfo : public TESForm
{
public:
    BGSScene* GetScene() const;
    TESTopic* pParentTopic;
    unsigned char unaccessedTopicInfoState[40];
};
class TESTopic
{
public:
    bool InitDialogueItem(DialogueItem&,TESObjectREFR*,TESObjectREFR*,TESTopicInfo*,TESTopic*,BSSimpleList<DialogueItem*>*);
};
extern bool FUN_1402c21f0(const BGSScene*);
class BGSScene : public TESForm
{
public:
    void SetPlayerWalkAway(bool);
    unsigned char unaccessedSceneState[144];
    BGSScene* pTemplateScene;
    unsigned int uiFlags;
    unsigned char unaccessedSceneTail[44];
};
class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> FUN_140e2a230();
    float GetAwarePlayerTimer() const;
    void SetTalkingtoPC(bool);
    void ClearDefaultHeadTrackTarget(Actor*);
};
class MenuTopicManager { public: TESObjectREFR* GetActorIsInDialogue(); };
class VATS { public: void QuitVATSPlayback(bool,bool,bool); };
extern PlayerCharacter* DAT_145aa4388;
extern MenuTopicManager* DAT_1458ceb30;
extern VATS* DAT_1458e2a30;
extern float DAT_145b5b6d0;

// src: PC_PDB_2019 0x140ec0c60
void PlayerCharacter::UpdatePlayerActions()
{
    const PLAYER_ACTION endAction=static_cast<PLAYER_ACTION>(15);
    PLAYER_ACTION action=eMostRecentAction;
    PLAYER_ACTION previous=endAction;
    while(action<endAction)
    {
        PlayerActionObject& current=PlayerActionObjectsA[action];
        if(!(current.fTimer>0.0f) && action!=static_cast<PLAYER_ACTION>(4) && action!=static_cast<PLAYER_ACTION>(7))
        {
            if(previous!=endAction) PlayerActionObjectsA[previous].eNext=current.eNext;
            else eMostRecentAction=current.eNext;
            action=current.eNext;
            current.eNext=static_cast<PLAYER_ACTION>(16);
        }
        else
        {
            current.fTimer-=DAT_145b5b6d0;
            previous=action;
            action=current.eNext;
        }
    }
    NiPointer<TESObjectREFR> spactortarget=BSPointerHandle<TESObjectREFR>(hDialogueItemTarget).get();
    if(!IsTalking())
    {
        TESObjectREFR* target=spactortarget.m_pObject;
        if(target && !target->IsTalking() && DAT_145aa4388->bSayingHello)
        {
            bSayingHello=false;
            pCurrentProcess->ClearDefaultHeadTrackTarget(DAT_145aa4388);
            Actor* actorTarget=target->cFormType==65 ? static_cast<Actor*>(target) : 0;
            TESTopicInfo* greetingInfo=0;
            if(actorTarget)
            {
                if(actorTarget->CanTalk() && actorTarget->pCurrentProcess)
                {
                    AIProcess* process=actorTarget->pCurrentProcess;
                    process->SetTalkingtoPC(true);
                    if(!(process->GetAwarePlayerTimer()>0.0f)) greetingInfo=actorTarget->GetTopicInfoForPlayerGreeting();
                    DialogueItem greetDialogue;
                    bool initialized=false;
                    if(greetingInfo)
                        initialized=greetingInfo->pParentTopic->InitDialogueItem(greetDialogue,target,DAT_145aa4388,greetingInfo,0,0);
                    process->SetTalkingtoPC(false);
                    if(greetingInfo && GetCurrentScene())
                    {
                        BGSScene* currentScene=GetCurrentScene();
                        const bool dialogueFlag=currentScene->pTemplateScene ? FUN_1402c21f0(currentScene->pTemplateScene) : ((currentScene->uiFlags>>5)&1)!=0;
                        if(dialogueFlag && greetingInfo->GetScene())
                        {
                            currentScene=GetCurrentScene();
                            if(greetingInfo->GetScene()!=currentScene) GetCurrentScene()->SetPlayerWalkAway(true);
                        }
                    }
                    if(initialized && greetDialogue.FirstResponse() && !greetDialogue.NextResponse() && !actorTarget->ReadMoreFlag(3))
                    {
                        actorTarget->ForceDetect(DAT_145aa4388,false,-1.0f);
                        actorTarget->StartGreetingPlayer(greetDialogue.pInfo,true);
                    }
                    else
                    {
                        InterruptAttack();
                        actorTarget->InterruptAttack();
                        NiPointer<TESObjectREFR> sptarg=process->FUN_140e2a230().get();
                        actorTarget->InterruptCast(false);
                        DAT_1458e2a30->QuitVATSPlayback(false,false,false);
                        bool dialogueFlag=false;
                        if(target->GetCurrentScene())
                        {
                            BGSScene* currentScene=actorTarget->GetCurrentScene();
                            dialogueFlag=currentScene->pTemplateScene ? FUN_1402c21f0(currentScene->pTemplateScene) : ((currentScene->uiFlags>>5)&1)!=0;
                        }
                        if(!dialogueFlag) actorTarget->StartGreetingPlayer(0,true);
                    }
                }
            }
            else if(!target->GetCurrentScene())
                target->SetDialoguewithPlayer(true,false,0);
        }
    }
    AIProcess* playerProcess=DAT_145aa4388->pCurrentProcess;
    NiPointer<TESObjectREFR> sptarget=playerProcess->FUN_140e2a230().get();
    if(sptarget.m_pObject && sptarget.m_pObject!=DAT_1458ceb30->GetActorIsInDialogue())
        sptarget.m_pObject->UpdateSoundCallBack(true);
}
static_assert(sizeof(TESForm)==32 && sizeof(BSHandleRefObject)==16 && sizeof(TESObjectREFR)==272,"reference bases");
static_assert(sizeof(Actor)==1168 && offsetof(Actor,pCurrentProcess)==768 && offsetof(Actor,hDialogueItemTarget)==892,"actor fields");
static_assert(offsetof(Actor,uiMoreFlags)==1088,"actor flags");
static_assert(sizeof(PlayerCharacter::PlayerActionObject)==12 && sizeof(PlayerCharacter)==3600,"player extents");
static_assert(offsetof(PlayerCharacter,PlayerActionObjectsA)==2660 && offsetof(PlayerCharacter,eMostRecentAction)==2840,"action chain");
static_assert(sizeof(DialogueItem)==64 && offsetof(DialogueItem,pInfo)==24,"dialogue layout");
static_assert(sizeof(BGSScene)==232 && offsetof(BGSScene,pTemplateScene)==176 && offsetof(BGSScene,uiFlags)==184,"scene layout");
}   // namespace f4m_140ec0c60
