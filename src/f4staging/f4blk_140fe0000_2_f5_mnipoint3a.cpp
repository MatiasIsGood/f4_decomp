// src/f4staging/f4blk_140fe0000_2_f5_mnipoint3a.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiPoint3A.h"
#include "NiPointer.h"
#include "Setting.h"
#include <emmintrin.h>
#include <DirectXMath.h>
#include <math.h>
#include <new>

// @f4 0x140fe23e0
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace f4m_140fe23e0 {
#define NIPOINT3A_SPECIAL_MEMBERS

struct VATS;
struct TESObjectREFR;
struct Actor;
struct Projectile;
struct VATSCommand;
struct BGSAction;
struct BGSCameraPath;
struct BGSCameraShot;
struct BGSCameraPathManager;
struct VATSCameraContext;
struct BGSSoundDescriptorForm;
struct BGSSoundCategorySnapshot;
struct BSInputEnableManager;
struct BSTimer;
struct UI;
struct UIMessageQueue;
struct NiAVObject;
struct TESActionData;
struct FixedString;
struct WeaponInstance;
struct ProjectileImpact;
struct TESAmmo;
struct PlayerCamera;
struct TaskQueueInterface;
struct ImageSpaceModifierInstance;

struct RefHandle {
    unsigned value;
    RefHandle() : value(0) {}
    RefHandle& operator=(const RefHandle& o) { value = o.value; return *this; }
};

struct ActionInputData {
    union {
        float fData;
        int iData;
        unsigned int uiData;
    };
    ActionInputData(float f = 0.0f) : fData(f) {}
    ActionInputData(unsigned int u) : uiData(u) {}
    ActionInputData(int i) : iData(i) {}
    ActionInputData(bool b) : iData(b) {}
};

// src: PDB 1.10.155
struct __declspec(align(16)) VATSCommand {
    enum Action {
        AttackSighted = 4,
        Reload = 5,
        ToggleWeaponDrawn = 7,
        Action9 = 9,
        SightedEnter = 11,
        ActionCount = 12
    };

    long refs;
    Action action;
    RefHandle target;
    unsigned limb;
    NiAVObject* aimAt;
    unsigned char hitData[0xe8];
    void* meleeImpactEffect;
    float actionPointCost;
    float minActionTime;
    float actionExecuteDelay;
    float fakeShotFrequency;
    float damageMult;
    unsigned loadedAmmoCount;
    unsigned char fireShots;
    bool bStranger : 1;
    bool bParalyzingPalm : 1;
    bool bLeftHandCast : 1;
    bool bExecuteAction : 1;
    bool bActionExecuteSuccess : 1;
    bool bNextShotCausesCritical : 1;
    bool bSpendCriticalCharge : 1;
    bool bAttackChanceHit : 1;
    bool bShotFired : 1;
    bool bCriticalAttack : 1;
    bool bSyncedAnim : 1;
    bool bAttemptChain : 1;
    bool bAllowWarp : 1;
    bool bMeleeSneakAttack : 1;
};
static_assert(offsetof(VATSCommand, fireShots) == 0x120, "VATS command layout");

extern "C" void FUN_1402bfcd0(VATSCommand*);

// src: reasoned
struct CommandPtr {
    CommandPtr() : ptr(0) {}
    explicit CommandPtr(VATSCommand* command) : ptr(command) { if (ptr) _InterlockedIncrement(&ptr->refs); }
    CommandPtr(const CommandPtr& other) { VATSCommand* p = other.ptr; ptr = p; if (p) _InterlockedIncrement(&p->refs); }
    CommandPtr(CommandPtr&& other) : ptr(other.ptr) { other.ptr = 0; }
    ~CommandPtr() { FUN_1402bfcd0(ptr); }

    const CommandPtr& operator=(const CommandPtr& other) {
        if (other.ptr != ptr) {
            VATSCommand* previous = ptr;
            CommandPtr tmp(other);
            ptr = tmp.ptr;
            tmp.ptr = previous;
        }
        return *this;
    }

    VATSCommand* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }

    VATSCommand* ptr;
};

struct CommandArray : BSTArrayHeapAllocator, BSTArrayBase {
    CommandPtr* Entries() const { return static_cast<CommandPtr*>(data); }
    unsigned Find(const CommandPtr& arValue) const {
        CommandPtr* entries = Entries();
        for (unsigned i = 0; i < size; ++i) {
            if (entries[i].ptr == arValue.ptr)
                return i;
        }
        return static_cast<unsigned>(-1);
    }
    void Add(const CommandPtr& command) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        unsigned index = AddUninitialized(allocator, capacity, sizeof(CommandPtr));
        if (index != static_cast<unsigned>(-1)) {
            CommandPtr* entry = Entries() + index;
            if (entry)
                new (entry) CommandPtr(command);
        }
    }
};

struct NiAVObject {
    struct Methods {
        void (*destroy)(NiAVObject*, unsigned);
        void (*deleteThis)(NiAVObject*);
    };
    const Methods* methods;
    volatile long refs;
    unsigned char avObjectPad[0x94];
    NiPoint3 worldTranslate;

    void IncRefCount() { _InterlockedIncrement(&refs); }
    void DecRefCount() {
        if (_InterlockedDecrement(&refs) == 0)
            methods->deleteThis(this);
    }
};
static_assert(offsetof(NiAVObject, worldTranslate) == 0xa0, "NiAVObject layout");

struct ImageSpaceModifierInstance {
    const void* methods;
    volatile long refs;
    unsigned refPad;
    float strength;
    NiPointer<NiAVObject> target;
    float age;
    unsigned flags;
};
static_assert(offsetof(ImageSpaceModifierInstance, target) == 0x18, "ImageSpaceModifierInstance layout");

// src: PDB 1.10.155
struct SceneFlags {
    unsigned char avObjectBase[0x108];
    uint64_t flags;
    bool QFlag(uint64_t f) const { return (flags & f) != 0; }
    float fade;
    float lastUpdatedFade;
    float alpha;
};

struct ReferenceMethods {
    void (*beforeGet3DFirst[0x458 / 8])();
    NiAVObject* (*get3DFirst)(TESObjectREFR*, bool);
    SceneFlags* (*get3D)(TESObjectREFR*);
    void (*beforeIsDead[(0x600 - 0x468) / 8])();
    bool (*isDead)(TESObjectREFR*, bool);
    void (*beforeIsBeam[(0x648 - 0x608) / 8])();
    bool (*isBeamProjectile)(Projectile*);
    void (*beforeUpdateImpl[(0x678 - 0x650) / 8])();
    void (*updateImpl)(Projectile*, float);
};

struct HandleRefObject {
    struct Methods {
        void (*destroy)(HandleRefObject*, unsigned);
        void (*deleteThis)(HandleRefObject*);
    };
    Methods* methods;
    volatile long refsAndHandle;

    void IncRefCount() {
        _InterlockedIncrement(&refsAndHandle);
    }

