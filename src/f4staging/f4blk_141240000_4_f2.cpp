// src/f4staging/f4blk_141240000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "Setting.h"
#include "BSFixedString.h"
#include <float.h>

// @f4 0x141244140
namespace f4m_141244140 {
extern float DAT_142c4b1f0;
extern float DAT_142c48d60;
extern float DAT_1438046dc;
extern unsigned char DAT_142c49190[];

struct Inner_141244140 {
    uint8_t pad0[0x80];
    float x;
    float y;
    float z;
};

struct Holder_141244140 {
    uint8_t pad0[0x50];
    Inner_141244140* p1stPersonCameraObj;
};

float FUN_141244140(Holder_141244140* self)
{
    Inner_141244140* obj = self->p1stPersonCameraObj;
    float x = obj->x;
    float y = obj->y;
    float z = obj->z;
    float len = sqrtf(x * x + y * y + z * z);
    float ratio = z / len;
    if (ratio > DAT_142c4b1f0) {
        if (ratio < DAT_142c48d60) {
            return -asinf(ratio);
        }
        return -DAT_1438046dc;
    }
    return -(-DAT_1438046dc);
}
}   // namespace f4m_141244140

// @f4 0x141244610
namespace f4m_141244610 {
extern SettingT<INISettingCollection> fFirstPersonDisablePOVLerpDPS_G;
extern SettingT<INISettingCollection> fFirstPersonSittingRotationSpeedX_G;
extern SettingT<INISettingCollection> fFirstPersonSittingRotationSpeedY_G;
extern SettingT<INISettingCollection> DAT_143804760;   // unnamed setting: default yaw limit while sitting
extern SettingT<GameSettingCollection> fSittingMaxLookingDown;
extern SettingT<INISettingCollection> fPlayerMaxLookUp;

extern const float DAT_1438046d8;   // degrees to radians
extern float DAT_145b5b6d0;         // frame time

// The part of the player at +0x128 with the sit/sleep state query (virtual slot 36).
class SitState_141244610
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04();
    virtual void Unk05(); virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14();
    virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19();
    virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23(); virtual void Unk24();
    virtual void Unk25(); virtual void Unk26(); virtual void Unk27(); virtual void Unk28(); virtual void Unk29();
    virtual void Unk30(); virtual void Unk31(); virtual void Unk32(); virtual void Unk33(); virtual void Unk34();
    virtual void Unk35();
    virtual int GetSitSleepState();
};

struct Player_141244610
{
    char pad000[0x128];
    SitState_141244610 sitState;   // 0x128
};

struct Input_141244610
{
    char pad00[0x4c];
    float lookX;                   // 0x4c
    float lookY;                   // 0x50
};

struct Seat_141244610
{
    char pad00[0x30];
    float maxYaw;                  // 0x30
};

struct Furniture_141244610
{
    char pad00[0x28];
    Seat_141244610* seat;          // 0x28
};

extern Player_141244610* DAT_145aa4388;
extern Input_141244610* DAT_1459da218;
extern void* DAT_1458d0780;

bool FUN_140ead9f0(Player_141244610* player);
bool FUN_141b20ce0(void* controls, int context);
Furniture_141244610* FUN_14006b2a0();

struct SittingLook_141244610
{
    char pad00[0x60];
    float yaw;                     // 0x60
    float pitch;                   // 0x64
    char pad68[0x18];
    bool disabled;                 // 0x80

    void FUN_141244610();
};

