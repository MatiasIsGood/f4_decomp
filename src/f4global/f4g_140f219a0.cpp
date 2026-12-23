#define NIPOINT3COPY_SPECIAL_MEMBERS
// src: PC_PDB_2019 0x140f219a0
#include "f4_common.h"
#include "Actor.h"
#include "AIProcess.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <intrin.h>

extern NiPoint3 DAT_143797f00;
class BSNavmeshInfo;
class BSPathingCell;
class BSPathingLocation
{
public:
    BSPathingLocation& operator=(const BSPathingLocation& arOther);
    ~BSPathingLocation();
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* pCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const Actor* apActor);
};

class BSPathingAvoidNode;
class BSTArrayHeapAllocator;
template<class T, class Allocator>
class BSTArrayRefCounted
{
public:
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount();
    void DecRef() { DecRefCount(); }
    char pad00[0x18];
    long uiRefCount;
};
class BSPathingAvoidNodeArray : public BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator>
{
};
class BSPathingRequest;

template<class T0> struct BSTSmartPointerIntrusiveRefCount;

class BSIntrusiveRefCount
{
public:
    BSIntrusiveRefCount() : uiRefCount(0) {}
    long uiRefCount;
};

template<class T0, template<class> class T1>
class BSTSmartPointer
{
public:
    typedef BSTSmartPointer<T0, T1> SmartPtr;
    BSTSmartPointer() : pPtr(nullptr) {}
    BSTSmartPointer(T0* p) : pPtr(p) { if (pPtr) _InterlockedIncrement(&pPtr->uiRefCount); }
    BSTSmartPointer(const SmartPtr& o) : pPtr(o.pPtr) { if (pPtr) _InterlockedIncrement(&pPtr->uiRefCount); }
    template<class U> BSTSmartPointer(const BSTSmartPointer<U, T1>& o) : pPtr(o.pPtr) { if (pPtr) _InterlockedIncrement(&pPtr->uiRefCount); }
    ~BSTSmartPointer() { T0* p = pPtr; if (p) { if (_InterlockedDecrement(&p->uiRefCount) == 0) delete p; } }
    SmartPtr& operator=(const SmartPtr& o)
    {
        if (o.pPtr != pPtr) {
            T0* old = pPtr;
            if (o.pPtr) _InterlockedIncrement(&o.pPtr->uiRefCount);
            pPtr = o.pPtr;
            if (old) { if (_InterlockedDecrement(&old->uiRefCount) == 0) delete old; }
        }
        return *this;
    }
    T0* operator->() const { return pPtr; }
    T0* pPtr;
};

class BSPathingLockData : public BSIntrusiveRefCount
{
public:
    virtual ~BSPathingLockData();
    static void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};
class PathingLockData : public BSPathingLockData
{
public:
    PathingLockData(const unsigned int* aphRef, bool abAllActors);
    char pad[0x38];
};

class BSMovementParametersBase : public BSIntrusiveRefCount
{
public:
    virtual ~BSMovementParametersBase();
    static void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};
class MovementParameters : public BSMovementParametersBase
{
public:
    MovementParameters(float afSpeed, float afDecel, float afMoveDecel, float afAngleAccel)
        : fRot(DAT_143797f00), fSpeed(afSpeed), fDecel(afDecel), fMoveDecel(afMoveDecel), fAngleAccel(afAngleAccel)
    {
    }
    NiPoint3 fRot;
    float fSpeed, fDecel, fMoveDecel, fAngleAccel;
};

class AvoidNodesPtr
{
public:
    AvoidNodesPtr(BSPathingAvoidNodeArray* apNodes) : pPtr(apNodes) { if (pPtr) pPtr->IncRef(); }
    ~AvoidNodesPtr() { if (pPtr) pPtr->DecRef(); }
    AvoidNodesPtr& operator=(const AvoidNodesPtr& arOther)
    {
        if (pPtr != arOther.pPtr) {
            BSPathingAvoidNodeArray* pold = pPtr;
            if (arOther.pPtr) arOther.pPtr->IncRef();
            pPtr = arOther.pPtr;
            if (pold) pold->DecRef();
        }
        return *this;
    }
    BSPathingAvoidNodeArray* pPtr;
};

class ActorHandleValue
{
public:
    ActorHandleValue(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& ahActor) : uiHandle(ahActor.iBits) {}
    operator const unsigned int*() const { return &uiHandle; }
    unsigned int uiHandle;
};

