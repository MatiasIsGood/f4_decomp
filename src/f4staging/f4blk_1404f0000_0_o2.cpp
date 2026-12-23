// src/f4staging/f4blk_1404f0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x1404f0050
namespace f4m_1404f0050 {
struct Bits_1404f0050
{
    uint32_t capacity : 31;
    uint32_t local : 1;
};

struct Target_1404f0050
{
    virtual void unk000();
    virtual void unk001();
    virtual void unk002();
    virtual void unk003();
    virtual void unk004();
    virtual void unk005();
    virtual void unk006();
    virtual void unk007();
    virtual void unk008();
    virtual void unk009();
    virtual void unk010();
    virtual void unk011();
    virtual void unk012();
    virtual void unk013();
    virtual void unk014();
    virtual void unk015();
    virtual void unk016();
    virtual void unk017();
    virtual void unk018();
    virtual void unk019();
    virtual void unk020();
    virtual void unk021();
    virtual void unk022();
    virtual void unk023();
    virtual void unk024();
    virtual void unk025();
    virtual void unk026();
    virtual void unk027();
    virtual void unk028();
    virtual void unk029();
    virtual void unk030();
    virtual void unk031();
    virtual void unk032();
    virtual void unk033();
    virtual void unk034();
    virtual void unk035();
    virtual void unk036();
    virtual void unk037();
    virtual void unk038();
    virtual void unk039();
    virtual void unk040();
    virtual void unk041();
    virtual void unk042();
    virtual void unk043();
    virtual void unk044();
    virtual void unk045();
    virtual void unk046();
    virtual void unk047();
    virtual void unk048();
    virtual void unk049();
    virtual void unk050();
    virtual void unk051();
    virtual void unk052();
    virtual void unk053();
    virtual void unk054();
    virtual void unk055();
    virtual void unk056();
    virtual void unk057();
    virtual void unk058();
    virtual void unk059();
    virtual void unk060();
    virtual void unk061();
    virtual void unk062();
    virtual void unk063();
    virtual void unk064();
    virtual void unk065();
    virtual void unk066();
    virtual void unk067();
    virtual void unk068();
    virtual void unk069();
    virtual void unk070();
    virtual void unk071();
    virtual void unk072();
    virtual void unk073();
    virtual void unk074();
    virtual void unk075();
    virtual void unk076();
    virtual void unk077();
    virtual void unk078();
    virtual void unk079();
    virtual void unk080();
    virtual void unk081();
    virtual void unk082();
    virtual void unk083();
    virtual void unk084();
    virtual void unk085();
    virtual void unk086();
    virtual void unk087();
    virtual void unk088();
    virtual void unk089();
    virtual void unk090();
    virtual void unk091();
    virtual void unk092();
    virtual void unk093();
    virtual void unk094();
    virtual void unk095();
    virtual void unk096();
    virtual void unk097();
    virtual void unk098();
    virtual void unk099();
    virtual void unk100();
    virtual void unk101();
    virtual void unk102();
    virtual void unk103();
    virtual void unk104();
    virtual void unk105();
    virtual void unk106();
    virtual void unk107();
    virtual void unk108();
    virtual void invoke(uint32_t* first, Bits_1404f0050* second);
};

struct CallResult_1404f0050
{
    uint32_t code;
    uint32_t subcode;
};

struct DataArray_1404f0050
{
    Bits_1404f0050 flags;
    uint32_t unk04;
    void* cleanup;
    uint64_t unk10;
    uint32_t size;
    uint32_t unk1c;
    void* owner;
    uint32_t code;
    uint32_t type;
    __m128i zero;
    uint64_t unk40;
};

bool FUN_1404e37d0(void* context, void* arg2, void* arg8, Target_1404f0050* target,
                   void* arg4, void* arg5, void* arg6,
                   void** pItem, CallResult_1404f0050* result);

void FUN_141b10d00(uint32_t* size);
void FUN_141b11be0(Bits_1404f0050* flags);
void FUN_141b10fc0(uint32_t* size);

bool FUN_1404f0050(void* context, void* arg2, Target_1404f0050* target,
                   void* arg4, void* arg5, void* arg6, void* arg7, void* arg8)
{
    void* pItem = 0;
    CallResult_1404f0050 result;

    result.code = 0;

    if (!FUN_1404e37d0(context, arg2, arg8, target, arg4, arg5, arg6, &pItem, &result))
        return false;

    if (target != 0) {
        void* owner = pItem;
        uint32_t code = result.code;
        DataArray_1404f0050 data;
        Bits_1404f0050* bits = &data.flags;
        bits->capacity = 0;
        bits->local = 1;

        FUN_141b10d00(&data.size);

        __m128i zeroVec = {0};
        data.zero = zeroVec;
        data.owner = owner;
        data.code = code;
        data.type = 3;
        data.unk40 = 0;

        target->invoke(&result.subcode, &data.flags);

        if (data.flags.local || data.cleanup != 0) {
            FUN_141b11be0(&data.flags);
            data.size = 0;
        }

        FUN_141b10fc0(&data.size);
    }

    return true;
}
}   // namespace f4m_1404f0050

