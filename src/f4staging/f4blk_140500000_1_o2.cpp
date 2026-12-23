// src/f4staging/f4blk_140500000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x140501010
namespace f4m_140501010 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: AIProcess
class AIProcess {
public:
    void FUN_140e46050(void* target);   // sets the process's combat target handler
    void FUN_140e3b410(float delay);    // schedules the process's next knockdown update
};

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast; virtuals up to 0x800)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void vf008(); virtual void vf010(); virtual void vf018(); virtual void vf020();
    virtual void vf028(); virtual void vf030(); virtual void vf038(); virtual void vf040();
    virtual void vf048(); virtual void vf050(); virtual void vf058(); virtual void vf060();
    virtual void vf068(); virtual void vf070(); virtual void vf078(); virtual void vf080();
    virtual void vf088(); virtual void vf090(); virtual void vf098(); virtual void vf0A0();
    virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8(); virtual void vf0C0();
    virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8(); virtual void vf0E0();
    virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8(); virtual void vf100();
    virtual void vf108(); virtual void vf110(); virtual void vf118(); virtual void vf120();
    virtual void vf128(); virtual void vf130(); virtual void vf138(); virtual void vf140();
    virtual void vf148(); virtual void vf150(); virtual void vf158(); virtual void vf160();
    virtual void vf168(); virtual void vf170(); virtual void vf178(); virtual void vf180();
    virtual void vf188(); virtual void vf190(); virtual void vf198(); virtual void vf1A0();
    virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8(); virtual void vf1C0();
    virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8(); virtual void vf1E0();
    virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8(); virtual void vf200();
    virtual void vf208(); virtual void vf210(); virtual void vf218(); virtual void vf220();
    virtual void vf228(); virtual void vf230(); virtual void vf238(); virtual void vf240();
    virtual void vf248(); virtual void vf250(); virtual void vf258(); virtual void vf260();
    virtual void vf268(); virtual void vf270(); virtual void vf278(); virtual void vf280();
    virtual void vf288(); virtual void vf290(); virtual void vf298(); virtual void vf2A0();
    virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8(); virtual void vf2C0();
    virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8(); virtual void vf2E0();
    virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8(); virtual void vf300();
    virtual void vf308(); virtual void vf310(); virtual void vf318(); virtual void vf320();
    virtual void vf328(); virtual void vf330(); virtual void vf338(); virtual void vf340();
    virtual void vf348(); virtual void vf350(); virtual void vf358(); virtual void vf360();
    virtual void vf368(); virtual void vf370(); virtual void vf378(); virtual void vf380();
    virtual void vf388(); virtual void vf390(); virtual void vf398(); virtual void vf3A0();
    virtual void vf3A8(); virtual void vf3B0(); virtual void vf3B8(); virtual void vf3C0();
    virtual void vf3C8(); virtual void vf3D0(); virtual void vf3D8(); virtual void vf3E0();
    virtual void vf3E8(); virtual void vf3F0(); virtual void vf3F8(); virtual void vf400();
    virtual void vf408(); virtual void vf410(); virtual void vf418(); virtual void vf420();
    virtual void vf428(); virtual void vf430(); virtual void vf438(); virtual void vf440();
    virtual void vf448(); virtual void vf450(); virtual void vf458(); virtual void vf460();
    virtual void vf468(); virtual void vf470(); virtual void vf478(); virtual void vf480();
    virtual void vf488(); virtual void vf490(); virtual void vf498(); virtual void vf4A0();
    virtual void vf4A8(); virtual void vf4B0(); virtual void vf4B8(); virtual void vf4C0();
    virtual void vf4C8(); virtual void vf4D0(); virtual void vf4D8(); virtual void vf4E0();
    virtual void vf4E8(); virtual void vf4F0(); virtual void vf4F8(); virtual void vf500();
    virtual void vf508(); virtual void vf510(); virtual void vf518(); virtual void vf520();
    virtual void vf528(); virtual void vf530(); virtual void vf538(); virtual void vf540();
    virtual void vf548(); virtual void vf550(); virtual void vf558(); virtual void vf560();
    virtual void vf568(); virtual void vf570(); virtual void vf578(); virtual void vf580();
    virtual void vf588(); virtual void vf590(); virtual void vf598(); virtual void vf5A0();
    virtual void vf5A8(); virtual void vf5B0(); virtual void vf5B8(); virtual void vf5C0();
    virtual void vf5C8(); virtual void vf5D0(); virtual void vf5D8(); virtual void vf5E0();
    virtual void vf5E8(); virtual void vf5F0(); virtual void vf5F8(); virtual void vf600();
    virtual void vf608(); virtual void vf610(); virtual void vf618(); virtual void vf620();
    virtual void vf628(); virtual void vf630(); virtual void vf638(); virtual void vf640();
    virtual void vf648(); virtual void vf650(); virtual void vf658(); virtual void vf660();
    virtual void vf668(); virtual void vf670(); virtual void vf678(); virtual void vf680();
    virtual void vf688(); virtual void vf690(); virtual void vf698(); virtual void vf6A0();
    virtual void vf6A8(); virtual void vf6B0(); virtual void vf6B8(); virtual void vf6C0();
    virtual void vf6C8(); virtual void vf6D0(); virtual void vf6D8(); virtual void vf6E0();
    virtual void vf6E8(); virtual void vf6F0(); virtual void vf6F8(); virtual void vf700();
    virtual void vf708(); virtual void vf710(); virtual void vf718(); virtual void vf720();
    virtual void vf728(); virtual void vf730(); virtual void vf738(); virtual void vf740();
    virtual void vf748(); virtual void vf750(); virtual void vf758(); virtual void vf760();
    virtual void vf768(); virtual void vf770(); virtual void vf778(); virtual void vf780();
    virtual void vf788(); virtual void vf790(); virtual void vf798(); virtual void vf7A0();
    virtual void vf7A8(); virtual void vf7B0(); virtual void vf7B8(); virtual void vf7C0();
    virtual void vf7C8(); virtual void vf7D0(); virtual void vf7D8(); virtual void vf7E0();
    virtual void vf7E8(); virtual void vf7F0(); virtual void vf7F8();
    virtual void StopCombatAlarm();     // 800
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint32_t GetLifeState() const { return (m_boolBits >> 17) & 0xf; }

    void FUN_140d89f50(bool unconscious);   // sets whether the actor is unconscious
    void FUN_140daeec0();                   // stops the actor's current actions

    uint8_t pad08[0x130 - 0x08];
    uint32_t m_boolBits;                // 130 (bits 17-20: life state)
    uint8_t pad134[0x300 - 0x134];
    AIProcess* m_currentProcess;        // 300
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetUnconscious)
bool Cmd_SetUnconscious_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    uint32_t unconscious = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &unconscious))
        return false;
    if (thisObj) {
        Actor* actor = dynamic_cast<Actor*>(thisObj);
        if (actor) {
            if (unconscious) {
                actor->StopCombatAlarm();
                if (actor->GetLifeState() != 3 && actor->m_currentProcess)
                    actor->m_currentProcess->FUN_140e46050(0);
                actor->FUN_140d89f50(true);
                actor->FUN_140daeec0();
                if (actor->m_currentProcess)
                    actor->m_currentProcess->FUN_140e3b410(-1.0f);
            } else {
                if (actor->GetLifeState() == 3 && actor->m_currentProcess)
                    actor->m_currentProcess->FUN_140e46050(0);
                actor->FUN_140d89f50(false);
            }
        }
    }
    return true;
}
}   // namespace f4m_140501010

