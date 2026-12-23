// src/f4staging/f4blk_1404d0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "Actor.h"
#include <cstring>
#include "TESForm.h"
#include "BSTArray.h"

// @f4 0x1404d1050
namespace f4m_1404d1050 {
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
    float FUN_140da7720(TESObjectREFR* target, float angle);    // how free the VATS area at an angle around the target is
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

// src: string in the executable (console command table: GetVATSFrontAreaFree, condition function)
bool Cmd_GetVATSFrontAreaFree_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        if (params.m_actionRef->AsActor())
            result = ((Actor*)params.m_actionRef)->FUN_140da7720((TESObjectREFR*)param1, 0.0f);
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("VATSFrontAreaFree >> %.2f", result);
    return true;
}
}   // namespace f4m_1404d1050

// @f4 0x1404d10d0
namespace f4m_1404d10d0 {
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
    float FUN_140da7720(TESObjectREFR* target, float angle);   // the free area beside the target at an angle
};

extern float DAT_1459d9d84;             // the VATS angle of the right side
extern float DAT_1459d9d88;             // the VATS angle of the left side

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

// src: string in the executable (console command table: GetVATSRightMinusLeftAreaFree, condition function)
bool Cmd_GetVATSRightMinusLeftAreaFree_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    if (actor) {
        TESObjectREFR* target = (TESObjectREFR*)param1;
        result = actor->FUN_140da7720(target, DAT_1459d9d84) - actor->FUN_140da7720(target, DAT_1459d9d88);
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("VATSRightMinusLeftAreaFree >> %.2f", result);
    return true;
}
}   // namespace f4m_1404d10d0

// @f4 0x1404d1190
namespace f4m_1404d1190 {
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
    float FUN_140da7b00(TESObjectREFR* target, float angle);    // how visible the target is from an angle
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

// src: string in the executable (console command table: GetVATSRightTargetVisible, condition function)
bool Cmd_GetVATSRightTargetVisible_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        if (params.m_actionRef->AsActor())
            result = ((Actor*)params.m_actionRef)->FUN_140da7b00((TESObjectREFR*)param1, 1.57079633f);
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("VATSRightTargetVisible >> %.2f", result);
    return true;
}
}   // namespace f4m_1404d1190

// @f4 0x1404d1210
namespace f4m_1404d1210 {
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
    float FUN_140da7b00(TESObjectREFR* target, float angle);    // how visible the target is from an angle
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

// src: string in the executable (console command table: GetVATSLeftTargetVisible, condition function)
bool Cmd_GetVATSLeftTargetVisible_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        if (params.m_actionRef->AsActor())
            result = ((Actor*)params.m_actionRef)->FUN_140da7b00((TESObjectREFR*)param1, 4.71238898f);
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("VATSLeftTargetVisible >> %.2f", result);
    return true;
}
}   // namespace f4m_1404d1210

// @f4 0x1404d1290
namespace f4m_1404d1290 {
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
    float FUN_140da7b00(TESObjectREFR* target, float angle);    // how visible the target is from an angle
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

// src: string in the executable (console command table: GetVATSBackTargetVisible, condition function)
bool Cmd_GetVATSBackTargetVisible_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        if (params.m_actionRef->AsActor())
            result = ((Actor*)params.m_actionRef)->FUN_140da7b00((TESObjectREFR*)param1, 3.14159265f);
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("VATSBackTargetVisible >> %.2f", result);
    return true;
}
}   // namespace f4m_1404d1290

// @f4 0x1404d1310
namespace f4m_1404d1310 {
// The degree-to-radian factor used by the cone check.  src: data in the executable
extern "C" float DAT_1436f0710;
// The cone limit multiplier.  src: data in the executable
extern "C" float DAT_142c5b754;
// The cone limit base.  src: data in the executable
extern "C" float DAT_1459d9d7c;
// The log object.  src: data in the executable
extern "C" void* DAT_1458e0ae0;
// The log format.  src: string in the executable
extern "C" char DAT_142c950d0[];  // "VATSBackRightTargetVisible >> %.2f"
// The per-thread debug flag at .tls offset 0x830.  src: reasoned name
extern "C" __declspec(thread) char DAT_146a8c830;

// Runs the cone check.  src: reasoned name
extern "C" float FUN_140da7b00(void* aSource, void* aTarget, float aAngle);

// Logs a formatted message.  src: reasoned name
extern "C" void FUN_141262e90(void* aLog, const char* aFormat, ...);

// The thing the source pointer is read from.
// src: reasoned name
struct TargetSource
{
    char pad0[0x1A];
    unsigned char m_ucKind;  // +0x1A (0x41 is the wanted kind)
};

// The holder of the source pointer.
// src: reasoned name
struct TargetOwner
{
    TargetSource* m_pSource;  // +0x00
};

bool FUN_1404d1310(TargetOwner* self, void* a2, void* a3, float* out)
{
    *(int*)out = 0;

    TargetSource* source = self->m_pSource;
    if (source)
    {
        TargetSource* match = (source->m_ucKind == 0x41) ? source : NULL;
        if (match)
        {
            float limit = DAT_1459d9d7c - DAT_142c5b754 * DAT_1436f0710;
            *out = FUN_140da7b00(source, a2, limit);
        }
    }

    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, DAT_142c950d0, (double)*out);
    return true;
}
}   // namespace f4m_1404d1310

