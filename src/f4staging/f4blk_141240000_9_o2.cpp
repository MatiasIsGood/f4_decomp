// src/f4staging/f4blk_141240000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141249a10
namespace f4m_141249a10 {
void FUN_14082e820();

void FUN_141249a10(void)
{
    FUN_14082e820();
    return;
}
}   // namespace f4m_141249a10

// @f4 0x141249a20
namespace f4m_141249a20 {
class InputEvent {
public:
    virtual ~InputEvent();
    uint32_t eDevice;
    int32_t _DeviceID;
    int32_t eEventType;
    InputEvent* pNext;
    uint32_t uiTimeCode;
    uint32_t eHandled;
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* apEvent);
    uint8_t unk08;
    virtual void OnKinectEvent(const InputEvent* apEvent);
    virtual void OnDeviceConnectEvent(const InputEvent* apEvent);
    virtual void OnThumbstickEvent(const InputEvent* apEvent);
    virtual void OnCursorMoveEvent(const InputEvent* apEvent);
    virtual void OnMouseMoveEvent(const InputEvent* apEvent);
    virtual void OnCharEvent(const InputEvent* apEvent);
    virtual void OnButtonEvent(const InputEvent* apEvent);
    void HandleInputEvent(const InputEvent* apEvent);
};

class TESCamera {
public:
    virtual ~TESCamera();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    BSInputEventUser* pCurrentState;  // +0x28
    uint64_t unk30;
};

class BSInputEventReceiver {
public:
    virtual void PerformInputProcessing(const InputEvent* apQueueHead);
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

class PlayerCamera : public TESCamera, public BSInputEventReceiver {
public:
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    BSInputEventUser* pCameraState3;  // +0xf8 (CameraStatesA[3])
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    float fWorldFOV;
    float f1stPersonFOV;
    float fFOVAdjustCurrent;
    float fFOVAdjustTarget;
    float fFOVAdjustPerSec;
    float fFOVAnimatorAdjust;
    float fCollisionDistPercent;
    float fCurPlayerVisible;
    float bufferedCameraPosX;
    float bufferedCameraPosY;
    float bufferedCameraPosZ;
    float fHeading;
    float fTimeInPitchZero;
    float fOriginalPitchToZero;
    uint32_t uiFurnitureCollisionGroup;
    bool bAllowAutoVanityMode;
    bool bBowZoomedIn;
    bool bFreeRotationReady;
    bool bCameraPosBuffered;
    bool bZeroOutPitch;
    bool bAdjustFOV;
    bool bTrailerCameraMode;  // +0x1aa
    virtual void PerformInputProcessing(const InputEvent* apQueueHead);
};

// src: PC_PDB_2019 0x141249a20
void PlayerCamera::PerformInputProcessing(const InputEvent* apQueueHead)
{
    if (!pCurrentState || !apQueueHead)
        return;
    for (const InputEvent* ev = apQueueHead; ev; ev = ev->pNext) {
        if (ev->eHandled == 2)
            continue;
        BSInputEventUser* st = pCurrentState;
        if (st->unk08 && st->ShouldHandleEvent(ev)) {
            switch (ev->eEventType) {
            case 0: st->OnButtonEvent(ev); break;
            case 3: st->OnCharEvent(ev); break;
            case 1: st->OnMouseMoveEvent(ev); break;
            case 2: st->OnCursorMoveEvent(ev); break;
            case 4: st->OnThumbstickEvent(ev); break;
            case 5: st->OnDeviceConnectEvent(ev); break;
            case 6: st->OnKinectEvent(ev); break;
            }
        }
        if (bTrailerCameraMode)
            pCameraState3->HandleInputEvent(ev);
    }
}
}   // namespace f4m_141249a20

