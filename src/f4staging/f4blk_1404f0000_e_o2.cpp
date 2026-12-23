// src/f4staging/f4blk_1404f0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1404fe220
namespace f4m_1404fe220 {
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
unsigned char FUN_1404cd1b0(void*, unsigned __int64, unsigned int, unsigned __int64);

unsigned char FUN_1404fe220(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7)
{
	Localm88 kLocalm88;
	kLocalm88.u0 = 0;
	unsigned char r0 = FUN_1404e37d0(auiArg0, auiArg1, auiArg7, auiArg2, auiArg3, auiArg4, auiArg5, &kLocalm88);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	if (auiArg2)
	{
	if (kLocalm88.u0)
	{
	FUN_14072a7d0(&kLocalm88.k10, auiArg2);
	unsigned char r2 = FUN_1404cd1b0(&kLocalm88.k10, kLocalm88.u0, 0, auiArg6);
	return (unsigned char)r2;
	}
	}
	return 1;
}
}   // namespace f4m_1404fe220

// @f4 0x1404fe2d0
namespace f4m_1404fe2d0 {
extern void* DAT_1458e0ae0;
void FUN_141262e90(void*, const char*);

bool FUN_1404fe2d0()
{
    FUN_141262e90(DAT_1458e0ae0, "Add Face Anim Note no longer supported");
    return true;
}
}   // namespace f4m_1404fe2d0

// @f4 0x1404fe300
namespace f4m_1404fe300 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: PlayerCharacter
class PlayerCharacter {
public:
    bool IsSleeping() const { return (m_flagsdfd & 4) != 0; }
    void FUN_140e996d0();               // wakes the player up now
    void FUN_140e99540(int32_t hours);  // wakes the player up after some hours

    uint8_t pad000[0xdfd];
    uint8_t m_flagsdfd;                 // dfd
};

extern PlayerCharacter* DAT_145aa4388;              // the player

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: WakeUpPC)
bool Cmd_WakeUpPC_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    int32_t hours = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &hours))
        return false;
    if (DAT_145aa4388->IsSleeping()) {
        if (hours < 0)
            hours = 0;
        if (hours == 0)
            DAT_145aa4388->FUN_140e996d0();
        else
            DAT_145aa4388->FUN_140e99540(hours);
    }
    return true;
}
}   // namespace f4m_1404fe300

// @f4 0x1404fe3a0
namespace f4m_1404fe3a0 {
// Zero-initializes the 0x68-byte working state.  src: traced callee
extern "C" void* FUN_14072a720(void* pState);

// Fills the working state and writes the result through pOut.  src: traced
// callee (sibling of FUN_1404cd2b0)
extern "C" void FUN_1404cd320(void* pState, void* pUnused1, void* pUnused2,
                              void* pOut);

// The 0x68-byte working state.  src: reasoned name
struct WorkingState {
    uint8_t m_pad00[0x68];
};

// Evaluates the state into the seventh argument.  src: reasoned name
// (sibling of 0x1404fa0f0; differs only in the filler call)
void FUN_1404fe3a0(void* pUnused1, void* pUnused2, void* pUnused3,
                   void* pUnused4, void* pUnused5, void* pUnused6,
                   void* pOut)
{
    WorkingState kState;

    FUN_14072a720(&kState);
    FUN_1404cd320(&kState, NULL, NULL, pOut);
}
}   // namespace f4m_1404fe3a0

// @f4 0x1404fe3e0
namespace f4m_1404fe3e0 {
// Initialises the scratch record.  src: reasoned name
extern "C" void* FUN_14072a720(void* aRecord);

// Fills the scratch record and copies the result to the output.
// src: reasoned name
extern "C" void FUN_1404cd3a0(void* aRecord, void* a2, void* a3, void* aOut);

// The scratch record.  src: reasoned name
struct Scratch
{
    char m_auData[0x70];
};

// Builds the scratch record and reports it through the output.
// src: reasoned name
void FUN_1404fe3e0(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* aOut)
{
    Scratch scratch;
    FUN_14072a720(&scratch);
    FUN_1404cd3a0(&scratch, 0, 0, aOut);
}
}   // namespace f4m_1404fe3e0

