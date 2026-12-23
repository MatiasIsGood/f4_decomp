// src/f4staging/f4blk_1406d0000_6_f2_mnipoint3copy-nipoint3math-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "MemoryManager.h"
#include <float.h>
#include <intrin.h>
#include <math.h>
#include <xmmintrin.h>

// @f4 0x1406d67b0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1406d67b0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// Every declaration below carries throw(): the unit was built without /EHsc (PDB unit flags), the pack flags add it, and
// the listing has no unwind state, so nothing called here may be seen as throwing.

// The thread's current memory context id (thread-local, +0x9c0 in the TLS block; no symbol in the map).
extern __declspec(thread) unsigned DAT_146a8c9c0;
inline unsigned GetMemoryContext() throw() { return DAT_146a8c9c0; }
inline void SetMemoryContext(unsigned auiContext) throw() { DAT_146a8c9c0 = auiContext; }
struct BSMemoryContextScope {
    explicit BSMemoryContextScope(unsigned auiContext) throw() : uiPrevious(GetMemoryContext()) { SetMemoryContext(auiContext); }
    ~BSMemoryContextScope() throw() { SetMemoryContext(uiPrevious); }
    unsigned uiPrevious;
};

// The kit NiPoint3A is data-only and not 16-aligned; the listing subtracts the two reference locations packed (movaps
// load, subps with a 16-aligned temporary), so the engine's SSE subtraction is written on an aligned derived class.
class __declspec(align(16)) NiPoint3ASSE : public NiPoint3A {
public:
    NiPoint3ASSE() throw() {}
    NiPoint3ASSE(const NiPoint3& arPt) throw() { x = arPt.x; y = arPt.y; z = arPt.z; }
    NiPoint3ASSE operator-(const NiPoint3ASSE& arPt) const throw() { NiPoint3ASSE result; _mm_store_ps(&result.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&arPt.x))); return result; }
};

struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() throw() : uiRefCount(0) {}
    long uiRefCount;
};
// One template parameter (the PDB type also names the BSTSmartPointerIntrusiveRefCount policy): every callee that takes
// one is declared under its FUN_ placeholder, so the decorated name never has to match.
template <class T> struct BSTSmartPointer {
    T* ptr;
    BSTSmartPointer(T* p = 0) throw() : ptr(p) { if (p) p->IncRef(); }
    template <class U> BSTSmartPointer(const BSTSmartPointer<U>& other) throw() : ptr(other.ptr) { if (other.ptr) other.ptr->IncRef(); }
    ~BSTSmartPointer() throw() { T* old = ptr; if (old) old->DecRef(); }
    BSTSmartPointer& operator=(const BSTSmartPointer& other) throw() {
        T* p = other.ptr;
        T* old = ptr;
        if (p != old) { if (p) p->IncRef(); ptr = p; if (old) old->DecRef(); }
        return *this;
    }
    template <class U> void operator=(const BSTSmartPointer<U>& other) throw() {
        U* p = other.ptr;
        T* old = ptr;
        if (p) p->IncRef();
        ptr = p;
        if (old) old->DecRef();
    }
    T* operator->() const throw() { return ptr; }
};
template <class T> class NiPointer {
public:
    T* ptr;
    NiPointer() throw() : ptr(0) {}
    NiPointer(T* p) throw() : ptr(p) { if (p) p->IncRefCount(); }
    ~NiPointer() throw() { if (ptr) ptr->DecRefCount(); }
    NiPointer& operator=(T* p) throw() {
        T* old = ptr;
        if (old != p) { if (p) p->IncRefCount(); ptr = p; if (old) old->DecRefCount(); }
        return *this;
    }
    NiPointer& operator=(const NiPointer& other) throw() { return *this = other.ptr; }
    void reset() throw() {
        if (ptr) {
            NiPointer previous;
            previous.ptr = ptr;
            ptr = 0;
        }
    }
    T* operator->() const throw() { return ptr; }
};