    void DecRefCount() {
        if ((_InterlockedDecrement(&refsAndHandle) & 0x3ff) == 0)
            methods->deleteThis(this);
    }
};

struct __declspec(align(16)) Point3A : NiPoint3A {
    Point3A() {}
    Point3A(const __m128& v) { _mm_store_ps(&x, v); }
    Point3A(const Point3A& o) { _mm_store_ps(&x, _mm_load_ps(&o.x)); }
    operator __m128() const { return _mm_load_ps(&x); }
    Point3A operator-(const Point3A& pt) const { return Point3A(_mm_sub_ps(*this, pt)); }
    float SqrLength() const {
        return DirectX::XMVectorGetX(DirectX::XMVector3LengthSq(*this));
    }
};

struct TESObjectREFR {
    enum { ActorForm = 65 };
    const ReferenceMethods* methods;
    unsigned char formBase[0x12];
    unsigned char formType;
    HandleRefObject handleRef;
    unsigned char referenceData[0xa0];
    Point3A location;

    void IncRefCount() { handleRef.IncRefCount(); }
    void DecRefCount() { handleRef.DecRefCount(); }
    RefHandle FUN_140411410();
};
static_assert(offsetof(TESObjectREFR, location) == 0xd0, "reference layout");

struct Actor : TESObjectREFR {
    struct Methods {
        void (*beforeSetWeaponDrawn[0x648 / 8])();
        void (*setWeaponDrawn)(Actor*, bool);
        void (*beforeUpdateVisibility[(0x7d8 - 0x650) / 8])();
        void (*updateVisibility)(Actor*);
    };
    unsigned char actorBase[0x50];
    struct {
        unsigned movement : 25;
        unsigned meleeAttackState : 3;
        unsigned behavior : 4;
        unsigned reanimating : 1;
        unsigned weaponState : 3;
        unsigned animationFlags : 10;
        unsigned gunState : 4;
        unsigned interaction : 3;
        unsigned inSyncAnimation : 1;
    } state;

    bool IsInSyncAnim() const { return state.inSyncAnimation != 0; }
    const Methods& ActorMethods() const { return *reinterpret_cast<const Methods*>(methods); }
};

struct ProjectileImpact {
    float location[3];
    float normal[3];
    uint64_t decalQuery;
    unsigned collidee;
    void* collisionObject;
    void* material;
    int limb;
    int collisionLayer;
    void* closestBone;
    int resultOverride;
    float decalSize;
    unsigned collisionShapeKey;
    short worldObjectCount;
    short worldObjectIndex;
    bool processed;
    bool spellCast;
    bool effectSpawned;
    bool backface;
};
static_assert(sizeof(ProjectileImpact) == 0x60, "impact layout");

struct ImpactIterator {
    const ProjectileImpact* entry;
    explicit ImpactIterator(const ProjectileImpact* impact) : entry(impact) {}
    bool operator!=(const ImpactIterator& other) const { return entry != other.entry; }
    void operator++() { ++entry; }
};

struct Projectile : TESObjectREFR {
    unsigned char projectileBase[0x30];
    struct Impacts : BSTArrayHeapAllocator, BSTArrayBase {
        ImpactIterator Begin() const {
            return ImpactIterator(size == 0 ? 0 : static_cast<const ProjectileImpact*>(data));
        }
        ImpactIterator End() const {
            return ImpactIterator(size == 0 ? 0 : static_cast<const ProjectileImpact*>(data) + size);
        }
    } impacts;
    unsigned char projectileData[0x138];
    uint64_t flags;
    bool QFlag(uint64_t f) const { return (flags & f) != 0; }
};

struct BGSCameraShot {
    enum Action { Shoot = 0, Fly = 1, Hit = 2 };
    unsigned char formComponents[0x60];
    Action cameraAction;
    unsigned location;
    unsigned target;
    unsigned flags;
    float playerTimeMult;
    float targetTimeMult;
    float globalTimeMult;
    float maxTime;
    float minTime;
    float targetPercentBetweenActors;
    float nearTargetDistance;
};

struct BGSCameraPath {
    unsigned char formAndCond[0x28];
    BSSimpleList<BGSCameraShot*> shotList;
    unsigned char pathData;
};
static_assert(offsetof(BGSCameraPath, shotList) == 0x28, "BGSCameraPath layout");

struct VATSCameraContext {
    BGSCameraPath* forceCameraPath;
    BGSCameraPath* cameraPath;
    BSSimpleList<BGSCameraShot*>* cameraList;
    BGSCameraShot* camera;
    ImageSpaceModifierInstance* imagespaceMod;
    ImageSpaceModifierInstance* transitionImagespaceMod;
    BGSCameraShot::Action cameraAction;
    CommandPtr cameraCommand;
    CommandPtr previousCommand;
    float cameraTimer;
    float cameraMinTimer;
    float dynamicCamCutTime;
    float dynamicCamShotTimer;
    float dynamicCamActionTime;
    float dynamicCamIntroTime;
    float dynamicCamOutroTime;
    float nextHitFrameSec;
    bool advanceCameraShot;
    bool hasFollowCamera;
    bool hasHitCamera;
    bool dynamicCameraTimes;
    bool calculateHitFrame;
    bool forceFirstPerson;
    bool cameraPathFinished;
    NiPoint3 dollyStartingPos;
    float dollyStartTime;
    float dollyPercentage;
    float dollyTime;
    bool dollyToNewPos;
    bool playCameraZoomSounds;
};
static_assert(offsetof(VATSCameraContext, dollyStartingPos) == 0x70, "VATSCameraContext layout");

struct VATS {
    enum Mode { None, Playback };
    void Update();
    void* weaponFiredSink;
    void* projectileBeginUpdateSink;
    void* hitSink;
    void* deathSink;
    void* singletonStorage;
    CommandArray commands;
    Mode mode;
    VATSCameraContext* cameraContext;
    float castingAfterKillDelay;
    NiPointer<Projectile> firstProjectile;
    NiPointer<Projectile> lastProjectile;
    float fakeShotCounter;
    void* meleeAttack;
    void* light;
    int killCount;
    float magicTimeSlowdown;
    float playerMagicTimeSlowdown;
    NiPointer<TESObjectREFR> target;
    NiPointer<Actor> attacker;
    NiPointer<Actor> stranger;
    Projectile* predictionProjectile;
    CommandPtr reloadCommand;
    CommandPtr sightedCommand;
    float playbackTimer;
    float commandTimer;
    bool projectileNearTarget;
    bool applyCritical;
    bool firstAttackExecuted;
    bool firstAttackFired;
    bool readyForShutdown;
    bool wantsStranger;
    BSSpinLock spinLock;
};

static_assert(sizeof(VATS) == 0xd8, "VATS layout");

struct ImpactVisitor {
    VATS* owner;
};

struct TESAmmo {
    unsigned char ammoBase[0x16c];
    unsigned char flags;
};

