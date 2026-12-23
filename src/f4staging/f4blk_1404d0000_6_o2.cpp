// src/f4staging/f4blk_1404d0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x1404d6080
namespace f4m_1404d6080 {
class Actor;
class TESFaction;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    TESFaction* FUN_140d7ed10();        // the crime faction of the reference

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

const char* FUN_1401599b0(TESObjectREFR* ref);     // the name of a reference for console output

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool FUN_140da42e0(TESFaction* faction);    // whether one of the actor's crime factions cares about a faction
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

// src: string in the executable (console command table: GetInSharedCrimeFaction, condition function)
bool Cmd_GetInSharedCrimeFaction_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    TESObjectREFR* other = (TESObjectREFR*)param1;
    if (!params.m_actionRef || !other)
        return true;
    Actor* actor = params.m_actionRef->AsActor();
    if (!actor)
        return true;
    if (actor->FUN_140da42e0(other->FUN_140d7ed10())) {
        result = 1.0f;
        if (DAT_146a8c830) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("%s has a crime faction that cares about %s", FUN_1401599b0(actor), FUN_1401599b0(other));
        }
    } else if (DAT_146a8c830) {
        ConsoleLog* log = DAT_1458e0ae0;
        log->FUN_141262e90("%s does not have a crime faction that cares about %s", FUN_1401599b0(actor), FUN_1401599b0(other));
    }
    return true;
}
}   // namespace f4m_1404d6080

// @f4 0x1404d6480
namespace f4m_1404d6480 {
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
    int32_t FUN_140e448b0();            // the type of bump the actor is in (0 small)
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


// src: string in the executable (console command table: IsSmallBump, condition function)
bool Cmd_IsSmallBump_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && actor->m_currentProcess && actor->m_currentProcess->FUN_140e448b0() == 0)
            result = 1.0f;
    }
    return true;
}
}   // namespace f4m_1404d6480

// @f4 0x1404d64e0
namespace f4m_1404d64e0 {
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

bool FUN_140db8730(TESForm* actor);

bool FUN_1404d64e0(ConditionCheckParams* params, void* param1, void* param2, float* result)
{
    *(unsigned int*)result = 0;
    TESForm* subject = params->subject;
    if (subject)
    {
        TESForm* actor = subject->formType == 0x41 ? subject : 0;
        if (actor && FUN_140db8730(actor))
            *result = 1.0f;
    }
    return true;
}
}   // namespace f4m_1404d64e0

// @f4 0x1404d6530
namespace f4m_1404d6530 {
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
    int32_t FUN_140dfe4e0();            // the actor's combat state
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


// src: string in the executable (console command table: GetCombatState, condition function)
bool Cmd_GetCombatState_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor)
            result = (float)actor->FUN_140dfe4e0();
    }
    return true;
}
}   // namespace f4m_1404d6530

// @f4 0x1404d6580
namespace f4m_1404d6580 {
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
    bool FUN_140e00a20(uint32_t state);  // whether the actor is in an attack state
};

extern uint32_t DAT_1436e000c;          // the attacking state

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


// src: string in the executable (console command table: IsAttacking, condition function)
bool Cmd_IsAttacking_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor)
            result = actor->FUN_140e00a20(DAT_1436e000c) ? 1.0f : 0.0f;
    }
    return true;
}
}   // namespace f4m_1404d6580

// @f4 0x1404d65e0
namespace f4m_1404d65e0 {
class Actor;

// Only the form type byte is needed here.
class TESForm {
public:
    uint8_t pad[0x1a];
    uint8_t formType;
};

// The subject the query is run on.
struct QuerySubject {
    TESForm* form;
};

bool FUN_140e00bc0(Actor* actor);

// Writes 1.0 when the subject is an actor for which FUN_140e00bc0 holds, otherwise 0.0; always succeeds.
bool FUN_1404d65e0(QuerySubject* subject, void* param1, void* param2, float* result)
{
    *(uint32_t*)result = 0;
    TESForm* form = subject->form;
    if (form) {
        Actor* actor = form->formType == 0x41 ? (Actor*)form : 0;
        if (actor)
            *result = FUN_140e00bc0(actor) ? 1.0f : 0.0f;
    }
    return true;
}
}   // namespace f4m_1404d65e0