class BSPathingRequest
{
public:
    void SetActorLockData(const BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount>& aspLockData);
    void SetActorAvoidanceParametersAllActors();
    void SetActorAvoidanceParametersIgnoreOneActor(unsigned int auiFormID);

    void SetStart(const BSPathingLocation& arLoc)
    {
        unsigned char clientData = StartLoc.uiClientData;
        StartLoc = arLoc;
        StartLoc.uiClientData = clientData;
    }
    void SetEnd(const BSPathingLocation& arLoc)
    {
        unsigned char clientData = EndLoc.uiClientData;
        EndLoc = arLoc;
        EndLoc.uiClientData = clientData;
    }

    char pad00[0x10];
    BSPathingLocation StartLoc;        // 0x10
    char pad40[0x14];
    float fMoveSpeed;                  // 0x54
    BSPathingLocation EndLoc;          // 0x58
    char pad88[4];
    float fGoalRadius;                 // 0x8c
    char pad90[8];
    AvoidNodesPtr spAvoid; // 0x98
    char padA0[0x10];
    float fRoadPenalty;                // 0xb0
    char padB4[6];
    unsigned short usPathFlags;        // 0xba
    char padBC[4];
    float fRadius;                     // 0xc0
    float fHeight;                     // 0xc4
    float fFloatHeight;                // 0xc8
    char padCC[0xc];
    unsigned int uiFlags;              // 0xd8
    unsigned char ucTraversal;         // 0xdc
    char padDD[0x23];
    BSTSmartPointer<BSMovementParametersBase, BSTSmartPointerIntrusiveRefCount> spMoveParams; // 0x100
};

class ActorTurnSource
{
public:
    char pad00[0x1d4];
    float fTurnRate;
};

class ActorVirtuals
{
public:
    virtual void ActorVirtual0();
    virtual void ActorVirtual1();
    virtual void ActorVirtual2();
    virtual void ActorVirtual3();
    virtual void ActorVirtual4();
    virtual void ActorVirtual5();
    virtual void ActorVirtual6();
    virtual void ActorVirtual7();
    virtual void ActorVirtual8();
    virtual void ActorVirtual9();
    virtual void ActorVirtual10();
    virtual void ActorVirtual11();
    virtual void ActorVirtual12();
    virtual void ActorVirtual13();
    virtual void ActorVirtual14();
    virtual void ActorVirtual15();
    virtual void ActorVirtual16();
    virtual void ActorVirtual17();
    virtual void ActorVirtual18();
    virtual void ActorVirtual19();
    virtual void ActorVirtual20();
    virtual void ActorVirtual21();
    virtual void ActorVirtual22();
    virtual void ActorVirtual23();
    virtual void ActorVirtual24();
    virtual void ActorVirtual25();
    virtual void ActorVirtual26();
    virtual void ActorVirtual27();
    virtual void ActorVirtual28();
    virtual void ActorVirtual29();
    virtual void ActorVirtual30();
    virtual void ActorVirtual31();
    virtual void ActorVirtual32();
    virtual void ActorVirtual33();
    virtual void ActorVirtual34();
    virtual void ActorVirtual35();
    virtual void ActorVirtual36();
    virtual void ActorVirtual37();
    virtual void ActorVirtual38();
    virtual void ActorVirtual39();
    virtual void ActorVirtual40();
    virtual void ActorVirtual41();
    virtual void ActorVirtual42();
    virtual void ActorVirtual43();
    virtual void ActorVirtual44();
    virtual void ActorVirtual45();
    virtual void ActorVirtual46();
    virtual void ActorVirtual47();
    virtual void ActorVirtual48();
    virtual void ActorVirtual49();
    virtual void ActorVirtual50();
    virtual void ActorVirtual51();
    virtual void ActorVirtual52();
    virtual void ActorVirtual53();
    virtual void ActorVirtual54();
    virtual void ActorVirtual55();
    virtual void ActorVirtual56();
    virtual void ActorVirtual57();
    virtual void ActorVirtual58();
    virtual void ActorVirtual59();
    virtual void ActorVirtual60();
    virtual void ActorVirtual61();
    virtual void ActorVirtual62();
    virtual void ActorVirtual63();
    virtual void ActorVirtual64();
    virtual void ActorVirtual65();
    virtual void ActorVirtual66();
    virtual void ActorVirtual67();
    virtual void ActorVirtual68();
    virtual void ActorVirtual69();
    virtual void ActorVirtual70();
    virtual void ActorVirtual71();
    virtual void ActorVirtual72();
    virtual void ActorVirtual73();
    virtual void ActorVirtual74();
    virtual void ActorVirtual75();
    virtual void ActorVirtual76();
    virtual void ActorVirtual77();
    virtual void ActorVirtual78();
    virtual void ActorVirtual79();
    virtual void ActorVirtual80();
    virtual void ActorVirtual81();
    virtual void ActorVirtual82();
    virtual void ActorVirtual83();
    virtual void ActorVirtual84();
    virtual void ActorVirtual85();
    virtual void ActorVirtual86();
    virtual void ActorVirtual87();
    virtual void ActorVirtual88();
    virtual void ActorVirtual89();
    virtual void ActorVirtual90();
    virtual void ActorVirtual91();
    virtual void ActorVirtual92();
    virtual void ActorVirtual93();
    virtual void ActorVirtual94();
    virtual void ActorVirtual95();
    virtual void ActorVirtual96();
    virtual void ActorVirtual97();
    virtual void ActorVirtual98();
    virtual void ActorVirtual99();
    virtual void ActorVirtual100();
    virtual void ActorVirtual101();
    virtual void ActorVirtual102();
    virtual void ActorVirtual103();
    virtual void ActorVirtual104();
    virtual void ActorVirtual105();
    virtual void ActorVirtual106();
    virtual void ActorVirtual107();
    virtual void ActorVirtual108();
    virtual void ActorVirtual109();
    virtual void ActorVirtual110();
    virtual void ActorVirtual111();
    virtual void ActorVirtual112();
    virtual void ActorVirtual113();
    virtual void ActorVirtual114();
    virtual void ActorVirtual115();
    virtual void ActorVirtual116();
    virtual void ActorVirtual117();
    virtual void ActorVirtual118();
    virtual void ActorVirtual119();
    virtual void ActorVirtual120();
    virtual void ActorVirtual121();
    virtual void ActorVirtual122();
    virtual void ActorVirtual123();
    virtual void ActorVirtual124();
    virtual void ActorVirtual125();
    virtual void ActorVirtual126();
    virtual void ActorVirtual127();
    virtual void ActorVirtual128();
    virtual void ActorVirtual129();
    virtual void ActorVirtual130();
    virtual void ActorVirtual131();
    virtual void ActorVirtual132();
    virtual void ActorVirtual133();
    virtual void ActorVirtual134();
    virtual void ActorVirtual135();
    virtual void ActorVirtual136();
    virtual void ActorVirtual137();
    virtual void ActorVirtual138();
    virtual void ActorVirtual139();
    virtual void ActorVirtual140();
    virtual void ActorVirtual141();
    virtual void ActorVirtual142();
    virtual void ActorVirtual143();
    virtual void ActorVirtual144();
    virtual ActorTurnSource* GetTurnSource();
};

