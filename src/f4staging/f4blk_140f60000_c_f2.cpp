// src/f4staging/f4blk_140f60000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140f6cc10
namespace f4m_140f6cc10 {
struct GlobalA
{
    uint8_t pad0[0x40];
    uint32_t m40;
    uint8_t pad44[0x40];
    float m84;
};

struct GlobalB
{
    uint8_t pad0[0x1A5];
    uint8_t m1A5;
};

struct ActorValueOwner
{
    virtual void vf0();
    virtual float GetValue(void* av) const;
};

struct Actor
{
    uint8_t pad0[0x58];
    ActorValueOwner mAVOwner;
};

struct AVHolder
{
    uint8_t pad0[0x68];
    void* m68;
};

struct RefObj
{
    virtual void dtor(int flags);
    long mRefCount;
};

struct EquipInst
{
    uint64_t m0;
    RefObj* mRef;
    uint64_t m10;
};

struct BSFixedString {};

struct BowZoomStartHandler
{
    virtual void vf0();
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

extern GlobalA* DAT_1458e2a30;
extern uint8_t DAT_145b5b6c0[];
extern GlobalB* DAT_1458ceb28;
extern Actor* DAT_1459d6fd0;
extern void* DAT_145aa4388;

AVHolder* FUN_14006b1f0();
void FUN_141b139a0(void*, float, uint32_t);
uint32_t* FUN_140f6ffa0(uint32_t*, Actor*, const BSFixedString*);
void FUN_140dffd00(Actor*, EquipInst*, uint32_t);
void FUN_140560d00(uint32_t, Actor*, EquipInst*, float*);
void FUN_140d94090(Actor*, uint32_t, uint32_t);
void FUN_140eb3400(void*, uint32_t, uint32_t);

// src: PC_PDB_2019 0x140f6cc10
bool BowZoomStartHandler::executeHandler(Actor& arActor, const BSFixedString& arPayload)
{
    GlobalA* ga = DAT_1458e2a30;
    if (ga->m40 == 0 && 0.0f == ga->m84)
    {
        AVHolder* avh = FUN_14006b1f0();
        float av = arActor.mAVOwner.GetValue(avh->m68);
        FUN_141b139a0(DAT_145b5b6c0, av, 0);

        float val = 0.0f;
        uint32_t tmp;
        uint32_t* p = FUN_140f6ffa0(&tmp, &arActor, &arPayload);
        EquipInst inst;
        FUN_140dffd00(&arActor, &inst, *p);
        FUN_140560d00(0x14, &arActor, &inst, &val);
        if (val != 0.0f)
        {
            DAT_1458ceb28->m1A5 = 1;
            FUN_140d94090(&arActor, 0x6A, 0);
            if (&arActor == DAT_1459d6fd0)
            {
                FUN_140eb3400(DAT_145aa4388, 8, 0);
            }
        }
        RefObj* ref = inst.mRef;
        if (ref != 0)
        {
            if (_InterlockedExchangeAdd(&ref->mRefCount, -1) - 1 == 0)
            {
                ref->dtor(1);
            }
        }
    }
    return true;
}
}   // namespace f4m_140f6cc10

// @f4 0x140f6cd40
namespace f4m_140f6cd40 {
class Actor;

class BSFixedString;

class BowZoomStopHandler;

// src: reasoned layout from this function: the zoom state (an active count at +0x40, a value at +0x84)
struct BowZoomState {
    uint8_t unk00[0x40];
    uint32_t unk40;   // 40
    uint8_t unk44[0x40];
    float unk84;      // 84
};

// src: reasoned layout from this function: the player camera's flag at +0x1A5
struct BowZoomCamera {
    uint8_t unk000[0x1a5];
    bool unk1A5;      // 1A5
};

class PlayerCharacter;
extern BowZoomState* DAT_1458e2a30;      // the zoom state
extern BowZoomCamera* DAT_1458ceb28;     // the player camera (modding community: PlayerCamera singleton)
extern PlayerCharacter* DAT_145aa4388;   // the player character (modding community: PlayerCharacter singleton)
extern uint8_t DAT_145b5b6c0;            // the object the zoom value is set on
extern float DAT_142c48d60;              // 1.0
void FUN_141b139a0(void* object, float value, uint32_t flags);         // sets the zoom value
void FUN_140d94090(Actor* actor, uint32_t value, uint32_t flags);      // an actor update (0x6B)
void FUN_140eb3540(PlayerCharacter* player, uint32_t value, uint32_t flags);  // a player update (8)

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (BowZoomStopHandler). Resets the zoom value when no zoom is active, runs the actor update when the camera flag
// at +0x1A5 is set, clears it, updates the player and reports the event handled.
bool ExecuteHandler(BowZoomStopHandler* handler, Actor& actor, const BSFixedString& tag)
{
    BowZoomState* state = DAT_1458e2a30;
    if (!state->unk40 && state->unk84 == 0.0f) {
        FUN_141b139a0(&DAT_145b5b6c0, DAT_142c48d60, 0);
    }
    if (DAT_1458ceb28->unk1A5) {
        FUN_140d94090(&actor, 0x6b, 0);
    }
    DAT_1458ceb28->unk1A5 = false;
    FUN_140eb3540(DAT_145aa4388, 8, 0);
    return true;
}
}   // namespace f4m_140f6cd40
