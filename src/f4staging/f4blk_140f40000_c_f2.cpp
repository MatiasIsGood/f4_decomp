// src/f4staging/f4blk_140f40000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "Actor.h"
#include <intrin.h>

// @f4 0x140f4cbb0
namespace f4m_140f4cbb0 {
// SprintHandler::ShouldHandleEvent: whether an input event is the "Sprint" user event, sprinting is allowed now
// (FUN_140d72380 on the manager DAT_145aa4388) and the movement stick is pushed further than DAT_143795f50.
// src: modding community (CommonLibF4: BSInputEventUser::ShouldHandleEvent is vtable slot 1; InputEvent::QUserEvent is
// slot 2); the string in the executable
//
// The game keeps the event name in a function-local static (`static const BSFixedString name("Sprint");`). It is written
// out here as the compiler builds it (a guard bit, the constructor, its release queued with atexit), because the
// checker can only bind the release routine by its address.

// A pooled, reference-counted string; equal strings share one pointer.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* a_string);

    bool operator==(const BSFixedString& a_other) const { return data == a_other.data; }

    const char* data;  // 00
};

// An input event: a button, a stick, a mouse move.  src: RTTI; slot order from CommonLibF4
class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool                 HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;  // 10: the user event name ("Sprint", "Jump", ...)
};

extern uint32_t      DAT_145ad4338;  // guard bits of the static below
extern BSFixedString DAT_145ad4330;  // the static "Sprint"
int  FUN_142936bcc(void (*a_func)());  // atexit
void FUN_142be59c0();                  // releases the static at exit

// A 2D value (a stick position).  src: modding community
struct NiPoint2 {
    float Length() const { return sqrtf(x * x + y * y); }

    float x;  // 0
    float y;  // 4
};

// The player controls' shared input state.  src: modding community (PlayerControlsData)
struct PlayerControlsData_140f4cbb0 {
    uint64_t unk00;      // 00
    uint64_t unk08;      // 08
    uint64_t unk10;      // 10
    NiPoint2 moveInput;  // 18
};

struct Manager_140f4cbb0 {
    bool FUN_140d72380();  // whether the player may sprint now (reasoned)
};

extern Manager_140f4cbb0* DAT_145aa4388;
extern float              DAT_143795f50;  // the stick deflection needed to sprint

// Handles the sprint control.  src: RTTI
class SprintHandler {
public:
    virtual bool ShouldHandleEvent(const InputEvent* a_event);

    uint64_t                     unk08;  // 08
    PlayerControlsData_140f4cbb0* data;   // 10
};

bool SprintHandler::ShouldHandleEvent(const InputEvent* a_event)
{
    if (!(DAT_145ad4338 & 1)) {
        DAT_145ad4338 |= 1;
        DAT_145ad4330.BSFixedString::BSFixedString("Sprint");
        FUN_142936bcc(FUN_142be59c0);
    }
    return a_event->QUserEvent() == DAT_145ad4330 && DAT_145aa4388->FUN_140d72380() &&
           data->moveInput.Length() > DAT_143795f50;
}
}   // namespace f4m_140f4cbb0

// @f4 0x140f4cec0
namespace f4m_140f4cec0 {
namespace {

struct EquipIndex
{
    unsigned int index;
};

struct WeaponInstance
{
    virtual void Destroy(unsigned int flags) = 0;
    volatile long refCount;              // 0x08
    unsigned int pad0c;
    unsigned long long unk10[25];        // 0x10 .. 0xd7
    float attackDelaySec;                // 0xd8
    unsigned int unkdc;
    unsigned long long unke0[6];         // 0xe0 .. 0x10f
    union
    {
        unsigned int flags;              // 0x110
        struct
        {
            unsigned char flagsByte0;
            unsigned char flagsByte1;
            unsigned char flagsByte2;    // 0x112
            unsigned char flagsByte3;
        };
    };
};

struct Weapon
{
    unsigned long long unk00[78];        // 0x00 .. 0x26f
    float attackDelaySec;                // 0x270
    unsigned int unk274;
    unsigned long long unk278[6];        // 0x278 .. 0x2a7
    union
    {
        unsigned int flags;              // 0x2a8
        struct
        {
            unsigned char flagsByte0;
            unsigned char flagsByte1;
            unsigned char flagsByte2;    // 0x2aa
            unsigned char flagsByte3;
        };
    };

