// src/f4staging/f4blk_1411a0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string.h>
#include <float.h>

// @f4 0x1411a3030
namespace f4m_1411a3030 {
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

class CombatPathingGoalPolicyInvestigateLocation {
public:
    CombatPathingGoalPolicyInvestigateLocation() : m0(0), m8(0) {}
    void* m0;
    void* m8;
    char pad10[0x28];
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

// src: PC_PDB_2019 0x1411a3030
template <>
CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT()
{
}
}   // namespace f4m_1411a3030

// @f4 0x1411a3100
namespace f4m_1411a3100 {
void FUN_1411d8e50(void* path, void* a, void* b) throw();
void FUN_1408ab4a0(void* path, void* a, void* b) throw();
void FUN_140860220(void* path, void* a, void* b) throw();
void FUN_140860350(void* path, void* a, void* b) throw();
void FUN_1411dcb80(void* request) throw();
void FUN_1411a3c10(void* data, const void* other) throw();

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

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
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
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace f4m_1411a3100

// @f4 0x1411a3240
namespace f4m_1411a3240 {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x38];
	Member40_Object k40;
};

extern void* DAT_142d761c8[];
void FUN_1411d8e50(Object*, unsigned __int64, unsigned __int64);
void FUN_1411a25b0(void*, unsigned __int64);

Object* FUN_1411a3240(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, void*, unsigned __int64 auiArg4)
{
	FUN_1411d8e50(apThis, auiArg1, auiArg4);
	FUN_1411a25b0(&apThis->k40, auiArg2);
	apThis->pVtable = DAT_142d761c8;
	return apThis;
}
}   // namespace f4m_1411a3240

// @f4 0x1411a3300
namespace f4m_1411a3300 {
struct NavigationMesh
{
    void* vtable;
    long referenceCount;
};

struct InvestigationGoal
{
    uint64_t location;
    NavigationMesh* mesh;
    uint64_t surface;
    uint64_t cell;
    uint16_t triangle;
    uint32_t meshGeneration;
    int32_t positionX;
    int32_t positionY;
    int32_t positionZ;
    uint32_t visitationState;
    uint32_t flags;

    void CopyFrom(const InvestigationGoal& source)
    {
        location = source.location;
        mesh = source.mesh;
        NavigationMesh* retainedMesh = source.mesh;
        if (retainedMesh)
        {
            _InterlockedIncrement(&retainedMesh->referenceCount);
        }
        mesh = retainedMesh;
        surface = source.surface;
        cell = source.cell;
        triangle = source.triangle;
        positionX = source.positionX;
        positionY = source.positionY;
        positionZ = source.positionZ;
        flags = source.flags;
    }
};

struct StandardPathingSearch
{
    void* graph;
    void* filter;
    void* context;
};

struct InvestigationPathingRequest
{
    const void* vtable;
    uint8_t pathingState[0x138];
    void* path;
    uint32_t status;
    float distanceLimit;
    float costLimit;
    void* requester;
    void* result;
    InvestigationGoal goal;
    StandardPathingSearch search;
};

extern const void* DAT_142d765c8[];

void FUN_1411ed6e0(InvestigationPathingRequest* request);

InvestigationPathingRequest* FUN_1411a3300(InvestigationPathingRequest* request,
                                          const InvestigationGoal& goal,
                                          const StandardPathingSearch& search)
{
    FUN_1411ed6e0(request);
    request->vtable = DAT_142d765c8;
    request->goal.CopyFrom(goal);
    request->search.graph = search.graph;
    request->search.filter = search.filter;
    request->search.context = search.context;
    return request;
}
}   // namespace f4m_1411a3300

// @f4 0x1411a33d0
namespace f4m_1411a33d0 {
extern uint8_t DAT_142d765c8[];
void FUN_1411ed6e0();

uint64_t * FUN_1411a33d0(uint64_t *argument1)

{
  FUN_1411ed6e0();
  *argument1 = (uint64_t)DAT_142d765c8;
  argument1[0x2d] = 0;
  argument1[0x2e] = 0;
  argument1[0x2f] = 0;
  argument1[0x35] = 0;
  argument1[0x36] = 0;
  *(uint8_t *)((int64_t)argument1 + 0x1bc) = 0;
  *(uint32_t *)(argument1 + 0x37) = 0x10000;
  return argument1;
}
}   // namespace f4m_1411a33d0

