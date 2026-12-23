// src/f4staging/f4blk_1404c0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <string.h>

// @f4 0x1404cb040
namespace f4m_1404cb040 {
// Condition function IsChild: the result is 1.0 when the subject is a child, 0.0 otherwise (also when there is no
// subject); prints the result to the console when condition logging is on for this thread.  src: string in the
// executable ("IsChild >> %0.2f")

extern __declspec(thread) bool DAT_146a8c830;

class TESObjectREFR
{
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
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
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
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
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
	virtual void Unk2A();
	virtual void Unk2B();
	virtual void Unk2C();
	virtual void Unk2D();
	virtual void Unk2E();
	virtual void Unk2F();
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
	virtual void Unk3A();
	virtual void Unk3B();
	virtual void Unk3C();
	virtual void Unk3D();
	virtual void Unk3E();
	virtual void Unk3F();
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
	virtual void Unk4A();
	virtual void Unk4B();
	virtual void Unk4C();
	virtual void Unk4D();
	virtual void Unk4E();
	virtual void Unk4F();
	virtual void Unk50();
	virtual void Unk51();
	virtual void Unk52();
	virtual void Unk53();
	virtual void Unk54();
	virtual void Unk55();
	virtual void Unk56();
	virtual void Unk57();
	virtual void Unk58();
	virtual void Unk59();
	virtual void Unk5A();
	virtual void Unk5B();
	virtual void Unk5C();
	virtual void Unk5D();
	virtual void Unk5E();
	virtual void Unk5F();
	virtual void Unk60();
	virtual void Unk61();
	virtual void Unk62();
	virtual void Unk63();
	virtual void Unk64();
	virtual void Unk65();
	virtual void Unk66();
	virtual void Unk67();
	virtual void Unk68();
	virtual void Unk69();
	virtual void Unk6A();
	virtual void Unk6B();
	virtual void Unk6C();
	virtual void Unk6D();
	virtual void Unk6E();
	virtual void Unk6F();
	virtual void Unk70();
	virtual void Unk71();
	virtual void Unk72();
	virtual void Unk73();
	virtual void Unk74();
	virtual void Unk75();
	virtual void Unk76();
	virtual void Unk77();
	virtual void Unk78();
	virtual void Unk79();
	virtual void Unk7A();
	virtual void Unk7B();
	virtual void Unk7C();
	virtual void Unk7D();
	virtual bool IsChild();  // 3F0
};

struct ConsoleLog
{
	void FUN_141262e90(const char* a_format, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

struct ConditionSubject
{
	TESObjectREFR* ref;  // 00
};

bool FUN_1404cb040(ConditionSubject* a_subject, void* a_param1, void* a_param2, float* a_result)
{
	*a_result = 0.0f;
	if (a_subject->ref && a_subject->ref->IsChild())
		*a_result = 1.0f;
	if (DAT_146a8c830)
		DAT_1458e0ae0->FUN_141262e90("IsChild >> %0.2f", *a_result);
	return true;
}
}   // namespace f4m_1404cb040

// @f4 0x1404cb0c0
namespace f4m_1404cb0c0 {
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
    virtual void vf160(); virtual void vf168(); virtual void vf170();
    virtual bool IsReference() const;
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1A0(); virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8();
    virtual void vf1C0(); virtual void vf1C8();
    virtual const char* GetFormEditorID() const;

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: BGSListForm
class BGSListForm : public TESForm {
public:
    int32_t FUN_1404b07c0(TESObjectREFR* ref);  // the index of the reference in the list, -1 if missing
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

// src: string in the executable (console command table: GetIsUsedItem, condition function)
bool Cmd_GetIsUsedItem_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    TESForm* item = (TESForm*)param1;
    result = 0;
    if (item) {
        if ((item->IsReference() && params.m_actionRef == (TESObjectREFR*)item)
                || (item->m_formType == 0x5e && ((BGSListForm*)item)->FUN_1404b07c0(params.m_actionRef) >= 0))
            result = 1.0f;
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetIsUsedItem '%s' >> %0.2f", item ? item->GetFormEditorID() : "UNKNOWN", result);
    return true;
}
}   // namespace f4m_1404cb0c0

// @f4 0x1404cb190
namespace f4m_1404cb190 {
struct Data {
    uint8_t pad0[0x1a];
    uint8_t type;
};

struct Ref {
    uint8_t pad0[0xe0];
    Data* data;
};

struct Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int GetType();
};

extern __declspec(thread) bool DAT_146a8c830;
extern void* DAT_1458e0ae0;

void FUN_141262e90(void* log, const char* format, ...);
Obj* FUN_140151b70(uint32_t type);

bool GetIsUsedItemType(Ref** apRefObject, uint64_t type, void* unused, float& afReturnValue)
{
    afReturnValue = 0.0f;
    if (*apRefObject) {
        Obj* o = FUN_140151b70((*apRefObject)->data->type);
        if (o) {
            if (o->GetType() == (int)type) {
                afReturnValue = 1.0f;
            }
        }
    }
    if (DAT_146a8c830) {
        FUN_141262e90(DAT_1458e0ae0, "GetIsUsedItemType >> %0.2f", (double)afReturnValue);
    }
    return true;
}
}   // namespace f4m_1404cb190

// @f4 0x1404cb230
namespace f4m_1404cb230 {
// Condition function: 1 when the subject is the reference given as the parameter. Logs with console output on.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; layouts after CommonLibF4 and the code.
// src: CommonLibF4 TESForms.h (ENUM_FORM_ID; only the values used here)
enum class ENUM_FORM_ID
{
    kREFR = 0x40,
    kACHR,
    kPMIS,
    kPARW,
    kPGRE,
    kPBEA,
    kPFLA,
    kPCON,
    kPBAR,
    kPHZD
};

class TESForm
{
public:
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(formType); }   // src: CommonLibF4 TESForms.h

