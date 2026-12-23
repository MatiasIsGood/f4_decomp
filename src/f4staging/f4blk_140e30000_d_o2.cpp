// src/f4staging/f4blk_140e30000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140e3d0a0
namespace f4m_140e3d0a0 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset577(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1399]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e3d0a0

// @f4 0x140e3d0c0
namespace f4m_140e3d0c0 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void FUN_140e3d0c0(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x577] = v; }
}   // namespace f4m_140e3d0c0

// @f4 0x140e3d0e0
namespace f4m_140e3d0e0 {
// src: PC_PDB_2019 0x140e3d0e0
class AITimeStamp {
    float fTimeStamp;
public:
    AITimeStamp() : fTimeStamp(0.0f) {}
};
struct HighProcessData {
    char padding[0x49c];
    AITimeStamp fLightLevelTimeStamp;
};
class AIProcess {
    char padding[0x10];
    HighProcessData* pHigh;
public:
    AITimeStamp GetLightLevelTimeStamp() const;
};
AITimeStamp AIProcess::GetLightLevelTimeStamp() const {
    return pHigh ? pHigh->fLightLevelTimeStamp : AITimeStamp();
}
}   // namespace f4m_140e3d0e0

// @f4 0x140e3d120
namespace f4m_140e3d120 {
// The part's setting at +0x49c.  src: reasoned name
struct Part {
    char unknown000[0x49c];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void FUN_140e3d120(uint32_t value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e3d120(uint32_t value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e3d120

// @f4 0x140e3d140
namespace f4m_140e3d140 {
// FUN_140e3d140: sets the float at +0x450 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e3d140 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    float    value;  // 450
};

struct Object_140e3d140 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e3d140* inner;  // 10

    void FUN_140e3d140(float a_value);
};

void Object_140e3d140::FUN_140e3d140(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e3d140

// @f4 0x140e3d160
namespace f4m_140e3d160 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset450(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[276];
    }
    return 0.0f;
}
}   // namespace f4m_140e3d160

// @f4 0x140e3d180
namespace f4m_140e3d180 {
// The linked object; only its flag byte at +0x591 is read here (its layout is not known yet).
struct LinkedData;

struct Holder {
    void* unk00;
    void* unk08;
    LinkedData* linked;

    bool FUN_140e3d180() const;
};

// Returns the linked object's flag byte at +0x591, or false when nothing is linked.
bool Holder::FUN_140e3d180() const {
    if (linked) {
        return *reinterpret_cast<bool*>((uint8_t*)linked + 0x591);
    }
    return false;
}
}   // namespace f4m_140e3d180

// @f4 0x140e3d1a0
namespace f4m_140e3d1a0 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void FUN_140e3d1a0(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x591] = v; }
}   // namespace f4m_140e3d1a0

// @f4 0x140e3d1c0
namespace f4m_140e3d1c0 {
struct AIProcess;
struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct HighProcessData;
struct SaveBuffer;
struct Point3 {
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
struct FixedString { const char* data; };
struct AttackData { uintptr_t referenceState[2]; FixedString event; };
struct EquippedItem { void* object; void* instance; void* slot; uint32_t index; void* data; };
struct KnowledgeEntry { uint32_t formID; void* knowledge; };
struct AvoidArea { Point3 avoidanceBounds[3]; float expiration; void* reference; AvoidArea* next; };
struct ReferenceList { void* value; ReferenceList* next; };
template<class T> struct ProcessArray : BSTArrayHeapAllocator, BSTArrayBase {
    T* Items() const { return static_cast<T*>(data); }
    static uint32_t Count(const ProcessArray* array) { return array ? array->size : 0; }
};
template<size_t Size> struct ProcessComponent { unsigned char storage[Size]; };
struct OwnedReference {
    const void* formDispatch;
    uint64_t formHeader[3];
    struct HandleReference {
        virtual void Destroy();
        virtual void DeleteThis();
        volatile long refCount;
    } handle;
};

void FUN_140d0a110(SaveBuffer*, uint32_t);
void FUN_140d09fd0(SaveBuffer*, const void*, uint32_t, bool);
struct SaveBuffer {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void* GetActor();
    unsigned char* data;
    uint32_t capacity;
    uint32_t position;
    uintptr_t formContext;
    uint8_t version;