class TESRace
{
public:
    char pad00[0x1a0];
    unsigned int uiRaceFlags;
};

class ActorMover
{
public:
    static void BuildRequest(Actor* apActor, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest, const BSPathingLocation& arDestination, float afTargetRadius, BSPathingAvoidNodeArray* apAvoidNodes, bool abWalkingExitsOnly);
};


extern Pathing* DAT_1458cd038;
extern const float DAT_143797eac;
extern const float DAT_145ad2894;
extern float DAT_14302e5b4;
extern float DAT_142c48d68;
extern float DAT_1438a6a58;
extern unsigned int DAT_145aa4390;

class PlayerCharacter : public Actor
{
public:
    bool IsActorFollowingPlayer(Actor* apActor);
};

extern PlayerCharacter* DAT_145aa4388;

unsigned char FUN_140d71b70(const Actor* apActor);
bool FUN_140d71b30(const Actor* apActor);
float FUN_140d86500(const Actor* apActor);
float FUN_140d86550(const Actor* apActor);
float FUN_140d866a0(const Actor* apActor);
float FUN_140d86820(const Actor* apActor);
float FUN_140d872f0(const Actor* apActor, bool a, bool b);
float FUN_140d87570(const Actor* apActor);
float FUN_140d875a0(const Actor* apActor);
float FUN_140d875d0(const Actor* apActor);
template<class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* m_pObject;
};
bool FUN_140e0f3d0(const Actor* apActor, NiPointer<Actor>& arRider);
void FUN_140d89690(Actor* apActor, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* aphOut);
BSPathingLockData* FUN_140779cf0(void* apMemory, const unsigned int* aphRef, bool abAllActors);
bool FUN_140e72a10(AIProcess* apProcess);
const unsigned int& FUN_140e753a0(AIProcess* apProcess, unsigned int& arOut);
void FUN_140f21f20(Actor* apActor, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest, bool abWalkingExitsOnly);

