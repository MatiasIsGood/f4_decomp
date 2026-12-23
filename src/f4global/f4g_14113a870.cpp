#include "f4_common.h"

class CombatBehaviorContextFlee;
class CombatController;
class CombatDialogueManager;
class CombatBehaviorContextFlee {
public:
    bool StartFlee() const;
};
class CombatDialogueManager {
public:
    bool StartDialogue(::CombatController *, int, int, bool, float) const;
};

extern uint8_t * DAT_145a5c978;
extern __declspec(thread) int64_t DAT_146a8c8f0;

// src: PC_PDB_2019 0x14113a870
bool CombatBehaviorContextFlee::StartFlee() const
{
    uint8_t *self = (uint8_t *)this;
    ((::CombatDialogueManager *)(DAT_145a5c978))->StartDialogue((::CombatController *)(*(uint8_t **)(*(int64_t *)(DAT_146a8c8f0 + 0x158) + 0x68)), 3, 0x1d, true, -1.0f);
    return true;
}
