// src/f4staging/f4blk_1404c0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1404cf2e0
namespace f4m_1404cf2e0 {
class Actor;
class ExtraDataList;

// stand-in: TESObjectREFR (only the form type and the extra data are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0x100 - 0x1b];
    ExtraDataList* m_extraList;         // 100
};

// stand-in: Actor
class Actor : public TESObjectREFR {
};

uint32_t CountRecentFriendHits(const ExtraDataList* extra);
const char* FUN_1401599b0(TESObjectREFR* ref);     // the name of a reference for console output

extern TESObjectREFR* DAT_145aa4388;    // the player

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

// src: string in the executable (console command table: GetFriendHit, condition function)
bool Cmd_GetFriendHit_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    if (actor) {
        const int32_t hits = CountRecentFriendHits(actor->m_extraList);
        result = (float)hits;
        if (DAT_146a8c830) {
            TESObjectREFR* player = DAT_145aa4388;
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("%s has hit %s %0.2f times", FUN_1401599b0(player), FUN_1401599b0(actor), result);
        }
    }
    return true;
}
}   // namespace f4m_1404cf2e0

// @f4 0x1404cf520
namespace f4m_1404cf520 {
// src: RTTI (class key)
struct ConditionCheckParams;

// Console and condition functions.  src: RTTI
class Script {
public:
    static bool IsActorUsingATorchConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);
};

// A condition that always evaluates to 0.  src: modding community (Buffout 4 PDB)
bool Script::IsActorUsingATorchConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0.0f;
    return true;
}
}   // namespace f4m_1404cf520

// @f4 0x1404cf530
namespace f4m_1404cf530 {
// src: PC_PDB_2019 0x1404cf530
struct ConditionCheckParams
{
    void* pActionRef;
    void* pTargetRef;
    const void* pScopeQuest;
    const void* pScopeEvent;
    void* pScopeActor;
    const void* pRunningPackageData;
    void* pObjectTemplateItem;
    const void* pExtraForms[40];
    uint32_t uiExtraFormCount;
    bool bOutDispFailure;
};

class Script
{
public:
    static bool GetPCMiscStatConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

struct BSFixedString
{
    const char* text;
};

struct FindStatByCRC
{
    void* vtable;
    BSFixedString key;
    uint32_t statId;
};

extern "C" {

extern char DAT_142c93830[];
extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern const char DAT_142c4bb83;
extern const char DAT_142c94b88[];
extern const char DAT_142c94ba8[];
extern char DAT_142b57d10;
extern void* DAT_1458e0ae0;

void FUN_141b41ca0(void* str);
void FUN_141b41d40(void* str, const char* text);
void FUN_141b41e60(void* str);
void FUN_1401e1500(void* finder);
bool FUN_1401e1600(void* str, int* value);
void FUN_142936bcc(void* object);
void FUN_141262e90(void* logger, const char* format, ...);

}

extern "C" __declspec(thread) char DAT_146a8c830;


// src: PC_PDB_2019 0x1404cf530
bool Script::GetPCMiscStatConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    int value = 0;
    FindStatByCRC finder;
    finder.vtable = DAT_142c93830;
    FUN_141b41ca0(&finder.key);
    finder.statId = (uint32_t)(uintptr_t)apParam1;
    FUN_1401e1500(&finder);

    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(&DAT_142b57d10);
    }

    if (finder.key.text != DAT_1458d4170.text && FUN_1401e1600(&finder.key, &value)) {
        float result = (float)value;
        afReturnValue = result;
        if (DAT_146a8c830 != 0) {
            FUN_141262e90(DAT_1458e0ae0, DAT_142c94b88, result);
        }
    } else {
        if (DAT_146a8c830 != 0)
            FUN_141262e90(DAT_1458e0ae0, DAT_142c94ba8, (uint32_t)(uintptr_t)apParam1);
    }

    FUN_141b41e60(&finder.key);
    return true;
}
}   // namespace f4m_1404cf530

