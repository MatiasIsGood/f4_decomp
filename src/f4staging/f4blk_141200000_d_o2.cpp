// src/f4staging/f4blk_141200000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <float.h>
#include "BSScrapArray.h"

// @f4 0x14120d110
namespace f4m_14120d110 {
void FUN_1411d8e50(char*, void*, void*);
void FUN_141208910(char*, void*);
extern char DAT_142d7ebd8[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_14120d110(char* p0, void* p1, void* p2, void* p3)
{
    FUN_1411d8e50(p0, p1, p3);
    *reinterpret_cast<char**>((p0 + 0x40)) = 0;
    FUN_141208910((p0 + 0x48), p2);
    *reinterpret_cast<char**>(p0) = DAT_142d7ebd8;
    return p0;
}
}   // namespace f4m_14120d110

// @f4 0x14120d160
namespace f4m_14120d160 {
// src: RTTI (CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>). Constructor with
// the CombatPath base inline (NiRefObject counted, unset ranges = -FLT_MAX), an empty goal pointer and an empty
// location array, then the final vtable.

extern volatile long DAT_145c08e70;   // NiRefObject live object count

// src: RTTI (NiRefObject)
class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    uint32_t m_uiRefCount;   // 08
};

struct FloatRange14120d160
{
    FloatRange14120d160() : min(-3.402823466e+38f), max(-3.402823466e+38f) {}
    float min;
    float max;
};

// src: RTTI (CombatPath)
class CombatPath : public NiRefObject
{
public:
    CombatPath() {}
    virtual ~CombatPath();

    struct U32 { U32() : v(0) {} uint32_t v; };
    struct Ptr { Ptr() : p(0) {} void* p; };

    U32 unk10;                    // 10
    char unk14[0x20 - 0x14];
    FloatRange14120d160 first;    // 20
    FloatRange14120d160 second;   // 28
    Ptr unk30;                    // 30
    U32 unk38;                    // 38
};

// src: RTTI (CombatPathRequestMultiGoal)
class CombatPathRequestMultiGoal
{
public:
    CombatPathRequestMultiGoal() : goals(0) {}

    void* goals;   // +00
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();   // BSTArrayHeapAllocator()
void FUN_141b10d00(BSTArrayBase* base) throw();                 // BSTArrayBase()

template <class T>
struct HeapArray14120d160
{
    HeapArray14120d160()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

struct NiPoint3;

// src: RTTI (CombatPathDestinationLocations)
class CombatPathDestinationLocations
{
public:
    HeapArray14120d160<NiPoint3> locations;   // +00
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT() {}
    virtual ~CombatPathT();
};

template CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::CombatPathT();
}   // namespace f4m_14120d160

// @f4 0x14120d1f0
namespace f4m_14120d1f0 {
void FUN_1411d8e50(char*, void*, void*);
void FUN_14120de50(char*, void*);
extern char DAT_142d7efd8[];
extern char DAT_142d7f0d0[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_14120d1f0(char* p0, void* p1, void* p2, void* p3)
{
    FUN_1411d8e50(p0, p1, p3);
    *reinterpret_cast<char**>((p0 + 0x90)) = 0;
    FUN_14120de50((p0 + 0x40), p2);
    *reinterpret_cast<char**>(p0) = DAT_142d7efd8;
    *reinterpret_cast<char**>((p0 + 0x40)) = DAT_142d7f0d0;
    return p0;
}
}   // namespace f4m_14120d1f0

// @f4 0x14120d250
namespace f4m_14120d250 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    uint8_t pad14[0xc];
    unsigned int m20; // +0x20
    unsigned int m24; // +0x24
    unsigned int m28; // +0x28
    unsigned int m2c; // +0x2c
    void* m30; // +0x30
    int m38; // +0x38
    uint8_t pad3c[0x4];
    void* m40; // +0x40
    uint8_t pad48[0x48];
    void* m90; // +0x90
};


extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142d08e58[];
extern unsigned char DAT_142d7efd8[];
extern unsigned char DAT_142d7f0d0[];
void FUN_14120df40(void*);

void* FUN_14120d250(Object* apArg1)
{
    apArg1->m0 = DAT_142c4cc38;
    apArg1->m8 = 0;
    _InterlockedIncrement((long*)&DAT_145c08e70);
    (&apArg1->m0)[0] = DAT_142d08e58;
    apArg1->m10 = 0;
    apArg1->m20 = 0xff7fffff;
    apArg1->m24 = 0xff7fffff;
    (&apArg1->m30)[0] = 0;
    apArg1->m28 = 0xff7fffff;
    (&apArg1->m2c)[0] = 0xff7fffff;
    apArg1->m38 = 0;
    apArg1->m90 = 0;
    FUN_14120df40(&apArg1->m40);
    apArg1->m0 = DAT_142d7efd8;
    apArg1->m40 = DAT_142d7f0d0;
    return apArg1;
}
}   // namespace f4m_14120d250

// @f4 0x14120d2e0
namespace f4m_14120d2e0 {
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
template CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestOrbit*, const CombatPathDestinationLocation*, void*);
}   // namespace f4m_14120d2e0

