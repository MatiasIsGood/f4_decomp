// src/f4staging/f4blk_140f40000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140f49050
namespace f4m_140f49050 {
// Reference-counted base whose count shares its low 10 bits with handle bookkeeping.
struct BSHandleRefObject140f49050 {
    virtual ~BSHandleRefObject140f49050();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR140f49050;

struct TESObjectREFR140f49050Vtbl {
    void* unk000[0x188 / 8];
    bool (*Check188)(TESObjectREFR140f49050* self);
};

// A world reference: form data first, handle-counted base at +0x20.
struct TESObjectREFR140f49050 {
    TESObjectREFR140f49050Vtbl* vtbl;
    uint8_t unk08[0x18];
    BSHandleRefObject140f49050 handleRef;
};

struct Menu140f49050 {
    uint8_t unk00[0x34];
    bool forced;
};

struct Settings140f49050 {
    uint8_t unk000[0xcf2];
    uint8_t flagsCF2;
};

extern void* DAT_1458d0780;
extern void* DAT_1458e2b30;
extern Settings140f49050* DAT_145aa4388;
extern void* DAT_143731810;

bool FUN_141b20d70(void* manager, int mode);
uint32_t* FUN_1409dddf0(void* source, uint32_t* handle);
void FUN_14000ac90(uint32_t* handle, TESObjectREFR140f49050** ref);
bool FUN_14047c9a0(TESObjectREFR140f49050* ref);
void FUN_140f4aac0(Menu140f49050* menu, void* arg);
void FUN_140f4a7b0(Menu140f49050* menu, void* arg);
void FUN_140ae1e90(void* sound, void* arg1, bool arg2, bool arg3);

// Runs one of two handlers depending on the looked-up reference's state; when the check fails,
// plays a notification instead if the setting asks for it.
void FUN_140f49050(Menu140f49050* menu, void* arg)
{
    if (FUN_141b20d70(DAT_1458d0780, 2)) {
        uint32_t handle;
        uint32_t* playerHandle = FUN_1409dddf0(DAT_1458e2b30, &handle);
        TESObjectREFR140f49050* found = 0;
        FUN_14000ac90(playerHandle, &found);
        TESObjectREFR140f49050* ref = found;
        bool useAlternate = ref && ref->vtbl->Check188(ref) && !FUN_14047c9a0(ref);
        if (!menu->forced && !useAlternate)
            FUN_140f4aac0(menu, arg);
        else
            FUN_140f4a7b0(menu, arg);
        if (ref)
            ref->handleRef.DecRefHandle();
    } else if (DAT_145aa4388->flagsCF2 & 4) {
        FUN_140ae1e90(DAT_143731810, 0, true, true);
    }
}
}   // namespace f4m_140f49050

// @f4 0x140f49770
namespace f4m_140f49770 {
// LookHandler::HandleEvent(const MouseMoveEvent*): mouse look. When the mouse moves more than 0.05 on either axis
// while the camera-side check allows it (DAT_1458ceb30, FUN_140ca3090) and the player is in the state FUN_140ea3ac0
// tests, FUN_140ea3ae0 runs on the player. Unless the player is in that state, the mouse's x and y movement (y turned
// upside down) become the look input in the player controls' data. The event is marked handled.
// src: modding community (CommonLibF4: BSInputEventUser's mouse-move HandleEvent is vtable slot 6; the event's
// handled field)

// The mouse moved.  src: modding community (InputEvent / MouseMoveEvent layout)
struct MouseMoveEvent_140f49770 {
    uint64_t unk00;    // 00
    uint64_t unk08;    // 08
    uint64_t unk10;    // 10
    uint64_t unk18;    // 18
    uint32_t unk20;    // 20
    uint32_t handled;  // 24: 1 = handled
    uint64_t unk28;    // 28
    uint32_t idCode;   // 30
    uint32_t unk34;    // 34
    int32_t  x;        // 38: movement in mouse units
    int32_t  y;        // 3C
};

// The player controls' shared input state.  src: modding community (PlayerControlsData)
struct PlayerControlsData_140f49770 {
    uint64_t unk00;  // 00
    float    lookX;  // 08
    float    lookY;  // 0C
};

struct Player_140f49770 {
    bool FUN_140ea3ac0();  // (reasoned) a state in which the stick does not look around
    void FUN_140ea3ae0();
};

struct CameraSide_140f49770 {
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

extern Player_140f49770*     DAT_145aa4388;  // the player
extern CameraSide_140f49770* DAT_1458ceb30;

// Handles the look controls.  src: RTTI
class LookHandler {
public:
    virtual void HandleEvent(MouseMoveEvent_140f49770* a_event);

    uint64_t                     unk08;  // 08
    PlayerControlsData_140f49770* data;   // 10
};

void LookHandler::HandleEvent(MouseMoveEvent_140f49770* a_event)
{
    if (DAT_1458ceb30->active && (static_cast<float>(a_event->x) > 0.05f || static_cast<float>(a_event->y) > 0.05f) && DAT_145aa4388->FUN_140ea3ac0() &&
        DAT_1458ceb30->FUN_140ca3090()) {
        DAT_145aa4388->FUN_140ea3ae0();
    }
    if (!DAT_145aa4388->FUN_140ea3ac0()) {
        data->lookX = static_cast<float>(a_event->x);
        data->lookY = -static_cast<float>(a_event->y);
    }
    a_event->handled = 1;
}
}   // namespace f4m_140f49770

// @f4 0x140f49d60
namespace f4m_140f49d60 {
struct TargetContainer
{
    uint8_t unk00[0x10];
    struct InnerData
    {
        uint32_t field00;
        uint32_t field04;
    } *inner;
};

struct SourceData
{
    uint8_t unk00[0x24];
    uint32_t field24;
    uint32_t field28;
    uint32_t field2c;
    uint32_t field30;
    uint32_t field34;
    uint32_t field38;
    uint32_t field3c;
};

extern "C" void FUN_140f49d60(TargetContainer* dest, SourceData* src)
{
    dest->inner->field00 = src->field38;
    dest->inner->field04 = src->field3c;
    src->field24 = 1;
}
}   // namespace f4m_140f49d60