// @f4 0x1411a3430
namespace f4m_1411a3430 {
struct Object;
struct Arg2;

struct Member168_Object
{
	char data[0x50];
};

struct Object
{
	void** pVtable;
	char pad08[0x160];
	Member168_Object k168;
	unsigned __int64 u1b8;
	unsigned __int64 u1c0;
	unsigned __int64 u1c8;
};

struct Arg2
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

extern void* DAT_142d75c88[];
void FUN_1411ed6e0();
void FUN_1411a3c10(void*, unsigned __int64);

Object* FUN_1411a3430(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2)
{
	FUN_1411ed6e0();
	apThis->pVtable = DAT_142d75c88;
	FUN_1411a3c10(&apThis->k168, auiArg1);
	apThis->u1b8 = apArg2->u0;
	apThis->u1c0 = apArg2->u8;
	apThis->u1c8 = apArg2->u10;
	return apThis;
}
}   // namespace f4m_1411a3430

// @f4 0x1411a34a0
namespace f4m_1411a34a0 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

class CombatPathingRequest;
void FUN_1411ed6e0(CombatPathingRequest* request);

// The base of the combat pathing requests.  src: RTTI (base class name)
// Its own constructor is out of line in the game; here it is the one call.
class __declspec(novtable) CombatPathingRequest {
public:
    CombatPathingRequest() { FUN_1411ed6e0(this); }

    virtual void Unknown0();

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
};

// The array storage with its shared constructor, which the header does not declare yet.
struct PolicyArrayAllocator : BSTArrayHeapAllocator {
    PolicyArrayAllocator() { FUN_141b10fd0(this); }
};

// The array base with its shared constructor, which the header does not declare yet.
struct PolicyArrayBase : BSTArrayBase {
    PolicyArrayBase() { FUN_141b10d00(this); }
};

// An array laid out as the engine's dynamic array.
struct PolicyArray : PolicyArrayAllocator, PolicyArrayBase {
};

// The goal policy of a search request.  src: RTTI
class CombatPathingGoalPolicySearch {
public:
    CombatPathingGoalPolicySearch() : unk00(0), unk08(0), unk10(0) {}

    void* unk00;
    uint32_t unk08;
    void* unk10;
    PolicyArray unk18;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

// A set of path flags, assigned as a whole.
struct PathFlags {
    PathFlags& operator=(uint32_t flags)
    {
        value = flags;
        return *this;
    }

    uint32_t value;
};

// The standard search policy.  src: RTTI
class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard() : unk00(0), unk08(0), unk10(0), unk1C(false) { flags = 0x10000; }

    void* unk00;
    void* unk08;
    void* unk10;
    PathFlags flags;
    bool unk1C;
};

// A pathing request made of a goal policy and a search policy.  src: RTTI
template <class Goal, class Search>
class CombatPathingRequestGeneric : public CombatPathingRequest {
public:
    CombatPathingRequestGeneric();

    virtual void Unknown0();

    Goal goal;
    Search search;
};

// src: RTTI (the vtable this constructor installs)
template <class Goal, class Search>
CombatPathingRequestGeneric<Goal, Search>::CombatPathingRequestGeneric()
{
}

template CombatPathingRequestGeneric<CombatPathingGoalPolicySearch,
                                     CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric();
}   // namespace f4m_1411a34a0

// @f4 0x1411a3530
namespace f4m_1411a3530 {
uint64_t FUN_1411ed6e0();
struct InterlockedWord4At70 {
    uint8_t precedingFields[112];
    volatile long value;
};
struct InterlockedWord4At80 {
    uint8_t precedingFields[128];
    volatile long value;
};

extern unsigned char DAT_142d76128[];

uint64_t FUN_1411a3530(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    FUN_1411ed6e0();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d76128);
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x168) = value391;
    const uint32_t value491 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x170) = value491;
    const uint64_t value581 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x178) = value581;
    const uint64_t value691 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    if (!(value691 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At80*>(value691)->value);
    }
    const uint32_t value851 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0x180) = value851;
    const uint32_t value941 = *reinterpret_cast<const uint32_t*>(arg2 + 0x1c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x184) = value941;
    const uint32_t value1031 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(arg1 + 0x188) = value1031;
    const uint64_t value1121 = *reinterpret_cast<const uint64_t*>(arg2 + 0x28);
    *reinterpret_cast<uint64_t*>(arg1 + 0x190) = value1121;
    const uint64_t value1231 = *reinterpret_cast<const uint64_t*>(arg2 + 0x28);
    if (!(value1231 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At70*>(value1231)->value);
    }
    const uint64_t value1361 = *reinterpret_cast<const uint64_t*>(arg3);
    *reinterpret_cast<uint64_t*>(arg1 + 0x198) = value1361;
    const uint64_t value1461 = *reinterpret_cast<const uint64_t*>(arg3 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1a0) = value1461;
    const uint64_t value1571 = *reinterpret_cast<const uint64_t*>(arg3 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1a8) = value1571;
    return arg1;
}
}   // namespace f4m_1411a3530