// @f4 0x14120d410
namespace f4m_14120d410 {
void FUN_1411d8e50(char*, void*, void*);
extern char DAT_142d80058[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_14120d410(char* p0, void* p1, char* p2, void* p3)
{
    FUN_1411d8e50(p0, p1, p3);
    uint32_t v2 = *reinterpret_cast<uint32_t*>(p2);
    *reinterpret_cast<char**>((p0 + 0x40)) = 0;
    *reinterpret_cast<uint32_t*>((p0 + 0x48)) = v2;
    uint32_t v3 = *reinterpret_cast<uint32_t*>((p2 + 0x4));
    *reinterpret_cast<uint32_t*>((p0 + 0x4C)) = v3;
    uint32_t v4 = *reinterpret_cast<uint32_t*>((p2 + 0x8));
    *reinterpret_cast<uint32_t*>((p0 + 0x50)) = v4;
    char* v5 = *reinterpret_cast<char**>((p2 + 0x10));
    *reinterpret_cast<char**>((p0 + 0x58)) = v5;
    uint32_t v6 = *reinterpret_cast<uint32_t*>((p2 + 0x18));
    *reinterpret_cast<uint32_t*>((p0 + 0x60)) = v6;
    *reinterpret_cast<char**>(p0) = DAT_142d80058;
    return p0;
}
}   // namespace f4m_14120d410

// @f4 0x14120d500
namespace f4m_14120d500 {
void FUN_1411d8e50(void* path, void* a, void* b) throw();
void FUN_1408ab4a0(void* path, void* a, void* b) throw();
void FUN_140860220(void* path, void* a, void* b) throw();
void FUN_140860350(void* path, void* a, void* b) throw();
void FUN_1411dcb80(void* request) throw();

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

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>::CombatPathT(void*, const CombatPathDestinationActor*, void*);
}   // namespace f4m_14120d500

// @f4 0x14120d5a0
namespace f4m_14120d5a0 {
extern long DAT_145c08e70;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_142d79a04;

// State word that is read and written atomically while the path is in use.
struct AtomicFlags
{
    volatile uint32_t value;
};

class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }

    virtual void Unk_00();

    long refCount;
};

class CombatObjectBase : public NiRefObject
{
public:
    virtual void Unk_01();
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase
{
public:
    virtual void Unk_02();
};

class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    virtual void Unk_03();
};

class CombatPath : public CombatObject
{
public:
    CombatPath()
    {
        unk10.value = 0;
        bounds[0] = -FLT_MAX;
        bounds[1] = -FLT_MAX;
        bounds[2] = -FLT_MAX;
        bounds[3] = -FLT_MAX;
        unk30 = 0;
        unk38 = 0;
    }

    virtual void Unk_04();

    AtomicFlags unk10;
    uint32_t unk14;
    uint64_t unk18;
    float bounds[4];
    void* unk30;
    uint32_t unk38;
};

class CombatPathRequestStandard
{
public:
    CombatPathRequestStandard() : request(0) {}

    void* request;
};

