// src/f4staging/f4blk_140e50000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140e58310
namespace f4m_140e58310 {
class TESObjectREFR;
class TESWorldSpace;
class PackageTarget;
class BSNavmeshInfo;
class BSPathingCell;
class BSPathingAvoidNodeArray;
class BSPathingStreamWrite;
class BSPathingStreamRead;
class Pathing;
class ObjectstoAcquire;
struct KeySource;

class TESForm {
public:
    virtual ~TESForm();
    bool IsDisabled() const { return (formFlags >> 11) & 1; }
    bool IsDeleted() const { return (formFlags >> 5) & 1; }
    bool IsActorReference() const { return formType == 0x41; }

protected:
    struct ReferenceMethods {
        void* beforeIsDead[0x600 / sizeof(void*)];
        bool (*isDead)(const TESObjectREFR*, bool);
    };
    const ReferenceMethods& GetReferenceMethods() const {
        return **reinterpret_cast<const ReferenceMethods* const*>(this);
    }

private:
    const void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
    char remainingFormData[5];
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void DecRefCount() {
        if ((_InterlockedDecrement(&refCountAndHandle) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCountAndHandle;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    float GetDistanceSqFromReference(const TESObjectREFR*, bool, bool, bool) const;
    float GetDistanceSqFromPoint(const NiPoint3&) const;
    bool IsDead(bool excludeEssential) const { return GetReferenceMethods().isDead(this, excludeEssential); }

    char beforePosition[0xd0 - sizeof(TESForm) - sizeof(BSHandleRefObject)];
    NiPoint3 position;
    char afterPosition[0x110 - 0xdc];
};

enum DETECTION_PRIORITY { kAmbushDetectionPriority = 3 };

class Actor : public TESObjectREFR {
public:
    bool GetShouldAttackActor(Actor*, char);
    int RequestDetectionLevel(Actor*, DETECTION_PRIORITY);
    bool StartCombat(Actor*, Actor*);
    float GetHeight() const;
    float GetSneakHeight(bool) const;
    bool CanSneak() const;
    bool SetPathfindingGoal(class BSPathingLocation&, float, BSPathingAvoidNodeArray*);

    void SetAmbushing(bool ambushing) {
        if (ambushing)
            actionFlags |= kAmbushing;
        else
            actionFlags &= ~kAmbushing;
    }

private:
    enum { kAmbushing = 1u << 30 };
    char beforeActionFlags[0x130 - sizeof(TESObjectREFR)];
    unsigned int actionFlags;
};

class PlayerCharacter : public Actor {
public:
    bool BlocksSleepInterrupt() const { return (sleepFlags & (1 << 3)) != 0; }

private:
    char beforeSleepFlags[0xdfc - sizeof(Actor)];
    unsigned char sleepFlags;
};

// The handle manager retains the resolved object. This local ABI view leaves release to the caller.
template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}
    T* get() const { return object; }

private:
    NiPointer(const NiPointer&);
    NiPointer& operator=(const NiPointer&);
    T* object;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
    unsigned int value;
};

template <class T, class Storage = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle {
    Storage value;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>&, NiPointer<T>&);
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandleManager;

class TESPackage {
public:
    const NiPoint3 GetSecondLocationCoord(Actor*);
    const NiPoint3 GetLocationCoord(Actor*);
    float GetPackageRadiusActorToLocation(Actor*, bool);
    void SetNeverRun(TESObjectREFR*, bool);
    TESWorldSpace* GetSecondLocationWorld(Actor*);
    bool IsTargetAtSecondLocation(Actor*, float);
    bool UsesCover() const { return (ambushFlags & 1) != 0; }

    char beforeAmbushFlags[0x2a];
    unsigned char ambushFlags;
    char beforeTarget[0x40 - 0x2b];
    PackageTarget* target;
};

void* Lookup_AndAssign(void*, void*, void*, KeySource*);

class BSPathingLocation {
public:
    BSPathingLocation(Pathing* pathing, NiPoint3& position, TESWorldSpace* world) {
        Lookup_AndAssign(pathing, this, &position, reinterpret_cast<KeySource*>(world));
    }
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation&);

    NiPoint3 position;
    const BSNavmeshInfo* navMesh;
    const BSTArrayBase* navMeshes;
    BSPathingCell* cell;
    unsigned short triangle;
    unsigned char locationType;
    unsigned char clientData;
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest*) const;
    virtual void Write(BSPathingStreamWrite&) const;
    virtual void Read(BSPathingStreamRead&);
    virtual void OnRead();
    virtual void OnUpdate();
    virtual bool UpdateRequest();