// @f4 0x1411a35f0
namespace f4m_1411a35f0 {
struct Object
{
	void** pVtable;
	char pad08[0x160];
	volatile unsigned __int64 u168;
	volatile unsigned int u170;
	char pad174[0x4];
	volatile unsigned __int64 u178;
	char pad180[0x10];
	volatile unsigned __int64 u190;
	volatile unsigned __int64 u198;
	volatile unsigned __int64 u1a0;
	volatile unsigned int u1a8;
	volatile unsigned char u1ac;
};
extern void* DAT_142d76128[];
void FUN_1411ed6e0(Object* apThis);

Object* FUN_1411a35f0(Object* apThis)
{
	FUN_1411ed6e0(apThis);
	apThis->pVtable = DAT_142d76128;
	apThis->u168 = 0;
	apThis->u170 = 0;
	apThis->u178 = 0;
	apThis->u190 = 0;
	apThis->u198 = 0;
	apThis->u1a0 = 0;
	apThis->u1ac = 0;
	apThis->u1a8 = 0x10000;
	return apThis;
}
}   // namespace f4m_1411a35f0

// @f4 0x1411a3650
namespace f4m_1411a3650 {
struct FieldInitializer
{
    typedef void (*InitializeMethod)(const FieldInitializer*, void*);
    const void* const* methods;
    const char* name;
    uint32_t offset;

    void Initialize(void* field) const
    {
        reinterpret_cast<InitializeMethod>(methods[3])(this, field);
    }
};

struct InitializationRegistry
{
    FieldInitializer** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
    uint32_t payloadAlignment;
    uint32_t payloadSize;
};

struct InitializableObject
{
    void* methods;
    void* owner;
    void* state;
    void* context;
    void* metadata;
    void* storage;
};

const InitializationRegistry* FUN_1411b5f90();

InitializableObject* FUN_1411a3650(InitializableObject* object)
{
    const InitializationRegistry* registry = FUN_1411b5f90();
    if (registry->count)
    {
        memset(object + 1, 0, registry->payloadSize);
        for (uint32_t index = 0; index < registry->count; ++index)
        {
            const FieldInitializer* initializer = registry->entries[index];
            initializer->Initialize(reinterpret_cast<uint8_t*>(object) + initializer->offset);
        }
    }
    return object;
}
}   // namespace f4m_1411a3650

// @f4 0x1411a36d0
namespace f4m_1411a36d0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_1411a36d0(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_1411a36d0

// @f4 0x1411a36f0
namespace f4m_1411a36f0 {
// src: PC_PDB_2019 0x1411a36f0
// CombatBehaviorContextSearch::CombatBehaviorContextSearch(): the static blackboard base, then no cover location,
// the investigate location at the default point, and the interrupt timer / search timestamp cleared to -FLT_MAX.

struct NiPoint3
{
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    float x, y, z;
};

extern const NiPoint3 DAT_145c08da0;   // default point

class TESWorldSpace;
class CombatCoverLocation;
class CombatBehaviorContextBase;

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

// src: PC_PDB_2019 (BGSWorldLocation)
class BGSWorldLocation
{
public:
    BGSWorldLocation() : Location(DAT_145c08da0), pWorldSpace(0) {}
    NiPoint3 Location;              // +00
    TESWorldSpace* pWorldSpace;     // +10
};

// src: PC_PDB_2019 (AITimer)
class AITimer
{
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
    float fStartTime;   // +00
    float fTargetTime;  // +04
};

// src: PC_PDB_2019 (AITimeStamp)
class AITimeStamp
{
public:
    AITimeStamp() : fTimeStamp(-FLT_MAX) {}
    float fTimeStamp;   // +00
};

template <class Context, class Base> class CombatBehaviorStaticBlackboardBase;

// src: PC_PDB_2019 (CombatStaticBlackboard<T>)
template <class T>
class CombatStaticBlackboard
{
public:
    CombatStaticBlackboard();
};

// src: PC_PDB_2019 (CombatBehaviorContext<T>)
template <class T>
class CombatBehaviorContext
    : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> >
{
};

// src: PC_PDB_2019 (CombatBehaviorContextSearch)
class CombatBehaviorContextSearch : public CombatBehaviorContext<CombatBehaviorContextSearch>
{
public:
    CombatBehaviorContextSearch();

    NiPointer<CombatCoverLocation> spCoverLocation;     // +00
    BGSWorldLocation InvestigateLocation;               // +08
    AITimer CheckInterruptTimer;                        // +20
    AITimeStamp fCurrentSearchStartTimeStamp;           // +28
    unsigned int uiCurrentSearchPriority;               // +2c
};

CombatBehaviorContextSearch::CombatBehaviorContextSearch() : uiCurrentSearchPriority(0)
{
}
}   // namespace f4m_1411a36f0

// @f4 0x1411a3750
namespace f4m_1411a3750 {
struct CombatBehaviorStackFrame
{
    uint64_t unk00;
    uint32_t uiDataOffset;
    uint32_t unk0c;
};

struct CombatBehaviorStack
{
    char* pDataBuffer;
    uint64_t unk08;
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame* pHeap;
        CombatBehaviorStackFrame kLocal[1];
    };

    CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }
};