// @f4 0x140501150
namespace f4m_140501150 {
struct CallFrame140501150 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140501150* control, const void* input);
uintptr_t FUN_1404ce4e0(CallFrame140501150* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140501150(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140501150 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404ce4e0(&control, 0, 0, extra);
}
}   // namespace f4m_140501150

// @f4 0x140501190
namespace f4m_140501190 {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESFaction;

class Actor : public TESObjectREFR {
public:
    void FUN_140d7eda0(TESFaction* faction);         // sets the actor's crime faction
    void FUN_140d8a3b0(bool commandable, bool unk);  // sets whether the actor accepts commands
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

void FUN_140d8a0d0(Actor* actor, bool restrained);  // sets whether the actor is restrained
void FUN_140daeec0(Actor* actor);                   // refreshes the actor after being restrained

// src: STRING "SetRestrained" (help "A value of 1 will be restrained."), opcode 0x10f3; this is the command's execute
// function, named the way the modding community names command handlers (Cmd_<command>_Execute).
// Restrains (nonzero) or frees (zero) the calling actor.
bool Cmd_SetRestrained_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t restrained = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &restrained)) {
        return false;
    }
    if (refObject) {
        Actor* actor = dynamic_cast<Actor*>(refObject);
        if (actor) {
            if (restrained) {
                FUN_140d8a0d0(actor, true);
                FUN_140daeec0(actor);
            } else {
                FUN_140d8a0d0(actor, false);
            }
        }
    }
    return true;
}
}   // namespace f4m_140501190

// @f4 0x140501250
namespace f4m_140501250 {
struct CallFrame140501250 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140501250* control, const void* input);
uintptr_t FUN_1404ce590(CallFrame140501250* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140501250(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140501250 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404ce590(&control, 0, 0, extra);
}
}   // namespace f4m_140501250

