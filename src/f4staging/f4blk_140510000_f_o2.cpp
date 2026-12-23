// src/f4staging/f4blk_140510000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include "Setting.h"

// @f4 0x14051f4b0
namespace f4m_14051f4b0 {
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

class MemoryManager;

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_140d551c0(void* report, const char* fileName);                 // opens a memory statistics report file
void FUN_141b0e8e0(MemoryManager* manager, void* report, bool unk);     // writes the heap statistics to a report
void FUN_140d55210(void* report);                                       // closes the report

// src: STRING "OutputMemStats" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Writes the heap manager's statistics to the given file (default "OutputMemStats.mhd").
bool Cmd_OutputMemStats_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char fileName[512] = "";
    strncpy_s(fileName, sizeof(fileName), "OutputMemStats.mhd", sizeof(fileName) - 1);
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, fileName)) {
        strncpy_s(fileName, sizeof(fileName), "OutputMemStats.mhd", sizeof(fileName) - 1);
    }
    void* report[4];
    FUN_140d551c0(report, fileName);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0e8e0(&DAT_1438cc980, report, true);
    FUN_140d55210(report);
    return true;
}
}   // namespace f4m_14051f4b0

// @f4 0x14051f5d0
namespace f4m_14051f5d0 {
// Always true (a trivial override).
bool FUN_14051f5d0()
{
    return true;
}
}   // namespace f4m_14051f5d0

// @f4 0x14051f5e0
namespace f4m_14051f5e0 {
// Always true (a trivial override).
bool FUN_14051f5e0()
{
    return true;
}
}   // namespace f4m_14051f5e0

// @f4 0x14051f5f0
namespace f4m_14051f5f0 {
// Always true (a trivial override).
bool FUN_14051f5f0()
{
    return true;
}
}   // namespace f4m_14051f5f0

// @f4 0x14051f600
namespace f4m_14051f600 {
// Always true (a trivial override).
bool FUN_14051f600()
{
    return true;
}
}   // namespace f4m_14051f600

// @f4 0x14051f610
namespace f4m_14051f610 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141b0e340(void*);
void FUN_141b0e360(void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141d70600();

bool FUN_14051f610()
{
    FUN_141d70600();
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0e360(DAT_1438cc980, 0);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0e340(DAT_1438cc980);
    return true;
}
}   // namespace f4m_14051f610