struct WeaponData {
    virtual ~WeaponData();
    volatile long refs;
    unsigned char instancePad[0x104];
    unsigned uiFlags;

    void DecRef() {
        if (_InterlockedDecrement(&refs) == 0)
            delete this;
    }
};
static_assert(offsetof(WeaponData, uiFlags) == 0x110, "WeaponData layout");

struct Weapon {
    unsigned char formAndWeaponData[0x2a8];
    unsigned uiFlags;
    unsigned char weaponDataTail[0x23];
    signed char weaponType;
};
static_assert(offsetof(Weapon, weaponType) == 0x2cf, "Weapon layout");

struct WeaponInstance {
    Weapon* object;
    WeaponData* data;

    ~WeaponInstance() {
        WeaponData* p = data;
        if (p && _InterlockedDecrement(&p->refs) == 0)
            delete p;
    }
};

extern "C" {
    extern bool DAT_146542c16, DAT_145ad7020;
    extern int DAT_143726c48;
    extern unsigned DAT_1436e000c, DAT_1458e2998;
    extern float DAT_1437269a8, DAT_1437269f0, DAT_143726a08, DAT_143726a20, DAT_143726a68,
        DAT_143726b10, DAT_143726ba0, DAT_143726bb8, DAT_143726c60, DAT_145b5b6d4;
    extern const unsigned char DAT_142c4a270[], DAT_142c4a2a8[];
    extern const float DAT_142c48d60, DAT_142c49180, DAT_142c4b194, DAT_142c4b1a0, DAT_142c4b1b0;
    extern const float DAT_1438487e0, DAT_1438487e4, DAT_1438487e8;
    extern const char DAT_142d58ea8[], DAT_142d58ed0[], DAT_142d58ee8[], DAT_142d58f08[];
    extern Actor* DAT_145aa4388;
    extern BSTimer DAT_145b5b6c0;
    extern BSInputEnableManager* DAT_1458d0780;
    extern BGSCameraPathManager* DAT_1459d9850;
    extern BGSSoundCategorySnapshot* DAT_1459dc590;
    extern PlayerCamera* DAT_1458ceb28;
    extern TaskQueueInterface* DAT_145ac64f0;
    extern UI* DAT_1458d0898;
    extern UIMessageQueue* DAT_1458d0ac8;

    void* FUN_1400030d0(size_t);
    void FUN_14000ab60(const RefHandle*, NiPointer<TESObjectREFR>*);
    void FUN_14016a880(void*);
    void FUN_14016a990(void*, int, Actor*, BGSAction*, TESObjectREFR*, ActionInputData);
    void FUN_1402f7c20(WeaponInstance*, const WeaponInstance*);
    unsigned FUN_14030d110(TESObjectREFR*, TESAmmo*);
    void FUN_140318fb0(NiPointer<Actor>*, const NiPointer<Actor>*);
    float FUN_14047e560(TESObjectREFR*);
    void FUN_140481020(TESObjectREFR*, TESObjectREFR*, void*);
    BGSCameraPath* FUN_1404a21f0(BGSCameraPathManager*, Actor*, TESObjectREFR*, float*);
    bool FUN_1404a34c0(const BGSCameraShot*);
    void FUN_1404a3510(BGSCameraShot*);
    void FUN_1404a3530(BGSCameraShot*, NiAVObject*);
    void FUN_1404a38a0(BGSCameraShot*, NiAVObject*);
    void FUN_1404a4050(BGSCameraShot*, float, const NiPoint3*);
    NiAVObject* FUN_1404a54a0(BGSCameraShot*);
    void FUN_1404a55e0();
    void FUN_1404a5600(bool);
    void FUN_140560d00(int, Actor*, ...);
    VATSCommand::Action FUN_140699220(int);
    bool FUN_140699520(VATSCommand::Action);
    bool FUN_140699530(VATSCommand::Action);
    BGSAction* FUN_140802c70();
    const BGSSoundDescriptorForm* FUN_14082f700(const char*);
    void FUN_140ae2b70(const FixedString*, const BGSSoundDescriptorForm*);
    void FUN_140c8dbc0(const BGSSoundCategorySnapshot*, float);
    void FUN_140d5e030(TaskQueueInterface*, bool, bool);
    float FUN_140d7a290(Actor*);
    unsigned FUN_140d8ea40(Actor*, unsigned);
    TESAmmo* FUN_140db4ea0(Actor*, unsigned);
    void FUN_140dffd00(Actor*, WeaponInstance*, unsigned);
    WeaponInstance* FUN_140dffd80(Actor*, WeaponInstance*);
    int FUN_140e007c0(Actor*, unsigned);
    bool FUN_140e00a20(Actor*, unsigned);
    void FUN_140e04f60(Actor*, int, void*);
    void FUN_140e04fb0(Actor*, BGSAction*, void*);
    float FUN_140e10e10(Actor*);
    void FUN_140e10e30(Actor*, float);
    bool FUN_140fa4e60(const Projectile*);
    VATSCommand* FUN_140fdf800(void*);
    VATSCommand* FUN_140fdf8a0(void*, const VATSCommand*);
    void FUN_140fe0090(Actor*, NiAVObject* const*, bool);
    void FUN_140fe04d0(const CommandPtr*, const RefHandle*, NiAVObject* const*);
    void FUN_140fe05b0(const CommandPtr*, const RefHandle*, NiAVObject* const*);
    void FUN_140fe0780(VATS*, VATS::Mode);
    bool FUN_140fe2290(VATS*, CommandPtr*);
    void FUN_140fe2340(VATS*, CommandPtr*);
    void FUN_140fe3760(VATS*, const NiPointer<Projectile>*);
    void FUN_140fe3de0(VATS*);
    void FUN_140fe4ed0(VATS*, const Point3A*, const NiPointer<TESObjectREFR>*);
    void FUN_140fe5d50(VATS*);
    void FUN_140fe5f50(VATS*, CommandPtr*);
    void FUN_140fe6220(VATS*, CommandPtr*);
    void FUN_140fe6300(VATS*, VATSCommand*);
    void FUN_140fe6690(VATS*);
    void FUN_140fe6b30(VATS*);
    void FUN_140fe6cf0(VATS*, Actor*, VATSCommand*, TESActionData*);
    void FUN_140fe6f70(VATS*, Actor*, VATSCommand*, TESActionData*);
    bool FUN_140fe75a0(const NiPointer<Actor>*, const NiPointer<TESObjectREFR>*, float*, bool, bool);
    void FUN_140fe7690(float, bool);
    bool FUN_140fe8190(float);
    void FUN_140fe84c0(const NiPointer<Actor>*, const NiPointer<TESObjectREFR>*);
    void FUN_140fe85b0(VATSCommand*, Actor*);
    unsigned FUN_140fe8750(const ImpactVisitor*, const ProjectileImpact*);
    void FUN_140febbd0(VATSCameraContext*);
    void FUN_140fec3b0(VATSCameraContext*, const VATSCommand*, const NiPointer<Actor>*, const NiPointer<TESObjectREFR>*,
        const NiPointer<Projectile>*, const NiPointer<Projectile>*);
    bool FUN_140fec8a0(CommandArray*, unsigned, const CommandPtr*);
    void FUN_140fed470(CommandArray*, unsigned, unsigned);
    void FUN_140fed8a0(VATSCameraContext*, const NiPointer<Actor>*, const NiPointer<TESObjectREFR>*,
        const NiPointer<Projectile>*, CommandPtr*);
    void FUN_140fedea0(VATSCameraContext*, const CommandPtr*, const NiPointer<Actor>*, const NiPointer<TESObjectREFR>*,
        float, float, const NiPointer<Projectile>*, const NiPointer<Projectile>*, BGSCameraPath*);
    void FUN_140fee850(VATSCameraContext*, VATSCommand*, unsigned, const NiPointer<Projectile>*, const NiPointer<Projectile>*);
    bool FUN_141249d70(PlayerCamera*, NiPoint3*, bool);
    void FUN_14124a230(PlayerCamera*);
    void FUN_14124ab10(PlayerCamera*);
    void FUN_14124abb0(PlayerCamera*, const NiPoint3*);
    void FUN_1412be320(const char*);
    void FUN_141b139a0(BSTimer*, float, bool);
    bool FUN_141b20ce0(BSInputEnableManager*, unsigned);
    bool FUN_141b20d70(BSInputEnableManager*, unsigned);
    void FUN_141b41ca0(FixedString*);
    FixedString* FUN_141b41d40(FixedString*, const char*);
    void FUN_141b41e60(FixedString*);
    bool FUN_142042160(UI*, const FixedString*);
    const FixedString* FUN_14204c1b0();
    const FixedString* FUN_14204c870();
    void FUN_14204cb90(UIMessageQueue*, const FixedString*, int);
    void FUN_14204f590(const FixedString*, int, unsigned);
}

