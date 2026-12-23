// src/f4staging/f4blk_141140000_f_f5_mbsscraparray-bstarray-nipoint3a-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimeStamp.h"
#include "AITimer.h"
#include "Actor.h"
#include "BSPathingLocation.h"
#include "BSPointerHandle.h"
#include "BSScrapArray.h"
#include "NiPoint3A.h"
#include "NiPointer.h"
#include <float.h>

// @f4 0x14114f7a0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14114f7a0 {
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

struct CombatPathFlag {
    __int64 iFlags;
    CombatPathFlag(__int64 f) : iFlags(f) {}
};
template <class T> class CombatFlagsT {
  public:
    T flags;
    template <class F> CombatFlagsT(const F &f) : flags(f.iFlags) {}
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

// The static lookup takes the handle and the output pointer by reference.
// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
    const unsigned iBits = aHandle.iBits;
    if (iBits) {
        const unsigned iIndex = iBits & 0x1fffff;
        const unsigned iAge = iBits & 0x3e00000;
        HandleEntry &entry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<Actor *>(entry.pObject);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

extern float DAT_145ac7a08;
static inline void StartTimer(AITimer &timer, float duration) {
    timer.fStartTime = DAT_145ac7a08;
    timer.fTargetTime = duration;
}
static inline float Elapsed(const AITimer &timer) { return DAT_145ac7a08 - timer.fStartTime; }
static inline float Elapsed(const AITimeStamp &stamp) { return DAT_145ac7a08 - stamp.fTimeStamp; }
class CombatController {
  public:
    char behaviorState[0x48];
    struct State {
        char targetState[0x48];
        AITimeStamp fTargetLastSeenTimeStamp;
        AITimeStamp LastSeen() const { return fTargetLastSeenTimeStamp; }
    };
    State *pCombatState;
    struct Style {
        char combatParameters[0x1b4];
        float minHoverRange, maxHoverRange;
    };
    Style *pCombatStyle;
    char steering[0x10];
    ActorHandle hAttacker, hTarget;
    char actorState[0x108];
    Actor *spCachedAttacker, *spCachedTarget;
};

class CombatBehaviorController {
  public:
    char state[0x68];
    CombatController *pCombatController;
};
class CombatBehaviorThread {
  public:
    char stackAndExecutionState[0x158];
    CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;

extern const ActorHandle DAT_1438cce04;
// Each lookup reads a separate copy of the controller handle.
struct ActorHandleCopy : ActorHandle {
    ActorHandleCopy(const ActorHandle &h) { iBits = h.iBits; }
    ActorHandleCopy(const ActorHandleCopy &h) { iBits = h.iBits; }
};
struct ActorSource {
    Actor *direct;
    ActorHandleCopy handle;
    ActorSource(Actor *a, const ActorHandle &h) : direct(a), handle(a ? DAT_1438cce04 : h) {}
};
struct ActorRef {
    NiPointer<Actor> held;
    Actor *actor;
    ActorRef(const ActorSource &source) {
        if (source.handle.iBits) {
            FUN_140023870(source.handle, held);
            actor = held;
        } else
            actor = source.direct;
    }
};

extern NiPoint3 DAT_145c08da0;
extern float DAT_14371cc10, DAT_143721aa0, DAT_143721ad0, DAT_143721ab8;
extern unsigned DAT_143721ae8;
class TESWorldSpace;
extern TESWorldSpace *FUN_14040f290(const TESObjectREFR *);
extern float FUN_140d86550(const Actor *);
extern void FUN_1410b2710(TESObjectREFR *, float, NiPoint3 &);
extern float FUN_141b12e50(float, float);
extern bool FUN_1408a0420(const CombatController *, const NiPoint3 &);

extern BSPathingLocation &FUN_1424891f0(BSPathingLocation *, const BSPathingLocation &);
// The temporary location releases its cell immediately after assignment.
extern void FUN_1424891c0(BSPathingLocation *);
class Pathing;
// The member returns the caller's location buffer, which goes straight to assignment.
extern BSPathingLocation &FUN_140768570(Pathing *, BSPathingLocation *, const Actor *);
extern Pathing *DAT_1458cd038;

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
  public:
    ~BSScrapArray() {
        T *p = static_cast<T *>(data);
        if (p) {
            unsigned n = size;
            for (unsigned i = 0; i < n; ++i)
                p[i].~T();
            Deallocate();
            size = 0;
        }
    }
    T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};
// The last argument receives the flight positions that the shuffle consumes.
extern void FUN_1404976f0(const TESWorldSpace *, const NiPoint3 &, float, float, float, float,
                          BSScrapArray<NiPoint3> &);
class CombatPath : public NiRefObject {
  public:
    virtual unsigned GetObjectType() const;
    virtual void SaveGame(class BGSSaveGameBuffer *) const;
    virtual void LoadGame(class BGSLoadGameBuffer *);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    unsigned hActor, eState;
    bool Failed() const { return eState == 6; }
    bool Active() const { return eState >= 1 && eState <= 4; }
};

class PathingRequest {
  public:
    virtual ~PathingRequest();
    void *pathingData;
    BSPathingLocation start;
    char requestState[0x140 - 0x40];
    void SetStart(const BSPathingLocation &loc) {
        unsigned char saved = start.uiClientData;
        FUN_1424891f0(&start, loc);
        start.uiClientData = saved;
    }
};
class PathingRequestFly : public PathingRequest {
    unsigned hRef;
    const void *pIdle;
    float fIdleTargetSpeed, fHeightOffsetMin, fHeightOffsetMax;
    bool bUseHeightOffset;

  public:
    PathingRequestFly();
};
extern void FUN_1410c7fd0(CombatBehaviorThread *, bool);
extern void FUN_1410c7be0(CombatBehaviorThread *);
extern float FUN_14123d3e0(Actor *);
extern float FUN_14123d420(Actor *);
extern bool FUN_140dad120(Actor *);
// The shuffle call receives the address of the local point array.
extern void FUN_141156c20(BSScrapArray<NiPoint3> *);
extern float FUN_1410b6b10(const TESObjectREFR *, const NiPoint3 &);
extern bool FUN_1407a11a0(const PathingRequestFly &, const NiPoint3 &, const NiPoint3 &, float);
extern CombatPath *FUN_1411f84a0(Actor *, const NiPoint3 &, float, CombatFlagsT<__int64>);
// The path factory result goes straight to this folded pointer assignment.
extern NiPointer<CombatPath> &FUN_140863fb0(NiPointer<CombatPath> *, CombatPath *);
extern float DAT_143721b00, DAT_143721b48, DAT_143721b60;
static inline bool Started(const AITimer &t) { return t.fTargetTime > -FLT_MAX; }
static inline bool Expired(const AITimer &t) { return Elapsed(t) >= t.fTargetTime; }

class CombatBehaviorHover {
  public:
    NiPointer<CombatPath> spPath;
    NiPointer<class CombatTrackTargetAimController> spAimController;
    AITimer HoverTimer, StrafeTimer;
    void Update();
};
// src: PC_PDB_2019 0x14114f7a0
void CombatBehaviorHover::Update() {
    CombatController *controller = DAT_146a8c8f0->pController->pCombatController;
    ActorRef spattacker(ActorSource(controller->spCachedAttacker, ActorHandleCopy(controller->hAttacker)));
    Actor *attacker = spattacker.actor;
    if (spPath) {
        spPath->Update();
        if (spPath->Failed()) {
            CombatBehaviorThread *thread = DAT_146a8c8f0;
            FUN_1410c7fd0(thread, true);
            FUN_1410c7be0(thread);
        } else if (!spPath->Active()) {
            if (!Started(HoverTimer))
                StartTimer(HoverTimer, FUN_14123d3e0(attacker));
            StartTimer(StrafeTimer, FUN_14123d420(attacker));
            spPath = 0;
        }
        return;
    }
    if (!Started(HoverTimer)) {
        if (attacker->nFlyState != 3)
            FUN_1410c7be0(DAT_146a8c8f0);
        return;
    }
    if (Expired(HoverTimer)) {
        FUN_140dad120(attacker);
        HoverTimer.fStartTime = -FLT_MAX;
        HoverTimer.fTargetTime = -FLT_MAX;
        return;
    }
    if (Elapsed(HoverTimer) >= DAT_143721b00 &&
        Elapsed(DAT_146a8c8f0->pController->pCombatController->pCombatState->LastSeen()) >= DAT_143721b00) {
        HoverTimer.fTargetTime = -1.0f;
        return;
    }
    if (Elapsed(StrafeTimer) < StrafeTimer.fTargetTime)
        return;
    TESWorldSpace *world = FUN_14040f290(attacker);
    if (world && HoverTimer.fTargetTime + HoverTimer.fStartTime - DAT_145ac7a08 > DAT_143721b48) {
        controller = DAT_146a8c8f0->pController->pCombatController;
        ActorRef sptarget(ActorSource(controller->spCachedTarget, ActorHandleCopy(controller->hTarget)));
        NiPoint3 targetLocation = DAT_145c08da0;
        FUN_1410b2710(sptarget.actor, DAT_14371cc10, targetLocation);
        controller = DAT_146a8c8f0->pController->pCombatController;
        float minimum = controller->pCombatStyle->minHoverRange - DAT_143721aa0;
        float maximum = controller->pCombatStyle->maxHoverRange + DAT_143721aa0;
        BSScrapArray<NiPoint3> strafeLocationArray;
        FUN_1404976f0(world, targetLocation, FUN_140d86550(attacker), minimum, maximum,
                      targetLocation.z + DAT_143721ad0, strafeLocationArray);
        FUN_141156c20(&strafeLocationArray);
        // Both local vectors back aligned SIMD loads and stores.
        __declspec(align(16)) NiPoint3A target(targetLocation);
        __declspec(align(16)) NiPoint3A direction;
        _mm_store_ps(&direction.x, _mm_sub_ps(_mm_load_ps(&attacker->data.Location.x), _mm_load_ps(&target.x)));
        unsigned tested = 0;
        for (unsigned i = 0; i < strafeLocationArray.size && tested < DAT_143721ae8; ++i) {
            NiPoint3 strafeLocation = strafeLocationArray[i];
            float altitude = FUN_141b12e50(targetLocation.z + DAT_143721ab8, targetLocation.z + DAT_143721ad0);
            if (strafeLocation.z <= altitude)
                strafeLocation.z = altitude;
            NiPoint3 delta = strafeLocation - targetLocation;
            float dot = direction.x * delta.x + direction.y * delta.y + direction.z * delta.z;
            if (dot < 0.0f)
                continue;
            const float minimumDistance = DAT_143721b60;
            if (FUN_1410b6b10(attacker, strafeLocation) > minimumDistance * minimumDistance) {
                ++tested;
                PathingRequestFly request;
                BSPathingLocation start;
                request.SetStart(FUN_140768570(DAT_1458cd038, &start, attacker));
                FUN_1424891c0(&start);
                if (FUN_1407a11a0(request, attacker->data.Location, strafeLocation, FUN_140d86550(attacker)) &&
                    FUN_1408a0420(controller, strafeLocation)) {
                    FUN_140863fb0(&spPath, FUN_1411f84a0(attacker, strafeLocation, -1.0f, CombatPathFlag(5)));
                    spPath->Start();
                    break;
                }
            }
        }
    }
    StartTimer(StrafeTimer, spPath ? -FLT_MAX : FUN_14123d420(spattacker.actor));
}
}   // namespace f4m_14114f7a0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
