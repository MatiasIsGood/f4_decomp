// src/f4staging/f4blk_1404d0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <stdlib.h>

// @f4 0x1404d8040
namespace f4m_1404d8040 {
class TESObjectREFR;

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the player character (only the dialogue input is used here)
struct PlayerCharacter {
    uint8_t pad00[0xd3c];
    int32_t m_dialogueInput;            // d3c
};

extern PlayerCharacter* DAT_145aa4388;              // the player

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetPlayerDialogueInput, condition function)
bool Cmd_GetPlayerDialogueInput_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    result = (float)DAT_145aa4388->m_dialogueInput;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Input was  %0.f", result);
    return true;
}
}   // namespace f4m_1404d8040

// @f4 0x1404d80b0
namespace f4m_1404d80b0 {
struct ConditionSubject;
struct ConditionArgument;
struct ConditionLogger;

struct Scene
{
    static const size_t FlagsOffset = 0x28;

    bool PlayerWalkedAway() const
    {
        const char* storage = reinterpret_cast<const char*>(this);
        const uint32_t flags = *reinterpret_cast<const uint32_t*>(storage + FlagsOffset);
        return (static_cast<uint8_t>(flags >> 9) & 1) ? true : false;
    }
};

struct Player
{
    typedef Scene* (*GetScene)(Player*);
    static const size_t GetSceneSlot = 0x2e0 / sizeof(GetScene);
    const GetScene* vtable;

    Scene* GetCurrentScene()
    {
        return vtable[GetSceneSlot](this);
    }
};

extern Player* DAT_145aa4388;
extern ConditionLogger* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;

void FUN_141262e90(ConditionLogger* logger, const char* format, ...);

bool FUN_1404d80b0(ConditionSubject*, const ConditionArgument*, const ConditionArgument*,
                   float* result)
{
    Scene* scene = DAT_145aa4388->GetCurrentScene();
    if (scene && scene->PlayerWalkedAway())
        *result = 1.0f;
    else
        *result = 0.0f;

    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "Player walkawayed away from scene  %0.f", *result);
    return true;
}
}   // namespace f4m_1404d80b0

// @f4 0x1404d8140
namespace f4m_1404d8140 {
// Stand-in for the engine's base form class: only the two fields this function reads are modelled.
// src: reasoned name (TESForm is the engine's base form type; the byte at 0x1a is the form-type id the code tests).
struct TESForm {
    void* vtbl;             // 0x000
    uint64_t unk08;         // 0x008
    uint64_t unk10;         // 0x010
    uint16_t unk18;         // 0x018
    uint8_t formType;       // 0x01a, form-type id
    uint8_t unk1B;          // 0x01b
    uint32_t unk1C;         // 0x01c
    uint64_t unk20;         // 0x020
    uint64_t unk28;         // 0x028
    uint64_t unk30;         // 0x030
    uint64_t unk38;         // 0x038
    uint64_t unk40;         // 0x040
    uint64_t unk48;         // 0x048
    uint64_t unk50;         // 0x050
    uint64_t unk58;         // 0x058
    uint64_t unk60;         // 0x060
    uint64_t unk68;         // 0x068
    uint64_t unk70;         // 0x070
    uint64_t unk78;         // 0x078
    uint64_t unk80;         // 0x080
    uint64_t unk88;         // 0x088
    uint64_t unk90;         // 0x090
    uint64_t unk98;         // 0x098
    uint64_t unkA0;         // 0x0a0
    uint64_t unkA8;         // 0x0a8
    uint64_t unkB0;         // 0x0b0
    uint64_t unkB8;         // 0x0b8
    uint64_t unkC0;         // 0x0c0
    uint64_t unkC8;         // 0x0c8
    uint64_t unkD0;         // 0x0d0
    uint64_t unkD8;         // 0x0d8
    uint64_t unkE0;         // 0x0e0
    uint64_t unkE8;         // 0x0e8
    uint64_t unkF0;         // 0x0f0
    uint64_t unkF8;         // 0x0f8
    uint64_t unk100;        // 0x100
    uint64_t unk108;        // 0x108
    uint64_t unk110;        // 0x110
    uint64_t unk118;        // 0x118
    uint64_t unk120;        // 0x120
    uint64_t unk128;        // 0x128
    uint32_t unk130;        // 0x130
    uint32_t stanceBits;    // 0x134, bits 11-13 hold the stance value
};

// The thread-local debug flag that gates the log message (the engine's thread-local log state).
extern __declspec(thread) uint8_t DAT_146a8c830;
// The log stream the message is written to.
extern void* DAT_1458e0ae0;
extern void FUN_141262e90(void* log, const char* format, ...);

// Reads the stance of the form reached through formRef, writes it as a float, and logs it when the
// thread-local debug flag is set. Returns true.
bool FUN_1404d8140(TESForm** formRef, uint32_t unkArg2, uint32_t unkArg3, float* out)
{
    int stance = 0;
    TESForm* form = *formRef;
    if (form)
    {
        TESForm* target = form->formType == 0x41 ? form : nullptr;
        if (target)
            stance = (target->stanceBits >> 11) & 7;
        else
            stance = 0;
    }

    float value = (float)stance;
    *out = value;
    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "Stance: %0.f", (double)value);
    return true;
}
}   // namespace f4m_1404d8140

