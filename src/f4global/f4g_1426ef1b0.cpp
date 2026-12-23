#include "f4_common.h"

namespace BSScript {
class Object;
class Variable;
}
void FUN_1426ef1b0(uint8_t *self, uint8_t *a1, uint8_t *a2);
namespace BSScript {
class Object {
public:
    void IncRef();
};
class Variable {
    friend void ::FUN_1426ef1b0(uint8_t *self, uint8_t *a1, uint8_t *a2);
private:
    void Cleanup();
};
}

extern __declspec(thread) uint32_t DAT_146a8c9c0;

uint64_t FUN_1426fcb40(uint8_t *, uint8_t *, bool);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
void FUN_1426ef1b0(uint8_t *self, uint8_t *a1, uint8_t *a2)
{
    uint64_t *v2;
    uint8_t home_8[8];

    MemoryContextScope ctx0(0x12);
    ((::BSScript::Variable *)(self))->Cleanup();
    v2 = (uint64_t *)FUN_1426fcb40(home_8,a2,false);
    *(uint64_t *)self = *v2;
    if (self + 8 != (uint8_t *)0x0) {
        *(uint64_t *)(self + 8) = *(uint64_t *)a1;
        if (*(uint8_t **)a1 != (uint8_t *)0x0) {
            ((::BSScript::Object *)(*(uint8_t **)a1))->IncRef();
        }
    }
    return;
}