class CombatPathDestination
{
public:
    CombatPathDestination() : x(DAT_145c08da0), y(DAT_145c08da4), z(DAT_145c08da8), unk58(0), unk60(DAT_142d79a04) {}

    float x;
    float y;
    float z;
    uint32_t unk54;
    void* unk58;
    float unk60;
};

class CombatPathDestinationLocation : public CombatPathDestination
{
public:
};

class CombatPathDestinationRef : public CombatPathDestinationLocation
{
public:
    CombatPathDestinationRef() : unk68(0), unk6C(-FLT_MAX), unk70(-FLT_MAX) {}

    virtual void Unk_00();

    uint32_t unk68;
    float unk6C;
    float unk70;
};

class CombatPathDestinationActor : public CombatPathDestinationRef
{
public:
    CombatPathDestinationActor() : unk78(0) {}

    virtual void Unk_01();

    uint32_t unk78;
};

// A combat path assembled from a path type, a pathing request and a destination type.
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT();

    virtual void Unk_05();
};

// src: RTTI
template <>
CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>::CombatPathT()
{
}
}   // namespace f4m_14120d5a0

// @f4 0x14120d660
namespace f4m_14120d660 {
void FUN_1411d8e50(char*, void*, void*);
extern char DAT_142d7df58[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_14120d660(char* p0, void* p1, char* p2, void* p3)
{
    FUN_1411d8e50(p0, p1, p3);
    uint32_t v2 = *reinterpret_cast<uint32_t*>(p2);
    *reinterpret_cast<char**>((p0 + 0x40)) = 0;
    *reinterpret_cast<uint32_t*>((p0 + 0x48)) = v2;
    uint32_t v3 = *reinterpret_cast<uint32_t*>((p2 + 0x4));
    *reinterpret_cast<uint32_t*>((p0 + 0x4C)) = v3;
    uint32_t v4 = *reinterpret_cast<uint32_t*>((p2 + 0x8));
    *reinterpret_cast<uint32_t*>((p0 + 0x50)) = v4;
    char* v5 = *reinterpret_cast<char**>((p2 + 0x10));
    *reinterpret_cast<char**>((p0 + 0x58)) = v5;
    uint32_t v6 = *reinterpret_cast<uint32_t*>((p2 + 0x18));
    *reinterpret_cast<uint32_t*>((p0 + 0x60)) = v6;
    *reinterpret_cast<char**>(p0) = DAT_142d7df58;
    return p0;
}
}   // namespace f4m_14120d660

// @f4 0x14120d750
namespace f4m_14120d750 {
// Base subobject constructor called before the destination fields are filled.
extern void FUN_1411d8e50(void* self, uint32_t arg2, uint64_t arg4);

// vtables referenced by this copy constructor
extern char DAT_142d08f80;   // CombatPathDestinationRef::`vftable'
extern char DAT_142d7e358;   // CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>::`vftable'
extern char DAT_142d7e450;   // secondary vtable for the destination's base at +0x40

#pragma pack(push, 1)

// The part of a source object copied into the destination's subobject at +0x40.
struct SrcPart {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t unk0c;
    uint64_t d;
    uint32_t e;
    uint32_t unk1c;
};

struct Source {
    void* vptr;
    SrcPart part;
    uint32_t f;
    uint64_t g;
};

struct Dest {
    void* vptr0;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* vptr40;
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t unk54;
    uint64_t d;
    uint32_t e;
    uint32_t unk64;
    uint32_t f;
    uint64_t g;
    uint32_t unk74;
    void* h;
};

#pragma pack(pop)

void* FUN_14120d750(void* self, uint32_t arg2, Source* other, uint64_t arg4)
{
    FUN_1411d8e50(self, arg2, arg4);

    Dest* d = (Dest*)self;
    d->h = 0;

    SrcPart const* part = other ? &other->part : 0;
    d->a = part->a;
    d->b = part->b;
    d->c = part->c;
    d->d = part->d;
    d->e = part->e;

    d->vptr40 = &DAT_142d08f80;
    d->f = other->f;
    d->g = other->g;

    d->vptr0 = &DAT_142d7e358;
    d->vptr40 = &DAT_142d7e450;
    return self;
}
}   // namespace f4m_14120d750

// @f4 0x14120d7e0
namespace f4m_14120d7e0 {
extern long DAT_145c08e70;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_142d79a04;
extern uint8_t DAT_142c4cc38[];
extern uint8_t DAT_142d08e58[];
extern uint8_t DAT_142d7e358[];
extern uint8_t DAT_142d7e450[];

struct CombatPathState_14120d7e0
{
    void* unk00;                  
    uint32_t unk08;               
    uint32_t unk0c;               
    uint32_t unk10;               
    uint32_t unk14;               
    uint32_t unk18;               
    uint32_t unk1c;               
    float unk20;                  
    float unk24;                  
    float unk28;                  
    float unk2c;                  
    uint64_t unk30;               
    uint32_t unk38;               
    uint32_t unk3c;               
    void* unk40;                  
    float unk48;                  
    float unk4c;                  
    float unk50;                  
    uint32_t unk54;               
    uint64_t unk58;               
    float unk60;                  
    uint32_t unk64;               
    uint32_t unk68;               
    float unk6c;                  
    float unk70;                  
    uint32_t unk74;               
    uint64_t unk78;               
};

CombatPathState_14120d7e0* FUN_14120d7e0(CombatPathState_14120d7e0* object)
{
    object->unk00 = DAT_142c4cc38;
    object->unk08 = 0;
    _InterlockedIncrement(&DAT_145c08e70);

    (&object->unk00)[0] = DAT_142d08e58;
    object->unk10 = 0;
    object->unk20 = -3.4028234663852886e38f;
    object->unk24 = -3.4028234663852886e38f;
    object->unk28 = -3.4028234663852886e38f;
    object->unk2c = -3.4028234663852886e38f;
    object->unk30 = 0;
    object->unk38 = 0;
    object->unk78 = 0;
    object->unk48 = DAT_145c08da0;
    object->unk4c = DAT_145c08da4;
    object->unk50 = DAT_145c08da8;
    object->unk58 = 0;
    object->unk60 = DAT_142d79a04;
    (&object->unk68)[0] = 0;
    object->unk6c = -3.4028234663852886e38f;
    (&object->unk70)[0] = -3.4028234663852886e38f;

    object->unk00 = DAT_142d7e358;
    object->unk40 = DAT_142d7e450;

    return object;
}
}   // namespace f4m_14120d7e0

// @f4 0x14120d890
namespace f4m_14120d890 {
void FUN_1411d8e50(char*, void*, void*);
extern char DAT_142d7fc58[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_14120d890(char* p0, void* p1, char* p2, void* p3)
{
    FUN_1411d8e50(p0, p1, p3);
    uint32_t v2 = *reinterpret_cast<uint32_t*>(p2);
    *reinterpret_cast<char**>((p0 + 0x40)) = 0;
    *reinterpret_cast<uint32_t*>((p0 + 0x48)) = v2;
    uint32_t v3 = *reinterpret_cast<uint32_t*>((p2 + 0x4));
    *reinterpret_cast<uint32_t*>((p0 + 0x4C)) = v3;
    uint32_t v4 = *reinterpret_cast<uint32_t*>((p2 + 0x8));
    *reinterpret_cast<uint32_t*>((p0 + 0x50)) = v4;
    char* v5 = *reinterpret_cast<char**>((p2 + 0x10));
    *reinterpret_cast<char**>((p0 + 0x58)) = v5;
    uint32_t v6 = *reinterpret_cast<uint32_t*>((p2 + 0x18));
    *reinterpret_cast<uint32_t*>((p0 + 0x60)) = v6;
    *reinterpret_cast<char**>(p0) = DAT_142d7fc58;
    return p0;
}
}   // namespace f4m_14120d890

// @f4 0x14120d980
namespace f4m_14120d980 {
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
template CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::CombatPathT(void*, const CombatPathRequestWeightedMultiGoal*, const CombatPathDestinationLocations*, void*);
}   // namespace f4m_14120d980

// @f4 0x14120da80
namespace f4m_14120da80 {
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
template CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::CombatPathT(void*, const CombatPathRequestWeightedMultiGoal*, const CombatPathDestinationRefs*, void*);
}   // namespace f4m_14120da80

// @f4 0x14120db00
namespace f4m_14120db00 {
extern "C" long DAT_145c08e70;

class NiRefObject
{
public:
    NiRefObject() : refCount(0)
    {
        _InterlockedIncrement(&DAT_145c08e70);
    }

