// src/f4staging/f4blk_142500000_8_f2_mnipoint3a-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include "IMovementState.h"
#include "BSPathingLocation.h"
#include <math.h>

// @f4 0x142508190
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_142508190 {
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class BSPathingFaceTarget;
class BSPathingSolution;
class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface();
    virtual void UnregisterInterface();
    virtual IMovementInterface *GetInterfaceByName(const BSFixedString &name);
};

struct IdlePermission : IMovementInterface {
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual bool AllowsIdle() const;
};
struct FaceTargetQuery : IMovementInterface {
    virtual const BSPathingFaceTarget *GetFaceTarget() const;
    virtual bool IsFaceTargetDone() const;
};

struct BSPathingGoal {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
};
class BSPathingRequest {
public:
    unsigned char requestBase[0x10], Start[0x38];
    BSPathingGoal Goal;
    unsigned char pathSettings[0xa0];
    bool bShouldMotionCorrectStartIdle, bRequiresPathStartIdle, bDisablePathEndIdle;
};
struct IdleMovementData {
    NiPoint3A Translation, Rotation, StartVelocity, EndVelocity;
    unsigned char rotationAndTiming[0x90];
};
struct IdleResultMovementData {
    IdleMovementData MovementData;
    BSFixedString DynamicAnimationFilename;
    unsigned IdleFormID;
};
class PathIdleData {
public:
    unsigned char correctionState[0xa0];
    IdleResultMovementData IdleData;
    float StrafingZAngle;
    bool UsingGoalAngle, StrafingIdle;
};

class MovementAgentPathFollowerStandard {
    unsigned char agentBase[0x10];
    const IMovementState *pMovementState;
    unsigned char followerState[0x180];
    IMovementControllerRegisterInterface *pRegisterInterface;
    unsigned char lockAndState[0x10];
    BSPathingRequest *spRequest;
    BSPathingSolution *spPath;
    PathIdleData *spStoredIdle;

    template<class T> T *Query(const BSFixedString &name) {
        return pRegisterInterface ? static_cast<T *>(pRegisterInterface->GetInterfaceByName(name)) : 0;
    }
    bool EndIdleIsValid();
};

extern const BSFixedString DAT_1465946b8, DAT_146594890;
extern const NiTransform DAT_145c08db0;
extern const float DAT_1465948cc, DAT_1438a6034;
extern void FUN_1424cb5f0(const IMovementState *, NiTransform &);
extern float FUN_1424cbc30(const IMovementState *, float);
extern void FUN_142534790(const BSPathingFaceTarget *, const NiPoint3A &, const NiPoint3A &,
                          const NiPoint3A &, const NiPoint3A &, NiPoint3 &, bool);
extern void FUN_14250c270(PathIdleData *);

// src: PC_PDB_2019 0x142508190
bool MovementAgentPathFollowerStandard::EndIdleIsValid() {
    bool valid = false;
    IdlePermission *condition = Query<IdlePermission>(DAT_1465946b8);
    bool allowed = !condition || condition->AllowsIdle();
    if (spStoredIdle && allowed && !spRequest->bDisablePathEndIdle) {
        NiTransform actorTransform;
        actorTransform.m_Rotate = DAT_145c08db0.m_Rotate;
        actorTransform.m_fScale = 1.0f;
        _mm_store_ps(&actorTransform.m_Translate.x, _mm_load_ps(&DAT_145c08db0.m_Translate.x));
        FUN_1424cb5f0(pMovementState, actorTransform);
        if (spStoredIdle->StrafingIdle) {
            FaceTargetQuery *control = Query<FaceTargetQuery>(DAT_146594890);
            if (control && !control->IsFaceTargetDone()) {
                const BSPathingFaceTarget *target = control->GetFaceTarget();
                NiPoint3 faceTargetAngleWS;
                FUN_142534790(target, actorTransform.m_Translate, NiPoint3::ZERO,
                              actorTransform.m_Translate, NiPoint3::ZERO, faceTargetAngleWS, false);
                float delta = spStoredIdle->StrafingZAngle - faceTargetAngleWS.z;
                const float pi = 3.14159265f;
                if (delta > pi)
                    delta = fmodf(delta - (-pi), 2 * pi) - pi;
                else if (delta < -pi)
                    delta = fmodf(delta - (-pi), 2 * pi) + pi;
                if (fabsf(delta) < DAT_1465948cc) {
                    spStoredIdle->StrafingZAngle = faceTargetAngleWS.z;
                    valid = true;
                }
            }
        } else if (spRequest) {
            float speed = FUN_1424cbc30(pMovementState, spRequest->Goal.fNormalizedSpeedAtGoal);
            float squared = spStoredIdle->IdleData.MovementData.EndVelocity.SqrXYLength();
            if ((speed < 5 && squared < DAT_1438a6034) ||
                (speed >= 5 && squared >= DAT_1438a6034))
                valid = true;
        }
    }
    if (!valid) {
        PathIdleData *old = spStoredIdle;
        if (old) {
            spStoredIdle = 0;
            FUN_14250c270(old);
        }
    }
    return valid;
}
}   // namespace f4m_142508190
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
