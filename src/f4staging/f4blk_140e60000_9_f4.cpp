// src/f4staging/f4blk_140e60000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <intrin.h>
#include <new>
#include <float.h>

// @f4 0x140e690c0
namespace f4m_140e690c0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *apInstanceBuffer, unsigned *apuiInitFence);
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize, unsigned auiAlignment, bool abAlignmentRequired);
extern float FUN_1406606a0(float afMin, float afMax);
extern void FUN_141b10d00(BSTArrayBase *self);
extern void FUN_141b10fd0(BSTArrayHeapAllocator *self);

__forceinline void *GameAllocate(unsigned __int64 aSize) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, aSize, 0, false);
}

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
extern const NiPoint3 DAT_145c08da0;

extern long DAT_145c08e70;
class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned m_uiRefCount;
    void IncRefCount() { _InterlockedIncrement((long *)&m_uiRefCount); }
    void DecRefCount() {
        unsigned uiNewRefCount = _InterlockedDecrement((long *)&m_uiRefCount);
        if (uiNewRefCount == 0)
            DeleteThis();
    }
    void *operator new(size_t aSize) { return GameAllocate(aSize); }
    void operator delete(void *);
};

template <class T> class NiPointer {
public:
    T *m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer &operator=(T *apObject) {
        if (m_pObject != apObject) {
            T *pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
};

template <int Bits, int Age> class BSUntypedPointerHandle {
public:
    unsigned uiHandle;
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle &h) : uiHandle(h.uiHandle) {}
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
public:
    Handle hHandle;
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle &h) : hHandle(h.hHandle) {}
    BSPointerHandle &operator=(const BSPointerHandle &h) {
        hHandle.uiHandle = h.hHandle.uiHandle;
        return *this;
    }
};
class TESObjectREFR;
class Actor;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
typedef BSPointerHandle<Actor> ActorHandle;
extern const ObjectRefHandle DAT_1438cce04;

template <class T> class BSTArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    BSTArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
};
template <class T, int N> class BSTSmallArray {
public:
    unsigned uiCapacityAndLocal;
    union {
        T *pHeap;
        char local[sizeof(T) * N < 8 ? 8 : sizeof(T) * N];
    };
    BSTArrayBase base;
    BSTSmallArray() : uiCapacityAndLocal(0x80000000) { FUN_141b10d00(&base); }
};

struct BSTScatterTableSentinel;
extern const BSTScatterTableSentinel DAT_1436d2f10;
template <class K, class V> struct BSTHashMap {
    unsigned __int64 pad00;
    unsigned pad08;
    unsigned uiSize, uiFree, uiLastFree;
    const void *pTerminator;
    unsigned __int64 allocatorPad;
    void *pTable;
    BSTHashMap() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(&DAT_1436d2f10), pTable(0) {}
};

struct BSFixedString;
extern void FUN_141b41ca0(BSFixedString *self);
struct BSFixedString {
    const void *pData;
    BSFixedString() { FUN_141b41ca0(this); }
};
struct BSFixedStringCS;
extern void FUN_141b426a0(BSFixedStringCS *self);
struct BSFixedStringCS {
    const void *pData;
    BSFixedStringCS() { FUN_141b426a0(this); }
};
struct BSPathingLocation;
extern void FUN_142488da0(BSPathingLocation *self);
struct BSPathingLocation {
    char data[0x30];
    BSPathingLocation() { FUN_142488da0(this); }
};
struct ActorMovementData;
extern void FUN_140de1b00(ActorMovementData *self);
struct ActorMovementData {
    char data[0x50];
    ActorMovementData() { FUN_140de1b00(this); }
};
struct BSReadWriteLock {
    unsigned uiWriterThread;
    volatile unsigned uiLock;
    BSReadWriteLock();
};
struct BSSpinLockMember : BSSpinLock {
    BSSpinLockMember() {
        owningThread = 0;
        lockCount = 0;
    }
};

