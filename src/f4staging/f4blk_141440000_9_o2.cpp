// src/f4staging/f4blk_141440000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141449000
namespace f4m_141449000 {
extern const char DAT_142db1680[];
int FormatTextBuffer(char* buffer, unsigned __int64 size, const char* format, ...);

struct BGSQuestObjective {
    uint8_t unk00[0x1f];
    uint8_t state;
};

class TESQuest;
BGSQuestObjective* FUN_1405d5fc0(TESQuest* quest, uint32_t index);
void FUN_141359110(TESQuest* quest, const char* message, void* context, uint32_t stackID, uint32_t severity);

struct QuestFunctions {
    bool FUN_141449000(uint32_t stackID, TESQuest* quest, uint32_t index);
};

// Returns whether the objective is completed or failed; logs unknown objectives.
bool QuestFunctions::FUN_141449000(uint32_t stackID, TESQuest* quest, uint32_t index) {
    BGSQuestObjective* objective = FUN_1405d5fc0(quest, index);
    if (objective) {
        bool done = objective->state == 4 || objective->state == 5;
        return done;
    }
    char buffer[0x104];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_142db1680, index);
    FUN_141359110(quest, buffer, this, stackID, 2);
    return false;
}
}   // namespace f4m_141449000

// @f4 0x1414490a0
namespace f4m_1414490a0 {
// GameScript::`anonymous namespace'::mem_Quest_Reset
// src: PC_PDB_2019 0x1414490a0
namespace BSScript {
class IVirtualMachine;
namespace ErrorLogger { enum Severity { kInfo = 0, kWarning, kError }; }
}

class TESForm
{
public:
    char pad[0x14];
    unsigned int formID; // +0x14
};

class TESQuest : public TESForm
{
public:
    char pad18[0xdc];
    volatile unsigned char ucFlags; // +0xf4
    void ResetQuest();
    bool IsRunning() const { unsigned char f = ucFlags; return f & 1; }
    bool StartsEnabled() const { unsigned char f = ucFlags >> 4; return f & 1; }
};

class BGSStoryTeller
{
public:
    void BeginStartUpQuest(TESQuest* apQuest);
    void BeginShutDownQuest(TESQuest* apQuest);
};
extern BGSStoryTeller* DAT_1458d0778; // BGSStoryTeller::pinstanceS

namespace GameScript {
unsigned int GetQuestFormIDToTrack(const BSScript::IVirtualMachine& arVM);
void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

namespace {
void FUN_1414490a0(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESQuest* apSelf)
{
    apSelf->ResetQuest();
    bool bStartEnabled = apSelf->StartsEnabled();
    if (apSelf->IsRunning() != bStartEnabled)
    {
        if (bStartEnabled)
            DAT_1458d0778->BeginStartUpQuest(apSelf);
        else
            DAT_1458d0778->BeginShutDownQuest(apSelf);
    }
    unsigned int uiFormID = apSelf->formID;
    if (GetQuestFormIDToTrack(*apVM) == uiFormID)
        LogFormError(apSelf, "Quest reset", apVM, auiStackID, BSScript::ErrorLogger::kInfo);
}
}
}

void (*keep_1414490a0)(BSScript::IVirtualMachine*, unsigned int, TESQuest*) = &GameScript::FUN_1414490a0;
}   // namespace f4m_1414490a0

// @f4 0x141449150
namespace f4m_141449150 {
namespace BSScript
{
class IVirtualMachine;
namespace ErrorLogger
{
enum Severity
{
    kInfo,
    kWarning,
    kError,
    kFatal
};
}
} // namespace BSScript

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned int GetFormID() const { return iFormID; }

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
};

enum QUEST_OBJECTIVE_STATE
{
    QUEST_OBJECTIVE_DORMANT,
    QUEST_OBJECTIVE_DISPLAYED,
    QUEST_OBJECTIVE_COMPLETED,
    QUEST_OBJECTIVE_COMPLETED_DISPLAYED,
    QUEST_OBJECTIVE_FAILED,
    QUEST_OBJECTIVE_FAILED_DISPLAYED
};

