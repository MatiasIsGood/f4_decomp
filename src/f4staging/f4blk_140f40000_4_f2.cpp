// src/f4staging/f4blk_140f40000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x140f44870
namespace f4m_140f44870 {
extern const unsigned char DAT_142c48f30[16];
extern const float DAT_142c49dd8;          //  3.1415927f
extern const float DAT_142c49ddc;          // -3.1415927f
extern const float DAT_142c54430;          //  6.2831855f
extern const float DAT_142c54434;          // 180.0f
extern const float DAT_142c5b750;          //  1.5707964f
extern const float DAT_142c5b758;          // -1.5707964f
extern const char DAT_142d49890[];         // "reverseDirection"
extern float DAT_14379a548;                // DEG_TO_RAD
extern float DAT_14379a5b8;                // fReverseDirThreshold_G.uValue.f
extern unsigned __int64 DAT_145a5f668;     // BSInputDeviceManager instance
extern unsigned __int64 DAT_145aa4388;     // pPlayer
extern unsigned char DAT_145ad43b0[];      // strReverseDirAnim
extern unsigned DAT_145ad43b8;             // one-time init guard
extern void DAT_142be64e0();               // atexit destructor for strReverseDirAnim

bool FUN_140d72380(void* actor);                       // Actor::CanRun
bool FUN_140db86e0(void* actor);                       // Actor::GetMoving
float FUN_140db8820(void* actor);                      // Actor::GetDesiredSpeed
float FUN_140db8860(void* actor);                      // Actor::GetDirection
bool FUN_140e22fe0(void* state, unsigned short mode);  // ActorState::DoSetMoveMode
unsigned short FUN_140e23040(void* state);             // ActorState::DoGetMoveMode
bool FUN_140e23070(void* state, unsigned short bits);  // ActorState::DoGetMoveModeBits
bool FUN_141b2bf70(void* mgr);                         // BSInputDeviceManager::IsGamepadConnected
void FUN_141b41d40(void* self, const char* text);      // BSFixedString::BSFixedString

struct ActorStateVtable
{
    char pad0[0x40];
    void (*GetRotationSpeed)(void* self, NiPoint3* out);
    char pad1[0xb0];
    bool (*IsSprinting)(void* self);
};

struct ActorState
{
    ActorStateVtable* vtable;
};

struct AnimationHolderVtable
{
    void* pad0;
    void (*NotifyAnimationGraphImpl)(void* self, void* animation);
};

struct AnimationHolder
{
    AnimationHolderVtable* vtable;
};

struct PlayerControls
{
    char pad0[0x44];
    struct
    {
        NiPoint3 MoveInputVec;
        char pad1[0x38];
        bool bAutoMove;
    } Data;

protected:
    void HandleMovementInput();
};

// src: PC_PDB_2019 0x140f44870
void PlayerControls::HandleMovementInput()
{
    int moveMode = 0;
    if (Data.bAutoMove)
        Data.MoveInputVec.y = 1.0f;

    if (((ActorState*)((char*)(void*)DAT_145aa4388 + 0x128))->vtable->IsSprinting(
            (ActorState*)((char*)(void*)DAT_145aa4388 + 0x128))
        && FUN_140d72380((void*)DAT_145aa4388))
        moveMode = 0x100;
    if (FUN_140e23070((ActorState*)((char*)(void*)DAT_145aa4388 + 0x128), 0x400))
        moveMode |= 0x400;

    float negPi = -3.1415927f;
    float direction = FUN_140db8860((void*)DAT_145aa4388);
    float facing = direction;
    if (direction > DAT_142c49dd8)
        facing = fmodf(direction - negPi, 6.2831855f) - DAT_142c49dd8;
    else if (direction >= negPi)
        facing = direction;
    else
        facing = fmodf(direction - negPi, 6.2831855f) + DAT_142c49dd8;

    if (FUN_140db8820((void*)DAT_145aa4388) > 0.0f)
    {
        float heading = FUN_140db8860((void*)DAT_145aa4388);
        float facing2 = heading;
        if (heading > DAT_142c49dd8)
            facing2 = fmodf(heading - negPi, 6.2831855f) - DAT_142c49dd8;
        else if (heading >= negPi)
            facing2 = heading;
        else
            facing2 = fmodf(heading - negPi, 6.2831855f) + DAT_142c49dd8;

        if (facing2 >= 0)
            moveMode |= 4;
        else
            moveMode |= 8;
        if (facing2 <= DAT_142c5b758 || facing2 >= DAT_142c5b750)
            moveMode |= 1;
        else
            moveMode |= 2;

        NiPoint3 rotationSpeed;
        ((ActorState*)((char*)(void*)DAT_145aa4388 + 0x128))->vtable->GetRotationSpeed(
            (ActorState*)((char*)(void*)DAT_145aa4388 + 0x128), &rotationSpeed);
        float speedZ = rotationSpeed.z;
        if (speedZ < 0)
            moveMode |= 0x10;
        else
            moveMode |= 0x20;

        if (FUN_141b2bf70((void*)DAT_145a5f668) || *(bool*)((char*)this + 0x89))
            moveMode |= 0x80;
        else
            moveMode |= 0x40;

        if (FUN_140db86e0((void*)DAT_145aa4388)
            && ((FUN_140e23040((ActorState*)((char*)(void*)DAT_145aa4388 + 0x128)) | moveMode) & 0xC) == 0xC
            && fabsf(facing2 - facing) > DAT_14379a5b8 * 180.0f * DAT_14379a548)
        {
            if ((DAT_145ad43b8 & 1) == 0)
            {
                DAT_145ad43b8 |= 1;
                FUN_141b41d40(&DAT_145ad43b0, DAT_142d49890);
                atexit(DAT_142be64e0);
            }
            ((AnimationHolder*)((char*)(void*)DAT_145aa4388 + 0x48))->vtable->NotifyAnimationGraphImpl(
                (AnimationHolder*)((char*)(void*)DAT_145aa4388 + 0x48), &DAT_145ad43b0);
        }
    }
    else
    {
        FUN_140db86e0((void*)DAT_145aa4388);
    }
    FUN_140e22fe0((ActorState*)((char*)(void*)DAT_145aa4388 + 0x128), (unsigned short)moveMode);
}
}   // namespace f4m_140f44870
