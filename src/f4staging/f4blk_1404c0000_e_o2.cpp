// src/f4staging/f4blk_1404c0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "TESObjectREFR.h"

// @f4 0x1404ce060
namespace f4m_1404ce060 {
class Actor;

// stand-in: MagicItem
class MagicItem {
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
    virtual void vf1C0(); virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8();
    virtual void vf1E0(); virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8();
    virtual void vf200(); virtual void vf208(); virtual void vf210(); virtual void vf218();
    virtual void vf220(); virtual void vf228(); virtual void vf230(); virtual void vf238();
    virtual void vf240(); virtual void vf248(); virtual void vf250(); virtual void vf258();
    virtual void vf260(); virtual void vf268(); virtual void vf270(); virtual void vf278();
    virtual void vf280(); virtual void vf288(); virtual void vf290(); virtual void vf298();
    virtual void vf2A0(); virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8();
    virtual void vf2C0(); virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8();
    virtual void vf2E0(); virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8();
    virtual void vf300(); virtual void vf308(); virtual void vf310(); virtual void vf318();
    virtual void vf320(); virtual void vf328(); virtual void vf330(); virtual void vf338();
    virtual void vf340();
    virtual int32_t GetCastingType() const;
};

// stand-in: MagicCaster (casts the spell of one hand or the voice)
struct MagicCaster {
    uint8_t pad00[0x28];
    MagicItem* m_currentSpell;          // 28
};

// stand-in: TESObjectREFR
class TESObjectREFR {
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
    virtual void vf1C0(); virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8();
    virtual void vf1E0(); virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8();
    virtual void vf200(); virtual void vf208(); virtual void vf210(); virtual void vf218();
    virtual void vf220(); virtual void vf228(); virtual void vf230(); virtual void vf238();
    virtual void vf240(); virtual void vf248(); virtual void vf250(); virtual void vf258();
    virtual void vf260(); virtual void vf268(); virtual void vf270(); virtual void vf278();
    virtual void vf280(); virtual void vf288(); virtual void vf290(); virtual void vf298();
    virtual void vf2A0(); virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8();
    virtual void vf2C0(); virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8();
    virtual void vf2E0(); virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8();
    virtual void vf300(); virtual void vf308(); virtual void vf310(); virtual void vf318();
    virtual void vf320(); virtual void vf328(); virtual void vf330(); virtual void vf338();
    virtual void vf340(); virtual void vf348(); virtual void vf350(); virtual void vf358();
    virtual void vf360(); virtual void vf368(); virtual void vf370(); virtual void vf378();
    virtual void vf380(); virtual void vf388(); virtual void vf390(); virtual void vf398();
    virtual void vf3A0(); virtual void vf3A8(); virtual void vf3B0(); virtual void vf3B8();
    virtual void vf3C0(); virtual void vf3C8(); virtual void vf3D0(); virtual void vf3D8();
    virtual MagicCaster* GetMagicCaster(int32_t source);

    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad20[0x3e8 - 0x20];
    MagicItem* m_selectedSpells[4];     // 3e8 (left, right, other, instant)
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

// src: string in the executable (console command table: GetCurrentCastingType, condition function)
bool Cmd_GetCurrentCastingType_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    const int32_t source = (int32_t)(intptr_t)param1;
    result = 0;
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    MagicItem* spell = 0;
    if (actor) {
        spell = actor->GetMagicCaster(source)->m_currentSpell;
        if (!spell)
            spell = actor->m_selectedSpells[source];
    }
    if (source < 0 || source > 3 || !spell)
        return false;
    result = (float)spell->GetCastingType();
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetCurrentCastingType>> %0.2f", result);
    return true;
}
}   // namespace f4m_1404ce060

// @f4 0x1404ce140
namespace f4m_1404ce140 {
// stand-in: MagicItem (only the delivery getter is used here)
class MagicItem {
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
    virtual void vf1c8();
    virtual void vf1d0();
    virtual void vf1d8();
    virtual void vf1e0();
    virtual void vf1e8();
    virtual void vf1f0();
    virtual void vf1f8();
    virtual void vf200();
    virtual void vf208();
    virtual void vf210();
    virtual void vf218();
    virtual void vf220();
    virtual void vf228();
    virtual void vf230();
    virtual void vf238();
    virtual void vf240();
    virtual void vf248();
    virtual void vf250();
    virtual void vf258();
    virtual void vf260();
    virtual void vf268();
    virtual void vf270();
    virtual void vf278();
    virtual void vf280();
    virtual void vf288();
    virtual void vf290();
    virtual void vf298();
    virtual void vf2a0();
    virtual void vf2a8();
    virtual void vf2b0();
    virtual void vf2b8();
    virtual void vf2c0();
    virtual void vf2c8();
    virtual void vf2d0();
    virtual void vf2d8();
    virtual void vf2e0();
    virtual void vf2e8();
    virtual void vf2f0();
    virtual void vf2f8();
    virtual void vf300();
    virtual void vf308();
    virtual void vf310();
    virtual void vf318();
    virtual void vf320();
    virtual void vf328();
    virtual void vf330();
    virtual void vf338();
    virtual void vf340();
    virtual void vf348();
    virtual void vf350();
    virtual int32_t vf358();            // 358 the delivery type
};

class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x3e8 - 0x1b];
    MagicItem* m_selectedSpells[4];     // 3e8 the spell selected for each casting source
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

