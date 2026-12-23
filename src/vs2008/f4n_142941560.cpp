#include "f4_common.h"

typedef void* (*FactoryFn_142941560)(int id);
typedef void (*InitFn_142941560)(int id, void** context);
typedef void (*CleanupFn_142941560)(int id, void* context, int status);
typedef int (*DispatchFn_142941560)(int arg1, void* arg2);

extern int32_t DAT_146734df0[];
extern FactoryFn_142941560 DAT_146734da8;
extern InitFn_142941560 DAT_146734db8;
extern CleanupFn_142941560 DAT_146734dc0;
extern DispatchFn_142941560 DAT_146735140;

int FUN_142938300(int moduleId);

struct __declspec(align(16)) CallFrame
{
    DispatchFn_142941560 cast;
    void* callStart;
    int retCode;
    int nvapiModuleId;
};

int FUN_142941560(int arg1, void* arg2)
{
    CallFrame frame;
    frame.nvapiModuleId = 0;

    DAT_146734df0[frame.nvapiModuleId] =
        DAT_146734df0[frame.nvapiModuleId] + 1;

    frame.retCode = FUN_142938300(frame.nvapiModuleId);
    if (frame.retCode != 0) {
        DAT_146734df0[frame.nvapiModuleId] =
            DAT_146734df0[frame.nvapiModuleId] - 1;
        return frame.retCode;
    }

    if (DAT_146735140 == 0) {
        if (DAT_146734da8 != 0)
            DAT_146735140 = (DispatchFn_142941560)DAT_146734da8(0x932ac8fb);
    }

    if (DAT_146735140 == 0) {
        DAT_146734df0[frame.nvapiModuleId] =
            DAT_146734df0[frame.nvapiModuleId] - 1;
        return -3;
    }

    frame.cast = DAT_146735140;
    frame.callStart = 0;

    if (DAT_146734db8 != 0)
        DAT_146734db8(0x932ac8fb, &frame.callStart);

    frame.retCode = frame.cast(arg1, arg2);

    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0x932ac8fb, frame.callStart, frame.retCode);

    DAT_146734df0[frame.nvapiModuleId] =
        DAT_146734df0[frame.nvapiModuleId] - 1;
    return frame.retCode;
}
