// src/f4staging/f4blk_1404d0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "Actor.h"

// @f4 0x1404d9070
namespace f4m_1404d9070 {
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
    bool IsRequestingBlockedIdles() const { return (m_flags3C >> 8) & 1; }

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

// src: string in the executable (console command table: IsPackageRequestingBlockedIdles, condition function)
bool Cmd_IsPackageRequestingBlockedIdles_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    Actor* actor = AsActor(params.m_actionRef);
    if (actor && actor->m_currentProcess && actor->m_currentProcess->IsRequestingBlockedIdles())
        result = 1.0f;
    return true;
}
}   // namespace f4m_1404d9070

// @f4 0x1404d90c0
namespace f4m_1404d90c0 {
// stand-in: ObjectRefHandle (a handle to a reference)
struct ObjectRefHandle {
    ObjectRefHandle() : m_handle(0) {}
    ObjectRefHandle(const ObjectRefHandle& other) : m_handle(other.m_handle) {}
    bool operator==(const ObjectRefHandle& other) const { return m_handle == other.m_handle; }

    uint32_t m_handle;                  // 00
};

// stand-in: the dialogue state of a reference
class DialogueTarget {
public:
    ObjectRefHandle FUN_14058e640();    // the handle of the reference spoken to
};

// stand-in: TESObjectREFR (virtuals up to 0x2e0)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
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
    virtual DialogueTarget* vf2e0();    // 2e0: the reference's dialogue state
};

extern ObjectRefHandle DAT_145aa4390;   // the player's handle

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

// src: string in the executable (console command table: IsMyDialogueTargetPlayer, condition function)
bool Cmd_IsMyDialogueTargetPlayer_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    DialogueTarget* dialogue = params.m_actionRef->vf2e0();
    if (dialogue && dialogue->FUN_14058e640() == DAT_145aa4390)
        result = 1.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Is Current Target player: %0.f", result);
    return true;
}
}   // namespace f4m_1404d90c0

// @f4 0x1404d9150
namespace f4m_1404d9150 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual __int64 s92();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
};

extern unsigned char DAT_142c96fc8[];
extern unsigned char DAT_1458e0ae0[];
extern __declspec(thread) unsigned char DAT_146a8c830[];
void FUN_14000ac90(__int64, __int64);
__int64 FUN_14058e640(__int64, __int64);
unsigned char FUN_141262e90(__int64, __int64, ...);

unsigned char FUN_1404d9150(__int64 a0, __int64 a1, __int64 a2, __int64 a3)
{
    struct { __int64 q[1]; } lframe;
    __int64 v1003;
    __int64 v1010;
    __int64 v1019;
    __int64 v1020;
    __int64 v1025;
    __int64 v1034;
    __int64 v1035;
    __int64 v1036;
    __int64 v1050;
    __int64 v1051;
    __int64 v1052;
    unsigned int v1055;
    float v1075;
    __int64 v1076;
    __int64 v1077;
    double v1078;
    unsigned char v1092;
    char v_lh0;
    __int64 t10;
    unsigned int t12;
    v1003 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    (*(__int64*)((char*)(v1003)));
    v1010 = (__int64)((vc0*)(v1003))->s92();
    if (v1010 != (__int64)0) {
        v1019 = (__int64)((__int64)&v_lh0);
        v1020 = (__int64)(v1010);
        v1025 = (__int64)FUN_14058e640((__int64)(v1020), (__int64)(v1019));
        v1034 = (__int64)((__int64)&lframe);
        v1035 = (unsigned int)((unsigned int)0);
        v1036 = (__int64)(v1025);
        *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1035);
        FUN_14000ac90((__int64)(v1036), (__int64)(v1034));
        v1050 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
        if (v1050 != (__int64)0) {
            v1051 = (__int64)(((unsigned char)*(unsigned char*)((char*)(v1050) + 26) == (unsigned char)65) ? v1050 : v1035);
            if (v1051 != (__int64)0) {
                *(int*)((char*)(a3)) = (int)((int)1065353216);
            }
            v1052 = (__int64)(v1050 + (__int64)32);
            t10 = (__int64)((__int64)&*(int*)((char*)(v1052) + 8));
            v1055 = (int)_InterlockedDecrement((long*)(t10));
            t12 = (unsigned int)(v1055 & (unsigned int)1023);
            if (t12 == (unsigned int)0) {
                (*(__int64*)((char*)(v1052)));
                ((vc1*)(v1052))->s1();
            }
        }
    }
    if ((unsigned char)(*(unsigned char*)DAT_146a8c830) != (unsigned char)0) {
        v1075 = (float)(*(float*)((char*)(a3)));
        v1076 = (__int64)((__int64)(*(__int64*)DAT_1458e0ae0));
        v1077 = (__int64)((__int64)DAT_142c96fc8);
        v1078 = (double)(v1075);
        FUN_141262e90((__int64)(v1076), (__int64)(v1077), (double)(v1078));
    }
    v1092 = (unsigned char)((unsigned char)1);
    return (unsigned char)(v1092);
}
}   // namespace f4m_1404d9150