struct CombatBehaviorStackObjectPtr
{
    CombatBehaviorStack* pStack;
    uint32_t uiIndex;

    template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
};

class CombatBehaviorThread
{
public:
    CombatBehaviorStackObjectPtr GetCurrentObject() const { return kCurrentObject; }

    uint8_t pad00[0x128];
    CombatBehaviorStackObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

extern float DAT_145ac7a08;

class AITimeStamp
{
public:
    AITimeStamp() {}
    AITimeStamp(float af) : fTime(af) {}
    static AITimeStamp GetCurrent() { return AITimeStamp(DAT_145ac7a08); }
    float fTime;
};

struct CombatBehaviorContextSearch
{
    uint8_t pad00[0x28];
    AITimeStamp kTime;
    uint32_t uiPriority;
};

template <class T>
class CombatBehaviorContextAction
{
};

class CombatBehaviorSearchAction : public CombatBehaviorContextAction<CombatBehaviorContextSearch>
{
public:
    CombatBehaviorSearchAction(uint32_t auiPriority);
};

inline CombatBehaviorSearchAction::CombatBehaviorSearchAction(uint32_t auiPriority)
{
    CombatBehaviorContextSearch* pContext = DAT_146a8c8f0->GetCurrentObject().Get<CombatBehaviorContextSearch>();
    pContext->uiPriority = auiPriority;
    pContext->kTime = AITimeStamp::GetCurrent();
}

class CombatPath;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

class AITimer
{
public:
    AITimer() : fStartTime(-3.402823466e+38F), fTargetTime(-3.402823466e+38F) {}
    float fStartTime;
    float fTargetTime;
};

class CombatBehaviorSearch : public CombatBehaviorSearchAction
{
public:
    CombatBehaviorSearch(uint32_t auiPriority);

    NiPointer<CombatPath> spPath;
    AITimer CheckTimer;
};

// src: PC_PDB_2019 0x1411a3750
CombatBehaviorSearch::CombatBehaviorSearch(uint32_t auiPriority) :
    CombatBehaviorSearchAction(auiPriority)
{
}
}   // namespace f4m_1411a3750

// @f4 0x1411a37d0
namespace f4m_1411a37d0 {
struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
};


Object* FUN_1411a37d0(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0xff7fffff;
	apThis->uc = 0xff7fffff;
	return apThis;
}
}   // namespace f4m_1411a37d0

// @f4 0x1411a37f0
namespace f4m_1411a37f0 {
struct CombatBehaviorStackFrame
{
    uint64_t unk00;
    uint32_t uiDataOffset;
    uint32_t unk0c;
};

struct CombatBehaviorStack
{
    char* pDataBuffer;
    uint64_t unk08;
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame* pHeap;
        CombatBehaviorStackFrame kLocal[1];
    };

    CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }
};

struct CombatBehaviorStackObjectPtr
{
    CombatBehaviorStack* pStack;
    uint32_t uiIndex;

    template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
};

class CombatBehaviorThread
{
public:
    CombatBehaviorStackObjectPtr GetCurrentObject() const { return kCurrentObject; }

    uint8_t pad00[0x128];
    CombatBehaviorStackObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

extern float DAT_145ac7a08;

class AITimeStamp
{
public:
    AITimeStamp() {}
    AITimeStamp(float af) : fTime(af) {}
    static AITimeStamp GetCurrent() { return AITimeStamp(DAT_145ac7a08); }
    float fTime;
};

struct CombatBehaviorContextSearch
{
    uint8_t pad00[0x28];
    AITimeStamp kTime;
    uint32_t uiPriority;
};

template <class T>
class CombatBehaviorContextAction
{
};

class CombatBehaviorSearchAction : public CombatBehaviorContextAction<CombatBehaviorContextSearch>
{
public:
    CombatBehaviorSearchAction(uint32_t auiPriority);
};

// src: PC_PDB_2019 0x1411a37f0
CombatBehaviorSearchAction::CombatBehaviorSearchAction(uint32_t auiPriority)
{
    CombatBehaviorContextSearch* pContext = DAT_146a8c8f0->GetCurrentObject().Get<CombatBehaviorContextSearch>();
    pContext->uiPriority = auiPriority;
    pContext->kTime = AITimeStamp::GetCurrent();
}
}   // namespace f4m_1411a37f0

// @f4 0x1411a3860
namespace f4m_1411a3860 {
void* FUN_1411a3860(void* value)
{
    return value;
}
}   // namespace f4m_1411a3860

