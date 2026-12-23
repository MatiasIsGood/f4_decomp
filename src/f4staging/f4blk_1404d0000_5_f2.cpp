// src/f4staging/f4blk_1404d0000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <math.h>
#include <stdint.h>

// @f4 0x1404d52d0
namespace f4m_1404d52d0 {
// src: PC_PDB_2019 0x1404d52d0

class Actor;

class AIProcess {
public:
    const NiPoint3& FUN_140e48e10();
};

class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;
};

class Actor : public TESObjectREFR {
public:
    int32_t FUN_140db8920();

    uint8_t pad20[0x300 - 0x20];
    AIProcess* m_currentProcess;
};

struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;
};

class ConsoleLog {
public:
    void PrintLine(const char* format, ...);
};

extern ConsoleLog* DAT_1458e0ae0;
extern const char DAT_142c96090[];
extern const char DAT_142c960b0[];
extern const char DAT_142c960e8[];
extern const char DAT_142c96120[];

struct TlsFlagBlock {
    uint8_t logFlag;
};
extern __declspec(thread) TlsFlagBlock DAT_146a8c830;

class Script {
public:
    static bool GetPathingTargetSpeedConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

bool Script::GetPathingTargetSpeedConditionFunction(ConditionCheckParams& arData, void*, void*, float& afReturnValue)
{
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor) {
            AIProcess* process = actor->m_currentProcess;
            if (actor->FUN_140db8920() == 0) {
                const NiPoint3& nv = process->FUN_140e48e10();
                afReturnValue = sqrtf(nv.x*nv.x + nv.y*nv.y + nv.z*nv.z);
                if (DAT_146a8c830.logFlag)
                    DAT_1458e0ae0->PrintLine(DAT_142c96090, afReturnValue);
            } else {
                DAT_1458e0ae0->PrintLine(DAT_142c960b0);
            }
        } else {
            DAT_1458e0ae0->PrintLine(DAT_142c960e8);
        }
    } else {
        DAT_1458e0ae0->PrintLine(DAT_142c96120);
    }
    return true;
}
}   // namespace f4m_1404d52d0

// @f4 0x1404d53e0
namespace f4m_1404d53e0 {
// src: strings in the executable ("GetPathingTargetSpeedAngle: ...")

struct PathPoint2
{
	float x;
	float y;
};

struct PathPoint3
{
	float x;
	float y;
	float z;
};

struct PathingForm
{
	char unk000[0x1A];
	uint8_t formType;
	char unk01B[0x300 - 0x1B];
	void* middleProcess;
};

extern __declspec(thread) bool DAT_146a8c830;
extern void* DAT_1458e0ae0;
extern const float DAT_1436f070c;

void FUN_141262e90(void* log, const char* format, ...);
int FUN_140db8920(PathingForm* actor);
const PathPoint2* FUN_140e48d90(void* process);
const PathPoint3* FUN_140e48e10(void* process);
float FUN_141b8f780(const PathPoint2* point);

extern const float DAT_142c4b1f0;
extern const float DAT_142c48d60;
extern const float DAT_142c49dd8;
extern const char DAT_142c96220[];
extern const char DAT_142c961e8[];
extern const char DAT_142c961a8[];
extern const char DAT_142c96150[];
extern const char DAT_142c96180[];
extern const float DAT_142c66a6c;

static float SafeAcos(float value)
{
	if (value > DAT_142c4b1f0)
	{
		if (value < DAT_142c48d60)
			return acosf(value);
		return 0.0f;
	}
	return DAT_142c49dd8;
}
bool FUN_1404d53e0(PathingForm** reference, size_t axis, void* unused, float* result)
{
	PathingForm* form = *reference;
	if (form)
	{
		PathingForm* actor = form->formType == 0x41 ? form : 0;
		if (actor)
		{
		if (FUN_140db8920(actor) == 0)
		{
		void* process = actor->middleProcess;
		float value;
		switch ((int)axis)
		{
		case 'X':
			{
				const PathPoint3* v = FUN_140e48e10(process);
				float z = v->z;
				float flat = v->x * v->x + v->y * v->y;
				float angle = SafeAcos(sqrtf(flat) / sqrtf(z * z + flat));
				if (z > 0.0f)
					angle = -angle;
				value = DAT_1436f070c * angle;
			}
			break;
		case 'Z':
			{
				const PathPoint2* v = FUN_140e48d90(process);
				if (v->x == 0.0f && v->y == 0.0f)
				{
					value = 0.0f;
					goto store;
				}
				value = FUN_141b8f780(FUN_140e48d90(process)) * DAT_1436f070c;
			}
			break;
		default:
			FUN_141262e90(DAT_1458e0ae0, DAT_142c96150);
		case 'Y':
			value = 0.0f;
			goto store;
		}
		if (value > DAT_142c66a6c)
			value = fmodf(value, DAT_142c66a6c);
		else if (value < 0.0f)
			value = fmodf(value, DAT_142c66a6c) + DAT_142c66a6c;
	store:
		*result = value;
		if (DAT_146a8c830)
			FUN_141262e90(DAT_1458e0ae0, DAT_142c96180, (int)axis, (double)value);
		return true;
		}
		FUN_141262e90(DAT_1458e0ae0, DAT_142c961a8);
		return true;
		}
		FUN_141262e90(DAT_1458e0ae0, DAT_142c961e8);
		return true;
	}
	FUN_141262e90(DAT_1458e0ae0, DAT_142c96220);
	return true;
}
}   // namespace f4m_1404d53e0

