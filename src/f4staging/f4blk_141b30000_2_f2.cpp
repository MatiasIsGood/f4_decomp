// src/f4staging/f4blk_141b30000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x141b32580
namespace f4m_141b32580 {
struct __declspec(align(8)) GamepadState {
    unsigned packet;
    unsigned short buttons;
    unsigned char leftTrigger, rightTrigger;
    short leftX, leftY, rightX, rightY;
    float leftValue, rightValue, lx, ly, rx, ry;
};

struct ThumbstickDirectionHandler {
    float fRepeatTimer, fLongRepeatRate, fShortRepeatRate;
    int eLastPressedDir;
    unsigned uiNumRepeats;
    float fHeldTime;
    bool bRepeat, bDebounce;
};

struct GamepadHandler {
    struct Methods {
        void *deviceMethods[14];
        void (*disconnect)(GamepadHandler *);
    } *methods;
};
struct BSPCGamepadDevice {
    virtual void Poll(float afPollDelta);
    int eDeviceType, _DeviceID;
    char DeviceButtons[48], ButtonNameIDMap[48];
    ThumbstickDirectionHandler LTDirectionHandler, RTDirectionHandler;
    int iForceGamepadID;
    bool bConnected, bListeningForInput;
    GamepadHandler *handler;
    GamepadState PrevState, CurrState;
};

extern bool DAT_143846340;
extern const unsigned short DAT_143846850[14];
extern float DAT_143846570, DAT_143846588, DAT_143846540, DAT_1438465a0, DAT_143846558;
struct BSInputEventQueue;
extern BSInputEventQueue *DAT_145a5fa60;
extern unsigned FUN_141b33e32(int, GamepadState *);
extern void FUN_141b300c0(BSPCGamepadDevice *, int, float, bool, bool);
extern float FUN_141b2e560(const BSPCGamepadDevice *, int, float);
extern void FUN_141b2e400(BSPCGamepadDevice *, int, int, float, float, float &, float &);
extern void FUN_141b30200(BSPCGamepadDevice *, int, float, float, float);
extern void FUN_141b2e020(ThumbstickDirectionHandler *, float, float, float, int &, int &);
extern void FUN_141b2d5e0(BSInputEventQueue *, int, int, float, float, int, int);

// src: PC_PDB_2019 0x141b32580
void BSPCGamepadDevice::Poll(float afPollDelta)
{
    memcpy(&PrevState, &CurrState, sizeof(PrevState));
    unsigned result = 1167;
    if (_DeviceID != -1 && DAT_143846340)
        result = FUN_141b33e32(_DeviceID, &CurrState);
    if (result == 0) {
        for (unsigned i = 0; i < 14; ++i) {
            FUN_141b300c0(this, DAT_143846850[i], afPollDelta,
                (PrevState.buttons & DAT_143846850[i]) != 0, (CurrState.buttons & DAT_143846850[i]) != 0);
        }
        CurrState.leftValue = FUN_141b2e560(this, CurrState.leftTrigger, DAT_143846570);
        CurrState.rightValue = FUN_141b2e560(this, CurrState.rightTrigger, DAT_143846570);
        FUN_141b2e400(this, CurrState.leftX, CurrState.leftY, DAT_143846540,
            DAT_143846588, CurrState.lx, CurrState.ly);
        FUN_141b2e400(this, CurrState.rightX, CurrState.rightY, DAT_143846558,
            DAT_1438465a0, CurrState.rx, CurrState.ry);
        FUN_141b30200(this, 9, afPollDelta, PrevState.leftValue, CurrState.leftValue);
        FUN_141b30200(this, 10, afPollDelta, PrevState.rightValue, CurrState.rightValue);
        if (PrevState.lx || PrevState.ly || CurrState.lx || CurrState.ly) {
            int eprevDir = 0, ecurrDir = 0;
            FUN_141b2e020(&LTDirectionHandler, afPollDelta, CurrState.lx, CurrState.ly, eprevDir, ecurrDir);
            FUN_141b2d5e0(DAT_145a5fa60, _DeviceID, 11, CurrState.lx, CurrState.ly, eprevDir, ecurrDir);
        }
        if (PrevState.rx || PrevState.ry || CurrState.rx || CurrState.ry) {
            int eprevDir = 0, ecurrDir = 0;
            FUN_141b2e020(&RTDirectionHandler, afPollDelta, CurrState.rx, CurrState.ry, eprevDir, ecurrDir);
            FUN_141b2d5e0(DAT_145a5fa60, _DeviceID, 12, CurrState.rx, CurrState.ry, eprevDir, ecurrDir);
        }
    } else if (result == 1167) {
        memset(&CurrState, 0, sizeof(CurrState));
        handler->methods->disconnect(handler);
    }
}
}   // namespace f4m_141b32580