    virtual ~NiRefObject();

private:
    unsigned int refCount;
};

class CombatPath : public NiRefObject
{
public:
    CombatPath() {}
    virtual ~CombatPath();

private:
    struct Limits
    {
        Limits() : first(-FLT_MAX), second(-FLT_MAX) {}

        float first;
        float second;
    };

    struct PathState
    {
        PathState() : flags(0), status(0) {}

        unsigned int flags;
        char padding[0xC];
        Limits costLimits;
        Limits distanceLimits;
        struct PathData
        {
            PathData() : pointer(0) {}
            void* pointer;
        } data;
        unsigned int status;
    };

    PathState state;
};

class CombatPathRequestWeightedMultiGoal
{
public:
    __declspec(nothrow) CombatPathRequestWeightedMultiGoal();
    ~CombatPathRequestWeightedMultiGoal();

private:
    uint64_t requestState[4];
};

class CombatPathDestinationRefs
{
public:
    __declspec(nothrow) CombatPathDestinationRefs();
    virtual ~CombatPathDestinationRefs();

private:
    uint64_t destinationState[9];
};

template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120db00
template <>
CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::CombatPathT()
{
}
}   // namespace f4m_14120db00

// @f4 0x14120db90
namespace f4m_14120db90 {
struct FUN_14120db90_Goal {
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

struct FUN_14120db90_Request {
    void** vtable;
    uint8_t base[0x160];
    uint8_t member[0x68];
    FUN_14120db90_Goal goal;
};

void FUN_1411ed6e0(FUN_14120db90_Request* request);
void FUN_14120e110(void* member, void* argument);

extern void* DAT_142d820d8[];

// Constructor: runs the base constructor, installs the vtable, initialises the member and copies the goal.
FUN_14120db90_Request* FUN_14120db90(FUN_14120db90_Request* request, void* argument, const FUN_14120db90_Goal* goal)
{
    FUN_1411ed6e0(request);
    request->vtable = DAT_142d820d8;
    FUN_14120e110(request->member, argument);
    request->goal = *goal;
    return request;
}
}   // namespace f4m_14120db90

// @f4 0x14120dc00
namespace f4m_14120dc00 {
class CombatPathingRequest_FUN_1411ed6e0
{
public:
    CombatPathingRequest_FUN_1411ed6e0() throw();
    virtual ~CombatPathingRequest_FUN_1411ed6e0();

