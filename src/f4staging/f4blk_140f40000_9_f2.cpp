// src/f4staging/f4blk_140f40000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include <new>
#include <stdlib.h>
#include "TESForm.h"
#include "NiRefObject.h"

// @f4 0x140f49510
namespace f4m_140f49510 {
// AutoMoveHandler::HandleEvent(const ButtonEvent*): when the auto-move button is let go (value 0, held time not
// negative), auto-move is switched on or off; the event is marked as fully used (2).
// src: modding community (CommonLibF4: BSInputEventUser's button HandleEvent is vtable slot 8; ButtonEvent's value
// and held-down time)

// A button was pressed, held or let go.  src: modding community (InputEvent / ButtonEvent layout)
struct ButtonEvent_140f49510 {
    uint64_t unk00;         // 00
    uint64_t unk08;         // 08
    uint64_t unk10;         // 10
    uint64_t unk18;         // 18
    uint32_t unk20;         // 20
    uint32_t handled;       // 24
    uint64_t unk28;         // 28
    uint32_t idCode;        // 30
    uint32_t unk34;         // 34
    float    value;         // 38: 0 when let go
    float    heldDownSecs;  // 3C
};

// The player controls' shared input state.  src: modding community (PlayerControlsData)
struct PlayerControlsData_140f49510 {
    uint64_t unk00;     // 00
    uint64_t unk08;     // 08
    uint64_t unk10;     // 10
    uint64_t unk18;     // 18
    uint64_t unk20;     // 20
    uint64_t unk28;     // 28
    uint64_t unk30;     // 30
    uint64_t unk38;     // 38
    uint32_t unk40;     // 40
    bool     autoMove;  // 44
};

// Handles the auto-move control.  src: RTTI
class AutoMoveHandler {
public:
    virtual void HandleEvent(ButtonEvent_140f49510* a_event);

    uint64_t                      unk08;  // 08
    PlayerControlsData_140f49510* data;   // 10
};

void AutoMoveHandler::HandleEvent(ButtonEvent_140f49510* a_event)
{
    if (a_event->value == 0.0f && a_event->heldDownSecs >= 0.0f) {
        data->autoMove = !data->autoMove;
    }
    a_event->handled = 2;
}
}   // namespace f4m_140f49510

// @f4 0x140f49540
namespace f4m_140f49540 {
struct StringRef_140f49540
{
    void* value;
};

struct Action_140f49540
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual StringRef_140f49540* unk10() = 0;
    uint64_t unk08Data;
    uint64_t unk10Data;
    uint64_t unk18Data;
    uint32_t unk20Data;
    uint32_t phase;
    uint64_t unk28Data;
    uint64_t unk30Data;
    float magnitude;
    float threshold;
};

struct State_140f49540
{
    uint64_t unk00Data;
    uint64_t unk08Data;
    uint64_t unk10Data;
    uint64_t unk18Data;
    uint64_t unk20Data;
    uint8_t mode;
};

extern "C" {
extern uint32_t DAT_145ad4338;
extern void* DAT_145ad4330;
extern uint32_t DAT_145ad42f8;
extern void* DAT_145ad42f0;
extern uint8_t DAT_142be59c0;
extern uint8_t DAT_142be5980;
extern void* DAT_145aa4388;
extern float DAT_142c48d60;
extern float DAT_142c4b1f0;
extern float DAT_142c54428;
extern char DAT_142d490e8[];
extern char DAT_142d490c8[];
void FUN_141b41d40(void* str, const char* value);
void FUN_142936bcc(void* registry);
void FUN_140eb0260(void* target, uint8_t index, float value);
}

void FUN_140f49540(State_140f49540* source, Action_140f49540* action)
{
    if ((DAT_145ad4338 & 1) == 0)
    {
        DAT_145ad4338 |= 1;
        FUN_141b41d40(&DAT_145ad4330, DAT_142d490e8);
        FUN_142936bcc(&DAT_142be59c0);
    }

    StringRef_140f49540* ref = action->unk10();
    if (ref->value == DAT_145ad4330)
    {
        if (action->magnitude == 0.0f && action->threshold >= 0.0f)
            source->mode = (source->mode + 1) % 3;
    }
    else
    {
        if ((DAT_145ad42f8 & 1) == 0)
        {
            DAT_145ad42f8 |= 1;
            FUN_141b41d40(&DAT_145ad42f0, DAT_142d490c8);
            FUN_142936bcc(&DAT_142be5980);
        }

        StringRef_140f49540* other = action->unk10();
        float scale = (other->value == DAT_145ad42f0) ? DAT_142c48d60 : DAT_142c4b1f0;
        FUN_140eb0260(DAT_145aa4388, source->mode, scale * action->magnitude * DAT_142c54428);
    }

    action->phase = 2;
}
}   // namespace f4m_140f49540