// @f4 0x1404cf660
namespace f4m_1404cf660 {
// stand-in: ObjectRefHandle (a handle to a reference)
struct ObjectRefHandle {
    ObjectRefHandle() : m_handle(0) {}
    ObjectRefHandle(const ObjectRefHandle& other) : m_handle(other.m_handle) {}

    uint32_t m_handle;                  // 00
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    ObjectRefHandle FUN_140411410();    // the reference's handle
};

// stand-in: the manager that tracks paired animations
class PairedAnimationManager {
public:
    bool FUN_140811870(const ObjectRefHandle& handle);  // whether the reference is in a paired animation
};

extern PairedAnimationManager* DAT_1459d7608;      // the paired animation manager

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

// src: string in the executable (console command table: GetPairedAnimation, condition function)
bool Cmd_GetPairedAnimation_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    PairedAnimationManager* manager = DAT_1459d7608;
    result = (float)manager->FUN_140811870(params.m_actionRef->FUN_140411410());
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Paired animation = %.02f", result);
    return true;
}
}   // namespace f4m_1404cf660

// @f4 0x1404cf7d0
namespace f4m_1404cf7d0 {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: AIProcess (the actor's current process)
class AIProcess {
public:
    bool FUN_140e6fb80();               // whether the current idle has played once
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


// src: string in the executable (console command table: GetIdleDoneOnce, condition function)
bool Cmd_GetIdleDoneOnce_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && actor->m_currentProcess && actor->m_currentProcess->FUN_140e6fb80())
            result = 1.0f;
    }
    return true;
}
}   // namespace f4m_1404cf7d0

// @f4 0x1404cf830
namespace f4m_1404cf830 {
// Condition function: sets the result to 1.0 when the subject is an actor that passes a test.

struct TESForm
{
    void* vtable;
    void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

struct ConditionCheckParams
{
    TESForm* subject;
};

bool FUN_140d71de0(TESForm* actor);

bool FUN_1404cf830(ConditionCheckParams* params, void* param1, void* param2, float* result)
{
    *(unsigned int*)result = 0;
    TESForm* subject = params->subject;
    if (subject)
    {
        TESForm* actor = subject->formType == 0x41 ? subject : 0;
        if (actor && FUN_140d71de0(actor))
            *result = 1.0f;
    }
    return true;
}
}   // namespace f4m_1404cf830

// @f4 0x1404cf880
namespace f4m_1404cf880 {
// Condition function: sets the result to 1.0 when the subject is an actor that passes a test.

struct TESForm
{
    void* vtable;
    void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

struct ConditionCheckParams
{
    TESForm* subject;
};

bool FUN_1404de5e0(TESForm* actor);

bool FUN_1404cf880(ConditionCheckParams* params, void* param1, void* param2, float* result)
{
    *(unsigned int*)result = 0;
    TESForm* subject = params->subject;
    if (subject)
    {
        TESForm* actor = subject->formType == 0x41 ? subject : 0;
        if (actor && FUN_1404de5e0(actor))
            *result = 1.0f;
    }
    return true;
}
}   // namespace f4m_1404cf880

// @f4 0x1404cf8d0
namespace f4m_1404cf8d0 {
// Condition function: sets the result to 1.0 when the subject is an actor that passes a test.

struct TESForm
{
    void* vtable;
    void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

struct ConditionCheckParams
{
    TESForm* subject;
};

bool FUN_1404de3d0(TESForm* actor);

bool FUN_1404cf8d0(ConditionCheckParams* params, void* param1, void* param2, float* result)
{
    *(unsigned int*)result = 0;
    TESForm* subject = params->subject;
    if (subject)
    {
        TESForm* actor = subject->formType == 0x41 ? subject : 0;
        if (actor && FUN_1404de3d0(actor))
            *result = 1.0f;
    }
    return true;
}
}   // namespace f4m_1404cf8d0

// @f4 0x1404cf920
namespace f4m_1404cf920 {
// stand-in: TESWaterForm (only the danger flag is used here)
class TESWaterForm {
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
    virtual bool vf100();               // 100 whether the water is dangerous
};

// stand-in: TESObjectCELL
class TESObjectCELL {
public:
    TESWaterForm* FUN_1403b53d0();      // the water of the cell
};

class Actor;

// stand-in: TESObjectREFR (only the form type and the cell are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0xb8 - 0x1b];
    TESObjectCELL* m_parentCell;        // b8
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool IsInWater() const { return ((m_flags2d0 >> 18) & 1) != 0; }

