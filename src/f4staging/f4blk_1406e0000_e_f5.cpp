// src/f4staging/f4blk_1406e0000_e_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "OBJ_REFR.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <float.h>
#include <intrin.h>

// @f4 0x1406ee810
namespace f4m_1406ee810 {
// BGSProcedurePatrol::CreateQueueAndBuildPathToNextAndPathToFuture: for a patrolling actor that is not flying, starts
// building the path on from the current patrol marker. With the next two markers known and the path running through
// the next one, it requests a path to the next marker and one from there to the marker after it; otherwise, with a
// path already under way and the path running through the current marker, it requests one path from the current to
// the next marker that keeps the present path's heading and speed and ends facing the next marker's heading.
// src: PC_PDB_2019 0x1406ee810 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts)

// Private stand-ins for the types the kit does not ship with the members used here.

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_NM_PATH = 0x4A
};

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code. The
// thread's present context is etMemContextS in the PDB: the shared Setting header declares it as a thread-local word
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(DAT_146a8c9c0);
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

class TESObjectREFR;

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the references
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignment from a pointer, the conversion and operator->, getPtr, the comparison with a pointer, Acquire and Release)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }
    bool operator!=(T* pObject) const { return m_pObject != pObject; }

protected:
    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, IsBitwiseNull, QIndex and QAge)
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (the copy constructor and its parameter)
template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
public:
    BSPointerHandle(const BSPointerHandle& ahThat) : Untyped(ahThat) {}
};

class HandleManager;

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse); the bodies as
// the game's own copies of this instance have them
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries, the handle table: one instance of a
// class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PDB 1.10.155 (GetSmartPointer and its parameters); the body as the game's own copy of this instance has it
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<TESObjectREFR*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the reference the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Interface::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (bases, member, GetAngleOnReference)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    const NiPoint3A& GetAngleOnReference() const { return data.Angle; }

    uint8_t unknown030[0x90];
    OBJ_REFR data;  // C0
    uint8_t unknown0f0[0x20];
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x18)
class MagicTarget
{
public:
    virtual ~MagicTarget();

private:
    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (enumerators)
enum FLY_STATE
{
    FLY_STATE_NONE = 0,
    FLY_STATE_TAKEOFF = 1,
    FLY_STATE_CRUISING = 2,
    FLY_STATE_HOVERING = 3,
    FLY_STATE_LANDING = 4,
    FLY_STATE_PERCHING = 5,
    FLY_STATE_ACTION = 6
};

// src: PDB 1.10.155 (the virtual destructor)
struct IMovementState
{
    virtual ~IMovementState();
};

// src: PDB 1.10.155 (base, members, GetFlyState, GetFlying): a perching actor does not count as flying, as the game's
// own copy of GetFlying shows
class ActorState : public IMovementState
{
public:
    FLY_STATE GetFlyState() const { return static_cast<FLY_STATE>(nFlyState); }

    bool GetFlying() const
    {
        FLY_STATE eFlyState = GetFlyState();
        return eFlyState != FLY_STATE_NONE && eFlyState != FLY_STATE_PERCHING;
    }

    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    uint8_t unknown00c[0x4];
};

// src: PDB 1.10.155 (bases)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

class IProcedureTreeExecState;

// src: PDB 1.10.155 (member)
class BGSProcessParams
{
public:
    Actor& rProcessingActor;
};

// src: PDB 1.10.155 (members, QActor, QExecState)
class BGSProcessContext
{
public:
    Actor& QActor() const { return rParams.rProcessingActor; }
    IProcedureTreeExecState& QExecState() const { return rExecState; }

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
};

// src: PDB 1.10.155 (member, IncRef, DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire, Release and their parameter), as the game's own copies show them
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructor from a pointer, the destructor, operator=, operator->, GetPtr, operator!=)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apPtr)
    {
        pPtr = apPtr;
        RefManager<T>::Acquire(apPtr);
    }
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr);

    T* operator->() const { return pPtr; }
    T* GetPtr() const { return pPtr; }
    bool operator!=(const T* apOther) const { return pPtr != apOther; }

    T* pPtr;
};

// src: PDB 1.10.155 (members, operator=, the destructor); the three pointer members' range as one gap of their type,
// which gives the location its alignment
class BSPathingLocation
{
public:
    BSPathingLocation& operator=(const BSPathingLocation&);
    ~BSPathingLocation();

