// src/f4staging/f4blk_140520000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "Setting.h"
#include <stdlib.h>
#include <intrin.h>
#include <string.h>

// @f4 0x140529080
namespace f4m_140529080 {
// Always false (a trivial override).
bool FUN_140529080()
{
    return false;
}
}   // namespace f4m_140529080

// @f4 0x140529090
namespace f4m_140529090 {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class TESNPC;

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &a) : x(a.x), y(a.y), z(a.z) {}
};

class Actor : public TESObjectREFR {
public:
  TESNPC *GetNPC() const throw();
  void Reset3D(bool abReloadAll, unsigned int auiAdditionalFlags, bool abQueueReset,
               unsigned int auiExcludeFlags) throw();
};

class TESNPC {
public:
  static const NiPoint3 &QDefaultMorphWeight() throw();
  static void ConvertFloatToMorphWeight(float afWeight, NiPoint3 &arkWeight) throw();
  void SetMorphWeight(const NiPoint3 &arkWeight) throw();
};

class ConsoleLog {
public:
  void PrintLine(const char *apFormat, ...) throw();
};
extern ConsoleLog *DAT_1458e0ae0;

namespace SettingHandlerMap {
void SettingUpdated(const Setting &arSetting) throw();
}

template <class Collection> struct SettingLookup : SettingT<Collection> {
  static Setting *Find(const char *key) {
    SettingT<Collection>::InitCollection();
    return SettingT<Collection>::pCollection->GetPtr(key);
  }
};

// The setting's bool value, read through an inline accessor as the game's Setting getter does.
static inline bool QBool(const Setting &arSetting) { return arSetting.uValue.b; }

class Script {
public:
  static bool ParseParameters(const SCRIPT_PARAMETER *, const char *, unsigned int &, TESObjectREFR *,
                              TESObjectREFR *, Script *, ScriptLocals *, ...) throw();
  static bool SetNPCWeight(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                           TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                           ScriptLocals *apScriptLocals, float &arfReturnValue, unsigned int &aruiOffset);
};

// src: PC_PDB_2019 0x140529090
bool Script::SetNPCWeight(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                          TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                          ScriptLocals *apScriptLocals, float &arfReturnValue, unsigned int &aruiOffset) {
  float fweight = 0.0f;
  if (ParseParameters(apParameters, apCompiledParams, aruiOffset, apRefObject, apContainer, apScript,
                       apScriptLocals, &fweight)) {
    Actor *pActor = apRefObject->cFormType == 0x41 ? static_cast<Actor *>(apRefObject) : 0;
    if (pActor) {
      TESNPC *pNPC = pActor->GetNPC();
      if (pNPC) {
        Setting *pSetting = SettingLookup<INISettingCollection>::Find("bUseFaceGenPreprocessedHeads:General");
        bool bOld = pSetting ? QBool(*pSetting) : false;
        if (pSetting) {
          pSetting->uValue.b = false;
          SettingHandlerMap::SettingUpdated(*pSetting);
        }
        NiPoint3 kweight = TESNPC::QDefaultMorphWeight();
        TESNPC::ConvertFloatToMorphWeight(fweight, kweight);
        pNPC->SetMorphWeight(kweight);
        pActor->Reset3D(true, 0, true, 0);
        if (pSetting) {
          pSetting->uValue.b = bOld;
          SettingHandlerMap::SettingUpdated(*pSetting);
        }
        return true;
      }
      return false;
    }
    return false;
  }
  DAT_1458e0ae0->PrintLine("Could not parse parameters");
  return false;
}
}   // namespace f4m_140529090

// @f4 0x140529230
namespace f4m_140529230 {
// Always false (a trivial override).
bool FUN_140529230()
{
    return false;
}
}   // namespace f4m_140529230

// @f4 0x140529240
namespace f4m_140529240 {
// Always false (a trivial override).
bool FUN_140529240()
{
    return false;
}
}   // namespace f4m_140529240

// @f4 0x140529250
namespace f4m_140529250 {
// Always true (a trivial override).
bool FUN_140529250()
{
    return true;
}
}   // namespace f4m_140529250

