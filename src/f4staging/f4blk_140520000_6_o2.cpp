// src/f4staging/f4blk_140520000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "BSFixedString.h"

// @f4 0x140526260
namespace f4m_140526260 {
// Always true (a trivial override).
bool FUN_140526260()
{
    return true;
}
}   // namespace f4m_140526260

// @f4 0x140526270
namespace f4m_140526270 {
// Always true (a trivial override).
bool FUN_140526270()
{
    return true;
}
}   // namespace f4m_140526270

// @f4 0x140526280
namespace f4m_140526280 {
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

// src: reasoned name. Render-wide switches; only the decal switch at +0xc4 is used here.
struct RenderSwitches {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint32_t unkC0;
    bool decalsEnabled;  // C4
};

RenderSwitches* FUN_142857720();  // the render switches

// src: STRING "ToggleDecalRendering" (short name "TDR", help "Toggle decal rendering"), opcode 0x1cc; this is the command's execute function,
// named the way the modding community names command handlers (Cmd_<command>_Execute).
// Turns decal rendering off when it is on and on when it is off, saying which on the console.
bool Cmd_ToggleDecalRendering_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                      TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                      ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (FUN_142857720()->decalsEnabled) {
        DAT_1458e0ae0->FUN_141262e90("Decal Rendering Off");
        FUN_142857720()->decalsEnabled = false;
    } else {
        DAT_1458e0ae0->FUN_141262e90("Decal Rendering On");
        FUN_142857720()->decalsEnabled = true;
    }
    return true;
}
}   // namespace f4m_140526280

// @f4 0x1405262e0
namespace f4m_1405262e0 {
extern bool DAT_1436e95e8;
bool FUN_1404e37d0(void* a, void* b, void* c, void* d, void* e, void* f, void* g, int* state);

bool FUN_1405262e0(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h)
{
    int state = -1;
    if (!FUN_1404e37d0(a, b, h, c, d, e, f, &state))
        return false;
    if (state == 0)
        DAT_1436e95e8 = false;
    else if (state == 1)
        DAT_1436e95e8 = true;
    return true;
}
}   // namespace f4m_1405262e0

// @f4 0x140526370
namespace f4m_140526370 {
// Always true (a trivial override).
bool FUN_140526370()
{
    return true;
}
}   // namespace f4m_140526370

// @f4 0x140526380
namespace f4m_140526380 {
// src: reasoned name

void FUN_1401e4ee0();

bool FUN_140526380()
{
    FUN_1401e4ee0();
    return 1;
}
}   // namespace f4m_140526380

// @f4 0x1405263a0
namespace f4m_1405263a0 {
extern unsigned char DAT_142c9ed30[];

class TESObjectREFR;

struct MobDialogueFlagResetter {
    void* vtable;
    uint32_t flags;
};

struct ResetDialogueFlagsParam {
    const void* data[3];
};

extern void* DAT_1458cee98;
extern void* DAT_145aa4388;
extern char* DAT_1458cf080;
extern "C" void FUN_140f07000(void* list, MobDialogueFlagResetter* functor);
extern "C" void FUN_140ea6970(void* player);
extern "C" int32_t FUN_140535810(TESObjectREFR* ref);

static inline TESObjectREFR** RefArrayBegin(BSTArrayHeapAllocator* allocator, uint32_t* count)
{
    if (*count == 0)
        return 0;
    return static_cast<TESObjectREFR**>(allocator->data);
}

static inline TESObjectREFR** RefArrayEnd(BSTArrayHeapAllocator* allocator, uint32_t* count)
{
    if (*count == 0)
        return 0;
    return static_cast<TESObjectREFR**>(allocator->data) + *count;
}

bool FUN_1405263a0(ResetDialogueFlagsParam* param, const char* scriptData, TESObjectREFR* apRefObject,
                   TESObjectREFR* apContainer, void* apScript, void* apScriptLocals, float& afReturnValue,
                   uint32_t& auiOffset)
{
    {
        MobDialogueFlagResetter resetter;
        resetter.vtable = &DAT_142c9ed30;
        resetter.flags = 0;
        FUN_140f07000(DAT_1458cee98, &resetter);
    }
    FUN_140ea6970(DAT_145aa4388);

    BSTArrayHeapAllocator* allocator = reinterpret_cast<BSTArrayHeapAllocator*>(DAT_1458cf080 + 0x7b8);
    uint32_t* count = reinterpret_cast<uint32_t*>(DAT_1458cf080 + 0x7c8);
    TESObjectREFR** it = RefArrayBegin(allocator, count);
    TESObjectREFR** last = RefArrayEnd(allocator, count);
    for (; it != last; ++it) {
        if (*it && FUN_140535810(*it) == 0)
            break;
    }
    return true;
}
}   // namespace f4m_1405263a0