// @f4 0x1404d81c0
namespace f4m_1404d81c0 {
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
    uint32_t GetGunState() const { return (m_flags >> 14) & 0xf; }

    uint8_t pad1b[0x134 - 0x1b];
    uint32_t m_flags;                   // 134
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

// src: string in the executable (console command table: GetActorGunState, condition function)
bool Cmd_GetActorGunState_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    Actor* actor = 0;
    if (params.m_actionRef)
        actor = params.m_actionRef->AsActor();
    result = (float)(int32_t)(actor ? actor->GetGunState() : 0);
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Gun State: %0.f", result);
    return true;
}
}   // namespace f4m_1404d81c0

// @f4 0x1404d8240
namespace f4m_1404d8240 {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the voice line length is used here)
class Actor : public TESObjectREFR {
public:
    uint8_t pad20[0x38c - 0x20];
    float m_voiceLineLength;            // 38c
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

inline Actor* AsActor(TESObjectREFR* ref) { return ref ? ref->AsActor() : 0; }

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetVoiceLineLength, condition function)
bool Cmd_GetVoiceLineLength_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    Actor* actor = AsActor(params.m_actionRef);
    result = actor ? actor->m_voiceLineLength : 0.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Voice Length: %0.f", result);
    return true;
}
}   // namespace f4m_1404d8240

// @f4 0x1404d82c0
namespace f4m_1404d82c0 {
class TESForm {
public:
    const void* const* vtable;
    void* unk08;
    uint32_t flags;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
};

class TESObjectREFR : public TESForm {
};

class Actor : public TESObjectREFR {
public:
    bool FUN_140db9040();
};

struct ConditionValue {
    float value;
};

struct ConsoleLog;

extern ConsoleLog* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;

void FUN_141262e90(ConsoleLog* log, const char* format, ...);

// Condition function: 1 when the subject actor has been activated by the player.
bool GetPlayerActivated(TESObjectREFR** subject, void*, void*, ConditionValue* result)  // src: STRING "GetPlayerActivated"
{
    ConditionValue cleared = {0.0f};
    *result = cleared;
    TESObjectREFR* ref = *subject;
    if (ref) {
        Actor* actor = ref->formType == 0x41 ? static_cast<Actor*>(ref) : 0;
        if (actor) {
            result->value = static_cast<float>(actor->FUN_140db9040());
        }
    }
    if (DAT_146a8c830) {
        FUN_141262e90(DAT_1458e0ae0, "Ref Activated: %0.f", result->value);
    }
    return true;
}
}   // namespace f4m_1404d82c0