// @f4 0x140529260
namespace f4m_140529260 {
// Always true (a trivial override).
bool FUN_140529260()
{
    return true;
}
}   // namespace f4m_140529260

// @f4 0x140529270
namespace f4m_140529270 {
extern void* DAT_1458d3308;

void FUN_141373f00(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_140529270(void* context, void* const& item)
{
    FUN_141373f00(DAT_1458d3308, item);
    return true;
}
}   // namespace f4m_140529270

// @f4 0x140529290
namespace f4m_140529290 {
extern void* DAT_1459da230;

void FUN_14146e420(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_140529290(void* context, void* const& item)
{
    FUN_14146e420(DAT_1459da230, item);
    return true;
}
}   // namespace f4m_140529290

// @f4 0x1405292b0
namespace f4m_1405292b0 {
extern void* DAT_1459da228;

void FUN_141330d20(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_1405292b0(void* context, void* const& item)
{
    FUN_141330d20(DAT_1459da228, item);
    return true;
}
}   // namespace f4m_1405292b0

// @f4 0x1405292d0
namespace f4m_1405292d0 {
extern void* DAT_1459da220;

void FUN_14147af60(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_1405292d0(void* context, void* const& item)
{
    FUN_14147af60(DAT_1459da220, item);
    return true;
}
}   // namespace f4m_1405292d0

// @f4 0x1405292f0
namespace f4m_1405292f0 {
/* Console command handler: resolves an object argument (an input enable layer
   "IEL:<id>", a raw handle "RAW:<hex form id>", or a form name) to a Papyrus
   object handle and dumps its persistence info. */

struct TESObjectREFR; // src: PDB 1.10.155
struct Script; // src: PDB 1.10.155
struct ScriptLocals; // src: PDB 1.10.155
struct SCRIPT_PARAMETER; // src: PDB 1.10.155

struct TESForm;

// GameScript::HandlePolicy, embedded in the game VM at +0x1e0 // src: RTTI
class ScriptHandlePolicy
{
public:
    virtual ~ScriptHandlePolicy();
    virtual bool IsType(unsigned int auiType, unsigned __int64 aHandle);
    virtual bool IsHandleObjectAvailable(unsigned __int64 aHandle);
    virtual bool IsHandleLoaded(unsigned __int64 aHandle);
    virtual bool HandleIsType(unsigned int auiType, unsigned __int64 aHandle);
    virtual unsigned __int64 EmptyHandle();
    virtual unsigned __int64 GetInvalidHandle();
    virtual unsigned __int64 GetHandleForObject(unsigned int auiType, const void *apObject);
};

extern char *DAT_1458d3308; // game VM
extern __int64 DAT_1458e0ae0; // console log

char __fastcall FUN_1404e37d0(const SCRIPT_PARAMETER *apParameters,
                             const char *apCompiledParams,
                             unsigned int *aOffset,
                             TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer,
                             Script *apScript,
                             ScriptLocals *apScriptLocals,
                             char *outBuffer);

unsigned __int64 __fastcall FUN_1412e37a0(int inputEnableLayerID);
unsigned __int64 __fastcall FUN_1412e3720(unsigned __int64 aFormID);
void __fastcall FUN_141374210(char *pGameVM, unsigned __int64 handle);
void __fastcall FUN_141262e90(__int64 pConsoleLog, const char *format, ...);
char __fastcall FUN_140533420(char *str, Script *apScript, ScriptLocals *apScriptLocals, char **outForm);
char *__fastcall FUN_140127220(const char *haystack, const char *needle);

char __fastcall FUN_1405292f0(const SCRIPT_PARAMETER *apParameters,
                             const char *apCompiledParams,
                             TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer,
                             Script *apScript,
                             ScriptLocals *apScriptLocals,
                             float *arReturnValue,
                             unsigned int *aOffset)
{
    char objectName[512] = { 0 };

    if (FUN_1404e37d0(apParameters, apCompiledParams, aOffset, apRefObject, apContainer, apScript, apScriptLocals, objectName))
    {
        ScriptHandlePolicy *pPolicy = (ScriptHandlePolicy *)(DAT_1458d3308 + 0x1e0);
        unsigned __int64 handle = pPolicy->GetInvalidHandle();

        if (objectName[0] != 0 || apRefObject == 0)
        {
            if (FUN_140127220(objectName, "IEL:") == objectName)
            {
                handle = FUN_1412e37a0(atoi(&objectName[4]));
            }
            else
            {
                char *pForm = 0;
                if (FUN_140127220(objectName, "RAW:") == objectName)
                {
                    pForm = 0;
                    handle = FUN_1412e3720((unsigned int)_strtoui64(&objectName[4], &pForm, 16));
                }
                else if (FUN_140533420(objectName, apScript, apScriptLocals, &pForm) && pForm != 0)
                {
                    handle = pPolicy->GetHandleForObject((unsigned char)pForm[0x1a], pForm);
                }
                else
                {
                    FUN_141262e90(DAT_1458e0ae0, "Could not resolve %s to a form", objectName);
                }
            }
        }
        else
        {
            handle = pPolicy->GetHandleForObject(((unsigned char *)apRefObject)[0x1a], apRefObject);
        }

        FUN_141374210(DAT_1458d3308, handle);
    }

    return 1;
}
}   // namespace f4m_1405292f0

// @f4 0x1405294c0
namespace f4m_1405294c0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class TESForm;
class PapyrusProfiler;
class BGSBaseAlias;

extern void* DAT_1458d3308;

// Turns objects into Papyrus handles; slots 6 (vtable offset 0x30) and 7 (0x38) are the ones used.
class ObjectHandlePolicyVirtuals7 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint64_t EmptyHandle();                                                // 6
    virtual uint64_t GetHandleForObject(uint32_t formType, const TESForm* form);  // 7
};

// The Papyrus virtual machine as used here: reference-counted (count at +8), object handle policy at slot 51
// (vtable offset 0x198).
class VirtualMachineVirtuals51 {
public:
    virtual ~VirtualMachineVirtuals51();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual ObjectHandlePolicyVirtuals7* GetObjectHandlePolicy();  // 51

