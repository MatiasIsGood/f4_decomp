// src/f4staging/f4blk_141090000_2_f5_mbsscraparray-bstarray-nipoint2-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint2.h"
#include "BSPathingLocation.h"
#include "BSPointerHandle.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "BSReadWriteLock.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <float.h>
#include <math.h>

// @f4 0x141092900
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141092900 {
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

class CombatPathBuilder;
class CombatTargetLocationSearchResult;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// Our view names are HandleEntry, PathingLocation, HeapArray, ReservationEntry,
// ReservationMapView and ReservationReadGuard. Nested view and policy names,
// state labels and local names absent from the symbols are ours.
// Q14: Keep the angle delta before the width calculation and use memberwise point copies.
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject* pObject;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x140023740
bool FUN_140023740(ActorHandle& aHandle, NiPointer<Actor>& spSmartPointerOut) {
    const unsigned iBits = aHandle.iBits;
    if (iBits) {
        const unsigned iIndex = iBits & 0x1fffff;
        const unsigned iAge = iBits & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<Actor*>(entry.pObject);
        if (!(entry.iHandleEntryBits & 0x4000000) ||
            (entry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut != 0;
}

template <class T> class CombatHandlePtr {
    NiPointer<T> spObject;
    T* pObject;
    // Q14: Resolve is our name. Give the mutable lookup an unnamed copy of the handle.
    void Resolve(ActorHandle&& arHandle) { FUN_140023740(arHandle, spObject); }
public:
    explicit CombatHandlePtr(const ActorHandle& arHandle) {
        Resolve(ActorHandle(arHandle));
        pObject = spObject;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual unsigned int GetNavMeshID() const;
};
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;

    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other) {
        pNavMesh = other.pNavMesh;
        usTriangle = other.usTriangle;
        return *this;
    }
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

struct FindTriangleForLocationFilter {
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool Check() = 0;
};
struct FindTriangleForLocationFilterCheckDeltaZ : FindTriangleForLocationFilter {
    float fMaxDistAbove;
    float fMaxDistBelow;
};
struct FindTriangleForLocationTraversableFilter : FindTriangleForLocationFilterCheckDeltaZ {
    FindTriangleForLocationTraversableFilter(unsigned char aucTraversalFlags, float afMinZ, float afMaxZ);
    bool Check();
    unsigned char ucTraversalFlags;
};

// Each location constructor receives its destination first, followed by the source arguments.
extern void FUN_142488da0(BSPathingLocation* self);
extern void FUN_142488de0(BSPathingLocation* self, const BSPathingLocation& arLoc);
extern void FUN_142488e90(BSPathingLocation* self, const BSFastNavmeshTriLocation& arLoc);
extern void FUN_142489110(BSPathingLocation* self, const NiPoint3& arLocation, const BSPathingLocation& arLoc);
extern void FUN_1424891c0(BSPathingLocation* self);
extern bool FUN_142489a60(const BSPathingLocation* self);
extern bool FUN_14248a810(BSPathingLocation* self, FindTriangleForLocationFilter& arFilter);
extern bool FUN_142489990(const BSPathingLocation* self, BSFastNavmeshTriLocation& arRetLocation);
class PathingLocation : public BSPathingLocation {
public:
    PathingLocation() { FUN_142488da0(this); }
    PathingLocation(const BSPathingLocation& arLoc) { FUN_142488de0(this, arLoc); }
    PathingLocation(const BSFastNavmeshTriLocation& arLoc) { FUN_142488e90(this, arLoc); }
    PathingLocation(const NiPoint3& arLocation, const BSPathingLocation& arLoc) {
        FUN_142489110(this, arLocation, arLoc);
    }
    // Q14: Project is our name. Scale a planar direction and slope together,
    // then accumulate the displacement into a copy of the origin.
    NiPoint3 Project(const NiPoint2& arDirection, float afDistance, float afSlope = 0.0f) const {
        NiPoint3 point = Location;
        point += NiPoint3(arDirection.x * afDistance, arDirection.y * afDistance, afSlope * afDistance);
        return point;
    }
    ~PathingLocation() { FUN_1424891c0(this); }
    bool HasNavMeshData() const { return FUN_142489a60(this); }
    bool ResolveNavMeshLocation(FindTriangleForLocationFilter& arFilter) { return FUN_14248a810(this, arFilter); }
    bool GetFastNavMeshTriLocation(BSFastNavmeshTriLocation& arRetLocation) const {
        return FUN_142489990(this, arRetLocation);
    }
};

extern const float DAT_14373bd70;
// @f4-second-body 0x1406c7d90
float FUN_1406c7d90(float afStartAngle, float afTargetAngle) {
    float fSign = 0.0f;
    float fDelta = afTargetAngle - afStartAngle;
    if (fDelta != 0.0f) {
        fSign = 1.0f;
        if (fDelta < 0.0f) {
            if (fDelta > -3.14159265f) {
                fDelta = -fDelta;
                fSign = -1.0f;
            } else {
                fDelta += DAT_14373bd70;
            }
        } else if (fDelta > 3.14159265f) {
            fDelta = DAT_14373bd70 - fDelta;
            fSign = -1.0f;
        }
    }
    return fDelta * fSign;
}

extern const float DAT_145ad85c4;
extern const float DAT_1437c99c8;
extern const float DAT_142c49dd8;

// WrapAngle, AngularDistance and Contains are our names.
inline float WrapAngle(float afAngle, float afPeriod) {
    float result = fmodf(afAngle, afPeriod);
    if (result < 0.0f)
        result += afPeriod;
    return result;
}

class CombatTargetLocationAngle {
public:
    float fAngle, fWidth, fStart, fEnd;
    bool CheckAngle(float afAngle, float afAngleMult = 1.0f) const {
        return fabsf(FUN_1406c7d90(fAngle, afAngle)) < fWidth * afAngleMult * 0.5f;
    }
    CombatTargetLocationAngle(float afAngle, float afWidth) : fAngle(afAngle), fWidth(afWidth),
        fStart(WrapAngle(afAngle - afWidth * 0.5f, DAT_145ad85c4)),
        fEnd(WrapAngle(afAngle + afWidth * 0.5f, DAT_145ad85c4)) {}
    CombatTargetLocationAngle() {}

    float AngularDistance(float angle, float& direction) const {
        float difference = angle - fAngle;
        direction = 0.0f;
        if (difference != 0.0f) {
            direction = 1.0f;
            if (difference < 0.0f) {
                if (difference > -3.14159265f) {
                    direction = -1.0f;
                    difference = -difference;
                } else {
                    difference += DAT_1437c99c8;
                }
            } else if (difference > DAT_142c49dd8) {
                direction = -1.0f;
                difference = DAT_1437c99c8 - difference;
            }
        }
        return difference;
    }

    bool Contains(float angle) const {
        float direction;
        float difference = AngularDistance(angle, direction);
        return fabsf(difference * direction) < 0.5f * fWidth;
    }
};

// @f4-second-body 0x14109a1f0
CombatTargetLocationAngle* FUN_14109a1f0(CombatTargetLocationAngle* self, float afAngle, float afWidth) {
    // Q14: Read the shared period before storing either angle field.
    const float period = DAT_145ad85c4;
    self->fAngle = afAngle;
    self->fWidth = afWidth;
    self->fStart = WrapAngle(afAngle - afWidth * 0.5f, period);
    self->fEnd = WrapAngle(afAngle + afWidth * 0.5f, period);
    return self;
}

struct CombatTargetLocationData {
    unsigned int uiTriangleKey;
    CombatTargetLocationAngle Angle;
    NiPoint3 Location;
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    ~BSScrapArray() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

extern unsigned int FUN_141098760(const BSTArray<unsigned int, BSTArrayHeapAllocator>& arArray,
                                  const unsigned int& arValue);
extern unsigned int FUN_141098830(BSTArray<unsigned int, BSTArrayHeapAllocator>& arArray, const unsigned int& arValue);
template <class T> class HeapArray : public BSTArray<T, BSTArrayHeapAllocator> {
public:
    void clear() {
        if (this->data)
            this->size = 0;
    }
    const T* begin() const { return static_cast<const T*>(this->data); }
    bool empty() const { return this->size == 0; }
    void SortedAddUnique(const T& arValue) {
        if (FUN_141098760(*this, arValue) == 0xffffffff)
            FUN_141098830(*this, arValue);
    }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

class CombatObject : public NiRefObject {};
class CombatTargetLocation : public CombatObject {
public:
    ActorHandle hOwner;
};
class CombatTargetArc : public CombatTargetLocationAngle {
public:
    CombatTargetLocation* pTargetLocation;
};
class CombatTargetReservation {
public:
    unsigned int uiTargetID;
    HeapArray<CombatTargetArc> ArcArray;
};
extern bool FUN_141097780(const HeapArray<CombatTargetArc>* self, BSScrapArray<CombatTargetArc>& arDestArray);
extern void FUN_141096b30(BSScrapArray<CombatTargetArc>* arArray, unsigned auiIndex);

// @f4-second-body 0x141094c50
bool FUN_141094c50(const CombatTargetReservation* self, const ActorHandle& ahActor, float afAngle,
                   CombatTargetLocationAngle& arAngle) {
    BSScrapArray<CombatTargetArc> tempArray;
    FUN_141097780(&self->ArcArray, tempArray);
    // Q14: Copy the owner handle, use signed subscripts and copy just the angle base on a hit.
    const ActorHandle actor = ahActor;
    for (unsigned i = 0; i < tempArray.size; ++i) {
        const CombatTargetArc& arc = static_cast<CombatTargetArc*>(tempArray.data)[static_cast<int>(i)];
        if (arc.pTargetLocation && arc.pTargetLocation->hOwner == actor) {
            FUN_141096b30(&tempArray, i);
            break;
        }
    }
    if (!tempArray.size) {
        arAngle = CombatTargetLocationAngle(afAngle, DAT_145ad85c4);
    } else {
        for (unsigned i = 0; i < tempArray.size; ++i) {
            const CombatTargetArc& arc = static_cast<CombatTargetArc*>(tempArray.data)[static_cast<int>(i)];
            if (!arc.pTargetLocation && arc.Contains(afAngle)) {
                arAngle = CombatTargetLocationAngle(arc);
                break;
            }
        }
    }
    return true;
}

namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiInit);
}
struct ReservationEntry {
    unsigned int Key;
    CombatTargetReservation* Value;
    ReservationEntry* pNext;
};
// The empty traits, hash policy and allocator represent the map and scatter table bases.
struct ReservationMapView {
    struct MapTraits {} traits;
    struct Table {
        struct TableTraits {} traits;
        struct HashPolicy {} hashPolicy;
        unsigned int uiSize, uiFree, uiLastFree;
        ReservationEntry* pTerminator;
        struct HeapAllocator {} allocator;
        ReservationEntry* pTable;
    } table;

    // Q14: Inline Find and keep GetAt as a separate Boolean lookup with an output pointer.
    __forceinline const ReservationEntry* Find(unsigned int auiKey) const {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, auiKey, 0);
        ReservationEntry* found = 0;
        if (table.pTable) {
            ReservationEntry* entry = &table.pTable[hash & (table.uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->Key == auiKey) {
                        found = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != table.pTerminator);
            }
        }
        return found;
    }
    bool GetAt(unsigned int auiKey, CombatTargetReservation*& arValue) const {
        const ReservationEntry* entry = Find(auiKey);
        if (entry) {
            arValue = entry->Value;
            return true;
        }
        return false;
    }
};

class CombatTargetMap : public BSTSingletonSDM<CombatTargetMap, BSTSingletonSDMOpStaticBuffer> {
public:
    ReservationMapView ReservationMap;
    mutable BSReadWriteLock Lock;
};
struct ReservationReadGuard {
    BSReadWriteLock* pLock;
    explicit ReservationReadGuard(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~ReservationReadGuard() { if (pLock) pLock->UnlockRead(); }
};

// @f4-second-body 0x141095b40
bool FUN_141095b40(const CombatTargetMap* self, unsigned int auiTargetID, const ActorHandle& ahActor,
                   float afAngle, CombatTargetLocationAngle& arAngle) {
    ReservationReadGuard guard(self->Lock);
    // Q14: Start with success before the lookup and pass the reservation a fresh handle copy.
    bool result = true;
    CombatTargetReservation* reservation = 0;
    if (self->ReservationMap.GetAt(auiTargetID, reservation) && reservation)
        result = FUN_141094c50(reservation, ActorHandle(ahActor), afAngle, arAngle);
    else
        arAngle = CombatTargetLocationAngle(afAngle, DAT_145ad85c4);
    return result;
}

// The reservation calls pass each actor handle by address in a separate four-byte slot.
extern bool FUN_141095360(const CombatTargetMap* self, unsigned int auiTargetID, const ActorHandle& ahActor,
                          unsigned int auiCount, BSScrapArray<CombatTargetLocationAngle>& arAngleArray);
extern bool FUN_141095a70(const CombatTargetMap* self, unsigned int auiTargetID, const ActorHandle& ahActor,
                          CombatTargetLocationAngle& arAngle);
extern CombatTargetMap* DAT_145ad8390;

extern float FUN_1410b6680(const NiPoint3& arLocation1, const NiPoint3& arLocation2, float afLocationHeight1,
                           float afLocationHeight2);
extern float FUN_1410b8640(const NiPoint3& arLocation, const NiPoint3& arDestination,
                           const NiPoint3& arReferenceLocation);
extern bool FUN_1410b47f0(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation,
                          BSPathingLocation& arIntersection);
extern unsigned int FUN_141096960(BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator>* self, unsigned int auiKey,
                                  float afAngle, float afWidth, NiPoint3 aLocation);
extern bool FUN_1411e40f0(CombatPathBuilder* self, BSPathingLocation& arStartLocation, BSPathingLocation& arEndLocation);

extern Setting DAT_1437200b8;
extern Setting DAT_1437200d0;
extern Setting DAT_1437200e8;
extern Setting DAT_143720118;
extern Setting DAT_143720148;
extern float DAT_145ad85b0;
extern float DAT_145ad85d4;
extern float DAT_145ad85f0;

extern Setting DAT_143720088;
extern Setting DAT_1437200a0;

// @f4-second-body 0x141093540
float FUN_141093540(float afActorSize, float afDistance) {
    float fWidth = afActorSize / afDistance;
    float fMax = DAT_1437200a0.Float() * DAT_145ad85b0;
    float fMin = DAT_143720088.Float() * DAT_145ad85b0;
    if (fWidth > fMax)
        return fMax;
    if (fWidth < fMin)
        return fMin;
    return fWidth;
}

// The private views below follow the PC_PDB_2019 layouts through the last field read.
class BSPathingAvoidNodeArray;
class BSPathingLockData;
class IMovementParameters;
class BSPathingSolution;
class CombatPathingSearchArea;
struct BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
};
struct BSPathingGoal {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
};
struct BSPathingRestrictions {
    NiPointer<BSPathingAvoidNodeArray> spAvoidNodeArray;
    struct {
        NiPoint3 Center;
        float fRadius;
    } AreaRestrictions;
};
struct BSPathingSearchParameters {
    float fPreferredCostFactor, fTangentSmoothingFactor;
    unsigned short uiRetryCount, uiFlags;
};
struct BSPathingActorAttributes {
    float fRadius, fHeight, fFloatHeight;
    BSPathingLockData* spLockData;
    unsigned int uiData;
    unsigned char ucTraversalFlags;
};
struct MovementActorAvoidanceParameters {
    BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4> > Actors;
    unsigned int uiFlags;
};
struct MeanderSettingsData {
    int eType;
    NiPoint2 AmplitudeRange, WavelengthRange;
};
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    IMovementParameters* spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    HeapArray<BSPathingStart> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle, bRequiresPathStartIdle, bDisablePathEndIdle;
};
class CombatPathingRequest : public BSPathingRequest {
public:
    ActorHandle hActor;
    int Flags;
    float fTargetHeight, fSearchRadius, fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    BSPathingSolution* spUpdatingPath;
};
class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    CombatPathingRequest* spRequest;
    BSPathingSolution* spSolution;
    BSPathingLocation StartLocation;
};

class CombatNavmeshSearch : public BSIntrusiveRefCounted {
    struct Node;
    struct Page;
    struct MapEntry;
    struct MapTraits {};
public:
    virtual ~CombatNavmeshSearch();
    struct {
        struct {
            Page* pHead;
            Page** ppTail;
            Page* pCurr;
            Page* pAvail;
            char* pCurrAddPos;
            char* pCurrHeadPos;
            unsigned int Size;
        } Arena;
    } NodeHeap;
    struct {
        MapTraits traits;
        struct {
            unsigned int uiActiveEntry, uiAllocatedSize;
            MapEntry* pRoot;
            MapEntry* pAvailNodes;
        } policy;
    } AStarNodeMap;
    struct {
        float fMaxFitness;
        Node* Buckets[20];
    } SearchQueue;
    Node* pBestNodeSoFar;
    Node* pLastSearchedNode;
    Node* pStartAStarNode;
    struct {
        __int64 iStartTime, iTargetTime;
    } SearchTimer;
    BSTArray<Node*, BSTSmallArrayHeapAllocator<24> > ConnectedNodes;
    bool bIsRunningInTasklet;
    CombatPathBuilder* pBuilder;
    CombatPathingRequest* spRequest;
};

class CombatTargetLocationSearch : public CombatObject {
public:
    enum STATE { STATE_SEARCHING, STATE_FAILED, STATE_NO_LOCATIONS, STATE_RESERVED };
    bool CalculateGoalLocations(const CombatNavmeshSearch* apSearch);
    bool ReserveGoalLocation(unsigned int auiIndex);

    CombatTargetLocationSearchResult* pTargetLocationSearchResult;
    HeapArray<unsigned int> GoalTriangleKeyArray;
    HeapArray<CombatTargetLocationData> GoalLocationArray;
    ActorHandle hActor;
    ActorHandle hTarget;
    unsigned int uiTargetID;
    NiPoint3 TargetLocation;
    float fDistance;
    float fActorSize;
    STATE eState;
    unsigned int uiGoalLocationIndex;
    BSSpinLock ResultLock;
};

// src: PC_PDB_2019 0x141092900
bool CombatTargetLocationSearch::CalculateGoalLocations(const CombatNavmeshSearch* apSearch) {
    GoalTriangleKeyArray.clear();
    GoalLocationArray.clear();
    eState = STATE_SEARCHING;
    PathingLocation targetPathingLocation(apSearch->spRequest->Goal.Location);
    TargetLocation = targetPathingLocation.Location;
    CombatHandlePtr<Actor> spactor(hActor);
    CombatHandlePtr<Actor> sptarget(hTarget);
    FindTriangleForLocationTraversableFilter filter(apSearch->spRequest->ActorAttributes.ucTraversalFlags, 0.0f, 64.0f);
    if (spactor && sptarget && targetPathingLocation.HasNavMeshData() &&
        targetPathingLocation.ResolveNavMeshLocation(filter) && pTargetLocationSearchResult) {
        float fheightOffset = FUN_1410b6680(targetPathingLocation.Location, TargetLocation,
                                            apSearch->spRequest->ActorAttributes.fHeight, apSearch->spRequest->fTargetHeight);
        if (fheightOffset < fDistance) {
            BSScrapArray<CombatTargetLocationAngle> angleArray;
            if (FUN_141095360(DAT_145ad8390, uiTargetID, ActorHandle(hActor), DAT_1437200b8.uValue.u, angleArray)) {
                // Q14: Call the angle constructor explicitly for both reservations.
                CombatTargetLocationAngle currentReservation;
                FUN_14109a1f0(&currentReservation, -1.0f, 0.0f);
                CombatTargetLocationAngle currentReservationUnreservedAngle;
                FUN_14109a1f0(&currentReservationUnreservedAngle, -1.0f, 0.0f);
                if (FUN_141095a70(DAT_145ad8390, uiTargetID, ActorHandle(apSearch->spRequest->hActor),
                                  currentReservation)) {
                    FUN_141095b40(DAT_145ad8390, uiTargetID, ActorHandle(apSearch->spRequest->hActor),
                                  currentReservation.fAngle, currentReservationUnreservedAngle);
                }
                float fdistance;
                if (fheightOffset > 0.0f)
                    fdistance = sqrtf(fDistance * fDistance - fheightOffset * fheightOffset);
                else
                    fdistance = fDistance;
                float fwidth = FUN_141093540(fActorSize, fdistance);
                float fsearchDistance = fActorSize + fdistance;
                float fminDistance = DAT_1437200d0.Float() * fdistance;
                const NiPoint3& rstartLocation = apSearch->spRequest->Start.Location.Location;
                float fmovementAngle;
                unsigned int uiangleCount = angleArray.size;
                if (uiangleCount == DAT_1437200b8.uValue.u)
                    fmovementAngle = DAT_145ad85d4;
                else
                    fmovementAngle = FUN_1410b8640(sptarget->data.Location, TargetLocation, rstartLocation);
                // Q14: Select the preferred point by value so both branches share one destination.
                const NiPoint3 preferred = fmovementAngle > DAT_143720148.Float() * DAT_145ad85b0
                    ? rstartLocation
                    : TargetLocation + rstartLocation - sptarget->data.Location;
                float fclosestDistanceSq = FLT_MAX;
                unsigned int uiclosestIndex = 0xffffffff;
                BSFastNavmeshTriLocation closestTriangleLocation;
                for (unsigned int uiAngle = 0; uiAngle < angleArray.size; ++uiAngle) {
                    CombatTargetLocationAngle& rAngle = angleArray[uiAngle];
                    if (fwidth > rAngle.fWidth)
                        continue;
                    // Q14: Copy the width per arc and set failed distances to zero for a shared cleanup.
                    float fgoalWidth = fwidth;
                    // Q14: Construct the direction from both trig results in one expression.
                    NiPoint2 direction(sinf(rAngle.fAngle), cosf(rAngle.fAngle));
                    NiPoint3 point(targetPathingLocation.Project(direction, fsearchDistance));
                    PathingLocation intersection;
                    float fgoalDistance;
                    if (FUN_1410b47f0(targetPathingLocation, point, intersection)) {
                        fgoalDistance = fdistance;
                    } else {
                        NiPoint3 delta(intersection.Location - targetPathingLocation.Location);
                        float fdistanceSq = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
                        if (fdistanceSq > fminDistance * fminDistance) {
                            fgoalDistance = sqrtf(fdistanceSq) - fActorSize;
                            fgoalWidth = FUN_141093540(fActorSize, fgoalDistance);
                            if (fgoalWidth > rAngle.fWidth)
                                fgoalDistance = 0.0f;
                        } else {
                            fgoalDistance = 0.0f;
                        }
                    }
                    if (fgoalDistance > 0.0f) {
                        point = targetPathingLocation.Project(direction, fgoalDistance);
                        FUN_1410b47f0(targetPathingLocation, point, intersection);
                        BSFastNavmeshTriLocation triangleLocation;
                        if (intersection.GetFastNavMeshTriLocation(triangleLocation)) {
                            const unsigned int triangleID =
                                (triangleLocation.pNavMesh->GetNavMeshID() << 16) | triangleLocation.usTriangle;
                            // Q14: Give the sorted operations an addressable key and retain the ID for the goal.
                            unsigned int uitriangleKey = triangleID;
                            GoalTriangleKeyArray.SortedAddUnique(uitriangleKey);
                            FUN_141096960(&GoalLocationArray, triangleID, rAngle.fAngle, fgoalWidth,
                                          triangleLocation.Location);
                            NiPoint3 offset(preferred - triangleLocation.Location);
                            float fdistanceSq = offset.x * offset.x + offset.y * offset.y + offset.z * offset.z;
                            if (currentReservationUnreservedAngle.fWidth > 0.0f &&
                                currentReservationUnreservedAngle.CheckAngle(rAngle.fAngle) &&
                                fabsf(FUN_1406c7d90(currentReservation.fAngle, rAngle.fAngle)) < DAT_145ad85f0) {
                                fdistanceSq *= DAT_143720118.Float() * DAT_143720118.Float();
                            }
                            if (fdistanceSq < fclosestDistanceSq) {
                                closestTriangleLocation = triangleLocation;
                                uiclosestIndex = GoalLocationArray.size - 1;
                                fclosestDistanceSq = fdistanceSq;
                            }
                        }
                    }
                }
                if (uiclosestIndex != 0xffffffff) {
                    // Q14: Test bytes after unsigned and signed shifts of the request flags.
                    int iflags = apSearch->spRequest->Flags;
                    unsigned int uiflags = iflags;
                    if (!(static_cast<unsigned char>(uiflags >> 16) & 1) && !(static_cast<unsigned char>(iflags >> 30) & 3)) {
                        PathingLocation closestPathingLocation(closestTriangleLocation);
                        if (FUN_1411e40f0(apSearch->pBuilder,
                                          apSearch->pBuilder->StartLocation,
                                          closestPathingLocation) &&
                            ReserveGoalLocation(uiclosestIndex)) {
                            NiPoint3 goalVec(rstartLocation - TargetLocation);
                            if (goalVec.x != 0.0f || goalVec.y != 0.0f) {
                                float fwidthMult = DAT_1437200e8.Float();
                                // Q14: Load the array base before computing the heading and index it afterward.
                                const CombatTargetLocationData* pGoals = GoalLocationArray.begin();
                                const float fGoalAngle = goalVec.GetUnclampedZAngleFromVector();
                                if (pGoals[uiclosestIndex].Angle.CheckAngle(fGoalAngle, fwidthMult)) {
                                    goalVec.Unitize();
                                    PathingLocation goalLocation(goalVec * fdistance + TargetLocation,
                                                                 PathingLocation(closestTriangleLocation));
                                    goalLocation.ResolveNavMeshLocation(filter);
                                    GoalLocationArray[uiclosestIndex].Location = goalLocation.Location;
                                }
                            }
                        }
                    }
                }
            }
            eState = GoalLocationArray.empty() ? STATE_NO_LOCATIONS : STATE_SEARCHING;
        } else {
            eState = STATE_FAILED;
        }
    } else {
        eState = STATE_FAILED;
    }
    return !GoalLocationArray.empty();
}
}   // namespace f4m_141092900
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