// src: string in the executable (console command table: GetCurrentDeliveryType, condition function)
bool Cmd_GetCurrentDeliveryType_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = 0;
    if (params.m_actionRef)
        actor = params.m_actionRef->AsActor();
    const int32_t source = (int32_t)(intptr_t)param1;
    if ((uint32_t)source > 3 || !actor)
        return false;
    MagicItem* spell = actor->m_selectedSpells[source];
    if (!spell)
        return false;
    result = (float)spell->vf358();
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetCurrentDeliveryType>> %0.2f", result);
    return true;
}
}   // namespace f4m_1404ce140

// @f4 0x1404ce1e0
namespace f4m_1404ce1e0 {
class Actor;
class MagicItem;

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

    uint8_t pad20[0x3e8 - 0x20];
    MagicItem* m_selectedSpells[4];          // 3e8 (left, right, voice, instant)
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

// src: string in the executable (console command table: IsCurrentSpell, condition function)
bool Cmd_IsCurrentSpell_Eval(ConditionCheckParams& params, int32_t slot, MagicItem* spell, float& result)
{
    result = 0;
    Actor* actor = 0;
    if (params.m_actionRef)
        actor = params.m_actionRef->AsActor();
    if (slot >= 0 && slot <= 3 && actor && actor->m_selectedSpells[slot] == spell)
        result = 1.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsCurrentSpell>> %0.2f", result);
    return true;
}
}   // namespace f4m_1404ce1e0

// @f4 0x1404ce270
namespace f4m_1404ce270 {
class BGSKeyword;
class TBO_InstanceData;

// stand-in: BGSKeywordForm (the keyword list component of a form)
class BGSKeywordForm {
public:
    virtual void Unk_00();
    virtual bool HasKeyword(BGSKeyword* keyword, TBO_InstanceData* data) const;
};

// stand-in: MagicItem
class MagicItem {
public:
    uint8_t pad00[0x80];
    BGSKeywordForm m_keywordForm;       // 80
};

class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x3e8 - 0x1b];
    MagicItem* m_selectedSpells[4];     // 3e8 the spell selected for each casting source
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

