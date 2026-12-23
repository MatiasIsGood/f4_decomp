// src/f4staging/f4blk_140ef0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>

// @f4 0x140efe5b0
namespace f4m_140efe5b0 {
class Actor;
class NiAVObject;
class TESObjectREFR;

// src: RTTI
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis(); // src: modding community

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    void DecRefCount()
    {
        const long refCountMask = 0x3ff; // src: reference count bits in the handle object
        if ((_InterlockedDecrement(&refCount) & refCountMask) == 0)
            DeleteThis();
    }

private:
    volatile long refCount; // src: modding community
};

// src: reasoned names for virtual methods preceding the scene object query
template <size_t Count, class Base>
class ReferenceVirtualSlots : public ReferenceVirtualSlots<Count - 1, Base> {
    virtual void UnmappedMethod(ReferenceVirtualSlots<Count, Base>*);
};

template <class Base>
class ReferenceVirtualSlots<0, Base> : public Base {};

class BaseFormVirtuals {
protected:
    virtual ~BaseFormVirtuals();
};

// src: RTTI
class TESForm : public ReferenceVirtualSlots<73, BaseFormVirtuals> {
    void* sourceFiles; // src: modding community
    uint32_t formFlags; // src: modding community
    uint32_t formID; // src: modding community
    uint16_t inGameFlags; // src: modding community
    uint8_t formType; // src: modding community
};

// src: RTTI
class TESObjectREFR : public ReferenceVirtualSlots<66, TESForm>, public BSHandleRefObject {
public:
    virtual NiAVObject* Get3D() const; // src: modding community

private:
    std::aligned_storage<0xe0, 8>::type referenceData; // src: reference state following the handle base
};

// src: RTTI
class Actor : public TESObjectREFR {
    std::aligned_storage<0x380, 8>::type actorData; // src: Actor extent in PlayerCharacter base layout
};

// src: PC_PDB_2019 0x140efe5b0
template <class T>
class NiPointer {
    friend class PlayerCharacter;

public:
    NiPointer() : m_pObject(nullptr) {}

