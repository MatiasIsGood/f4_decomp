// src/f4staging/f4blk_141b30000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141b33890
namespace f4m_141b33890 {
class BSInputDevice { public: virtual void Poll(float) = 0; };
class BSGamepadDevice : public BSInputDevice {};
class ThumbstickDirectionHandler { char state[28]; };
class BSInputEventQueue;
extern void FUN_141b300c0(BSInputDevice *self, int aiButtonID, float afDelta, bool abPrevPressed, bool abCurrPressed);
extern float FUN_141b2e560(BSGamepadDevice const *self, int aiValue, float afDeadZoneThreshold);
extern void FUN_141b2e400(BSGamepadDevice *self, int aiXHardware, int aiYHardware, float afMinDeadzone, float afMaxDeadzone, float & arfXOut, float & arfYOut);
extern void FUN_141b30200(BSInputDevice *self, int aiButtonID, float afDelta, float afPrevValue, float afCurrValue);
extern void FUN_141b2e020(ThumbstickDirectionHandler *self, float afPollDelta, float afX, float afY, void * arPrevDir, void * arCurrDir);
extern void FUN_141b2d5e0(BSInputEventQueue *self, int aDeviceID, int aeID, float afXValue, float afYValue, int aePrevDir, int aeCurrDir);
struct PadState {
    unsigned buttons;
    unsigned char lx, ly, rx, ry, l2, r2;
    char sensorData[66];
    bool connected;
    char deviceData[43];
    float leftTrigger, rightTrigger, leftX, leftY, rightX, rightY;
};
extern int FUN_141b33130(int, PadState*);
extern void FUN_141b32a30(int);
extern bool DAT_143846340;
extern int DAT_142e0e910[14];
extern float DAT_143846570, DAT_143846540, DAT_143846588, DAT_143846558, DAT_1438465a0;
extern BSInputEventQueue *DAT_145a5fa60;
struct Delegate;
struct DelegateMethods {
    void (*deviceFunctions[14])();
    void (*Disconnect)(Delegate*);
};
struct Delegate { DelegateMethods *methods; };
class BSPCOrbisGamepadDevice : public BSGamepadDevice {
public:
    char deviceHeader[4];
    int id;
    char inputState[96];
    ThumbstickDirectionHandler leftHandler, rightHandler;
    unsigned gamepadIndex;
    bool connected;
    Delegate *delegate;
    PadState PrevState, CurrState;
    virtual void Poll(float);
};

// src: PC_PDB_2019 0x141b33890
void BSPCOrbisGamepadDevice::Poll(float afPollDelta) {
    memcpy_s(&PrevState, sizeof(PrevState), &CurrState, sizeof(CurrState));
    if (id <= 0 || !DAT_143846340 || FUN_141b33130(id, &CurrState)) return;
    connected = CurrState.connected;
    if (connected) {
        for (unsigned i = 0; i < 14; ++i)
            FUN_141b300c0(this, DAT_142e0e910[i], afPollDelta, (PrevState.buttons & DAT_142e0e910[i]) != 0, (CurrState.buttons & DAT_142e0e910[i]) != 0);
        int leftTrigger = CurrState.l2, rightTrigger = CurrState.r2;
        CurrState.leftTrigger = FUN_141b2e560(this, leftTrigger, DAT_143846570);
        CurrState.rightTrigger = FUN_141b2e560(this, rightTrigger, DAT_143846570);
        {
            int x = CurrState.lx, y = CurrState.ly;
            if (y >= 111 && y <= 145) y = 128;
            if (x > 110 && x < 146) x = 128;
            FUN_141b2e400(this, x, y, DAT_143846540, DAT_143846588, CurrState.leftX, CurrState.leftY);
        }
        {
            int x = CurrState.rx, y = CurrState.ry;
            if (y >= 111 && y <= 145) y = 128;
            if (x > 110 && x < 146) x = 128;
            FUN_141b2e400(this, x, y, DAT_143846558, DAT_1438465a0, CurrState.rightX, CurrState.rightY);
        }
        FUN_141b30200(this, 9, afPollDelta, PrevState.leftTrigger, CurrState.leftTrigger);
        FUN_141b30200(this, 10, afPollDelta, PrevState.rightTrigger, CurrState.rightTrigger);
        if (PrevState.leftX != 0 || PrevState.leftY != 0 || CurrState.leftX != 0 || CurrState.leftY != 0) {
            int eprevDir = 0, ecurrDir = 0;
            FUN_141b2e020(&leftHandler, afPollDelta, CurrState.leftX, CurrState.leftY, &eprevDir, &ecurrDir);
            FUN_141b2d5e0(DAT_145a5fa60, id, 11, CurrState.leftX, CurrState.leftY, eprevDir, ecurrDir);
        }
        if (PrevState.rightX != 0 || PrevState.rightY != 0 || CurrState.rightX != 0 || CurrState.rightY != 0) {
            int eprevDir = 0, ecurrDir = 0;
            FUN_141b2e020(&rightHandler, afPollDelta, CurrState.rightX, CurrState.rightY, &eprevDir, &ecurrDir);
            FUN_141b2d5e0(DAT_145a5fa60, id, 12, CurrState.rightX, CurrState.rightY, eprevDir, ecurrDir);
        }
    } else {
        memset(&CurrState, 0, sizeof(CurrState));
        if (id > 0) FUN_141b32a30(id);
        delegate->methods->Disconnect(delegate);
    }
}
}   // namespace f4m_141b33890

// @f4 0x141b33ca0
namespace f4m_141b33ca0 {
extern float DAT_142c75d78; // 255

// src: reasoned (the rumble strengths, one byte each)
struct Rumble_141b33ca0
{
    uint8_t low;
    uint8_t high;
};

void FUN_141b33760(uint32_t handle, Rumble_141b33ca0* rumble);

// src: RTTI
class BSPCOrbisGamepadDevice
{
public:
    void FUN_141b33ca0(float low, float high);

    uint8_t  unk00[0xC];
    uint32_t handle; // 0x0C
};

// Virtual slot 6: sets the rumble (each strength 0..1, scaled to a byte and clamped).
void BSPCOrbisGamepadDevice::FUN_141b33ca0(float low, float high)
{
    low *= DAT_142c75d78;
    high *= DAT_142c75d78;
    if (low > DAT_142c75d78)
        low = DAT_142c75d78;
    else if (low < 0.0f)
        low = 0.0f;
    if (high > DAT_142c75d78)
        high = DAT_142c75d78;
    else if (high < 0.0f)
        high = 0.0f;
    Rumble_141b33ca0 rumble;
    rumble.low = (uint8_t)low;
    rumble.high = (uint8_t)high;
    FUN_141b33760(handle, &rumble);
}
}   // namespace f4m_141b33ca0