// @f4 0x141249b50
namespace f4m_141249b50 {
// src: PC_PDB_2019 0x141249b50

extern "C" __declspec(thread) char DAT_146a8d539;
extern "C" const float DAT_145adb07c;
extern "C" const hkVector4f DAT_143828470;

class TESCamera {
public:
    virtual void SetEnabled(bool abEnabled);
};

struct hknpBodyId {
    unsigned int m_value;
};
struct hknpActivationBehavior { enum Enum { ACTIVE = 1 }; };

class hknpBSWorld {
public:
    void setBodyPosition(hknpBodyId id, hkVector4f const& pos, hknpActivationBehavior::Enum activation);
    void setBodyVelocity(hknpBodyId id, hkVector4f const& vel, hkVector4f const& vel2);
};

extern "C" {
void FUN_141d6d890(void* p);
void FUN_141d6d8b0(void* p);
void FUN_141d6d8f0(void* p);
}

struct PosSource { char m_pad00[0xa0]; float m_x, m_y, m_z; };

class PlayerCamera : public TESCamera {
public:
    char m_pad08[0x18];
    PosSource* m_source;              // 0x20
    char m_pad28[0x120];
    hknpBodyId m_bodyId;              // 0x148
    char m_pad14c[0xc];
    hknpBSWorld* m_world;             // 0x158
    void SetEnabled(bool abEnabled);
};

void PlayerCamera::SetEnabled(bool abEnabled)
{
    TESCamera::SetEnabled(abEnabled);
    if (abEnabled)
        return;

    PosSource* src = m_source;
    if (!src)
        return;
    void* token = m_world;
    if (!token)
        return;
    if (m_bodyId.m_value == 0x7fffffff)
        return;

    int mode = 1;
    if (!DAT_146a8d539)
    {
        FUN_141d6d890(token);
    }
    else
    {
        token = 0;
        mode = 2;
    }

    struct Vec4 { float x, y, z, w; } pos;
    float s = DAT_145adb07c;
    pos.x = s * src->m_x;
    pos.y = s * src->m_y;
    pos.z = s * src->m_z;
    pos.w = 0.0f;
    m_world->setBodyPosition(m_bodyId, *(hkVector4f const*)&pos, hknpActivationBehavior::ACTIVE);
    m_world->setBodyVelocity(m_bodyId, DAT_143828470, DAT_143828470);

    if (token)
    {
        if (mode == 0)
            FUN_141d6d8f0(token);
        else
            FUN_141d6d8b0(token);
    }
}
}   // namespace f4m_141249b50

// @f4 0x141249c90
namespace f4m_141249c90 {
// src: reasoned layout from this function: the UI's open-menu count at +0x1E0
struct PlayerCameraUIView {
    uint8_t unk000[0x1e0];
    uint32_t unk1E0;   // 1E0
};

// src: reasoned layout from this function: the player camera singleton (two targets compared)
struct PlayerCameraTargetsView {
    uint8_t unk00[0x28];
    void* unk28;       // 28
    uint8_t unk30[0xc8];
    void* unkF8;       // F8
};

// src: RTTI (PlayerCamera's event-sink base at +0x48); fields from this function
struct PlayerCameraSinkView {
    uint8_t unk000[0x15c];
    bool unk15C;       // 15C
};

class PlayerCamera;
class PlayerTutorialManager;
extern PlayerCameraUIView* DAT_1458d0898;          // the UI
extern PlayerCameraTargetsView* DAT_1458ceb28;     // the player camera
extern PlayerTutorialManager* DAT_1459da218;       // the manager asked first
bool FUN_140f42a90(PlayerTutorialManager* manager);  // whether the change may happen
void FUN_14124e6d0(PlayerCamera* camera);            // the camera's update on the event
void FUN_14124e740(PlayerCamera* camera);            // the camera's update when the event is off

// src: RTTI (slot 1 of PlayerCamera's vtable for its event-sink base at +0x48); the function's name is not known.
// Runs the off update for a cleared event; otherwise, with +0x15C set, the manager agreeing, the two camera targets
// not the same and no menus open, runs the camera's update. Continues the event chain (0).
uint32_t FUN_141249c90(PlayerCameraSinkView* sink, const bool* event)
{
    if (*event) {
        if (sink->unk15C && FUN_140f42a90(DAT_1459da218)) {
            PlayerCameraTargetsView* targets = DAT_1458ceb28;
            if ((!targets->unk28 || targets->unk28 != targets->unkF8) && DAT_1458d0898->unk1E0 <= 0) {
                FUN_14124e6d0(reinterpret_cast<PlayerCamera*>(reinterpret_cast<char*>(sink) - 0x48));
            }
        }
    } else {
        FUN_14124e740(reinterpret_cast<PlayerCamera*>(reinterpret_cast<char*>(sink) - 0x48));
    }
    return 0;
}
}   // namespace f4m_141249c90

