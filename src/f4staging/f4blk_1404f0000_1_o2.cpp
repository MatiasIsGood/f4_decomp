// src/f4staging/f4blk_1404f0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <stdlib.h>

// @f4 0x1404f10d0
namespace f4m_1404f10d0 {
struct ScriptParameter;
struct Script;
struct ScriptLocals;
struct ActorProcess;

bool FUN_1404e37d0(const ScriptParameter*, const uint8_t*, uint32_t*, TESObjectREFR*,
                  TESObjectREFR*, Script*, ScriptLocals*, ...);
ActorProcess* FUN_140d73a00(Actor*);
void FUN_141d98ff0(ActorProcess*, float);

bool FUN_1404f10d0(const ScriptParameter* parameters, const uint8_t* bytecode,
                   TESObjectREFR* subject, TESObjectREFR* parent, Script* script,
                   ScriptLocals* locals, float*, uint32_t* offset)
{
    float value = 0.0f;
    const bool extracted = FUN_1404e37d0(parameters, bytecode, offset, subject, parent,
                                        script, locals, &value);
    if (!extracted) {
        return extracted;
    }

    if (Actor* actor = dynamic_cast<Actor*>(subject)) {
        if (ActorProcess* process = FUN_140d73a00(actor)) {
            FUN_141d98ff0(process, value);
        }
    }
    return true;
}
}   // namespace f4m_1404f10d0

// @f4 0x1404f1180
namespace f4m_1404f1180 {
struct ScriptParameters;
struct Script;
struct ScriptState;
struct ScriptLogger;
struct ObjectReference;
struct EffectTarget;

typedef const char* (*GetReferenceName)(ObjectReference*);
typedef void (*ApplyEffect)(EffectTarget*, uint32_t, ObjectReference*, float);

struct EffectTarget
{
    ApplyEffect* operations;

    void Apply(ObjectReference* effect, float magnitude)
    {
        operations[6](this, 0, effect, magnitude);
    }
};

struct ObjectReference
{
    GetReferenceName* operations;
    uint8_t referenceState[0x50];
    EffectTarget effects;
    uint8_t effectState[0x10c];
    uint32_t flags;

    bool IsUnavailable() const { return (flags >> 3) & 1; }

    const char* GetName()
    {
        return operations[0x1d0 / sizeof(GetReferenceName)](this);
    }
};

extern __declspec(thread) bool DAT_146a8c830;
extern ScriptLogger* DAT_1458e0ae0;
extern const char DAT_142c9a4c0[];
void FUN_141262e90(ScriptLogger* logger, const char* format, ...);
bool FUN_1404e37d0(const ScriptParameters* parameters, const uint8_t* bytecode, uint32_t* offset,
                   ObjectReference* subject, ObjectReference* caller, Script* script, ScriptState* state, ...);

bool FUN_1404f1180(const ScriptParameters* parameters, const uint8_t* bytecode,
                   ObjectReference* subject, ObjectReference* caller, Script* script,
                   ScriptState* state, double* result, uint32_t* offset)
{
    ObjectReference* effect = 0;
    float magnitude = 0.0f;
    const bool parsed = FUN_1404e37d0(parameters, bytecode, offset, subject, caller,
                                    script, state, &effect, &magnitude);
    if (!parsed)
        return parsed;

    if (subject && effect)
    {
        if (!effect->IsUnavailable())
        {
            subject->effects.Apply(effect, magnitude);
            return true;
        }
        if (DAT_146a8c830)
        {
            ScriptLogger* logger = DAT_1458e0ae0;
            FUN_141262e90(logger, DAT_142c9a4c0, effect->GetName());
        }
    }
    return true;
}
}   // namespace f4m_1404f1180

