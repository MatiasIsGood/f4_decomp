// src/f4staging/f4blk_142500000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x142502ca0
namespace f4m_142502ca0 {
extern float DAT_142c49dd8,DAT_142c49ddc,DAT_142c54430,DAT_1438a5db0,DAT_1438a5d70;
extern unsigned char DAT_1465948e0;
class NiPoint3 { public: float x,y,z; float GetZAngleFromVector() const; };
struct IMovementState { bool CanStrafe() const; bool CanMoveBackwards() const; };
class BSPathingFaceTarget { public: char target[28]; void ComputeTargetAngle(const IMovementState&,NiPoint3&) const; bool HasFaceTarget() const; };
class MovementPlannerAgent { public: virtual ~MovementPlannerAgent(); void* controller; IMovementState* state; void* path; };
class IMovementSetState { public: virtual ~IMovementSetState(); };
class IMovementQueryState { public: virtual ~IMovementQueryState(); virtual const BSPathingFaceTarget& GetFaceTarget() const=0; virtual bool CanIgnoreFaceTarget() const=0; };
class PathQuery;
struct PathMethods { void* queryMethods[26]; bool (*GetPathTangent)(PathQuery*,NiPoint3&); };
class PathQuery { public: PathMethods* methods; };
class RegisterInterface { public: virtual ~RegisterInterface(); virtual void Register(); virtual void Unregister(); virtual PathQuery* Query(const unsigned char&); };
class MovementAgentActorState : public MovementPlannerAgent, public IMovementSetState, public IMovementQueryState {
    BSPathingFaceTarget CurrentFaceTarget; unsigned MyID; RegisterInterface* pRegisterInterface; int eState; void* spParameters; size_t lock; unsigned ePriority;
public: virtual bool CanIgnoreFaceTarget() const;
};
// src: PC_PDB_2019 0x142502ca0
bool MovementAgentActorState::CanIgnoreFaceTarget() const {
    NiPoint3 targetAngle,pathTangent;
    CurrentFaceTarget.ComputeTargetAngle(*state,targetAngle);
    float heading=targetAngle.z;
    if(pRegisterInterface) {
        PathQuery* source=pRegisterInterface->Query(DAT_1465948e0);
        if(source && source->methods->GetPathTangent(source,pathTangent) && (pathTangent.x!=0 || pathTangent.y!=0)) heading=pathTangent.GetZAngleFromVector();
    }
    float delta=heading-targetAngle.z;
    if(delta>DAT_142c49dd8) delta=fmodf(delta-DAT_142c49ddc,DAT_142c54430)-DAT_142c49dd8;
    else if(delta<DAT_142c49ddc) delta=fmodf(delta-DAT_142c49ddc,DAT_142c54430)+DAT_142c49dd8;
    float threshold=DAT_1438a5d70*DAT_1438a5db0;
    return !GetFaceTarget().HasFaceTarget() || (!state->CanStrafe() && !ePriority && (fabsf(delta)<threshold || !state->CanMoveBackwards()));
}
}   // namespace f4m_142502ca0

// @f4 0x142502e90
namespace f4m_142502e90 {
struct BSPathingFaceTarget // src: PDB 1.10.155
{
    unsigned int eType;
    NiPoint3 Point;
    float fAngle;
    float fAngleToleranceCCW;
    float fAngleToleranceCW;
};

struct MovementParameters // src: PDB 1.10.155
{
    char pad_0000[16];
    NiPoint3 MaxRotationSpeedMult;
    char pad_001C[12];
    float fAngleAcceleration;
};

struct IMovementControllerRegisterInterface; // src: PDB 1.10.155

struct BSReadWriteLock // src: PDB 1.10.155
{
    unsigned int uiWriterThread;
    unsigned int uiLock;
};

struct BSPathingStreamRead // src: PDB 1.10.155
{
    virtual bool DoRead(void* pString);
    virtual bool DoRead_2(float* pfValue);
    virtual bool DoRead_3(unsigned __int64* pullValue);
    virtual bool DoRead_4(__int64* pllValue);
    virtual bool DoRead_5(unsigned int* puiValue);
};

extern "C" void FUN_142534630(BSPathingFaceTarget* pTarget, BSPathingStreamRead* arStream);

// src: PDB 1.10.155
struct MovementAgentActorState
{
    enum STATE // src: PDB 1.10.155
    {
        STATE_MATCHING_FACE_TARGET,
        STATE_FACE_TARGET_MATCHED,
        STATE_FACE_TARGET_INACTIVE,
    };

    enum FACE_TARGET_PRIORITY // src: PDB 1.10.155
    {
        PRIORITY_NORMAL,
        PRIORITY_ALLOW_ROTATION,
    };

