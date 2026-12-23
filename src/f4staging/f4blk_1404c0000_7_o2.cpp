// src/f4staging/f4blk_1404c0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstring>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "TESObjectREFR.h"
#include <stdint.h>

// @f4 0x1404c7090
namespace f4m_1404c7090 {
class ExtraDataList;
class BGSEquipSlot;
struct InstanceData;

// stand-in: TESForm
class TESForm {
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0A0(); virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8();
    virtual void vf0C0(); virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8();
    virtual void vf0E0(); virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1A0(); virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8();
    virtual void vf1C0(); virtual void vf1C8();
    virtual const char* GetFormEditorID() const;
};

// stand-in: TESObjectREFR (only the base object and the extra data are used here)
class TESObjectREFR {
public:
    uint8_t pad00[0xe0];
    TESForm* m_baseObject;              // e0
    uint8_t pad0e8[0x100 - 0xe8];
    ExtraDataList* m_extraList;         // 100
};

InstanceData* FUN_14008a430(ExtraDataList* extra);  // the instance data stored in the extra data
TESForm* FUN_14013f630(TESForm* item, InstanceData* data);  // the equip slot an item uses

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

// src: string in the executable (console command table: GetIsUsedItemEquipType, condition function)
bool Cmd_GetIsUsedItemEquipType_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    TESForm* slot = (TESForm*)param1;
    result = 0;
    if (params.m_actionRef) {
        InstanceData* data = FUN_14008a430(params.m_actionRef->m_extraList);
        if (FUN_14013f630(params.m_actionRef->m_baseObject, data) == slot)
            result = 1.0f;
    }
    if (DAT_146a8c830) {
        ConsoleLog* log = DAT_1458e0ae0;
        const char* value = result > 0.0f ? "true" : "false";
        log->FUN_141262e90("GetIsUsedItemEquipType '%s' >> %s", slot->GetFormEditorID(), value);
    }
    return true;
}
}   // namespace f4m_1404c7090

// @f4 0x1404c7160
namespace f4m_1404c7160 {
class Actor;

// stand-in: TESObjectREFR (virtuals up to the editor ID getter; only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    virtual ~TESObjectREFR();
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

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    float FUN_140dfea20(Actor* other);  // the threat this actor poses to another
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

// src: string in the executable (console command table: GetThreatRatio, condition function)
bool Cmd_GetThreatRatio_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = 0;
    if (params.m_actionRef)
        actor = params.m_actionRef->AsActor();
    Actor* target = (Actor*)param1;
    if (actor && target) {
        const float ratio = actor->FUN_140dfea20(target) / target->FUN_140dfea20(actor);
        result = ratio;
        if (DAT_146a8c830) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("GetThreatRatio: '%s' to '%s' >> %.2f", actor->GetFormEditorID(), target->GetFormEditorID(), ratio);
        }
    } else if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("GetThreatRatio >> FAILED");
    }
    return true;
}
}   // namespace f4m_1404c7160

// @f4 0x1404c7290
namespace f4m_1404c7290 {
// src: RTTI (class key)
struct ConditionCheckParams;

// Console and condition functions.  src: RTTI
class Script {
public:
    static bool GetIsAlignmentConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);
};

// A condition that always evaluates to 0.  src: modding community (Buffout 4 PDB)
bool Script::GetIsAlignmentConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0.0f;
    return true;
}
}   // namespace f4m_1404c7290

// @f4 0x1404c72a0
namespace f4m_1404c72a0 {
// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    int32_t FUN_14013c5b0();            // the reference's destruction stage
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

// src: string in the executable (console command table: GetDestructionStage, condition function)
bool Cmd_GetDestructionStage_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = -1.0f;
    if (params.m_actionRef)
        result = (float)params.m_actionRef->FUN_14013c5b0();
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetDestructionStage >> %.2f", result);
    return true;
}
}   // namespace f4m_1404c72a0

// @f4 0x1404c7320
namespace f4m_1404c7320 {
struct Object;
struct Object2;
struct SmartPtr;
struct Object4;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0xb5c];
    int mb5c; // +0xb5c
};

struct SmartPtr
{
    void* ptr; // +0x0
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    unsigned int m8; // +0x8
};