    volatile long refCount;  // 08
};

void* FUN_141b41d40(void* string, const char* text);  // makes a string from text; returns it
void FUN_141b41e60(void* string);                     // destroys the string

// Resolves a name to a form, or an alias, in the script's context.
bool FUN_140533420(const char* name, Script* script, ScriptLocals* scriptLocals, TESForm** form);
bool FUN_1405335a0(const char* name, Script* script, ScriptLocals* scriptLocals, BGSBaseAlias** alias);
void FUN_1413745c0(void* gameVM, uint64_t handle, void* eventName);  // prints an object's event registrations

// src: STRING "Could not resolve %s to a form or alias" (this handler's message); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Prints the Papyrus event registrations of a form or alias (given by name), optionally only for one event.
bool Cmd_DumpPapyrusEventRegistrations_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char objectName[512] = "";
    char eventText[512] = "";
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, objectName,
                      eventText)) {
        TESForm* form = NULL;
        BGSBaseAlias* alias = NULL;
        void* eventName;
        FUN_141b41d40(&eventName, eventText);
        VirtualMachineVirtuals51* vm = NULL;
        VirtualMachineVirtuals51* shared = *reinterpret_cast<VirtualMachineVirtuals51**>(static_cast<char*>(DAT_1458d3308) + 0xB0);
        if (shared) {
            vm = shared;
            _InterlockedIncrement(&vm->refCount);
        }
        if (FUN_140533420(objectName, script, scriptLocals, &form)) {
            FUN_1413745c0(DAT_1458d3308, vm->GetObjectHandlePolicy()->GetHandleForObject(reinterpret_cast<const uint8_t*>(form)[0x1A], form),
                          &eventName);
        } else if (FUN_1405335a0(objectName, script, scriptLocals, &alias)) {
            FUN_1413745c0(DAT_1458d3308, vm->GetObjectHandlePolicy()->GetHandleForObject(0xA0, reinterpret_cast<const TESForm*>(alias)),
                          &eventName);
        } else {
            DAT_1458e0ae0->FUN_141262e90("Could not resolve %s to a form or alias", objectName);
        }
        FUN_141b41e60(&eventName);
        if (vm && _InterlockedExchangeAdd(&vm->refCount, -1) - 1 == 0) {
            delete vm;
        }
    }
    return true;
}
}   // namespace f4m_1405294c0

