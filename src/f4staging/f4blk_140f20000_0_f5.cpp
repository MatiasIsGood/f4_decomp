// src/f4staging/f4blk_140f20000_0_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include "IMovementInterface.h"

// @f4 0x140f20350
namespace f4m_140f20350 {
// src: PC_PDB_2019 0x140f20350
// src: fnv_decomp src/fallout/ai/movement/actormover.cpp:491 ActorMover::RequestRotateActor

class Actor;

class BSNavmeshInfo;
class BSPathingAvoidNodeArray;
class BSPathingLockData;
class BSPathingSolution;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSTArrayHeapAllocator;
class IDebugText;
class IMovementParameters;
class Pathing;
template<class T0, class T1> class BSTArray;

extern BSFixedString DAT_146594838; // IMovementQueryPathingState
extern BSFixedString DAT_146594830; // IMovementSetGoal
extern const float DAT_142c9bdc0;   // FLT_MIN
extern const float DAT_143797eac;   // DEG_TO_RAD
extern const float DAT_14371c308;   // 5.0f
extern Pathing* DAT_1458cd038;      // Pathing::pinstanceS
extern const NiPoint3 DAT_1438487e0; // FLT_MAX, FLT_MAX, FLT_MAX

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObj)
    {
        if (apObj)
            _InterlockedIncrement(reinterpret_cast<long*>(&apObj->uiRefCount));
    }

    static void Release(T* apObj)
    {
        if (apObj && _InterlockedDecrement(reinterpret_cast<long*>(&apObj->uiRefCount)) == 0)
            delete apObj;
    }
};

// src: PC_PDB_2019 BSTSmartPointer
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        RefManager<T>::Acquire(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager<T>::Acquire(arOther.pPtr);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : pPtr(arOther.pPtr)
    {
        RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        RefManager<T>::Release(pPtr);
    }
    T* Get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return Get() != 0; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 BSPathingLocation (private for dtor and operator=)
class BSPathingLocation
{
public:
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arOther);
    void SetKeepClientData(const BSPathingLocation& arOther)
    {
        unsigned char ucClientData = uiClientData;
        *this = arOther;
        uiClientData = ucClientData;
    }

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

struct BSPathingFaceTarget
{
    enum FACE_TARGET_TYPE
    {
        FACE_TARGET_NONE = 0,
        FACE_TARGET_ANGLE = 1,
        FACE_TARGET_POINT = 2,
        FACE_TARGET_POINT_HEADING = 3
    };

    BSPathingFaceTarget(FACE_TARGET_TYPE aeType, const NiPoint3& arPoint, float afAngle, float afAngleToleranceCCW, float afAngleToleranceCW)
        : eType(aeType), Point(arPoint), fAngle(afAngle), fAngleToleranceCCW(afAngleToleranceCCW), fAngleToleranceCW(afAngleToleranceCW)
    {
    }

    FACE_TARGET_TYPE eType;
    NiPoint3 Point;
    float fAngle;
    float fAngleToleranceCCW;
    float fAngleToleranceCW;
};

// src: PC_PDB_2019 BSPathingGoal
class BSPathingGoal
{
public:
    void SetFaceTarget(const BSPathingFaceTarget& arTarget);
    void SetLocation(const BSPathingLocation& arLocation)
    {
        unsigned char ucClientData = Location.uiClientData;
        Location = arLocation;
        Location.uiClientData = ucClientData;
    }

    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

class BSPathingStart
{
public:
    BSPathingLocation Location;
    float Tangent;
};

class BSPathingSearchAreaRestrictions
{
public:
    NiPoint3 Center;
    float fRadius;
};

class BSPathingRestrictions
{
public:
    BSPathingAvoidNodeArray* spAvoidNodeArray;
    BSPathingSearchAreaRestrictions AreaRestrictions;
};

class BSPathingSearchParameters
{
public:
    float fPreferredCostFactor;
    float fTangentSmoothingFactor;
    unsigned short uiRetryCount;
    unsigned short uiFlags;
};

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

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    static unsigned int GetClassType();
    virtual void CopyTo(BSPathingRequest* apDest) const;
    virtual void Write(BSPathingStreamWrite& arStream) const;
    virtual void Read(BSPathingStreamRead& arStream);
    virtual void CheckValid() const;
    virtual void PrintDebugText(IDebugText* apDebugText) const;
    virtual bool UpdateRequest();

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    void* ActorAvoidanceParameters[4];
    BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> spDefaultParameters;
    unsigned int MeanderSettings[5];
    void* OptionalStartArray[3];
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
    unsigned char pad_013b[5];
};

class PathingRequest : public BSPathingRequest
{
};

class PathingRequestRotate : public PathingRequest
{
public:
    PathingRequestRotate();
};

class IMovementQueryPathingState : public IMovementInterface
{
public:
    enum REQUEST_QUERY_RESULT
    {
        REQUEST_QUERY_FALSE = 0,
        REQUEST_QUERY_TRUE = 1,
        REQUEST_QUERY_DONT_KNOW = 2
    };

    virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual bool GetCurrentPath(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual REQUEST_QUERY_RESULT DidRequestComplete(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&) = 0;
};

class IMovementSetGoal : public IMovementInterface
{
public:
    virtual bool SetGoal(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&) = 0;
};

class MovementControllerAI : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementControllerAI();
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface&);
    // non-const before const so VC2012 places non-const at slot 3 (+0x18)
    virtual IMovementInterface* GetInterface(const BSFixedString&);
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const;
};