// @f4 0x1404fe420
namespace f4m_1404fe420 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESCombatStyle;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void FUN_140dfcbb0(TESCombatStyle* style);  // sets the combat style of the actor
    void FUN_140db7d90(bool arg);       // refreshes the combat controller
    bool IsInCombat() const { return ((m_flags2d0 >> 26) & 1) != 0; }

    uint8_t pad008[0x2d0 - 0x08];
    uint32_t m_flags2d0;                // 2d0
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetCombatStyle)
bool Cmd_SetCombatStyle_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESCombatStyle* style = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &style))
        return false;
    if (thisObj) {
        Actor* actor = dynamic_cast<Actor*>(thisObj);
        if (actor) {
            actor->FUN_140dfcbb0(style);
            if (actor->IsInCombat())
                actor->FUN_140db7d90(false);
        }
    }
    return true;
}
}   // namespace f4m_1404fe420

// @f4 0x1404fe4e0
namespace f4m_1404fe4e0 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;
class Actor;

// stand-in: TESForm (polymorphic, RTTI name used by dynamic_cast)
class TESForm {
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: a SpellItem up to its TESFullName component
class SpellItemBase : public TESForm {
public:
    uint8_t pad20[0x68 - 0x20];
};

// stand-in: TESFullName (only the name getter is used here)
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
};

// stand-in: SpellItem
class SpellItem : public SpellItemBase, public TESFullName {};

// stand-in: ActorEquipManager (only the spell equip is used here)
class ActorEquipManager {
public:
    void FUN_140e1c040(Actor* actor, SpellItem* spell, uint32_t slot);  // equips a spell in a hand
};

extern ActorEquipManager* DAT_1459d75c8;            // the equip manager singleton
extern Actor* DAT_145aa4388;                        // the player

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SelectPlayerSpell)
bool Cmd_SelectPlayerSpell_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESForm* form = 0;
    uint32_t slot = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &form, &slot))
        return false;
    if (form && slot <= 3) {
        SpellItem* spell = dynamic_cast<SpellItem*>(form);
        if (spell)
            DAT_1459d75c8->FUN_140e1c040(DAT_145aa4388, spell, slot);
        if (DAT_146a8c830)
            DAT_1458e0ae0->FUN_141262e90("Player %s Spell set to %s", slot == 0 ? "Left" : "Right",
                !spell ? "NONE" : spell->GetFullName());
    }
    return true;
}
}   // namespace f4m_1404fe4e0

// @f4 0x1404fe600
namespace f4m_1404fe600 {
class ScriptLocals;

// src: PC_PDB_2019 (SCRIPT_PARAMETER, 16 bytes)
struct SCRIPT_PARAMETER
{
    const char* pParamName;
    unsigned int eParamType;
    bool bOptional;
};

// src: PC_PDB_2019 (TESForm, 32 bytes: its form type at 0x1a)
class TESForm
{
public:
    virtual ~TESForm();

    char cFormData[0x1a - 0x08];
    unsigned char cFormType;   // 0x1a
    char cFormData1b[0x20 - 0x1b];
};

// src: PC_PDB_2019 (TESFullName: GetFullName in slot 8)
class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual const char* GetFullName() const;   // slot 8 (+0x40)
};

// The form part of a spell up to its name (MagicItem and its bases).
class MagicItemBase : public TESForm
{
public:
    char cData20[0x68 - 0x20];
};