class IMovementParameters : public BSIntrusiveRefCounted {
public:
    virtual ~IMovementParameters() throw();
    void IncRef() throw() { _InterlockedIncrement(&uiRefCount); }
    void DecRef() throw() { if (_InterlockedExchangeAdd(&uiRefCount, -1) - 1 == 0) delete this; }
};
extern float DAT_14373d498, DAT_14373d49c, DAT_14373d4a0;
// The listing stores the three default scales in order before the four actor values; as plain members of
// MovementParameters the third default is stored after the speed, so they are a sub-object with its own constructor.
struct MovementScale { MovementScale() throw() : fA(DAT_14373d498), fB(DAT_14373d49c), fC(DAT_14373d4a0) {} float fA, fB, fC; };
class MovementParameters : public IMovementParameters {
public:
    MovementParameters(float afSpeed, float afDecel, float afAccel, float afAngleAccel) throw()
        : fSpeed(afSpeed), fDecel(afDecel), fAccel(afAccel), fAngleAccel(afAngleAccel) {}
    virtual ~MovementParameters() throw();
    MovementScale Scale;
    float fSpeed, fDecel, fAccel, fAngleAccel;
};

class BSPathingAvoidNodeArray;
extern void FUN_1406d84d0(BSPathingAvoidNodeArray*) throw();
class BSPathingAvoidNodeArray {
public:
    char nodes[24];
    long uiRefCount;
    void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount() throw() { FUN_1406d84d0(this); }
};

// Private: the kit BSPathingLocation is data-only (flag-only header); the listing calls its operator= and destructor.
class BSPathingLocation {
public:
    NiPoint3 Location;
    void *pNavMesh, *pNavMeshes, *spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
    void ClearAlternateTangent() throw() { uiClientData &= ~2; }
    void MarkStartTangent() throw() { uiClientData |= 1; }
    BSPathingLocation& operator=(const BSPathingLocation&) throw();
    ~BSPathingLocation() throw();
};
struct BSPathingStart {
    BSPathingLocation Location;
    float fHeading;
    void SetLocation(const BSPathingLocation& loc) throw() { unsigned char data = Location.uiClientData; Location = loc; Location.uiClientData = data; }
    void SetHeading(float angle) throw() { fHeading = angle; Location.ClearAlternateTangent(); Location.MarkStartTangent(); }
};
class BSPathingGoal {
public:
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
    void SetLocation(const BSPathingLocation& loc) throw() { unsigned char data = Location.uiClientData; Location = loc; Location.uiClientData = data; }
    void SetPathThroughGoal() throw() { Location.ClearAlternateTangent(); Location.MarkStartTangent(); }
    void SetHeading(float heading, float tolerance) throw() {
        Location.uiClientData &= ~8;
        Location.uiClientData |= 4;
        TargetPoint.x = heading;
        if (tolerance != FLT_MIN) fTargetAngleTolerance = tolerance;
    }
};
class BSPathingRequest {
public:
    virtual ~BSPathingRequest() throw();
    void IncRef() throw() { _InterlockedIncrement(&uiRefCount); }
    void DecRef() throw() { if (_InterlockedDecrement(&uiRefCount) == 0) delete this; }
    void SetDestination(const BSPathingLocation&) throw();
    void SetActorAvoidanceParametersAllActors() throw();
    long uiRefCount;
    BSPathingStart Start;                                  // 0x10
    BSPathingGoal Goal;                                    // 0x48
    NiPointer<BSPathingAvoidNodeArray> spAvoidNodeArray;   // 0x98 (Restrictions)
    char areaRestrictions[0xb0 - 0xa0];
    float fPreferredCostFactor, fTangentSmoothingFactor;   // 0xb0 (SearchParameters)
    unsigned short uiRetryCount, uiSearchFlags;            // 0xb8, 0xba
    char pad_bc[4];
    char actorDimensions[0x18];                            // 0xc0 (ActorAttributes)
    unsigned uiActorFlags;                                 // 0xd8
    unsigned char ucTraversalFlags;                        // 0xdc
    char actorAvoidance[0x100 - 0xdd];
    BSTSmartPointer<IMovementParameters> spDefaultParameters;   // 0x100
    char meanderAndIdle[0x140 - 0x108];
};
extern void* FUN_1400030d0(size_t) throw();
class PathingRequest : public BSPathingRequest {
public:
    static void* operator new(size_t n) throw() { return FUN_1400030d0(n); }
    // The listing's second plain-request allocation calls the memory manager directly instead of operator new.
    static void* operator new(size_t n, MemoryManager& arHeap) throw() { return arHeap.Allocate(n, 0, false); }
    static void operator delete(void*) throw();
    static void operator delete(void*, MemoryManager&) throw();
    PathingRequest() throw();
};
class PathingRequestFlee : public PathingRequest {
public:
    PathingRequestFlee() throw();
    float fFleeDistance;
};

