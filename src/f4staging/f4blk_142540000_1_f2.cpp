// src/f4staging/f4blk_142540000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x142541070
namespace f4m_142541070 {
class Timer {
public:
    virtual void Unk00();
    virtual float GetTime();
};

struct Target {
    uint8_t unk00[0x83];
    uint8_t stateFlags;
    uint8_t unk84[0xc];
    float weight;
    uint8_t unk94[0x6c];
    Timer* timer;
};

class Gauge {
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
    virtual bool GetValue(float* value);
};

struct Controller {
    uint64_t unk00;
    uint64_t unk08;
    void* clock;
    uint8_t unk18[0x28];
    Gauge gauge;
    uint64_t unk48;
    uint32_t state;
    uint8_t unk54[4];
    Target* target;
    uint8_t unk60[0x60];
    uint8_t queue[8];
};

bool FUN_1425346c0(void* queue);
float FUN_1424cb760(void* clock);
float FUN_1424cbc30(void* clock, float time);
extern const float DAT_1438a9d38;

// True when the target is locked or idle and either the controller is in state 2 or 3,
// or its gauge reads below the scaled elapsed time.
bool FUN_142541070(Controller* controller) {
    bool locked = controller->target && (controller->target->stateFlags & 0xc) == 4;
    bool idle = controller->target && controller->target->weight == 0.0f && FUN_1425346c0(controller->queue);
    if (!locked && !idle) {
        return false;
    }
    float elapsed;
    if (controller->target && controller->target->timer) {
        void* clock = controller->clock;
        elapsed = FUN_1424cbc30(clock, controller->target->timer->GetTime());
    } else {
        elapsed = FUN_1424cb760(controller->clock);
    }
    float limit = DAT_1438a9d38 * elapsed;
    float value = 0.0f;
    if (controller->state - 2 <= 1 || (controller->gauge.GetValue(&value) && value < limit)) {
        return true;
    }
    return false;
}
}   // namespace f4m_142541070

// @f4 0x142541e70
namespace f4m_142541e70 {
extern float DAT_146594ccc;
extern float DAT_146594ce0;
float FUN_142936d50(float, float);

bool FUN_142541e70(float a1,float a2)
{
    float _Y;

    _Y = DAT_146594ccc;
    if (DAT_146594ccc >= 0.0f) {
        if (!(a1 <= DAT_146594ccc)) {
            a1 = FUN_142936d50(a1,DAT_146594ccc);
        }
        else {
            if (a1 < 0.0f) {
                a1 = FUN_142936d50(a1,DAT_146594ccc);
                a1 = a1 + _Y;
            }
        }
        if (0.0f <= _Y) {
            if (!(a2 <= _Y)) {
                a2 = FUN_142936d50(a2,_Y);
            }
            else {
                if (a2 < 0.0f) {
                    a2 = FUN_142936d50(a2,_Y);
                    a2 = a2 + _Y;
                }
            }
        }
    }
    return fabs(a2 - a1) < DAT_146594ce0;
}
}   // namespace f4m_142541e70