    char pad008[0x168 - 0x8];
};

class CombatPathingGoalPolicyFollow
{
public:
    CombatPathingGoalPolicyFollow() : target(0) {}
    void* target;           // 0x168
    char pad[0x190 - 0x170];
};

class Allocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    Allocator_FUN_141b10fd0() throw();
};

class Count_FUN_141b10d00 : public BSTArrayBase
{
public:
    Count_FUN_141b10d00() throw();
};

class PolicyArray_14120dc00
{
    Allocator_FUN_141b10fd0 allocator;
    Count_FUN_141b10d00 count;
public:
    PolicyArray_14120dc00() throw() : cursor(-1) {}
    int64_t cursor;
};

class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard()
        : a(0), b(0), d(0), e(0), f(0), g(0), flags(0x10000), flag(0)
    {
    }
    void* a;                // 0x190
    void* b;                // 0x198
    PolicyArray_14120dc00 array;     // 0x1a0
    void* d;                // 0x1c0
    uint32_t e;             // 0x1c8
    char pad1cc[4];
    void* f;                // 0x1d0
    void* g;                // 0x1d8
    uint32_t flags;         // 0x1e0
    uint8_t flag;           // 0x1e4
};

template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric : public CombatPathingRequest_FUN_1411ed6e0
{
public:
    CombatPathingRequestGeneric();
    virtual ~CombatPathingRequestGeneric();

    GoalPolicy goalPolicy;
    SearchPolicy searchPolicy;
};

template <>
CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric()
{
}
}   // namespace f4m_14120dc00

// @f4 0x14120dca0
namespace f4m_14120dca0 {
extern "C" void FUN_142488de0(void* self);

extern "C" void* FUN_14120dca0(void* self, void* unused, uint32_t flags, float value)
{
    FUN_142488de0(self);
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<float*>(p + 0x30) = value;
    p[0x2B] = static_cast<uint8_t>((p[0x2B] & 0xFC) | (flags & 0xFF));
    return self;
}
}   // namespace f4m_14120dca0

// @f4 0x14120dd20
namespace f4m_14120dd20 {
extern "C" void* DAT_142d08f80;
extern "C" void* DAT_142d08f98;
extern "C" void* DAT_142d79ad0;

struct CombatPathDestinationFollowActor_14120dd20 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
};

extern "C" CombatPathDestinationFollowActor_14120dd20* FUN_14120dd20(CombatPathDestinationFollowActor_14120dd20* self, void* src)
{
    uint8_t* r8 = (src != nullptr) ? (static_cast<uint8_t*>(src) + 8) : nullptr;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 8) = *reinterpret_cast<uint32_t*>(r8);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0xc) = *reinterpret_cast<uint32_t*>(r8 + 4);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = *reinterpret_cast<uint32_t*>(r8 + 8);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x18) = *reinterpret_cast<uint64_t*>(r8 + 0x10);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x20) = *reinterpret_cast<uint32_t*>(r8 + 0x18);
    self->vtable = &DAT_142d08f80;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x28) = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(src) + 0x28);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x2c) = *reinterpret_cast<uint64_t*>(static_cast<uint8_t*>(src) + 0x2c);
    self->vtable = &DAT_142d08f98;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x38) = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(src) + 0x38);
    self->vtable = &DAT_142d79ad0;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x40) = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(src) + 0x40);
    return self;
}
}   // namespace f4m_14120dd20