// @f4 0x1411a3870
namespace f4m_1411a3870 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        if (_InterlockedDecrement(&m_uiRefCount) == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(const NiPointer& ptr) { return operator=(ptr.m_pObject); }

    NiPointer& operator=(T* pNew) {
        T* pOld = m_pObject;
        if (pOld != pNew) {
            if (pNew) {
                pNew->IncRefCount();
            }
            m_pObject = pNew;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// Array storage that lives in the owner while it fits (bit 31 of the capacity word set), else on the heap.
template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() { return (uiCapacity & 0x80000000) ? static_cast<void*>(cLocal) : pHeap; }

    uint32_t uiCapacity;    // +0x00
    union {
        void* pHeap;
        char cLocal[SIZE];
    };                      // +0x08
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->GetBuffer())[auiIndex]; }
};

class CombatBehaviorTreeNode;

// The behavior stack: object storage plus the (node, storage offset) entry of each running node.
class CombatBehaviorStack {
public:
    char* pBuffer;              // +0x00
    uint32_t uiUnknown08;
    uint32_t uiTop;             // +0x0c, end of the used storage
    BSTArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, BSTSmallArrayHeapAllocator<0x100> > Entries;    // +0x10
};

// A node's object on a behavior stack, by entry index.
template <class T>
class CombatBehaviorStackEntryPtr {
public:
    T* Get() const { return reinterpret_cast<T*>(pStack->pBuffer + pStack->Entries[uiIndex].second); }

    CombatBehaviorStack* pStack;    // +0x00
    uint32_t uiIndex;               // +0x08
};

class CombatController {
public:
    // CombatController::ClearStance
    void FUN_14089ed60();
};

class CombatBehaviorController {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    CombatController* pCombatController;    // +0x68
};

class CombatBehaviorContextBase;

class CombatBehaviorThread : public CombatBehaviorStack {
public:
    void* pUnknown120;
    CombatBehaviorStackEntryPtr<CombatBehaviorContextBase> CurrentContext;    // +0x128
    void* pUnknown138;
    void* pUnknown140;
    uint32_t uiResult;          // +0x148, 0 = not failed, 1 = failed (SetFailed)
    uint32_t uiUnknown14C;
    void* pUnknown150;
    CombatBehaviorController* pController;    // +0x158
    CombatBehaviorThread* pParent;            // +0x160
};

// The behavior thread running on this thread (TLS).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatPath : public NiRefObject {
};

// The AI clock the timers measure against (bss, runtime-updated).
extern float DAT_145ac7a08;

class AITimeStamp {
public:
    AITimeStamp(float afTime) : fTime(afTime) {}
    static AITimeStamp Now() { return AITimeStamp(DAT_145ac7a08); }
    float fTime;
};

class CombatBehaviorContextSearch {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    AITimeStamp SearchTimeStamp;      // +0x28
    unsigned int uiSearchPriority;    // +0x2c
};

template <class T>
class CombatBehaviorContextAction {
public:
    static T* GetContext()
    {
        CombatBehaviorThread* pThread = DAT_146a8c8f0;
        CombatBehaviorStackEntryPtr<CombatBehaviorContextBase> Context = pThread->CurrentContext;
        return reinterpret_cast<T*>(Context.Get());
    }
};

class CombatBehaviorSearchAction : public CombatBehaviorContextAction<CombatBehaviorContextSearch> {
public:
    CombatBehaviorSearchAction(unsigned int auiPriority)
    {
        CombatBehaviorContextSearch* pContext = GetContext();
        pContext->uiSearchPriority = auiPriority;
        pContext->SearchTimeStamp = AITimeStamp::Now();
    }
};

class CombatBehaviorSearchCenter : public CombatBehaviorSearchAction {
public:
    CombatBehaviorSearchCenter(unsigned int auiPriority);
    NiPointer<CombatPath> spPath;
};

// src: PC_PDB_2019 0x1411a3870
CombatBehaviorSearchCenter::CombatBehaviorSearchCenter(unsigned int auiPriority) :
    CombatBehaviorSearchAction(auiPriority)
{
    spPath.m_pObject = 0;
}
}   // namespace f4m_1411a3870

// @f4 0x1411a38e0
namespace f4m_1411a38e0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_1411a38e0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_1411a38e0

// @f4 0x1411a38f0
namespace f4m_1411a38f0 {
struct Object
{
	volatile unsigned __int64 u0;
	volatile unsigned int u8;
	volatile unsigned int uc;
	volatile unsigned int u10;
};


Object* FUN_1411a38f0(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->uc = 0xff7fffff;
	apThis->u10 = 0xff7fffff;
	return apThis;
}
}   // namespace f4m_1411a38f0

// @f4 0x1411a3910
namespace f4m_1411a3910 {
void FUN_1410c5060(void*);

void* FUN_1411a3910(void* apArg1)
{
    FUN_1410c5060(apArg1);
    *reinterpret_cast<uintptr_t*>(reinterpret_cast<uint8_t*>(apArg1) + 8) = 0;
    return apArg1;
}
}   // namespace f4m_1411a3910