// @f4 0x1404d9220
namespace f4m_1404d9220 {
class ConsoleLog;
struct SmartPtr_14000ac90;
class TESObjectREFR;
bool ResolveHandle_14000ac90(unsigned int const *, SmartPtr_14000ac90 &);
bool FUN_1404d9220(uint8_t *a1,uint8_t *a2,uint8_t *a3,float *a4);
class ConsoleLog {
public:
    void PrintLine(char const *, ...);
};
class TESObjectREFR {
public:
    float GetDistanceFromReference(TESObjectREFR const *, bool, bool) const;
};

extern uint8_t * DAT_1458e0ae0;
extern __declspec(thread) char DAT_146a8c830;

uint8_t * FUN_14058e640(uint8_t *, uint8_t *);

// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

bool FUN_1404d9220(uint8_t *a1,uint8_t *a2,uint8_t *a3,float *a4)
{
    uint8_t *v2;
    uint8_t *self;
    uint8_t *v4;
    float v5;
    uint64_t home_8;
    uint8_t *s18 [2];

    self = (uint8_t *)(*(uint64_t (**)(int64_t *))(**(int64_t **)a1 + 0x2e0))(*(int64_t **)a1);
    if (self != (uint8_t *)0x0) {
        v4 = FUN_14058e640(self,(uint8_t *)(&home_8));
        s18[0] = (uint8_t *)0x0;
        ResolveHandle_14000ac90((unsigned int const *)((uint32_t *)v4), *(SmartPtr_14000ac90 *)((uint8_t *)s18));
        v2 = s18[0];
        if (s18[0] != (uint8_t *)0x0) {
            v5 = ((TESObjectREFR *)(*(uint8_t **)a1))->GetDistanceFromReference((TESObjectREFR const *)(s18[0]), false, false);
            *a4 = v5;
            DecRefCount(v2 + 0x20);
        }
    }
    if (DAT_146a8c830 != '\0') {
        ((ConsoleLog *)(DAT_1458e0ae0))->PrintLine((char const *)("Distance to current target: %0.f"), (double)*a4);
    }
    return true;
}
}   // namespace f4m_1404d9220

// @f4 0x1404d9300
namespace f4m_1404d9300 {
struct Form
{
    const void* dispatch;
    uint64_t sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t registrationState;
    uint8_t formType;
};

struct ConditionSubject
{
    Form* form;
};

struct Furniture;
struct Seat;
struct ConditionLog;

extern __declspec(thread) bool DAT_146a8c830;
extern ConditionLog* DAT_1458e0ae0;
bool FUN_140e0fd50(Furniture* furniture, Seat* seat);
void FUN_141262e90(ConditionLog* log, const char* format, ...);

bool FUN_1404d9300(const ConditionSubject* subject, Seat* seat, const void* reserved, void* result)
{
    const float unoccupied = 0.0f;
    memcpy(result, &unoccupied, sizeof(unoccupied));
    Furniture* furniture = 0;
    Form* form = subject->form;
    if (form)
    {
        furniture = form->formType == 0x41 ? reinterpret_cast<Furniture*>(form) : 0;
    }
    if (furniture && seat && FUN_140e0fd50(furniture, seat))
    {
        const float occupied = 1.0f;
        memcpy(result, &occupied, sizeof(occupied));
    }
    if (DAT_146a8c830)
    {
        const float value = *static_cast<const float*>(result);
        FUN_141262e90(DAT_1458e0ae0, "IsSeatOccupied>> %0.2f", value);
    }
    return true;
}
}   // namespace f4m_1404d9300

