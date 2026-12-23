#include "f4_common.h"

class MovementControllerAI;
struct MovementControllerActiveSetDescription;
class MovementControllerNPC;
class MovementControllerAI {
public:
    bool ActivateSet(::MovementControllerActiveSetDescription const &);
};
class MovementControllerNPC {
public:
    void SetNodeFollowing();
};

extern uint8_t * DAT_145ac6160;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140f28db0
void MovementControllerNPC::SetNodeFollowing()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v2;
    bool v3;

    MemoryContextScope ctx0(0x4c);
    v2 = DAT_145ac6160;
    v3 = ((::MovementControllerAI *)((uint8_t *)self))->ActivateSet(*(::MovementControllerActiveSetDescription const *)(v2));
    if (v3) {
        *(uint32_t *)(self + 0x198) = 6;
    }
    return;
}
