// src/f4staging/f4blk_140010000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <stdlib.h>
#include <type_traits>
#include <new>

// @f4 0x140018010
namespace f4m_140018010 {
// Does nothing (an empty override or callback).
void FUN_140018010()
{
}
}   // namespace f4m_140018010

// @f4 0x140018020
namespace f4m_140018020 {
// addr: 0x140018020
// src: public symbol PC_PDB_2019 0x140018020
// BGSProcedureRangeExecState::RecycleChildren()

extern unsigned int DAT_1436cc420;
extern float DAT_1436cc438;

struct NiPoint3_140018020
{
    float x;
    float y;
    float z;
};

struct BSNavmeshWaypoint_140018020
{
    NiPoint3_140018020 Position;
    unsigned short usTriangleIndex;
    unsigned int uiFlags;
};

class BSPathingLocation_140018020;
class CompanionWarpUtil_140018020;

// BSPathingLocation::ClearTriangleData, CompanionWarpUtil::Initialize
extern void FUN_14248aa70(BSPathingLocation_140018020* self);
extern void FUN_140837540(CompanionWarpUtil_140018020* self, unsigned int uiMaxAttempts, float fDistance, unsigned int uiType, bool bEnabled);

class BSPathingLocation_140018020
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
};

class CompanionWarpUtil_140018020
{
public:
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};

class NiNode_140018020;

class BSHandleRefObject_140018020
{
public:
    virtual void Unused();
    virtual void DeleteThis();

    long m_uiRefCount;
};

class TESObjectREFR_140018020
{
public:
    virtual void Unused0();

    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    BSHandleRefObject_140018020 handleRef;
};

template <class T>
class NiPointer_140018020
{
public:
    NiPointer_140018020& operator=(T* p)
    {
        if (m_pObject != p)
        {
            T* old = m_pObject;
            m_pObject = p;
            if (old)
            {
                BSHandleRefObject_140018020* pRef = &old->handleRef;
                if ((_InterlockedDecrement(&pRef->m_uiRefCount) & 0x3ff) == 0)
                    pRef->DeleteThis();
            }
        }
        return *this;
    }

    T* m_pObject;
};

class BSPathingRequest_140018020
{
public:
    virtual ~BSPathingRequest_140018020();

    long m_refCount;
};

class MovementParameters_140018020
{
public:
    virtual ~MovementParameters_140018020();

    long m_refCount;
};

class BSActorPathingMessageList_140018020
{
public:
    ~BSActorPathingMessageList_140018020();

    int unk00;
};

class BSIntrusiveRefCounted_140018020
{
public:
    long m_refCount;
};

class BSActorPathingMessageQueue : public BSIntrusiveRefCounted_140018020
{
public:
    ~BSActorPathingMessageQueue()
    {
        ClearMessages();
        ClearMessages();
        ClearMessages();
    }
    void ClearMessages();

    BSActorPathingMessageList_140018020 Pending;
    BSActorPathingMessageList_140018020 Active;
    BSActorPathingMessageList_140018020 Free;
};

template <class T>
class BSTSmartPointer_140018020
{
public:
    BSTSmartPointer_140018020& operator=(T* p)
    {
        if (m_pObject != p)
        {
            if (p)
                _InterlockedIncrement(&p->m_refCount);
            T* old = m_pObject;
            m_pObject = p;
            if (old && _InterlockedDecrement(&old->m_refCount) == 0)
                delete old;
        }
        return *this;
    }

    T* m_pObject;
};

