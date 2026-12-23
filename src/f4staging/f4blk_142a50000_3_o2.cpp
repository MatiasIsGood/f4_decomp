// src/f4staging/f4blk_142a50000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a530a0
namespace f4m_142a530a0 {
class Setting;

// src: RTTI (GameSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern GameSettingCollection* DAT_1458e1030;   // the GameSettingCollection singleton
extern Setting DAT_143733480;   // GameSetting "sDefaultEmotionalState"
void FUN_1400240b0();   // creates the GameSettingCollection singleton on first use
void FUN_142bb6e50();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the GameSetting "sDefaultEmotionalState": registers it with the GameSettingCollection.
// src: STRING "sDefaultEmotionalState" (the key of the setting at DAT_143733480)
void InitGameSetting_sDefaultEmotionalState()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(&DAT_143733480);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bb6e50);
}
}   // namespace f4m_142a530a0

// @f4 0x142a53100
namespace f4m_142a53100 {
class Setting;

// src: RTTI (GameSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern GameSettingCollection* DAT_1458e1030;   // the GameSettingCollection singleton
extern Setting DAT_1437333f0;   // GameSetting "uFGBlinkLeftEyeMorphIndex"
void FUN_1400240b0();   // creates the GameSettingCollection singleton on first use
void FUN_142bb6ea0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the GameSetting "uFGBlinkLeftEyeMorphIndex": registers it with the GameSettingCollection.
// src: STRING "uFGBlinkLeftEyeMorphIndex" (the key of the setting at DAT_1437333f0)
void InitGameSetting_uFGBlinkLeftEyeMorphIndex()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(&DAT_1437333f0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bb6ea0);
}
}   // namespace f4m_142a53100

// @f4 0x142a53160
namespace f4m_142a53160 {
class Setting;

// src: RTTI (GameSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern GameSettingCollection* DAT_1458e1030;   // the GameSettingCollection singleton
extern Setting DAT_143733408;   // GameSetting "uFGBlinkRightEyeMorphIndex"
void FUN_1400240b0();   // creates the GameSettingCollection singleton on first use
void FUN_142bb6ee0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the GameSetting "uFGBlinkRightEyeMorphIndex": registers it with the GameSettingCollection.
// src: STRING "uFGBlinkRightEyeMorphIndex" (the key of the setting at DAT_143733408)
void InitGameSetting_uFGBlinkRightEyeMorphIndex()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(&DAT_143733408);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bb6ee0);
}
}   // namespace f4m_142a53160

// @f4 0x142a531c0
namespace f4m_142a531c0 {
extern float DAT_1459de7b4;
extern float DAT_1459de7e0;
extern float DAT_1459de7e4;
extern float DAT_1459de7e8;

void FUN_142a531c0()
{
	DAT_1459de7e0 = DAT_1459de7b4;
	DAT_1459de7e4 = DAT_1459de7b4;
	DAT_1459de7e8 = DAT_1459de7b4;
}
}   // namespace f4m_142a531c0

// @f4 0x142a531f0
namespace f4m_142a531f0 {
extern float DAT_143733044;
extern float DAT_1459de7d0;
extern float DAT_1459de7d4;
extern float DAT_1459de7d8;

void FUN_142a531f0()
{
	DAT_1459de7d0 = DAT_143733044;
	DAT_1459de7d4 = DAT_143733044;
	DAT_1459de7d8 = DAT_143733044;
}
}   // namespace f4m_142a531f0

// @f4 0x142a53220
namespace f4m_142a53220 {
extern uint8_t DAT_142bb6f20;
void* FUN_142936bcc(void*);

void* FUN_142a53220(void) {
    return FUN_142936bcc(&DAT_142bb6f20);
}
}   // namespace f4m_142a53220

// @f4 0x142a53230
namespace f4m_142a53230 {
extern uint8_t DAT_142bb6f30;
void* FUN_142936bcc(void*);

void* FUN_142a53230(void) {
    return FUN_142936bcc(&DAT_142bb6f30);
}
}   // namespace f4m_142a53230

