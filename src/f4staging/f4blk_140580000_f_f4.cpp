// src/f4staging/f4blk_140580000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"

// @f4 0x14058fb70
namespace f4m_14058fb70 {
class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSScene;
class BGSScenePhase;
class TESFile;
class TESFileArray;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESForm {
public:
    virtual ~TESForm();

protected:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    Actor* AsActor();
};

class Actor : public TESObjectREFR {};

inline Actor* TESObjectREFR::AsActor()
{
    const uint8_t kActorReference = 0x41;
    return formType == kActorReference ? static_cast<Actor*>(this) : nullptr;
}

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    const uint32_t* GetHandle() const { return &value; }

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

struct SmartPtr_14000ac90 {
    SmartPtr_14000ac90() : object(nullptr) {}
    TESObjectREFR* object;
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& reference);

template <class T>
class NiPointer {
public:
    explicit NiPointer(const BSPointerHandle<T>& handle)
    {
        SmartPtr_14000ac90 reference;
        ResolveHandle_14000ac90(handle.GetHandle(), reference);
        ptr = reference.object;
    }
    ~NiPointer()
    {
        if (ptr)
            ptr->DecRefCount();
    }
    T* get() const { return ptr; }

private:
    NiPointer(const NiPointer&);
    NiPointer& operator=(const NiPointer&);
    T* ptr;
};

class TESQuest {
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(uint32_t aliasID) const;
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* entry = nullptr) : entry(entry) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& other) : entry(other.entry) {}
    bool operator==(const BSTArrayConstIterator& other) const { return entry == other.entry; }
    bool operator!=(const BSTArrayConstIterator& other) const { return !(*this == other); }

protected:
    const T* entry;
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    explicit BSTArrayIterator(T* entry = nullptr) : BSTArrayConstIterator<T>(entry) {}
    const T& operator*() const { return *this->entry; }
    BSTArrayIterator& operator++()
    {
        ++this->entry;
        return *this;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin()
    {
        if (!size)
            return iterator();
        return iterator(static_cast<T*>(this->data));
    }

    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(!size ? nullptr : static_cast<const T*>(this->data) + size);
    }

    template <class Visitor>
    BSContainer::ForEachResult ForEach(Visitor& visit)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        auto&& cursor = begin();
        const BSTArrayConstIterator<T> finish = end();
        if (cursor == finish)
            return result;
        do {
            result = visit(*cursor);
            if (result != BSContainer::kContinue)
                break;
        } while (++cursor != finish);
        return result;
    }
};

class BGSSceneAction {
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);
    virtual void ActionSlot02();
    virtual void ActionSlot03();
    virtual void ActionSlot04();
    virtual void Copy(BGSSceneAction* action);
    virtual bool AllowsMissingActor() const;
    virtual void ActionSlot07();
    virtual void ActionSlot08();
    virtual void ActionSlot09();
    virtual void ActionSlot10();
    virtual void LoadGame(BGSScene* scene, BGSLoadFormBuffer* loadBuffer);
    virtual void SaveGame(BGSSaveFormBuffer* saveBuffer);
    virtual void ActionSlot13();
    virtual void ActionSlot14();
    virtual void ResetActionData(BGSScene* scene);
    virtual void ActionSlot16();
    virtual void ActionSlot17();
    virtual void ActionSlot18();
    virtual void EndAction(BGSScene* scene);

    bool IsRunning() const { return (flags & kRunning) != 0; }
    uint32_t GetActorID() const { return actorID; }
    void SetComplete() { flags |= kComplete; }

private:
    enum ActionFlag { kRunning = 1, kComplete = 2 };

    uint32_t actorID;
    uint8_t actionData[0x14 - 0xc];
    uint8_t flags;
};

class BGSScene {
protected:
    void StopAllActions();

private:
    struct StopAllActionsFunctor {
        BSContainer::ForEachResult operator()(BGSSceneAction* action);
        BGSScene* scene;
    };

