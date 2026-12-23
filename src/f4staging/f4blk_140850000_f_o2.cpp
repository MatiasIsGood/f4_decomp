// src/f4staging/f4blk_140850000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <float.h>
#include <intrin.h>

// @f4 0x14085f170
namespace f4m_14085f170 {
extern "C" {
    extern void* DAT_142d08f80[];
    extern void* DAT_142d08f98[];
    extern void* DAT_142d0a558[];
    extern void* DAT_142d0a650[];
    void __fastcall FUN_140860220(void* p, void* a1, void* a4);
    void __fastcall FUN_14085ef10(void* p, void* a2);
}

struct _14085f170_Pair {
    uint32_t x;
    uint32_t y;
};

struct _14085f170_SrcSub {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t pad0c;
    uint64_t d;
    uint32_t e;
};

struct _14085f170_SrcBase {
    void* vtbl;
    _14085f170_SrcSub inner;
    uint32_t f;
    _14085f170_Pair g;
    uint32_t pad34;
    uint32_t h;
};

struct _14085f170_Ifc {
    void* vtbl;
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t pad14;
    uint64_t d;
    uint32_t e;
    uint32_t pad24;
    uint32_t f;
    _14085f170_Pair g;
    uint32_t pad34;
    uint32_t h;
};

struct _14085f170_Tail {
    uint8_t data[0x10];
    _14085f170_Tail(void* a2) { FUN_14085ef10(this, a2); }
};

struct _14085f170_Base {
    void* vtbl;
    uint8_t baseData[0xc8];
    _14085f170_Ifc ifc;
    _14085f170_Base(void* a1, void* a4) { FUN_140860220(this, a1, a4); }
};

struct _14085f170_Obj : public _14085f170_Base {
    _14085f170_Tail tail;

    // Initializes base state, member tail, interface fields, and derived vtables.
    // src: reasoned name
    _14085f170_Obj(void* a1, void* a2, const _14085f170_SrcBase* a3, void* a4);
};

_14085f170_Obj::_14085f170_Obj(void* a1, void* a2, const _14085f170_SrcBase* a3, void* a4)
    : _14085f170_Base(a1, a4)
    , tail(a2)
{
    const _14085f170_SrcSub* src = a3 ? &a3->inner : 0;
    ifc.a = src->a;
    ifc.b = src->b;
    ifc.c = src->c;
    ifc.d = src->d;
    ifc.e = src->e;
    ifc.vtbl = DAT_142d08f80;
    ifc.f = a3->f;
    ifc.g = a3->g;
    ifc.vtbl = DAT_142d08f98;
    ifc.h = a3->h;
    vtbl = DAT_142d0a558;
    ifc.vtbl = DAT_142d0a650;
}
}   // namespace f4m_14085f170

// @f4 0x14085f240
namespace f4m_14085f240 {
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

extern NiPoint3 DAT_145c08da0;
extern const float DAT_142d79a04;
struct PathRequestTable;
extern PathRequestTable DAT_14374dd40;
extern const void* DAT_142d0a558[];
extern const void* DAT_142d0a650[];

struct CombatPathDestinationPart
{
    const void* const* vtable;
    float pointX;
    float pointY;
    float pointZ;
    uint32_t unk14;
    uint64_t unk18;
    float unk20;
    uint32_t unk24;
    uint32_t unk28;
    float unk2C;
    float unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3C;

    void Init()
    {
        pointX = DAT_145c08da0.x;
        pointY = DAT_145c08da0.y;
        pointZ = DAT_145c08da0.z;
        unk18 = 0;
        float* slot = &unk20;
        *slot = DAT_142d79a04;
        unk28 = 0;
        unk2C = -FLT_MAX;
        unk30 = -FLT_MAX;
        unk38 = 0;
    }
};

struct CombatPathRequestPart
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint32_t unk50;
    uint8_t unk54;
    uint8_t unk55;
    uint16_t unk56;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint32_t unk70;
    uint32_t unk74;
    uint32_t unk78;
    uint32_t unk7C;
    PathRequestTable* unk80;
    uint64_t unk88;
    uint64_t unk90;

