#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "AITimer.h"
#include "Actor.h"
#include "BSPathingLocation.h"
#include <float.h>
#include <new>
class CombatState {
public:
    char UnreachableTargetArray[0x18];
    CombatController *pCombatController;
    bool bTargetDetected;
    bool bTargetLost, bTargetKnown, bTargetSuspected;
};
class CombatController {
public:
    char controllerState[0x48];
    CombatState *pCombatState;
};
template <class T> class NiPointer {
public:
    T *ptr;
    NiPointer() : ptr(0) {}

    explicit NiPointer(T *p) : ptr(p) {
        if (p)
            _InterlockedIncrement(&p->refCount);
    }
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
    void reset() {
        if (ptr) {
            NiPointer previous;
            previous.ptr = ptr;
            ptr = 0;
        }
    }
    NiPointer &operator=(T *p) {
        if (ptr != p) {
            T *old = ptr;
            if (p)
                p->IncRefCount();
            ptr = p;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
// @f4-second-body 0x140023740
bool FUN_140023740(ActorHandle &handle, NiPointer<Actor> &out) {
    if (handle.iBits) {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned age = handle.iBits & 0x3e00000;
        HandleEntry &entry = DAT_1438cd030[index];
        out = static_cast<Actor *>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (out.ptr->m_uiRefCount >> 11) != index) {
            handle.iBits = 0;
            out = 0;
        }
    } else
        out.reset();
    return out.ptr != 0;
}

// The shared actor declaration omits the heading method. Its sole argument is the actor.
extern float FUN_140db6ec0(Actor const *self);
class CombatActorPtr {
public:
    NiPointer<Actor> spHeld;
    Actor *pActor;
    explicit CombatActorPtr(ActorHandle handle) {
        FUN_140023740(handle, spHeld);
        pActor = spHeld.ptr;
    }
    Actor *Get() const { return pActor; }
};
class CombatCoverLocation : public NiRefObject {
public:
    struct CombatCoverEdge {
        char hEdge[0x18];
        NiPoint3 VertexArray[2], Normal, EdgeVector;
        float fLength;
        unsigned uiCoverKey;
        unsigned short usCoverEdgeIndexArray[2];
        unsigned char alignment[4];
    } CoverEdge;
    char CoverEdgeSegment[0x18];
    NiPoint3 CoverLocation, AttackLocation;
    NiPoint3 ThreatLocation;
};
class CombatPathingSearchArea {
public:
    CombatPathingSearchArea *Clone() const;
};
class BSPathingAvoidNodeArray {
public:
    char nodes[0x18];
    long refCount;
    BSPathingAvoidNodeArray *Clone() const;
};
class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();
    long refCount;
    char pathSettings[0x8c];
    BSPathingAvoidNodeArray *avoidNodes;
    char parameters[0x80];
    char OptionalStartArray[0x18];
    char motionCorrection[8];
    ActorHandle hActor;
    union {
        unsigned Flags;
        unsigned char flagBytes[4];
    };
    float fTargetHeight, fSearchRadius, fSearchDistance;
    CombatPathingSearchArea *spSearchArea;
    void SetSearchArea(CombatPathingSearchArea *);
    void DecRefCount() {
        unsigned count = _InterlockedDecrement(&refCount);
        if (!count)
            delete this;
    }
};
class BSPathingSolution {
public:
    long refCount;
    char nodeArrays[0x9c];
    unsigned nodeCount;
    float ComputeDetailedPathLength() const;
};
template <> class BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> {
public:
    BSPathingSolution *pPtr;
};
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> SolutionPtr;
class CombatCoveredPath;
class CombatPath;
class CombatPath : public NiRefObject {
public:
    ActorHandle hActor;
    unsigned eState, eLastState;
    int eSpeed;
    AITimer RetryTimer, WaitTimer;
    void *spPathController;
    unsigned Flags;
    virtual void PathMethod2();
    virtual void PathMethod3();
    virtual void PathMethod4();
    virtual void PathMethod5();
    bool TestPathFlag(unsigned bit) const { return (Flags >> bit) & 1; }
    bool IsSpecial() const { return (Flags >> 11) & 1; }
    virtual void Start();
    virtual void PathMethod7();
    virtual void PathMethod8();
    virtual void PathMethod9();
    virtual void PathMethod10();
    virtual void PathMethod11();
    virtual void PathMethod12();
    virtual void PathMethod13();
    virtual void PathMethod14();
    virtual void PathMethod15();
    virtual void PathMethod16();
    virtual CombatPathingRequest *GetRequest();
};
template <class T> class CombatFlagsT {
public:
    T bits;
    CombatFlagsT(T flags) : bits(flags) {}
};
class CombatRange;
class CombatCoverSearchData {
public:
    ActorHandle hActor;
    unsigned Flags;
    char searchParameters[0x68];
    class CombatAimController *spAimController;

    CombatCoverSearchData(CombatController *, CombatFlagsT<int>, const CombatRange &, const CombatRange &);
    ~CombatCoverSearchData();
};
class CombatCoverSearch {
public:
    virtual ~CombatCoverSearch();
    virtual void DeleteThis();
    long refCount;
    char searchState[0x16c];
    CombatCoverSearch(const CombatCoverSearchData &);
    void DecRefCount() {
        unsigned count = _InterlockedDecrement(&refCount);
        if (!count)
            DeleteThis();
    }
};
class CombatCoverSearchResult : public NiRefObject {
public:
    CombatCoverSearch *spCoverSearch;
    CombatCoverLocation *spCoverLocation;
    CombatCoverSearchResult(CombatCoverSearch *);
};
class CombatRange {
public:
    float fMinRange, fMaxRange;
    CombatRange(float a, float b) : fMinRange(a), fMaxRange(b) {}
};
struct CombatCoveredPathParameters {
    float fromStart, fromGoal, heading;
    // The request copies the key as the fourth floating-point component, preserving all bits.
    union {
        unsigned coverKey;
        float keyValue;
    };
    CombatCoveredPathParameters() {}
    CombatCoveredPathParameters(float start, float goal, float angle, unsigned key)
        : fromStart(start), fromGoal(goal), heading(angle), coverKey(key) {}
};
class CombatPathRequestCovered {
public:
    CombatPathingRequest *spRequest;
    CombatCoverSearch *spCoverSearch;
    BSPathingSolution *spPath;
    CombatCoveredPathParameters Parameters;
    CombatPathRequestCovered(CombatCoverSearch *search, const SolutionPtr &path,
                             const CombatCoveredPathParameters &parameters)
        : spRequest(0), spCoverSearch(search) {
        if (search)
            _InterlockedIncrement(&search->refCount);
        spPath = path.pPtr;
        if (spPath)
            _InterlockedIncrement(&spPath->refCount);
        Parameters.fromStart = parameters.fromStart;
        Parameters.fromGoal = parameters.fromGoal;
        Parameters.heading = parameters.heading;
        Parameters.keyValue = parameters.keyValue;
    }
    ~CombatPathRequestCovered();
};
class CombatPathDestinationNone {
public:
    CombatPathDestinationNone() {}
};
class CombatCoveredPath : public CombatPath {
public:
    int eInternalState;
    CombatPath *spCoveredPath;
    CombatCoverLocation *spCoverLocation;
    CombatCoverSearchResult *spCoverSearchResult;

protected:
    bool CreateCoveredPath(const SolutionPtr &arspPath);
};

namespace CombatCoverActorUtilities {
CombatCoverLocation *GetCoverLocation(const Actor &);
}
extern void *FUN_1400030d0(size_t);
// The assignment takes the search result slot and its new object. The caller discards its result.
extern void FUN_1408b3d30(CombatCoverSearchResult **, CombatCoverSearchResult *);
extern CombatPath *FUN_1408b1480(Actor *, const CombatPathRequestCovered &, const CombatPathDestinationNone &,
                                 CombatFlagsT<__int64>);
// This assignment targets the covered path slot. The caller discards its result.
extern void FUN_140863fb0(CombatPath **, CombatPath *);

// The start array is passed by address inside the request.
extern void FUN_1411ede50(CombatPathingRequest *, const void *);
// The array release takes its embedded reference-counted array as the sole argument.
extern void FUN_1406d84d0(BSPathingAvoidNodeArray *);

extern const float DAT_142c48d68;
extern float DAT_143721710, DAT_1437215d8, DAT_1437216f8, DAT_1437215c0;
extern float DAT_143721728, DAT_143721608, DAT_1437215f0, DAT_143721668;

// src: PC_PDB_2019 0x1408ac780
bool CombatCoveredPath::CreateCoveredPath(const SolutionPtr &arspPath) {
    CombatActorPtr spactor(hActor);
    NiPointer<CombatPathingRequest> request(GetRequest());
    Actor *actor = spactor.Get();
    if (actor && request.ptr && actor->pCombatController && !(request.ptr->flagBytes[2] & 1) &&
        arspPath.pPtr->nodeCount > 1) {
        CombatState *state = actor->pCombatController->pCombatState;
        bool lost = state->bTargetLost && !state->bTargetSuspected;
        CombatCoverLocation *cover =
            spCoverLocation ? spCoverLocation : CombatCoverActorUtilities::GetCoverLocation(*spactor.Get());

        float fromStart =
            cover ? (IsSpecial() ? DAT_143721710 : DAT_1437215d8) : (IsSpecial() ? DAT_1437216f8 : DAT_1437215c0);
        float fromGoal = IsSpecial() ? DAT_143721728 : (lost ? DAT_143721608 : DAT_1437215f0);
        if (arspPath.pPtr->nodeCount > 2 || arspPath.pPtr->ComputeDetailedPathLength() > fromStart + fromGoal) {

            CombatFlagsT<int> flags = ((unsigned(TestPathFlag(12)) << 10) | (unsigned(!TestPathFlag(11))) | 2) << 1;
            CombatCoverSearchData searchData(spactor.Get()->pCombatController, flags,
                                             CombatRange(DAT_143721668, FLT_MAX),
                                             CombatRange(DAT_143721668, FLT_MAX));
            void *storage = FUN_1400030d0(sizeof(CombatCoverSearch));
            NiPointer<CombatCoverSearch> search(storage ? new (storage) CombatCoverSearch(searchData) : 0);
            storage = FUN_1400030d0(sizeof(CombatCoverSearchResult));
            FUN_1408b3d30(&spCoverSearchResult, storage ? new (storage) CombatCoverSearchResult(search.ptr) : 0);
            unsigned key;
            float heading;
            if (cover) {
                heading = (cover->ThreatLocation - spactor.Get()->data.Location).GetZAngleFromVector();
                key = cover->CoverEdge.uiCoverKey;
            } else {
                unsigned stance = spactor.Get()->nStance;
                heading = stance - 2 <= 3 || !lost ? FUN_140db6ec0(spactor.Get()) : DAT_142c48d68;
                key = 0;
            }
            __int64 pathFlags = (__int64)eSpeed | 0x600400;

            FUN_140863fb0(&spCoveredPath,
                          FUN_1408b1480(spactor.Get(),
                                        CombatPathRequestCovered(
                                            search.ptr, arspPath,
                                            CombatCoveredPathParameters(fromStart, fromGoal, heading, key)),
                                        CombatPathDestinationNone(), pathFlags));
            FUN_1411ede50(spCoveredPath->GetRequest(), request.ptr->OptionalStartArray);
            CombatPathingSearchArea *area = request.ptr->spSearchArea ? request.ptr->spSearchArea->Clone() : 0;
            spCoveredPath->GetRequest()->SetSearchArea(area);
            BSPathingAvoidNodeArray *nodes = request.ptr->avoidNodes ? request.ptr->avoidNodes->Clone() : 0;
            if (nodes)
                _InterlockedIncrement(&nodes->refCount);
            CombatPathingRequest *path = spCoveredPath->GetRequest();
            BSPathingAvoidNodeArray *old = path->avoidNodes;
            if (old != nodes) {
                if (nodes)
                    _InterlockedIncrement(&nodes->refCount);
                path->avoidNodes = nodes;
                if (old)
                    FUN_1406d84d0(old);
            }
            if (nodes)
                FUN_1406d84d0(nodes);
            spCoveredPath->Start();
            Flags |= 2;
        }
    }
    return spCoveredPath != 0;
}