// @f4 0x140f49670
namespace f4m_140f49670 {
// The player singleton and the sound/notification owner.  src: reasoned name
extern "C" void* DAT_145aa4388;
extern "C" void* DAT_1459da218;

// Actor and weapon-state probes used to decide whether the jump is instant.
// src: reasoned name
extern "C" void* FUN_140d73a00(void* player);
extern "C" bool FUN_140024370(void* player);
extern "C" bool FUN_140e23070(void* subobject, uint32_t mask);
extern "C" void FUN_140d73770(void* player, float value);
extern "C" void FUN_140f42fe0(void* owner, uint32_t id, uint32_t mode);

// The jump parameters handed to the handler: the height, the offset from the
// ground and the result word the handler always arms.  src: reasoned name
struct JumpParams {
    uint8_t pad024[0x24];
    int32_t m_iJumpState;     // 0x24
    uint8_t pad028[0x10];
    float m_fHeight;          // 0x38
    float m_fGroundOffset;    // 0x3c
};

// JumpHandler state: whether the airborne transition was already reported.
// src: reasoned name
struct JumpHandler {
    uint8_t pad020[0x20];
    uint8_t m_bAirborneReported;    // 0x20
};

// Handles the jump transition for this frame: an instant jump when the actor
// leaves the ground without an offset, otherwise tracks the airborne report.
// src: JumpHandler, virtual function slot 8 (RTTI)
void FUN_140f49670(JumpHandler* self, JumpParams* params)
{
    float height = params->m_fHeight;

    if (height != 0.0f && params->m_fGroundOffset == 0.0f) {
        void* actor = FUN_140d73a00(DAT_145aa4388);
        bool skipAnimation = ((*(uint32_t*)((char*)actor + 0x300) >> 10) & 1) ? true : false;
        if ((actor != 0 && skipAnimation)
            || FUN_140024370(DAT_145aa4388)
            || FUN_140e23070((char*)DAT_145aa4388 + 0x128, 0x400))
            FUN_140d73770(DAT_145aa4388, -FLT_MAX);
    } else if (!self->m_bAirborneReported && height != 0.0f && params->m_fGroundOffset >= 0.4f) {
        FUN_140f42fe0(DAT_1459da218, 0x8c, 2);
        self->m_bAirborneReported = 1;
    } else if (height == 0.0f && params->m_fGroundOffset >= 0.0f) {
        self->m_bAirborneReported = 0;
    }

    params->m_iJumpState = 1;
}
}   // namespace f4m_140f49670

// @f4 0x140f49830
namespace f4m_140f49830 {
// LookHandler::HandleEvent(const ThumbstickEvent*): the look stick. When the stick is pushed past 0.05 on either axis
// while the camera-side check allows it (DAT_1458ceb30, FUN_140ca3090) and the player is in the state FUN_140ea3ac0
// tests, FUN_140ea3ae0 runs on the player. Unless the player is in that state, the stick's x and y become the look
// input in the player controls' data. The event is marked handled.
// src: modding community (CommonLibF4: BSInputEventUser's thumbstick HandleEvent is vtable slot 4; the event's
// handled field)

// A thumbstick moved.  src: modding community (InputEvent / ThumbstickEvent layout)
struct ThumbstickEvent_140f49830 {
    uint64_t unk00;    // 00
    uint64_t unk08;    // 08
    uint64_t unk10;    // 10
    uint64_t unk18;    // 18
    uint32_t unk20;    // 20
    uint32_t handled;  // 24: 1 = handled
    uint64_t unk28;    // 28
    uint32_t idCode;   // 30
    uint32_t unk34;    // 34
    float    x;        // 38
    float    y;        // 3C
};

// The player controls' shared input state.  src: modding community (PlayerControlsData)
struct PlayerControlsData_140f49830 {
    uint64_t unk00;  // 00
    float    lookX;  // 08
    float    lookY;  // 0C
};

struct Player_140f49830 {
    bool FUN_140ea3ac0();  // (reasoned) a state in which the stick does not look around
    void FUN_140ea3ae0();
};

struct CameraSide_140f49830 {
    bool FUN_140ca3090();

    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint32_t unk48;  // 48
    bool     active; // 4C
};

extern Player_140f49830*     DAT_145aa4388;  // the player
extern CameraSide_140f49830* DAT_1458ceb30;

// Handles the look controls.  src: RTTI
class LookHandler {
public:
    virtual void HandleEvent(ThumbstickEvent_140f49830* a_event);