// @f4 0x1404d13b0
namespace f4m_1404d13b0 {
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
    float FUN_140da7b00(TESObjectREFR* target, float angle);    // how visible the target is from an angle
};

extern float DAT_1436f0710;             // degrees to radians
extern float DAT_1459d9d7c;             // VATS camera angle offset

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

// src: string in the executable (console command table: GetVATSBackLeftTargetVisible, condition function)
bool Cmd_GetVATSBackLeftTargetVisible_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        if (params.m_actionRef->AsActor())
            result = ((Actor*)params.m_actionRef)->FUN_140da7b00((TESObjectREFR*)param1, DAT_1436f0710 * 20.0f + DAT_1459d9d7c);
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("VATSBackLeftTargetVisible >> %.2f", result);
    return true;
}
}   // namespace f4m_1404d13b0

// @f4 0x1404d1440
namespace f4m_1404d1440 {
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
    float FUN_140da7b00(TESObjectREFR* target, float angle);    // how visible the target is from an angle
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

// src: string in the executable (console command table: GetVATSFrontTargetVisible, condition function)
bool Cmd_GetVATSFrontTargetVisible_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        if (params.m_actionRef->AsActor())
            result = ((Actor*)params.m_actionRef)->FUN_140da7b00((TESObjectREFR*)param1, 0.0f);
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("VATSFrontTargetVisible >> %.2f", result);
    return true;
}
}   // namespace f4m_1404d1440

// @f4 0x1404d14c0
namespace f4m_1404d14c0 {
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
    bool FUN_140da8330(TESObjectREFR* target);                  // whether a limb of the target is visible in VATS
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

// src: string in the executable (console command table: GetVATSTargetLimbVisible, condition function)
bool Cmd_GetVATSTargetLimbVisible_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        if (params.m_actionRef->AsActor())
            result = ((Actor*)params.m_actionRef)->FUN_140da8330((TESObjectREFR*)param1) ? 1.0f : 0.0f;
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("VATSTargetLimbVisible >> %.2f", result);
    return true;
}
}   // namespace f4m_1404d14c0

// @f4 0x1404d1550
namespace f4m_1404d1550 {
// Clears the result and returns true.
bool FUN_1404d1550(void* unk1, void* unk2, void* unk3, float* result)
{
    *result = 0.0f;
    return true;
}
}   // namespace f4m_1404d1550

// @f4 0x1404d1560
namespace f4m_1404d1560 {
// Clears the result and returns true.
bool FUN_1404d1560(void* unk1, void* unk2, void* unk3, float* result)
{
    *result = 0.0f;
    return true;
}
}   // namespace f4m_1404d1560

// @f4 0x1404d1570
namespace f4m_1404d1570 {
// stand-in: what a condition function is evaluated on
struct ConditionCheckParams;

extern bool DAT_1437928c8;              // gore is disabled (low violence build)

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsGoreDisabled, condition function)
bool Cmd_IsGoreDisabled_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (DAT_1437928c8 == true)
        result = 1.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsGoreDisabled >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d1570

