// src/f4staging/f4blk_140500000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140502090
namespace f4m_140502090 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class Actor;

// stand-in: TESForm (virtuals up to AddChange)
class TESForm {
public:
    virtual ~TESForm();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void vf58();
    virtual void vf60();
    virtual void AddChange(uint32_t changeFlags);   // 68

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESFullName
class TESFullName {
public:
    virtual ~TESFullName();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual const char* GetFullName();  // 40

    void FUN_140052af0(const char* name);   // sets the name
};

// stand-in: BGSMessage (its TESFullName follows TESForm)
class BGSMessage : public TESForm, public TESFullName {};

// stand-in: a TESNPC up to its TESFullName component
class TESNPCBase : public TESForm {
public:
    uint8_t pad20[0x120 - 0x20];
};

// stand-in: TESNPC
class TESNPC : public TESNPCBase, public TESFullName {};

// stand-in: a BGSTalkingActivator up to its TESFullName component
class BGSTalkingActivatorBase : public TESForm {
public:
    uint8_t pad20[0x68 - 0x20];
};

// stand-in: BGSTalkingActivator
class BGSTalkingActivator : public BGSTalkingActivatorBase, public TESFullName {};

// stand-in: TESObjectREFR (only the form type and the base object are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1B[0xe0 - 0x1b];
    TESForm* m_baseObject;              // e0
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESNPC* FUN_140d702a0();            // the actor's base object
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetActorFullName)
bool Cmd_SetActorFullName_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    BGSMessage* message = 0;
    if (thisObj) {
        if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &message))
            return false;
        if (message) {
            Actor* actor = thisObj->AsActor();
            if (actor) {
                const char* name = message->GetFullName();
                actor->FUN_140d702a0()->FUN_140052af0(name);
                actor->FUN_140d702a0()->AddChange(0x20);
                return true;
            }
            TESForm* base = thisObj->m_baseObject;
            if (base->m_formType == 0x1c) {
                ((BGSTalkingActivator*)base)->FUN_140052af0(message->GetFullName());
                base->AddChange(4);
            }
        }
    }
    return true;
}
}   // namespace f4m_140502090

// @f4 0x1405021a0
namespace f4m_1405021a0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404ceec0(LocalState* state, int mode, int options, uint64_t value);

bool FUN_1405021a0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404ceec0(&state, 0, 0, value);
    return true;
}
}   // namespace f4m_1405021a0

// @f4 0x1405021e0
namespace f4m_1405021e0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404cefa0(LocalState* state, int mode, int options, uint64_t value);

bool FUN_1405021e0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404cefa0(&state, 0, 0, value);
    return true;
}
}   // namespace f4m_1405021e0

// @f4 0x140502220
namespace f4m_140502220 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404cf050(LocalState* state, int mode, int options, uint64_t value);

bool FUN_140502220(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404cf050(&state, 0, 0, value);
    return true;
}
}   // namespace f4m_140502220

// @f4 0x140502260
namespace f4m_140502260 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404cf100(LocalState* state, int mode, int options, uint64_t value);

bool FUN_140502260(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404cf100(&state, 0, 0, value);
    return true;
}
}   // namespace f4m_140502260

// @f4 0x1405022a0
namespace f4m_1405022a0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404cf1f0(LocalState* state, int mode, int options, uint64_t value);

bool FUN_1405022a0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404cf1f0(&state, 0, 0, value);
    return true;
}
}   // namespace f4m_1405022a0

// @f4 0x1405022e0
namespace f4m_1405022e0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404cf2e0(LocalState* state, int mode, int options, uint64_t value);

bool FUN_1405022e0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404cf2e0(&state, 0, 0, value);
    return true;
}
}   // namespace f4m_1405022e0

// @f4 0x140502320
namespace f4m_140502320 {
struct Localm88;

struct Member10_Localm88
{
	char data[0x8];
};

struct Localm88
{
	int u0;
	char pad04[0xc];
	Member10_Localm88 k10;
	char pad18[0x68];
};

unsigned char FUN_1404e37d0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*);
void FUN_14072a7d0(void*, unsigned __int64);
void FUN_1404cf3b0(void*, unsigned __int64, unsigned int, unsigned __int64);

unsigned char FUN_140502320(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7)
{
	Localm88 kLocalm88;
	kLocalm88.u0 = 0;
	unsigned char r0 = FUN_1404e37d0(auiArg0, auiArg1, auiArg7, auiArg2, auiArg3, auiArg4, auiArg5, &kLocalm88);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	FUN_14072a7d0(&kLocalm88.k10, auiArg2);
	FUN_1404cf3b0(&kLocalm88.k10, kLocalm88.u0, 0, auiArg6);
	return 1;
}
}   // namespace f4m_140502320