// @f4 0x1404d5600
namespace f4m_1404d5600 {
struct ConsoleLog_1404d5600;

extern ConsoleLog_1404d5600* DAT_1458e0ae0;

void FUN_141262e90(ConsoleLog_1404d5600* log, const char* format, ...);

extern __declspec(thread) bool DAT_146a8c830; // set while console functions should echo their results

struct Point_1404d5600
{
    float x, y, z;
};

struct Process_1404d5600
{
    const Point_1404d5600* FUN_140e48d90(); // the pathing velocity
};

struct Reference_1404d5600
{
    uint32_t FUN_140db8920(); // nonzero when the actor is not in high process

    uint8_t            unk00[0x1A];
    uint8_t            formType; // 0x1A
    uint8_t            unk1B[0x2E5];
    Process_1404d5600* process;  // 0x300
};

struct Arguments_1404d5600
{
    Reference_1404d5600* reference; // 0x00
};

// Console function GetPathingCurrentSpeed: the length of the actor's pathing velocity.
bool FUN_1404d5600(Arguments_1404d5600* arguments, void* unk2, void* unk3, float* result)
{
    Reference_1404d5600* reference = arguments->reference;
    if (reference)
    {
        Reference_1404d5600* actor = reference->formType == 0x41 ? reference : NULL;
        if (actor)
        {
            if (!actor->FUN_140db8920())
            {
                const Point_1404d5600* velocity = actor->process->FUN_140e48d90();
                *result = sqrtf(velocity->x * velocity->x + velocity->y * velocity->y + velocity->z * velocity->z);
                if (DAT_146a8c830)
                {
                    FUN_141262e90(DAT_1458e0ae0, "GetPathingCurrentSpeed >> %0.2f", *result);
                }
            }
            else
            {
                FUN_141262e90(DAT_1458e0ae0, "GetPathingCurrentSpeed: actor is not in High Process");
            }
        }
        else
        {
            FUN_141262e90(DAT_1458e0ae0, "GetPathingCurrentSpeed: Reference is not an actor");
        }
    }
    else
    {
        FUN_141262e90(DAT_1458e0ae0, "GetPathingCurrentSpeed: No reference passed in");
    }
    return true;
}
}   // namespace f4m_1404d5600

