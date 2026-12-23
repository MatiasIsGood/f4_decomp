// src/f4staging/f4blk_140f40000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x140f4afe0
namespace f4m_140f4afe0 {
enum DEFAULT_OBJECT
{
};

namespace ActionInput
{
    enum ACTIONPRIORITY
    {
        ACTIONPRIORITY_2 = 2,
    };
}

// src: PC_PDB_2019 (PlayerControls)
class PlayerControls
{
public:
    bool DoAction(DEFAULT_OBJECT aeAction, ActionInput::ACTIONPRIORITY aePriority);
};

extern PlayerControls* DAT_1459da218;   // PlayerControls::pinstance

// The power attack action for each attack kind (values from the default object list).
static const DEFAULT_OBJECT ACTION_POWER_ATTACK = static_cast<DEFAULT_OBJECT>(0x18a);
static const DEFAULT_OBJECT ACTION_POWER_ATTACK_1 = static_cast<DEFAULT_OBJECT>(0x3a);
static const DEFAULT_OBJECT ACTION_POWER_ATTACK_2 = static_cast<DEFAULT_OBJECT>(0x3b);
static const DEFAULT_OBJECT ACTION_POWER_ATTACK_3 = static_cast<DEFAULT_OBJECT>(0x3c);

// src: PC_PDB_2019 (AttackBlockHandler, 128 bytes)
class AttackBlockHandler
{
protected:
    void HandlePowerAttacks(float afHeldSecs);

public:
    // Which power attack to check for (value names assumed).
    enum POWER_ATTACK_STATE
    {
        POWER_ATTACK_STATE_1 = 1,
        POWER_ATTACK_STATE_2 = 2,
        POWER_ATTACK_STATE_3 = 3,
    };

    char cData00[0x38];                                 // HeldStateHandler base, uiDualAttackStartTime, strDebounceEvent
    POWER_ATTACK_STATE eCheckForPowerAttack;            // 0x38
    unsigned int uiNumPowerAttacks;                     // 0x3c
    SettingT<INISettingCollection>* pInitialDelay;      // 0x40
    SettingT<INISettingCollection>* pSubsequentDelay;   // 0x48
};

// Starts another power attack each time the attack button has been held past the next delay.
// src: PC_PDB_2019 0x140f4afe0
void AttackBlockHandler::HandlePowerAttacks(float afHeldSecs)
{
    float fTime = afHeldSecs;
    if (uiNumPowerAttacks != 0)
        fTime -= pInitialDelay->uValue.f;
    if (uiNumPowerAttacks > 1)
        fTime -= static_cast<float>(uiNumPowerAttacks - 1) * pSubsequentDelay->uValue.f;
    if ((uiNumPowerAttacks == 0 && fTime > pInitialDelay->uValue.f) || (uiNumPowerAttacks != 0 && fTime > pSubsequentDelay->uValue.f))
    {
        DEFAULT_OBJECT eAction = ACTION_POWER_ATTACK;
        switch (eCheckForPowerAttack)
        {
        case POWER_ATTACK_STATE_1:
            eAction = ACTION_POWER_ATTACK_1;
            break;
        case POWER_ATTACK_STATE_2:
            eAction = ACTION_POWER_ATTACK_2;
            break;
        case POWER_ATTACK_STATE_3:
            eAction = ACTION_POWER_ATTACK_3;
            break;
        }
        DAT_1459da218->DoAction(eAction, ActionInput::ACTIONPRIORITY_2);
        ++uiNumPowerAttacks;
    }
}
}   // namespace f4m_140f4afe0
