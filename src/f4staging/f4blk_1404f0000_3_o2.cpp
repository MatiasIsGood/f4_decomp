// src/f4staging/f4blk_1404f0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "Actor.h"
#include "NiPoint3.h"
#include <float.h>
#include <string.h>

// @f4 0x1404f3160
namespace f4m_1404f3160 {
struct ConditionCheckParams {
    unsigned char data[0x68];
};

bool FUN_1404e37d0(void* a, void* b, void* h, void* c, void* d, void* e, void* f, char* out);
unsigned char* InitializeFieldsFromArgumentAt0And8And10And18And20And28And30And64And38And40And48And50And58And60(unsigned char* fields, unsigned long long arg);
bool Cmd_GetPos_Eval(ConditionCheckParams& params, int axis, void* unused, float& result);

bool FUN_1404f3160(void* p1, void* p2, void* p3, void* p4, void* p5, void* p6, float* p7, void* p8)
{
    char axis;
    if (!FUN_1404e37d0(p1, p2, p8, p3, p4, p5, p6, &axis))
        return false;
    ConditionCheckParams params;
    InitializeFieldsFromArgumentAt0And8And10And18And20And28And30And64And38And40And48And50And58And60(params.data, (unsigned long long)p3);
    int64_t a = axis;
    return Cmd_GetPos_Eval(params, (int)a, 0, *p7);
}
}   // namespace f4m_1404f3160

// @f4 0x1404f31f0
namespace f4m_1404f31f0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: the task queue the main thread runs
class TaskQueueInterface {
public:
    void FUN_140d583f0(uint32_t type, ...);     // queues a task
};

extern TaskQueueInterface* DAT_145ac64f0;   // the task queue singleton

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetPos)
bool Cmd_SetPos_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    char axis;
    float value = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &axis, &value))
        return false;
    DAT_145ac64f0->FUN_140d583f0(0x1007, thisObj, (int32_t)axis, value);
    return true;
}
}   // namespace f4m_1404f31f0

// @f4 0x1404f3290
namespace f4m_1404f3290 {
struct ScriptParameters;
struct Script;
struct ScriptLocals;
struct ReferenceCommandQueue;

struct Position
{
    float x;
    float y;
    float z;
};

struct ObjectReference
{
    const Position& GetPosition() const
    {
        return *reinterpret_cast<const Position*>(reinterpret_cast<const uint8_t*>(this) + 0xd0);
    }
};

extern ReferenceCommandQueue* DAT_145ac64f0;

bool FUN_1404e37d0(const ScriptParameters* parameters, const uint8_t* bytecode,
    uint32_t* offset, ObjectReference* subject, ObjectReference* container, Script* script,
    ScriptLocals* locals, ...);
void FUN_140d583f0(ReferenceCommandQueue* queue, uint32_t command, ObjectReference* subject, ...);

bool FUN_1404f3290(const ScriptParameters* parameters, const uint8_t* bytecode,
    ObjectReference* subject, ObjectReference* container, Script* script,
    ScriptLocals* locals, float* result, uint32_t* offset)
{
    char axis;
    float displacement = 0.0f;
    const bool parsed = FUN_1404e37d0(parameters, bytecode, offset, subject, container,
        script, locals, &axis, &displacement);
    if (!parsed)
        return parsed;

    if (subject)
    {
        switch (axis)
        {
        case 'X':
            displacement += subject->GetPosition().x;
            break;
        case 'Y':
            displacement += subject->GetPosition().y;
            break;
        case 'Z':
            displacement += subject->GetPosition().z;
            break;
        }
    }
    const uint32_t setPosition = 0x1007;
    FUN_140d583f0(DAT_145ac64f0, setPosition, subject, axis, displacement);
    return true;
}
}   // namespace f4m_1404f3290

// @f4 0x1404f3380
namespace f4m_1404f3380 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void FUN_14072a7d0(TESObjectREFR* subject);     // the constructor: subject reference, no target
    void FUN_14072a720();                           // the constructor: no subject or target

    uint8_t data[0x70];
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool FUN_1404c7960(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (GetStartingPos)

// src: string in the executable (console command table: GetStartingPos)
bool Cmd_GetStartingPos_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    char axis;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &axis))
        return false;
    ConditionCheckParams params;
    params.FUN_14072a7d0(thisObj);
    return FUN_1404c7960(params, (void*)(intptr_t)axis, 0, result);
}
}   // namespace f4m_1404f3380

