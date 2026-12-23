#include "f4_common.h"

extern int32_t DAT_146734df0[];

typedef int (*ModuleInvoke_142943f30)(int moduleId, void* argument, void* userData);
typedef ModuleInvoke_142943f30 (*ModuleLookup_142943f30)(int key);
typedef void (*ContextBegin_142943f30)(int key, void** context);
typedef void (*ContextEnd_142943f30)(int key, void* context, int result);

extern ModuleLookup_142943f30 DAT_146734da8;
extern ContextBegin_142943f30 DAT_146734db8;
extern ContextEnd_142943f30 DAT_146734dc0;
extern ModuleInvoke_142943f30 DAT_146735600;

int FUN_142938300(int moduleId);

int FUN_14294ec70(int moduleId, void* argument, void* userData)
{
    struct __declspec(align(16)) CallFrame
    {
        ModuleInvoke_142943f30 cast;
        void* callStart;
        int retCode;
        int nvapiModuleId;
    };

    CallFrame frame;
    frame.nvapiModuleId = 0;
    ++DAT_146734df0[frame.nvapiModuleId];
    frame.retCode = FUN_142938300(frame.nvapiModuleId);
    if (frame.retCode != 0)
    {
        --DAT_146734df0[frame.nvapiModuleId];
        return frame.retCode;
    }

    if (DAT_146735600 == 0 && DAT_146734da8 != 0)
        DAT_146735600 = DAT_146734da8(0xab3b7419);

    if (DAT_146735600 == 0)
    {
        --DAT_146734df0[frame.nvapiModuleId];
        return -3;
    }

    frame.cast = DAT_146735600;
    frame.callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0xab3b7419, &frame.callStart);

    frame.retCode = frame.cast(moduleId, argument, userData);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0xab3b7419, frame.callStart, frame.retCode);

    --DAT_146734df0[frame.nvapiModuleId];
    return frame.retCode;
}
