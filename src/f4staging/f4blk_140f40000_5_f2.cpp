// src/f4staging/f4blk_140f40000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include "NiPoint2.h"

// @f4 0x140f458c0
namespace f4m_140f458c0 {
struct NiPoint2 {
    float x;
    float y;
};

struct NiPoint3A : public NiPoint3 {
    float w;
};

class IMovementState {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void GetTargetAngle(NiPoint3A& aOut) const;

    bool CanStrafe() const;
};

struct ActorPadding {
    uint64_t q00; uint64_t q08; uint64_t q10; uint64_t q18;
    uint64_t q20; uint64_t q28; uint64_t q30; uint64_t q38;
    uint64_t q40; uint64_t q48; uint64_t q50; uint64_t q58;
    uint64_t q60; uint64_t q68; uint64_t q70; uint64_t q78;
    uint64_t q80; uint64_t q88; uint64_t q90; uint64_t q98;
    uint64_t qa0; uint64_t qa8; uint64_t qb0; uint64_t qb8;
    uint64_t qc0; uint64_t qc8; uint64_t qd0; uint64_t qd8;
    uint64_t qe0; uint64_t qe8; uint64_t qf0; uint64_t qf8;
    uint64_t q100; uint64_t q108; uint64_t q110; uint64_t q118;
    uint64_t q120;
};

class Actor {
public:
    ActorPadding baseData;
    IMovementState movementState;
};

class PlayerCamera {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0a(); virtual void V0b();
    virtual void V0c(); virtual void V0d(); virtual void V0e(); virtual void V0f();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V1a(); virtual void V1b();
    virtual void V1c(); virtual void V1d(); virtual void V1e(); virtual void V1f();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V2a(); virtual void V2b();
    virtual void V2c(); virtual void V2d(); virtual void V2e(); virtual void V2f();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33();
    virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37();
    virtual void V38(); virtual void V39(); virtual void V3a(); virtual void V3b();
    virtual void V3c(); virtual void V3d(); virtual void V3e(); virtual void V3f();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V4a(); virtual void V4b();
    virtual void V4c(); virtual void V4d(); virtual void V4e(); virtual void V4f();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53();
    virtual void V54(); virtual void V55(); virtual void V56(); virtual void V57();
    virtual void V58(); virtual void V59(); virtual void V5a(); virtual void V5b();
    virtual void V5c(); virtual void V5d(); virtual void V5e(); virtual void V5f();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63();
    virtual void V64(); virtual void V65(); virtual void V66(); virtual void V67();
    virtual void V68(); virtual void V69(); virtual void V6a(); virtual void V6b();
    virtual void V6c(); virtual void V6d(); virtual void V6e(); virtual void V6f();
    virtual void V70(); virtual void V71(); virtual void V72(); virtual void V73();
    virtual void V74(); virtual void V75(); virtual void V76(); virtual void V77();
    virtual void V78(); virtual void V79(); virtual void V7a(); virtual void V7b();
    virtual void V7c(); virtual void V7d(); virtual void V7e(); virtual void V7f();
    virtual void V80(); virtual void V81(); virtual void V82(); virtual void V83();
    virtual void V84(); virtual void V85(); virtual void V86(); virtual void V87();
    virtual void V88(); virtual void V89(); virtual void V8a(); virtual void V8b();
    virtual void V8c(); virtual void V8d();
    virtual bool IsMovementBlocked();
};

struct MovementData {
    uint64_t header;
    float heading;
    float unk0c;
    float speed;
    float strafe;
    float rotationSpeed;
    float unk1c;
    float scale;
    float unk24;
    uint64_t unk28;
};

struct PlayerControlsMovementData : public MovementData {
    NiPoint3A TargetAngle_WS;
};

struct PlayerControlsData {
    NiPoint2 moveInputVec;
    float lookInputX;
    float lookInputY;
    uint32_t d10; uint32_t d14; uint32_t d18; uint32_t d1c;
    uint32_t d20; uint32_t d24; uint32_t d28; uint32_t d2c;
    uint32_t d30; uint32_t d34; uint32_t d38; uint32_t d3c;
    uint32_t d40;
    uint8_t b44;
    bool bAutoMove;
    bool bForceWalk;
};

struct PlayerControlsBases {
    uint64_t q00; uint64_t q08; uint64_t q10; uint64_t q18;
    uint64_t q20; uint64_t q28; uint64_t q30; uint64_t q38;
};

class PlayerControls {
public:
    enum LERP_GRAPH {
        LERP_GRAPH_0 = 0,
        LERP_GRAPH_1 = 1
    };

    PlayerControlsBases bases;
    uint32_t singletonPad;
    PlayerControlsData Data;