// @f4 0x140526430
namespace f4m_140526430 {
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
class PlayerCharacter;
class TESForm;
class TESRace;

extern PlayerCharacter* DAT_145aa4388;  // the player
extern TESObjectREFR* DAT_1459d6fd0;    // a reference whose greeting goes through the dialogue manager

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

// Whether a form is a race (form type 0x11).
inline bool IsRace(const TESForm* form)
{
    return reinterpret_cast<const uint8_t*>(form)[0x1A] == 0x11;
}

// The form as a race, or NULL.
inline TESRace* AsRace(TESForm* form)
{
    return IsRace(form) ? reinterpret_cast<TESRace*>(form) : NULL;
}

TESForm* FUN_140152eb0(const char* editorID);                                    // looks a form up by editor ID
void FUN_140db6ba0(Actor* actor, TESRace* race, bool isSpecialRef, bool unk);   // changes the actor's race
void FUN_140d8a1f0(Actor* actor, void* unk1, bool unk2, bool unk3, uint32_t unk4);  // refreshes the actor

// src: STRING "SetRace" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Changes the calling actor's (or the player's) race to the race with the given editor ID, trying the name with
// "Race" appended when the name alone is not a race.
bool Cmd_SetRace_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                         TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                         ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char raceName[512];
    raceName[0] = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, raceName)) {
        return false;
    }
    if (!refObject) {
        refObject = reinterpret_cast<TESObjectREFR*>(DAT_145aa4388);
    }
    if (refObject) {
        Actor* actor = AsActor(refObject);
        if (actor) {
            void* baseObject = *reinterpret_cast<void**>(reinterpret_cast<char*>(actor) + 0xE0);
            TESRace* currentRace = baseObject ? *reinterpret_cast<TESRace**>(static_cast<char*>(baseObject) + 0x1B8) : NULL;
            TESForm* form = FUN_140152eb0(raceName);
            if (!form || !IsRace(form)) {
                strcat_s(raceName, sizeof(raceName), "Race");
                form = FUN_140152eb0(raceName);
            }
            TESRace* race = form ? AsRace(form) : NULL;
            if (currentRace != race) {
                FUN_140db6ba0(actor, race, reinterpret_cast<TESObjectREFR*>(actor) == DAT_1459d6fd0, true);
                FUN_140d8a1f0(actor, NULL, false, true, 0);
                return true;
            }
            ConsoleLog* console = DAT_1458e0ae0;
            if (form) {
                console->FUN_141262e90("SetRace not called with a race form name.");
                return true;
            }
            console->FUN_141262e90("SetRace could not find a matching form.");
            return true;
        }
    }
    DAT_1458e0ae0->FUN_141262e90("SetRace requires an actor to function.");
    return true;
}
}   // namespace f4m_140526430

// @f4 0x1405265b0
namespace f4m_1405265b0 {
// Always true (a trivial override).
bool FUN_1405265b0()
{
    return true;
}
}   // namespace f4m_1405265b0

// @f4 0x1405265c0
namespace f4m_1405265c0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

void FUN_141b26490(bool enable);  // turns controller rumble on or off

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "EnableRumble", opcode 0x24e; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Turns controller rumble on (nonzero) or off (zero).
bool Cmd_EnableRumble_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t enable = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &enable)) {
        return false;
    }
    FUN_141b26490(enable != 0);
    return true;
}
}   // namespace f4m_1405265c0

// @f4 0x140526630
namespace f4m_140526630 {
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

extern bool DAT_1438c50a7;  // whether decals are drawn with depth bias

// src: STRING "ToggleDepthBias" (short name "tdb", help "toggles depth bias for decals on or off"), opcode 0x1e4; this is the command's execute function.
// Turns depth bias for decals on or off and reports the new state on the console.
bool FUN_140526630(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    DAT_1438c50a7 = !DAT_1438c50a7;
    DAT_1458e0ae0->FUN_141262e90("Depth Bias is now %s!", DAT_1438c50a7 ? "ON" : "OFF");
    return true;
}
}   // namespace f4m_140526630

// @f4 0x140526680
namespace f4m_140526680 {
// Always true (a trivial override).
bool FUN_140526680()
{
    return true;
}
}   // namespace f4m_140526680

// @f4 0x140526690
namespace f4m_140526690 {
// Always true (a trivial override).
bool FUN_140526690()
{
    return true;
}
}   // namespace f4m_140526690

// @f4 0x1405266a0
namespace f4m_1405266a0 {
// Always true (a trivial override).
bool FUN_1405266a0()
{
    return true;
}
}   // namespace f4m_1405266a0

