// src/f4staging/f4blk_1404d0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>

// @f4 0x1404da0f0
namespace f4m_1404da0f0 {
struct Obj {
    uint8_t unknown0[0xd8];
    float threshold;
};

struct Holder {
    Obj* obj;
};

extern float DAT_142c48d60;
float FUN_140410b80(Obj* obj);

// Reports whether the object's metric exceeds its threshold, writing 1.0 or 0.0 to the out slot.
bool FUN_1404da0f0(Holder* holder, void* unused1, void* unused2, float* out)
{
    Obj* obj = holder->obj;
    float v;
    if (obj && FUN_140410b80(obj) > obj->threshold)
        v = DAT_142c48d60;
    else
        v = 0.0f;
    *out = v;
    return true;
}
}   // namespace f4m_1404da0f0

// @f4 0x1404da150
namespace f4m_1404da150 {
class Actor;

// stand-in: TESObjectREFR (only the form fields used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0xe0 - 0x1b];
    TESObjectREFR* m_baseObject;        // e0
};

// stand-in: the actor's AI process (only the flags used here)
struct AIProcess {
    uint8_t pad00[0x3c];
    uint32_t m_flags3C;                 // 3c (bit 8: requesting blocked idles)
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool IsUnderWater() const { return (m_flags43C >> 31) & 1; }
    bool IsProtected() const { return (m_flags43C >> 19) & 1; }

    uint8_t padE8[0x300 - 0xe8];
    AIProcess* m_currentProcess;        // 300
    uint8_t pad308[0x43c - 0x308];
    uint32_t m_flags43C;                // 43c
};

// the reference as an actor, or null
inline Actor* AsActor(TESObjectREFR* ref)
{
    return ref ? ref->AsActor() : 0;
}

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// src: string in the executable (console command table: IsUnderWater, condition function)
bool Cmd_IsUnderWater_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    Actor* actor = AsActor(params.m_actionRef);
    if (actor)
        result = actor->IsUnderWater() ? 1.0f : 0.0f;
    return true;
}
}   // namespace f4m_1404da150

// @f4 0x1404da360
namespace f4m_1404da360 {
struct TESForm {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

// The part of an actor that runs its behavior.
struct ActorProcess {
    bool FUN_140e48e90();
};

struct Actor : TESForm {
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    ActorProcess* process;
};

struct ConsoleLog;

// What a condition function is run on.
struct ConditionSubject {
    TESForm* reference;
};

void FUN_141262e90(ConsoleLog* log, const char* format, ...);

// Whether the calling thread echoes condition results to the console.
extern __declspec(thread) bool DAT_146a8c830;
extern ConsoleLog* DAT_1458e0ae0;

// Condition function: 1 when the subject is an actor (form type 0x41) whose process answers yes to
// FUN_140e48e90, else 0.  A subject that is missing or not an actor is reported on the console.
// src: STRING "UseFastTurnInPlaceFunction >> %0.2f"
bool UseFastTurnInPlaceFunction(ConditionSubject* subject, void* param1, void* param2, float* result)
{
    TESForm* reference = subject->reference;
    if (reference) {
        Actor* actor = reference->formType == 0x41 ? static_cast<Actor*>(reference) : 0;
        if (actor) {
            *result = actor->process && actor->process->FUN_140e48e90() ? 1.0f : 0.0f;
            if (DAT_146a8c830) {
                FUN_141262e90(DAT_1458e0ae0, "UseFastTurnInPlaceFunction >> %0.2f", *result);
            }
        } else {
            FUN_141262e90(DAT_1458e0ae0, "UseFastTurnInPlaceFunction: Reference is not an actor");
        }
    } else {
        FUN_141262e90(DAT_1458e0ae0, "UseFastTurnInPlaceFunction: No reference passed in");
    }
    return true;
}
}   // namespace f4m_1404da360

// @f4 0x1404da420
namespace f4m_1404da420 {
// stand-in: TESObjectREFR (only the form fields used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0xe0 - 0x1b];
    TESObjectREFR* m_baseObject;        // e0
};

extern __declspec(thread) bool DAT_146a8c8e0;     // set while an entry point computes base damage

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// src: string in the executable (console command table: EPIsCalculatingBaseDamage, condition function)
bool Cmd_EPIsCalculatingBaseDamage_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = DAT_146a8c8e0 ? 1.0f : 0.0f;
    return true;
}
}   // namespace f4m_1404da420

// @f4 0x1404da460
namespace f4m_1404da460 {
class Actor;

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
    bool IsReanimating() const { return (m_flags134 & 1) != 0; }

    uint8_t pad20[0x134 - 0x20];
    uint32_t m_flags134;                // 134 (bit 0: reanimating)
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

// src: string in the executable (console command table: GetReanimating, condition function)
bool Cmd_GetReanimating_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    Actor* actor = AsActor(params.m_actionRef);
    result = actor && actor->IsReanimating() ? 1.0f : 0.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetReanimating >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404da460

// @f4 0x1404da4e0
namespace f4m_1404da4e0 {
class Actor;

// stand-in: ObjectRefHandle (a handle to a reference)
struct ObjectRefHandle {
    ObjectRefHandle() : m_handle(0) {}
    ObjectRefHandle(const ObjectRefHandle& other) : m_handle(other.m_handle) {}
    bool operator==(const ObjectRefHandle& other) const { return m_handle == other.m_handle; }

