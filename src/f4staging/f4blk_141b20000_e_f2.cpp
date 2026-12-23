// src/f4staging/f4blk_141b20000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <math.h>

// @f4 0x141b2e020
namespace f4m_141b2e020 {
// src: PC_PDB_2019 0x141b2e020

enum DIRECTION_VAL {
    DIRECTION_NONE = 0,
    DIRECTION_UP = 1,
    DIRECTION_RIGHT = 2,
    DIRECTION_DOWN = 3,
    DIRECTION_LEFT = 4
};

struct NiPoint2 {
    float x;
    float y;

    void Unitize() {
        float fInvLen = 1.0f / sqrtf(x * x + y * y);
        x *= fInvLen;
        y *= fInvLen;
    }
};

struct ThumbstickDirectionHandler {
    void HandleThumbstickEvent(float afPollDelta, float afX, float afY, DIRECTION_VAL& arPrevDir, DIRECTION_VAL& arCurrDir);

protected:
    bool ShouldSendRepeatEvent(float afHeldTime);

public:
    float fRepeatTimer;
    float fLongRepeatRate;
    float fShortRepeatRate;
    DIRECTION_VAL eLastPressedDir;
    unsigned int uiNumRepeats;
    float fHeldTime;
    bool bRepeat;
    bool bDebounce;
};

extern SettingT<INISettingCollection> fDirectionalDeadzone;
extern NiPoint2 DAT_143845a70;

void ThumbstickDirectionHandler::HandleThumbstickEvent(float afPollDelta, float afX, float afY, DIRECTION_VAL& arPrevDir, DIRECTION_VAL& arCurrDir) {
    NiPoint2 pt = { afX, afY };
    if (!bDebounce) {
        if (fabsf(pt.x) < fDirectionalDeadzone.uValue.f) {
            pt.x = 0.0f;
        }
        if (fabsf(pt.y) < fDirectionalDeadzone.uValue.f) {
            pt.y = 0.0f;
        }

        DIRECTION_VAL eDir;
        if (pt.x == DAT_143845a70.x && pt.y == DAT_143845a70.y) {
            fRepeatTimer = fLongRepeatRate;
            eDir = DIRECTION_NONE;
            uiNumRepeats = 0;
            fHeldTime = 0.0f;
        } else {
            pt.Unitize();
            // Partition unit circle at +/-45 degrees (sqrt(2)/2) into cardinal directions.
            if (fabsf(pt.x) < 0.70710677f) {
                eDir = (pt.y < 0.0f) ? DIRECTION_DOWN : DIRECTION_UP;
            } else {
                eDir = (pt.x < 0.0f) ? DIRECTION_LEFT : DIRECTION_RIGHT;
            }
        }

        arPrevDir = eLastPressedDir;
        arCurrDir = eDir;
        eLastPressedDir = eDir;
        if (eDir != DIRECTION_NONE) {
            fHeldTime += afPollDelta;
            if (ShouldSendRepeatEvent(fHeldTime)) {
                arPrevDir = DIRECTION_NONE;
            }
        }
    } else if (pt.x == DAT_143845a70.x && pt.y == DAT_143845a70.y) {
        fRepeatTimer = fLongRepeatRate;
        eLastPressedDir = DIRECTION_NONE;
        uiNumRepeats = 0;
        bDebounce = false;
        fHeldTime = 0.0f;
    }
}
}   // namespace f4m_141b2e020

// @f4 0x141b2e160
namespace f4m_141b2e160 {
extern uint32_t DAT_143846600;
extern float DAT_142c48d60;

struct Target
{
    float value;
    float minValue;
    float maxValue;
    uint8_t unknown00c[0x4];
    uint32_t count;
};

bool FUN_141b2e160(Target* object, float threshold)
{
    float current = object->value;
    if (threshold > current)
    {
        float factor;
        if (DAT_143846600 > 0)
        {
            ++object->count;
            float ratio = (float)object->count / (float)DAT_143846600;
            factor = ratio < DAT_142c48d60 ? ratio : DAT_142c48d60;
        }
        else
        {
            factor = DAT_142c48d60;
        }
        object->value = (object->maxValue - object->minValue) * factor + object->minValue + current;
        return true;
    }
    return false;
}
}   // namespace f4m_141b2e160