    uint8_t formAndKeywordData[0x28];
    uint32_t m_uFlags;
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<uint32_t> ActorsA;
    BSTArray<uint32_t> ActorFlagsA;
    BSTArray<uint32_t> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*> ActionsA;
    TESQuest* pParentQuest;
};

inline BSContainer::ForEachResult BGSScene::StopAllActionsFunctor::operator()(BGSSceneAction* action)
{
    if (action->IsRunning()) {
        const NiPointer<TESObjectREFR> reference(scene->pParentQuest->GetAliasedRef(action->GetActorID()));
        Actor* actor = nullptr;
        if (TESObjectREFR* actorRef = reference.get())
            actor = actorRef->AsActor();
        if (!actor && !action->AllowsMissingActor())
            action->SetComplete();
        action->EndAction(scene);
    }
    action->ResetActionData(scene);
    return BSContainer::kContinue;
}

// src: PC_PDB_2019 0x14058fb70
void BGSScene::StopAllActions()
{
    StopAllActionsFunctor stopAction = { this };
    ActionsA.ForEach(stopAction);
}
}   // namespace f4m_14058fb70

// @f4 0x14058fde0
namespace f4m_14058fde0 {
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const ObjectRefHandle& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// Looks up the reference a handle stands for.
static inline NiPointer<TESObjectREFR> GetHandleReference(const ObjectRefHandle& arHandle)
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, spRef);
    return spRef;
}

// src: PC_PDB_2019 (TESQuest::GetAliasedRef)
class TESQuest
{
public:
    ObjectRefHandle GetAliasedRef(unsigned int auiAliasID) const throw();
};

class BGSScene;
class TESTopic;
class BSExtraData;

// src: PC_PDB_2019 (ExtraSayToTopicInfo: the topic at 0x18)
class ExtraSayToTopicInfo
{
public:
    char cExtraData[0x18];
    TESTopic* pTopic;   // 0x18
};

BSExtraData* GetSayToTopicInfoExtraData(const ExtraDataList* apList) throw();

// src: PC_PDB_2019 (AIProcess: the speaking topic and the greeting skip)
class AIProcess
{
public:
    TESTopic* GetSpeakingTopic() const throw();
    bool GetSkippingRestofGreeting() const throw();
};

// src: PC_PDB_2019 (Actor: the current process at 0x300)
class Actor : public TESObjectREFR
{
public:
    char cActorData[0x300 - sizeof(TESObjectREFR)];
    AIProcess* pCurrentProcess;   // 0x300
};

// src: PC_PDB_2019 (BGSSceneAction: alias 0x08, flags 0x14; type in slot 8)
class BGSSceneAction
{
public:
    enum SCENE_ACTION_TYPE
    {
        SCENE_ACTION_DIALOGUE = 0,
        SCENE_ACTION_PLAYER_DIALOGUE = 3,
        SCENE_ACTION_NPC_RESPONSE_DIALOGUE = 5,
    };

    virtual ~BGSSceneAction();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual bool QIsLooping() const throw();
    virtual void v38();
    virtual SCENE_ACTION_TYPE GetActionType() const throw();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void ResetActionData(BGSScene* apScene) throw();
    virtual void v80();
    virtual void v88();
    virtual void v90();
    virtual void EndAction(BGSScene* apScene) throw();

    unsigned int uiActorID;      // 0x08
    unsigned short usStartPhase; // 0x0c
    unsigned short usEndPhase;   // 0x0e
    unsigned int uiFlags;        // 0x10
    bool bActive : 1;            // 0x14
    bool bActionComplete : 1;
};

// src: PC_PDB_2019 (BGSSceneActionDialogue: the topic at 0x20)
class BGSSceneActionDialogue : public BGSSceneAction
{
public:
    char cPad018[0x20 - 0x18];
    TESTopic* pTopic;   // 0x20
};