// @f4 0x1404d5700
namespace f4m_1404d5700 {
struct Velocity {
  float x, y, z;
  float FUN_141b8f780() const;
};
struct AIProcess;
struct Actor {
  char formHeader[0x1a];
  unsigned char formType;
  char referenceData[0x2e5];
  AIProcess *currentProcess;
  bool isActor() const { return formType == 0x41; }
  Actor *asActor() { return isActor() ? this : 0; }
};
struct ConditionContext {
  Actor *reference;
};
struct Console;
extern Console *DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;
extern const float DAT_1436f070c;
extern void FUN_141262e90(Console *, const char *, ...);
extern int FUN_140db8920(Actor *);
extern const Velocity &FUN_140e48d90(AIProcess *);
// src: console command name and axis diagnostics
bool GetPathingCurrentSpeedAngle_Condition(ConditionContext *context,
                                           uintptr_t axis, void *,
                                           float &result) {
  if (context->reference) {
    Actor *actor = context->reference->asActor();
    if (actor) {
      if (FUN_140db8920(actor) == 0) {
        AIProcess *process = actor->currentProcess;
        float degrees = 0.0f;
        switch (static_cast<int>(axis)) {
        case 'X': {
          const Velocity &v = FUN_140e48d90(process);
          float horizontal = v.x * v.x + v.y * v.y;
          float cosine = sqrtf(horizontal) / sqrtf(horizontal + v.z * v.z);
          float angle = cosine > -1.0f ? (cosine < 1.0f ? acosf(cosine) : 0.0f)
                                       : 3.14159265f;
          if (v.z > 0.0f)
            angle = -angle;
          degrees = DAT_1436f070c * angle;
          break;
        }
        case 'Y':
          degrees = 0.0f;
          break;
        case 'Z': {
          const Velocity &velocity = FUN_140e48d90(process);
          if (velocity.x != 0.0f || velocity.y != 0.0f)
            degrees = FUN_140e48d90(process).FUN_141b8f780() * DAT_1436f070c;
          break;
        }
        default:
          FUN_141262e90(DAT_1458e0ae0,
                        "GetPathingCurrentSpeedAngle: Wrong axis value");
          degrees = 0.0f;
          break;
        }
        if (degrees > 360.0f)
          degrees = fmodf(degrees, 360.0f);
        else if (degrees < 0.0f)
          degrees = fmodf(degrees, 360.0f) + 360.0f;
        result = degrees;
        if (DAT_146a8c830)
          FUN_141262e90(DAT_1458e0ae0,
                        "GetPathingCurrentSpeedAngle: %c >> %0.2f",
                        static_cast<int>(axis), degrees);
      } else
        FUN_141262e90(
            DAT_1458e0ae0,
            "GetPathingCurrentSpeedAngle: actor is not in High Process");
    } else
      FUN_141262e90(DAT_1458e0ae0,
                    "GetPathingCurrentSpeedAngle: Reference is not an actor");
  } else
    FUN_141262e90(DAT_1458e0ae0,
                  "GetPathingCurrentSpeedAngle: No reference passed in");
  return true;
}
}   // namespace f4m_1404d5700

// @f4 0x1404d5d90
namespace f4m_1404d5d90 {
class Actor;

// stand-in: AIProcess (only the bump query is used here)
class AIProcess {
public:
    float FUN_140e47920();              // the direction of the last bump, in radians
};

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the process is used here)
class Actor : public TESObjectREFR {
public:
    uint8_t pad20[0x300 - 0x20];
    AIProcess* m_currentProcess;        // 300
};

extern float DAT_1436f070c;                         // degrees per radian (180 / pi)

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

// src: string in the executable (console command table: GetLastBumpDirection, condition function)
bool Cmd_GetLastBumpDirection_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            if (actor->m_currentProcess) {
                float direction = actor->m_currentProcess->FUN_140e47920() * DAT_1436f070c;
                if (direction > 360.0f)
                    direction = fmodf(direction, 360.0f);
                else if (direction < 0)
                    direction = fmodf(direction, 360.0f) + 360.0f;
                result = direction;
                if (DAT_146a8c830)
                    DAT_1458e0ae0->FUN_141262e90("GetLastBumpDirection >> %0.2f", direction);
            } else {
                DAT_1458e0ae0->FUN_141262e90("GetLastBumpDirection: actor does not have a process");
            }
        } else {
            DAT_1458e0ae0->FUN_141262e90("GetLastBumpDirection: Reference is not an actor");
        }
    } else {
        DAT_1458e0ae0->FUN_141262e90("GetLastBumpDirection: No reference passed in");
    }
    return true;
}
}   // namespace f4m_1404d5d90
