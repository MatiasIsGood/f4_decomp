// src/f4staging/f4blk_140f10000_f_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSPathingLocation.h"
#include "MemoryManager.h"
#include "Actor.h"

// @f4 0x140f1f460
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140f1f460 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// ActorMover::StopMoving  // src: PC_PDB_2019 0x140f1f460

struct Pathing; // src: PDB 1.10.155

struct IMovementParameters
{
    void** __vftable;                   // 0x0
    long uiRefCount;                    // 0x8
    unsigned int uiUnknown0c;           // 0xc
    NiPoint3 DefaultRotationSpeedMult;  // 0x10
    float fUnknown1c;                   // 0x1c
    float fNormalizedAcceleration;      // 0x20
    float fNormalizedDeceleration;      // 0x24
    float fNormalizedAngleAcceleration; // 0x28
};

struct BSPathingStart
{
    BSPathingLocation Location; // 0x0
    float Tangent;              // 0x30
};

struct BSPathingGoal
{
    NiPoint3 TargetPoint;          // 0x0
    float fTargetAngleTolerance;   // 0xc
    BSPathingLocation Location;    // 0x10
    float fZDelta;                 // 0x40
    float fGoalRadius;             // 0x44
    float fNormalizedSpeedAtGoal;  // 0x48
};

struct BSPathingActorAttributes
{
    float fRadius;                   // 0x0
    float fHeight;                   // 0x4
    float fFloatHeight;              // 0x8
    void* spLockData;                // 0x10
    unsigned int uiData;             // 0x18
    unsigned char ucTraversalFlags;  // 0x1c
};

class BSPathingRequest
{
public:
    virtual void DeletingDestructor(int aFlags); // 0x0
    virtual unsigned int GetType();              // 0x8

    long uiRefCount;                          // 0x8
    BSPathingStart Start;                     // 0x10
    BSPathingGoal Goal;                       // 0x48
    unsigned char padRestrictions[0x28];      // 0x98
    BSPathingActorAttributes ActorAttributes; // 0xc0
    unsigned char padAvoidance[0x20];         // 0xe0
    IMovementParameters* spDefaultParameters; // 0x100
};

struct PathingRequestStopMoving : BSPathingRequest
{
};

// BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct BSPathingRequestPtr
{
    BSPathingRequest* pPtr; // 0x0
};

class MovementControllerNPC
{
public:
    virtual void DeletingDestructor(int aFlags) = 0;                      // 0x0
    virtual bool RegisterInterface(const void* apName, void* apIface) = 0; // 0x8
    virtual const void* GetInterface(const void* apName) = 0;              // 0x10
    virtual void* GetInterface_2(const void* apName) = 0;                  // 0x18
    virtual void UnregisterInterface(const void* apName) = 0;              // 0x20

    volatile long uiRefCount; // 0x8
};

struct IMovementSetGoal
{
    virtual void DestroyInterface() = 0;                                     // 0x0
    virtual bool SetGoal(const BSPathingRequestPtr* apRequest) = 0;          // 0x8
    virtual void SetRequestRestrictions(const void* apRequest) = 0;          // 0x10
    virtual void SetPath(const void* apSolution, const void* apRequest) = 0; // 0x18
    virtual void ClearGoal() = 0;                                            // 0x20
};

struct IMovementQueryPathingState
{
    virtual void DestroyInterface() = 0;                    // 0x0
    virtual bool GetCurrentRequest(BSPathingRequestPtr* apRequest) = 0; // 0x8
    virtual bool GetCurrentPath(void* apPath) = 0;          // 0x10
    virtual int DidRequestComplete(const void* apRequest) = 0; // 0x18
    virtual int DidRequestFail(const void* apRequest) = 0;  // 0x20
    virtual int IsRequestProcessing(const void* apRequest) = 0; // 0x28
    virtual int IsRequestBuilding(const void* apRequest) = 0; // 0x30
    virtual int GetCurrentPathingState() = 0;               // 0x38
    virtual int GetRequestState(const void* apRequest) = 0; // 0x40
    virtual bool DidPathingFail() = 0;                      // 0x48
    virtual bool IsPathingComplete() = 0;                   // 0x50
    virtual bool IsPathing() = 0;                           // 0x58
};

