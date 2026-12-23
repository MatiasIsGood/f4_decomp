// src/f4staging/f4blk_140520000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// @f4 0x14052b140
namespace f4m_14052b140 {
// Always true (a trivial override).
bool FUN_14052b140()
{
    return true;
}
}   // namespace f4m_14052b140

// @f4 0x14052b150
namespace f4m_14052b150 {
extern void* DAT_1458e0ae0;
extern const char DAT_142ca0418[];
void FUN_141262e90(void*, const char*);

bool FUN_14052b150()
{
    FUN_141262e90(DAT_1458e0ae0, DAT_142ca0418);
    return true;
}
}   // namespace f4m_14052b150

// @f4 0x14052b180
namespace f4m_14052b180 {
struct ScriptParameter;
struct Script;
struct ScriptLocals;
class TESObjectREFR;
struct Console;
bool FUN_1404e37d0(const ScriptParameter*, const uint8_t*, uint32_t*, TESObjectREFR*,
                   TESObjectREFR*, Script*, ScriptLocals*, ...);
void FUN_141262e90(Console*, const char* format, ...);
extern Console* DAT_1458e0ae0;
extern const char DAT_142c4bb83[];
extern float DAT_143850cb8, DAT_143850cbc, DAT_143850cc0, DAT_143850cc4;
extern float DAT_143850cc8, DAT_143850ccc, DAT_143850cd0;
extern bool DAT_143850cd4, DAT_143850cd5, DAT_143850cd6;
extern int DAT_143850cdc;

bool FUN_14052b180(const ScriptParameter* parameters, const uint8_t* bytecode,
                   TESObjectREFR* subject, TESObjectREFR* parent, Script* script,
                   ScriptLocals* locals, double*, uint32_t* offset)
{
    char option[512], value[512], third[512], fourth[512];
    option[0] = value[0] = third[0] = fourth[0] = 0;
    if (parameters) {
        const bool extracted = FUN_1404e37d0(parameters, bytecode, offset, subject, parent,
                                            script, locals, option, value, third, fourth);
        if (!extracted) return extracted;
    }
    if (option[0] == DAT_142c4bb83[0]) {
        FUN_141262e90(DAT_1458e0ae0, "Dynamic resolution is width: %.2f, height: %.2f .\n Decrease speed: %.4f, increase speed : %.4f .\n",
                      DAT_143850cb8, DAT_143850cbc, DAT_143850ccc, DAT_143850cc8);
    } else if (!_strnicmp(option, "width", 5)) {
        DAT_143850cc0 = static_cast<float>(atof(value));
        FUN_141262e90(DAT_1458e0ae0, "Dynamic width is now : %f.", DAT_143850cc0);
    } else if (!_strnicmp(option, "height", 6)) {
        DAT_143850cc4 = static_cast<float>(atof(value));
        FUN_141262e90(DAT_1458e0ae0, "Dynamic height is now : %f.", DAT_143850cc4);
    } else if (!_strnicmp(option, "freeze", 6)) {
        const bool previous = DAT_143850cd5;
        DAT_143850cd5 = !previous;
        FUN_141262e90(DAT_1458e0ae0, "Resolution is now %s.", previous ? "dynamic" : "frozen");
    } else if (!_strnicmp(option, "incSpeed", 4)) {
        DAT_143850cc8 = static_cast<float>(atof(value));
        FUN_141262e90(DAT_1458e0ae0, "Increase speed is now : %f.", DAT_143850cc8);
    } else if (!_strnicmp(option, "decSpeed", 4)) {
        DAT_143850ccc = static_cast<float>(atof(value));
        FUN_141262e90(DAT_1458e0ae0, "Decrease speed is now : %f.", DAT_143850ccc);
    } else if (!_strnicmp(option, "increase", 4)) {
        DAT_143850cd4 = true;
        FUN_141262e90(DAT_1458e0ae0, "The dynamic resolution will now increase.");
    } else if (!_strnicmp(option, "decrease", 4)) {
        DAT_143850cd4 = false;
        FUN_141262e90(DAT_1458e0ae0, "The dynamic resolution will now decrease.");
    } else if (!_strnicmp(option, "delta", 4)) {
        DAT_143850cd0 = static_cast<float>(atof(value));
        FUN_141262e90(DAT_1458e0ae0, "The delta for movement detection is now %f.", DAT_143850cd0);
    } else if (!_strnicmp(option, "move", 4)) {
        const bool previous = DAT_143850cd6;
        DAT_143850cd6 = !previous;
        FUN_141262e90(DAT_1458e0ae0, "The resolution only increase when the player is moving: %s.", previous ? "false" : "true");
    } else if (!_strnicmp(option, "pause", 5)) {
        DAT_143850cdc = atoi(value);
        FUN_141262e90(DAT_1458e0ae0, "The resolution will now increase every %i frames.", DAT_143850cdc);
    }
    return true;
}
}   // namespace f4m_14052b180