// @f4 0x142a53240
namespace f4m_142a53240 {
extern unsigned char DAT_1459de800[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a53240()
{
	FUN_1414a5bf0(DAT_1459de800, 0);
}
}   // namespace f4m_142a53240

// @f4 0x142a53250
namespace f4m_142a53250 {
extern uint8_t DAT_142bb6f40;
void* FUN_142936bcc(void*);

void* FUN_142a53250(void) {
    return FUN_142936bcc(&DAT_142bb6f40);
}
}   // namespace f4m_142a53250

// @f4 0x142a53260
namespace f4m_142a53260 {
extern uint8_t DAT_142bb6f50;
void* FUN_142936bcc(void*);

void* FUN_142a53260(void) {
    return FUN_142936bcc(&DAT_142bb6f50);
}
}   // namespace f4m_142a53260

// @f4 0x142a53270
namespace f4m_142a53270 {
extern uint8_t DAT_142bb6f60;
void* FUN_142936bcc(void*);

void* FUN_142a53270(void) {
    return FUN_142936bcc(&DAT_142bb6f60);
}
}   // namespace f4m_142a53270

// @f4 0x142a53280
namespace f4m_142a53280 {
// src: reasoned name

extern unsigned char DAT_1459de818[];
void* FUN_141b6f0e0(void*, void*);

void* FUN_142a53280()
{
    return FUN_141b6f0e0(DAT_1459de818, ".fg");
}
}   // namespace f4m_142a53280

// @f4 0x142a532a0
namespace f4m_142a532a0 {
extern unsigned char DAT_1459de808[];
void FUN_141b6f0e0(void*, const char*);

void FUN_142a532a0()
{
    FUN_141b6f0e0(DAT_1459de808, ".tri");
}
}   // namespace f4m_142a532a0

// @f4 0x142a532c0
namespace f4m_142a532c0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bb6f70();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a532c0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bb6f70);
}
}   // namespace f4m_142a532c0

// @f4 0x142a532f0
namespace f4m_142a532f0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_142a532f0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a532f0

// @f4 0x142a53300
namespace f4m_142a53300 {
extern uint8_t DAT_142bb6fd0;
void* FUN_142936bcc(void*);

void* FUN_142a53300(void) {
    return FUN_142936bcc(&DAT_142bb6fd0);
}
}   // namespace f4m_142a53300

// @f4 0x142a53310
namespace f4m_142a53310 {
extern uint8_t DAT_142bb6fe0;
void* FUN_142936bcc(void*);

void* FUN_142a53310(void) {
    return FUN_142936bcc(&DAT_142bb6fe0);
}
}   // namespace f4m_142a53310

// @f4 0x142a53320
namespace f4m_142a53320 {
extern uint8_t DAT_142bb6ff0;
void* FUN_142936bcc(void*);

void* FUN_142a53320(void) {
    return FUN_142936bcc(&DAT_142bb6ff0);
}
}   // namespace f4m_142a53320

// @f4 0x142a53330
namespace f4m_142a53330 {
extern uint8_t DAT_142bb7000;
void* FUN_142936bcc(void*);

void* FUN_142a53330(void) {
    return FUN_142936bcc(&DAT_142bb7000);
}
}   // namespace f4m_142a53330

// @f4 0x142a53340
namespace f4m_142a53340 {
extern uint8_t DAT_142bb7010;
void* FUN_142936bcc(void*);

void* FUN_142a53340(void) {
    return FUN_142936bcc(&DAT_142bb7010);
}
}   // namespace f4m_142a53340

// @f4 0x142a53350
namespace f4m_142a53350 {
extern uint8_t DAT_142bb7020;
void* FUN_142936bcc(void*);

void* FUN_142a53350(void) {
    return FUN_142936bcc(&DAT_142bb7020);
}
}   // namespace f4m_142a53350

// @f4 0x142a53360
namespace f4m_142a53360 {
extern uint8_t DAT_142bb7030;
void* FUN_142936bcc(void*);

void* FUN_142a53360(void) {
    return FUN_142936bcc(&DAT_142bb7030);
}
}   // namespace f4m_142a53360