// src: PC_PDB_2019 (BGSQuestObjective)
class BGSQuestObjective
{
public:
    bool IsCompleted() const { return cState == QUEST_OBJECTIVE_COMPLETED || cState == QUEST_OBJECTIVE_COMPLETED_DISPLAYED; }
    bool IsFailed() const { return cState == QUEST_OBJECTIVE_FAILED || cState == QUEST_OBJECTIVE_FAILED_DISPLAYED; }
    bool IsCompletedOrFailed() const { return IsCompleted() || IsFailed(); }
    bool IsDisplayed() const { return cState == QUEST_OBJECTIVE_DISPLAYED || cState == QUEST_OBJECTIVE_COMPLETED_DISPLAYED || cState == QUEST_OBJECTIVE_FAILED_DISPLAYED; }
    void SetState(QUEST_OBJECTIVE_STATE aeState);

    char pad00[0x1f];
    unsigned char cState;
};

// src: PC_PDB_2019 (TESQuest)
class TESQuest : public TESForm
{
public:
    BGSQuestObjective* GetObjective(unsigned int auiIndex);
};

int FormatTextBuffer(char* apBuffer, unsigned __int64 auiBufferSize, const char* apFormat, ...);

namespace GameScript
{
void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);
unsigned int GetQuestFormIDToTrack(const BSScript::IVirtualMachine& arVM);

// src: PC_PDB_2019 0x141449150
void mem_Quest_SetObjectiveCompleted(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESQuest* apSelf, unsigned int arg1, bool arg2)
{
    BGSQuestObjective* pObjective = apSelf->GetObjective(arg1);
    if (pObjective)
    {
        if (arg2)
        {
            if (!pObjective->IsCompletedOrFailed())
                pObjective->SetState(pObjective->IsDisplayed() ? QUEST_OBJECTIVE_COMPLETED_DISPLAYED : QUEST_OBJECTIVE_COMPLETED);
        }
        else
        {
            if (pObjective->IsCompletedOrFailed())
                pObjective->SetState(pObjective->IsDisplayed() ? QUEST_OBJECTIVE_DISPLAYED : QUEST_OBJECTIVE_DORMANT);
        }
        if (GetQuestFormIDToTrack(*apVM) == apSelf->GetFormID())
        {
            char sbuffer[1024];
            FormatTextBuffer(sbuffer, 1024, "Objective %u %s", arg1, arg2 ? "completed" : "not completed");
            LogFormError(apSelf, sbuffer, apVM, auiStackID, BSScript::ErrorLogger::kInfo);
        }
    }
    else
    {
        char serrorBuffer[260];
        FormatTextBuffer(serrorBuffer, 260, "unknown quest objective %u", arg1);
        LogFormError(apSelf, serrorBuffer, apVM, auiStackID, BSScript::ErrorLogger::kError);
    }
}
} // namespace GameScript
}   // namespace f4m_141449150

