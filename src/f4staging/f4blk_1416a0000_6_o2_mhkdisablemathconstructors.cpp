// src/f4staging/f4blk_1416a0000_6_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416a6180
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416a6180 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PDB 1.10.155 (struct hknpCharacterSurfaceInfo: the member m_surfaceVelocity at 0x20, the size, 0x30; the range before it is a gap)
struct hknpCharacterSurfaceInfo
{
    uint8_t unknown000[0x20];
    hkVector4f m_surfaceVelocity;
};

// src: PDB 1.10.155 (class hkStepInfo: m_deltaTime at 0x8 and m_invDeltaTime at 0xc; the range before them is a gap)
struct hkStepInfo
{
    uint8_t unknown000[0x8];
    hkPadSpu<hkReal> m_deltaTime;
    hkPadSpu<hkReal> m_invDeltaTime;
};

// src: PDB 1.10.155 (struct hknpCharacterInput: the members at their offsets, the size, 0xc0)
struct hknpCharacterInput
{
    float m_inputLR;
    float m_inputUD;
    hkBool m_wantJump;
    hkVector4f m_up;
    hkVector4f m_forward;
    hkBool m_atLadder;
    hknpCharacterSurfaceInfo m_surfaceInfo;
    hkStepInfo m_stepInfo;
    hkVector4f m_position;
    hkVector4f m_velocity;
    hkVector4f m_characterGravity;
    unsigned __int64 m_userData;
};

// src: PDB 1.10.155 (struct hknpCharacterOutput: the members, the size, 0x20)
struct hknpCharacterOutput
{
    hkVector4f m_velocity;
    hkVector4f m_inputVelocity;
};

class hknpCharacterContext;

class hknpCharacterStateManager;

// src: PDB 1.10.155 (class hknpCharacterState, base, the virtual functions in the PDB's slot order: getType, update, change, enterState, leaveState; the enumerators are the SDK's, only HK_CHARACTER_JUMPING = 1 is proved by this function)
class hknpCharacterState : public hkReferencedObject
{
public:
    enum hknpCharacterStateType
    {
        HK_CHARACTER_ON_GROUND = 0,
        HK_CHARACTER_JUMPING = 1,
        HK_CHARACTER_IN_AIR = 2,
        HK_CHARACTER_CLIMBING = 3,
        HK_CHARACTER_FLYING = 4,
        HK_CHARACTER_USER_STATE_0 = 5,
        HK_CHARACTER_USER_STATE_1 = 6,
        HK_CHARACTER_USER_STATE_2 = 7,
        HK_CHARACTER_USER_STATE_3 = 8,
        HK_CHARACTER_USER_STATE_4 = 9,
        HK_CHARACTER_USER_STATE_5 = 10,
        HK_CHARACTER_MAX_STATE_ID = 11
    };

    virtual hknpCharacterStateType getType() const = 0;
    virtual void update(hknpCharacterContext& context, const hknpCharacterInput& input, hknpCharacterOutput& output) = 0;
    virtual void change(hknpCharacterContext& context, const hknpCharacterInput& input, hknpCharacterOutput& output) = 0;
    virtual void enterState(hknpCharacterContext& context, hknpCharacterStateType prevState, const hknpCharacterInput& input, hknpCharacterOutput& output);
    virtual void leaveState(hknpCharacterContext& context, hknpCharacterStateType nextState, const hknpCharacterInput& input, hknpCharacterOutput& output);
};

// src: PDB 1.10.155 (class hknpCharacterStateManager, base, the member m_states at 0x10, the size, 0x68)
class hknpCharacterStateManager : public hkReferencedObject
{
public:
    hknpCharacterState* getState(hknpCharacterState::hknpCharacterStateType state) const;

    hknpCharacterState* m_states[11];
};

// src: PDB 1.10.155 (class hknpCharacterContext, base, the members at their offsets, the size, 0x60)
class hknpCharacterContext : public hkReferencedObject
{
public:
    enum CharacterType
    {
        HK_CHARACTER_PROXY = 0,
        HK_CHARACTER_RIGIDBODY = 1
    };

    void update(const hknpCharacterInput& input, hknpCharacterOutput& output);

    CharacterType m_characterType;
    const hknpCharacterStateManager* m_stateManager;
    hknpCharacterState::hknpCharacterStateType m_currentState;
    hknpCharacterState::hknpCharacterStateType m_previousState;
    hkBool m_filterEnable;
    float m_maxLinearAcceleration;
    float m_maxLinearSpeed;
    float m_gain;
    hkVector4f m_previousSurfaceVelocity;
    int m_numUpdatesInCurrentState;
};

// src: PC_PDB_2019 0x1416a6180
// src: Havok 2013.2.0 SDK, hkpCharacterContext.cpp (adapted to the game's names)
void hknpCharacterContext::update(const hknpCharacterInput& input, hknpCharacterOutput& output)
{
    output.m_velocity = input.m_velocity;
    output.m_inputVelocity = input.m_velocity;

    m_stateManager->getState(m_currentState)->change(*this, input, output);
    if (m_currentState == m_previousState)
    {
        m_stateManager->getState(m_currentState)->update(*this, input, output);
    }

    m_previousState = m_currentState;
    m_previousSurfaceVelocity = input.m_surfaceInfo.m_surfaceVelocity;

    if (m_filterEnable)
    {
        const hkReal currentVel = output.m_velocity.length<3>().getReal();   // Q14: the output speed, kept for the bytes (the PDB lists no such local); 501 B with it, 583 B without
        if (currentVel > m_maxLinearSpeed)
        {
            output.m_velocity.mul(hkSimdFloat32::fromFloat(m_maxLinearSpeed / currentVel));
        }

        hkVector4f currentAcceleration;
        currentAcceleration.setSub(output.m_velocity, output.m_inputVelocity);
        currentAcceleration.mul(hkSimdFloat32::fromFloat(input.m_stepInfo.m_invDeltaTime));

        const hkReal ca = currentAcceleration.length<3>().getReal() / m_maxLinearAcceleration;   // Q14: the scaled acceleration, kept for the bytes (the PDB lists no such local); 501 B with it, 612 B without

        output.m_velocity = output.m_inputVelocity;

        if (ca > 1.0f && !(m_currentState == hknpCharacterState::HK_CHARACTER_JUMPING))
        {
            output.m_velocity.addMul(hkSimdFloat32::fromFloat(m_gain * input.m_stepInfo.m_deltaTime / ca), currentAcceleration);
        }
        else
        {
            output.m_velocity.addMul(hkSimdFloat32::fromFloat(m_gain * input.m_stepInfo.m_deltaTime), currentAcceleration);
        }
    }

    ++m_numUpdatesInCurrentState;
}
}   // namespace f4m_1416a6180
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