// @f4 0x1405023c0
namespace f4m_1405023c0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: AIProcess (only the package duration setter is used here)
class AIProcess {
public:
    void FUN_140e3d140(float duration);  // sets how long the current package runs
};

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
};

// stand-in: Actor (only the process is used here)
class Actor : public TESObjectREFR {
public:
    uint8_t pad08[0x300 - 0x08];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetPackDuration)
bool Cmd_SetPackDuration_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float duration = 0;
    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &duration))
        return false;
    if (actor) {
        if (actor->m_currentProcess)
            actor->m_currentProcess->FUN_140e3d140(duration);
        if (DAT_146a8c830)
            DAT_1458e0ae0->FUN_141262e90("Package duration is set to  %.02f ", duration);
    }
    return true;
}
}   // namespace f4m_1405023c0

// @f4 0x1405024e0
namespace f4m_1405024e0 {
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
class TES;
class TESObjectCELL;
class TESForm;
class NiAVObject;

extern PlayerCharacter* DAT_145aa4388;  // the player
extern TES* DAT_145aa4288;              // the world/cell manager
extern __declspec(thread) uint32_t DAT_146a8c9c0;  // this thread's current allocation context

// The reference class's virtual functions up to slot 140 (vtable offset 0x460); the earlier slots are not used here.
class TESObjectREFRVirtuals140 {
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
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual NiAVObject* Get3D();  // 140
};

bool FUN_1400f73a0(TES* tes, TESObjectCELL* cell, bool unk);  // whether the cell is loaded
// Plays a visual form (an effect shader or an art object) on a reference.
void FUN_140422180(TESObjectREFR* ref, TESForm* visual, float duration, void* unk1, bool unk2, bool unk3, void* unk4,
                   bool unk5);

// src: STRING "PlayMagicShaderVisuals" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Plays an effect shader on the calling reference (or the player) for the given duration (default -1) when its cell
// is loaded and it has 3D. The thread's allocation context is set to 0x5C while it plays.
bool Cmd_PlayMagicShaderVisuals_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                        TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                        ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float duration = -1.0f;
    TESForm* shader = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &shader,
                       &duration)) {
        return false;
    }
    if (!refObject) {
        refObject = reinterpret_cast<TESObjectREFR*>(DAT_145aa4388);
    }
    if (FUN_1400f73a0(DAT_145aa4288, *reinterpret_cast<TESObjectCELL**>(reinterpret_cast<char*>(refObject) + 0xB8), false) &&
        reinterpret_cast<TESObjectREFRVirtuals140*>(refObject)->Get3D()) {
        const uint32_t savedContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = 0x5C;
        FUN_140422180(refObject, shader, duration, NULL, false, false, NULL, false);
        DAT_146a8c9c0 = savedContext;
    }
    return true;
}
}   // namespace f4m_1405024e0

// @f4 0x1405027c0
namespace f4m_1405027c0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESEffectShader;

// stand-in: TESObjectREFR (only the display name is used here)
class TESObjectREFR {
public:
    const char* FUN_14040bc60();        // the reference's display name
};

// stand-in: the manager of the running effect shaders and art objects
class ReferenceEffectController {
public:
    void FUN_140f0e060(TESObjectREFR* target, TESEffectShader* shader);  // stops the shader on the target
};

extern ReferenceEffectController* DAT_1458cee98;    // the reference effect manager
extern TESObjectREFR* DAT_145aa4388;    // the player reference

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: StopMagicShaderVisuals)
bool Cmd_StopMagicShaderVisuals_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float fadeTime = -1.0f;
    TESEffectShader* shader = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &shader,
            &fadeTime))
        return false;
    if (!thisObj)
        thisObj = DAT_145aa4388;
    DAT_1458cee98->FUN_140f0e060(thisObj, shader);
    if (thisObj->FUN_14040bc60()) {
        ConsoleLog* log = DAT_1458e0ae0;
        log->FUN_141262e90("Shader effect has been removed from %s", thisObj->FUN_14040bc60());
        return true;
    }
    DAT_1458e0ae0->FUN_141262e90("Shader effect has been removed from reference");
    return true;
}
}   // namespace f4m_1405027c0