// @f4 0x1414492b0
namespace f4m_1414492b0 {
// src: PC_PDB_2019 0x1414492b0
struct BGSQuestObjective_1414492b0 {
    uint64_t unk00; uint64_t unk08; uint64_t unk10;
    uint32_t unk18; uint16_t unk1C; uint8_t unk1E; uint8_t eType;
};
struct IVirtualMachine_1414492b0;
struct TESQuest_1414492b0 {
    uint64_t unk00; uint64_t unk08; uint32_t unk10; uint32_t formID14;
    uint8_t unk18[0xf4 - 0x18];
    volatile uint8_t flagsF4;
};
extern "C" {
BGSQuestObjective_1414492b0* FUN_1405d5fc0(TESQuest_1414492b0* quest, uint32_t objectiveID);
void FUN_140577840(BGSQuestObjective_1414492b0* objective, uint32_t state);
uint32_t FUN_14135bd00(const IVirtualMachine_1414492b0* vm);
void FUN_141359110(const TESQuest_1414492b0* form, const char* message, IVirtualMachine_1414492b0* vm, uint32_t stackID, uint32_t severity);
int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
}
extern char DAT_142db16c0[];
extern char DAT_142db16d0[];
extern char DAT_142db16e0[];
extern char DAT_142db1680[];

void FUN_1414492b0(IVirtualMachine_1414492b0* apVM, uint32_t auiStackID, TESQuest_1414492b0* apSelf, uint32_t arg1, bool arg2, bool arg3)
{
    BGSQuestObjective_1414492b0* objective = FUN_1405d5fc0(apSelf, arg1);
    if (objective) {
        uint8_t f = (uint8_t)(apSelf->flagsF4 >> (uint8_t)1);
        if ((uint8_t)(f & (uint8_t)1)) return;
        if (arg2) {
            uint8_t type = objective->eType;
            uint32_t adj = type - 1;
            if ((adj & 0xf9) != 0 || type == 7 || arg3)
                FUN_140577840(objective, 1);

        } else {
            FUN_140577840(objective, 0);
        }
        uint32_t expected = apSelf->formID14;
        if (FUN_14135bd00(apVM) != expected)
            return;
        char buffer[0x400];
        FUN_1400431d0(buffer, sizeof(buffer), DAT_142db16c0, arg1, arg2 ? DAT_142db16d0 : DAT_142db16e0);
        FUN_141359110(apSelf, buffer, apVM, auiStackID, 0);
    } else {
        char buffer[0x104];
        FUN_1400431d0(buffer, sizeof(buffer), DAT_142db1680, arg1);
        FUN_141359110(apSelf, buffer, apVM, auiStackID, 2);
    }
}
}   // namespace f4m_1414492b0

// @f4 0x141449400
namespace f4m_141449400 {
// src: PC_PDB_2019 0x141449400
struct BGSQuestObjective_141449400 {
    uint64_t unk00; uint64_t unk08; uint64_t unk10;
    uint32_t unk18; uint16_t unk1C; uint8_t unk1E; uint8_t state1F;
};
struct IVirtualMachine_141449400;
struct TESQuest_141449400 {
    uint64_t unk00; uint64_t unk08; uint32_t unk10; uint32_t formID14;
    uint8_t unk18[0xf4 - 0x18];
    volatile uint8_t flagsF4;
};
extern "C" {
BGSQuestObjective_141449400* FUN_1405d5fc0(TESQuest_141449400* quest, uint32_t objectiveID);
void FUN_140577840(BGSQuestObjective_141449400* objective, uint32_t state);
uint32_t FUN_14135bd00(const IVirtualMachine_141449400* vm);
void FUN_141359110(const TESQuest_141449400* form, const char* message, IVirtualMachine_141449400* vm, uint32_t stackID, uint32_t severity);
int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
}
extern char DAT_142c9c63c[];
extern char DAT_142db16c0[];
extern char DAT_142db16f0[];
extern char DAT_142db1680[];

void FUN_141449400(IVirtualMachine_141449400* apVM, uint32_t auiStackID, TESQuest_141449400* apSelf, uint32_t arg1, bool arg2)
{
    BGSQuestObjective_141449400* objective = FUN_1405d5fc0(apSelf, arg1);
    if (objective) {
        uint8_t f = (uint8_t)(apSelf->flagsF4 >> (uint8_t)1);
        if ((uint8_t)(f & (uint8_t)1)) return;
        if (arg2) {
            uint8_t state = objective->state1F;
            if (!((uint8_t)(state - 2) <= 3)) {
            bool one = (1 == state);
            if (one == false) one = (bool)(0);
            FUN_140577840(objective, one ? 5 : 4);

            }
        } else {
            FUN_140577840(objective, 0);
        }
        uint32_t expected = apSelf->formID14;
        if (FUN_14135bd00(apVM) != expected)
            return;
        char buffer[0x400];
        FUN_1400431d0(buffer, sizeof(buffer), DAT_142db16c0, arg1, arg2 ? DAT_142c9c63c : DAT_142db16f0);
        FUN_141359110(apSelf, buffer, apVM, auiStackID, 0);
    } else {
        char buffer[0x104];
        FUN_1400431d0(buffer, sizeof(buffer), DAT_142db1680, arg1);
        FUN_141359110(apSelf, buffer, apVM, auiStackID, 2);
    }
}
}   // namespace f4m_141449400

