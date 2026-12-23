// src/f4staging/f4blk_1409e0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1409ed760
namespace f4m_1409ed760 {
struct AIProcess;
struct EquippedItemArray;

// Private stand-in until Actor lands in include/.
struct ActorBase {
    uint64_t reserved[96];
};
struct Actor : ActorBase {
    AIProcess* pCurrentProcess;
};

BSSpinLock* FUN_140e7ace0(AIProcess* process);
EquippedItemArray* FUN_140e7ad00(AIProcess* process);

struct HintFinder {
    bool* found;
};
void FUN_1409eefb0(EquippedItemArray* items, HintFinder* functor);

namespace BuildABot {
// src: PC_PDB_2019 0x1409ed760
bool DoesEquipWeaponHaveOrderHint(const Actor& arRobot);
}

bool BuildABot::DoesEquipWeaponHaveOrderHint(const Actor& arRobot)
{
    bool hasEquippedWeapWithHint = false;
    AIProcess* process = arRobot.pCurrentProcess;
    if (process) {
        HintFinder finder = { &hasEquippedWeapWithHint };
        BSAutoLock<BSSpinLock> lock(FUN_140e7ace0(process));
        EquippedItemArray* items = FUN_140e7ad00(process);
        if (items) {
            FUN_1409eefb0(items, &finder);
        }
    }
    return hasEquippedWeapWithHint;
}
}   // namespace f4m_1409ed760

// @f4 0x1409edb70
namespace f4m_1409edb70 {
class TESForm;
class Actor;
class TBO_InstanceData;
struct InstanceDispatch {
    void* (*destroy)(TBO_InstanceData*, unsigned int flags);
};
class TBO_InstanceData {
public:
    InstanceDispatch* methods;
    volatile long references;
    void release() {
        if (_InterlockedDecrement(&references) == 0)
            methods->destroy(this, 1);
    }
};
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    ~BGSObjectInstance() {
        if (data) data->release();
    }
    TESForm* form;
    TBO_InstanceData* data;
};
class ActorEquipManager {
public:
    bool FUN_140e1bcd0(Actor*, const BGSObjectInstance&, unsigned int, unsigned int, void*, bool, bool, bool, bool, bool);
};
extern ActorEquipManager* DAT_1459d75c8;
struct EquipVisitor {
    Actor* actor;
    int FUN_1409edb70(TESForm* form) const;
};
// src: PC_PDB_2019 0x1409edb70
int EquipVisitor::FUN_1409edb70(TESForm* form) const {
    BGSObjectInstance object(form, 0);
    DAT_1459d75c8->FUN_140e1bcd0(actor, object, 0, 1, 0, false, false, false, true, false);
    return 1;
}
}   // namespace f4m_1409edb70
