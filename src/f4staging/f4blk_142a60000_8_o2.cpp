// src/f4staging/f4blk_142a60000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a680b0
namespace f4m_142a680b0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_143749fb0;   // INISetting "uWaterAudioAmbientAttenuation:Audio"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bbf420();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uWaterAudioAmbientAttenuation:Audio": registers it with the INISettingCollection.
// src: STRING "uWaterAudioAmbientAttenuation:Audio" (the key of the setting at DAT_143749fb0)
void InitINISetting_uWaterAudioAmbientAttenuation_Audio()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143749fb0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bbf420);
}
}   // namespace f4m_142a680b0

// @f4 0x142a68110
namespace f4m_142a68110 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_143749f98;   // INISetting "uWaterAudioAxisSamplePoints:Audio"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bbf460();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uWaterAudioAxisSamplePoints:Audio": registers it with the INISettingCollection.
// src: STRING "uWaterAudioAxisSamplePoints:Audio" (the key of the setting at DAT_143749f98)
void InitINISetting_uWaterAudioAxisSamplePoints_Audio()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143749f98);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bbf460);
}
}   // namespace f4m_142a68110

// @f4 0x142a68170
namespace f4m_142a68170 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_143749f80;   // INISetting "uWaterAudioSamplePointsToUse:Audio"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bbf4a0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uWaterAudioSamplePointsToUse:Audio": registers it with the INISettingCollection.
// src: STRING "uWaterAudioSamplePointsToUse:Audio" (the key of the setting at DAT_143749f80)
void InitINISetting_uWaterAudioSamplePointsToUse_Audio()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143749f80);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bbf4a0);
}
}   // namespace f4m_142a68170

// @f4 0x142a68260
namespace f4m_142a68260 {
extern float DAT_145a57a4c;
extern float DAT_145a57a58;

// Derives one global setting from another at startup.
void FUN_142a68260()
{
    DAT_145a57a58 = DAT_145a57a4c * 15.0f;
}
}   // namespace f4m_142a68260

// @f4 0x142a68280
namespace f4m_142a68280 {
extern float DAT_14374a0f8;
extern float DAT_145a57a4c;

void FUN_142a68280()
{
    DAT_145a57a4c = DAT_14374a0f8;
}
}   // namespace f4m_142a68280

