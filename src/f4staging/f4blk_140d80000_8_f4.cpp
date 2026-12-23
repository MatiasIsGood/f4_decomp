// src/f4staging/f4blk_140d80000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include <intrin.h>

// @f4 0x140d88a50
namespace f4m_140d88a50 {
struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;
};

struct TESObjectREFR {
    char referenceHeader[0x20];
    BSHandleRefObject handleRef;
};

struct ActorState;
struct ActorStateTable {
    void* movementMethods[36];
    int (*DoGetSitSleepState)(ActorState*);
};
struct ActorState {
    const ActorStateTable* methods;
    unsigned movementFlags[2];
};

struct TESRace {
    char raceHeader[0x1a0];
    int raceFlags;

    // src: PDB 1.10.155
    bool IsImmobile() const { return (raceFlags & 0x200) != 0; }
};

class Actor;
struct TESPackage;
struct TESPackageTable {
    void* packageMethods[74];
    bool (*IsActorAtLocation)(TESPackage*, Actor*, bool, float, bool);
};
struct TESPackage {
    const TESPackageTable* methods;
    char formAndPackageFlags[0x1c];
    signed char packageType;
    char packageData[0x13];
    void* location;
    char scheduleAndConditions[0x30];
    void* ownerQuest;
};
struct AIProcess {
    char packageState[0x20];
    TESPackage* currentPackage;
};
struct Main {
    char timingState[0x28];
    bool onIdle;
};

struct IAIWorldLocation {
    virtual ~IAIWorldLocation();
    virtual IAIWorldLocation* Clone() const;
    virtual void RecycleChildren();
    virtual bool IsInSameSpaceAs(TESObjectREFR*) const;
    virtual float GetRefDistanceSqFrom(TESObjectREFR*) const;
    virtual bool IsRefAt(TESObjectREFR*) const;
    virtual float GetOrientation() const;
    virtual const NiPoint3& GetLocationCoord() const;
    virtual void* GetParentCell() const;
    virtual void* GetWorldSpace() const;
    virtual float GetOuterBoundRadius() const;
    virtual float GetRadius() const;
    virtual bool IsMobile() const;
    virtual bool GetPathingShouldOrientAtEnd() const;
    virtual bool GetPreferSoftPathing() const;
    virtual float GetPathingOrientAtEndTolerance() const;
    virtual bool GetWorldLocation(void*) const;
    virtual bool IsSpherical() const;
    virtual unsigned GetAsRef() const;
    virtual bool IsValid() const;
    virtual bool IsAirborne() const;
    virtual float GetHeight() const;
};

struct AIWorldLocationContext {
    Actor* user;
    const void* packageData;
    void* quest;
};
struct IAITarget {
    virtual ~IAITarget();
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext&) const;
};

struct BGSVisitProceduresInitActorLocation {
    const void* methods;
    const IAIWorldLocation* initialLocation;
    const IAITarget* initialTarget;
    unsigned initialRef;
    bool randomizeLocationInInterior;
    bool randomizeLocationAtPerimeter;
    bool preferredTrisOnly;
    bool lookingForSafePos;
    bool allowMovingToSafePos;
    bool locationFound;
};

struct BSPathingLocation {
    NiPoint3 location;
    const void* navmesh;
    const void* navmeshes;
    void* cell;
    unsigned short triangle;
    unsigned char flags;
    unsigned char clientData;
};
struct FindTriangleForLocationTraversableFilter {
    const void* methods;
    float maxDistAbove;
    float maxDistBelow;
    unsigned char traversalFlags;
};
struct IValidateGoalFunctor {
    virtual ~IValidateGoalFunctor();
    long refCount;
};
class PathingRequestClosePoint {
public:
    const void* methods;
    long refCount;
    BSPathingLocation startLocation;
    char goalAndSearchParameters[0x80];
    float pathingRadius;
    float height;
    float floatHeight;
    char actorAttributes[0x10];
    unsigned char traversalFlags;
    char avoidanceAndStartParameters[0x63];
    IValidateGoalFunctor* validGoal;
    BSPathingLocation minDistLoc;
    float minDistance;
    float maxDistance;
    bool preferredTrisOnly;
    bool nonPreferredTrisOnly;
    bool stochastic;
    bool succeeded;
};
struct PathingRequestTable {
    void (*Delete)(PathingRequestClosePoint*, unsigned);
};

struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class Policy>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(nullptr) {}

    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            static_cast<const PathingRequestTable*>(object->methods)->Delete(object, 1);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* next = other.pPtr;
        T* old = pPtr;
        if (next != old) {
            if (next)
                _InterlockedIncrement(&next->refCount);
            pPtr = next;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                static_cast<const PathingRequestTable*>(old->methods)->Delete(old, 1);
        }
        return *this;
    }

    T* pPtr;
};
typedef BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount> ClosePointPtr;

struct ActorTable {
    void* referenceAndActorMethods[199];
    float (*GetHeading)(Actor*);
};
struct ExtraDataList;

class Actor {
public:
    const ActorTable* methods;
    char formHeader[8];
    unsigned formFlags;
    char referenceData[0xec];
    ExtraDataList* extraList;
    char magicTargetData[0x20];
    ActorState state;
    char actorData[0x1c8];
    AIProcess* currentProcess;
    char movementAndDialogue[0x18];
    TESPackage* initialPackage;
    char actorValuesAndSpells[0xf0];
    TESRace* race;
};

static_assert(sizeof(PathingRequestClosePoint) == 0x188, "Close-point request layout");
static_assert(offsetof(PathingRequestClosePoint, traversalFlags) == 0xdc, "Traversal flags");
static_assert(offsetof(Actor, currentProcess) == 0x300, "Actor process");
static_assert(offsetof(Actor, race) == 0x418, "Actor race");

extern __declspec(thread) int DAT_146a8c9c0;

class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(int context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = previousContext; }

private:
    int previousContext;
};

extern "C" {
extern const float DAT_142c48d68;
extern const unsigned char DAT_142c49158[];
extern const float DAT_142c4b1a0;
extern const float DAT_142c4b1c4;
extern const float DAT_142c4b1f0;
extern const unsigned char DAT_142cfb518[];
extern const unsigned char DAT_142cff788[];
extern const float DAT_142d302a4;
extern void* DAT_1458cd038;
extern Main* DAT_145aa4278;
extern float DAT_145b5b6d0;

void* FUN_1400030d0(size_t);
void FUN_14000ac90(const unsigned*, TESObjectREFR**);
void FUN_14008fbc0(ExtraDataList*);
bool FUN_1403f4da0(Actor*);
void FUN_1406ad9d0(const IAIWorldLocation*);
void FUN_140716e10(BGSVisitProceduresInitActorLocation*);
void* FUN_14071a150(TESPackage*, Actor*);
void* FUN_14071a3c0(TESPackage*, Actor*);
const NiPoint3* FUN_14071a5e0(TESPackage*, NiPoint3*, Actor*);
void* FUN_1407270d0(void*, Actor*);
BSPathingLocation* FUN_140768860(void*, BSPathingLocation*, const NiPoint3&, void*, void*);
void FUN_140768e70(void*, const ClosePointPtr&, NiPoint3&);
void FUN_14077b5a0(PathingRequestClosePoint*);
PathingRequestClosePoint* FUN_14078e5e0(PathingRequestClosePoint*);
unsigned char FUN_140d71b70(Actor*);
void FUN_140d7f8b0(Actor*);
void FUN_140d85160(Actor*, const NiPoint3&, float, float, void*, void*, bool, bool, bool);
void FUN_140d85230(Actor*, TESObjectREFR*, bool, bool, bool);
float FUN_140d86500(Actor*);
float FUN_140d866a0(Actor*);
float FUN_140d86820(Actor*);
void FUN_140d89200(Actor*, const NiPoint3&, float, void*, void*);
void FUN_140daa230(Actor*);
void FUN_140de4ff0(ClosePointPtr*, PathingRequestClosePoint*);
void FUN_140e282a0(AIProcess*, Actor*, bool);
void FUN_140e28af0(AIProcess*, Actor*, void*, BGSVisitProceduresInitActorLocation*, float, bool, bool, bool);
void FUN_140e28f80(AIProcess*, Actor*, bool);
void FUN_140e29120(AIProcess*);
void FUN_140e2a5f0(AIProcess*, TESPackage*, Actor*);
void* FUN_140e2a6b0(AIProcess*);
void* FUN_140e72d30(AIProcess*);
void FUN_1424891c0(BSPathingLocation*);
void FUN_1424891f0(BSPathingLocation*, const BSPathingLocation*);
bool FUN_142489fb0(BSPathingLocation*, FindTriangleForLocationTraversableFilter*);
void FUN_14248c5c0(FindTriangleForLocationTraversableFilter*, unsigned char, float, float);
}