class TESObjectCELL : public TESForm {
public:
    char cellData[0x40 - 0x20];
    unsigned short cellFlags;
    bool IsInterior() const throw() { return (cellFlags & 1) != 0; }
};
class TESWorldSpace;
class DoorTeleportData;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceState[0xb8 - 0x30];
    TESObjectCELL* pParentCell;          // 0xb8
    char angle[0x10];
    NiPoint3ASSE location;               // 0xd0
    char referenceTail[0x110 - 0xe0];
    DoorTeleportData* GetTeleport() const throw();
};
// The user copy constructor on BSPointerHandle is what the listing shows: GetHandle returns through a hidden pointer and
// GetClosestAvoidedRef takes its by-value handle by address (r8 = the returned temporary).
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
    BSPointerHandle() throw() { this->value = 0; }
    BSPointerHandle(const BSPointerHandle& h) throw() { this->value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject* pObject;
};
extern HandleEntry DAT_1438cd030[];
// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer (const handle). The game's unit saw this
// header template's body: the listing keeps spteleportDoor's slot as an unaliased local after the two look-ups (its
// release is dropped on the branch that tested it null, and its load is hoisted over the request stores), which the
// compiler only does when it has compiled the callee itself. Carried unmodified as a second body under its FUN_ name.
// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const RefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut) throw()
{
    const unsigned int iBits = aHandle.value;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(rEntry.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut.reset();
    }
    return spSmartPointerOut.ptr != 0;
}
extern bool FUN_14000ab60(RefHandle&, NiPointer<TESObjectREFR>&) throw();
extern RefHandle FUN_14000aac0(TESObjectREFR*) throw();
extern RefHandle DAT_1438cce04;

class BGSWorldLocation {
public:
    BGSWorldLocation() throw();
    NiPoint3 Point;
    TESForm* pSpace;
};
extern NiPoint3 DAT_145c08da0;
inline BGSWorldLocation::BGSWorldLocation() throw() : Point(DAT_145c08da0), pSpace(0) {}
class DoorTeleportData {
public:
    void GetTeleportWorldLocation(BGSWorldLocation&) throw();
};

// Slot numbers are from the listing (+0x30 .. +0x78); the member names are descriptive, the PDB facts do not name them.
class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation() throw();
    virtual void Slot1() throw();
    virtual void Slot2() throw();
    virtual void Slot3() throw();
    virtual void Slot4() throw();
    virtual void Slot5() throw();
    virtual float GetHeading() const throw();                  // slot 6
    virtual const NiPoint3& GetLocation() const throw();       // slot 7
    virtual TESObjectCELL* GetCell() const throw();            // slot 8
    virtual TESWorldSpace* GetWorldSpace() const throw();      // slot 9
    virtual void Slot10() throw();
    virtual void Slot11() throw();
    virtual void Slot12() throw();
    virtual bool HasHeading() const throw();                   // slot 13
    virtual bool IsPathThrough() const throw();                // slot 14
    virtual float GetHeadingTolerance() const throw();         // slot 15
};