// @f4 0x1405266b0
namespace f4m_1405266b0 {
// Always true (a trivial override).
bool FUN_1405266b0()
{
    return true;
}
}   // namespace f4m_1405266b0

// @f4 0x1405269a0
namespace f4m_1405269a0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

extern uint16_t DAT_14384bbb0;  // particle limit of a non-master particle system emitter

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetEmitterParticleMax" (help "Sets the maximum number of particles emitted by a non-master particle system emitter"), opcode 0x1ea; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Sets the particle limit; values that do not fit 16 bits are rejected.
bool Cmd_SetEmitterParticleMax_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                       TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                       ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t maxParticles = 0;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &maxParticles) && maxParticles <= 0xFFFF) {
        DAT_14384bbb0 = static_cast<uint16_t>(maxParticles);
        return true;
    }
    return false;
}
}   // namespace f4m_1405269a0

// @f4 0x140526a10
namespace f4m_140526a10 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

extern uint16_t DAT_14384eea4;  // particle limit of a master particle system emitter set

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetMPSParticleMax" (help "Sets the maximum number of particles emitted by master particle system emitter set"), opcode 0x1eb; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Sets the particle limit; values that do not fit 16 bits are rejected.
bool Cmd_SetMPSParticleMax_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t maxParticles = 0;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &maxParticles) && maxParticles <= 0xFFFF) {
        DAT_14384eea4 = static_cast<uint16_t>(maxParticles);
        return true;
    }
    return false;
}
}   // namespace f4m_140526a10

// @f4 0x140526a80
namespace f4m_140526a80 {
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

extern int32_t DAT_14384dcc8;  // BSTaskThread::sPauseSleepValue, in milliseconds (-1 disables it)

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetTaskThreadSleep" (help "Sets the task thread sleep value (-1 to disable)."), opcode 0x1ec; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Sets BSTaskThread::sPauseSleepValue and reports the new value on the console.
bool Cmd_SetTaskThreadSleep_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t milliseconds = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &milliseconds)) {
        return false;
    }
    DAT_14384dcc8 = milliseconds;
    DAT_1458e0ae0->FUN_141262e90("BSTaskThread::sPauseSleepValue set to %d ms", milliseconds);
    return true;
}
}   // namespace f4m_140526a80

// @f4 0x140526b00
namespace f4m_140526b00 {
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

extern int32_t DAT_14384dcd0;  // BSTaskThread::sUpdateSleepValue, in milliseconds (-1 disables it)

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetTaskThreadUpdateSleep" (help "Sets the task thread update sleep value (-1 to disable)."), opcode 0x1ed; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Sets BSTaskThread::sUpdateSleepValue and reports the new value on the console.
bool Cmd_SetTaskThreadUpdateSleep_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t milliseconds = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &milliseconds)) {
        return false;
    }
    DAT_14384dcd0 = milliseconds;
    DAT_1458e0ae0->FUN_141262e90("BSTaskThread::sUpdateSleepValue set to %d ms", milliseconds);
    return true;
}
}   // namespace f4m_140526b00

// @f4 0x140526b80
namespace f4m_140526b80 {
// Always true (a trivial override).
bool FUN_140526b80()
{
    return true;
}
}   // namespace f4m_140526b80

// @f4 0x140526b90
namespace f4m_140526b90 {
// Always true (a trivial override).
bool FUN_140526b90()
{
    return true;
}
}   // namespace f4m_140526b90

// @f4 0x140526ba0
namespace f4m_140526ba0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "LoadFlashMovie" (help "Loads a Flash movie for the GUI"), opcode 0x1f1; this is the command's execute function,
// named the way the modding community names command handlers (Cmd_<command>_Execute).
// Reads its movie path argument; this build does nothing further with it.
bool Cmd_LoadFlashMovie_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char moviePath[260];
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, moviePath)) {
        return false;
    }
    return true;
}
}   // namespace f4m_140526ba0

