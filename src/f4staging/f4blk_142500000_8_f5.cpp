// src/f4staging/f4blk_142500000_8_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x142508470
namespace f4m_142508470 {
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }
    NiPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
};

class __declspec(align(16)) NiPoint4
{
public:
    float x, y, z, w;
};

extern const __m128 DAT_145c08db0; // identity row 0
extern const __m128 DAT_145c08dc0; // identity row 1
extern const __m128 DAT_145c08dd0; // identity row 2

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];

    NiMatrix3()
    {
        _mm_store_ps(&m_pEntry[0].x, DAT_145c08db0);
        _mm_store_ps(&m_pEntry[1].x, DAT_145c08dc0);
        _mm_store_ps(&m_pEntry[2].x, DAT_145c08dd0);
    }
};

extern const __m128 DAT_145c08de0; // identity row 3

class NiTransform
{
public:
    NiMatrix3 m_Rotate;    // 0x00
    NiPoint3 m_Translate;  // 0x30
    float m_fScale;        // 0x3c

    NiTransform() : m_fScale(1.0f)
    {
        _mm_store_ps(&m_Translate.x, DAT_145c08de0);
    }

    // SIMD row form (the kept copy 0x14000a540 is scalar and does not give these bytes)
    NiPoint3A operator*(const NiPoint3& pt) const
    {
        __m128 point = _mm_load_ps(&pt.x);
        __m128 translate = _mm_load_ps(&m_Translate.x);
        __m128 result = _mm_add_ps(
            _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(point, point, _MM_SHUFFLE(1, 1, 1, 1)), _mm_load_ps(&m_Rotate.m_pEntry[1].x)),
                       _mm_mul_ps(_mm_shuffle_ps(point, point, _MM_SHUFFLE(0, 0, 0, 0)), _mm_load_ps(&m_Rotate.m_pEntry[0].x))),
            _mm_mul_ps(_mm_shuffle_ps(point, point, _MM_SHUFFLE(2, 2, 2, 2)), _mm_load_ps(&m_Rotate.m_pEntry[2].x)));
        result = _mm_add_ps(_mm_mul_ps(result, _mm_shuffle_ps(translate, translate, _MM_SHUFFLE(3, 3, 3, 3))), translate);
        NiPoint3A out;
        _mm_store_ps(&out.x, result);
        return out;
    }
};

struct IMovementInterface
{
    virtual ~IMovementInterface();
};

struct IMovementState : IMovementInterface
{
    virtual void UnknownVirtual08() const = 0;
    virtual void UnknownVirtual10() const = 0;
    virtual void DoGetLocation(NiPoint3& arRetLocation) const = 0;
    virtual void DoGetEulerAngles(NiPoint3& arRetEulerAngles) const = 0;
    void GetTransform(NiTransform& arTransform) const;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && pObject->DecRef() == 0)
            delete pObject;
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class IMovementPlayIdleResult
{
public:
    virtual ~IMovementPlayIdleResult();
    virtual void UnknownVirtual08();
    virtual void IncRef() const;
    virtual unsigned int DecRef() const;
};

class BSPathingRequest
{
public:
    unsigned char ucUnknown00[0x83];
    unsigned char ucFlags83; // 0x83
};

class BSPathingSolution
{
public:
    unsigned char ucUnknown00[0xa0];
    unsigned int uiNodeCount; // 0xa0
    bool FindTangentOnPath(float afParameter, NiPoint3& arTangent) const;
    bool ComputeLocationFromParameter(float afParameter, NiPoint3A& arLocation) const;
};

struct IdleResultMovementData
{
    NiPoint3A Location; // 0x00
    NiPoint3A Rotation; // 0x10
};

class MovementCorrection
{
public:
    unsigned char ucUnknown00[0x9c];
    void SetupCorrectionFixedDelta(const IdleResultMovementData& arIdleData, const NiPoint3& arDeltaLocation, const NiPoint3& arDeltaAngle);
};

class PathIdleData
{
public:
    unsigned int uiRefCount;                   // 0x000
    MovementCorrection Correction;             // 0x004
    IdleResultMovementData IdleData;           // 0x0a0
    unsigned char ucUnknownC0[0x50];
    NiPoint3A AltLocation;                     // 0x110
    unsigned char ucUnknown120[0x44];
    bool bUseAltLocation;                      // 0x164
    unsigned char ucUnknown165[0x1b];
    float fEndAngle;                           // 0x180
    bool bFaceGoalTarget;                      // 0x184
    bool bUseEndAngle;                         // 0x185
};

struct BSPathingFaceTarget
{
    unsigned int eType;          // 0x00
    NiPoint3 Point;              // 0x04
    float fAngleToleranceCCW;    // 0x10
    float fAngleToleranceCW;     // 0x14
    float fUnknown18;            // 0x18
    bool HasFaceTarget() const;
    void ComputeTargetAngle(const NiPoint3A& arLocation, const NiPoint3A& arEuler, const NiPoint3A& arGoalLocation,
                            const NiPoint3A& arGoalEuler, NiPoint3& arTargetAngle, bool abUseTolerance) const;
};

extern const float DAT_1438487e0;
extern const float DAT_1438487e4;
extern const float DAT_1438487e8;

namespace MovementUtils
{
    void WrapEulerAngleVector(NiPoint3A& arAngles);
}

float FUN_141b8f780(const NiPoint3& arPoint); // NiPoint3::GetZAngleFromVector

struct PathFollowerStateUpdateData;

class PathFollowerStatePlayIdle
{
public:
    void* pVtable; // 0x00
    unsigned char ucUnknown08[0x10];
    void Init(const PathFollowerStateUpdateData& arUpdateData, const BSTSmartPointer<PathIdleData>& aspIdleData,
              const BSTSmartPointer<IMovementPlayIdleResult>& aspPlayIdleResult);
};