// src: string in the executable (console command table: SpellHasKeyword, condition function)
bool Cmd_SpellHasKeyword_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        BGSKeyword* keyword = (BGSKeyword*)param2;
        if (actor && keyword) {
            MagicItem* spell = actor->m_selectedSpells[(int32_t)(intptr_t)param1];
            if (spell && spell->m_keywordForm.HasKeyword(keyword, 0))
                result = 1.0f;
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("CurrentSpellHasKeyword >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404ce270

// @f4 0x1404ce320
namespace f4m_1404ce320 {
class Actor;
class TESQuest;
struct BGSStoryEvent;
class BGSPackageDataList;
namespace BGSMod { namespace Template {
    class Item;
}}

// The parameters every condition function receives (Shared/TESForms/Gameplay/TESConditionFunctions.cpp); the layout is the
// 2019 PDB's. Not in include/ yet.
struct ConditionCheckParams
{
    TESObjectREFR* pActionRef;   // 0x00
    TESObjectREFR* pTargetRef;   // 0x08
    const TESQuest* pScopeQuest;   // 0x10
    const BGSStoryEvent* pScopeEvent;   // 0x18
    Actor* pScopeActor;   // 0x20
    const BGSPackageDataList* pRunningPackageData;   // 0x28
    BGSMod::Template::Item* pObjectTemplateItem;   // 0x30
    const TESForm* pExtraForms[5];   // 0x38
    unsigned int uiExtraFormCount;   // 0x60
    bool bOutDispFailure;   // 0x64
};

// The script form (Shared/TESForms/Gameplay/Script.h): TESForm at +0, size 0x80; the condition functions of
// TESConditionFunctions.cpp are its static members. Not in include/ yet.
class Script : public TESForm
{
public:
    unsigned char unk20[0x60];   // 0x20: no member facts for the script's own data

    static bool GetCannibalConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

// The player's class. The shared headers carry TESForm's slots only (TESObjectREFR and Actor have no vtable there yet), so
// the slots are laid out by number from the executable's PlayerCharacter vtable; slot 223 is the query this function reads
// (PlayerCharacter's override tests the actor's flags and the current package's type; Actor's returns false).
class PlayerCharacter
{
public:
    virtual void unresolved_vfunc_0();   // slot 0 (+0x0)
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();   // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();   // slot 7 (+0x38)
    virtual void unresolved_vfunc_8();   // slot 8 (+0x40)
    virtual void unresolved_vfunc_9();   // slot 9 (+0x48)
    virtual void unresolved_vfunc_10();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_12();   // slot 12 (+0x60)
    virtual void unresolved_vfunc_13();   // slot 13 (+0x68)
    virtual void unresolved_vfunc_14();   // slot 14 (+0x70)
    virtual void unresolved_vfunc_15();   // slot 15 (+0x78)
    virtual void unresolved_vfunc_16();   // slot 16 (+0x80)
    virtual void unresolved_vfunc_17();   // slot 17 (+0x88)
    virtual void unresolved_vfunc_18();   // slot 18 (+0x90)
    virtual void unresolved_vfunc_19();   // slot 19 (+0x98)
    virtual void unresolved_vfunc_20();   // slot 20 (+0xa0)
    virtual void unresolved_vfunc_21();   // slot 21 (+0xa8)
    virtual void unresolved_vfunc_22();   // slot 22 (+0xb0)
    virtual void unresolved_vfunc_23();   // slot 23 (+0xb8)
    virtual void unresolved_vfunc_24();   // slot 24 (+0xc0)
    virtual void unresolved_vfunc_25();   // slot 25 (+0xc8)
    virtual void unresolved_vfunc_26();   // slot 26 (+0xd0)
    virtual void unresolved_vfunc_27();   // slot 27 (+0xd8)
    virtual void unresolved_vfunc_28();   // slot 28 (+0xe0)
    virtual void unresolved_vfunc_29();   // slot 29 (+0xe8)
    virtual void unresolved_vfunc_30();   // slot 30 (+0xf0)
    virtual void unresolved_vfunc_31();   // slot 31 (+0xf8)
    virtual void unresolved_vfunc_32();   // slot 32 (+0x100)
    virtual void unresolved_vfunc_33();   // slot 33 (+0x108)
    virtual void unresolved_vfunc_34();   // slot 34 (+0x110)
    virtual void unresolved_vfunc_35();   // slot 35 (+0x118)
    virtual void unresolved_vfunc_36();   // slot 36 (+0x120)
    virtual void unresolved_vfunc_37();   // slot 37 (+0x128)
    virtual void unresolved_vfunc_38();   // slot 38 (+0x130)
    virtual void unresolved_vfunc_39();   // slot 39 (+0x138)
    virtual void unresolved_vfunc_40();   // slot 40 (+0x140)
    virtual void unresolved_vfunc_41();   // slot 41 (+0x148)
    virtual void unresolved_vfunc_42();   // slot 42 (+0x150)
    virtual void unresolved_vfunc_43();   // slot 43 (+0x158)
    virtual void unresolved_vfunc_44();   // slot 44 (+0x160)
    virtual void unresolved_vfunc_45();   // slot 45 (+0x168)
    virtual void unresolved_vfunc_46();   // slot 46 (+0x170)
    virtual void unresolved_vfunc_47();   // slot 47 (+0x178)
    virtual void unresolved_vfunc_48();   // slot 48 (+0x180)
    virtual void unresolved_vfunc_49();   // slot 49 (+0x188)
    virtual void unresolved_vfunc_50();   // slot 50 (+0x190)
    virtual void unresolved_vfunc_51();   // slot 51 (+0x198)
    virtual void unresolved_vfunc_52();   // slot 52 (+0x1a0)
    virtual void unresolved_vfunc_53();   // slot 53 (+0x1a8)
    virtual void unresolved_vfunc_54();   // slot 54 (+0x1b0)
    virtual void unresolved_vfunc_55();   // slot 55 (+0x1b8)
    virtual void unresolved_vfunc_56();   // slot 56 (+0x1c0)
    virtual void unresolved_vfunc_57();   // slot 57 (+0x1c8)
    virtual void unresolved_vfunc_58();   // slot 58 (+0x1d0)
    virtual void unresolved_vfunc_59();   // slot 59 (+0x1d8)
    virtual void unresolved_vfunc_60();   // slot 60 (+0x1e0)
    virtual void unresolved_vfunc_61();   // slot 61 (+0x1e8)
    virtual void unresolved_vfunc_62();   // slot 62 (+0x1f0)
    virtual void unresolved_vfunc_63();   // slot 63 (+0x1f8)
    virtual void unresolved_vfunc_64();   // slot 64 (+0x200)
    virtual void unresolved_vfunc_65();   // slot 65 (+0x208)
    virtual void unresolved_vfunc_66();   // slot 66 (+0x210)
    virtual void unresolved_vfunc_67();   // slot 67 (+0x218)
    virtual void unresolved_vfunc_68();   // slot 68 (+0x220)
    virtual void unresolved_vfunc_69();   // slot 69 (+0x228)
    virtual void unresolved_vfunc_70();   // slot 70 (+0x230)
    virtual void unresolved_vfunc_71();   // slot 71 (+0x238)
    virtual void unresolved_vfunc_72();   // slot 72 (+0x240)
    virtual void unresolved_vfunc_73();   // slot 73 (+0x248)
    virtual void unresolved_vfunc_74();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258)
    virtual void unresolved_vfunc_76();   // slot 76 (+0x260)
    virtual void unresolved_vfunc_77();   // slot 77 (+0x268)
    virtual void unresolved_vfunc_78();   // slot 78 (+0x270)
    virtual void unresolved_vfunc_79();   // slot 79 (+0x278)
    virtual void unresolved_vfunc_80();   // slot 80 (+0x280)
    virtual void unresolved_vfunc_81();   // slot 81 (+0x288)
    virtual void unresolved_vfunc_82();   // slot 82 (+0x290)
    virtual void unresolved_vfunc_83();   // slot 83 (+0x298)
    virtual void unresolved_vfunc_84();   // slot 84 (+0x2a0)
    virtual void unresolved_vfunc_85();   // slot 85 (+0x2a8)
    virtual void unresolved_vfunc_86();   // slot 86 (+0x2b0)
    virtual void unresolved_vfunc_87();   // slot 87 (+0x2b8)
    virtual void unresolved_vfunc_88();   // slot 88 (+0x2c0)
    virtual void unresolved_vfunc_89();   // slot 89 (+0x2c8)
    virtual void unresolved_vfunc_90();   // slot 90 (+0x2d0)
    virtual void unresolved_vfunc_91();   // slot 91 (+0x2d8)
    virtual void unresolved_vfunc_92();   // slot 92 (+0x2e0)
    virtual void unresolved_vfunc_93();   // slot 93 (+0x2e8)
    virtual void unresolved_vfunc_94();   // slot 94 (+0x2f0)
    virtual void unresolved_vfunc_95();   // slot 95 (+0x2f8)
    virtual void unresolved_vfunc_96();   // slot 96 (+0x300)
    virtual void unresolved_vfunc_97();   // slot 97 (+0x308)
    virtual void unresolved_vfunc_98();   // slot 98 (+0x310)
    virtual void unresolved_vfunc_99();   // slot 99 (+0x318)
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320)
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328)
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330)
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338)
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340)
    virtual void unresolved_vfunc_105();   // slot 105 (+0x348)
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350)
    virtual void unresolved_vfunc_107();   // slot 107 (+0x358)
    virtual void unresolved_vfunc_108();   // slot 108 (+0x360)
    virtual void unresolved_vfunc_109();   // slot 109 (+0x368)
    virtual void unresolved_vfunc_110();   // slot 110 (+0x370)
    virtual void unresolved_vfunc_111();   // slot 111 (+0x378)
    virtual void unresolved_vfunc_112();   // slot 112 (+0x380)
    virtual void unresolved_vfunc_113();   // slot 113 (+0x388)
    virtual void unresolved_vfunc_114();   // slot 114 (+0x390)
    virtual void unresolved_vfunc_115();   // slot 115 (+0x398)
    virtual void unresolved_vfunc_116();   // slot 116 (+0x3a0)
    virtual void unresolved_vfunc_117();   // slot 117 (+0x3a8)
    virtual void unresolved_vfunc_118();   // slot 118 (+0x3b0)
    virtual void unresolved_vfunc_119();   // slot 119 (+0x3b8)
    virtual void unresolved_vfunc_120();   // slot 120 (+0x3c0)
    virtual void unresolved_vfunc_121();   // slot 121 (+0x3c8)
    virtual void unresolved_vfunc_122();   // slot 122 (+0x3d0)
    virtual void unresolved_vfunc_123();   // slot 123 (+0x3d8)
    virtual void unresolved_vfunc_124();   // slot 124 (+0x3e0)
    virtual void unresolved_vfunc_125();   // slot 125 (+0x3e8)
    virtual void unresolved_vfunc_126();   // slot 126 (+0x3f0)
    virtual void unresolved_vfunc_127();   // slot 127 (+0x3f8)
    virtual void unresolved_vfunc_128();   // slot 128 (+0x400)
    virtual void unresolved_vfunc_129();   // slot 129 (+0x408)
    virtual void unresolved_vfunc_130();   // slot 130 (+0x410)
    virtual void unresolved_vfunc_131();   // slot 131 (+0x418)
    virtual void unresolved_vfunc_132();   // slot 132 (+0x420)
    virtual void unresolved_vfunc_133();   // slot 133 (+0x428)
    virtual void unresolved_vfunc_134();   // slot 134 (+0x430)
    virtual void unresolved_vfunc_135();   // slot 135 (+0x438)
    virtual void unresolved_vfunc_136();   // slot 136 (+0x440)
    virtual void unresolved_vfunc_137();   // slot 137 (+0x448)
    virtual void unresolved_vfunc_138();   // slot 138 (+0x450)
    virtual void unresolved_vfunc_139();   // slot 139 (+0x458)
    virtual void unresolved_vfunc_140();   // slot 140 (+0x460)
    virtual void unresolved_vfunc_141();   // slot 141 (+0x468)
    virtual void unresolved_vfunc_142();   // slot 142 (+0x470)
    virtual void unresolved_vfunc_143();   // slot 143 (+0x478)
    virtual void unresolved_vfunc_144();   // slot 144 (+0x480)
    virtual void unresolved_vfunc_145();   // slot 145 (+0x488)
    virtual void unresolved_vfunc_146();   // slot 146 (+0x490)
    virtual void unresolved_vfunc_147();   // slot 147 (+0x498)
    virtual void unresolved_vfunc_148();   // slot 148 (+0x4a0)
    virtual void unresolved_vfunc_149();   // slot 149 (+0x4a8)
    virtual void unresolved_vfunc_150();   // slot 150 (+0x4b0)
    virtual void unresolved_vfunc_151();   // slot 151 (+0x4b8)
    virtual void unresolved_vfunc_152();   // slot 152 (+0x4c0)
    virtual void unresolved_vfunc_153();   // slot 153 (+0x4c8)
    virtual void unresolved_vfunc_154();   // slot 154 (+0x4d0)
    virtual void unresolved_vfunc_155();   // slot 155 (+0x4d8)
    virtual void unresolved_vfunc_156();   // slot 156 (+0x4e0)
    virtual void unresolved_vfunc_157();   // slot 157 (+0x4e8)
    virtual void unresolved_vfunc_158();   // slot 158 (+0x4f0)
    virtual void unresolved_vfunc_159();   // slot 159 (+0x4f8)
    virtual void unresolved_vfunc_160();   // slot 160 (+0x500)
    virtual void unresolved_vfunc_161();   // slot 161 (+0x508)
    virtual void unresolved_vfunc_162();   // slot 162 (+0x510)
    virtual void unresolved_vfunc_163();   // slot 163 (+0x518)
    virtual void unresolved_vfunc_164();   // slot 164 (+0x520)
    virtual void unresolved_vfunc_165();   // slot 165 (+0x528)
    virtual void unresolved_vfunc_166();   // slot 166 (+0x530)
    virtual void unresolved_vfunc_167();   // slot 167 (+0x538)
    virtual void unresolved_vfunc_168();   // slot 168 (+0x540)
    virtual void unresolved_vfunc_169();   // slot 169 (+0x548)
    virtual void unresolved_vfunc_170();   // slot 170 (+0x550)
    virtual void unresolved_vfunc_171();   // slot 171 (+0x558)
    virtual void unresolved_vfunc_172();   // slot 172 (+0x560)
    virtual void unresolved_vfunc_173();   // slot 173 (+0x568)
    virtual void unresolved_vfunc_174();   // slot 174 (+0x570)
    virtual void unresolved_vfunc_175();   // slot 175 (+0x578)
    virtual void unresolved_vfunc_176();   // slot 176 (+0x580)
    virtual void unresolved_vfunc_177();   // slot 177 (+0x588)
    virtual void unresolved_vfunc_178();   // slot 178 (+0x590)
    virtual void unresolved_vfunc_179();   // slot 179 (+0x598)
    virtual void unresolved_vfunc_180();   // slot 180 (+0x5a0)
    virtual void unresolved_vfunc_181();   // slot 181 (+0x5a8)
    virtual void unresolved_vfunc_182();   // slot 182 (+0x5b0)
    virtual void unresolved_vfunc_183();   // slot 183 (+0x5b8)
    virtual void unresolved_vfunc_184();   // slot 184 (+0x5c0)
    virtual void unresolved_vfunc_185();   // slot 185 (+0x5c8)
    virtual void unresolved_vfunc_186();   // slot 186 (+0x5d0)
    virtual void unresolved_vfunc_187();   // slot 187 (+0x5d8)
    virtual void unresolved_vfunc_188();   // slot 188 (+0x5e0)
    virtual void unresolved_vfunc_189();   // slot 189 (+0x5e8)
    virtual void unresolved_vfunc_190();   // slot 190 (+0x5f0)
    virtual void unresolved_vfunc_191();   // slot 191 (+0x5f8)
    virtual void unresolved_vfunc_192();   // slot 192 (+0x600)
    virtual void unresolved_vfunc_193();   // slot 193 (+0x608)
    virtual void unresolved_vfunc_194();   // slot 194 (+0x610)
    virtual void unresolved_vfunc_195();   // slot 195 (+0x618)
    virtual void unresolved_vfunc_196();   // slot 196 (+0x620)
    virtual void unresolved_vfunc_197();   // slot 197 (+0x628)
    virtual void unresolved_vfunc_198();   // slot 198 (+0x630)
    virtual void unresolved_vfunc_199();   // slot 199 (+0x638)
    virtual void unresolved_vfunc_200();   // slot 200 (+0x640)
    virtual void unresolved_vfunc_201();   // slot 201 (+0x648)
    virtual void unresolved_vfunc_202();   // slot 202 (+0x650)
    virtual void unresolved_vfunc_203();   // slot 203 (+0x658)
    virtual void unresolved_vfunc_204();   // slot 204 (+0x660)
    virtual void unresolved_vfunc_205();   // slot 205 (+0x668)
    virtual void unresolved_vfunc_206();   // slot 206 (+0x670)
    virtual void unresolved_vfunc_207();   // slot 207 (+0x678)
    virtual void unresolved_vfunc_208();   // slot 208 (+0x680)
    virtual void unresolved_vfunc_209();   // slot 209 (+0x688)
    virtual void unresolved_vfunc_210();   // slot 210 (+0x690)
    virtual void unresolved_vfunc_211();   // slot 211 (+0x698)
    virtual void unresolved_vfunc_212();   // slot 212 (+0x6a0)
    virtual void unresolved_vfunc_213();   // slot 213 (+0x6a8)
    virtual void unresolved_vfunc_214();   // slot 214 (+0x6b0)
    virtual void unresolved_vfunc_215();   // slot 215 (+0x6b8)
    virtual void unresolved_vfunc_216();   // slot 216 (+0x6c0)
    virtual void unresolved_vfunc_217();   // slot 217 (+0x6c8)
    virtual void unresolved_vfunc_218();   // slot 218 (+0x6d0)
    virtual void unresolved_vfunc_219();   // slot 219 (+0x6d8)
    virtual void unresolved_vfunc_220();   // slot 220 (+0x6e0)
    virtual void unresolved_vfunc_221();   // slot 221 (+0x6e8)
    virtual void unresolved_vfunc_222();   // slot 222 (+0x6f0)
    virtual bool IsInCannibalAction();   // slot 223 (+0x6f8)
};

