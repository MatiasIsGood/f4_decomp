#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include <float.h>
#include <intrin.h>
#include <math.h>

struct Actor;
struct TESPackage;
struct TESObjectREFR;
struct TESWorldSpace;
struct PackageLocation
{
    TESObjectREFR *GetLocReference() const;
};
class DoorTeleportData;
struct ActorPackage;

#include "NiPoint3.h"

#include "Actor.h"
struct ReferenceQueries
{
    void *precedingMethods[0x600 / sizeof(void *)];
    bool (*IsDead)(TESObjectREFR *, bool);
    void *actorPackageMethods[56];
    void (*InitiateGetUpPackage)(Actor *);
    void *actorMethodsAfterGetUp[4];
    bool (*QueryCombatController)(const Actor *); // src: inferred 0x140dff280
};

static const ReferenceQueries *Queries(const TESObjectREFR *reference)
{
    return *reinterpret_cast<const ReferenceQueries *const *>(reference);
}
template <class T> class NiPointer
{
  public:
    T *ptr;
    NiPointer() : ptr(nullptr)
    {
    }
    void Swap(NiPointer &other)
    {
        T *old = ptr;
        ptr = other.ptr;
        other.ptr = old;
    }
    T *operator->() const { return ptr; }
    operator T *() const { return ptr; }
    NiPointer &operator=(const NiPointer &other)
    {
        if (ptr != other.ptr)
        {
            T *previous = ptr;
            if (other.ptr)
                static_cast<BSHandleRefObject *>(other.ptr)->IncRefCount();
            ptr = other.ptr;
            if (previous)
                static_cast<BSHandleRefObject *>(previous)->DecRefCount();
        }
        return *this;
    }
    NiPointer &operator=(T *incoming)
    {
        T *previous = ptr;
        if (previous != incoming)
        {
            if (incoming)
                static_cast<BSHandleRefObject *>(incoming)->IncRefCount();
            ptr = incoming;
            if (previous)
                static_cast<BSHandleRefObject *>(previous)->DecRefCount();
        }
        return *this;
    }
    ~NiPointer()
    {
        if (ptr)
            static_cast<BSHandleRefObject *>(ptr)->DecRefCount();
    }

  private:
    NiPointer(const NiPointer &);
};
typedef NiPointer<TESObjectREFR> RefHandlePtr;

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface
{
  public:
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> Handle;
    static bool GetSmartPointer(Handle &handle, NiPointer<T> &reference);
};
// src: inferred from the handle lookup at 0x14000ab60.
struct HandleTableEntry
{
    unsigned int state;
    BSHandleRefObject *object;
};
static_assert(sizeof(HandleTableEntry) == 16, "handle entry size");
extern HandleTableEntry DAT_1438cd030[];

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(Handle &handle, NiPointer<T> &reference)
{
    const unsigned int bits = handle.iBits;
    if (bits)
    {
        const unsigned int index = bits & 0x1fffff;
        const unsigned int generation = bits & 0x3e00000;
        const HandleTableEntry &entry = DAT_1438cd030[index];
        reference = static_cast<T *>(entry.object);
        if (!(entry.state & (1u << 26)) ||
            (entry.state & 0x3e00000) != generation ||
            (reference.ptr->BSHandleRefObject::m_uiRefCount >> 11) != index)
        {
            handle.iBits = 0;
            reference = nullptr;
        }
    }
    else
    {
        reference = nullptr;
    }
    return reference.ptr != nullptr;
}

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ReferenceHandles;
typedef ReferenceHandles::Handle ObjectRefHandle;

struct MiddleHighProcessData
{
    char initialFields[0xdc];
    NiPoint3 furniturePosition;
    NiPoint3 lastSeenPosition;
    char trackingFields[0x3a4 - 0xf4];
    ObjectRefHandle hCurrentFurniture;
    char movementFields[0x418 - 0x3a8];
    float moveSpeed;
    char markerFields[0x478 - 0x41c];
    unsigned int markerIndex;
    char markerTail[0x494 - 0x47c];
    unsigned short furnitureAnimation;
};
static_assert(offsetof(MiddleHighProcessData, markerIndex) == 0x478, "marker index");
struct HighProcessData // src: reasoned from field accesses in ProcessActivate_High
{
    unsigned char pad0[0x368];
    float hourToProcess;
    unsigned char pad1[0x78];
    float idleTimer;
    unsigned char pad2[0x189];
    unsigned char greetingState;
    unsigned char pad3[2];
    unsigned char b574;
    unsigned char pad4[3];
    unsigned char b578;
    unsigned char pad5[3];
    unsigned char b57c;
    bool BeginIdle()
    {
        if (b578)
            return false;
        b578 = true;
        return true;
    }

};