    void Init()
    {
        unk00 = 0;
        unk08 = 0;
        unk30 = 0;
        unk38 = 0;
        unk40 = 0;
        unk48 = 0;
        uint32_t* flags = &unk50;
        *flags = 0x10000;
        unk54 = 0;
        unk58 = 0;
        unk60 = 0;
        unk74 = 0;
        unk78 = 0;
        unk7C = 0;
        unk90 = 0;
        unk80 = &DAT_14374dd40;
    }
};

// Charge path: shared covered path at 0, actor destination at +0xD0, generic charge request at +0x110.  src: RTTI
struct CombatChargePath
{
    const void* const* vtable;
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
    uint32_t unkB8;
    uint32_t unkBC;
    float unkC0;
    float unkC4;
    uint64_t unkC8;
    CombatPathDestinationPart destination;
    CombatPathRequestPart request;

    CombatChargePath* FUN_14085f240();
};

void FUN_1408602c0(CombatChargePath* path);

CombatChargePath* CombatChargePath::FUN_14085f240()
{
    FUN_1408602c0(this);
    request.Init();
    destination.Init();
    vtable = DAT_142d0a558;
    destination.vtable = DAT_142d0a650;
    return this;
}
}   // namespace f4m_14085f240

// @f4 0x14085f350
namespace f4m_14085f350 {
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

// src: RTTI (CombatPathingGoalPolicyFlankDistant)
class CombatPathingGoalPolicyFlankDistant {
public:
    void* owner;
    float x;
    float y;
    float z;
    float minDistance;
    float maxDistance;
    float angle;
    float weight;
    CombatPathingGoalPolicyFlankDistant(const CombatPathingGoalPolicyFlankDistant& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), minDistance(other.minDistance),
          maxDistance(other.maxDistance), angle(other.angle), weight(other.weight) {}
};

// src: RTTI (CombatPathingGoalPolicyWithdraw)
class CombatPathingGoalPolicyWithdraw {
public:
    void* owner;
    float x;
    float y;
    float z;
    float minDistance;
    float maxDistance;
    float angle;
    float weight;
    CombatPathingGoalPolicyWithdraw(const CombatPathingGoalPolicyWithdraw& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), minDistance(other.minDistance),
          maxDistance(other.maxDistance), angle(other.angle), weight(other.weight) {}
};

// src: RTTI (CombatPathingSearchPolicyWithdraw)
class CombatPathingSearchPolicyWithdraw {
public:
    void* a;
    void* b;
    void* c;
    void* d;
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
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>*, const CombatPathDestinationLocation*, void*);
}   // namespace f4m_14085f350

// @f4 0x14085f450
namespace f4m_14085f450 {
// src: PC_PDB_2019 0x14085f450
class CombatCoveredPath {};
template<class T> class CombatSharedPathT { public: CombatSharedPathT(); char pad[0xd0]; };
class CombatPathingGoalPolicyWithdraw {}; class CombatPathingSearchPolicyWithdraw {};
template<class G,class S> class CombatPathRequestGeneric {};
class CombatPathDestinationLocation {};
extern "C" float DAT_145c08da0; extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8; extern "C" float DAT_142d79a04;
extern "C" char DAT_142d0aa08[];
template<class A,class R,class D> class CombatPathT {
public:
  CombatPathT();
  A base;
  long long f_d0; long long f_d8; char p1[0x20];
  long long f_100; long long f_108; unsigned int f_110; unsigned char f_114; unsigned int f_118; char p2[4];
  float f_120; float f_124; float f_128; long long f_130; float f_138;
};
template<> CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw,CombatPathingSearchPolicyWithdraw>,CombatPathDestinationLocation>::CombatPathT()
{
  f_d0=0; f_d8=0; f_100=0; f_108=0; f_114=0; f_118=0;
  f_110=0x10000;
  f_120=DAT_145c08da0; f_124=DAT_145c08da4; f_128=DAT_145c08da8; f_130=0;
  float* p138 = &f_138;
  *p138 = DAT_142d79a04;
  *(void**)this = DAT_142d0aa08;
}
}   // namespace f4m_14085f450