// @f4 0x1404f3410
namespace f4m_1404f3410 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void FUN_14072a7d0(TESObjectREFR* subject);     // the constructor: subject reference, no target
    void FUN_14072a720();                           // the constructor: no subject or target

    uint8_t data[0x70];
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool FUN_1404c78b0(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (GetAngle)

// src: string in the executable (console command table: GetAngle)
bool Cmd_GetAngle_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    char axis;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &axis))
        return false;
    ConditionCheckParams params;
    params.FUN_14072a7d0(thisObj);
    return FUN_1404c78b0(params, (void*)(intptr_t)axis, 0, result);
}
}   // namespace f4m_1404f3410

// @f4 0x1404f34a0
namespace f4m_1404f34a0 {
// Reads a script command's arguments into the variables whose addresses follow.
bool FUN_1404e37d0(void* paramInfo, void* scriptData, uint32_t* opcodeOffset, void* thisObject, void* containingObject,
                   void* script, void* locals, ...);

// The helper object a command builds on the target reference to do its work.
struct CommandHelper {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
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
};

void FUN_14072a7d0(CommandHelper* helper, void* thisObject);
bool FUN_1404c7a10(CommandHelper* helper, void* form, int64_t option, double* result);

// Script command: reads a form and a one-character option, then runs the helper on the target reference with them.
// Returns true when the arguments could not be read.
bool FUN_1404f34a0(void* paramInfo, void* scriptData, void* thisObject, void* containingObject, void* script,
                   void* locals, double* result, uint32_t* opcodeOffset)
{
    void* form = 0;
    char option;
    if (FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObject, containingObject, script, locals, &form,
                      &option)) {
        CommandHelper helper;
        FUN_14072a7d0(&helper, thisObject);
        return FUN_1404c7a10(&helper, form, option, result);
    }
    return true;
}
}   // namespace f4m_1404f34a0

// @f4 0x1404f3540
namespace f4m_1404f3540 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// Reference state captured for an angle query.
struct AngleQuery {
    TESObjectREFR* reference;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
                   TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* script, ScriptLocals* locals, ...);
AngleQuery* FUN_14072a7d0(AngleQuery* query, TESObjectREFR* reference);
bool FUN_1404c7b80(AngleQuery* query, int64_t axis, void* unused, float* result);

// Reads an axis letter and returns the reference's starting angle around that axis.
// src: STRING "GetStartingAngle" (the command's name in its script function entry)
bool Cmd_GetStartingAngle_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
                                  TESObjectREFR* containingObj, Script* script, ScriptLocals* locals, float& result,
                                  uint32_t& opcodeOffset)
{
    char axis;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, script, locals, &axis))
        return false;
    AngleQuery query;
    FUN_14072a7d0(&query, thisObj);
    return FUN_1404c7b80(&query, axis, 0, &result);
}
}   // namespace f4m_1404f3540

// @f4 0x1404f35d0
namespace f4m_1404f35d0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: the task queue the main thread runs
class TaskQueueInterface {
public:
    void FUN_140d583f0(uint32_t type, ...);     // queues a task
};

extern TaskQueueInterface* DAT_145ac64f0;   // the task queue singleton

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetAngle)
bool Cmd_SetAngle_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    char axis;
    float value = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &axis, &value))
        return false;
    DAT_145ac64f0->FUN_140d583f0(0x1009, thisObj, (int32_t)axis, value);
    return true;
}
}   // namespace f4m_1404f35d0

// @f4 0x1404f3670
namespace f4m_1404f3670 {
// Script command: parses the axis argument and, for a reference, reports the reference's rotation about that axis
// in degrees.

struct NiPoint3_1404f3670
{
	float x;  // 00
	float y;  // 04
	float z;  // 08
};

class TESObjectREFR
{
public:
	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	NiPoint3_1404f3670 angle;  // C0
};

bool FUN_1404e37d0(const void* a_paramInfo, const void* a_scriptData, uint32_t& a_opcodeOffset, TESObjectREFR* a_ref,
	TESObjectREFR* a_container, void* a_script, void* a_locals, ...);
void FUN_140d583f0(void* a_log, uint32_t a_messageID, TESObjectREFR* a_ref, ...);

extern void* DAT_145ac64f0;
extern const float DAT_1436f0e04;

bool FUN_1404f3670(const void* a_paramInfo, const void* a_scriptData, TESObjectREFR* a_ref, TESObjectREFR* a_container,
	void* a_script, void* a_locals, double& a_result, uint32_t& a_opcodeOffset)
{
	char axis;
	float angle = 0.0f;
	if (!FUN_1404e37d0(a_paramInfo, a_scriptData, a_opcodeOffset, a_ref, a_container, a_script, a_locals, &axis,
			&angle))
		return false;
	if (a_ref) {
		switch (axis) {
		case 'X':
			angle += a_ref->angle.x * DAT_1436f0e04;
			break;
		case 'Y':
			angle += a_ref->angle.y * DAT_1436f0e04;
			break;
		case 'Z':
			angle += a_ref->angle.z * DAT_1436f0e04;
			break;
		}
		FUN_140d583f0(DAT_145ac64f0, 0x1009, a_ref, axis, angle);
	}
	return true;
}
}   // namespace f4m_1404f3670

