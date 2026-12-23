// src/f4staging/f4blk_1404c0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1404cd070
namespace f4m_1404cd070 {
struct Inner_1404cd070
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* GetObject();      // slot 4
};

struct Subject_1404cd070
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual Inner_1404cd070* GetInner();      // slot 0x460 / 8
};

extern __declspec(thread) bool DAT_146a8c830;
extern void* DAT_1458e0ae0;
extern float DAT_142c48d60;

bool FUN_1403f67c0(void* object);
void FUN_141262e90(void* log, const char* format, ...);

// Condition function HasFlames (src: STRING "HasFlames >> %0.2f").
bool FUN_1404cd070(Subject_1404cd070** subject, void* parameter1, void* parameter2, float* result)
{
    *result = 0.0f;
    if (*subject)
    {
        if ((*subject)->GetInner())
        {
            Inner_1404cd070* inner = (*subject)->GetInner();
            if (inner)
                *result = FUN_1403f67c0(inner->GetObject()) ? DAT_142c48d60 : 0.0f;
        }
    }
    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "HasFlames >> %0.2f", *result);
    return true;
}
}   // namespace f4m_1404cd070

// @f4 0x1404cd130
namespace f4m_1404cd130 {
// src: reasoned
struct ConditionTarget {
    void* reference;
};

extern __declspec(thread) bool DAT_146a8c830;
extern void* DAT_1458e0ae0;

int FUN_1401439b0(void* reference);
void FUN_141262e90(void* log, const char* format, ...);

// Condition function: the open state of the target, as a number.  src: "GetOpenState >> %0.2f" string
bool FUN_1404cd130(ConditionTarget* target, void* parameter1, void* parameter2, float* result)
{
    *result = 0.0f;
    if (target->reference)
        *result = (float)FUN_1401439b0(target->reference);
    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "GetOpenState >> %0.2f", *result);
    return true;
}
}   // namespace f4m_1404cd130