class MovementControllerNPC : public MovementControllerAI
{
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const Actor* apActor);
};

// src: PC_PDB_2019 TESRace
struct RACE_DATA_View
{
    unsigned char pad0[0x54];
    float fAngleTolerance;
};

class TESRaceView
{
public:
    unsigned char pad0[0x180];
    RACE_DATA_View Data;
};

class ActorRaceVtableView
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84();
    virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94();
    virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114();
    virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124();
    virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129();
    virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134();
    virtual void v135(); virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143(); virtual void v144();
    virtual TESRaceView* GetRace();
};

const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& FUN_140dadbf0(const Actor* apActor);
unsigned char FUN_140d71b70(const Actor* apActor);

// src: PC_PDB_2019 0x140f20350
class ActorMover
{
public:
    virtual ~ActorMover();
    bool RequestRotateActor(float afTargetAngle, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest, float afAngleTolerance);

    Actor* pActor;
};

bool ActorMover::RequestRotateActor(float afTargetAngle, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest, float afAngleTolerance)
{
    bool bComplete = true;
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> spController(FUN_140dadbf0(pActor));
    if (spController)
    {
        IMovementQueryPathingState* pQueryPathingState = static_cast<IMovementQueryPathingState*>(spController->GetInterface(DAT_146594838));
        if (pQueryPathingState)
        {
            BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spcurrentRequest;
            pQueryPathingState->GetCurrentRequest(spcurrentRequest);
            if (spcurrentRequest && spcurrentRequest == arRequest)
            {
                bComplete = (pQueryPathingState->DidRequestComplete(arRequest) == IMovementQueryPathingState::REQUEST_QUERY_TRUE);
            }
            else
            {
                bComplete = false;
                IMovementSetGoal* pSetGoal = static_cast<IMovementSetGoal*>(spController->GetInterface(DAT_146594830));
                if (pSetGoal)
                {
                    if (afAngleTolerance == DAT_142c9bdc0)
                    {
                        afAngleTolerance = reinterpret_cast<ActorRaceVtableView*>(pActor)->GetRace()
                            ? DAT_143797eac * reinterpret_cast<ActorRaceVtableView*>(pActor)->GetRace()->Data.fAngleTolerance
                            : DAT_14371c308;
                    }
                    BSTSmartPointer<PathingRequestRotate, BSTSmartPointerIntrusiveRefCount> spRotateRequest(new PathingRequestRotate());
                    spRotateRequest->ActorAttributes.ucTraversalFlags = FUN_140d71b70(pActor);
                    spRotateRequest->Start.Location.SetKeepClientData(DAT_1458cd038->MakePathingLocation(pActor));
                    spRotateRequest->Goal.SetLocation(DAT_1458cd038->MakePathingLocation(pActor));
                    BSPathingFaceTarget faceTarget(
                        BSPathingFaceTarget::FACE_TARGET_ANGLE,
                        DAT_1438487e0,
                        afTargetAngle,
                        afAngleTolerance,
                        afAngleTolerance);
                    spRotateRequest->Goal.SetFaceTarget(faceTarget);
                    pSetGoal->SetGoal(spRotateRequest);
                }
            }
        }
    }
    return !bComplete;
}
}   // namespace f4m_140f20350