// @f4 0x14052b5f0
namespace f4m_14052b5f0 {
struct ScriptParameter;
struct Script;
struct ScriptLocals;
struct ScriptReference;
struct Console;

extern float DAT_1436f1054; // viewport left
extern float DAT_1436f1070; // viewport right
extern float DAT_1436f1074; // viewport top
extern float DAT_1436f1078; // viewport bottom
extern Console* DAT_1458e0ae0;
extern bool DAT_1459da133; // viewport values changed

bool FUN_1404e37d0(const ScriptParameter* parameters, const uint8_t* bytecode,
                   uint32_t* offset, ScriptReference* callingReference,
                   ScriptReference* containingReference, Script* script,
                   ScriptLocals* locals, ...);
void FUN_141262e90(Console* console, const char* format, ...);

bool FUN_14052b5f0(const ScriptParameter* parameters, const uint8_t* bytecode,
                   ScriptReference* callingReference, ScriptReference* containingReference,
                   Script* script, ScriptLocals* locals, void* result, uint32_t* offset)
{
    if (!FUN_1404e37d0(parameters, bytecode, offset, callingReference,
                        containingReference, script, locals, &DAT_1436f1054,
                        &DAT_1436f1070, &DAT_1436f1074, &DAT_1436f1078))
    {
        return false;
    }

    FUN_141262e90(DAT_1458e0ae0, "Changed viewport values x1= %0.2f x2= %0.2f y1=%0.2f y2=%0.2f",
                  DAT_1436f1054, DAT_1436f1070, DAT_1436f1074, DAT_1436f1078);
    DAT_1459da133 = true;
    return true;
}
}   // namespace f4m_14052b5f0

// @f4 0x14052b6d0
namespace f4m_14052b6d0 {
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

extern uint32_t DAT_1459da134;  // book text offset, x
extern uint32_t DAT_1459da138;  // book text offset, y
extern bool DAT_1459da13c;      // set once the book offset has been changed

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetBookOffset" (short name "setbookoffset", help "Set the text display offset on a book"), opcode
// 0x301; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Sets the book text offset from its optional x and y arguments and reports the values on the console.
bool Cmd_SetBookOffset_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &DAT_1459da134, &DAT_1459da138)) {
        return false;
    }
    DAT_1459da13c = true;
    DAT_1458e0ae0->FUN_141262e90("Changed Book offset values x=%u y=%u", DAT_1459da134, DAT_1459da138);
    return true;
}
}   // namespace f4m_14052b6d0

// @f4 0x14052b760
namespace f4m_14052b760 {
extern const char DAT_142c9cab4[];
extern void* DAT_1458e0ae0;

void FUN_141262e90(void*, const char*, const char*);

bool FUN_14052b760()
{
    FUN_141262e90(DAT_1458e0ae0, "Multi-threaded Deferred Lights Rendering is %s", DAT_142c9cab4);
    return true;
}
}   // namespace f4m_14052b760