// @f4 0x14085f4f0
namespace f4m_14085f4f0 {
extern "C" {
    extern void* DAT_142d08f80[];
    extern void* DAT_142d08f98[];
    extern void* DAT_142d0a348[];
    extern void* DAT_142d0a440[];
    void __fastcall FUN_140860350(void* p, void* a1, void* a4);
    void __fastcall FUN_14085ef10(void* p, void* a2);
}

struct _14085f4f0_Pair {
    uint32_t x;
    uint32_t y;
};

struct _14085f4f0_SrcSub {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t pad0c;
    uint64_t d;
    uint32_t e;
};

struct _14085f4f0_SrcBase {
    void* vtbl;
    _14085f4f0_SrcSub inner;
    uint32_t f;
    _14085f4f0_Pair g;
    uint32_t pad34;
    uint32_t h;
};

struct _14085f4f0_Ifc {
    void* vtbl;
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t pad14;
    uint64_t d;
    uint32_t e;
    uint32_t pad24;
    uint32_t f;
    _14085f4f0_Pair g;
    uint32_t pad34;
    uint32_t h;
};

struct _14085f4f0_Tail {
    uint8_t data[0x10];
    _14085f4f0_Tail(void* a2) { FUN_14085ef10(this, a2); }
};

struct _14085f4f0_Base {
    void* vtbl;
    uint8_t baseData[0x90];
    _14085f4f0_Ifc ifc;
    _14085f4f0_Base(void* a1, void* a4) { FUN_140860350(this, a1, a4); }
};

struct _14085f4f0_Obj : public _14085f4f0_Base {
    _14085f4f0_Tail tail;

    // Initializes base state, member tail, interface fields, and derived vtables.
    // src: reasoned name
    _14085f4f0_Obj(void* a1, void* a2, const _14085f4f0_SrcBase* a3, void* a4);
};

_14085f4f0_Obj::_14085f4f0_Obj(void* a1, void* a2, const _14085f4f0_SrcBase* a3, void* a4)
    : _14085f4f0_Base(a1, a4)
    , tail(a2)
{
    const _14085f4f0_SrcSub* src = a3 ? &a3->inner : 0;
    ifc.a = src->a;
    ifc.b = src->b;
    ifc.c = src->c;
    ifc.d = src->d;
    ifc.e = src->e;
    ifc.vtbl = DAT_142d08f80;
    ifc.f = a3->f;
    ifc.g = a3->g;
    ifc.vtbl = DAT_142d08f98;
    ifc.h = a3->h;
    vtbl = DAT_142d0a348;
    ifc.vtbl = DAT_142d0a440;
}
}   // namespace f4m_14085f4f0

// @f4 0x14085f5c0
namespace f4m_14085f5c0 {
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

template <class T>
class CombatSharedPathT : public T {
public:
    CombatSharedPathT();
    virtual ~CombatSharedPathT();
    char padShared[0x58];
};

class CombatPathRequestStandard {
public:
    CombatPathRequestStandard() : unk00(0) {}
    void* unk00;
};

extern "C" char DAT_14374dd40[];
class CombatPathingGoalPolicyCharge {
public:
    CombatPathingGoalPolicyCharge() : m0(0), m8(0), m1c(0), m20(0), m24(0), m28(DAT_14374dd40), m38(0) {}
    void* m0;
    void* m8;
    char pad10[0xc];
    uint32_t m1c;
    uint32_t m20;
    uint32_t m24;
    const char* m28;
    char pad30[8];
    void* m38;
};
class CombatPathingSearchPolicyCharge {};
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathRequestGeneric() : unk00(0), unk08(0), unk30(0), unk38(0), unk40(0), unk48(0) {}
    void* unk00;
    void* unk08;
    char pad10[0x20];
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    struct Flags_ { uint32_t v; bool b; Flags_() : v(0x10000), b(false) {} } flags;
    Goal goal;
    Search search;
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

// src: PC_PDB_2019 0x14085f5c0
template <>
CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>, CombatPathDestinationActor>::CombatPathT()
{
}
}   // namespace f4m_14085f5c0