// The intrusive-ref-counted smart pointer to the player (bssystem/bstsmartpointer.h), as the game's global holds it: the
// data handler releases it when it clears its data. The shared headers have only the ExtraDataList specialization so far.
class BSTSmartPointerPlayerCharacter
{
public:
    PlayerCharacter& operator*() const { return *pPtr; }
    PlayerCharacter* operator->() const { return pPtr; }

    PlayerCharacter* pPtr;   // 0x00
};

extern BSTSmartPointerPlayerCharacter DAT_145aa4388;   // the player

// The console log (ConsoleLog.cpp): its instance and the line printer the condition functions report through. Not in include/ yet.
class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;   // ConsoleLog::pinstanceS

// The thread's "log this" flag the debug messages test before they print.
extern __declspec(thread) bool DAT_146a8c830;

// src: PC_PDB_2019 0x1404ce320
bool Script::GetCannibalConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    if (arData.pActionRef == reinterpret_cast<TESObjectREFR*>(&*DAT_145aa4388))
    {
        afReturnValue = static_cast<float>(DAT_145aa4388->IsInCannibalAction());
    }

    if (DAT_146a8c830)
    {
        DAT_1458e0ae0->PrintLine("Player is in Cannibal action >> %0.2f", static_cast<double>(afReturnValue));
    }

    return true;
}
}   // namespace f4m_1404ce320