class TESForm;
extern void FUN_140153f00(TESForm *self);
class TESIdleForm {
public:
    char data[0x70];
    TESIdleForm();
    void SetTemporary() { FUN_140153f00(reinterpret_cast<TESForm *>(this)); }
    void *operator new(size_t aSize) { return GameAllocate(aSize); }
    void operator delete(void *);
};

extern const void *DAT_142d423e8[];
class StandardDetectionListener : public NiRefObject {
public:
    StandardDetectionListener() { *reinterpret_cast<const void *const **>(this) = DAT_142d423e8; }
};

namespace NonMorphFaceManagement {
struct InstanceData {
    void *pChannels;
    InstanceData() : pChannels(0) {}
};
}
struct GunStateData {
    __int64 iState;
    float fTimers[3];
    GunStateData() : iState(-1) {
        fTimers[0] = -FLT_MAX;
        fTimers[1] = -FLT_MAX;
        fTimers[2] = -FLT_MAX;
    }
};
struct IDLE_REPLAY_DELAY {
    void *pIdle;
    float fTime;
};
struct BGSAnimationSequencer {
    unsigned uiCurrent;
    BSTHashMap<BSFixedString, void *> sequenceMap;
    BGSAnimationSequencer() : uiCurrent(0) {}
};
namespace MovementLargeDelta {
struct IdleSelectionData {
    unsigned __int64 a, b;
    IdleSelectionData() : a(0), b(0) {}
};
}
struct ReanimateData {
    ObjectRefHandle hCaster;
    void *pEffect;
    ReanimateData() : hCaster(DAT_1438cce04), pEffect(0) {}
};
namespace Movement {
struct MaxSpeeds {
    float speeds[28];
    MaxSpeeds() {
        for (int i = 0; i < 28; ++i)
            speeds[i] = 0.0f;
    }
};
struct TypeData {
    BSFixedString typeName;
    MaxSpeeds defaultData;
    float fFloatHeight;
    float fFlightAngleGain;
    TypeData() : fFloatHeight(0.0f), fFlightAngleGain(0.1f) {}
};
}
template <class T> struct RHandleType {
    T *pEntry;
    RHandleType() : pEntry(0) {}
};
template <class T> struct BSTSmartPointer {
    T *_ptr;
    BSTSmartPointer() : _ptr(0) {}
};
struct AITimeStamp {
    float fTime;
    AITimeStamp() {}
    AITimeStamp(float afTime) : fTime(afTime) {}
};
struct AITimer {
    float fStartTime;
    float fTargetTime;
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
    void Start(float afNow, float afDuration) {
        fStartTime = afNow;
        fTargetTime = afDuration;
    }
};
struct BSSoundHandle {
    unsigned uiSoundID;
    bool bAssumeSuccess;
    unsigned char ucState;
    BSSoundHandle() : uiSoundID(0xffffffff), bAssumeSuccess(false), ucState(0) {}
};

extern SettingT<GameSettingCollection> DAT_14371b250;
extern SettingT<GameSettingCollection> DAT_14371acc8;
extern SettingT<GameSettingCollection> DAT_14371a950;
extern SettingT<GameSettingCollection> DAT_14371a968;
extern SettingT<GameSettingCollection> DAT_14371c528;
extern SettingT<GameSettingCollection> DAT_14371b058;
extern SettingT<INISettingCollection> DAT_143794d78;
extern const unsigned DAT_142d1076c;
extern unsigned DAT_145ac7440;
extern float DAT_145ac7a08;

class TESShout;
class IAIWorldLocation;
class BSNavmesh;
class BGSAttackData;
class BGSSoundOutput;
class NiNode;
class TESTopicInfo;
class TESPackage;
class DialogueItem;
class ActorValueInfo;
class NiBillboardNode;
class DetectionEvent;
class PathingRequest;
class Crime;
class ActorKnowledge;
struct QueuedDialogueType;
struct AvoidAreaStruct;