// @f4 0x140501290
namespace f4m_140501290 {
// Reference: saved confirmed F03 script command FUN_0052a970; target has pointer arguments and an Actor operation with target-specific defaults.
class TESObjectREFR {public:
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void slot11();
virtual void slot12();
virtual void slot13();
virtual void slot14();
virtual void slot15();
virtual void slot16();
virtual void slot17();
virtual void slot18();
virtual void slot19();
virtual void slot20();
virtual void slot21();
virtual void slot22();
virtual void slot23();
virtual void slot24();
virtual void slot25();
virtual void slot26();
virtual void slot27();
virtual void slot28();
virtual void slot29();
virtual void slot30();
virtual void slot31();
virtual void slot32();
virtual void slot33();
virtual void slot34();
virtual void slot35();
virtual void slot36();
virtual void slot37();
virtual void slot38();
virtual void slot39();
virtual void slot40();
virtual void slot41();
virtual void slot42();
virtual void slot43();
virtual void slot44();
virtual void slot45();
virtual void slot46();
virtual void slot47();
virtual void slot48();
virtual void slot49();
virtual void slot50();
virtual void slot51();
virtual void slot52();
virtual void slot53();
virtual void slot54();
virtual void slot55();
virtual void slot56();
virtual void slot57();
virtual void slot58();
virtual void slot59();
virtual void slot60();
virtual void slot61();
virtual void slot62();
virtual void slot63();
virtual void slot64();
virtual void slot65();
virtual void slot66();
virtual void slot67();
virtual void slot68();
virtual void slot69();
virtual void slot70();
virtual void slot71();
virtual void slot72();
virtual void slot73();
virtual void slot74();
virtual void slot75();
virtual void slot76();
virtual void slot77();
virtual void slot78();
virtual void slot79();
virtual void slot80();
virtual void slot81();
virtual void slot82();
virtual void slot83();
virtual void slot84();
virtual void slot85();
virtual void slot86();
virtual void slot87();
virtual void slot88();
virtual void slot89();
virtual void slot90();
virtual void slot91();
virtual void slot92();
virtual void slot93();
virtual void slot94();
virtual void slot95();
virtual void slot96();
virtual void slot97();
virtual void slot98();
virtual void slot99();
virtual void slot100();
virtual void slot101();
virtual void slot102();
virtual void slot103();
virtual void slot104();
virtual void slot105();
virtual void slot106();
virtual void slot107();
virtual void slot108();
virtual void slot109();
virtual void slot110();
virtual void slot111();
virtual void slot112();
virtual void slot113();
virtual void slot114();
virtual void slot115();
virtual void slot116();
virtual void slot117();
virtual void slot118();
virtual void slot119();
virtual void slot120();
virtual void slot121();
virtual void slot122();
virtual void slot123();
virtual void slot124();
virtual void slot125();
virtual void slot126();
virtual void slot127();
virtual void slot128();
virtual void slot129();
virtual void slot130();
virtual void slot131();
virtual void slot132();
virtual void slot133();
virtual void slot134();
virtual void slot135();
virtual void slot136();
virtual void slot137();
virtual void slot138();
virtual void slot139();
virtual void slot140();
virtual void slot141();
virtual void slot142();
virtual void slot143();
virtual void slot144();
virtual void slot145();
virtual void slot146();
virtual void slot147();
virtual void slot148();
virtual void slot149();
virtual void slot150();
virtual void slot151();
virtual void slot152();
virtual void slot153();
virtual void slot154();
virtual void slot155();
virtual void slot156();
virtual void slot157();
virtual void slot158();
virtual void slot159();
virtual void slot160();
virtual void slot161();
virtual void slot162();
virtual void slot163();
virtual void slot164();
virtual void slot165();
virtual void slot166();
virtual void slot167();
virtual void slot168();
virtual void slot169();
virtual void slot170();
virtual void slot171();
virtual void slot172();
virtual void slot173();
virtual void slot174();
virtual void slot175();
virtual void slot176();
virtual void slot177();
virtual void slot178();
virtual void slot179();
virtual void slot180();
virtual void slot181();
virtual void slot182();
virtual void slot183();
virtual void slot184();
virtual void slot185();
virtual void slot186();
virtual void slot187();
virtual void slot188();
virtual void slot189();
virtual void slot190();
virtual void slot191();
virtual void slot192();
virtual void slot193();
virtual void slot194();
virtual void slot195();
virtual void slot196();
virtual void slot197();
virtual void slot198();
virtual void slot199();
virtual void slot200();
virtual void slot201();
virtual void slot202();
virtual void slot203();
virtual void slot204();
virtual void slot205();
virtual void slot206();
virtual void slot207();
virtual void slot208();
virtual void slot209();
virtual void slot210();
virtual void slot211();
virtual void slot212();
virtual void slot213();
virtual void slot214();
virtual void slot215();
virtual void slot216();
virtual void slot217();
virtual void slot218();
virtual void slot219();
virtual void slot220();
virtual void slot221();
virtual void slot222();
virtual void slot223();
virtual void slot224();
virtual void slot225();
virtual void slot226();
virtual void slot227();
virtual void slot228();
virtual void slot229();
virtual void slot230();
virtual void slot231();
virtual void slot232();
virtual void slot233();
virtual void slot234();
virtual void slot235();
virtual void slot236();
virtual void slot237();
virtual void slot238();
virtual void slot239();
virtual void slot240();
virtual void slot241();
virtual void slot242();
virtual void slot243();
virtual void slot244();
virtual void slot245();
virtual void slot246();
virtual void slot247();
virtual void Operation(unsigned,unsigned,unsigned,bool,void*,void*,float,float);
virtual void slot249();
virtual void slot250();
virtual void slot251();
virtual void slot252();
virtual void slot253();
virtual bool Blocked();
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
void* field100;
void* field108;
void* field110;
void* field118;
void* field120;
void* field128;
void* field130;
void* field138;
void* field140;
void* field148;
void* field150;
void* field158;
void* field160;
void* field168;
void* field170;
void* field178;
void* field180;
void* field188;
void* field190;
void* field198;
void* field1a0;
void* field1a8;
void* field1b0;
void* field1b8;
void* field1c0;
void* field1c8;
void* field1d0;
void* field1d8;
void* field1e0;
void* field1e8;
void* field1f0;
void* field1f8;
void* field200;
void* field208;
void* field210;
void* field218;
void* field220;
void* field228;
void* field230;
void* field238;
void* field240;
void* field248;
void* field250;
void* field258;
void* field260;
void* field268;
void* field270;
void* field278;
void* field280;
void* field288;
void* field290;
void* field298;
void* field2a0;
void* field2a8;
void* field2b0;
void* field2b8;
void* field2c0;
void* field2c8;
void* field2d0;
void* field2d8;
void* field2e0;
void* field2e8;
void* field2f0;
void* field2f8;
};
class Actor:public TESObjectREFR {public:void* process;};extern TESObjectREFR* DAT_145aa4388;extern const float DAT_142c4b1f0;
extern bool FUN_1404e37d0(void*,void*,unsigned*,TESObjectREFR*,void*,void*,void*,...);
bool FUN_140501290(void* paramInfo,void* scriptData,TESObjectREFR* object,void* containing,void* script,void* events,double* result,unsigned* offset){void* second=0;void* first=0;if(!FUN_1404e37d0(paramInfo,scriptData,offset,object,containing,script,events,&first,&second))return false;if(object!=DAT_145aa4388 && object){Actor* actor=dynamic_cast<Actor*>(object);if(actor && actor->process && !actor->Blocked())actor->Operation(0,0,0,true,first,second,DAT_142c4b1f0,DAT_142c4b1f0);}return true;}
}   // namespace f4m_140501290