// @f4 0x1404f15c0
namespace f4m_1404f15c0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: ActorValueInfo (TESForm virtuals up to the editor id; only the fields used here)
class ActorValueInfo {
public:
    virtual ~ActorValueInfo();
    virtual void vf08(); virtual void vf10(); virtual void vf18(); virtual void vf20();
    virtual void vf28(); virtual void vf30(); virtual void vf38(); virtual void vf40();
    virtual void vf48(); virtual void vf50(); virtual void vf58(); virtual void vf60();
    virtual void vf68(); virtual void vf70(); virtual void vf78(); virtual void vf80();
    virtual void vf88(); virtual void vf90(); virtual void vf98(); virtual void vfA0();
    virtual void vfA8(); virtual void vfB0(); virtual void vfB8(); virtual void vfC0();
    virtual void vfC8(); virtual void vfD0(); virtual void vfD8(); virtual void vfE0();
    virtual void vfE8(); virtual void vfF0(); virtual void vfF8(); virtual void vf100();
    virtual void vf108(); virtual void vf110(); virtual void vf118(); virtual void vf120();
    virtual void vf128(); virtual void vf130(); virtual void vf138(); virtual void vf140();
    virtual void vf148(); virtual void vf150(); virtual void vf158(); virtual void vf160();
    virtual void vf168(); virtual void vf170(); virtual void vf178(); virtual void vf180();
    virtual void vf188(); virtual void vf190(); virtual void vf198(); virtual void vf1A0();
    virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8(); virtual void vf1C0();
    virtual void vf1C8();
    virtual const char* GetFormEditorID();          // 1d0

    bool IsEnumeration() const { return (m_avFlags >> 2) & 1; }
    bool IsScriptLocked() const { return (m_avFlags >> 3) & 1; }

    uint8_t pad08[0x16c - 0x08];
    uint32_t m_avFlags;                 // 16c (bit 2: takes one of a fixed set of whole values, bit 3: not for scripts)
    uint8_t pad170[0x178 - 0x170];
    uint32_t m_numEnumValues;           // 178
};

// stand-in: ActorValueOwner
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void RestoreActorValue(const ActorValueInfo& info, float amount);   // 40
    virtual void SetActorValue(const ActorValueInfo& info, float value);   // 48
};

// stand-in: TESObjectREFR (only its actor value owner is used here)
class TESObjectREFR {
public:
    uint8_t pad00[0x58];
    ActorValueOwner m_actorValueOwner;  // 58
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: RestoreValue)
bool Cmd_RestoreValue_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    ActorValueInfo* info = 0;
    float amount = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &info, &amount))
        return false;

    if (thisObj && info) {
        if (!info->IsScriptLocked()) {
            thisObj->m_actorValueOwner.RestoreActorValue(*info, amount);
        } else if (DAT_146a8c830) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("Actor Value '%s' cannot be modified in scripts or the console.", info->GetFormEditorID());
        }
    }
    return true;
}
}   // namespace f4m_1404f15c0

// @f4 0x1404f16b0
namespace f4m_1404f16b0 {
struct SettingLookup {
  Setting **result;
};
struct SettingTable;
struct SettingIndex {
  void *allocator;
  unsigned height, order;
  SettingTable *root;
};
extern GameSettingCollection *DAT_1458e1030;
extern void *DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;
extern void FUN_1400240b0();
extern BSFixedString *FUN_141b41d40(BSFixedString *, const char *);
extern void FUN_141b41e60(BSFixedString *);
extern void FUN_14001e290(SettingTable *, const BSFixedString &,
                          SettingLookup &);
extern int FUN_141c92180(const char *);
extern bool FUN_1404e37d0(void *, void *, void *, void *, void *, void *,
                          void *, ...);
extern void FUN_141262e90(void *, const char *, ...);
// src: STRING GameSetting console messages.
bool FUN_1404f16b0(void *params, void *data, void *self, void *containing,
                   void *script, void *locals, float *result, void *offset) {
  char name[512];
  *result = 0;
  if (!FUN_1404e37d0(params, data, offset, self, containing, script, locals,
                     name))
    return false;
  FUN_1400240b0();
  GameSettingCollection *collection = DAT_1458e1030;
  Setting *found = 0;
  BSFixedString key;
  BSFixedString *fixed = FUN_141b41d40(&key, name);
  SettingLookup lookup = {&found};
  SettingTable *table =
      reinterpret_cast<const SettingIndex *>(collection->Settings)->root;
  if (table)
    FUN_14001e290(table, *fixed, lookup);
  FUN_141b41e60(&key);
  Setting *setting = found;
  if (setting) {
    switch (FUN_141c92180(setting->pKey)) {
    case 3:
      *result = static_cast<float>(setting->uValue.i);
      if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "GameSetting %s >> %i", setting->pKey,
                      setting->uValue.i);
      break;
    case 5:
      *result = setting->uValue.f;
      if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "GameSetting %s >> %.2f", setting->pKey,
                      setting->uValue.f);
      break;
    case 6:
      if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "GameSetting %s >> '%s'", setting->pKey,
                      setting->uValue.str);
      break;
    default:
      if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "GameSetting %s >> UNKNOWN TYPE",
                      setting->pKey);
    }
  } else if (DAT_146a8c830)
    FUN_141262e90(DAT_1458e0ae0, "GameSetting %s >> NOT FOUND", name);
  return true;
}
}   // namespace f4m_1404f16b0