// @f4 0x1414498e0
namespace f4m_1414498e0 {
// FUN_1414498e0: quest-stopped handler: stops the quest's running stage when flagged, and when
// the quest is the one this task waits for, finishes the task with "Quest stopped".

struct StoppedQuest
{
    void FUN_1405d65c0(bool a_unk);
    void FUN_141359110(const char* a_reason, struct QuestWaitTask* a_task, unsigned int a_stackID, int a_unk);

    unsigned char pad00[0x14];
    unsigned int formID;
    unsigned char pad18[0xdc];
    unsigned char flags;
};

struct QuestWaitTask
{
    void FUN_1414498e0(unsigned int a_stackID, StoppedQuest* a_quest);
    unsigned int FUN_14135bd00();
};

void QuestWaitTask::FUN_1414498e0(unsigned int a_stackID, StoppedQuest* a_quest)
{
    if (a_quest->flags & 1) {
        a_quest->FUN_1405d65c0(false);
    }
    unsigned int questID = a_quest->formID;
    if (FUN_14135bd00() == questID) {
        a_quest->FUN_141359110("Quest stopped", this, a_stackID, 0);
    }
}
}   // namespace f4m_1414498e0

// @f4 0x141449960
namespace f4m_141449960 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 80 as "Quest".  src: STRING "Quest"
void FUN_141449960(Holder* holder)
{
    holder->sink->Report(80, "Quest");
}
}   // namespace f4m_141449960

// @f4 0x141449980
namespace f4m_141449980 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised
extern __declspec(thread) int32_t DAT_146a8c9c0; // allocation context of the current thread

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateScriptMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Saves the thread's allocation context on entry and puts it back on exit.
struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

// Type descriptor of a script value: a primitive kind, or a pointer to a complex type.
struct ScriptType
{
    enum Kind
    {
        kNone = 0,
        kString = 2,
        kInteger = 3,
        kFloat = 4,
        kBoolean = 5
    };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    explicit ScriptType(Kind kind) : encoding(0) { primitive.kind = kind; }
    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }
};

struct ScriptParameter
{
    const char* name;
    ScriptType type;
};

typedef void (*NativeCallback)();

// Layout of BSScript::NF_util::NativeFunctionBase followed by the callback of the NativeFunction classes.
struct NativeFunction
{
    const void* dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    ScriptParameter* parameters;
    uint16_t parameterCount;
    uint16_t parameterCapacity;
    uint32_t parameterFlags;
    bool isStatic;
    bool isCallableFromTasklets;
    bool isLatent;
    uint32_t userFlags;
    const char* documentation;
    NativeCallback callback;
};

struct VirtualMachine
{
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual void Method25();
    virtual void Method26();
    virtual void BindNativeMethod(NativeFunction* function);
    virtual void Method28();
    virtual void SetCallableFromTasklets(const char* scriptClass, const char* name, bool callable);
};

NativeFunction* FUN_14270da50(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);