// @f4 0x14085f6d0
namespace f4m_14085f6d0 {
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

// src: RTTI (CombatPathingGoalPolicyFlankDistant)
class CombatPathingGoalPolicyFlankDistant {
public:
    void* owner;
    float x;
    float y;
    float z;
    float minDistance;
    float maxDistance;
    float angle;
    float weight;
    CombatPathingGoalPolicyFlankDistant(const CombatPathingGoalPolicyFlankDistant& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), minDistance(other.minDistance),
          maxDistance(other.maxDistance), angle(other.angle), weight(other.weight) {}
};

// src: RTTI (CombatPathingGoalPolicyWithdraw)
class CombatPathingGoalPolicyWithdraw {
public:
    void* owner;
    float x;
    float y;
    float z;
    float minDistance;
    float maxDistance;
    float angle;
    float weight;
    CombatPathingGoalPolicyWithdraw(const CombatPathingGoalPolicyWithdraw& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), minDistance(other.minDistance),
          maxDistance(other.maxDistance), angle(other.angle), weight(other.weight) {}
};

// src: RTTI (CombatPathingSearchPolicyWithdraw)
class CombatPathingSearchPolicyWithdraw {
public:
    void* a;
    void* b;
    void* c;
    void* d;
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
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>*, const CombatPathDestinationLocation*, void*);
}   // namespace f4m_14085f6d0

// @f4 0x14085f7d0
namespace f4m_14085f7d0 {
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

template <class T>
class CombatSharedPathT : public T {
public:
    CombatSharedPathT();
    virtual ~CombatSharedPathT();
    char padShared[0x58];
};

class CombatPathRequestStandard {
public:
    CombatPathRequestStandard() : unk00(0) {}
    void* unk00;
};

class CombatPathingGoalPolicyWithdraw {
public:
    char pad0[0x20];
};
class CombatPathingSearchPolicyWithdraw {
public:
    CombatPathingSearchPolicyWithdraw() : m0(0) {}
    uint32_t m0;
};
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathRequestGeneric() : unk00(0), unk08(0), unkA(0), unkB(0) { flags.v = 0x10000; }
    void* unk00;
    void* unk08;
    Goal goal;
    void* unkA;
    void* unkB;
    struct Flags_ { uint32_t v; bool b; Flags_() : b(false) {} } flags;
    Search search;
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

// src: PC_PDB_2019 0x14085f7d0
template <>
CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, CombatPathDestinationLocation>::CombatPathT()
{
}
}   // namespace f4m_14085f7d0

// @f4 0x14085f870
namespace f4m_14085f870 {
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
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>, CombatPathDestinationActor>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>*, const CombatPathDestinationActor*, void*);
}   // namespace f4m_14085f870

// @f4 0x14085f940
namespace f4m_14085f940 {
extern char DAT_14374dd40;
extern char DAT_142d0a138;
extern char DAT_142d0a230;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_142d79a04;

void FUN_1408ab420(void* object);

struct PathOrigin_14085f940
{
    float x;                          
    float y;                          
    float z;                          
};

struct CombatPathState_14085f940
{
    void* coveredPathVtable;          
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
    void* destinationVtable;          
    PathOrigin_14085f940 origin;      
    uint32_t unk8c;                   
    void* unk90;                      
    float speed;                      
    uint32_t unk9c;                   
    uint32_t unka0;                   
    uint32_t minValue;                
    uint32_t maxValue;                
    uint32_t unkac;                   
    uint32_t unkb0;                   
    uint32_t unkb4;                   
    uint64_t unkb8;                   
    uint64_t unkc0;                   
    uint64_t unkc8;                   
    uint64_t unkd0;                   
    uint64_t unkd8;                   
    uint64_t unke0;                   
    uint64_t unke8;                   
    uint64_t unkf0;                   
    uint64_t unkf8;                   
    uint64_t unk100;                  
    uint32_t unk108;                  
    uint8_t unk10c;                   
    uint8_t unk10d;                   
    uint8_t unk10e;                   
    uint8_t unk10f;                   
    uint64_t unk110;                  
    uint64_t unk118;                  
    uint64_t unk120;                  
    uint32_t unk128;                  
    uint32_t unk12c;                  
    uint32_t unk130;                  
    uint32_t unk134;                  
    void* targetData;                 
    uint64_t unk140;                  
    uint64_t unk148;                  
};

CombatPathState_14085f940* FUN_14085f940(CombatPathState_14085f940* state)
{
    FUN_1408ab420(state);

    state->unkb8 = 0;
    (&state->unkc0)[0] = 0;
    state->unke8 = 0;
    state->unkf0 = 0;
    state->unkf8 = 0;
    state->unk100 = 0;
    state->unk108 = 0x10000;
    state->unk10c = 0;
    state->unk110 = 0;
    state->unk118 = 0;
    state->unk12c = 0;
    state->unk130 = 0;
    state->unk134 = 0;
    state->unk148 = 0;

    state->targetData = &DAT_14374dd40;
    void* coveredVtable = &DAT_142d0a138;

    state->origin.x = DAT_145c08da0;
    state->origin.y = DAT_145c08da4;
    state->origin.z = DAT_145c08da8;
    state->unk90 = 0;
    state->speed = DAT_142d79a04;
    (&state->unka0)[0] = 0;
    state->minValue = 0xff7fffff;
    state->maxValue = 0xff7fffff;
    (&state->unkb0)[0] = 0;

    state->coveredPathVtable = coveredVtable;
    state->destinationVtable = &DAT_142d0a230;
    return state;
}
}   // namespace f4m_14085f940

