#include "f4_common.h"

namespace RadioManager { void Reset(bool); }
uint64_t FUN_140cd3130(uint64_t a1,int *a2);

extern uint8_t DAT_1437896c0;
extern uint8_t DAT_1437896d0;
extern int64_t DAT_145aa4388;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
uint8_t FUN_1401f3e90(uint8_t * *);
void FUN_140c2ed60(uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
uint64_t FUN_140cd3130(uint64_t a1,int *a2)
{

    MemoryContextScope ctx0(0x2f);
    if (*a2 == 2) {
        ::RadioManager::Reset(false);
        FUN_140c2ed60((uint8_t *)(DAT_145aa4388 + 0x4c8), (uint8_t *)&DAT_1437896c0);
        FUN_1401f3e90((uint8_t **)(&DAT_1437896d0));
    }
    return 0;
}