struct FixedString {
    const char* value;
};

struct ActionInput {
    const void* methods;
    TESObjectREFR* source;
    TESObjectREFR* target;
    BGSAction* action;
    int priority;
    unsigned data;

    ActionInput(Actor* actor, TESObjectREFR* target, ActionInputData data) {
        FUN_14016a990(this, 2, actor, 0, target, data);
    }

    ~ActionInput() { FUN_14016a880(this); }
};

struct ActionOutput {
    FixedString animEvent;
    FixedString targetAnimEvent;
    int result;
    const void* sequence;
    const void* animIdle;
    unsigned sequenceIndex;

    ActionOutput() {
        FUN_141b41ca0(&animEvent);
        FUN_141b41ca0(&targetAnimEvent);
        result = 0;
        sequence = 0;
        animIdle = 0;
        sequenceIndex = 0;
    }

    ~ActionOutput() {
        FUN_141b41e60(&targetAnimEvent);
        FUN_141b41e60(&animEvent);
    }
};

struct __declspec(align(16)) TESActionData {
    ActionInput input;
    ActionOutput output;
    unsigned flags;

    TESActionData(Actor* actor, TESObjectREFR* target, ActionInputData data = 0.0f) : input(actor, target, data), flags(0) {
        input.methods = DAT_142c4a2a8;
    }

    ~TESActionData() {
        input.methods = DAT_142c4a270;
    }
};
static_assert(sizeof(TESActionData) == 0x60, "action data layout");

inline int GetIntSetting(const int& v) { return v; }
inline float GetFloatSetting(const float& v) { return v; }