// @f4 0x14051f680
namespace f4m_14051f680 {
extern void* DAT_1458ceb28;

void FUN_14124a7a0(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_14051f680(void* context, void* const& item)
{
    FUN_14124a7a0(DAT_1458ceb28, item);
    return true;
}
}   // namespace f4m_14051f680

// @f4 0x14051f6a0
namespace f4m_14051f6a0 {
// Always true (a trivial override).
bool FUN_14051f6a0()
{
    return true;
}
}   // namespace f4m_14051f6a0

// @f4 0x14051f6b0
namespace f4m_14051f6b0 {
// Always true (a trivial override).
bool FUN_14051f6b0()
{
    return true;
}
}   // namespace f4m_14051f6b0

// @f4 0x14051f6c0
namespace f4m_14051f6c0 {
// src: PC_PDB_2019 0x14051f6c0  static bool Script::PlaySyncAnim(...)


void FUN_141b41ca0(BSFixedString* str);
BSFixedString* FUN_141b41d40(BSFixedString* str, const char* text);
void FUN_141b41e60(BSFixedString* str);
BSFixedString* FUN_141b41ed0(BSFixedString* self, const BSFixedString* other);
uint32_t FUN_141b42170(const BSFixedString* str);
const char* FUN_141b41fe0(const BSFixedString* str);

// One-member holders for the text and id locals of the two console reports (idioms/10: held in a struct,
// they are coloured before the scratch temporaries, which then take rax as the game does).
struct TextBox_14051f6c0 {
    const char* p;
};

struct IdBox_14051f6c0 {
    uint32_t v;
};

struct ActionInputData_14051f6c0 {
    float value;                     
};

// TESActionData as far as this function touches it (0x60 bytes; the game's base ActionInput has the first fields).
struct ActionInput_14051f6c0 {
    void* vptr;                                   // 0x00
    TESObjectREFR* ref;                           // 0x08
    TESObjectREFR* targetRef;                     // 0x10
    uint64_t unk18;                               // 0x18
    uint64_t unk20;                               // 0x20
    BSFixedString animName;                       // 0x28
    BSFixedString eventName;                      // 0x30
    uint32_t unk38;                               // 0x38
    uint32_t unk3c;                               // 0x3c
    __m128i unk40;                                // 0x40
    uint32_t unk50;                               // 0x50
    uint32_t unk54;                               // 0x54
    uint32_t flags;                               // 0x58
    uint32_t unk5c;                               // 0x5c
};

extern TESObjectREFR* DAT_145aa4388;
extern void* DAT_1459d7608;
extern void* DAT_1458e0ae0;
extern const char DAT_142c9f830[];
extern const char DAT_142c9f8b0[];
extern const char DAT_142c9f930[];
extern uint8_t DAT_142c4a2a8[];
extern uint8_t DAT_142c4a270[];

bool FUN_1404e37d0(const void* params, const char* name, uint32_t& count,
                   TESObjectREFR* refA, TESObjectREFR* refB, void* script, void* locals, ...);
void FUN_14016a990(ActionInput_14051f6c0* self, int priority, TESObjectREFR* ref,
                   void* action, TESObjectREFR* targetRef, ActionInputData_14051f6c0 data);
bool FUN_140810ef0(void* manager, ActionInput_14051f6c0* input);
void FUN_14016a8f0(ActionInput_14051f6c0* input, TESObjectREFR* ref);
void FUN_14016a940(ActionInput_14051f6c0* input, TESObjectREFR* ref);
bool FUN_140811540(void* manager, TESObjectREFR* ref, const BSFixedString& str);
void FUN_141262e90(void* logger, const char* format, ...);
bool FUN_140f1e880(ActionInput_14051f6c0* input);
void FUN_14016a880(ActionInput_14051f6c0* input);

bool FUN_14051f6c0(const void* params, const char* scriptName,
                   TESObjectREFR* refA, TESObjectREFR* refB,
                   void* script, void* locals, float& outFloat, uint32_t& outCount)
{
    bool result;
    ActionInputData_14051f6c0 inputData;
    char animEvent[0x200];
    TESObjectREFR* extracted = 0;
    ActionInput_14051f6c0 input;
    BSFixedString tempName;

    if (!refA ||
        !FUN_1404e37d0(params, scriptName, outCount, refA, refB, script, locals,
                       animEvent, &extracted))
        return false;

    inputData.value = 0.0f;
    FUN_14016a990(&input, 0, extracted ? extracted : DAT_145aa4388, 0, refA, inputData);

    FUN_141b41ca0(&input.animName);
    FUN_141b41ca0(&input.eventName);
    input.unk40 = _mm_castps_si128(_mm_setzero_ps());
    input.vptr = DAT_142c4a2a8;
    input.unk38 = 0;
    input.unk50 = 0;
    input.flags = 0;
    FUN_141b41ed0(&input.animName, FUN_141b41d40(&tempName, animEvent));
    FUN_141b41e60(&tempName);
    input.flags = 2;
    FUN_140810ef0(DAT_1459d7608, &input);

    if (FUN_141b42170(&input.eventName) == 0)
    {
        TESObjectREFR* held = input.ref;
        if (held)
            held->IncRefCount();

        FUN_14016a8f0(&input, input.targetRef);
        FUN_14016a940(&input, held);
        FUN_140810ef0(DAT_1459d7608, &input);

        if (FUN_141b42170(&input.eventName) == 0)
        {
            FUN_14016a940(&input, input.ref);
            FUN_14016a8f0(&input, held);
        }

        if (held)
            held->DecRefCount();
    }

    if (FUN_141b42170(&input.eventName) == 0)
    {
        result = false;
        if (FUN_140811540(DAT_1459d7608, input.ref, input.animName) || !input.ref)
        {
            TESObjectREFR* ref = input.targetRef;
            if (ref)
            {
                TextBox_14051f6c0 text = { FUN_141b41fe0(&input.animName) };
                void* logger = DAT_1458e0ae0;
                IdBox_14051f6c0 id = { input.targetRef->iFormID };
                const char* name = ref->GetFormEditorID();
                FUN_141262e90(logger, DAT_142c9f8b0, name, id.v, text.p);
            }
        }
        else
        {
            TESObjectREFR* ref = input.ref;
            TextBox_14051f6c0 text = { FUN_141b41fe0(&input.animName) };
            void* logger = DAT_1458e0ae0;
            IdBox_14051f6c0 id = { input.ref->iFormID };
            const char* name = ref->GetFormEditorID();
            FUN_141262e90(logger, DAT_142c9f830, name, id.v, text.p);
        }
    }
    else
    {
        result = FUN_140f1e880(&input);
        if (!result)
            FUN_141262e90(DAT_1458e0ae0, DAT_142c9f930);
    }

    input.vptr = DAT_142c4a270;
    FUN_141b41e60(&input.eventName);
    FUN_141b41e60(&input.animName);
    FUN_14016a880(&input);
    return result;
}
}   // namespace f4m_14051f6c0

// @f4 0x14051f9d0
namespace f4m_14051f9d0 {
// Always true (a trivial override).
bool FUN_14051f9d0()
{
    return true;
}
}   // namespace f4m_14051f9d0

// @f4 0x14051f9e0
namespace f4m_14051f9e0 {
// Always true (a trivial override).
bool FUN_14051f9e0()
{
    return true;
}
}   // namespace f4m_14051f9e0

// @f4 0x14051f9f0
namespace f4m_14051f9f0 {
// Always true (a trivial override).
bool FUN_14051f9f0()
{
    return true;
}
}   // namespace f4m_14051f9f0

// @f4 0x14051fa00
namespace f4m_14051fa00 {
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

bool FUN_141b5ca80(const char* fileName);  // writes the archive profile to a file; false when profiling is off

// src: STRING "OutputArchiveProfile" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Writes the archive profile to the given file (default "ArchiveProfile.txt", ".txt" appended when missing).
bool Cmd_OutputArchiveProfile_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                      TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                      ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char fileName[512];
    strcpy_s(fileName, sizeof(fileName), "ArchiveProfile.txt");
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, fileName)) {
        strcpy_s(fileName, sizeof(fileName), "ArchiveProfile.txt");
    }
    if (!strstr(fileName, ".txt")) {
        strcat_s(fileName, sizeof(fileName), ".txt");
    }
    if (FUN_141b5ca80(fileName)) {
        DAT_1458e0ae0->FUN_141262e90("Outputting Archive profile to file %s", fileName);
    } else {
        DAT_1458e0ae0->FUN_141262e90("Archive profiling is not enabled");
    }
    return true;
}
}   // namespace f4m_14051fa00

