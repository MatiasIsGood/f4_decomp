// src/f4staging/f4blk_1404d0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cmath>

// @f4 0x1404d03d0
namespace f4m_1404d03d0 {
// src: RTTI for the class names. These declarations describe the layout used by this condition.
enum FormType : uint8_t {
    kActorReference = 0x41,  // src: modding community
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;

private:
    // Reference members outside the form header are unmodeled here.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

class MagicTarget {
public:
    virtual ~MagicTarget();

private:
    uint64_t : 64;
};

// src: reasoned name for the vector populated by the movement query.
struct TurnVelocity {
    float x;
    float y;
    float z;
};

class ActorState {
public:
    virtual ~ActorState();
    virtual void MovementSlot1();
    virtual void MovementSlot2();
    virtual void MovementSlot3();
    virtual void MovementSlot4();
    virtual void MovementSlot5();
    virtual void MovementSlot6();
    virtual void MovementSlot7();
    virtual void GetTurnVelocity(TurnVelocity& velocity) const;  // src: reasoned name
};

class Actor : public TESObjectREFR, public ActorValueOwner, public MagicTarget, public ActorState {
};

struct ConditionCheckParams {  // src: RTTI symbol names
    TESObjectREFR* reference;
};

extern const float DAT_1459d9d2c;

// src: reasoned name from the signed turn velocity and the IsTurning script command.
bool EvaluateIsTurning(const ConditionCheckParams& params, const void*, const void*, float& result)
{
    memset(&result, 0, sizeof(result));
    TESObjectREFR* reference = params.reference;
    if (reference != nullptr) {
        Actor* actor = reference->formType == kActorReference ? static_cast<Actor*>(reference) : nullptr;
        if (actor != nullptr) {
            TurnVelocity velocity;
            static_cast<Actor*>(reference)->GetTurnVelocity(velocity);
            if (std::abs(velocity.z) > DAT_1459d9d2c) {
                if (velocity.z > 0.0f) {
                    result = 2.0f;
                } else {
                    result = 1.0f;
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_1404d03d0

// @f4 0x1404d0900
namespace f4m_1404d0900 {
// stand-in: the crime enemy data an actor's extra data keeps
struct CrimeEnemyData {
    void* m_first;                      // 00
    void* m_second;                     // 08
};

// stand-in: ExtraDataList (the extra data of a reference)
class ExtraDataList {
public:
    CrimeEnemyData* FUN_14008b7d0();    // the player crime enemy data
};

class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0x100 - 0x1b];
    ExtraDataList* m_extraList;         // 100
};

class Actor : public TESObjectREFR {};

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

// src: string in the executable (console command table: GetActorCrimePlayerEnemy, condition function)
bool Cmd_GetActorCrimePlayerEnemy_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            CrimeEnemyData* data = actor->m_extraList->FUN_14008b7d0();
            if (data && (data->m_second || data->m_first))
                result = 1.0f;
            if (DAT_146a8c830) {
                ConsoleLog* log = DAT_1458e0ae0;
                if (result != 0.0f)
                    log->FUN_141262e90("This actor is an enemy of player because of crime");
                else
                    log->FUN_141262e90("This actor is not an enemy of player because of crime");
            }
        }
    }
    return true;
}
}   // namespace f4m_1404d0900

// @f4 0x1404d09a0
namespace f4m_1404d09a0 {
class Actor;

// stand-in: TESPackage (only the package type is used here)
struct TESPackage {
    uint8_t pad00[0x24];
    uint8_t m_type;                     // 24
};

// stand-in: AIProcess
class AIProcess {
public:
    TESPackage* FUN_140e72bb0();        // the package the actor runs now
};

// stand-in: TESObjectREFR (only the form type and the display name are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    const char* FUN_14040bc60();        // the reference's display name

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the process is used here)
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x300 - 0x1b];
    AIProcess* m_currentProcess;        // 300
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

// src: string in the executable (console command table: GetActorAggroRadiusViolated, condition function)
bool Cmd_GetActorAggroRadiusViolated_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef && params.m_actionRef->AsActor()) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && actor->m_currentProcess && actor->m_currentProcess->FUN_140e72bb0()
                && actor->m_currentProcess->FUN_140e72bb0()->m_type == 0xe)
            result = 1.0f;
        if (DAT_146a8c830) {
            ConsoleLog* log = DAT_1458e0ae0;
            if (result > 0.0f)
                log->FUN_141262e90("%s has his aggro radius violated ", params.m_actionRef->FUN_14040bc60());
            else
                log->FUN_141262e90("%s does not have his aggro radius violated ", params.m_actionRef->FUN_14040bc60());
        }
    }
    return true;
}
}   // namespace f4m_1404d09a0

// @f4 0x1404d0a90
namespace f4m_1404d0a90 {
// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    const char* FUN_14040bc60();        // the display name

    uint8_t pad00[0xe0];
    TESForm* m_baseForm;                // e0
};

bool FUN_14014f1f0(uint8_t formType);   // whether objects of a form type can be carried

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

// src: string in the executable (console command table: IsCarryable, condition function)
bool Cmd_IsCarryable_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        if (FUN_14014f1f0(params.m_actionRef->m_baseForm->m_formType))
            result = 1.0f;
        if (DAT_146a8c830) {
            if (result > 0.0f) {
                ConsoleLog* log = DAT_1458e0ae0;
                log->FUN_141262e90("%s is carryable", params.m_actionRef->FUN_14040bc60());
            } else {
                ConsoleLog* log = DAT_1458e0ae0;
                log->FUN_141262e90("%s is not carryable ", params.m_actionRef->FUN_14040bc60());
            }
        }
    }
    return true;
}
}   // namespace f4m_1404d0a90