// @f4 0x142a53370
namespace f4m_142a53370 {
extern uint8_t DAT_142bb7040;
void* FUN_142936bcc(void*);

void* FUN_142a53370(void) {
    return FUN_142936bcc(&DAT_142bb7040);
}
}   // namespace f4m_142a53370

// @f4 0x142a53380
namespace f4m_142a53380 {
extern __declspec(thread) uint32_t DAT_146a8c9c0; // per-thread memory context id

class StaticObjectRegistry
{
public:
    virtual ~StaticObjectRegistry();
    virtual void Register(void* object);
};

extern StaticObjectRegistry* DAT_145edb528;
extern char DAT_143733db0[];

void FUN_140024120();
void FUN_142bb7050();
int FUN_142936bcc(void (*function)());

// Static initializer: registers a global object under memory context 0x63, then schedules its exit-time cleanup.
void FUN_142a53380()
{
    uint32_t savedContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Register(DAT_143733db0);
    DAT_146a8c9c0 = savedContext;
    FUN_142936bcc(FUN_142bb7050);
}
}   // namespace f4m_142a53380

// @f4 0x142a533e0
namespace f4m_142a533e0 {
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
extern Setting DAT_143733cf0;   // INISetting "bDisableCustomFaceGeneration:General"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bb7090();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDisableCustomFaceGeneration:General": registers it with the INISettingCollection.
// src: STRING "bDisableCustomFaceGeneration:General" (the key of the setting at DAT_143733cf0)
void InitINISetting_bDisableCustomFaceGeneration_General()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143733cf0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bb7090);
}
}   // namespace f4m_142a533e0

// @f4 0x142a53440
namespace f4m_142a53440 {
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
extern Setting DAT_143733d68;   // INISetting "bLoadBackgroundFaceGen:BackgroundLoad"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bb70d0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bLoadBackgroundFaceGen:BackgroundLoad": registers it with the INISettingCollection.
// src: STRING "bLoadBackgroundFaceGen:BackgroundLoad" (the key of the setting at DAT_143733d68)
void InitINISetting_bLoadBackgroundFaceGen_BackgroundLoad()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143733d68);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bb70d0);
}
}   // namespace f4m_142a53440

// @f4 0x142a534a0
namespace f4m_142a534a0 {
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
extern Setting DAT_143733d98;   // INISetting "bUseCustomizationMorphs:FaceGen"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bb7110();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseCustomizationMorphs:FaceGen": registers it with the INISettingCollection.
// src: STRING "bUseCustomizationMorphs:FaceGen" (the key of the setting at DAT_143733d98)
void InitINISetting_bUseCustomizationMorphs_FaceGen()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143733d98);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bb7110);
}
}   // namespace f4m_142a534a0

// @f4 0x142a53500
namespace f4m_142a53500 {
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
extern Setting DAT_143733d50;   // INISetting "bUseEyeEnvMapping:General"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bb7150();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseEyeEnvMapping:General": registers it with the INISettingCollection.
// src: STRING "bUseEyeEnvMapping:General" (the key of the setting at DAT_143733d50)
void InitINISetting_bUseEyeEnvMapping_General()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143733d50);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bb7150);
}
}   // namespace f4m_142a53500

// @f4 0x142a53560
namespace f4m_142a53560 {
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
extern Setting DAT_143733cd8;   // INISetting "bUseFaceGenPreprocessedHeads:General"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bb7190();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseFaceGenPreprocessedHeads:General": registers it with the INISettingCollection.
// src: STRING "bUseFaceGenPreprocessedHeads:General" (the key of the setting at DAT_143733cd8)
void InitINISetting_bUseFaceGenPreprocessedHeads_General()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143733cd8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bb7190);
}
}   // namespace f4m_142a53560