    bool IsCharging(const WeaponInstance* instance) const
    {
        return instance ? ((instance->flags & 0x400000) ? true : false) : ((flags & 0x400000) ? true : false);
    }

    bool IsAutomatic(const WeaponInstance* instance) const
    {
        return instance ? ((instance->flagsByte2 & 1) ? true : false) : ((flagsByte2 & 1) ? true : false);
    }
};

struct CurrentWeapon
{
    Weapon* object;
    WeaponInstance* instance;
};

struct AttackHandler
{
    unsigned long long held00;
    unsigned long long held08;
    unsigned long long held10;
    unsigned long long held18;
    unsigned long long held20;
    unsigned long long dualAttackStart;  // 0x28
    const char* debounceEvent;           // 0x30
    unsigned int powerAttackState;       // 0x38
    unsigned int numPowerAttacks;        // 0x3c
    void* initialDelay;                  // 0x40
    void* subsequentDelay;               // 0x48
    float attackTimer;                   // 0x50
    unsigned int pad54;
    unsigned long long rightTimestamp;   // 0x58
    float rightHeldSeconds;              // 0x60
    float rightLastHeldSeconds;          // 0x64
    float latchEngage;                   // 0x68
    float latchRelease;                  // 0x6c
    bool debounce;                       // 0x70
    bool castAttemptMade;                // 0x71
    bool leftButtonHeld;                 // 0x72
    bool rightButtonHeld;                // 0x73
    bool rightQueued;                    // 0x74
    bool rightPrevFrame;                 // 0x75
    bool setAttackTimer;                 // 0x76
    bool checkPostMelee;                 // 0x77
    bool checkPostThrow;                 // 0x78
};

inline void ReleaseInstance(WeaponInstance* instance)
{
    if (instance && _InterlockedDecrement(&instance->refCount) == 0)
        instance->Destroy(1);
}

} // namespace

extern "C" bool FUN_140e00c70(Actor* actor, EquipIndex equipIndex);
extern "C" void FUN_140dffd00(Actor* actor, CurrentWeapon* result, EquipIndex equipIndex);
extern "C" unsigned int FUN_140d8ea40(Actor* actor, EquipIndex equipIndex);
extern "C" float FUN_140359760(const Weapon* weapon, const WeaponInstance* instance);
extern "C" float FUN_14034d0b0(const Weapon* weapon, const WeaponInstance* instance);

extern Actor* DAT_145aa4388;
extern float DAT_145b5b6d4;
extern EquipIndex DAT_1458e2998;
extern float DAT_142c48d60;

// src: PC_PDB_2019 0x140f4cec0
void FUN_140f4cec0(AttackHandler* h)
{
    if (!DAT_145aa4388)
        return;

    const float prev = h->attackTimer;
    float t = prev - DAT_145b5b6d4;
    if (t < 0.0f)
        t = 0.0f;
    h->attackTimer = t;

    if (h->setAttackTimer && t <= 0.0f && FUN_140e00c70(DAT_145aa4388, DAT_1458e2998))
    {
        h->setAttackTimer = false;
        CurrentWeapon weapon;
        FUN_140dffd00(DAT_145aa4388, &weapon, DAT_1458e2998);
        WeaponInstance* inst = weapon.instance;
        if (weapon.object)
        {
            if (weapon.object->IsCharging(inst))
            {
                h->attackTimer = FUN_140359760(weapon.object, inst);
            }
            else
            {
                const float delay = inst ? inst->attackDelaySec : weapon.object->attackDelaySec;
                if (delay > 0.0f)
                {
                    const float rate = FUN_14034d0b0(weapon.object, inst);
                    t = (rate > 0.0f) ? (DAT_142c48d60 / rate) : 0.0f;
                    inst = weapon.instance;
                    h->attackTimer = t;
                }
            }
        }
        if (inst && _InterlockedDecrement(&inst->refCount) == 0)
            inst->Destroy(1);
    }

    if (h->attackTimer <= 0.0f && prev > 0.0f && h->rightButtonHeld &&
        FUN_140d8ea40(DAT_145aa4388, DAT_1458e2998) != 0)
    {
        CurrentWeapon weapon;
        FUN_140dffd00(DAT_145aa4388, &weapon, DAT_1458e2998);
        if (weapon.object)
        {
            if (weapon.object->IsAutomatic(weapon.instance))
                h->rightQueued = true;
        }
        ReleaseInstance(weapon.instance);
    }
}
}   // namespace f4m_140f4cec0