class BGSProcedureRangeExecState_140018020
{
public:
    void* vtable;
    unsigned long long unk08;
    NiPointer_140018020<NiNode_140018020> spWaypointGeometry;
    BSPathingLocation_140018020 CurrentTargetLocation;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    BSNavmeshWaypoint_140018020 CurrentWaypoint;
    CompanionWarpUtil_140018020 WarpUtil;
    float fLastWaypointEvalTime;
    unsigned int hActor;
    BSTSmartPointer_140018020<BSPathingRequest_140018020> spRequest;
    BSTSmartPointer_140018020<MovementParameters_140018020> spParameters;
    BSTSmartPointer_140018020<BSActorPathingMessageQueue> spMessageQueue;
    BSTSmartPointer_140018020<BSPathingRequest_140018020> spRequestFromLeaderToLocation;
    int eState;
    int eDestination;
    unsigned long long spSolution;
    int iSpliceStartIndex;
    int iSpliceEndIndex;
    int MovementTimer;
    int GoToLeaderCooldown;
    int SideSwitchCooldown;
    NiPoint3_140018020 IdleWanderPoint;
    bool bDoSplice;
    bool bPreferRightSide;
    bool RequiresDirectPathFromLeader;
    bool IsVisible;
    int unkF4;
    NiPointer_140018020<TESObjectREFR_140018020> spLeaderRef;
};

void FUN_140018020(BGSProcedureRangeExecState_140018020* self)
{
    FUN_14248aa70(&self->CurrentTargetLocation);
    self->CurrentWaypoint.usTriangleIndex = 0xffff;
    FUN_140837540(&self->WarpUtil, DAT_1436cc420, DAT_1436cc438, 2, true);
    self->fLastWaypointEvalTime = -FLT_MAX;
    self->spLeaderRef = 0;
    self->spRequest = 0;
    self->spParameters = 0;
    self->spMessageQueue = 0;
    self->eState = 0;
}
}   // namespace f4m_140018020

// @f4 0x140018130
namespace f4m_140018130 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (Actor)
class Actor : public TESForm, public BSHandleRefObject
{
};

// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool FUN_140023740(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(ActorHandle handle)
{
    ActorPointer actor;
    actor.m_pointer = 0;
    FUN_140023740(handle, actor.m_pointer);
    return actor;
}

struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void FUN_140d09eb0(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);   // SaveDataEndian
    void FUN_140d09aa0(const TESForm* form, uint32_t flags);                                   // SaveFormID
    void FUN_140d0a110(uint32_t size);                                                         // ExpandBuffer

    // writes count copies of value
    template <class T>
    void Write(T value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            const uint32_t size = m_size + sizeof(T);
            if (size > m_capacity)
                FUN_140d0a110(size);
            *(T*)(m_buffer + m_size) = value;
            m_size = size;
        }
    }

    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

class CustomActorPackageData;

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    T* m_pointer;
};

class BSPathingRequest;

// src: RTTI (BSPathingStreamWrite)
class BSPathingStreamWrite
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    // src: reasoned name (slot 12, writes a pathing request smart pointer)
    virtual void WriteRequest(const BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamSaveGame); constructor and destructor are out of line
struct PathingStreamSaveGame
{
    void FUN_140f3fe10(BGSSaveGameBuffer* buffer);                // constructor
    void FUN_140f3fe30();                                         // destructor

    BSPathingStreamWrite& Stream() { return *reinterpret_cast<BSPathingStreamWrite*>(this); }

    void* m_vtable;                 // 00
    BGSSaveGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (BSPathingLocation)
class BSPathingLocation
{
public:
    void Write(BSPathingStreamWrite& stream) const;

    uint8_t pad00[0x30];
};

// src: PC_PDB_2019 (AITimeStamp)
struct AITimeStamp
{
    void SaveGame(BGSSaveGameBuffer* buffer) const;

    float m_time;
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*);   // slot 6
};

// src: PC_PDB_2019 (BSTEventSink<MovementMessageUpdateRequestImmediate>)
class MovementMessageUpdateRequestImmediateSink
{
public:
    virtual ~MovementMessageUpdateRequestImmediateSink();
};

