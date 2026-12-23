#include "f4_common.h"
#include "Setting.h"

// Saves the thread's allocation tag while loading settings.
struct SettingsTagScope {
    int saved;
    SettingsTagScope() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 99; }
    ~SettingsTagScope() { DAT_146a8c9c0 = saved; }
};

// src: PC_PDB_2019 0x140550400
bool SettingCollection<Setting>::ReadSettingsFromFile(const char* apFileName)
{
    SettingsTagScope scope;

    if (apFileName != nullptr)
    {
        if (apFileName != pSettingFile)
            strcpy_s(pSettingFile, 0x104, apFileName);
    }
    else
    {
        pSettingFile[0] = '\0';
    }

    bool opened = Open(false);
    if (opened)
    {
        ReadSettings();
        Close();
    }

    return opened;
}