    uint32_t m_handle;                  // 00
};

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    ObjectRefHandle FUN_140411410();    // the handle of this reference
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
};

bool FUN_1409e6e10();                                       // whether the robot workbench menu is open
ObjectRefHandle FUN_1409e7980();       // the handle of the robot the workbench edits

extern Actor* DAT_1459d6fd0;                        // the player actor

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

// src: string in the executable (console command table: IsInRobotWorkbench, condition function)
bool Cmd_IsInRobotWorkbench_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    result = (FUN_1409e6e10() && actor && (actor == DAT_1459d6fd0
        || actor->FUN_140411410() == FUN_1409e7980())) ? 1.0f : 0.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsInRobotWorkbench >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404da4e0

// @f4 0x1404da5c0
namespace f4m_1404da5c0 {
extern int DAT_1459d9cf0;
extern int DAT_1459d9cf4;
extern void* DAT_1459d9ce0;
extern void* DAT_1459d9ce8;
extern void* DAT_1459d9cf8;
extern void* DAT_1459d9d00;
extern void* DAT_1459d9d08;
extern void* DAT_1459d9d10;
extern void* DAT_1459d9d18;

int FUN_1404da5c0()
{
    DAT_1459d9ce0 = 0;
    DAT_1459d9ce8 = 0;
    DAT_1459d9cf0 = 0;
    DAT_1459d9cf8 = 0;
    DAT_1459d9d00 = 0;
    DAT_1459d9d08 = 0;
    DAT_1459d9d10 = 0;
    DAT_1459d9d18 = 0;
    DAT_1459d9cf4 = 0;
    return 0;
}
}   // namespace f4m_1404da5c0

// @f4 0x1404da610
namespace f4m_1404da610 {
void* FUN_1404da610(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1404da610

// @f4 0x1404da620
namespace f4m_1404da620 {
// Compares a doubly-dereferenced pointer with a field of another object. // src: reasoned name

int FUN_1404da620(void* self, void* other)
{
    void* p = *(void**)self;
    p = *(void**)p;
    return *(void**)((char*)other + 0x40) != p;
}
}   // namespace f4m_1404da620

// @f4 0x1404da640
namespace f4m_1404da640 {
void* FUN_1404da640(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1404da640

// @f4 0x1404da650
namespace f4m_1404da650 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1404da650(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1404da650

// @f4 0x1404da680
namespace f4m_1404da680 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1404da680(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1404da680

// @f4 0x1404da6a0
namespace f4m_1404da6a0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_1404da6a0(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1404da6a0

// @f4 0x1404da6d0
namespace f4m_1404da6d0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_1404da6d0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1404da6d0

// @f4 0x1404da760
namespace f4m_1404da760 {
struct Node_1404da760
{
    virtual void* Dtor(unsigned int flags);
    volatile long refCount;
    uint32_t pad;
    uint64_t key;
    Node_1404da760* next;
};

struct List_1404da760
{
    Node_1404da760* head;
};

static inline void Release_1404da760(Node_1404da760* p)
{
    if (p)
    {
        if (_InterlockedDecrement(&p->refCount) == 0)
            p->Dtor(1);
    }
}

bool FUN_1404da760(List_1404da760* list, uint64_t* key)
{
    bool found = false;
    Node_1404da760* node = list->head;
    if (node)
        _InterlockedIncrement(&node->refCount);
    bool done = false;
    while (!done)
    {
        if (!node)
        {
            done = true;
        }
        else
        {
            found = node->key == *key;
            Node_1404da760* next = node->next;
            if (next != node)
            {
                Node_1404da760* old = node;
                node = next;
                if (next)
                    _InterlockedIncrement(&next->refCount);
                Release_1404da760(old);
            }
            if (found)
            {
                Release_1404da760(node);
                done = true;
            }
        }
    }
    return found;
}
}   // namespace f4m_1404da760

// @f4 0x1404dada0
namespace f4m_1404dada0 {
// src: copies the low four bytes of a machine word into a float.
float UnpackFloatFromWord(uintptr_t word)
{
    float value = 0.0f;
    memcpy_s(&value, sizeof(value), &word, sizeof(value));
    return value;
}
}   // namespace f4m_1404dada0

// @f4 0x1404daef0
namespace f4m_1404daef0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object4* m0;
    void** m8;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    void* m0;
};

struct Object4
{
    float m0;
};

extern float DAT_142c48d60;
extern "C" int FUN_1404b07c0(void*, void*);

unsigned int FUN_1404daef0(Object* apArg1, Object2* apArg2)
{
    void** list = apArg1->m8;
    void* form = apArg2->m0;
    void* item = *list;
    float value;
    if (FUN_1404b07c0(item, form) >= 0)
    {
        value = DAT_142c48d60;
    }
    else
    {
        value = 0.0f;
    }
    apArg1->m0->m0 = value;
    return !(value > 0.0f);
}
}   // namespace f4m_1404daef0