struct HighProcessData {
    NonMorphFaceManagement::InstanceData NonMorphChannelsInstance;
    GunStateData GunState;
    BSTSmallArray<IDLE_REPLAY_DELAY, 1> replayDelayA;
    int eVoiceState;
    TESShout *pCurrentShout;
    int eCurrentShoutVariation;
    float fVoiceTimeElapsed;
    float fVoiceRecoveryTime;
    float fHealthRegenDelay;
    float fConditionRegenDelay;
    float fStaminaRegenDelay;
    float fAPRegenDelay;
    float fRadsRegenDelay;
    const IAIWorldLocation *pSandBoxLocation;
    BSTArray<ActorHandle> LastSpokenToArray;
    BGSAnimationSequencer AnimSequencer;
    NiPoint3 PathingCurrentMovementSpeed;
    NiPoint3 PathingCurrentRotationSpeed;
    NiPoint3 PathingDesiredPosition;
    NiPoint3 PathingDesiredOrientation;
    NiPoint3 PathingDesiredMovementSpeed;
    NiPoint3 PathingDesiredRotationSpeed;
    MovementLargeDelta::IdleSelectionData PathingIdleSelectionEnums;
    ActorMovementData MovementOutput;
    float fMotionFeedbackTimer;
    float fLastBumpDirection;
    ObjectRefHandle hLastExtDoorActivated;
    float fActivationHeight;
    ReanimateData MyReanimateData;
    unsigned uiCRCA[3];
    Movement::TypeData CurrentMovementType;
    int eFadeState;
    float fFadeAlpha;
    TESObjectREFR *pTeleportFadeRef;
    float fElevatorFadeTimer;
    ObjectRefHandle HeadTrackingTargets[6];
    bool HeadTrackingTargetFlags[6];
    float fHeadTrackTargetTimer;
    NiPoint3 HeadTrackTargetOffset;
    float fHeadTrackHoldOffsetHoldTimer;
    float fHeadTrackTargetOffsetTimer;
    unsigned uiEyeTrackHandle;
    ObjectRefHandle hLastTarget;
    ObjectRefHandle hPathLookAtTarget;
    BSPathingLocation CachedPathingLocation;
    BSNavmesh *pCachedPathingLocationNavmesh;
    BSSpinLockMember CachedPathingLocationLock;
    float fPrevTailPitchChange;
    float fCachedActorHeight;
    AITimeStamp fBumpTimer;
    AITimeStamp fBumpReactionTimer;
    int eBumped;
    float fTakeBackTimer;
    AvoidAreaStruct *pAvoidAreas;
    float fAvoidWaitTimer;
    int ePlayerActionReactionType;
    BSFixedStringCS strVoiceSubtitle;
    BSTArray<void *> KnowledgeArray;
    BSReadWriteLock KnowledgeLock;
    BSTArray<QueuedDialogueType *> QueueofGreetingsArray;
    NiPointer<BGSAttackData> spAttackData;
    NiPoint3 LocationOffsetByWaterPoint;
    BGSSoundOutput *pOutputModel;
    unsigned uiActivateTopicID;
    float fDistanceSqFromPlayer;
    NiPoint3 DeathForceDirection;
    float fDeathForce;
    float fStaggerDirection;
    float fStaggerMagnitude;
    float fLastAngleToCamera;
    float fTalkTimer;
    float fDetectListTimer;
    float fIdleChatterTimer;
    float fClearTalkToListTimer;
    float fMaxAlpha;
    float fPackageEvalTimer;
    float fUseItemTimer;
    float fProcedureEvalTimer;
    float fCheckToTalkTimer;
    unsigned uiRandomEventID;
    NiNode *pNode;
    float fDelayTimer;
    float fDistanceMoved;
    float fTurnTime;
    float fEvaluateAcquireTimer;
    short iLastDetection;
    NiPoint3 LeftWeaponLastPos;
    NiPoint3 RightWeaponLastPos;
    ObjectRefHandle hGreetActor;
    float fSoundDelay;
    BSSoundHandle SoundHandle[2];
    float fGreetingTimer;
    float fExclusiveTimer;
    float fIdleTimer;
    float fDetectGreetTimer;
    float fBreathTimer;
    float fVoiceTimer;
    float fDyingTimer;
    float fAwarePlayerTimer;
    float fHelloTimer;
    TESTopicInfo *pLastGreeting;
    TESTopicInfo *pNextGreeting;
    TESIdleForm *pIdleToPlay;
    TESIdleForm *pTalkIdle;
    BSFixedString LoadingDynamicIdleFilename;
    ObjectRefHandle hIdleTarget;
    TESPackage *pCommandPackage;
    DialogueItem *pGreetTopic;
    ActorHandle hDialogTarget;
    RHandleType<NiNode> hFaceGenGeomHandle;
    float fScriptPackageEndTime;
    const ActorValueInfo *pLastCrippleValue;
    float fHealthBarAlphaValue;
    NiPointer<NiBillboardNode> spHealthBarNode;
    float fActorHealthPercentage;
    float fHealthBarEmittanceValue;
    int iNumberGuardsPursuing;
    float fReEquipArmorTimer;
    void *pLeveledSpellList;
    float fDetectionModifier;
    float fDetectionModifierTimer;
    float fLightLevel;
    float fSceneHeadTrackTimer;
    float fPCapVoiceFailsafeTimer;
    AITimeStamp fLightLevelTimeStamp;
    RHandleType<NiNode> hLipSynchAnim;
    float fLipTime;
    float fActivateDoorFailedTimer;
    unsigned iDetectionCounter;
    DetectionEvent *pActorsGeneratedDetectionEvent;
    NiPointer<StandardDetectionListener> spDetectionListener;
    AITimer UpdateDetectionTimer;
    BSTSmartPointer<PathingRequest> spRequest;
    BSTSmallArray<int, 2> QueuedActionA;
    BSTArray<void *> QueuedAdjustmentA;
    BSTArray<void *> LastQueuedAdjustmentA;
    NiPoint3 nipAnimationDelta;
    NiPoint3 AnimationAngleMod;
    float fAnimationUpdateDeltaTime;
    float fAbsorbVisualTimer;
    float fHitReactionTimer;
    float fHoldFaceTimer;
    float fTryTalkIdleTimer;
    unsigned short uiTryTalk;
    Crime *pCrimeToReactTo;
    char cLastTurnDir;
    char cLastTurn;
    unsigned char ucTracerCounter;
    int eCommandType;
    TESForm *pRetrieveTarget;
    ActorHandle hQueuedDialogueTarget;
    bool bProcessGreetSayTo;
    bool bCheckDeadTalk;
    bool bSkippedUpdate;
    bool bAutomaticFireAtLeastOne;
    bool bGreetingFlag;
    bool bPickNewIdle;
    bool bSkipVoiceEndIdleStop;
    bool bWeaponAlertDrawn;
    bool bDialoguewithPlayer;
    bool bInCommandState;
    bool bInWorkShopCommandState;
    bool bContinuingPackageforPC;
    bool bActivateAnim;
    bool bStop;
    bool bUnequippedArmorToSwim;
    bool bAllowForceReadyWeapon;
    bool bActivateReady;
    bool bDualCasting;
    bool bPlantedExplosive;
    bool bApproachingAutoTeleportDoor;
    bool bAllowDeathForce;
    bool bArrested;
    bool bForceGreeting;
    bool bQueuedActivation;
    bool bIsDoingSayTo;
    bool bHiding;
    bool bStopShoutAudioManually;
    bool bFarGeometry;
    bool bProcedureDoesEquip;
    bool bForceRotate;
    bool bSpeakingDeathLine;
    bool bFistsDrawn;
    bool bFreezeGraphLocomotionChannels;
    bool bFreezeGraphLocomotionEvents;
    bool bLastGraphAllowRotation;
    bool bLastGraphDriven;
    bool bActivateDoor;
    bool bStartedDialogue;
    bool bStartingAggroRadius;
    bool bPlayerActivated;
    bool bItemEquipQueued;
    bool bDoingCommand;
    bool bpCapLineFired;
    bool bUpdateMovmentTypeCacheQueued;
    bool bHasGreetingIdleChatterTicket;
    bool bProcessingForceEquip;
    bool bpCapLinePlaying;
    bool bFaceGenLoadPending;
    bool bDonotInterruptAnimation;
    bool bDialogueInterruptQueued;
    bool bpCapLineFailed;
    bool bPathingRequestQuickTurn;