// Actor::InitPackageLocations  // src: PC_PDB_2019 0x140d88a50
void FUN_140d88a50(Actor* pActor, bool abUseInitialPackage, ClosePointPtr* aspRequest)
{
    ScopedMemoryContext memoryContext(109);
    if (!pActor->currentProcess || (static_cast<unsigned char>(pActor->formFlags >> 11) & 1))
        return;
    if (pActor->state.methods->DoGetSitSleepState(&pActor->state) == 3 ||
        pActor->state.methods->DoGetSitSleepState(&pActor->state) == 7)
        return;
    bool immobile = false;
    if (pActor->race)
        immobile = pActor->race->IsImmobile();
    if (immobile)
        return;

    if (!abUseInitialPackage) {
        FUN_140e29120(pActor->currentProcess);
        if (FUN_1403f4da0(pActor))
            FUN_140e282a0(pActor->currentProcess, pActor, false);
        FUN_140e28f80(pActor->currentProcess, pActor, false);
    }
    AIProcess* process = pActor->currentProcess;
    TESPackage* package = process->currentPackage;
    if (!DAT_145aa4278->onIdle)
        pActor->initialPackage = package;
    if (abUseInitialPackage && pActor->currentProcess) {
        package = pActor->initialPackage;
        FUN_140e2a5f0(pActor->currentProcess, package, pActor);
    }

    if (package) {
        void* runningPackage = FUN_140e72d30(pActor->currentProcess);
        const int packageType = package->packageType;
        if (runningPackage && packageType == 18) {
            BGSVisitProceduresInitActorLocation visitor = {
                DAT_142cfb518, nullptr, nullptr, 0, false, false, false, false, true, false
            };
            FUN_140e28af0(pActor->currentProcess, pActor, runningPackage, &visitor, DAT_145b5b6d0, true, false, true);
            if (const IAIWorldLocation* initialLocation = visitor.initialLocation) {
                NiPoint3 location;
                const NiPoint3& coordinates = initialLocation->GetLocationCoord();
                location.x = coordinates.x;
                location.y = coordinates.y;
                location.z = coordinates.z;
                const float heading = initialLocation->GetPathingShouldOrientAtEnd()
                    ? initialLocation->GetOrientation() : pActor->methods->GetHeading(pActor);
                void* cell = initialLocation->GetParentCell();
                void* world = initialLocation->GetWorldSpace();
                bool pendingPath = false;
                if ((visitor.randomizeLocationInInterior || visitor.randomizeLocationAtPerimeter) && (cell || world)) {
                    BSPathingLocation pathLoc;
                    FUN_140768860(DAT_1458cd038, &pathLoc, location, cell, world);
                    FindTriangleForLocationTraversableFilter filter;
                    FUN_14248c5c0(&filter, FUN_140d71b70(pActor), 0.0f, DAT_142c4b1c4);
                    const float heightAbove = initialLocation->GetHeight();
                    filter.maxDistAbove = DAT_142c48d68;
                    filter.maxDistBelow = heightAbove;
                    if (FUN_142489fb0(&pathLoc, &filter)) {
                        PathingRequestClosePoint temporaryRequest;
                        FUN_14078e5e0(&temporaryRequest);
                        temporaryRequest.methods = DAT_142cff788;
                        _InterlockedIncrement(&temporaryRequest.refCount);

                        {
                            ClosePointPtr request;
                            if (!aspRequest) {
                                _InterlockedIncrement(&temporaryRequest.refCount);
                                request.pPtr = &temporaryRequest;
                            } else {
                                PathingRequestClosePoint* allocated = nullptr;
                                void* storage = FUN_1400030d0(sizeof(PathingRequestClosePoint));
                                if (storage)
                                    allocated = FUN_14078e5e0(static_cast<PathingRequestClosePoint*>(storage));
                                FUN_140de4ff0(aspRequest, allocated);
                                request = *aspRequest;
                            }

                            const float radius = initialLocation->GetRadius();
                            float maxDistance = DAT_142d302a4;
                            if (!(radius > maxDistance))
                                maxDistance = radius;
                            PathingRequestClosePoint* current = request.pPtr;
                            current->pathingRadius = FUN_140d86500(pActor);
                            current = request.pPtr;
                            current->height = FUN_140d866a0(pActor);
                            current = request.pPtr;
                            current->floatHeight = FUN_140d86820(pActor);
                            current = request.pPtr;
                            current->traversalFlags = FUN_140d71b70(pActor);
                            current = request.pPtr;
                            {
                                BSPathingLocation result;
                                const BSPathingLocation* start = FUN_140768860(DAT_1458cd038, &result, location, cell, world);
                                BSPathingLocation& destination = current->startLocation;
                                const unsigned char clientData = destination.clientData;
                                FUN_1424891f0(&destination, start);
                                destination.clientData = clientData;
                                FUN_1424891c0(&result);
                            }
                            request.pPtr->minDistance = maxDistance * DAT_142c4b1a0;
                            request.pPtr->maxDistance = maxDistance;
                            const bool preferredTrisOnly = visitor.preferredTrisOnly;
                            current = request.pPtr;
                            current->preferredTrisOnly = preferredTrisOnly;
                            if (preferredTrisOnly)
                                current->nonPreferredTrisOnly = false;
                            pendingPath = aspRequest != nullptr;
                            if (!pendingPath)
                                FUN_140768e70(DAT_1458cd038, request, location);
                        }
                        temporaryRequest.methods = DAT_142cff788;
                        _InterlockedDecrement(&temporaryRequest.refCount);
                        FUN_1424891c0(&temporaryRequest.minDistLoc);
                        IValidateGoalFunctor* validGoal = temporaryRequest.validGoal;
                        if (validGoal && _InterlockedDecrement(&validGoal->refCount) == 0)
                            delete validGoal;
                        FUN_14077b5a0(&temporaryRequest);
                    }
                    filter.methods = DAT_142c49158;
                    FUN_1424891c0(&pathLoc);
                }
                if (!pendingPath)
                    FUN_140d89200(pActor, location, heading, cell, world);
            } else if (const IAITarget* initialTarget = visitor.initialTarget) {
                void* instance = FUN_140e2a6b0(pActor->currentProcess);
                AIWorldLocationContext context = {
                    pActor, static_cast<const void*>(static_cast<char*>(instance) + 8), package->ownerQuest
                };
                const IAIWorldLocation* location = initialTarget->AllocateLocation(context);
                const NiPoint3& coordinates = location->GetLocationCoord();
                const float heading = location->GetPathingShouldOrientAtEnd()
                    ? location->GetOrientation() : pActor->methods->GetHeading(pActor);
                void* cell = location->GetParentCell();
                void* world = location->GetWorldSpace();
                FUN_14008fbc0(pActor->extraList);
                if (cell || world)
                    FUN_140d85160(pActor, coordinates, heading, 0.0f, cell, world, true, false, false);
                FUN_1406ad9d0(location);
                FUN_140daa230(pActor);
            } else {
                unsigned handle = visitor.initialRef;
                TESObjectREFR* reference = nullptr;
                FUN_14000ac90(&handle, &reference);
                if (TESObjectREFR* object = reference) {
                    FUN_140d85230(pActor, object, true, false, false);
                    FUN_140daa230(pActor);
                    BSHandleRefObject* handleRef = &object->handleRef;
                    if ((_InterlockedDecrement(&handleRef->refCount) & 0x3ff) == 0)
                        handleRef->DeleteThis();
                }
            }
            FUN_140716e10(&visitor);
        } else if (packageType > 2 && !package->methods->IsActorAtLocation(package, pActor, false, DAT_142c4b1f0, false)) {
            void* cell = FUN_14071a3c0(package, pActor);
            void* world = FUN_14071a150(package, pActor);
            FUN_14008fbc0(pActor->extraList);
            if (cell || world) {
                void* location = package->location;
                if (location && !FUN_1407270d0(location, pActor)) {
                    NiPoint3 coordinates;
                    const NiPoint3* destination = FUN_14071a5e0(package, &coordinates, pActor);
                    FUN_140d85160(pActor, *destination, 0.0f, 0.0f, cell, world, true, false, false);
                    FUN_140daa230(pActor);
                }
            }
        }
    }
    FUN_140d7f8b0(pActor);
}
}   // namespace f4m_140d88a50
