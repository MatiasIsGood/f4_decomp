// src/f4staging/f4blk_1404c0000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1404c82a0
namespace f4m_1404c82a0 {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    const char* FUN_14040bc60();        // the display name

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool FUN_140daa460(Actor* target, int32_t mode);            // whether this actor can see another actor
    bool FUN_140ea55b0(TESObjectREFR* target, bool& result);    // the player's line of sight check
};

extern Actor* DAT_1459d6fd0;                        // the actor the player controls
extern Actor* DAT_145aa4388;                        // the player

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetLineOfSight, condition function)
bool Cmd_GetLineOfSight_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (!params.m_actionRef)
        return true;
    Actor* actor = params.m_actionRef->AsActor();
    TESObjectREFR* target = (TESObjectREFR*)param1;
    if (!actor || !target)
        return true;
    if (actor == DAT_1459d6fd0) {
        bool flag = false;
        result = DAT_145aa4388->FUN_140ea55b0(target, flag) ? 1.0f : 0.0f;
    } else {
        Actor* targetActor = target->AsActor();
        if (targetActor)
            result = actor->FUN_140daa460(targetActor, 3) ? 1.0f : 0.0f;
    }
    if (DAT_146a8c830) {
        if (result) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("%s sees %s", actor->FUN_14040bc60(), target->FUN_14040bc60());
        } else {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("%s can't see %s", actor->FUN_14040bc60(), target->FUN_14040bc60());
        }
    }
    return true;
}
}   // namespace f4m_1404c82a0