// @f4 0x140529690
namespace f4m_140529690 {
// Always true (a trivial override).
bool FUN_140529690()
{
    return true;
}
}   // namespace f4m_140529690

// @f4 0x1405296c0
namespace f4m_1405296c0 {
// Always true (a trivial override).
bool FUN_1405296c0()
{
    return true;
}
}   // namespace f4m_1405296c0

// @f4 0x1405296d0
namespace f4m_1405296d0 {
// Always true (a trivial override).
bool FUN_1405296d0()
{
    return true;
}
}   // namespace f4m_1405296d0

// @f4 0x1405296e0
namespace f4m_1405296e0 {
// Always true (a trivial override).
bool FUN_1405296e0()
{
    return true;
}
}   // namespace f4m_1405296e0

// @f4 0x1405296f0
namespace f4m_1405296f0 {
// Always false (a trivial override).
bool FUN_1405296f0()
{
    return false;
}
}   // namespace f4m_1405296f0

// @f4 0x140529700
namespace f4m_140529700 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ShowLowMaxHeights" (short name "slmh"), opcode 0x240; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Reads its integer argument and its optional count (default 24); this build does nothing further with them.
bool Cmd_ShowLowMaxHeights_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t value = 0;
    int32_t count = 24;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value, &count)) {
        return false;
    }
    return true;
}
}   // namespace f4m_140529700

// @f4 0x140529770
namespace f4m_140529770 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ShowHighMaxHeights" (short name "shmh"), opcode 0x241; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Reads its Integer argument; this build does nothing further with it.
bool Cmd_ShowHighMaxHeights_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t show = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &show)) {
        return false;
    }
    return true;
}
}   // namespace f4m_140529770

// @f4 0x1405297d0
namespace f4m_1405297d0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// One INI setting: its value and its "name:section" key.
class Setting {
public:
    virtual ~Setting();

    union Value {
        bool b;
        float f;
        int32_t i;
        uint32_t u;
        const char* s;
    };
    Value value;       // 08
    const char* name;  // 10
};

extern Setting DAT_14374abc8;  // whether story manager events are logged
extern Setting DAT_14374abe0;  // which story event type is logged (-1: all of them)

void FUN_141c91e10(Setting* changed);  // called after a setting changes

void* FUN_14038ad70();                                     // the story event manager
void* FUN_1407ed250(void* manager, uint32_t index);        // one of its event types
const char* FUN_1407ecf50(void* eventType);                // an event type's name

// The number of story event types (+0x10 of the manager).
inline uint32_t StoryEventTypeCount(void* manager)
{
    return *reinterpret_cast<uint32_t*>(static_cast<char*>(manager) + 0x10);
}

// src: STRING "%s script logging for all event types." (this handler's message); named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Turns story manager script logging on for one event type (named by a prefix of its name) or for all of them, or
// off again when it is already on for what was asked.
bool Cmd_EnableStoryManagerLogging_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char typeName[512];
    typeName[0] = 0;
    FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, typeName);
    int32_t type = -1;
    if (typeName[0]) {
        for (uint32_t i = 0; type == -1; ++i) {
            if (i >= StoryEventTypeCount(FUN_14038ad70())) {
                if (type == -1) {
                    return false;
                }
                break;
            }
            void* eventType = FUN_1407ed250(FUN_14038ad70(), i);
            const size_t length = strlen(typeName);
            if (!_strnicmp(typeName, FUN_1407ecf50(eventType), length)) {
                type = i;
            }
        }
    }
    if (DAT_14374abc8.value.b && (type == -1 || type == DAT_14374abe0.value.i)) {
        DAT_14374abc8.value.b = false;
        FUN_141c91e10(&DAT_14374abc8);
    } else {
        DAT_14374abe0.value.i = type;
        FUN_141c91e10(&DAT_14374abe0);
        DAT_14374abc8.value.b = true;
        FUN_141c91e10(&DAT_14374abc8);
        if (type != -1) {
            void* eventType = FUN_1407ed250(FUN_14038ad70(), type);
            ConsoleLog* console = DAT_1458e0ae0;
            console->FUN_141262e90("Enabled script logging for events of type %s.", FUN_1407ecf50(eventType));
            return true;
        }
    }
    DAT_1458e0ae0->FUN_141262e90("%s script logging for all event types.",
                                 DAT_14374abc8.value.b ? "Enabled" : "Disabled");
    return true;
}
}   // namespace f4m_1405297d0