// @f4 0x1404cd1b0
namespace f4m_1404cd1b0 {
class Actor;
class ExtraDataList;
class TESPackage;

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    TESPackage* AsPackage() { return m_formType == 0x52 ? (TESPackage*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: the package data that names the template a package was made from
struct PackageTemplateData {
    uint8_t pad00[0x30];
    TESPackage* m_template;             // 30
};

// stand-in: TESPackage
class TESPackage : public TESForm {
public:
    bool FUN_140717cf0();               // whether the package takes its data from the reference
    PackageTemplateData* FUN_14071a080();   // the template data, if any
};

TESPackage* FUN_14008b6a0(ExtraDataList* list);     // the package stored in the reference's extra data

// stand-in: TESObjectREFR (only the form type and the extra data are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1B[0x100 - 0x1b];
    ExtraDataList* m_extraList;         // 100
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESPackage* FUN_140d7f840();        // the current package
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

// src: string in the executable (console command table: GetIsCurrentPackage, condition function)
bool Cmd_GetIsCurrentPackage_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = 0;
    if (params.m_actionRef)
        actor = params.m_actionRef->AsActor();
    TESPackage* package = param1 ? ((TESForm*)param1)->AsPackage() : 0;
    if (actor && package) {
        TESPackage* current = actor->FUN_140d7f840();
        if (current) {
            if (current->FUN_140717cf0()) {
                TESPackage* stored = FUN_14008b6a0(actor->m_extraList);
                if (stored)
                    current = stored;
            }
            if (current) {
                if (current == package || (current->FUN_14071a080() && current->FUN_14071a080()->m_template == package))
                    result = 1.0f;
            }
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetIsCurrentPackage >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404cd1b0

// @f4 0x1404cd2b0
namespace f4m_1404cd2b0 {
// stand-in: what a condition function is evaluated on
struct ConditionCheckParams;

// stand-in: Calendar (the game time)
class Calendar {
public:
    int32_t FUN_140d1dbe0();            // the day of the week
};

extern Calendar* DAT_1458d0ac0;         // the calendar singleton

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetDayOfWeek, condition function)
bool Cmd_GetDayOfWeek_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    result = (float)DAT_1458d0ac0->FUN_140d1dbe0();
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetDayOfWeek >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404cd2b0

// @f4 0x1404cd320
namespace f4m_1404cd320 {
class TESObjectREFR;

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the player character (only the sleep flag is used here)
struct PlayerCharacter {
    bool IsSleeping() const { return (m_flagsDFD & 4) != 0; }

    uint8_t pad00[0xdfd];
    uint8_t m_flagsDFD;                 // dfd (bit 2: sleeping)
};

extern PlayerCharacter* DAT_145aa4388;              // the player

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsPCSleeping, condition function)
bool Cmd_IsPCSleeping_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    result = DAT_145aa4388->IsSleeping() ? 1.0f : 0.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsPlayerSleeping >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404cd320

// @f4 0x1404cd3a0
namespace f4m_1404cd3a0 {
// stand-in: what a condition function is evaluated on
struct ConditionCheckParams;

// stand-in: PlayerCharacter
class PlayerCharacter {
public:
    bool FUN_140ea6b30();               // whether the player has murdered someone
};

extern PlayerCharacter* DAT_145aa4388;  // the player

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsPCAMurderer, condition function)
bool Cmd_IsPCAMurderer_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    result = DAT_145aa4388->FUN_140ea6b30() ? 1.0f : 0.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsPlayerAMurderer >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404cd3a0

// @f4 0x1404cd420
namespace f4m_1404cd420 {
struct Lock_1404cd420
{
    char pad00[0x10];
    uint8_t flags;              // 0x10: bit 0 = locked
};

extern __declspec(thread) bool DAT_146a8c830;
extern void* DAT_1458e0ae0;

Lock_1404cd420* FUN_14047fee0(void* reference);
bool FUN_1400b7e30(Lock_1404cd420* lock);
void FUN_141262e90(void* log, const char* format, ...);

// Condition function GetLocked (src: STRING "GetLocked >> %0.f"): 2 when FUN_1400b7e30 accepts the lock,
// 1 when the lock is set, else 0.
bool FUN_1404cd420(void** subject, void* parameter1, void* parameter2, float* result)
{
    *result = 0.0f;
    if (*subject)
    {
        Lock_1404cd420* lock = FUN_14047fee0(*subject);
        if (lock)
        {
            if (FUN_1400b7e30(lock))
                *result = 2.0f;
            else if (lock->flags & 1)
                *result = 1.0f;
        }
    }
    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "GetLocked >> %0.f", *result);
    return true;
}
}   // namespace f4m_1404cd420

// @f4 0x1404cd4c0
namespace f4m_1404cd4c0 {
class TESObjectREFR;

// stand-in: REFR_LOCK (the lock data of a reference)
class REFR_LOCK {
public:
    int32_t FUN_1400b7db0(TESObjectREFR* ref);  // the lock level, adjusted for the reference
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    REFR_LOCK* FUN_14047fee0();         // the reference's lock data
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

// src: string in the executable (console command table: GetLockLevel, condition function)
bool Cmd_GetLockLevel_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        REFR_LOCK* lock = params.m_actionRef->FUN_14047fee0();
        if (lock)
            result = (float)lock->FUN_1400b7db0(params.m_actionRef);
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetLockLevel >> %0.f", result);
    return true;
}
}   // namespace f4m_1404cd4c0

// @f4 0x1404cd550
namespace f4m_1404cd550 {
// Thread-local switch that turns the verbose condition tracing on.
extern __declspec(thread) bool DAT_146a8c830;

void* FUN_14047fee0(void* owner);
bool FUN_1400b7e30(void* entry);
void FUN_141262e90(void* log, const char* format, ...);
extern void* DAT_1458e0ae0;

// Answers whether the lock referenced by the request is broken and writes the
// answer as 0.0f/1.0f through the result pointer; the call itself always succeeds.
bool FUN_1404cd550(void** request, void* unused1, void* unused2, float* result)
{
    *result = 0.0f;
    if (*request != 0) {
        void* found = FUN_14047fee0(*request);
        if (found != 0) {
            *result = (float)FUN_1400b7e30(found);
        }
    }
    if (DAT_146a8c830) {
        FUN_141262e90(DAT_1458e0ae0, "GetIsLockBroken >> %0.f", *result);
    }
    return true;
}
}   // namespace f4m_1404cd550

// @f4 0x1404cd5e0
namespace f4m_1404cd5e0 {
// TESForm: only the fields this function reads are modelled.  src: reasoned name (TESForm is the engine's base form
// class; the byte at 0x1a is the form-type id the code tests).
struct TESForm {
    void* vtbl;             // 0x000
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;       // 0x01a, form-type id
};

// The vtable slots the function dispatches through.  The byte at 0x170 is the virtual predicate consulted before
// the weight lookup.
struct TESFormVtable {
    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018;
    uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038;
    uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058;
    uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078;
    uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098;
    uint64_t unk0a0; uint64_t unk0a8; uint64_t unk0b0; uint64_t unk0b8;
    uint64_t unk0c0; uint64_t unk0c8; uint64_t unk0d0; uint64_t unk0d8;
    uint64_t unk0e0; uint64_t unk0e8; uint64_t unk0f0; uint64_t unk0f8;
    uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118;
    uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138;
    uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158;
    uint64_t unk160; uint64_t unk168;
    bool (*isEquipped)(TESForm* form); // 0x170
};

// The object that owns the inventory the form is looked up in.
struct EquipOwner {
    void* inventory;        // 0x000
};

// The thread-local debug flag that gates the log message.
extern __declspec(thread) uint8_t DAT_146a8c830;
extern void* DAT_1458e0ae0;
extern void FUN_141262e90(void* log, const char* format, ...);
extern void FUN_1404dc970(TESForm* form, float* out);
extern bool FUN_1403fb100(void* inventory, TESForm* form, int flags);

struct Scratch {
    float value;
    void* holder;
};

bool FUN_1404cd5e0(EquipOwner* self, TESForm* form, float unused, float* out)
{
    *out = 0.0f;
    if (self->inventory && form)
    {
        if (form->formType == 0x5e)
        {
            Scratch scratch;
            scratch.holder = self->inventory;
            scratch.value = 0.0f;
            FUN_1404dc970(form, &scratch.value);
            *out = scratch.value;
        }
        else
        {
            TESFormVtable* vtbl = (TESFormVtable*)form->vtbl;
            if (vtbl->isEquipped(form))
            {
                if (FUN_1403fb100(self->inventory, form, 0))
                    *out = 1.0f;
            }
        }
    }
    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "GetEquipped >> %0.2f", (double)*out);
    return true;
}
}   // namespace f4m_1404cd5e0

// @f4 0x1404cd6c0
namespace f4m_1404cd6c0 {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: ActorState (the movement and weapon state of an actor)
class ActorState {
public:
    bool FUN_140e23070(uint32_t flag);      // whether a movement flag is set
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x128 - 0x1b];
    ActorState m_state;                 // 128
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

// src: string in the executable (console command table: IsSwimming, condition function)
bool Cmd_IsSwimming_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && actor->m_state.FUN_140e23070(0x400))
            result = 1.0f;
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Is Swimming >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404cd6c0

// @f4 0x1404cd750
namespace f4m_1404cd750 {
// The debug-log flag in the module's thread-local block.  src: reasoned name
extern "C" __declspec(thread) unsigned char DAT_146a8c830;

// The log sink.  src: reasoned name
extern "C" void* DAT_1458e0ae0;

// The player state object.  src: reasoned name
extern "C" void* DAT_145aa4388;

// Logs a formatted message.  src: reasoned name
extern "C" void FUN_141262e90(void* aLog, const char* aFormat, ...);

// Reports the amount the player has stolen and sold.
// src: reasoned name
bool FUN_1404cd750(void* a1, void* a2, void* a3, float* aResult)
{
    *aResult = 0.0f;

    int raw = *(int*)((char*)DAT_145aa4388 + 0xbac);
    float value = (float)raw;
    *aResult = value;

    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "Amount stolen the player sold >> %0.2f", value);

    return true;
}
}   // namespace f4m_1404cd750

// @f4 0x1404cd7c0
namespace f4m_1404cd7c0 {
class TESForm;
class ExtraDataList;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    uint8_t pad000[0xe0];
    TESForm* m_baseObject;              // 0e0
    uint8_t pad0e8[0x100 - 0xe8];
    ExtraDataList* m_extraList;         // 100
};

// stand-in: BGSListForm
class BGSListForm {
public:
    int32_t FUN_1404b07c0(TESForm* form);   // the index of a form in the list, or -1
};

TESForm* FUN_14008f820(ExtraDataList* extraList);   // the leveled base object stored in the extra data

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

// src: string in the executable (console command table: IsInList, condition function)
bool Cmd_IsInList_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    BGSListForm* list = (BGSListForm*)param1;
    if (params.m_actionRef && list) {
        TESForm* form = FUN_14008f820(params.m_actionRef->m_extraList);
        if (!form)
            form = params.m_actionRef->m_baseObject;
        if (form && list->FUN_1404b07c0(form) >= 0)
            result = 1.0f;
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsInList >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404cd7c0

// @f4 0x1404cda50
namespace f4m_1404cda50 {
// stand-in: TESObjectREFR (only the form fields used here)
class TESObjectREFR {
public:
    bool IsDestroyed() const { return (m_formFlags >> 23) & 1; }
    bool IsActor() const { return m_formType == 0x41; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x10 - 0x08];
    uint32_t m_formFlags;               // 10
    uint8_t pad14[0x1a - 0x14];
    uint8_t m_formType;                 // 1a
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

// src: string in the executable (console command table: GetDestroyed, condition function)
bool Cmd_GetDestroyed_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef && params.m_actionRef->IsDestroyed())
        result = 1.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetDestroyed >> %.0f", result);
    return true;
}
}   // namespace f4m_1404cda50

// @f4 0x1404cdac0
namespace f4m_1404cdac0 {
class EffectSetting;

// stand-in: MagicTarget (what magic effects are applied to)
class MagicTarget {
public:
    bool FUN_140c6bd20(EffectSetting* effect);      // whether an active effect uses this magic effect
};

class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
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
    virtual MagicTarget* vf3e8();       // 3e8 the magic target of the reference

    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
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

// src: string in the executable (console command table: HasMagicEffect, condition function)
bool Cmd_HasMagicEffect_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        EffectSetting* effect = (EffectSetting*)param1;
        if (actor && effect && actor->vf3e8()->FUN_140c6bd20(effect))
            result = 1.0f;
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Has Magic Effect >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404cdac0

// @f4 0x1404cdb70
namespace f4m_1404cdb70 {
struct Object;
struct Arg3;

struct Object
{
	unsigned __int64 u0;
};

struct Arg3
{
	unsigned int u0;
};

unsigned char FUN_1403f9170(unsigned __int64, unsigned int);

unsigned char FUN_1404cdb70(Object* apThis, void*, void*, Arg3* apArg3)
{
	if (!apThis->u0)
	{
	return 0;
	}
	apArg3->u0 = 0;
	unsigned char r0 = FUN_1403f9170(apThis->u0, 8);
	unsigned __int64 v0 = r0;
	if ((unsigned char)v0)
	{
	apArg3->u0 = 0x3f800000;
	}
	return 1;
}
}   // namespace f4m_1404cdb70

// @f4 0x1404cdbc0
namespace f4m_1404cdbc0 {
class MagicItem;

// stand-in: MagicTarget (what magic effects are applied to)
class MagicTarget {
public:
    bool FUN_140c6b9b0(MagicItem* spell);          // whether the target is affected by a spell
};

class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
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
    virtual MagicTarget* vf3e8();       // 3e8 the magic target of the reference

    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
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

// src: string in the executable (console command table: IsSpellTarget, condition function)
bool Cmd_IsSpellTarget_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        MagicItem* spell = (MagicItem*)param1;
        if (actor && spell && actor->vf3e8()->FUN_140c6b9b0(spell))
            result = 1.0f;
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Is Spell Target >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404cdbc0

// @f4 0x1404cdc70
namespace f4m_1404cdc70 {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

class SpellItem;

// stand-in: the spell usage counts an actor keeps
class SpellUsage {
public:
    float FUN_140c6c0c0(SpellItem* spell);  // how often the actor has used a spell
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x110 - 0x1b];
    SpellUsage m_spellUsage;            // 110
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

// src: string in the executable (console command table: GetSpellUsageNum, condition function)
bool Cmd_GetSpellUsageNum_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && param1)
            result = actor->m_spellUsage.FUN_140c6c0c0((SpellItem*)param1);
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetSpellUsageNum >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404cdc70

// @f4 0x1404cdd00
namespace f4m_1404cdd00 {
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

// stand-in: the VATS manager (only the mode is used here)
struct VATS {
    uint8_t pad00[0x40];
    int32_t m_mode;                     // 40
};

extern VATS* DAT_1458e2a30;                         // the VATS singleton

// src: string in the executable (console command table: GetVATSMode, condition function)
bool Cmd_GetVATSMode_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    result = (float)DAT_1458e2a30->m_mode;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("VATS Mode >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404cdd00

// @f4 0x1404cdd70
namespace f4m_1404cdd70 {
struct ConsoleLog_1404cdd70;

extern ConsoleLog_1404cdd70* DAT_1458e0ae0;

void FUN_141262e90(ConsoleLog_1404cdd70* log, const char* format, ...);

extern __declspec(thread) bool DAT_146a8c830; // set while console functions should echo their results

struct VATS_1404cdd70;
extern VATS_1404cdd70* DAT_1458e2a30; // the VATS singleton

uint32_t FUN_140fe0e30(VATS_1404cdd70* vats); // the number of unique queued targets

// Console function GetVATSUniqueQueuedTargetCount.  src: STRING "VATS Unique Queued Target Count >> %0.2f"
bool FUN_1404cdd70(void* unk1, void* unk2, void* unk3, float* result)
{
    *result = 0.0f;
    *result = (float)FUN_140fe0e30(DAT_1458e2a30);
    if (DAT_146a8c830)
    {
        FUN_141262e90(DAT_1458e0ae0, "VATS Unique Queued Target Count >> %0.2f", *result);
    }
    return true;
}
}   // namespace f4m_1404cdd70

// @f4 0x1404cdf70
namespace f4m_1404cdf70 {
uint8_t FUN_1404cdf70(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    *reinterpret_cast<uint32_t*>(arg4) = 0;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value2 == 0) {
        return 1;
    }
    if (arg2 == 0) {
        return 1;
    }
    const float value3 = *reinterpret_cast<const float*>(arg2 + 0xd8);
    const float value4 = *reinterpret_cast<const float*>(value2 + 0xd8);
    *reinterpret_cast<float*>(arg4) = (value3 - value4);
    return 1;
}
}   // namespace f4m_1404cdf70

// @f4 0x1404cdfb0
namespace f4m_1404cdfb0 {
// src: RTTI (class key)
struct ConditionCheckParams;

// Console and condition functions.  src: RTTI
class Script {
public:
    static bool GetPersuasionNumberConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);
};

// A condition that always evaluates to 0.  src: modding community (Buffout 4 PDB)
bool Script::GetPersuasionNumberConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0.0f;
    return true;
}
}   // namespace f4m_1404cdfb0

// @f4 0x1404cdfc0
namespace f4m_1404cdfc0 {
// src: RTTI (class key)
struct ConditionCheckParams;

// Console and condition functions.  src: RTTI
class Script {
public:
    static bool GetTotalPersuasionNumberConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);
};

// A condition that always evaluates to 0.  src: modding community (Buffout 4 PDB)
bool Script::GetTotalPersuasionNumberConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0.0f;
    return true;
}
}   // namespace f4m_1404cdfc0

// @f4 0x1404cdfd0
namespace f4m_1404cdfd0 {
struct Form {
    uint8_t pad0[0x1a];
    uint8_t formType;
};

struct Holder {
    Form* form;
};

extern __declspec(thread) bool DAT_146a8c830;
extern void* DAT_1458e0ae0;

void FUN_141262e90(void* log, const char* format, ...);
bool FUN_140e13c50(Form* actor);

bool HasEquippedSpell(Holder* apRefObject, uint32_t type, void* apParam2, float& afReturnValue)
{
    Form* actor = 0;
    afReturnValue = 0.0f;
    if (apRefObject->form) {
        if (apRefObject->form->formType == 0x41) {
            actor = apRefObject->form;
        }
    }
    if (type <= 3 && actor) {
        if (FUN_140e13c50(actor)) {
            afReturnValue = 1.0f;
        }
    }
    if (DAT_146a8c830) {
        FUN_141262e90(DAT_1458e0ae0, "HasEquippedSpell>> %0.2f", (double)afReturnValue);
    }
    return true;
}
}   // namespace f4m_1404cdfd0