// src: PC_PDB_2019 (SpellItem: its TESFullName at 0x68)
class SpellItem : public MagicItemBase, public TESFullName
{
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm
{
public:
    enum
    {
        FORM_TYPE_ACHR = 0x41
    };

    const char* GetBaseFullName() const;
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter : public Actor
{
};

namespace MagicSystem
{
    enum CastingSource
    {
        CASTING_SOURCE_LEFT_HAND = 0,
        CASTING_SOURCE_RIGHT_HAND = 1,
        CASTING_SOURCE_VOICE = 2,
        CASTING_SOURCE_INSTANT = 3
    };
}

// src: PC_PDB_2019 (ActorEquipManager)
class ActorEquipManager
{
public:
    bool EquipSpell(Actor* apActor, SpellItem* apSpell, MagicSystem::CastingSource aeSource);
};

// src: PC_PDB_2019 (ConsoleLog)
class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

extern ActorEquipManager* DAT_1459d75c8;          // the equip manager
extern PlayerCharacter* DAT_145aa4388;            // the player
extern ConsoleLog* DAT_1458e0ae0;                 // the console log
extern __declspec(thread) bool DAT_146a8c830;     // the thread's script runs from the console
extern const char DAT_142c59088[];                // "NONE"
extern const char DAT_142c4ffc0[];                // "Left"
extern const char DAT_142c4ffc8[];                // "Right"
extern const char DAT_142c9ac48[];                // "%s %s Spell set to %s"

// src: PC_PDB_2019 (Script)
class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...);
    static bool EquipSpellFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                                   TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
                                   float& afReturnValue, unsigned int& auiOffset);
};

// The EquipSpell console command: puts the spell in the given hand (casting source) and reports it in the console.
// src: PC_PDB_2019 0x1404fe600
bool Script::EquipSpellFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                                TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
                                float& afReturnValue, unsigned int& auiOffset)
{
    bool bResult = true;
    Actor* pActor = apRefObject->cFormType == TESObjectREFR::FORM_TYPE_ACHR ? static_cast<Actor*>(apRefObject) : 0;
    if (pActor)
    {
        TESForm* pparamForm = 0;
        unsigned int iwhichHand = 0;
        if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pparamForm, &iwhichHand))
        {
            if (pparamForm && iwhichHand <= MagicSystem::CASTING_SOURCE_INSTANT)
            {
                SpellItem* pSpell = dynamic_cast<SpellItem*>(pparamForm);
                if (pSpell)
                    DAT_1459d75c8->EquipSpell(DAT_145aa4388, pSpell, static_cast<MagicSystem::CastingSource>(iwhichHand));
                if (DAT_146a8c830)
                {
                    const char* pSpellName;
                    if (!pSpell)
                        pSpellName = DAT_142c59088;
                    else
                        pSpellName = pSpell->GetFullName();
                    ConsoleLog* pLog = DAT_1458e0ae0;
                    const char* pHand = iwhichHand == MagicSystem::CASTING_SOURCE_LEFT_HAND ? DAT_142c4ffc0 : DAT_142c4ffc8;
                    pLog->PrintLine(DAT_142c9ac48, pActor->GetBaseFullName(), pHand, pSpellName);
                }
            }
        }
        else
            bResult = false;
    }
    return bResult;
}
}   // namespace f4m_1404fe600