    uint64_t                     unk08;  // 08
    PlayerControlsData_140f49830* data;   // 10
};

void LookHandler::HandleEvent(ThumbstickEvent_140f49830* a_event)
{
    if (DAT_1458ceb30->active && (a_event->x > 0.05f || a_event->y > 0.05f) && DAT_145aa4388->FUN_140ea3ac0() &&
        DAT_1458ceb30->FUN_140ca3090()) {
        DAT_145aa4388->FUN_140ea3ae0();
    }
    if (!DAT_145aa4388->FUN_140ea3ac0()) {
        data->lookX = a_event->x;
        data->lookY = a_event->y;
    }
    a_event->handled = 1;
}
}   // namespace f4m_140f49830

// @f4 0x140f498d0
namespace f4m_140f498d0 {
// src: PC_PDB_2019 0x140f498d0
struct ButtonEvent {
    virtual void Unk00() = 0;
    virtual void Unk08() = 0;
    virtual const void* GetName() const = 0;
    uint8_t unk08[0x1c];
    mutable uint32_t id;
    uint8_t unk28[0x10];
    float fValue;
    float fHeldDownSecs;
};

class HeldStateHandler {
public:
    virtual ~HeldStateHandler() {}
    virtual void HandleEvent(const ButtonEvent* apEvent) = 0;
    uint8_t unk10[0x20];
};

class MeleeThrowHandler : public HeldStateHandler {
public:
    bool bButtonHoldDebounce;
    bool bPressRegistered;
    bool bQueueThrow;
    virtual void HandleEvent(const ButtonEvent* apEvent);
};

struct WeaponObject_140f498d0 {
    uint8_t unk00[0x2cf];
    uint8_t unk2cf;
};

struct RefCounted_140f498d0 {
    virtual void Release(uint32_t flags) = 0;
    long refCount;
};

struct ObjectInstance_140f498d0 {
    WeaponObject_140f498d0* object;
    RefCounted_140f498d0* refCounted;
};

struct ActorValue_140f498d0 {
    uint8_t unk00[0x190];
    void* unk190;
};

struct PowerArmorComponent_140f498d0 {
    virtual void Unk00();
    virtual float SetValue(void* value);
};

struct Actor_140f498d0 {
    virtual void Unk000() = 0; virtual void Unk008() = 0; virtual void Unk010() = 0; virtual void Unk018() = 0;
    virtual void Unk020() = 0; virtual void Unk028() = 0; virtual void Unk030() = 0; virtual void Unk038() = 0;
    virtual void Unk040() = 0; virtual void Unk048() = 0; virtual void Unk050() = 0; virtual void Unk058() = 0;
    virtual void Unk060() = 0; virtual void Unk068() = 0; virtual void Unk070() = 0; virtual void Unk078() = 0;
    virtual void Unk080() = 0; virtual void Unk088() = 0; virtual void Unk090() = 0; virtual void Unk098() = 0;
    virtual void Unk0a0() = 0; virtual void Unk0a8() = 0; virtual void Unk0b0() = 0; virtual void Unk0b8() = 0;
    virtual void Unk0c0() = 0; virtual void Unk0c8() = 0; virtual void Unk0d0() = 0; virtual void Unk0d8() = 0;
    virtual void Unk0e0() = 0; virtual void Unk0e8() = 0; virtual void Unk0f0() = 0; virtual void Unk0f8() = 0;
    virtual void Unk100() = 0; virtual void Unk108() = 0; virtual void Unk110() = 0; virtual void Unk118() = 0;
    virtual void Unk120() = 0; virtual void Unk128() = 0; virtual void Unk130() = 0; virtual void Unk138() = 0;
    virtual void Unk140() = 0; virtual void Unk148() = 0; virtual void Unk150() = 0; virtual void Unk158() = 0;
    virtual void Unk160() = 0; virtual void Unk168() = 0; virtual void Unk170() = 0; virtual void Unk178() = 0;
    virtual void Unk180() = 0; virtual void Unk188() = 0; virtual void Unk190() = 0; virtual void Unk198() = 0;
    virtual void Unk1a0() = 0; virtual void Unk1a8() = 0; virtual void Unk1b0() = 0; virtual void Unk1b8() = 0;
    virtual void Unk1c0() = 0; virtual void Unk1c8() = 0; virtual void Unk1d0() = 0; virtual void Unk1d8() = 0;
    virtual void Unk1e0() = 0; virtual void Unk1e8() = 0; virtual void Unk1f0() = 0; virtual void Unk1f8() = 0;
    virtual void Unk200() = 0; virtual void Unk208() = 0; virtual void Unk210() = 0; virtual void Unk218() = 0;
    virtual void Unk220() = 0; virtual void Unk228() = 0; virtual void Unk230() = 0; virtual void Unk238() = 0;
    virtual void Unk240() = 0; virtual void Unk248() = 0; virtual void Unk250() = 0; virtual void Unk258() = 0;
    virtual void Unk260() = 0; virtual void Unk268() = 0; virtual void Unk270() = 0; virtual void Unk278() = 0;
    virtual void Unk280() = 0; virtual void Unk288() = 0; virtual void Unk290() = 0; virtual void Unk298() = 0;
    virtual void Unk2a0() = 0; virtual void Unk2a8() = 0; virtual void Unk2b0() = 0; virtual void Unk2b8() = 0;
    virtual void Unk2c0() = 0; virtual void Unk2c8() = 0; virtual void Unk2d0() = 0; virtual void Unk2d8() = 0;
    virtual void Unk2e0() = 0; virtual void Unk2e8() = 0; virtual void Unk2f0() = 0; virtual void Unk2f8() = 0;
    virtual void Unk300() = 0; virtual void Unk308() = 0; virtual void Unk310() = 0; virtual void Unk318() = 0;
    virtual void Unk320() = 0; virtual void Unk328() = 0; virtual void Unk330() = 0; virtual void Unk338() = 0;
    virtual void Unk340() = 0; virtual void Unk348() = 0; virtual void Unk350() = 0; virtual void Unk358() = 0;
    virtual void Unk360() = 0; virtual void Unk368() = 0; virtual void Unk370() = 0; virtual void Unk378() = 0;
    virtual void Unk380() = 0; virtual void Unk388() = 0; virtual void Unk390() = 0; virtual void Unk398() = 0;
    virtual void Unk3a0() = 0; virtual void Unk3a8() = 0; virtual void Unk3b0() = 0; virtual void Unk3b8() = 0;
    virtual void Unk3c0() = 0; virtual void Unk3c8() = 0; virtual void Unk3d0() = 0; virtual void Unk3d8() = 0;
    virtual void Unk3e0() = 0; virtual void Unk3e8() = 0; virtual void Unk3f0() = 0; virtual void Unk3f8() = 0;
    virtual void Unk400() = 0; virtual void Unk408() = 0; virtual void Unk410() = 0; virtual void Unk418() = 0;
    virtual void Unk420() = 0; virtual void Unk428() = 0; virtual void Unk430() = 0; virtual void Unk438() = 0;
    virtual void Unk440() = 0; virtual void Unk448() = 0; virtual void Unk450() = 0; virtual void Unk458() = 0;
    virtual void Unk460() = 0; virtual void Unk468() = 0; virtual void Unk470() = 0; virtual void Unk478() = 0;
    virtual void Unk480() = 0; virtual void Unk488() = 0; virtual void Unk490() = 0; virtual void Unk498() = 0;
    virtual void Unk4a0() = 0; virtual void Unk4a8() = 0; virtual void Unk4b0() = 0; virtual void Unk4b8() = 0;
    virtual void Unk4c0() = 0; virtual void Unk4c8() = 0; virtual void Unk4d0() = 0; virtual void Unk4d8() = 0;
    virtual void Unk4e0() = 0; virtual void Unk4e8() = 0; virtual void Unk4f0() = 0; virtual void Unk4f8() = 0;
    virtual void Unk500() = 0; virtual void Unk508() = 0; virtual void Unk510() = 0; virtual void Unk518() = 0;
    virtual void Unk520() = 0; virtual void Unk528() = 0; virtual void Unk530() = 0; virtual void Unk538() = 0;
    virtual void Unk540() = 0; virtual void Unk548() = 0; virtual void Unk550() = 0; virtual void Unk558() = 0;
    virtual void Unk560() = 0; virtual void Unk568() = 0; virtual void Unk570() = 0; virtual void Unk578() = 0;
    virtual void Unk580() = 0; virtual void Unk588() = 0; virtual void Unk590() = 0; virtual void Unk598() = 0;
    virtual void Unk5a0() = 0; virtual void Unk5a8() = 0; virtual void Unk5b0() = 0; virtual void Unk5b8() = 0;
    virtual void Unk5c0() = 0; virtual void Unk5c8() = 0; virtual void Unk5d0() = 0; virtual void Unk5d8() = 0;
    virtual void Unk5e0() = 0; virtual void Unk5e8() = 0; virtual void Unk5f0() = 0; virtual void Unk5f8() = 0;
    virtual void Unk600() = 0; virtual void Unk608() = 0; virtual void Unk610() = 0; virtual void Unk618() = 0;
    virtual void Unk620() = 0; virtual void Unk628() = 0; virtual void Unk630() = 0; virtual void Unk638() = 0;
    virtual void Unk640() = 0;
    virtual void HandleAction(uint8_t enabled) = 0;
    uint8_t unk08[0x50];
    PowerArmorComponent_140f498d0 powerArmor;
    uint8_t unk60[0xd4];
    uint32_t flags134;
    uint8_t pad138[0x1c8];
    void* field300;
};

extern Actor_140f498d0* DAT_145aa4388;
ActorValue_140f498d0* FUN_14006b1f0();
bool FUN_1409cc980(Actor_140f498d0* actor);
void FUN_1409cbc40(Actor_140f498d0* actor);
void* FUN_1401e2d10();
uint8_t FUN_140da6600(Actor_140f498d0* actor, void* perk);

struct Controls_140f498d0 { uint8_t unk00; };
extern Controls_140f498d0* DAT_1459da218;
bool FUN_140f42ef0(Controls_140f498d0* controls, uint32_t action);
bool FUN_140f42fe0(Controls_140f498d0* controls, uint32_t action, uint32_t count);

void FUN_1402f7b50(ObjectInstance_140f498d0* instance, void* form, void* data);
void FUN_140f47210(void* manager, uint8_t action, ObjectInstance_140f498d0** out);
void FUN_140ec7bc0(ObjectInstance_140f498d0* instance);
void FUN_140ec4930();
bool FUN_140560d00(uint32_t entryPoint, Actor_140f498d0* actor, float* value);

class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    void* data;
};
extern BSFixedString DAT_145ad42d0;
extern uint32_t DAT_145ad42d8;
extern uint8_t DAT_142be5920;
extern float DAT_14379a648;