// @f4 0x14085fa40
namespace f4m_14085fa40 {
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

// src: RTTI (CombatPathingGoalPolicyFlankDistant)
class CombatPathingGoalPolicyFlankDistant {
public:
    void* owner;
    float x;
    float y;
    float z;
    float minDistance;
    float maxDistance;
    float angle;
    float weight;
    CombatPathingGoalPolicyFlankDistant(const CombatPathingGoalPolicyFlankDistant& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), minDistance(other.minDistance),
          maxDistance(other.maxDistance), angle(other.angle), weight(other.weight) {}
};

// src: RTTI (CombatPathingGoalPolicyWithdraw)
class CombatPathingGoalPolicyWithdraw {
public:
    void* owner;
    float x;
    float y;
    float z;
    float minDistance;
    float maxDistance;
    float angle;
    float weight;
    CombatPathingGoalPolicyWithdraw(const CombatPathingGoalPolicyWithdraw& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), minDistance(other.minDistance),
          maxDistance(other.maxDistance), angle(other.angle), weight(other.weight) {}
};

// src: RTTI (CombatPathingSearchPolicyWithdraw)
class CombatPathingSearchPolicyWithdraw {
public:
    void* a;
    void* b;
    void* c;
    void* d;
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
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>*, const CombatPathDestinationLocation*, void*);
}   // namespace f4m_14085fa40

// @f4 0x14085fb40
namespace f4m_14085fb40 {
// Stand-in for the CombatPath base (src: RTTI); its constructor is FUN_1408ab420.
class CombatPathBase_FUN_1408ab420
{
public:
    CombatPathBase_FUN_1408ab420();
    virtual ~CombatPathBase_FUN_1408ab420();

    char pad08[0x78 - 0x8];
};

class CombatCoveredPath;
class CombatPathingGoalPolicyWithdraw;
class CombatPathingSearchPolicyWithdraw;
class CombatPathDestinationLocation;
template <class Goal, class Search> class CombatPathRequestGeneric;

extern const float DAT_145c08da0;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;
extern const float DAT_142d79a04;

struct PathFields_14085fb40
{
    PathFields_14085fb40() throw()
    {
        field78 = 0;
        field80 = 0;
        fielda8 = 0;
        fieldb0 = 0;
        fieldbc = 0;
        fieldc0 = 0;
        fieldb8 = 0x10000;
        fieldc8 = DAT_145c08da0;
        fieldcc = DAT_145c08da4;
        fieldd0 = DAT_145c08da8;
        fieldd8 = 0;
        fielde0 = DAT_142d79a04;
    }

    void* field78;          // 0x78
    void* field80;          // 0x80
    char pad88[0xa8 - 0x88];
    void* fielda8;          // 0xa8
    void* fieldb0;          // 0xb0
    uint32_t fieldb8;       // 0xb8
    uint8_t fieldbc;        // 0xbc
    uint32_t fieldc0;       // 0xc0
    char padc4[4];
    float fieldc8;          // 0xc8
    float fieldcc;          // 0xcc
    float fieldd0;          // 0xd0
    char padd4[4];
    void* fieldd8;          // 0xd8
    float fielde0;          // 0xe0
};

template <class Path, class Request, class Destination>
class CombatPathT : public CombatPathBase_FUN_1408ab420, public PathFields_14085fb40
{
public:
    CombatPathT() throw();
    virtual ~CombatPathT();
};

template <>
CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, CombatPathDestinationLocation>::CombatPathT() throw()
{
}
}   // namespace f4m_14085fb40