// @f4 0x1405028b0
namespace f4m_1405028b0 {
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
class EffectSetting;
class ProcessLists;

extern PlayerCharacter* DAT_145aa4388;  // the player
extern ProcessLists* DAT_1458cee98;     // the process lists, which play effect shaders and art on references

void FUN_140f0e180(ProcessLists* manager, TESObjectREFR* target, void* effectShader);  // stops an effect shader on a reference
void FUN_140f0e060(ProcessLists* manager, TESObjectREFR* target, void* artObject);     // stops an art object on a reference
const char* FUN_14040bc60(TESObjectREFR* ref);                                 // a reference's display name, or NULL

// A pointer member of an object.
inline void* PointerAt(const void* object, uint32_t offset)
{
    return *reinterpret_cast<void* const*>(static_cast<const char*>(object) + offset);
}

// src: STRING "StopMagicEffectVisuals" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Stops the effect shader and art object of a magic effect on the calling reference (or the player). They come from
// the effect's visual data (+0x138) when it has some, otherwise from the effect itself (+0x108 and +0xA8).
bool Cmd_StopMagicEffectVisuals_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                        TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                        ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float duration = -1.0f;
    EffectSetting* effect = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &effect,
                       &duration)) {
        return false;
    }
    if (!refObject) {
        refObject = reinterpret_cast<TESObjectREFR*>(DAT_145aa4388);
    }
    if (effect) {
        void* visuals = PointerAt(effect, 0x138);
        void* effectShader = visuals ? PointerAt(visuals, 0x20) : PointerAt(effect, 0x108);
        void* artObject = visuals ? PointerAt(visuals, 0x28) : PointerAt(effect, 0xA8);
        if (effectShader) {
            FUN_140f0e180(DAT_1458cee98, refObject, effectShader);
        }
        if (artObject) {
            FUN_140f0e060(DAT_1458cee98, refObject, artObject);
        }
        if (DAT_146a8c830) {
            if (FUN_14040bc60(refObject)) {
                ConsoleLog* console = DAT_1458e0ae0;
                console->FUN_141262e90("Visual effect has been removed from %s", FUN_14040bc60(refObject));
            } else {
                DAT_1458e0ae0->FUN_141262e90("Visual effect has been removed from reference");
            }
        }
    }
    return true;
}
}   // namespace f4m_1405028b0

// @f4 0x140502a10
namespace f4m_140502a10 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class EffectSetting;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "PreloadMagicEffect", opcode 0x1163; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Reads its Magic Effect argument; this build does nothing further with it.
bool Cmd_PreloadMagicEffect_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    EffectSetting* effect = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &effect)) {
        return false;
    }
    return true;
}
}   // namespace f4m_140502a10

// @f4 0x140502a70
namespace f4m_140502a70 {
class AIProcess;

class Actor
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
    virtual void UpdateProcessState();

    unsigned int unk08;
    unsigned int unk0C;
    unsigned int unk10;
    unsigned int unk14;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char formType;
    char pad1B[0x300 - 0x1B];
    AIProcess* currentProcess;
};

extern Actor* DAT_145aa4388;

bool FUN_1404e37d0(void* vm, void* stackId, void* arg8, Actor* ref, void* arg4, void* arg5, void* arg6,
                   float* value, int* mode);
void FUN_140e77fd0(AIProcess* process, float value);

// Reads a value and mode through FUN_1404e37d0, clamps the value to [0, 1] (offset when the mode
// is zero) and hands it to the target actor's process, defaulting to DAT_145aa4388 when no
// reference is given.
bool FUN_140502a70(void* vm, void* stackId, Actor* ref, void* arg4, void* arg5, void* arg6, void* arg7,
                   void* arg8)
{
    float value = 0.0f;
    int mode = 0;
    if (!FUN_1404e37d0(vm, stackId, arg8, ref, arg4, arg5, arg6, &value, &mode)) {
        return false;
    }

    if (!ref) {
        ref = DAT_145aa4388;
    }
    Actor* actor = ref->formType == 0x41 ? ref : 0;
    if (actor && ref->currentProcess) {
        float lower = 0.0f;
        if (value >= 0.0f) {
            lower = value;
        }
        value = lower > 1.0f ? 1.0f : lower;
        if (mode == 0) {
            value += 2.0f;
        }
        FUN_140e77fd0(ref->currentProcess, value);
        ref->UpdateProcessState();
    }
    return true;
}
}   // namespace f4m_140502a70

