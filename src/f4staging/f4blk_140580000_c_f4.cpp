// src/f4staging/f4blk_140580000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14058ce60
namespace f4m_14058ce60 {
// src: PC_PDB_2019 0x14058ce60

class BGSScene;
class BGSSceneAction;
class BGSScenePhase;
class BGSStoryManagerBranchNode;
class BGSStoryManagerQuestNode;
class BSStorage;
class ExtraDataList;
class TESConditionItem;
class TESGlobal;
class TESObjectCELL;
class TESQuestStage;
class TESQuestTarget;
class BGSQuestObjective;
class BGSBaseAlias;
class BGSInventoryList;
class AIProcess;
struct LOADED_REF_DATA;

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BSMovementDataChangedEvent;
struct BSTransformDeltaEvent;
struct BSSubGraphActivationUpdate;
struct bhkCharacterMoveFinishEvent;
struct bhkNonSupportContactEvent;
struct bhkCharacterStateChangeEvent;
struct MovementMessageUpdateRequestImmediate;
struct ActorCPMEvent;
struct MenuOpenCloseEvent;
struct MenuModeChangeEvent;
struct UserEventEnabledEvent;
struct OtherEventEnabledEvent;
struct TESHitEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace PerkValueEvents {
    struct PerkValueChangedEvent;
    struct PerkEntryUpdatedEvent;
}

template <class T, class TAllocator = BSTArrayHeapAllocator>
class BSTArray : public TAllocator, public BSTArrayBase {};

template <class TStorage, class TParent>
struct NiTFlags {
    TStorage Flags;
};

template <unsigned int UI_BITS, unsigned int UI_TAG_BITS>
class BSUntypedPointerHandle {
public:
    unsigned int uiHandle;
};

template <class T, class THandle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    THandle kHandle;
};

struct TESCondition {
    TESConditionItem* pHead;
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class TESFullName : public BaseFormComponent {
public:
    BSFixedString cFullName;
};

class BGSStoryManagerTreeForm : public TESForm {
public:
    unsigned int uiLastVisitorID;
};

struct QUEST_DATA {
    float fQuestDelayTime;
    unsigned short usFlags;
    signed char cPriority;
    unsigned char ucQuestType;
};

struct TESQuestScriptData {
    void* pAliases;
    unsigned int uiAliasCount;
    unsigned int uiAliasCapacity;
    void* pFilterData;
    void* pRefAliasMap;
    void* pLocAliasMap;
    void* pRuntimeAliases;
    void* pQuestStages;
    void* pQuestObjectives;
    void* pQuestTargets;
    void* pQuestDialogue[4];
    void* pQuestScenes;
    void* pQuestGlobals;
    void* pQuestEvents;
    void* pQuestBranches[7];
};

struct TESQuestRuntimeData {
    unsigned int uiCurrentInstanceID;
    unsigned int uiCurrentStage;
    void* pScriptData;
    void* pFormIDs;
    void* pInstanceData[8];
    void* pAliasesA;
    unsigned int uiAliasCap;
    unsigned int uiAliasSize;
    void* pLocAliasesA;
    unsigned int uiLocAliasCap;
    unsigned int uiLocAliasSize;
    void* pRefAliasesA;
    unsigned int uiRefAliasCap;
    unsigned int uiRefAliasSize;
    void* pTextDisplayData[8];
    void* pObjectiveList[4];
    void* pStageList[4];
    void* pSceneList[4];
    void* pConditionData[4];
    void* pWaitingStages[4];
    void* pTopicData[13];
};

class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
public:
    bool IsEnabled() const { return (data.usFlags & 1) != 0; }
    bool IsStopping() const { return ((data.usFlags >> 7) & 1) != 0; }

    TESQuestScriptData kScriptData;
    QUEST_DATA data;
    unsigned int uiEventID;
    TESQuestRuntimeData kRuntimeData;
    void* pStopWait;
};

class BSHandleRefObject : public NiRefObject {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    float fPadW;
};

struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class TRefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* apObject) : pObject(apObject) {
        if (pObject) {
            _InterlockedIncrement(reinterpret_cast<long*>(&pObject->uiRefCount));
        }
    }

    ~BSTSmartPointer() {
        T* p = pObject;
        if (p) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0) {
                delete p;
            }
        }
    }

    T* pObject;
};

void* AllocateDefaultAlignedBytes(size_t aSize);

