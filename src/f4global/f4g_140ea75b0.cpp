#define NIPOINT3_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSSimpleList.h"
template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
template <class T> class BSTValueRequestEvent;
template <class T> struct BSTOptional {
    T value;
    bool engaged;
};
class Actor;
template <unsigned int IndexBits, unsigned int GenerationBits>
class BSUntypedPointerHandle {
public:
    uint32_t nativeHandle;
};

template <class T, class Storage = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : storage(other.storage) {}
    Storage storage;
};
class PlayerAutoAimActorEvent {
public:
    typedef BSPointerHandle<Actor> value_type;
};
template <class Event> class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    BSTOptional<typename Event::value_type> optionalValue;
    BSSpinLock dataLock;
};
typedef BSTValueEventSource<PlayerAutoAimActorEvent> PlayerAutoAimEventSource;
static_assert(offsetof(PlayerAutoAimEventSource, optionalValue) == 8, "event payload");
static_assert(offsetof(PlayerAutoAimEventSource, dataLock) == 0x10, "event lock");

#include <intrin.h>
#include <string.h>

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
static_assert(sizeof(NiPoint3A) == 16, "aligned point");
class BGSSaveGameBuffer;
class AITimeStamp {
public:
    void SaveGame(BGSSaveGameBuffer*) const;
    float hours;
};

struct VelocitySample { NiPoint3 velocity; AITimeStamp time; };
struct VelocityHistory { BSTArrayHeapAllocator heap; BSTArrayBase base; };
class TESWorldSpace;
class TESObjectCELL;
class TESObjectREFR;
class DoorTeleportData;
struct PLAYER_TARGET_LOC {
    void SaveData(BGSSaveFormBuffer*) const;
    TESWorldSpace *world;
    TESObjectCELL *interior;
    DoorTeleportData *transitionTel;
    NiPoint3 location, angle;
    TESObjectREFR *walkThroughDoor;
    void (*arrivalFunc)(void *);
    void *arrivalFuncData;
    uint32_t furnitureRef, fastTravelMarker;
    float fastTravelDist;
    bool resetWeather, allowAutoSave, preventLoadMenu, skyTransition, isValid;
};
static_assert(sizeof(PLAYER_TARGET_LOC) == 0x60, "queued target");