struct ObjectstoAcquire
{
    ObjectRefHandle reference;
    TESBoundObject *object;
    int count;
};
#include "AIProcess.h"

extern const float DAT_142c9bdc0;
extern const __m128 DAT_142c4a520;
extern const float DAT_142c4b1b8;
extern const float DAT_142c5b754;
extern const float DAT_142d4259c;
extern const float DAT_142d425a0;
extern float DAT_14371afb8;
extern float DAT_14371b438;
extern float DAT_14371c2a8;
extern float DAT_14371c2c0;
extern float DAT_143794ca0;
extern const int *DAT_143797790[];
extern unsigned __int64 DAT_1458d0ac0;
extern unsigned __int64 DAT_1459d6f18;
extern Actor *DAT_145aa4388;
extern float DAT_145b5b6d0;

template <class T> struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T *object)
    {
        if (object)
            object->IncRef();
    }
    static void Release(T *object)
    {
        if (object && object->DecRef() == 0)
            delete object;
    }
};

template <class T, template <class> class RefPolicy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
  public:
    T *pPtr;
    BSTSmartPointer() : pPtr(nullptr)
    {
    }
    explicit BSTSmartPointer(T *object) : pPtr(object)
    {
        RefPolicy<T>::Acquire(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer &other) : pPtr(other.pPtr)
    {
        RefPolicy<T>::Acquire(pPtr);
    }
    template <class U> BSTSmartPointer(const BSTSmartPointer<U, RefPolicy> &other) : pPtr(other.pPtr)
    {
        RefPolicy<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        RefPolicy<T>::Release(pPtr);
    }
    BSTSmartPointer &operator=(const BSTSmartPointer &other)
    {
        if (other.pPtr != pPtr)
        {
            T *previous = pPtr;
            RefPolicy<T>::Acquire(other.pPtr);
            pPtr = other.pPtr;
            RefPolicy<T>::Release(previous);
        }
        return *this;
    }
};

// src: reasoned from the intrusive reference count at request offset 8.
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : refCount(0)
    {
    }
    mutable volatile long refCount;
    unsigned IncRef() const
    {
        return _InterlockedIncrement(&refCount);
    }
    unsigned DecRef() const
    {
        return _InterlockedDecrement(&refCount);
    }
};

void *AllocateDefaultAlignedBytes(size_t size);

class BSPathingRequest : public BSIntrusiveRefCounted
{
  public:
    virtual ~BSPathingRequest();
    char firstFields[0x48 - 0xc];
    float speed;
    char fields4c[8];
    float turnRadius;
    char fields58[0x83 - 0x58];
    unsigned char goalFlags;
    char fields84[0xba - 0x84];
    unsigned short requestFlags;
    char tail[0x140 - 0xbc];

};
class PathingRequest : public BSPathingRequest
{
  public:
    static void *operator new(size_t size) throw()
    {
        return AllocateDefaultAlignedBytes(size);
    }
    PathingRequest();
    virtual ~PathingRequest();
};
static_assert(offsetof(BSPathingRequest, refCount) == 8, "intrusive reference count");
static_assert(offsetof(BSPathingRequest, speed) == 0x48, "pathing speed");
static_assert(sizeof(PathingRequest) == 0x140, "allocated pathing request");