    uint8_t padc0[0x2d0 - 0xc0];
    uint32_t m_flags2d0;                // 2d0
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

// src: string in the executable (console command table: IsInDangerousWater, condition function)
bool Cmd_IsInDangerousWater_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef && params.m_actionRef->AsActor()) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && actor->IsInWater() && actor->m_parentCell && actor->m_parentCell->FUN_1403b53d0()
                && actor->m_parentCell->FUN_1403b53d0()->vf100()) {
            result = 1.0f;
        }
    }
    return true;
}
}   // namespace f4m_1404cf920

// @f4 0x1404cf9c0
namespace f4m_1404cf9c0 {
uint8_t FUN_1404cf9c0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint32_t*>(arg4) = 0;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value1 + 0x10);
    if ((1 & static_cast<uint8_t>((value3 >> 0x14))) == 0) {
        return 1;
    }
    *reinterpret_cast<uint32_t*>(arg4) = 0x3f800000;
    return 1;
}
}   // namespace f4m_1404cf9c0

// @f4 0x1404cf9f0
namespace f4m_1404cf9f0 {
// FUN_1404cf9f0: condition function: 1.0 when the subject's handle equals the player's
// current target handle, 0.0 otherwise. Always succeeds.

struct ObjectHandle
{
    unsigned int value;
};

class ConditionPlayer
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
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual void Unk_8C();
    virtual void Unk_8D();
    virtual void Unk_8E();
    virtual void Unk_8F();
    virtual void Unk_90();
    virtual void Unk_91();
    virtual void Unk_92();
    virtual void Unk_93();
    virtual void Unk_94();
    virtual void Unk_95();
    virtual void Unk_96();
    virtual void Unk_97();
    virtual void Unk_98();
    virtual void Unk_99();
    virtual void Unk_9A();
    virtual void Unk_9B();
    virtual void Unk_9C();
    virtual void Unk_9D();
    virtual void Unk_9E();
    virtual void Unk_9F();
    virtual void Unk_A0();
    virtual void Unk_A1();
    virtual void Unk_A2();
    virtual void Unk_A3();
    virtual void Unk_A4();
    virtual void Unk_A5();
    virtual void Unk_A6();
    virtual void Unk_A7();
    virtual void Unk_A8();
    virtual void Unk_A9();
    virtual void Unk_AA();
    virtual void Unk_AB();
    virtual void Unk_AC();
    virtual void Unk_AD();
    virtual void Unk_AE();
    virtual void Unk_AF();
    virtual void Unk_B0();
    virtual void Unk_B1();
    virtual void Unk_B2();
    virtual void Unk_B3();
    virtual void Unk_B4();
    virtual void Unk_B5();
    virtual void Unk_B6();
    virtual void Unk_B7();
    virtual void Unk_B8();
    virtual void Unk_B9();
    virtual void Unk_BA();
    virtual void Unk_BB();
    virtual void Unk_BC();
    virtual void Unk_BD();
    virtual void Unk_BE();
    virtual void Unk_BF();
    virtual void Unk_C0();
    virtual void Unk_C1();
    virtual void Unk_C2();
    virtual void Unk_C3();
    virtual void Unk_C4();
    virtual void Unk_C5();
    virtual void Unk_C6();
    virtual void Unk_C7();
    virtual void Unk_C8();
    virtual void Unk_C9();
    virtual void Unk_CA();
    virtual void Unk_CB();
    virtual void Unk_CC();
    virtual void Unk_CD();
    virtual void Unk_CE();
    virtual void Unk_CF();
    virtual void Unk_D0();
    virtual void Unk_D1();
    virtual void Unk_D2();
    virtual void Unk_D3();
    virtual void Unk_D4();
    virtual void Unk_D5();
    virtual void Unk_D6();
    virtual void Unk_D7();
    virtual void Unk_D8();
    virtual void Unk_D9();
    virtual void Unk_DA();
    virtual void Unk_DB();
    virtual void Unk_DC();
    virtual void Unk_DD();
    virtual void Unk_DE();
    virtual void Unk_DF();
    virtual void Unk_E0();
    virtual void Unk_E1();
    virtual void Unk_E2();
    virtual void Unk_E3();
    virtual void Unk_E4();
    virtual void Unk_E5();
    virtual void Unk_E6();
    virtual void Unk_E7();
    virtual void Unk_E8();
    virtual void Unk_E9();
    virtual void Unk_EA();
    virtual void Unk_EB();
    virtual void Unk_EC();
    virtual void Unk_ED();
    virtual void Unk_EE();
    virtual void Unk_EF();
    virtual void Unk_F0();
    virtual void Unk_F1();
    virtual void Unk_F2();
    virtual void Unk_F3();
    virtual void Unk_F4();
    virtual void Unk_F5();
    virtual void Unk_F6();
    virtual void Unk_F7();
    virtual void Unk_F8();
    virtual void Unk_F9();
    virtual void Unk_FA();
    virtual void Unk_FB();
    virtual void Unk_FC();
    virtual void Unk_FD();
    virtual void Unk_FE();
    virtual void Unk_FF();
    virtual void Unk_100();
    virtual void Unk_101();
    virtual void Unk_102();
    virtual void Unk_103();
    virtual void Unk_104();
    virtual void Unk_105();
    virtual void Unk_106();
    virtual void Unk_107();
    virtual void Unk_108();
    virtual void Unk_109();
    virtual void Unk_10A();
    virtual void Unk_10B();
    virtual void Unk_10C();
    virtual void Unk_10D();
    virtual void Unk_10E();
    virtual void Unk_10F();
    virtual void Unk_110();
    virtual void Unk_111();
    virtual void Unk_112();
    virtual void Unk_113();
    virtual void Unk_114();
    virtual void Unk_115();
    virtual void Unk_116();
    virtual void Unk_117();
    virtual void Unk_118();
    virtual void Unk_119();
    virtual void Unk_11A();
    virtual void Unk_11B();
    virtual void Unk_11C();
    virtual ObjectHandle* GetTargetHandle(ObjectHandle* a_out);
};