struct Sound_140f498d0 { uint8_t data; };
extern Sound_140f498d0* DAT_1459dbd50;
void FUN_1412be3f0(Sound_140f498d0* sound, bool play);

struct Factory_140f498d0 { uint8_t unk00[0x10]; };
struct EventSource_140f498d0 { uint8_t unk00[0x10]; };
extern Factory_140f498d0 DAT_145a601d0;
extern EventSource_140f498d0* DAT_1458cec18;
struct Helper_140f498d0 { uint8_t unk00[0x10]; uint8_t target; };
extern Helper_140f498d0* DAT_145a601b8;
Helper_140f498d0* FUN_140a04800(void* factory, uint8_t* source);
void FUN_140f4b7f0(uint8_t* target, bool* flag);


struct BoolEvt_ { bool v; };
struct ThrowLambda { ObjectInstance_140f498d0** out; };
void FUN_140f47210(void* manager, uint8_t action, ThrowLambda* lambda);
inline void ForEachEquipped_(void* m, uint8_t a, ObjectInstance_140f498d0** o) { ThrowLambda f; f.out = o; FUN_140f47210(m, a, &f); }
void HandleEvent(MeleeThrowHandler* self, const ButtonEvent* apEvent);
void HandleEvent(MeleeThrowHandler* self, const ButtonEvent* apEvent)
{
    if (0.0f != apEvent->fValue && 0.0f == apEvent->fHeldDownSecs)
    {
        self->bButtonHoldDebounce = 0;
        self->bPressRegistered = 1;
    }

    if (self->bPressRegistered && !self->bButtonHoldDebounce &&
        0.0f != apEvent->fValue && apEvent->fHeldDownSecs >= DAT_14379a648)
    {
        ObjectInstance_140f498d0 thrownWeapon;
        FUN_1402f7b50(&thrownWeapon, 0, 0);
        ObjectInstance_140f498d0* candidate = &thrownWeapon;
        ForEachEquipped_(DAT_145aa4388->field300, 0x2b, &candidate);

        if (thrownWeapon.object)
        {
            if (FUN_140f42ef0(DAT_1459da218, 0x76))
            {
                float fshowGrenadeTrajectory = 0.0f;
                if (thrownWeapon.object->unk2cf == 0xa &&
                    FUN_140560d00(0x85, DAT_145aa4388, &fshowGrenadeTrajectory) &&
                    fshowGrenadeTrajectory > 0.0f)
                    FUN_140ec7bc0(&thrownWeapon);

                FUN_1412be3f0(DAT_1459dbd50, true);
                self->bButtonHoldDebounce = true;
                self->bQueueThrow = true;
            }
        }
        else
        {
            bool entered = false;
            if (FUN_1409cc980(DAT_145aa4388))
            {
                Actor_140f498d0* p1 = DAT_145aa4388;
                ActorValue_140f498d0* av = FUN_14006b1f0();
                if (p1->powerArmor.SetValue(av->unk190) > 0.0f && FUN_1401e2d10())
                {
                    Actor_140f498d0* p2 = DAT_145aa4388;
                    if (FUN_140da6600(p2, FUN_1401e2d10()))
                    {
                        FUN_1409cbc40(DAT_145aa4388);
                        self->bButtonHoldDebounce = true;
                        entered = true;
                    }
                }
            }
            if (entered) {}
            else if (((int)(DAT_145aa4388->flags134 >> 1) & 7) < 3)
                DAT_145aa4388->HandleAction(1);
            else if (!FUN_140f42fe0(DAT_1459da218, 0x3e, 2))
                self->bButtonHoldDebounce = FUN_140f42fe0(DAT_1459da218, 0x70, 2);
        }

        RefCounted_140f498d0* ref = thrownWeapon.refCounted;
        if (ref && _InterlockedDecrement(&ref->refCount) == 0)
            ref->Release(1);
    }

    if (0.0f == apEvent->fValue && 0.0f <= apEvent->fHeldDownSecs)
    {
        if (!(DAT_145ad42d8 & 1))
        {
            DAT_145ad42d8 |= 1;
            new (&DAT_145ad42d0) BSFixedString("ForceRelease");
            atexit((void (*)())&DAT_142be5920);
        }

        const void* name = apEvent->GetName();
        if (*(void* const*)name != DAT_145ad42d0.data)
        {
            if (!self->bButtonHoldDebounce && self->bPressRegistered &&
                !FUN_140f42fe0(DAT_1459da218, 0x3e, 2))
            {
                if (((int)(DAT_145aa4388->flags134 >> 1) & 7) < 3)
                    DAT_145aa4388->HandleAction(1);
                else
                    FUN_140f42fe0(DAT_1459da218, 0x70, 2);
            }
            else if (self->bQueueThrow)
            {
                if (!FUN_140f42fe0(DAT_1459da218, 0x76, 2))
                    FUN_140ec4930();
            }

            if (self->bPressRegistered)
            {
                BoolEvt_ evt = BoolEvt_();
                Helper_140f498d0* helper = DAT_145a601b8;
                if (!helper)
                {
                    helper = FUN_140a04800(&DAT_145a601d0, DAT_1458cec18->unk00 + 0x10);
                    DAT_145a601b8 = helper;
                }
                FUN_140f4b7f0(&helper->target, &evt.v);
            }
        }
        else if (self->bQueueThrow)
            FUN_140ec4930();

        self->bButtonHoldDebounce = false;
        self->bPressRegistered = false;
        self->bQueueThrow = false;
    }

    apEvent->id = 2;
}
}   // namespace f4m_140f498d0