// @f4 0x1405013a0
namespace f4m_1405013a0 {
struct CallFrame1405013a0 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame1405013a0* control, const void* input);
uintptr_t FUN_1404ce640(CallFrame1405013a0* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_1405013a0(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame1405013a0 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404ce640(&control, 0, 0, extra);
}
}   // namespace f4m_1405013a0

// @f4 0x1405013e0
namespace f4m_1405013e0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESWeather;

// The object 0x140128cb0 returns; it applies a weather to the world.
class WeatherHost {
public:
    void FUN_140651a60(TESWeather* weather, bool forceOverride, bool quiet);  // switches the active weather
};

WeatherHost* FUN_140128cb0();  // the weather host

extern __declspec(thread) bool DAT_146a8c830;  // whether this thread echoes command results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetWeather" (short name "sw", help "Sets the active weather to the specified type"), opcode 0x1104; this
// is the command's execute function, named the way the modding community names command handlers
// (Cmd_<command>_Execute).
// Switches to the given weather; the optional integer makes it an override, and console echo decides the verbosity.
bool Cmd_SetWeather_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                            TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                            uint32_t& offset)
{
    TESWeather* weather = NULL;
    int32_t forceOverride = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &weather, &forceOverride)) {
        return false;
    }
    bool quiet = !DAT_146a8c830;
    bool overrideWeather = forceOverride != 0;
    FUN_140128cb0()->FUN_140651a60(weather, overrideWeather, quiet);
    return true;
}
}   // namespace f4m_1405013e0

// @f4 0x1405014a0
namespace f4m_1405014a0 {
void* FUN_140128cb0();
void FUN_140651c80(void*);

bool FUN_1405014a0()
{
    FUN_140651c80(FUN_140128cb0());
    return true;
}
}   // namespace f4m_1405014a0

// @f4 0x1405014c0
namespace f4m_1405014c0 {
struct CallFrame1405014c0 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame1405014c0* control, const void* input);
uintptr_t FUN_1404ce6f0(CallFrame1405014c0* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_1405014c0(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame1405014c0 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404ce6f0(&control, 0, 0, extra);
}
}   // namespace f4m_1405014c0

// @f4 0x140501500
namespace f4m_140501500 {
// Always true (a trivial override).
bool FUN_140501500()
{
    return true;
}
}   // namespace f4m_140501500

// @f4 0x140501510
namespace f4m_140501510 {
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

// What a trap hit passes to the reference it hits (only the members set here; the rest stay unset).
struct TrapHitData {
    uint32_t sourceHandle;   // 00  handle of the trap reference
    float value04;           // 04
    float value08;           // 08
    float value0C;           // 0C
    float value10;           // 10
    float value14;           // 14
    float value18;           // 18
    bool flag1C;             // 1C
    uint8_t pad1D[0x23];     // 1D
    uint32_t unk40;          // 40
};

// The reference class's virtual functions up to slot 112 (vtable offset 0x380); the earlier slots are not used here.
class TESObjectREFRVirtuals112 {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void TakeTrapHit(TrapHitData* hit);  // 112
};

extern uint32_t DAT_1438cce04;  // the invalid handle

uint32_t* FUN_14000a8a0(uint32_t* handle, TESObjectREFR* ref);  // makes a handle for a reference

// src: STRING "DoTrap" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Hits the calling reference with a trap: the trap reference and seven parsed values go into the hit data.
bool Cmd_DoTrap_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                        TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                        ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (refObject) {
        TESObjectREFR* trap = NULL;
        float value1 = 0;
        float value2 = 0;
        float value4 = 0;
        float value5 = 0;
        float value3 = 0;
        float value6 = 0;
        int32_t flag = 0;
        if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &trap,
                          &value1, &value2, &value4, &value5, &value3, &flag, &value6)) {
            uint32_t handle;
            if (trap && (*reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(trap) + 0x28) & 0x3FF) == 0) {
                handle = DAT_1438cce04;
            } else {
                uint32_t made;
                FUN_14000a8a0(&made, trap);
                handle = made;
            }
            TrapHitData hit;
            hit.sourceHandle = handle;
            hit.value04 = value1;
            hit.value08 = value2;
            hit.value0C = value3;
            hit.value10 = value4;
            hit.value14 = value5;
            hit.value18 = value6;
            hit.flag1C = flag != 0;
            hit.unk40 = 0;
            reinterpret_cast<TESObjectREFRVirtuals112*>(refObject)->TakeTrapHit(&hit);
        }
    }
    return true;
}
}   // namespace f4m_140501510

