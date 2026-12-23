// src/f4staging/f4blk_140e00000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"

// @f4 0x140e05070
namespace f4m_140e05070 {
// src: PC_PDB_2019 0x140e05070
// Actor::CanUseGunState: picks the default-object action bound to a gun state
// and asks the idle manager whether the actor may play it.

class BGSAction;

enum GUN_STATE
{
    GUN_STATE_NONE = 0
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class BGSDefaultObjectManager
{
public:
    uint8_t    reserved_0000[0x390];
    BGSAction* action_0390;
    uint8_t    reserved_0398[0x108];
    BGSAction* action_04a0;
    BGSAction* action_04a8;
    BGSAction* action_04b0;
    BGSAction* action_04b8;
};

class TESIdleManager
{
public:
    bool HasAction(const TESObjectREFR* apRef, const BGSAction* apAction);
};

extern TESIdleManager* DAT_1458d0aa0;

class Actor : public TESObjectREFR
{
public:
    bool CanUseGunState(GUN_STATE aeGunState) const;
};

bool Actor::CanUseGunState(GUN_STATE aeGunState) const
{
    bool result = false;

    switch (aeGunState) {
    case 1:
        result = DAT_1458d0aa0->HasAction(this, BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().action_04a8);
        break;
    case 2:
        result = DAT_1458d0aa0->HasAction(this, BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().action_04a0);
        break;
    case 3:
        result = DAT_1458d0aa0->HasAction(this, BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().action_04b0);
        break;
    case 5:
        result = DAT_1458d0aa0->HasAction(this, BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().action_04b8);
        break;
    case 6:
        result = DAT_1458d0aa0->HasAction(this, BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().action_0390);
        break;
    }

    return result;
}
}   // namespace f4m_140e05070