// @f4 0x140f20650
namespace f4m_140f20650 {
// src: PC_PDB_2019 0x140f20650
// src: fnv_decomp src/fallout/ai/movement/actormover.cpp:491 ActorMover::RequestRotateActor

class Actor;
class BSNavmeshInfo;
class BSPathingAvoidNodeArray;
class BSPathingLockData;
class BSPathingSolution;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSTArrayHeapAllocator;
class IDebugText;
class IMovementParameters;
class Pathing;
template<class T0, class T1> class BSTArray;

extern BSFixedString DAT_146594838; // IMovementQueryPathingState
extern BSFixedString DAT_146594830; // IMovementSetGoal
extern const float DAT_142c9bdc0;   // FLT_MIN
extern const float DAT_143797eac;   // DEG_TO_RAD
extern const float DAT_14371c308;   // 5.0f
extern Pathing* DAT_1458cd038;      // Pathing::pinstanceS

void* AllocateDefaultAlignedBytes(size_t uiSize);

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObj)
    {
        if (apObj)
            _InterlockedIncrement(reinterpret_cast<long*>(&apObj->uiRefCount));
    }

    static void Release(T* apObj)
    {
        if (apObj && _InterlockedDecrement(reinterpret_cast<long*>(&apObj->uiRefCount)) == 0)
            delete apObj;
    }
};

// src: PC_PDB_2019 BSTSmartPointer
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        RefManager<T>::Acquire(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager<T>::Acquire(arOther.pPtr);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : pPtr(arOther.pPtr)
    {
        RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        RefManager<T>::Release(pPtr);
    }
    T* Get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return Get() != 0; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 BSPathingLocation (private for dtor and operator=)
class BSPathingLocation
{
public:
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arOther);
    void SetKeepClientData(const BSPathingLocation& arOther)
    {
        unsigned char ucClientData = uiClientData;
        *this = arOther;
        uiClientData = ucClientData;
    }

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

struct BSPathingFaceTarget
{
    enum FACE_TARGET_TYPE
    {
        FACE_TARGET_NONE = 0,
        FACE_TARGET_ANGLE = 1,
        FACE_TARGET_POINT = 2,
        FACE_TARGET_POINT_HEADING = 3
    };

    BSPathingFaceTarget(FACE_TARGET_TYPE aeType, const NiPoint3& arPoint, float afAngle, float afAngleToleranceCCW, float afAngleToleranceCW)
        : eType(aeType), Point(arPoint), fAngle(afAngle), fAngleToleranceCCW(afAngleToleranceCCW), fAngleToleranceCW(afAngleToleranceCW)
    {
    }

    FACE_TARGET_TYPE eType;
    NiPoint3 Point;
    float fAngle;
    float fAngleToleranceCCW;
    float fAngleToleranceCW;
};

// src: PC_PDB_2019 BSPathingGoal
class BSPathingGoal
{
public:
    void SetFaceTarget(const BSPathingFaceTarget& arTarget);
    void SetLocation(const BSPathingLocation& arLocation)
    {
        unsigned char ucClientData = Location.uiClientData;
        Location = arLocation;
        Location.uiClientData = ucClientData;
    }

    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

class BSPathingStart
{
public:
    BSPathingLocation Location;
    float Tangent;
};

class BSPathingSearchAreaRestrictions
{
public:
    NiPoint3 Center;
    float fRadius;
};

class BSPathingRestrictions
{
public:
    BSPathingAvoidNodeArray* spAvoidNodeArray;
    BSPathingSearchAreaRestrictions AreaRestrictions;
};

class BSPathingSearchParameters
{
public:
    float fPreferredCostFactor;
    float fTangentSmoothingFactor;
    unsigned short uiRetryCount;
    unsigned short uiFlags;
};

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

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    static unsigned int GetClassType();
    virtual void CopyTo(BSPathingRequest* apDest) const;
    virtual void Write(BSPathingStreamWrite& arStream) const;
    virtual void Read(BSPathingStreamRead& arStream);
    virtual void CheckValid() const;
    virtual void PrintDebugText(IDebugText* apDebugText) const;
    virtual bool UpdateRequest();

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    void* ActorAvoidanceParameters[4];
    BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> spDefaultParameters;
    unsigned int MeanderSettings[5];
    void* OptionalStartArray[3];
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
    unsigned char pad_013b[5];
};

class PathingRequest : public BSPathingRequest
{
};

class PathingRequestRotate : public PathingRequest
{
public:
    static void* operator new(size_t uiSize) { return AllocateDefaultAlignedBytes(uiSize); }
    PathingRequestRotate();
};

class IMovementQueryPathingState : public IMovementInterface
{
public:
    enum REQUEST_QUERY_RESULT
    {
        REQUEST_QUERY_FALSE = 0,
        REQUEST_QUERY_TRUE = 1,
        REQUEST_QUERY_DONT_KNOW = 2
    };

    virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual bool GetCurrentPath(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual REQUEST_QUERY_RESULT DidRequestComplete(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&) = 0;
};

class IMovementSetGoal : public IMovementInterface
{
public:
    virtual bool SetGoal(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&) = 0;
};

class MovementControllerAI : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementControllerAI();
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface&);
    // non-const before const so VC2012 places non-const at slot 3 (+0x18)
    virtual IMovementInterface* GetInterface(const BSFixedString&);
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const;
};