    static bool SwapsBytes() { return false; }
    template<class T> void Write(T value) {
        if (!SwapsBytes()) {
            const uint32_t end = position + sizeof(T);
            if (end > capacity)
                FUN_140d0a110(this, end);
            *reinterpret_cast<T*>(data + position) = value;
            position = end;
        }
    }
    template<class T> void SaveData(const T& value) {
        if (sizeof(T) > 12) {
            FUN_140d09fd0(this, &value, sizeof(T), false);
            return;
        }
        if (!SwapsBytes()) {
            const T copy = value;
            const uint32_t end = position + sizeof(T);
            if (end > capacity)
                FUN_140d0a110(this, end);
            *reinterpret_cast<T*>(data + position) = copy;
            position = end;
        }
    }
};
void FUN_140d09a20(SaveBuffer*, uint32_t, bool);
void FUN_140d09aa0(SaveBuffer*, const void*, bool);
void FUN_140d09b30(SaveBuffer*, const char*, bool);
uint32_t FUN_140d09c10(SaveBuffer*);
void FUN_140d09c70(SaveBuffer*, uint32_t);
void FUN_140d09d80(SaveBuffer*, uint32_t, uint32_t);
void FUN_140d09eb0(SaveBuffer*, const void*, uint32_t, uint32_t, uint32_t);
void FUN_140d09fd0(SaveBuffer*, const void*, uint32_t, bool);
void FUN_140009fb0(SaveBuffer*, const uint32_t*, bool);
void FUN_14001e1d0(SaveBuffer*, const uint32_t*, bool);
void FUN_140023740(const uint32_t*, OwnedReference**);
void FUN_14000ab60(const uint32_t*, OwnedReference**);
uint32_t FUN_140e85380(void*, SaveBuffer*);
bool FUN_140d7dd80(void*);
void FUN_140e79f30(AIProcess*, SaveBuffer*);
void FUN_141b41d40(FixedString*, const char*);
const char* FUN_141b41fe0(FixedString*);
extern FixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern void DAT_142b57d10();
void FUN_142936bcc(void (*)());


void FUN_140e91ff0(void*, SaveBuffer*);
void FUN_140e21c20(void*, SaveBuffer*);
void FUN_140e8f060(void*, SaveBuffer*);
void FUN_140c6add0(void*, SaveBuffer*);
void FUN_140e6e810(void*, SaveBuffer*);
void FUN_140e8f180(void*, SaveBuffer*);
void FUN_140ca0e60(void*, SaveBuffer*);
void FUN_140e61800(void*, SaveBuffer*);
void FUN_140e619c0(void*, SaveBuffer*);
void FUN_140e62660(void*, SaveBuffer*);
void FUN_140f5d8a0(void*, SaveBuffer*);
void FUN_140f90690(void*, SaveBuffer*);
void FUN_140f90cc0(void*, SaveBuffer*);
void FUN_140e62370(void*, SaveBuffer*);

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
    ProcessComponent<0x8> nonMorphChannelsInstance;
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
    ProcessComponent<0x10> myReanimateData;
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
    void* actorsGeneratedDetectionEvent;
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

struct AIProcess {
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

static inline OwnedReference* ResolveActor(const uint32_t& arHandle)
{
    OwnedReference* reference = 0;
    const uint32_t handle = arHandle;
    FUN_140023740(&handle, &reference);
    return reference;
}

void FUN_140e3d1c0(AIProcess* process, SaveBuffer* writer)
{
    writer->Write(process->hourLastProcessed);
    writer->Write(process->dateLastProcessed);
    bool bcachedValuesExist = process->cachedValues != 0;
    writer->SaveData(bcachedValuesExist);
    if (process->cachedValues)
        FUN_140e91ff0(process->cachedValues, writer);
    FUN_140e21c20(&process->currentPackage, writer);
    writer->Write(process->lowProcessFlags);
    writer->Write(process->essentialDownTimer);
    FUN_140d09aa0(writer, process->itemBeingUsed, false);
    writer->Write(process->numberItemsActivate);
    writer->Write(process->deathTime);
    writer->Write(process->trackedDamage);
    writer->Write(process->skippedTimeStampForPathing);
    writer->Write(process->formListNumb);
    FUN_140e8f060(&process->combatDelayTimer, writer);
    FUN_140d09aa0(writer, process->targetFormList, false);
    uint32_t locationCount = 0;
    const uint32_t locationOffset = FUN_140d09c10(writer);
    for (ReferenceList* item = &process->genericLocationsList; item; item = item->next) {
        if (item->value) {
            FUN_140d09aa0(writer, item->value, false);
            ++locationCount;
        }
    }
    FUN_140d09d80(writer, locationCount, locationOffset);
    writer->Write(process->ignoringCombat);
    FUN_140d09a20(writer, process->currentSpeakingTopicID, false);
    writer->Write(process->initializingPosition);
    if (!process->middleLow)
        return;
    writer->Write(process->middleLow->hourPackageEvaluated);
    if (!process->middleHigh)
        return;

    writer->Write(process->middleHigh->alphaMult);
    writer->Write(process->middleHigh->scriptRefractPower);
    FUN_140d09eb0(writer, &process->middleHigh->useItem, 4, 4, false);
    writer->Write(process->middleHigh->beenAttacked);
    writer->Write(process->middleHigh->lastSeenPosition);
    writer->Write(process->middleHigh->equippedWeight);
    writer->Write(process->middleHigh->currentFurnitureMarkerID);
    writer->Write(process->middleHigh->doneOnce);
    writer->Write(process->middleHigh->pickPocketed);
    writer->Write(process->middleHigh->doneClothesChange);
    writer->Write(process->middleHigh->pursueTimer);
    writer->Write(process->middleHigh->summonedCreature);
    writer->Write(process->middleHigh->animActionSuccess);
    writer->Write(process->middleHigh->reservationSlot);
    writer->Write(process->middleHigh->aimingTarget);
    writer->Write(process->middleHigh->packageIdleNumber);
    writer->Write(process->middleHigh->packageIdleTimer);
    writer->Write(process->middleHigh->playedBeginIdles);
    writer->Write(process->middleHigh->playedEndIdles);
    writer->Write(process->middleHigh->pickPackIdle);
    FUN_140d09aa0(writer, process->middleHigh->lastIdlePlayed, false);
    FUN_140d09aa0(writer, process->middleHigh->currentIdle, false);
    const uint32_t commandingActorHandle = process->middleHigh->commandingActor;
    FUN_14001e1d0(writer, &commandingActorHandle, false);
    const uint32_t currentFurnitureHandle = process->middleHigh->currentFurniture;
    FUN_140009fb0(writer, &currentFurnitureHandle, false);
    FUN_140d09aa0(writer, process->middleHigh->furnitureIdle, false);
    writer->Write(process->middleHigh->actorMountPosition);
    writer->Write(process->middleHigh->furniturePathPoint);
    writer->Write(process->middleHigh->furnitureAngle);
    writer->Write(process->middleHigh->furnitureEntryFootstepDeltaTarget);
    writer->Write(process->middleHigh->furnitureEntryLeftFootFirst);
    writer->Write(process->middleHigh->queuedInstantInteractionAnimation);
    writer->Write(process->middleHigh->quickPlacement);
    writer->Write(process->middleHigh->animGraphEventTimeout);
    const uint32_t deadCount = (&process->middleHigh->deadDetectList) ? process->middleHigh->deadDetectList.size : 0;
    FUN_140d09c70(writer, deadCount);
    for (uint32_t i = 0; i < deadCount; ++i) {
        OwnedReference* resolved = ResolveActor(process->middleHigh->deadDetectList.Items()[i]);
        FUN_140d09aa0(writer, resolved, false);
        if (resolved) {
            OwnedReference::HandleReference& handleRef = resolved->handle;
            if (((_InterlockedExchangeAdd(&handleRef.refCount,-1) - 1) & 0x3ff) == 0)
                handleRef.DeleteThis();
        }
    }
    FUN_140e21c20(&process->middleHigh->runOncePackage, writer);
    FUN_140c6add0(&process->middleHigh->activeEffects, writer);
    FUN_140d09aa0(writer, process->middleHigh->currentPackageSpell, false);
    const uint32_t queueOffset = FUN_140d09c10(writer);
    const uint32_t queued = FUN_140e85380(process->middleHigh->listItemstoEquipUnequip, writer);
    FUN_140d09d80(writer, queued, queueOffset);
    writer->Write(process->middleHigh->bleedoutRate);
    writer->Write(process->middleHigh->bleedoutTimer);
    writer->Write(process->middleHigh->bleedoutMaxHealth);
    {
        OwnedReference* resolved = ResolveActor(process->middleHigh->bleedoutAttacker);
        FUN_140d09aa0(writer, resolved, false);
        if (resolved) {
            OwnedReference::HandleReference& handleRef = resolved->handle;
            if (((_InterlockedExchangeAdd(&handleRef.refCount,-1) - 1) & 0x3ff) == 0)
                handleRef.DeleteThis();
        }
    }
    FUN_140d09eb0(writer, &process->middleHigh->wardState, 4, 4, false);
    writer->Write(process->middleHigh->maxWardPower);
    writer->Write(process->middleHigh->soulTrapped);
    writer->Write(process->middleHigh->deferredKill);
    writer->Write(process->middleHigh->doNoDamage);
    writer->Write(process->middleHigh->preventCombat);
    writer->Write(process->middleHigh->dyingFromBleedout);
    writer->Write(process->middleHigh->eating);
    writer->Write(process->middleHigh->fleeing);
    writer->Write(process->middleHigh->hostileGuard);
    writer->Write(process->middleHigh->furnitureAnimationPlayed);
    writer->Write(process->middleHigh->occupiedFurnitureMarkerID);
    {
        const uint32_t handle = process->middleHigh->occupiedFurniture;
        OwnedReference* reference = 0;
        FUN_14000ab60(&handle, &reference);
        OwnedReference* resolved = reference;
        FUN_140d09aa0(writer, resolved, false);
        if (resolved) {
            OwnedReference::HandleReference& handleRef = resolved->handle;
            if (((_InterlockedExchangeAdd(&handleRef.refCount,-1) - 1) & 0x3ff) == 0)
                handleRef.DeleteThis();
        }
    }
    writer->Write(process->middleHigh->weaponCullCounter);
    writer->Write(process->middleHigh->animWeaponCull);
    int8_t archetypeChangeType = process->middleHigh->archetypeChangeType;
    writer->SaveData(archetypeChangeType);
    writer->Write(process->middleHigh->avoidPlayer);
    const uint32_t equipped = (&process->middleHigh->equippedItems) ? process->middleHigh->equippedItems.size : 0;
    FUN_140d09c70(writer, equipped);
    for (uint32_t i = 0; i < equipped; ++i)
        FUN_140e6e810(&process->middleHigh->equippedItems.Items()[i], writer);
    writer->Write(process->middleHigh->rotation);
    writer->Write(process->middleHigh->rotationSpeed);
    writer->Write(process->middleHigh->desiredSpeed);
    writer->Write(process->middleHigh->animationSpeed);
    writer->Write(process->middleHigh->usingPathingFaceTargetWhileTrackingOutOfRange);
    FUN_140e8f180(&process->middleHigh->rangeWaypointIdleTimer, writer);
    if (process->high) {
        writer->Write(process->high->greetingFlag);
        writer->Write(process->high->continuingPackageforPC);
        writer->Write(process->high->activateAnim);
        writer->Write(process->high->lastDetection);
        writer->Write(process->high->packageEvalTimer);
        writer->Write(process->high->soundDelay);
        writer->Write(process->high->greetingTimer);
        writer->Write(process->high->idleTimer);
        writer->Write(process->high->detectGreetTimer);
        writer->Write(process->high->awarePlayerTimer);
        writer->Write(process->high->detectListTimer);
        writer->Write(process->high->useItemTimer);
        writer->Write(process->high->idleChatterTimer);
        writer->Write(process->high->weaponAlertDrawn);
        writer->Write(process->high->rightWeaponLastPos);
        writer->Write(process->high->leftWeaponLastPos);
        FUN_140d09eb0(writer, &process->high->fadeState, 4, 4, false);
        writer->Write(process->high->fadeAlpha);
        writer->Write(process->high->breathTimer);
        writer->Write(process->high->talkTimer);
        writer->Write(process->high->scriptPackageEndTime);
        writer->Write(process->high->stop);
        writer->Write(process->high->numberGuardsPursuing);
        writer->Write(process->high->unequippedArmorToSwim);
        writer->Write(process->high->reEquipArmorTimer);
        writer->Write(process->high->forceRotate);
        writer->Write(process->high->detectionModifier);
        writer->Write(process->high->detectionModifierTimer);
        writer->Write(process->high->checkDeadTalk);
        writer->Write(process->high->lipTime);
        writer->Write(process->high->delayTimer);
        writer->Write(process->high->distanceMoved);
        writer->Write(process->high->turnTime);
        writer->Write(process->high->lastTurn);
        writer->Write(process->high->lastTurnDir);
        writer->Write(process->high->evaluateAcquireTimer);
        writer->Write(process->high->voiceTimer);
        writer->Write(process->high->lastTurnDir);
        writer->Write(process->high->lastTurnDir);
        writer->Write(process->high->detectionCounter);
        writer->Write(process->high->takeBackTimer);
        writer->Write(process->high->processGreetSayTo);
        writer->Write(process->high->maxAlpha);
        writer->Write(process->high->checkToTalkTimer);
        writer->Write(process->high->headTrackTargetTimer);
        writer->Write(process->high->prevTailPitchChange);
        writer->Write(process->high->plantedExplosive);
        writer->Write(process->high->approachingAutoTeleportDoor);
        writer->Write(process->high->arrested);
        writer->Write(process->high->avoidWaitTimer);
        writer->Write(process->high->hiding);
        writer->Write(process->high->isDoingSayTo);
        writer->Write(process->high->clearTalkToListTimer);
        bool blipqueued = false;
        writer->SaveData(blipqueued);
        bool bhasLipSyncAnim = process->high->lipSynchAnim != 0;
        writer->SaveData(bhasLipSyncAnim);
        const uint32_t greetActorHandle = process->high->greetActor;
        FUN_140009fb0(writer, &greetActorHandle, false);
        FUN_140d09aa0(writer, process->high->teleportFadeRef, false);
        const uint32_t lastTargetHandle = process->high->lastTarget;
        FUN_140009fb0(writer, &lastTargetHandle, false);
        const uint32_t dialogTargetHandle = process->high->dialogTarget;
        FUN_14001e1d0(writer, &dialogTargetHandle, false);
        FUN_140d09aa0(writer, process->high->idleToPlay, false);
        const uint32_t idleTargetHandle = process->high->idleTarget;
        FUN_140009fb0(writer, &idleTargetHandle, false);
        const uint32_t pathLookAtTargetHandle = process->high->pathLookAtTarget;
        FUN_140009fb0(writer, &pathLookAtTargetHandle, false);
        for (unsigned i = 0; i < 6; ++i) {
            const uint32_t handle = process->high->headTrackingTargets[i];
            FUN_140009fb0(writer, &handle, false);
            writer->Write(process->high->headTrackingTargetFlags[i]);
        }
        bool hasGreeting = process->high->greetTopic != 0;
        writer->SaveData(hasGreeting);
        if (hasGreeting)
            FUN_140ca0e60(process->high->greetTopic, writer);
        const uint32_t areaOffset = FUN_140d09c10(writer);
        for (AvoidArea* area = process->high->avoidAreas; area; area = area->next)
            FUN_140e61800(area, writer);
        FUN_140d09d80(writer, 0, areaOffset);
        bool hasDetectionEvent = process->high->actorsGeneratedDetectionEvent != 0;
        writer->SaveData(hasDetectionEvent);
        if (hasDetectionEvent)
            FUN_140e619c0(process->high->actorsGeneratedDetectionEvent, writer);
        uint8_t ucversion = writer->version;
        writer->SaveData(ucversion);
        const uint32_t dataOffset = FUN_140d09c10(writer);
        const uint32_t dataStart = writer->position;
        FUN_140e79f30(process, writer);
        FUN_140d09d80(writer, writer->position - dataStart, dataOffset);
        writer->Write(process->high->dualCasting);
        const uint32_t greetings = (&process->high->queueofGreetingsArray) ? process->high->queueofGreetingsArray.size : 0;
        FUN_140d09c70(writer, greetings);
        for (uint32_t i = 0; i < greetings; ++i)
            FUN_140e62660(process->high->queueofGreetingsArray.Items()[i], writer);
        const uint32_t known = (&process->high->knowledgeArray) ? process->high->knowledgeArray.size : 0;
        FUN_140d09c70(writer, known);
        for (uint32_t i = 0; i < known; ++i) {
            const KnowledgeEntry& entry = process->high->knowledgeArray.Items()[i];
            FUN_140d09a20(writer, entry.formID, false);
            FUN_140f5d8a0(entry.knowledge, writer);
        }
        FUN_140d09eb0(writer, &process->high->voiceState, 4, 4, false);
        FUN_140d09aa0(writer, process->high->currentShout, false);
        FUN_140d09eb0(writer, &process->high->currentShoutVariation, 4, 4, false);
        writer->Write(process->high->voiceTimeElapsed);
        writer->Write(process->high->voiceRecoveryTime);
        writer->Write(process->high->healthRegenDelay);
        writer->Write(process->high->conditionRegenDelay);
        writer->Write(process->high->staminaRegenDelay);
        writer->Write(process->high->apRegenDelay);
        writer->Write(process->high->radsRegenDelay);
        writer->Write(process->high->stopShoutAudioManually);
        writer->Write(process->high->exclusiveTimer);
        FUN_140d09eb0(writer, &process->high->bumped, 4, 4, false);
        FUN_140e8f180(&process->high->bumpTimer, writer);
        FUN_140e8f180(&process->high->bumpReactionTimer, writer);
        FUN_140d09aa0(writer, process->high->commandPackage, false);
        const uint32_t lastExtDoorActivatedHandle = process->high->lastExtDoorActivated;
        FUN_140009fb0(writer, &lastExtDoorActivatedHandle, false);
        FixedString* attackEvent;
        if (process->high->attackData) {
            attackEvent = &process->high->attackData->event;
        } else {
            if (!(DAT_1458d4178 & 1)) {
                DAT_1458d4178 |= 1;
                FUN_141b41d40(&DAT_1458d4170, "");
                FUN_142936bcc(&DAT_142b57d10);
            }
            attackEvent = &DAT_1458d4170;
        }
        FUN_140d09b30(writer, FUN_141b41fe0(attackEvent), false);
        void* actor = writer->GetActor();
        if (actor && FUN_140d7dd80(actor)) {
            writer->Write(true);
            writer->Write(process->high->pickNewIdle);
            FUN_140f90690(actor, writer);
            FUN_140f90cc0(actor, writer);
        } else {
            writer->Write(false);
        }
        writer->Write(process->high->speakingDeathLine);
        writer->Write(process->high->fistsDrawn);
        writer->Write(process->high->freezeGraphLocomotionChannels);
        writer->Write(process->high->freezeGraphLocomotionEvents);
        writer->Write(process->high->lastGraphAllowRotation);
        writer->Write(process->high->lastGraphDriven);
        writer->Write(process->high->dyingTimer);
        writer->Write(process->high->activateDoor);
        writer->Write(process->high->inCommandState);
        writer->Write(process->high->randomEventID);
        FUN_140e62370(&process->high->myReanimateData, writer);
        FUN_140e8f060(&process->high->updateDetectionTimer, writer);
        writer->Write(process->high->startedDialogue);
        writer->Write(process->middleHigh->stopIdleFailed);
        FUN_140d09a20(writer, process->high->activateTopicID, false);
        writer->Write(process->high->forceGreeting);
        writer->Write(process->high->queuedActivation);
        writer->Write(process->high->lightLevel);
        FUN_140e8f180(&process->high->lightLevelTimeStamp, writer);
        writer->Write(process->high->startingAggroRadius);
        writer->Write(process->high->procedureDoesEquip);
        FUN_140e8f060(&process->high->gunState.updateTimer, writer);
        FUN_140e8f180(&process->high->gunState.changedTime, writer);
        writer->Write(process->high->tracerCounter);
        writer->Write(process->high->movementOutput.movementSpeed);
        FUN_140d09fd0(writer, &process->high->movementOutput.movementRotation, 16, false);
        FUN_140d09fd0(writer, &process->high->movementOutput.rotationSpeed, 16, false);
        writer->Write(process->high->movementOutput.velocity);
        writer->Write(process->high->movementOutput.angularVelocity);
        FUN_140d09aa0(writer, process->high->lastCrippleValue, false);
        FUN_140d09aa0(writer, process->high->outputModel, false);
        writer->Write(process->high->doingCommand);
        FUN_140d09aa0(writer, process->high->retrieveTarget, false);
        FUN_140d09eb0(writer, &process->high->commandType, 4, 4, false);
        writer->Write(process->high->pCapLineFired);
        writer->Write(process->high->pCapVoiceFailsafeTimer);
        writer->Write(process->high->inWorkShopCommandState);
        writer->Write(process->high->tryTalkIdleTimer);
        writer->Write(process->high->tryTalk);
        writer->Write(process->high->processingForceEquip);
        writer->Write(process->high->pCapLinePlaying);
        const uint32_t queuedDialogueTargetHandle = process->high->queuedDialogueTarget;
        FUN_14001e1d0(writer, &queuedDialogueTargetHandle, false);
        writer->Write(process->high->donotInterruptAnimation);
        writer->Write(process->high->dialogueInterruptQueued);
        writer->Write(process->high->pCapLineFailed);
        writer->Write(process->high->itemEquipQueued);
    }

    writer->Write(process->middleHigh->scriptDeferredKill);
    writer->Write(process->middleHigh->lookAt);
    writer->Write(process->middleHigh->lookAtLocation);
}
}   // namespace f4m_140e3d1c0