extern ConditionPlayer* DAT_145aa4388;

struct ConditionSubject;

ObjectHandle* FUN_140411410(ConditionSubject* a_subject, ObjectHandle* a_out);

bool FUN_1404cf9f0(ConditionSubject** a_subject, void* a_param1, void* a_param2, float* a_result)
{
    float* result = a_result;
    ConditionSubject** subject = a_subject;
    *result = 0.0f;
    ObjectHandle targetHandle;
    ObjectHandle* target = DAT_145aa4388->GetTargetHandle(&targetHandle);
    ObjectHandle subjectHandle;
    if (FUN_140411410(*subject, &subjectHandle)->value == target->value) {
        *result = 1.0f;
    }
    return true;
}
}   // namespace f4m_1404cf9f0

// @f4 0x1404cfa60
namespace f4m_1404cfa60 {
class TESObjectREFR;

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

// src: string in the executable (console command table: IsXBox, condition function)
bool Cmd_IsXBox_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsXBox >> %1.0f", result);
    return true;
}
}   // namespace f4m_1404cfa60

// @f4 0x1404cfac0
namespace f4m_1404cfac0 {
class TESObjectREFR;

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

// src: string in the executable (console command table: IsPS3, condition function)
bool Cmd_IsPS3_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsPS3 >> %1.0f", result);
    return true;
}
}   // namespace f4m_1404cfac0

// @f4 0x1404cfb20
namespace f4m_1404cfb20 {
class TESObjectREFR;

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

// src: string in the executable (console command table: IsWindowsPC, condition function)
bool Cmd_IsWindowsPC_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 1.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsPC >> %1.0f", result);
    return true;
}
}   // namespace f4m_1404cfb20

