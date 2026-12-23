// src/f4staging/f4blk_142500000_5_f5_mbstarrayheap-nipoint3a.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSReadWriteLock.h"
#include "NiPoint3A.h"
#include <intrin.h>
#include <math.h>

// @f4 0x1425051d0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace f4m_1425051d0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

class BSNavmeshInfo;
class BSPathingCell;
class PathIdleData;
class NiNode;

// src: PC_PDB_2019 BSIntrusiveRefCounted
struct BSIntrusiveRefCounted
{
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 BSTSmartPointerIntrusiveRefCount
template <class T> struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRef();
        return apObject;
    }
    static void Release(T* apObject);
};

template <class T> void BSTSmartPointerIntrusiveRefCount<T>::Release(T* apObject)
{
    if (apObject->DecRef() == 0)
        delete apObject;
}

// src: PC_PDB_2019 BSTSmartPointer
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
  public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pPtr(arRhs.pPtr) { RefManager<T>::Acquire(arRhs.pPtr); }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager<T>::Release(pObject);
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arRhs);

    void reset()
    {
        if (pPtr)
        {
            T* pOld = pPtr;
            pPtr = 0;
            RefManager<T>::Release(pOld);
        }
    }

    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
    bool operator!=(const BSTSmartPointer& arRhs) const { return pPtr != arRhs.pPtr; }

    T* pPtr;
};

template <class T, template <class> class RefManager>
const BSTSmartPointer<T, RefManager>& BSTSmartPointer<T, RefManager>::operator=(const BSTSmartPointer& arRhs)
{
    // Q14: the new pointer is read first, as in the game's out-of-line copy of this assignment
    T* pNew = arRhs.pPtr;
    if (pNew != pPtr)
    {
        T* pOld = pPtr;
        pPtr = RefManager<T>::Acquire(pNew);
        if (pOld)
            RefManager<T>::Release(pOld);
    }
    return *this;
}

// src: PC_PDB_2019 BSTArray (only the members used here)
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
  public:
    unsigned int QSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }
};

// src: PC_PDB_2019 BSTSmallArrayHeapAllocatorCore
class BSTSmallArrayHeapAllocatorCore
{
  public:
    void* QBuffer() { return uiUsingInternalBuffer ? static_cast<void*>(Buffer.InternalA) : Buffer.pExternal; }
    const void* QBuffer() const
    {
        return uiUsingInternalBuffer ? static_cast<const void*>(Buffer.InternalA) : Buffer.pExternal;
    }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PC_PDB_2019 BSTSmallArrayHeapAllocator
template <unsigned int N> class BSTSmallArrayHeapAllocator
{
  public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char BufferSpaceExtension[N + 8];
    } ExtendedBuffer;
};

// src: PC_PDB_2019 BSPathingLocation
class BSPathingLocation
{
  public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

// One node of a built path: where it is and the navmesh triangle it lies on.
class BSPathingNode
{
  public:
    BSPathingLocation Location;
    const void* pTriangle;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
};

// src: PC_PDB_2019 BSVirtualPathingNode
class BSVirtualPathingNode
{
  public:
    BSPathingLocation Location;
};

// src: PC_PDB_2019 BSPathingSolution
class BSPathingSolution : public BSIntrusiveRefCounted
{
  public:
    // FindClosestPointOnPathXY: the nearest point of the path to a location, seen from above
    bool FUN_14249e350(const NiPoint3& arLocation, float afStartParameter, float& arfParameter, NiPoint3A& arPoint) const;

    BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

// The movement parameters a pathing request carries.
class MovementParameters : public BSIntrusiveRefCounted
{
  public:
    virtual ~MovementParameters();
    virtual float GetNormalizedSpeed() const;
};

class BSPathingLockData;

// src: PC_PDB_2019 BSPathingStart
class BSPathingStart
{
  public:
    BSPathingLocation Location;
    float Tangent;
};

// src: PC_PDB_2019 BSPathingGoal
class BSPathingGoal
{
  public:
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// src: PC_PDB_2019 BSPathingRestrictions
class BSPathingRestrictions
{
  public:
    void* pRestrictions[3];
};

// src: PC_PDB_2019 BSPathingSearchParameters
class BSPathingSearchParameters
{
  public:
    float fMaxDistance;
    float fMaxCost;
    void* pParameters;
};

// src: PC_PDB_2019 BSPathingActorAttributes
class BSPathingActorAttributes
{
  public:
    float fRadius;
    float fHeight;
    float fFloatHeight;
    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spLockData;
    unsigned int uiData;
    unsigned char ucTraversalFlags;
};

// src: PC_PDB_2019 BSPathingRequest
class BSPathingRequest : public BSIntrusiveRefCounted
{
  public:
    virtual ~BSPathingRequest();

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    unsigned __int64 unkE0;
    unsigned __int64 unkE8;
    unsigned __int64 unkF0;
    unsigned __int64 unkF8;
    BSTSmartPointer<MovementParameters, BSTSmartPointerIntrusiveRefCount> spMovementParameters;
};

class PathIdleData : public BSIntrusiveRefCounted
{
};

// Q14: these two are out of line in the game (calls in the bytes), so they are declared here without a body
template <> void BSTSmartPointerIntrusiveRefCount<PathIdleData>::Release(PathIdleData* apObject);
template <>
const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>&
BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>::operator=(const BSTSmartPointer& arRhs);

// The write lock held for a scope.
class BSAutoWriteLock
{
  public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

class IMovementControllerInterface
{
  public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void GetMovementParameters(BSTSmartPointer<MovementParameters, BSTSmartPointerIntrusiveRefCount>& arspParameters) const;
};

class IMovementFormIDObject
{
  public:
    virtual ~IMovementFormIDObject();
    virtual void unk08();
    virtual void unk10();
    virtual void GetLocation(NiPoint3& arLocation) const;
};

class IMovementFormIDManager
{
  public:
    virtual ~IMovementFormIDManager();
    virtual IMovementFormIDObject* GetObjectFromFormID(unsigned int auiFormID);
};
extern IMovementFormIDManager* DAT_145ad27f8;

class IMovementInterface;
class IMovementPlayIdleControl
{
  public:
    virtual ~IMovementPlayIdleControl();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void StopIdle();
};

struct BSFixedString;
extern const BSFixedString DAT_146594690;

class IMovementControllerRegisterInterface
{
  public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void unk08();
    virtual void unk10();
    virtual IMovementPlayIdleControl* QueryInterface(const BSFixedString& arName);
};

class MovementAgent
{
  public:
    virtual ~MovementAgent();
    unsigned __int64 unk08;
    IMovementControllerInterface* pMovementController;
};

class IMovementPlannerAgent
{
  public:
    virtual ~IMovementPlannerAgent();
};

class IMovementPathManagerAgent
{
  public:
    virtual ~IMovementPathManagerAgent();
    virtual void unk08();
    virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest,
                            const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution) = 0;
};

class IMovementQueryPathFollowing
{
  public:
    virtual ~IMovementQueryPathFollowing();
};

class IMovementSetPathFollowing
{
  public:
    virtual ~IMovementSetPathFollowing();
};

class IMovementPlayIdleResult
{
  public:
    virtual ~IMovementPlayIdleResult();
};

class IMovementHandlerAgent
{
  public:
    virtual ~IMovementHandlerAgent();
};

class IMovementTweenerAgent
{
  public:
    virtual ~IMovementTweenerAgent();
};

struct PathFollowerStatePlayIdle
{
    void* vtable;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
};

struct PathFollowerStateTurnToAngle
{
    void* vtable;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
};

struct PathFollowerStateFollowPathToParameter
{
    void* vtable;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
};

struct PathFollowerStateKeepLastDirection
{
    void* vtable;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
};

struct PathFollowerStateShortcut
{
    void* vtable;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
};

struct CheckParameterReachedFunctor
{
    void* vtable;
    unsigned __int64 unk08;
};

struct CheckGoalReachedFunctor
{
    void* vtable;
    unsigned __int64 unk08;
};

struct CheckStoppedMovingFunctor
{
    void* vtable;
};

struct MovementTweenerAgentOutputData
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
};

class IPathFollowerState;

class MovementAgentPathFollowerStandard : public MovementAgent,
                                          public IMovementPlannerAgent,
                                          public IMovementPathManagerAgent,
                                          public IMovementQueryPathFollowing,
                                          public IMovementSetPathFollowing,
                                          public IMovementPlayIdleResult,
                                          public IMovementHandlerAgent,
                                          public IMovementTweenerAgent
{
  public:
    enum PATH_FOLLOWER_STATE
    {
        PFS_FOLLOW_PATH = 1,
        PFS_PLAY_IDLE = 2,
        PFS_PLAY_IDLE_TURN = 6,
        PFS_NO_PATH = 11,
        PFS_PLAY_IDLE_START = 13,
        PFS_PLAY_IDLE_END = 14
    };
    enum CANNED_TURN_STATE
    {
        CTS_NONE = 0
    };

    virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest,
                            const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution);