namespace REFREventCallbacks {
class IEventCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IEventCallback();
    virtual void Call() = 0;
    virtual bool Save(BSStorage& arStorage) const;
    virtual const BSFixedString* GetName() const = 0;
    virtual bool Load(const BSStorage& arStorage);

    static void* operator new(size_t aSize) {
        return AllocateDefaultAlignedBytes(aSize);
    }

    static void operator delete(void* apMemory);
};
}

namespace {
class SceneResultsCallBack : public REFREventCallbacks::IEventCallback {
public:
    explicit SceneResultsCallBack(unsigned int auiSceneFormID)
        : iSceneFormID(auiSceneFormID) {}

    virtual ~SceneResultsCallBack();
    virtual void Call();
    virtual bool Save(BSStorage& arStorage) const;
    virtual const BSFixedString* GetName() const;
    virtual bool Load(const BSStorage& arStorage);

    unsigned int iSceneFormID;
};
}

namespace TESSceneEvent {
enum SceneEventType {
    kBegin = 0,
    kEnd = 1
};
}

namespace TESObjectREFR_Events {
void SendScene(
    unsigned int auiSceneFormID,
    TESSceneEvent::SceneEventType aeType,
    unsigned short ausStage,
    const BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount>& arCallback);
}

class TESObjectREFR
    : public TESForm
    , public BSHandleRefObject
    , public BSTEventSink<BSActiveGraphIfInactiveEvent>
    , public BSTEventSink<BSAnimationGraphEvent>
    , public BSTEventSink<BGSInventoryListEvent::Event>
    , public IAnimationGraphManagerHolder
    , public IKeywordFormBase
    , public ActorValueOwner
    , public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void RefrSlot074();
    virtual void RefrSlot075();
    virtual void RefrSlot076();
    virtual void RefrSlot077();
    virtual void RefrSlot078();
    virtual void RefrSlot079();
    virtual void RefrSlot080();
    virtual void RefrSlot081();
    virtual void RefrSlot082();
    virtual void RefrSlot083();
    virtual void RefrSlot084();
    virtual void RefrSlot085();
    virtual void RefrSlot086();
    virtual void RefrSlot087();
    virtual void RefrSlot088();
    virtual void RefrSlot089();
    virtual void RefrSlot090();
    virtual void RefrSlot091();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene* apScene);

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};

struct PlayerCharacterStateBlock {
    void* pEntries[414];
    unsigned char ucDialogueByte0;
    unsigned char ucDialogueFlags;
};

class PlayerCharacter : public TESObjectREFR {
public:
    const BGSScene* QHoloTapeScene() const;

    PlayerCharacterStateBlock kPlayerState;
};

struct GameMainState {
    void* pWndProcData[9];
    unsigned int uiThreadID;
    bool bFreezeTime;
    bool bFreezeNextFrame;
    bool bGameActive;
    bool bInMenuMode;
    bool bResetInterior;
    bool bResetExterior;
    bool bInDialogue;
};

extern "C" {
    extern GameMainState* DAT_1458ceb30;
    extern PlayerCharacter* DAT_145aa4388;
    bool FUN_1402c21f0(const BGSScene* apScene);
}

bool GetSceneActorsInCombat(BGSScene* apScene);
bool GetSceneActorsInObserveCombat(BGSScene* apScene);

class BGSScene : public TESForm, public IKeywordFormBase {
public:
    void GetQuestStages(unsigned short& ausBeginStage, unsigned short& ausEndStage) const;
    void StartOrEndScene();
    bool CanActorsRunScene();
    void SetSceneActive(bool abActive);
    void RestartAllCurrentPhaseActions();

protected:
    void AddorRemoveSceneOnActors(bool abAdd);

public:
    bool IsActive() const { return (m_uFlags.Flags & 1) != 0; }
    bool IsPaused() const { return ((m_uFlags.Flags >> 2) & 1) != 0; }
    bool IsPauseRequested() const { return ((m_uFlags.Flags >> 3) & 1) != 0; }
    bool IsWaitForPause() const { return ((m_uFlags.Flags >> 4) & 1) != 0; }
    bool IsPausedByDialogue() const { return ((m_uFlags.Flags >> 5) & 1) != 0; }
    bool IsPausedByCombat() const { return ((m_uFlags.Flags >> 6) & 1) != 0; }
    bool IsPausedByFreeze() const { return ((m_uFlags.Flags >> 7) & 1) != 0; }
    bool IsPausedByObserveCombat() const { return ((m_uFlags.Flags >> 8) & 1) != 0; }
    bool IsEndRequested() const { return ((m_uFlags.Flags >> 20) & 1) != 0; }
    bool IsReevalActors() const { return ((m_uFlags.Flags >> 22) & 1) != 0; }
    bool HasNoPauseOnStart() const { return ((uiFlags >> 5) & 1) != 0; }
    bool HasPlayerDialogueFlag() const { return ((uiFlags >> 12) & 1) != 0; }

