#include "f4_common.h"

class BSShaderUtil;
class MemoryManager;
class BSShaderUtil {
public:
    static void InitSDM();
};
class MemoryManager {
    friend class ::BSShaderUtil;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint64_t DAT_146722d58;
extern uint64_t DAT_146722d60;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

uint64_t FUN_141b41d40(uint8_t *, char *);

// src: PC_PDB_2019 0x14281a8f0
void BSShaderUtil::InitSDM()
{
    struct { uint32_t v; } w_v1;
    uint8_t *v2;
    bool v4;

    v4 = DAT_1438cce00 != 2;
    w_v1.v = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x18;
    if (v4) {
        ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    v2 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(8, 0, false)));
    if (v2 != (uint8_t *)0x0) {
        DAT_146722d58 = FUN_141b41d40(v2,"ConvertedTexture");
    }
    else {
        DAT_146722d58 = 0;
    }
    if (DAT_1438cce00 != 2) {
        ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    v2 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(8, 0, false)));
    if (v2 != (uint8_t *)0x0) {
        DAT_146722d60 = FUN_141b41d40(v2,"BackgroundConvertedTexture");
        DAT_146a8c9c0 = w_v1.v;
        return;
    }
    DAT_146a8c9c0 = w_v1.v;
    DAT_146722d60 = 0;
    return;
}