// @f4 0x1404d8350
namespace f4m_1404d8350 {
uint64_t FUN_1400529a0(uint64_t);

uint8_t FUN_1404d8350(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    *reinterpret_cast<uint32_t*>(arg4) = 0;
    if (!(arg2 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
        if (!(value2 == 0)) {
            const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value2 + 0x34);
            if (!(value3 == 0)) {
                const uint64_t callResult1 = FUN_1400529a0(value2);
                if (!(static_cast<uint8_t>(callResult1) == 0)) {
                    *reinterpret_cast<uint32_t*>(arg4) = 0x3f800000;
                    return 1;
                }
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_1404d8350

// @f4 0x1404d83a0
namespace f4m_1404d83a0 {
extern "C" bool FUN_1400529a0(void* self);

extern "C" bool FUN_1404d83a0(void* self, void* arg2, uint32_t arg3, uint32_t* out)
{
    *out = 0;
    if (arg2 != nullptr) {
        void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x30);
        if (p != nullptr) {
            if (FUN_1400529a0(p)) {
                *out = 0x3F800000;
                return true;
            }
            return true;
        }
    }
    return true;
}
}   // namespace f4m_1404d83a0

// @f4 0x1404d83f0
namespace f4m_1404d83f0 {
struct FUN_1404d83f0_Data
{
    uint8_t unk00[0x32];
    uint8_t level; // 0x32
};

// Reasoned: condition-style getter: the data's level (0x32 of 0x30) as a float, 0 without data.
struct FUN_1404d83f0_Object
{
    bool FUN_1404d83f0(void* a, void* b, float* result) const;

    uint8_t             unk00[0x30];
    FUN_1404d83f0_Data* data; // 0x30
};

bool FUN_1404d83f0_Object::FUN_1404d83f0(void* a, void* b, float* result) const
{
    *result = 0.0f;
    if (data)
        *result = (float)data->level;
    return true;
}
}   // namespace f4m_1404d83f0

// @f4 0x1404d8420
namespace f4m_1404d8420 {
class Actor;

class TESObjectREFR
{
public:
    Actor* AsActor() { return cFormType == 0x41 ? (Actor*)this : 0; }

    char pad00[0x1a];
    unsigned char cFormType;
};

namespace MovementLargeDelta
{
    // a from- or to-state pair of movement enums
    struct StateEnums
    {
        uint32_t uiState;
        uint32_t uiDirection;

        bool operator==(const StateEnums& rhs) const { return uiState == rhs.uiState && uiDirection == rhs.uiDirection; }
    };

    struct IdleSelectionData
    {
        IdleSelectionData() { kFrom.uiState = 0; kFrom.uiDirection = 0; kTo.uiState = 0; kTo.uiDirection = 0; }

        bool operator==(const IdleSelectionData& rhs) const { return kFrom == rhs.kFrom && kTo == rhs.kTo; }

        StateEnums kFrom;
        StateEnums kTo;
    };
}

// unpack a condition parameter into a from-state and a to-state
bool FUN_1424f3490(uint32_t uiPacked, MovementLargeDelta::StateEnums& arFrom);
bool FUN_1424f34c0(uint32_t uiPacked, MovementLargeDelta::StateEnums& arTo);

class AIProcess
{
public:
    bool QPathingIdleSelectionEnums(MovementLargeDelta::IdleSelectionData& arData) const;

    char pad00[0xdf];
    unsigned char ucProcessLevel;
};

class Actor : public TESObjectREFR
{
public:
    char pad1b[0x300 - 0x1b];
    AIProcess* pCurrentProcess;

    AIProcess* GetProcess() const { return pCurrentProcess; }
};

struct ConditionCheckParams
{
    TESObjectREFR* pSubject;
};

namespace Script
{
    bool GetMovementIdleMatchesConditionFunction(ConditionCheckParams& arParams, void* apParam1, void* apParam2, float& afResult);
}

// src: PC_PDB_2019 0x1404d8420
bool Script::GetMovementIdleMatchesConditionFunction(ConditionCheckParams& arParams, void* apParam1, void* apParam2, float& afResult)
{
    // the result is cleared as a 32-bit integer zero (as in the game's other condition functions)
    *(uint32_t*)&afResult = 0;
    TESObjectREFR* pRef = arParams.pSubject;
    Actor* pActor = pRef ? pRef->AsActor() : 0;
    AIProcess* pProcess = pActor ? pActor->GetProcess() : 0;
    if (pProcess && pProcess->ucProcessLevel == 0)
    {
        MovementLargeDelta::IdleSelectionData kWanted;
        FUN_1424f3490((uint32_t)(uintptr_t)apParam1, kWanted.kFrom);
        FUN_1424f34c0((uint32_t)(uintptr_t)apParam2, kWanted.kTo);
        MovementLargeDelta::IdleSelectionData kCurrent;
        if (pProcess->QPathingIdleSelectionEnums(kCurrent) && kCurrent == kWanted)
            afResult = 1.0f;
    }
    return true;
}
}   // namespace f4m_1404d8420

// @f4 0x1404d8500
namespace f4m_1404d8500 {
class TESObjectREFR;

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the action being evaluated (its 4-byte data word read as float, int, 2 shorts or 4 bytes)
struct ActionInput {
    uint8_t pad00[0x24];
    union {
        float m_float;
        int32_t m_int;
        int16_t m_short[2];
        int8_t m_byte[4];
    } m_data;                           // 24
};

extern __declspec(thread) ActionInput* DAT_146a8c8a0;   // the action being evaluated on this thread

// src: string in the executable (console command table: GetActionData, condition function)
bool Cmd_GetActionData_Eval(ConditionCheckParams& params, uint32_t index, void* param2, float& result)
{
    ActionInput* action = DAT_146a8c8a0;
    result = action ? action->m_data.m_float : 0.0f;
    return true;
}
}   // namespace f4m_1404d8500

// @f4 0x1404d8540
namespace f4m_1404d8540 {
class TESObjectREFR;

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the action being evaluated (its 4-byte data word read as float, int, 2 shorts or 4 bytes)
struct ActionInput {
    uint8_t pad00[0x24];
    union {
        float m_float;
        int32_t m_int;
        int16_t m_short[2];
        int8_t m_byte[4];
    } m_data;                           // 24
};

extern __declspec(thread) ActionInput* DAT_146a8c8a0;   // the action being evaluated on this thread

// src: string in the executable (console command table: GetActionDataInt, condition function)
bool Cmd_GetActionDataInt_Eval(ConditionCheckParams& params, uint32_t index, void* param2, float& result)
{
    ActionInput* action = DAT_146a8c8a0;
    result = action ? (float)action->m_data.m_int : 0.0f;
    return true;
}
}   // namespace f4m_1404d8540

// @f4 0x1404d8580
namespace f4m_1404d8580 {
class TESObjectREFR;

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the action being evaluated (its 4-byte data word read as float, int, 2 shorts or 4 bytes)
struct ActionInput {
    uint8_t pad00[0x24];
    union {
        float m_float;
        int32_t m_int;
        int16_t m_short[2];
        int8_t m_byte[4];
    } m_data;                           // 24
};

extern __declspec(thread) ActionInput* DAT_146a8c8a0;   // the action being evaluated on this thread

// src: string in the executable (console command table: GetActionDataShort, condition function)
bool Cmd_GetActionDataShort_Eval(ConditionCheckParams& params, uint32_t index, void* param2, float& result)
{
    ActionInput* action = DAT_146a8c8a0;
    if (action && index <= 1)
        result = (float)action->m_data.m_short[index];
    return true;
}
}   // namespace f4m_1404d8580

// @f4 0x1404d85d0
namespace f4m_1404d85d0 {
class TESObjectREFR;

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the action being evaluated (its 4-byte data word read as float, int, 2 shorts or 4 bytes)
struct ActionInput {
    uint8_t pad00[0x24];
    union {
        float m_float;
        int32_t m_int;
        int16_t m_short[2];
        int8_t m_byte[4];
    } m_data;                           // 24
};

extern __declspec(thread) ActionInput* DAT_146a8c8a0;   // the action being evaluated on this thread

// src: string in the executable (console command table: GetActionDataByte, condition function)
bool Cmd_GetActionDataByte_Eval(ConditionCheckParams& params, uint32_t index, void* param2, float& result)
{
    ActionInput* action = DAT_146a8c8a0;
    if (action && index <= 3)
        result = (float)action->m_data.m_byte[index];
    return true;
}
}   // namespace f4m_1404d85d0

// @f4 0x1404d8620
namespace f4m_1404d8620 {
// FUN_1404d8620: condition function. When conditions are running for a context on this thread
// and a_bit is a valid bit index, sets a_result to 1.0 if that bit of the context's flags is set
// (as a positive signed value) and 0.0 otherwise.

struct ConditionContext
{
    unsigned char pad00[0x24];
    int flags;
};

extern __declspec(thread) ConditionContext* DAT_146a8c8a0;

bool FUN_1404d8620(void* a_subject, unsigned int a_bit, void* a_unused, float* a_result)
{
    ConditionContext* context = DAT_146a8c8a0;
    if (context && a_bit <= 31) {
        *a_result = static_cast<float>((context->flags & (1 << a_bit)) > 0);
    }
    return true;
}
}   // namespace f4m_1404d8620

// @f4 0x1404d8680
namespace f4m_1404d8680 {
uint64_t FUN_140b19c00(uint64_t);

uint8_t FUN_1404d8680(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    *reinterpret_cast<uint32_t*>(arg4) = 0;
    if (!(arg2 == 0)) {
        const uint64_t callResult1 = FUN_140b19c00(arg2);
        if (!(static_cast<uint8_t>(callResult1) == 0)) {
            *reinterpret_cast<uint32_t*>(arg4) = 0x3f800000;
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_1404d8680

// @f4 0x1404d8780
namespace f4m_1404d8780 {
extern float DAT_142c48d60;
extern void* DAT_1458e0ae0;
extern "C" uint32_t _tls_index;
void FUN_141262e90(void* sink, const char* fmt, ...);

struct Subject {
    uint8_t header[0x1a];
    uint8_t kind;
    uint8_t reserved[0x43c - 0x1b];
    uint32_t flags;
};
struct Owner { Subject* subject; };
extern "C" __declspec(thread) uint8_t DAT_146a8c830;

// src: string in the executable "GetAngryWithPlayer: %0.f"
bool GetAngryWithPlayer(Owner* self, void* a2, void* a3, float* out)
{
    Subject* subject = self->subject;
    float value;
    if (subject) {
        Subject* matched = (subject->kind == 0x41) ? subject : nullptr;
        if (matched) {
            uint8_t angry = (uint8_t)((matched->flags >> 11) & 1);
            if (angry)
                value = DAT_142c48d60;
            else
                value = 0.0f;
        } else {
            value = 0.0f;
        }
    } else {
        value = 0.0f;
    }
    *out = value;
    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "GetAngryWithPlayer: %0.f", value);
    return true;
}
}   // namespace f4m_1404d8780

// @f4 0x1404d8800
namespace f4m_1404d8800 {
struct TESForm;
struct Actor;
struct ConsoleLog;

// The value a condition function reports: a float that is cleared through its bits.
union ConditionResult {
    float value;
    uint32_t bits;
};

// What a condition function is run on.
struct ConditionSubject {
    TESForm* reference;
};

Actor* FUN_140eb5ce0(Actor* commander);
float FUN_14040f620(Actor* from, Actor* to, bool flag0, bool flag1);
void FUN_141262e90(ConsoleLog* log, const char* format, ...);

// The player.
extern Actor* DAT_145aa4388;
// Whether the calling thread echoes condition results to the console.
extern __declspec(thread) bool DAT_146a8c830;
extern ConsoleLog* DAT_1458e0ae0;

// Condition function: how far the player's commanded actor is from the player; zero when nobody is commanded.
// src: STRING "CommandDistance: %0.f" (reasoned name)
bool GetCommandDistance(ConditionSubject* subject, void* param1, void* param2, ConditionResult* result)
{
    result->bits = 0;
    Actor* commanded = FUN_140eb5ce0(DAT_145aa4388);
    if (commanded) {
        result->value = FUN_14040f620(commanded, DAT_145aa4388, false, false);
    }
    if (DAT_146a8c830) {
        FUN_141262e90(DAT_1458e0ae0, "CommandDistance: %0.f", result->value);
    }
    return true;
}
}   // namespace f4m_1404d8800

// @f4 0x1404d8970
namespace f4m_1404d8970 {
extern void* DAT_145aa4388;
extern void* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;
extern void* FUN_140eb5ce0(void* manager);
extern void* FUN_140e3b050(void* object);
extern int FUN_140e3b0b0(void* object);
extern void FUN_141262e90(void* console, const char* format, ...);
extern const char DAT_142c96d88[];
inline void* AsCommandFormType65(void* form)
{
    if (form)
        return *(static_cast<unsigned char*>(form) + 0x1a) == 0x41 ? form : 0;
    return 0;
}
// src: executable string TypeofCommand: %0.f identifies the command result.
bool ExecuteTypeofCommand(void** input, void* context, void* arguments, void* result)
{
    *static_cast<unsigned int*>(result) = 0;
    void* selected = AsCommandFormType65(*input);
    if (!selected)
        selected = FUN_140eb5ce0(DAT_145aa4388);
    if (selected) {
        void* object = *reinterpret_cast<void**>(static_cast<char*>(selected) + 0x300);
        if (object && (FUN_140e3b050(object) || FUN_140eb5ce0(DAT_145aa4388)))
            *static_cast<float*>(result) = static_cast<float>(FUN_140e3b0b0(object));
    }
    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, DAT_142c96d88, static_cast<double>(*static_cast<float*>(result)));
    return true;
}
}   // namespace f4m_1404d8970

// @f4 0x1404d8a40
namespace f4m_1404d8a40 {
// stand-in: what a condition function is evaluated on
struct ConditionCheckParams;

// stand-in: the speech challenge data of an info
class SpeechChallenge {
public:
    int32_t FUN_14061aa60();            // the success level of the challenge
};

// stand-in: TESTopicInfo
class TESTopicInfo {
public:
    uint8_t pad00[0x20];
    SpeechChallenge* m_challenge;       // 20
};

// stand-in: PlayerCharacter
class PlayerCharacter {
public:
    TESTopicInfo* FUN_140eb8c00();      // the info the player last said
};

extern PlayerCharacter* DAT_145aa4388;  // the player

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetSpeechChallengeSuccessLevel, condition function)
bool Cmd_GetSpeechChallengeSuccessLevel_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    TESTopicInfo* info = DAT_145aa4388->FUN_140eb8c00();
    if (info)
        result = (float)info->m_challenge->FUN_14061aa60();
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Success: %0.f", result);
    return true;
}
}   // namespace f4m_1404d8a40

// @f4 0x1404d8ac0
namespace f4m_1404d8ac0 {
// Debug-message sink and the thread-local verbosity switch used by the aim code.
extern void* DAT_1458e0ae0;
extern __declspec(thread) char DAT_146a8c830;

// src: the "GetInIronSights: %0.f" diagnostic string in the executable
extern "C" void FUN_141262e90(void* sink, const char* format, ...);

struct AimState {
    uint64_t head00;
    uint64_t head08;
    uint64_t head10;
    uint16_t head18;
    char formKind;          // 0x1a
    char unused1b;
    uint8_t reserved1c[0x118];
    uint32_t aimState;      // 0x134
};

struct AimContext {
    AimState* state;        // 0x00
};

bool GetInIronSights(AimContext* context, void* event, void* data, float& zoom)
{
    float result;
    AimState* state = context->state;
    if (state != nullptr)
    {
        AimState* match = (state->formKind == 'A') ? state : nullptr;
        if (match != nullptr)
        {
            unsigned phase = ((match->aimState >> 14) & 0xf) - 6;
            result = (phase & ~2u) == 0 ? 1.0f : 0.0f;
        }
        else
            result = 0.0f;
    }
    else
        result = 0.0f;
    zoom = result;

    if (DAT_146a8c830 != 0)
        FUN_141262e90(DAT_1458e0ae0, "GetInIronSights: %0.f", (double)result);
    return true;
}
}   // namespace f4m_1404d8ac0

// @f4 0x1404d8b50
namespace f4m_1404d8b50 {
class TESForm;

// stand-in: TBO_InstanceData (refcounted instance data of an object)
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    volatile long m_refCount;           // 08
};

// stand-in: BGSObjectInstance (an object with its instance data)
struct BGSObjectInstance {
    void FUN_1402f7b50(TESForm* object, TBO_InstanceData* data);    // the constructor

    TESForm* m_object;                  // 00
    TBO_InstanceData* m_instanceData;   // 08
};

// stand-in: the attack data key returned by FUN_140dffdd0
struct AttackStateKey {
    AttackStateKey(const AttackStateKey& other);

    uint32_t m_value;                   // 00
};

// stand-in: TESObjectREFR (only the form type is used here)
class Actor;
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    AttackStateKey FUN_140dffdd0(const BGSObjectInstance& weapon);  // the attack key for a weapon
    uint32_t FUN_140d8ea40(uint32_t key);                           // the ammo loaded in the weapon for a key
    const char* FUN_14040bc60();                                    // the display name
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

// src: string in the executable (console command table: GetLoadedAmmoCount, condition function)
bool Cmd_GetLoadedAmmoCount_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = 0;
    if (params.m_actionRef)
        actor = params.m_actionRef->AsActor();
    if (actor) {
        BGSObjectInstance weapon;
        weapon.FUN_1402f7b50(0, 0);
        result = (float)actor->FUN_140d8ea40(actor->FUN_140dffdd0(weapon).m_value);
        TBO_InstanceData* data = weapon.m_instanceData;
        if (data && _InterlockedDecrement(&data->m_refCount) == 0)
            delete data;
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Loaded ammo count for %s: %0.f", actor ? actor->FUN_14040bc60() : "<null>", result);
    return true;
}
}   // namespace f4m_1404d8b50

// @f4 0x1404d8c40
namespace f4m_1404d8c40 {
// stand-in: what a condition function is evaluated on
struct ConditionCheckParams;

// stand-in: TESTopicInfo
class TESTopicInfo {
public:
    int32_t FUN_140621cb0();            // the success level of the info's speech challenge
};

// stand-in: PlayerCharacter
class PlayerCharacter {
public:
    TESTopicInfo* FUN_140eb8c00();      // the info the player last said
};

extern PlayerCharacter* DAT_145aa4388;  // the player

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetInfoChallangeSuccess, condition function)
bool Cmd_GetInfoChallangeSuccess_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    TESTopicInfo* info = DAT_145aa4388->FUN_140eb8c00();
    if (info)
        result = (float)info->FUN_140621cb0();
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Success: %0.f", result);
    return true;
}
}   // namespace f4m_1404d8c40

// @f4 0x1404d8cc0
namespace f4m_1404d8cc0 {
class Actor;
class TESQuest;
class DialogueContext;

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
    bool FUN_140d71de0();               // whether the actor can't be asked for a rumor right now
};

// stand-in: the dialogue topic a rumor info belongs to
struct TESTopic {
    uint8_t pad00[0x40];
    TESQuest* m_ownerQuest;             // 40
};

// stand-in: a topic info found for a speaker
struct TESTopicInfo {
    uint8_t pad00[0x20];
    TESTopic* m_parentTopic;            // 20
};

// stand-in: the dialogue manager
class DialogueManager {
public:
    TESTopicInfo* FUN_1407fa8e0(void* target, int32_t type, DialogueContext* context, TESObjectREFR* speaker,
        void* arg5, void* arg6, void* arg7);    // finds a topic info of a dialogue type for the speaker
};

extern DialogueManager* DAT_1458d0778;  // the dialogue manager singleton
extern DialogueContext* DAT_145aa4388;  // the rumor dialogue context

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

// src: string in the executable (console command table: HasValidRumorTopic, condition function)
bool Cmd_HasValidRumorTopic_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    if (!actor || !actor->FUN_140d71de0()) {
        TESTopicInfo* info = DAT_1458d0778->FUN_1407fa8e0(0, 2, DAT_145aa4388, params.m_actionRef, 0, 0, 0);
        if (info) {
            TESQuest* quest = (TESQuest*)param1;
            if (!quest || (info->m_parentTopic && info->m_parentTopic->m_ownerQuest == quest))
                result = 1.0f;
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Has Rumor Topic: %0.f", result);
    return true;
}
}   // namespace f4m_1404d8cc0

// @f4 0x1404d8db0
namespace f4m_1404d8db0 {
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long iRefCount;
};

// A reference-counted pointer: the object is deleted when its count drops to zero.
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        Release(pObject);
    }

    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }

    T* pObject;
};