    // True for the form types of placed references: REFR, ACHR, the projectiles and hazards.
    bool IsReferenceType() const
    {
        switch (GetFormType())
        {
        case ENUM_FORM_ID::kREFR:
        case ENUM_FORM_ID::kACHR:
        case ENUM_FORM_ID::kPMIS:
        case ENUM_FORM_ID::kPARW:
        case ENUM_FORM_ID::kPGRE:
        case ENUM_FORM_ID::kPBEA:
        case ENUM_FORM_ID::kPFLA:
        case ENUM_FORM_ID::kPCON:
        case ENUM_FORM_ID::kPBAR:
        case ENUM_FORM_ID::kPHZD:
            return true;
        default:
            return false;
        }
    }

    unsigned char unknown000[0x1A];
    uint8_t formType;                    // src: CommonLibF4 TESForms.h
};

class TESObjectREFR : public TESForm
{
};

// src: CommonLibF4 Script.h
struct ConditionCheckParams
{
    TESObjectREFR* actionRef;
    unsigned char unknown008[0x60];
};

class ConsoleLog;
extern ConsoleLog* DAT_1458e0ae0;                      // ConsoleLog::singleton (src: CommonLibF4 Console.h, id 689441)

class ConsoleLog
{
public:
    static ConsoleLog* GetSingleton() { return DAT_1458e0ae0; }   // src: CommonLibF4 Console.h
    void FUN_141262e90(const char* format, ...);
};

extern __declspec(thread) bool DAT_146a8c830;          // the thread's console output flag

bool FUN_1404cb230(ConditionCheckParams& data, TESForm* parameter, void* otherParameter, float& result)
{
    result = 0.0f;
    TESForm* reference = 0;
    if (parameter && parameter->IsReferenceType())
        reference = parameter;
    if (data.actionRef && reference && data.actionRef == reference)
        result = 1.0f;
    if (DAT_146a8c830)
        ConsoleLog::GetSingleton()->FUN_141262e90("GetIsRef >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404cb230

// @f4 0x1404cb2c0
namespace f4m_1404cb2c0 {
class TESFaction;

class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    int32_t FUN_140da3a30(TESFaction* faction, bool isPlayer);    // the actor's rank in a faction
};

// stand-in: PlayerCharacter
class PlayerCharacter : public Actor {};

extern PlayerCharacter* DAT_145aa4388;  // the player

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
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

// src: string in the executable (console command table: GetFactionRank, condition function)
bool Cmd_GetFactionRank_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = -1.0f;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            TESForm* faction = (TESForm*)param1;
            if (faction && faction->m_formType == 0xe)
                result = (float)actor->FUN_140da3a30((TESFaction*)faction, actor == DAT_145aa4388);
            if (DAT_146a8c830)
                DAT_1458e0ae0->FUN_141262e90("GetFactionRank >> %0.2f", result);
        }
    }
    return true;
}
}   // namespace f4m_1404cb2c0