    float GetLerpGraphValue(LERP_GRAPH aeGraph, float afValue) const;

private:
    void CalculateCameraLockedMovement(const Actor& arActor, PlayerControlsMovementData& arNormalizedOutputData);
};

extern const float DAT_145ad4274;
extern const float DAT_145ad4288;
extern const NiPoint2 DAT_145c08fd8;
extern const float DAT_142c4b190;
extern const float DAT_142c48d60;
extern const float DAT_142c49180;
extern bool DAT_14379a8a0;
extern const Actor* DAT_1459d6fd0;
extern PlayerCamera* DAT_145aa4388;
extern void* DAT_145a5f668;

extern bool FUN_141b2bf70(void* pDeviceManager);

// src: PC_PDB_2019 0x140f458c0
void PlayerControls::CalculateCameraLockedMovement(const Actor& arActor, PlayerControlsMovementData& arNormalizedOutputData) {
    arNormalizedOutputData.rotationSpeed = Data.lookInputX;
    arNormalizedOutputData.speed = !Data.bForceWalk ? Data.lookInputY : 0.0f;
    arNormalizedOutputData.strafe = 0.0f;

    arActor.movementState.GetTargetAngle(arNormalizedOutputData.TargetAngle_WS);
    const float yawScale = DAT_145ad4274;
    const float pitchScale = DAT_145ad4288;
    arNormalizedOutputData.TargetAngle_WS.z += yawScale * Data.lookInputX;
    arNormalizedOutputData.TargetAngle_WS.x += pitchScale * Data.lookInputY;

    NiPoint2 moveInputVec = Data.moveInputVec;
    if (!arActor.movementState.CanStrafe()) {
        moveInputVec.x = 0.0f;
    }

    if (moveInputVec.x != DAT_145c08fd8.x || moveInputVec.y != DAT_145c08fd8.y) {
        arNormalizedOutputData.heading = atan2f(moveInputVec.x, moveInputVec.y);
        float len = sqrtf(moveInputVec.y * moveInputVec.y + moveInputVec.x * moveInputVec.x);
        if (!(len > DAT_142c4b190)) {
            len = 0.0f;
        }
        if (len > DAT_142c48d60) {
            len = DAT_142c48d60;
        } else if (len < 0.0f) {
            len = 0.0f;
        }

        bool useGraph = DAT_14379a8a0 || (&arActor == DAT_1459d6fd0 && !DAT_145aa4388->IsMovementBlocked());
        LERP_GRAPH eGraph = useGraph ? LERP_GRAPH_1 : LERP_GRAPH_0;
        float v = GetLerpGraphValue(eGraph, len);
        float scale = (FUN_141b2bf70(DAT_145a5f668) || Data.bAutoMove) ? DAT_142c49180 : DAT_142c48d60;
        arNormalizedOutputData.scale = scale * v;
    }
}
}   // namespace f4m_140f458c0

// @f4 0x140f45de0
namespace f4m_140f45de0 {
// A 2D float vector used by the renderer and the input system. // src: PDB 1.10.155
struct NiPoint2
{
    float x;
    float y;
};

namespace PlayerControlsUtils // src: PDB 1.10.155
{

// Squashes a look or move input vector into the deadzone-free range: axis values inside the deadzone snap to
// zero and the rest are rescaled so the full stick range maps to 0..1 per axis.
void RemoveDeadzone(NiPoint2* arInput, float afDeadzone) // src: PDB 1.10.155
{
    float absX = fabsf(arInput->x);
    float signX = arInput->x < 0.0f ? -1.0f : 1.0f;
    if (absX < afDeadzone)
        arInput->x = 0.0f;
    else
        arInput->x = (absX - afDeadzone) * signX / (1.0f - afDeadzone);

    float absY = fabsf(arInput->y);
    float signY = arInput->y < 0.0f ? -1.0f : 1.0f;
    if (absY < afDeadzone)
        arInput->y = 0.0f;
    else
        arInput->y = (absY - afDeadzone) * signY / (1.0f - afDeadzone);
}

} // namespace PlayerControlsUtils
}   // namespace f4m_140f45de0

// @f4 0x140f45e90
namespace f4m_140f45e90 {
extern const NiPoint2 DAT_145c08fd8;

static inline float SnapAxisSign(float value)
{
    return value < 0.0f ? -1.0f : 1.0f;
}

static inline float SnapAxisPositive(float value)
{
    return value > 0.0f ? value : 0.0f;
}

static inline float SnapAxisCut(float other, float threshold)
{
    // Q14: Keep the positive branch explicit when scaling the other axis.
    const float scale = ((threshold - fabsf(other)) * (1.0f / threshold)) > 0.0f
        ? ((threshold - fabsf(other)) * (1.0f / threshold)) : 0.0f;
    float cut = (1.0f - scale) * threshold;
    return cut;
}

namespace PlayerControlsUtils
{
// src: PC_PDB_2019 0x140f45e90
void SnapToAxis(NiPoint2& arInput, float afThreshold)
{
    if (afThreshold > 0.0f)
    {
        if (afThreshold >= 1.0f)
            return;

        NiPoint2 newInput(DAT_145c08fd8);
        {
            const float sign = SnapAxisSign(arInput.x);
            float cut = SnapAxisCut(arInput.y, afThreshold);
            const float amount = SnapAxisPositive(fabsf(arInput.x) - cut);
            newInput.x = fabsf(amount) * sign / (1.0f - cut);
        }
        {
            const float sign = SnapAxisSign(arInput.y);
            float cut = SnapAxisCut(arInput.x, afThreshold);
            const float amount = SnapAxisPositive(fabsf(arInput.y) - cut);
            newInput.y = fabsf(amount) * sign / (1.0f - cut);
        }
        arInput = newInput;
    }
}
}
}   // namespace f4m_140f45e90