    NiPointer& operator=(const NiPointer& other)
    {
        T* previous = m_pObject;
        if (previous != other.m_pObject) {
            if (other.m_pObject)
                other.m_pObject->IncRefCount();
            m_pObject = other.m_pObject;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(T* object)
    {
        T* previous = m_pObject;
        if (previous != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PC_PDB_2019 0x140023870
template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle {
    Handle handle;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};

// src: PC_PDB_2019 0x140efe5b0
class PlayerAutoAimActorEvent {
public:
    BSPointerHandle<Actor> actor; // src: actor handle stored in the event payload
};

template <class Event>
class BSTValueEventSource {
public:
    virtual ~BSTValueEventSource();

    Event value; // src: current event payload

private:
    BSSpinLock valueLock; // src: modding community
};

// src: PC_PDB_2019 0x140efe5b0
class AlchemyItem;
class BGSActorCellEvent;
class BGSActorDeathEvent;
class BGSNote;
class BSPathingSolution;
class DialoguePackage;
class MenuModeChangeEvent;
class MenuOpenCloseEvent;
class OtherEventEnabledEvent;
class PickRefUpdateEvent;
class PositionPlayerEvent;
class TESClass;
class TESFaction;
class TESForm;
class TESHitEvent;
class TESObjectCELL;
class TESQuestStageItem;
class TESWorldSpace;
class TeleportPath;
class UserEventEnabledEvent;
namespace PerkValueEvents {
struct PerkEntryUpdatedEvent;
}

// src: RTTI
template <class Event>
class BSTEventSink {
protected:
    virtual ~BSTEventSink();
};

// src: RTTI
template <class Event>
class BSTEventSource {
    std::aligned_storage<88, 8>::type eventSourceData;
};

// src: RTTI
class IMovementPlayerControlsFilter {
protected:
    virtual ~IMovementPlayerControlsFilter();
};

// src: PC_PDB_2019 0x140efe5b0
struct __declspec(align(16)) NiPoint3A {
    float x;
    float y;
    float z;
};
struct HeapArrayLayout : BSTArrayHeapAllocator, BSTArrayBase {};
typedef std::aligned_storage<48, 8>::type HashMapLayout;
typedef std::aligned_storage<24, 8>::type PlayerCommandEventSourceLayout;
typedef std::aligned_storage<96, 8>::type PlayerTargetLocationLayout;
typedef std::aligned_storage<8, 4>::type BSSoundHandle;

// src: PC_PDB_2019 0x140efe5b0
class PlayerCharacter
    : public Actor
    , public BSTEventSink<MenuOpenCloseEvent>
    , public BSTEventSink<MenuModeChangeEvent>
    , public BSTEventSink<UserEventEnabledEvent>
    , public BSTEventSink<OtherEventEnabledEvent>
    , public BSTEventSink<TESHitEvent>
    , public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>
    , public IMovementPlayerControlsFilter
    , public BSTEventSource<BGSActorCellEvent>
    , public BSTEventSource<BGSActorDeathEvent>
    , public BSTEventSource<PositionPlayerEvent>
    , public BSTEventSource<PickRefUpdateEvent>
{
public:
    void GetAutoAimActor(NiPointer<Actor>& arAutoAimActor) const;

private:
    BSSpinLock ActorToDisplayOnHUDLock;
    BSSpinLock QuestTargetLock;
    HashMapLayout CrimeGoldMap;
    HashMapLayout StolenItemValueMap;
    std::aligned_storage<44, 4>::type CoverData;
    BSPointerHandle<TESObjectREFR> hCommandWaitMarker;
    HashMapLayout FactionOwnerFriendsMap;
    NiPoint3A LastKnownGoodPosition;
    NiPoint3A LastKnownGoodNavmeshPosition;
    NiPoint3 BulletAutoAim;
    NiPoint3 CachedVelocity;
    HeapArrayLayout CurrentMapMarkers;
    HeapArrayLayout VelocityArray;
    HeapArrayLayout RunesCast;
    HeapArrayLayout pAnimationImageSpaceModifierA;
    HeapArrayLayout pAnimationImageSpaceInstanceA;
    HeapArrayLayout PlayerLights;
    BSSimpleList<TESQuestStageItem *> listQuestLog;
    HeapArrayLayout listObjectives;
    HashMapLayout QuestTargets;
    HashMapLayout CurrentSayOnceInfosMap;
    HashMapLayout CurrentSpeechRepeatMap;
    BSSimpleList<BSPointerHandle<TESObjectREFR>> DroppedRefList;
    std::aligned_storage<32, 8>::type RandomDoorSpaceMap;
    TESWorldSpace* pCachedWorldspace;
    NiPoint3 ExteriorPosition;
    std::aligned_storage<32, 8>::type PipboyAnimSubGraph;
    PlayerTargetLocationLayout kQueuedTargetLoc;
    PlayerTargetLocationLayout QueuedFlightLoc;
    NiPoint3A FlightGridCenter;
    BSPathingSolution* pFlightMountPathingSolution;
    const TESObjectCELL* pFlightMountPreloadCell;
    BSSoundHandle MagicFailureSound;
    HeapArrayLayout RumorTopicInfoList;
    unsigned int TestChallangeInfoID;
    DialoguePackage* pClosestConversation;
    DialoguePackage* pAIConversationRunning;
    int iNumberofStealWarnings;
    float fStealWarningTimer;
    int iNumberofPickpocketWarnings;
    float fPickPocketWarningTimer;
    uint32_t WarnToLeaveTimeStamp;
    uint32_t UsingTeleportDoorTimeStamp;
    std::aligned_storage<8, 8>::type spIronsightsDOFInstance;
    TESFaction* pCurrentPrisonFaction;
    unsigned int iJailSentence;
    std::aligned_storage<8, 8>::type spAutoAimDebugSphere;
    BGSNote* pCurrHolotape;
    BSSoundHandle soundHand;
    int iVampireFeedDetection;
    unsigned int uiMapMarkerIterator;
    BSPointerHandle<TESObjectREFR> hForceActivateRef;
    BSPointerHandle<TESObjectREFR> hLoopingActivateRef;
    unsigned int uiDialogueCameraLastSceneID;
    std::aligned_storage<180, 4>::type PlayerActionObjectsA;
    unsigned int eMostRecentAction;
    BSPointerHandle<Actor> hActorDoingPlayerCommand;
    PlayerCommandEventSourceLayout PlayerCurrentCommandType;
    HeapArrayLayout GrabSpringA;
    NiPoint3 GrabUserRotation;
    BSPointerHandle<TESObjectREFR> hGrabbedObject;
    float fGrabObjectWeight;
    float fGrabDistance;
    unsigned int uiSecondsToSleepPerUpdate;
    unsigned int uiSleepSeconds;
    std::aligned_storage<8, 8>::type sp1stPersonBipedAnim;
    std::aligned_storage<8, 8>::type sp1stPerson3D;
    NiAVObject* p1stPersonTorso;
    NiAVObject* p1stPersonEye;
    float fEyeHeight;
    float fGreetTimer;
    float fEncumberedTimer;
    float fPowerAttackTimer;
    float fAutoReloadTimer;
    float fPivotToFaceCamera;
    int ihourstosleep;
    int iAmountStolenSold;
    unsigned int uiValueStolen;
    BSPointerHandle<Actor> hLastRiddenMount;
    BSPointerHandle<Actor> hLightTarget;
    float fSortActorDistanceTimer;
    float fSitHeadingDelta;
    BSPointerHandle<TESObjectREFR> hPlayerMapMarker;
    TeleportPath* pPlayerMarkerPath;
    unsigned int uiSkillTrainingsThisLevel;
    TESClass* pDefaultClass;
    unsigned int pCrimeCounts[7];
    AlchemyItem* pPendingPoison;
    unsigned __int64 iLastPlayingTimeUpdate;
    unsigned __int64 iTotalPlayingTime;
    unsigned int iCharacterSeed;
    TESForm* pLastKnownGoodLocation;
    std::aligned_storage<8, 8>::type sp1stPersonLight;
    std::aligned_storage<8, 8>::type sp3rdPersonLight;
    std::aligned_storage<8, 8>::type spPipboyLight;
    std::aligned_storage<8, 8>::type spNiPipboyLight;
    float fDropAngleMod;
    float fLastDropAngleMod;
    BSTValueEventSource<PlayerAutoAimActorEvent> hAutoAimActor;
};

// src: PC_PDB_2019 0x140efe5b0
void PlayerCharacter::GetAutoAimActor(NiPointer<Actor>& arAutoAimActor) const
{
    static_assert(sizeof(Actor) == 1168, "Actor layout");
    static_assert(offsetof(PlayerCharacter, hAutoAimActor) == 3152, "Player auto-aim event layout");

    NiPointer<Actor> spautoAim;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
        hAutoAimActor.value.actor, spautoAim);
    Actor* autoAimActor = spautoAim;
    if (autoAimActor && autoAimActor->Get3D()) {
        Actor* previous = arAutoAimActor.m_pObject;
        if (previous != autoAimActor) {
            autoAimActor->IncRefCount();
            autoAimActor = spautoAim.m_pObject;
            arAutoAimActor.m_pObject = autoAimActor;
            if (previous) {
                previous->DecRefCount();
                autoAimActor = spautoAim.m_pObject;
            }
        }
    } else {
        Actor* previous = arAutoAimActor.m_pObject;
        if (previous) {
            arAutoAimActor.m_pObject = nullptr;
            previous->DecRefCount();
            autoAimActor = spautoAim.m_pObject;
        }
    }
    if (autoAimActor)
        autoAimActor->DecRefCount();
}
}   // namespace f4m_140efe5b0