// @f4 0x1404ce3b0
namespace f4m_1404ce3b0 {
// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    TESForm* AsClass() { return m_formType == 0xd ? this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: PlayerCharacter
class PlayerCharacter {
public:
    TESForm* FUN_140ead9c0();           // the player's default class
};

extern PlayerCharacter* DAT_145aa4388;  // the player

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams;

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetIsClassDefault, condition function)
bool Cmd_GetIsClassDefault_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    TESForm* defaultClass = DAT_145aa4388->FUN_140ead9c0();
    TESForm* cls = param1 ? ((TESForm*)param1)->AsClass() : 0;
    if (defaultClass == cls)
        result = 1.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetIsClass >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404ce3b0

// @f4 0x1404ce450
namespace f4m_1404ce450 {
// src: reasoned - clears the output integer and reports success.
bool ClearOutputAndSucceed(const void*, const void*, const void*, unsigned int* output)
{
    *output = 0;
    return true;
}
}   // namespace f4m_1404ce450

// @f4 0x1404ce460
namespace f4m_1404ce460 {
// src: string in the executable ("GetGhost >> %0.2f"): the GetGhost condition function.
// Sets the result to 1 when the subject is an actor that is a ghost, and echoes it when condition output is on.

struct TESForm
{
    char pad00[0x1a];
    uint8_t formType;      // 1a
};

class Actor;

bool FUN_140d73f50(Actor* actor);                        // the actor's ghost test
void FUN_141262e90(void* console, const char* format, ...);   // console print
extern void* DAT_1458e0ae0;                              // console
extern __declspec(thread) bool DAT_146a8c830;            // condition output on for this thread

const uint8_t kFormType_ACHR = 0x41;

bool GetGhost(TESForm** subject, void* param1, void* param2, float* result)
{
    *result = 0.0f;
    if (*subject)
    {
        TESForm* form = *subject;
        Actor* actor = form->formType == kFormType_ACHR ? (Actor*)form : NULL;
        if (actor && FUN_140d73f50(actor))
            *result = 1.0f;
    }
    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "GetGhost >> %0.2f", *result);
    return true;
}
}   // namespace f4m_1404ce460