// @f4 0x142a535c0
namespace f4m_142a535c0 {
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
extern Setting DAT_143733d38;   // INISetting "bUseMultiThreadedFaceGen:BackgroundLoad"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bb71d0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseMultiThreadedFaceGen:BackgroundLoad": registers it with the INISettingCollection.
// src: STRING "bUseMultiThreadedFaceGen:BackgroundLoad" (the key of the setting at DAT_143733d38)
void InitINISetting_bUseMultiThreadedFaceGen_BackgroundLoad()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143733d38);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bb71d0);
}
}   // namespace f4m_142a535c0

// @f4 0x142a53620
namespace f4m_142a53620 {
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
extern Setting DAT_143733d80;   // INISetting "bUseRaceMorph:FaceGen"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bb7210();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseRaceMorph:FaceGen": registers it with the INISettingCollection.
// src: STRING "bUseRaceMorph:FaceGen" (the key of the setting at DAT_143733d80)
void InitINISetting_bUseRaceMorph_FaceGen()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143733d80);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bb7210);
}
}   // namespace f4m_142a53620

// @f4 0x142a53760
namespace f4m_142a53760 {
struct Registration;
struct Registry
{
    virtual void Clear();
    virtual void Register(Registration* entry);
};

extern Registry* DAT_145edb528;
extern Registration DAT_143733dc8;
extern __declspec(thread) int32_t DAT_146a8c9c0;

void FUN_140024120();
void FUN_142bb72d0();
void FUN_142936bcc(void (*cleanup)());

void FUN_142a53760()
{
    const int32_t previousContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Register(&DAT_143733dc8);
    DAT_146a8c9c0 = previousContext;
    FUN_142936bcc(FUN_142bb72d0);
}
}   // namespace f4m_142a53760

// @f4 0x142a537c0
namespace f4m_142a537c0 {
extern float DAT_145a00e38;
extern float DAT_142c494e8;
extern float DAT_145a00e44;

void FUN_142a537c0()
{
	DAT_145a00e44 = DAT_142c494e8 * DAT_145a00e38;
}
}   // namespace f4m_142a537c0

// @f4 0x142a537e0
namespace f4m_142a537e0 {
extern float DAT_143733cd0;
extern float DAT_145a00e38;

void FUN_142a537e0()
{
    DAT_145a00e38 = DAT_143733cd0;
}
}   // namespace f4m_142a537e0