// src: PC_PDB_2019 (BGSSceneActionPlayerDialogue: the NPC topic at 0x88)
class BGSSceneActionPlayerDialogue : public BGSSceneAction
{
public:
    char cPad018[0x88 - 0x18];
    TESTopic* pNPCTopic;   // 0x88
};

// src: PC_PDB_2019 (BGSSceneActionNPCResponseDialogue: the NPC topic at 0x88)
class BGSSceneActionNPCResponseDialogue : public BGSSceneAction
{
public:
    char cPad018[0x88 - 0x18];
    TESTopic* pNPCTopic;   // 0x88
};

// src: PC_PDB_2019 (BGSScene: the parent quest at 0xa8)
class BGSScene
{
public:
    char cPad000[0xa8];
    TESQuest* pParentQuest;   // 0xa8

    struct SetCurrentActionCompleteFunctor
    {
        BSContainer::ForEachResult operator()(BGSSceneAction* apAction);

        BGSScene* pScene;              // 0x00
        TESObjectREFR* pActorRef;      // 0x08
        BGSSceneAction::SCENE_ACTION_TYPE eType;   // 0x10
    };
};

// Ends the active action of the given type that belongs to the given actor once the actor has said
// the action's line (or skipped the rest of a greeting); stops the walk at that action.
// src: PC_PDB_2019 0x14058fde0
BSContainer::ForEachResult BGSScene::SetCurrentActionCompleteFunctor::operator()(BGSSceneAction* apAction)
{
    bool bContinue = true;
    if (apAction)
    {
        TESQuest* pQuest = pScene->pParentQuest;
        NiPointer<TESObjectREFR> spRef = GetHandleReference(pQuest->GetAliasedRef(apAction->uiActorID));
        if (spRef)
        {
            if (spRef == pActorRef && apAction->bActive && apAction->GetActionType() == eType)
            {
                if (!apAction->QIsLooping())
                {
                    Actor* pActor = spRef->cFormType == 65 ? static_cast<Actor*>(spRef.m_pObject) : 0;
                    TESTopic* pSpeakingTopic = 0;
                    TESTopic* pActionTopic = 0;
                    if (!pActor)
                    {
                        ExtraSayToTopicInfo* pSayTo = reinterpret_cast<ExtraSayToTopicInfo*>(GetSayToTopicInfoExtraData(spRef->spExtraList.pPtr));
                        if (pSayTo)
                            pSpeakingTopic = pSayTo->pTopic;
                    }
                    else if (pActor->pCurrentProcess)
                    {
                        pSpeakingTopic = pActor->pCurrentProcess->GetSpeakingTopic();
                    }

                    if (apAction->GetActionType() == BGSSceneAction::SCENE_ACTION_DIALOGUE)
                        pActionTopic = static_cast<BGSSceneActionDialogue*>(apAction)->pTopic;
                    else if (apAction->GetActionType() == BGSSceneAction::SCENE_ACTION_PLAYER_DIALOGUE)
                        pActionTopic = static_cast<BGSSceneActionPlayerDialogue*>(apAction)->pNPCTopic;
                    else if (apAction->GetActionType() == BGSSceneAction::SCENE_ACTION_NPC_RESPONSE_DIALOGUE)
                        pActionTopic = static_cast<BGSSceneActionNPCResponseDialogue*>(apAction)->pNPCTopic;
                    else
                        apAction->EndAction(pScene);

                    if (pSpeakingTopic && (pSpeakingTopic == pActionTopic
                        || (apAction->GetActionType() == BGSSceneAction::SCENE_ACTION_DIALOGUE && pActor
                            && pActor->pCurrentProcess && pActor->pCurrentProcess->GetSkippingRestofGreeting())))
                        apAction->EndAction(pScene);
                }
                bContinue = false;
            }
        }
    }
    return bContinue ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace f4m_14058fde0
