// src/f4staging/f4blk_140df0000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"

// @f4 0x140df8180
namespace f4m_140df8180 {
class ActorValueInfo;
class Actor
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8;
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290, unk298;
    uint64_t unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8;
    unsigned int updateFlags;       // 0x2d0
};

// Actor value callback: sets the highest update flag of the actor when the value leaves zero, clears it when it returns.
void FUN_140df8180(Actor* actor, const ActorValueInfo&, float oldValue, float change)
{
    if (oldValue == 0.0f)
    {
        if (change != 0.0f)
            actor->updateFlags |= 0x80000000;
    }
    else if (oldValue + change == 0.0f)
    {
        actor->updateFlags &= 0x7fffffff;
    }
}
}   // namespace f4m_140df8180

// @f4 0x140df81e0
namespace f4m_140df81e0 {
class ActorValueInfo;


// Actor value callback: bit 1 of the magic target flags is set while the value is not zero.
void FUN_140df81e0(Actor* actor, const ActorValueInfo&, float oldValue, float change)
{
    if (actor && change != 0.0f)
    {
        if (oldValue == 0.0f)
            actor->ucFlags |= 2;
        else if (oldValue == -change)
            actor->ucFlags &= ~2;
    }
}
}   // namespace f4m_140df81e0

// @f4 0x140df8260
namespace f4m_140df8260 {
void FUN_140d8edd0(void* a, void* b, void* c, float d);
struct Inner { void** a; };
struct Outer { Inner* inner; };
void FUN_140dfaf30(void* list, Outer* f);
extern char* DAT_1458cee98;

void FUN_140df8260(void* a, void* b, void* c, float d)
{
	if (a && d != 0.0f) {
		FUN_140d8edd0(a, b, c, d);
		Inner inner;
		inner.a = &a;
		Outer outer;
		outer.inner = &inner;
		FUN_140dfaf30(DAT_1458cee98 + 0x40, &outer);
	}
}
}   // namespace f4m_140df8260

// @f4 0x140df8360
namespace f4m_140df8360 {
class ActorValueInfo;


// Actor value callback: flight is blocked while the value is above zero.
void FUN_140df8360(Actor* actor, const ActorValueInfo&, float oldValue, float change)
{
    if (oldValue == 0.0f && change > 0.0f)
        actor->bFlightBlocked = true;
    else if (oldValue > 0.0f && oldValue + change <= 0.0f)
        actor->bFlightBlocked = false;
}
}   // namespace f4m_140df8360