// @f4 0x1411a3930
namespace f4m_1411a3930 {
struct ScrapStackEntry
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry* heap;
        ScrapStackEntry local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray entries; // 010
};

struct FrameValue
{
    FrameValue(float v) : value(v) {}
    float value;
};

struct ScrapFrame
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    FrameValue value;             // 28
    unsigned int id;              // 2C
};

struct ScrapContext
{
    unsigned long long unk000;
    unsigned long long unk008;
    unsigned long long unk010;
    unsigned long long unk018;
    unsigned long long unk020;
    unsigned long long unk028;
    unsigned long long unk030;
    unsigned long long unk038;
    unsigned long long unk040;
    unsigned long long unk048;
    unsigned long long unk050;
    unsigned long long unk058;
    unsigned long long unk060;
    unsigned long long unk068;
    unsigned long long unk070;
    unsigned long long unk078;
    unsigned long long unk080;
    unsigned long long unk088;
    unsigned long long unk090;
    unsigned long long unk098;
    unsigned long long unk0A0;
    unsigned long long unk0A8;
    unsigned long long unk0B0;
    unsigned long long unk0B8;
    unsigned long long unk0C0;
    unsigned long long unk0C8;
    unsigned long long unk0D0;
    unsigned long long unk0D8;
    unsigned long long unk0E0;
    unsigned long long unk0E8;
    unsigned long long unk0F0;
    unsigned long long unk0F8;
    unsigned long long unk100;
    unsigned long long unk108;
    unsigned long long unk110;
    unsigned long long unk118;
    unsigned long long unk120;
    ScrapStack* stack;            // 128
    unsigned int current;         // 130
};

__declspec(thread) extern ScrapContext* DAT_146a8c8f0;

extern float DAT_145ac7a08;

// A 3-float point with member-wise copy.
struct Point_1411a3930
{
    Point_1411a3930(const Point_1411a3930& other) : x(other.x), y(other.y), z(other.z) {}
    float x;
    float y;
    float z;
};

extern Point_1411a3930 DAT_145c08da0;

// src: PC_PDB_2019 0x1411a3930
template <class T>
struct NiPointer
{
    NiPointer() : object(0) {}
    T* object;
};

class CombatPath;
class CombatCoverSearch;
class CombatCoverSearchResult;
class CombatCoverLocation;
class CombatAimController;
class Unknown1411a3930Object;

// src: PC_PDB_2019 0x1411a3930
struct AITimer
{
    AITimer() : start(-3.402823466e+38f), end(-3.402823466e+38f) {}
    float start;
    float end;
};

// src: PC_PDB_2019 0x1411a3930
struct CombatSearchLocation
{
    CombatSearchLocation() : location(DAT_145c08da0), unk48(0), unk50(-3.402823466e+38f), unk58(0) {}
    Point_1411a3930 location;     // 30
    unsigned int unk3C;           // 3C
    NiPointer<Unknown1411a3930Object> unk40; // 40
    unsigned int unk48;           // 48
    unsigned int unk4C;           // 4C
    float unk50;                  // 50
    unsigned int unk54;           // 54
    unsigned int unk58;           // 58
    unsigned int unk5C;           // 5C
};

// src: PC_PDB_2019 0x1411a3930
struct BSPathingLocation
{
    BSPathingLocation();
    char unk00;
};

// src: PC_PDB_2019 0x1411a3930
struct CombatBehaviorSearchAction
{
    CombatBehaviorSearchAction(unsigned int auiPriority)
    {
        ScrapContext* context = DAT_146a8c8f0;
        unsigned int index = context->current;
        ScrapStack* stack = context->stack;
        ScrapFrame* frame = (ScrapFrame*)(stack->base + stack->entries[index].offset);
        frame->id = auiPriority;
        frame->value = FrameValue(DAT_145ac7a08);
    }
};

// src: PC_PDB_2019 0x1411a3930
class CombatBehaviorSearchLocation : public CombatBehaviorSearchAction
{
public:
    CombatBehaviorSearchLocation(unsigned int auiPriority);

    NiPointer<CombatPath> spPath;                           // 00
    NiPointer<CombatCoverSearch> spCoverSearch;             // 08
    NiPointer<CombatCoverSearchResult> spCoverSearchResult; // 10
    NiPointer<CombatCoverLocation> spCoverLocation;         // 18
    NiPointer<CombatAimController> spAimController;         // 20
    AITimer CheckTimer;                                     // 28
    CombatSearchLocation SearchLocation;                    // 30
    BSPathingLocation SearchPathingLocation;                // 60
};

CombatBehaviorSearchLocation::CombatBehaviorSearchLocation(unsigned int auiPriority) : CombatBehaviorSearchAction(auiPriority)
{
}
}   // namespace f4m_1411a3930