// @f4 0x1404fe8e0
namespace f4m_1404fe8e0 {
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* FUN_14072a7d0(void* source);
    bool FUN_1404cd5e0(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404fe8e0(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404cd5e0(found, 0, context);
}
}   // namespace f4m_1404fe8e0

// @f4 0x1404fe980
namespace f4m_1404fe980 {
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    uint8_t unk008[0xF8];
    void*   extraList; // 0x100
    uint8_t unk108[0x8];
};

class Actor : public TESObjectREFR
{
public:
    uint8_t unk110[0x1F0];
    void*   currentProcess; // 0x300
};

struct TESPackage
{
    uint8_t unk00[0x24];
    uint8_t procedureType; // 0x24
};

bool        FUN_1404e37d0(const void* paramInfo, const void* scriptData, uint32_t* opcodeOffsetPtr,
                          TESObjectREFR* thisObj, TESObjectREFR* containingObj, void* scriptObj, void* locals, ...);
TESPackage* FUN_140d7f840(Actor* actor);
TESPackage* FUN_14008b6a0(void* extraList);
void        FUN_140717950(TESPackage* package, bool enable);
void        FUN_140e2a770(void* process, int32_t value);

// Execute handler of the "Wait" script command (one Package parameter): when the calling actor is running that
// package, updates it (and for procedure type 2 the actor's process) according to its procedure type.
// src: STRING "Wait" (script command table entry; named after the Fallout 3 / New Vegas command handlers)
bool Cmd_Wait_Execute(const void* paramInfo, const void* scriptData, TESObjectREFR* thisObj, TESObjectREFR* containingObj,
                      void* scriptObj, void* locals, double* result, uint32_t* opcodeOffsetPtr)
{
    TESPackage* package = NULL;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, locals, &package))
        return false;

    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (actor && package)
    {
        if (FUN_140d7f840(actor) == package || FUN_14008b6a0(actor->extraList) == package)
        {
            uint8_t type = package->procedureType;
            if (type == 2)
            {
                FUN_140717950(package, true);
                FUN_140e2a770(actor->currentProcess, 2);
            }
            else if (type == 7 || type == 1)
            {
                FUN_140717950(package, true);
            }
        }
    }
    return true;
}
}   // namespace f4m_1404fe980

// @f4 0x1404fec30
namespace f4m_1404fec30 {
// Builds a temporary reference wrapper (0x68 bytes: the form in the first slot,
// zeroed scratch fields after it) and asks whether the referenced actor is
// swimming; when it is, the reported value at out is set to 1.0.
void FUN_14072a7d0(void* self, void* form);
bool FUN_1404cd6c0(void* self, int32_t unused1, int32_t unused2, float* out);

bool FUN_1404fec30(void* a1, void* a2, void* form, int32_t a4, int32_t a5, int32_t a6, float* out)
{
    if (!form)
        return false;

    uint8_t wrapper[0x68];
    FUN_14072a7d0(wrapper, form);
    return FUN_1404cd6c0(wrapper, 0, 0, out);
}
}   // namespace f4m_1404fec30

// @f4 0x1404fec80
namespace f4m_1404fec80 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: PlayerCharacter (only the fields used here)
struct PlayerCharacter {
    uint8_t pad000[0xb6c];
    uint32_t m_sleepSeconds;            // b6c
    uint8_t padb70[0xbac - 0xb70];
    int32_t m_amountSoldStolen;         // bac
    uint8_t padbb0[0xdfc - 0xbb0];
    uint8_t m_flagsDFC;                 // dfc (bit 5: show quest items)
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

extern PlayerCharacter* DAT_145aa4388;              // the player

// src: string in the executable (console command table: GetPCSleepHours)
bool Cmd_GetPCSleepHours_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = (float)(int32_t)((DAT_145aa4388->m_sleepSeconds + 3599) / 3600);
    return true;
}
}   // namespace f4m_1404fec80

// @f4 0x1404fecc0
namespace f4m_1404fecc0 {
extern void* DAT_145aa4388;

struct ResultData
{
    uint32_t unknown000;
};

bool FUN_1404e37d0(void* object, void* parent, void* target, void* source, void* entry, void* buffer, void* context, ResultData* result);
void FUN_140e99540(void* manager, uint32_t value);

bool FUN_1404fecc0(void* object, void* parent, void* source, void* entry, void* buffer, void* context, void* reserved, void* target)
{
    ResultData result;
    result.unknown000 = 0;
    if (!FUN_1404e37d0(object, parent, target, source, entry, buffer, context, &result))
        return false;
    FUN_140e99540(DAT_145aa4388, result.unknown000);
    return true;
}
}   // namespace f4m_1404fecc0

// @f4 0x1404fed30
namespace f4m_1404fed30 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404cd750(LocalState* state, int mode, int options, uint64_t value);

bool FUN_1404fed30(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404cd750(&state, 0, 0, value);
    return true;
}
}   // namespace f4m_1404fed30