  private:
    void ResetLastMovementEuler();
    float ComputePointOnGoalRadiusParameter() const;
    void SetNextActionParameter();
    float GetCurrentNormalizedSpeedAtGoal() const;
    // Q14: an inline helper with its own this; its read of spPath is not merged with the earlier ones
    void SetNextActionSpeed()
    {
        if (spPath && uiNextNodeWithAction < spPath->CurrentPathingNodes.QSize() - 1)
        {
            fNextActionSpeed = spRequest->spMovementParameters->GetNormalizedSpeed();
            bNextActionNormalized = true;
        }
        else
        {
            fNextActionSpeed = GetCurrentNormalizedSpeedAtGoal();
            bNextActionNormalized = true;
        }
    }

  public:
    PathFollowerStatePlayIdle PlayIdleState;
    PathFollowerStateTurnToAngle TurnToAngleState;
    PathFollowerStateFollowPathToParameter FollowPathToParameterState;
    PathFollowerStateKeepLastDirection KeepLastDirectionState;
    PathFollowerStateShortcut ShortcutState;
    CheckParameterReachedFunctor ParameterReachedFunctor;
    CheckGoalReachedFunctor GoalReachedFunctor;
    CheckStoppedMovingFunctor StoppedMovingFunctor;
    MovementTweenerAgentOutputData TweenerOutput;
    NiPoint3A LastMovementEuler;
    NiPoint3A LastPointOnPath;
    float fLastParameter;
    unsigned int MyID;
    IMovementControllerRegisterInterface* pRegisterInterface;
    BSReadWriteLock Lock;
    PATH_FOLLOWER_STATE eState;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    BSTSmartPointer<PathIdleData, BSTSmartPointerIntrusiveRefCount> spStoredIdle;
    NiNode* spPathDebugGeometry;
    NiNode* spCurrentStateDebugGeometry;
    IPathFollowerState* pCurrentState;
    float fPointOnRadiusParameter;
    float fNextActionParameter;
    float fNextActionSpeed;
    unsigned int uiNextNodeWithAction;
    unsigned int uiPathWaitForUpdateFrameCount;
    CANNED_TURN_STATE eCannedTurnState;
    bool bNextActionNormalized;
};

// src: PC_PDB_2019 0x1425051d0
void MovementAgentPathFollowerStandard::SetNewPath(
    const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest,
    const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution)
{
    BSAutoWriteLock locker(&Lock);
    if (aspSolution != spPath)
    {
        spRequest = aspRequest;
        spPath = aspSolution;

        if (!spRequest->spMovementParameters)
        {
            BSTSmartPointer<MovementParameters, BSTSmartPointerIntrusiveRefCount> spmovementParameters;
            pMovementController->GetMovementParameters(spmovementParameters);
            spRequest->spMovementParameters = spmovementParameters;
        }

        IMovementFormIDObject* pObject = DAT_145ad27f8->GetObjectFromFormID(MyID);
        NiPoint3 location;
        if (pObject)
        {
            pObject->GetLocation(location);
            spPath->FUN_14249e350(location, 0.0f, fLastParameter, LastPointOnPath);
        }
        else
        {
            fLastParameter = 0.0f;
            LastPointOnPath = spPath->VirtualPathingNodes[0].Location.Location;
        }

        if (eState == PFS_PLAY_IDLE || eState == PFS_PLAY_IDLE_TURN || eState == PFS_PLAY_IDLE_START ||
            eState == PFS_PLAY_IDLE_END)
        {
            if (pRegisterInterface)
            {
                IMovementPlayIdleControl* pControl = pRegisterInterface->QueryInterface(DAT_146594690);
                if (pControl)
                    pControl->StopIdle();
            }
        }

        spStoredIdle.reset();

        if (spPath->CurrentPathingNodes.QSize())
        {
            eState = PFS_FOLLOW_PATH;
            pCurrentState = 0;
            ResetLastMovementEuler();
            fPointOnRadiusParameter = ComputePointOnGoalRadiusParameter();
            uiNextNodeWithAction = (unsigned int)fLastParameter;
            if (pObject && uiNextNodeWithAction < spPath->CurrentPathingNodes.QSize())
            {
                for (int i = uiNextNodeWithAction; i >= 0; --i)
                {
                    const BSPathingNode* pNode = &spPath->CurrentPathingNodes[i];
                    if (pNode && pNode->pTriangle &&
                        fabsf(pNode->Location.Location.x - location.x) < spRequest->ActorAttributes.fRadius &&
                        fabsf(pNode->Location.Location.y - location.y) < spRequest->ActorAttributes.fRadius)
                    {
                        uiNextNodeWithAction = i - 1;
                    }
                }
            }
            SetNextActionParameter();
            SetNextActionSpeed();
        }
        else
        {
            eState = PFS_NO_PATH;
        }
    }
}
}   // namespace f4m_1425051d0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