// @f4 0x14052b790
namespace f4m_14052b790 {
extern void* DAT_1458e0ae0;
extern const char DAT_142ca0898[];
void FUN_141262e90(void*, const char*);

bool FUN_14052b790()
{
    FUN_141262e90(DAT_1458e0ae0, DAT_142ca0898);
    return true;
}
}   // namespace f4m_14052b790

// @f4 0x14052b7c0
namespace f4m_14052b7c0 {
struct Localm18;
struct Arg2;

struct Localm18
{
	unsigned int u0;
	char pad04[0xc];
};

struct Arg2
{
	char pad00[0x1a];
	unsigned char u1a;
};

unsigned char FUN_1404e37d0(unsigned __int64, unsigned __int64, unsigned __int64, Arg2*, unsigned __int64, unsigned __int64, unsigned __int64, void*);
unsigned __int64 FUN_140db6d20(Arg2*, unsigned char, unsigned char);

unsigned char FUN_14052b7c0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* apArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, void*, unsigned __int64 auiArg7)
{
	Localm18 kLocalm18;
	kLocalm18.u0 = 0;
	unsigned char r0 = FUN_1404e37d0(auiArg0, auiArg1, auiArg7, apArg2, auiArg3, auiArg4, auiArg5, &kLocalm18);
	unsigned __int64 v2;
	v2 = r0;
	if ((unsigned char)r0)
	{
	unsigned __int64 v1;
	v1 = r0;
	if (apArg2)
	{
	unsigned __int64 v0;
	v0 = r0;
	if ((apArg2->u1a == 0x41 ? apArg2 : 0))
	{
	unsigned __int64 r1 = FUN_140db6d20(apArg2, kLocalm18.u0 > 0, 1);
	v0 = r1;
	}
	v1 = v0;
	}
	v2 = v1;
	}
	return 1;
}
}   // namespace f4m_14052b7c0

// @f4 0x14052b850
namespace f4m_14052b850 {
uint64_t FUN_141262e90(uint64_t, uint64_t);
uint64_t FUN_1401f30f0(uint64_t);

extern uint64_t DAT_1458e0ae0;
extern unsigned char DAT_142ca0940[];

uint8_t FUN_14052b850(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (arg3 == 0) {
        const uint64_t value1 = DAT_1458e0ae0;
        const uint64_t callResult1 = FUN_141262e90(value1, reinterpret_cast<uintptr_t>(DAT_142ca0940));
        return 1;
    }
    const uint64_t callResult1 = FUN_1401f30f0(arg3);
    if (static_cast<uint8_t>(callResult1) != 0) {
        return 1;
    }
    const uint64_t value2 = DAT_1458e0ae0;
    FUN_141262e90(value2, reinterpret_cast<uintptr_t>(DAT_142ca0940));
    return 1;
}
}   // namespace f4m_14052b850