// @f4 0x14120dd90
namespace f4m_14120dd90 {
// addr: 0x14120dd90
// src: reasoned name (vtable ??_7CombatPathDestinationFollowActor@@6B@, symbol map)

extern void* DAT_142d79ad0;
extern float DAT_142d79a04;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct CombatPathPoint_14120dd90
{
    CombatPathPoint_14120dd90()
    {
        unk00 = DAT_145c08da0;
        unk04 = DAT_145c08da4;
        unk08 = DAT_145c08da8;
        unk10 = 0;
        unk18 = DAT_142d79a04;
    }

    float unk00;
    float unk04;
    float unk08;
    void* unk10;
    float unk18;
};

struct CombatPathDestinationData_14120dd90
{
    CombatPathDestinationData_14120dd90()
    {
        unk28 = 0;
        unk2C = -3.402823466e+38f;
        unk30 = -3.402823466e+38f;
    }

    CombatPathPoint_14120dd90 unk08;
    uint32_t unk28;
    float unk2C;
    float unk30;
};

struct CombatPathDestinationVtbl_14120dd90
{
    void* vtable;
};

class CombatPathDestinationFollowActor_14120dd90 : public CombatPathDestinationVtbl_14120dd90, public CombatPathDestinationData_14120dd90
{
public:
    CombatPathDestinationFollowActor_14120dd90();

    uint32_t unk38;
    uint32_t pad3C;
    uint32_t unk40;
};

CombatPathDestinationFollowActor_14120dd90::CombatPathDestinationFollowActor_14120dd90()
{
    vtable = &DAT_142d79ad0;
    unk38 = 0;
    unk40 = 0;
}
}   // namespace f4m_14120dd90

// @f4 0x14120ddf0
namespace f4m_14120ddf0 {
void FUN_141208910(void* apThis);

void* FUN_14120ddf0(void* apThis)
{
	FUN_141208910(apThis);
	return apThis;
}
}   // namespace f4m_14120ddf0

