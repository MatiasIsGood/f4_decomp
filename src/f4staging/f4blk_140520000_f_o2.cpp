// src/f4staging/f4blk_140520000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x14052f060
namespace f4m_14052f060 {
// Always true (a trivial override).
bool FUN_14052f060()
{
    return true;
}
}   // namespace f4m_14052f060

// @f4 0x14052f070
namespace f4m_14052f070 {
// Always true (a trivial override).
bool FUN_14052f070()
{
    return true;
}
}   // namespace f4m_14052f070

// @f4 0x14052f080
namespace f4m_14052f080 {
// Always true (a trivial override).
bool FUN_14052f080()
{
    return true;
}
}   // namespace f4m_14052f080

// @f4 0x14052f090
namespace f4m_14052f090 {
// Always true (a trivial override).
bool FUN_14052f090()
{
    return true;
}
}   // namespace f4m_14052f090

// @f4 0x14052f590
namespace f4m_14052f590 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class Actor;

// The base form class's virtual functions up to GetFormEditorID (slot 58, vtable offset 0x1D0); the earlier slots are
// not used here.
class TESFormVirtuals58 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual const char* GetFormEditorID();  // 58
};

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

// A form's id (+0x14).
inline uint32_t FormIDOf(const void* form)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(form) + 0x14);
}

void FUN_140daa730(Actor* actor, Actor* target, bool withLineOfSight, float strength);  // forces the actor to detect the target

// src: STRING "ForceDetect" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Forces the calling actor to detect the given actor (with line of sight when the second argument is positive) and,
// when console echo is on, reports it.
bool Cmd_ForceDetect_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                             TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                             ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* target = NULL;
    int32_t withLineOfSight = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &target,
                       &withLineOfSight)) {
        return false;
    }
    Actor* actor = AsActor(refObject);
    Actor* targetActor = target ? AsActor(target) : NULL;
    if (actor && targetActor) {
        FUN_140daa730(actor, targetActor, withLineOfSight > 0, -1.0f);
        if (DAT_146a8c830) {
            const uint32_t actorID = FormIDOf(actor);
            const uint32_t targetID = FormIDOf(targetActor);
            ConsoleLog* console = DAT_1458e0ae0;
            console->FUN_141262e90("%s (%08X) forced to detect %s (%08X) %s",
                                   reinterpret_cast<TESFormVirtuals58*>(actor)->GetFormEditorID(), actorID,
                                   reinterpret_cast<TESFormVirtuals58*>(targetActor)->GetFormEditorID(), targetID,
                                   withLineOfSight > 0 ? "with LOS" : "");
        }
    }
    return true;
}
}   // namespace f4m_14052f590

// @f4 0x14052f710
namespace f4m_14052f710 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

extern void* DAT_1458d0800;  // the renderer's global texture state

void FUN_142861e20();                              // begins a render-state change
void FUN_142861dc0();                              // ends a render-state change
void FUN_140545700(void* queue, void** texture);   // queues a refresh of one texture slot

// src: STRING "RefreshGlobalTexture" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Refreshes the named global texture; only "CGSel" is supported, anything else lists the options.
bool Cmd_RefreshGlobalTexture_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                      TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                      ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char name[512] = "";
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, name)) {
        return false;
    }
    if (_stricmp(name, "CGSel") == 0) {
        FUN_142861e20();
        void* texture = static_cast<char*>(DAT_1458d0800) + 0x100;
        void* queue = static_cast<char*>(texture) + 0x22600;
        for (int i = 0; i < 64; ++i) {
            FUN_140545700(queue, &texture);
        }
        FUN_142861dc0();
    } else if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("Options: CGSel");
    }
    return true;
}
}   // namespace f4m_14052f710

// @f4 0x14052f840
namespace f4m_14052f840 {
// Always true (a trivial override).
bool FUN_14052f840()
{
    return true;
}
}   // namespace f4m_14052f840

// @f4 0x14052f850
namespace f4m_14052f850 {
// Always true (a trivial override).
bool FUN_14052f850()
{
    return true;
}
}   // namespace f4m_14052f850

// @f4 0x14052f860
namespace f4m_14052f860 {
// Always true (a trivial override).
bool FUN_14052f860()
{
    return true;
}
}   // namespace f4m_14052f860

// @f4 0x14052f870
namespace f4m_14052f870 {
// Always true (a trivial override).
bool FUN_14052f870()
{
    return true;
}
}   // namespace f4m_14052f870

// @f4 0x14052f880
namespace f4m_14052f880 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton

extern int DAT_146541fa0;  // nonzero while trijuicing is enabled

// src: STRING "ToggleTrijuice" (short name "TJ"), opcode 0x2d9; this is the command's execute function.
// Turns trijuicing on or off and reports the new state on the console.
bool FUN_14052f880(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    DAT_146541fa0 = !DAT_146541fa0;
    DAT_1458e0ae0->FUN_141262e90("Trijuicing is %s", DAT_146541fa0 ? "Enabled" : "Disabled");
    return true;
}
}   // namespace f4m_14052f880