// @f4 0x14085fbe0
namespace f4m_14085fbe0 {
// src: RTTI (all class names below)
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;

class CombatPath;
void* FUN_1411d8e50(CombatPath* path, void* owner, void* pathingData) throw();

class __declspec(novtable) CombatPath
{
public:
    CombatPath(void* owner, void* pathingData) { FUN_1411d8e50(this, owner, pathingData); }
    virtual ~CombatPath();

    char data[0x38];
};

template <class GoalPolicy, class SearchPolicy> class CombatPathRequestGeneric;
void* FUN_14085ef10(void* request, void* goal) throw();

template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric
{
public:
    CombatPathRequestGeneric(void* goal) { FUN_14085ef10(this, goal); }

    char data[0x30];
};

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& src) : x(src.x), y(src.y), z(src.z) {}

    float x, y, z;
};

struct CombatPathDestination
{
    NiPoint3 location;   // 08
    void*    pCell;      // 18
    float    fRadius;    // 20
};

class CombatPathDestinationRef : public CombatPathDestination
{
public:
    virtual ~CombatPathDestinationRef();

    uint32_t refHandle;  // 28
    struct Offset
    {
        uint32_t x, y;
    } offset;            // 2C
};

class CombatPathDestinationActor : public CombatPathDestinationRef
{
public:
    virtual ~CombatPathDestinationActor();

    uint32_t actorHandle;  // 38
};

template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT(void* owner, void* goal, const Destination* destination, void* pathingData);
    virtual ~CombatPathT();
};

template <class Path, class Request, class Destination>
CombatPathT<Path, Request, Destination>::CombatPathT(void* owner, void* goal, const Destination* destination, void* pathingData)
    : Path(owner, pathingData), Request(goal), Destination(*destination)
{
}

template CombatPathT<CombatPath,
                     CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>,
                     CombatPathDestinationActor>::CombatPathT(void*, void*, const CombatPathDestinationActor*, void*);
}   // namespace f4m_14085fbe0

// @f4 0x14085fc90
namespace f4m_14085fc90 {
// src: PC_PDB_2019 0x14085fc90
extern "C" char DAT_142c4cc38[];   // NiRefObject vtable
extern "C" char DAT_142d08e58[];   // CombatPath vtable
extern "C" char DAT_142d0a028[];   // CombatPathT vtable (CombatPath subobject)
extern "C" char DAT_142d0a120[];   // CombatPathT vtable (CombatPathDestinationActor subobject)

extern "C" long DAT_145c08e70;
extern "C" char DAT_14374dd40[];
extern "C" float DAT_145c08da0;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;
extern "C" float DAT_142d79a04;

#pragma pack(push, 1)

struct NiRefObject {
    void* vfptr;    // 0x00
    uint32_t ref;   // 0x08
    uint32_t pad0c;
    NiRefObject() {
        void** vt = &this->vfptr;
        *vt = DAT_142c4cc38;
        ref = 0;
        _InterlockedIncrement(&DAT_145c08e70);
        vt = &this->vfptr;
        *vt = DAT_142d08e58;
    }
};

struct CombatPath : NiRefObject {
    uint32_t f10;
    uint32_t f14;
    uint32_t f18;
    uint32_t f1c;
    uint32_t f20;
    uint32_t f24;
    uint32_t f28;
    uint32_t f2c;
    uint64_t f30;
    uint32_t f38;
    uint32_t f3c;
    CombatPath() {
        f10 = 0;
        f20 = 0xff7fffffu;
        f24 = 0xff7fffffu;
        f30 = 0;
        f28 = 0xff7fffffu;
        f2c = 0xff7fffffu;
        f38 = 0;
    }
};

struct CombatPathDestinationActor {
    void* vfptr;    // 0x00 in the base, 0x40 in the derived object
    float f48;
    float f4c;
    float f50;
    uint32_t f54;
    uint64_t f58;
    float f60;
    uint32_t f64;
    uint32_t f68;
    uint32_t f6c;
    uint32_t f70;
    uint32_t f74;
    uint32_t f78;
    uint32_t f7c;
};

struct CombatPathRequestGeneric {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint64_t f30;
    uint64_t f38;
    uint64_t f40;
    uint64_t f48;
    uint32_t f50;
    uint8_t f54;
    uint8_t f55;
    uint8_t f56;
    uint8_t f57;
    uint64_t f58;
    uint64_t f60;
    uint64_t f68;
    uint32_t f70;
    uint64_t f74;
    uint32_t f7c;
    void* f80;
    uint64_t f88;
    uint64_t f90;
    CombatPathRequestGeneric() {
        f00 = 0;
        f08 = 0;
        f30 = 0;
        f38 = 0;
        f40 = 0;
        f48 = 0;
        f50 = 0x10000;
        f54 = 0;
        f58 = 0;
        f60 = 0;
        f74 = 0;
        f7c = 0;
        f90 = 0;
        f80 = DAT_14374dd40;
    }
};

inline void initDestinationFields(CombatPathDestinationActor* self) {
    self->f48 = DAT_145c08da0;
    self->f4c = DAT_145c08da4;
    self->f50 = DAT_145c08da8;
    self->f58 = 0;
    float* pf = &self->f60;
    *pf = DAT_142d79a04;
    self->f68 = 0;
    self->f6c = 0xff7fffffu;
    self->f70 = 0xff7fffffu;
    self->f78 = 0;
}

struct CombatPathT : CombatPath, CombatPathDestinationActor, CombatPathRequestGeneric {
    CombatPathT();
};

CombatPathT::CombatPathT() {
    initDestinationFields(static_cast<CombatPathDestinationActor*>(this));
    this->CombatPath::vfptr = DAT_142d0a028;
    static_cast<CombatPathDestinationActor*>(this)->vfptr = DAT_142d0a120;
}

#pragma pack(pop)
}   // namespace f4m_14085fc90