extern "C"
{
    TESPackage *FUN_14008b6a0(const ExtraDataList *);
    bool FUN_14040c750(TESObjectREFR *, TESObjectREFR *, TESBoundObject *, int, bool, bool, bool);
    TESWorldSpace *FUN_14040f290(TESObjectREFR *);
    float FUN_14040f5b0(const TESObjectREFR *, const NiPoint3 &);
    float FUN_14040f6f0(const TESObjectREFR *, const TESObjectREFR *, bool, bool, bool);
    bool FUN_14047bc70(TESObjectREFR *, unsigned int, bool);
    bool FUN_14047c9a0(const TESObjectREFR *);
    DoorTeleportData *FUN_14047fc20(const TESObjectREFR *);
    NiPoint3 *FUN_14047fc40(TESObjectREFR *);
    char FUN_140d1dac0(void *);
    float FUN_140d1dae0(void *);
    bool FUN_140d79b00(Actor *, bool);
    void FUN_140d892e0(Actor *, bool);
    void FUN_140da6e10(Actor *, TESPackage *, char);
    bool FUN_140da8850(const Actor *);
    TESPackage *FUN_140da8e60(const Actor *);
    bool FUN_140dae310(Actor *, const BSTSmartPointer<BSPathingRequest> &);
    bool FUN_140dae3f0(Actor *, const NiPoint3 &, TESObjectCELL *, TESWorldSpace *, float, void *);
    bool FUN_140dae940(Actor *, NiPoint3, float);
    bool FUN_140daea10(Actor *, float, float);
    void FUN_140daf050(Actor *, const BSTSmartPointer<BSPathingRequest> &, const NiPoint3 &, TESObjectCELL *,
                       TESWorldSpace *, float, void *, bool);
    bool FUN_140daf7c0(Actor *);
    bool FUN_140daf800(Actor *);
    bool FUN_140daf860(Actor *);
    bool FUN_140db86e0(const Actor *);
    bool FUN_140db8730(const Actor *);
    bool FUN_140e22fe0(ActorState *, unsigned short);
    void FUN_140e2a1f0(AIProcess *, bool);
    void FUN_140e2a2a0(AIProcess *, Actor *, const ObjectRefHandle &);
    void FUN_140e2a310(AIProcess *);
    int FUN_140e2a690(const AIProcess *);
    TESPackage *FUN_140e2a710(AIProcess *);
    void FUN_140e2a770(AIProcess *, int);
    void FUN_140e2a800(AIProcess *, Actor *, int);
    bool FUN_140e352d0(AIProcess *, Actor &, unsigned int, TESBoundObject *, TESObjectREFR *);
    bool FUN_140e3c770(const AIProcess *, Actor *);
    void FUN_140e45250(AIProcess *, Actor *, TESObjectREFR *);
    void FUN_140e454a0(AIProcess *, Actor *, bool);
    void FUN_140e6fbc0(AIProcess *, Actor &, unsigned int);
    bool FUN_140e6fe70(AIProcess *, Actor *);
    TESPackage *FUN_140e72bb0(AIProcess *);
    ActorPackage *FUN_140e72d30(AIProcess *);
    void FUN_140e72ea0(AIProcess *, Actor *);
    void FUN_140e73370(AIProcess *, Actor &);
    bool FUN_140e75840(AIProcess *, Actor &, bool);
    int FUN_140f02c80(int);
}

struct Owner_140e33e70;
Owner_140e33e70 *ReleaseOwner(Owner_140e33e70 *, unsigned);
void SetByteBitAtDEMask1(unsigned char *, bool);

static_assert(offsetof(HighProcessData, idleTimer) == 0x3e4, "activation timer");
static_assert(offsetof(HighProcessData, b574) == 0x574, "high process flag");

// src: inferred from PackageSchedule::Copy and the default constructor.
struct PackageSchedule
{
    unsigned char calendar[5];
    unsigned char padding[3];
    unsigned int duration;
};
static_assert(offsetof(PackageSchedule, duration) == 8, "package schedule duration");

struct TESPackage : TESForm // src: PC_PDB_2019
{
    const NiPoint3 GetLocationCoord(Actor *);
    TESObjectREFR *GetLocationReference(Actor *);
    float GetPackageRadiusActorToRefTarget(Actor *, bool);
    const PackageSchedule *GetSchedule() const { return &schedule; }

    bool UsesLocationGoal() const
    {
        return ((flags >> 2) & 1u) != 0;
    }
    bool GetOncePerDay();
    bool GetIsCreated();
    void SetNeverRun(TESObjectREFR *, bool);

    virtual bool IsActorAtLocation(Actor *, bool, float, bool);
    virtual bool IsActorAtSecondLocation(Actor *, Actor *, bool, float, bool);
    virtual bool IsActorAtRefTarget(Actor *, int);

    unsigned int flags;
    unsigned char type;
    unsigned char pad1[0x13];
    PackageLocation *location;
    unsigned char locationFields[0x50 - 0x40];
    PackageSchedule schedule;
    unsigned char scheduleEnd[0xc0 - 0x5c];
    int procedureType;
};

static_assert(offsetof(TESPackage, schedule) == 0x50, "package schedule");
static_assert(offsetof(TESPackage, flags) == 0x20, "package flags");
static_assert(offsetof(TESPackage, procedureType) == 0xc0, "package procedure type");

static inline bool PackageForcesRun(const ActorPackage &package)
{
    return ((package.iModifiedPackageFlag >> 13) & 1u) != 0;
}


static __forceinline void ReleaseAcquire(AIProcess *process)
{
    if (process->pAcquireObject)
        ReleaseOwner(reinterpret_cast<Owner_140e33e70 *>(process->pAcquireObject), 1);
    process->pAcquireObject = nullptr;
}
static __forceinline void FinishAcquisition(AIProcess *process, TESPackage *package)
{
    if (process->pAcquireObject && process->iNumberItemsActivate <= 0)
        FUN_140e2a770(process, FUN_140f02c80(package->procedureType) - 1);
    else if (process->pAcquireObject)
    {
        FUN_140e2a310(process);
        ReleaseAcquire(process);
    }
}
static __forceinline void EndProcedureAction(AIProcess *process, TESPackage *package)
{
    SetByteBitAtDEMask1(reinterpret_cast<unsigned char *>(process), true);
    const int type = package->procedureType;
    if (DAT_143797790[type][FUN_140e2a690(process)] == 0x37)
        FUN_140e2a1f0(process, true);
}
static inline Actor *AsActor(TESObjectREFR *reference)
{
    return reference->cFormType == 0x41 ? static_cast<Actor *>(reference) : nullptr;
}