extern Object2* __restrict DAT_145aa4388;
void FUN_14000ac90(void*, void*, void*, Object*);

bool FUN_1404c7320(void* apArg1, void* __restrict apArg2, void* apArg3, Object* apArg4)
{
    SmartPtr spgrab;
    int tmp2;
    apArg4->m0 = 0;
    tmp2 = DAT_145aa4388->mb5c;
    spgrab.ptr = 0;
    FUN_14000ac90(&tmp2, &spgrab, apArg3, apArg4);
    void* grabbed = spgrab.ptr;
    if (apArg2 != 0 && grabbed == apArg2)
    {
        apArg4->m0 = 0x3f800000;
    }
    if (grabbed != 0)
    {
        Object4* sub = (Object4*)((uint8_t*)grabbed + 0x20);
        unsigned long result2 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result2 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
    return true;
}
}   // namespace f4m_1404c7320

// @f4 0x1404c73b0
namespace f4m_1404c73b0 {
struct EncounterZone;
struct WorldSpace;
struct Location;
struct ConsoleLog;

struct Reference
{
    uint8_t baseReference[0xb8];
    Location* location;
};

struct ConditionSubject
{
    Reference* reference;
};

extern __declspec(thread) bool DAT_146a8c830;
extern ConsoleLog* DAT_1458e0ae0;

EncounterZone* FUN_1403b3400(Location* location);
WorldSpace* FUN_14040f290(Reference* reference);
EncounterZone* FUN_140493450(WorldSpace* world);
void FUN_141262e90(ConsoleLog* console, const char* format, ...);

bool FUN_1404c73b0(const ConditionSubject& subject, const EncounterZone* expectedZone,
                    const void*, float* result)
{
    const float outsideZone = 0.0f;
    memcpy(result, &outsideZone, sizeof(outsideZone));
    EncounterZone* zone = 0;

    if (subject.reference && expectedZone)
    {
        Location* location = subject.reference->location;
        if (location)
        {
            zone = FUN_1403b3400(location);
        }
        if (!zone)
        {
            WorldSpace* world = FUN_14040f290(subject.reference);
            if (world)
            {
                zone = FUN_140493450(world);
            }
        }
        if (zone == expectedZone)
        {
            *result = 1.0f;
        }
    }

    if (DAT_146a8c830)
    {
        FUN_141262e90(DAT_1458e0ae0, "GetInZone >> %0.2f", *result);
    }
    return true;
}
}   // namespace f4m_1404c73b0

// @f4 0x1404c7480
namespace f4m_1404c7480 {
class Actor;

// one component of a vector, selected with a lane mask (the mask-and-broadcast form Havok uses)
inline float GetMaskedComponent(__m128 v, const __m128* maskPtr)
{
    const __m128 mask = _mm_load_ps((const float*)maskPtr);
    const __m128 a = _mm_and_ps(mask, v);
    const __m128 b = _mm_or_ps(_mm_shuffle_ps(a, a, 0x4e), a);
    const __m128 c = _mm_or_ps(_mm_shuffle_ps(b, b, 0xb1), b);
    return _mm_cvtss_f32(c);
}

extern const __m128 DAT_142c936c0;      // lane mask of x
extern const __m128 DAT_142c936d0;      // lane mask of y
extern const __m128 DAT_142c936f0;      // lane mask of z
extern float DAT_1436f074c;             // game units per Havok unit

// stand-in: bhkCharacterController (only the velocity is used here)
class bhkCharacterController {
public:
    uint8_t pad00[0x160];
    __m128 m_velocity;                  // 160
};

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bhkCharacterController* GetCharController() const;
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams;
struct Script { static bool GetVelocityConditionFunction(ConditionCheckParams&, void*, void*, float&); };
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: PC_PDB_2019 0x1404c7480
bool Script::GetVelocityConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    const char axis = (char)(intptr_t)param1;
    Actor* actor = 0;
    if (params.m_actionRef)
        actor = params.m_actionRef->AsActor();
    if (actor) {
        bhkCharacterController* controller = actor->GetCharController();
        if (controller) {
            NiPoint3 v;
            v.x = GetMaskedComponent(controller->m_velocity, &DAT_142c936c0) * DAT_1436f074c;
            v.y = GetMaskedComponent(controller->m_velocity, &DAT_142c936d0) * DAT_1436f074c;
            v.z = GetMaskedComponent(controller->m_velocity, &DAT_142c936f0) * DAT_1436f074c;
            const float x = v.x, y = v.y, z = v.z;
            switch (axis) {
            case 'X':
                result = x;
                break;
            case 'Y':
                result = y;
                break;
            case 'Z':
                result = z;
                break;
            }
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->PrintLine("GetVelocity >> (%C) %0.2f", axis, result);
    return true;
}
}   // namespace f4m_1404c7480

// @f4 0x1404c75b0
namespace f4m_1404c75b0 {
// stand-in: TESForm (virtuals up to 0x258)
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
    virtual void* vf258();              // 258: the water data of the form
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

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsWaterObject, condition function)
bool Cmd_IsWaterObject_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef && params.m_actionRef->m_baseForm->vf258())
        result = 1.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsWaterActivator >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404c75b0

