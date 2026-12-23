#include "f4_common.h"

class BSFadeNode;
class BSShaderPropertyLightData;
uint64_t FUN_14286f980(int64_t *a1);
class BSShaderPropertyLightData {
public:
    void RemoveFencedLights(::BSFadeNode *);
};

uint64_t FUN_14286f980(int64_t *a1)
{
    uint64_t *v1;
    uint64_t *v2;
    int v3;
    uint64_t *v4;

    v1 = (uint64_t *)*a1;
    v3 = (int)a1[6];
    v2 = v1 + 0x200;
    v4 = (uint64_t *)a1[5];
    while (v3 != 0) {
        v3 = v3 + -1;
        ((::BSShaderPropertyLightData *)((uint8_t *)((uint8_t *)*v4 + 0x140)))->RemoveFencedLights((::BSFadeNode *)((uint8_t *)*v4));
        v4 = v4 + 1;
        if ((v4 >= v2) && (v1 = (uint64_t *)v1[0x200], v1 != (uint64_t *)0x0)) {
            v4 = v1;
            v2 = v1 + 0x200;
        }
    }
    return 1;
}