// @f4 0x140501680
namespace f4m_140501680 {
// The target of the follow-up call (virtual 0x840).
class FUN_140501680_Manager
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07A();
    virtual void Unk07B();
    virtual void Unk07C();
    virtual void Unk07D();
    virtual void Unk07E();
    virtual void Unk07F();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08A();
    virtual void Unk08B();
    virtual void Unk08C();
    virtual void Unk08D();
    virtual void Unk08E();
    virtual void Unk08F();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk09A();
    virtual void Unk09B();
    virtual void Unk09C();
    virtual void Unk09D();
    virtual void Unk09E();
    virtual void Unk09F();
    virtual void Unk0A0();
    virtual void Unk0A1();
    virtual void Unk0A2();
    virtual void Unk0A3();
    virtual void Unk0A4();
    virtual void Unk0A5();
    virtual void Unk0A6();
    virtual void Unk0A7();
    virtual void Unk0A8();
    virtual void Unk0A9();
    virtual void Unk0AA();
    virtual void Unk0AB();
    virtual void Unk0AC();
    virtual void Unk0AD();
    virtual void Unk0AE();
    virtual void Unk0AF();
    virtual void Unk0B0();
    virtual void Unk0B1();
    virtual void Unk0B2();
    virtual void Unk0B3();
    virtual void Unk0B4();
    virtual void Unk0B5();
    virtual void Unk0B6();
    virtual void Unk0B7();
    virtual void Unk0B8();
    virtual void Unk0B9();
    virtual void Unk0BA();
    virtual void Unk0BB();
    virtual void Unk0BC();
    virtual void Unk0BD();
    virtual void Unk0BE();
    virtual void Unk0BF();
    virtual void Unk0C0();
    virtual void Unk0C1();
    virtual void Unk0C2();
    virtual void Unk0C3();
    virtual void Unk0C4();
    virtual void Unk0C5();
    virtual void Unk0C6();
    virtual void Unk0C7();
    virtual void Unk0C8();
    virtual void Unk0C9();
    virtual void Unk0CA();
    virtual void Unk0CB();
    virtual void Unk0CC();
    virtual void Unk0CD();
    virtual void Unk0CE();
    virtual void Unk0CF();
    virtual void Unk0D0();
    virtual void Unk0D1();
    virtual void Unk0D2();
    virtual void Unk0D3();
    virtual void Unk0D4();
    virtual void Unk0D5();
    virtual void Unk0D6();
    virtual void Unk0D7();
    virtual void Unk0D8();
    virtual void Unk0D9();
    virtual void Unk0DA();
    virtual void Unk0DB();
    virtual void Unk0DC();
    virtual void Unk0DD();
    virtual void Unk0DE();
    virtual void Unk0DF();
    virtual void Unk0E0();
    virtual void Unk0E1();
    virtual void Unk0E2();
    virtual void Unk0E3();
    virtual void Unk0E4();
    virtual void Unk0E5();
    virtual void Unk0E6();
    virtual void Unk0E7();
    virtual void Unk0E8();
    virtual void Unk0E9();
    virtual void Unk0EA();
    virtual void Unk0EB();
    virtual void Unk0EC();
    virtual void Unk0ED();
    virtual void Unk0EE();
    virtual void Unk0EF();
    virtual void Unk0F0();
    virtual void Unk0F1();
    virtual void Unk0F2();
    virtual void Unk0F3();
    virtual void Unk0F4();
    virtual void Unk0F5();
    virtual void Unk0F6();
    virtual void Unk0F7();
    virtual void Unk0F8();
    virtual void Unk0F9();
    virtual void Unk0FA();
    virtual void Unk0FB();
    virtual void Unk0FC();
    virtual void Unk0FD();
    virtual void Unk0FE();
    virtual void Unk0FF();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Apply(void* object, float amount, void* extra); // 0x840
};

extern FUN_140501680_Manager* DAT_145aa4388;

bool FUN_1404e37d0(void* a, void* b, void* h, void* c, void* d, void* e, void* f, void** object, float* amount);

// Reasoned: runs the check; when it reports an object and a positive amount, applies it.
bool FUN_140501680(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h)
{
    void* object = NULL;
    float amount = 0.0f;
    if (!FUN_1404e37d0(a, b, h, c, d, e, f, &object, &amount))
        return false;
    if (object && amount > 0.0f)
        DAT_145aa4388->Apply(object, amount, NULL);
    return true;
}
}   // namespace f4m_140501680

// @f4 0x140501730
namespace f4m_140501730 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class ActorValueInfo;
class BGSNote;

class PlayerCharacter {
public:
    void FUN_140ea18a0(ActorValueInfo* skill, int32_t points);  // raises one of the player's skills
    void FUN_140eb3920(BGSNote* note);                          // adds a note (holotape) to the player
};

extern PlayerCharacter* DAT_145aa4388;  // the player


// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "IncrementPCSkill" (short name "IncPCS", help "Increase the player's skill by one point. [IncrementSkill onehanded]"), opcode 0x110f; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Raises the given player skill by one point.
bool Cmd_IncrementPCSkill_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ActorValueInfo* skill = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &skill)) {
        return false;
    }
    DAT_145aa4388->FUN_140ea18a0(skill, 1);
    return true;
}
}   // namespace f4m_140501730

// @f4 0x1405017b0
namespace f4m_1405017b0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: PlayerCharacter
class PlayerCharacter {
public:
    uint16_t FUN_140d79e90();           // the player's level
    void FUN_140ea1ca0();               // advances the player's level for the experience gained
};