// @f4 0x142a53800
namespace f4m_142a53800 {
extern unsigned char DAT_145a00e30[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a53800()
{
	FUN_1414a5bf0(DAT_145a00e30, 0);
}
}   // namespace f4m_142a53800

// @f4 0x142a53810
namespace f4m_142a53810 {
extern unsigned char DAT_143733e68;
void FUN_142936bcc(void (*)());
void FUN_142bb7310();

void FUN_142a53810()
{
    DAT_143733e68 = (DAT_143733e68 & 0xea) | 0x2a;
    FUN_142936bcc(FUN_142bb7310);
}
}   // namespace f4m_142a53810

// @f4 0x142a53830
namespace f4m_142a53830 {
extern uint8_t DAT_142bb7320;
void* FUN_142936bcc(void*);

void* FUN_142a53830(void) {
    return FUN_142936bcc(&DAT_142bb7320);
}
}   // namespace f4m_142a53830

// @f4 0x142a53960
namespace f4m_142a53960 {
extern float DAT_143733e0c;
extern float DAT_145a00e4c;

float FUN_142a53960()
{
    DAT_145a00e4c = 1.0f / DAT_143733e0c;
    return 1.0f / DAT_143733e0c;
}
}   // namespace f4m_142a53960

// @f4 0x142a53980
namespace f4m_142a53980 {
extern float DAT_145a00e44;
extern float DAT_145a00e48;

void FUN_142a53980()
{
    DAT_145a00e48 = DAT_145a00e44;
}
}   // namespace f4m_142a53980

// @f4 0x142a539a0
namespace f4m_142a539a0 {
extern float DAT_145a00e44;
extern float DAT_145a00e50;

void FUN_142a539a0()
{
    DAT_145a00e50 = DAT_145a00e44;
}
}   // namespace f4m_142a539a0

// @f4 0x142a539c0
namespace f4m_142a539c0 {
extern float DAT_145a00e38;
extern float DAT_145a00e3c;

void FUN_142a539c0()
{
    DAT_145a00e3c = DAT_145a00e38;
}
}   // namespace f4m_142a539c0

// @f4 0x142a539e0
namespace f4m_142a539e0 {
extern float DAT_145a00e38;
extern float DAT_145a00e40;

void FUN_142a539e0()
{
    DAT_145a00e40 = DAT_145a00e38;
}
}   // namespace f4m_142a539e0

// @f4 0x142a53a00
namespace f4m_142a53a00 {
extern float DAT_145a00e4c;
extern float DAT_145a00e70;
extern float DAT_145a00e74;
extern float DAT_145a00e78;

void FUN_142a53a00()
{
	DAT_145a00e70 = DAT_145a00e4c;
	DAT_145a00e74 = DAT_145a00e4c;
	DAT_145a00e78 = DAT_145a00e4c;
}
}   // namespace f4m_142a53a00

// @f4 0x142a53a30
namespace f4m_142a53a30 {
extern float DAT_143733e0c;
extern float DAT_145a00e60;
extern float DAT_145a00e64;
extern float DAT_145a00e68;

void FUN_142a53a30()
{
	DAT_145a00e60 = DAT_143733e0c;
	DAT_145a00e64 = DAT_143733e0c;
	DAT_145a00e68 = DAT_143733e0c;
}
}   // namespace f4m_142a53a30

// @f4 0x142a53a60
namespace f4m_142a53a60 {
extern uint8_t DAT_142bb7400;
void* FUN_142936bcc(void*);

void* FUN_142a53a60(void) {
    return FUN_142936bcc(&DAT_142bb7400);
}
}   // namespace f4m_142a53a60

// @f4 0x142a53a70
namespace f4m_142a53a70 {
extern uint8_t DAT_142bb7410;
void* FUN_142936bcc(void*);

void* FUN_142a53a70(void) {
    return FUN_142936bcc(&DAT_142bb7410);
}
}   // namespace f4m_142a53a70

// @f4 0x142a53a80
namespace f4m_142a53a80 {
extern uint8_t DAT_142bb7420;
void* FUN_142936bcc(void*);

void* FUN_142a53a80(void) {
    return FUN_142936bcc(&DAT_142bb7420);
}
}   // namespace f4m_142a53a80

// @f4 0x142a53a90
namespace f4m_142a53a90 {
// src: reasoned name

extern unsigned char DAT_145a00e90[];
extern unsigned char DAT_145c08e90[];
void* FUN_141ba6400(void*, void*, void*);

void* FUN_142a53a90()
{
    return FUN_141ba6400(DAT_145a00e90, "BSFaceGenModelExtraData", DAT_145c08e90);
}
}   // namespace f4m_142a53a90

// @f4 0x142a53ab0
namespace f4m_142a53ab0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb7430();
extern uint64_t DAT_145a00ea0;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a53ab0() {
    FUN_141b41ca0(&DAT_145a00ea0);
    FUN_142936bcc(DAT_142bb7430);
}
}   // namespace f4m_142a53ab0