// The ActorState subobject of Actor, reached by name at its layout offset.
struct ActorStateView
{
    unsigned char pad[0x128];
    IMovementState State; // 0x128
};

class ActorMover
{
public:
    virtual void Move(); // 0x0 (the class's table keeps pActor at 0x8)

    Actor* pActor; // 0x8

    void StopMoving(float afDecelerationMult);
};

extern "C" {
extern unsigned char DAT_146594830[]; // IMovementSetGoal::TypeString // src: PDB 1.10.155
extern unsigned char DAT_146594838[]; // IMovementQueryPathingState::TypeString // src: PDB 1.10.155
extern NiPoint3 DAT_143797f00;       // DefaultRotationSpeedMultS // src: PDB 1.10.155
extern void* DAT_142c4ad08;           // MovementParameters vftable
extern Pathing* DAT_1458cd038;        // Pathing::pinstanceS // src: PDB 1.10.155

struct MovementControllerHolder
{
    MovementControllerNPC* pPtr; // 0x0
};

MovementControllerHolder* FUN_140dadbf0(Actor* apActor);                 // Actor::QMovementControllerNPC // src: PDB 1.10.155
BSPathingLocation* FUN_140768570(Pathing* apPathing, BSPathingLocation* apResult, Actor* apActor); // Pathing::MakePathingLocation // src: PDB 1.10.155
PathingRequestStopMoving* FUN_140798bc0(PathingRequestStopMoving* apRequest); // PathingRequestStopMoving::PathingRequestStopMoving // src: PDB 1.10.155
unsigned int FUN_140798c50();                                             // PathingRequestStopMoving::GetClassType // src: PDB 1.10.155
unsigned char FUN_140d71b70(Actor* apActor);                              // Actor::GetTraversalFlags // src: PDB 1.10.155
float FUN_140d87570(Actor* apActor);                                      // Actor::GetNormalizedAcceleration // src: PDB 1.10.155
float FUN_140d875a0(Actor* apActor);                                      // Actor::GetNormalizedDeceleration // src: PDB 1.10.155
float FUN_140d875d0(Actor* apActor);                                      // Actor::GetNormalizedAngleAcceleration // src: PDB 1.10.155
bool FUN_1424cbac0(IMovementState& arState);                              // IMovementState::RequestedMoving // src: PDB 1.10.155
void FUN_1424891c0(BSPathingLocation* apLocation);                        // BSPathingLocation::~BSPathingLocation // src: PDB 1.10.155
BSPathingLocation* FUN_1424891f0(BSPathingLocation* apDestination, const BSPathingLocation* apSource); // BSPathingLocation::operator= // src: PDB 1.10.155
void FUN_1424c28d0(BSPathingRequest* apRequest);                          // BSPathingRequest::SetActorAvoidanceParametersNoActor // src: PDB 1.10.155
}