// @f4 0x1404d15e0
namespace f4m_1404d15e0 {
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

// stand-in: the process lists (only the high-process counts are used here)
struct ProcessLists {
    uint8_t pad00[0x20];
    int32_t m_actorsInHigh;             // 20
    int32_t m_fullyEnabledActorsInHigh; // 24
};

extern ProcessLists* DAT_1458cee98;                 // the process lists singleton

// src: string in the executable (console command table: GetActorsInHigh, condition function)
bool Cmd_GetActorsInHigh_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    result = (float)DAT_1458cee98->m_actorsInHigh;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetActorsInHigh >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d15e0

// @f4 0x1404d1650
namespace f4m_1404d1650 {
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

// stand-in: the process lists (only the high-process counts are used here)
struct ProcessLists {
    uint8_t pad00[0x20];
    int32_t m_actorsInHigh;             // 20
    int32_t m_fullyEnabledActorsInHigh; // 24
};

extern ProcessLists* DAT_1458cee98;                 // the process lists singleton

// src: string in the executable (console command table: GetFullyEnabledActorsInHigh, condition function)
bool Cmd_GetFullyEnabledActorsInHigh_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    result = (float)DAT_1458cee98->m_fullyEnabledActorsInHigh;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetFullyEnabledActorsInHigh >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d1650

// @f4 0x1404d16c0
namespace f4m_1404d16c0 {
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
    float FUN_140e3ba80();               // the direction the actor staggers in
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

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetActorStaggerDirection, condition function)
bool Cmd_GetActorStaggerDirection_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && actor->m_currentProcess)
            result = actor->m_currentProcess->FUN_140e3ba80();
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetActorStaggerDirection >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d16c0

// @f4 0x1404d1750
namespace f4m_1404d1750 {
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
    float FUN_140e3bac0();               // how strongly the actor staggers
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

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetActorStaggerMagnitude, condition function)
bool Cmd_GetActorStaggerMagnitude_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && actor->m_currentProcess)
            result = actor->m_currentProcess->FUN_140e3bac0();
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetActorStaggerMagnitude >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d1750

// @f4 0x1404d18a0
namespace f4m_1404d18a0 {
// stand-in: TESObjectREFR (TESForm virtuals up to the editor id)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void vf08(); virtual void vf10(); virtual void vf18(); virtual void vf20();
    virtual void vf28(); virtual void vf30(); virtual void vf38(); virtual void vf40();
    virtual void vf48(); virtual void vf50(); virtual void vf58(); virtual void vf60();
    virtual void vf68(); virtual void vf70(); virtual void vf78(); virtual void vf80();
    virtual void vf88(); virtual void vf90(); virtual void vf98(); virtual void vfA0();
    virtual void vfA8(); virtual void vfB0(); virtual void vfB8(); virtual void vfC0();
    virtual void vfC8(); virtual void vfD0(); virtual void vfD8(); virtual void vfE0();
    virtual void vfE8(); virtual void vfF0(); virtual void vfF8(); virtual void vf100();
    virtual void vf108(); virtual void vf110(); virtual void vf118(); virtual void vf120();
    virtual void vf128(); virtual void vf130(); virtual void vf138(); virtual void vf140();
    virtual void vf148(); virtual void vf150(); virtual void vf158(); virtual void vf160();
    virtual void vf168(); virtual void vf170(); virtual void vf178(); virtual void vf180();
    virtual void vf188(); virtual void vf190(); virtual void vf198(); virtual void vf1A0();
    virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8(); virtual void vf1C0();
    virtual void vf1C8();
    virtual const char* GetFormEditorID();          // 1d0

    int32_t FUN_1403fe140();            // the total value of the items in the inventory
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

// src: string in the executable (console command table: GetInventoryValue, condition function)
bool Cmd_GetInventoryValue_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        float value = (float)params.m_actionRef->FUN_1403fe140();
        result = value;
        if (DAT_146a8c830) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("GetInventoryValue '%s' >> %0.2f", params.m_actionRef->GetFormEditorID(), value);
        }
    }
    return true;
}
}   // namespace f4m_1404d18a0

// @f4 0x1404d1940
namespace f4m_1404d1940 {
// Condition function: 1 when the subject reference has the keyword. Logs with console output on.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types; the bases of TESObjectREFR before its keyword interface after
// CommonLibF4 TESObjectREFRs.h.
class BGSKeyword;
class TBO_InstanceData;

class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();

    unsigned char unknown008[0x8];
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
class BGSInventoryListEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* keyword, const TBO_InstanceData* data) const;   // slot 01
};

class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase
{
};

// src: CommonLibF4 Script.h
struct ConditionCheckParams
{
    TESObjectREFR* actionRef;
    unsigned char unknown008[0x60];
};

class ConsoleLog;
extern ConsoleLog* DAT_1458e0ae0;                      // ConsoleLog::singleton (src: CommonLibF4 Console.h, id 689441)

class ConsoleLog
{
public:
    static ConsoleLog* GetSingleton() { return DAT_1458e0ae0; }   // src: CommonLibF4 Console.h
    void FUN_141262e90(const char* format, ...);
};

