// src/f4staging/f4blk_140e30000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <float.h>

// @f4 0x140e3f8b0
namespace f4m_140e3f8b0 {
class AIProcess;
class Actor;
struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct HighProcessData;
struct ReaderFormContext { uint32_t formID; uintptr_t reserved; void* form; };
class BGSLoadFormBuffer {
public:
    virtual void Reserved();
    virtual uint8_t GetVersion();
    uintptr_t bufferState[4];
    ReaderFormContext formContext;
};
typedef BGSLoadFormBuffer SaveReader;
struct Point3 {
    Point3() {}
    float x, y, z;
    Point3(const Point3& point) : x(point.x), y(point.y), z(point.z) {}
    Point3& operator=(const Point3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
};
struct __declspec(align(16)) AlignedPoint { float x, y, z, w; };
struct MovementOutput {
    AlignedPoint movementRotation, rotationSpeed;
    float movementSpeed;
    float alignment[3];
    Point3 velocity, angularVelocity;
};
struct Timer { float start, target; };
struct GunState { uintptr_t collisionRequest; Timer updateTimer; float changedTime; };
struct RefObject {
    virtual ~RefObject();
    virtual void DeleteThis();
    long count;
    void DecRefCount() {
        if (!(_InterlockedDecrement(&count) & 0x3ff))
            DeleteThis();
    }
};
struct PointerHandle {
    uint32_t handle;
    PointerHandle() : handle(0) {}
    PointerHandle(uint32_t v) : handle(v) {}
    PointerHandle& operator=(uint32_t v) { handle = v; return *this; }
    operator uint32_t() const { return handle; }
};
struct TimeStamp {
    float value;
    TimeStamp() : value(-FLT_MAX) {}
    TimeStamp& operator=(float v) { value = v; return *this; }
};
extern uint32_t DAT_1438cce04;
extern float DAT_145c08da0, DAT_145c08da4, DAT_145c08da8;
struct DetectionEvent {
    uint32_t level;
    Point3 position;
    TimeStamp time;
    PointerHandle actor;
    DetectionEvent() {
        level = 0;
        position.x = DAT_145c08da0;
        position.y = DAT_145c08da4;
        position.z = DAT_145c08da8;
        time = -FLT_MAX;
        actor = DAT_1438cce04;
    }
};
struct ReanimateData { uint32_t actor; void* spell; };
struct FixedString { const char* data; };
struct AttackData { uintptr_t referenceState[2]; FixedString event; };
struct EquippedItem { void* object; void* instance; void* slot; uint32_t index; void* data; };
struct KnowledgeEntry { uint32_t formID; void* knowledge; };
struct AvoidArea {
    Point3 avoidanceBounds[3];
    float expiration;
    void* reference;
    AvoidArea* next;
    AvoidArea() : expiration(FLT_MAX), reference(nullptr), next(nullptr) {}
};
struct ReferenceList { void* value; ReferenceList* next; explicit ReferenceList(void* item) : value(item), next(0) {} };
template<class T> struct ProcessArray : BSTArrayHeapAllocator, BSTArrayBase {
    T* Items() const { return static_cast<T*>(data); }
    T& operator[](uint32_t i) const { return static_cast<T*>(data)[i]; }
    static uint32_t Count(const ProcessArray* array) { return array ? array->size : 0; }
};
template<size_t Size> struct ProcessComponent { unsigned char storage[Size]; };
struct MiddleLowProcessData {
    int32_t hourPackageEvaluated;
};

struct MiddleHighProcessData {
    ProcessComponent<0x58> inventoryEventSource;
    void* poseBound;
    ProcessComponent<0x30> runOncePackage;
    ProcessArray<uint32_t> deadDetectList;
    ReferenceList refListChairBed;
    Point3 rotation;
    Point3 rotationSpeed;
    Point3 actorMountPosition;
    Point3 furniturePathPoint;
    Point3 lastSeenPosition;
    uint32_t bleedoutAttacker;
    uint32_t wardState;
    void* animResponse;
    ProcessComponent<0x18> commandedActors;
    void* damageRootNode[26];
    void* weaponBone;
    void* headNode;
    void* torsoNode;
    void* faceTargetSourceNode;
    void* faceNodeSkinned;
    void* lightingProperty;
    void* listItemstoEquipUnequip;
    void* lastHitData;
    void* headDeferredHideLimb;
    ProcessComponent<0x20> activeEffects;
    void* animationGraphManager;
    void* animationVariableCache;
    ProcessComponent<0x18> subGraphIdleManagerRoots;
    ProcessComponent<0x8> equippedItemsLock;
    ProcessArray<EquippedItem> equippedItems;
    ProcessComponent<0x18> clothExtraDataCache;
    ProcessComponent<0x18> subGraphHandles;
    ProcessComponent<0x20> currentDefaultSubGraphID;
    ProcessComponent<0x20> requestedDefaultSubGraphID;
    ProcessComponent<0x20> currentWeaponSubGraphID;
    ProcessComponent<0x20> requestedWeaponSubGraphID;
    void* stanceData;
    ProcessComponent<0x18> nodeLocationArray;
    float stanceHeightArray[6][2];
    float headHeightOffset;
    uint32_t currentFurniture;
    uint32_t occupiedFurniture;
    void* currentIdle;
    uint32_t commandingActor;
    void* furnitureIdle;
    void* faceAnimationData;
    void* currentPackageSpell;
    void* lastBoundWeapon;
    void* charController;
    void* penetrationDetectUtil;
    void* bodyPartPreload;
    void* lastIdlePlayed;
    void* perkData;
    Point3 lookAtLocation;
    float pursueTimer;
    float furnitureAngle;
    float furnitureEntryFootstepDeltaTarget;
    float packageIdleTimer;
    float equippedWeight;
    float desiredSpeed;
    float animationSpeed;
    float bleedoutTimer;
    float bleedoutRate;
    float bleedoutMaxHealth;
    float maxWardPower;
    float animGraphEventTimeout;
    float torchEvalTimer;
    float alphaMult;
    float scriptRefractPower;
    float sleepingTimer;
    float deferredKillTimer;
    float killMoveTimer;
    float staggerTimer;
    float mountDismountSafetyTimer;
    float rangeWaypointIdleTimer;
    int32_t packageIdleNumber;
    int32_t reservationSlot;
    ProcessComponent<0x8> currentFurnitureSubgraphID;
    uint32_t currentFurnitureMarkerID;
    uint32_t occupiedFurnitureMarkerID;
    uint64_t nextExtraArrow3DUpdate;
    uint32_t deferredKill;
    uint32_t flareFlags;
    uint32_t useItem;
    int16_t animActionSuccess;
    uint16_t update3DModel;
    int8_t weaponCullCounter;
    int8_t archetypeChangeType;
    bool animWeaponCull;
    bool aimingTarget;
    bool doneClothesChange;
    bool pickPackIdle;
    bool doneOnce;
    bool refreshFlareFlags;
    bool pickPocketed;
    bool summonedCreature;
    bool forceNextUpdate;
    bool playedBeginIdles;
    bool playedEndIdles;
    bool quickPlacement;
    bool beenAttacked;
    bool alwaysHit;
    bool doNoDamage;
    bool soulTrapped;
    bool lookAt;
    bool eating;
    bool calcLight;
    bool preventCombat;
    bool dyingFromBleedout;
    bool fleeing;
    bool instantGetOut;
    bool hostileGuard;
    bool stopIdleFailed;
    bool killQueued;
    bool ragdollInstant;
    bool scriptDeferredKill;
    bool furnitureEntryLeftFootFirst;
    bool furnitureAnimationPlayed;
    bool queuedInstantInteractionAnimation;
    bool queuedModifyInitialAnimationPose;
    bool avoidPlayer;
    bool usingPathingFaceTargetWhileTrackingOutOfRange;
};

struct HighProcessData {
    void* nonMorphChannelsInstance;
    GunState gunState;
    ProcessComponent<0x20> replayDelay;
    uint32_t voiceState;
    void* currentShout;
    uint32_t currentShoutVariation;
    float voiceTimeElapsed;
    float voiceRecoveryTime;
    float healthRegenDelay;
    float conditionRegenDelay;
    float staminaRegenDelay;
    float apRegenDelay;
    float radsRegenDelay;
    void* sandBoxLocation;
    ProcessComponent<0x18> lastSpokenToArray;
    ProcessComponent<0x38> animSequencer;
    Point3 pathingCurrentMovementSpeed;
    Point3 pathingCurrentRotationSpeed;
    Point3 pathingDesiredPosition;
    Point3 pathingDesiredOrientation;
    Point3 pathingDesiredMovementSpeed;
    Point3 pathingDesiredRotationSpeed;
    ProcessComponent<0x10> pathingIdleSelectionEnums;
    MovementOutput movementOutput;
    float motionFeedbackTimer;
    float lastBumpDirection;
    uint32_t lastExtDoorActivated;
    float activationHeight;
    ReanimateData myReanimateData;
    uint32_t CRCA[3];
    uint8_t currentMovementTypeAlignment[4];
    ProcessComponent<0x80> currentMovementType;
    uint32_t fadeState;
    float fadeAlpha;
    void* teleportFadeRef;
    float elevatorFadeTimer;
    uint32_t headTrackingTargets[6];
    bool headTrackingTargetFlags[6];
    float headTrackTargetTimer;
    Point3 headTrackTargetOffset;
    float headTrackHoldOffsetHoldTimer;
    float headTrackTargetOffsetTimer;
    uint32_t eyeTrackHandle;
    uint32_t lastTarget;
    uint32_t pathLookAtTarget;
    ProcessComponent<0x30> cachedPathingLocation;
    void* cachedPathingLocationNavmesh;
    ProcessComponent<0x8> cachedPathingLocationLock;
    float prevTailPitchChange;
    float cachedActorHeight;
    float bumpTimer;
    float bumpReactionTimer;
    uint32_t bumped;
    float takeBackTimer;
    AvoidArea* avoidAreas;
    float avoidWaitTimer;
    uint32_t playerActionReactionType;
    FixedString strVoiceSubtitle;
    ProcessArray<KnowledgeEntry> knowledgeArray;
    ProcessComponent<0x8> knowledgeLock;
    ProcessArray<void*> queueofGreetingsArray;
    AttackData* attackData;
    Point3 locationOffsetByWaterPoint;
    void* outputModel;
    uint32_t activateTopicID;
    float distanceSqFromPlayer;
    Point3 deathForceDirection;
    float deathForce;
    float staggerDirection;
    float staggerMagnitude;
    float lastAngleToCamera;
    float talkTimer;
    float detectListTimer;
    float idleChatterTimer;
    float clearTalkToListTimer;
    float maxAlpha;
    float packageEvalTimer;
    float useItemTimer;
    float procedureEvalTimer;
    float checkToTalkTimer;
    uint32_t randomEventID;
    void* node;
    float delayTimer;
    float distanceMoved;
    float turnTime;
    float evaluateAcquireTimer;
    int16_t lastDetection;
    Point3 leftWeaponLastPos;
    Point3 rightWeaponLastPos;
    uint32_t greetActor;
    float soundDelay;
    ProcessComponent<0x8> soundHandle[2];
    float greetingTimer;
    float exclusiveTimer;
    float idleTimer;
    float detectGreetTimer;
    float breathTimer;
    float voiceTimer;
    float dyingTimer;
    float awarePlayerTimer;
    float helloTimer;
    void* lastGreeting;
    void* nextGreeting;
    void* idleToPlay;
    void* talkIdle;
    FixedString loadingDynamicIdleFilename;
    uint32_t idleTarget;
    void* commandPackage;
    void* greetTopic;
    uint32_t dialogTarget;
    void* faceGenGeomHandle;
    float scriptPackageEndTime;
    void* lastCrippleValue;
    float healthBarAlphaValue;
    void* healthBarNode;
    float actorHealthPercentage;
    float healthBarEmittanceValue;
    int32_t numberGuardsPursuing;
    float reEquipArmorTimer;
    void* leveledSpellList;
    float detectionModifier;
    float detectionModifierTimer;
    float lightLevel;
    float sceneHeadTrackTimer;
    float pCapVoiceFailsafeTimer;
    float lightLevelTimeStamp;
    void* lipSynchAnim;
    float lipTime;
    float activateDoorFailedTimer;
    uint32_t detectionCounter;
    DetectionEvent* actorsGeneratedDetectionEvent;
    void* detectionListener;
    Timer updateDetectionTimer;
    void* pathingRequest;
    ProcessComponent<0x18> queuedActions;
    ProcessComponent<0x18> queuedAdjustments;
    ProcessComponent<0x18> lastQueuedAdjustments;
    Point3 animationDelta;
    Point3 animationAngleMod;
    float animationUpdateDeltaTime;
    float absorbVisualTimer;
    float hitReactionTimer;
    float holdFaceTimer;
    float tryTalkIdleTimer;
    uint16_t tryTalk;
    void* crimeToReactTo;
    uint8_t lastTurnDir;
    uint8_t lastTurn;
    uint8_t tracerCounter;
    uint32_t commandType;
    void* retrieveTarget;
    uint32_t queuedDialogueTarget;
    bool processGreetSayTo;
    bool checkDeadTalk;
    bool skippedUpdate;
    bool automaticFireAtLeastOne;
    bool greetingFlag;
    bool pickNewIdle;
    bool skipVoiceEndIdleStop;
    bool weaponAlertDrawn;
    bool dialoguewithPlayer;
    bool inCommandState;
    bool inWorkShopCommandState;
    bool continuingPackageforPC;
    bool activateAnim;
    bool stop;
    bool unequippedArmorToSwim;
    bool allowForceReadyWeapon;
    bool activateReady;
    bool dualCasting;
    bool plantedExplosive;
    bool approachingAutoTeleportDoor;
    bool allowDeathForce;
    bool arrested;
    bool forceGreeting;
    bool queuedActivation;
    bool isDoingSayTo;
    bool hiding;
    bool stopShoutAudioManually;
    bool farGeometry;
    bool procedureDoesEquip;
    bool forceRotate;
    bool speakingDeathLine;
    bool fistsDrawn;
    bool freezeGraphLocomotionChannels;
    bool freezeGraphLocomotionEvents;
    bool lastGraphAllowRotation;
    bool lastGraphDriven;
    bool activateDoor;
    bool startedDialogue;
    bool startingAggroRadius;
    bool playerActivated;
    bool itemEquipQueued;
    bool doingCommand;
    bool pCapLineFired;
    bool updateMovmentTypeCacheQueued;
    bool hasGreetingIdleChatterTicket;
    bool processingForceEquip;
    bool pCapLinePlaying;
    bool faceGenLoadPending;
    bool donotInterruptAnimation;
    bool dialogueInterruptQueued;
    bool pCapLineFailed;
    bool pathingRequestQuickTurn;
};

class AIProcess {
public:
    void LoadGame(Actor& arActor, BGSLoadFormBuffer* apLoadGameBuffer);
    PointerHandle GetIdleTarget() const {
        const uint32_t& ref = high ? high->idleTarget : DAT_1438cce04;
        return PointerHandle(ref);
    }
    MiddleLowProcessData* middleLow;
    MiddleHighProcessData* middleHigh;
    HighProcessData* high;
    ProcessComponent<0x30> currentPackage;
    float hourLastProcessed;
    float timeAdjustmentsMade;
    uint32_t dateLastProcessed;
    void* cachedValues;
    int32_t numberItemsActivate;
    ReferenceList objectList;
    ReferenceList genericLocationsList;
    void* acquireObject;
    void* savedAcquireObject;
    float essentialDownTimer;
    float deathTime;
    float trackedDamage;
    void* itemBeingUsed;
    Timer combatDelayTimer;
    uint32_t followTarget;
    uint32_t target;
    uint32_t genericLocation;
    uint32_t genericSecondLocation;
    void* targetFormList;
    uint32_t currentSpeakingTopicID;
    uint32_t patrolLocation;
    uint32_t idleTarget;
    int16_t formListNumb;
    char lowProcessFlags;
    char processLevel;
    bool skippedTimeStampForPathing;
    bool ignoringCombat;
    bool endAlarmOnActor;
    bool escortingPlayer;
    bool updateEditorDeadModel;
    bool editorDeadActive;
    bool initializingPosition;
};

static_assert(sizeof(AIProcess) == 0xe8, "Process record layout");
static_assert(offsetof(MiddleHighProcessData, scriptDeferredKill) == 0x4b5, "Middle-high process layout");
static_assert(offsetof(HighProcessData, pathingRequestQuickTurn) == 0x59f, "High process layout");
static_assert(sizeof(EquippedItem) == 0x28, "Equipped item layout");

extern void FUN_140d06bc0(SaveReader*, void*);
struct PackageState;
struct MemoryManager;
extern __declspec(thread) int32_t DAT_146a8c9c0;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int32_t*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, size_t, bool);
extern PackageState* FUN_140e91da0(void*);
extern void FUN_140e92220(PackageState*, SaveReader*);
extern void FUN_140e21e90(void*, SaveReader*);
extern void FUN_140d06e20(SaveReader*, void*, uint32_t, uint32_t);
extern float DAT_14372baa8;

class TESForm { public: virtual ~TESForm(); unsigned char formData[0x18]; };
class TESBoundObject : public TESForm {};
class BGSListForm : public TESForm {};
class TESObjectREFR : public TESForm, public RefObject {};
class Actor : public TESObjectREFR {};
class MagicItem : public TESForm {};
class TESIdleForm : public TESForm {};
class TESShout : public TESForm {};
class TESPackage : public TESForm {};
class ActorValueInfo : public TESForm {};
class BGSSoundOutput : public TESForm {};
extern TESForm* FUN_140152c90(uint32_t);
extern uint32_t FUN_140d06dc0(SaveReader*);
extern void FUN_140e8f110(void*, SaveReader*);

template<class T> inline T* ReadForm(SaveReader* reader) {
    uint32_t id = 0;
    FUN_140d06bc0(reader, &id);
    return dynamic_cast<T*>(FUN_140152c90(id));
}



extern uint32_t DAT_1438cce04;
void FUN_1400229c0(uint32_t*, Actor*);
void FUN_14000a8a0(uint32_t*, TESObjectREFR*);
inline uint32_t GetHandle(TESObjectREFR* object) {
    uint32_t result;
    if (object && !(object->count & 0x3ff))
        result = DAT_1438cce04;
    else
        FUN_14000a8a0(&result, object);
    return result;
}
inline uint32_t GetHandle(Actor* actor) {
    uint32_t result;
    if (actor && !(actor->count & 0x3ff))
        result = DAT_1438cce04;
    else
        FUN_1400229c0(&result, actor);
    return result;
}
template<class T> inline void ReadFormInto(SaveReader* reader, void*& destination) {
    destination = ReadForm<T>(reader);
}
template<class T> inline void ReadFormInto(SaveReader* reader, void*& destination, uint32_t& id) {
    id = 0;
    FUN_140d06bc0(reader, &id);
    destination = dynamic_cast<T*>(FUN_140152c90(id));
}
template<class T> inline void ReadHandleInto(SaveReader* reader, uint32_t& destination) {
    destination = GetHandle(ReadForm<T>(reader));
}
template<class T> inline void ReadHandleInto(SaveReader* reader, uint32_t& destination, uint32_t& id) {
    id = 0;
    FUN_140d06bc0(reader, &id);
    destination = GetHandle(dynamic_cast<T*>(FUN_140152c90(id)));
}
inline void* Allocate(size_t size) {
    if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}
void FUN_14001de60(SaveReader*, uint32_t*);
void FUN_140009f10(SaveReader*, uint32_t*);
void FUN_1400265b0(ProcessArray<uint32_t>*, uint32_t);
void FUN_140e74920(AIProcess*, uint32_t);
void FUN_140c6ae50(void*, SaveReader*);
void FUN_140e85440(void*, uint32_t, SaveReader*);
void FUN_140e6e250(ProcessArray<EquippedItem>*, uint32_t);
void FUN_140e6e8c0(EquippedItem*, SaveReader*);
void FUN_140e34740(ProcessArray<EquippedItem>*, uint32_t, uint32_t);
void FUN_140e8f200(void*, SaveReader*);
void* FUN_140d064c0(void*);
struct LipAnimation { virtual ~LipAnimation(); long refCount; volatile uint32_t flags; };
void FUN_140011ed0(void*, void*);
template <uint32_t N>
struct EntryBucketQueue {
    ProcessArray<void*> buckets[N];
    uint32_t currentBucket;
    void Push(void* entry, bool defer = true) {
        uint32_t index = currentBucket;
        if (defer)
            index += N - 1;
        FUN_140011ed0(&buckets[index & (N - 1)], entry);
    }
};
struct AnimationManager {
    char prefix[0x2700];
    EntryBucketQueue<2> releaseQueue;
};
extern AnimationManager* DAT_1458d0790;
bool FUN_141b6e100(void*);
struct BSSoundHandle {
    union { uint32_t soundID; struct { uint16_t lo; uint16_t hi; }; };
    bool assumeSuccess;
    uint8_t state;
    BSSoundHandle() : lo(0xffff), hi(0xffff), assumeSuccess(false), state(0) {}
};
void FUN_1409c45e0(HighProcessData*, void**, BSSoundHandle);
inline void ReleaseAnimation(void* object) {
    if (object) {
        auto manager = DAT_1458d0790;
        if (FUN_141b6e100(object))
            manager->releaseQueue.Push(object);
    }
}
class DialogueItem {
public:
    DialogueItem() throw();
    char pad[0x40];
    static void* operator new(size_t size) { return Allocate(size); }
};
void FUN_140ca0f70(void*, SaveReader*);
struct PathingStreamLoadGame { void* dispatch; SaveReader* reader; };
void FUN_140f3fa20(PathingStreamLoadGame*, SaveReader*);
void FUN_1425196a0(AvoidArea*, PathingStreamLoadGame*);
void FUN_140f3fa40(PathingStreamLoadGame*);
extern float DAT_145c08da0, DAT_145c08da4, DAT_145c08da8;
extern void* DAT_145a73360;
void FUN_140cddf50(void*, unsigned, SaveReader*, bool);
bool FUN_141b10ff0(void*, uint32_t, unsigned);
bool FUN_141b11070(void*, uint32_t, uint32_t, unsigned, unsigned, unsigned);
inline void ResizeGreetings(ProcessArray<void*>& queue, uint32_t greetings) {
    if (greetings == 0) {
        if (queue.data) queue.size = 0;
    } else if (greetings != queue.size) {
        if (greetings > queue.capacity) {
            bool ok = !queue.capacity
                ? FUN_141b10ff0(&queue, greetings, 8)
                : FUN_141b11070(&queue, greetings, queue.size, 0, 0, 8);
            if (!ok) return;
        }
    }
    queue.size = greetings;
}
void FUN_140e62550(void*, SaveReader*);
void FUN_140e6e060(ProcessArray<KnowledgeEntry>*, uint32_t);
RefObject* FUN_140f5d220(void*);
void FUN_140f5d9e0(void*, SaveReader*);
void FUN_141b11260(void*, void*, void*, unsigned);
void FUN_140e65e70(ProcessArray<KnowledgeEntry>*, void*, unsigned, unsigned);
void FUN_141b41ca0(FixedString*);
void FUN_141b41d40(FixedString*, const char*);
void FUN_141b41e60(FixedString*);
void FUN_140d06d40(SaveReader*, FixedString*);
extern FixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern void DAT_142b57d10();
void FUN_142936bcc(void(*)());
void** FUN_140dff920(void*);
void FUN_1406a4a30(void*, FixedString*, AttackData**);
void FUN_140e84f30(MiddleHighProcessData*);
void FUN_140f90850(void*, SaveReader*);
void FUN_140f90e10(void*, SaveReader*);
struct MemoryContext {
    int32_t previous;
    void Enter(int32_t next) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = next; }
    void Leave() { DAT_146a8c9c0 = previous; }
};