// ActorState.h supplies an unresolved declaration for DoGetSitSleepState at slot 36.
static inline const ActorState &GetActorState(const Actor &actor)
{
    const size_t stateOffset = sizeof(TESObjectREFR) + sizeof(MagicTarget);
    static_assert(sizeof(TESObjectREFR) + sizeof(MagicTarget) == 0x128, "ActorState subobject");
    const unsigned char *object = reinterpret_cast<const unsigned char *>(&actor);
    return *reinterpret_cast<const ActorState *>(object + stateOffset);
}

static inline unsigned int GetSitSleepState(const ActorState &state)
{
    struct StateQueries
    {
        void *precedingMethods[36];
        unsigned int (*DoGetSitSleepState)(const ActorState &);
    };
    const StateQueries *queries = *reinterpret_cast<const StateQueries *const *>(&state);
    return queries->DoGetSitSleepState(state);
}

static __forceinline void ConfigureFurnitureGoal(const BSTSmartPointer<PathingRequest> &request, AIProcess *process,
                                                 Actor *actor, TESObjectREFR *target, TESObjectCELL *const &targetCell, bool useEntryMarker, float minimumRotation)
{
    {
        BSTSmartPointer<BSPathingRequest> base(request);
        TESObjectCELL *cell = targetCell;
        TESWorldSpace *world = FUN_14040f290(target);
        FUN_140daf050(actor, base, process->pMiddleHigh->furniturePosition, cell, world,
                      useEntryMarker ? DAT_142c5b754 : DAT_142c4b1b8, nullptr, false);
    }
    float turn = DAT_14371c2a8 * DAT_143794ca0;
    const float movementSpeed = process->pMiddleHigh->moveSpeed;
    request.pPtr->goalFlags &= ~8;
    request.pPtr->goalFlags |= 4;
    request.pPtr->speed = movementSpeed;
    if (turn != minimumRotation)
        request.pPtr->turnRadius = turn;
    if (useEntryMarker)
        request.pPtr->requestFlags &= ~1;
    else
        request.pPtr->goalFlags = (request.pPtr->goalFlags & ~2) | 1;
}

static __forceinline bool HasEntryPosition(const NiPoint3 &position)
{
    return NiPoint3::ZERO != position;
}

// src: inferred from the ordered comparisons of the squared door distance and radius.
static inline int CompareSquaredDistance(float distanceSquared, float radiusSquared)
{
    if (distanceSquared < radiusSquared)
        return -1;
    if (distanceSquared > radiusSquared)
        return 1;
    return 0;
}

static inline bool IsDeletedReference(const TESObjectREFR &reference)
{
    return ((reference.iFormFlags >> 5) & 1u) != 0;
}

static inline bool IsDisabledReference(const TESObjectREFR &reference)
{
    return ((reference.iFormFlags >> 11) & 1u) != 0;
}