void ActorMover::StopMoving(float afDecelerationMult)
{
    MovementControllerHolder* __restrict pHolder = FUN_140dadbf0(pActor);
    MovementControllerNPC* pController = pHolder->pPtr;
    if (pController)
        _InterlockedIncrement(&pController->uiRefCount);
    MovementControllerNPC* pControllerRef = pHolder->pPtr;
    if (pControllerRef)
    {
        bool bSkip;
        IMovementQueryPathingState* pQueryState = (IMovementQueryPathingState*)pControllerRef->GetInterface_2(DAT_146594838);
        if (pQueryState)
        {
            BSPathingRequestPtr sprequest;
            sprequest.pPtr = nullptr;
            if (((pQueryState->GetCurrentRequest(&sprequest) && pQueryState->IsPathing())
                 || FUN_1424cbac0(((ActorStateView*)pActor)->State))
                && (sprequest.pPtr == nullptr || sprequest.pPtr->GetType() != FUN_140798c50()))
                bSkip = false;
            else
                bSkip = true;
            BSPathingRequest* pRelease = sprequest.pPtr;
            if (pRelease)
            {
                if (_InterlockedDecrement(&pRelease->uiRefCount) == 0)
                    pRelease->DeletingDestructor(1);
            }
            if (bSkip)
                goto releaseController;
        }

        IMovementSetGoal* pGoal = (IMovementSetGoal*)pControllerRef->GetInterface_2(DAT_146594830);
        if (pGoal)
        {
            PathingRequestStopMoving* pRequest;
            if (PathingRequestStopMoving* pRawRequest = (PathingRequestStopMoving*)MemoryManager::Instance().Allocate(0x140, 0, false))
            {
                pRequest = FUN_140798bc0(pRawRequest);
                if (pRequest)
                    _InterlockedIncrement(&pRequest->uiRefCount);
            }
            else
                pRequest = nullptr;
            pRequest->ActorAttributes.ucTraversalFlags = FUN_140d71b70(pActor);

            BSPathingLocation result;
            BSPathingLocation* pPathingLocation = FUN_140768570(DAT_1458cd038, &result, pActor);
            unsigned char uiStartClientData = pRequest->Start.Location.uiClientData;
            FUN_1424891f0(&pRequest->Start.Location, pPathingLocation);
            pRequest->Start.Location.uiClientData = uiStartClientData;
            FUN_1424891c0(&result);

            unsigned char uiGoalClientData = pRequest->Goal.Location.uiClientData;
            FUN_1424891f0(&pRequest->Goal.Location, &pRequest->Start.Location);
            pRequest->Goal.Location.uiClientData = uiGoalClientData;

            IMovementParameters* pParameters = (IMovementParameters*)MemoryManager::Instance().Allocate(0x30, 0, false);
            if (pParameters)
            {
                float fAngleAcceleration = FUN_140d875d0(pActor);
                float fDeceleration = FUN_140d875a0(pActor) * afDecelerationMult;
                float fAcceleration = FUN_140d87570(pActor);
                pParameters->uiRefCount = 0;
                pParameters->__vftable = (void**)&DAT_142c4ad08;
                pParameters->DefaultRotationSpeedMult = DAT_143797f00;
                pParameters->fNormalizedAcceleration = fAcceleration;
                pParameters->fNormalizedDeceleration = fDeceleration;
                pParameters->fUnknown1c = 2.0f;
                pParameters->fNormalizedAngleAcceleration = fAngleAcceleration;
                _InterlockedIncrement(&pParameters->uiRefCount);
                _InterlockedIncrement(&pParameters->uiRefCount);
            }
            else
                pParameters = nullptr;

            IMovementParameters* pOldParameters = pRequest->spDefaultParameters;
            if (pParameters != pOldParameters)
            {
                if (pParameters)
                    _InterlockedIncrement(&pParameters->uiRefCount);
                pRequest->spDefaultParameters = pParameters;
                if (pOldParameters && _InterlockedDecrement(&pOldParameters->uiRefCount) == 0)
                    ((void (__fastcall*)(IMovementParameters*, int))pOldParameters->__vftable[0])(pOldParameters, 1);
            }
            if (pParameters && _InterlockedDecrement(&pParameters->uiRefCount) == 0)
                ((void (__fastcall*)(IMovementParameters*, int))pParameters->__vftable[0])(pParameters, 1);

            FUN_1424c28d0(pRequest);
            BSPathingRequestPtr spGoalRequest;
            spGoalRequest.pPtr = pRequest;
            _InterlockedIncrement(&spGoalRequest.pPtr->uiRefCount);
            pGoal->SetGoal(&spGoalRequest);
            BSPathingRequest* pGoalRelease = spGoalRequest.pPtr;
            if (pGoalRelease)
            {
                if (_InterlockedDecrement(&pGoalRelease->uiRefCount) == 0)
                    pGoalRelease->DeletingDestructor(1);
            }

            if (pParameters && _InterlockedDecrement(&pParameters->uiRefCount) == 0)
                ((void (__fastcall*)(IMovementParameters*, int))pParameters->__vftable[0])(pParameters, 1);
            if (_InterlockedDecrement(&pRequest->uiRefCount) == 0)
                pRequest->DeletingDestructor(1);
        }

releaseController:
        if (_InterlockedDecrement(&pControllerRef->uiRefCount) == 0)
            pControllerRef->DeletingDestructor(1);
    }
}
}   // namespace f4m_140f1f460
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
