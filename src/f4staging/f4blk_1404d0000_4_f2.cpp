// src/f4staging/f4blk_1404d0000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1404d41c0
namespace f4m_1404d41c0 {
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
    bool FUN_140d71d40();               // whether the actor is injured
    const char* FUN_14040bc60();        // the display name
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

// src: string in the executable (console command table: GetIsInjured, condition function)
bool Cmd_GetIsInjured_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            if (actor->FUN_140d71d40())
                result = 1.0f;
            if (DAT_146a8c830) {
                if (result != 0.0f) {
                    ConsoleLog* log = DAT_1458e0ae0;
                    log->FUN_141262e90("%s is injured", actor->FUN_14040bc60());
                } else {
                    ConsoleLog* log = DAT_1458e0ae0;
                    log->FUN_141262e90("%s is not injured", actor->FUN_14040bc60());
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_1404d41c0

// @f4 0x1404d4270
namespace f4m_1404d4270 {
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
    int32_t FUN_140dad340();            // the flying land request state (1: hasty, 2: crash)
    const char* FUN_14040bc60();        // the display name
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

// src: string in the executable (console command table: GetIsCrashLandRequest, condition function)
bool Cmd_GetIsCrashLandRequest_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            if (actor->FUN_140dad340() == 2)
                result = 1.0f;
            if (DAT_146a8c830) {
                if (result != 0.0f) {
                    ConsoleLog* log = DAT_1458e0ae0;
                    log->FUN_141262e90("%s is acting on a crash land request", actor->FUN_14040bc60());
                } else {
                    ConsoleLog* log = DAT_1458e0ae0;
                    log->FUN_141262e90("%s is not acting on a crash land request", actor->FUN_14040bc60());
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_1404d4270

// @f4 0x1404d4320
namespace f4m_1404d4320 {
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
    int32_t FUN_140dad340();            // the flying land request state (1: hasty, 2: crash)
    const char* FUN_14040bc60();        // the display name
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

// src: string in the executable (console command table: GetIsHastyLandRequest, condition function)
bool Cmd_GetIsHastyLandRequest_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            if (actor->FUN_140dad340() == 1)
                result = 1.0f;
            if (DAT_146a8c830) {
                if (result != 0.0f) {
                    ConsoleLog* log = DAT_1458e0ae0;
                    log->FUN_141262e90("%s is acting on a hasty land request", actor->FUN_14040bc60());
                } else {
                    ConsoleLog* log = DAT_1458e0ae0;
                    log->FUN_141262e90("%s is not acting on a hasty land request", actor->FUN_14040bc60());
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_1404d4320

// @f4 0x1404d43d0
namespace f4m_1404d43d0 {
class Actor;
class TESForm;
class BGSAssociationType;

// stand-in: BGSRelationship (only the association type is used here)
class BGSRelationship {
public:
    static BGSRelationship* FUN_1405891a0(TESForm* npc1, TESForm* npc2);   // the relationship between two NPCs

    uint8_t pad00[0x30];
    BGSAssociationType* m_associationType;  // 30
};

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
    const char* FUN_14040bc60();        // the display name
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

// src: string in the executable (console command table: HasAssociationType, condition function)
bool Cmd_HasAssociationType_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (!params.m_actionRef)
        return true;
    Actor* actor = params.m_actionRef->AsActor();
    Actor* other = (Actor*)param1;
    BGSAssociationType* type = (BGSAssociationType*)param2;
    if (!actor || !other || !type)
        return true;
    BGSRelationship* relationship = BGSRelationship::FUN_1405891a0(actor->m_baseObject, other->m_baseObject);
    if (relationship && type == relationship->m_associationType)
        result = 1.0f;
    if (DAT_146a8c830) {
        if (result) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("%s has the assocation to %s", actor->FUN_14040bc60(), other->FUN_14040bc60());
        } else {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("%s does not have the assocation to %s", actor->FUN_14040bc60(), other->FUN_14040bc60());
        }
    }
    return true;
}
}   // namespace f4m_1404d43d0

// @f4 0x1404d44d0
namespace f4m_1404d44d0 {
class Actor;
class TESForm;

// stand-in: BGSRelationship (only the association type is used here)
class BGSRelationship {
public:
    static BGSRelationship* FUN_1405891a0(TESForm* npc1, TESForm* npc2);   // the relationship between two NPCs

    bool FUN_1405888b0();               // whether the relationship is a family one
};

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
    const char* FUN_14040bc60();        // the display name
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

// src: string in the executable (console command table: HasFamilyRelationship, condition function)
bool Cmd_HasFamilyRelationship_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (!params.m_actionRef)
        return true;
    Actor* actor = params.m_actionRef->AsActor();
    Actor* other = (Actor*)param1;
    if (!actor || !other)
        return true;
    BGSRelationship* relationship = BGSRelationship::FUN_1405891a0(actor->m_baseObject, other->m_baseObject);
    if (relationship && relationship->FUN_1405888b0())
        result = 1.0f;
    if (DAT_146a8c830) {
        if (result) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("%s is a family member of %s", actor->FUN_14040bc60(), other->FUN_14040bc60());
        } else {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("%s is not a family member of %s", actor->FUN_14040bc60(), other->FUN_14040bc60());
        }
    }
    return true;
}
}   // namespace f4m_1404d44d0

// @f4 0x1404d45d0
namespace f4m_1404d45d0 {
struct RelationshipParticipant;
struct DiagnosticOutput;

struct RelationshipForm {
    uint8_t field_00[0x1a];
    uint8_t formType;
    uint8_t field_1b[0xe0 - 0x1b];
    RelationshipParticipant* participant;
};

struct Relationship {
    uint8_t field_00[0x20];
    RelationshipParticipant* parent;
};

struct ConditionContext {
    RelationshipForm* subject;
};

extern Relationship* FUN_1405891a0(RelationshipParticipant*, RelationshipParticipant*);
extern const char* FUN_14040bc60(RelationshipForm*);
extern void FUN_141262e90(DiagnosticOutput*, const char*, ...);
extern DiagnosticOutput* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;

inline RelationshipForm* AsParticipantForm(RelationshipForm* form)
{
    return form->formType == 0x41 ? form : 0;
}

bool FUN_1404d45d0(ConditionContext* context, RelationshipForm* other, void*, float* result)
{
    *result = 0.0f;

    if (!context->subject)
        return true;

    RelationshipForm* first = AsParticipantForm(context->subject);
    if (first && other) {
        RelationshipParticipant* participant = first->participant;
        Relationship* relationship = FUN_1405891a0(participant, other->participant);
        if (relationship && relationship->parent == participant)
            *result = 1.0f;

        if (DAT_146a8c830) {
            if (*result != 0.0f) {
                DiagnosticOutput* output = DAT_1458e0ae0;
                FUN_141262e90(output, "%s is the parent  of %s", FUN_14040bc60(first), FUN_14040bc60(other));
            } else if (relationship) {
                DiagnosticOutput* output = DAT_1458e0ae0;
                FUN_141262e90(output, "%s is the child of %s", FUN_14040bc60(first), FUN_14040bc60(other));
            } else {
                DiagnosticOutput* output = DAT_1458e0ae0;
                FUN_141262e90(output, "%s has no relationship to %s", FUN_14040bc60(first), FUN_14040bc60(other));
            }
        }
    }
    return true;
}
}   // namespace f4m_1404d45d0

// @f4 0x1404d4ea0
namespace f4m_1404d4ea0 {
// stand-in: what a condition function is evaluated on
struct ConditionCheckParams;

// stand-in: the player's radio state
struct PlayerRadio {
    uint8_t pad00[0x1ac];
    float m_frequency;                  // 1ac
};

extern PlayerRadio* DAT_1459d9dd0;      // the player's radio
float FUN_140cc1a60();                  // the frequency of the radio station that is playing

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetPlayerRadioFrequency, condition function)
bool Cmd_GetPlayerRadioFrequency_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = DAT_1459d9dd0->m_frequency;
    if (result == 3.402823466e+38f)
        result = FUN_140cc1a60();
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetPlayerRadioFrequency >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d4ea0
