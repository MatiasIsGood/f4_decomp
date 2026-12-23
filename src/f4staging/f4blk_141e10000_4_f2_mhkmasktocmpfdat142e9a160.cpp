// src/f4staging/f4blk_141e10000_4_f2_mhkmasktocmpfdat142e9a160.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142e9a160
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
extern "C"
{
    extern __declspec(align(16)) const int HK_MASKTOCMP_F[64];
}

// @f4 0x141e14e40
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141e14e40 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define HK_MASKTOCMP_F DAT_142e9a160


class bhkWorld
{
  public:
    const hkVector4f& GetGravity() const;
};
class hknpCharacterMovementUtil
{
  public:
    struct hknpMovementUtilInput
    {
        enum DesiredVelocitySpace
        {
            SURFACE_SPACE,
            WORLD_SPACE
        };
        hknpMovementUtilInput() : m_desiredVelocitySpace(SURFACE_SPACE) {}
        hkVector4f m_forward, m_up, m_surfaceNormal, m_currentVelocity, m_desiredVelocity, m_surfaceVelocity;
        float m_gain, m_maxVelocityDelta;
        hkEnum<DesiredVelocitySpace, unsigned char> m_desiredVelocitySpace;
    };
    static void calculateMovement(const hknpMovementUtilInput& input, hkVector4f& velocityOut);
};

class bhkCharacterController;
class hknpCharacterContext;
struct hknpCharacterInput;
struct hknpCharacterOutput;
class hknpCharacterState : public hkReferencedObject
{
  public:
    enum hknpCharacterStateType
    {
        HK_CHARACTER_ON_GROUND,
        HK_CHARACTER_JUMPING,
        HK_CHARACTER_IN_AIR,
        HK_CHARACTER_CLIMBING,
        HK_CHARACTER_FLYING,
        HK_CHARACTER_USER_STATE_0,
        HK_CHARACTER_USER_STATE_1,
        HK_CHARACTER_USER_STATE_2,
        HK_CHARACTER_USER_STATE_3,
        HK_CHARACTER_USER_STATE_4,
        HK_CHARACTER_USER_STATE_5,
        HK_CHARACTER_MAX_STATE_ID
    };
    // Only slot 9 is called here. The preceding virtuals reserve the inherited slots.
    virtual hknpCharacterStateType getType() const;
    virtual void update(hknpCharacterContext&, const hknpCharacterInput&, hknpCharacterOutput&);
    virtual void change(hknpCharacterContext&, const hknpCharacterInput&, hknpCharacterOutput&);
    virtual void leaveState(hknpCharacterContext&, hknpCharacterStateType, const hknpCharacterInput&,
                            hknpCharacterOutput&);
    virtual void enterState(hknpCharacterContext&, hknpCharacterStateType, const hknpCharacterInput&,
                            hknpCharacterOutput&);
};
class bhkCharacterState : public hknpCharacterState
{
  public:
    virtual void Update(bhkCharacterController& arInput);
    void UpdateState(bhkCharacterController& arInput) { Update(arInput); }
};
class hknpCharacterStateManager
{
  public:
    hknpCharacterState* getState(hknpCharacterState::hknpCharacterStateType stateType) const;
};
class hknpCharacterContext : public hkReferencedObject
{
  public:
    hknpCharacterState::hknpCharacterStateType getState() const;
    enum CharacterType
    {
    };
    CharacterType m_characterType;
    const hknpCharacterStateManager* m_stateManager;
    hknpCharacterState::hknpCharacterStateType m_currentState, m_previousState;
    hkBool m_filterEnable;
    float m_maxLinearAcceleration, m_maxLinearSpeed, m_gain;
    hkVector4f m_previousSurfaceVelocity;
    int m_numUpdatesInCurrentState;
};

struct hknpCharacterSurfaceInfo
{
    hkBool m_isSurfaceDynamic;
    enum SupportedState
    {
    };
    hkEnum<SupportedState, unsigned char> m_supportedState;
    float m_surfaceDistanceExcess;
    hkVector4f m_surfaceNormal, m_surfaceVelocity;
};
class hkStepInfo
{
  public:
    hkPadSpu<float> m_startTime, m_endTime, m_deltaTime, m_invDeltaTime;
};