// @f4 0x140502b80
namespace f4m_140502b80 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESObjectCELL {
public:
    void FUN_1403b32d0(int32_t unk1, bool unk2);  // resets the interior cell
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ResetInterior", opcode 0x1127; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Resets the given interior cell.
bool Cmd_ResetInterior_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectCELL* cell = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &cell)) {
        return false;
    }
    if (cell) {
        cell->FUN_1403b32d0(-1, false);
    }
    return true;
}
}   // namespace f4m_140502b80

// @f4 0x140502c00
namespace f4m_140502c00 {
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

class NiAVObject;
class NiControllerManager;

// The reference class's virtual functions up to slot 140 (vtable offset 0x460); the earlier slots are not used here.
class TESObjectREFRVirtuals140 {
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
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual NiAVObject* Get3D();  // 140
};

// A scene graph object's virtual functions up to slot 4 (vtable offset 0x20); the earlier slots are not used here.
class NiObjectVirtuals4 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void* AsNode();  // 4
};

// An animation sequence (only its state is used: nonzero while it plays).
struct NiControllerSequenceState {
    uint8_t pad00[0x68];  // 00
    int32_t state;        // 68
};

// The controller manager's sequence list (+0x50) and its count (+0x5A).
struct NiControllerManagerSequences {
    uint8_t pad00[0x50];                     // 00
    NiControllerSequenceState** sequences;   // 50
    uint16_t pad58;                          // 58
    uint16_t count;                          // 5A
};

extern const char* DAT_1436e04c0[];  // the animation group names, indexed by group

NiControllerManagerSequences* FUN_141c0f840(void* node);                            // the node's controller manager
NiControllerSequenceState* FUN_14013ec10(NiControllerManagerSequences* manager, void* name);  // a sequence by name
void* FUN_141b41d40(void* string, const char* text);                                // makes a string from text; returns it
void FUN_141b41e60(void* string);                                                   // destroys the string

// src: STRING "IsAnimPlaying" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Sets result to 1 when the calling reference is playing the given animation group, or any animation when no group
// (0xFF) is given, and reports it when console echo is on.
bool Cmd_IsAnimPlaying_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t group = 0xFF;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &group)) {
        return false;
    }
    result = 0.0f;
    if (refObject) {
        NiAVObject* root = reinterpret_cast<TESObjectREFRVirtuals140*>(refObject)->Get3D();
        NiControllerManagerSequences* manager = FUN_141c0f840(root ? reinterpret_cast<NiObjectVirtuals4*>(root)->AsNode() : NULL);
        if (manager) {
            if (group == 0xFF) {
                for (uint32_t i = 0; i < manager->count; ++i) {
                    NiControllerSequenceState* sequence = manager->sequences[i];
                    if (sequence && sequence->state != 0) {
                        result = 1.0f;
                    }
                }
            } else {
                void* name;
                NiControllerSequenceState* sequence = FUN_14013ec10(manager, FUN_141b41d40(&name, DAT_1436e04c0[group]));
                FUN_141b41e60(&name);
                if (sequence && sequence->state != 0) {
                    result = 1.0f;
                }
            }
        }
        if (DAT_146a8c830) {
            DAT_1458e0ae0->FUN_141262e90("IsAnimPlaying -> %1.0f", result);
        }
    }
    return true;
}
}   // namespace f4m_140502c00

// @f4 0x140502d80
namespace f4m_140502d80 {
// Always true (a trivial override).
bool FUN_140502d80()
{
    return true;
}
}   // namespace f4m_140502d80

// @f4 0x140502d90
namespace f4m_140502d90 {
// Always true (a trivial override).
bool FUN_140502d90()
{
    return true;
}
}   // namespace f4m_140502d90

// @f4 0x140502da0
namespace f4m_140502da0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404cf480(LocalState* state, int mode, int options, uint64_t value);

bool FUN_140502da0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404cf480(&state, 0, 0, value);
    return true;
}
}   // namespace f4m_140502da0

// @f4 0x140502de0
namespace f4m_140502de0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESWeather;

// src: public modding-community class name. The sky, which owns the current weather.
class Sky {
public:
    void FUN_140d5c8c0(TESWeather* weather, bool forceOverride);  // forces the weather without a transition
};

extern Sky* DAT_145ac64f0;  // the sky

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ForceWeather" (short name "fw", help "Forces the active weather to the specified type, without transition."), opcode 0x112d; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Forces the given weather at once; the optional integer makes it an override.
bool Cmd_ForceWeather_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESWeather* weather = NULL;
    int32_t forceOverride = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &weather, &forceOverride)) {
        return false;
    }
    DAT_145ac64f0->FUN_140d5c8c0(weather, forceOverride != 0);
    return true;
}
}   // namespace f4m_140502de0