// @f4 0x14052b890
namespace f4m_14052b890 {
class ConsoleLog;
struct SCRIPT_PARAMETER;
enum SEX {};
class Script;
class ScriptLocals;
class TESActorBase;
class TESObjectREFR;
class TESRace;
namespace BGSCharacterMorph {
class FacialBoneRegion;
}
namespace BSFaceGenUtils { void AddBoneTint(TESObjectREFR *, int); }
bool FUN_14052b890(uint8_t *a1,char *a2,uint8_t *a3,uint8_t *a4, uint8_t *a5,uint8_t *a6,float *a7,uint32_t *a8);
class ConsoleLog {
public:
    void PrintLine(char const *, ...);
};
class Script {
public:
    static bool ParseParameters(SCRIPT_PARAMETER const *, char const *, unsigned int &, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, ...);
};
class TESActorBase {
public:
    SEX GetSex() const;
};
class TESRace {
public:
    BGSCharacterMorph::FacialBoneRegion * GetFacialBoneRegionByIndex(SEX, unsigned int) const;
};

extern uint8_t * DAT_1458e0ae0;
extern __declspec(thread) char DAT_146a8c830;

bool FUN_14052b890(uint8_t *a1,char *a2,uint8_t *a3,uint8_t *a4, uint8_t *a5,uint8_t *a6,float *a7,uint32_t *a8)
{
    bool v1;
    uint32_t SVar2;
    uint8_t *self;
    uint8_t *v3;
    uint8_t *this_00;
    uint32_t home_18;

    if (a3 != (uint8_t *)0x0) {
        home_18 = 0x7fffffff;
        v1 = Script::ParseParameters((SCRIPT_PARAMETER const *)(a1), (char const *)(a2), *(unsigned int *)(a8), (TESObjectREFR *)(a3), (TESObjectREFR *)(a4), (Script *)(a5), (ScriptLocals *)(a6), &home_18);
        if (!v1) {
            return false;
        }
        self = (uint8_t *)(*(uint64_t (**)(uint8_t *))(*(int64_t *)a3 + 0x488))(a3);
        this_00 = *(uint8_t **)(a3 + 0xe0);
        if ((this_00 == (uint8_t *)0x0) || (this_00[0x1a] != (uint8_t)0x2d)) {
            this_00 = (uint8_t *)0x0;
        }
        if ((self != (uint8_t *)0x0) && (this_00 != (uint8_t *)0x0)) {
            SVar2 = ((uint32_t)(((TESActorBase *)(this_00))->GetSex()));
            v3 = ((uint8_t *)(((TESRace *)(self))->GetFacialBoneRegionByIndex((SEX)(SVar2), home_18)));
            if (v3 != (uint8_t *)0x0) {
                BSFaceGenUtils::AddBoneTint((TESObjectREFR *)(a3), *(int *)(v3 + 0x88));
                return true;
            }
        }
    }
    else {
        if (DAT_146a8c830 != '\0') {
            ((ConsoleLog *)(DAT_1458e0ae0))->PrintLine((char const *)("No Reference Selected"));
        }
    }
    return true;
}
}   // namespace f4m_14052b890

// @f4 0x14052b9a0
namespace f4m_14052b9a0 {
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

class PlayerCharacter;
class TESTopicInfo;

extern PlayerCharacter* DAT_145aa4388;  // the player
extern TESObjectREFR* DAT_1459d6fd0;    // a reference whose greeting goes through the dialogue manager
extern void* DAT_1458d0778;             // the dialogue manager

// Finds a dialogue topic info of a category/subtype for a speaker and target.
TESTopicInfo* FUN_1407fa8e0(void* manager, uint32_t category, uint32_t subtype, PlayerCharacter* speaker,
                            TESObjectREFR* target, void* unk1, void* unk2, void* unk3);
TESTopicInfo* FUN_1403ee9f0(TESObjectREFR* speaker);  // the speaker's hello/greeting
const char* FUN_14040b760(void* form);                // a form's display name

// A form's id (+0x14).
inline uint32_t FormIDOf(const void* form)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(form) + 0x14);
}

// src: STRING "GetHelloorGreeting" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Finds the calling reference's hello/greeting for the given actor and, when console echo is on, prints it.
bool Cmd_GetHelloorGreeting_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* actor = NULL;
    if (!refObject || !FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &actor)) {
        return false;
    }
    TESTopicInfo* greeting;
    if (refObject == DAT_1459d6fd0 && actor) {
        greeting = FUN_1407fa8e0(DAT_1458d0778, 7, 0x76, DAT_145aa4388, actor, NULL, NULL, NULL);
    } else {
        greeting = FUN_1403ee9f0(refObject);
    }
    if (DAT_146a8c830 && actor) {
        if (greeting) {
            ConsoleLog* console = DAT_1458e0ae0;
            console->FUN_141262e90("%s (%08X) has hello/greeting (%08x) for this actor  %s (%08X)",
                                         FUN_14040b760(refObject), FormIDOf(refObject), FormIDOf(greeting),
                                         FUN_14040b760(actor), FormIDOf(actor));
        } else {
            const uint32_t speakerID = FormIDOf(refObject);
            ConsoleLog* console = DAT_1458e0ae0;
            console->FUN_141262e90("%s (%08X) has no hello/greeting for this actor  %s (%08X)",
                                   FUN_14040b760(refObject), speakerID, FUN_14040b760(actor), FormIDOf(actor));
        }
    }
    return true;
}
}   // namespace f4m_14052b9a0