// @f4 0x140529960
namespace f4m_140529960 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESQuest;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "PrintQuestSceneInfo" (short name "PrintS", help "Prints to the Quest Inf file the current state of scenes."), opcode 0x25f; this is the command's execute function,
// named the way the modding community names command handlers (Cmd_<command>_Execute).
// Reads its quest argument; this build does nothing further with it.
bool Cmd_PrintQuestSceneInfo_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESQuest* quest = NULL;
    FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &quest);
    return true;
}
}   // namespace f4m_140529960

// @f4 0x1405299c0
namespace f4m_1405299c0 {
// Always true (a trivial override).
bool FUN_1405299c0()
{
    return true;
}
}   // namespace f4m_1405299c0

// @f4 0x1405299d0
namespace f4m_1405299d0 {
// Always true (a trivial override).
bool FUN_1405299d0()
{
    return true;
}
}   // namespace f4m_1405299d0

// @f4 0x1405299e0
namespace f4m_1405299e0 {
// Always true (a trivial override).
bool FUN_1405299e0()
{
    return true;
}
}   // namespace f4m_1405299e0

// @f4 0x1405299f0
namespace f4m_1405299f0 {
// Always true (a trivial override).
bool FUN_1405299f0()
{
    return true;
}
}   // namespace f4m_1405299f0

// @f4 0x140529a00
namespace f4m_140529a00 {
// Always true (a trivial override).
bool FUN_140529a00()
{
    return true;
}
}   // namespace f4m_140529a00

// @f4 0x140529a10
namespace f4m_140529a10 {
struct SCRIPT_PARAMETER;
class ScriptLocals;

class BGSKeyword
{
public:
    unsigned char pad0[0x1a];
    unsigned char formType;
    enum KeywordType { kType7 = 7, kType15 = 15 };
    static unsigned short GetIndexForTypedKeyword(const BGSKeyword* apKeyword, KeywordType aeType);
};

class Actor;

class TESObjectREFR
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual const char* GetName() const;
    unsigned char pad8[0x12];
    unsigned char formType;
};

class Actor : public TESObjectREFR
{
};

class TESForm
{
public:
    unsigned char pad0[0x1a];
    unsigned char formType;
};

extern "C" TESForm* FUN_140152eb0(const char* apEditorID);
extern "C" const char DAT_142c9ffe0[];
extern "C" const char DAT_142ca0020[];
extern "C" const char DAT_142ca0080[];

namespace ActorUtils
{
    bool ChangeAnimArchetype(Actor& arActor, const BGSKeyword* apKeyword);
}

class ConsoleLog
{
public:
    void PrintLine(const char* apFmt, ...);
};

extern "C" ConsoleLog* DAT_1458e0ae0;
extern "C" __declspec(thread) unsigned char DAT_146a8c830;