bool FUN_140e55980(AIProcess *process, Actor *actor, bool iterate) // src: PC_PDB_2019 0x140e55980
{
    bool result;
    const unsigned int advanceWhenInvalid = iterate;
    bool pathingFailed;
    bool stationary;
    unsigned int sitSleepState = GetSitSleepState(GetActorState(*actor));
    if (sitSleepState != 3 && sitSleepState != 0)
        return false;

    TESPackage *package = FUN_140e2a710(process);
    TESPackage *packageExtra = FUN_14008b6a0(actor->spExtraList.pPtr);
    float minimumRotation;
    RefHandlePtr targetOwner;
    ReferenceHandles::GetSmartPointer(process->hTarget, targetOwner);
    if (!targetOwner || IsDeletedReference(*targetOwner))
    {
        FUN_140e6fe70(process, actor);
        ReferenceHandles::GetSmartPointer(process->hTarget, targetOwner);
    }
    TESObjectREFR *target = targetOwner;
    if (!target || IsDeletedReference(*target) || IsDisabledReference(*target))
    {
        if (target && IsDeletedReference(*target))
            package->SetNeverRun(target, true);
        if (static_cast<unsigned char>(advanceWhenInvalid))
            FUN_140e2a800(process, actor, 1);
        return false;
    }
    if (Queries(target)->IsDead(target, true) && process->pAcquireObject == nullptr)
    {
        TESPackage *runOnce = FUN_140e72bb0(process);
        if (package == runOnce)
            FUN_140d892e0(actor, false);
        else
            package->SetNeverRun(target, true);
        return false;
    }

    ObjectRefHandle originalTarget = process->hTarget;
    if (package->type == 0x1c)
    {
        if (target == DAT_145aa4388 && process->pHigh != nullptr && process->pHigh->b574 != 0)
        {
            if (FUN_14040f6f0(DAT_145aa4388, reinterpret_cast<TESObjectREFR *>(actor), false, false, true) >
                    DAT_142d425a0 &&
                FUN_140daf7c0(DAT_145aa4388) && packageExtra != nullptr)
            {
                if (FUN_14040f5b0(actor, packageExtra->GetLocationCoord(actor)) > DAT_142d4259c)
                {
                    FUN_140d892e0(actor, false);
                    return false;
                }
            }
        }
    }

    TESObjectREFR *locationRef = package->GetLocationReference(actor);
    if ((locationRef && FUN_14047c9a0(locationRef)) || sitSleepState == 3)
    {
        const TESForm *object = reinterpret_cast<const TESForm *>(target->data.pObjectReference);
        if (object->IsHeadingMarker() || target->data.pObjectReference == reinterpret_cast<void *>(DAT_1459d6f18))
        {
            FUN_140e45250(process, actor, locationRef);
            return true;
        }
    }
    {
        DoorTeleportData *teleport = FUN_14047fc20(target);
        bool moveMode = false;
        float packageRadius = package->GetPackageRadiusActorToRefTarget(actor, false);
        bool isFurniture = FUN_14047c9a0(target);
        minimumRotation = DAT_142c9bdc0;

        if (isFurniture)
        {
            RefHandlePtr furniture;
            ReferenceHandles::GetSmartPointer(process->pMiddleHigh->hCurrentFurniture, furniture);
            if (furniture && furniture != target && (sitSleepState == 3 || sitSleepState == 7))
                Queries(actor)->InitiateGetUpPackage(actor);
            else
                furniture = targetOwner;
            if (sitSleepState != 0)
                moveMode = true;
            if (furniture != nullptr && sitSleepState == 0)
            {
                if (FUN_14047bc70(target, process->pMiddleHigh->markerIndex, true) && !FUN_140daf7c0(actor))
                {
                    FUN_140e6fbc0(process, *actor, 9);
                    FUN_140e2a310(process);
                    return false;
                }
            }
            if (process->pMiddleHigh->markerIndex == 0xffffffffu)
            {
                TESObjectCELL *const &targetCell = targetOwner->pParentCell;
                if (actor->pParentCell == targetCell)
                {
                    process->pMiddleHigh->hCurrentFurniture = process->hTarget;
                    if (FUN_140e75840(process, *actor, false))
                    {
                        if (HasEntryPosition(process->pMiddleHigh->furniturePosition))
                        {
                            furniture = targetOwner;
                            BSTSmartPointer<PathingRequest> request(new PathingRequest());
                            ConfigureFurnitureGoal(request, process, actor, target, targetCell, true, minimumRotation);
                            if (!FUN_140dae310(actor, request))
                                return false;
                        }
                    }
                    else
                    {
                        FUN_140e6fbc0(process, *actor, 9);
                        if (iterate)
                            if (package->procedureType == 2)
                                FUN_140e2a800(process, actor, -1);
                            else
                                FUN_140e2a800(process, actor, 1);
                        return false;
                    }
                }
            }
        }
        if (teleport != nullptr)
        {
            NiPoint3 *door = FUN_14047fc40(target);
            const NiPoint3 delta = *door - actor->data.Location;
            float distSq = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
            float limit = DAT_14371b438 * DAT_14371b438;
            if (CompareSquaredDistance(distSq, limit) <= 0)
                moveMode = true;
        }
        else if (!moveMode)
        {
            moveMode = package->IsActorAtRefTarget(actor, 0);
        }
        pathingFailed = FUN_140daf860(actor);
        if (!moveMode && !pathingFailed)
        {
            TESPackage *runOnce = FUN_140e72bb0(process);
            if ((!runOnce || FUN_140e72bb0(process)->type != 0x1c) && FUN_140d79b00(actor, false))
            {
                if (package->type == 0x1c && package->location && package->location->GetLocReference() &&
                    FUN_14047c9a0(package->location->GetLocReference()))
                    return false;
                Queries(actor)->InitiateGetUpPackage(actor);
                return false;
            }
            const NiPoint3 &goal = target->data.Location;
            const NiPoint3 &last = process->pMiddleHigh->lastSeenPosition;
            __declspec(align(16)) NiPoint3A delta;
            delta.x = last.x - goal.x;
            delta.y = last.y - goal.y;
            delta.z = last.z - goal.z;
            const __m128 xyz = _mm_load_ps(&delta.x);
            __m128 sum = _mm_mul_ps(xyz, xyz);
            __m128 yz = _mm_shuffle_ps(sum, sum, 0x66);
            sum = _mm_add_ss(sum, yz);
            yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
            sum = _mm_add_ss(sum, yz);
            __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(sum, sum, 0));
            float distance = _mm_cvtss_f32(_mm_and_ps(length, _mm_cmpneq_ps(length, DAT_142c4a520)));
            if (FUN_140daf7c0(actor) ||
                distance > (DAT_14371afb8 < packageRadius * 0.75f ? DAT_14371afb8 : packageRadius * 0.75f))
            {
                if (teleport)
                {
                    TESObjectCELL *cell = target->pParentCell;
                    TESWorldSpace *world = FUN_14040f290(target);
                    if (!FUN_140dae3f0(actor, *FUN_14047fc40(target), cell, world, packageRadius, nullptr))
                        return false;
                }
                else if (FUN_14047c9a0(target))
                {
                    process->pMiddleHigh->hCurrentFurniture = process->hTarget;
                    if (FUN_140e75840(process, *actor, false))
                    {
                        if (HasEntryPosition(process->pMiddleHigh->furniturePosition))
                        {
                            BSTSmartPointer<PathingRequest> request(new PathingRequest());
                            ConfigureFurnitureGoal(request, process, actor, target, target->pParentCell, false, minimumRotation);
                            if (!FUN_140dae310(actor, request))
                                return false;
                        }
                    }
                    else
                    {
                        FUN_140e6fbc0(process, *actor, 9);
                        FUN_140e2a310(process);
                        if (iterate)
                            FUN_140e2a800(process, actor, 1);
                        return false;
                    }
                }
                else
                {
                    if (AsActor(target) != nullptr)
                        GetSitSleepState(GetActorState(*AsActor(targetOwner)));
                    TESObjectCELL *cell = target->pParentCell;
                    TESWorldSpace *world = FUN_14040f290(target);
                    const bool reached = FUN_140dae3f0(actor, goal, cell, world, packageRadius, nullptr);
                    if (!reached)
                    {
                        result = reached;
                        goto doneActivate;
                    }
                }
                process->pMiddleHigh->lastSeenPosition = goal;
            }
            if (FUN_140daf7c0(actor))
                return false;
            ActorPackage *actorPackage = FUN_140e72d30(process);
            const unsigned char forceRun = actor->bForceRun;
            if (forceRun || PackageForcesRun(*actorPackage) ||
                Queries(actor)->QueryCombatController(actor) || package->type == 0x15)
                FUN_140e22fe0(&static_cast<ActorState &>(*actor), 0x80);
            return false;
        }
    }

    FUN_140e2a2a0(process, actor, ObjectRefHandle(originalTarget));
    if (!FUN_140daf860(actor))
    {
        const TESForm *object = reinterpret_cast<const TESForm *>(target->data.pObjectReference);
        if (object->IsHeadingMarker() && !FUN_140daf860(actor))
            FUN_140daea10(actor, target->data.Angle.z, DAT_143794ca0 * DAT_14371c2c0);
        else if (target != actor && AsActor(target) != nullptr && sitSleepState != 3)
        {
            if (sitSleepState == 7)
            {
                Queries(actor)->InitiateGetUpPackage(actor);
                return true;
            }
            FUN_140dae940(actor, targetOwner->data.Location, minimumRotation);
        }
    }
    if (iterate)
    {
        if (target == DAT_145aa4388 && !pathingFailed && !FUN_140e3c770(AsActor(target)->pCurrentProcess, actor))
            return false;
        if (!pathingFailed && FUN_140daf7c0(actor))
        {
            if (process->pAcquireObject && !FUN_14047c9a0(target) && AsActor(target) == nullptr)
            {
                RefHandlePtr acquired;
                ReferenceHandles::GetSmartPointer(process->pAcquireObject->reference, acquired);
                FUN_140e45250(process, actor, acquired);
                stationary = !FUN_140db86e0(actor) && !FUN_140db8730(actor);
                if (stationary)
                {
                    if (!process->pHigh->b578)
                    {
                        process->pHigh->b578 = true;
                        FUN_140e45250(process, actor, target);
                        if (FUN_140e352d0(process, *actor, 0x2b, target->data.pObjectReference, target))
                        {
                            process->pHigh->idleTimer = 1.0f;
                            return false;
                        }
                        process->pHigh->idleTimer = 0.0f;
                    }
                    if (!(process->pHigh->idleTimer > 0.0f))
                    {
                        if (acquired)
                            FUN_14040c750(acquired, actor, process->pAcquireObject->object,
                                          process->pAcquireObject->count, false, false, false);
                        --process->iNumberItemsActivate;
                        process->pHigh->b578 = false;
                        FUN_140e454a0(process, actor, true);
                        if (process->iNumberItemsActivate <= 0)
                        {
                            FUN_140e2a800(process, actor, 1);
                            SetByteBitAtDEMask1(reinterpret_cast<unsigned char *>(process), true);
                            FUN_140e2a1f0(process, true);
                            process->pHigh->b578 = false;
                        }
                    }
                    else
                        process->pHigh->idleTimer -= DAT_145b5b6d0;
                }
                goto cleanupAcquire;
            }
            if (AsActor(target) == nullptr && !FUN_14047c9a0(target))
            {
                if (!process->pHigh->b578)
                {
                    process->pHigh->b578 = true;
                    FUN_140e45250(process, actor, target);
                    FUN_140e352d0(process, *actor, 0x2b, target->data.pObjectReference, target);
                    return false;
                }
                FUN_140e2a800(process, actor, 1);
                ObjectstoAcquire *item = process->pAcquireObject;
                if (item)
                    FUN_14040c750(target, actor, item->object, item->count, false, false, false);
                else
                    FUN_14040c750(target, actor, nullptr, 1, false, false, false);
                EndProcedureAction(process, package);
                FUN_140e454a0(process, actor, true);
                process->pHigh->b578 = false;
                goto completedAcquire;
            }
            if (FUN_14047c9a0(target))
            {
                if (sitSleepState == 3 || sitSleepState == 7)
                {
                    FUN_140e2a800(process, actor, 1);
                    EndProcedureAction(process, package);
                    return true;
                }
                if (!process->pMiddleHigh->furnitureAnimation)
                {
                    FUN_140e2a800(process, actor, 1);
                    {
                        ObjectRefHandle &locationHandle = process->hGenericLocation;
                        locationHandle.iBits = 0;
                    }
                    process->pMiddleHigh->furnitureAnimation = 1;
                    return true;
                }
                FUN_140e73370(process, *actor);
                goto completedAcquire;
            }
            process->pHigh->hourToProcess = FUN_140d1dae0(reinterpret_cast<void *>(DAT_1458d0ac0));
            Actor *enteringActor = AsActor(target);
            if (enteringActor && FUN_140da8850(enteringActor))
            {
                FUN_140e72ea0(enteringActor->pCurrentProcess, enteringActor);
                return false;
            }
            if (package->procedureType == 0x14 && package->GetOncePerDay() &&
                package->GetSchedule() && package->GetSchedule()->duration == 0)
            {
                FUN_140e2a800(process, actor, 2);
                FUN_140da6e10(actor, package, FUN_140d1dac0(reinterpret_cast<void *>(DAT_1458d0ac0)));
            }
            if (!package->GetIsCreated() && Queries(target)->IsDead(target, true) && !process->pAcquireObject)
                package->SetNeverRun(target, true);
            FUN_14040c750(target, actor, nullptr, 1, false, false, false);
            return true;
        }
        if (!package->UsesLocationGoal())
        {
            if (package->type == 2)
            {
                if (Actor *targetActor = AsActor(target))
                {
                    FUN_140e2a800(targetActor->pCurrentProcess, targetActor, 1);
                }
                return true;
            }
            if (!pathingFailed)
            {
                if (process->pHigh->BeginIdle())
                {
                    FUN_140e352d0(process, *actor, 0x2b, target->data.pObjectReference, target);
                    FUN_140e45250(process, actor, target);
                    return false;
                }
                if (process->pAcquireObject)
                {
                    if (FUN_14040c750(target, actor, process->pAcquireObject->object, process->pAcquireObject->count,
                                      false, false, false))
                    {
                        if (process->pAcquireObject)
                        {
                            if (process->iNumberItemsActivate <= process->pAcquireObject->count)
                                FUN_140e2a800(process, actor, 1);
                            if (process->pAcquireObject)
                                ReleaseOwner(reinterpret_cast<Owner_140e33e70 *>(process->pAcquireObject), 1);
                        }
                        else
                            --process->iNumberItemsActivate;
                        process->pAcquireObject = nullptr;
                    }
                    FUN_140e2a310(process);
                    process->pHigh->b578 = false;
                    FUN_140e454a0(process, actor, true);
                    FinishAcquisition(process, package);
                }
                goto acquireSucceeded;
            }
            process->pHigh->b578 = false;
            FUN_140e454a0(process, actor, true);
            if (FUN_14047c9a0(target))
            {
                {
                    TESObjectCELL *cell = target->pParentCell;
                    float radius = 0.0f;
                    TESWorldSpace *world = FUN_14040f290(target);
                    FUN_140dae3f0(actor, process->pMiddleHigh->furniturePosition, cell, world, radius, nullptr);
                }
                return true;
            }
            FinishAcquisition(process, package);
            {
                TESObjectCELL *cell = target->pParentCell;
                float radius = 0.0f;
                TESWorldSpace *world = FUN_14040f290(target);
                FUN_140dae3f0(actor, target->data.Location, cell, world, radius, nullptr);
            }
            return false;
        }
        const bool furnitureGoal = FUN_14047c9a0(target);
        TESObjectCELL *cell = target->pParentCell;
        if (furnitureGoal)
        {
            FUN_140dae3f0(actor, process->pMiddleHigh->furniturePosition, cell, FUN_14040f290(target), 0.0f, nullptr);
        }
        else
        {
            FUN_140dae3f0(actor, target->data.Location, cell, FUN_14040f290(target),
                          package->GetPackageRadiusActorToRefTarget(actor, false), nullptr);
        }
        return false;
    }
    else
    {
        if (!pathingFailed)
        {
            if (FUN_14047c9a0(target))
            {
                if (sitSleepState == 3 || sitSleepState == 7)
                {
                    SetByteBitAtDEMask1(reinterpret_cast<unsigned char *>(process), true);
                    return true;
                }
                if (!process->pMiddleHigh->furnitureAnimation)
                {
                    FUN_140e2a800(process, actor, 1);
                    {
                        ObjectRefHandle &locationHandle = process->hGenericLocation;
                        locationHandle.iBits = 0;
                    }
                    process->pMiddleHigh->furnitureAnimation = 1;
                    return true;
                }
                FUN_140e73370(process, *actor);
                goto completedAcquire;
            }
            if (process->pAcquireObject)
            {
                if (process->pHigh->BeginIdle())
                {
                    FUN_140e352d0(process, *actor, 0x2b, target->data.pObjectReference, target);
                    FUN_140e45250(process, actor, target);
                    return false;
                }
                if (FUN_14040c750(target, actor, process->pAcquireObject->object, process->pAcquireObject->count, false,
                                  false, false))
                {
                    if (process->pAcquireObject && process->iNumberItemsActivate <= process->pAcquireObject->count)
                        FUN_140e2a800(process, actor, 1);
                    ReleaseAcquire(process);
                }
                FUN_140e2a310(process);
                process->pHigh->b578 = false;
                FUN_140e454a0(process, actor, true);
                goto completedAcquire;
            }
            if (package->type == 7)
            {
                FUN_140e2a800(process, actor, 1);
                return true;
            }
            if (AsActor(target) != nullptr)
            {
                unsigned int state = GetSitSleepState(GetActorState(*AsActor(targetOwner)));
                if (state == 0 || state == 3 || state == 7)
                    FUN_14040c750(target, actor, nullptr, 1, false, false, false);
                goto completedAcquire;
            }
            if (process->pHigh->BeginIdle())
            {
                FUN_140e352d0(process, *actor, 0x2b, target->data.pObjectReference, target);
                FUN_140e45250(process, actor, target);
                return false;
            }
            if ((process->pHigh && process->pHigh->greetingState) || (process->pHigh && process->pHigh->b57c))
            {
                FUN_140e454a0(process, actor, true);
                FUN_14040c750(target, actor, nullptr, 1, false, false, false);
                process->pHigh->b578 = false;
                FUN_140e2a800(process, actor, 3);
                if (process->pHigh)
                    process->pHigh->b57c = false;
            acquireSucceeded:
                return true;
            }
            goto completedAcquire;
        }
        if (package->UsesLocationGoal())
        {
            {
                TESObjectCELL *cell = target->pParentCell;
                FUN_140dae3f0(actor, target->data.Location, cell, FUN_14040f290(target),
                              package->GetPackageRadiusActorToRefTarget(actor, false), nullptr);
            }
            return false;
        }
        if (package->type == 2)
        {
            if (Actor *targetActor = AsActor(target))
            {
                if (FUN_140da8e60(targetActor) && FUN_140da8e60(targetActor)->procedureType == 6)
                    FUN_140e2a800(targetActor->pCurrentProcess, targetActor, 1);
                else
                {
                    FUN_140e2a800(process, targetActor, -1);
                    return false;
                }
            }
        }
        goto completedAcquire;
    }
completedAcquire:
    stationary = true;
cleanupAcquire:
    if (process->pAcquireObject && !FUN_14047c9a0(target) && (stationary || !FUN_140daf800(actor)))
    {
        ReleaseAcquire(process);
        FUN_140e2a310(process);
        process->pSavedAcquireObject = nullptr;
        return true;
    }
    return false;
doneActivate:
    return result;
}