class bhkCharacterController
{
    // The position and world queries dispatch through slots 51 and 64.
    struct VirtualTable
    {
        void* collisionAndSetup[51];
        void (*GetPositionImpl)(const bhkCharacterController*, hkVector4f&, bool);
        void* movementAndSupport[12];
        bhkWorld* (*GetWorldImpl)(const bhkCharacterController*);
    };
    const VirtualTable* functions;
    char collisionAndEvents[0x138];

  public:
    void GetPosition(hkVector4f& pos, bool applyCenterOffset) const
    {
        functions->GetPositionImpl(this, pos, applyCenterOffset);
    }
    hkVector4f GetPosition() const
    {
        hkVector4f pos;
        GetPosition(pos, true);
        return pos;
    }
    bhkWorld* GetWorld() const { return functions->GetWorldImpl(this); }
    bool TestFlag(unsigned int aiBit) const { return (iFlags >> aiBit) & 1; }
    void UpdateState();
    float GetFallDistance() const;
    void EnableStepHeightMod();
    void UpdateFalling();

    hkVector4f ForwardVec;
    hkStepInfo StepInfo;
    hkVector4f OutVelocity, InitialVelocity, VelocityMod, Direction, RotCenter, PushDelta, FakeSupportStart,
        hkUp, hkSupportNorm;
    char collisionBoundsAndMotion[0x80];
    hknpCharacterSurfaceInfo SurfaceInfo;
    hknpCharacterContext Context;
    unsigned iFlags;
    hknpCharacterState::hknpCharacterStateType eWantState;
    float fVelocityTime, fRotMod, fRotModTime, fCalculatePitchTimer, fAcrobatics, fCenter, fWaterHeight,
        fJumpHeight, fFallStartHeight;
    float fFallTime, fGravity;
    char shapeAndSupportData[0xe4];
    float fMaxSlope;
    unsigned int eSupportMaterial, eSupportLayer;
    float fStepHeight, StepHeightMod, StepHeightModTimer;
    const float fCastDepthC;
    unsigned int iNumCollisions, uiStickyCollisionGroup;
    bool bAllSurfacesStopped, bStickyCollisions, bFakeSupport;
};

class bhkCharacterStateInAir : public bhkCharacterState
{
  public:
    virtual void Update(bhkCharacterController& arInput);
    float fMaxVelocityDelta;
};
extern float DAT_1438636a0, DAT_1438532ac, DAT_146543dec, DAT_143863680, DAT_143863690;
extern hkVector4f DAT_146543e20;

static inline hkVector4f Cross(const hkVector4f& first, const hkVector4f& second)
{
    hkVector4f axis;
    axis.setCross(first, second);
    return axis;
}