// @f4 0x1404d6640
namespace f4m_1404d6640 {
extern "C" bool FUN_140e00c10(void* obj);
extern "C" { extern const float DAT_142c48d60; }

// Node carrying a one-byte type tag at offset 0x1a.
struct TaggedNode {
    char reserved[0x1a];
    char typeTag;
};

// Container whose first member points at the node list head.
struct TaggedNodeList {
    TaggedNode* head;
};

bool FUN_1404d6640(TaggedNodeList* a1, void* a2, void* a3, float* out) {
    float value = 0.0f;
    *out = value;
    if (a1->head) {
        TaggedNode* node = a1->head;
        TaggedNode* tagged = (node->typeTag == 'A') ? node : nullptr;
        if (!tagged)
            return true;
        if (FUN_140e00c10(tagged))
            value = DAT_142c48d60;
        else
            value = 0.0f;
        *out = value;
    }
    return true;
}
}   // namespace f4m_1404d6640

// @f4 0x1404d6780
namespace f4m_1404d6780 {
struct TESForm {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Actor : TESForm {
};

// The form as an actor (form type 0x41), or null when it is something else or missing.
inline Actor* AsActor(TESForm* form) throw()
{
    if (form) {
        return form->formType == 0x41 ? static_cast<Actor*>(form) : 0;
    }
    return 0;
}

// The value a condition function reports: a float that is cleared through its bits.
union ConditionResult {
    float value;
    uint32_t bits;
};

// What a condition function is run on.
struct ConditionSubject {
    TESForm* reference;
};

bool FUN_140dfeab0(Actor* actor, Actor* other) throw();

// Condition function: 1 when the subject and the target are both actors and FUN_140dfeab0 holds for them.
bool FUN_1404d6780(ConditionSubject* subject, TESForm* target, void* param2, ConditionResult* result)
{
    result->bits = 0;
    Actor* actor = AsActor(subject->reference);
    Actor* other = AsActor(target);
    if (actor && other && FUN_140dfeab0(actor, other)) {
        result->value = 1.0f;
    }
    return true;
}
}   // namespace f4m_1404d6780

// @f4 0x1404d67e0
namespace f4m_1404d67e0 {
// stand-in: IAnimationGraphManagerHolder (what owns animation graphs)
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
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
    virtual bool GetGraphVariableInt(const BSFixedString& name, int32_t& value) const;   // a0
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    uint8_t pad00[0x48];
    IAnimationGraphManagerHolder m_animGraphHolder;     // 48
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// src: string in the executable (console command table: GetGraphVariableInt, condition function)
bool Cmd_GetGraphVariableInt_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef && param1) {
        int32_t value = 0;
        if (params.m_actionRef->m_animGraphHolder.GetGraphVariableInt(*(const BSFixedString*)param1, value)) {
            result = (float)value;
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace f4m_1404d67e0

// @f4 0x1404d6840
namespace f4m_1404d6840 {
struct ContextType;

class ValueProvider
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual bool unknown098(ContextType* context, float* value);
};

struct ObjectStruct
{
    uint8_t unknown000[0x48];
    ValueProvider unknown048;
};

bool FUN_1404d6840(ObjectStruct* const& object, ContextType* context, uint32_t flags, float& outValue)
{
    outValue = 0;
    if (object && context)
    {
        float value = 0.0f;
        if (object->unknown048.unknown098(context, &value))
        {
            outValue = value;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1404d6840

// @f4 0x1404d68a0
namespace f4m_1404d68a0 {
// Thread-local switch that turns the verbose linked-ref tracing on.
extern __declspec(thread) bool DAT_146a8c830;

void* FUN_14008dc80(void* owner, void* keyword, bool recurse);
void FUN_141262e90(void* log, const char* format, ...);
extern void* DAT_1458e0ae0;

// An object whose linked-ref list is owned by another object at +0x100.
struct LinkedRefCandidate {
    char reserved[0x100];
    void* listOwner;          // +0x100
};

// Answers whether the reference reaches the keyword through a linked reference.
// func_1404d68a0: the flag result is written as 0.0f or 1.0f and the call always succeeds.
bool FUN_1404d68a0(void** request, void* keyword, bool unused, float* result)
{
    *result = 0.0f;
    if (*request != 0) {
        LinkedRefCandidate* candidate = (LinkedRefCandidate*)*request;
        if (FUN_14008dc80(candidate->listOwner, keyword, false) != 0) {
            *result = 1.0f;
        }
    }
    if (DAT_146a8c830) {
        FUN_141262e90(DAT_1458e0ae0, "HasLinkedRef >> %0.2f", *result);
    }
    return true;
}
}   // namespace f4m_1404d68a0

// @f4 0x1404d6920
namespace f4m_1404d6920 {
struct TESFileArray;
struct TESObjectCELL;
struct TESBoundObject;
struct LoadedReferenceData;
struct BGSInventoryList;
struct ExtraDataList;

struct FormHeader {
    const void* dispatch;
    TESFileArray* sourceFiles;
    uint32_t flags;
    uint32_t id;
    uint16_t inGameFlags;
    uint8_t type;
};

struct HandleRefObject {
    const void* dispatch;
    uint32_t refCount;
};

struct SinkArrayStorage {
    void** data;
    uint32_t capacity;
};

struct SinkArray {
    SinkArrayStorage storage;
    uint32_t size;
};

struct EventSourceLayout {
    uint32_t lockOwner;
    uint32_t lockCount;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    int8_t notifying;
};

struct __declspec(align(16)) ReferencePoint {
    float x;
    float y;
    float z;
};

struct ReferenceTransform {
    ReferencePoint angle;
    ReferencePoint location;
    TESBoundObject* objectReference;
};

struct TESObjectREFR {
    FormHeader form;
    HandleRefObject handle;
    const void* inactiveGraphSink;
    const void* animationGraphSink;
    const void* inventoryEventSink;
    const void* animationGraphManager;
    const void* keywordForm;
    const void* actorValueOwner;
    EventSourceLayout actorValueEvents;
    TESObjectCELL* parentCell;
    ReferenceTransform transform;
    LoadedReferenceData* loadedData;
    BGSInventoryList* inventoryList;
    ExtraDataList* extraList;
    uint16_t scale;
    int8_t modelState;
    bool predestroyed;
};

struct AIProcess;
struct BGSLocation;
struct SpellDispelData;

struct MagicTargetState {
    const void* dispatch;
    SpellDispelData* postUpdateDispelList;
    int8_t flags;
};

struct MovementState {
    const void* dispatch;
    uint32_t movementFlags;
    uint32_t actionFlags;
};

struct Actor : TESObjectREFR {
    MagicTargetState magicTarget;
    MovementState actorState;
    const void* movementDataSink;
    const void* transformDeltaSink;
    const void* subGraphActivationSink;
    const void* moveFinishSink;
    const void* nonSupportContactSink;
    const void* characterStateSink;
    const void* postAnimationUpdate;
    EventSourceLayout movementMessageUpdates;
    EventSourceLayout perkValueChanges;
    EventSourceLayout perkEntryUpdates;
    EventSourceLayout actorCPMEvents;
    uint32_t actorFlags;
    float updateTargetTimer;
    float editorLocationPosition[3];
    float editorLocationRotation[3];
    FormHeader* editorLocationForm;
    BGSLocation* editorLocation;
    AIProcess* currentProcess;
};

struct ConditionCheckParams {
    TESObjectREFR* actionRef;
};

float FUN_140e3a470(AIProcess* process);

static Actor* AsActor(TESObjectREFR* reference)
{
    const uint8_t actorFormType = 0x41;
    return reference->form.type == actorFormType ? static_cast<Actor*>(reference) : nullptr;
}

// Script registration: GetActivationHeight.
extern "C" bool FUN_1404d6920(ConditionCheckParams& params, void*, void*, float& result)
{
    result = 0.0f;
    Actor* actor = params.actionRef ? AsActor(params.actionRef) : nullptr;
    if (actor) {
        AIProcess* process = actor->currentProcess;
        if (process)
            result = FUN_140e3a470(process);
    }
    return true;
}
}   // namespace f4m_1404d6920

// @f4 0x1404d6970
namespace f4m_1404d6970 {
// stand-in: TESObjectREFR (only the form fields used here)
class TESObjectREFR {
public:
    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0xe0 - 0x1b];
    TESObjectREFR* m_baseObject;        // e0
};

// stand-in: SpellItem (only the casting perk is used here)
struct SpellItem {
    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0x128 - 0x1b];
    const void* m_castingPerk;          // 128
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// src: string in the executable (console command table: SpellHasCastingPerk, condition function)
bool Cmd_SpellHasCastingPerk_Eval(ConditionCheckParams& params, const void* perk, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef && perk) {
        const SpellItem* spell = (const SpellItem*)params.m_actionRef->m_baseObject;
        if (spell->m_formType == 0x19)
            result = spell->m_castingPerk == perk ? 1.0f : 0.0f;
    }
    return true;
}
}   // namespace f4m_1404d6970

// @f4 0x1404d69c0
namespace f4m_1404d69c0 {
class BGSKeyword;

// stand-in: TESForm (virtuals up to 0x180)
class TESForm {
public:
    virtual ~TESForm();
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
    virtual bool vf180();               // 180: whether the form is a magic item

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BGSKeywordForm (the keywords of a form)
class BGSKeywordForm {
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(BGSKeyword* keyword, void* data);   // 08
};

// stand-in: MagicItem
class MagicItem : public TESForm {
public:
    uint8_t pad20[0x80 - 0x20];
    BGSKeywordForm m_keywordForm;       // 80
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    uint8_t pad00[0xe0];
    TESForm* m_baseForm;                // e0
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


// src: string in the executable (console command table: EPMagic_SpellHasKeyword, condition function)
bool Cmd_EPMagic_SpellHasKeyword_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef && params.m_actionRef->m_baseForm->vf180() && param1)
        result = (float)((MagicItem*)params.m_actionRef->m_baseForm)->m_keywordForm.HasKeyword((BGSKeyword*)param1, 0);
    return true;
}
}   // namespace f4m_1404d69c0

// @f4 0x1404d6a40
namespace f4m_1404d6a40 {
// stand-in: EffectSetting (a magic effect)
struct EffectSetting {
    uint8_t pad00[0x80];
    void* m_skill;                      // 80: the actor value of the effect's skill
};

// stand-in: EffectItem (an effect of a magic item)
struct EffectItem {
    uint8_t pad00[0x10];
    EffectSetting* m_effectSetting;     // 10
};

// stand-in: TESForm (virtuals up to 0x180)
class TESForm {
public:
    virtual ~TESForm();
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
    virtual bool vf180();               // 180: whether the form is a magic item

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: MagicItem
class MagicItem : public TESForm {
public:
    EffectItem* FUN_140079080(uint32_t type, bool checkConditions);   // the costliest effect of the item
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    uint8_t pad00[0xe0];
    TESForm* m_baseForm;                // e0
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


// src: string in the executable (console command table: EPMagic_SpellHasSkill, condition function)
bool Cmd_EPMagic_SpellHasSkill_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef && params.m_actionRef->m_baseForm->vf180() && param1)
    {
        MagicItem* item = (MagicItem*)params.m_actionRef->m_baseForm;
        result = item->FUN_140079080(5, false)->m_effectSetting->m_skill == param1 ? 1.0f : 0.0f;
    }
    return true;
}
}   // namespace f4m_1404d6a40

// @f4 0x1404d6ad0
namespace f4m_1404d6ad0 {
extern uint64_t DAT_145aa4388;
extern float DAT_142c48d60;

uint8_t FUN_1404d6ad0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    *reinterpret_cast<uint32_t*>(arg4) = 0;
    const uint64_t value2 = DAT_145aa4388;
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value2 + 0xdff);
    if (!((value3 & 8) == 0)) {
        const float value4 = DAT_142c48d60;
        *reinterpret_cast<float*>(arg4) = value4;
        return 1;
    }
    *reinterpret_cast<float*>(arg4) = _mm_cvtss_f32(_mm_setzero_ps());
    return 1;
}
}   // namespace f4m_1404d6ad0

// @f4 0x1404d6b10
namespace f4m_1404d6b10 {
struct ConditionContext;
struct Form;

class FormMatcher
{
public:
    virtual ~FormMatcher();
    virtual bool Contains(Form* form, bool includeInactive);
};

struct FormCollection
{
    uint8_t collectionHeader[0x48];
    FormMatcher matcher;
};

struct ConditionState
{
    uint8_t precedingState[0xd18];
    FormCollection* collection;
};

extern ConditionState* DAT_145aa4388;

bool FUN_1404d6b10(ConditionContext* context, Form* form, uint32_t option, float* result)
{
    *result = 0.0f;
    if (form)
    {
        FormCollection* collection = DAT_145aa4388->collection;
        *result = collection && collection->matcher.Contains(form, false) ? 1.0f : 0.0f;
    }
    return true;
}
}   // namespace f4m_1404d6b10

// @f4 0x1404d6bf0
namespace f4m_1404d6bf0 {
struct Form_1404d6bf0 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

extern "C" {
extern __declspec(thread) uint8_t DAT_146a8c830;
extern void* DAT_1458e0ae0;
bool FUN_140d97220(Form_1404d6bf0* form);
void FUN_141262e90(void* logger, const char* fmt, ...);
}

static inline Form_1404d6bf0* AsActor_1404d6bf0(Form_1404d6bf0* f) {
    return (f->formType == 0x41) ? f : 0;
}

// Evaluates condition Is_Fleeing on target actor and writes 0 or 1 float result.
// src: reasoned name
bool EvalCondition_1404d6bf0(Form_1404d6bf0** refPtr, void* a2, void* a3, float* outVal)
{
    *outVal = 0.0f;
    if (*refPtr != NULL) {
        Form_1404d6bf0* actor = AsActor_1404d6bf0(*refPtr);
        if (actor != NULL && FUN_140d97220(actor)) {
            *outVal = 1.0f;
        }
    }
    if (DAT_146a8c830 != 0) {
        FUN_141262e90(DAT_1458e0ae0, "Is Fleeing >> %0.2f", (double)*outVal);
    }
    return true;
}
}   // namespace f4m_1404d6bf0

// @f4 0x1404d6c70
namespace f4m_1404d6c70 {
// stand-in: TESFaction
class TESFaction;

// stand-in: PlayerCharacter
class PlayerCharacter {
public:
    uint32_t FUN_140eb4780(TESFaction* faction);    // value of the items stolen from a faction that no crime was reported for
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

// src: string in the executable (console command table: GetStolenItemValueNoCrime, condition function)
bool Cmd_GetStolenItemValueNoCrime_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (param1)
        result = (float)DAT_145aa4388->FUN_140eb4780((TESFaction*)param1);
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Stolen Item Value no Crime is >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d6c70

// @f4 0x1404d6cf0
namespace f4m_1404d6cf0 {
// stand-in: TESFaction
class TESFaction;

// stand-in: PlayerCharacter
class PlayerCharacter {
public:
    uint32_t FUN_140eb4830(TESFaction* faction);    // value of the items stolen from a faction with a crime reported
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

// src: string in the executable (console command table: GetStolenItemValue, condition function)
bool Cmd_GetStolenItemValue_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (param1)
        result = (float)DAT_145aa4388->FUN_140eb4830((TESFaction*)param1);
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Stolen Item Value Crime is >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d6cf0

// @f4 0x1404d6d70
namespace f4m_1404d6d70 {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: BGSAttackData
struct BGSAttackData {
    uint8_t pad00[0x38];
    void* m_attackType;                 // 38: the attack type keyword
};

// stand-in: a smart pointer to attack data
struct BGSAttackDataPtr {
    BGSAttackData* m_ptr;               // 00
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    BGSAttackDataPtr& FUN_140e00290();  // the data of the attack the actor is doing
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


// src: string in the executable (console command table: IsAttackType, condition function)
bool Cmd_IsAttackType_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            BGSAttackData* attack = actor->FUN_140e00290().m_ptr;
            result = (float)(attack && attack->m_attackType == param1);
        }
    }
    return true;
}
}   // namespace f4m_1404d6d70

// @f4 0x1404d6de0
namespace f4m_1404d6de0 {
struct Object_1404d6de0
{
    char pad00[0x1a];
    uint8_t type;               // 0x1a
    char pad1b[0x300 - 0x1b];
    void* process;              // 0x300
};

struct Handle_1404d6de0
{
    Object_1404d6de0* object;
};

struct Result_1404d6de0
{
    char pad00[0x10];
    uint8_t hit;                // 0x10
    char pad11[0xf];
};

extern float DAT_145b5b6d0;
extern float DAT_142c48d60;

void FUN_140717010(Result_1404d6de0* self);
void* FUN_140e72d30(void* process);
void FUN_140e28af0(void* process, Object_1404d6de0* object, void* target, Result_1404d6de0* result, float f, bool a, bool b, bool c);

bool FUN_1404d6de0(Handle_1404d6de0* handle, void* target, void* unused, float* out)
{
    int zero = 0;
    *(int*)out = zero;
    Object_1404d6de0* object = handle->object;
    Object_1404d6de0* actor = 0;
    if (object)
        actor = object->type == 0x41 ? object : 0;
    if (actor && target)
    {
        Result_1404d6de0 result;
        FUN_140717010(&result);
        void* process = actor->process;
        if (process)
        {
            void* found = FUN_140e72d30(process);
            if (found)
            {
                FUN_140e28af0(process, actor, found, &result, DAT_145b5b6d0, false, false, true);
                *out = result.hit ? DAT_142c48d60 : 0.0f;
            }
        }
    }
    return true;
}
}   // namespace f4m_1404d6de0