// @f4 0x1404f3c30
namespace f4m_1404f3c30 {
class NiAVObject {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    NiPoint3 translate60;
};

struct NiUpdateData {
    float fTime;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

class TESObjectREFR {
public:
    virtual void vfunc000();
    virtual void vfunc001();
    virtual void vfunc002();
    virtual void vfunc003();
    virtual void vfunc004();
    virtual void vfunc005();
    virtual void vfunc006();
    virtual void vfunc007();
    virtual void vfunc008();
    virtual void vfunc009();
    virtual void vfunc010();
    virtual void vfunc011();
    virtual void vfunc012();
    virtual void vfunc013();
    virtual void vfunc014();
    virtual void vfunc015();
    virtual void vfunc016();
    virtual void vfunc017();
    virtual void vfunc018();
    virtual void vfunc019();
    virtual void vfunc020();
    virtual void vfunc021();
    virtual void vfunc022();
    virtual void vfunc023();
    virtual void vfunc024();
    virtual void vfunc025();
    virtual void vfunc026();
    virtual void vfunc027();
    virtual void vfunc028();
    virtual void vfunc029();
    virtual void vfunc030();
    virtual void vfunc031();
    virtual void vfunc032();
    virtual void vfunc033();
    virtual void vfunc034();
    virtual void vfunc035();
    virtual void vfunc036();
    virtual void vfunc037();
    virtual void vfunc038();
    virtual void vfunc039();
    virtual void vfunc040();
    virtual void vfunc041();
    virtual void vfunc042();
    virtual void vfunc043();
    virtual void vfunc044();
    virtual void vfunc045();
    virtual void vfunc046();
    virtual void vfunc047();
    virtual void vfunc048();
    virtual void vfunc049();
    virtual void vfunc050();
    virtual void vfunc051();
    virtual void vfunc052();
    virtual void vfunc053();
    virtual void vfunc054();
    virtual void vfunc055();
    virtual void vfunc056();
    virtual void vfunc057();
    virtual void vfunc058();
    virtual void vfunc059();
    virtual void vfunc060();
    virtual void vfunc061();
    virtual void vfunc062();
    virtual void vfunc063();
    virtual void vfunc064();
    virtual void vfunc065();
    virtual void vfunc066();
    virtual void vfunc067();
    virtual void vfunc068();
    virtual void vfunc069();
    virtual void vfunc070();
    virtual void vfunc071();
    virtual void vfunc072();
    virtual void vfunc073();
    virtual void vfunc074();
    virtual void vfunc075();
    virtual void vfunc076();
    virtual void vfunc077();
    virtual void vfunc078();
    virtual void vfunc079();
    virtual void vfunc080();
    virtual void vfunc081();
    virtual void vfunc082();
    virtual void vfunc083();
    virtual void vfunc084();
    virtual void vfunc085();
    virtual void vfunc086();
    virtual void vfunc087();
    virtual void vfunc088();
    virtual void vfunc089();
    virtual void vfunc090();
    virtual void vfunc091();
    virtual void vfunc092();
    virtual void vfunc093();
    virtual void vfunc094();
    virtual void vfunc095();
    virtual void vfunc096();
    virtual void vfunc097();
    virtual void vfunc098();
    virtual void vfunc099();
    virtual void vfunc100();
    virtual void vfunc101();
    virtual void vfunc102();
    virtual void vfunc103();
    virtual void vfunc104();
    virtual void vfunc105();
    virtual void vfunc106();
    virtual void vfunc107();
    virtual void vfunc108();
    virtual void vfunc109();
    virtual void vfunc110();
    virtual void vfunc111();
    virtual void vfunc112();
    virtual void vfunc113();
    virtual void vfunc114();
    virtual void vfunc115();
    virtual void vfunc116();
    virtual void vfunc117();
    virtual void vfunc118();
    virtual void vfunc119();
    virtual void vfunc120();
    virtual void vfunc121();
    virtual void vfunc122();
    virtual void vfunc123();
    virtual void vfunc124();
    virtual void vfunc125();
    virtual void vfunc126();
    virtual void vfunc127();
    virtual void vfunc128();
    virtual void vfunc129();
    virtual void vfunc130();
    virtual void vfunc131();
    virtual void vfunc132();
    virtual void vfunc133();
    virtual void vfunc134();
    virtual void vfunc135();
    virtual void vfunc136();
    virtual void vfunc137();
    virtual void vfunc138();
    virtual void vfunc139();
    virtual NiAVObject* Get3D();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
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
    NiPoint3 posD0;
};

struct CharacterContext_1404f3c30 {
    uint32_t unk00;
};

struct CharacterController_1404f3c30 {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    CharacterContext_1404f3c30 context2A0;
};

void FUN_14040c060(TESObjectREFR* ref, const NiPoint3* pos);
CharacterController_1404f3c30* FUN_140d73a00(Actor* actor);
uint32_t FUN_1416a60d0(const CharacterContext_1404f3c30* context);
void FUN_141d985e0(CharacterController_1404f3c30* controller, const NiPoint3* pos);
void FUN_141d81150(NiAVObject* node, bool flag);
void FUN_141ba3be0(NiAVObject* node, NiUpdateData* data);

void FUN_1404f3c30(TESObjectREFR* apRefObject, char acAxis, float afValue)
{
    if (apRefObject) {
        NiPoint3 kPos = apRefObject->posD0;
        switch (acAxis) {
        case 'X':
            kPos.x = afValue;
            break;
        case 'Y':
            kPos.y = afValue;
            break;
        case 'Z':
            kPos.z = afValue;
            break;
        }

        FUN_14040c060(apRefObject, &kPos);

        Actor* actor = dynamic_cast<Actor*>(apRefObject);
        if (actor) {
            CharacterController_1404f3c30* controller = FUN_140d73a00(actor);
            if (controller) {
                if (FUN_1416a60d0(&controller->context2A0) != 4)
                    FUN_141d985e0(controller, &kPos);
            }
        }

        NiAVObject* node = apRefObject->Get3D();
        if (node) {
            node->translate60 = kPos;
            FUN_141d81150(node, true);
            NiUpdateData kData;
            kData.fTime = 0.0f;
            kData.unk08 = 0;
            kData.unk10 = 0;
            kData.unk18 = 0;
            FUN_141ba3be0(node, &kData);
        }
    }
}
}   // namespace f4m_1404f3c30

// @f4 0x1404f3d70
namespace f4m_1404f3d70 {
class NiPoint4 {
public:
    NiPoint4& operator=(const NiPoint4& arPt)
    {
        Set(arPt.x, arPt.y, arPt.z, arPt.w);
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

// A rotation matrix: three rows of three floats, each padded to four.
class NiMatrix3 {
public:
    NiPoint4 entry[3];
};

// Parameters of a scene graph update.
struct NiUpdateData {
    NiUpdateData() : fTime(0.0f), pCamera(0), pCuller(0), uiFlags(0) {}

    float fTime;
    void* pCamera;
    void* pCuller;
    uint32_t uiFlags;
};

class NiAVObject {
public:
    void FUN_141ba3be0(NiUpdateData& arData);  // Update

    uint8_t objectData[0x30];
    NiMatrix3 localRotate;
};

class bhkNPCollisionObject {
public:
    static void ResetSim(NiAVObject* apObject, bool abRecursive);
};

class TESObjectREFR;

// The reference's virtual function table (only the slot used here is named).
struct TESObjectREFRVTable {
    void* earlierEntries[140];
    NiAVObject* (*Get3D)(const TESObjectREFR* apThis);
};

class TESObjectREFR {
public:
    NiAVObject* Get3D() const { return vtable->Get3D(this); }
    void SetAngleOnReferenceX(float afAngle);
    void SetAngleOnReferenceY(float afAngle);
    void SetAngleOnReferenceZ(float afAngle);
    NiMatrix3& GetOrientation(NiMatrix3& arRot) const;

    TESObjectREFRVTable* vtable;
};

class Script {
public:
    static void SetAngleBase(TESObjectREFR* apRefObject, char acAxis, float afValue);
};

// Degrees to radians.
extern const float DAT_1436f0e08;

// Sets one rotation angle of a reference (given in degrees) and moves its loaded 3D to match.  src: PC_PDB_2019 0x1404f3d70
void Script::SetAngleBase(TESObjectREFR* apRefObject, char acAxis, float afValue)
{
    if (!apRefObject)
        return;
    float fAngle = afValue * DAT_1436f0e08;
    switch (acAxis) {
    case 'X':
        apRefObject->SetAngleOnReferenceX(fAngle);
        break;
    case 'Y':
        apRefObject->SetAngleOnReferenceY(fAngle);
        break;
    case 'Z':
        apRefObject->SetAngleOnReferenceZ(fAngle);
        break;
    }
    NiAVObject* p3D = apRefObject->Get3D();
    if (p3D) {
        NiMatrix3 rot;
        p3D->localRotate = apRefObject->GetOrientation(rot);
        bhkNPCollisionObject::ResetSim(p3D, true);
        NiUpdateData UpdateData;
        p3D->FUN_141ba3be0(UpdateData);
    }
}
}   // namespace f4m_1404f3d70

// @f4 0x1404f3e90
namespace f4m_1404f3e90 {
// Prepares the object for its virtual call.  src: reasoned name
extern "C" void FUN_1403f85b0(void* aSelf);

// The part of the object's virtual table this routine reaches.  src: reasoned name
struct SelfVtbl
{
    char pad000[0x148];
    void (*m_pfn148)(void* aSelf, bool aFlag);  // 0x148
};

// The object.  src: reasoned name
struct Self
{
    SelfVtbl* m_pVtbl;  // 0x00
};

// Prepares the object and notifies it.
// src: reasoned name
void FUN_1404f3e90(Self* self)
{
    if (self == NULL)
        return;

    FUN_1403f85b0(self);
    self->m_pVtbl->m_pfn148(self, true);
}
}   // namespace f4m_1404f3e90

// @f4 0x1404f3ec0
namespace f4m_1404f3ec0 {
// The effect's vtable; slot 140 is at +0x460.  src: reasoned name
struct EffectVtbl {
    void* m_pad000[0x460 / 8];
    void* (*GetResult)(void* pSelf, float value);   // +0x460
};

// The effect object.  src: reasoned name
struct Effect {
    EffectVtbl* m_pVTable;   // +0x00
};

// The callback sink.  src: traced callee
extern "C" void FUN_141d71b20(void* a1, void* a2, void* a3);

// The callback function.  src: traced function
extern "C" void FUN_140512fc0();

// The parameter block passed to the callback.  src: reasoned name
struct Params {
    uint64_t m_uField00;   // +0x00
    uint32_t m_uField08;   // +0x08
    uint8_t m_pad00c[4];
    float m_fField10;      // +0x10
    uint8_t m_pad014[0x24];
    uint8_t m_ucField38;   // +0x38
};

// Applies the effect through the callback.  src: reasoned name
void FUN_1404f3ec0(Effect* self, float value)
{
    Params params;
    params.m_fField10 = value;
    params.m_uField00 = 0;
    params.m_uField08 = 0xb;
    params.m_ucField38 = 1;

    void* result = self->m_pVTable->GetResult(self, value);
    FUN_141d71b20(result, &params, (void*)FUN_140512fc0);
}
}   // namespace f4m_1404f3ec0

// @f4 0x1404f3f10
namespace f4m_1404f3f10 {
void FUN_1403ef280(void*, void*, unsigned char);

void FUN_1404f3f10(void* apArg1, void* apArg2)
{
    FUN_1403ef280(apArg1, apArg2, 1);
}
}   // namespace f4m_1404f3f10

// @f4 0x1404f3f20
namespace f4m_1404f3f20 {
struct Localm78;

struct Localm78
{
	char pad00[0x68];
};

void FUN_14072a720(void*);
void FUN_1404c8100(void*, unsigned int, unsigned int, unsigned __int64);

void FUN_1404f3f20(void*, void*, void*, void*, void*, void*, unsigned __int64 auiArg6)
{
	Localm78 kLocalm78;
	FUN_14072a720(&kLocalm78);
	FUN_1404c8100(&kLocalm78, 0, 0, auiArg6);
}
}   // namespace f4m_1404f3f20

// @f4 0x1404f3f60
namespace f4m_1404f3f60 {
// Initialises the scratch record.  src: reasoned name
extern "C" void* FUN_14072a720(void* aRecord);

// Fills the scratch record and reports the result.  src: reasoned name
extern "C" void FUN_1404c7c90(void* aRecord, void* a2, void* a3, void* a4);

// The scratch record.  src: reasoned name
struct Scratch
{
    char m_auData[0x70];
};

// Builds the scratch record and reports it.
// src: reasoned name
void FUN_1404f3f60(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7)
{
    Scratch scratch;
    FUN_14072a720(&scratch);
    FUN_1404c7c90(&scratch, a5, 0, a7);
}
}   // namespace f4m_1404f3f60

// @f4 0x1404f3fa0
namespace f4m_1404f3fa0 {
class NiAVObject;
class NiObjectNET;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class BSFixedString {
public:
  BSFixedString(const char *apString) throw();
  ~BSFixedString() throw();
  const char *QString() const throw();
  const char *pString;
};

class NiControllerSequence {
  struct Methods {
    void *methods[40];
    void (*Deactivate)(NiControllerSequence *, float, bool) throw();
  } *methods;

public:
  bool Activate(char cPriority, bool bStartOver, float fWeight, float fEaseInTime,
                NiControllerSequence *pkTimeSyncSeq, bool bTransition) throw();
  void Deactivate(float fEaseOutTime, bool bTransition) throw() {
    methods->Deactivate(this, fEaseOutTime, bTransition);
  }
  char pad08[8];
  BSFixedString name;
  char pad18[0x54];
  float fOffset;
};

class NiControllerManager {
public:
  static NiControllerManager *GetNiControllerManager(const NiObjectNET *apObject) throw();
  char pad00[0x10];
  unsigned short usFlags;
  char pad12[0x3e];
  NiControllerSequence **ppSequences;
  unsigned short usSequenceCapacity;
  unsigned short usSequenceCount;
};
extern NiControllerSequence *FUN_14013ec10(NiControllerManager *self,
                                           const BSFixedString &kName) throw();

class TESObjectREFR {
  struct Methods {
    void *slots00[13];
    bool (*AddChange)(TESObjectREFR *, unsigned int) throw();
    void *slots0e[27];
    void (*SetAltered)(TESObjectREFR *, bool) throw();
    void *slots2a[98];
    NiAVObject *(*Get3D)(const TESObjectREFR *) throw();
  } *methods;

public:
  bool AddChange(unsigned int auiChangeFlags) throw() { return methods->AddChange(this, auiChangeFlags); }
  void SetAltered(bool abAltered) throw() { methods->SetAltered(this, abAltered); }
  NiAVObject *Get3D() const throw() { return methods->Get3D(this); }
};

extern const char *DAT_1436e04c0[];

class Script {
public:
  static bool ParseParameters(const SCRIPT_PARAMETER *, const char *, unsigned int &,
                              TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                              ...) throw();
  static bool PlayGroupFunction(const SCRIPT_PARAMETER *apParameters,
                                const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript,
                                ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
};

// src: PC_PDB_2019 0x1404f3fa0
bool Script::PlayGroupFunction(const SCRIPT_PARAMETER *apParameters,
                               const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript,
                               ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
  int eAnimGroup;
  int iFlags = 0;
  if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer,
                       apScript, apScriptLocals, &eAnimGroup, &iFlags))
    return false;
  if (apRefObject) {
    apRefObject->AddChange(0x10000000);
    if (eAnimGroup != 0xff) {
      NiAVObject *p3D = apRefObject->Get3D();
      if (p3D) {
        NiControllerManager *pManager = NiControllerManager::GetNiControllerManager(
            reinterpret_cast<NiObjectNET *>(p3D));
        if (pManager) {
          NiControllerSequence *pSequence =
              FUN_14013ec10(pManager, BSFixedString(DAT_1436e04c0[eAnimGroup]));
          if (pSequence) {
            for (unsigned int i = 0; i < pManager->usSequenceCount; ++i) {
              NiControllerSequence *pOther = pManager->ppSequences[i];
              if (_stricmp(pOther->name.QString(), DAT_1436e04c0[0]))
                pOther->Deactivate(0.0f, false);
            }
            if (iFlags)
              pSequence->Activate(0, true, 1.0f, iFlags * 0.1f, 0, false);
            else
              pSequence->Activate(0, false, 1.0f, 0.0f, 0, false);
            pSequence->fOffset = -FLT_MAX;
            pManager->usFlags |= 8;
          }
        }
      }
    }
    apRefObject->SetAltered(true);
  }
  return true;
}
}   // namespace f4m_1404f3fa0