// @f4 0x140f49c20
namespace f4m_140f49c20 {
extern "C" unsigned int DAT_145a591d8;
extern "C" char DAT_145a591d0;
extern "C" const char DAT_142d07ba8[];
extern "C" void FUN_141b41d40(void* str, const char* text);
extern "C" void FUN_142936bcc(void (*fn)());
extern "C" void FUN_142bc3a90();
extern "C" void* FUN_14083d480();
extern "C" void* FUN_14083d6b0();
extern "C" void* FUN_14083d710();

struct BSFixedString
{
	const char* p;
	bool operator==(const BSFixedString& other) const { return p == other.p; }
};

struct ButtonEvent
{
	void** vptr;
	char pad1[0x24 - 8];
	mutable int handled;
	char pad2[0x38 - 0x28];
	float value38;
	float value3c;
};

struct HandlerData
{
	char pad0[4];
	float x;
	char pad1[0x44 - 8];
	char flag44;
};

struct MovementHandler
{
	char pad0[0x10];
	HandlerData* data;
};

// src: PC_PDB_2019 0x140f49c20
void FUN_140f49c20(MovementHandler* self, const ButtonEvent* event)
{
	if (event->value38 == 0.0f || 0.0f > event->value3c)
	{
		event->handled = 1;
		return;
	}

	unsigned int guard = DAT_145a591d8;
	if ((guard & 1) == 0)
	{
		DAT_145a591d8 = guard | 1;
		FUN_141b41d40(&DAT_145a591d0, DAT_142d07ba8);
		FUN_142936bcc(FUN_142bc3a90);
	}

	typedef BSFixedString* (__fastcall *PFN)(const ButtonEvent*);
	BSFixedString* evt = ((PFN*)*(void***)event)[2](event);
	BSFixedString* forward = (BSFixedString*)&DAT_145a591d0;
	if (*evt == *forward)
	{
		self->data->x = 1.0f;
		self->data->flag44 = 0;
		event->handled = 1;
		return;
	}

	{
		BSFixedString* back = (BSFixedString*)FUN_14083d480();
		evt = ((PFN*)*(void***)event)[2](event);
		if (*evt == *back)
		{
			self->data->x = -1.0f;
			self->data->flag44 = 0;
			event->handled = 1;
			return;
		}
	}

	BSFixedString* left = (BSFixedString*)FUN_14083d6b0();
	evt = ((PFN*)*(void***)event)[2](event);
	if (*evt == *left)
	{
		*(float*)self->data = -1.0f;
		event->handled = 1;
		return;
	}

	BSFixedString* right = (BSFixedString*)FUN_14083d710();
	evt = ((PFN*)*(void***)event)[2](event);
	if (*evt == *right)
		*(float*)self->data = 1.0f;
	event->handled = 1;
}
}   // namespace f4m_140f49c20