// @f4 0x1404cb360
namespace f4m_1404cb360 {
// Condition function: the value of the global variable given as the parameter, or -1. Logs with console
// output on.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; layouts after CommonLibF4 and the code.
class TESObjectREFR;

class TESForm
{
public:
    unsigned char unknown000[0x1A];
    uint8_t formType;                    // src: CommonLibF4 TESForms.h
};

// src: RTTI (TESGlobal)
class TESGlobal : public TESForm
{
public:
    unsigned char unknown01B[0x15];
    float value;                         // src: CommonLibF4 TESForms.h
};

// src: CommonLibF4 Script.h
struct ConditionCheckParams
{
    TESObjectREFR* actionRef;
    unsigned char unknown008[0x60];
};

class ConsoleLog;
extern ConsoleLog* DAT_1458e0ae0;                      // ConsoleLog::singleton (src: CommonLibF4 Console.h, id 689441)

class ConsoleLog
{
public:
    static ConsoleLog* GetSingleton() { return DAT_1458e0ae0; }   // src: CommonLibF4 Console.h
    void FUN_141262e90(const char* format, ...);
};

extern __declspec(thread) bool DAT_146a8c830;          // the thread's console output flag

bool FUN_1404cb360(ConditionCheckParams& data, TESForm* parameter, void* otherParameter, float& result)
{
    result = -1.0f;
    if (parameter && parameter->formType == 0x0B)
        result = static_cast<TESGlobal*>(parameter)->value;
    if (DAT_146a8c830)
        ConsoleLog::GetSingleton()->FUN_141262e90("GetGlobalValue >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404cb360

// @f4 0x1404cb3d0
namespace f4m_1404cb3d0 {
// Condition function: a random whole number below 100. Logs with console output on.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; layouts after CommonLibF4 and the code.
class TESObjectREFR;

// src: CommonLibF4 Script.h
struct ConditionCheckParams
{
    TESObjectREFR* actionRef;
    unsigned char unknown008[0x60];
};

class ConsoleLog;
extern ConsoleLog* DAT_1458e0ae0;                      // ConsoleLog::singleton (src: CommonLibF4 Console.h, id 689441)

class ConsoleLog
{
public:
    static ConsoleLog* GetSingleton() { return DAT_1458e0ae0; }   // src: CommonLibF4 Console.h
    void FUN_141262e90(const char* format, ...);
};

extern __declspec(thread) bool DAT_146a8c830;          // the thread's console output flag
uint32_t FUN_141b12c80(uint32_t range);

bool FUN_1404cb3d0(ConditionCheckParams& data, void* parameter2, void* parameter1, float& result)
{
    result = static_cast<float>(FUN_141b12c80(100));
    if (DAT_146a8c830)
        ConsoleLog::GetSingleton()->FUN_141262e90("GetRandomPercent >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404cb3d0

// @f4 0x1404cb440
namespace f4m_1404cb440 {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    uint16_t FUN_14047f570(bool adjust);    // the level of a leveled reference

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint16_t FUN_140d79e90();           // the actor's level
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

// src: string in the executable (console command table: GetLevel, condition function)
bool Cmd_GetLevel_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        result = (float)(actor ? actor->FUN_140d79e90() : params.m_actionRef->FUN_14047f570(false));
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetLevel >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404cb440

// @f4 0x1404cb4d0
namespace f4m_1404cb4d0 {
// stand-in: TESNPC
class TESNPC;

// stand-in: ProcessLists (the lists of actors being processed)
class ProcessLists {
public:
    uint16_t FUN_1400f95e0(TESNPC* npc);    // how many of an actor base are dead
};

extern ProcessLists* DAT_145aa4288;     // the process lists singleton

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams;

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetDeadCount, condition function)
bool Cmd_GetDeadCount_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (param1) {
        result = (float)DAT_145aa4288->FUN_1400f95e0((TESNPC*)param1);
        if (DAT_146a8c830)
            DAT_1458e0ae0->FUN_141262e90("Dead Count: %0.2f", result);
    }
    return true;
}
}   // namespace f4m_1404cb4d0

// @f4 0x1404cb550
namespace f4m_1404cb550 {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool FUN_140d73e10();               // whether the actor is alerted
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

// src: string in the executable (console command table: GetIsAlerted, condition function)
bool Cmd_GetIsAlerted_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            result = (float)actor->FUN_140d73e10();
            if (DAT_146a8c830)
                DAT_1458e0ae0->FUN_141262e90("GetIsAlerted: %0.2f", result);
        }
    }
    return true;
}
}   // namespace f4m_1404cb550

// @f4 0x1404cb5d0
namespace f4m_1404cb5d0 {
struct BSFixedString {
    void *entry;
    void FUN_141b41ca0();
    const char *FUN_141b41fe0() const;
    void FUN_141b41e60();
};
struct ControlMap {
    bool FUN_141b20ce0(unsigned mask) const;
    bool FUN_141b20d70(unsigned mask) const;
};
struct ConsoleManager {
    void FUN_141262e90(const char *format, ...);
};
extern ControlMap *DAT_1458d0780;
extern ConsoleManager *DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;
void FUN_141b27770(unsigned mask, BSFixedString &name);

// src: STRING "GetPlayerControlsDisabled"
bool GetPlayerControlsDisabled(void *, unsigned mask, void *, float &result) {
    result = 0.0f;
    if (DAT_1458d0780->FUN_141b20ce0(mask))
        result = 1.0f;
    if (DAT_146a8c830) {
        const unsigned controlGroups[] = {1, 64, 32, 2, 128, 256, 4, 2048};
        DAT_1458e0ae0->FUN_141262e90("GetPlayerControlsDisabled: %0.2f", result);
        for (unsigned i = 0; i < 8; ++i) {
            const unsigned &group = controlGroups[i];
            BSFixedString name;
            name.FUN_141b41ca0();
            FUN_141b27770(group, name);
            ControlMap *controls = DAT_1458d0780;
            const char *label = name.FUN_141b41fe0();
            ConsoleManager *console = DAT_1458e0ae0;
            console->FUN_141262e90("     %s - %s", label,
                controls->FUN_141b20ce0(group) ? "Enabled" : "Disabled");
            name.FUN_141b41e60();
        }
        ConsoleManager *console = DAT_1458e0ae0;
        console->FUN_141262e90("     POV Change - %s",
            DAT_1458d0780->FUN_141b20d70(8) ? "true" : "false");
        console = DAT_1458e0ae0;
        console->FUN_141262e90("     Activation - %s",
            DAT_1458d0780->FUN_141b20d70(2) ? "true" : "false");
        console = DAT_1458e0ae0;
        console->FUN_141262e90("     Journal Tabs - %s",
            DAT_1458d0780->FUN_141b20d70(1) ? "true" : "false");
        console = DAT_1458e0ae0;
        console->FUN_141262e90("     VATS - %s",
            DAT_1458d0780->FUN_141b20d70(16) ? "true" : "false");
        console = DAT_1458e0ae0;
        console->FUN_141262e90("     Favorites - %s",
            DAT_1458d0780->FUN_141b20d70(32) ? "true" : "false");
        console = DAT_1458e0ae0;
        console->FUN_141262e90("     Pipboy Light - %s",
            DAT_1458d0780->FUN_141b20d70(64) ? "true" : "false");
        console = DAT_1458e0ae0;
        console->FUN_141262e90("     Z Key - %s",
            DAT_1458d0780->FUN_141b20d70(128) ? "true" : "false");
        console = DAT_1458e0ae0;
        console->FUN_141262e90("     Running - %s",
            DAT_1458d0780->FUN_141b20d70(256) ? "true" : "false");
        console = DAT_1458e0ae0;
        console->FUN_141262e90("     Cursor - %s",
            DAT_1458d0780->FUN_141b20d70(512) ? "true" : "false");
        console = DAT_1458e0ae0;
        console->FUN_141262e90("     Sprinting - %s",
            DAT_1458d0780->FUN_141b20d70(1024) ? "true" : "false");
    }
    return true;
}
}   // namespace f4m_1404cb5d0

// @f4 0x1404cba90
namespace f4m_1404cba90 {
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
    int32_t GetWeaponState() const { return (m_flags134 >> 1) & 7; }

    uint8_t pad20[0x134 - 0x20];
    uint32_t m_flags134;                // 134 (bits 1-3: weapon state)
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

// src: string in the executable (console command table: IsWeaponMagicOut, condition function)
bool Cmd_IsWeaponMagicOut_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            if (actor->GetWeaponState() >= 3 || actor->GetWeaponState() == 2)
                result = 1.0f;
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Is Weapon/Magic Out >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404cba90

// @f4 0x1404cbb20
namespace f4m_1404cbb20 {
// The debug-logging flag in the thread-local block.  src: reasoned name
extern "C" __declspec(thread) uint8_t DAT_146a8c830;

// The logger used by the debug print.  src: reasoned name
extern "C" void* DAT_1458e0ae0;

// The debug-print format string.  src: a string in the executable
extern "C" char DAT_142c943b8[];   // "IsWeaponInList >> %0.2f"

// Writes a formatted debug line.  src: traced callee
extern "C" void FUN_141262e90(void* logger, const char* format, ...);

// Runs the weapon-in-list query on the list owner.  src: traced callee
extern "C" void FUN_1404dc870(void* pOwner, void* pQuery);

// The form reached through the slot.  src: reasoned name
struct WeaponForm {
    uint8_t pad00[0x1a];
    uint8_t m_uc1a;          // +0x1a
    uint8_t pad1b[0x300 - 0x1b];
    void* m_pListOwner300;   // +0x300
};

// The query handed to the list owner.  src: reasoned name
struct ListQuery {
    float* m_pOut;   // +0x00
    void** m_pArg;   // +0x08
};

// Writes the fraction of the weapon list that matches the argument.
// src: reasoned name
bool FUN_1404cbb20(WeaponForm** self, void* pArg, void* unused, float* pOut)
{
    float zero = 0.0f;
    void* arg = pArg;
    *pOut = zero;

    if (*self != NULL) {
        WeaponForm* form = *self;
        WeaponForm* found = form->m_uc1a == 0x41 ? form : NULL;
        if (found != NULL && found->m_pListOwner300 != NULL && arg != NULL) {
            ListQuery query;
            query.m_pOut = pOut;
            query.m_pArg = &arg;
            FUN_1404dc870(found->m_pListOwner300, &query);
        }
    }

    if (DAT_146a8c830 != 0)
        FUN_141262e90(DAT_1458e0ae0, DAT_142c943b8, (double)*pOut);

    return true;
}
}   // namespace f4m_1404cbb20

// @f4 0x1404cbd20
namespace f4m_1404cbd20 {
// src: PC_PDB_2019 0x1404cbd20

struct BIPOBJECT {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* pObject;   // 0x30
};

class BipedAnim {
public:
    volatile long iRefCount;
    BIPOBJECT* GetShieldObject() throw();
    ~BipedAnim() throw();
    void IncRef() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRef() {
        if (_InterlockedDecrement((long*)&iRefCount) == 0) {
            this->~BipedAnim();
            MemoryManager::Instance().Deallocate(this, false);
        }
    }
};

class BipedPtr_cbd20 {
public:
    BipedAnim* pPtr;
    BipedPtr_cbd20(const BipedPtr_cbd20& rhs) : pPtr(rhs.pPtr) { if (rhs.pPtr) rhs.pPtr->IncRef(); }
    ~BipedPtr_cbd20() { if (pPtr) pPtr->DecRef(); }
    BipedAnim* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
};

class Actor_cbd20 {
public:
    virtual void v000(); virtual void v008(); virtual void v010(); virtual void v018(); virtual void v020(); virtual void v028(); virtual void v030(); virtual void v038(); virtual void v040(); virtual void v048();
    virtual void v050(); virtual void v058(); virtual void v060(); virtual void v068(); virtual void v070(); virtual void v078(); virtual void v080(); virtual void v088(); virtual void v090(); virtual void v098();
    virtual void v0a0(); virtual void v0a8(); virtual void v0b0(); virtual void v0b8(); virtual void v0c0(); virtual void v0c8(); virtual void v0d0(); virtual void v0d8(); virtual void v0e0(); virtual void v0e8();
    virtual void v0f0(); virtual void v0f8(); virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118(); virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
    virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158(); virtual void v160(); virtual void v168(); virtual void v170(); virtual void v178(); virtual void v180(); virtual void v188();
    virtual void v190(); virtual void v198(); virtual void v1a0(); virtual void v1a8(); virtual void v1b0(); virtual void v1b8(); virtual void v1c0(); virtual void v1c8(); virtual void v1d0(); virtual void v1d8();
    virtual void v1e0(); virtual void v1e8(); virtual void v1f0(); virtual void v1f8(); virtual void v200(); virtual void v208(); virtual void v210(); virtual void v218(); virtual void v220(); virtual void v228();
    virtual void v230(); virtual void v238(); virtual void v240(); virtual void v248(); virtual void v250(); virtual void v258(); virtual void v260(); virtual void v268(); virtual void v270(); virtual void v278();
    virtual void v280(); virtual void v288(); virtual void v290(); virtual void v298(); virtual void v2a0(); virtual void v2a8(); virtual void v2b0(); virtual void v2b8(); virtual void v2c0(); virtual void v2c8();
    virtual void v2d0(); virtual void v2d8(); virtual void v2e0(); virtual void v2e8(); virtual void v2f0(); virtual void v2f8(); virtual void v300(); virtual void v308(); virtual void v310(); virtual void v318();
    virtual void v320(); virtual void v328(); virtual void v330(); virtual void v338(); virtual void v340(); virtual void v348(); virtual void v350(); virtual void v358(); virtual void v360(); virtual void v368();
    virtual void v370(); virtual void v378(); virtual void v380(); virtual void v388(); virtual void v390(); virtual void v398(); virtual void v3a0(); virtual void v3a8(); virtual void v3b0(); virtual void v3b8();
    virtual void v3c0(); virtual void v3c8(); virtual void v3d0(); virtual void v3d8(); virtual void v3e0(); virtual void v3e8(); virtual void v3f0(); virtual void v3f8(); virtual void v400(); virtual void v408();
    virtual void v410(); virtual void v418(); virtual void v420(); virtual void v428(); virtual void v430(); virtual void v438(); virtual void v440(); virtual void v448(); virtual void v450(); virtual void v458();
    virtual void v460(); virtual void v468(); virtual void v470(); virtual void v478(); virtual void v480(); virtual void v488(); virtual void v490(); virtual void v498(); virtual void v4a0(); virtual void v4a8();
    virtual void v4b0(); virtual void v4b8(); virtual void v4c0(); virtual void v4c8(); virtual void v4d0(); virtual void v4d8(); virtual void v4e0(); virtual void v4e8(); virtual void v4f0(); virtual void v4f8();
    virtual void v500(); virtual void v508();
    virtual const BipedPtr_cbd20& GetBiped() const;
};

class TESObjectREFR_cbd20 {
public:
    void* vtbl;
    void* unk08;
    void* unk10;
    unsigned short unk18;
    unsigned char formType;   // 0x1a
    Actor_cbd20* AsActor() { return formType == 0x41 ? (Actor_cbd20*)this : 0; }
};

struct ConditionCheckParams {
    TESObjectREFR_cbd20* pActionRef;
};

class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};
extern ConsoleLog* DAT_1458e0ae0;   // the console log

extern __declspec(thread) bool DAT_146a8c830;

class Script {
public:
    static bool IsShieldOutConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

bool Script::IsShieldOutConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    Actor_cbd20* pActor = arData.pActionRef ? arData.pActionRef->AsActor() : 0;
    if (pActor) {
        BipedPtr_cbd20 spBiped(pActor->GetBiped());
        if (spBiped) {
            BIPOBJECT* pShield = spBiped->GetShieldObject();
            if (pShield && pShield->pObject)
                afReturnValue = 1.0f;
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->PrintLine("IsShieldOut >> %0.2f", afReturnValue);
    return true;
}
}   // namespace f4m_1404cbd20

// @f4 0x1404cbe10
namespace f4m_1404cbe10 {
class Actor;
class NiAVObject;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: the node of an actor's skeleton the test uses
class NiAVObject {
public:
    bool FUN_141d8f4a0(bool arg);       // whether the node points up
};

// stand-in: the fixed-string cache the node names come from
struct NodeNameCache {
    const BSFixedString* FUN_141b41fe0();  // the name of the node the test looks at
};

extern NodeNameCache DAT_1458d4e50;     // the node names

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    NiAVObject* FUN_140405e50();        // the root node of the actor
    NiAVObject* FUN_1403f6c70(NiAVObject* root, const BSFixedString* name);  // finds a node under the root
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

// src: string in the executable (console command table: IsFacingUp, condition function)
bool Cmd_IsFacingUp_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    if (actor) {
        NiAVObject* root = actor->FUN_140405e50();
        NiAVObject* node = actor->FUN_1403f6c70(root, DAT_1458d4e50.FUN_141b41fe0());
        if (!node || node->FUN_141d8f4a0(false))
            result = 1.0f;
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Is Facing Up >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404cbe10

// @f4 0x1404cbed0
namespace f4m_1404cbed0 {
struct Form
{
    const void* dispatch;
    uint64_t sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t registrationState;
    uint8_t formType;
};

struct ConditionSubject
{
    Form* form;
};

struct ObjectReference;
struct SceneObject;
struct FixedString;
struct ConditionLog;

extern FixedString DAT_1458d4e50;
extern __declspec(thread) bool DAT_146a8c830;
extern ConditionLog* DAT_1458e0ae0;

SceneObject* FUN_140405e50(const ObjectReference* reference);
const char* FUN_141b41fe0(const FixedString* name);
SceneObject* FUN_1403f6c70(ObjectReference* reference, SceneObject* root, const char* name);
bool FUN_141d8f480(const SceneObject* object, const void* context);
void FUN_141262e90(ConditionLog* log, const char* format, ...);

bool FUN_1404cbed0(const ConditionSubject* subject, const void* argument, const void* context, void* result)
{
    const float down = 0.0f;
    memcpy(result, &down, sizeof(down));
    ObjectReference* reference = 0;
    Form* form = subject->form;
    if (form)
        reference = form->formType == 0x41 ? reinterpret_cast<ObjectReference*>(form) : 0;
    if (reference)
    {
        SceneObject* root = FUN_140405e50(reference);
        const char* nodeName = FUN_141b41fe0(&DAT_1458d4e50);
        SceneObject* leftNode = FUN_1403f6c70(reference, root, nodeName);
        if (!leftNode || FUN_141d8f480(leftNode, 0))
        {
            const float up = 1.0f;
            memcpy(result, &up, sizeof(up));
        }
    }
    if (DAT_146a8c830)
    {
        const float value = *static_cast<const float*>(result);
        FUN_141262e90(DAT_1458e0ae0, "Is Left Up >> %0.2f", value);
    }
    return true;
}
}   // namespace f4m_1404cbed0

// @f4 0x1404cbf90
namespace f4m_1404cbf90 {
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
    int32_t GetKnockState() const { return (m_flags130 >> 21) & 0xf; }

    uint8_t pad20[0x130 - 0x20];
    uint32_t m_flags130;                // 130 (bits 21-24: knock state)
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

// src: string in the executable (console command table: GetKnockedState, condition function)
bool Cmd_GetKnockedState_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            switch (actor->GetKnockState()) {
            case 0:
            case 5:
            case 6:
                result = 0;
                break;
            case 3:
            case 4:
                result = 1.0f;
                break;
            }
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Get Knocked State >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404cbf90