    NiPoint3 Location;
    uint64_t unknown010[0x3];
    uint8_t unknown028[0x3];
    unsigned char uiClientData;  // 2B
};

// src: PDB 1.10.155 (members, SetLocation, SetTangent, SetTangentType, SetStartsMoving and their parameters, the
// tangent types); the bodies as the game's own copies show them, the starts-moving bit (8) among them
class BSPathingStart
{
public:
    enum START_TANGENT_TYPE
    {
        START_TANGENT_NONE = 0,
        START_TANGENT_SET = 1,
        START_TANGENT_KEEP = 2,
        START_TANGENT_MASK = 3
    };

    // the location's client data belongs to the start, so it survives a new location
    void SetLocation(const BSPathingLocation& arDestination)
    {
        unsigned char uiClientData = Location.uiClientData;
        Location = arDestination;
        Location.uiClientData = uiClientData;
    }

    void SetTangent(const float aTangent) { Tangent = aTangent; }

    void SetTangentType(START_TANGENT_TYPE aeType)
    {
        Location.uiClientData &= ~START_TANGENT_MASK;
        Location.uiClientData |= aeType;
    }

    void SetStartsMoving(bool aValue)
    {
        Location.uiClientData = (Location.uiClientData & ~8) | (aValue ? 8 : 0);
    }

    BSPathingLocation Location;
    float Tangent;  // 30
};

// src: PDB 1.10.155 (members, SetTargetType and its parameter, the target types, QLocation, GetZAngle); SetTargetType
// as the game's own copy shows it
class BSPathingGoal
{
public:
    enum FACE_TARGET_TYPE
    {
        FACE_TARGET_NONE = 0,
        FACE_TARGET_ANGLE = 4,
        FACE_TARGET_POINT = 8,
        FACE_TARGET_POINT_HEADING = 12,
        FACE_TARGET_MASK = 12
    };

    void SetTargetType(FACE_TARGET_TYPE aeType)
    {
        Location.uiClientData &= ~FACE_TARGET_MASK;
        Location.uiClientData |= aeType;
    }

    const BSPathingLocation& QLocation() const { return Location; }

    float GetZAngle(const NiPoint3&, float) const;

    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;  // 0C
    BSPathingLocation Location;  // 10
    uint8_t unknown040[0x8];
    float fNormalizedSpeedAtGoal;  // 48
};

// src: PDB 1.10.155 (base, members, the destructor in slot 0, SetOrigin, SetInitialPathHeading, SetGoalAngleToFace,
// SetNormalizedSpeedAtGoal, QNormalizedSpeedAtGoal, SetStartsMoving, QGoal and their parameters); the setters as the
// game's own copies show them: SetGoalAngleToFace keeps the tolerance unless one is given (FLT_MIN, which its copy
// compares with, stands for none)
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    void SetOrigin(const BSPathingLocation& arOrigin) { Start.SetLocation(arOrigin); }

    void SetInitialPathHeading(float afInitialPathHeading)
    {
        Start.SetTangent(afInitialPathHeading);
        Start.SetTangentType(BSPathingStart::START_TANGENT_SET);
    }

    void SetGoalAngleToFace(float afTargetAngle, float afTolerance = FLT_MIN)
    {
        Goal.SetTargetType(BSPathingGoal::FACE_TARGET_ANGLE);
        Goal.TargetPoint.x = afTargetAngle;
        if (afTolerance != FLT_MIN)
            Goal.fTargetAngleTolerance = afTolerance;
    }

    void SetNormalizedSpeedAtGoal(float afSpeed) { Goal.fNormalizedSpeedAtGoal = afSpeed; }
    float QNormalizedSpeedAtGoal() const { return Goal.fNormalizedSpeedAtGoal; }

    void SetStartsMoving(bool aStartsMoving) { Start.SetStartsMoving(aStartsMoving); }

    const BSPathingGoal& QGoal() const { return Goal; }

    BSPathingStart Start;  // 10
    BSPathingGoal Goal;    // 48
    uint8_t unknown098[0xA8];
};

// src: PDB 1.10.155 (base)
class PathingRequest : public BSPathingRequest
{
};