// @f4 0x1404f0410
namespace f4m_1404f0410 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    void FUN_1403fe6d0(TESObjectREFR* container, int32_t retainOwnership);  // moves or removes all items
};

// stand-in: PlayerCharacter
class PlayerCharacter {
public:
    void FUN_140ea4b10(TESObjectREFR* ref);     // notes that the inventory of a reference changed
};

extern PlayerCharacter* DAT_145aa4388;  // the player

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: RemoveAllItems)
bool Cmd_RemoveAllItems_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESObjectREFR* container = 0;
    uint32_t retainOwnership = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &container,
            &retainOwnership))
        return false;
    uint8_t retain = 0;
    if (retainOwnership)
        retain = 1;
    if (thisObj) {
        thisObj->FUN_1403fe6d0(container, retain != 0);
        DAT_145aa4388->FUN_140ea4b10(thisObj);
    }
    return true;
}
}   // namespace f4m_1404f0410

// @f4 0x1404f04d0
namespace f4m_1404f04d0 {
struct SCRIPT_PARAMETER;
struct Script;
struct ScriptLocals;
struct TESForm;

struct TESObjectREFR
{
    bool FUN_1403f9170(uint32_t flag);
    void FUN_1403f9230(uint32_t flag);
};

// Reads the command's arguments from the compiled script data.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const void* scriptData, uint32_t* opcodeOffsetPtr,
                   TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals,
                   ...);

// Console command handler: reports whether flag 2 is set on the reference, then clears flags 1 and 2.
bool FUN_1404f04d0(const SCRIPT_PARAMETER* paramInfo, const void* scriptData, TESObjectREFR* thisObj,
                   TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result,
                   uint32_t* opcodeOffsetPtr)
{
    result = 0.0f;
    TESForm* form = NULL;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, locals, &form))
        return false;
    if (thisObj)
    {
        if (thisObj->FUN_1403f9170(2))
            result = 1.0f;
        thisObj->FUN_1403f9230(1);
        thisObj->FUN_1403f9230(2);
    }
    return true;
}
}   // namespace f4m_1404f04d0

// @f4 0x1404f0580
namespace f4m_1404f0580 {
bool FUN_1404e09d0( void* target, void* param, uint32_t mask );

bool FUN_1404f0580(
    void*,
    void*,
    void* ref,
    void*,
    void*,
    void* target,
    float* result )
{
    *result = 0.0f;
    if ( ref != nullptr && target != nullptr )
    {
        if ( FUN_1404e09d0( target, nullptr, 0x10000 ) )
        {
            *result = 1.0f;
        }
    }
    return true;
}
}   // namespace f4m_1404f0580