// @f4 0x1411a3a10
namespace f4m_1411a3a10 {
extern "C" {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
}

struct SubPart_1411a3a10 {
    uint64_t unk00;           
};

struct InitTarget_1411a3a10 {
    uint64_t unk00;           
    uint64_t unk08;           
    uint64_t unk10;           
    uint64_t unk18;           
    uint64_t unk20;           
    uint32_t unk28;           
    uint32_t unk2c;           
    float unk30;              
    float unk34;              
    float unk38;              
    uint64_t unk40;           
    uint32_t unk48;           
    uint32_t unk4c;           
    uint32_t unk50;           
    uint32_t unk54;           
    uint32_t unk58;           
    SubPart_1411a3a10 part;   
};

extern "C" void FUN_142488da0(SubPart_1411a3a10* part);

InitTarget_1411a3a10* FUN_1411a3a10(InitTarget_1411a3a10* target)
{
    target->unk28 = 0xff7fffff;
    target->unk2c = 0xff7fffff;
    memset(&target->unk00, 0, 0x28);
    target->unk30 = DAT_145c08da0;
    target->unk34 = DAT_145c08da4;
    __m128 third = _mm_load_ss(&DAT_145c08da8);
    target->unk40 = 0;
    _mm_store_ss(&target->unk38, third);
    target->unk48 = 0;
    target->unk50 = 0xff7fffff;
    target->unk58 = 0;
    FUN_142488da0(&target->part);
    return target;
}
}   // namespace f4m_1411a3a10

// @f4 0x1411a3ac0
namespace f4m_1411a3ac0 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        if (_InterlockedDecrement(&m_uiRefCount) == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(const NiPointer& ptr) { return operator=(ptr.m_pObject); }

    NiPointer& operator=(T* pNew) {
        T* pOld = m_pObject;
        if (pOld != pNew) {
            if (pNew) {
                pNew->IncRefCount();
            }
            m_pObject = pNew;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// Array storage that lives in the owner while it fits (bit 31 of the capacity word set), else on the heap.
template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() { return (uiCapacity & 0x80000000) ? static_cast<void*>(cLocal) : pHeap; }

    uint32_t uiCapacity;    // +0x00
    union {
        void* pHeap;
        char cLocal[SIZE];
    };                      // +0x08
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->GetBuffer())[auiIndex]; }
};

class CombatBehaviorTreeNode;

// The behavior stack: object storage plus the (node, storage offset) entry of each running node.
class CombatBehaviorStack {
public:
    char* pBuffer;              // +0x00
    uint32_t uiUnknown08;
    uint32_t uiTop;             // +0x0c, end of the used storage
    BSTArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, BSTSmallArrayHeapAllocator<0x100> > Entries;    // +0x10
};

// A node's object on a behavior stack, by entry index.
template <class T>
class CombatBehaviorStackEntryPtr {
public:
    T* Get() const { return reinterpret_cast<T*>(pStack->pBuffer + pStack->Entries[uiIndex].second); }

    CombatBehaviorStack* pStack;    // +0x00
    uint32_t uiIndex;               // +0x08
};

class CombatController {
public:
    // CombatController::ClearStance
    void FUN_14089ed60();
};

class CombatBehaviorController {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    CombatController* pCombatController;    // +0x68
};

class CombatBehaviorContextBase;

class CombatBehaviorThread : public CombatBehaviorStack {
public:
    void* pUnknown120;
    CombatBehaviorStackEntryPtr<CombatBehaviorContextBase> CurrentContext;    // +0x128
    void* pUnknown138;
    void* pUnknown140;
    uint32_t uiResult;          // +0x148, 0 = not failed, 1 = failed (SetFailed)
    uint32_t uiUnknown14C;
    void* pUnknown150;
    CombatBehaviorController* pController;    // +0x158
    CombatBehaviorThread* pParent;            // +0x160
};

// The behavior thread running on this thread (TLS).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatPath : public NiRefObject {
};

// The AI clock the timers measure against (bss, runtime-updated).
extern float DAT_145ac7a08;

class AITimeStamp {
public:
    AITimeStamp(float afTime) : fTime(afTime) {}
    static AITimeStamp Now() { return AITimeStamp(DAT_145ac7a08); }
    float fTime;
};

class CombatBehaviorContextSearch {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    AITimeStamp SearchTimeStamp;      // +0x28
    unsigned int uiSearchPriority;    // +0x2c
};

template <class T>
class CombatBehaviorContextAction {
public:
    static T* GetContext()
    {
        CombatBehaviorThread* pThread = DAT_146a8c8f0;
        CombatBehaviorStackEntryPtr<CombatBehaviorContextBase> Context = pThread->CurrentContext;
        return reinterpret_cast<T*>(Context.Get());
    }
};