// @f4 0x140502e60
namespace f4m_140502e60 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    const char* FUN_14040bc60();        // the reference's display name
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool IsAIProcessing() const { return (m_boolFlags >> 1) & 1; }
    void FUN_140d8c870(bool processing, bool arg2);    // turns the actor's AI processing on or off

    uint8_t pad08[0x2d0 - 0x08];
    uint32_t m_boolFlags;               // 2d0
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: ToggleActorsAI)
bool Cmd_ToggleActorsAI_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (actor) {
        actor->FUN_140d8c870(!actor->IsAIProcessing(), false);
        if (DAT_146a8c830) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("%s processing is  %s", actor->FUN_14040bc60(), actor->IsAIProcessing() ? "On" : "Off");
        }
    }
    return true;
}
}   // namespace f4m_140502e60

// @f4 0x140502f30
namespace f4m_140502f30 {
extern char DAT_1436cc750,DAT_1436cb328;extern const char DAT_142c9a4a0[],DAT_142c9a4a4[],DAT_142c9a4a8[];extern __declspec(thread) bool DAT_146a8c830;
void* FUN_142936c62(void*,int,const void*,const void*,int);
struct Actor{unsigned long long unk000; unsigned long long unk008; unsigned long long unk010; unsigned long long unk018; unsigned long long unk020; unsigned long long unk028; unsigned long long unk030; unsigned long long unk038; unsigned long long unk040; unsigned long long unk048; unsigned long long unk050; unsigned long long unk058; unsigned long long unk060; unsigned long long unk068; unsigned long long unk070; unsigned long long unk078; unsigned long long unk080; unsigned long long unk088; unsigned long long unk090; unsigned long long unk098; unsigned long long unk0a0; unsigned long long unk0a8; unsigned long long unk0b0; unsigned long long unk0b8; unsigned long long unk0c0; unsigned long long unk0c8; unsigned long long unk0d0; unsigned long long unk0d8; unsigned long long unk0e0; unsigned long long unk0e8; unsigned long long unk0f0; unsigned long long unk0f8; unsigned long long unk100; unsigned long long unk108; unsigned long long unk110; unsigned long long unk118; unsigned long long unk120; unsigned long long unk128; unsigned long long unk130; unsigned long long unk138; unsigned long long unk140; unsigned long long unk148; unsigned long long unk150; unsigned long long unk158; unsigned long long unk160; unsigned long long unk168; unsigned long long unk170; unsigned long long unk178; unsigned long long unk180; unsigned long long unk188; unsigned long long unk190; unsigned long long unk198; unsigned long long unk1a0; unsigned long long unk1a8; unsigned long long unk1b0; unsigned long long unk1b8; unsigned long long unk1c0; unsigned long long unk1c8; unsigned long long unk1d0; unsigned long long unk1d8; unsigned long long unk1e0; unsigned long long unk1e8; unsigned long long unk1f0; unsigned long long unk1f8; unsigned long long unk200; unsigned long long unk208; unsigned long long unk210; unsigned long long unk218; unsigned long long unk220; unsigned long long unk228; unsigned long long unk230; unsigned long long unk238; unsigned long long unk240; unsigned long long unk248; unsigned long long unk250; unsigned long long unk258; unsigned long long unk260; unsigned long long unk268; unsigned long long unk270; unsigned long long unk278; unsigned long long unk280; unsigned long long unk288; unsigned long long unk290; unsigned long long unk298; unsigned long long unk2a0; unsigned long long unk2a8; unsigned long long unk2b0; unsigned long long unk2b8; unsigned long long unk2c0; unsigned long long unk2c8;unsigned flags;bool Disabled()const{return (flags>>1)&1;}const char* FUN_14040bc60();};
struct Console{void FUN_141262e90(const char*,...);};extern Console* DAT_1458e0ae0;
bool FUN_140502f30(void*,const char*,void* target,void*,void*,void*,float& result,unsigned&){
 Actor* actor=(Actor*)FUN_142936c62(target,0,&DAT_1436cb328,&DAT_1436cc750,0);
 if(actor){if(!actor->Disabled())result=1.0f;else result=0.0f;
 if(DAT_146a8c830){Console* console=DAT_1458e0ae0;console->FUN_141262e90(DAT_142c9a4a8,actor->FUN_14040bc60(),actor->Disabled()?DAT_142c9a4a0:DAT_142c9a4a4);}}
 return true;
}
}   // namespace f4m_140502f30