// @f4 0x1404cfb80
namespace f4m_1404cfb80 {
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
    bool FUN_140d71fa0(bool checkProtected);    // whether the actor is essential
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


// src: string in the executable (console command table: IsEssential, condition function)
bool Cmd_IsEssential_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef->AsActor()) {
        if (params.m_actionRef) {
            Actor* actor = params.m_actionRef->AsActor();
            if (actor && actor->FUN_140d71fa0(false))
                result = 1.0f;
        }
    }
    return true;
}
}   // namespace f4m_1404cfb80

// @f4 0x1404cfbe0
namespace f4m_1404cfbe0 {
struct FormObject_1404cfbe0 {
    char pad[0x1a];
    uint8_t formType;
};

struct FormHolder_1404cfbe0 {
    FormObject_1404cfbe0* form;
    bool FUN_1404cfbe0(void* a, void* b, float* result);
};

bool FormHolder_1404cfbe0::FUN_1404cfbe0(void* a, void* b, float* result)
{
    *result = 0.0f;
    FormObject_1404cfbe0* f = form;
    FormObject_1404cfbe0* match = f->formType == 0x41 ? f : 0;
    if (match)
        *result = 1.0f;
    return true;
}
}   // namespace f4m_1404cfbe0

// @f4 0x1404cfc10
namespace f4m_1404cfc10 {
extern uint64_t DAT_145aa4388;

uint8_t FUN_1404cfc10(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    *reinterpret_cast<uint32_t*>(arg4) = 0;
    const uint64_t value2 = DAT_145aa4388;
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value2 + 0xdff);
    if ((value3 & 16) != 0) {
        *reinterpret_cast<uint32_t*>(arg4) = 0x3f800000;
        return 1;
    }
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(value2 + 0xdfc);
    if ((value4 & 8) == 0) {
        return 1;
    }
    *reinterpret_cast<uint32_t*>(arg4) = 0x3f800000;
    return 1;
}
}   // namespace f4m_1404cfc10

// @f4 0x1404cfc40
namespace f4m_1404cfc40 {
extern void* DAT_1458d0ac0;

struct Actor_1404cfc40;

struct Object_1404cfc40
{
    char pad00[0x1a];
    uint8_t formType;               // 0x1a
    char pad1b[0x300 - 0x1b];
    void* process;                  // 0x300
};

struct Handle_1404cfc40
{
    Object_1404cfc40* object;
};

float FUN_140e2bac0(void* process);
float FUN_140d1dba0(void* manager);

bool FUN_1404cfc40(Handle_1404cfc40* handle, void* unused1, void* unused2, float* result)
{
    *(uint32_t*)result = 0;
    if (handle->object)
    {
        Object_1404cfc40* object = handle->object;
        Object_1404cfc40* actor = object->formType == 0x41 ? object : 0;
        if (actor && actor->process)
        {
            float remaining = FUN_140e2bac0(actor->process);
            if (remaining > 0.0f)
                *result = FUN_140d1dba0(DAT_1458d0ac0) - remaining;
        }
    }
    return true;
}
}   // namespace f4m_1404cfc40

// @f4 0x1404cfcc0
namespace f4m_1404cfcc0 {
// The global settings object.  src: reasoned name
extern "C" void* DAT_145aa4388;

// Reads the current level.  src: reasoned name
extern "C" int FUN_140eb3370(void* aSettings);

// Converts the current level to a float.
// src: reasoned name
bool FUN_1404cfcc0(void* a1, void* a2, void* a3, float* out)
{
    *out = 0.0f;
    int level = FUN_140eb3370(DAT_145aa4388);
    *out = (float)level;
    return true;
}
}   // namespace f4m_1404cfcc0