void DAT_14144aa70();
extern const void* const DAT_142db17d8[];
void FUN_141448db0();
void DAT_14144aa80();
void DAT_14144aa90();
NativeFunction* FUN_14144b320(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void DAT_14144aab0();
extern const void* const DAT_142db1968[];
void FUN_141448e20();
extern const void* const DAT_142db1a48[];
void DAT_14144aac0();
extern const void* const DAT_142db1b18[];
void DAT_14144aad0();
void FUN_141448ec0();
void FUN_141448f60();
void FUN_141449000();
void DAT_14144aaf0();
void FUN_141448e40();
void DAT_14144ab20();
void DAT_14144ab50();
void DAT_14144ab80();
void FUN_1414490a0();
void DAT_14144abb0();
void DAT_14144abc0();
extern const void* const DAT_142db1c88[];
void FUN_141449550();
extern const void* const DAT_142db1d58[];
extern const void* const DAT_142db1e18[];
void FUN_141449150();
extern const void* const DAT_142db1ed8[];
void FUN_1414492b0();
extern const void* const DAT_142db1f98[];
void FUN_141449400();
void FUN_141449790();
extern const void* const DAT_142db2058[];
void FUN_1414498e0();
void DAT_14144abe0();
NativeFunction* FUN_14144b610(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
extern void *DAT_145adcff0;
extern char DAT_145adefb0;
void *FUN_141349720(void *);

inline NativeFunction* ConstructFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result)
{
    FUN_14270da50(function, name, scriptClass, false, 0);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    FUN_14270da50(function, name, scriptClass, false, 1);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructLatentFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                                NativeCallback callback, const void* baseDispatch,
                                                const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    ConstructFunction1(function, name, scriptClass, callback, baseDispatch, ScriptType::kBoolean, first);
    function->dispatch = dispatch;
    function->returnType = ScriptType(result);
    function->isLatent = true;
    return function;
}

inline NativeFunction* ConstructFunction2(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second)
{
    FUN_14270da50(function, name, scriptClass, false, 2);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    function->parameters[1].type = ScriptType(second);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructFunction3(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second, ScriptType::Kind third)
{
    FUN_14270da50(function, name, scriptClass, false, 3);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    function->parameters[1].type = ScriptType(second);
    function->parameters[2].type = ScriptType(third);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction0(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction0(function, name, scriptClass, callback, dispatch, result) : 0;
}

inline NativeFunction* NewFunction1(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction1(function, name, scriptClass, callback, dispatch, result, first) : 0;
}

inline NativeFunction* NewLatentFunction1(const char* name, const char* scriptClass, NativeCallback callback,
                                          const void* baseDispatch, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function
        ? ConstructLatentFunction1(function, name, scriptClass, callback, baseDispatch, dispatch, result, first)
        : 0;
}

inline NativeFunction* NewFunction2(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first,
                                    ScriptType::Kind second)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction2(function, name, scriptClass, callback, dispatch, result, first, second) : 0;
}

inline NativeFunction* NewFunction3(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first,
                                    ScriptType::Kind second, ScriptType::Kind third)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function
        ? ConstructFunction3(function, name, scriptClass, callback, dispatch, result, first, second, third)
        : 0;
}

typedef NativeFunction* (*ObjectFunctionConstructor)(NativeFunction* function, const char* name,
                                                     const char* scriptClass, NativeCallback callback,
                                                     VirtualMachine*& machine);

inline NativeFunction* NewObjectFunction(ObjectFunctionConstructor construct, const char* name,
                                         const char* scriptClass, NativeCallback callback, VirtualMachine*& machine)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? construct(function, name, scriptClass, callback, machine) : 0;
}

inline NativeFunction* ConstructLatentFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                                NativeCallback callback, const void* baseDispatch,
                                                const void* dispatch, ScriptType::Kind result)
{
    ConstructFunction0(function, name, scriptClass, callback, baseDispatch, ScriptType::kBoolean);
    function->dispatch = dispatch;
    function->returnType = ScriptType(result);
    function->isLatent = true;
    return function;
}

inline NativeFunction* NewLatentFunction0(const char* name, const char* scriptClass, NativeCallback callback,
                                          const void* baseDispatch, const void* dispatch, ScriptType::Kind result)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function
        ? ConstructLatentFunction0(function, name, scriptClass, callback, baseDispatch, dispatch, result)
        : 0;
}