// @f4 0x142a53b20
namespace f4m_142a53b20 {
struct FacialControl {
    const char* internedName;
    bool enabled;
};

extern FacialControl DAT_145a00f00[54];
extern void FUN_141b41d40(const char** slot, const char* name);
extern int FUN_142936bcc(void (*cleanup)());
extern void FUN_142bb7490();

static inline void InitializeControl(FacialControl& control, const char* name, bool enabled)
{
    FUN_141b41d40(&control.internedName, name);
    control.enabled = enabled;
}

// src: facial animation channel names and the registered array cleanup.
int FUN_142a53b20()
{
    InitializeControl(DAT_145a00f00[0], "BrowSqueeze", true);
    InitializeControl(DAT_145a00f00[1], "JawFwd", false);
    InitializeControl(DAT_145a00f00[2], "JawOpen", false);
    InitializeControl(DAT_145a00f00[3], "LBrowOutUp", true);
    InitializeControl(DAT_145a00f00[4], "LCheekUp", false);
    InitializeControl(DAT_145a00f00[5], "LFrown", false);
    InitializeControl(DAT_145a00f00[6], "LJaw", false);
    InitializeControl(DAT_145a00f00[7], "LLipCornerIn", false);
    InitializeControl(DAT_145a00f00[8], "LLipCornerOut", false);
    InitializeControl(DAT_145a00f00[9], "LLwrLidDn", true);
    InitializeControl(DAT_145a00f00[10], "LLwrLidUp", true);
    InitializeControl(DAT_145a00f00[11], "LLwrLipDn", false);
    InitializeControl(DAT_145a00f00[12], "LLwrLipUp", false);
    InitializeControl(DAT_145a00f00[13], "LMidBrowDn", true);
    InitializeControl(DAT_145a00f00[14], "LMidBrowUp", true);
    InitializeControl(DAT_145a00f00[15], "LNoseUp", false);
    InitializeControl(DAT_145a00f00[16], "LOutBrowDn", true);
    InitializeControl(DAT_145a00f00[17], "LSmile", false);
    InitializeControl(DAT_145a00f00[18], "LUprLidDn", true);
    InitializeControl(DAT_145a00f00[19], "LUprLidUp", true);
    InitializeControl(DAT_145a00f00[20], "LUprLipDn", false);
    InitializeControl(DAT_145a00f00[21], "LUprLipUp", false);
    InitializeControl(DAT_145a00f00[22], "LwrLipFunnel", false);
    InitializeControl(DAT_145a00f00[23], "LwrLipRollIn", false);
    InitializeControl(DAT_145a00f00[24], "LwrLipRollOut", false);
    InitializeControl(DAT_145a00f00[25], "Pucker", false);
    InitializeControl(DAT_145a00f00[26], "RBrowOutUp", true);
    InitializeControl(DAT_145a00f00[27], "RCheekUp", false);
    InitializeControl(DAT_145a00f00[28], "RFrown", false);
    InitializeControl(DAT_145a00f00[29], "RJaw", false);
    InitializeControl(DAT_145a00f00[30], "RLipCornerIn", false);
    InitializeControl(DAT_145a00f00[31], "RLipCornerOut", false);
    InitializeControl(DAT_145a00f00[32], "RLwrLidDn", true);
    InitializeControl(DAT_145a00f00[33], "RLwrLidUp", true);
    InitializeControl(DAT_145a00f00[34], "RLwrLipDn", false);
    InitializeControl(DAT_145a00f00[35], "RLwrLipUp", false);
    InitializeControl(DAT_145a00f00[36], "RMidBrowDn", true);
    InitializeControl(DAT_145a00f00[37], "RMidBrowUp", true);
    InitializeControl(DAT_145a00f00[38], "RNoseUp", false);
    InitializeControl(DAT_145a00f00[39], "ROutBrowDn", true);
    InitializeControl(DAT_145a00f00[40], "RSmile", false);
    InitializeControl(DAT_145a00f00[41], "RUprLidDn", true);
    InitializeControl(DAT_145a00f00[42], "RUprLidUp", true);
    InitializeControl(DAT_145a00f00[43], "RUprLipDn", false);
    InitializeControl(DAT_145a00f00[44], "RUprLipUp", false);
    InitializeControl(DAT_145a00f00[45], "StickyLips", false);
    InitializeControl(DAT_145a00f00[46], "UprLipFunnel", false);
    InitializeControl(DAT_145a00f00[47], "UprLipRollIn", false);
    InitializeControl(DAT_145a00f00[48], "UprLipRollOut", false);
    InitializeControl(DAT_145a00f00[49], "Tongue", false);
    InitializeControl(DAT_145a00f00[50], "LookUp", false);
    InitializeControl(DAT_145a00f00[51], "LookDown", false);
    InitializeControl(DAT_145a00f00[52], "LookLeft", false);
    InitializeControl(DAT_145a00f00[53], "LookRight", false);
    return FUN_142936bcc(FUN_142bb7490);
}
}   // namespace f4m_142a53b20