    char pad_0000[0x30];
    BSPathingFaceTarget CurrentFaceTarget;
    unsigned int MyID;
    IMovementControllerRegisterInterface* pRegisterInterface;
    STATE eState;
    MovementParameters* spParameters;
    BSReadWriteLock Lock;
    FACE_TARGET_PRIORITY ePriority;
};

// MovementAgentActorState::LoadGame // src: PDB 1.10.155
void FUN_142502e90(MovementAgentActorState* thisPtr, BSPathingStreamRead* arStream)
{
    FUN_142534630(&thisPtr->CurrentFaceTarget, arStream);

    MovementParameters* pPtr = thisPtr->spParameters;
    arStream->DoRead_2(&pPtr->MaxRotationSpeedMult.x);
    arStream->DoRead_2(&pPtr->MaxRotationSpeedMult.y);
    arStream->DoRead_2(&pPtr->MaxRotationSpeedMult.z);

    pPtr = thisPtr->spParameters;
    float x = pPtr->MaxRotationSpeedMult.x;
    if (x > 1.0f)
        pPtr->MaxRotationSpeedMult.x = 1.0f;
    else if (x < 0.0f)
        pPtr->MaxRotationSpeedMult.x = 0.0f;

    pPtr = thisPtr->spParameters;
    float y = pPtr->MaxRotationSpeedMult.y;
    if (y > 1.0f)
        pPtr->MaxRotationSpeedMult.y = 1.0f;
    else if (y < 0.0f)
        pPtr->MaxRotationSpeedMult.y = 0.0f;

    pPtr = thisPtr->spParameters;
    float z = pPtr->MaxRotationSpeedMult.z;
    if (z > 1.0f)
        pPtr->MaxRotationSpeedMult.z = 1.0f;
    else if (z < 0.0f)
        pPtr->MaxRotationSpeedMult.z = 0.0f;

    pPtr = thisPtr->spParameters;
    arStream->DoRead_2(&pPtr->fAngleAcceleration);

    unsigned int uiValue;
    arStream->DoRead_5(&uiValue);
    thisPtr->eState = (MovementAgentActorState::STATE)uiValue;
    arStream->DoRead_5(&uiValue);
    thisPtr->ePriority = (MovementAgentActorState::FACE_TARGET_PRIORITY)uiValue;
}
}   // namespace f4m_142502e90

// @f4 0x142502fa0
namespace f4m_142502fa0 {
// src: PC_PDB_2019 NiPoint3A (a 16-byte aligned NiPoint3, no fields of its own)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; }
    // src: PC_PDB_2019 ??4NiPoint3A@@QEAAAEBV0@AEBV0@@Z, the body of its kept copy 0x1401863e0 (one aligned 16-byte move)
    const NiPoint3A& operator=(const NiPoint3A& arPoint) { _mm_store_ps(&x, _mm_load_ps(&arPoint.x)); return *this; }
};

// src: PC_PDB_2019 IMovementState (DoGetEulerAngles is slot 4, +0x20)
struct IMovementState
{
    virtual ~IMovementState();
    virtual unsigned int DoGetNumericID() const;
    virtual void DoGetPathingLocation(void* apLocation) const;
    virtual void DoGetLocation(NiPoint3& arLocation) const;
    virtual void DoGetEulerAngles(NiPoint3& arAngles) const;
};

// src: PC_PDB_2019 BSPathingFaceTarget
struct BSPathingFaceTarget
{
    int eType;
    NiPoint3 Point;
    float fAngle;
    float fAngleToleranceCCW;
    float fAngleToleranceCW;
};

// src: PC_PDB_2019 MovementAgentActorState (bases MovementPlannerAgent +0x0, IMovementSetState +0x20,
// IMovementQueryState +0x28; MovementAgent::pMovementState at +0x10)
class MovementAgentActorState
{
public:
    enum STATE
    {
        STATE_MATCHING_FACE_TARGET = 0,
        STATE_FACE_TARGET_MATCHED = 1,
        STATE_FACE_TARGET_INACTIVE = 2
    };

    void ComputeOutputAngle(const NiPoint3A& arTargetAngle_WS, NiPoint3A& arOutputAngle_WS);

    void* pad00[2];                     // MovementAgent: refcount, vftable
    IMovementState* pMovementState;     // 0x10
    void* pad18[3];                     // IMovementPlannerAgent, IMovementSetState, IMovementQueryState vftables
    BSPathingFaceTarget CurrentFaceTarget;   // 0x30
    unsigned int MyID;                  // 0x4c
    void* pRegisterInterface;           // 0x50
    STATE eState;                       // 0x58
};

extern const NiPoint3 DAT_145c08da0;    // NiPoint3::ZERO (no map name)
extern const float DAT_142c49dd8;       // pi (no map name)
extern const float DAT_142c49ddc;       // -pi (no map name)
extern const float DAT_142c54430;       // 2 pi (no map name)
extern const float DAT_146594874;       // the face-target match tolerance (no map name)

// src: PC_PDB_2019 ?BSAngleWrap@@YAMM@Z, the body of its kept copy 0x14070b4d0 (wraps an angle into [-pi, pi])
inline float BSAngleWrap(float afAngle)
{
    if (afAngle > DAT_142c49dd8)
        return fmodf(afAngle - DAT_142c49ddc, DAT_142c54430) - DAT_142c49dd8;
    if (afAngle < DAT_142c49ddc)
        return fmodf(afAngle - DAT_142c49ddc, DAT_142c54430) + DAT_142c49dd8;
    return afAngle;
}

// src: PC_PDB_2019 0x142502fa0
void MovementAgentActorState::ComputeOutputAngle(const NiPoint3A& arTargetAngle_WS, NiPoint3A& arOutputAngle_WS)
{
    arOutputAngle_WS = arTargetAngle_WS;
    NiPoint3A lastFrameOrientation_WS = DAT_145c08da0;
    pMovementState->DoGetEulerAngles(lastFrameOrientation_WS);
    float fDeltaAngle = BSAngleWrap(arTargetAngle_WS.z - lastFrameOrientation_WS.z);

    switch (eState) {
    case STATE_FACE_TARGET_MATCHED:
        if (fDeltaAngle < -CurrentFaceTarget.fAngleToleranceCCW || fDeltaAngle > CurrentFaceTarget.fAngleToleranceCW)
            eState = STATE_MATCHING_FACE_TARGET;
        else
            arOutputAngle_WS.z = lastFrameOrientation_WS.z;
        break;
    case STATE_MATCHING_FACE_TARGET:
        if (fabsf(fDeltaAngle) <= DAT_146594874)
            eState = STATE_FACE_TARGET_MATCHED;
        break;
    }
}
}   // namespace f4m_142502fa0