inline BGSKeyword* AsKeyword(TESForm* apForm)
{
    if (apForm && apForm->formType == 4)
        return reinterpret_cast<BGSKeyword*>(apForm);
    return 0;
}

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParamInfo, const char* apScriptData, unsigned int& auiOpcodeOffset, TESObjectREFR* apThisObj, TESObjectREFR* apContainingObj, Script* apScriptObj, ScriptLocals* apLocals, ...);
    // src: PC_PDB_2019 0x140529a10
    static bool ChangeAnimationArchetype(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

bool Script::ChangeAnimationArchetype(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    bool bRes = false;
    char archetype[512];
    archetype[0] = '\0';

    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, archetype))
        return false;

    Actor* actor = apRefObject ? ((apRefObject->formType == 0x41) ? static_cast<Actor*>(apRefObject) : 0) : 0;
    if (actor)
    {
        BGSKeyword* kw = 0;
        bool bValid = true;
        if (strlen(archetype) != 0)
        {
            kw = AsKeyword(FUN_140152eb0(archetype));
            bValid = (BGSKeyword::GetIndexForTypedKeyword(kw, BGSKeyword::kType7) != 0xffff ||
                      BGSKeyword::GetIndexForTypedKeyword(kw, BGSKeyword::kType15) != 0xffff);
        }

        if (bValid)
        {
            bRes = ActorUtils::ChangeAnimArchetype(*actor, kw);
        }

        if (DAT_146a8c830)
        {
            if (bRes)
            {
                size_t len = strlen(archetype);
                ConsoleLog* pLog = DAT_1458e0ae0;
                pLog->PrintLine(DAT_142c9ffe0, actor->GetName(), len ? archetype : "NeutralAnims");
            }
            else
            {
                DAT_1458e0ae0->PrintLine(DAT_142ca0020, archetype);
            }
        }
    }
    else if (DAT_146a8c830)
    {
        DAT_1458e0ae0->PrintLine(DAT_142ca0080);
    }

    return bRes;
}
}   // namespace f4m_140529a10

// @f4 0x140529c20
namespace f4m_140529c20 {
struct SCRIPT_PARAMETER;
class ScriptLocals;

class BGSKeyword
{
public:
    unsigned char pad0[0x1a];
    unsigned char formType;
    enum KeywordType { kType7 = 7, kType13 = 13, kType15 = 15 };
    static unsigned short GetIndexForTypedKeyword(const BGSKeyword* apKeyword, KeywordType aeType);
};

class Actor;

class TESObjectREFR
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual const char* GetName() const;
    unsigned char pad8[0x12];
    unsigned char formType;
};

class Actor : public TESObjectREFR
{
};

class TESForm
{
public:
    unsigned char pad0[0x1a];
    unsigned char formType;
};

extern "C" TESForm* FUN_140152eb0(const char* apEditorID);
extern "C" const char DAT_142ca00c0[];   // "normal (i.e. no flavor)"
extern "C" const char DAT_142ca00d8[];   // "ChangeAnimFlavor: %s was changed to %s."
extern "C" const char DAT_142ca0100[];
extern "C" const char DAT_142ca0160[];

namespace ActorUtils
{
    bool ChangeAnimFlavor(Actor& arActor, const BGSKeyword* apKeyword);
}

class ConsoleLog
{
public:
    void PrintLine(const char* apFmt, ...);
};

extern "C" ConsoleLog* DAT_1458e0ae0;
extern "C" __declspec(thread) unsigned char DAT_146a8c830;

inline BGSKeyword* AsKeyword(TESForm* apForm)
{
    if (apForm && apForm->formType == 4)
        return reinterpret_cast<BGSKeyword*>(apForm);
    return 0;
}

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParamInfo, const char* apScriptData, unsigned int& auiOpcodeOffset, TESObjectREFR* apThisObj, TESObjectREFR* apContainingObj, Script* apScriptObj, ScriptLocals* apLocals, ...);
    // src: PC_PDB_2019 0x140529c20
    static bool ChangeAnimationFlavor(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

bool Script::ChangeAnimationFlavor(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    bool bRes = false;
    char archetype[512];
    archetype[0] = '\0';

    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, archetype))
        return false;

    Actor* actor = apRefObject ? ((apRefObject->formType == 0x41) ? static_cast<Actor*>(apRefObject) : 0) : 0;
    if (actor)
    {
        BGSKeyword* kw = 0;
        bool bValid = true;
        if (strlen(archetype) != 0)
        {
            kw = AsKeyword(FUN_140152eb0(archetype));
            bValid = BGSKeyword::GetIndexForTypedKeyword(kw, BGSKeyword::kType13) != 0xffff;
        }

        if (bValid)
        {
            bRes = ActorUtils::ChangeAnimFlavor(*actor, kw);
        }

        if (DAT_146a8c830)
        {
            if (bRes)
            {
                size_t len = strlen(archetype);
                ConsoleLog* pLog = DAT_1458e0ae0;
                pLog->PrintLine(DAT_142ca00d8, actor->GetName(), len ? archetype : DAT_142ca00c0);
            }
            else
            {
                DAT_1458e0ae0->PrintLine(DAT_142ca0100, archetype);
            }
        }
    }
    else if (DAT_146a8c830)
    {
        DAT_1458e0ae0->PrintLine(DAT_142ca0160);
    }

    return bRes;
}
}   // namespace f4m_140529c20