    HighProcessData();
};

// src: PC_PDB_2019 0x140e690c0
HighProcessData::HighProcessData()
    : eVoiceState(0), pCurrentShout(0), eCurrentShoutVariation(-1), fVoiceTimeElapsed(0.0f), fVoiceRecoveryTime(0.0f),
      fHealthRegenDelay(0.0f), fConditionRegenDelay(0.0f), fStaminaRegenDelay(0.0f), fAPRegenDelay(0.0f), fRadsRegenDelay(0.0f),
      pSandBoxLocation(0), PathingCurrentMovementSpeed(DAT_145c08da0), PathingCurrentRotationSpeed(DAT_145c08da0),
      PathingDesiredPosition(DAT_145c08da0), PathingDesiredOrientation(DAT_145c08da0), PathingDesiredMovementSpeed(DAT_145c08da0),
      PathingDesiredRotationSpeed(DAT_145c08da0), fMotionFeedbackTimer(0.0f), fLastBumpDirection(0.0f),
      hLastExtDoorActivated(DAT_1438cce04), fActivationHeight(0.0f), eFadeState(1), fFadeAlpha(0.0f), pTeleportFadeRef(0),
      fElevatorFadeTimer(0.0f), fHeadTrackTargetTimer(-1.0f), HeadTrackTargetOffset(DAT_145c08da0),
      fHeadTrackHoldOffsetHoldTimer(DAT_14371b250.uValue.f), fHeadTrackTargetOffsetTimer(0.0f), uiEyeTrackHandle(DAT_142d1076c),
      hLastTarget(DAT_1438cce04), hPathLookAtTarget(DAT_1438cce04), pCachedPathingLocationNavmesh(0),
      CachedPathingLocationLock(), fPrevTailPitchChange(FLT_MAX), fCachedActorHeight(0.0f), fBumpTimer(0.0f),
      fBumpReactionTimer(-FLT_MAX), eBumped(-1), fTakeBackTimer(-1.0f), pAvoidAreas(0), fAvoidWaitTimer(0.0f),
      ePlayerActionReactionType(0), 
      KnowledgeLock(),
      LocationOffsetByWaterPoint(DAT_145c08da0), pOutputModel(0),
      uiActivateTopicID(0), fDistanceSqFromPlayer(-1.0f), DeathForceDirection(DAT_145c08da0), fDeathForce(DAT_143794d78.uValue.f),
      fStaggerDirection(0.0f), fStaggerMagnitude(0.0f), fLastAngleToCamera(0.0f), fTalkTimer(0.0f), fDetectListTimer(0.0f),
      fIdleChatterTimer(FLT_MAX), fClearTalkToListTimer(DAT_14371b058.uValue.f), fMaxAlpha(1.0f), fPackageEvalTimer(0.0f),
      fUseItemTimer(0.0f), fProcedureEvalTimer(0.0f), uiRandomEventID(0xffffffff), pNode(0), fDelayTimer(0.0f), fDistanceMoved(0.0f),
      fTurnTime(0.0f), fEvaluateAcquireTimer(0.0f), iLastDetection(-1), LeftWeaponLastPos(DAT_145c08da0),
      RightWeaponLastPos(DAT_145c08da0), hGreetActor(DAT_1438cce04), fSoundDelay(0.0f), fGreetingTimer(0.0f), fExclusiveTimer(0.0f),
      fIdleTimer(DAT_14371acc8.uValue.f), fDetectGreetTimer(0.0f), fBreathTimer(20.0f), fVoiceTimer(0.0f), fDyingTimer(0.0f),
      fAwarePlayerTimer(0.0f), pLastGreeting(0), pNextGreeting(0), pIdleToPlay(0), hIdleTarget(DAT_1438cce04), pCommandPackage(0),
      pGreetTopic(0), hDialogTarget(reinterpret_cast<const ActorHandle &>(DAT_1438cce04)), 
      fScriptPackageEndTime(0.0f), pLastCrippleValue(0), fHealthBarAlphaValue(0.0f), fActorHealthPercentage(1.0f),
      fHealthBarEmittanceValue(0.0f), iNumberGuardsPursuing(0), fReEquipArmorTimer(0.0f), pLeveledSpellList(0),
      fDetectionModifier(0.0f), fDetectionModifierTimer(0.0f), fLightLevel(0.0f), fSceneHeadTrackTimer(DAT_14371c528.uValue.f),
      fPCapVoiceFailsafeTimer(0.0f), fLightLevelTimeStamp(0.0f), fLipTime(0.0f), fActivateDoorFailedTimer(0.0f),
      iDetectionCounter(DAT_145ac7440), pActorsGeneratedDetectionEvent(0), nipAnimationDelta(DAT_145c08da0),
      AnimationAngleMod(DAT_145c08da0), fAnimationUpdateDeltaTime(0.0f), fAbsorbVisualTimer(0.0f), fHitReactionTimer(-1.0f),
      fHoldFaceTimer(0.0f), fTryTalkIdleTimer(-1.0f), uiTryTalk(0), pCrimeToReactTo(0), cLastTurnDir(0), cLastTurn(0),
      ucTracerCounter(0), eCommandType(0), pRetrieveTarget(0), hQueuedDialogueTarget(reinterpret_cast<const ActorHandle &>(DAT_1438cce04)),
      bProcessGreetSayTo(false), bCheckDeadTalk(false), bSkippedUpdate(false), bAutomaticFireAtLeastOne(false), bGreetingFlag(false),
      bPickNewIdle(true), bSkipVoiceEndIdleStop(false), bWeaponAlertDrawn(false), bDialoguewithPlayer(false), bInCommandState(false),
      bInWorkShopCommandState(false), bContinuingPackageforPC(false), bActivateAnim(false), bStop(false),
      bUnequippedArmorToSwim(false), bAllowForceReadyWeapon(true), bActivateReady(false), bDualCasting(false),
      bPlantedExplosive(false), bApproachingAutoTeleportDoor(false), bAllowDeathForce(true), bArrested(false), bForceGreeting(false),
      bQueuedActivation(false), bIsDoingSayTo(false), bHiding(false), bStopShoutAudioManually(false), bFarGeometry(false),
      bProcedureDoesEquip(false), bForceRotate(false), bSpeakingDeathLine(false), bFistsDrawn(false),
      bFreezeGraphLocomotionChannels(false), bFreezeGraphLocomotionEvents(false), bLastGraphAllowRotation(false),
      bLastGraphDriven(false), bActivateDoor(false), bStartedDialogue(false), bStartingAggroRadius(false), bPlayerActivated(false),
      bItemEquipQueued(false), bDoingCommand(false), bpCapLineFired(true), bUpdateMovmentTypeCacheQueued(false),
      bHasGreetingIdleChatterTicket(false), bProcessingForceEquip(false), bpCapLinePlaying(false), bFaceGenLoadPending(false),
      bDonotInterruptAnimation(false), bDialogueInterruptQueued(false), bpCapLineFailed(false), bPathingRequestQuickTurn(false) {
    for (int i = 0; i < 6; ++i) {
        HeadTrackingTargets[i] = ObjectRefHandle();
        HeadTrackingTargetFlags[i] = false;
    }
    if (++DAT_145ac7440 >= 12)
        DAT_145ac7440 = 0;
    fCheckToTalkTimer = FUN_1406606a0(DAT_14371a968.uValue.f, DAT_14371a950.uValue.f);
    UpdateDetectionTimer.Start(DAT_145ac7a08, 0.0f);
    spDetectionListener = new StandardDetectionListener;
    pTalkIdle = new TESIdleForm;
    pTalkIdle->SetTemporary();
    uiCRCA[0] = 0;
    uiCRCA[1] = 0;
    uiCRCA[2] = 0;
}
}   // namespace f4m_140e690c0