// @f4 0x1404f1900
namespace f4m_1404f1900 {
// SetGameSetting console command: looks a game setting up by name, parses the new value by the setting's type,
// stores it and echoes the result to the console.

class TESObjectREFR;
class ConsoleLog;

// A game setting: vtable, value, then the name (whose first letter gives the type).
class Setting
{
public:
    enum Type
    {
        kType_Bool = 0,
        kType_Char = 1,
        kType_UChar = 2,
        kType_Int = 3,
        kType_UInt = 4,
        kType_Float = 5,
        kType_String = 6,
        kType_RGB = 7,
        kType_RGBA = 8,
    };

    virtual void Unk_00();

    union
    {
        bool b;
        int32_t i;
        uint32_t u;
        float f;
        char* s;
    } value;          // 08
    const char* name; // 10
};

// Collects the setting a lookup finds.
struct SettingFinder
{
    explicit SettingFinder(Setting** a_result) : result(a_result) {}

    Setting** result;
};

class SettingMap;

class GameSettingCollection
{
public:
    void* unk000[0x25];  // 000
    SettingMap* settings; // 128
};

extern GameSettingCollection* DAT_1458e1030;
extern ConsoleLog* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;
extern Setting DAT_1437304a0;
extern Setting DAT_1437304b8;
extern Setting DAT_1437304d0;
extern Setting DAT_1437304e8;

bool FUN_1404e37d0(void* paramInfo, void* scriptData, uint32_t* opcodeOffset, TESObjectREFR* thisObj,
                   void* containingObj, void* scriptObj, void* locals, ...);
void FUN_1400240b0();
BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_141b41e60(BSFixedString* string);
void FUN_14001e290(SettingMap* map, BSFixedString* key, SettingFinder& finder);
int FUN_141c92180(const char* name);
void FUN_141c91e10(Setting* setting);
void FUN_141c91f50(Setting* setting, const char* text);
void FUN_141262e90(ConsoleLog* log, const char* format, ...);

// Looks a game setting up by name.
inline Setting* GetGameSetting(const char* settingName)
{
    FUN_1400240b0();
    GameSettingCollection* collection = DAT_1458e1030;
    Setting* setting = 0;
    BSFixedString name;
    BSFixedString* key = FUN_141b41d40(&name, settingName);
    SettingFinder finder(&setting);
    if (collection->settings)
        FUN_14001e290(collection->settings, key, finder);
    FUN_141b41e60(&name);
    return setting;
}

bool FUN_1404f1900(void* paramInfo, void* scriptData, TESObjectREFR* thisObj, void* containingObj, void* scriptObj,
                   void* locals, double* result, uint32_t* opcodeOffset)
{
    char settingName[512];
    char valueText[512];
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, settingName,
                       valueText))
        return false;

    Setting* setting = GetGameSetting(settingName);

    if (setting == &DAT_1437304a0 || setting == &DAT_1437304b8 || setting == &DAT_1437304d0)
        setting = 0;
    if (setting == &DAT_1437304e8 || !setting) {
        FUN_141262e90(DAT_1458e0ae0, "GameSetting %s >> NOT FOUND", settingName);
        return true;
    }

    switch (FUN_141c92180(setting->name)) {
    case Setting::kType_Int:
        setting->value.i = atoi(valueText);
        FUN_141c91e10(setting);
        if (DAT_146a8c830)
            FUN_141262e90(DAT_1458e0ae0, "GameSetting %s >> %i", setting->name, setting->value.i);
        return true;
    case Setting::kType_UInt:
        setting->value.u = atoi(valueText);
        FUN_141c91e10(setting);
        if (DAT_146a8c830)
            FUN_141262e90(DAT_1458e0ae0, "GameSetting %s >> %u", setting->name, setting->value.u);
        return true;
    case Setting::kType_Float:
        setting->value.f = (float)atof(valueText);
        FUN_141c91e10(setting);
        if (DAT_146a8c830)
            FUN_141262e90(DAT_1458e0ae0, "GameSetting %s >> %.2f", setting->name, setting->value.f);
        return true;
    case Setting::kType_String:
        FUN_141c91f50(setting, valueText);
        if (DAT_146a8c830)
            FUN_141262e90(DAT_1458e0ae0, "GameSetting %s >> '%s'", setting->name, setting->value.s);
        return true;
    case Setting::kType_RGB:
        setting->value.u = strtoul(valueText, 0, 16) << 8;
        FUN_141c91e10(setting);
        if (DAT_146a8c830)
            FUN_141262e90(DAT_1458e0ae0, "GameSetting %s >> %06x", setting->name, setting->value.u >> 8);
        return true;
    case Setting::kType_RGBA:
        setting->value.u = strtoul(valueText, 0, 16);
        FUN_141c91e10(setting);
        if (DAT_146a8c830)
            FUN_141262e90(DAT_1458e0ae0, "GameSetting %s >> %08x", setting->name, setting->value.u);
        return true;
    case Setting::kType_Bool:
        setting->value.b = atoi(valueText) != 0;
        FUN_141c91e10(setting);
        if (DAT_146a8c830)
            FUN_141262e90(DAT_1458e0ae0, "GameSetting %s >> %i", setting->name, setting->value.i);
        return true;
    default:
        FUN_141262e90(DAT_1458e0ae0, "GameSetting %s >> UNKNOWN TYPE", settingName);
        return true;
    }
}
}   // namespace f4m_1404f1900