// @f4 0x14051fb20
namespace f4m_14051fb20 {
uint64_t FUN_141262e90(uint64_t, uint64_t);

extern uint64_t DAT_1458e0ae0;
extern unsigned char DAT_142c9e92c[];
extern uint64_t DAT_145aa4278;

uint8_t FUN_14051fb20()
{
    const uint64_t value1 = DAT_1458e0ae0;
    FUN_141262e90(value1, reinterpret_cast<uintptr_t>(DAT_142c9e92c));
    const uint64_t value3 = DAT_145aa4278;
    *reinterpret_cast<uint8_t*>(value3 + 0x24) = 1;
    return 1;
}
}   // namespace f4m_14051fb20

// @f4 0x14051fb50
namespace f4m_14051fb50 {
extern void* DAT_1458d0ad8;
extern void* DAT_1458e0ae0;

void FUN_141262e90(void*, const char*);
void FUN_1412a7c30(void*);

bool FUN_14051fb50()
{
    FUN_141262e90(DAT_1458e0ae0, "Taking screenshot.");
    FUN_1412a7c30(DAT_1458d0ad8);
    return true;
}
}   // namespace f4m_14051fb50

// @f4 0x14051fb80
namespace f4m_14051fb80 {
template <class T>
struct SettingTAccess : SettingT<T> {
    static T* Get() {
        SettingT<T>::InitCollection();
        return SettingT<T>::pCollection;
    }
};

struct CollectionAccess : SettingCollection<Setting> {
    void DoWrite(const char* file) {
        if (file) {
            if (file != pSettingFile) {
                strcpy_s(pSettingFile, 260, file);
            }
        } else {
            pSettingFile[0] = 0;
        }
        if (Open(true)) {
            WriteSettings();
            Close();
        }
    }
};

bool FUN_14051fb80() {
    ((CollectionAccess*)(SettingCollection<Setting>*)SettingTAccess<INISettingCollection>::Get())->DoWrite(
        SettingTAccess<INISettingCollection>::Get()->pSettingFile);
    ((CollectionAccess*)(SettingCollection<Setting>*)SettingTAccess<INIPrefSettingCollection>::Get())->DoWrite(
        SettingTAccess<INIPrefSettingCollection>::Get()->pSettingFile);
    return true;
}
}   // namespace f4m_14051fb80