// src: PC_PDB_2019 0x140fe23e0
void VATS::Update() {
    VATS* vats = this;
    BSAutoLock<BSSpinLock> lock(vats->spinLock);
    DAT_146542c16 = vats->mode == VATS::Playback;

    Projectile* prediction = vats->predictionProjectile;
    if (prediction && prediction->methods->isBeamProjectile(prediction)) {
        Projectile* beam = vats->predictionProjectile;
        beam->methods->updateImpl(beam, 0.0f);
        if (!FUN_140fa4e60(beam)) {
            const ImpactVisitor visitor = { vats };
            ImpactIterator first = beam->impacts.Begin();
            const ImpactIterator last = beam->impacts.End();
            for (; first != last; ++first) {
                if (FUN_140fe8750(&visitor, first.entry) != 1)
                    break;
            }
            FUN_140fe6690(vats);
        }
    }

    if (vats->mode != VATS::Playback)
        return;
    NiPointer<Actor>& attacker = vats->attacker;
    if (!attacker)
        return;
    CommandPtr current;
    bool closeMenu = false;
    const bool playbackInput = FUN_141b20ce0(DAT_1458d0780, 0x800);
    const float normalTime = DAT_142c48d60;
    if (!playbackInput || !FUN_141b20d70(DAT_1458d0780, 0x10)) {
        {
            BSAutoLock<BSSpinLock> queueLock(vats->spinLock);
            if (vats->mode != VATS::None) {
                CommandPtr active;
                if (DAT_145aa4388->IsInSyncAnim() ||
                    (FUN_140fe2290(vats, &active) && active->bStranger)) {
                    CommandPtr head;
                    bool hasHead;
                    {
                        BSAutoLock<BSSpinLock> headLock(vats->spinLock);
                        if (vats->commands.size)
                            head = vats->commands.Entries()[0];
                        hasHead = head.ptr != 0;
                    }
                    if (hasHead && head->fireShots > 1) {
                        head->fireShots = 0;
                        head->fakeShotFrequency = 0.0f;
                    }
                    if (vats->commands.size > 1)
                        FUN_140fed470(&vats->commands, 1, vats->commands.size - 1);
                } else {
                    FUN_140fe3de0(vats);
                    FUN_141b139a0(&DAT_145b5b6c0, normalTime, false);
                }
            }
        }
        FUN_140fe3de0(vats);
        FUN_141b139a0(&DAT_145b5b6c0, normalTime, false);
        closeMenu = true;
        vats->readyForShutdown = true;
    }

    if (!vats->commands.size) {
        if (vats->readyForShutdown) {
            FUN_140fe0780(vats, VATS::None);
        } else {
            closeMenu = true;
            if (vats->wantsStranger) {
                TESObjectREFR* target = vats->target;
                Actor* strangerTarget = 0;
                if (target && target->formType == TESObjectREFR::ActorForm)
                    strangerTarget = static_cast<Actor*>(target);
                vats->wantsStranger = vats->stranger && vats->firstAttackFired && strangerTarget &&
                    !strangerTarget->methods->isDead(strangerTarget, false) &&
                    (FUN_14047e560(strangerTarget) <= static_cast<float>(GetIntSetting(DAT_143726c48)) ||
                     FUN_140d7a290(strangerTarget) <= GetFloatSetting(DAT_143726c60));
                if (vats->wantsStranger) {
                    FUN_140318fb0(&attacker, &vats->stranger);
                    FUN_140481020(vats->stranger, vats->target, 0);
                    void* storage = FUN_1400030d0(sizeof(VATSCommand));
                    CommandPtr command(storage ? FUN_140fdf800(storage) : 0);
                    command->bStranger = true;
                    command->bExecuteAction = false;
                    command->bActionExecuteSuccess = true;
                    command->target = vats->target->FUN_140411410();
                    command->fireShots = 1;
                    Actor* stranger = vats->stranger;
                    WeaponInstance weapon;
                    FUN_140dffd00(stranger, &weapon, DAT_1458e2998);
                    if (!weapon.object) {
                        WeaponInstance unarmed;
                        FUN_1402f7c20(&weapon, FUN_140dffd80(stranger, &unarmed));
                    }
                    command->action = FUN_140699220(weapon.object ? weapon.object->weaponType : 12);
                    command->bAllowWarp = true;
                    vats->commands.Add(command);
                    if (DAT_1459dc590)
                        FUN_140c8dbc0(DAT_1459dc590, DAT_142c49180);
                    FUN_1412be320(DAT_142d58ed0);
                    const BGSSoundDescriptorForm* sound = FUN_14082f700(DAT_142d58ee8);
                    FixedString perkMovie;
                    FUN_140ae2b70(FUN_141b41d40(&perkMovie, DAT_142d58f08), sound);
                    FUN_141b41e60(&perkMovie);
                    float fillCriticalCharge = 0.0f;
                    FUN_140560d00(140, DAT_145aa4388, &fillCriticalCharge);
                    if (fillCriticalCharge > 0.0f)
                        FUN_140fe7690(0.0f, true);
                }
            }
        }
    }

    if (vats->commands.size) {
        current = vats->commands.Entries()[0];
        if (current && current->bStranger)
            closeMenu = true;

        if (vats->applyCritical) {
            FUN_140fe6b30(vats);
            if (current->bCriticalAttack && FUN_140699530(current->action)) {
                vats->cameraContext->calculateHitFrame = true;
                current->bExecuteAction = true;
                current->bActionExecuteSuccess = false;
                current->bShotFired = false;
                Actor* source = attacker;
                FUN_140e04fb0(source, FUN_140802c70(), 0);
            }
        }

        bool retire = false;
        vats->playbackTimer += DAT_145b5b6d4;
        vats->commandTimer += DAT_145b5b6d4;
        NiPointer<TESObjectREFR>& target = vats->target;
        FUN_14000ab60(&current->target, &target);
        if (current->aimAt && !current->bStranger && !current->bSyncedAnim) {
            Actor* source = attacker;
            FUN_140fe0090(source, &current->aimAt, FUN_140699530(current->action));
        }

        if (current->bActionExecuteSuccess && FUN_140699520(current->action) && current->fireShots) {
            float maxTime = current->bSyncedAnim ? DAT_143726a08 : DAT_1437269f0;
            if (vats->commandTimer > maxTime) {
                if (!current->bShotFired) {
                    retire = true;
                    FUN_140fe85b0(current.ptr, attacker);
                } else if (!FUN_140e00a20(attacker, DAT_1436e000c)) {
                    FUN_140e04f60(attacker, 39, 0);
                    retire = true;
                }
            }
        }

        BGSCameraShot* camera = vats->cameraContext->camera;
        if (camera && FUN_1404a34c0(camera)) {
            const NiPointer<Projectile>& projRef = vats->firstProjectile ? vats->firstProjectile : vats->lastProjectile;
            Projectile* projectile = projRef;
            VATSCameraContext* context = vats->cameraContext;
            if (context->camera->nearTargetDistance > 0.0f &&
                (vats->projectileNearTarget || (projectile && projectile->QFlag(1ULL << 31)))) {
                context->advanceCameraShot = true;
            }
            if (projectile && !projectile->QFlag(1ULL << 25) && target &&
                vats->cameraContext->camera->cameraAction == BGSCameraShot::Fly) {
                if ((projectile->location - attacker->location).SqrLength() -
                    (target->location - attacker->location).SqrLength() > DAT_1437269a8 * DAT_1437269a8) {
                    if (projectile == vats->firstProjectile) {
                        NiPointer<Projectile> empty;
                        FUN_140fe3760(vats, &empty);
                    } else {
                        NiPointer<Projectile> empty;
                        vats->lastProjectile = empty;
                    }
                    vats->cameraContext->advanceCameraShot = true;
                }
            }
        }

        if (current.ptr != vats->cameraContext->cameraCommand.ptr) {
            FUN_140fe5f50(vats, &current);
        }

        bool chained = false;
        BGSCameraPath* newPath = 0;
        if (!DAT_145ad7020) {
            CommandPtr next(vats->commands.size > 1 ? CommandPtr(vats->commands.Entries()[1]) : CommandPtr());
            bool chain = next && next->bAttemptChain &&
                FUN_140e007c0(DAT_145aa4388, DAT_1458e2998) == 4 &&
                target && !target->methods->isDead(target, false) &&
                FUN_140699530(current->action) && next->bExecuteAction &&
                FUN_140699530(next->action) && !current->bCriticalAttack &&
                !next->bCriticalAttack;

            if (vats->cameraContext->cameraPathFinished || chain) {
                if (chain) {
                    next->bAttemptChain = false;
                    TESActionData chainAction(attacker, target);
                    FUN_140fe6220(vats, &next);
                    FUN_140fe6cf0(vats, attacker, next.ptr, &chainAction);
                    FUN_140fe6f70(vats, attacker, next.ptr, &chainAction);
                    chained = next->bActionExecuteSuccess;
                    if (chained) {
                        vats->cameraContext->calculateHitFrame = true;
                        FUN_140fe5d50(vats);
                        newPath = vats->cameraContext->forceCameraPath;
                        if (!newPath) {
                            float maxTime;
                            newPath = FUN_1404a21f0(DAT_1459d9850, attacker, target, &maxTime);
                        }
                        current = vats->commands.Entries()[0];
                        FUN_14000ab60(&current->target, &target);
                    } else {
                        next->bExecuteAction = true;
                    }
                }

                if (vats->cameraContext->cameraPathFinished || chained) {
                    if (!chain) {
                        CommandPtr evaluate;
                        FUN_140fe2340(vats, &evaluate);
                        FUN_140fe6220(vats, &evaluate);
                    }
                    FUN_140fe6300(vats, current.ptr);
                }
            }
        }

        if (attacker->methods->get3D(attacker) && FUN_140fe8190(DAT_145b5b6d4)) {
            if (current->bAllowWarp &&
                (vats->wantsStranger || (FUN_140699530(current->action) &&
                    !current->bSyncedAnim &&
                    (vats->cameraContext->cameraPathFinished ||
                        (!current->bAttemptChain && current->bActionExecuteSuccess))))) {
                current->bAllowWarp = false;
                FUN_140fe84c0(&attacker, &target);
                if (vats->wantsStranger && vats->stranger && FUN_140e10e10(vats->stranger) != normalTime) {
                    FUN_140e10e30(vats->stranger, DAT_142c4b1b0);
                    SceneFlags* scene = vats->stranger->methods->get3D(vats->stranger);
                    if (scene) {
                        scene->flags |= 0x8000;
                        scene->alpha = 1.0f;
                    }
                    vats->stranger->ActorMethods().updateVisibility(vats->stranger);
                }
            }

            VATSCameraContext* context = vats->cameraContext;
            if (context->cameraPathFinished && !current->bCriticalAttack &&
                current->bExecuteAction &&
                (!context->cameraCommand || FUN_140699530(context->cameraCommand->action))) {
                Actor* source = attacker;
                FUN_140e04fb0(source, FUN_140802c70(), 0);
            }

            TESActionData action(attacker, target);
            if (!chained && current->bExecuteAction)
                FUN_140fe6cf0(vats, attacker, current.ptr, &action);

            FUN_140fedea0(vats->cameraContext, &current, &attacker, &target,
                vats->commandTimer, vats->playbackTimer, &vats->firstProjectile, &vats->lastProjectile, newPath);

            if (!vats->cameraContext->cameraPathFinished && current->bExecuteAction &&
                vats->commandTimer >= current->actionExecuteDelay) {
                FUN_140fe6f70(vats, attacker, current.ptr, &action);
                if (current->bActionExecuteSuccess && FUN_140699530(current->action))
                    vats->cameraContext->calculateHitFrame = true;
                if (!current->bExecuteAction && !current->bActionExecuteSuccess &&
                    current->action != VATSCommand::SightedEnter) {
                    FUN_140fe5d50(vats);
                }
            }

            if (FUN_140699520(current->action)) {
                if (vats->cameraContext->cameraPathFinished) {
                    retire = true;
                } else if (!vats->cameraContext->dynamicCameraTimes && !current->fireShots &&
                    vats->cameraContext->cameraMinTimer <= 0.0f) {
                    if (FUN_140699530(current->action)) {
                        FUN_140fee850(vats->cameraContext, current.ptr, attacker->state.meleeAttackState,
                            &vats->firstProjectile, &vats->lastProjectile);
                        retire = true;
                    } else if (vats->cameraContext->cameraPathFinished ||
                        (vats->cameraContext->camera && vats->cameraContext->camera->cameraAction != BGSCameraShot::Fly)) {
                        retire = true;
                    }
                }

                CommandPtr next(vats->commands.size > 1 ? CommandPtr(vats->commands.Entries()[1]) : CommandPtr());
                if (!current->fireShots && next && next->action != VATSCommand::Reload) {
                    FUN_140fe5f50(vats, &next);
                    if (next->action == VATSCommand::Reload) {
                        TESActionData reloadAction(attacker, target);
                        FUN_140fe6cf0(vats, attacker, next.ptr, &reloadAction);
                        FUN_140fe6f70(vats, attacker, next.ptr, &reloadAction);
                    }
                }
            } else {
                switch (current->action) {
                case VATSCommand::Reload:
                    retire = (attacker->state.gunState != 4 &&
                                  FUN_140d8ea40(attacker, DAT_1458e2998) != 0) ||
                        DAT_143726a20 <= vats->commandTimer;
                    break;
                case VATSCommand::ToggleWeaponDrawn:
                    if (!FUN_140e00a20(attacker, DAT_1436e000c)) {
                        attacker->ActorMethods().setWeaponDrawn(attacker, static_cast<int>(attacker->state.weaponState) < 3);
                        retire = true;
                    }
                    break;
                case VATSCommand::SightedEnter:
                    retire = current->minActionTime <= vats->commandTimer;
                    break;
                case VATSCommand::ActionCount:
                    retire = true;
                    break;
                }
            }
        }

        if (retire)
            FUN_140fe5d50(vats);
    }

    if (!vats->commands.size && closeMenu) {
        UI* ui = DAT_1458d0898;
        if (FUN_142042160(ui, FUN_14204c870())) {
            UIMessageQueue* queue = DAT_1458d0ac8;
            FUN_14204cb90(queue, FUN_14204c870(), 3);
        } else {
            FUN_141b139a0(&DAT_145b5b6c0, normalTime, false);
        }
        vats->readyForShutdown = true;
    }

    if (vats->target && vats->mode != VATS::None)
        FUN_140fe4ed0(vats, &attacker->location, &vats->target);
}