class TESPackage;
extern int FUN_140718fc0(const TESPackage*) throw();   // TESPackage::QMaxSpeed: the enum comes back as int (mov edx, eax feeds the unsigned char parameter)
class Actor;
class AIProcess {
public:
    bool StopCurrentIdle(Actor&, bool, bool) throw();
};
extern TESPackage* FUN_140e2a710(AIProcess*) throw();
class ActorState {
public:
    void* vtbl;
    unsigned flags[2];
    unsigned short GetMoveModeForMaxSpeed(unsigned char) throw();
protected:
    friend class BGSProcedureFleeExecState;   // DoSetMoveMode is protected in the PDB; the listing calls it directly
    bool DoSetMoveMode(unsigned short) throw();
};
class TESRace : public TESForm {
public:
    char raceData[0x1a0 - 0x20];
    unsigned dataFlags;
    bool HasFlag(unsigned bit) const throw() { return (dataFlags >> bit) & 1; }
};
// The two Actor virtuals the listing calls (+0x578 with a bool, +0x638 returning the heading) through a typed view of
// the vtable, instead of declaring 200 virtual slots.
struct ActorDispatch {
    void* slots0[175];
    void (*Slot175)(Actor*, bool) throw();
    void* slots176[23];
    float (*GetHeading)(const Actor*) throw();
};
class Actor : public TESObjectREFR {
public:
    char actorHead[0x128 - 0x110];
    ActorState actorState;               // 0x128
    char processState[0x300 - 0x138];
    AIProcess* pCurrentProcess;          // 0x300
    char actorData[0x418 - 0x308];
    TESRace* pRace;                      // 0x418
    ActorDispatch* Dispatch() const throw() { return *reinterpret_cast<ActorDispatch* const*>(this); }
    unsigned char GetTraversalFlags() const throw();
    float GetNormalizedAngleAcceleration() const throw();
    float GetNormalizedSpeedFromMoveMode(bool, bool) const throw();
};
extern float FUN_140d875a0(const Actor*) throw();
extern float FUN_140d87570(const Actor*) throw();
extern bool FUN_140dae310(Actor*, const BSTSmartPointer<BSPathingRequest>&) throw();   // Actor::SetPathfindingGoal
extern bool FUN_140dae680(Actor*, const BSTSmartPointer<PathingRequestFlee>&) throw();
class Pathing {
public:
    BSPathingLocation MakePathingLocation(const Actor*) throw();
    BSPathingLocation MakePathingLocation(const NiPoint3&, TESObjectREFR*) throw();
    BSPathingLocation MakePathingLocation(const BGSWorldLocation&) throw();
    BSPathingLocation MakePathingLocation(const NiPoint3&, TESObjectCELL*, TESWorldSpace*) throw();
    BSPathingLocation MakePathingLocation(const IAIWorldLocation& arLocation) throw() {
        return MakePathingLocation(arLocation.GetLocation(), arLocation.GetCell(), arLocation.GetWorldSpace());
    }
};
extern Pathing* DAT_1458cd038;
extern bool FUN_1410b4a90(TESObjectREFR*, const NiPoint3&, NiPoint3&, float) throw();

struct BGSProcessContextData {
    Actor* pActor;
};
class BGSProcessContext {
public:
    BGSProcessContextData* pData;
};
extern bool FUN_1406c0d00(BGSProcessContext&, bool) throw();
class BGSAIOperationsMeter {
public:
    bool CheckAndLogPermissionForPathing() throw();
};
extern BGSAIOperationsMeter* DAT_145a01710;
extern float DAT_14371b438, DAT_1437274b8, DAT_1437274a0;

class BGSProcedureFleeExecState {
public:
    virtual ~BGSProcedureFleeExecState() throw();
    const IAIWorldLocation* pLocation;                    // 0x08
    void* pTravelExecState;                               // 0x10
    BSTSmartPointer<BSPathingRequest> spRequest;          // 0x18
    NiPoint3 pFleePoint;                                  // 0x20
    float fFleeDist;                                      // 0x2c
    float fFleeDestinationRadius;                         // 0x30
    float fAvoidNodeRadius;                               // 0x34
    float fDialogueTimer;                                 // 0x38
    float fMaxDistRemaining;                              // 0x3c
    char AvoidRefsA[0x18];                                // 0x40
    RefHandle hTeleportDoor;                              // 0x58
    RefHandle hRefFleeTo;                                 // 0x5c
protected:
    void StartFleeDialogue(BGSProcessContext&) throw();
    RefHandle GetClosestAvoidedRef(RefHandle) throw();
    BSPathingAvoidNodeArray* CreateAvoidNodeArray(const Actor&) throw();
    void BuildPath(BGSProcessContext& arContext, bool abRideHorse) throw();
};