// @f4 0x14052bb40
namespace f4m_14052bb40 {
// Always true (a trivial override).
bool FUN_14052bb40()
{
    return true;
}
}   // namespace f4m_14052bb40

// @f4 0x14052bb50
namespace f4m_14052bb50 {
// Always true (a trivial override).
bool FUN_14052bb50()
{
    return true;
}
}   // namespace f4m_14052bb50

// @f4 0x14052bb60
namespace f4m_14052bb60 {
// Always true (a trivial override).
bool FUN_14052bb60()
{
    return true;
}
}   // namespace f4m_14052bb60

// @f4 0x14052bb70
namespace f4m_14052bb70 {
// Always true (a trivial override).
bool FUN_14052bb70()
{
    return true;
}
}   // namespace f4m_14052bb70

// @f4 0x14052bb80
namespace f4m_14052bb80 {
// Always true (a trivial override).
bool FUN_14052bb80()
{
    return true;
}
}   // namespace f4m_14052bb80

// @f4 0x14052bb90
namespace f4m_14052bb90 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// Script::ExtractArgs (variadic: one output pointer per parameter)
bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset, TESObjectREFR* thisObj,
                   TESObjectREFR* containingObj, Script* script, ScriptLocals* locals, ...);

// Execute handler of the "DismemberActor" ("dismember") console command, parameters "Bone Name, SegmentID, Cut Offset".
// src: the command's name strings in the executable (its script-function table entry points here)
bool Cmd_DismemberActor_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
                                TESObjectREFR* containingObj, Script* script, ScriptLocals* locals, float& result,
                                uint32_t& opcodeOffset)
{
    char boneName[512] = { 0 };
    uint32_t segmentID = 0;
    float cutOffset = 0.0f;
    if (FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, script, locals, boneName, &segmentID, &cutOffset)) {
        return true;
    }
    return false;
}
}   // namespace f4m_14052bb90

// @f4 0x14052bc60
namespace f4m_14052bc60 {
// Always true (a trivial override).
bool FUN_14052bc60()
{
    return true;
}
}   // namespace f4m_14052bc60