class CombatBehaviorSearchAction : public CombatBehaviorContextAction<CombatBehaviorContextSearch> {
public:
    CombatBehaviorSearchAction(unsigned int auiPriority)
    {
        CombatBehaviorContextSearch* pContext = GetContext();
        pContext->uiSearchPriority = auiPriority;
        pContext->SearchTimeStamp = AITimeStamp::Now();
    }
};

class CombatBehaviorSearchWander : public CombatBehaviorSearchAction {
public:
    CombatBehaviorSearchWander(unsigned int auiPriority);
    NiPointer<CombatPath> spPath;
};

// src: PC_PDB_2019 0x1411a3ac0
CombatBehaviorSearchWander::CombatBehaviorSearchWander(unsigned int auiPriority) :
    CombatBehaviorSearchAction(auiPriority)
{
    spPath.m_pObject = 0;
}
}   // namespace f4m_1411a3ac0

// @f4 0x1411a3b30
namespace f4m_1411a3b30 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_1411a3b30(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_1411a3b30

// @f4 0x1411a3b40
namespace f4m_1411a3b40 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeSearch {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeSearch (src: RTTI)
extern const void* const DAT_142d74e18[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);

// src: RTTI + STRING "Search": constructor of CombatBehaviorTreeSearch
CombatBehaviorTreeSearch* ConstructCombatBehaviorTreeSearch(CombatBehaviorTreeSearch* tree)
{
    FUN_1410c9500(tree, "Search");
    tree->vtable = DAT_142d74e18;
    return tree;
}
}   // namespace f4m_1411a3b40

// @f4 0x1411a3c10
namespace f4m_1411a3c10 {
uint64_t FUN_141018010(uint64_t, uint64_t);
struct InterlockedWord4At70 {
    uint8_t precedingFields[112];
    volatile long value;
};
struct InterlockedWord4At80 {
    uint8_t precedingFields[128];
    volatile long value;
};

uint64_t FUN_1411a3c10(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value101;
    const uint32_t value221 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value221;
    const uint64_t value281 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value281;
    const uint64_t value361 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    if (!(value361 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At80*>(value361)->value);
    }
    FUN_141018010((arg1 + 0x18), (arg2 + 0x18));
    const uint32_t value651 = *reinterpret_cast<const uint32_t*>(arg2 + 0x30);
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = value651;
    const uint32_t value711 = *reinterpret_cast<const uint32_t*>(arg2 + 0x34);
    *reinterpret_cast<uint32_t*>(arg1 + 0x34) = value711;
    const uint32_t value771 = *reinterpret_cast<const uint32_t*>(arg2 + 0x38);
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = value771;
    const uint32_t value831 = *reinterpret_cast<const uint32_t*>(arg2 + 0x3c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x3c) = value831;
    const uint32_t value891 = *reinterpret_cast<const uint32_t*>(arg2 + 0x40);
    *reinterpret_cast<uint32_t*>(arg1 + 0x40) = value891;
    const uint32_t value951 = *reinterpret_cast<const uint32_t*>(arg2 + 0x44);
    *reinterpret_cast<uint32_t*>(arg1 + 0x44) = value951;
    const uint64_t value1011 = *reinterpret_cast<const uint64_t*>(arg2 + 0x48);
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = value1011;
    const uint64_t value1091 = *reinterpret_cast<const uint64_t*>(arg2 + 0x48);
    if (!(value1091 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At70*>(value1091)->value);
    }
    return arg1;
}
}   // namespace f4m_1411a3c10

// @f4 0x1411a3d40
namespace f4m_1411a3d40 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Where a combat actor searching for a target goes.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatPathingGoalPolicySearch {
public:
    CombatPathingGoalPolicySearch();

    void* target;
    uint32_t flags;
    void* area;
    BSTArray locations;
    uint8_t unknown30[0x18];
    void* best;
};

// src: modding community (Buffout 4 PDB)
CombatPathingGoalPolicySearch::CombatPathingGoalPolicySearch() : target(0), flags(0), area(0), best(0)
{
}
}   // namespace f4m_1411a3d40

// @f4 0x1411a3e30
namespace f4m_1411a3e30 {
uint64_t FUN_140779cf0(uint64_t, uint64_t, uint8_t);

extern unsigned char DAT_142d753c8[];

uint64_t FUN_1411a3e30(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    outputValue1 = value1;
    FUN_140779cf0(arg1, reinterpret_cast<uintptr_t>(&outputValue1), 1);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d753c8);
    return arg1;
}
}   // namespace f4m_1411a3e30

// @f4 0x1411a3e60
namespace f4m_1411a3e60 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d753c8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411a3e60();
};
// Base class constructor.
void FUN_140779cb0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411a3e60()
{
    FUN_140779cb0(this);
    vftable = DAT_142d753c8;
    return this;
}
}   // namespace f4m_1411a3e60
