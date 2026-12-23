#include "f4_common.h"

class BSPathBuilder;
class NiPoint3;
namespace BSPathing {
enum UPDATE_DETAILED_PATH_RESULT {};
}
uint32_t FUN_14248c9b0(uint8_t *self, uint8_t *a1, uint8_t *a2, uint32_t a3,uint8_t *a4);
class BSPathBuilder {
public:
    ::BSPathing::UPDATE_DETAILED_PATH_RESULT UpdateDetailedPath(unsigned int, ::NiPoint3 const &);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
uint8_t FUN_1425205c0(uint8_t *, uint8_t *, uint8_t *);
void FUN_1425206a0(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
uint32_t FUN_14248c9b0(uint8_t *self, uint8_t *a1, uint8_t *a2, uint32_t a3,uint8_t *a4)
{
    uint32_t UVar2;
    uint8_t s68[96];

    MemoryContextScope ctx0(0x4a);
    FUN_1425205c0(s68,a1,a2);
    UVar2 = ((uint32_t)(((::BSPathBuilder *)(s68))->UpdateDetailedPath(a3, *(::NiPoint3 const *)(a4))));
    FUN_1425206a0(s68);
    return UVar2;
}