// @f4 0x14052bc70
namespace f4m_14052bc70 {
uint64_t FUN_1404e37d0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_14124c0d0(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_1458ceb28;

uint8_t FUN_14052bc70(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7, uint64_t arg8)
{
    uint64_t outputValue1;
    uint64_t outputValue2;
    outputValue1 = static_cast<uint64_t>(0);
    outputValue2 = static_cast<uint64_t>(0);
    const uint64_t callResult1 = FUN_1404e37d0(arg1, arg2, arg8, arg3, arg4, arg5, arg6, reinterpret_cast<uintptr_t>(&outputValue1), reinterpret_cast<uintptr_t>(&outputValue2));
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value4 = outputValue1;
        if (!(value4 == 0)) {
            const uint8_t value5 = *reinterpret_cast<const uint8_t*>(value4 + 0x1a);
            if (!(value5 != 0x63)) {
                const uint64_t value6 = outputValue2;
                const uint64_t value7 = DAT_1458ceb28;
                FUN_14124c0d0(value7, value4, value6, value6);
                return 1;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_14052bc70

// @f4 0x14052bd00
namespace f4m_14052bd00 {
struct Localm88;

struct Member10_Localm88
{
	char data[0x8];
};

struct Localm88
{
	unsigned __int64 u0;
	char pad08[0x8];
	Member10_Localm88 k10;
	char pad18[0x68];
};

unsigned char FUN_1404e37d0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*);
void FUN_14072a7d0(void*, unsigned __int64);
unsigned char FUN_1404d8fe0(void*, unsigned __int64, unsigned int, unsigned __int64);

unsigned char FUN_14052bd00(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7)
{
	Localm88 kLocalm88;
	kLocalm88.u0 = 0;
	unsigned char r0 = FUN_1404e37d0(auiArg0, auiArg1, auiArg7, auiArg2, auiArg3, auiArg4, auiArg5, &kLocalm88);
	if ((unsigned char)r0)
	{
	FUN_14072a7d0(&kLocalm88.k10, auiArg2);
	unsigned char r2 = FUN_1404d8fe0(&kLocalm88.k10, kLocalm88.u0, 0, auiArg6);
	return (unsigned char)r2;
	}
	return 1;
}
}   // namespace f4m_14052bd00

// @f4 0x14052bda0
namespace f4m_14052bda0 {
// Always true (a trivial override).
bool FUN_14052bda0()
{
    return true;
}
}   // namespace f4m_14052bda0

// @f4 0x14052bdb0
namespace f4m_14052bdb0 {
// Always true (a trivial override).
bool FUN_14052bdb0()
{
    return true;
}
}   // namespace f4m_14052bdb0

// @f4 0x14052bdc0
namespace f4m_14052bdc0 {
// Always true (a trivial override).
bool FUN_14052bdc0()
{
    return true;
}
}   // namespace f4m_14052bdc0

// @f4 0x14052bdd0
namespace f4m_14052bdd0 {
// Always true (a trivial override).
bool FUN_14052bdd0()
{
    return true;
}
}   // namespace f4m_14052bdd0

// @f4 0x14052bde0
namespace f4m_14052bde0 {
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

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

void FUN_140d6e290(Actor* actor);                                  // updates the actor's awake sound
void FUN_140d6e4c0(Actor* actor, float volume, uint16_t fadeTime); // fades it
void FUN_140d6e580(Actor* actor);                                  // pauses it
void FUN_140d6e610(Actor* actor);                                  // stops it
void FUN_140d6e6a0(Actor* actor);                                  // resumes it

// src: STRING "UpdateAwakeSound" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Controls the calling actor's awake sound: no command updates it; "fade <volume> <time>", "pause", "stop" and
// "resume" do what they say; anything else lists the commands.
bool Cmd_UpdateAwakeSound_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char command[512] = "";
    char volumeText[512] = "";
    char timeText[512] = "";
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, command,
                      volumeText, timeText) && refObject) {
        Actor* actor = AsActor(refObject);
        if (actor) {
            if (!command[0]) {
                FUN_140d6e290(actor);
            } else if (_stricmp(command, "fade") == 0) {
                const float volume = static_cast<float>(atof(volumeText));
                const float clamped = volume > 1.0f ? 1.0f : (volume >= 0.0f ? volume : 0.0f);
                const uint16_t parsedTime = static_cast<uint16_t>(atoi(timeText));
                const uint16_t time = parsedTime > 0xFFFF ? 0xFFFF : parsedTime;
                FUN_140d6e4c0(actor, clamped, time);
            } else if (_stricmp(command, "pause") == 0) {
                FUN_140d6e580(actor);
            } else if (_stricmp(command, "stop") == 0) {
                FUN_140d6e610(actor);
            } else if (_stricmp(command, "resume") == 0) {
                FUN_140d6e6a0(actor);
            } else {
                DAT_1458e0ae0->FUN_141262e90("Valid UAS commands: %s <float> <int>, %s, %s, %s", "fade", "pause", "stop", "resume");
            }
        }
    }
    return true;
}
}   // namespace f4m_14052bde0
