// src/f4staging/f4blk_142550000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x142552c30
namespace f4m_142552c30 {
extern char DAT_146594690;
extern const float DAT_142c48d68;
extern const float DAT_142c4b1b8;

class IMovementState
{
public:
    float DenormalizeAcceleration(float afAcceleration) const;
};

class IMovementControllerState
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Cancel();
    virtual bool IsDone();
};

class IMovementControllerRegisterInterface
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual IMovementControllerState* QueryState(const void* apType);
};

struct MovementHandlerUpdateDataSmallDelta
{
    uint8_t pad00[0xac];
    bool bOverrideSpeed;
    uint8_t padAD[3];
    float fOverrideMinDistance;
    float fOverrideSpeed;
    uint8_t padB8;
    bool bForcedSpeed;
    uint8_t padBA[2];
    float fForcedMinDistance;
    float fForcedSpeed;
};

struct MovementHandlerOutputDataSmallDelta;

struct MovementHandlerAgentUpdateDataSmallDelta
{
    MovementHandlerUpdateDataSmallDelta& rUpdateData;
    MovementHandlerOutputDataSmallDelta& rOutputDataSoFar;
};

class BSPathingSpeedSource
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual float GetAcceleration();
};

class BSPathingRequest
{
public:
    uint8_t pad00[0x100];
    BSPathingSpeedSource* pSpeedSource;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

namespace MovementUtils
{
    bool EstimateTransitionDistance(float afStartSpeed, float afEndSpeed, float afAcceleration, float afDeceleration, float& arDistance, float& arTime);
}

class MovementAgent
{
public:
    virtual ~MovementAgent();
    uint8_t pad08[0x8];
    IMovementState* pMovementState;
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
    uint8_t pad08[0x8];
};

class MovementHandlerAgentStandard : public MovementAgent, public IMovementHandlerAgent, public IMovementTweenerAgent
{
public:
    enum StateType
    {
        kNone = 0,
        kUnk1 = 1,
        kWaitingForController = 2,
        kControllerActive = 3,
        kAdjustingSpeed = 4,
        kStopping = 5,
        kStarting = 6,
        kUnk7 = 7,
        kRotating = 8
    };

    struct StateData
    {
        uint8_t pad00[0x40];
        StateType eState;
        uint8_t pad44[0xc];
    };

    __forceinline void CancelController()
    {
        IMovementControllerState* pActive = pRegisterInterface ? pRegisterInterface->QueryState(&DAT_146594690) : 0;
        if (pActive)
            pActive->Cancel();
    }

    void UpdateCurrentState(const MovementHandlerAgentUpdateDataSmallDelta& arUpdateDataC, float afCurrentRequestedSpeedC, float afCurrentAnimationSpeedC, float aMaxSpeedOnPathC, bool abMotionDrivenC, bool abAllowRotationC, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequestC);

    StateData State;
    IMovementControllerRegisterInterface* pRegisterInterface;
    uint8_t pad88[0x8];
};

void MovementHandlerAgentStandard::UpdateCurrentState(const MovementHandlerAgentUpdateDataSmallDelta& arUpdateDataC, float afCurrentRequestedSpeedC, float afCurrentAnimationSpeedC, float aMaxSpeedOnPathC, bool abMotionDrivenC, bool abAllowRotationC, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequestC)
{
    bool bCancelController = false;
    if (State.eState == kControllerActive)
    {
        IMovementControllerState* pController = pRegisterInterface ? pRegisterInterface->QueryState(&DAT_146594690) : 0;
        if (pController)
        {
            if (!pController->IsDone())
            {
                if (abMotionDrivenC)
                {
                    State.eState = kNone;
                    bCancelController = true;
                }
                else
                {
                    State.eState = kWaitingForController;
                }
            }
        }
        else
        {
            State.eState = kNone;
        }
    }
    else if (State.eState == kWaitingForController)
    {
        if (abMotionDrivenC)
        {
            State.eState = kStarting;
            bCancelController = true;
        }
    }
    else if (State.eState == kRotating && abMotionDrivenC)
    {
        State.eState = kNone;
    }
    else if (abAllowRotationC)
    {
        State.eState = kRotating;
    }

    if (bCancelController)
        CancelController();

    StateType eState = State.eState;
    if (eState == kWaitingForController || eState == kControllerActive || eState == kRotating)
        return;

    const MovementHandlerUpdateDataSmallDelta& rData = arUpdateDataC.rUpdateData;
    float distanceNeededToAdjustSpeed = 0.0f;
    float unusedTimeToStop = 0.0f;
    float fTargetSpeed = aMaxSpeedOnPathC;
    float fMinDistance = DAT_142c48d68;
    bool bSpeedOverride = true;
    if (rData.bForcedSpeed)
    {
        fTargetSpeed = rData.fForcedSpeed;
        fMinDistance = rData.fForcedMinDistance;
    }
    else if (rData.bOverrideSpeed)
    {
        fTargetSpeed = rData.fOverrideSpeed;
        fMinDistance = rData.fOverrideMinDistance;
    }
    else
    {
        bSpeedOverride = false;
    }

    if ((eState == kNone || eState == kAdjustingSpeed || eState == kStarting) && eState != kWaitingForController && bSpeedOverride && fabsf(aMaxSpeedOnPathC - fTargetSpeed) >= DAT_142c4b1b8 )
    {
        BSPathingRequest* pRequest = aspRequestC.pPtr;
        float fAcceleration = pRequest && pRequest->pSpeedSource ? pRequest->pSpeedSource->GetAcceleration() : 2.0f;
        float fDenormalized = pMovementState->DenormalizeAcceleration(fAcceleration);
        if (fDenormalized > 0.0f)
        {
            float fStartSpeed = afCurrentAnimationSpeedC > afCurrentRequestedSpeedC ? afCurrentAnimationSpeedC : afCurrentRequestedSpeedC;
            MovementUtils::EstimateTransitionDistance(fStartSpeed, fTargetSpeed, fDenormalized, fDenormalized, distanceNeededToAdjustSpeed, unusedTimeToStop);
        }
        if (!(fMinDistance >  distanceNeededToAdjustSpeed * 1.333f ))
            State.eState = kAdjustingSpeed;
        else if (State.eState == kAdjustingSpeed)
            State.eState = kNone;
    }
    else if ((State.eState == kAdjustingSpeed && (!bSpeedOverride || fabsf(aMaxSpeedOnPathC - fTargetSpeed) < DAT_142c4b1b8)) ||
             (State.eState == kStopping && afCurrentRequestedSpeedC < DAT_142c4b1b8 && afCurrentAnimationSpeedC < DAT_142c4b1b8))
    {
        State.eState = kNone;
    }
}
}   // namespace f4m_142552c30