// @f4 0x1404d9390
namespace f4m_1404d9390 {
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
    bool FUN_140db4ff0(Actor* rider);   // whether an actor rides this one
};

// stand-in: PlayerCharacter
class PlayerCharacter : public Actor {};

extern PlayerCharacter* DAT_145aa4388;  // the player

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

// src: string in the executable (console command table: IsPlayerRiding, condition function)
bool Cmd_IsPlayerRiding_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    result = actor && actor->FUN_140db4ff0(DAT_145aa4388) ? 1.0f : 0.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsPlayerRiding>> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d9390

// @f4 0x1404d9420
namespace f4m_1404d9420 {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: the detection data an actor keeps about another
struct DetectionData {
    uint8_t pad00[0x4c];
    int16_t m_visualDetection;          // 4c
    int16_t m_audioDetection;           // 4e
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    DetectionData* FUN_140daa310(Actor* target);    // the detection data about another actor
};

// stand-in: PlayerCharacter
class PlayerCharacter : public Actor {};

extern PlayerCharacter* DAT_145aa4388;  // the player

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

// src: string in the executable (console command table: PlayerVisualDetection, condition function)
bool Cmd_PlayerVisualDetection_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    if (params.m_actionRef->AsActor()) {
        Actor* actor = params.m_actionRef->AsActor();
        DetectionData* detection = actor->FUN_140daa310(DAT_145aa4388);
        if (detection)
            result = (float)detection->m_visualDetection;
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Visual Detection value: %0.f", result);
    return true;
}
}   // namespace f4m_1404d9420

// @f4 0x1404d94b0
namespace f4m_1404d94b0 {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: the detection data an actor keeps about another
struct DetectionData {
    uint8_t pad00[0x4c];
    int16_t m_visualDetection;          // 4c
    int16_t m_audioDetection;           // 4e
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    DetectionData* FUN_140daa310(Actor* target);    // the detection data about another actor
};

// stand-in: PlayerCharacter
class PlayerCharacter : public Actor {};

extern PlayerCharacter* DAT_145aa4388;  // the player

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

// src: string in the executable (console command table: PlayerAudioDetection, condition function)
bool Cmd_PlayerAudioDetection_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    if (params.m_actionRef->AsActor()) {
        Actor* actor = params.m_actionRef->AsActor();
        DetectionData* detection = actor->FUN_140daa310(DAT_145aa4388);
        if (detection)
            result = (float)detection->m_audioDetection;
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Audio Detection value: %0.f", result);
    return true;
}
}   // namespace f4m_1404d94b0

// @f4 0x1404d9540
namespace f4m_1404d9540 {
// stand-in: ActorHandle
struct ActorHandle {
    uint32_t m_handle;                  // 00
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// stand-in: the detection data an actor keeps about another actor
struct DetectionData {
    uint8_t pad00[0x4c];
    int16_t m_visualDetection;          // 4c
};

class Actor;

// stand-in: TESObjectREFR (only the form type and the handle refcount are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0x20 - 0x1b];
    BSHandleRefObject m_handleRefObject;    // 20
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    DetectionData* FUN_140daa310(Actor* target);    // the detection data about another actor