// @f4 0x140529e20
namespace f4m_140529e20 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class Actor;

// The base form class's virtual functions up to GetFormEditorID (slot 58, vtable offset 0x1D0); the earlier slots are
// not used here.
class TESFormVirtuals58 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual const char* GetFormEditorID();  // 58
};

// A form's id (+0x14).
inline uint32_t FormIDOf(const void* form)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(form) + 0x14);
}

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

void FUN_140d87870(Actor* actor, bool angry);  // makes the actor angry (or not) at the player

// src: STRING "%s (%08X) is now %s at the player" (this handler's message); named the way the modding community names
// command handlers (Cmd_<command>_Execute).
// Makes the calling actor angry (non-zero) or not angry at the player and, when the console echoes, says so.
bool Cmd_SetAngryWithPlayer_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t angry = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &angry)) {
        return false;
    }
    Actor* actor = AsActor(refObject);
    if (actor) {
        FUN_140d87870(actor, angry != 0);
        if (DAT_146a8c830) {
            ConsoleLog* console = DAT_1458e0ae0;
            const uint32_t formID = FormIDOf(actor);
            const char* state = angry ? "angry" : "not angry";
            console->FUN_141262e90("%s (%08X) is now %s at the player",
                                   reinterpret_cast<TESFormVirtuals58*>(actor)->GetFormEditorID(), formID, state);
        }
    }
    return true;
}
}   // namespace f4m_140529e20

// @f4 0x140529f30
namespace f4m_140529f30 {
// src: PC_PDB_2019 TESForm (the members this function reads)
class TESForm {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual const char* Unk1d0();

    uint32_t GetFormID() const { return iFormID; }

    void* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class Actor;

// src: PC_PDB_2019 TESObjectREFR
class TESObjectREFR : public TESForm {
public:
    Actor* AsActor();
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
public:
    // IsPathing.  src: PC_PDB_2019 0x140daf800
    bool FUN_140daf800() const;
    void ForceRepath();
};

inline Actor* TESObjectREFR::AsActor()
{
    return cFormType == 0x41 ? static_cast<Actor*>(this) : nullptr;
}

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    static ConsoleLog* GetSingleton();
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

inline ConsoleLog* ConsoleLog::GetSingleton()
{
    return DAT_1458e0ae0;
}

// Whether script and condition functions print their results to the console (per thread).
extern __declspec(thread) bool DAT_146a8c830;

struct SCRIPT_PARAMETER;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script
class Script {
public:
    static bool ForceRepathFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x140529f30
bool Script::ForceRepathFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    Actor* pActor = apRefObject->AsActor();
    if (pActor && pActor->FUN_140daf800()) {
        pActor->ForceRepath();
        if (DAT_146a8c830) {
            ConsoleLog::GetSingleton()->PrintLine("%s (%08X) has been forced to repath", pActor->Unk1d0(), pActor->GetFormID());
        }
    } else if (DAT_146a8c830) {
        ConsoleLog::GetSingleton()->PrintLine("%s (%08X) is not pathing", apRefObject->Unk1d0(), apRefObject->GetFormID());
    }
    return true;
}
}   // namespace f4m_140529f30