// @f4 0x14052f8d0
namespace f4m_14052f8d0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton

extern uint32_t DAT_146542028;  // percentage of scanlines covered before the swap threshold is hit

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetPresentThreshold" (short name "spt", help "Set percentage (0 - 100) of scanlines covered before swap threshold is hit: default 0 (always swap)"), opcode 0x2da; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Sets the present threshold percentage and reports it on the console.
bool Cmd_SetPresentThreshold_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t percent = 0;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &percent)) {
        DAT_146542028 = percent;
        DAT_1458e0ae0->FUN_141262e90("Present threshold set to %u%%.", percent);
        return true;
    }
    return false;
}
}   // namespace f4m_14052f8d0

// @f4 0x14052f950
namespace f4m_14052f950 {
// Always false (a trivial override).
bool FUN_14052f950()
{
    return false;
}
}   // namespace f4m_14052f950

// @f4 0x14052f960
namespace f4m_14052f960 {
// FUN_14052f960: clears the 32-bit result given as the seventh argument and reports success.  src: reasoned name (placeholder kept)
bool FUN_14052f960(void* a, void* b, void* c, void* d, void* e, void* f, uint32_t* result)
{
    *result = 0;
    return true;
}
}   // namespace f4m_14052f960

// @f4 0x14052f980
namespace f4m_14052f980 {
// Reasoned: a script condition that is always 0 (its other arguments are not used).
bool FUN_14052f980(void*, void*, void*, void*, void*, void*, float* result)
{
    *result = 0.0f;
    return true;
}
}   // namespace f4m_14052f980

// @f4 0x14052f9a0
namespace f4m_14052f9a0 {
// Always true (a trivial override).
bool FUN_14052f9a0()
{
    return true;
}
}   // namespace f4m_14052f9a0

// @f4 0x14052f9b0
namespace f4m_14052f9b0 {
// Reasoned: a script condition that is always 0 (its other arguments are not used).
bool FUN_14052f9b0(void*, void*, void*, void*, void*, void*, float* result)
{
    *result = 0.0f;
    return true;
}
}   // namespace f4m_14052f9b0

// @f4 0x14052f9d0
namespace f4m_14052f9d0 {
// Always true (a trivial override).
bool FUN_14052f9d0()
{
    return true;
}
}   // namespace f4m_14052f9d0

// @f4 0x14052f9e0
namespace f4m_14052f9e0 {
// Always true (a trivial override).
bool FUN_14052f9e0()
{
    return true;
}
}   // namespace f4m_14052f9e0

// @f4 0x14052f9f0
namespace f4m_14052f9f0 {
// Always true (a trivial override).
bool FUN_14052f9f0()
{
    return true;
}
}   // namespace f4m_14052f9f0

// @f4 0x14052fa00
namespace f4m_14052fa00 {
// Always true (a trivial override).
bool FUN_14052fa00()
{
    return true;
}
}   // namespace f4m_14052fa00

// @f4 0x14052fa10
namespace f4m_14052fa10 {
// Always true (a trivial override).
bool FUN_14052fa10()
{
    return true;
}
}   // namespace f4m_14052fa10

// @f4 0x14052fa20
namespace f4m_14052fa20 {
// Always true (a trivial override).
bool FUN_14052fa20()
{
    return true;
}
}   // namespace f4m_14052fa20

// @f4 0x14052fa30
namespace f4m_14052fa30 {
// Always true (a trivial override).
bool FUN_14052fa30()
{
    return true;
}
}   // namespace f4m_14052fa30

// @f4 0x14052fa40
namespace f4m_14052fa40 {
// Always true (a trivial override).
bool FUN_14052fa40()
{
    return true;
}
}   // namespace f4m_14052fa40

// @f4 0x14052fa50
namespace f4m_14052fa50 {
// Always true (a trivial override).
bool FUN_14052fa50()
{
    return true;
}
}   // namespace f4m_14052fa50

// @f4 0x14052fa60
namespace f4m_14052fa60 {
// Always true (a trivial override).
bool FUN_14052fa60()
{
    return true;
}
}   // namespace f4m_14052fa60

// @f4 0x14052fa70
namespace f4m_14052fa70 {
// Always true (a trivial override).
bool FUN_14052fa70()
{
    return true;
}
}   // namespace f4m_14052fa70

// @f4 0x14052fa80
namespace f4m_14052fa80 {
// Always true (a trivial override).
bool FUN_14052fa80()
{
    return true;
}
}   // namespace f4m_14052fa80

// @f4 0x14052fa90
namespace f4m_14052fa90 {
// Always true (a trivial override).
bool FUN_14052fa90()
{
    return true;
}
}   // namespace f4m_14052fa90

// @f4 0x14052faa0
namespace f4m_14052faa0 {
// Always true (a trivial override).
bool FUN_14052faa0()
{
    return true;
}
}   // namespace f4m_14052faa0

// @f4 0x14052fab0
namespace f4m_14052fab0 {
// Always true (a trivial override).
bool FUN_14052fab0()
{
    return true;
}
}   // namespace f4m_14052fab0
