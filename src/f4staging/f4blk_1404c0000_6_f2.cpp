// src/f4staging/f4blk_1404c0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1404c6c00
namespace f4m_1404c6c00 {
float FUN_1410b6b70(void* aA);
float FUN_1410aea20(void* aA, void* aB);

// The positive square root of the difference between the two measures.
// src: reasoned name
float FUN_1404c6c00(void* aA, void* aB)
{
    float first = FUN_1410b6b70(aA);
    float second = FUN_1410aea20(aA, aB);
    float root = sqrtf(first - second);
    float result = 0.0f;
    if (root > 0.0f)
        result = root;
    return result;
}
}   // namespace f4m_1404c6c00

// @f4 0x1404c6dc0
namespace f4m_1404c6dc0 {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the fields used here)
class Actor : public TESObjectREFR {
public:
    int32_t GetCriticalStage() const { return m_criticalStage; }

    uint8_t pad20[0x378 - 0x20];
    int32_t m_criticalStage;            // 378
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

inline Actor* AsActor(TESObjectREFR* ref) { return ref ? ref->AsActor() : 0; }

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

extern const char* DAT_1437346d0[];                 // critical stage names
extern const char DAT_142c94948[];                  // "IS"

// src: string in the executable (console command table: IsInCriticalStage, condition function)
bool Cmd_IsInCriticalStage_Eval(ConditionCheckParams& params, int32_t stage, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef->AsActor()) {
        if (params.m_actionRef) {
            Actor* actor = params.m_actionRef->AsActor();
            if (actor && actor->GetCriticalStage() == stage)
                result = 1.0f;
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Actor %s in stage %s.", result == 1.0f ? DAT_142c94948 : "IS NOT",
            DAT_1437346d0[stage]);
    return true;
}
}   // namespace f4m_1404c6dc0
