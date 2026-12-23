#include "Setting.h"

// src: PC_PDB_2019 0x140254ba0

// The writer every game setting is forwarded to.
extern bool (*DAT_1436ddd98)(Setting& setting);

bool GameSettingCollection::WriteSetting(Setting& setting)
{
    return DAT_1436ddd98(setting);
}