// @f4 0x1404fed70
namespace f4m_1404fed70 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: PlayerCharacter (only the fields used here)
struct PlayerCharacter {
    uint8_t pad000[0xb6c];
    uint32_t m_sleepSeconds;            // b6c
    uint8_t padb70[0xbac - 0xb70];
    int32_t m_amountSoldStolen;         // bac
    uint8_t padbb0[0xdfc - 0xbb0];
    uint8_t m_flagsDFC;                 // dfc (bit 5: show quest items)
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

extern PlayerCharacter* DAT_145aa4388;              // the player

// src: string in the executable (console command table: ModAmountSoldStolen)
bool Cmd_ModAmountSoldStolen_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    int32_t amount = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &amount))
        return false;
    DAT_145aa4388->m_amountSoldStolen += amount;
    return true;
}
}   // namespace f4m_1404fed70

// @f4 0x1404fede0
namespace f4m_1404fede0 {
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
void FUN_1404cd880(void*, unsigned __int64, unsigned int, unsigned __int64);

unsigned char FUN_1404fede0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7)
{
	Localm88 kLocalm88;
	kLocalm88.u0 = 0;
	unsigned char r0 = FUN_1404e37d0(auiArg0, auiArg1, auiArg7, auiArg2, auiArg3, auiArg4, auiArg5, &kLocalm88);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	FUN_14072a7d0(&kLocalm88.k10, auiArg2);
	FUN_1404cd880(&kLocalm88.k10, kLocalm88.u0, 0, auiArg6);
	return 1;
}
}   // namespace f4m_1404fede0

// @f4 0x1404fee80
namespace f4m_1404fee80 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: TESFaction
class TESFaction {
public:
    void FUN_1405a61c0(uint32_t flag, bool set);    // sets or clears a faction flag (4: the player is expelled)
};

// stand-in: the object FUN_1403b3220 runs on
class FactionStateHolder {
public:
    void FUN_1403b3220();               // refreshes after a faction change
};

// stand-in: the singleton at DAT_145aa4388
struct FactionManager {
    uint8_t pad00[0xb8];
    FactionStateHolder* m_b8;           // b8
};

extern FactionManager* DAT_145aa4388;

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetPCExpelled)
bool Cmd_SetPCExpelled_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESFaction* faction = 0;
    int32_t expelled = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &faction, &expelled))
        return false;
    if (faction) {
        if (expelled) {
            faction->FUN_1405a61c0(4, true);
            FactionStateHolder* holder = DAT_145aa4388->m_b8;
            if (holder) {
                holder->FUN_1403b3220();
                return true;
            }
        } else {
            faction->FUN_1405a61c0(4, false);
        }
    }
    return true;
}
}   // namespace f4m_1404fee80

// @f4 0x1404fef30
namespace f4m_1404fef30 {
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
void FUN_1404cd8f0(void*, unsigned __int64, unsigned int, unsigned __int64);

unsigned char FUN_1404fef30(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7)
{
	Localm88 kLocalm88;
	kLocalm88.u0 = 0;
	unsigned char r0 = FUN_1404e37d0(auiArg0, auiArg1, auiArg7, auiArg2, auiArg3, auiArg4, auiArg5, &kLocalm88);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	FUN_14072a7d0(&kLocalm88.k10, auiArg2);
	FUN_1404cd8f0(&kLocalm88.k10, kLocalm88.u0, 0, auiArg6);
	return 1;
}
}   // namespace f4m_1404fef30

// @f4 0x1404fefd0
namespace f4m_1404fefd0 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// stand-in: TESFaction
class TESFaction {
public:
    void FUN_1405a61c0(uint32_t flag, bool set);    // sets or clears a faction flag
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetPCFactionMurder)
bool Cmd_SetPCFactionMurder_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESFaction* faction = 0;
    int32_t murder = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &faction,
            &murder))
        return false;
    if (faction) {
        if (murder)
            faction->FUN_1405a61c0(0x20, true);
        else
            faction->FUN_1405a61c0(0x20, false);
    }
    return true;
}
}   // namespace f4m_1404fefd0
