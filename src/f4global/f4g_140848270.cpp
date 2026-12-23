#include "f4_common.h"
#include "Setting.h"

class GameSettingCollection;
extern SettingT<GameSettingCollection> fCombatChargingAllowDisengageDelay;
extern float DAT_145ac7a08;   // the present time

class CombatBehaviorContextChargingMovement
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    float unk40;
    float disengageAllowedTime;   // 0x44
    void DelayDisengage();
};

// src: reasoned name (starts the wait given by the setting fCombatChargingAllowDisengageDelay)
void CombatBehaviorContextChargingMovement::DelayDisengage()
{
    disengageAllowedTime = fCombatChargingAllowDisengageDelay.Float() + DAT_145ac7a08;
}