extern PlayerCharacter* DAT_145aa4388;  // the player

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: UpdateLevel)
bool Cmd_UpdateLevel_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    const uint16_t oldLevel = DAT_145aa4388->FUN_140d79e90();
    DAT_145aa4388->FUN_140ea1ca0();
    const uint16_t newLevel = DAT_145aa4388->FUN_140d79e90();
    if (newLevel > oldLevel && DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Player Level advanced from %u to %u", oldLevel, newLevel);
    return true;
}
}   // namespace f4m_1405017b0

// @f4 0x140501830
namespace f4m_140501830 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// One layer of input enabling; its first field is the layer's id.
struct BSInputEnableLayer {
    uint32_t layerID;  // 00
};

// src: public modding-community class name. Grants and blocks groups of user input per layer.
class BSInputEnableManager {
public:
    void FUN_141b20a70(BSInputEnableLayer** layer, const char* debugName);                    // allocates a layer
    void FUN_141b21fc0(uint32_t layerID, uint32_t flags, bool enable, uint32_t priority);  // sets flags on a layer
};

extern BSInputEnableManager* DAT_1458d0780;  // the input-enable manager
extern BSInputEnableLayer* DAT_1459da0d8;     // the layer the console and old scripts use

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "EnableFastTravel" (short name "EnableFast"), opcode 0x1111; this is the command's execute function,
// named the way the modding community names command handlers (Cmd_<command>_Execute).
// Allows (nonzero) or blocks (zero) fast travel through the console's input-enable layer, creating the layer first.
bool Cmd_EnableFastTravel_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t enable = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &enable)) {
        return false;
    }
    if (!DAT_1459da0d8) {
        DAT_1458d0780->FUN_141b20a70(&DAT_1459da0d8, "Console/old script system");
        if (!DAT_1459da0d8) {
            return true;
        }
    }
    DAT_1458d0780->FUN_141b21fc0(DAT_1459da0d8->layerID, 4, enable != 0, 3);
    return true;
}
}   // namespace f4m_140501830

// @f4 0x1405018f0
namespace f4m_1405018f0 {
class TESForm;
class TESObjectREFR;

// The global holder of the default target form at +0xE0.
struct DefaultTargetHolder {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    TESForm* defaultTarget;
};

// Evaluation context built on the stack from the calling reference.
struct CommandContext {
    TESObjectREFR* subject;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;
};

extern DefaultTargetHolder* DAT_145aa4388;

bool FUN_1404e37d0(void* paramInfo, void* scriptData, uint32_t* opcodeOffsetPtr, TESObjectREFR* thisObj, void* containingObj, void* script, void* locals, ...);
CommandContext* FUN_14072a7d0(CommandContext* context, TESObjectREFR* subject);
void FUN_1404ce760(CommandContext* context, TESForm* target, uint32_t flags, float* result);

// Script command: reads an optional form argument (default target when absent) and evaluates it for the calling reference.
bool FUN_1405018f0(void* paramInfo, void* scriptData, TESObjectREFR* thisObj, void* containingObj, void* script, void* locals, float& result, uint32_t* opcodeOffsetPtr)
{
    result = 0.0f;
    TESForm* form = NULL;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, script, locals, &form)) {
        return false;
    }
    if (!form) {
        form = DAT_145aa4388->defaultTarget;
    }
    CommandContext context;
    FUN_14072a7d0(&context, thisObj);
    FUN_1404ce760(&context, form, 0, &result);
    return true;
}
}   // namespace f4m_1405018f0

// @f4 0x1405019c0
namespace f4m_1405019c0 {
extern "C" {
extern void* DAT_145aa4388;

bool FUN_1404e37d0(void* a1, void* a2, void* a3, void* a4,
                   void* a5, void* a6, void* a7, void** a8);
void FUN_140086740(void* a1, void* a2, void* a3);
}

struct GlobalDefaults {
    char pad[0xe0];
    void* fallback;
};

struct TargetObject {
    void** vtable;
    char pad[0xf8];
    void* field100;
};

extern "C" bool FUN_1405019c0(void* a1, void* a2, TargetObject* a3, void* a4,
                              void* a5, void* a6, void* a7, void* a8)
{
    void* result = nullptr;

    if (!FUN_1404e37d0(a1, a2, a8, a3, a4, a5, a6, &result))
        return false;

    if (!result)
        result = ((GlobalDefaults*)DAT_145aa4388)->fallback;

    if (a3) {
        FUN_140086740(a3->field100, result, nullptr);
        void (__fastcall* fn)(TargetObject*, uint32_t) =
            (void (__fastcall*)(TargetObject*, uint32_t))a3->vtable[13];
        fn(a3, 0x40);
    }
    return true;
}
}   // namespace f4m_1405019c0

