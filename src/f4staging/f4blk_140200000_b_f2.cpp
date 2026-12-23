// src/f4staging/f4blk_140200000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14020b290
namespace f4m_14020b290 {
// Steps the current value (DAT_1458dfe44) up or down by the step rate (DAT_1436dbeb8) times `delta`, clamped to the
// maximum (DAT_1436dbe58) going up and the minimum (DAT_1458df610) going down, then applies it (FUN_14021ab90); when
// applying fails the previous value is restored. Real names unknown.

extern float DAT_1436dbeb8;   // step rate
extern float DAT_1436dbe58;   // maximum
extern float DAT_1458df610;   // minimum
extern float DAT_1458dfe44;   // current value

bool FUN_14021ab90();

struct Handler14020b290
{
    void Step(bool increase, float delta);
};

void Handler14020b290::Step(bool increase, float delta)
{
    float value = DAT_1436dbeb8 * delta;
    float previous = DAT_1458dfe44;
    if (!increase)
        value = -value;
    value += previous;
    if (increase) {
        if (value < DAT_1436dbe58)
            DAT_1458dfe44 = value;
        else
            DAT_1458dfe44 = DAT_1436dbe58;
    } else {
        if (value > DAT_1458df610)
            DAT_1458dfe44 = value;
        else
            DAT_1458dfe44 = DAT_1458df610;
    }
    if (!FUN_14021ab90())
        DAT_1458dfe44 = previous;
}
}   // namespace f4m_14020b290
