#include "Setting.h"

struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;
class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};

extern const char* DAT_14378e410;
extern const char* DAT_14378e418;
extern const char* DAT_14378e420;
extern char DAT_145edb640[];
extern const char DAT_142c52d90[];
extern ConsoleLog* DAT_1458e0ae0;

template <class Collection>
struct INISettingAccess : SettingT<Collection> {
    static Collection* GetCollection() {
        SettingT<Collection>::InitCollection();
        return SettingT<Collection>::pCollection;
    }
};

struct MemoryContext {
    uint32_t previous;
    explicit MemoryContext(uint32_t value) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

template <class T>
inline bool SettingCollection<T>::ReadSettingsFromFile(const char* file) {
    MemoryContext context(99);
    if (!file)
        pSettingFile[0] = 0;
    else if (file != pSettingFile)
        strcpy_s(pSettingFile, sizeof(pSettingFile), file);
    bool success = Open(false);
    if (success) {
        ReadSettings();
        Close();
    }
    return success;
}

class Script {
public:
    static bool RefreshINIFunction(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*,
                                   Script*, ScriptLocals*, float&, unsigned&);
};

// src: PC_PDB_2019 0x14051e470
bool Script::RefreshINIFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
    float& afReturnValue, unsigned& auiOffset) {
    char piniPath[260];
    if (DAT_14378e410) {
        strcpy_s(piniPath, sizeof(piniPath), DAT_145edb640);
        strcat_s(piniPath, sizeof(piniPath), DAT_14378e410);
        INISettingAccess<INISettingCollection>::GetCollection()->ReadSettingsFromFile(piniPath);
    }
    if (DAT_14378e418) {
        strcpy_s(piniPath, sizeof(piniPath), DAT_145edb640);
        strcat_s(piniPath, sizeof(piniPath), DAT_14378e418);
        INISettingAccess<INISettingCollection>::GetCollection()->ReadSettingsFromFile(piniPath);
    }
    if (DAT_14378e420) {
        strcpy_s(piniPath, sizeof(piniPath), DAT_145edb640);
        strcat_s(piniPath, sizeof(piniPath), DAT_14378e420);
        INISettingAccess<INIPrefSettingCollection>::GetCollection()->ReadSettingsFromFile(piniPath);
    }
    DAT_1458e0ae0->PrintLine("The in-game settings have been refreshed from the %s file.", DAT_14378e410 ? DAT_14378e410 : DAT_142c52d90);
    return true;
}