// @f4 0x1404cfd00
namespace f4m_1404cfd00 {
struct Condition;
struct ConditionArguments;
struct PlayerCharacter;
struct ScriptLog;

extern PlayerCharacter* DAT_145aa4388;
extern __declspec(thread) bool DAT_146a8c830;
extern ScriptLog* DAT_1458e0ae0;

bool FUN_140eb3340(const PlayerCharacter* player, int32_t action);
void FUN_141262e90(ScriptLog* log, const char* format, ...);

bool FUN_1404cfd00(const Condition*, int32_t action, const ConditionArguments*, float* result)
{
    *result = 0.0f;
    *result = static_cast<float>(FUN_140eb3340(DAT_145aa4388, action));
    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "IsActionInList >> %0.2f", static_cast<double>(*result));
    return true;
}
}   // namespace f4m_1404cfd00

// @f4 0x1404cfd80
namespace f4m_1404cfd80 {
struct Form
{
    void* dispatch;
    uint64_t flags;
    uint32_t id;
    uint32_t fileIndex;
    uint16_t revision;
    uint8_t type;
};

struct Reference
{
    uint8_t referenceState[0xe0];
    Form* baseForm;
};

struct ConditionSubject
{
    Reference* reference;
};

const Form* FUN_140306380(const Form* baseForm);

bool FUN_1404cfd80(const ConditionSubject& subject, const Form* expected, void*, void* result)
{
    const float noMatch = 0.0f;
    memcpy(result, &noMatch, sizeof(noMatch));
    Reference* reference = subject.reference;
    if (reference && reference->baseForm->type == 0x1c)
    {
        if (FUN_140306380(reference->baseForm) == expected)
        {
            const float match = 1.0f;
            memcpy(result, &match, sizeof(match));
        }
    }
    return true;
}
}   // namespace f4m_1404cfd80

// @f4 0x1404cfde0
namespace f4m_1404cfde0 {
// stand-in: HitData (what the actor was last hit by)
struct HitData {
    bool IsCritical() const { return (m_flags >> 3) & 1; }

    uint8_t pad00[0xc4];
    uint32_t m_flags;                   // c4
    uint8_t pad0c8[0xd0 - 0xc8];
    int32_t m_location;                 // d0
};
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
    HitData* FUN_140e006e0();           // the data of the last hit the actor took
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


// src: string in the executable (console command table: GetHitLocation, condition function)
bool Cmd_GetHitLocation_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = -1.0f;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && actor->FUN_140e006e0())
            result = (float)actor->FUN_140e006e0()->m_location;
    }
    return true;
}
}   // namespace f4m_1404cfde0

// @f4 0x1404cfe50
namespace f4m_1404cfe50 {
// stand-in: what a condition function is evaluated on
struct ConditionCheckParams;

// stand-in: PlayerCamera
class PlayerCamera {
public:
    bool FUN_1404de2c0();               // whether the camera is in first person
};

extern PlayerCamera* DAT_1458ceb28;     // the player camera singleton

// stand-in: the camera state holder checked first
struct CameraStates {
    uint8_t pad00[0x40];
    uint32_t m_count;                   // 40
};

extern CameraStates* DAT_1458e2a30;

// stand-in: PlayerCharacter (virtuals up to 0x470)
class PlayerCharacter {
public:
    virtual ~PlayerCharacter();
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
    virtual void vf358();
    virtual void vf360();
    virtual void vf368();
    virtual void vf370();
    virtual void vf378();
    virtual void vf380();
    virtual void vf388();
    virtual void vf390();
    virtual void vf398();
    virtual void vf3a0();
    virtual void vf3a8();
    virtual void vf3b0();
    virtual void vf3b8();
    virtual void vf3c0();
    virtual void vf3c8();
    virtual void vf3d0();
    virtual void vf3d8();
    virtual void vf3e0();
    virtual void vf3e8();
    virtual void vf3f0();
    virtual void vf3f8();
    virtual void vf400();
    virtual void vf408();
    virtual void vf410();
    virtual void vf418();
    virtual void vf420();
    virtual void vf428();
    virtual void vf430();
    virtual void vf438();
    virtual void vf440();
    virtual void vf448();
    virtual void vf450();
    virtual void vf458();
    virtual void vf460();
    virtual void vf468();
    virtual bool vf470();               // 470: whether the player is in third person
};

extern PlayerCharacter* DAT_145aa4388;  // the player


// src: string in the executable (console command table: IsPC1stPerson, condition function)
bool Cmd_IsPC1stPerson_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (DAT_1458e2a30->m_count) {
        result = DAT_1458ceb28->FUN_1404de2c0() ? 1.0f : 0.0f;
        return true;
    }
    if (!DAT_145aa4388->vf470())
        result = 1.0f;
    return true;
}
}   // namespace f4m_1404cfe50