void FUN_141449980(VirtualMachine*& machine)
{
    AllocationContext context;
    context.Enter(0x17);
    if (!DAT_145adcff0)
        DAT_145adcff0 = FUN_141349720(&DAT_145adefb0);
    machine->BindNativeMethod(NewFunction0("CompleteAllObjectives", "Quest", DAT_14144aa70, DAT_142db17d8, ScriptType::kNone));
    machine->BindNativeMethod(NewFunction0("CompleteQuest", "Quest", FUN_141448db0, DAT_142db17d8, ScriptType::kNone));
    machine->BindNativeMethod(NewFunction0("FailAllObjectives", "Quest", DAT_14144aa80, DAT_142db17d8, ScriptType::kNone));
    machine->BindNativeMethod(NewObjectFunction(FUN_14144b320, "GetAlias", "Quest", DAT_14144aa90, machine));
    machine->BindNativeMethod(NewFunction0("GetCurrentStageID", "Quest", DAT_14144aab0, DAT_142db1968, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction1("HasObjective", "Quest", FUN_141448e20, DAT_142db1a48, ScriptType::kBoolean, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction0("IsActive", "Quest", DAT_14144aac0, DAT_142db1b18, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("IsCompleted", "Quest", DAT_14144aad0, DAT_142db1b18, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction1("IsObjectiveCompleted", "Quest", FUN_141448ec0, DAT_142db1a48, ScriptType::kBoolean, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction1("IsObjectiveDisplayed", "Quest", FUN_141448f60, DAT_142db1a48, ScriptType::kBoolean, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction1("IsObjectiveFailed", "Quest", FUN_141449000, DAT_142db1a48, ScriptType::kBoolean, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction0("IsRunning", "Quest", DAT_14144aaf0, DAT_142db1b18, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction1("IsStageDone", "Quest", FUN_141448e40, DAT_142db1a48, ScriptType::kBoolean, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction0("IsStarting", "Quest", DAT_14144ab20, DAT_142db1b18, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("IsStopping", "Quest", DAT_14144ab50, DAT_142db1b18, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("IsStopped", "Quest", DAT_14144ab80, DAT_142db1b18, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("Reset", "Quest", FUN_1414490a0, DAT_142db17d8, ScriptType::kNone));
    machine->BindNativeMethod(NewFunction0("ResetSpeechChallenges", "Quest", DAT_14144abb0, DAT_142db17d8, ScriptType::kNone));
    machine->BindNativeMethod(NewFunction1("SetActive", "Quest", DAT_14144abc0, DAT_142db1c88, ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewLatentFunction1("SetCurrentStageID", "Quest", FUN_141449550, DAT_142db1d58, DAT_142db1e18, ScriptType::kBoolean, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction2("SetObjectiveCompleted", "Quest", FUN_141449150, DAT_142db1ed8, ScriptType::kNone, ScriptType::kInteger, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction3("SetObjectiveDisplayed", "Quest", FUN_1414492b0, DAT_142db1f98, ScriptType::kNone, ScriptType::kInteger, ScriptType::kBoolean, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction2("SetObjectiveFailed", "Quest", FUN_141449400, DAT_142db1ed8, ScriptType::kNone, ScriptType::kInteger, ScriptType::kBoolean));
    machine->BindNativeMethod(NewLatentFunction0("Start", "Quest", FUN_141449790, DAT_142db1b18, DAT_142db2058, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("Stop", "Quest", FUN_1414498e0, DAT_142db17d8, ScriptType::kNone));
    machine->BindNativeMethod(NewObjectFunction(FUN_14144b610, "UpdateCurrentInstanceGlobal", "Quest", DAT_14144abe0, machine));
    context.Leave();
}
}   // namespace f4m_141449980
