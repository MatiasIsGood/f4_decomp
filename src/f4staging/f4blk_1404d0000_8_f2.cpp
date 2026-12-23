// src/f4staging/f4blk_1404d0000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1404d86c0
namespace f4m_1404d86c0 {
class Actor;

// stand-in: TESForm
class TESForm {
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0A0(); virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8();
    virtual void vf0C0(); virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8();
    virtual void vf0E0(); virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1A0(); virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8();
    virtual void vf1C0(); virtual void vf1C8();
    virtual const char* GetFormEditorID() const;

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: ActorValueInfo
class ActorValueInfo : public TESForm {
};

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: AIProcess
struct AIProcess {
    ActorValueInfo* FUN_140e35e90();    // the actor value of the body part crippled last
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x300 - 0x1b];
    AIProcess* m_currentProcess;        // 300
};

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

// src: string in the executable (console command table: LastCrippledCondition, condition function)
bool Cmd_LastCrippledCondition_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    ActorValueInfo* actorValue = (ActorValueInfo*)param1;
    if (actorValue && actor && actor->m_currentProcess && actor->m_currentProcess->FUN_140e35e90() == actorValue)
        result = 1.0f;
    if (DAT_146a8c830 && actorValue) {
        if (result != 0.0f) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90(" %s is last crippled actor value ", actorValue->GetFormEditorID());
        } else {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90(" %s is not last crippled actor value ", actorValue->GetFormEditorID());
        }
    }
    return true;
}
}   // namespace f4m_1404d86c0

// @f4 0x1404d8f10
namespace f4m_1404d8f10 {
class TESObjectREFR;

// stand-in: TESForm
class TESForm {
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0A0(); virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8();
    virtual void vf0C0(); virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8();
    virtual void vf0E0(); virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1A0(); virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8();
    virtual void vf1C0(); virtual void vf1C8();
    virtual const char* GetFormEditorID() const;

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};


// stand-in: BGSScene
class BGSScene : public TESForm {
public:
    float FUN_14058e4f0(uint32_t actionID);    // how far a scene action has got, in percent
};

TESForm* FUN_140152c90(uint32_t formID);    // looks a form up by its ID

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
// src: string in the executable (console command table: GetSceneActionPercent, condition function)
bool Cmd_GetSceneActionPercent_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    const uint32_t actionID = (uint32_t)(uintptr_t)param2;
    TESForm* form = FUN_140152c90((uint32_t)(uintptr_t)param1);
    BGSScene* scene = (form && form->m_formType == 0x7e) ? (BGSScene*)form : 0;
    result = 0;
    if (scene) {
        result = scene->FUN_14058e4f0(actionID);
        if (DAT_146a8c830 && result != 0.0f) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("Action %08x in scene %s is %0.f done .", actionID, scene->GetFormEditorID(), result);
        }
    }
    return true;
}
}   // namespace f4m_1404d8f10

// @f4 0x1404d8fe0
namespace f4m_1404d8fe0 {
// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    bool FUN_1401f3ca0(TESObjectREFR* other);   // whether two references are on the same workshop power grid
};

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

// src: string in the executable (console command table: HasSharedPowerGrid, condition function)
bool Cmd_HasSharedPowerGrid_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    const float one = 1.0f;
    if (params.m_actionRef && param1)
        result = params.m_actionRef->FUN_1401f3ca0((TESObjectREFR*)param1) ? one : 0.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("The references %s on the same Power Grid.", result == one ? "ARE" : "ARE NOT");
    return true;
}
}   // namespace f4m_1404d8fe0