    uint8_t pad30[0x380 - 0x30];
    ActorHandle m_combatTarget;         // 380
};

bool FUN_140023870(const ActorHandle& handle, Actor*& actor);    // looks up an actor by handle (adds a reference)

// looks up the actor a handle stands for; the caller releases it
inline Actor* LookupActor(const ActorHandle& handle)
{
    Actor* actor = 0;
    FUN_140023870(handle, actor);
    return actor;
}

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

// src: string in the executable (console command table: GetCombatVisualDetection, condition function)
bool Cmd_GetCombatVisualDetection_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    if (params.m_actionRef->AsActor()) {
        Actor* actor = params.m_actionRef->AsActor();
        ActorHandle handle = actor->m_combatTarget;
        Actor* combatTarget = LookupActor(handle);
        if (combatTarget) {
            DetectionData* detection = actor->FUN_140daa310(combatTarget);
            if (detection)
                result = (float)detection->m_visualDetection;
            combatTarget->m_handleRefObject.DecRefHandle();
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Visual Detection value: %0.f", result);
    return true;
}
}   // namespace f4m_1404d9540

// @f4 0x1404d9630
namespace f4m_1404d9630 {
enum { kFormType_ACHR = 0x41 };

struct DetectionData
{
    uint8_t unk00;
};

struct ConditionTarget1404d9630
{
    TESObjectREFR* subject;
};

class ConsoleLog;

extern ConsoleLog* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;

struct RefPointer
{
    RefPointer() : object(0) {}
    TESObjectREFR* object;
};

struct ObjectRefHandle
{
    uint32_t handle;
};

void FUN_140023870(const ObjectRefHandle& handle, RefPointer& out);
void* FUN_140daa310(TESObjectREFR* actor, TESObjectREFR* target);
void FUN_141262e90(ConsoleLog* log, const char* fmt, ...);

static inline TESObjectREFR* GetCombatTarget(TESObjectREFR* actor)
{
    RefPointer out;
    ObjectRefHandle handle = *(ObjectRefHandle*)((char*)actor + 0x380);
    FUN_140023870(handle, out);
    return out.object;
}

static inline TESObjectREFR* AsActor(TESObjectREFR* ref)
{
    return ref->cFormType == kFormType_ACHR ? ref : 0;
}

// src: reasoned name from the "Audio Detection value: %0.f" string the function prints
bool GetAudioDetectionValue(ConditionTarget1404d9630* target, void* argument1, void* argument2, float* result)
{
    if (AsActor(target->subject))
    {
        TESObjectREFR* actor = AsActor(target->subject);
        TESObjectREFR* ref = GetCombatTarget(actor);
        if (ref)
        {
            char* data = (char*)FUN_140daa310(actor, ref);
            if (data)
                *result = (float)*(int16_t*)(data + 0x4e);
            ref->DecRefCount();
        }
    }
    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "Audio Detection value: %0.f", (double)*result);
    return true;
}
}   // namespace f4m_1404d9630

// @f4 0x1404d9720
namespace f4m_1404d9720 {
// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    bool FUN_14047f770(Actor* actor, bool arg2, bool arg3);  // whether the actor may take the reference

    uint8_t pad00[0x1a];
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

// src: string in the executable (console command table: WouldBeStealing, condition function)
bool Cmd_WouldBeStealing_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    TESObjectREFR* item = (TESObjectREFR*)param1;
    if (params.m_actionRef->AsActor()) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && item && !item->FUN_14047f770(actor, true, false))
            result = 1.0f;
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Is it stealing: %0.f", result);
    return true;
}
}   // namespace f4m_1404d9720

// @f4 0x1404d97c0
namespace f4m_1404d97c0 {
// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: the command type a condition asks about
class CommandType {
public:
    int32_t FUN_14040cf00(Actor* actor);    // whether the actor would do the command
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

// src: string in the executable (console command table: WouldRefuseCommand, condition function)
bool Cmd_WouldRefuseCommand_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    if (params.m_actionRef->AsActor()) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && param1)
            result = (float)((CommandType*)param1)->FUN_14040cf00(actor);
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Would do Command: %0.f", result);
    return true;
}
}   // namespace f4m_1404d97c0