// @f4 0x14051fc50
namespace f4m_14051fc50 {
// Always true (a trivial override).
bool FUN_14051fc50()
{
    return true;
}
}   // namespace f4m_14051fc50

// @f4 0x14051fc60
namespace f4m_14051fc60 {
// Always true (a trivial override).
bool FUN_14051fc60()
{
    return true;
}
}   // namespace f4m_14051fc60

// @f4 0x14051fc70
namespace f4m_14051fc70 {
extern void* DAT_145a73360;

void FUN_140cdbd30(void*, int, int);

bool FUN_14051fc70()
{
    FUN_140cdbd30(DAT_145a73360, 0, 0);
    return true;
}
}   // namespace f4m_14051fc70

// @f4 0x14051fca0
namespace f4m_14051fca0 {
// src: PC_PDB_2019 0x14051fca0

struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

template <unsigned int INDEX_BITS, unsigned int FLAG_BITS>
class BSUntypedPointerHandle
{
public:
	unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class HandleManager;

template <class T, class Manager>
struct BSPointerHandleManagerInterface
{
	static BSPointerHandle<T> CreateHandle(T* apRef);
};

class Actor
{
public:
	unsigned char pad00[0x28];
	unsigned int uiRefCount;   // 28

	unsigned int QRefCount() const { return uiRefCount & 0x3FF; }
};

struct DetectionDebugData
{
	unsigned char pad00[0x2C];
	BSPointerHandle<Actor> hStatsActor;   // 2C
	bool bPrintStats;                     // 30
	bool bShowStats;                      // 31
};

class ConsoleLog
{
public:
	void PrintLine(const char* apFormat, ...);
};

extern DetectionDebugData* DAT_1458cee98;
extern Actor* DAT_145aa4388;
extern BSPointerHandle<Actor> DAT_1438cce04;
extern ConsoleLog* DAT_1458e0ae0;
extern const char DAT_142c9a4a0[];
extern const char DAT_142c9a4a4[];
extern __declspec(thread) bool DAT_146a8c830;

class Script
{
public:
	static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
	static bool FUN_14051fca0(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

inline BSPointerHandle<Actor> GetActorHandle(Actor* apActor)
{
	if (apActor && apActor->QRefCount() == 0)
		return DAT_1438cce04;
	return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
}

bool Script::FUN_14051fca0(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
	DAT_1458cee98->bShowStats = !DAT_1458cee98->bShowStats;
	Actor* pactor = 0;
	if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pactor))
		return false;
	if (!pactor)
		pactor = DAT_145aa4388;
	DAT_1458cee98->hStatsActor = GetActorHandle(pactor);
	if (DAT_146a8c830)
		DAT_1458e0ae0->PrintLine("AI Detection stats printing is  %s", DAT_1458cee98->bShowStats ? DAT_142c9a4a0 : DAT_142c9a4a4);
	return true;
}
}   // namespace f4m_14051fca0

// @f4 0x14051fdb0
namespace f4m_14051fdb0 {
struct SCRIPT_PARAMETER;  // src: PDB 1.10.155

extern "C" unsigned char DAT_1436cb328[];   // RTTI type descriptor of the reference's class
extern "C" unsigned char DAT_1436cc750[];   // RTTI type descriptor of the actor class
extern "C" const char DAT_142c9b0d0[];      // "%s refraction has been set to %f"
extern "C" void* DAT_1458e0ae0;             // g_console
extern "C" void* DAT_145aa4388;             // pPlayer.m_pObject
extern __declspec(thread) unsigned char DAT_146a8c830;  // console output enabled

typedef void* (__fastcall* Get3DFn)(void* pObject);
typedef void (__fastcall* SetRefractionFn)(void* pObject, bool bOn, float amount);

// Runtime helper behind dynamic_cast: object, vtable delta, source and target
// type descriptors, reference flag.
extern "C" void* FUN_142936c62(void* pObject, int iVfDelta, void* pSrcType, void* pTgtType, int bIsReference);
extern "C" bool FUN_1404e37d0(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                              unsigned int* auiOffset, void* apRefObject, void* apContainer,
                              void* apScript, void* apScriptLocals, float* afReturnValue);
extern "C" const char* FUN_14040bc60(void* apRefObject);
extern "C" void FUN_141262e90(void* pConsole, const char* pFormat, ...);
extern "C" void FUN_1427cd3f0(void* pObject, bool bFlag, float amount, bool bRecurse);

// Script::SetTargetRefraction  // src: PDB 1.10.155
bool FUN_14051fdb0(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                   void* apRefObject, void* apContainer, void* apScript,
                   void* apScriptLocals, float* afReturnValue, unsigned int* auiOffset)
{
    void* pNode;
    float famount[4];
    void* pObject = apRefObject;

    famount[0] = 0.0f;
    if (!FUN_1404e37d0(apParameters, apCompiledParams, auiOffset, pObject, apContainer,
                       apScript, apScriptLocals, famount))
        return false;

    float amount = famount[0];
    if (pObject == nullptr)
        pObject = DAT_145aa4388;

    // Clamp the parsed strength into [0, 1].
    if (!(amount >= 1.0f))
    {
        if (!(amount > 0.0f))
            amount = 0.0f;
    }
    else
    {
        amount = 1.0f;
    }

    famount[0] = amount;
    bool bOn = amount > 0.0f;

    // The reference itself carries the refraction when it is an actor.
    void* pActor = FUN_142936c62(pObject, 0, DAT_1436cb328, DAT_1436cc750, 0);
    if (pActor != nullptr)
    {
        ((SetRefractionFn)(*(void***)pActor)[0x740 / 8])(pActor, bOn, famount[0]);
    }
    else if (pObject != nullptr)
    {
        // Otherwise walk the reference's shader property tree.
        void** pVtable = *(void***)pObject;
        pNode = ((Get3DFn)pVtable[0x460 / 8])(pObject);
        if (pNode != nullptr)
        {
            FUN_1427cd3f0(pNode, false, 0.0f, false);
            FUN_1427cd3f0(pNode, false, 0.0f, true);
            FUN_1427cd3f0(pNode, bOn, famount[0], false);
        }
    }

    if (DAT_146a8c830 != 0 && pObject != nullptr)
    {
        void* pConsole = DAT_1458e0ae0;
        FUN_141262e90(pConsole, DAT_142c9b0d0, FUN_14040bc60(pObject), famount[0]);
    }

    return true;
}
}   // namespace f4m_14051fdb0

// @f4 0x14051ff60
namespace f4m_14051ff60 {
struct CommandParameter;
struct ObjectReference;
struct Script;
struct ScriptLocals;
struct Console;

struct AxisScales
{
    float x;
    float y;
    float z;
    float uniform;

    void Multiply(float direction)
    {
        x *= direction;
        y *= direction;
        z *= direction;
        uniform *= direction;
    }
};

extern AxisScales DAT_143848ca0;
extern Console* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;

bool FUN_1404e37d0(const CommandParameter* parameters, const void* scriptData,
    uint32_t* opcodeOffset, ObjectReference* reference, ObjectReference* container,
    Script* script, ScriptLocals* locals, ...);
void FUN_141262e90(Console* console, const char* message, ...);

bool FUN_14051ff60(const CommandParameter* parameters, const void* scriptData,
    ObjectReference* reference, ObjectReference* container, Script* script,
    ScriptLocals* locals, double* result, uint32_t* opcodeOffset)
{
    if (reference)
    {
        AxisScales scales = DAT_143848ca0;
        scales.Multiply(-1.0f);
        if (!FUN_1404e37d0(parameters, scriptData, opcodeOffset,
                reference, container, script, locals, &scales.x, &scales.y, &scales.z, &scales.uniform))
            return false;
    }
    else if (DAT_146a8c830)
    {
        FUN_141262e90(DAT_1458e0ae0, "No Reference Selected");
    }
    return true;
}
}   // namespace f4m_14051ff60