// @f4 0x142a682a0
namespace f4m_142a682a0 {
extern unsigned char DAT_145a57a40[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a682a0()
{
	FUN_1414a5bf0(DAT_145a57a40, 0);
}
}   // namespace f4m_142a682a0

// @f4 0x142a682b0
namespace f4m_142a682b0 {
extern uint8_t DAT_142bbf590;
void* FUN_142936bcc(void*);

void* FUN_142a682b0(void) {
    return FUN_142936bcc(&DAT_142bbf590);
}
}   // namespace f4m_142a682b0

// @f4 0x142a682c0
namespace f4m_142a682c0 {
extern uint8_t DAT_142bbf5a0;
void* FUN_142936bcc(void*);

void* FUN_142a682c0(void) {
    return FUN_142936bcc(&DAT_142bbf5a0);
}
}   // namespace f4m_142a682c0

// @f4 0x142a682d0
namespace f4m_142a682d0 {
extern float DAT_14374a108;
extern float DAT_145a57a48;

// Derives one global setting from another at startup.
void FUN_142a682d0()
{
    DAT_145a57a48 = 1.0f / DAT_14374a108;
}
}   // namespace f4m_142a682d0

// @f4 0x142a684b0
namespace f4m_142a684b0 {
extern float DAT_145a57a58;
extern float DAT_145a57a5c;

void FUN_142a684b0()
{
    DAT_145a57a5c = DAT_145a57a58;
}
}   // namespace f4m_142a684b0

// @f4 0x142a684d0
namespace f4m_142a684d0 {
extern float DAT_145a57a4c;
extern float DAT_145a57a50;

void FUN_142a684d0()
{
    DAT_145a57a50 = DAT_145a57a4c;
}
}   // namespace f4m_142a684d0

// @f4 0x142a684f0
namespace f4m_142a684f0 {
extern float DAT_145a57a4c;
extern float DAT_145a57a54;

void FUN_142a684f0()
{
    DAT_145a57a54 = DAT_145a57a4c;
}
}   // namespace f4m_142a684f0

// @f4 0x142a68580
namespace f4m_142a68580 {
extern float DAT_145a57a48;
extern float DAT_145a57a80;
extern float DAT_145a57a84;
extern float DAT_145a57a88;

// Fills three global settings from one at startup.
void FUN_142a68580()
{
    DAT_145a57a80 = DAT_145a57a48;
    DAT_145a57a84 = DAT_145a57a48;
    DAT_145a57a88 = DAT_145a57a48;
}
}   // namespace f4m_142a68580

// @f4 0x142a685b0
namespace f4m_142a685b0 {
extern float DAT_14374a108;
extern float DAT_145a57a70;
extern float DAT_145a57a74;
extern float DAT_145a57a78;

// Fills three global settings from one at startup.
void FUN_142a685b0()
{
    DAT_145a57a70 = DAT_14374a108;
    DAT_145a57a74 = DAT_14374a108;
    DAT_145a57a78 = DAT_14374a108;
}
}   // namespace f4m_142a685b0

// @f4 0x142a685e0
namespace f4m_142a685e0 {
extern unsigned char DAT_145a57ac0[];
extern unsigned char DAT_145a57ad0[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bbf6f0();

void FUN_142a685e0()
{
    FUN_141b10fd0(DAT_145a57ac0);
    FUN_141b10d00(DAT_145a57ad0);
    FUN_142936bcc(FUN_142bbf6f0);
}
}   // namespace f4m_142a685e0

// @f4 0x142a686f0
namespace f4m_142a686f0 {
struct RegistryEntry;
struct Registry
{
    virtual void Reset() = 0;
    virtual void Register(RegistryEntry* entry) = 0;
};

extern Registry* DAT_145edb528;
extern RegistryEntry DAT_14374a6c0;
extern __declspec(thread) int32_t DAT_146a8c9c0;

void FUN_140024120();
int FUN_142936bcc(void (*callback)());
void FUN_142bbf800();

int FUN_142a686f0()
{
    int32_t* context = &DAT_146a8c9c0;
    const int32_t previousContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Register(&DAT_14374a6c0);
    *context = previousContext;
    return FUN_142936bcc(FUN_142bbf800);
}
}   // namespace f4m_142a686f0

// @f4 0x142a68750
namespace f4m_142a68750 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14374a6d8;   // INISetting "bForceHighDetailReflections:Water"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bbf840();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bForceHighDetailReflections:Water": registers it with the INISettingCollection.
// src: STRING "bForceHighDetailReflections:Water" (the key of the setting at DAT_14374a6d8)
void InitINISetting_bForceHighDetailReflections_Water()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14374a6d8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bbf840);
}
}   // namespace f4m_142a68750

// @f4 0x142a687b0
namespace f4m_142a687b0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14374a6f0;   // INISetting "bForceLowDetailReflections:Water"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bbf880();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bForceLowDetailReflections:Water": registers it with the INISettingCollection.
// src: STRING "bForceLowDetailReflections:Water" (the key of the setting at DAT_14374a6f0)
void InitINISetting_bForceLowDetailReflections_Water()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14374a6f0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bbf880);
}
}   // namespace f4m_142a687b0

// @f4 0x142a68810
namespace f4m_142a68810 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14374a6a8;   // INISetting "bReflectExplosions:Water"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bbf8c0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bReflectExplosions:Water": registers it with the INISettingCollection.
// src: STRING "bReflectExplosions:Water" (the key of the setting at DAT_14374a6a8)
void InitINISetting_bReflectExplosions_Water()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14374a6a8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bbf8c0);
}
}   // namespace f4m_142a68810

// @f4 0x142a68870
namespace f4m_142a68870 {
// Static initializer of an INI setting: registers the setting with the INISettingCollection singleton while the
// thread's memory context is set to 99, then queues the setting's destructor with atexit.

// The thread's memory-context id.
extern __declspec(thread) int DAT_146a8c9c0;

class Setting;

// Collection of INI settings.  src: RTTI
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void AddSetting(Setting* setting);
};

void FUN_140024120();
extern INISettingCollection* DAT_145edb528;
extern Setting DAT_14374a720;

int FUN_142936bcc(void (*func)());
void FUN_142bbf900();

void FUN_142a68870()
{
    int savedContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_140024120();
    DAT_145edb528->AddSetting(&DAT_14374a720);
    DAT_146a8c9c0 = savedContext;
    FUN_142936bcc(FUN_142bbf900);
}
}   // namespace f4m_142a68870