// src: PDB 1.10.155 (base, the constructor)
class BSActorPathingMessageQueue : public BSIntrusiveRefCounted
{
public:
    BSActorPathingMessageQueue();

    uint8_t unknown004[0x34];
};

// src: PDB 1.10.155 (QInstance, BuildPath)
class BSPathManager
{
public:
    static BSPathManager* QInstance();

    bool BuildPath(const BSTSmartPointer<BSPathingRequest>&, const BSTSmartPointer<BSActorPathingMessageQueue>&, bool);
};

class Pathing;

// pinstanceS (src: PDB 1.10.155), QInstancePtr's local: the pathing singleton; the shared map does not name it
extern Pathing* DAT_1458cd038;

// src: PDB 1.10.155 (the singleton templates, QInstance and QInstancePtr); the template has one instance here, so
// QInstancePtr's zero-initialized local is read through its placeholder
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

// src: PDB 1.10.155 (class template BSTSDMTraits)
template <class T, class Op>
struct BSTSDMTraits
{
};

// src: PDB 1.10.155 (class template BSTSingletonSDMBase)
template <class Traits>
struct BSTSingletonSDMBase;

template <class T, class Op>
struct BSTSingletonSDMBase<BSTSDMTraits<T, Op> > : public BSTSDMTraits<T, Op>, private Op
{
    static T& QInstance() { return *QInstancePtr(); }

    // The function-local static of QInstancePtr, which the game inlines here, read through its placeholder because the
    // checker binds only placeholders; it is zero-initialized, so there is no guard or registration to write.
    static T*& QInstancePtr() { return DAT_1458cd038; }
};

// src: PDB 1.10.155 (class template BSTSingletonSDM)
template <class T, template <class> class Op>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Op<T> > >
{
};

// src: PDB 1.10.155 (base, MakePathingLocation)
class Pathing : public BSTSingletonSDM<Pathing, BSTSingletonSDMOpStaticBuffer>
{
public:
    BSPathingLocation MakePathingLocation(const TESObjectREFR*);
};

// src: PDB 1.10.155 (GetCurrentReference, GetFutureReference)
class PatrolActorPackageData
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentReference();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetFutureReference(unsigned int, bool);
};

// src: PDB 1.10.155 (the virtual destructor)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
};

class BGSProcedurePatrol;

// src: PDB 1.10.155 (members, GetPatrolPointRadius); the procedure reads its protected radius
class BGSProcedurePatrolExecState : public IProcedureTreeExecState
{
    friend class BGSProcedurePatrol;

public:
    uint8_t unknown008[0x8];
    PatrolActorPackageData* pPatrolData;  // 10
    uint8_t unknown018[0x30];
    BSTSmartPointer<PathingRequest> spPathRequest;                     // 48
    BSTSmartPointer<PathingRequest> spNextPathRequest;                 // 50
    uint8_t unknown058[0x8];
    BSTSmartPointer<PathingRequest> spToOneAheadMarkerPathRequest;     // 60
    BSTSmartPointer<PathingRequest> spOneToTwoAheadMarkerPathRequest;  // 68
    BSTSmartPointer<BSActorPathingMessageQueue> spBuildingNextPathQueue;  // 70
    uint8_t unknown078[0x8];

protected:
    float GetPatrolPointRadius() const;
};

// src: PDB 1.10.155 (ShouldPathThroughReference, BuildAppropriatePathingRequest, CreateQueueAndBuildPathToNext-
// AndPathToFuture)
class BGSProcedurePatrol
{
protected:
    bool ShouldPathThroughReference(BGSProcessContext&, const TESObjectREFR&) const;
    void BuildAppropriatePathingRequest(const BGSProcessContext&, const TESObjectREFR&, float, BSTSmartPointer<PathingRequest>&) const;
    void CreateQueueAndBuildPathToNextAndPathToFuture(BGSProcessContext& arContext, const bool abPathRepeatableC) const;
};