// src: PC_PDB_2019 (BGSProcedureRangeExecState)
class BGSProcedureRangeExecState : public IProcedureTreeExecState, public MovementMessageUpdateRequestImmediateSink
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*);

    void* spWaypointGeometry;                                       // 10
    BSPathingLocation CurrentTargetLocation;                        // 18
    uint8_t pad48[0x9c - 0x48];
    ActorHandle hActor;                                             // 9c
    BSTSmartPointer<BSPathingRequest> spRequest;                    // a0
    void* spParameters;                                             // a8
    void* spMessageQueue;                                           // b0
    BSTSmartPointer<BSPathingRequest> spRequestFromLeaderToLocation;  // b8
    int32_t eState;                                                 // c0
    int32_t eDestination;                                           // c4
    void* spSolution;                                               // c8
    int32_t iSpliceStartIndex;                                      // d0
    int32_t iSpliceEndIndex;                                        // d4
    AITimeStamp MovementTimer;                                      // d8
    AITimeStamp GoToLeaderCooldown;                                 // dc
    AITimeStamp SideSwitchCooldown;                                 // e0
    NiPoint3 IdleWanderPoint;                                       // e4
    bool bDoSplice;                                                 // f0
    bool bPreferRightSide;                                          // f1
    bool RequiresDirectPathFromLeader;                              // f2
    bool IsVisible;                                                 // f3
    void* spLeaderRef;                                              // f8
};

// src: PC_PDB_2019 0x140018130
void BGSProcedureRangeExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    PathingStreamSaveGame requestStream;
    requestStream.FUN_140f3fe10(apSaveGameBuffer);
    CurrentTargetLocation.Write(requestStream.Stream());
    requestStream.Stream().WriteRequest(spRequest);
    requestStream.Stream().WriteRequest(spRequestFromLeaderToLocation);
    apSaveGameBuffer->FUN_140d09eb0(&eState, sizeof(eState), sizeof(eState), 0);
    apSaveGameBuffer->FUN_140d09eb0(&eDestination, sizeof(eDestination), sizeof(eDestination), 0);
    MovementTimer.SaveGame(apSaveGameBuffer);
    GoToLeaderCooldown.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(IdleWanderPoint);
    SideSwitchCooldown.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(bPreferRightSide);
    ActorPointer actor = LookupActor(hActor);
    apSaveGameBuffer->FUN_140d09aa0(actor.m_pointer, 0);
    if (actor.m_pointer)
        actor.m_pointer->DecRefHandle();
    apSaveGameBuffer->Write(RequiresDirectPathFromLeader);
    apSaveGameBuffer->Write(IsVisible);
    requestStream.FUN_140f3fe30();
}
}   // namespace f4m_140018130

// @f4 0x140018590
namespace f4m_140018590 {
extern unsigned int DAT_1436cc420;
extern float DAT_1436cc438;
extern NiPoint3 DAT_145c08da0;
extern float DAT_142c4b1c4;

class BGSLoadFormBuffer;
class NiNode;
class TESObjectREFR;
class BSPathingCell;
class BSNavmeshInfo;
class BSNavmesh;
class BSActorPathingMessageQueue;
class Actor;
class HandleManager;
class MovementMessageUpdateRequestImmediate;

// src: reasoned from the virtual destructor and intrusive reference count
class BSPathingRefObject {
public:
    virtual ~BSPathingRefObject() throw(); // Q14: The scoped intrusive reference uses a non-throwing release.

    long refCount;

    void IncRef()
    {
        _InterlockedIncrement(&refCount);
    }

    void DecRef() throw()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            delete this;
    }
};

// src: PC_PDB_2019 (smart pointer types)
struct BSTSmartPointerIntrusiveRefCount;

template <class T>
class NiPointer {
public:
    T* ptr;
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) throw() : ptr(other.ptr)
    {
        if (ptr)
            ptr->IncRef();
    }

    ~BSTSmartPointer() throw()
    {
        if (ptr)
            ptr->DecRef();
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& other) throw()
    {
        Assign(other.ptr);
        return *this;
    }

    BSTSmartPointer& operator=(T* replacement)
    {
        Assign(replacement);
        return *this;
    }

    T* ptr;