// @f4 0x1404d9860
namespace f4m_1404d9860 {
struct Form
{
    const void* dispatch;
    uint64_t sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t registrationState;
    uint8_t formType;
};

struct Note
{
    Form form;
    uint8_t noteComponents[0x100 - sizeof(Form)];
    int8_t noteType;
};

struct ObjectReference
{
    uint8_t referenceFields[0xe0];
    const Form* baseForm;
};

struct ConditionSubject
{
    const ObjectReference* reference;
};

struct ConditionLog;
extern __declspec(thread) bool DAT_146a8c830;
extern ConditionLog* DAT_1458e0ae0;
void FUN_141262e90(ConditionLog* log, const char* format, ...);

bool FUN_1404d9860(const ConditionSubject* subject, const void* firstArgument,
    const void* secondArgument, void* result)
{
    const float missingType = -1.0f;
    memcpy(result, &missingType, sizeof(missingType));
    const ObjectReference* reference = subject->reference;
    if (reference)
    {
        const Form* form = reference->baseForm;
        if (form && form->formType == 0x32)
        {
            const Note* note = reinterpret_cast<const Note*>(form);
            const float noteType = static_cast<float>(note->noteType);
            memcpy(result, &noteType, sizeof(noteType));
        }
    }
    if (DAT_146a8c830)
    {
        const float value = *static_cast<const float*>(result);
        FUN_141262e90(DAT_1458e0ae0, "Note type: %0.f", value);
    }
    return true;
}
}   // namespace f4m_1404d9860

// @f4 0x1404d9a80
namespace f4m_1404d9a80 {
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
    bool FUN_140e00d90();               // whether the actor is starting an action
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

// src: string in the executable (console command table: IsStartingAction, condition function)
bool Cmd_IsStartingAction_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    result = actor && actor->FUN_140e00d90() ? 1.0f : 0.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsStartingAction: %0.f", result);
    return true;
}
}   // namespace f4m_1404d9a80

// @f4 0x1404d9b10
namespace f4m_1404d9b10 {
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
    bool FUN_140e00e60();               // whether the actor is in the middle of an action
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

// src: string in the executable (console command table: IsMidAction, condition function)
bool Cmd_IsMidAction_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    result = actor && actor->FUN_140e00e60() ? 1.0f : 0.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsMidAction: %0.f", result);
    return true;
}
}   // namespace f4m_1404d9b10

// @f4 0x1404d9ba0
namespace f4m_1404d9ba0 {
class ActorValueInfo;

// stand-in: TESForm (virtuals up to the editor ID getter)
class TESForm {
public:
    virtual ~TESForm();
    virtual void vf008(); virtual void vf010(); virtual void vf018(); virtual void vf020();
    virtual void vf028(); virtual void vf030(); virtual void vf038(); virtual void vf040();
    virtual void vf048(); virtual void vf050(); virtual void vf058(); virtual void vf060();
    virtual void vf068(); virtual void vf070(); virtual void vf078(); virtual void vf080();
    virtual void vf088(); virtual void vf090(); virtual void vf098(); virtual void vf0A0();
    virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8(); virtual void vf0C0();
    virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8(); virtual void vf0E0();
    virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8(); virtual void vf100();
    virtual void vf108(); virtual void vf110(); virtual void vf118(); virtual void vf120();
    virtual void vf128(); virtual void vf130(); virtual void vf138(); virtual void vf140();
    virtual void vf148(); virtual void vf150(); virtual void vf158(); virtual void vf160();
    virtual void vf168(); virtual void vf170(); virtual void vf178(); virtual void vf180();
    virtual void vf188(); virtual void vf190(); virtual void vf198(); virtual void vf1A0();
    virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8(); virtual void vf1C0();
    virtual void vf1C8();
    virtual const char* GetFormEditorID();  // 1d0

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;                  // 14
};

class ActorValueInfo : public TESForm {};

// stand-in: TESObjectREFR
class TESObjectREFR : public TESForm {};

bool FUN_1401f2ce0(TESObjectREFR* ref);                         // whether the reference is a workshop activator
float FUN_1401f6490(TESObjectREFR* ref, ActorValueInfo* resource);  // the damage to one of its resources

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

// src: string in the executable (console command table: GetWorkshopResourceDamage, condition function)
bool Cmd_GetWorkshopResourceDamage_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    if (params.m_actionRef && FUN_1401f2ce0(params.m_actionRef)) {
        ActorValueInfo* resource = (ActorValueInfo*)param1;
        const float damage = resource ? FUN_1401f6490(params.m_actionRef, resource) : 0.0f;
        result = damage;
        if (DAT_146a8c830 && resource) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("GetWorkshopResourceDamage: %s >> %0.2f", resource->GetFormEditorID(), damage);
        }
    } else if (DAT_146a8c830 && params.m_actionRef) {
        TESObjectREFR* ref = params.m_actionRef;
        const uint32_t formID = ref->m_formID;
        ConsoleLog* log = DAT_1458e0ae0;
        log->FUN_141262e90("GetWorkshopResourceDamage: %s(%08x) is not a Workshop activator.", ref->GetFormEditorID(), formID);
    }
    return true;
}
}   // namespace f4m_1404d9ba0