// @f4 0x141b2e400
namespace f4m_141b2e400 {
// src: PC_PDB_2019 0x141b2e400

extern const float DAT_142c48d60;

// Limits a value to [low, high].
inline float Clamp141b2e400(float value, float low, float high)
{
    if (value > low) {
        if (value >= high)
            return high;
    } else {
        value = low;
    }
    return value;
}

class BSInputDevice {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    // Converts raw stick values into the -1..1 range.
    virtual void NormalizeThumbstick(int aiXHardware, int aiYHardware, float& arfX, float& arfY);

    uint8_t unk08[0x70 - 0x08];
};

class BSGamepadDevice : public BSInputDevice {
protected:
    void ProcessThumbstickValue(int aiXHardware, int aiYHardware, float afMinDeadzone, float afMaxDeadzone,
                                float& arfXOut, float& arfYOut);

    uint8_t LTDirectionHandler[0x8c - 0x70];
    uint8_t RTDirectionHandler[0xa8 - 0x8c];
    int iForceGamepadID;
    bool bConnected;
    bool bListeningForInput;
};

// Reads the stick from the hardware and applies the dead zones.
void BSGamepadDevice::ProcessThumbstickValue(int aiXHardware, int aiYHardware, float afMinDeadzone,
                                             float afMaxDeadzone, float& arfXOut, float& arfYOut)
{
    float fxNorm = 0.0f;
    float fyNorm = 0.0f;
    NormalizeThumbstick(aiXHardware, aiYHardware, fxNorm, fyNorm);
    float fLength = sqrtf(fxNorm * fxNorm + fyNorm * fyNorm);
    float fScale = 0.0f;
    if (fLength > 0.0f) {
        float fRatio = (fLength - afMinDeadzone) / (afMaxDeadzone - afMinDeadzone);
        fScale = Clamp141b2e400(fRatio, 0.0f, DAT_142c48d60) / fLength;
    }
    arfXOut = fScale * fxNorm;
    arfYOut = fScale * fyNorm;
}
}   // namespace f4m_141b2e400

// @f4 0x141b2e4d0
namespace f4m_141b2e4d0 {
template<class T> inline T Min(const T& a, const T& b) { return a < b ? a : b; }
template<class T> inline T Max(const T& a, const T& b) { return a > b ? a : b; }

class BSGamepadDevice
{
protected:
    void ProcessThumbstickValueNormalized(float, float, float, float, float&, float&);
};

// src: PC_PDB_2019 0x141b2e4d0
void BSGamepadDevice::ProcessThumbstickValueNormalized(float afXNormalized, float afYNormalized,
    float afMinDeadzone, float afMaxDeadzone, float& arfXOut, float& arfYOut)
{
    float scale = 0.0f;
    const float magnitude = sqrtf(afXNormalized * afXNormalized + afYNormalized * afYNormalized);
    if (magnitude > 0.0f)
    {
        const float t = (magnitude - afMinDeadzone) / (afMaxDeadzone - afMinDeadzone);
        scale = Min(Max(t, 0.0f), 1.0f) / magnitude;
    }
    arfXOut = scale * afXNormalized;
    arfYOut = scale * afYNormalized;
}
}   // namespace f4m_141b2e4d0

// @f4 0x141b2e560
namespace f4m_141b2e560 {
extern "C" float DAT_142c75d78;

float FUN_141b2e560(uint64_t argument1,int argument2,float argument3)
{
  argument3 = argument3 * DAT_142c75d78;
  if (((float)argument2 >= argument3) && (argument3 != DAT_142c75d78)) {
    return ((float)argument2 - argument3) / (DAT_142c75d78 - argument3);
  }
  return 0.0;
}
}   // namespace f4m_141b2e560