    void IncRef() { _InterlockedIncrement(&refCount); }
    long DecRef() { return _InterlockedDecrement(&refCount); }
    void SetStart(const BSPathingLocation& location) {
        const unsigned char oldClientData = start.clientData;
        start = location;
        start.clientData = oldClientData;
    }

    long refCount;
    unsigned int requestFlags;
    BSPathingLocation start;
    char beforeStandingHeight[0xc4 - 0x40];
    float standingHeight;
    char remainingRequestData[0x140 - 0xc8];
};

class PathingRequest : public BSPathingRequest {
public:
    virtual ~PathingRequest();
};

class PathingRequestCover : public PathingRequest {
public:
    PathingRequestCover();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest*) const;
    virtual void Write(BSPathingStreamWrite&) const;
    virtual void Read(BSPathingStreamRead&);

    char beforeSearchRadius[0x14c - 0x140];
    float searchRadius;
    float sneakingHeight;
    float coverHeightTolerance;
    unsigned int maxCoverPoints;
    bool canSneak;
    char coverCriteria[3];
    unsigned short coverFlags;
    char beforeThreatPositions[2];
    NiPoint3 threatPosition;
    NiPoint3 threatDirection;
};

template <class T>
struct BSPathfindingTemporary : public T {
    BSPathfindingTemporary() { this->IncRef(); }
    virtual ~BSPathfindingTemporary() { this->DecRef(); }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* value) : object(value) {
        if (object)
            object->IncRef();
    }
    ~BSTSmartPointer() {
        T* const value = object;
        if (value && value->DecRef() == 0)
            delete value;
    }

private:
    T* object;
};

class PathingCoverLocation {
public:
    virtual ~PathingCoverLocation();
    BSPathingLocation location;
    char coverData[0x68 - 8 - sizeof(BSPathingLocation)];
};

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

protected:
    void* heap;
    void* data;
    unsigned int capacity;
};