// @f4 0x1404d9cd0
namespace f4m_1404d9cd0 {
// stand-in: TESObjectWEAP::InstanceData (the weapon data an instance can override)
class WeaponInstanceData {
public:
    virtual ~WeaponInstanceData();

    bool IsChargeAttack() const { return (m_flags >> 9) & 1; }

    volatile long m_refCount;           // 08
    uint8_t pad0c[0x110 - 0x0c];
    uint32_t m_flags;                   // 110
};

// stand-in: TESObjectWEAP
class TESObjectWEAP {
public:
    uint8_t pad00[0x198];
    WeaponInstanceData m_weaponData;    // 198
};

// stand-in: BGSObjectInstance (an object with its instance data)
struct BGSObjectInstance {
    TESObjectWEAP* m_object;            // 00
    WeaponInstanceData* m_instanceData; // 08
};

extern uint32_t DAT_1458e2998;          // the equip slot of the right hand weapon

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
    BGSObjectInstance FUN_140dffd00(uint32_t slot);     // the weapon equipped in a slot
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// src: string in the executable (console command table: IsWeaponChargeAttack, condition function)
bool Cmd_IsWeaponChargeAttack_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            BGSObjectInstance weapon = actor->FUN_140dffd00(DAT_1458e2998);
            result = weapon.m_object && (weapon.m_instanceData ? weapon.m_instanceData->IsChargeAttack()
                : weapon.m_object->m_weaponData.IsChargeAttack()) ? 1.0f : 0.0f;
            WeaponInstanceData* instanceData = weapon.m_instanceData;
            if (instanceData && _InterlockedDecrement(&instanceData->m_refCount) == 0)
                delete instanceData;
        }
    }
    return true;
}
}   // namespace f4m_1404d9cd0

// @f4 0x1404d9d70
namespace f4m_1404d9d70 {
// stand-in: what a condition function is evaluated on
struct ConditionCheckParams;

// stand-in: the workshop mode state
class WorkshopModeState {
public:
    bool FUN_142042160(void* menu);     // whether the workshop menu is open in this state
};

extern WorkshopModeState* DAT_1458d0898;    // the workshop mode state singleton
void* FUN_14204ca50();                  // the workshop menu

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsInWorkshopMode, condition function)
bool Cmd_IsInWorkshopMode_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    WorkshopModeState* state = DAT_1458d0898;
    result = state->FUN_142042160(FUN_14204ca50()) ? 1.0f : 0.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsInWorkshopMode: >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d9d70

// @f4 0x1404d9e00
namespace f4m_1404d9e00 {
class Counted_1404d9e00
{
public:
    virtual ~Counted_1404d9e00();

    volatile long refCount;     // 0x008
    char pad00C[0x110 - 0xc];
    uint32_t flags;             // 0x110
};

struct Primary_1404d9e00
{
    char pad000[0x2a8];
    uint32_t flags;             // 0x2A8
};

struct LookupResult_1404d9e00
{
    ~LookupResult_1404d9e00()
    {
        Counted_1404d9e00* held = second;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }

    Primary_1404d9e00* first;   // 0x00
    Counted_1404d9e00* second;  // 0x08
};

class Form_FUN_1404d9e00
{
public:
    LookupResult_1404d9e00 FUN_140dffd00(uint32_t key);