// Updates the free-look yaw and pitch while sitting: follows the look input, or eases yaw back to zero, then clamps
// both to the seat's limits.
void SittingLook_141244610::FUN_141244610()
{
    if (!disabled && (DAT_145aa4388->sitState.GetSitSleepState() == 3 || FUN_140ead9f0(DAT_145aa4388)))
    {
        if (!FUN_141b20ce0(DAT_1458d0780, 2))
        {
            float current = yaw;
            if (current != 0.0f)
            {
                if (current > 0.0f)
                {
                    yaw = current - fFirstPersonDisablePOVLerpDPS_G.uValue.f * DAT_145b5b6d0;
                    if (yaw <= 0.0f)
                        yaw = 0.0f;
                }
                else
                {
                    yaw = current + fFirstPersonDisablePOVLerpDPS_G.uValue.f * DAT_145b5b6d0;
                    if (yaw >= 0.0f)
                        yaw = 0.0f;
                }
            }
        }
        else
        {
            yaw += fFirstPersonSittingRotationSpeedX_G.uValue.f * DAT_1459da218->lookX;
            pitch -= fFirstPersonSittingRotationSpeedY_G.uValue.f * DAT_1459da218->lookY;
        }
        float maxYaw = DAT_143804760.uValue.f;
        Seat_141244610* seat = FUN_14006b2a0()->seat;
        if (seat && seat->maxYaw > 0.0f)
            maxYaw = seat->maxYaw;
        float minYaw = -maxYaw;
        if (yaw > maxYaw)
            yaw = maxYaw;
        else if (yaw < minYaw)
            yaw = minYaw;
        float maxDown = fSittingMaxLookingDown.uValue.f * DAT_1438046d8;
        float maxUp = -(fPlayerMaxLookUp.uValue.f * DAT_1438046d8);
        if (pitch > maxDown)
            pitch = maxDown;
        else if (pitch < maxUp)
            pitch = maxUp;
    }
    else
    {
        yaw = 0.0f;
        pitch = 0.0f;
    }
}
}   // namespace f4m_141244610

// @f4 0x141244860
namespace f4m_141244860 {
class NiMatrix3 {
public:
    float entry[3][4];
    bool ToEulerAnglesZXY(float& z, float& x, float& y) const;
};

class NiAVObject {
public:
    uint8_t pad00[0x70];
    NiMatrix3 rotate;
};

class IAnimationGraphManagerHolder {
public:
    virtual void vfunc00();
    virtual void vfunc01();
    virtual void vfunc02();
    virtual void vfunc03();
    virtual void vfunc04();
    virtual void vfunc05();
    virtual void vfunc06();
    virtual void vfunc07();
    virtual void vfunc08();
    virtual void vfunc09();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual bool GetGraphVariableFloat(const BSFixedString& name, float& out) const;
};

class Actor {
public:
    uint8_t pad00[0x48];
    IAnimationGraphManagerHolder animGraphHolder;

    float GetLooking() const;
};

class FirstPersonState {
public:
    uint8_t pad00[0x50];
    NiAVObject* p1stPersonCameraObj;

protected:
    float GetInitialPitchOffsetMult();
};

extern Actor* DAT_145aa4388;
extern BSFixedString DAT_145adaf18;
extern const float DAT_1438046d4;
extern float DAT_1438047f8;

// src: PC_PDB_2019 0x141244860
float FirstPersonState::GetInitialPitchOffsetMult() {
    float fpitchOffset = 0.0f;
    DAT_145aa4388->animGraphHolder.GetGraphVariableFloat(DAT_145adaf18, fpitchOffset);

    float funused;
    float fpitch;
    p1stPersonCameraObj->rotate.ToEulerAnglesZXY(funused, fpitch, funused);

    fpitch += DAT_145aa4388->GetLooking();
    float mult;
    if (((fpitch < 0.0f) ? -fpitch : fpitch) > FLT_EPSILON) {
        mult = -(fpitchOffset / (fpitch * DAT_1438046d4));
    } else {
        mult = 1.0f;
    }

    float minMult = DAT_1438047f8 * 0.99f;
    if (mult > 1.01f) {
        return 1.01f;
    }
    return (mult < minMult) ? minMult : mult;
}
}   // namespace f4m_141244860