private:
    void Assign(T* replacement) throw()
    {
        // Q14: Test the incoming pointer against the current pointer before replacing it.
        if (replacement == ptr)
            return;

        T* previous = ptr;
        if (replacement)
            replacement->IncRef();
        ptr = replacement;
        if (previous)
            previous->DecRef();
    }
};

// src: PC_PDB_2019 (handle and event types)
template <unsigned int IndexBits, unsigned int AgeShift>
class BSUntypedPointerHandle {
    unsigned int value;
};

template <class T, class Handle>
class BSPointerHandle {
    Handle handle;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>& handle,
                                NiPointer<T>& result);
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* sink);
};

// src: PC_PDB_2019 (location and filter types)
struct FindTriangleForLocationFilter {
    virtual bool IsValidTri(const NiPoint3&, const BSNavmesh&, unsigned short, const NiPoint3&) = 0;
};

struct FindTriangleForLocationTraversableFilter : FindTriangleForLocationFilter {
    FindTriangleForLocationTraversableFilter(unsigned char traversal, float minHeight, float maxHeight);
    bool IsValidTri(const NiPoint3&, const BSNavmesh&, unsigned short, const NiPoint3&);

private:
    unsigned char traversal;
    float minHeight;
    float maxHeight;
};

class BSPathingLocation {
public:
    void ClearTriangleData();
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& filter);

private:
    NiPoint3 position;
    unsigned int locationFlags;
    BSTSmartPointer<BSPathingCell> cell;
    const BSNavmeshInfo* navMeshInfo;
    const BSNavmesh* navMesh;
    unsigned short triangle;
    float navMeshHeight;
};

// src: reasoned from the movement parameters reset
class MovementParameters : public BSPathingRefObject {
public:
    NiPoint3 targetDirection;
    float targetSpeed;
    float turnSpeed;
    float acceleration;
    float deceleration;
};

// src: PC_PDB_2019 (request type and pathing members)
class BSPathingRequest : public BSPathingRefObject {
public:
    BSPathingLocation start;
    BSPathingLocation destination;
    std::aligned_storage<0x6c, 4>::type searchParameters;
    unsigned char traversal;
    std::aligned_storage<0x20, 1>::type smoothingParameters;
    BSTSmartPointer<MovementParameters> movementParameters;
};

class BSPathingSolution {
public:
    ~BSPathingSolution();

    void IncRef()
    {
        _InterlockedIncrement(&refCount);
    }

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            this->~BSPathingSolution();
            MemoryManager::Instance().Deallocate(this, false);
        }
    }

private:
    long refCount;
};

// src: PC_PDB_2019 (path manager singleton)
class BSPathManager {
public:
    BSPathManager();
    ~BSPathManager();

    bool BuildPath(const BSTSmartPointer<BSPathingRequest>& request,
                   const BSTSmartPointer<BSActorPathingMessageQueue>& queue, bool rebuild);
};

extern BSPathManager DAT_1458cd0a8;
extern unsigned int DAT_1458cd0c8;
extern void DAT_142b51850();

unsigned char* InitializeFields8And10And19And0(unsigned char* manager);