template<class T> struct NiPointer {
    T* ptr;
    NiPointer() : ptr(nullptr) {}
    void Assign(T* p) {
        if (ptr != p) {
            if (p) _InterlockedIncrement(&p->count);
            T* old = ptr;
            ptr = p;
            if (old) old->DecRefCount();
        }
    }
    void Release() { if (ptr) ptr->DecRefCount(); }
};
struct HandleEntry { uint32_t flags; RefObject* object; };
extern HandleEntry DAT_1438cd030[];
inline bool GetSmartPointer(const PointerHandle& arHandle, NiPointer<TESObjectREFR>& arTarget) {
    const uint32_t handle = arHandle.handle;
    if (handle) {
        uint32_t index = handle & 0x1fffff;
        uint32_t age = handle & 0x3e00000;
        HandleEntry& slot = DAT_1438cd030[index];
        if (slot.object) {
            arTarget.Assign(static_cast<TESObjectREFR*>(slot.object));
        }
        if (!(slot.flags & 0x4000000) || (slot.flags & 0x3e00000) != age ||
            (uint32_t(arTarget.ptr->count) >> 11) != index) {
            arTarget.Assign(nullptr);
        }
    } else {
        arTarget.Assign(nullptr);
    }
    return arTarget.ptr != nullptr;
}
void FUN_140e35510(AIProcess*, void*, uint32_t, void*, bool, void*);
void FUN_140d06ee0(SaveReader*, void*, uint32_t);