// @f4 0x141249d10
namespace f4m_141249d10 {
uint64_t FUN_14124e740(uint64_t);

extern uint64_t DAT_1458ceb28;

uint32_t FUN_141249d10(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x4);
    if ((value1 & 0x20) == 0) {
        return 0;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg2);
    if ((value2 & 0x20) != 0) {
        return 0;
    }
    const uint64_t value3 = DAT_1458ceb28;
    FUN_14124e740(value3);
    return 0;
}
}   // namespace f4m_141249d10

// @f4 0x141249d40
namespace f4m_141249d40 {
uint64_t FUN_14124e740(uint64_t);

extern uint64_t DAT_1458ceb28;

uint32_t FUN_141249d40(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x4);
    if ((value1 & 8) == 0) {
        return 0;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg2);
    if ((value2 & 8) != 0) {
        return 0;
    }
    const uint64_t value3 = DAT_1458ceb28;
    FUN_14124e740(value3);
    return 0;
}
}   // namespace f4m_141249d40

// @f4 0x141249f70
namespace f4m_141249f70 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float FUN_141249f70(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0xE0));
    if (value1 != 0) {
        char* value5 = *reinterpret_cast<char**>(value1);
        return (*reinterpret_cast<float (***)(char*)>(value1))[13](value1);
    }
    float value2 = DAT_145c08da0;
    *reinterpret_cast<float*>(arg1) = value2;
    float value3 = DAT_145c08da4;
    *reinterpret_cast<float*>((arg1 + 0x4)) = value3;
    float value4 = DAT_145c08da8;
    *reinterpret_cast<float*>((arg1 + 0x8)) = value4;
    return value4;
}
}   // namespace f4m_141249f70

// @f4 0x141249fb0
namespace f4m_141249fb0 {
struct Object141249fb0 {
    char pad00[0xe0];
    void* child;       // e0
    void FUN_141249fb0(float* out);
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
void FUN_141244460(void* child, float* out);

void Object141249fb0::FUN_141249fb0(float* out)
{
    void* c = child;
    if (c) {
        FUN_141244460(c, out);
        return;
    }
    out[0] = DAT_145c08da0;
    out[1] = DAT_145c08da4;
    out[2] = DAT_145c08da8;
}
}   // namespace f4m_141249fb0

// @f4 0x141249ff0
namespace f4m_141249ff0 {
// src: reasoned name (sibling accessors at 0x141249f70/0x141249fb0 read the same field)
// A vector (x, y, z) is taken from the object held in the owner's field at 0xe0, or from the three
// module-level defaults when that object is absent.

struct Vector3f {
    float x;
    float y;
    float z;
};

class VectorHolder {
public:
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    Vector3f position;   // 0x40
};

class VectorOwner {
public:
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    int unk9c;
    int unka0;
    int unka4;
    int unka8;
    int unkac;
    int unkb0;
    int unkb4;
    int unkb8;
    int unkbc;
    int unkc0;
    int unkc4;
    int unkc8;
    int unkcc;
    int unkd0;
    int unkd4;
    int unkd8;
    int unkdc;
    VectorHolder* holder;   // 0xe0

    void FUN_141249ff0(Vector3f& out);
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void VectorOwner::FUN_141249ff0(Vector3f& out)
{
    if (holder)
        out = holder->position;
    else {
        out.x = DAT_145c08da0;
        out.y = DAT_145c08da4;
        out.z = DAT_145c08da8;
    }
}
}   // namespace f4m_141249ff0