// @f4 0x1404cea30
namespace f4m_1404cea30 {
// stand-in: Calendar (the game time)
class Calendar {
public:
    float FUN_140d1dae0();              // the current hour of the day
};

extern Calendar* DAT_1458d0ac0;         // the calendar singleton

bool FUN_140d1de20(uint32_t span, float hour);      // whether an hour lies in a time span (0 sunrise ... 8 any day)

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams;

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsTimeSpanSunrise, condition function)
bool Cmd_IsTimeSpanSunrise_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = FUN_140d1de20(0, DAT_1458d0ac0->FUN_140d1dae0()) ? 1.0f : 0.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsTimeSpanSunrise: %0.f", result);
    return true;
}
}   // namespace f4m_1404cea30

// @f4 0x1404ceab0
namespace f4m_1404ceab0 {
// stand-in: Calendar (the game time)
class Calendar {
public:
    float FUN_140d1dae0();              // the current hour of the day
};

extern Calendar* DAT_1458d0ac0;         // the calendar singleton

bool FUN_140d1de20(uint32_t span, float hour);      // whether an hour lies in a time span (0 sunrise ... 8 any day)

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams;

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsTimeSpanMorning, condition function)
bool Cmd_IsTimeSpanMorning_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = FUN_140d1de20(1, DAT_1458d0ac0->FUN_140d1dae0()) ? 1.0f : 0.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsTimeSpanMorning: %0.f", result);
    return true;
}
}   // namespace f4m_1404ceab0