// @f4 0x140501a70
namespace f4m_140501a70 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: TESForm (only the name getters and the form ID are used here)
class TESForm {
public:
    virtual void vf000();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030();
    virtual void vf038();
    virtual void vf040();
    virtual void vf048();
    virtual void vf050();
    virtual void vf058();
    virtual void vf060();
    virtual void vf068();
    virtual void vf070();
    virtual void vf078();
    virtual void vf080();
    virtual void vf088();
    virtual void vf090();
    virtual void vf098();
    virtual void vf0a0();
    virtual void vf0a8();
    virtual void vf0b0();
    virtual void vf0b8();
    virtual void vf0c0();
    virtual void vf0c8();
    virtual void vf0d0();
    virtual void vf0d8();
    virtual void vf0e0();
    virtual void vf0e8();
    virtual void vf0f0();
    virtual void vf0f8();
    virtual void vf100();
    virtual void vf108();
    virtual void vf110();
    virtual void vf118();
    virtual void vf120();
    virtual void vf128();
    virtual void vf130();
    virtual void vf138();
    virtual void vf140();
    virtual void vf148();
    virtual void vf150();
    virtual void vf158();
    virtual void vf160();
    virtual void vf168();
    virtual void vf170();
    virtual void vf178();
    virtual void vf180();
    virtual void vf188();
    virtual void vf190();
    virtual void vf198();
    virtual void vf1a0();
    virtual void vf1a8();
    virtual void vf1b0();
    virtual void vf1b8();
    virtual void vf1c0();
    virtual int32_t vf1c8();            // 1c8 whether the form has a full name to show
    virtual const char* vf1d0();        // 1d0 the full name

    const char* FUN_14040bc60();        // the editor name

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;                  // 14
};

// stand-in: ExtraDataList (the extra data of a reference)
class ExtraDataList {
public:
    TESForm* FUN_14008b090();           // the owner of the reference
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    uint8_t pad00[0x100];
    ExtraDataList* m_extraList;         // 100
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton

// src: string in the executable (console command table: IsActorRefOwner)
bool Cmd_IsActorRefOwner_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    TESForm* owner = thisObj->m_extraList->FUN_14008b090();
    if (owner) {
        result = 1.0f;
        const char* name = owner->vf1c8() ? owner->vf1d0() : owner->FUN_14040bc60();
        DAT_1458e0ae0->FUN_141262e90("%s (%08x) is the owner.", name, owner->m_formID);
    } else {
        DAT_1458e0ae0->FUN_141262e90("Not owned by a ref.");
    }
    return true;
}
}   // namespace f4m_140501a70

// @f4 0x140501b10
namespace f4m_140501b10 {
// The context object that receives the result; slot 13 of its vtable takes a state flag.
class ResultContext
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void SetStateFlag(uint32_t flag);
};

bool FUN_1404e37d0(void* first, void* second, void* source, ResultContext* context, void* fourth, void* fifth,
                   void* sixth, void** result);
void FUN_140086740(void* holder, void* result, bool replace);

extern void* DAT_145aa4388;

// Runs FUN_1404e37d0; on success hands its result (or the default one) to the context's holder and flags the context.
bool FUN_140501b10(void* first, void* second, ResultContext* context, void* fourth, void* fifth, void* sixth,
                   void* unused, void* source)
{
    void* result = 0;
    if (!FUN_1404e37d0(first, second, source, context, fourth, fifth, sixth, &result))
        return false;
    if (!result)
        result = DAT_145aa4388;
    if (context)
    {
        FUN_140086740(*(void**)((char*)context + 0x100), result, false);
        context->SetStateFlag(0x40);
    }
    return true;
}
}   // namespace f4m_140501b10

// @f4 0x140501bb0
namespace f4m_140501bb0 {
extern bool FUN_14008b0d0(const void *value);
// src: reasoned seven-argument condition callback, writing a numeric boolean.
bool EvaluateReferencedObjectCondition(void *, void *, const void *reference,
    void *, void *, void *, float *result) {
  *result = 0.0f;
  const void *value = *reinterpret_cast<void *const *>(
      static_cast<const uint8_t *>(reference) + 0x100);
  if (FUN_14008b0d0(value))
    *result = 1.0f;
  return true;
}
}   // namespace f4m_140501bb0

// @f4 0x140501bf0
namespace f4m_140501bf0 {
struct CallFrame140501bf0 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140501bf0* control, const void* input);
uintptr_t FUN_1404cea30(CallFrame140501bf0* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140501bf0(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140501bf0 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404cea30(&control, 0, 0, extra);
}
}   // namespace f4m_140501bf0

// @f4 0x140501c30
namespace f4m_140501c30 {
struct CallFrame140501c30 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140501c30* control, const void* input);
uintptr_t FUN_1404ceab0(CallFrame140501c30* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140501c30(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140501c30 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404ceab0(&control, 0, 0, extra);
}
}   // namespace f4m_140501c30

// @f4 0x140501c70
namespace f4m_140501c70 {
struct CallFrame140501c70 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140501c70* control, const void* input);
uintptr_t FUN_1404ceb30(CallFrame140501c70* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140501c70(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140501c70 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404ceb30(&control, 0, 0, extra);
}
}   // namespace f4m_140501c70

// @f4 0x140501cb0
namespace f4m_140501cb0 {
struct CallFrame140501cb0 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140501cb0* control, const void* input);
uintptr_t FUN_1404cebb0(CallFrame140501cb0* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140501cb0(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140501cb0 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404cebb0(&control, 0, 0, extra);
}
}   // namespace f4m_140501cb0

// @f4 0x140501cf0
namespace f4m_140501cf0 {
struct CallFrame140501cf0 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140501cf0* control, const void* input);
uintptr_t FUN_1404cec30(CallFrame140501cf0* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140501cf0(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140501cf0 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404cec30(&control, 0, 0, extra);
}
}   // namespace f4m_140501cf0

// @f4 0x140501d30
namespace f4m_140501d30 {
struct CallFrame140501d30 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140501d30* control, const void* input);
uintptr_t FUN_1404cecb0(CallFrame140501d30* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140501d30(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140501d30 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404cecb0(&control, 0, 0, extra);
}
}   // namespace f4m_140501d30