// @f4 0x1404f05d0
namespace f4m_1404f05d0 {
uint64_t FUN_1404e09d0(uint64_t, uint32_t, uint32_t);

uint8_t FUN_1404f05d0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7)
{
    *reinterpret_cast<uint32_t*>(arg7) = 0;
    if (!(arg3 == 0)) {
        if (!(arg6 == 0)) {
            const uint64_t callResult1 = FUN_1404e09d0(arg6, 0, 0x20000);
            if (!(static_cast<uint8_t>(callResult1) == 0)) {
                *reinterpret_cast<uint32_t*>(arg7) = 0x3f800000;
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_1404f05d0

// @f4 0x1404f0620
namespace f4m_1404f0620 {
struct ConditionParameters;
struct ConditionSource;
struct ConditionState;
struct ObjectReference;
struct ReferenceList;

bool FUN_1404e09d0(ReferenceList* references, ObjectReference* target, uint32_t flags);

bool FUN_1404f0620(const ConditionParameters*, const uint8_t*, ObjectReference* subject,
    ConditionSource*, ConditionState*, ReferenceList* references, float* result)
{
    *result = 0.0f;
    if (subject && references && FUN_1404e09d0(references, 0, 0x80000))
        *result = 1.0f;
    return true;
}
}   // namespace f4m_1404f0620

// @f4 0x1404f0670
namespace f4m_1404f0670 {
class TESForm;
class TESObjectREFR;
struct SCRIPT_PARAMETER;

// src: PC_PDB_2019 ScriptLocals, f4decomp_symbols.json
class ScriptLocals {
public:
    bool CheckActionFlag(TESForm* apForm, uint32_t auiFlag);
};

// A script.  src: PC_PDB_2019 Script, f4decomp_symbols.json
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool OnDestructionStageChangeFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x1404f0670
bool Script::OnDestructionStageChangeFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    afReturnValue = 0.0f;
    uint32_t istage = 0x80000000;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &istage)) {
        return false;
    }
    afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(nullptr, 0x200000)) {
        afReturnValue = 1.0f;
    }
    return true;
}
}   // namespace f4m_1404f0670

// @f4 0x1404f0720
namespace f4m_1404f0720 {
uint64_t FUN_1404e09d0(uint64_t, uint32_t, uint32_t);

uint8_t FUN_1404f0720(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7)
{
    *reinterpret_cast<uint32_t*>(arg7) = 0;
    if (!(arg3 == 0)) {
        if (!(arg6 == 0)) {
            const uint64_t callResult1 = FUN_1404e09d0(arg6, 0, 0x100000);
            if (!(static_cast<uint8_t>(callResult1) == 0)) {
                *reinterpret_cast<uint32_t*>(arg7) = 0x3f800000;
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_1404f0720

// @f4 0x1404f0770
namespace f4m_1404f0770 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESBoundObject;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    bool IsDisabled() const { return (m_formFlags >> 11) & 1; }

    TESObjectREFR* FUN_1403f9360();     // the reference that activates this one by default
    bool FUN_1403f9170(uint32_t flag);  // whether an activation flag is set
    void FUN_1403f91b0(uint32_t flag);  // sets an activation flag
    void FUN_1403f9230(uint32_t flag);  // clears an activation flag
    bool FUN_14040c750(TESObjectREFR* activator, TESBoundObject* object, int32_t count, bool defaultProcessingOnly,
        bool fromPrefab, bool looping);  // activates the reference

    uint8_t pad08[0x10 - 0x08];
    uint32_t m_formFlags;               // 10 (bit 11: disabled)
};

extern TESObjectREFR* DAT_145aa4388;                // the player
extern __declspec(thread) uint32_t DAT_146a8c898;   // how deeply Activate commands are nested on this thread

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: Activate)
bool Cmd_Activate_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESObjectREFR* activator = 0;
    uint32_t runOnActivate = 0;
    if (DAT_145aa4388 == thisObj)
        return false;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &activator, &runOnActivate))
        return false;
    if (!thisObj || DAT_146a8c898 > 5)
        return true;
    ++DAT_146a8c898;
    if (!activator)
        activator = thisObj->FUN_1403f9360();
    if (activator && !activator->IsDisabled()) {
        if (runOnActivate == 0) {
            const bool wasSet = thisObj->FUN_1403f9170(1);
            if (!wasSet)
                thisObj->FUN_1403f91b0(1);
            thisObj->FUN_1403f91b0(2);
            thisObj->FUN_14040c750(activator, 0, 1, false, false, false);
            thisObj->FUN_1403f9230(2);
            if (!wasSet)
                thisObj->FUN_1403f9230(1);
        } else {
            thisObj->FUN_14040c750(activator, 0, 1, false, false, false);
        }
    }
    --DAT_146a8c898;
    return true;
}
}   // namespace f4m_1404f0770