// src: PC_PDB_2019 0x140e3f8b0
void AIProcess::LoadGame(Actor& arActor, BGSLoadFormBuffer* apLoadGameBuffer)
{
    AIProcess* process = this;
    void* owner = &arActor;
    {
        MemoryContext previousContext;
        previousContext.Enter(111);
        FUN_140d06e20(apLoadGameBuffer, &process->hourLastProcessed, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->dateLastProcessed, 4, 4);
        bool hasPackage = false;
        FUN_140d06e20(apLoadGameBuffer, &hasPackage, 1, 1);
        if (hasPackage) {
            void*& package = process->cachedValues;
            if (!package) {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                void* storage = FUN_141b0efd0(&DAT_1438cc980, 0x60, 0, false);
                package = storage ? FUN_140e91da0(storage) : 0;
            }
            FUN_140e92220(static_cast<PackageState*>(package), apLoadGameBuffer);
        }
        FUN_140e21e90(&process->currentPackage, apLoadGameBuffer);
        FUN_140d06e20(apLoadGameBuffer, &process->lowProcessFlags, 1, 1);
        float& timer = process->essentialDownTimer;
        FUN_140d06e20(apLoadGameBuffer, &timer, 4, 4);
        if (!(DAT_14372baa8 >= timer))
            timer = 0.0f;

        process->itemBeingUsed = ReadForm<TESBoundObject>(apLoadGameBuffer);
        FUN_140d06e20(apLoadGameBuffer, &process->numberItemsActivate, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->deathTime, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->trackedDamage, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->skippedTimeStampForPathing, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->formListNumb, 2, 2);
        FUN_140e8f110(&process->combatDelayTimer, apLoadGameBuffer);
        process->targetFormList = ReadForm<BGSListForm>(apLoadGameBuffer);

        ReferenceList& head = process->genericLocationsList;
        uint32_t locCount = FUN_140d06dc0(apLoadGameBuffer);
        for (uint32_t i = 0; i < locCount; ++i) {
            TESObjectREFR* reference = ReadForm<TESObjectREFR>(apLoadGameBuffer);
            if (!reference)
                continue;
            if (head.value) {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(ReferenceList), 0, false);
                ReferenceList* prior = storage ? new (storage) ReferenceList(head.value) : 0;
                prior->next = head.next;
                head.next = prior;
                head.value = reference;
            } else {
                head.value = reference;
            }
        }
        FUN_140d06e20(apLoadGameBuffer, &process->ignoringCombat, 1, 1);
        FUN_140d06bc0(apLoadGameBuffer, &process->currentSpeakingTopicID);
        FUN_140d06e20(apLoadGameBuffer, &process->initializingPosition, 1, 1);
        previousContext.Leave();
    }

    if (!process->middleLow)
        return;
    FUN_140d06e20(apLoadGameBuffer, &process->middleLow->hourPackageEvaluated, 4, 4);
    if (!process->middleHigh)
        return;
    MemoryContext middleContext;
    middleContext.Enter(110);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->alphaMult, 4, 4);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->scriptRefractPower, 4, 4);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->useItem, 4, 4);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->beenAttacked, 1, 1);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->lastSeenPosition, 12, 4);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->equippedWeight, 4, 4);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->currentFurnitureMarkerID, 4, 4);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->doneOnce, 1, 1);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->pickPocketed, 1, 1);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->doneClothesChange, 1, 1);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->pursueTimer, 4, 4);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->summonedCreature, 1, 1);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->animActionSuccess, 2, 2);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->reservationSlot, 4, 4);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->aimingTarget, 1, 1);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->packageIdleNumber, 4, 4);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->packageIdleTimer, 4, 4);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->playedBeginIdles, 1, 1);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->playedEndIdles, 1, 1);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->pickPackIdle, 1, 1);
    ReadFormInto<TESIdleForm>(apLoadGameBuffer, process->middleHigh->lastIdlePlayed);
    ReadFormInto<TESIdleForm>(apLoadGameBuffer, process->middleHigh->currentIdle);
    FUN_14001de60(apLoadGameBuffer, &process->middleHigh->commandingActor);
    FUN_140009f10(apLoadGameBuffer, &process->middleHigh->currentFurniture);
    ReadFormInto<TESIdleForm>(apLoadGameBuffer, process->middleHigh->furnitureIdle);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->actorMountPosition, 12, 4);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->furniturePathPoint, 12, 4);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->furnitureAngle, 4, 4);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->furnitureEntryFootstepDeltaTarget, 4, 4);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->furnitureEntryLeftFootFirst, 1, 1);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->queuedInstantInteractionAnimation, 1, 1);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->quickPlacement, 1, 1);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->animGraphEventTimeout, 4, 4);
    const uint32_t deadCount = FUN_140d06dc0(apLoadGameBuffer);
    FUN_1400265b0(&process->middleHigh->deadDetectList, deadCount);
    for (uint32_t i = 0; i < deadCount; ++i)
        ReadHandleInto<Actor>(apLoadGameBuffer, process->middleHigh->deadDetectList[i]);
    FUN_140e21e90(&process->middleHigh->runOncePackage, apLoadGameBuffer);
    FUN_140e74920(process, 1);
    FUN_140c6ae50(&process->middleHigh->activeEffects, apLoadGameBuffer);
    ReadFormInto<MagicItem>(apLoadGameBuffer, process->middleHigh->currentPackageSpell);
    uint32_t equipCount = FUN_140d06dc0(apLoadGameBuffer);
    FUN_140e85440(&process->middleHigh->listItemstoEquipUnequip, equipCount, apLoadGameBuffer);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->bleedoutRate, 4, 4);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->bleedoutTimer, 4, 4);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->bleedoutMaxHealth, 4, 4);
    ReadHandleInto<Actor>(apLoadGameBuffer, process->middleHigh->bleedoutAttacker);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->wardState, 4, 4);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->maxWardPower, 4, 4);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->soulTrapped, 1, 1);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->deferredKill, 4, 4);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->doNoDamage, 1, 1);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->preventCombat, 1, 1);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->dyingFromBleedout, 1, 1);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->eating, 1, 1);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->fleeing, 1, 1);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->hostileGuard, 1, 1);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->furnitureAnimationPlayed, 1, 1);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->occupiedFurnitureMarkerID, 4, 4);
    ReadHandleInto<TESObjectREFR>(apLoadGameBuffer, process->middleHigh->occupiedFurniture);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->weaponCullCounter, 1, 1);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->animWeaponCull, 1, 1);
    if (apLoadGameBuffer->GetVersion() >= 0x21) {
        uint8_t archetype;
        FUN_140d06e20(apLoadGameBuffer, &archetype, 1, 1);
        process->middleHigh->archetypeChangeType = archetype;
    }
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->avoidPlayer, 1, 1);
    auto& equipped = process->middleHigh->equippedItems;
    if (EquippedItem* items = equipped.Items()) {
        uint32_t count = equipped.size;
        for (uint32_t i = 0; i < count; ++i) {
            RefObject* data = static_cast<RefObject*>(items[i].data);
            if (data && !_InterlockedDecrement(&data->count)) data->DeleteThis();
            RefObject* instance = static_cast<RefObject*>(items[i].instance);
            if (instance && !_InterlockedDecrement(&instance->count)) delete instance;
        }
        equipped.Deallocate();
        equipped.size = 0;
    }
    uint32_t equippedCount = FUN_140d06dc0(apLoadGameBuffer);
    FUN_140e6e250(&process->middleHigh->equippedItems, equippedCount);
    for (uint32_t i = 0; i < equippedCount; ++i) {
        EquippedItem& item = process->middleHigh->equippedItems.Items()[i];
        FUN_140e6e8c0(&item, apLoadGameBuffer);
        if (!item.object) {
            FUN_140e34740(&process->middleHigh->equippedItems, i, 1);
            --equippedCount;
            --i;
        }
    }
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->rotation, 12, 4);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->rotationSpeed, 12, 4);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->desiredSpeed, 4, 4);
    if (apLoadGameBuffer->GetVersion() >= 0x11)
        FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->animationSpeed, 4, 4);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->usingPathingFaceTargetWhileTrackingOutOfRange, 1, 1);
    if (apLoadGameBuffer->GetVersion() >= 0xe)
        FUN_140e8f200(&process->middleHigh->rangeWaypointIdleTimer, apLoadGameBuffer);
    if (process->high) {
        MemoryContext highContext;
        highContext.Enter(109);
        void* savedActor = FUN_140d064c0(&apLoadGameBuffer->formContext);
        FUN_140d06e20(apLoadGameBuffer, &process->high->greetingFlag, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->continuingPackageforPC, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->activateAnim, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->lastDetection, 2, 2);
        FUN_140d06e20(apLoadGameBuffer, &process->high->packageEvalTimer, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->soundDelay, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->greetingTimer, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->idleTimer, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->detectGreetTimer, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->awarePlayerTimer, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->detectListTimer, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->useItemTimer, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->idleChatterTimer, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->weaponAlertDrawn, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->rightWeaponLastPos, 12, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->leftWeaponLastPos, 12, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->fadeState, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->fadeAlpha, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->breathTimer, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->talkTimer, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->scriptPackageEndTime, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->stop, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->numberGuardsPursuing, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->unequippedArmorToSwim, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->reEquipArmorTimer, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->forceRotate, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->detectionModifier, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->detectionModifierTimer, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->checkDeadTalk, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->lipTime, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->delayTimer, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->distanceMoved, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->turnTime, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->lastTurn, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->lastTurnDir, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->evaluateAcquireTimer, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->voiceTimer, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->lastTurnDir, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->lastTurnDir, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->detectionCounter, 4, 4);
        process->high->detectionCounter %= 12;
        FUN_140d06e20(apLoadGameBuffer, &process->high->takeBackTimer, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->processGreetSayTo, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->maxAlpha, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->checkToTalkTimer, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->headTrackTargetTimer, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->prevTailPitchChange, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->plantedExplosive, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->approachingAutoTeleportDoor, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->arrested, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->avoidWaitTimer, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->hiding, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->isDoingSayTo, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->clearTalkToListTimer, 4, 4);
        uint8_t unused;
        FUN_140d06e20(apLoadGameBuffer, &unused, 1, 1);
        bool hadLipSync = false;
        FUN_140d06e20(apLoadGameBuffer, &hadLipSync, 1, 1);
        bool lipQueuedAway = false;
        if (process->high && process->high->lipSynchAnim) {
            uint32_t state = static_cast<LipAnimation*>(process->high->lipSynchAnim)->flags & 0x70000000;
            if (state == 0x10000000 || state == 0x20000000)
                lipQueuedAway = true;
        }
        if (lipQueuedAway || hadLipSync) {
            if (HighProcessData* h = process->high) {
                if (h->lipSynchAnim && h->nonMorphChannelsInstance) {
                    void* old = nullptr;
                    FUN_1409c45e0(h, &old, BSSoundHandle());
                    ReleaseAnimation(old);
                }
                h = process->high;
                void* current = h->lipSynchAnim;
                if (current) {
                    h->lipSynchAnim = nullptr;
                    ReleaseAnimation(current);
                }
            }
        }
        uint32_t greetActorID, teleportFadeID, lastTargetID, dialogTargetID;
        uint32_t idleToPlayID, idleTargetID, pathLookAtID, headTrackID;
        ReadHandleInto<TESObjectREFR>(apLoadGameBuffer, process->high->greetActor, greetActorID);
        ReadFormInto<TESObjectREFR>(apLoadGameBuffer, process->high->teleportFadeRef, teleportFadeID);
        ReadHandleInto<TESObjectREFR>(apLoadGameBuffer, process->high->lastTarget, lastTargetID);
        ReadHandleInto<Actor>(apLoadGameBuffer, process->high->dialogTarget, dialogTargetID);
        ReadFormInto<TESIdleForm>(apLoadGameBuffer, process->high->idleToPlay, idleToPlayID);
        ReadHandleInto<TESObjectREFR>(apLoadGameBuffer, process->high->idleTarget, idleTargetID);
        ReadHandleInto<TESObjectREFR>(apLoadGameBuffer, process->high->pathLookAtTarget, pathLookAtID);
        for (uint32_t i = 0; i < 6; ++i) {
            ReadHandleInto<TESObjectREFR>(apLoadGameBuffer, process->high->headTrackingTargets[i], headTrackID);
            FUN_140d06e20(apLoadGameBuffer, &process->high->headTrackingTargetFlags[i], 1, 1);
        }

        bool hasGreeting = false;
        FUN_140d06e20(apLoadGameBuffer, &hasGreeting, 1, 1);
        if (hasGreeting) {
            process->high->greetTopic = new DialogueItem();
            FUN_140ca0f70(process->high->greetTopic, apLoadGameBuffer);
        }
        uint32_t areas = FUN_140d06dc0(apLoadGameBuffer);
        process->high->avoidAreas = nullptr;
        while (areas > 0) {
            void* storage = Allocate(sizeof(AvoidArea));
            AvoidArea* area = storage ? new (storage) AvoidArea() : nullptr;
            PathingStreamLoadGame bounds;
            FUN_140f3fa20(&bounds, apLoadGameBuffer);
            FUN_1425196a0(area, &bounds);
            FUN_140d06e20(apLoadGameBuffer, &area->expiration, 4, 4);
            area->reference = ReadForm<TESObjectREFR>(apLoadGameBuffer);
            FUN_140f3fa40(&bounds);
            area->next = process->high->avoidAreas;
            process->high->avoidAreas = area;
            --areas;
        }
        bool hasDetection = false;
        FUN_140d06e20(apLoadGameBuffer, &hasDetection, 1, 1);
        if (hasDetection) {
            if (!process->high->actorsGeneratedDetectionEvent) {
                void* storage = Allocate(sizeof(DetectionEvent));
                DetectionEvent* event = storage ? new (storage) DetectionEvent() : nullptr;
                process->high->actorsGeneratedDetectionEvent = event;
            }
            auto event = process->high->actorsGeneratedDetectionEvent;
            FUN_140d06e20(apLoadGameBuffer, &event->level, 4, 4);
            FUN_140d06e20(apLoadGameBuffer, &event->position, 12, 4);
            FUN_140e8f200(&event->time, apLoadGameBuffer);
            event->actor = GetHandle(ReadForm<TESObjectREFR>(apLoadGameBuffer));
        }
        FUN_140cddf50(DAT_145a73360, 1, apLoadGameBuffer, false);
        FUN_140d06e20(apLoadGameBuffer, &process->high->dualCasting, 1, 1);
        const uint32_t greetings = FUN_140d06dc0(apLoadGameBuffer);
        auto& queue = process->high->queueofGreetingsArray;
        ResizeGreetings(queue, greetings);
        for (uint32_t i = 0; i < greetings; ++i) {
            auto& slot = process->high->queueofGreetingsArray.Items()[i];
            void* greeting = Allocate(0x20);
            if (greeting)
                memset(greeting, 0, 0x20);
            slot = greeting;
            FUN_140e62550(greeting, apLoadGameBuffer);
        }
        uint32_t known = FUN_140d06dc0(apLoadGameBuffer);
        FUN_140e6e060(&process->high->knowledgeArray, known);
        for (uint32_t i = 0; i < known; ++i) {
            auto& entry = process->high->knowledgeArray.Items()[i];
            FUN_140d06bc0(apLoadGameBuffer, &entry.formID);
            void* storage = Allocate(0x58);
            RefObject* knowledge = storage ? FUN_140f5d220(storage) : nullptr;
            auto old = static_cast<RefObject*>(entry.knowledge);
            if (old != knowledge) {
                if (knowledge) _InterlockedIncrement(&knowledge->count);
                entry.knowledge = knowledge;
                if (old && !_InterlockedDecrement(&old->count)) old->DeleteThis();
            }
            FUN_140f5d9e0(entry.knowledge, apLoadGameBuffer);
        }
        auto& knowledge = process->high->knowledgeArray;
        if (knowledge.size > 1) {
            const uint32_t last = knowledge.size - 1;
            if (last > 0) {
                uint32_t left = 0, right = last;
                auto first = knowledge.Items();
                for (;;) {
                    auto items = knowledge.Items();
                    const auto pivot = first->formID;
                    do {
                        if (items[right].formID <= pivot)
                            break;
                        --right;
                    } while (left < right);
                    while (left < right && knowledge.Items()[left].formID <= pivot) ++left;
                    if (left >= right) break;
                    KnowledgeEntry tmp;
                    FUN_141b11260(&knowledge.Items()[left], &knowledge.Items()[right], &tmp, sizeof(tmp));
                }
                KnowledgeEntry tmp;
                FUN_141b11260(knowledge.Items(), &knowledge.Items()[right], &tmp, sizeof(tmp));
                char comparator;
                if (right > 0) FUN_140e65e70(&knowledge, &comparator, 0, right - 1);
                if (right < knowledge.size - 1) FUN_140e65e70(&knowledge, &comparator, right + 1, last);
            }
        }
        FUN_140d06e20(apLoadGameBuffer, &process->high->voiceState, 4, 4);
        ReadFormInto<TESShout>(apLoadGameBuffer, process->high->currentShout);
        FUN_140d06e20(apLoadGameBuffer, &process->high->currentShoutVariation, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->voiceTimeElapsed, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->voiceRecoveryTime, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->healthRegenDelay, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->conditionRegenDelay, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->staminaRegenDelay, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->apRegenDelay, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->radsRegenDelay, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->stopShoutAudioManually, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->exclusiveTimer, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->bumped, 4, 4);
        FUN_140e8f200(&process->high->bumpTimer, apLoadGameBuffer);
        FUN_140e8f200(&process->high->bumpReactionTimer, apLoadGameBuffer);
        ReadFormInto<TESPackage>(apLoadGameBuffer, process->high->commandPackage);
        ReadHandleInto<TESObjectREFR>(apLoadGameBuffer, process->high->lastExtDoorActivated);
        FixedString attackEvent;
        FUN_141b41ca0(&attackEvent);
        FUN_140d06d40(apLoadGameBuffer, &attackEvent);
        if (!(DAT_1458d4178 & 1)) {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(&DAT_1458d4170, "");
            FUN_142936bcc(&DAT_142b57d10);
        }
        if (attackEvent.data != DAT_1458d4170.data)
            FUN_1406a4a30(*FUN_140dff920(savedActor), &attackEvent, &process->high->attackData);
        bool restoreIdle = true;
        FUN_140d06e20(apLoadGameBuffer, &restoreIdle, 1, 1);
        uint32_t diagK = process->high->idleTarget;
        if (restoreIdle) {
            FUN_140e84f30(process->middleHigh);
            FUN_140d06e20(apLoadGameBuffer, &process->high->pickNewIdle, 1, 1);
            FUN_140f90850(owner, apLoadGameBuffer);
            FUN_140f90e10(owner, apLoadGameBuffer);
            if (process->high->idleToPlay) {
                const uint32_t& handleRef = process->high ? process->high->idleTarget : DAT_1438cce04;
                const uint32_t handle = handleRef;
                NiPointer<TESObjectREFR> target;
                if (handle) {
                    uint32_t index = handle & 0x1fffff;
                    uint32_t age = handle & 0x3e00000;
                    HandleEntry& slot = DAT_1438cd030[index];
                    if (slot.object) {
                        target.Assign(static_cast<TESObjectREFR*>(slot.object));
                    }
                    if (!(slot.flags & 0x4000000) || (slot.flags & 0x3e00000) != age ||
                        (uint32_t(target.ptr->count) >> 11) != index) {
                        target.Assign(nullptr);
                    }
                }
                FUN_140e35510(process, owner, 0x35, process->high->idleToPlay, true, target.ptr);
                target.Release();
            }
        }
        FUN_140d06e20(apLoadGameBuffer, &process->high->speakingDeathLine, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->fistsDrawn, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->freezeGraphLocomotionChannels, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->freezeGraphLocomotionEvents, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->lastGraphAllowRotation, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->lastGraphDriven, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->dyingTimer, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->activateDoor, 1, 1);
        process->high->procedureEvalTimer = 0;
        FUN_140d06e20(apLoadGameBuffer, &process->high->inCommandState, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->randomEventID, 4, 4);
        auto& reanimate = process->high->myReanimateData;
        uint32_t reanimID;
        if (diagK != 0) reanimID = 0; else reanimID = 0;
        FUN_140d06bc0(apLoadGameBuffer, &reanimID);
        reanimate.actor = GetHandle(dynamic_cast<Actor*>(FUN_140152c90(reanimID)));
        reanimate.spell = ReadForm<MagicItem>(apLoadGameBuffer);
        FUN_140e8f110(&process->high->updateDetectionTimer, apLoadGameBuffer);
        FUN_140d06e20(apLoadGameBuffer, &process->high->startedDialogue, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->stopIdleFailed, 1, 1);
        FUN_140d06bc0(apLoadGameBuffer, &process->high->activateTopicID);
        FUN_140d06e20(apLoadGameBuffer, &process->high->forceGreeting, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->queuedActivation, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->lightLevel, 4, 4);
        FUN_140e8f200(&process->high->lightLevelTimeStamp, apLoadGameBuffer);
        FUN_140d06e20(apLoadGameBuffer, &process->high->startingAggroRadius, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->procedureDoesEquip, 1, 1);
        FUN_140e8f110(&process->high->gunState.updateTimer, apLoadGameBuffer);
        FUN_140e8f200(&process->high->gunState.changedTime, apLoadGameBuffer);
        FUN_140d06e20(apLoadGameBuffer, &process->high->tracerCounter, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->movementOutput.movementSpeed, 4, 4);
        FUN_140d06ee0(apLoadGameBuffer, &process->high->movementOutput.movementRotation, 16);
        FUN_140d06ee0(apLoadGameBuffer, &process->high->movementOutput.rotationSpeed, 16);
        FUN_140d06e20(apLoadGameBuffer, &process->high->movementOutput.velocity, 12, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->movementOutput.angularVelocity, 12, 4);
        ReadFormInto<ActorValueInfo>(apLoadGameBuffer, process->high->lastCrippleValue);
        ReadFormInto<BGSSoundOutput>(apLoadGameBuffer, process->high->outputModel);
        FUN_140d06e20(apLoadGameBuffer, &process->high->doingCommand, 1, 1);
        void*& retrieveTarget = process->high->retrieveTarget;
        uint32_t retrieveID = 0;
        FUN_140d06bc0(apLoadGameBuffer, &retrieveID);
        retrieveTarget = FUN_140152c90(retrieveID);
        FUN_140d06e20(apLoadGameBuffer, &process->high->commandType, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->pCapLineFired, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->pCapVoiceFailsafeTimer, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->inWorkShopCommandState, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->tryTalkIdleTimer, 4, 4);
        FUN_140d06e20(apLoadGameBuffer, &process->high->tryTalk, 2, 2);
        FUN_140d06e20(apLoadGameBuffer, &process->high->processingForceEquip, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->pCapLinePlaying, 1, 1);
        ReadHandleInto<Actor>(apLoadGameBuffer, process->high->queuedDialogueTarget);
        FUN_140d06e20(apLoadGameBuffer, &process->high->donotInterruptAnimation, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &process->high->dialogueInterruptQueued, 1, 1);
        if (apLoadGameBuffer->GetVersion() >= 3)
            FUN_140d06e20(apLoadGameBuffer, &process->high->pCapLineFailed, 1, 1);
        if (apLoadGameBuffer->GetVersion() >= 0x30)
            FUN_140d06e20(apLoadGameBuffer, &process->high->itemEquipQueued, 1, 1);
        FUN_141b41e60(&attackEvent);
        highContext.Leave();
    }
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->scriptDeferredKill, 1, 1);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->lookAt, 1, 1);
    FUN_140d06e20(apLoadGameBuffer, &process->middleHigh->lookAtLocation, 12, 4);
    middleContext.Leave();
}
}   // namespace f4m_140e3f8b0