// src: PC_PDB_2019 0x140fe3760 (VATS::SetFirstProjectile)
// @f4-second-body 0x140fe3760
extern "C" void FUN_140fe3760(VATS* vats, const NiPointer<Projectile>* spProjectile) {
    Projectile* proj = *spProjectile;
    if (proj && proj->QFlag(1ULL << 0))
        return;

    Projectile* currentFirst = vats->firstProjectile;
    if (currentFirst && currentFirst->QFlag(1ULL << 31)) {
        BGSCameraShot* cam = vats->cameraContext->camera;
        if (cam && cam->nearTargetDistance > 0.0f)
            vats->projectileNearTarget = true;
    }

    vats->firstProjectile = *spProjectile;

    BGSCameraShot* cam = vats->cameraContext->camera;
    if (!cam)
        return;

    if (cam->location == 1) {
        Projectile* next = *spProjectile;
        NiAVObject* loc3d = next ? reinterpret_cast<NiAVObject*>(next->methods->get3D(next)) : 0;
        FUN_1404a3530(vats->cameraContext->camera, loc3d);
    }
    if (vats->cameraContext->camera->target == 1) {
        Projectile* next = *spProjectile;
        NiAVObject* tgt3d = next ? reinterpret_cast<NiAVObject*>(next->methods->get3D(next)) : 0;
        FUN_1404a38a0(vats->cameraContext->camera, tgt3d);
    }
    if (vats->commands.size && vats->attacker) {
        FUN_140fee850(vats->cameraContext, vats->commands.Entries()[0].ptr,
            vats->attacker->state.meleeAttackState, &vats->firstProjectile, &vats->lastProjectile);
    }
    if (*spProjectile) {
        VATSCameraContext* ctx = vats->cameraContext;
        if (ctx->cameraAction > ctx->camera->cameraAction &&
            (ctx->cameraMinTimer <= 0.0f || ctx->dynamicCameraTimes)) {
            ctx->advanceCameraShot = true;
        }
    }
}