// @f4 0x1404f0910
namespace f4m_1404f0910 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: TESObjectREFR (only the action reference is used here)
class TESObjectREFR {
public:
    TESObjectREFR* FUN_1403f9360();     // the reference this one is acting on
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsActionRef)
bool Cmd_IsActionRef_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    TESObjectREFR* ref = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &ref))
        return false;
    if (thisObj && ref && ref == thisObj->FUN_1403f9360())
        result = 1.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsActionRef >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404f0910

// @f4 0x1404f0bb0
namespace f4m_1404f0bb0 {
// Always true (a trivial override).
bool FUN_1404f0bb0()
{
    return true;
}
}   // namespace f4m_1404f0bb0

// @f4 0x1404f0bc0
namespace f4m_1404f0bc0 {
// Always true (a trivial override).
bool FUN_1404f0bc0()
{
    return true;
}
}   // namespace f4m_1404f0bc0

// @f4 0x1404f0bd0
namespace f4m_1404f0bd0 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// stand-in: the process lists (only the subtitle switch is used here)
struct ProcessLists {
    uint8_t pad00[0x37];
    bool m_showDialogSubtitles;         // 37
};

extern ProcessLists* DAT_1458cee98;                 // the process lists singleton

// src: string in the executable (console command table: ShowDialogSubtitles)
bool Cmd_ShowDialogSubtitles_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    uint32_t show = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &show))
        return false;
    DAT_1458cee98->m_showDialogSubtitles = show != 0;
    return true;
}
}   // namespace f4m_1404f0bd0

// @f4 0x1404f0c40
namespace f4m_1404f0c40 {
extern void* DAT_145aa4288;

void FUN_1400f70a0(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_1404f0c40(void* context, void* const& item)
{
    FUN_1400f70a0(DAT_145aa4288, item);
    return true;
}
}   // namespace f4m_1404f0c40

// @f4 0x1404f0c60
namespace f4m_1404f0c60 {
class Arg2;

class Arg2
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual unsigned __int64 V140();
};

void FUN_1427bc670(unsigned __int64);

unsigned char FUN_1404f0c60(void*, void*, Arg2* apArg2)
{
	if (apArg2)
	{
	unsigned __int64 r0 = apArg2->V140();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	FUN_1427bc670(v0);
	}
	}
	return 1;
}
}   // namespace f4m_1404f0c60

// @f4 0x1404f0c90
namespace f4m_1404f0c90 {
// A 0x70-byte request built on the stack.
struct Request1404f0c90 {
    uint8_t data[0x70];
};
// Build the request from its source.
void FUN_14072a7d0(Request1404f0c90* request, void* source);
// Run the request.
void FUN_1404c7d10(Request1404f0c90* request, void* a2, void* a3, void* a4);

// Build a request from the third argument and run it with the seventh.
void FUN_1404f0c90(void* a1, void* a2, void* source, void* a4, void* a5, void* a6, void* target)
{
    Request1404f0c90 request;
    FUN_14072a7d0(&request, source);
    FUN_1404c7d10(&request, NULL, NULL, target);
}
}   // namespace f4m_1404f0c90

// @f4 0x1404f0cd0
namespace f4m_1404f0cd0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404c7da0(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f0cd0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404c7da0(&state, 0, 0, value);
}
}   // namespace f4m_1404f0cd0

// @f4 0x1404f0d10
namespace f4m_1404f0d10 {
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
    bool FUN_1404c7e20(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404f0d10(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404c7e20(found, 0, context);
}
}   // namespace f4m_1404f0d10

// @f4 0x1404f0db0
namespace f4m_1404f0db0 {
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
    bool FUN_1404c7ed0(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404f0db0(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404c7ed0(found, 0, context);
}
}   // namespace f4m_1404f0db0

// @f4 0x1404f0e50
namespace f4m_1404f0e50 {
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
    bool FUN_1404c7f60(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404f0e50(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404c7f60(found, 0, context);
}
}   // namespace f4m_1404f0e50

// @f4 0x1404f0ef0
namespace f4m_1404f0ef0 {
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
    bool FUN_1404c8050(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404f0ef0(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404c8050(found, 0, context);
}
}   // namespace f4m_1404f0ef0