// @f4 0x142a688d0
namespace f4m_142a688d0 {
struct Registry;
struct Registration;
typedef void (*RegisterEntry)(Registry*, Registration*);

struct RegistryDispatch
{
    void* destructor;
    RegisterEntry registerEntry;
};

struct Registry
{
    const RegistryDispatch* dispatchTable;
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern Registry* DAT_145edb528;
extern Registration DAT_14374a738;

void FUN_140024120();
void FUN_142bbf940();
int FUN_142936bcc(void (*cleanup)());

void FUN_142a688d0()
{
    int32_t* context = &DAT_146a8c9c0;
    int32_t previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    Registry* registry = DAT_145edb528;
    registry->dispatchTable->registerEntry(registry, &DAT_14374a738);
    *context = previous;
    FUN_142936bcc(FUN_142bbf940);
}
}   // namespace f4m_142a688d0

// @f4 0x142a68930
namespace f4m_142a68930 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14374a750;   // INISetting "bReflectLODTrees:Water"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bbf980();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bReflectLODTrees:Water": registers it with the INISettingCollection.
// src: STRING "bReflectLODTrees:Water" (the key of the setting at DAT_14374a750)
void InitINISetting_bReflectLODTrees_Water()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14374a750);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bbf980);
}
}   // namespace f4m_142a68930

// @f4 0x142a68990
namespace f4m_142a68990 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14374a768;   // INISetting "bReflectSky:Water"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bbf9c0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bReflectSky:Water": registers it with the INISettingCollection.
// src: STRING "bReflectSky:Water" (the key of the setting at DAT_14374a768)
void InitINISetting_bReflectSky_Water()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14374a768);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bbf9c0);
}
}   // namespace f4m_142a68990

// @f4 0x142a689f0
namespace f4m_142a689f0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14374a888;   // INISetting "bUseBulletWaterDisplacements:Water"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bbfa00();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseBulletWaterDisplacements:Water": registers it with the INISettingCollection.
// src: STRING "bUseBulletWaterDisplacements:Water" (the key of the setting at DAT_14374a888)
void InitINISetting_bUseBulletWaterDisplacements_Water()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14374a888);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bbfa00);
}
}   // namespace f4m_142a689f0

// @f4 0x142a68a50
namespace f4m_142a68a50 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14374a678;   // INISetting "bUseCubeMapReflections:Water"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bbfa40();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseCubeMapReflections:Water": registers it with the INISettingCollection.
// src: STRING "bUseCubeMapReflections:Water" (the key of the setting at DAT_14374a678)
void InitINISetting_bUseCubeMapReflections_Water()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14374a678);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bbfa40);
}
}   // namespace f4m_142a68a50

// @f4 0x142a68ab0
namespace f4m_142a68ab0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14374a630;   // INISetting "bUsePerWorldSpaceWaterNoise:Water"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bbfa80();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUsePerWorldSpaceWaterNoise:Water": registers it with the INISettingCollection.
// src: STRING "bUsePerWorldSpaceWaterNoise:Water" (the key of the setting at DAT_14374a630)
void InitINISetting_bUsePerWorldSpaceWaterNoise_Water()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14374a630);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bbfa80);
}
}   // namespace f4m_142a68ab0

// @f4 0x142a68b10
namespace f4m_142a68b10 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14374a5b8;   // INISetting "bUseWater:Water"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bbfac0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseWater:Water": registers it with the INISettingCollection.
// src: STRING "bUseWater:Water" (the key of the setting at DAT_14374a5b8)
void InitINISetting_bUseWater_Water()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14374a5b8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bbfac0);
}
}   // namespace f4m_142a68b10

// @f4 0x142a68b70
namespace f4m_142a68b70 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INIPrefSettingCollection* DAT_145b5be58;   // the INIPrefSettingCollection singleton
extern Setting DAT_14374a618;   // INIPrefSetting "bUseWaterDepth:Water"
void FUN_14010a0a0();   // creates the INIPrefSettingCollection singleton on first use
void FUN_142bbfb00();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "bUseWaterDepth:Water": registers it with the INIPrefSettingCollection.
// src: STRING "bUseWaterDepth:Water" (the key of the setting at DAT_14374a618)
void InitINIPrefSetting_bUseWaterDepth_Water()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    DAT_145b5be58->Add(&DAT_14374a618);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bbfb00);
}
}   // namespace f4m_142a68b70