// @f4 0x140501d70
namespace f4m_140501d70 {
struct CallFrame140501d70 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140501d70* control, const void* input);
uintptr_t FUN_1404ced30(CallFrame140501d70* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140501d70(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140501d70 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404ced30(&control, 0, 0, extra);
}
}   // namespace f4m_140501d70

// @f4 0x140501db0
namespace f4m_140501db0 {
struct CallFrame140501db0 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140501db0* control, const void* input);
uintptr_t FUN_1404cedb0(CallFrame140501db0* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140501db0(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140501db0 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404cedb0(&control, 0, 0, extra);
}
}   // namespace f4m_140501db0

// @f4 0x140501df0
namespace f4m_140501df0 {
struct CallFrame140501df0 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140501df0* control, const void* input);
uintptr_t FUN_1404cee30(CallFrame140501df0* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140501df0(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140501df0 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404cee30(&control, 0, 0, extra);
}
}   // namespace f4m_140501df0

// @f4 0x140501e30
namespace f4m_140501e30 {
struct ScriptParameter;
struct Script;
struct ScriptLocals;
struct ObjectReference;
struct OwnerForm;

struct PlayerCharacter
{
    unsigned char stateBeforeOwner[0xe0];
    OwnerForm* defaultOwner;
};

struct OwnershipContext
{
    ObjectReference* subject;
    unsigned char contextState[0x60];
};

extern PlayerCharacter* DAT_145aa4388;

bool FUN_1404e37d0(const ScriptParameter* parameters, const uint8_t* bytecode, uint32_t* offset,
                   ObjectReference* subject, ObjectReference* caller, Script* script,
                   ScriptLocals* locals, ...);
OwnershipContext* FUN_14072a7d0(OwnershipContext* context, ObjectReference* subject);
bool FUN_1404ce840(OwnershipContext* context, ObjectReference* reference, OwnerForm* owner,
                   float* result);

bool FUN_140501e30(const ScriptParameter* parameters, const uint8_t* bytecode,
                   ObjectReference* subject, ObjectReference* caller, Script* script,
                   ScriptLocals* locals, float* result, uint32_t* offset)
{
    *result = 0.0f;
    ObjectReference* reference = 0;
    OwnerForm* owner = 0;
    if (!FUN_1404e37d0(parameters, bytecode, offset, subject, caller, script, locals,
                       &reference, &owner))
        return false;

    if (!owner)
        owner = DAT_145aa4388->defaultOwner;

    OwnershipContext context;
    FUN_14072a7d0(&context, subject);
    FUN_1404ce840(&context, reference, owner, result);
    return true;
}
}   // namespace f4m_140501e30

// @f4 0x140501f10
namespace f4m_140501f10 {
struct ProcessLists {
    uint8_t unk00[0xe0];
    void* defaultTarget;
};

extern ProcessLists* DAT_145aa4388;

bool FUN_1404e37d0(void* a, void* b, void* h, void* c, void* d, void* e, void* f, void** second, void** first);
void FUN_1403b33d0(void* second, void* first);

// Runs the lookup and notifies the found object with its target (or the default target).
bool FUN_140501f10(void* a, void* b, void* c, void* d, void* e, void* f, void* unused, void* h) {
    void* first = 0;
    void* second = 0;
    if (!FUN_1404e37d0(a, b, h, c, d, e, f, &second, &first)) {
        return false;
    }
    if (!first) {
        first = DAT_145aa4388->defaultTarget;
    }
    if (second) {
        FUN_1403b33d0(second, first);
    }
    return true;
}
}   // namespace f4m_140501f10

// @f4 0x140501fa0
namespace f4m_140501fa0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404ceeb0(LocalState* state, int mode, int options, uint64_t value);

bool FUN_140501fa0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404ceeb0(&state, 0, 0, value);
    return true;
}
}   // namespace f4m_140501fa0

// @f4 0x140501fe0
namespace f4m_140501fe0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);  // parses the command's parameters

// stand-in: TESForm
class TESForm {
public:
    virtual ~TESForm();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030();
    virtual void vf038();
    virtual void vf040();
    virtual void vf048();
    virtual void vf050();
    virtual void vf058();
    virtual void vf060();
    virtual void vf068(uint32_t changeFlags);   // 68: marks the form changed

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: TESFullName (a form's display name)
class TESFullName {
public:
    virtual ~TESFullName();
    virtual void nameVf008();
    virtual void nameVf010();
    virtual void nameVf018();
    virtual void nameVf020();
    virtual void nameVf028();
    virtual void nameVf030();
    virtual void nameVf038();
    virtual const char* nameVf040();        // 40: the full name

    void FUN_140052af0(const char* name);   // sets the full name

    uint8_t pad08[0x10 - 0x08];
};

// stand-in: TESObjectCELL
class TESObjectCELL : public TESForm, public TESFullName {
};

// stand-in: a form with a name (the second parameter)
class TESNamedForm : public TESForm, public TESFullName {
};

// src: string in the executable (console command table: SetCellFullName)
bool Cmd_SetCellFullName_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESObjectCELL* cell = 0;
    TESNamedForm* name = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &cell, &name))
        return false;
    if (cell && name) {
        cell->FUN_140052af0(name->nameVf040());
        cell->vf068(4);
    }
    return true;
}
}   // namespace f4m_140501fe0