// src: modding community (handle reference count and mask)
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        const long count = _InterlockedExchangeAdd(reinterpret_cast<long*>(&m_uiRefCount), -1) - 1;
        if ((count & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: reasoned from the actor handle and immediate movement event source
class Actor {
public:
    std::aligned_storage<0x20, 8>::type form;
    BSHandleRefObject handleRef;
    std::aligned_storage<0x140, 8>::type referenceAndActorInterfaces;
    BSTEventSource<MovementMessageUpdateRequestImmediate> movementUpdateRequests;

    void DecRefCount()
    {
        handleRef.DecRefCount();
    }
};

// src: PC_PDB_2019 (range procedure members)
class CompanionWarpUtil {
public:
    void Initialize(unsigned int attempts, float distance, unsigned int mode, bool enabled);

private:
    unsigned int attempts;
    float distance;
    unsigned int modeAndFlags;
};

class BSNavmeshWaypoint {
    NiPoint3 position;
    unsigned int navMeshID;
    unsigned short triangle;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class IProcedureTreeExecState {
public:
    virtual void InitLoadGame(BGSLoadFormBuffer*) = 0;
};

class BGSProcedureRangeExecState : public IProcedureTreeExecState,
                                   public BSTEventSink<MovementMessageUpdateRequestImmediate> {
public:
    virtual void InitLoadGame(BGSLoadFormBuffer*);

private:
    struct WaypointRecord;

    enum RANGE_STATE {
        kIdle,
        kMoving,
        kPathPending
    };

    enum DESTINATION_MODE {};

    NiPointer<NiNode> spWaypointGeometry;
    BSPathingLocation CurrentTargetLocation;
    BSTArray<WaypointRecord, BSTArrayHeapAllocator> ValidWaypoints;
    BSTArray<WaypointRecord, BSTArrayHeapAllocator> InvalidWaypoints;
    BSNavmeshWaypoint CurrentWaypoint;
    CompanionWarpUtil WarpUtil;
    float fLastWaypointEvalTime;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<MovementParameters> spParameters;
    BSTSmartPointer<BSActorPathingMessageQueue> spMessageQueue;
    BSTSmartPointer<BSPathingRequest> spRequestFromLeaderToLocation;
    RANGE_STATE eState;
    DESTINATION_MODE eDestination;
    BSTSmartPointer<BSPathingSolution> spSolution;
};

// src: PC_PDB_2019 0x140018590
void BGSProcedureRangeExecState::InitLoadGame(BGSLoadFormBuffer*)
{
    WarpUtil.Initialize(DAT_1436cc420, DAT_1436cc438, 2, true);

    BSPathingRequest* request = spRequest.ptr;
    if (!request) {
        spParameters.ptr->targetSpeed = 0.0f;
        // Q14: The direction components are assigned as scalars.
        MovementParameters* parameters = spParameters.ptr;
        parameters->targetDirection.x = DAT_145c08da0.x;
        parameters->targetDirection.y = DAT_145c08da0.y;
        parameters->targetDirection.z = DAT_145c08da0.z;
        spParameters.ptr->turnSpeed = 0.0f;
        spParameters.ptr->acceleration = 0.0f;
        spParameters.ptr->deceleration = 0.0f;
    } else {
        BSTSmartPointer<MovementParameters> parameters(request->movementParameters);
        spParameters = parameters;
    }

    CurrentTargetLocation.ClearTriangleData();
    if (BSPathingRequest* currentRequest = spRequest.ptr) {
        FindTriangleForLocationTraversableFilter filter(currentRequest->traversal, 0.0f, DAT_142c4b1c4);
        CurrentTargetLocation.ResolveNavMeshInfo(filter);
    }

    if (eState == kPathPending) {
        // Q14: Use the existing path manager singleton and its initialization guard.
        if ((DAT_1458cd0c8 & 1) == 0) {
            DAT_1458cd0c8 |= 1;
            InitializeFields8And10And19And0(reinterpret_cast<unsigned char*>(&DAT_1458cd0a8));
            atexit(DAT_142b51850);
        }
        if (!DAT_1458cd0a8.BuildPath(spRequestFromLeaderToLocation, spMessageQueue, true))
            eState = kIdle;
    } else if (eState == kMoving) {
        eState = kIdle;
        spRequest = static_cast<BSPathingRequest*>(0);
        spSolution = static_cast<BSPathingSolution*>(0);
    }

    NiPointer<Actor> spactor = {0};
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
    if (Actor* actor = spactor.ptr) {
        actor->movementUpdateRequests.RegisterSink(this);
        actor->DecRefCount();
    }
}
}   // namespace f4m_140018590

// @f4 0x140018810
namespace f4m_140018810 {
// src: PC_PDB_2019 0x140018810

struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BSNavmeshWaypoint
{
    NiPoint3 Position;
    unsigned short usTriangleIndex;
    unsigned int uiFlags;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> allocatorFunctor(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocatorFunctor, capacity, sizeof(T));
        if (index == (uint32_t)-1)
            return 0;
        return (T*)data + index;
    }

    void Add(const T& item)
    {
        T* added = AddUninitialized();
        if (added != 0)
            *added = item;
    }
};

template <class T, class U>
struct ArrayEqualFunctor
{
    ArrayEqualFunctor() {}
};

template <class T, class Compare, class Allocator, class U>
uint32_t Find(const BSTArray<T, Allocator>& array, const U& item, uint32_t startIndex, const Compare& compare);

class BGSProcedureRangeExecState
{
public:
    struct WaypointRecord
    {
        float fRange;
        float fTime;
        NiPoint3 Position;
        unsigned short usTriangleIndex;
        unsigned int uiFlags;

        WaypointRecord() {}

        WaypointRecord(float range, float time, float ax, float ay, float az, unsigned short tri, unsigned int fl)
            : fTime(time), fRange(range), Position(ax, ay, az), usTriangleIndex(tri), uiFlags(fl) {}
    };

    void AddInvalidWaypoint(const BSNavmeshWaypoint& arWaypoint, float afCurrentTime);

    uint8_t unk00[0x60];
    BSTArray<WaypointRecord, BSTArrayHeapAllocator> InvalidWaypoints;
};

void BGSProcedureRangeExecState::AddInvalidWaypoint(const BSNavmeshWaypoint& arWaypoint, float afCurrentTime)
{
    float x = arWaypoint.Position.x;
    float y = arWaypoint.Position.y;
    float z = arWaypoint.Position.z;
    unsigned short triangleIndex = arWaypoint.usTriangleIndex;
    unsigned int flags = arWaypoint.uiFlags;

    uint32_t index;
    {
        WaypointRecord wpr;
        wpr.fRange = -FLT_MAX;
        wpr.fTime = afCurrentTime;
        wpr.Position.x = x;
        wpr.Position.y = y;
        wpr.Position.z = z;
        wpr.usTriangleIndex = triangleIndex;
        wpr.uiFlags = flags;

        index = Find(InvalidWaypoints, wpr, 0, ArrayEqualFunctor<WaypointRecord, WaypointRecord>());
    }

    if (index == (uint32_t)-1)
    {
        WaypointRecord* added = InvalidWaypoints.AddUninitialized();
        if (added != 0)
        {
            new (added) WaypointRecord(-FLT_MAX, afCurrentTime, x, y, z, triangleIndex, flags);
        }
    }
}
}   // namespace f4m_140018810

// @f4 0x140018b60
namespace f4m_140018b60 {
class AIProcess
{
public:
    bool CheckRangeWaypointIdleTimer() const;
};

struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

class Actor
{
public:
    uint8_t unk00[0x20];
    BSHandleRefObject handleRef; // 0x20
    uint8_t unk30[0x300 - 0x30];
    AIProcess* currentProcess;   // 0x300
};

template <class T>
struct NiPointerHolder
{
    T* ptr;

    void Release()
    {
        if (ptr)
        {
            ptr->handleRef.DecRefCount();
        }
    }
};

bool FUN_140023870(const uint32_t& handle, Actor*& outActor);

class BGSProcedureRangeExecState
{
public:
    uint8_t unk00[0x9c];
    uint32_t hActor; // 0x9c

    bool ShouldIdle() const;
};

// src: PC_PDB_2019 0x140018b60
bool BGSProcedureRangeExecState::ShouldIdle() const
{
    Actor* spactor = 0;
    FUN_140023870(hActor, spactor);
    NiPointerHolder<Actor> actor = { spactor };
    bool result = actor.ptr && actor.ptr->currentProcess && actor.ptr->currentProcess->CheckRangeWaypointIdleTimer();
    actor.Release();
    return result;
}
}   // namespace f4m_140018b60

// @f4 0x140018c00
namespace f4m_140018c00 {
extern "C" void FUN_140023740(void* self, void** out);
extern "C" float FUN_14249d8e0(const void* path, uint32_t a, uint32_t b);
extern "C" void FUN_14001b790(void* self, float value);
extern "C" float DAT_142c4b18c;

struct Cls_140018c00 {
    uint8_t unk00[0x94];
    uint8_t unk94[0x24];
    uint32_t unk_b8;
};

struct RefCounted_140018c00 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct PathHolder_140018c00 {
    uint8_t unk00[0x18];
    void* path;
};

extern "C" int FUN_140018c00(Cls_140018c00* self, PathHolder_140018c00* holder)
{
    void* result = nullptr;
    FUN_140023740(&self->unk94, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        if (self->unk_b8 == 4U) {
            float len = FUN_14249d8e0(holder->path, 0, 0xFFFFFFFFU);
            if (len > DAT_142c4b18c) {
                FUN_14001b790(ptr, len);
            }
        }
        RefCounted_140018c00* rc = reinterpret_cast<RefCounted_140018c00*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 0;
}
}   // namespace f4m_140018c00

// @f4 0x140018ca0
namespace f4m_140018ca0 {
extern uint64_t DAT_145b5b6d8;     // tick counter
extern const float DAT_142c4b194;  // tick scale
extern const float DAT_1436cc300;
extern const float DAT_1436cc318;

struct CandidateInfo
{
	CandidateInfo& operator=(const CandidateInfo& a_rhs)
	{
		a = a_rhs.a;
		b = a_rhs.b;
		c = a_rhs.c;
		d = a_rhs.d;
		e = a_rhs.e;
		return *this;
	}

	uint32_t a;  // 00
	uint32_t b;  // 04
	uint32_t c;  // 08
	uint16_t d;  // 0C
	uint16_t pad0E;
	uint32_t e;  // 10
};

struct Candidate
{
	float         score;  // 00
	uint32_t      unk04;  // 04
	CandidateInfo info;   // 08
};

struct CandidateArray
{
	Candidate* begin() const { return size == 0 ? 0 : data; }
	Candidate* end() const { return size == 0 ? 0 : data + size; }

	Candidate* data;      // 00
	uint32_t   capacity;  // 08
	uint32_t   pad0C;     // 0C
	uint32_t   size;      // 10
};

struct TargetData
{
	uint8_t unk00[0xD0];
	uint8_t position[0x10];  // D0
};

class CandidatePicker
{
public:
	void FUN_140018da0(void* a_context, void* a_position, float a_first, float a_second);
	bool FUN_140018ca0(void* a_context, CandidateInfo* a_best);

	uint8_t        unk000[0x48];
	CandidateArray candidates;  // 48
	uint8_t        unk060[0x38];
	float          time;        // 98
	uint8_t        unk09C[0x5C];
	TargetData*    target;      // F8
};

bool CandidatePicker::FUN_140018ca0(void* a_context, CandidateInfo* a_best)
{
	bool found = false;
	time = static_cast<float>(DAT_145b5b6d8) * DAT_142c4b194;
	FUN_140018da0(a_context, target->position, DAT_1436cc300, DAT_1436cc318);
	if (candidates.size != 0) {
		float best = 0.0f;
		for (Candidate* it = candidates.begin(), *end = candidates.end(); it != end; ++it) {
			if (it->score > best) {
				found = true;
				best = it->score;
				*a_best = it->info;
			}
		}
	}
	return found;
}
}   // namespace f4m_140018ca0
