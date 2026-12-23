#include "f4_common.h"
#include <intrin.h>
typedef uint64_t vfunc_t(...);

struct ConditionCheckParams;
class ConsoleLog;
class Script;
bool FUN_1404da040(uint8_t *a1,uint8_t *a2,uint8_t *a3,float *a4);
class ConsoleLog {
public:
    void PrintLine(char const *, ...);
};

extern int64_t DAT_1458ceb28;
extern uint8_t * DAT_1458e0ae0;
extern int64_t DAT_1458e2a30;
extern __declspec(thread) char DAT_146a8c830;

bool FUN_1404da040(uint8_t *a1,uint8_t *a2,uint8_t *a3,float *a4)
{
    int *v1;
    uint64_t *v2;

    if (*(int *)(DAT_1458e2a30 + 0x40) != 0) {
        *a4 = *(float *)(DAT_1458e2a30 + 0xc0);
    }
    else {
        v2 = *(uint64_t **)(DAT_1458ceb28 + 0x28);
        if (v2 != (uint64_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v2 + 2));
            if (v2 > 0) {
                if (*(int *)(v2 + 4) == 0xc) {
                    *a4 = *(float *)(v2 + 0x38);
                }
                v1 = (int *)(v2 + 2);
                if (_InterlockedDecrement((long *)&*v1) == 0) {
                    (*(vfunc_t *)(*(vfunc_t **)*v2))(v2,1);
                }
            }
        }
    }
    if (DAT_146a8c830 != '\0') {
        ((::ConsoleLog *)(DAT_1458e0ae0))->PrintLine((char const *)("GetCameraPlaybackTimeConditionFunction: %f"), (double)*a4);
    }
    return true;
}