// @f4 0x140f49d80
namespace f4m_140f49d80 {
class BSHandleRefObject : public NiRefObject {
public:
    void Release() {
        if (!(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff))
            DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceState[0xe0-0x30];
    TESForm* pObjectReference;
};
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->Release(); }
    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }
    void reset() {
        if (ptr) {
            NiPointer previous;
            previous.ptr = ptr;
            ptr = 0;
        }
    }
    void Set(T* value) {
        T* old = ptr;
        if (old != value) {
            if (value) value->IncRefCount();
            ptr = value;
            if (old) old->Release();
        }
    }
};
template<unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
    unsigned value;
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}
};
template<class T, class H> class BSPointerHandle : public H {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
class HandleManager;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.reset();
    return out.ptr != 0;
  }
};

template<class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& handle) throw() {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, *this);
    }
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *data = spInstanceData;
    if (data && !_InterlockedDecrement(&data->refCount))
      delete data;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};
class BGSEquipIndex {
public:
  unsigned index;
};

class TESAmmo { public: static bool GetReloadsWithAmmoRef(const TESAmmo*) throw(); };
class TESObjectWEAP : public TESForm {
public:
    class InstanceData : public TBO_InstanceData {
    public:
        char weaponProperties[0x68-sizeof(TBO_InstanceData)];
        TESAmmo* pAmmo;
    };
    char components[0x198-sizeof(TESForm)];
    InstanceData weaponData;
};
class BGSNote : public TESForm {
public:
    char noteData[0x100-sizeof(TESForm)];
    char cType;
    enum NoteType { Program = 2, Terminal = 3 };
    NoteType GetType() const { return static_cast<NoteType>(cType); }
};
class Actor;
struct ActorVTable {
    void* preceding[201];
    void (*DrawWeaponMagicHands)(Actor*, bool);
};
enum ATTACK_STATE_ENUM {};
class Actor {
public:
    ActorVTable* methods;
    char stateData[0x134-8];
    unsigned bReanimating : 1;
    unsigned nWeaponState : 3;
    void DrawWeaponMagicHands(bool draw) throw() { methods->DrawWeaponMagicHands(this, draw); }
    bool IsSheathed() const { return static_cast<int>(nWeaponState) < 3; }
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex) const;
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex) const throw();
};
extern TESAmmo* FUN_140db4ea0(const Actor*, BGSEquipIndex) throw();
class PlayerCharacter : public Actor {
public:
    char playerData[0xa40-sizeof(Actor)];
    BGSNote* pCurrHolotape;
    char grabState[0xce8-0xa48];
    unsigned eGrabType;
    void StopHolotape(BGSNote*) throw();
    void PlayHolotape(BGSNote*) throw();
    bool ActivatePickRef() throw();
    void ThrowGrabObject(float) throw();
};
class ViewCasterBase {
public:
    RefHandle QActivatePickRef() const;
};
class PipboyManager { public: void PlayPipboyLoadHolotapeAnim(BGSNote*, bool) throw(); };
namespace PowerArmor { bool QActorInPowerArmor(const Actor&) throw(); }
enum DEFAULT_OBJECT { InterruptRight = 40, ReloadAction = 108 };
class ActionInput { public: enum ACTIONPRIORITY { Normal = 2 }; };
class PlayerControls { public: bool DoAction(DEFAULT_OBJECT, ActionInput::ACTIONPRIORITY) throw(); };
extern ViewCasterBase* DAT_1458e2b30;
extern PlayerCharacter* DAT_145aa4388;
extern PipboyManager* DAT_1459d9dd0;
extern PlayerControls* DAT_1459da218;
extern BGSEquipIndex DAT_1458e2998;
extern float DAT_14379a888;
struct PickRefStateChangedEvent {
  bool changed, success;
  PickRefStateChangedEvent(bool value) : changed(value), success(true) {}
};
struct EventSource {
  char globalState[16];
  char listeners;
};
struct GlobalEvents {
  char eventState[16];
  char shutdown;
};
extern GlobalEvents *DAT_1458cec18;
extern EventSource *DAT_1458d42c0;
extern EventSource DAT_1458d42d0;
extern EventSource *FUN_1401636d0(EventSource *, void *) throw();
extern void FUN_140164320(void *, const PickRefStateChangedEvent &) throw();
inline void NotifyPickChanged(const PickRefStateChangedEvent &event) {
  if (!DAT_1458d42c0)
    DAT_1458d42c0 = FUN_1401636d0(&DAT_1458d42d0, &DAT_1458cec18->shutdown);
  FUN_140164320(&DAT_1458d42c0->listeners, event);
}