// @f4 0x14120de10
namespace f4m_14120de10 {
void FUN_1411fcd60(void* apThis);

void* FUN_14120de10(void* apThis)
{
	FUN_1411fcd60(apThis);
	return apThis;
}
}   // namespace f4m_14120de10

// @f4 0x14120de30
namespace f4m_14120de30 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14120de30: construct the array allocator and base, then return it.
void* FUN_14120de30(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14120de30

// @f4 0x14120dec0
namespace f4m_14120dec0 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_142d79a04;

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    BSTArray() throw() {}
    template <class U, class A>
    BSTArray(const BSTArray<U, A>& aCopy) throw();
    BSTArrayBase base;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

template <class A, class B> class BSPointerHandle {};
template <int A, int B> class BSUntypedPointerHandle {};
class TESObjectREFR;

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

typedef BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, float> RefTuple;

class TESWorldSpace;

class CombatPathDestinationLocation
{
public:
    CombatPathDestinationLocation() throw() : x(DAT_145c08da0), y(DAT_145c08da4), z(DAT_145c08da8), pWorldSpace(0), fRadius(DAT_142d79a04) {}
    float x, y, z;
    TESWorldSpace* pWorldSpace;
    float fRadius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation
{
public:
    CombatPathDestinationRef() throw() : hRef(0), t0(-3.402823466e+38f), t1(-3.402823466e+38f) {}
    virtual ~CombatPathDestinationRef();
    uint32_t hRef;
    float t0, t1;
};

class CombatPathDestinationRefs : public CombatPathDestinationRef
{
public:
    CombatPathDestinationRefs(const BSScrapArray<RefTuple>& arReferenceArray) throw();
    BSTArray<RefTuple, BSTArrayHeapAllocator> ReferenceArray;
};

// src: PC_PDB_2019 0x14120dec0
CombatPathDestinationRefs::CombatPathDestinationRefs(const BSScrapArray<RefTuple>& arReferenceArray) throw()
    : ReferenceArray(arReferenceArray)
{
}
}   // namespace f4m_14120dec0

// @f4 0x14120df40
namespace f4m_14120df40 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_142d79a04;
extern const void* const DAT_142d7ac68[];

void FUN_141b10fd0(void* allocator);
void FUN_141b10d00(BSTArrayBase* base);

struct ArrayStorage_14120df40 : BSTArrayHeapAllocator
{
    BSTArrayBase base;

    ArrayStorage_14120df40()
    {
        FUN_141b10fd0(this);
        FUN_141b10d00(&base);
    }
};

struct DestinationRefs_14120df40
{
    const void* vftable;
    float startX;
    float startY;
    float startZ;
    uint64_t unk18;
    float heading;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t maxDistance;
    uint32_t minDistance;
    uint32_t unk34;
    ArrayStorage_14120df40 storage;
};

DestinationRefs_14120df40* FUN_14120df40(DestinationRefs_14120df40* object)
{
    object->startX = DAT_145c08da0;
    ArrayStorage_14120df40* storage = &object->storage;
    object->startY = DAT_145c08da4;
    object->startZ = DAT_145c08da8;
    object->unk18 = 0;
    object->heading = DAT_142d79a04;
    (&object->unk28)[0] = 0;
    object->maxDistance = 0xff7fffff;
    object->vftable = DAT_142d7ac68;
    object->minDistance = 0xff7fffff;
    storage->ArrayStorage_14120df40::ArrayStorage_14120df40();
    return object;
}
}   // namespace f4m_14120df40

// @f4 0x14120dff0
namespace f4m_14120dff0 {
extern "C" void FUN_1407943e0(void* dest, void* src);

extern "C" void* FUN_14120dff0(void* dest, void* src)
{
    uint64_t* d = reinterpret_cast<uint64_t*>(dest);
    uint64_t* s = reinterpret_cast<uint64_t*>(src);
    d[0] = s[0];
    uint64_t ref = s[0];
    if (ref != 0) {
        _InterlockedIncrement(reinterpret_cast<long*>(ref + 8));
    }
    FUN_1407943e0(reinterpret_cast<uint8_t*>(dest) + 8, reinterpret_cast<uint8_t*>(src) + 8);
    return dest;
}
}   // namespace f4m_14120dff0