// @f4 0x14085fdb0
namespace f4m_14085fdb0 {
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

// src: RTTI (CombatPathingGoalPolicyFlankDistant)
class CombatPathingGoalPolicyFlankDistant {
public:
    void* owner;
    float x;
    float y;
    float z;
    float minDistance;
    float maxDistance;
    float angle;
    float weight;
    CombatPathingGoalPolicyFlankDistant(const CombatPathingGoalPolicyFlankDistant& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), minDistance(other.minDistance),
          maxDistance(other.maxDistance), angle(other.angle), weight(other.weight) {}
};

// src: RTTI (CombatPathingGoalPolicyWithdraw)
class CombatPathingGoalPolicyWithdraw {
public:
    void* owner;
    float x;
    float y;
    float z;
    float minDistance;
    float maxDistance;
    float angle;
    float weight;
    CombatPathingGoalPolicyWithdraw(const CombatPathingGoalPolicyWithdraw& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), minDistance(other.minDistance),
          maxDistance(other.maxDistance), angle(other.angle), weight(other.weight) {}
};

// src: RTTI (CombatPathingSearchPolicyWithdraw)
class CombatPathingSearchPolicyWithdraw {
public:
    void* a;
    void* b;
    void* c;
    void* d;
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
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>*, const CombatPathDestinationLocation*, void*);
}   // namespace f4m_14085fdb0

// @f4 0x14085fe90
namespace f4m_14085fe90 {
extern long DAT_145c08e70;

struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3() {}
};

extern NiPoint3 DAT_145c08da0;
extern float DAT_142d79a04;

class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual void* DeleteThis(uint32_t flags);

    long refCount;
};

class CombatObjectBase : public NiRefObject
{
public:
    CombatObjectBase() {}
};

class CombatObject;
class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase
{
public:
    CombatObjectT() {}
};

class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    CombatObject() {}
};

struct PathState
{
    uint32_t value;

    PathState() : value(0) {}
};

class CombatPath : public CombatObject
{
public:
    CombatPath()
    {
        bounds[0] = -3.402823466e+38f;
        bounds[1] = -3.402823466e+38f;
        bounds[2] = -3.402823466e+38f;
        bounds[3] = -3.402823466e+38f;
        unk30 = 0;
        unk38 = 0;
    }

