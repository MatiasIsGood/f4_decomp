// src/f4staging/f4blk_1400f0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1400f5370
namespace f4m_1400f5370 {
class TES;
class TES {
public:
    void InitializeWater();
};

extern int64_t DAT_1458d0ab0;
extern int64_t DAT_1458d0ab8;
extern uint8_t DAT_1458d2ef0;
extern uint8_t DAT_1458d3020;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
int64_t FUN_1407d1080(uint8_t *);
int64_t FUN_1407dcca0(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x1400f5370
void TES::InitializeWater()
{
    uint8_t *self = (uint8_t *)this;
    bool v3;

    v3 = DAT_1458d0ab0 == 0;
    MemoryContextScope ctx0(0x22);
    if (v3) {
        DAT_1458d0ab0 = FUN_1407dcca0((uint8_t *)&DAT_1458d2ef0);
    }
    if (DAT_1458d0ab8 == 0) {
        DAT_1458d0ab8 = FUN_1407d1080((uint8_t *)&DAT_1458d3020);
    }
    return;
}
}   // namespace f4m_1400f5370