    char pad00[0x1a];
    uint8_t formType;           // 0x1A
};

extern uint32_t DAT_1458e2998;

static inline bool FlagBit11_1404d9e00(uint32_t flags) { return (flags >> 11) & 1; }
// Condition function: 1 when the subject (form type 0x41) has bit 11 set on its looked-up data, else 0.
bool FUN_1404d9e00(Form_FUN_1404d9e00** subject, void* parameter1, void* parameter2, float* result)
{
    Form_FUN_1404d9e00* form = *subject;
    if (form)
    {
        Form_FUN_1404d9e00* actor = form->formType == 0x41 ? form : 0;
        if (actor)
        {
            LookupResult_1404d9e00 lookup = actor->FUN_140dffd00(DAT_1458e2998);
            bool set = lookup.first && (lookup.second ? FlagBit11_1404d9e00(lookup.second->flags) : FlagBit11_1404d9e00(lookup.first->flags));
            *result = set ? 1.0f : 0.0f;
        }
    }
    return true;
}
}   // namespace f4m_1404d9e00

// @f4 0x1404d9ea0
namespace f4m_1404d9ea0 {
extern const float DAT_142c48d60;  // 1.0

struct ActorBase
{
	uint16_t FUN_140372d70();  // calculated level

	uint16_t GetLevel()
	{
		uint16_t result = level;
		if (!result)
			result = FUN_140372d70();
		return result;
	}

	uint8_t  unk00[0x44];
	uint16_t level;  // 44
};

struct Reference
{
	ActorBase* FUN_14047f420();  // actor base
};

struct PlayerLevelSource
{
	uint16_t FUN_140d79e90();  // player level
};

extern PlayerLevelSource* DAT_145aa4388;

struct ConditionSubject
{
	Reference* ref;  // 00
};

bool FUN_1404d9ea0(ConditionSubject* a_subject, void* a_param1, void* a_param2, float* a_result)
{
	if (a_subject->ref) {
		ActorBase* base = a_subject->ref->FUN_14047f420();
		*a_result = (base && base->GetLevel() > DAT_145aa4388->FUN_140d79e90()) ? DAT_142c48d60 : 0.0f;
	}
	return true;
}
}   // namespace f4m_1404d9ea0

// @f4 0x1404d9f20
namespace f4m_1404d9f20 {
// stand-in: TESObjectREFR (only the name getter is used here)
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
    virtual const char* vf1d0();        // 1d0 the display name
};

bool FUN_1401f2f60(TESObjectREFR* ref);             // whether a workshop object has power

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

// src: string in the executable (console command table: IsPowered, condition function)
bool Cmd_IsPowered_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    if (params.m_actionRef) {
        result = FUN_1401f2f60(params.m_actionRef) ? 1.0f : 0.0f;
        if (DAT_146a8c830) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("IsPowered: %s >> %0.2f", params.m_actionRef->vf1d0(), result);
        }
    }
    return true;
}
}   // namespace f4m_1404d9f20

// @f4 0x1404d9fc0
namespace f4m_1404d9fc0 {
struct ConsoleLog_1404d9fc0;

extern ConsoleLog_1404d9fc0* DAT_1458e0ae0;

void FUN_141262e90(ConsoleLog_1404d9fc0* log, const char* format, ...);

extern __declspec(thread) bool DAT_146a8c830; // set while console functions should echo their results

struct Reference_1404d9fc0;
struct Transmitter_1404d9fc0;

Transmitter_1404d9fc0* FUN_140411410(Reference_1404d9fc0* reference, void* scratch); // the reference's transmitter
float                  FUN_140cc1d40(Transmitter_1404d9fc0* transmitter);              // its distance

struct Arguments_1404d9fc0
{
    Reference_1404d9fc0* reference; // 0x00
};

// Console function GetTransmitterDistance.  src: STRING "GetTransmitterDistance >> %0.2f"
bool FUN_1404d9fc0(Arguments_1404d9fc0* arguments, void* unk2, void* unk3, float* result)
{
    *result = 3.402823466e+38f;
    if (arguments->reference)
    {
        uint8_t scratch[8];
        *result = FUN_140cc1d40(FUN_140411410(arguments->reference, scratch));
    }
    if (DAT_146a8c830)
    {
        FUN_141262e90(DAT_1458e0ae0, "GetTransmitterDistance >> %0.2f", *result);
    }
    return true;
}
}   // namespace f4m_1404d9fc0
