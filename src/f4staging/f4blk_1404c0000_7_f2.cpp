// src/f4staging/f4blk_1404c0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <math.h>

// @f4 0x1404c76c0
namespace f4m_1404c76c0 {
struct Reference;
struct ConsoleLog;

struct ConditionSubject {
    Reference* reference;
};

extern __declspec(thread) bool DAT_146a8c830;
extern ConsoleLog* DAT_1458e0ae0;

float FUN_14040f6f0(Reference*, Reference*, bool, bool, bool);
void FUN_141262e90(ConsoleLog*, const char*, ...);

bool FUN_1404c76c0(const ConditionSubject& subject, Reference* target,
                   uint64_t distanceLimit, float* result)
{
    const float radius = static_cast<float>(distanceLimit);
    const float outside = 0.0f;
    memcpy(result, &outside, sizeof(outside));

    Reference* reference = subject.reference;
    if (reference && target &&
        FUN_14040f6f0(reference, target, true, false, true) < radius * radius) {
        *result = 1.0f;
    }

    if (DAT_146a8c830) {
        FUN_141262e90(DAT_1458e0ae0, "GetWithinDistance >> %0.2f", *result);
    }
    return true;
}
}   // namespace f4m_1404c76c0

// @f4 0x1404c7770
namespace f4m_1404c7770 {
class TESObjectREFR;

float FUN_14040f6f0(TESObjectREFR* from, TESObjectREFR* to, bool arg3, bool arg4, bool arg5);  // the squared distance between two references

extern float DAT_143758d90;             // the activate distance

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

// src: string in the executable (console command table: GetWithinActivateDistance, condition function)
bool Cmd_GetWithinActivateDistance_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    TESObjectREFR* other = (TESObjectREFR*)param1;
    if (params.m_actionRef && other) {
        const float activateDistance = DAT_143758d90;
        if (FUN_14040f6f0(params.m_actionRef, other, true, false, true) < activateDistance * activateDistance)
            result = 1.0f;
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetWithinActivateDistance >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404c7770

// @f4 0x1404c7a10
namespace f4m_1404c7a10 {
// stand-in: NiPoint3
struct NiPoint3 {
    NiPoint3() {}
    NiPoint3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }

    float x;                            // 00
    float y;                            // 04
    float z;                            // 08
};

// stand-in: TESObjectREFR (only the rotation is used here)
class TESObjectREFR {
public:
    uint8_t pad00[0xc0];
    NiPoint3 m_angle;                   // c0 (radians)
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
extern float DAT_1459d9d78;                         // 2 pi
extern float DAT_1436f070c;                         // degrees per radian (180 / pi)

// src: reasoned name (wraps an angle in radians into [0, 2 pi))
inline float NormalizeAngle(float angle)
{
    angle = fmodf(angle, DAT_1459d9d78);
    if (angle < 0.0f)
        angle += DAT_1459d9d78;
    return angle;
}

// src: string in the executable (console command table: GetRelativeAngle, condition function)
bool Cmd_GetRelativeAngle_Eval(ConditionCheckParams& params, TESObjectREFR* target, char axis, float& result)
{
    TESObjectREFR* ref = params.m_actionRef;
    if (ref && target) {
        NiPoint3 angle = ref->m_angle - target->m_angle;
        switch (axis) {
        case 'X':
            result = DAT_1436f070c * NormalizeAngle(angle.x);
            break;
        case 'Y':
            result = DAT_1436f070c * NormalizeAngle(angle.y);
            break;
        case 'Z':
            result = DAT_1436f070c * NormalizeAngle(angle.z);
            break;
        }
        if (DAT_146a8c830)
            DAT_1458e0ae0->FUN_141262e90("GetRelAng: %c >> %0.2f", axis, result);
    }
    return true;
}
}   // namespace f4m_1404c7a10