extern __declspec(thread) bool DAT_146a8c830;          // the thread's console output flag

bool FUN_1404d1940(ConditionCheckParams& data, BGSKeyword* keyword, void* otherParameter, float& result)
{
    result = 0.0f;
    if (data.actionRef && keyword && data.actionRef->HasKeyword(keyword, 0))
        result = 1.0f;
    if (DAT_146a8c830)
        ConsoleLog::GetSingleton()->FUN_141262e90("HasKeyword >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d1940

// @f4 0x1404d19c0
namespace f4m_1404d19c0 {
struct ObjectReference;
struct Keyword;
struct ScriptLogger;

extern __declspec(thread) bool DAT_146a8c830;
extern ScriptLogger* DAT_1458e0ae0;
bool FUN_1403f6e00(const ObjectReference* subject, const Keyword* keyword);
void FUN_141262e90(ScriptLogger* logger, const char* format, ...);

bool FUN_1404d19c0(const ObjectReference* const* subject, const Keyword* keyword,
                   const void*, float* result)
{
    const float defaultResult = 0.0f;
    memcpy(result, &defaultResult, sizeof(defaultResult));
    const ObjectReference* reference = *subject;
    if (reference && keyword && FUN_1403f6e00(reference, keyword))
        *result = 1.0f;

    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "HasMagicEffeKeyword >> %0.2f", *result);
    return true;
}
}   // namespace f4m_1404d19c0

// @f4 0x1404d1a40
namespace f4m_1404d1a40 {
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
    bool IsCommandedActor() const { return (m_flags43C & 0x10000) != 0; }

    uint8_t pad20[0x43c - 0x20];
    uint32_t m_flags43C;                // 43c (bit 16: commanded)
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

// src: string in the executable (console command table: IsCommandedActor, condition function)
bool Cmd_IsCommandedActor_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && actor->IsCommandedActor())
            result = 1.0f;
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsCommandedActor >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d1a40

// @f4 0x1404d1ac0
namespace f4m_1404d1ac0 {
class BGSKeyword;
struct ConditionCheckParams;

// stand-in: what the form list visitor captures (the condition and its result)
struct WornHasKeywordCheck {
    ConditionCheckParams* m_params;     // 00
    float* m_result;                    // 08
};

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

void FUN_1404dca80(TESForm* list, WornHasKeywordCheck& check);  // checks the keywords of a form list

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    bool FUN_140400050(TESForm* keyword);   // whether something the reference wears has a keyword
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

// src: string in the executable (console command table: WornHasKeyword, condition function)
bool Cmd_WornHasKeyword_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    TESForm* form = (TESForm*)param1;
    if (params.m_actionRef && form) {
        if (form->m_formType == 0x5e) {
            WornHasKeywordCheck check;
            check.m_params = &params;
            check.m_result = &result;
            FUN_1404dca80(form, check);
        } else if (params.m_actionRef->FUN_140400050(form)) {
            result = 1.0f;
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("WornHasKeyword >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d1ac0

// @f4 0x1404d1b60
namespace f4m_1404d1b60 {
// Condition function: 1 when the subject reference has the location reference type. Logs with console output
// on.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; layouts after CommonLibF4, F4SE and the code.
class TESObjectREFR;
class BGSLocationRefType;

// src: CommonLibF4 Script.h
struct ConditionCheckParams
{
    TESObjectREFR* actionRef;
    unsigned char unknown008[0x60];
};

class ConsoleLog;
extern ConsoleLog* DAT_1458e0ae0;                      // ConsoleLog::singleton (src: CommonLibF4 Console.h, id 689441)

class ConsoleLog
{
public:
    static ConsoleLog* GetSingleton() { return DAT_1458e0ae0; }   // src: CommonLibF4 Console.h
    void FUN_141262e90(const char* format, ...);
};

extern __declspec(thread) bool DAT_146a8c830;          // the thread's console output flag
bool FUN_140480d10(TESObjectREFR* reference, BGSLocationRefType* type);

bool FUN_1404d1b60(ConditionCheckParams& data, BGSLocationRefType* type, void* otherParameter, float& result)
{
    result = 0.0f;
    if (data.actionRef && type && FUN_140480d10(data.actionRef, type))
        result = 1.0f;
    if (DAT_146a8c830)
        ConsoleLog::GetSingleton()->FUN_141262e90("HasRefType >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d1b60

// @f4 0x1404d1be0
namespace f4m_1404d1be0 {
// Condition function: 1 when the subject's current location has the keyword. Logs with console output on.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types; layouts and bases after CommonLibF4 TESForms.h and
// FormComponents.h.
class BGSKeyword;
class TBO_InstanceData;

class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

class TESFullName
{
public:
    virtual ~TESFullName();

    unsigned char unknown008[0x8];
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* keyword, const TBO_InstanceData* data) const;   // slot 01
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
};

// src: RTTI (BGSLocation)
class BGSLocation : public TESForm, public TESFullName, public BGSKeywordForm
{
};

class TESObjectREFR;

// src: CommonLibF4 Script.h
struct ConditionCheckParams
{
    TESObjectREFR* actionRef;
    unsigned char unknown008[0x60];
};

class ConsoleLog;
extern ConsoleLog* DAT_1458e0ae0;                      // ConsoleLog::singleton (src: CommonLibF4 Console.h, id 689441)

class ConsoleLog
{
public:
    static ConsoleLog* GetSingleton() { return DAT_1458e0ae0; }   // src: CommonLibF4 Console.h
    void FUN_141262e90(const char* format, ...);
};

extern __declspec(thread) bool DAT_146a8c830;          // the thread's console output flag
BGSLocation* FUN_14040eff0(TESObjectREFR* reference);

bool FUN_1404d1be0(ConditionCheckParams& data, BGSKeyword* keyword, void* otherParameter, float& result)
{
    result = 0.0f;
    if (data.actionRef)
    {
        BGSLocation* location = FUN_14040eff0(data.actionRef);
        if (location && keyword && location->HasKeyword(keyword, 0))
            result = 1.0f;
    }
    if (DAT_146a8c830)
        ConsoleLog::GetSingleton()->FUN_141262e90("LocationHasKeyword >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d1be0

// @f4 0x1404d1c80
namespace f4m_1404d1c80 {
class TESObjectREFR;

extern __declspec(thread) bool DAT_146a8c830;
extern void* DAT_1458e0ae0;

void FUN_141262e90(void* log, const char* format, ...);
void* FUN_14040eff0(void* form);
bool FUN_14037fcb0(void* a, void* b, int c);

bool HasRefType(TESObjectREFR** apRefObject, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    if (*apRefObject) {
        void* base = FUN_14040eff0(*apRefObject);
        if (base && apParam1) {
            if (FUN_14037fcb0(base, apParam1, 0)) {
                afReturnValue = 1.0f;
            }
        }
    }
    if (DAT_146a8c830) {
        FUN_141262e90(DAT_1458e0ae0, "HasRefType >> %0.2f", (double)afReturnValue);
    }
    return true;
}
}   // namespace f4m_1404d1c80

// @f4 0x1404d1d20
namespace f4m_1404d1d20 {
// stand-in: BGSLocation
class BGSLocation {
public:
    uint8_t pad00[0x134];
    bool m_cleared;                     // 134
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    BGSLocation* FUN_14040eff0();       // the reference's current location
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

// src: string in the executable (console command table: GetCurrentLocationCleared, condition function)
bool Cmd_GetCurrentLocationCleared_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        BGSLocation* location = params.m_actionRef->FUN_14040eff0();
        if (location && location->m_cleared)
            result = 1.0f;
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetCurrentLocationCleared >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d1d20

// @f4 0x1404d1da0
namespace f4m_1404d1da0 {
// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    bool FUN_1403eb220(TESObjectREFR* other, bool checkPortals);    // whether two references share a space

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

// src: string in the executable (console command table: IsInSameSpace, condition function)
bool Cmd_IsInSameSpace_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (param1 && params.m_actionRef && params.m_actionRef->FUN_1403eb220((TESObjectREFR*)param1, true))
        result = 1.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsInSameSpace >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d1da0

// @f4 0x1404d1e20
namespace f4m_1404d1e20 {
// stand-in: the encounter zone of a location
struct BGSEncounterZone {
    uint8_t pad00[0x32];
    uint8_t m_flags;                    // 32: 1 never resets
};

// stand-in: BGSLocation
class BGSLocation {
public:
    BGSEncounterZone* FUN_14037f080(bool checkParents);   // the location's encounter zone
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    BGSLocation* FUN_14040eff0();       // the reference's current location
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

// src: string in the executable (console command table: LocationAllowsReset, condition function)
bool Cmd_LocationAllowsReset_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        BGSLocation* location = params.m_actionRef->FUN_14040eff0();
        BGSEncounterZone* zone;
        if (!location || !(zone = location->FUN_14037f080(true)) || !(zone->m_flags & 1))
            result = 1.0f;
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("LocationAllowsReset >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d1e20

// @f4 0x1404d1eb0
namespace f4m_1404d1eb0 {
class TESObjectREFR;

// stand-in: BGSLocation
class BGSLocation {
public:
    bool FUN_14037fd10(TESObjectREFR* ref, bool checkChildren);  // whether this is the reference's editor location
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

// src: string in the executable (console command table: GetIsEditorLocation, condition function)
bool Cmd_GetIsEditorLocation_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (param1 && params.m_actionRef && ((BGSLocation*)param1)->FUN_14037fd10(params.m_actionRef, true))
        result = 1.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetIsEditorLoc >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d1eb0

// @f4 0x1404d1f30
namespace f4m_1404d1f30 {
struct Location;
struct Reference;
struct ConsoleLog;

struct ConditionSubject
{
    Reference* reference;
};

extern __declspec(thread) bool DAT_146a8c830;
extern ConsoleLog* DAT_1458e0ae0;

bool FUN_14037fd10(const Location* location, Reference* reference, uint32_t flags);
void FUN_141262e90(ConsoleLog* console, const char* format, ...);

bool FUN_1404d1f30(const ConditionSubject& subject, const Location* location,
                    const void*, float* result)
{
    const float outsideLocation = 0.0f;
    memcpy(result, &outsideLocation, sizeof(outsideLocation));
    if (location && subject.reference && FUN_14037fd10(location, subject.reference, 0))
    {
        *result = 1.0f;
    }
    if (DAT_146a8c830)
    {
        FUN_141262e90(DAT_1458e0ae0, "GetInCurrentLocation >> %0.2f", *result);
    }
    return true;
}
}   // namespace f4m_1404d1f30

// @f4 0x1404d1fb0
namespace f4m_1404d1fb0 {
class TESObjectREFR;

// src: PC_PDB_2019 BGSLocation
class BGSLocation : public TESForm {
public:
    bool IsRefAtLocation(const TESObjectREFR* apRef, bool abCheckChildren) const;
};

// A position in a BSTArray.
class Unknown1404d1fb0Iterator {
public:
    explicit Unknown1404d1fb0Iterator(TESForm** item) : item(item) {}
    TESForm**& Get() { return item; }
    TESForm*& operator*() const { return *item; }
    Unknown1404d1fb0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown1404d1fb0Iterator& other) const { return item != other.item; }

    TESForm** item;
};

// A BSTArray<TESForm*> on the heap allocator.
class Unknown1404d1fb0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1404d1fb0Iterator begin()
    {
        TESForm** first = nullptr;
        if (size) {
            first = static_cast<TESForm**>(data);
        }
        return Unknown1404d1fb0Iterator(first);
    }
    Unknown1404d1fb0Iterator end()
    {
        TESForm** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<TESForm**>(data) + size;
        }
        return Unknown1404d1fb0Iterator(last);
    }
};

// A list of forms.  src: PC_PDB_2019 BGSListForm
class BGSListForm : public TESForm {
public:
    Unknown1404d1fb0Array ArrayOfForms;
};

// src: PC_PDB_2019 ConditionCheckParams
struct ConditionCheckParams {
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
};

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    static ConsoleLog* GetSingleton();
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

inline ConsoleLog* ConsoleLog::GetSingleton()
{
    return DAT_1458e0ae0;
}

// Whether condition checks print their results to the console (per thread).
extern __declspec(thread) bool DAT_146a8c830;

// A script.  src: PC_PDB_2019 Script
class Script {
public:
    static bool GetInCurrentLocFormListConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

// src: PC_PDB_2019 0x1404d1fb0
bool Script::GetInCurrentLocFormListConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    BGSListForm* pList = static_cast<BGSListForm*>(apParam1);
    if (pList) {
        TESObjectREFR* pRef = arData.pActionRef;
        if (pRef) {
            float fResult = 0.0f;
            for (auto& pForm : pList->ArrayOfForms) {
                if (pForm->cFormType == 0x6b && static_cast<BGSLocation*>(pForm)->IsRefAtLocation(pRef, false)) {
                    fResult = 1.0f;
                    break;
                }
            }
            afReturnValue = fResult;
        }
    }
    if (DAT_146a8c830) {
        ConsoleLog::GetSingleton()->PrintLine("GetInCurrentLocFormList >> %0.2f", afReturnValue);
    }
    return true;
}
}   // namespace f4m_1404d1fb0