    PathState unk10;
    uint32_t unk14;
    uint64_t unk18;
    float bounds[4];
    void* unk30;
    uint32_t unk38;
};

template <class Request>
class CombatPathRequest
{
public:
    CombatPathRequest() : unk40(0), unk48(0), unk70(0), unk78(0), unk80(0), unk82(1), unk84(0), unk88(0) {}

    void* unk40;
    void* unk48;
    uint64_t unk50[4];
    void* unk70;
    void* unk78;
    uint16_t unk80;
    uint16_t unk82;
    bool unk84;
    uint32_t unk88;
};

class CombatPathingGoalPolicyWithdraw;
class CombatPathingSearchPolicyWithdraw;

template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric;

template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<GoalPolicy, SearchPolicy> >
{
public:
    CombatPathRequestGeneric() {}
};

class CombatPathDestination
{
};

class CombatPathDestinationLocation : public CombatPathDestination
{
public:
    CombatPathDestinationLocation() { location.x = DAT_145c08da0.x; location.y = DAT_145c08da0.y; location.z = DAT_145c08da0.z; unkA0 = 0; unkA8 = DAT_142d79a04; }

    NiPoint3 location;
    void* unkA0;
    float unkA8;
};

template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT();
};

// src: RTTI (CombatPathT<CombatPath, CombatPathRequestGeneric<...Withdraw>, CombatPathDestinationLocation> vtable)
template <>
CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, CombatPathDestinationLocation>::CombatPathT()
{
}
}   // namespace f4m_14085fe90

// @f4 0x14085ff60
namespace f4m_14085ff60 {
// Intrusively reference-counted object (count at +8).
class RefCounted_14085ff60
{
public:
    virtual ~RefCounted_14085ff60();

    void IncRef() { _InterlockedIncrement((long*)&refCount); }

    uint32_t refCount;          // 0x08
};

template <class T>
class SmartPointer_14085ff60
{
public:
    SmartPointer_14085ff60(const SmartPointer_14085ff60& other) : pointer(other.pointer)
    {
        T* object = other.pointer;
        if (object)
            object->IncRef();
        pointer = object;
    }

    T* pointer;
};

// Stand-in for CombatPathingRequest (src: RTTI); its constructor is FUN_1411ed6e0.
class CombatPathingRequest_FUN_1411ed6e0
{
public:
    CombatPathingRequest_FUN_1411ed6e0() throw();
    virtual ~CombatPathingRequest_FUN_1411ed6e0();

    char pad008[0x168 - 0x8];
};

// src: RTTI (class name)
class CombatPathingGoalPolicyCharge
{
public:
    void* target;                                       // 0x00
    void* location;                                     // 0x08
    uint16_t flags;                                     // 0x10
    __declspec(align(8)) uint32_t value18;              // 0x18
    uint32_t value1C;                                   // 0x1C
    uint32_t value20;                                   // 0x20
    SmartPointer_14085ff60<RefCounted_14085ff60> first;     // 0x28
    SmartPointer_14085ff60<RefCounted_14085ff60> second;    // 0x30
};

// Stand-in for the search policy's copy constructor (FUN_1408610d0).
class SearchPolicy_FUN_1408610d0
{
public:
    SearchPolicy_FUN_1408610d0(const SearchPolicy_FUN_1408610d0& other) throw();

    char data[0x8];
};

// src: RTTI (class name)
class CombatPathingSearchPolicyCharge : public SearchPolicy_FUN_1408610d0
{
};

// src: RTTI (vtable ??_7?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyCharge@@VCombatPathingSearchPolicyCharge@@@@6B@)
template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric : public CombatPathingRequest_FUN_1411ed6e0
{
public:
    CombatPathingRequestGeneric(const GoalPolicy& goal, const SearchPolicy& search);
    virtual ~CombatPathingRequestGeneric();

    GoalPolicy goalPolicy;          // 0x168
    SearchPolicy searchPolicy;      // 0x1A0
};

template <>
CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::CombatPathingRequestGeneric(
    const CombatPathingGoalPolicyCharge& goal, const CombatPathingSearchPolicyCharge& search)
    : goalPolicy(goal), searchPolicy(search)
{
}
}   // namespace f4m_14085ff60