// @f4 0x1404ceb30
namespace f4m_1404ceb30 {
// stand-in: Calendar (the game time)
class Calendar {
public:
    float FUN_140d1dae0();              // the current hour of the day
};

extern Calendar* DAT_1458d0ac0;         // the calendar singleton

bool FUN_140d1de20(uint32_t span, float hour);      // whether an hour lies in a time span (0 sunrise ... 8 any day)

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams;

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsTimeSpanAfternoon, condition function)
bool Cmd_IsTimeSpanAfternoon_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = FUN_140d1de20(2, DAT_1458d0ac0->FUN_140d1dae0()) ? 1.0f : 0.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsTimeSpanAfternoon: %0.f", result);
    return true;
}
}   // namespace f4m_1404ceb30

// @f4 0x1404cebb0
namespace f4m_1404cebb0 {
// stand-in: Calendar (the game time)
class Calendar {
public:
    float FUN_140d1dae0();              // the current hour of the day
};

extern Calendar* DAT_1458d0ac0;         // the calendar singleton

bool FUN_140d1de20(uint32_t span, float hour);      // whether an hour lies in a time span (0 sunrise ... 8 any day)

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams;

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsTimeSpanEvening, condition function)
bool Cmd_IsTimeSpanEvening_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = FUN_140d1de20(3, DAT_1458d0ac0->FUN_140d1dae0()) ? 1.0f : 0.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsTimeSpanEvening: %0.f", result);
    return true;
}
}   // namespace f4m_1404cebb0