// @f4 0x1404c7630
namespace f4m_1404c7630 {
// Condition function: the distance between the subject and another reference. Logs with console output on.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).

typedef unsigned int uint32_t;

// Private stand-ins until include/ has the types; layouts after CommonLibF4 and the code.
class TESForm
{
public:
    bool TestFlag(uint32_t bit) const { return ((formFlags >> bit) & 1) != 0; }

    unsigned char unknown000[0x10];
    uint32_t formFlags;                  // src: CommonLibF4 TESForms.h
};

class TESObjectREFR : public TESForm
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
float FUN_14040f620(TESObjectREFR* reference, TESObjectREFR* other, bool flag, bool eitherHasFlag14);

bool FUN_1404c7630(ConditionCheckParams& data, TESObjectREFR* other, void* otherParameter, float& result)
{
    if (data.actionRef && other)
    {
        bool eitherHasFlag14 = data.actionRef->TestFlag(14) || other->TestFlag(14);
        result = FUN_14040f620(data.actionRef, other, true, eitherHasFlag14);
    }
    if (DAT_146a8c830)
        ConsoleLog::GetSingleton()->FUN_141262e90("GetDistance >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404c7630

// @f4 0x1404c7810
namespace f4m_1404c7810 {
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

// src: string in the executable (console command table: GetPos, condition function)
bool Cmd_GetPos_Eval(ConditionCheckParams& params, int32_t axis, void* param2, float& result)
{
    TESObjectREFR* ref = params.m_actionRef;
    if (ref) {
        NiPoint3 position = ref->data.Location;
        switch (axis) {
        case 'X':
            result = position.x;
            break;
        case 'Y':
            result = position.y;
            break;
        case 'Z':
            result = position.z;
            break;
        }
        if (DAT_146a8c830)
            DAT_1458e0ae0->FUN_141262e90("GetPos: %c >> %0.2f", axis, result);
    }
    return true;
}
}   // namespace f4m_1404c7810

// @f4 0x1404c78b0
namespace f4m_1404c78b0 {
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

extern float DAT_1436f070c;                         // degrees per radian (180 / pi)

// src: string in the executable (console command table: GetAngle, condition function)
bool Cmd_GetAngle_Eval(ConditionCheckParams& params, int32_t axis, void* param2, float& result)
{
    TESObjectREFR* ref = params.m_actionRef;
    if (ref) {
        switch (axis) {
        case 'X':
            result = DAT_1436f070c * ref->data.Angle.x;
            break;
        case 'Y':
            result = DAT_1436f070c * ref->data.Angle.y;
            break;
        case 'Z':
            result = DAT_1436f070c * ref->data.Angle.z;
            break;
        }
        if (DAT_146a8c830)
            DAT_1458e0ae0->FUN_141262e90("GetAngle: %c >> %0.2f", axis, result);
    }
    return true;
}
}   // namespace f4m_1404c78b0

// @f4 0x1404c7960
namespace f4m_1404c7960 {
// An object placed in the world; only the function that gives its starting position is used here.
class TESObjectREFR {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual NiPoint3 GetStartingPosition();
};

struct ConsoleLog;

// What a condition function is run on.
struct ConditionSubject {
    TESObjectREFR* reference;
};

void FUN_141262e90(ConsoleLog* log, const char* format, ...);

// Whether the calling thread echoes condition results to the console.
extern __declspec(thread) bool DAT_146a8c830;
extern ConsoleLog* DAT_1458e0ae0;

// Condition function: one coordinate of the subject's starting position; the axis is the letter X, Y or Z.
// src: STRING "GetStartingPos: %c >> %0.2f"
bool GetStartingPos(ConditionSubject* subject, void* axisLetter, void* param2, float* result)
{
    TESObjectREFR* reference = subject->reference;
    int32_t axis = static_cast<int32_t>(reinterpret_cast<intptr_t>(axisLetter));
    if (reference) {
        NiPoint3 position = reference->GetStartingPosition();
        switch (axis) {
        case 'X':
            *result = position.x;
            break;
        case 'Y':
            *result = position.y;
            break;
        case 'Z':
            *result = position.z;
            break;
        }
        if (DAT_146a8c830) {
            FUN_141262e90(DAT_1458e0ae0, "GetStartingPos: %c >> %0.2f", axis, *result);
        }
    }
    return true;
}
}   // namespace f4m_1404c7960

// @f4 0x1404c7b80
namespace f4m_1404c7b80 {
extern float DAT_1436f070c;

struct Vtbl {
    uint8_t pad[0x348];
    void (*fn348)(void*, float*);
};

struct Inner {
    Vtbl* vtbl;
};

struct Holder {
    Inner* inner;
};

bool FUN_1404c7b80(Holder* holder, uint64_t index, void* unused, float* out)
{
    Inner* obj = holder->inner;
    float values[4];
    if (obj != nullptr) {
        obj->vtbl->fn348(obj, values);
        switch ((int)index) {
        case 0x58:
            *out = DAT_1436f070c * values[0];
            break;
        case 0x59:
            *out = DAT_1436f070c * values[1];
            break;
        case 0x5a:
            *out = DAT_1436f070c * values[2];
            break;
        default:
            break;
        }
    }
    return true;
}
}   // namespace f4m_1404c7b80

// @f4 0x1404c7c20
namespace f4m_1404c7c20 {
// Condition function: 1 while any menu has put the game in menu mode. Logs with console output on.
// Paired with Skyrim SE's MenuMode condition through the script-function table; written from the Fallout 4 code.


// Private stand-ins until include/ has the types; layouts after CommonLibF4 and the code.
class TESObjectREFR;

class UI;
extern UI* DAT_1458d0898;                              // UI::singleton (src: CommonLibF4 UI.h, id 548587)

class UI
{
public:
    static UI* GetSingleton() { return DAT_1458d0898; }          // src: CommonLibF4 UI.h

    unsigned char unknown000[0x1E0];
    uint32_t menuMode;                   // src: CommonLibF4 UI.h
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

bool FUN_1404c7c20(ConditionCheckParams& data, void* parameter2, void* parameter1, float& result)
{
    result = UI::GetSingleton()->menuMode > 0 ? 1.0f : 0.0f;
    if (DAT_146a8c830)
        ConsoleLog::GetSingleton()->FUN_141262e90("MenuMode >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404c7c20

// @f4 0x1404c7c90
namespace f4m_1404c7c90 {
// stand-in: what a condition function is evaluated on
struct ConditionCheckParams;

// stand-in: the timer the seconds are counted on
struct ConditionTimer {
    uint8_t pad00[0x30];
    bool m_started;                     // 30
    uint8_t pad31[0x50 - 0x31];
    float m_seconds;                    // 50
};

extern float DAT_145b5b6d0;             // the seconds passed this frame

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetSecondsPassed, condition function)
bool Cmd_GetSecondsPassed_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    ConditionTimer* timer = (ConditionTimer*)param1;
    if (timer && timer->m_started && timer->m_seconds > 0.0f)
        result = timer->m_seconds;
    else
        result = DAT_145b5b6d0;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetSecondsPassed >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404c7c90

// @f4 0x1404c7d10
namespace f4m_1404c7d10 {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESNPC (the actor base)
class TESNPC {
public:
    bool IsUnique() const { return (m_flags >> 5) & 1; }

    uint8_t pad00[0x70];
    uint32_t m_flags;                   // 70
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESNPC* FUN_140d702a0();            // the actor base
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

// src: string in the executable (console command table: IsUnique, condition function)
bool Cmd_IsUnique_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    result = 0;
    if (actor && actor->FUN_140d702a0()->IsUnique())
        result = 1.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsUnique >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404c7d10

// @f4 0x1404c7da0
namespace f4m_1404c7da0 {
struct NiAVObject;

struct TESObjectREFR {
    virtual void VFunc000() = 0;
    virtual void VFunc001() = 0;
    virtual void VFunc002() = 0;
    virtual void VFunc003() = 0;
    virtual void VFunc004() = 0;
    virtual void VFunc005() = 0;
    virtual void VFunc006() = 0;
    virtual void VFunc007() = 0;
    virtual void VFunc008() = 0;
    virtual void VFunc009() = 0;
    virtual void VFunc010() = 0;
    virtual void VFunc011() = 0;
    virtual void VFunc012() = 0;
    virtual void VFunc013() = 0;
    virtual void VFunc014() = 0;
    virtual void VFunc015() = 0;
    virtual void VFunc016() = 0;
    virtual void VFunc017() = 0;
    virtual void VFunc018() = 0;
    virtual void VFunc019() = 0;
    virtual void VFunc020() = 0;
    virtual void VFunc021() = 0;
    virtual void VFunc022() = 0;
    virtual void VFunc023() = 0;
    virtual void VFunc024() = 0;
    virtual void VFunc025() = 0;
    virtual void VFunc026() = 0;
    virtual void VFunc027() = 0;
    virtual void VFunc028() = 0;
    virtual void VFunc029() = 0;
    virtual void VFunc030() = 0;
    virtual void VFunc031() = 0;
    virtual void VFunc032() = 0;
    virtual void VFunc033() = 0;
    virtual void VFunc034() = 0;
    virtual void VFunc035() = 0;
    virtual void VFunc036() = 0;
    virtual void VFunc037() = 0;
    virtual void VFunc038() = 0;
    virtual void VFunc039() = 0;
    virtual void VFunc040() = 0;
    virtual void VFunc041() = 0;
    virtual void VFunc042() = 0;
    virtual void VFunc043() = 0;
    virtual void VFunc044() = 0;
    virtual void VFunc045() = 0;
    virtual void VFunc046() = 0;
    virtual void VFunc047() = 0;
    virtual void VFunc048() = 0;
    virtual void VFunc049() = 0;
    virtual void VFunc050() = 0;
    virtual void VFunc051() = 0;
    virtual void VFunc052() = 0;
    virtual void VFunc053() = 0;
    virtual void VFunc054() = 0;
    virtual void VFunc055() = 0;
    virtual void VFunc056() = 0;
    virtual void VFunc057() = 0;
    virtual void VFunc058() = 0;
    virtual void VFunc059() = 0;
    virtual void VFunc060() = 0;
    virtual void VFunc061() = 0;
    virtual void VFunc062() = 0;
    virtual void VFunc063() = 0;
    virtual void VFunc064() = 0;
    virtual void VFunc065() = 0;
    virtual void VFunc066() = 0;
    virtual void VFunc067() = 0;
    virtual void VFunc068() = 0;
    virtual void VFunc069() = 0;
    virtual void VFunc070() = 0;
    virtual void VFunc071() = 0;
    virtual void VFunc072() = 0;
    virtual void VFunc073() = 0;
    virtual void VFunc074() = 0;
    virtual void VFunc075() = 0;
    virtual void VFunc076() = 0;
    virtual void VFunc077() = 0;
    virtual void VFunc078() = 0;
    virtual void VFunc079() = 0;
    virtual void VFunc080() = 0;
    virtual void VFunc081() = 0;
    virtual void VFunc082() = 0;
    virtual void VFunc083() = 0;
    virtual void VFunc084() = 0;
    virtual void VFunc085() = 0;
    virtual void VFunc086() = 0;
    virtual void VFunc087() = 0;
    virtual void VFunc088() = 0;
    virtual void VFunc089() = 0;
    virtual void VFunc090() = 0;
    virtual void VFunc091() = 0;
    virtual void VFunc092() = 0;
    virtual void VFunc093() = 0;
    virtual void VFunc094() = 0;
    virtual void VFunc095() = 0;
    virtual void VFunc096() = 0;
    virtual void VFunc097() = 0;
    virtual void VFunc098() = 0;
    virtual void VFunc099() = 0;
    virtual void VFunc100() = 0;
    virtual void VFunc101() = 0;
    virtual void VFunc102() = 0;
    virtual void VFunc103() = 0;
    virtual void VFunc104() = 0;
    virtual void VFunc105() = 0;
    virtual void VFunc106() = 0;
    virtual void VFunc107() = 0;
    virtual void VFunc108() = 0;
    virtual void VFunc109() = 0;
    virtual void VFunc110() = 0;
    virtual void VFunc111() = 0;
    virtual void VFunc112() = 0;
    virtual void VFunc113() = 0;
    virtual void VFunc114() = 0;
    virtual void VFunc115() = 0;
    virtual void VFunc116() = 0;
    virtual void VFunc117() = 0;
    virtual void VFunc118() = 0;
    virtual void VFunc119() = 0;
    virtual void VFunc120() = 0;
    virtual void VFunc121() = 0;
    virtual void VFunc122() = 0;
    virtual void VFunc123() = 0;
    virtual void VFunc124() = 0;
    virtual void VFunc125() = 0;
    virtual void VFunc126() = 0;
    virtual void VFunc127() = 0;
    virtual void VFunc128() = 0;
    virtual void VFunc129() = 0;
    virtual void VFunc130() = 0;
    virtual void VFunc131() = 0;
    virtual void VFunc132() = 0;
    virtual void VFunc133() = 0;
    virtual void VFunc134() = 0;
    virtual void VFunc135() = 0;
    virtual void VFunc136() = 0;
    virtual void VFunc137() = 0;
    virtual void VFunc138() = 0;
    virtual void VFunc139() = 0;
    virtual void VFunc140() = 0;
    virtual NiAVObject* Get3D() = 0;
};

extern __declspec(thread) bool DAT_146a8c830;
extern void* DAT_1458e0ae0;
extern void FUN_141262e90(void* console, const char* fmt, ...);

// src: STRING "HasLoaded3D >> %0.2f"
bool HasLoaded3D(TESObjectREFR** refPtr, void*, void*, float& result) {
    result = 0.0f;
    if (*refPtr && (*refPtr)->Get3D()) {
        result = 1.0f;
    }
    if (DAT_146a8c830) {
        FUN_141262e90(DAT_1458e0ae0, "HasLoaded3D >> %0.2f", result);
    }
    return true;
}
}   // namespace f4m_1404c7da0

// @f4 0x1404c7e20
namespace f4m_1404c7e20 {
// stand-in: ActorValueInfo (TESForm virtuals up to the editor id; only the fields used here)
class ActorValueInfo {
public:
    virtual ~ActorValueInfo();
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

    bool IsEnumeration() const { return (m_avFlags >> 2) & 1; }
    bool IsScriptLocked() const { return (m_avFlags >> 3) & 1; }

    uint8_t pad08[0x16c - 0x08];
    uint32_t m_avFlags;                 // 16c (bit 2: takes one of a fixed set of whole values, bit 3: not for scripts)
    uint8_t pad170[0x178 - 0x170];
    uint32_t m_numEnumValues;           // 178
};

// stand-in: ActorValueOwner
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info);            // 08
    virtual float GetPermanentActorValue(const ActorValueInfo& info);   // 10
    virtual float GetBaseActorValue(const ActorValueInfo& info);        // 18
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void RestoreActorValue(const ActorValueInfo& info, float amount);   // 40
    virtual void SetActorValue(const ActorValueInfo& info, float value);   // 48
};

// stand-in: TESObjectREFR (only its actor value owner is used here)
class TESObjectREFR {
public:
    uint8_t pad00[0x58];
    ActorValueOwner m_actorValueOwner;  // 58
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

// src: string in the executable (console command table: GetValue, condition function)
bool Cmd_GetValue_Eval(ConditionCheckParams& params, ActorValueInfo* info, void* param2, float& result)
{
    TESObjectREFR* ref = params.m_actionRef;
    if (ref) {
        float value = info ? ref->m_actorValueOwner.GetActorValue(*info) : 0.0f;
        result = value;
        if (DAT_146a8c830 && info) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("GetActorValue: %s >> %0.2f", info->GetFormEditorID(), value);
        }
    }
    return true;
}
}   // namespace f4m_1404c7e20

// @f4 0x1404c7ed0
namespace f4m_1404c7ed0 {
class Actor;
class ActorValueInfo;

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
    float FUN_140d7a100(const ActorValueInfo& info);   // current value as a fraction of the maximum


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

// src: string in the executable (console command table: GetValuePercent, condition function)
bool Cmd_GetValuePercent_Eval(ConditionCheckParams& params, ActorValueInfo* info, void* param2, float& result)
{
    Actor* actor = AsActor(params.m_actionRef);
    result = 0;
    if (actor)
        result = info ? actor->FUN_140d7a100(*info) : 0.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetActorValuePercent >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404c7ed0

// @f4 0x1404c7f60
namespace f4m_1404c7f60 {
// stand-in: ActorValueInfo (TESForm virtuals up to the editor id; only the fields used here)
class ActorValueInfo {
public:
    virtual ~ActorValueInfo();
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

    bool IsEnumeration() const { return (m_avFlags >> 2) & 1; }
    bool IsScriptLocked() const { return (m_avFlags >> 3) & 1; }

    uint8_t pad08[0x16c - 0x08];
    uint32_t m_avFlags;                 // 16c (bit 2: takes one of a fixed set of whole values, bit 3: not for scripts)
    uint8_t pad170[0x178 - 0x170];
    uint32_t m_numEnumValues;           // 178
};

// stand-in: ActorValueOwner
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info);            // 08
    virtual float GetPermanentActorValue(const ActorValueInfo& info);   // 10
    virtual float GetBaseActorValue(const ActorValueInfo& info);        // 18
    virtual void vf20(); virtual void vf28();
    virtual void ModActorValue(uint32_t modifier, const ActorValueInfo& info, float delta);   // 30
    virtual void vf38();
    virtual void RestoreActorValue(const ActorValueInfo& info, float amount);   // 40
    virtual void SetActorValue(const ActorValueInfo& info, float value);   // 48
};

class Actor;

// stand-in: TESNPC (only its actor value owner is used here)
class TESNPC {
public:
    uint8_t pad00[0x130];
    ActorValueOwner m_actorValueOwner;  // 130
};

// stand-in: TESObjectREFR (only the fields used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    bool UsesBaseActorValues() const { return (m_formFlags >> 11) & 1; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x10 - 0x08];
    uint32_t m_formFlags;               // 10
    uint8_t pad14[0x1a - 0x14];
    uint8_t m_formType;                 // 1a
    uint8_t pad1B[0x58 - 0x1b];
    ActorValueOwner m_actorValueOwner;  // 58
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESNPC* FUN_140d702a0();            // the actor's base object
};

inline Actor* AsActor(TESObjectREFR* ref) { return ref ? ref->AsActor() : 0; }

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

// src: string in the executable (console command table: GetPermanentValue, condition function)
bool Cmd_GetPermanentValue_Eval(ConditionCheckParams& params, ActorValueInfo* info, void* param2, float& result)
{
    Actor* actor = AsActor(params.m_actionRef);
    result = 0;
    if (params.m_actionRef && info) {
        if (!params.m_actionRef->UsesBaseActorValues())
            result = params.m_actionRef->m_actorValueOwner.GetPermanentActorValue(*info);
        else if (actor)
            result = actor->FUN_140d702a0()->m_actorValueOwner.GetPermanentActorValue(*info);
        if (DAT_146a8c830) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("GetActorValue: %s >> %0.2f", info->GetFormEditorID(), result);
        }
    }
    return true;
}
}   // namespace f4m_1404c7f60
