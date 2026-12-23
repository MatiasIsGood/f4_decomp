#include "f4_common.h"

namespace Scaleform {
class MemoryHeap;
class String;
class StringDH;
}
void FUN_1421f6840(uint8_t *self,uint8_t *a1,uint64_t a2);
namespace Scaleform {
class StringDH {
    friend void ::FUN_1421f6840(uint8_t *self,uint8_t *a1,uint64_t a2);
private:
    void CopyConstructHelper(::Scaleform::String const &, ::Scaleform::MemoryHeap *);
};
}

void FUN_142136e10(uint8_t *, uint8_t *, uint64_t);

void FUN_1421f6840(uint8_t *self,uint8_t *a1,uint64_t a2)
{
    int64_t v1;
    uint8_t *this_00;
    uint8_t *v2;

    if (a2 != 0) {
        v1 = *(int64_t *)(self + 8);
        FUN_142136e10((uint8_t *)self,*(uint8_t **)(self + 0x18),a2 + v1);
        this_00 = (uint8_t *)(*(int64_t *)self + v1 * 0x18);
        if (a2 > 0) {
            v2 = a1 + 0x10;
            do {
                if (this_00 != (uint8_t *)0x0) {
                    ((::Scaleform::StringDH *)(this_00))->CopyConstructHelper(*(::Scaleform::String const *)((uint8_t *)(v2 + -0x10)), (::Scaleform::MemoryHeap *)(*(uint8_t **)(v2 + -8)));
                    *(uint32_t *)(this_00 + 0x10) = *(uint32_t *)v2;
                }
                v2 = v2 + 0x18;
                this_00 = this_00 + 0x18;
                a2 = a2 - 1;
            } while (a2 != 0);
        }
    }
    return;
}