inline float GetPathRadius(const Actor* apActor)
{
    if (apActor->nFlyState != 0 && apActor->nFlyState != 5)
        return FUN_140d86550(apActor);
    return FUN_140d86500(apActor);
}

inline bool TestBoolFlag(unsigned int auiFlags, unsigned int aeBit) { return ((auiFlags >> aeBit) & 1) != 0; }

// src: PC_PDB_2019 0x140f219a0
void ActorMover::BuildRequest(Actor* apActor, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest, const BSPathingLocation& arDestination, float afTargetRadius, BSPathingAvoidNodeArray* apAvoidNodes, bool abWalkingExitsOnly)
{
    AIProcess* pprocess = apActor->pCurrentProcess;
    ActorVirtuals* pvirt = reinterpret_cast<ActorVirtuals*>(apActor);
    aspRequest->ucTraversal = FUN_140d71b70(apActor);
    aspRequest->SetStart(DAT_1458cd038->MakePathingLocation(apActor));
    aspRequest->SetEnd(arDestination);
    float& rfGoalRadius = aspRequest->fGoalRadius;
    if (!(afTargetRadius > 0.0f)) {
        float fRadius = DAT_14302e5b4;
        if (!(fRadius > 0.0f))
            fRadius = DAT_142c48d68;
        rfGoalRadius = fRadius;
    } else {
        rfGoalRadius = afTargetRadius;
    }
    if (pvirt->GetTurnSource()) {
        float fTurn = DAT_143797eac * pvirt->GetTurnSource()->fTurnRate;
        aspRequest->fMoveSpeed = DAT_145ad2894 > fTurn ? DAT_145ad2894 : fTurn;
    }
    if (pprocess) {
        unsigned int hFurniture;
        if (FUN_140e753a0(pprocess, hFurniture) != 0) {
            if (static_cast<signed char>(apActor->nInteractingState) >= 1 && apActor->nFlyState != 5 && pprocess->ucProcessLevel == 0)
                FUN_140f21f20(apActor, aspRequest, abWalkingExitsOnly);
        }
    }
    aspRequest->spAvoid = AvoidNodesPtr(apAvoidNodes);
    BSTSmartPointer<MovementParameters, BSTSmartPointerIntrusiveRefCount> spParams(new MovementParameters(FUN_140d872f0(apActor, false, false), FUN_140d87570(apActor), FUN_140d875a0(apActor), FUN_140d875d0(apActor)));
    aspRequest->spMoveParams = spParams;
    if (TestBoolFlag(apActor->uiFlags, 1)) {
        NiPointer<Actor> spRider;
        if (FUN_140e0f3d0(apActor, spRider))
            aspRequest->SetActorAvoidanceParametersIgnoreOneActor(spRider.m_pObject->iFormID);
        else
            aspRequest->SetActorAvoidanceParametersAllActors();
    } else {
        aspRequest->SetActorAvoidanceParametersAllActors();
    }
    float fRadius = GetPathRadius(apActor);
    BSPathingRequest* prequest = aspRequest.pPtr;
    prequest->fRadius = fRadius;
    prequest->fHeight = FUN_140d866a0(apActor);
    aspRequest->fFloatHeight = FUN_140d86820(apActor);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    FUN_140d89690(apActor, &hActor);
    bool bFollowing = DAT_145aa4388->IsActorFollowingPlayer(apActor);
    if (bFollowing)
        hActor.iBits = DAT_145aa4390;
    BSTSmartPointer<PathingLockData, BSTSmartPointerIntrusiveRefCount> spLock(new PathingLockData(ActorHandleValue(hActor), !bFollowing));
    aspRequest->SetActorLockData(spLock);
    unsigned char ucBit = ~static_cast<unsigned char>(apActor->pRace->uiRaceFlags >> 20); aspRequest->uiFlags = (aspRequest->uiFlags & ~4u) | (((ucBit & 1) | 2) << 2);
    if (FUN_140d71b30(apActor)) {
        aspRequest->usPathFlags |= 0x20;
        aspRequest->fRoadPenalty = DAT_1438a6a58;
        aspRequest->usPathFlags &= 0xfff7;
    }
    if (pprocess && !FUN_140e72a10(pprocess))
        aspRequest->SetActorAvoidanceParametersIgnoreOneActor(DAT_145aa4388->iFormID);
}
