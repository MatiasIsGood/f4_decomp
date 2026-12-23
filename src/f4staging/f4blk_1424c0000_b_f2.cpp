// src/f4staging/f4blk_1424c0000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1424cb880
namespace f4m_1424cb880 {

extern float DAT_14302e750;
extern float DAT_14302e754;
extern float DAT_14302e758;
extern float DAT_142c54430;
extern float DAT_142c97374;
extern float DAT_142c97378;
extern float DAT_142c4b1f0;
extern float DAT_142c48d60;

struct MaxSpeeds {
    float speed[7][4];
    MaxSpeeds()
    {
        for (int i = 0; i < 28; ++i)
            (&speed[0][0])[i] = 0.0f;
    }
};

class IMovementState {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual float GetMovementSpeed();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void GetEulerAngles(NiPoint3& angles);
    virtual bool GetCurrentMaxSpeeds(MaxSpeeds& speeds);
};

bool FUN_1424cb880(IMovementState* self, float& walkPercent, float& runPercent)
{
    MaxSpeeds speeds;
    if (self->GetCurrentMaxSpeeds(speeds)) {
        NiPoint3 euler;
        self->GetEulerAngles(euler);

        if (euler.z > DAT_14302e754) {
            euler.z = fmodf(euler.z - DAT_14302e758, DAT_142c54430) - DAT_142c97374;
        } else if (euler.z < DAT_14302e758) {
            euler.z = fmodf(euler.z - DAT_14302e758, DAT_142c54430) + DAT_14302e754;
        }

        float speed = self->GetMovementSpeed();
        int index;
        if (euler.z < DAT_142c97374) {
            index = 2;
            speed *= cosf(euler.z);
        } else if (euler.z < DAT_142c97378) {
            index = 1;
            speed *= sinf(euler.z);
        } else if (euler.z < DAT_14302e750) {
            index = 3;
            speed = cosf(euler.z) * speed * DAT_142c4b1f0;
        } else {
            index = 0;
            speed = sinf(euler.z) * speed * DAT_142c4b1f0;
        }

        float low = speeds.speed[index][1];
        float high = speeds.speed[index][2];
        if (low < high) {
            if (speed < low) {
                walkPercent = speed / low;
                runPercent = 0.0f;
            } else if (speed > high) {
                walkPercent = 0.0f;
                runPercent = speed / high;
            } else {
                float t = (speed - low) / (high - low);
                float w = DAT_142c48d60 - t;
                runPercent = t;
                walkPercent = w;
            }
        } else {
            walkPercent = 0.5f;
            runPercent = 0.5f;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1424cb880