// @f4 0x1404f1d10
namespace f4m_1404f1d10 {
struct ScriptParameter;
struct Script;
struct ScriptLocals;
struct TESObjectREFR;
struct SettingCollection;
struct ConsoleLog;

struct Setting {
    enum Type { Boolean, Character, UnsignedCharacter, Integer, UnsignedInteger, Float, String, RGB, RGBA };
    void* vtable;
    union {
        bool boolean;
        int integer;
        float number;
        const char* string;
        uint32_t color;
    } value;
    const char* name;
};

bool FUN_1404e37d0(const ScriptParameter*, const void*, uint32_t*, TESObjectREFR*,
                   TESObjectREFR*, Script*, ScriptLocals*, ...);
void FUN_140024120();
void FUN_14010a0a0();
extern SettingCollection* DAT_145edb528;
extern SettingCollection* DAT_145b5be58;
Setting* FUN_140516d70(SettingCollection*, const char*);
Setting::Type FUN_141c92180(const char*);
extern ConsoleLog* DAT_1458e0ae0;
void FUN_141262e90(ConsoleLog*, const char*, ...);

// src: INISetting console messages, argument decoding and typed script result.
bool GetINISetting(const ScriptParameter* params, const void* data, TESObjectREFR* self,
                   TESObjectREFR* container, Script* script, ScriptLocals* locals,
                   float* result, uint32_t* offset)
{
    char name[512];
    if (!FUN_1404e37d0(params, data, offset, self, container, script, locals, name))
        return false;

    FUN_140024120();
    Setting* setting = FUN_140516d70(DAT_145edb528, name);
    if (!setting) {
        FUN_14010a0a0();
        setting = FUN_140516d70(DAT_145b5be58, name);
    }
    if (!setting) {
        FUN_141262e90(DAT_1458e0ae0, "INISetting %s >> NOT FOUND", name);
        return true;
    }

    switch (FUN_141c92180(setting->name)) {
    case Setting::Integer:
        FUN_141262e90(DAT_1458e0ae0, "INISetting %s >> %i", name, setting->value.integer);
        *result = static_cast<float>(setting->value.integer);
        break;
    case Setting::Float:
        FUN_141262e90(DAT_1458e0ae0, "INISetting %s >> %.2f", name, setting->value.number);
        *result = setting->value.number;
        break;
    case Setting::String:
        FUN_141262e90(DAT_1458e0ae0, "INISetting %s >> '%s'", name, setting->value.string);
        break;
    case Setting::Boolean:
        FUN_141262e90(DAT_1458e0ae0, "INISetting %s >> %i", name, setting->value.boolean ? 1 : 0);
        *result = static_cast<float>(setting->value.boolean);
        break;
    case Setting::RGB:
        FUN_141262e90(DAT_1458e0ae0, "INISetting %s >> %06x", name, setting->value.color >> 8);
        *result = static_cast<float>(setting->value.color >> 8);
        break;
    case Setting::RGBA:
        FUN_141262e90(DAT_1458e0ae0, "INISetting %s >> %08x", name, setting->value.color);
        *result = static_cast<float>(setting->value.color);
        break;
    default:
        FUN_141262e90(DAT_1458e0ae0, "INISetting %s >> UNKNOWN TYPE", name);
    }
    return true;
}
}   // namespace f4m_1404f1d10