// src: PC_PDB_2019 0x140fe5f50 (VATS::PrepareCommandQueue)
// @f4-second-body 0x140fe5f50
extern "C" void FUN_140fe5f50(VATS* vats, CommandPtr* spCommand) {
    if (!*spCommand || !FUN_140699520((*spCommand)->action) ||
        FUN_140699530((*spCommand)->action) || (*spCommand)->bStranger) {
        return;
    }

    BSAutoLock<BSSpinLock> lock(vats->spinLock);
    unsigned idx = vats->commands.Find(*spCommand);
    if (idx == static_cast<unsigned>(-1))
        return;

    unsigned loadedAmmo = FUN_140d8ea40(DAT_145aa4388, DAT_1458e2998);
    if (loadedAmmo == 0) {
        RefHandle tgt = (*spCommand)->target;
        FUN_140fe05b0(&vats->reloadCommand, &tgt, &(*spCommand)->aimAt);
        FUN_140fec8a0(&vats->commands, idx, &vats->reloadCommand);
        if ((*spCommand)->action == VATSCommand::AttackSighted) {
            RefHandle sightedTgt = (*spCommand)->target;
            FUN_140fe04d0(&vats->sightedCommand, &sightedTgt, &(*spCommand)->aimAt);
            FUN_140fec8a0(&vats->commands, idx + 1, &vats->sightedCommand);
        }
        *spCommand = vats->reloadCommand;
        return;
    }

    TESAmmo* ammo = FUN_140db4ea0(DAT_145aa4388, DAT_1458e2998);
    unsigned totalAmmo = static_cast<unsigned>(-1);
    if (!ammo || !(ammo->flags & 2))
        totalAmmo = FUN_14030d110(DAT_145aa4388, ammo);

    unsigned shotsAvailable = ammo ? (totalAmmo < (*spCommand)->fireShots ? totalAmmo : (*spCommand)->fireShots) : 1;
    unsigned char origShots = (*spCommand)->fireShots;
    unsigned char fireNow = static_cast<unsigned char>(loadedAmmo) < origShots
        ? static_cast<unsigned char>(loadedAmmo) : origShots;
    float costPerShot = (*spCommand)->actionPointCost / static_cast<float>(origShots);
    (*spCommand)->fireShots = fireNow;
    (*spCommand)->actionPointCost = static_cast<float>((*spCommand)->fireShots) * costPerShot;

    if (loadedAmmo < shotsAvailable) {
        unsigned char remaining = static_cast<unsigned char>(shotsAvailable - loadedAmmo);
        void* mem = FUN_1400030d0(sizeof(VATSCommand));
        CommandPtr splitCmd(mem ? FUN_140fdf8a0(mem, spCommand->ptr) : 0);
        splitCmd->fireShots = remaining;
        splitCmd->actionPointCost = static_cast<float>(remaining) * costPerShot;
        FUN_140fec8a0(&vats->commands, idx + 1, &splitCmd);
    }
}