// @f4 0x142a68bd0
namespace f4m_142a68bd0 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INIPrefSettingCollection* DAT_145b5be58;   // the INIPrefSettingCollection singleton
extern Setting DAT_14374a870;   // INIPrefSetting "bUseWaterDisplacements:Water"
void FUN_14010a0a0();   // creates the INIPrefSettingCollection singleton on first use
void FUN_142bbfb40();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "bUseWaterDisplacements:Water": registers it with the INIPrefSettingCollection.
// src: STRING "bUseWaterDisplacements:Water" (the key of the setting at DAT_14374a870)
void InitINIPrefSetting_bUseWaterDisplacements_Water()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    DAT_145b5be58->Add(&DAT_14374a870);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bbfb40);
}
}   // namespace f4m_142a68bd0

// @f4 0x142a68c30
namespace f4m_142a68c30 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14374a600;   // INISetting "bUseWaterHDR"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bbfb80();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseWaterHDR": registers it with the INISettingCollection.
// src: STRING "bUseWaterHDR" (the key of the setting at DAT_14374a600)
void InitINISetting_bUseWaterHDR()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14374a600);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bbfb80);
}
}   // namespace f4m_142a68c30

// @f4 0x142a68c90
namespace f4m_142a68c90 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14374a5e8;   // INISetting "bUseWaterHiRes:Water"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bbfbc0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseWaterHiRes:Water": registers it with the INISettingCollection.
// src: STRING "bUseWaterHiRes:Water" (the key of the setting at DAT_14374a5e8)
void InitINISetting_bUseWaterHiRes_Water()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14374a5e8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bbfbc0);
}
}   // namespace f4m_142a68c90

// @f4 0x142a68cf0
namespace f4m_142a68cf0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14374a8a0;   // INISetting "bUseWaterLOD:Water"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bbfc00();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseWaterLOD:Water": registers it with the INISettingCollection.
// src: STRING "bUseWaterLOD:Water" (the key of the setting at DAT_14374a8a0)
void InitINISetting_bUseWaterLOD_Water()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14374a8a0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bbfc00);
}
}   // namespace f4m_142a68cf0

// @f4 0x142a68d50
namespace f4m_142a68d50 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14374a660;   // INISetting "bUseWaterReflectionBlur:Water"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bbfc40();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseWaterReflectionBlur:Water": registers it with the INISettingCollection.
// src: STRING "bUseWaterReflectionBlur:Water" (the key of the setting at DAT_14374a660)
void InitINISetting_bUseWaterReflectionBlur_Water()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14374a660);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bbfc40);
}
}   // namespace f4m_142a68d50

// @f4 0x142a68db0
namespace f4m_142a68db0 {
struct IniSetting;

struct IniSettings
{
    virtual void Destroy();
    virtual void Add(IniSetting* setting);
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern IniSettings* DAT_145b5be58;
extern IniSetting DAT_14374a648;

void FUN_14010a0a0();
void FUN_142bbfc80();
int FUN_142936bcc(void (*cleanup)());

int FUN_142a68db0()
{
    int32_t* context = &DAT_146a8c9c0;
    int32_t previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    DAT_145b5be58->Add(&DAT_14374a648);
    *context = previous;

    return FUN_142936bcc(FUN_142bbfc80);
}
}   // namespace f4m_142a68db0

// @f4 0x142a68e10
namespace f4m_142a68e10 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INIPrefSettingCollection* DAT_145b5be58;   // the INIPrefSettingCollection singleton
extern Setting DAT_14374a780;   // INIPrefSetting "bUseWaterRefractions:Water"
void FUN_14010a0a0();   // creates the INIPrefSettingCollection singleton on first use
void FUN_142bbfcc0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "bUseWaterRefractions:Water": registers it with the INIPrefSettingCollection.
// src: STRING "bUseWaterRefractions:Water" (the key of the setting at DAT_14374a780)
void InitINIPrefSetting_bUseWaterRefractions_Water()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    DAT_145b5be58->Add(&DAT_14374a780);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bbfcc0);
}
}   // namespace f4m_142a68e10

// @f4 0x142a68e70
namespace f4m_142a68e70 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14374a5d0;   // INISetting "bUseWaterShader:Water"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bbfd00();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseWaterShader:Water": registers it with the INISettingCollection.
// src: STRING "bUseWaterShader:Water" (the key of the setting at DAT_14374a5d0)
void InitINISetting_bUseWaterShader_Water()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14374a5d0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bbfd00);
}
}   // namespace f4m_142a68e70