// src: PC_PDB_2019 0x1406d67b0
void BGSProcedureFleeExecState::BuildPath(BGSProcessContext& arContext, bool abRideHorse) throw()
{
    if (FUN_1406c0d00(arContext, abRideHorse))
        return;
    if (!DAT_145a01710->CheckAndLogPermissionForPathing())
        return;
    Actor* pActor = arContext.pData->pActor;
    AIProcess* pProcess = pActor->pCurrentProcess;
    TESObjectCELL* pCell = pActor->pParentCell;
    NiPointer<TESObjectREFR> spfleeToRef;
    FUN_14000ac90(RefHandle(hRefFleeTo), spfleeToRef);
    NiPointer<TESObjectREFR> spteleportDoor;
    FUN_14000ac90(RefHandle(hTeleportDoor), spteleportDoor);
    if (pProcess) {
        TESPackage* pPackage = FUN_140e2a710(pProcess);
        if (pPackage)
            pActor->actorState.DoSetMoveMode(pActor->actorState.GetMoveModeForMaxSpeed(FUN_140718fc0(pPackage)));
    }
    float fDist = fFleeDist;
    fMaxDistRemaining = 0.0f;
    if (!(fDist > DAT_14371b438)) {
        if (pCell && pCell->IsInterior())
            fDist = DAT_1437274b8;
        else
            fDist = DAT_1437274a0;
    }
    pActor->Dispatch()->Slot175(pActor, true);
    if (pProcess)
        pProcess->StopCurrentIdle(*pActor, false, true);
    StartFleeDialogue(arContext);
    if (!pLocation && !spteleportDoor.ptr) {
        RefHandle havoidRef = GetClosestAvoidedRef(FUN_14000aac0(pActor));
        NiPointer<TESObjectREFR> spavoidRef;
        FUN_14000ab60(havoidRef, spavoidRef);
        NiPoint3ASSE avoidLoc(static_cast<const NiPoint3&>(spavoidRef->location));
        // A plain NiPoint3 copied out of the packed difference: the listing stores the 16-byte temporary once, then works
        // on x and y in registers; z is cleared so Unitize normalizes in the plane.
        NiPoint3 away = pActor->location - avoidLoc;
        away.z = 0.0f;
        away.Unitize();
        NiPoint3 fleeLoc(away.x * fDist + avoidLoc.x, away.y * fDist + avoidLoc.y, pActor->location.z);
        if (FUN_1410b4a90(pActor, pActor->location, fleeLoc, -1.0f)) {
            BSTSmartPointer<PathingRequest> sprequest(new PathingRequest);
            sprequest->ucTraversalFlags = pActor->GetTraversalFlags();
            sprequest->Start.SetLocation(DAT_1458cd038->MakePathingLocation(pActor));
            sprequest->SetDestination(DAT_1458cd038->MakePathingLocation(fleeLoc, pActor));
            sprequest->uiActorFlags = (sprequest->uiActorFlags & ~4u) | ((unsigned(!pActor->pRace->HasFlag(20)) | 2u) << 2);
            float fRadius = fFleeDestinationRadius;
            if (!(fRadius > 0.0f))
                fRadius = FLT_MAX;
            sprequest->Goal.fGoalRadius = fRadius;
            {
                NiPointer<BSPathingAvoidNodeArray> spavoidNodes(CreateAvoidNodeArray(*pActor));
                sprequest->spAvoidNodeArray = spavoidNodes;
            }
            sprequest->Start.SetHeading(pActor->Dispatch()->GetHeading(pActor));
            sprequest->SetActorAvoidanceParametersAllActors();
            sprequest->Goal.SetPathThroughGoal();
            FUN_140dae310(pActor, BSTSmartPointer<BSPathingRequest>(sprequest));
            spRequest = sprequest;
        } else {
            BSMemoryContextScope scope(0x4a);
            BSTSmartPointer<PathingRequestFlee> spfleeRequest(new PathingRequestFlee);
            spfleeRequest->ucTraversalFlags = pActor->GetTraversalFlags();
            spfleeRequest->Start.SetLocation(DAT_1458cd038->MakePathingLocation(pActor));
            spfleeRequest->uiActorFlags = (spfleeRequest->uiActorFlags & ~4u) | ((unsigned(!pActor->pRace->HasFlag(20)) | 2u) << 2);
            float fRadius = fFleeDestinationRadius;
            if (!(fRadius > 0.0f))
                fRadius = FLT_MAX;
            spfleeRequest->Goal.fGoalRadius = fRadius;
            {
                NiPointer<BSPathingAvoidNodeArray> spavoidNodes(CreateAvoidNodeArray(*pActor));
                spfleeRequest->spAvoidNodeArray = spavoidNodes;
            }
            spfleeRequest->fFleeDistance = fDist;
            spfleeRequest->Start.SetHeading(pActor->Dispatch()->GetHeading(pActor));
            spfleeRequest->uiSearchFlags |= 1;
            spfleeRequest->Goal.Location.uiFlags |= 2;
            spfleeRequest->SetActorAvoidanceParametersAllActors();
            spfleeRequest->Goal.SetPathThroughGoal();
            FUN_140dae680(pActor, spfleeRequest);
            spRequest = spfleeRequest;
        }
        if (spRequest.ptr) {
            BSTSmartPointer<MovementParameters> spparameters(new MovementParameters(
                pActor->GetNormalizedSpeedFromMoveMode(false, false), FUN_140d87570(pActor), FUN_140d875a0(pActor),
                pActor->GetNormalizedAngleAcceleration()));
            spRequest->spDefaultParameters = BSTSmartPointer<IMovementParameters>(spparameters);
        }
    } else {
        BSMemoryContextScope scope(0x4a);
        BSTSmartPointer<PathingRequest> sprequest(new (MemoryManager::Instance()) PathingRequest);
        sprequest->ucTraversalFlags = pActor->GetTraversalFlags();
        sprequest->Start.SetLocation(DAT_1458cd038->MakePathingLocation(pActor));
        sprequest->uiActorFlags = (sprequest->uiActorFlags & ~4u) | ((unsigned(!pActor->pRace->HasFlag(20)) | 2u) << 2);
        float fRadius = fFleeDestinationRadius;
        if (!(fRadius > 0.0f))
            fRadius = FLT_MAX;
        sprequest->Goal.fGoalRadius = fRadius;
        {
            NiPointer<BSPathingAvoidNodeArray> spavoidNodes(CreateAvoidNodeArray(*pActor));
            sprequest->spAvoidNodeArray = spavoidNodes;
        }
        sprequest->Start.SetHeading(pActor->Dispatch()->GetHeading(pActor));
        sprequest->uiSearchFlags |= 1;
        if (spteleportDoor.ptr) {
            DoorTeleportData* pTeleport = spteleportDoor->GetTeleport();
            BGSWorldLocation teleportWorldLoc;
            pTeleport->GetTeleportWorldLocation(teleportWorldLoc);
            sprequest->Goal.SetLocation(DAT_1458cd038->MakePathingLocation(teleportWorldLoc));
            hTeleportDoor = DAT_1438cce04;
        } else {
            // Named local: the listing loads the pathing singleton before the three virtual calls and keeps it in r15.
            Pathing* pPathing = DAT_1458cd038;
            sprequest->Goal.SetLocation(pPathing->MakePathingLocation(pLocation->GetLocation(), pLocation->GetCell(), pLocation->GetWorldSpace()));
            if (pLocation->HasHeading())
                sprequest->Goal.SetHeading(pLocation->GetHeading(), pLocation->GetHeadingTolerance());
            if (pLocation->IsPathThrough())
                sprequest->Goal.SetPathThroughGoal();
        }
        sprequest->SetActorAvoidanceParametersAllActors();
        FUN_140dae310(pActor, BSTSmartPointer<BSPathingRequest>(sprequest));
        spRequest = sprequest;
    }
}
}   // namespace f4m_1406d67b0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