    NiTFlags<unsigned int, BGSScene> m_uFlags;
    BSTArray<BGSScenePhase*, BSTArrayHeapAllocator> PhasesA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorsA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorFlagsA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*, BSTArrayHeapAllocator> ActionsA;
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
    unsigned int uiFlags;
    TESCondition RepeatConditions;
    unsigned int iSpeakerID;
    unsigned int iCurrentActivePhase;
    unsigned int iStartPhase;
    float fRandomSceneTimer;
    float fMaxREFDistanceCenter;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTargetRef;
    bool bShouldNotRotateToTrack;
};

// src: PC_PDB_2019 0x14058ce60
void BGSScene::StartOrEndScene() {
    if (!IsActive()) {
        return;
    }

    if (IsEndRequested() || (IsWaitForPause() && IsPauseRequested())) {
        SetSceneActive(false);
        return;
    }

    if (pParentQuest) {
        if (!pParentQuest->IsEnabled() || pParentQuest->IsStopping() || pParentQuest->pStopWait) {
            SetSceneActive(false);
            return;
        }
    }

    if (iCurrentActivePhase == 0xFFFFFFFF && !IsPaused()) {
        if (!CanActorsRunScene()) {
            return;
        }
        AddorRemoveSceneOnActors(true);
        if (IsPaused() || !IsActive()) {
            iCurrentActivePhase = 0xFFFFFFFF;
            return;
        }

        BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> spcallback(
            new SceneResultsCallBack(iFormID));
        unsigned short usbeginStage;
        unsigned short usendStage;
        GetQuestStages(usbeginStage, usendStage);
        TESObjectREFR_Events::SendScene(iFormID, TESSceneEvent::kBegin, usbeginStage, spcallback);

        if (iStartPhase != 0xFFFFFFFF) {
            iCurrentActivePhase = iStartPhase;
            iStartPhase = 0xFFFFFFFF;
        } else {
            iCurrentActivePhase = 0;
        }

        bool bNoPause = pTemplateScene ? FUN_1402c21f0(pTemplateScene) : HasNoPauseOnStart();
        if (!bNoPause) {
            m_uFlags.Flags |= 4;
        } else {
            DAT_1458ceb30->bInDialogue = false;
        }

        if (HasPlayerDialogueFlag()) {
            DAT_145aa4388->kPlayerState.ucDialogueFlags |= 0x80;
        }
        return;
    }

    if (IsPauseRequested()) {
        if (!IsPausedByDialogue() && !IsPausedByCombat() && !IsPausedByFreeze() && !IsPausedByObserveCombat()) {
            m_uFlags.Flags &= ~4u;
        }
        m_uFlags.Flags &= ~8u;
        return;
    }

    if (!IsPaused()) {
        return;
    }

    if (IsPausedByFreeze() && !DAT_1458ceb30->bFreezeTime) {
        if (IsPausedByCombat() || IsPausedByObserveCombat() || IsPausedByDialogue()) {
            return;
        }
        if (CanActorsRunScene()) {
            m_uFlags.Flags &= ~0x84u;
            AddorRemoveSceneOnActors(true);
            RestartAllCurrentPhaseActions();
        }
        return;
    }

    if (IsPausedByCombat() && !GetSceneActorsInCombat(this)) {
        m_uFlags.Flags &= ~0x44u;
        RestartAllCurrentPhaseActions();
        return;
    }

    if (IsPausedByObserveCombat() && !GetSceneActorsInObserveCombat(this)) {
        m_uFlags.Flags &= ~0x104u;
        RestartAllCurrentPhaseActions();
        return;
    }

    if (this == DAT_145aa4388->QHoloTapeScene()) {
        return;
    }

    if (DAT_145aa4388->GetCurrentScene() && DAT_145aa4388->GetCurrentScene() != this) {
        return;
    }

    if (IsReevalActors() && CanActorsRunScene()) {
        m_uFlags.Flags &= ~4u;
        AddorRemoveSceneOnActors(true);
    }
}
}   // namespace f4m_14058ce60