// @f4 0x141244940
namespace f4m_141244940 {
class VATS {
public:
    float GetPlayerUpdateMult() const;
};

extern "C" VATS* DAT_1458e2a30;
extern "C" float DAT_145b5b6d0;
extern SettingT<INISettingCollection> f1stPitchOffsetTarget_G;
extern SettingT<INISettingCollection> f1stPitchOffsetMultOnAccel_G;
extern SettingT<INISettingCollection> f1stPitchOffsetMultOnMaxSpeed_G;
extern SettingT<INISettingCollection> f1stPitchOffsetMultOffAccel_G;
extern SettingT<INISettingCollection> f1stPitchOffsetMultOffMaxSpeed_G;

namespace MovementUtils {
float QuadraticSmoothing(float current, float velocity, float target, float targetVelocity, float deltaTime,
                         float acceleration, float maxSpeed, float positionTolerance, float speedTolerance);
}

class FirstPersonState {
protected:
    void CalculatePitchOffsetMult(float target);

private:
    unsigned char cameraStateData[0x68];
    float fPitchOffsetMult;
    float fLastPitchOffsetMult;
};

// src: PC_PDB_2019 0x141244940
void FirstPersonState::CalculatePitchOffsetMult(float target) {
    const float frameTime = DAT_145b5b6d0;
    const float updateMult = DAT_1458e2a30->GetPlayerUpdateMult();
    const float deltaTime = updateMult * frameTime;
    if (!(deltaTime >= FLT_EPSILON))
        return;

    const float current = fPitchOffsetMult;
    const float velocity = (current - fLastPitchOffsetMult) / deltaTime;
    fLastPitchOffsetMult = current;

    float acceleration;
    float maxSpeed;
    if (target == 1.0f) {
        acceleration = f1stPitchOffsetMultOffAccel_G.uValue.f;
        maxSpeed = f1stPitchOffsetMultOffMaxSpeed_G.uValue.f;
    } else {
        acceleration = f1stPitchOffsetMultOnAccel_G.uValue.f;
        maxSpeed = f1stPitchOffsetMultOnMaxSpeed_G.uValue.f;
    }
    fPitchOffsetMult = MovementUtils::QuadraticSmoothing(current, velocity, target, 0.0f, deltaTime, acceleration,
                                                        maxSpeed, target * 0.01f, maxSpeed * 0.01f);
    const float minimum = f1stPitchOffsetTarget_G.uValue.f * 0.99f;
    if (fPitchOffsetMult > 1.01f)
        fPitchOffsetMult = 1.01f;
    else if (!(fPitchOffsetMult >= minimum))
        fPitchOffsetMult = minimum;
}
}   // namespace f4m_141244940

// @f4 0x141244a60
namespace f4m_141244a60 {
struct SceneNode141244a60 {
    char pad00[0x70];
    char localRotate[0x24];
};

struct HeadingTracker141244a60 {
    char pad00[0x50];
    SceneNode141244a60* node;
    char pad58[0xc];
    float delay;
    float scale;
    char pad6c[4];
    float value;
    float heading;
};

struct PlayerCharacter141244a60 {
    char pad00[0x48];
    char animGraphHolder[8];
};

extern PlayerCharacter141244a60* DAT_145aa4388;
extern float DAT_1438046d4;
extern char DAT_145adaf18[];
void FUN_141b926f0(void* rotate, float* x, float* y, float* z);
float FUN_140d98240(PlayerCharacter141244a60* player);
void FUN_141244b20(HeadingTracker141244a60* tracker);
void FUN_14081d410(void* holder, void* variable, float value);

// src: reasoned name (turns the node's heading plus the player's angle into a scaled heading and pushes the value)
void UpdateHeading_141244a60(HeadingTracker141244a60* tracker)
{
    if (tracker->node && tracker->delay == 0.0f) {
        float y = 0.0f;
        float z = 0.0f;
        float x = 0.0f;
        FUN_141b926f0(tracker->node->localRotate, &x, &y, &z);
        y += FUN_140d98240(DAT_145aa4388);
        tracker->heading = -(y * tracker->scale * DAT_1438046d4);
        FUN_141244b20(tracker);
        FUN_14081d410(DAT_145aa4388->animGraphHolder, DAT_145adaf18, tracker->value);
    }
}
}   // namespace f4m_141244a60

// @f4 0x141244b20
namespace f4m_141244b20 {
struct StateOwner;

extern StateOwner* DAT_145a5f668;
extern float DAT_143804870;   // approach rate per second
extern float DAT_145b5b6d4;   // frame time
extern float DAT_143804888;   // largest allowed lag behind the target

bool FUN_141b2bf40(StateOwner* state);

struct SmoothedValue {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    float current;   // +0x70
    float target;    // +0x74

    void FUN_141244b20();
};

// Moves the current value toward the target by a frame-scaled step, snapping when the step overshoots or when
// FUN_141b2bf40 reports true, and keeps it within the allowed lag of the target.
void SmoothedValue::FUN_141244b20() {
    if (current != target) {
        if (!FUN_141b2bf40(DAT_145a5f668)) {
            float step = DAT_145b5b6d4 * DAT_143804870;
            if (fabsf(step) > fabsf(target - current)) {
                current = target;
            } else if (target < current) {
                current = current - step;
            } else {
                current = current + step;
            }
            float lag = DAT_143804888;
            if (current - target > lag) {
                current = target + lag;
            } else if (target - current > lag) {
                current = target - lag;
            }
        } else {
            current = target;
        }
    }
}
}   // namespace f4m_141244b20