// @f4 0x1404cfed0
namespace f4m_1404cfed0 {
struct GameSettings_1404cfed0 {
    char pad[0xb0];
    uint8_t enabled;
};

extern GameSettings_1404cfed0* DAT_1458d0ab0;

bool FUN_1404cfed0(void* a, void* b, void* c, float* out)
{
    *out = 0.0f;
    if (DAT_1458d0ab0->enabled)
        *out = 1.0f;
    return true;
}
}   // namespace f4m_1404cfed0

// @f4 0x1404cff00
namespace f4m_1404cff00 {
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
    int32_t FUN_140409ab0();            // how the actor died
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

// src: string in the executable (console command table: GetCauseofDeath, condition function)
bool Cmd_GetCauseofDeath_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = -1.0f;
    if (params.m_actionRef->AsActor()) {
        if (params.m_actionRef) {
            Actor* actor = params.m_actionRef->AsActor();
            if (actor)
                result = (float)actor->FUN_140409ab0();
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Cause of death is >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404cff00

// @f4 0x1404cffa0
namespace f4m_1404cffa0 {
struct Form
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t runtimeFlags;
    uint8_t type;
};

struct Actor : Form {};
bool FUN_1404099d0(const Actor* actor, uint32_t flagIndex);

bool FUN_1404cffa0(const Form* const* subject, uint32_t flagIndex, const void*, float* result)
{
    memset(result, 0, sizeof(*result));
    if (const Form* form = *subject)
    {
        const Actor* actor = form->type == 0x41 ? static_cast<const Actor*>(form) : 0;
        if (actor && FUN_1404099d0(static_cast<const Actor*>(form), flagIndex))
            *result = 1.0f;
    }
    return true;
}
}   // namespace f4m_1404cffa0

// @f4 0x1404cfff0
namespace f4m_1404cfff0 {
// Stand-in for the object whose +0x00 field points at a limb holder.
struct HitContext {
    void* holder;   // +0x00: limb-holder pointer
};

// Stand-in for the limb holder.  Only the tag byte is read in this function.
struct LimbHolder {
    char reserved[0x1a];
    char code;      // +0x1a: 'A' marks the expected holder type
};

struct TagView {
    char reserved[0x1a];
    char code;      // +0x1a: same tag, read through a second view
};

// The holder's +0x100 extra-data list is inspected by the callee.  src: GetDismemberedLimbsExtraData
extern "C" int FUN_140409b10(LimbHolder* holder);
// Debug console sink; the format string is passed straight through.
extern "C" void FUN_141262e90(void* sink, const char* format, ...);
extern "C" void* DAT_1458e0ae0;

// Thread-local debug verbosity byte; the name records its original TLS offset.  src: disassembly
extern __declspec(thread) char g_146a8c830;

// Reasoned name from the debug string "Last hit limb is >> %0.0f" (src: a string in the executable).
bool FUN_1404cfff0(HitContext* ctx, void* a2, void* a3, float* out)
{
    // Write the IEEE-754 bit pattern of -1.0f as an integer word.
    *(uint32_t*)out = 0xbf800000u;
    LimbHolder* p = (LimbHolder*)ctx->holder;
    TagView* q = (TagView*)ctx->holder;
    if ((p->code == 'A') ? p : nullptr) {
        if (q) {
            if (LimbHolder* r = (q->code == 'A') ? p : nullptr) {
                *out = (float)FUN_140409b10(r);
            }
        }
    }
    if (g_146a8c830) {
        FUN_141262e90(DAT_1458e0ae0, "Last hit limb is >> %0.0f", (double)*out);
    }
    return true;
}
}   // namespace f4m_1404cfff0
