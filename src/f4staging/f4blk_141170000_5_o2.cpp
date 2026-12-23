// src/f4staging/f4blk_141170000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141175070
namespace f4m_141175070 {
void FUN_1411d8e50(void* path, void* a, void* b) throw();
void FUN_1408ab4a0(void* path, void* a, void* b) throw();
void FUN_140860220(void* path, void* a, void* b) throw();
void FUN_140860350(void* path, void* a, void* b) throw();
void FUN_1411dcb80(void* request) throw();
void FUN_1411a3c10(void* data, const void* other) throw();
void FUN_14110de20(void* data, const void* other) throw();
void FUN_141174720(void* request, const void* other) throw();
void FUN_1411a2370(void* request, const void* other) throw();
void FUN_14085ef10(void* request, const void* other) throw();
void FUN_141122510(void* request, const void* other) throw();
void FUN_1410fec10(void* request, const void* other) throw();
void FUN_141122650(void* request, const void* other) throw();
void FUN_14120e110(void* data, const void* other) throw();
void FUN_141208600(void* data, const void* other) throw();
void FUN_141208910(void* destination, const void* other) throw();
void FUN_14120de50(void* destination, const void* other) throw();
void FUN_14120dd20(void* destination, const void* other) throw();

// Position part of a combat path destination, copied member by member.  src: reasoned (layout from the copy)
struct CombatPathDestinationPoint {
    CombatPathDestinationPoint(const CombatPathDestinationPoint& other)
        : x(other.x), y(other.y), z(other.z), data(other.data), flags(other.flags) {}
    float x;
    float y;
    float z;
    void* data;
    uint32_t flags;
};

// src: RTTI (CombatPathDestination)
class CombatPathDestination : public CombatPathDestinationPoint {
public:
    virtual ~CombatPathDestination();
};

// Offset of a reference destination.  src: reasoned
struct CombatPathRefOffset {
    float x;
    float y;
};

// src: RTTI (CombatPathDestinationRef)
class CombatPathDestinationRef : public CombatPathDestination {
public:
    virtual ~CombatPathDestinationRef();
    uint32_t refHandle;
    CombatPathRefOffset offset;
};

// src: RTTI (CombatPathDestinationActor)
class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    virtual ~CombatPathDestinationActor();
    uint32_t actorHandle;
};