class MovementAgent
{
public:
    virtual ~MovementAgent();
    void* pUnknown08;                // 0x08
    IMovementState* pMovementState;  // 0x10
};
struct IMovementPlannerAgent { virtual ~IMovementPlannerAgent(); };
struct IMovementPathManagerAgent { virtual ~IMovementPathManagerAgent(); };
struct IMovementQueryPathFollowing { virtual ~IMovementQueryPathFollowing(); };
struct IMovementSetPathFollowing { virtual ~IMovementSetPathFollowing(); };
struct IMovementHandlerAgent { virtual ~IMovementHandlerAgent(); };
struct IMovementTweenerAgent { virtual ~IMovementTweenerAgent(); };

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
    PathFollowerStatePlayIdle PlayIdleState;                // 0x50
    unsigned char ucUnknown68[0x1a8 - 0x68];
    int eState;                                             // 0x1a8
    BSTSmartPointer<BSPathingRequest> spRequest;            // 0x1b0
    BSTSmartPointer<BSPathingSolution> spPath;              // 0x1b8
    BSTSmartPointer<PathIdleData> spStoredIdle;             // 0x1c0
    void* spPathDebugGeometry;                              // 0x1c8
    void* spCurrentStateDebugGeometry;                      // 0x1d0
    PathFollowerStatePlayIdle* pCurrentState;               // 0x1d8
    float fPointOnRadiusParameter;                          // 0x1e0
    float fNextActionParameter;                             // 0x1e4
    float fNextActionSpeed;                                 // 0x1e8
    unsigned int uiNextNodeWithAction;                      // 0x1ec

    bool GetCurrentGoalFaceTarget(BSPathingFaceTarget& arFaceTarget) const;
    void StartPlayEndIdleState(const PathFollowerStateUpdateData& arUpdateData);
};

// src: PC_PDB_2019 0x142508470
void MovementAgentPathFollowerStandard::StartPlayEndIdleState(const PathFollowerStateUpdateData& arUpdateData)
{
    BSTSmartPointer<IMovementPlayIdleResult> spthisAsPlayIdleResult(this);

    if (spRequest.pPtr && spPath.pPtr) {
        NiPoint3A currentOrientation_WS;
        pMovementState->DoGetEulerAngles(currentOrientation_WS);
        NiTransform actorTransform;
        pMovementState->GetTransform(actorTransform);

        float fParameter = fPointOnRadiusParameter;
        NiPoint3A endAnimRotationC;
        _mm_store_ps(&endAnimRotationC.x, _mm_add_ps(_mm_load_ps(&spStoredIdle->IdleData.Rotation.x), _mm_load_ps(&currentOrientation_WS.x)));

        if ((spRequest->ucFlags83 & 3) == 1 && uiNextNodeWithAction == 0xFFFFFFFF)
            fParameter = (float)(spPath->uiNodeCount - 1);

        float fangleDiff = 0.0f;
        if (spStoredIdle->bFaceGoalTarget) {
            fangleDiff = endAnimRotationC.z;
            BSPathingFaceTarget targetAtGoal;
            targetAtGoal.eType = 0;
            targetAtGoal.Point.x = DAT_1438487e0;
            targetAtGoal.Point.y = DAT_1438487e4;
            targetAtGoal.Point.z = DAT_1438487e8;
            targetAtGoal.fAngleToleranceCCW = 0.0f;
            targetAtGoal.fAngleToleranceCW = 3.402823466e+38f;
            targetAtGoal.fUnknown18 = 3.402823466e+38f;
            if (GetCurrentGoalFaceTarget(targetAtGoal) && targetAtGoal.HasFaceTarget()) {
                NiPoint3A wantedIdleEndOrientation;
                targetAtGoal.ComputeTargetAngle(actorTransform.m_Translate, currentOrientation_WS, actorTransform.m_Translate,
                                                currentOrientation_WS, wantedIdleEndOrientation, false);
                fangleDiff = wantedIdleEndOrientation.z;
            }
        } else if (spStoredIdle->bUseEndAngle) {
            fangleDiff = spStoredIdle->fEndAngle;
        } else {
            NiPoint3A pathEndTangent;
            spPath->FindTangentOnPath(fParameter, pathEndTangent);
            if (pathEndTangent.x != 0.0f || pathEndTangent.y != 0.0f)
                fangleDiff = FUN_141b8f780(pathEndTangent);
        }

        NiPoint3A endAnimLocation = actorTransform * (spStoredIdle->bUseAltLocation ? spStoredIdle->AltLocation : spStoredIdle->IdleData.Location);
        NiPoint3A goalLocation;
        _mm_store_ps(&goalLocation.x, _mm_load_ps(&endAnimLocation.x));
        spPath->ComputeLocationFromParameter(fParameter, goalLocation);

        NiPoint3A angleDelta(0.0f, 0.0f, fangleDiff - endAnimRotationC.z);
        MovementUtils::WrapEulerAngleVector(angleDelta);

        {
            NiPoint3A locationDelta;
            _mm_store_ps(&locationDelta.x, _mm_sub_ps(_mm_load_ps(&goalLocation.x), _mm_load_ps(&endAnimLocation.x)));
            spStoredIdle->Correction.SetupCorrectionFixedDelta(spStoredIdle->IdleData, locationDelta, angleDelta);
        }
    }

    PlayIdleState.Init(arUpdateData, spStoredIdle, spthisAsPlayIdleResult);
    pCurrentState = &PlayIdleState;
    eState = 6;
}
}   // namespace f4m_142508470