// An object form and its instance data.
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

class TESObjectWEAP : public TESForm
{
};

// Which equipped item an attack uses.
class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0) {}
    explicit BGSEquipIndex(unsigned int auiIndex) : uiIndex(auiIndex) {}

    unsigned int uiIndex;
};

class Actor : public TESObjectREFR
{
public:
    // Q14: declared throw() for the bytes: the game function has no exception frame although a temporary with a
    // destructor is alive across this call, which under /EHsc means the call could not throw.
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& akWeapon) const throw();
};

inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

// Only the first member is used here.
struct ConditionCheckParams
{
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
};

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;                // the console (ConsoleLog's pinstanceS)
extern __declspec(thread) bool DAT_146a8c830;  // condition results are printed to the console

class Script
{
public:
    static bool GetWeaponEquipIndexConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

// src: PC_PDB_2019 0x1404d8db0
bool Script::GetWeaponEquipIndexConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    Actor* pActor = arData.pActionRef ? AsActor(arData.pActionRef) : 0;
    afReturnValue = pActor ? static_cast<float>(pActor->GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(0, 0)).uiIndex) : -1.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->PrintLine("GetWeaponEquipIndex: %0.f", afReturnValue);
    return true;
}
}   // namespace f4m_1404d8db0

// @f4 0x1404d8ea0
namespace f4m_1404d8ea0 {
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
    bool FUN_140d87240();               // whether the actor carries more than it can
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


// src: string in the executable (console command table: IsOverEncumbered, condition function)
bool Cmd_IsOverEncumbered_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef && params.m_actionRef->AsActor()) {
        Actor* actor = params.m_actionRef->AsActor();
        result = actor && actor->FUN_140d87240() ? 1.0f : 0.0f;
    }
    return true;
}
}   // namespace f4m_1404d8ea0