// src: RTTI (CombatPathDestinationLocation): the point only, no vtable
class CombatPathDestinationLocation : public CombatPathDestinationPoint {
};

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { FUN_1411d8e50(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { FUN_1408ab4a0(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { FUN_140860350(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { FUN_140860220(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestStandard)
class CombatPathRequestStandard {
public:
    void* request;
    CombatPathRequestStandard() : request(0) {}
};

// src: RTTI (CombatPathRequestRotatePath)
class CombatPathRequestRotatePath {
public:
    void* request;
    CombatPathRequestRotatePath() : request(0) {}
};

// src: RTTI (CombatPathRequestStraightPath)
class CombatPathRequestStraightPath {
public:
    void* request;
    CombatPathRequestStraightPath() : request(0) {}
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathRequestFlight {
public:
    void* request;
    CombatPathRequestFlight() { FUN_1411dcb80(this); }
};

// A reference-counted object held by a combat path request.  src: reasoned
class CombatPathRefCounted {
public:
    virtual ~CombatPathRefCounted();
    volatile long refCount;
};

// Smart pointer of a request: the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathSmartPointer {
    CombatPathSmartPointer(const CombatPathSmartPointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathRefCounted* object;
};

// Smart pointer of a goal policy: the copy stores the pointer again after taking the reference.  src: reasoned
struct CombatPathPolicyPointer {
    CombatPathPolicyPointer(const CombatPathPolicyPointer& other) : object(other.object)
    {
        CombatPathRefCounted* target = other.object;
        if (target) _InterlockedIncrement(&target->refCount);
        object = target;
    }
    CombatPathRefCounted* object;
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { FUN_1411a3c10(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat {
public:
    void* owner;
    void* threat;
};

// src: RTTI (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
};

// src: RTTI (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
    uint32_t flags;
};

// src: RTTI (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation {
public:
    void* owner;
    float x;
    float y;
    float z;
    bool found;
    CombatPathingGoalPolicyFindValidLocation(const CombatPathingGoalPolicyFindValidLocation& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), found(other.found) {}
};

// src: RTTI (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyRetreat(const CombatPathingGoalPolicyRetreat& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { FUN_14110de20(this, &other); }
    void* data[19];
};

// src: RTTI (CombatPathingGoalPolicyFindAttackLocation)
class CombatPathingGoalPolicyFindAttackLocation {
public:
    CombatPathAttackGoalData attack;
};

// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { FUN_14120e110(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;

// src: RTTI (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_141174720(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_1411a2370(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_14085ef10(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_141122510(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_1410fec10(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_141122650(this, &other); }
};

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
};

// Reference-counted object with the count first (no vtable).  src: reasoned
struct CombatPathIntrusiveObject {
    volatile long refCount;
};

// Pointer to it; the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathIntrusivePointer {
    CombatPathIntrusivePointer(const CombatPathIntrusivePointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathIntrusiveObject* object;
};

// src: RTTI (CombatPathRequestLanding)
class CombatPathRequestLanding {
public:
    CombatPathSmartPointer request;
    float x;
    float y;
    float z;
    float heading;
};

// src: RTTI (CombatPathRequestOrbit)
class CombatPathRequestOrbit {
public:
    CombatPathSmartPointer request;
    float radius;
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { FUN_141208600(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathRequestCovered)
class CombatPathRequestCovered {
public:
    CombatPathSmartPointer request;
    CombatPathPolicyPointer cover;
    CombatPathIntrusivePointer data;
    float x;
    float y;
    float z;
    float radius;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { FUN_141208910(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual ~CombatPathDestinationRefs();
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { FUN_14120de50(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual ~CombatPathDestinationFollowActor();
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { FUN_14120dd20(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationLocation*, void*);
}   // namespace f4m_141175070

// @f4 0x1411750f0
namespace f4m_1411750f0 {
extern "C" long DAT_145c08e70;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 DAT_145c08da0;
extern "C" float DAT_142d79a04;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

struct Range2_ { float lo; float hi; Range2_() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };

struct Range2_b { float lo; float hi; Range2_b() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };
struct Zero_ { int v; Zero_() : v(0) {} };
class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatCoveredPath : public CombatPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    char padCovered[0x38];
};

class CombatPathRequestStandard {
public:
    CombatPathRequestStandard() : unk00(0) {}
    void* unk00;
};

class CombatPathingGoalPolicyReturnToCombatArea {
public:
    CombatPathingGoalPolicyReturnToCombatArea() : m20(0) {}
    char pad0[0x20];
    void* m20;
    char pad28[0x10];
};
class CombatPathingSearchPolicyStandard;
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathRequestGeneric() : unk00(0), unk08(0), unkA(0), unkB(0) {}
    void* unk00;
    void* unk08;
    Goal goal;
    void* unkA;
    void* unkB;
    struct Flags_ { uint32_t v; bool b; Flags_() : v(0x10000), b(false) {} } flags;
};

class CombatPathRequestFlight {
public:
    CombatPathRequestFlight();
    char data[0x08];
};

struct NullPtr_ { void* p; NullPtr_() : p(0) {} };
struct Radius_ { float r; Radius_() : r(DAT_142d79a04) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(DAT_145c08da0), radius(DAT_142d79a04) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : unk68(0) {}
    virtual ~CombatPathDestinationRef();
    int unk68;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : unk78(0) {}
    virtual ~CombatPathDestinationActor();
    int unk78;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x1411750f0
template <>
CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT()
{
}
}   // namespace f4m_1411750f0

// @f4 0x1411751c0
namespace f4m_1411751c0 {
// Vftable of the concrete combat pathing request, installed at construction.
// src: RTTI symbol ?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindValidLocation@@VCombatPathingSearchPolicyStandard@@@@6B@
extern "C" char DAT_142d72b58[];

// Base-class constructor of the request.  src: shared symbol map (registered by address)
extern "C" void FUN_1411ed6e0(void* self, const void* params);

// Goal-policy parameters, copied into the request.  src: RTTI (policy layout)
struct CombatPathingGoalPolicyFindValidLocation {
    void* location;   // +0x00
    uint32_t unk08;   // +0x08
    uint32_t unk0c;   // +0x0c
    uint32_t unk10;   // +0x10
    uint8_t unk14;    // +0x14
};

// Object under construction.  src: RTTI (class layout)
struct CombatPathingRequestGeneric {
    char reserved[0x168];
    void* location;          // +0x168
    uint32_t unk170;         // +0x170
    uint32_t unk174;         // +0x174
    uint32_t unk178;         // +0x178
    uint8_t unk17c;          // +0x17c
    char pad17d[3];          // +0x17d
    void* search0;           // +0x180
    void* search8;           // +0x188
    void* search10;          // +0x190
};

// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>.
void* FUN_1411751c0(CombatPathingRequestGeneric* self, const CombatPathingGoalPolicyFindValidLocation* goal,
                    void* const* search)
{
    FUN_1411ed6e0(self, goal);
    *(void**)self = (void*)DAT_142d72b58;
    self->location = goal->location;
    self->unk170 = goal->unk08;
    self->unk174 = goal->unk0c;
    self->unk178 = goal->unk10;
    self->unk17c = goal->unk14;
    self->search0 = search[0];
    self->search8 = search[1];
    self->search10 = search[2];
    return self;
}
}   // namespace f4m_1411751c0

// @f4 0x141175250
namespace f4m_141175250 {
// FUN_141175250: CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation,
// CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric  // src: PDB 1.10.155

extern const unsigned char DAT_142d72b58[];
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

// CombatPathingRequest::CombatPathingRequest  // src: PDB 1.10.155
extern "C" void FUN_1411ed6e0(void* apThis);

struct NiPoint3Fields
{
    float x;
    float y;
    float z;
};

// CombatPathingGoalPolicyFindValidLocation  // src: PDB 1.10.155
struct GoalPolicyData
{
    void* pSearch;                      // +0x00
    NiPoint3Fields GoalLocation;        // +0x08
    unsigned char ucTraversalFlags;     // +0x14
};

// CombatPathingSearchPolicyStandard  // src: PDB 1.10.155
struct SearchPolicyData
{
    void* pSearch;                      // +0x00
    void* pRequest;                     // +0x08
    bool bBackwardSearch;               // +0x10
    bool bLargeActor;                   // +0x11
    bool bCanWalk;                      // +0x12
    bool bCanSwim;                      // +0x13
    bool bCanFloat;                     // +0x14
};

// CombatPathingRequestGeneric<...>  // src: PDB 1.10.155
struct CombatPathingRequestGenericData
{
    const void* vftable;                // +0x000
    char base[0x168 - 0x08];
    GoalPolicyData GoalData;            // +0x168
    SearchPolicyData SearchData;        // +0x180
};

CombatPathingRequestGenericData* FUN_141175250(CombatPathingRequestGenericData* this_)
{
    FUN_1411ed6e0(this_);
    this_->vftable = (const void*)DAT_142d72b58;
    this_->GoalData.pSearch = nullptr;
    NiPoint3Fields* goal = &this_->GoalData.GoalLocation;
    goal->x = DAT_145c08da0;
    goal->y = DAT_145c08da4;
    goal->z = DAT_145c08da8;
    this_->GoalData.ucTraversalFlags = 0;
    this_->SearchData.pSearch = nullptr;
    this_->SearchData.pRequest = nullptr;
    this_->SearchData.bBackwardSearch = false;
    this_->SearchData.bLargeActor = false;
    this_->SearchData.bCanWalk = true;
    this_->SearchData.bCanSwim = false;
    this_->SearchData.bCanFloat = false;
    return this_;
}
}   // namespace f4m_141175250

// @f4 0x1411752d0
namespace f4m_1411752d0 {
// Vtable of CombatPathingRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>.
// src: RTTI
extern const void* DAT_142d726b8;

struct RefObject {
    void* vftable;
    volatile long refCount;
};

// Copied into the request at +0x168. src: reasoned from the field copies.
struct ReturnToAreaSource {
    uint64_t a0;
    uint64_t a8;
    uint16_t a10;
    uint16_t pad12;
    uint32_t pad14;
    uint32_t a18;
    uint32_t a1c;
    uint32_t a20;
    uint32_t pad24;
    RefObject* ref;
    uint32_t a30;
    uint32_t a34;
    uint32_t a38;
};

struct PathTriple {
    uint64_t x;
    uint64_t y;
    uint64_t z;
};

void FUN_1411ed6e0(void* self);

// Constructor. src: RTTI, CombatPathingRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>
class CombatPathingRequestReturn {
public:
    const void* vftable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t f168;
    uint64_t f170;
    uint16_t f178;
    uint16_t pad17A;
    uint32_t pad17C;
    uint32_t f180;
    uint32_t f184;
    uint32_t f188;
    uint32_t pad18C;
    RefObject* f190;
    uint32_t f198;
    uint32_t f19C;
    uint32_t f1A0;
    uint32_t pad1A4;
    uint64_t f1A8;
    uint64_t f1B0;
    uint64_t f1B8;

    CombatPathingRequestReturn* FUN_1411752d0(const ReturnToAreaSource* source, const PathTriple* triple);
};

CombatPathingRequestReturn* CombatPathingRequestReturn::FUN_1411752d0(const ReturnToAreaSource* source, const PathTriple* triple) {
    FUN_1411ed6e0(this);
    vftable = &DAT_142d726b8;
    f168 = source->a0;
    f170 = source->a8;
    f178 = source->a10;
    f180 = source->a18;
    f184 = source->a1c;
    f188 = source->a20;
    f190 = source->ref;
    RefObject* held = source->ref;
    if (held)
        _InterlockedIncrement(&held->refCount);
    f190 = held;
    f198 = source->a30;
    f19C = source->a34;
    f1A0 = source->a38;
    f1A8 = triple->x;
    f1B0 = triple->y;
    f1B8 = triple->z;
    return this;
}
}   // namespace f4m_1411752d0

// @f4 0x1411753a0
namespace f4m_1411753a0 {
struct Object
{
	void** pVtable;
	char pad08[0x160];
	volatile unsigned __int64 u168;
	char pad170[0x20];
	volatile unsigned __int64 u190;
	char pad198[0x10];
	volatile unsigned __int64 u1a8;
	volatile unsigned __int64 u1b0;
	volatile unsigned int u1b8;
	volatile unsigned char u1bc;
};
extern void* DAT_142d726b8[];
void FUN_1411ed6e0(Object* apThis);

Object* FUN_1411753a0(Object* apThis)
{
	FUN_1411ed6e0(apThis);
	apThis->pVtable = DAT_142d726b8;
	apThis->u168 = 0;
	apThis->u190 = 0;
	apThis->u1a8 = 0;
	apThis->u1b0 = 0;
	apThis->u1bc = 0;
	apThis->u1b8 = 0x10000;
	return apThis;
}
}   // namespace f4m_1411753a0

// @f4 0x141175410
namespace f4m_141175410 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeCheckUnreachableTarget {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeCheckUnreachableTarget (src: RTTI)
extern const void* const DAT_142d71cb0[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);

// src: RTTI + STRING "CheckUnreachableTarget": constructor of CombatBehaviorTreeCheckUnreachableTarget
CombatBehaviorTreeCheckUnreachableTarget* ConstructCombatBehaviorTreeCheckUnreachableTarget(CombatBehaviorTreeCheckUnreachableTarget* tree)
{
    FUN_1410c9500(tree, "CheckUnreachableTarget");
    tree->vtable = DAT_142d71cb0;
    return tree;
}
}   // namespace f4m_141175410

// @f4 0x141175440
namespace f4m_141175440 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeFindValidLocation {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeFindValidLocation (src: RTTI)
extern const void* const DAT_142d72198[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);

// src: RTTI + STRING "FindValidLocation": constructor of CombatBehaviorTreeFindValidLocation
CombatBehaviorTreeFindValidLocation* ConstructCombatBehaviorTreeFindValidLocation(CombatBehaviorTreeFindValidLocation* tree)
{
    FUN_1410c9500(tree, "FindValidLocation");
    tree->vtable = DAT_142d72198;
    return tree;
}
}   // namespace f4m_141175440

// @f4 0x141175470
namespace f4m_141175470 {
struct CombatBehaviorTree
{
    const void* dispatch;
};

extern const void* DAT_142d71d70[];
CombatBehaviorTree* FUN_1410c9500(CombatBehaviorTree* tree, const char* name);

CombatBehaviorTree* FUN_141175470(CombatBehaviorTree* tree)
{
    FUN_1410c9500(tree, "ReturnToCombatArea");
    tree->dispatch = DAT_142d71d70;
    return tree;
}
}   // namespace f4m_141175470

// @f4 0x1411759a0
namespace f4m_1411759a0 {
// One chained hash-table slot.
struct HashEntry_1411759a0
{
    uint32_t key;               // 0x00
    uint32_t value;             // 0x04
    HashEntry_1411759a0* next;  // 0x08
};

// The table: bucket array at 0x20.
struct HashTable_1411759a0
{
    int unk00;
    uint32_t count;      // 0x04
    uint32_t limit;      // 0x08
    uint32_t unk0C;      // 0x0C
    void* end;           // 0x10
    int unk18;
    HashEntry_1411759a0* buckets;   // 0x20
};

struct OwnedObject;

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141181870(uint32_t* key, uint32_t* value);
void FUN_141b0f450(uint64_t*,int*);
void FUN_141b0f2e0(uint64_t*,OwnedObject*,int);

// Releases every node of the table and frees its bucket array.
void FUN_1411759a0(HashTable_1411759a0* table)
{
    HashEntry_1411759a0* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next != 0)
            {
                uint32_t key = entry->key;
                FUN_141181870(&key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        entry = table->buckets;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, (OwnedObject*)entry, 0);
        table->count = 0;
        table->limit = 0;
        table->buckets = 0;
        table->unk0C = 0;
    }
    else
    {
        table->count = 0;
        table->limit = 0;
        table->unk0C = 0;
    }
}
}   // namespace f4m_1411759a0

// @f4 0x141175af0
namespace f4m_141175af0 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectBack {
    char unk;
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct EventObject1 : public EventObjectFront1, public EventObjectBack {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* FUN_1409b3c00(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void FUN_14087ecd0(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t DAT_145ad85a4;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void FUN_141175af0(EventObjectBack* part)
{
    ThreadState* state = DAT_146a8c8f0;
    EventObject1* object = static_cast<EventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    FUN_14087ecd0(handler, DAT_145ad85a4, FUN_1409b3c00(&handle, state, object));
}
}   // namespace f4m_141175af0

// @f4 0x141175bb0
namespace f4m_141175bb0 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectBack {
    char unk;
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct EventObject1 : public EventObjectFront1, public EventObjectBack {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* FUN_1409b3c00(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void FUN_14087ecd0(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t DAT_145ad85a4;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void FUN_141175bb0(EventObjectBack* part)
{
    ThreadState* state = DAT_146a8c8f0;
    EventObject1* object = static_cast<EventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    FUN_14087ecd0(handler, DAT_145ad85a4, FUN_1409b3c00(&handle, state, object));
}
}   // namespace f4m_141175bb0

// @f4 0x141175ce0
namespace f4m_141175ce0 {
struct EventGroup;
struct EventTable;

struct ThreadContext
{
    EventGroup* GetGroup() const
    {
        const size_t groupOffset = 0x158;
        return *reinterpret_cast<EventGroup* const*>(reinterpret_cast<const unsigned char*>(this) + groupOffset);
    }
};

struct EventGroup
{
    EventTable* GetTable() const
    {
        const size_t tableOffset = 0x68;
        return *reinterpret_cast<EventTable* const*>(reinterpret_cast<const unsigned char*>(this) + tableOffset);
    }
};

struct EventValue
{
    ThreadContext* context;
    int32_t relativeValue;
};

struct TrackedEvent
{
    uint8_t eventType;
    uint8_t eventTag;
};

extern __declspec(thread) ThreadContext* DAT_146a8c8f0;
extern uint32_t DAT_145ad85a4;

EventValue* FUN_1409b3c00(EventValue* result, ThreadContext* context, const void* value);
void FUN_14087ecd0(EventTable* table, uint32_t eventID, const EventValue* value);

void FUN_141175ce0(TrackedEvent* event)
{
    const uint8_t* tag = &event->eventTag;
    ThreadContext* thread = DAT_146a8c8f0;
    const void* value = tag ? tag - offsetof(TrackedEvent, eventTag) : 0;

    EventTable* table = thread->GetGroup()->GetTable();
    EventValue encoded;
    FUN_14087ecd0(table, DAT_145ad85a4, FUN_1409b3c00(&encoded, thread, value));
}
}   // namespace f4m_141175ce0

// @f4 0x141175d40
namespace f4m_141175d40 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectHeldPart {
    char unk;

    EventObjectHeldPart* Part()
    {
        return this;
    }
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct HeldEventObject1 : public EventObjectFront1, public EventObjectHeldPart {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* FUN_1409b3c00(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void FUN_14087ecd0(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t DAT_145ad85a4;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void FUN_141175d40(HeldEventObject1* whole)
{
    EventObjectHeldPart* part = whole->Part();
    ThreadState* state = DAT_146a8c8f0;
    HeldEventObject1* object = static_cast<HeldEventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    FUN_14087ecd0(handler, DAT_145ad85a4, FUN_1409b3c00(&handle, state, object));
}
}   // namespace f4m_141175d40

// @f4 0x141175dc0
namespace f4m_141175dc0 {
struct RefCounted_141175dc0 {
    virtual void unk00();
    virtual void destroy();
    long refcount;
};

struct Owner_141175dc0 {
    uint8_t pad[0x1F8];
    RefCounted_141175dc0* ptr;
};

void FUN_1408638f0(Owner_141175dc0* owner);

void FUN_141175dc0(Owner_141175dc0* owner) {
    RefCounted_141175dc0* obj = owner->ptr;
    if (obj && _InterlockedDecrement(&obj->refcount) == 0)
        obj->destroy();
    FUN_1408638f0(owner);
}
}   // namespace f4m_141175dc0

// @f4 0x141175df0
namespace f4m_141175df0 {
struct Owner_141175dc0;

struct RefCounted_141175df0 {
    virtual void unk00();
    virtual void destroy();
    long refcount;
};

struct Owner_141175df0 {
    uint8_t pad[0x1F8];
    RefCounted_141175df0* ptr;
};
void FUN_1408638f0(Owner_141175dc0*);

void FUN_141175df0(Owner_141175df0* owner) {
    RefCounted_141175df0* obj = owner->ptr;
    if (obj && _InterlockedDecrement(&obj->refcount) == 0)
        obj->destroy();
    FUN_1408638f0((Owner_141175dc0*)owner);
}
}   // namespace f4m_141175df0

// @f4 0x141175e30
namespace f4m_141175e30 {
struct Owner_141175dc0;

struct RefCounted_141175e30 {
    virtual void unk00();
    virtual void destroy();
    long refcount;
};

struct Owner_141175e30 {
    uint8_t pad[0x1F8];
    RefCounted_141175e30* ptr;
};
void FUN_1408638f0(Owner_141175dc0*);

void FUN_141175e30(Owner_141175e30* owner) {
    RefCounted_141175e30* obj = owner->ptr;
    if (obj && _InterlockedDecrement(&obj->refcount) == 0)
        obj->destroy();
    FUN_1408638f0((Owner_141175dc0*)owner);
}
}   // namespace f4m_141175e30

// @f4 0x141175e60
namespace f4m_141175e60 {
void FUN_140863bd0(void*);
void FUN_1411e36f0(void*);

void FUN_141175e60(void* apArg1)
{
    FUN_140863bd0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x80));
    FUN_1411e36f0(apArg1);
}
}   // namespace f4m_141175e60

// @f4 0x141175e80
namespace f4m_141175e80 {
void FUN_140863bd0(void*);
void FUN_1411e36f0(void*);

void FUN_141175e80(void* apArg1)
{
    FUN_140863bd0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x80));
    FUN_1411e36f0(apArg1);
}
}   // namespace f4m_141175e80

// @f4 0x141175f00
namespace f4m_141175f00 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The part of a combat path request generic over the ReturnToCombatArea goal policy that this teardown touches: the
// reference-counted pointer at +0 and the goal's at +0x30.
struct CombatPathRequestReturnToCombatArea75f00
{
	NiPointer<DeletedRefObject> m_request;  // 0
	uint64_t unk8;  // 8
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	NiPointer<NiRefObject>      m_goal;     // 30

	void FUN_141175f00();
};

// The teardown written out: the goal pointer is released first, then the request's pointer (members in reverse order).
void CombatPathRequestReturnToCombatArea75f00::FUN_141175f00()
{
	m_goal.Release();
	m_request.Release();
}
}   // namespace f4m_141175f00

// @f4 0x141175f50
namespace f4m_141175f50 {
class SharedObject_141175f50
{
public:
    virtual ~SharedObject_141175f50();

    uint32_t refCount;              // 0x08
};

class CombatPathBase_FUN_140862cd0
{
public:
    virtual ~CombatPathBase_FUN_140862cd0() throw();

    char pad08[0x14 - 0x08];
    uint32_t state;                 // 0x14
    char pad18[0xd0 - 0x18];
};

class CombatCoveredPath;
class CombatPathingGoalPolicyFindValidLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;
template <class Goal, class Search> class CombatPathRequestGeneric;
template <class Path> class CombatSharedPathT;

template <class Path, class Request, class Destination>
class CombatPathT : public CombatPathBase_FUN_140862cd0
{
public:
    virtual ~CombatPathT() throw();

    void FUN_1411d9840() throw();

    SharedObject_141175f50* shared;     // 0xd0
};

template <>
CombatPathT<CombatSharedPathT<CombatCoveredPath>,
            CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>,
            CombatPathDestinationNone>::~CombatPathT() throw()
{
    if (state - 1 <= 3)
        FUN_1411d9840();
    SharedObject_141175f50* p = shared;
    if (p && _InterlockedDecrement((long*)&p->refCount) == 0)
        delete p;
}
}   // namespace f4m_141175f50

// @f4 0x141175fa0
namespace f4m_141175fa0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyReturnToCombatArea@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@6B@
// at DAT_142d72a58, the vtable this teardown installs).
extern const void* DAT_142d72a58;

// A combat path (shared covered path, ReturnToCombatArea request, Location destination): the shared-path base part (torn down by FUN_140862cd0)
// up to +0xd0, then two reference-counted pointers of the request.
struct CombatPathReturnToCombatArea75fa0
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	uint64_t unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8;  // 98-CF
	NiPointer<DeletedRefObject> m_request;  // D0
	uint64_t unkD8, unkE0, unkE8, unkF0, unkF8;  // D8-FF
	NiPointer<NiRefObject>      m_goal;     // 100

	void FUN_141175fa0();
	void FUN_1411d9840();
	void FUN_140862cd0();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, releases the
// pointers at +0x100 and +0xd0, then the base part's teardown.
void CombatPathReturnToCombatArea75fa0::FUN_141175fa0()
{
	m_vtable = &DAT_142d72a58;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_goal.Release();
	m_request.Release();
	FUN_140862cd0();
}
}   // namespace f4m_141175fa0