// src: PC_PDB_2019 0x1406ee810
void BGSProcedurePatrol::CreateQueueAndBuildPathToNextAndPathToFuture(BGSProcessContext& arContext, const bool abPathRepeatableC) const
{
    AutoMemContext memContext(MC_NM_PATH, false, __FILE__, __LINE__);

    BGSProcedurePatrolExecState& rExecState = static_cast<BGSProcedurePatrolExecState&>(arContext.QExecState());  // Q14: the patrol exec state cast once, kept for the bytes (the PDB lists no such local; the cast at each use, or the reference declared after the flying test, makes the target DIFFER)

    if (arContext.QActor().GetFlying())
        return;

    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spcurrentRef(rExecState.pPatrolData->GetCurrentReference());
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sponeRefAhead(rExecState.pPatrolData->GetFutureReference(1, abPathRepeatableC));
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptwoRefAhead(rExecState.pPatrolData->GetFutureReference(2, abPathRepeatableC));

    if (spcurrentRef && sponeRefAhead)
    {
        if (sptwoRefAhead && ShouldPathThroughReference(arContext, *sponeRefAhead))
        {
            // a path to the next marker, and one from it to the marker after it
            rExecState.spBuildingNextPathQueue = new BSActorPathingMessageQueue;

            BuildAppropriatePathingRequest(arContext, *sponeRefAhead, rExecState.GetPatrolPointRadius(), rExecState.spToOneAheadMarkerPathRequest);
            rExecState.spToOneAheadMarkerPathRequest->SetOrigin(Pathing::QInstance().MakePathingLocation(spcurrentRef));
            if (rExecState.spPathRequest != 0)
            {
                // leave the current marker the way the present path arrives at it
                const BSPathingGoal& rGoal = rExecState.spPathRequest->QGoal();  // Q14: the present path's goal, kept for the bytes (the PDB lists no such local; QGoal() written out at its uses makes the target DIFFER)
                float fHeading = rGoal.GetZAngle(rGoal.QLocation().Location, spcurrentRef->GetAngleOnReference().z);  // Q14: the heading toward the current marker, kept for the bytes (the PDB lists no such local; written out at its use makes the target DIFFER)
                rExecState.spToOneAheadMarkerPathRequest->SetInitialPathHeading(fHeading);
            }
            BSPathManager::QInstance()->BuildPath(rExecState.spToOneAheadMarkerPathRequest.GetPtr(), rExecState.spBuildingNextPathQueue, true);

            BuildAppropriatePathingRequest(arContext, *sptwoRefAhead, rExecState.GetPatrolPointRadius(), rExecState.spOneToTwoAheadMarkerPathRequest);
            rExecState.spOneToTwoAheadMarkerPathRequest->SetOrigin(Pathing::QInstance().MakePathingLocation(sponeRefAhead));
            BSPathManager::QInstance()->BuildPath(rExecState.spOneToTwoAheadMarkerPathRequest.GetPtr(), rExecState.spBuildingNextPathQueue, true);
        }
        else if (rExecState.spPathRequest != 0 && ShouldPathThroughReference(arContext, *spcurrentRef))
        {
            // one path from the current marker to the next, carrying on the present path's heading and speed
            rExecState.spBuildingNextPathQueue = new BSActorPathingMessageQueue;

            BuildAppropriatePathingRequest(arContext, *sponeRefAhead, rExecState.GetPatrolPointRadius(), rExecState.spNextPathRequest);
            rExecState.spNextPathRequest->SetOrigin(Pathing::QInstance().MakePathingLocation(spcurrentRef));
            const BSPathingGoal& rGoal = rExecState.spPathRequest->QGoal();  // Q14: the present path's goal, kept for the bytes (the PDB lists no such local; QGoal() written out at its uses makes the target DIFFER)
            float fHeading = rGoal.GetZAngle(rGoal.QLocation().Location, spcurrentRef->GetAngleOnReference().z);  // Q14: the heading toward the current marker, kept for the bytes (the PDB lists no such local; written out at its use makes the target DIFFER)
            rExecState.spNextPathRequest->SetInitialPathHeading(fHeading);
            rExecState.spNextPathRequest->SetGoalAngleToFace(sponeRefAhead->GetAngleOnReference().z);
            rExecState.spNextPathRequest->SetNormalizedSpeedAtGoal(0.0f);
            rExecState.spNextPathRequest->SetStartsMoving(0.0f < rExecState.spPathRequest->QNormalizedSpeedAtGoal());
            BSPathManager::QInstance()->BuildPath(rExecState.spNextPathRequest.GetPtr(), rExecState.spBuildingNextPathQueue, true);
        }
    }
}
}   // namespace f4m_1406ee810