// src: PC_PDB_2019 0x140fedea0 (VATSCameraContext::UpdateCamera)
// @f4-second-body 0x140fedea0
extern "C" void FUN_140fedea0(VATSCameraContext* ctx, const CommandPtr* spCommand,
    const NiPointer<Actor>* spAttacker, const NiPointer<TESObjectREFR>* spTarget,
    float commandTimer, float playbackTimer,
    const NiPointer<Projectile>* spFirstProjectile, const NiPointer<Projectile>* spLastProjectile,
    BGSCameraPath* forcePath) {
    if (ctx->cameraCommand.ptr != spCommand->ptr) {
        ctx->previousCommand = ctx->cameraCommand;
        ctx->cameraCommand = *spCommand;
        if (ctx->previousCommand &&
            (ctx->previousCommand->action == VATSCommand::SightedEnter ||
             ctx->previousCommand->action == VATSCommand::Reload)) {
            CommandPtr cmdCopy(*spCommand);
            FUN_140fed8a0(ctx, spAttacker, spTarget, spFirstProjectile, &cmdCopy);
        } else {
            FUN_140febbd0(ctx);
        }
    }

    if (ctx->camera && FUN_1404a34c0(ctx->camera) &&
        commandTimer > DAT_143726a68 &&
        (*spCommand)->action != VATSCommand::SightedEnter &&
        (*spCommand)->action != VATSCommand::Reload) {
        ctx->cameraMinTimer -= DAT_145b5b6d4;
        if (ctx->cameraMinTimer < 0.0f)
            ctx->cameraMinTimer = 0.0f;
        ctx->cameraTimer -= DAT_145b5b6d4;
        if (ctx->cameraTimer < 0.0f)
            ctx->cameraTimer = 0.0f;
        ctx->dynamicCamShotTimer += DAT_145b5b6d4;
    }

    if (!ctx->cameraList || forcePath) {
        BGSCameraPath* path = forcePath;
        if (!path) {
            float unusedMaxTime = 0.0f;
            path = ctx->forceCameraPath;
            if (!path)
                path = FUN_1404a21f0(DAT_1459d9850, *spAttacker, *spTarget, &unusedMaxTime);
        }
        ctx->cameraPath = path;
        FUN_1404a55e0();
        ctx->cameraList = ctx->cameraPath ? &ctx->cameraPath->shotList : 0;
        ctx->cameraPathFinished = false;
        if (ctx->cameraPath)
            ctx->dynamicCameraTimes = ((ctx->cameraPath->pathData >> 2) & 1) != 0;
        for (BSSimpleList<BGSCameraShot*>* node = ctx->cameraList; node && node->m_item; node = node->m_pkNext) {
            ctx->hasFollowCamera = ctx->hasFollowCamera || node->m_item->cameraAction == BGSCameraShot::Fly;
            ctx->hasHitCamera = ctx->hasHitCamera || node->m_item->cameraAction == BGSCameraShot::Hit;
        }
        ctx->advanceCameraShot = true;
    }

    FUN_140fee850(ctx, spCommand->ptr, (*spAttacker)->state.meleeAttackState, spFirstProjectile, spLastProjectile);

    WeaponInstance playerWeapon;
    FUN_140dffd00(DAT_145aa4388, &playerWeapon, DAT_1458e2998);

    if (ctx->camera && FUN_140699530(ctx->cameraCommand->action)) {
        if (ctx->camera->cameraAction == BGSCameraShot::Shoot &&
            ctx->cameraCommand->bExecuteAction &&
            ctx->dynamicCamCutTime >= 0.0f) {
            ctx->dynamicCamCutTime = -1.0f;
        }
        if (ctx->calculateHitFrame) {
            ctx->calculateHitFrame = false;
            bool isFlag15 = false;
            if (playerWeapon.object) {
                unsigned flags = playerWeapon.data ? playerWeapon.data->uiFlags : playerWeapon.object->uiFlags;
                isFlag15 = ((flags >> 15) & 1) != 0;
            }
            FUN_140fe75a0(spAttacker, spTarget, &ctx->nextHitFrameSec,
                ctx->cameraCommand->bSyncedAnim, isFlag15);
            CommandPtr cmdCopy(ctx->cameraCommand);
            FUN_140fed8a0(ctx, spAttacker, spTarget, spFirstProjectile, &cmdCopy);
        }
    }

    if (ctx->camera) {
        if (ctx->dynamicCameraTimes) {
            ctx->advanceCameraShot = ctx->advanceCameraShot ||
                (ctx->dynamicCamCutTime >= 0.0f && ctx->dynamicCamCutTime < ctx->dynamicCamShotTimer);
        } else {
            ctx->advanceCameraShot = ctx->advanceCameraShot ||
                (ctx->cameraMinTimer <= 0.0f &&
                 (ctx->cameraAction > ctx->camera->cameraAction || ctx->cameraTimer <= 0.0f));
        }
    }

    bool hasScope = false;
    if (playerWeapon.object) {
        unsigned flags = playerWeapon.data ? playerWeapon.data->uiFlags : playerWeapon.object->uiFlags;
        hasScope = ((flags >> 21) & 1) != 0;
    }

    while (ctx->advanceCameraShot) {
        ctx->advanceCameraShot = false;
        BGSCameraShot* prevCam = ctx->camera;
        BSSimpleList<BGSCameraShot*>* node = ctx->cameraList;
        if (prevCam) {
            while (node) {
                BGSCameraShot* item = node->m_item;
                node = node->m_pkNext;
                if (item == prevCam)
                    break;
            }
        }
        BGSCameraShot* nextCam = node ? node->m_item : 0;
        if (nextCam) {
            if (prevCam)
                FUN_1404a3510(prevCam);
            ctx->camera = nextCam;
            ctx->cameraTimer = 0.0f;
            ctx->cameraMinTimer = 0.0f;
            ctx->dynamicCamCutTime = -1.0f;
            ctx->dynamicCamShotTimer = 0.0f;
            ctx->dynamicCamActionTime = 0.0f;
            ctx->dynamicCamIntroTime = 0.0f;
            ctx->dynamicCamOutroTime = 0.0f;
        }
        ctx->cameraPathFinished = (nextCam == 0);
        if (!ctx->cameraPathFinished) {
            CommandPtr cmdCopy(*spCommand);
            FUN_140fed8a0(ctx, spAttacker, spTarget, spFirstProjectile, &cmdCopy);
            if (ctx->camera && ((ctx->camera->flags & 8) || ctx->forceFirstPerson)) {
                FUN_14124a230(DAT_1458ceb28);
                if (hasScope) {
                    FUN_14204f590(FUN_14204c1b0(), 1, 2);
                    FUN_140d5e030(DAT_145ac64f0, true, true);
                }
            } else {
                FUN_14124ab10(DAT_1458ceb28);
                if (hasScope)
                    FUN_14204f590(FUN_14204c1b0(), 3, 3);
            }
            if (ctx->camera && !FUN_1404a34c0(ctx->camera)) {
                FUN_140fec3b0(ctx, spCommand->ptr, spAttacker, spTarget, spFirstProjectile, spLastProjectile);
                if (!FUN_1404a34c0(ctx->camera))
                    ctx->advanceCameraShot = true;
            }
        }
    }

    if (ctx->camera) {
        if (FUN_1404a34c0(ctx->camera)) {
            if (ctx->dollyToNewPos && ctx->dollyStartTime < 0.0f) {
                ctx->dollyStartTime = playbackTimer;
                FUN_141249d70(DAT_1458ceb28, &ctx->dollyStartingPos, true);
            }
            NiPoint3 camPos;
            FUN_141249d70(DAT_1458ceb28, &camPos, true);
            NiPointer<NiAVObject> camTarget(FUN_1404a54a0(ctx->camera));
            if (camTarget) {
                float dx = camTarget->worldTranslate.x - camPos.x;
                float dy = camTarget->worldTranslate.y - camPos.y;
                float dz = camTarget->worldTranslate.z - camPos.z;
                if (sqrtf(dy * dy + dx * dx + dz * dz) <= DAT_143726bb8 &&
                    (*spCommand)->action != VATSCommand::Action9 &&
                    ctx->camera->cameraAction != BGSCameraShot::Fly) {
                    FUN_1404a5600(false);
                    FUN_14124a230(DAT_1458ceb28);
                    NiPointer<TESObjectREFR> cmdTarget;
                    FUN_14000ab60(&ctx->cameraCommand->target, &cmdTarget);
                    if (ctx->imagespaceMod && cmdTarget)
                        ctx->imagespaceMod->target = cmdTarget->methods->get3DFirst(cmdTarget, false);
                    if (hasScope) {
                        unsigned gs = DAT_145aa4388->state.gunState;
                        if (gs == 6 || gs == 8) {
                            FUN_14204f590(FUN_14204c1b0(), 1, 2);
                            FUN_140d5e030(DAT_145ac64f0, true, true);
                        }
                    }
                }
            }
            NiPoint3 invalidPt;
            invalidPt.x = DAT_1438487e0;
            invalidPt.y = DAT_1438487e4;
            invalidPt.z = DAT_1438487e8;
            FUN_1404a4050(ctx->camera, playbackTimer, &invalidPt);
            if (ctx->dollyToNewPos && ctx->dollyTime > 0.0f) {
                float dx = camPos.x - ctx->dollyStartingPos.x;
                float dy = camPos.y - ctx->dollyStartingPos.y;
                float dz = camPos.z - ctx->dollyStartingPos.z;
                if (sqrtf(dy * dy + dx * dx + dz * dz) > DAT_143726ba0 &&
                    ctx->cameraAction != BGSCameraShot::Shoot) {
                    if (ctx->dollyPercentage == 0.0f && !ctx->playCameraZoomSounds)
                        FUN_1412be320(DAT_142d58ea8);
                    ctx->dollyPercentage = (playbackTimer - ctx->dollyStartTime) / ctx->dollyTime;
                    if (ctx->dollyPercentage < DAT_142c48d60) {
                        NiPoint3 interp;
                        interp.x = dx * ctx->dollyPercentage + ctx->dollyStartingPos.x;
                        interp.y = dy * ctx->dollyPercentage + ctx->dollyStartingPos.y;
                        interp.z = dz * ctx->dollyPercentage + ctx->dollyStartingPos.z;
                        FUN_14124abb0(DAT_1458ceb28, &interp);
                    } else {
                        ctx->dollyToNewPos = false;
                    }
                } else {
                    ctx->dollyToNewPos = false;
                }
            }
            float timeMult = ctx->dollyToNewPos ? DAT_142c4b194 : ctx->camera->globalTimeMult;
            FUN_141b139a0(&DAT_145b5b6c0, timeMult, false);
            if (ctx->transitionImagespaceMod) {
                float pct = ctx->dollyPercentage;
                if (pct > DAT_142c4b1a0)
                    pct = DAT_142c48d60 - pct;
                ctx->transitionImagespaceMod->strength = DAT_143726b10 * pct;
            }
        } else {
            FUN_141b139a0(&DAT_145b5b6c0, DAT_142c48d60, false);
        }
    }

    if (!ctx->camera && !(*spCommand)->bActionExecuteSuccess)
        (*spCommand)->fireShots = 0;
}
}   // namespace f4m_140fe23e0
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