class MovementControllerNPC : public MovementControllerAI
{
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const Actor* apActor);
};

// src: PC_PDB_2019 TESRace
struct RACE_DATA_View
{
    unsigned char pad0[0x54];
    float fAngleTolerance;
};

class TESRaceView
{
public:
    unsigned char pad0[0x180];
    RACE_DATA_View Data;
};

class Actor
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84();
    virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94();
    virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114();
    virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124();
    virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129();
    virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134();
    virtual void v135(); virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143(); virtual void v144();
    virtual TESRaceView* GetVisualsRace();

    unsigned char pad_008[0x128];
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;

    bool IsFlying() const
    {
        unsigned int uiFlyState = nFlyState;
        return uiFlyState != 0 && uiFlyState != 5;
    }

    unsigned char GetTraversalFlags() const;
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
};

// src: PC_PDB_2019 0x140f20650
class ActorMover
{
public:
    virtual ~ActorMover();
    bool RequestRotateActor(NiPoint3 aTargetPoint, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest, float afAngleTolerance);

    Actor* pActor;
};

bool ActorMover::RequestRotateActor(NiPoint3 aTargetPoint, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest, float afAngleTolerance)
{
    bool bComplete = true;
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> spController(pActor->QMovementControllerNPC());
    if (spController)
    {
        IMovementQueryPathingState* pQueryPathingState = static_cast<IMovementQueryPathingState*>(spController->GetInterface(DAT_146594838));
        if (pQueryPathingState)
        {
            BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spcurrentRequest;
            pQueryPathingState->GetCurrentRequest(spcurrentRequest);
            if (spcurrentRequest && spcurrentRequest == arRequest)
            {
                bComplete = (pQueryPathingState->DidRequestComplete(arRequest) == IMovementQueryPathingState::REQUEST_QUERY_TRUE);
            }
            else
            {
                bComplete = false;
                IMovementSetGoal* pSetGoal = static_cast<IMovementSetGoal*>(spController->GetInterface(DAT_146594830));
                if (pSetGoal)
                {
                    if (afAngleTolerance == DAT_142c9bdc0)
                    {
                        afAngleTolerance = pActor->GetVisualsRace()
                            ? DAT_143797eac * pActor->GetVisualsRace()->Data.fAngleTolerance
                            : DAT_14371c308;
                    }
                    BSTSmartPointer<PathingRequestRotate, BSTSmartPointerIntrusiveRefCount> spRotateRequest(new PathingRequestRotate());
                    spRotateRequest->ActorAttributes.ucTraversalFlags = pActor->GetTraversalFlags();
                    spRotateRequest->Start.Location.SetKeepClientData(DAT_1458cd038->MakePathingLocation(pActor));
                    spRotateRequest->Goal.SetLocation(DAT_1458cd038->MakePathingLocation(pActor));
                    BSPathingFaceTarget faceTarget(
                        pActor->IsFlying() ? BSPathingFaceTarget::FACE_TARGET_POINT_HEADING : BSPathingFaceTarget::FACE_TARGET_POINT,
                        aTargetPoint,
                        0.0f,
                        afAngleTolerance,
                        afAngleTolerance);
                    spRotateRequest->Goal.SetFaceTarget(faceTarget);
                    pSetGoal->SetGoal(spRotateRequest);
                }
            }
        }
    }
    return !bComplete;
}
}   // namespace f4m_140f20650