// @f4 0x140526ca0
namespace f4m_140526ca0 {
extern void* DAT_1458d0ac8;
uint8_t FUN_1404e37d0(void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* FUN_141b41d40(void*, void*);
void* FUN_141b41e60(void*);
void* FUN_14204cb90(void*, void*, int);

bool FUN_140526ca0(void* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6, void* apArg7, void* apArg8)
{
    int tmp;
    unsigned char tmp2[272];
    unsigned char tmp3[8];
    tmp = 0;
    unsigned char result = FUN_1404e37d0(apArg1, apArg2, apArg8, apArg3, apArg4, apArg5, apArg6, tmp2, &tmp);
    if (result == 0)
    {
        return 0;
    }
    int value6;
    void* value7;
    void* value8;
    if (1 == tmp) {
        void* value2 = DAT_1458d0ac8;
        void* result2 = FUN_141b41d40(tmp3, tmp2);
        value7 = result2;
        value6 = 4;
        value8 = value2;
    } else {
        void* value4 = DAT_1458d0ac8;
        void* result3 = FUN_141b41d40(tmp3, tmp2);
        value7 = result3;
        value6 = 3;
        value8 = value4;
    }
    FUN_14204cb90(value8, value7, value6);
    FUN_141b41e60(tmp3);
    return true;
}
}   // namespace f4m_140526ca0

// @f4 0x140526d70
namespace f4m_140526d70 {
struct BinaryStream
{
    virtual void vf0(int);
    virtual bool vf1();
};

struct VMBridge
{
    virtual void vf0(bool);
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(const char*);
};

struct ConsoleData
{
    virtual void vf0(int);
    uint8_t pad8[0x10];
    int m18; // +0x18
    uint8_t pad1c[0xc];
    int m28; // +0x28
    uint8_t pad2c[0x4];
    BinaryStream* m30; // +0x30
};

struct ConsolePtr
{
    ConsoleData* p; // +0x0
};

struct Handle
{
    uint32_t iBits; // +0x0
};

extern int DAT_1438cce04;
extern void* DAT_1458d0ac8;
extern void* DAT_1458e0ae0;

bool FUN_1404e37d0(void*, void*, void*, void*, void*, void*, void*, void*);
BinaryStream* FUN_140535a60(const char*);
int __stdcall FUN_1400431d0(char*, size_t, const char*, ...);
void FUN_141262e90(void*, const char*, ...);
void FUN_14125bde0();
VMBridge* FUN_14125bfb0(bool);
void FUN_14053d010(void*);
extern "C" void FUN_14000a8a0(void*, void*);
const BSFixedString& FUN_14204aad0();
void FUN_14053c6c0(void*, const BSFixedString&, int, void*);

bool FUN_140526d70(void* apParameters, const char* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    char fileName[260];
    char fileName2[260];
    ConsolePtr pdata;
    Handle handle;

    fileName[0] = 0;
    memset(fileName + 1, 0, sizeof(fileName) - 1);
    if (!FUN_1404e37d0(apParameters, (void*)apCompiledParams, &auiOffset, apRefObject, apContainer, apScript, apScriptLocals, fileName))
        return false;
    struct LengthHolder { size_t v; } length;
    length.v = strlen(fileName);
    if (length.v == 0 || fileName[0] == '*')
    {
        VMBridge* vmBridge = FUN_14125bfb0(true);
        if (vmBridge != 0)
        {
            vmBridge->vf0(true);
            vmBridge->vf4("pickbat()");
            vmBridge->vf0(false);
        }
        else
        {
            FUN_141262e90(DAT_1458e0ae0, "You must enter a filename.");
        }
        goto tail_p2;
    }
    BinaryStream* stream = FUN_140535a60(fileName);
    if (stream != 0)
    {
        if (stream->vf1())
            goto process;
        stream->vf0(1);
    }
    if (length.v > 4 && _strnicmp(fileName + length.v - 4, ".txt", 4) == 0)
        goto format;
    strcat_s(fileName, sizeof(fileName) - 1 - length.v, ".txt");
    stream = FUN_140535a60(fileName);
    if (stream != 0)
    {
        if (stream->vf1())
            goto process;
        stream->vf0(1);
    }
format:
    FUN_1400431d0(fileName2, sizeof(fileName2), "BatchFiles\\%s", fileName);
    stream = FUN_140535a60(fileName2);
process:
    if (stream != 0 && stream->vf1())
    {
        FUN_14125bde0();
        FUN_14053d010(&pdata);
        ConsoleData* data = pdata.p;
        data->m30 = stream;
        int handleBits;
        if (apRefObject != 0 && (*(uint32_t*)((uint8_t*)apRefObject + 0x28) & 0x3ff) == 0)
        {
            handleBits = DAT_1438cce04;
        }
        else
        {
            FUN_14000a8a0(&handle, apRefObject);
            handleBits = (int)handle.iBits;
        }
        data->m28 = handleBits;
        data->m18 = 2;
        void* messageQueue = DAT_1458d0ac8;
        FUN_14053c6c0(messageQueue, FUN_14204aad0(), 0, &pdata);
        if (pdata.p != 0)
            pdata.p->vf0(1);
    }
    else
    {
        FUN_141262e90(DAT_1458e0ae0, "Batch file could not be found/opened.");
        if (stream != 0)
            stream->vf0(1);
    }
    tail_p2:
    return true;
}
}   // namespace f4m_140526d70
