// src/f4staging/f4blk_1412a0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1412ace70
namespace f4m_1412ace70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern float DAT_145b5b6d0;
extern float DAT_143809488;

void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);
uint32_t FUN_141b22460(void*);

struct CameraZoomHandler {
    uint8_t pad0[0x10];
    float fDisablePipboyOnZoomTimer;
    uint8_t pad14[0x4];
    void* spInputLayer;
};

void FUN_1412ace70(CameraZoomHandler* thisPtr)
{
    void* inputLayer = thisPtr->spInputLayer;
    if (thisPtr->spInputLayer != 0)
    {
        void* layer2 = thisPtr->spInputLayer;
        float timer = DAT_145b5b6d0 + thisPtr->fDisablePipboyOnZoomTimer;
        thisPtr->fDisablePipboyOnZoomTimer = timer;
        if (!(timer < DAT_143809488))
        {
            thisPtr->fDisablePipboyOnZoomTimer = 0.0f;
            thisPtr->spInputLayer = 0;
            if (layer2 != 0)
            {
                if (FUN_141b22460(layer2) == 0)
                {
                    if (DAT_1438cce00 != 2)
                    {
                        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                    }
                    FUN_141b0f2e0(DAT_1438cc980, layer2, 0);
                    return;
                }
            }
        }
    }
}
}   // namespace f4m_1412ace70