class ButtonEvent {
public:
    char inputData[0x24];
    mutable unsigned eHandled;
    char idData[0x38-0x28];
    float fValue, fHeldDownSecs;
    bool QReleased() const { return fValue == 0 && fHeldDownSecs >= 0; }
};
class PlayerInputHandler {
public:
    virtual ~PlayerInputHandler();
    char handlerState[0x18-8];
    bool bInQuickContainer;
    char inputState[7];
};
class ReadyWeaponHandler : public PlayerInputHandler {
public:
    virtual void HandleEvent(const ButtonEvent*);
    bool bActionTaken;
};
// src: PC_PDB_2019 0x140f49d80
void ReadyWeaponHandler::HandleEvent(const ButtonEvent* apEvent) {
    if (!bActionTaken && apEvent->fValue != 0 && apEvent->fHeldDownSecs >= DAT_14379a888 &&
        !DAT_145aa4388->eGrabType) {
        const ATTACK_STATE_ENUM state = DAT_145aa4388->GetAttackState(DAT_1458e2998);
        if (state >= 8 && state <= 10)
            DAT_1459da218->DoAction(InterruptRight, ActionInput::Normal);
        else
            DAT_145aa4388->DrawWeaponMagicHands( DAT_145aa4388->IsSheathed());
        bActionTaken = true;
        apEvent->eHandled = 2;
    } else if (apEvent->QReleased()) {
        BSPointerHandleSmartPointer<TESObjectREFR> sppickRef(DAT_1458e2b30->QActivatePickRef());
        bool holotape = sppickRef && sppickRef->pObjectReference->cFormType == 0x32;
        if (!bActionTaken && !bInQuickContainer) {
            if (holotape) {
                BGSNote* note = static_cast<BGSNote*>(sppickRef->pObjectReference);
                bool playImmediately = PowerArmor::QActorInPowerArmor(*DAT_145aa4388);
                switch (note->GetType()) {
                case BGSNote::Program:
                case BGSNote::Terminal:
                    playImmediately = false;
                    break;
                }
                DAT_145aa4388->StopHolotape(0);
                DAT_145aa4388->pCurrHolotape = note;
                if (playImmediately)
                    DAT_145aa4388->PlayHolotape(0);
                else
                    DAT_1459d9dd0->PlayPipboyLoadHolotapeAnim(static_cast<BGSNote*>(sppickRef->pObjectReference),false);
                DAT_145aa4388->ActivatePickRef();
                NotifyPickChanged(PickRefStateChangedEvent(true));
            } else if (DAT_145aa4388->eGrabType == 1)
                DAT_145aa4388->ThrowGrabObject(apEvent->fHeldDownSecs);
            else if (!DAT_145aa4388->IsSheathed()) {
                bool reload = FUN_140db4ea0(DAT_145aa4388,DAT_1458e2998) != 0;
                if (!reload) {
                    BGSObjectInstanceT<TESObjectWEAP> pweapon = DAT_145aa4388->GetCurrentWeapon(DAT_1458e2998);
                    TESObjectWEAP* weapon = static_cast<TESObjectWEAP*>(pweapon.pObject);
                    if (weapon) {
                        TESObjectWEAP::InstanceData* data = static_cast<TESObjectWEAP::InstanceData*>(pweapon.spInstanceData);
                        if (TESAmmo::GetReloadsWithAmmoRef(data ? data->pAmmo : weapon->weaponData.pAmmo))
                            reload = true;
                    }
                }
                if (reload)
                    DAT_1459da218->DoAction(ReloadAction,ActionInput::Normal);
            } else
                DAT_145aa4388->DrawWeaponMagicHands(true);
            apEvent->eHandled = 2;
        }
        bActionTaken = false;
    }
}
}   // namespace f4m_140f49d80