// @f4 0x1404cec30
namespace f4m_1404cec30 {
// stand-in: Calendar (the game time)
class Calendar {
public:
    float FUN_140d1dae0();              // the current hour of the day
};

extern Calendar* DAT_1458d0ac0;         // the calendar singleton

bool FUN_140d1de20(uint32_t span, float hour);      // whether an hour lies in a time span (0 sunrise ... 8 any day)

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams;

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsTimeSpanSunset, condition function)
bool Cmd_IsTimeSpanSunset_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = FUN_140d1de20(4, DAT_1458d0ac0->FUN_140d1dae0()) ? 1.0f : 0.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsTimeSpanSunset: %0.f", result);
    return true;
}
}   // namespace f4m_1404cec30

// @f4 0x1404cecb0
namespace f4m_1404cecb0 {
// stand-in: Calendar (the game time)
class Calendar {
public:
    float FUN_140d1dae0();              // the current hour of the day
};

extern Calendar* DAT_1458d0ac0;         // the calendar singleton

bool FUN_140d1de20(uint32_t span, float hour);      // whether an hour lies in a time span (0 sunrise ... 8 any day)

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams;

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsTimeSpanNight, condition function)
bool Cmd_IsTimeSpanNight_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = FUN_140d1de20(5, DAT_1458d0ac0->FUN_140d1dae0()) ? 1.0f : 0.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsTimeSpanNight: %0.f", result);
    return true;
}
}   // namespace f4m_1404cecb0

// @f4 0x1404ced30
namespace f4m_1404ced30 {
extern "C" void* DAT_1458d0ac0;
extern "C" void* DAT_1458e0ae0;
extern "C" float DAT_142c48d60;
extern "C" __declspec(thread) uint8_t DAT_146a8c830;

extern "C" float FUN_140d1dae0(void* global);
extern "C" bool FUN_140d1de20(int32_t index, float time);
extern "C" void FUN_141262e90(void* logger, const char* format, ...);

// Reports whether the current time span is midnight.
extern "C" bool FUN_1404ced30(int32_t unused0, int32_t unused1, int32_t unused2, float* out)
{
    float value = FUN_140d1dae0(DAT_1458d0ac0);
    float result = FUN_140d1de20(6, value) ? 1.0f : 0.0f;
    *out = result;
    if (DAT_146a8c830 != 0)
        FUN_141262e90(DAT_1458e0ae0, "IsTimeSpanMidnight: %0.f", result);
    return true;
}
}   // namespace f4m_1404ced30

// @f4 0x1404cedb0
namespace f4m_1404cedb0 {
// stand-in: Calendar (the game time)
class Calendar {
public:
    float FUN_140d1dae0();              // the current hour of the day
};

extern Calendar* DAT_1458d0ac0;         // the calendar singleton

bool FUN_140d1de20(uint32_t span, float hour);      // whether an hour lies in a time span (0 sunrise ... 8 any day)

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams;

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsTimeSpanAnyDay, condition function)
bool Cmd_IsTimeSpanAnyDay_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = FUN_140d1de20(8, DAT_1458d0ac0->FUN_140d1dae0()) ? 1.0f : 0.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsTimeSpanDayAny: %0.f", result);
    return true;
}
}   // namespace f4m_1404cedb0

// @f4 0x1404cee30
namespace f4m_1404cee30 {
struct GameClock;
struct ScriptLogger;

extern GameClock* DAT_1458d0ac0;
extern ScriptLogger* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;

float FUN_140d1dae0(GameClock* clock);
bool FUN_140d1de20(uint32_t period, float time);
void FUN_141262e90(ScriptLogger* logger, const char* format, ...);

bool FUN_1404cee30(void*, void*, void*, float* result)
{
    const float time = FUN_140d1dae0(DAT_1458d0ac0);
    const float isNight = FUN_140d1de20(9, time) ? 1.0f : 0.0f;
    *result = isNight;
    if (DAT_146a8c830)
    {
        FUN_141262e90(DAT_1458e0ae0, "IsTimeSpanNightAny: %0.f", isNight);
    }
    return true;
}
}   // namespace f4m_1404cee30

// @f4 0x1404ceeb0
namespace f4m_1404ceeb0 {
// src: RTTI (class key)
struct ConditionCheckParams;

// Console and condition functions.  src: RTTI
class Script {
public:
    static bool IsHorseStolenConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);
};

// A condition that always evaluates to 0.  src: modding community (Buffout 4 PDB)
bool Script::IsHorseStolenConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0.0f;
    return true;
}
}   // namespace f4m_1404ceeb0