// src: PC_PDB_2019 0x141e14e40
void bhkCharacterStateInAir::Update(bhkCharacterController& arInput)
{
    typedef hknpCharacterState State;
    if (arInput.TestFlag(8))
    {
        arInput.iFlags |= 1u << 7;
        arInput.eWantState = State::HK_CHARACTER_ON_GROUND;
    }
    if (arInput.eWantState == State::HK_CHARACTER_MAX_STATE_ID)
    {
        const float fallTime = arInput.fFallTime;
        if (fallTime > 2.f && (arInput.iFlags & 0x200) &&
            arInput.GetFallDistance() / fallTime < DAT_1438636a0)
            arInput.EnableStepHeightMod();
    }
    if (arInput.eWantState == State::HK_CHARACTER_MAX_STATE_ID && arInput.fFallTime > 1.f &&
        arInput.GetFallDistance() < .1f)
    {
        arInput.eWantState = State::HK_CHARACTER_ON_GROUND;
        arInput.bFakeSupport = true;
        hkVector4f startFakePos;
        arInput.GetPosition(startFakePos, true);
        arInput.FakeSupportStart = startFakePos;
    }
    if (arInput.eWantState != State::HK_CHARACTER_MAX_STATE_ID)
    {
        if (arInput.eWantState != State::HK_CHARACTER_JUMPING)
        {
            arInput.fFallTime = 0;
            arInput.UpdateState();
            if (arInput.Context.getState() == State::HK_CHARACTER_ON_GROUND)
            {
                const hknpCharacterStateManager* manager = arInput.Context.m_stateManager;
                static_cast<bhkCharacterState*>(manager->getState(arInput.Context.getState()))
                    ->UpdateState(arInput);
            }
            return;
        }
        arInput.eWantState = State::HK_CHARACTER_MAX_STATE_ID;
    }
    if (arInput.fAcrobatics > 0.f)
    {
        hknpCharacterMovementUtil::hknpMovementUtilInput muInput;
        muInput.m_desiredVelocity.set(arInput.Direction.getComponent(1).getReal(),
                                      arInput.Direction.getComponent(0).getReal(), 0.f, 0.f);
        if (arInput.TestFlag(9))
        {
            hkVector4f normal = arInput.hkSupportNorm;
            if (normal.dot<3>(hkVector4f::getConstant<HK_QUADREAL_1100>()).notEqualZero().anyIsSet())
            {
                hkMatrix3f characterRot, characterRotInv;
                const hkVector4f forward = arInput.ForwardVec;
                hkVector4f side, up;
                side.setCross(arInput.ForwardVec, DAT_146543e20);
                up = Cross(arInput.ForwardVec, side);
                characterRot.setCols(forward, side, up);
                characterRotInv.setInverse(characterRot);
                normal.zeroComponent<2>();
                normal.normalize<3>();
                hkVector4f inputDir, inputDirWS;
                inputDir.set((-arInput.Direction.getComponent<1>()).getReal(),
                             (-arInput.Direction.getComponent<0>()).getReal(), 0.f, 0.f);
                inputDirWS.setRotatedDir(characterRot, inputDir);
                hkVector4f tangent, projection, desiredVelMS;
                tangent.setCross(normal, hkVector4f::getConstant<HK_QUADREAL_0010>());
                tangent.normalize<3>();
                projection.setMul(inputDirWS.dot<3>(tangent), tangent);
                desiredVelMS.setRotatedDir(characterRotInv, projection);
                desiredVelMS.zeroComponent<2>();
                muInput.m_desiredVelocity.setNeg<3>(desiredVelMS);
            }
        }
        muInput.m_gain =
            (arInput.iFlags & 0x1800) ? 1.f : DAT_1438532ac * arInput.fAcrobatics + DAT_146543dec;
        muInput.m_forward = arInput.ForwardVec;
        muInput.m_up = DAT_146543e20;
        muInput.m_surfaceNormal = DAT_146543e20;
        muInput.m_surfaceVelocity = arInput.SurfaceInfo.m_surfaceVelocity;
        muInput.m_currentVelocity = arInput.OutVelocity;
        muInput.m_maxVelocityDelta = fMaxVelocityDelta;
        hknpCharacterMovementUtil::calculateMovement(muInput, arInput.OutVelocity);
        arInput.OutVelocity.addMul(-arInput.OutVelocity.dot<3>(DAT_146543e20), DAT_146543e20);
        arInput.OutVelocity.addMul(muInput.m_currentVelocity.dot<3>(DAT_146543e20), DAT_146543e20);
    }
    float height = arInput.GetPosition().getComponent(2).getReal() * DAT_143863680;
    float gravityScale = 1.f;
    if (height > arInput.fFallStartHeight)
        arInput.fFallStartHeight = height;
    else
        gravityScale = DAT_143863690;
    if (arInput.GetWorld())
    {
        const hkVector4f& gravity = arInput.GetWorld()->GetGravity();
        hkVector4f acceleration;
        acceleration.setMul(hkSimdFloat32(gravityScale * arInput.fGravity), gravity);
        arInput.OutVelocity.addMul(hkSimdFloat32::fromFloat(arInput.StepInfo.m_deltaTime.ref()),
                                   acceleration);
    }
    arInput.UpdateFalling();
}
}   // namespace f4m_141e14e40
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