class BSHandleRefObject : public NiRefObject {
public:
    void AddRef() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    uint32_t HandleIndex() const { return m_uiRefCount >> 11; }
    void Release() {
        if (((_InterlockedExchangeAdd(reinterpret_cast<long*>(&m_uiRefCount), -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};
class TESObjectCELL;
class TESBoundObject;
class ExtraDataList;
class BGSInventoryList;
struct LOADED_REF_DATA;
struct OBJ_REFR {
    NiPoint3A angle;
    NiPoint3A location;
    TESBoundObject* objectReference;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint8_t animationAndEventInterfaces[0x88];
    TESObjectCELL* parentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* loadedData;
    BGSInventoryList* inventoryList;
    ExtraDataList* extraList;
    uint16_t refScale;
    int8_t modelState;
    bool predestroyed;
    const NiPoint3& GetPosition() const { return data.location; }
    TESWorldSpace* GetWorldspace();
    void SaveInventory(BGSSaveFormBuffer*);
};
static_assert(sizeof(TESObjectREFR) == 0x110 && offsetof(TESObjectREFR, data) == 0xc0, "reference data");
class TESNPC;
enum SEX : int32_t;
class Actor : public TESObjectREFR {
public:
    virtual void SaveGame(BGSSaveFormBuffer*) override;
    TESNPC* GetNPC() const;
    SEX GetSex() const;
};

template <class T> class NiPointer {
public:
    NiPointer() : object(nullptr) {}
    ~NiPointer() { if (object) object->Release(); }
    NiPointer& operator=(T* newObject) {
        T* oldObject = object;
        if (oldObject != newObject) {
            if (newObject)
                newObject->AddRef();
            object = newObject;
            if (oldObject)
                oldObject->Release();
        }
        return *this;
    }
    T* operator->() const { return object; }
    T* get() const { return object; }

private:
    T* object;
};

class HandleManager;
// One slot of the handle table: the age and in-use bits of its handle, and the object.
struct HandleEntry {
    enum { IndexMask = 0x1FFFFF, AgeMask = 0x3E00000, InUse = 0x4000000 };
    uint32_t bits;
    BSHandleRefObject* object;
};
extern HandleEntry DAT_1438cd030[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& result) {
        const uint32_t bits = handle.storage.nativeHandle;
        if (bits != 0) {
            const uint32_t index = bits & HandleEntry::IndexMask;
            const uint32_t age = bits & HandleEntry::AgeMask;
            const HandleEntry& entry = DAT_1438cd030[index];
            result = static_cast<T*>(entry.object);
            if (!(entry.bits & HandleEntry::InUse) || (entry.bits & HandleEntry::AgeMask) != age
                || result->HandleIndex() != index) {
                handle.storage.nativeHandle = 0;
                result = 0;
            }
        } else {
            result = 0;
        }
        return result.get() != 0;
    }
};

namespace BGSCharacterTint {
    namespace Template { class Groups; }
    class Entries : public BSTArrayHeapAllocator, public BSTArrayBase {
    public:
        void SaveGame(const Template::Groups&, BGSSaveFormBuffer*) const;
    };
}

class TESRace : public TESForm {
public:
    struct FaceRelatedData { BGSCharacterTint::Template::Groups* tintingTemplate; };
    uint8_t raceComponentsAndMorphData[0x678];
    FaceRelatedData* faceRelatedData[2];
};
class TESNPC {
public:
    SEX GetSex();
    uint8_t actorBaseFields[0x268];
    TESRace* race;
};
struct Crime { uint32_t id, type; };
class TESFaction;
struct CrimeGoldStruct { uint32_t violent, nonViolent, totalNonViolentAccumulated, totalViolentAccumulated; };
struct CrimeEntry { const TESFaction* faction; CrimeGoldStruct gold; CrimeEntry* next; };
struct StolenItemValueStruct { uint32_t stolenItemValueNoCrime, stolenItemValueCrime; };
struct StolenEntry { const TESFaction* faction; StolenItemValueStruct value; StolenEntry* next; };
struct SayOnceTimeStampStruct { uint32_t date; float hour; };
struct SpeechEntry { uint32_t formID; SayOnceTimeStampStruct stamp; SpeechEntry* next; };
static_assert(sizeof(SpeechEntry) == 0x18 && offsetof(SpeechEntry, next) == 0x10, "speech map slot");
static_assert(offsetof(SpeechEntry, stamp) == 4, "speech timestamp");
struct FriendshipFactionsStruct { uint16_t friendCounts[4]; };
struct FactionEntry { const TESFaction* faction; FriendshipFactionsStruct value; FactionEntry* next; };
class BGSQuestObjective;
struct BGSInstancedQuestObjective {
    void SaveGame(BGSSaveFormBuffer*) const;
    BGSQuestObjective* objective;
    uint32_t instanceID;
    int32_t state;
};
typedef BGSInstancedQuestObjective Objective;
class EquippedItem {
public:
    void SaveGame(BGSSaveFormBuffer*) const;
    uint8_t equipmentData[0x28];
};
struct Terminal { uint32_t handle; float time; };
class TESQuestStageItem;
class TESQuest : public TESForm {
public:
    uint16_t GetStageIndexForStageItem(TESQuestStageItem*);
};
class TESQuestStageItem {
public:
    uint8_t stageState[0x15];
    uint8_t flags;
    TESQuest* quest;
};
typedef BSSimpleList<TESQuestStageItem*> QuestLog;
class IteratorBase {
public:
    ~IteratorBase() {}
};
template<class T> class ArrayIterator : public IteratorBase {
public:
    ArrayIterator(T* item) : current(item) {}
    T& operator*() const { return *current; }
    ArrayIterator& operator++() { ++current; return *this; }
    bool operator!=(const ArrayIterator& other) const { return current != other.current; }

private:
    T* current;
};
template<class T> struct PlayerArray {
    BSTArrayHeapAllocator heap; BSTArrayBase base;
    T* data() const { return static_cast<T*>(heap.data); }
    ArrayIterator<T> begin() const { return ArrayIterator<T>(base.size == 0 ? 0 : data()); }
    ArrayIterator<T> end() const { return ArrayIterator<T>(base.size == 0 ? 0 : data() + base.size); }
    template<class F> void ForEach(const F& visitor) {
        for (ArrayIterator<T> it = begin(), last = end(); it != last; ++it) {
            if (visitor(*it) != 1)
                break;
        }
    }
};
struct SaveVisitor;
template<class T> struct ScatterTable {
    void FUN_140ed0180(const SaveVisitor& visitor);
    void FUN_140ed00e0(const SaveVisitor& visitor);
    uint32_t allocationFlags, capacity, freeCount, freeHint;
    const void* sentinel;
    void* allocation;
    T* entries;
    uint32_t size() const { return capacity - freeCount; }
    struct Iterator {
        T* current;
        T* limit;
        void advance() {
            do {
                ++current;
            } while (current < limit && !current->next);
        }
    };
    T* end() const { return entries ? entries + capacity : 0; }
    Iterator beginOccupied() const {
        Iterator result;
        result.current = 0;
        result.limit = 0;
        if (entries) {
            result.current = entries;
            result.limit = entries + capacity;
            bool done = false;
            while (!done) {
                if (result.current >= result.limit || result.current->next)
                    done = true;
                else
                    ++result.current;
            }
        }
        return result;
    }
    template<class F>
    void ForEach(const F& visitor) const {
        Iterator it = beginOccupied();
        T* const last = end();
        int result = 1;
        for (; it.current != last && result == 1; it.advance())
            result = visitor(it.current);
    }
};
struct PlayerAction { float time; BSPointerHandle<TESObjectREFR> target; int32_t previous; };
struct MapHeader { void* allocator; };
template<class T> struct PlayerMap : public MapHeader, public ScatterTable<T> {};
class PlayerCharacter : public Actor {
public:
    virtual void SaveGame(BGSSaveFormBuffer *);
    uint32_t GetCombatGroupID() const { if (combatGroup) return *combatGroup; return 0; }
    uint8_t actorBaseData[0x308];
    TESRace* actorRace;
    uint8_t actorToDisplayOnHUDLockData[0x218];
    PlayerMap<CrimeEntry> crimeGoldMap;
    PlayerMap<StolenEntry> stolenItemValueMap;
    uint8_t coverDataData[0x2c];
    BSPointerHandle<TESObjectREFR> commandWaitMarker;
    PlayerMap<FactionEntry> factionOwnerFriendsMap;
    uint8_t lastKnownGoodPositionData[0x18];
    NiPoint3A lastKnownGoodNavmeshPosition;
    uint8_t bulletAutoAimData[0xc];
    NiPoint3 cachedVelocity;
    uint8_t currentMapMarkersData[0x18];
    VelocityHistory velocityArray;
    uint8_t runesCastData[0x60];
    QuestLog questLog;
    PlayerArray<Objective> objectives;
    uint8_t questTargetsData[0x30];
    PlayerMap<SpeechEntry> currentSayOnceInfosMap;
    PlayerMap<SpeechEntry> currentSpeechRepeatMap;
    uint8_t droppedRefListData[0x30];
    void* cachedWorldspace;
    NiPoint3 exteriorPosition;
    uint8_t pipboyAnimSubGraphData[0x84];
    PLAYER_TARGET_LOC queuedFlightLoc;
    NiPoint3A flightGridCenter;
    uint8_t flightMountPathingSolutionData[0x18];
    PlayerArray<uint32_t> rumorTopicInfoList;
    uint32_t testChallangeInfoID;
    uint8_t closestConversationAlignmentData[0x4];
    void* closestConversation;
    void* aiConversationRunning;
    int32_t numberofStealWarnings;
    float stealWarningTimer;
    int32_t numberofPickpocketWarnings;
    float pickPocketWarningTimer;
    AITimeStamp warnToLeaveTimeStamp;
    uint8_t usingTeleportDoorTimeStampData[0xc];
    void* currentPrisonFaction;
    uint32_t jailSentence;
    uint8_t autoAimDebugSphereData[0x1c];
    int32_t vampireFeedDetection;
    uint8_t mapMarkerIteratorData[0x8];
    BSPointerHandle<TESObjectREFR> loopingActivateRef;
    uint8_t dialogueCameraLastSceneIDData[0x4];
    PlayerAction playerActionObjects[15];
    int32_t mostRecentAction;
    BSPointerHandle<Actor> actorDoingPlayerCommand;
    uint8_t playerCurrentCommandTypeData[0x3c];
    BSPointerHandle<TESObjectREFR> grabbedObject;
    float grabObjectWeight;
    float grabDistance;
    uint8_t secondsToSleepPerUpdateData[0x4];
    uint32_t sleepSeconds;
    uint8_t firstPersonBipedAnimData[0x20];
    float eyeHeight;
    float greetTimer;
    uint8_t encumberedTimerData[0x4];
    float powerAttackTimer;
    uint8_t autoReloadTimerData[0x8];
    int32_t hourstosleep;
    int32_t amountStolenSold;
    uint8_t valueStolenData[0x4];
    BSPointerHandle<Actor> lastRiddenMount;
    BSPointerHandle<Actor> lightTarget;
    uint8_t sortActorDistanceTimerData[0x4];
    float sitHeadingDelta;
    BSPointerHandle<TESObjectREFR> playerMapMarker;
    uint8_t playerMarkerPathData[0x8];
    uint32_t skillTrainingsThisLevel;
    uint8_t defaultClassAlignmentData[0x4];
    void* defaultClass;
    uint32_t crimeCounts[7];
    uint8_t pendingPoisonData[0x14];
    int64_t totalPlayingTime;
    uint32_t characterSeed;
    uint8_t lastKnownGoodLocationData[0x1c];
    void* pipboyLight;
    uint8_t niPipboyLightData[0x10];
    PlayerAutoAimEventSource autoAimActor;
    uint8_t homingTargetData[0x10];
    uint32_t* combatGroup;
    uint8_t actorsToDisplayOnTheHUDData[0x18];
    PlayerArray<EquippedItem> lastOneHandItems;
    uint8_t teammateCountData[0x4];
    float combatTimer;
    float yieldTimer;
    uint8_t chaseTimerData[0x14];
    AITimeStamp cachedVelocityTimeStamp;
    float telekinesisDistance;
    float commandTimer;
    uint8_t dialogueCameraChangeRateData[0x4];
    float fireWeaponEventTimer;
    uint8_t animationObjectActionData[0x4];
    int32_t grabType;
    uint8_t assumedIdentityData[0x4];
    int8_t murder;
    uint8_t perkCount;
    int8_t byCharGenFlag;
    uint8_t resistArrestCrimeAlignmentData[0x5];
    Crime* resistArrestCrime;
    BGSCharacterTint::Entries* tintingData;
    void* complexion;
    TESRace* charGenRace;
    uint8_t currentAlchemyEffectData[0x10];
    void* commandTarget;
    uint8_t walkThroughDoorData[0x18];
    float vatsCriticalCharge;
    uint32_t vatsCriticalCount;
    uint32_t maxVATSCriticalCount;
    float timeBlendingOutFirstPersonOffset;
    uint8_t lastMagnetismActorData[0x10];
    BSPointerHandle<TESObjectREFR> workstationBeingLeft;
    BSPointerHandle<Actor> actorLeavingWorkstation;
    void* allowDialogueCameraScene;
    BSPointerHandle<Actor> helloActor;
    uint8_t weaponAmmoRefAlignmentData[0x4];
    void* weaponAmmoRef;
    uint8_t equippingAmmoCountData[0x8];
    BSPointerHandle<TESObjectREFR> lastUsedPowerArmor;
    uint8_t lastUsedPowerArmorMarkerPathData[0xc];
    void* lastUsedThrownWeapon;
    uint8_t powerArmorInteriorSoundHandleData[0x8];
    PlayerArray<Terminal> lockedTerminals;
    uint8_t boneMapping1stTo3rdData[0x2c];
    int8_t queuedSwitch;
    uint8_t charGenHUDModeAlignmentData[0x3];
    uint32_t charGenHUDMode;
    bool insideMemoryHUDMode : 1;
    bool xpSyncedWithHUDNotification : 1;
    bool travelUseDoor : 1;
    bool transporting : 1;
    bool overAutoAimTarget : 1;
    bool showQuestItemsInInventory : 1;
    bool hostileDetection : 1;
    bool escaping : 1;
    bool forceQuestTargetRepath : 1;
    bool speaking : 1;
    bool isSleeping : 1;
    bool actorinSneakRange : 1;
    bool greetingPlayer : 1;
    bool beenAttacked : 1;
    bool allowEGMCacheClear : 1;
    bool aiControlledToPos : 1;
    bool aiControlledFromPos : 1;
    bool aiControlledPackage : 1;
    bool returnToLastKnownGoodPosition : 1;
    bool beingChased : 1;
    bool is3rdPersonModelShown : 1;
    bool hideFirstPersonGeometry : 1;
    bool insufficientChargeMessageShownL : 1;
    bool insufficientChargeMessageShownR : 1;
    bool target3DDistant : 1;
    bool playerInCombat : 1;
    bool attemptedYieldInCurrentCombat : 1;
    bool currentAlchemyIsPoison : 1;
    bool positioning : 1;
    bool crimeReporting : 1;
    bool healthTutorialShown : 1;
    bool magickaTutorialShown : 1;
    bool staminaTutorialShown : 1;
    bool goToJailQueued : 1;
    bool doorAutosaveQueued : 1;
    bool sprintToggled : 1;
    bool useHighSpeedLoading : 1;
    bool sceneActionActive : 1;
    bool sayingHello : 1;
    bool disabledRadio : 1;
    bool updateAutoAimActor : 1;
    bool autoReload : 1;
    bool usingScopeWithOverlay : 1;
    bool steadyingWeapon : 1;
    bool speechChallengeReward : 1;
    bool blendOutFirstPersonOffset : 1;
    bool dialogueCameraConsiderResume : 1;
    bool shouldFollowerSupressIdleChatter : 1;
    bool idleChatter : 1;
    bool switchingPerspectives : 1;
    bool onElevator : 1;
    bool sayCommandResponse : 1;
    bool inLooksMenu : 1;
    bool playingTimeFrozen : 1;
    bool everModded : 1;
};
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    virtual TESForm* GetForm();
    virtual TESObjectREFR* GetReference();
    virtual Actor* GetActor();
    uint8_t* data;
    uint32_t capacity, position;

    void SaveDataEndian(const void*, uint32_t, uint32_t, uint32_t);
    void SaveData(const NiPoint3A*, uint32_t, uint32_t);
    void SaveFormID(const TESForm*, uint32_t);
    void SaveFormID(uint32_t, uint32_t);
    uint32_t StartVariableSizedValue();
    void SaveVariableSizedValue(uint32_t);
    void SaveVariableSizedValue(uint32_t, uint32_t);

protected:
    void ExpandBuffer(uint32_t);

public:

    template<class T>
    void SaveData(const T* apData, uint32_t auiCount = 1, uint32_t auiFlags = 0) {
        if (auiCount == 1) {
            const uint32_t end = position + sizeof(T);
            const T val = *apData;
            if (end > capacity)
                ExpandBuffer(end);
            *reinterpret_cast<T*>(data + position) = val;
            position = end;
        } else {
            SaveDataEndian(apData, auiCount * sizeof(T), sizeof(T), auiFlags);
        }
    }

    // The point is copied before a buffer expansion can invalidate the input.
    __forceinline void SavePoint(const NiPoint3& point) {
        const NiPoint3 copy(point.x, point.y, point.z);
        if (sizeof(NiPoint3) > 12) {
            SaveDataEndian(&copy, sizeof(NiPoint3), sizeof(float), 0);
            return;
        }
        const uint32_t end = position + sizeof(NiPoint3);
        if (end > capacity)
            ExpandBuffer(end);
        NiPoint3* target = reinterpret_cast<NiPoint3*>(data + position);
        target->x = point.x;
        target->y = point.y;
        target->z = point.z;
        position = end;
    }
    __forceinline void SaveData(const NiPoint3* point, uint32_t size, uint32_t flags) {
        if (size == sizeof(NiPoint3))
            SavePoint(NiPoint3(point->x, point->y, point->z));
        else
            SaveDataEndian(point, size, sizeof(float), flags);
    }
    void Write(const NiPoint3& input) {
        SaveData(&input, sizeof(NiPoint3), 0);
    }
    void Write(const bool& value) {
        SaveData(&value);
    }
    template<class T> void Write(const T& input) {
        SaveData(&input);
    }
    template<class T> void SaveFormID(BSPointerHandle<T> aHandle, uint32_t auiFlags = 0) {
        NiPointer<T> resolved;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle, resolved);
        SaveFormID(resolved.get(), auiFlags);
    }
};
class BGSSaveFormBuffer : public BGSSaveGameBuffer {};
inline void FUN_140d09aa0(BGSSaveGameBuffer* buffer, const void* form, uint32_t flags) {
    buffer->SaveFormID(static_cast<const TESForm*>(form), flags);
}
extern NiPoint3 DAT_145c08da0;
class PlayerRegionState {
public:
    void SaveGame(BGSSaveFormBuffer*);
};
extern "C" PlayerRegionState* DAT_1458d3300;

struct SaveVisitor {
    explicit SaveVisitor(BGSSaveFormBuffer*& target) : buffer(target) {}
    BGSSaveFormBuffer*& buffer;
};
float FUN_14082e030();
float GetCameraShakeCurrentTime();
class PlayerCamera {
public:
    void SaveGame(BGSSaveFormBuffer*);
};
extern "C" PlayerCamera* DAT_1458ceb28;
struct CrimeGoldVisitor {
    explicit CrimeGoldVisitor(BGSSaveFormBuffer*& target) : buffer(target) {}
    int FUN_140ec6260(const TESFaction* const& faction, const CrimeGoldStruct& gold) const;
    int operator()(const CrimeEntry* entry) const { return FUN_140ec6260(entry->faction, entry->gold); }
    BGSSaveFormBuffer*& buffer;
};
struct StolenItemVisitor {
    explicit StolenItemVisitor(BGSSaveFormBuffer*& target) : buffer(target) {}
    int operator()(const StolenEntry* entry) const {
        FUN_140d09aa0(buffer, entry->faction, 0);
        buffer->Write(entry->value.stolenItemValueNoCrime);
        buffer->Write(entry->value.stolenItemValueCrime);
        return 1;
    }
    BGSSaveFormBuffer*& buffer;
};
struct SayOnceVisitor {
    explicit SayOnceVisitor(BGSSaveFormBuffer*& target) : buffer(target) {}
    int operator()(const SpeechEntry* entry) const {
        buffer->SaveFormID(entry->formID, 0);
        buffer->Write(entry->stamp.date);
        buffer->Write(entry->stamp.hour);
        return 1;
    }
    BGSSaveFormBuffer*& buffer;
};
extern void* DAT_1458cee98;
uint16_t FUN_140f0b210(void*, uint32_t, Crime*);
void FUN_140c543c0(BGSSaveFormBuffer*);
namespace RadioManager {
    bool QPlayerRadioEnabled();
    float QCurrentPlayerFreq();
}
struct TerminalVisitor {
    explicit TerminalVisitor(BGSSaveFormBuffer*& target) : buffer(target) {}
    int FUN_140ec6690(Terminal& terminal) const;
    int operator()(Terminal& terminal) const { return FUN_140ec6690(terminal); }
    BGSSaveFormBuffer*& buffer;
};
class TESDataHandler {
public:
    bool CheckModsLoaded(bool);
};
extern "C" TESDataHandler* DAT_1458cf080;



static_assert(offsetof(TESNPC, race) == 0x268, "base race");
static_assert(offsetof(TESRace, faceRelatedData) == 0x698, "race face data");
static_assert(offsetof(BGSSaveGameBuffer, position) == 0x14 && sizeof(BGSSaveGameBuffer) == 0x18, "writer cursor");
static_assert(offsetof(PlayerCharacter, currentSayOnceInfosMap) == 0x820 && offsetof(PlayerCharacter, currentSpeechRepeatMap) == 0x850, "speech map owners");
static_assert(sizeof(CrimeEntry) == 0x20 && sizeof(StolenEntry) == 0x18 && sizeof(FactionEntry) == 0x18, "faction map slots");
static_assert(offsetof(PlayerCharacter, cachedVelocity) == 0x72C && offsetof(PlayerCharacter, exteriorPosition) == 0x8B8, "packed points");
static_assert(offsetof(PlayerCharacter, queuedFlightLoc) == 0x948 && offsetof(PlayerCharacter, flightGridCenter) == 0x9B0, "flight fields");
static_assert(offsetof(PlayerCharacter, sleepSeconds) == 0xB6C && offsetof(PlayerCharacter, autoAimActor) == 0xC50 && sizeof(PlayerAutoAimEventSource) == 0x18, "player scalar fields");
static_assert(offsetof(PlayerCharacter, lockedTerminals) == 0xDB0 && offsetof(PlayerCharacter, charGenHUDMode) == 0xDF8, "tail fields");
// src: PC_PDB_2019 0x140ea75b0
void PlayerCharacter::SaveGame(BGSSaveFormBuffer* buffer) {
    Actor::SaveGame(buffer);
    bool btemp;
    btemp = this->is3rdPersonModelShown;
    buffer->SaveData(&btemp);
    buffer->Write(this->sleepSeconds);
    btemp = this->actorinSneakRange;
    buffer->SaveData(&btemp);
    btemp = this->greetingPlayer;
    buffer->SaveData(&btemp);
    buffer->Write(this->greetTimer);
    buffer->Write(this->hourstosleep);
    buffer->Write(this->murder);
    buffer->Write(this->amountStolenSold);
    btemp = this->beenAttacked;
    buffer->SaveData(&btemp);
    NiPointer<TESObjectREFR> marker;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(this->playerMapMarker, marker);
    const NiPoint3& markerLocation = marker.get() ? marker.get()->GetPosition() : DAT_145c08da0;
    // Q14: Capture each marker coordinate before writing the heading, as the save format does.
    NiPoint3 markerPosition;
    markerPosition.x = markerLocation.x;
    markerPosition.y = markerLocation.y;
    markerPosition.z = markerLocation.z;
    buffer->Write(this->sitHeadingDelta);
    buffer->Write(markerPosition);
    buffer->Write(this->eyeHeight);
    buffer->Write(this->skillTrainingsThisLevel);
    btemp = this->isSleeping;
    buffer->SaveData(&btemp);
    buffer->Write(this->byCharGenFlag);
    buffer->Write(this->totalPlayingTime);
    btemp = this->beingChased;
    buffer->SaveData(&btemp);
    buffer->SaveDataEndian(&this->grabType, sizeof(this->grabType), sizeof(this->grabType), 0);
    buffer->Write(this->grabObjectWeight);
    buffer->Write(this->grabDistance);
    btemp = this->showQuestItemsInInventory;
    buffer->SaveData(&btemp);
    buffer->Write(this->characterSeed);
    buffer->Write(this->combatTimer);
    buffer->Write(this->yieldTimer);
    buffer->Write(this->numberofStealWarnings);
    buffer->Write(this->stealWarningTimer);
    buffer->Write(this->numberofPickpocketWarnings);
    buffer->Write(this->pickPocketWarningTimer);
    this->warnToLeaveTimeStamp.SaveGame(buffer);
    btemp = this->speaking;
    buffer->SaveData(&btemp);
    btemp = this->hostileDetection;
    buffer->SaveData(&btemp);
    buffer->Write(this->vampireFeedDetection);
    for (int i = 0; i < 7; ++i)
        buffer->Write(this->crimeCounts[i]);
    buffer->SaveData(&this->lastKnownGoodNavmeshPosition, sizeof(NiPoint3A), 0);
    buffer->Write(this->cachedVelocity);
    this->cachedVelocityTimeStamp.SaveGame(buffer);
    VelocityHistory* history = &this->velocityArray;
    uint32_t count = history ? this->velocityArray.base.size : 0;
    buffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i) {
        VelocitySample& sample = static_cast<VelocitySample*>(history->heap.data)[i];
        buffer->Write(sample.velocity);
        sample.time.SaveGame(buffer);
    }
    this->queuedFlightLoc.SaveData(buffer);
    void* location = 0;
    TESObjectREFR* markerPtr = marker.get();
    if (markerPtr) {
        location = markerPtr->GetWorldspace();
        if (!location) location = markerPtr->parentCell;
    }
    FUN_140d09aa0(buffer, this->defaultClass, 0);
    FUN_140d09aa0(buffer, location, 0);
    DAT_1458d3300->SaveGame(buffer);
    FUN_140d09aa0(buffer, this->closestConversation, 0);
    FUN_140d09aa0(buffer, this->aiConversationRunning, 0);
    buffer->SaveFormID(this->grabbedObject);
    buffer->SaveFormID(this->autoAimActor.optionalValue.value);

    uint32_t countOffset = buffer->StartVariableSizedValue();
    uint32_t actions = 0;
    int32_t action = this->mostRecentAction;
    while (action > 0 && action < 15) {
        ++actions;
        buffer->SaveDataEndian(&action, sizeof(action), sizeof(action), 0);
        buffer->Write(this->playerActionObjects[action].time);
        buffer->SaveFormID(this->playerActionObjects[action].target);
        action = this->playerActionObjects[action].previous;
    }
    buffer->SaveVariableSizedValue(actions, countOffset);
    uint32_t quests = 0;
    uint32_t questCountOffset = buffer->StartVariableSizedValue();
    for (QuestLog* link = &this->questLog; link; link = link->m_pkNext) {
        TESQuestStageItem* stage = link->m_item;
        if (stage) {
            TESQuest* quest = stage->quest;
            uint16_t index = quest->GetStageIndexForStageItem(stage);
            uint8_t flags = stage->flags;
            buffer->SaveFormID(quest, 0);
            buffer->Write(index);
            buffer->Write(flags);
            ++quests;
        }
    }
    buffer->SaveVariableSizedValue(quests, questCountOffset);
    PlayerArray<Objective>* objectives = &this->objectives;
    count = objectives ? this->objectives.base.size : 0;
    buffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        objectives->data()[i].SaveGame(buffer);
    uint32_t combatGroupID = GetCombatGroupID();
    buffer->Write(combatGroupID);
    float firstTime = FUN_14082e030();
    float secondTime = GetCameraShakeCurrentTime();
    buffer->Write(firstTime);
    buffer->Write(secondTime);
    DAT_1458ceb28->SaveGame(buffer);
    buffer->SaveVariableSizedValue(this->crimeGoldMap.size());
    this->crimeGoldMap.ForEach(CrimeGoldVisitor(buffer));
    buffer->SaveFormID(this->actorDoingPlayerCommand);
    buffer->Write(this->telekinesisDistance);
    buffer->SaveVariableSizedValue(this->stolenItemValueMap.size());
    this->stolenItemValueMap.ForEach(StolenItemVisitor(buffer));
    btemp = this->attemptedYieldInCurrentCombat;
    buffer->SaveData(&btemp);
    Crime* crime = this->resistArrestCrime;
    uint8_t crimeType = 0xff;
    if (crime) {
        crimeType = static_cast<uint8_t>(crime->type);
        uint16_t crimeIndex = FUN_140f0b210(DAT_1458cee98, crime->type, crime);
        buffer->Write(crimeType);
        buffer->Write(crimeIndex);
    } else {
        buffer->Write(crimeType);
    }
    FUN_140d09aa0(buffer, this->cachedWorldspace, 0);
    buffer->Write(this->exteriorPosition);
    buffer->SaveData(&this->flightGridCenter, sizeof(NiPoint3A), 0);
    buffer->Write(this->commandTimer);
    buffer->SaveFormID(this->lastRiddenMount);
    buffer->SaveFormID(this->commandWaitMarker);
    buffer->SaveFormID(this->lightTarget);
    TESRace* race = GetNPC()->race;
    FUN_140d09aa0(buffer, race, 0);
    if (this->charGenRace) race = this->charGenRace;
    FUN_140d09aa0(buffer, race, 0);
    FUN_140d09aa0(buffer, this->actorRace, 0);
    SEX sex = GetNPC()->GetSex();
    buffer->Write(sex);
    uint32_t zero = 0;
    const BGSCharacterTint::Template::Groups* faceTemplate = nullptr;
    if (this->tintingData && this->tintingData->size && race) {
        TESRace::FaceRelatedData* face = race->faceRelatedData[GetSex()];
        if (face) faceTemplate = face->tintingTemplate;
    }
    if (faceTemplate)
        this->tintingData->SaveGame(*faceTemplate, buffer);
    else
        buffer->SaveData(&zero);
    FUN_140d09aa0(buffer, this->complexion, 0);
    buffer->Write(this->jailSentence);
    FUN_140d09aa0(buffer, this->currentPrisonFaction, 0);
    buffer->SaveVariableSizedValue(this->factionOwnerFriendsMap.size());
    this->factionOwnerFriendsMap.FUN_140ed0180(SaveVisitor(buffer));
    buffer->Write(this->escaping);
    buffer->Write(this->crimeReporting);
    buffer->Write(this->hideFirstPersonGeometry);
    buffer->Write(this->aiControlledToPos);
    buffer->Write(this->aiControlledFromPos);
    buffer->Write(this->aiControlledPackage);
    FUN_140c543c0(buffer);
    PlayerArray<EquippedItem>* items = &this->lastOneHandItems;
    count = items ? this->lastOneHandItems.base.size : 0;
    buffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        items->data()[i].SaveGame(buffer);
    buffer->Write(this->perkCount);
    buffer->SaveVariableSizedValue(this->currentSayOnceInfosMap.size());
    this->currentSayOnceInfosMap.ForEach(SayOnceVisitor(buffer));
    buffer->Write(this->powerAttackTimer);
    buffer->Write(this->healthTutorialShown);
    buffer->Write(this->magickaTutorialShown);
    buffer->Write(this->staminaTutorialShown);
    buffer->Write(this->updateAutoAimActor);
    buffer->Write(this->autoReload);
    buffer->Write(this->usingScopeWithOverlay);
    buffer->Write(this->vatsCriticalCharge);
    buffer->Write(this->vatsCriticalCount);
    buffer->Write(this->maxVATSCriticalCount);
    uint32_t rumorCount = this->rumorTopicInfoList.base.size;
    buffer->SaveData(&rumorCount);
    if (rumorCount) {
        uint32_t i = 0;
        while (i < rumorCount) {
            const uint32_t index = i;
            buffer->SaveFormID(this->rumorTopicInfoList.data()[index], 0);
            i = index + 1;
        }
    }
    buffer->SaveFormID(this->testChallangeInfoID, 0);
    buffer->Write(this->speechChallengeReward);
    buffer->Write(this->timeBlendingOutFirstPersonOffset);
    buffer->Write(this->blendOutFirstPersonOffset);
    FUN_140d09aa0(buffer, this->commandTarget, 0);
    bool savedMode = RadioManager::QPlayerRadioEnabled();
    buffer->Write(savedMode);
    float savedTime = RadioManager::QCurrentPlayerFreq();
    buffer->Write(savedTime);
    bool hasLight = this->pipboyLight != 0;
    buffer->Write(hasLight);
    FUN_140d09aa0(buffer, this->allowDialogueCameraScene, 0);
    buffer->SaveFormID(this->actorLeavingWorkstation);
    buffer->SaveFormID(this->workstationBeingLeft);
    buffer->SaveFormID(this->loopingActivateRef);
    buffer->SaveFormID(this->helloActor);
    static_cast<TESObjectREFR*>(this->weaponAmmoRef)->SaveInventory(buffer);
    btemp = this->shouldFollowerSupressIdleChatter;
    buffer->SaveData(&btemp);
    buffer->Write(this->fireWeaponEventTimer);
    buffer->Write(this->idleChatter);
    buffer->SaveVariableSizedValue(this->currentSpeechRepeatMap.size());
    this->currentSpeechRepeatMap.FUN_140ed00e0(SaveVisitor(buffer));
    uint32_t lockedCount = this->lockedTerminals.base.size;
    buffer->SaveData(&lockedCount);
    this->lockedTerminals.ForEach(TerminalVisitor(buffer));
    buffer->SaveFormID(this->lastUsedPowerArmor);
    FUN_140d09aa0(buffer, this->lastUsedThrownWeapon, 0);
    buffer->Write(this->onElevator);
    buffer->Write(this->sayCommandResponse);
    int8_t queuedSwitchValue = this->queuedSwitch;
    buffer->Write(queuedSwitchValue);
    buffer->Write(this->charGenHUDMode);
    buffer->Write(this->insideMemoryHUDMode);
    bool everModded = DAT_1458cf080->CheckModsLoaded(true);
    this->everModded = everModded;
    buffer->Write(this->everModded);
}