extern "C" void FUN_141b10d00(BSTArrayBase*);
extern "C" void FUN_141b10fc0(BSTArrayBase*);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { FUN_141b10d00(this); }
    ~BSTArray() {
        T* item = GetData();
        if (item) {
            DestroyItems(item, size);
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    T* GetData() const { return static_cast<T*>(this->data); }

private:
    static void DestroyItems(T* first, unsigned int count) {
        if (count) {
            size_t remaining = count;
            do {
                first->~T();
                ++first;
            } while (--remaining);
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

class Pathing {
public:
    unsigned int GetCoverPoints(const BSTSmartPointer<PathingRequestCover>&, BSScrapArray<PathingCoverLocation>&);
};

struct HighProcessData {
    char beforeAcquireRetryDelay[0x3a4];
    float acquireRetryDelay;
    char beforeHasCoverGoal[0x585 - 0x3a8];
    bool hasCoverGoal;
};

class AIProcess {
public:
    bool SetTargetForPackage(Actor*);
    void AddToProcedureIndexRunning(Actor*, int);

private:
    void ProcessAmbushWait_High(Actor*);
    void ProcessWander_High(Actor*, const NiPoint3*, float);

    char beforeHigh[0x10];
    HighProcessData* high;
    char beforeAcquireObject[0x88 - 0x18];
    ObjectstoAcquire* currentAcquireObject;
    char beforeTarget[0xbc - 0x90];
    BSPointerHandle<TESObjectREFR> target;
};

extern "C" TESPackage* FUN_140e2a710(AIProcess*);
extern "C" bool FUN_140daf7c0(const Actor*); // IsPathingComplete.
extern "C" PlayerCharacter* DAT_145aa4388;
extern "C" Pathing* DAT_1458cd038;
extern "C" float DAT_14371bc00; // Maximum distance for starting an ambush against the player.
extern "C" float DAT_145b5b6d0; // Frame duration.

static_assert(sizeof(TESForm) == 0x20, "form layout");
static_assert(sizeof(TESObjectREFR) == 0x110, "reference layout");
static_assert(sizeof(BSPathingLocation) == 0x30, "pathing location layout");
static_assert(sizeof(PathingCoverLocation) == 0x68, "cover location layout");
static_assert(sizeof(PathingRequestCover) == 0x180, "cover request layout");
static_assert(sizeof(BSScrapArray<PathingCoverLocation>) == 0x20, "scrap array layout");

// src: PC_PDB_2019 0x140e58310
void AIProcess::ProcessAmbushWait_High(Actor* actor)
{
    TESPackage* package = FUN_140e2a710(this);
    NiPoint3 secondLocation = package->GetSecondLocationCoord(actor);
    const float coverRadius = package->GetPackageRadiusActorToLocation(actor, false);
    NiPointer<TESObjectREFR> targetRef;
    ObjectRefHandleManager::GetSmartPointer(target, targetRef);

    if (actor->GetShouldAttackActor(DAT_145aa4388, -1) &&
        actor->RequestDetectionLevel(DAT_145aa4388, kAmbushDetectionPriority) > 0) {
        const float alertRadius = DAT_14371bc00;
        if (!(DAT_145aa4388->GetDistanceSqFromReference(actor, false, false, true) > alertRadius * alertRadius)) {
            actor->StartCombat(DAT_145aa4388, nullptr);
            actor->SetAmbushing(false);
            high->hasCoverGoal = false;
        }
    }

    TESObjectREFR* reference = targetRef.get();
    if (package->target) {
        if (reference && !reference->IsDisabled()) {
            if (reference->IsDeleted()) {
                package->SetNeverRun(reference, true);
                actor->SetAmbushing(false);
                high->hasCoverGoal = false;
                AddToProcedureIndexRunning(actor, 2);
                goto releaseTarget;
            }
            if (reference->IsDead(true) && !currentAcquireObject) {
                package->SetNeverRun(reference, true);
                actor->SetAmbushing(false);
                high->hasCoverGoal = false;
                goto releaseTarget;
            }
        } else {
            if (!(high->acquireRetryDelay > 0.0f)) {
                SetTargetForPackage(actor);
                if (!reference)
                    high->acquireRetryDelay = 10.0f;
            } else {
                high->acquireRetryDelay -= DAT_145b5b6d0;
            }
        }
    }

    {
        const float distance = actor->GetDistanceSqFromPoint(package->GetLocationCoord(actor));
        const float outerRadius = package->GetPackageRadiusActorToLocation(actor, false) + 50.0f;
        if (distance > outerRadius * outerRadius) {
            actor->SetAmbushing(false);
            high->hasCoverGoal = false;
            AddToProcedureIndexRunning(actor, -1);
        } else if (package->UsesCover()) {
            if (!high->hasCoverGoal) {
                {
                    BSPathfindingTemporary<PathingRequestCover> coverRequest;
                    Pathing* pathing = DAT_1458cd038;
                    BSPathingLocation coverOrigin(pathing, secondLocation, package->GetSecondLocationWorld(actor));
                    coverRequest.SetStart(coverOrigin);
                    coverRequest.searchRadius = coverRadius;
                    coverRequest.coverHeightTolerance = 1024.0f;
                    coverRequest.maxCoverPoints = 200;
                    coverRequest.standingHeight = actor->GetHeight();
                    coverRequest.sneakingHeight = actor->GetSneakHeight(false);
                    coverRequest.canSneak = actor->CanSneak();
                    BSScrapArray<PathingCoverLocation> coverPoints;
                    const unsigned int found = DAT_1458cd038->GetCoverPoints(
                        BSTSmartPointer<PathingRequestCover>(&coverRequest), coverPoints);
                    if (found && coverPoints.size) {
                        PathingCoverLocation* bestCover = coverPoints.GetData();
                        BSPathingLocation* goal = bestCover ? &bestCover->location : nullptr;
                        actor->SetPathfindingGoal(*goal, -1.0f, nullptr);
                        high->hasCoverGoal = true;
                    }
                }
                reference = targetRef.get();
            } else {
                actor->SetAmbushing(true);
            }
        } else if (package->GetPackageRadiusActorToLocation(actor, false) > 400.0f) {
            ProcessWander_High(actor, &actor->position, package->GetPackageRadiusActorToLocation(actor, false));
        }
    }

    if (reference) {
        {
            const bool atSecondLocation = package->IsTargetAtSecondLocation(actor, -1.0f);
            Actor* targetActor = nullptr;
            if (reference->IsActorReference())
                targetActor = static_cast<Actor*>(reference);
            if (atSecondLocation && targetActor &&
                (reference != DAT_145aa4388 || !DAT_145aa4388->BlocksSleepInterrupt())) {
                FUN_140daf7c0(actor);
                if (!actor->GetShouldAttackActor(targetActor, -1)) {
                    actor->StartCombat(targetActor, nullptr);
                    high->hasCoverGoal = false;
                    actor->SetAmbushing(false);
                }
            }
        }
    releaseTarget:
        reference->DecRefCount();
    }
}
}   // namespace f4m_140e58310
