// src/f4staging/f4blk_1429b0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1429b2010
namespace f4m_1429b2010 {
class BSFixedString;

extern BSFixedString DAT_1458d5478;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a8b0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b2010()
{
    FUN_141b41d40(&DAT_1458d5478, "P-WS-Input");
    FUN_142936bcc(FUN_142b5a8b0);
}
}   // namespace f4m_1429b2010

// @f4 0x1429b2040
namespace f4m_1429b2040 {
class BSFixedString;

extern BSFixedString DAT_1458d5480;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a8c0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b2040()
{
    FUN_141b41d40(&DAT_1458d5480, "P-WS-Output");
    FUN_142936bcc(FUN_142b5a8c0);
}
}   // namespace f4m_1429b2040

// @f4 0x1429b2070
namespace f4m_1429b2070 {
class BSFixedString;

extern BSFixedString DAT_1458d5470;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a8d0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b2070()
{
    FUN_141b41d40(&DAT_1458d5470, "P-WS-Snap");
    FUN_142936bcc(FUN_142b5a8d0);
}
}   // namespace f4m_1429b2070

// @f4 0x1429b20a0
namespace f4m_1429b20a0 {
class BSFixedString;

extern BSFixedString DAT_1458d5050;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a8e0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b20a0()
{
    FUN_141b41d40(&DAT_1458d5050, "iIsPlayer");
    FUN_142936bcc(FUN_142b5a8e0);
}
}   // namespace f4m_1429b20a0

// @f4 0x1429b20d0
namespace f4m_1429b20d0 {
extern "C" float DAT_1458d4e40;
extern "C" float DAT_1458d54c0;
extern "C" float DAT_1458d54c4;
extern "C" float DAT_1458d54c8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429b20d0()
{
    float v = DAT_1458d4e40;
    DAT_1458d54c0 = v;
    DAT_1458d54c4 = v;
    DAT_1458d54c8 = v;
}
}   // namespace f4m_1429b20d0

// @f4 0x1429b2100
namespace f4m_1429b2100 {
extern "C" float DAT_1436d9b14;
extern "C" float DAT_1458d54b0;
extern "C" float DAT_1458d54b4;
extern "C" float DAT_1458d54b8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429b2100()
{
    float v = DAT_1436d9b14;
    DAT_1458d54b0 = v;
    DAT_1458d54b4 = v;
    DAT_1458d54b8 = v;
}
}   // namespace f4m_1429b2100

// @f4 0x1429b2130
namespace f4m_1429b2130 {
extern uint8_t DAT_142b5a8f0;
void* FUN_142936bcc(void*);

void* FUN_1429b2130(void) {
    return FUN_142936bcc(&DAT_142b5a8f0);
}
}   // namespace f4m_1429b2130

// @f4 0x1429b2140
namespace f4m_1429b2140 {
extern uint8_t DAT_142b5a900;
void* FUN_142936bcc(void*);

void* FUN_1429b2140(void) {
    return FUN_142936bcc(&DAT_142b5a900);
}
}   // namespace f4m_1429b2140

// @f4 0x1429b2150
namespace f4m_1429b2150 {
extern uint8_t DAT_142b5a910;
void* FUN_142936bcc(void*);

void* FUN_1429b2150(void) {
    return FUN_142936bcc(&DAT_142b5a910);
}
}   // namespace f4m_1429b2150

// @f4 0x1429b2160
namespace f4m_1429b2160 {
extern uint8_t DAT_142b5a920;
void* FUN_142936bcc(void*);

void* FUN_1429b2160(void) {
    return FUN_142936bcc(&DAT_142b5a920);
}
}   // namespace f4m_1429b2160

// @f4 0x1429b2170
namespace f4m_1429b2170 {
extern int DAT_1458d5564;

void FUN_1429b2170()
{
    DAT_1458d5564 = 0;
}
}   // namespace f4m_1429b2170

// @f4 0x1429b2180
namespace f4m_1429b2180 {
extern unsigned char DAT_1458d5558[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429b2180()
{
	FUN_1414a5bf0(DAT_1458d5558, 0);
}
}   // namespace f4m_1429b2180

// @f4 0x1429b2250
namespace f4m_1429b2250 {
extern __declspec(thread) uint32_t DAT_146a8c9c0; // the calling thread's current memory context

struct RegisteredItem;

struct Registry
{
    virtual void Unk00();
    virtual void Register(RegisteredItem* item);
};

extern Registry*      DAT_145edb528;
extern RegisteredItem DAT_1436d9b70;

void FUN_140024120();
void FUN_142b5a9b0();                   // exit-time clean-up for this initialiser
int  FUN_142936bcc(void (*function)()); // atexit

// Start-up initialiser: registers a static item under memory context 0x63 and schedules its clean-up.
void FUN_1429b2250()
{
    uint32_t previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Register(&DAT_1436d9b70);
    DAT_146a8c9c0 = previous;
    FUN_142936bcc(FUN_142b5a9b0);
}
}   // namespace f4m_1429b2250

// @f4 0x1429b22b0
namespace f4m_1429b22b0 {
extern float DAT_1436d9b64;
extern float DAT_1458d5550;

float FUN_1429b22b0()
{
    DAT_1458d5550 = 1.0f / DAT_1436d9b64;
    return 1.0f / DAT_1436d9b64;
}
}   // namespace f4m_1429b22b0

// @f4 0x1429b2330
namespace f4m_1429b2330 {
extern "C" float DAT_1458d5550;
extern "C" float DAT_1458d5580;
extern "C" float DAT_1458d5584;
extern "C" float DAT_1458d5588;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429b2330()
{
    float v = DAT_1458d5550;
    DAT_1458d5580 = v;
    DAT_1458d5584 = v;
    DAT_1458d5588 = v;
}
}   // namespace f4m_1429b2330

// @f4 0x1429b2360
namespace f4m_1429b2360 {
extern "C" float DAT_1436d9b64;
extern "C" float DAT_1458d5570;
extern "C" float DAT_1458d5574;
extern "C" float DAT_1458d5578;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429b2360()
{
    float v = DAT_1436d9b64;
    DAT_1458d5570 = v;
    DAT_1458d5574 = v;
    DAT_1458d5578 = v;
}
}   // namespace f4m_1429b2360

// @f4 0x1429b2390
namespace f4m_1429b2390 {
class BSHandleRefObject;

struct HandleEntry
{
    BSHandleRefObject* object;
    uint64_t unk08;
};

extern HandleEntry DAT_1438cd038[0x200000];

void FUN_142b5aa30();
int FUN_142936bcc(void (*func)());

// Clears the object pointer of every handle entry and schedules the table's release at exit.
void FUN_1429b2390()
{
    int remaining = 0x1fffff;
    HandleEntry* entry = DAT_1438cd038;
    do
    {
        entry->object = 0;
        ++entry;
    } while (--remaining >= 0);
    FUN_142936bcc(FUN_142b5aa30);
}
}   // namespace f4m_1429b2390

// @f4 0x1429b23c0
namespace f4m_1429b23c0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429b23c0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429b23c0

// @f4 0x1429b23d0
namespace f4m_1429b23d0 {
extern uint8_t DAT_142b5aa90;
void* FUN_142936bcc(void*);

void* FUN_1429b23d0(void) {
    return FUN_142936bcc(&DAT_142b5aa90);
}
}   // namespace f4m_1429b23d0

// @f4 0x1429b23e0
namespace f4m_1429b23e0 {
extern uint8_t DAT_142b5aaa0;
void* FUN_142936bcc(void*);

void* FUN_1429b23e0(void) {
    return FUN_142936bcc(&DAT_142b5aaa0);
}
}   // namespace f4m_1429b23e0

// @f4 0x1429b23f0
namespace f4m_1429b23f0 {
extern unsigned char DAT_1458d5590[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429b23f0()
{
	FUN_1414a5bf0(DAT_1458d5590, 0);
}
}   // namespace f4m_1429b23f0

// @f4 0x1429b2400
namespace f4m_1429b2400 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_1402d1b70(void* object, const char* name, uint8_t count, void* data);
int FUN_142936bcc(void* destructor);

extern unsigned char DAT_1458d55d0[];
extern unsigned char DAT_142c5f2e8[];
extern unsigned char DAT_142b5aab0[];

void FUN_1429b2400()
{
    FUN_1402d1b70(DAT_1458d55d0, "ActionJetpack_DO", 6, DAT_142c5f2e8);
    FUN_142936bcc(DAT_142b5aab0);
}
}   // namespace f4m_1429b2400

// @f4 0x1429b2440
namespace f4m_1429b2440 {
extern unsigned char DAT_1458d5608[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5aac0();

void FUN_1429b2440()
{
    FUN_1402d1b70(DAT_1458d5608, "ActionPostJetpack_DO", 6, "The action to get called after the actor's jumpjets cut out but they are still rising upwards");
    FUN_142936bcc(FUN_142b5aac0);
}
}   // namespace f4m_1429b2440

// @f4 0x1429b2480
namespace f4m_1429b2480 {
extern unsigned char DAT_1458d5598[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5aad0();

void FUN_1429b2480()
{
    FUN_1402d1b70(DAT_1458d5598, "JetpackThrustSound_DO", 0x84, "Sound played when the power armor jetpack is being fired");
    FUN_142936bcc(FUN_142b5aad0);
}
}   // namespace f4m_1429b2480

// @f4 0x1429b27d0
namespace f4m_1429b27d0 {
void DAT_142b5acb0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436da0e8 is statically initialised with the LipSynchAnimDB::LipAudioInterface vtable)
// Registers the exit-time destructor of that LipSynchAnimDB::LipAudioInterface object.
int RegisterExitDestructor_LipSynchAnimDB_LipAudioInterface()
{
    return FUN_142936bcc(DAT_142b5acb0);
}
}   // namespace f4m_1429b27d0

// @f4 0x1429b27e0
namespace f4m_1429b27e0 {
extern unsigned char DAT_1458dbb80[];
extern void* DAT_1436d9f40;
void FUN_141b6f0e0(void*, void*);

void FUN_1429b27e0()
{
    FUN_141b6f0e0(DAT_1458dbb80, DAT_1436d9f40);
}
}   // namespace f4m_1429b27e0

// @f4 0x1429b2800
namespace f4m_1429b2800 {
extern unsigned char DAT_1458dbba0[];
extern void* DAT_1436d9f50;
void FUN_141b6f0e0(void*, void*);

void FUN_1429b2800()
{
    FUN_141b6f0e0(DAT_1458dbba0, DAT_1436d9f50);
}
}   // namespace f4m_1429b2800

// @f4 0x1429b2820
namespace f4m_1429b2820 {
extern unsigned char DAT_1458dbb90[];
extern void* DAT_1436d9f48;
void FUN_141b6f0e0(void*, void*);

void FUN_1429b2820()
{
    FUN_141b6f0e0(DAT_1458dbb90, DAT_1436d9f48);
}
}   // namespace f4m_1429b2820

// @f4 0x1429b2840
namespace f4m_1429b2840 {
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
extern Setting DAT_1436da0d0;   // INISetting "bEnableLipLookup"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b5acc0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bEnableLipLookup": registers it with the INISettingCollection.
// src: STRING "bEnableLipLookup" (the key of the setting at DAT_1436da0d0)
void InitINISetting_bEnableLipLookup()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436da0d0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b5acc0);
}
}   // namespace f4m_1429b2840

// @f4 0x1429b28a0
namespace f4m_1429b28a0 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436da088;
void DestroyINISetting_fDialogueHeadPitchExaggeration_Audio();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fDialogueHeadPitchExaggeration:Audio"
void InitINISetting_fDialogueHeadPitchExaggeration_Audio()
{
    INISettingCollection::Register(&DAT_1436da088, 2.0f);
    FUN_142936bcc(DestroyINISetting_fDialogueHeadPitchExaggeration_Audio);
}
}   // namespace f4m_1429b28a0

// @f4 0x1429b2980
namespace f4m_1429b2980 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436da0b8;
void DestroyINISetting_fDialogueHeadYawExaggeration_Audio();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fDialogueHeadYawExaggeration:Audio"
void InitINISetting_fDialogueHeadYawExaggeration_Audio()
{
    INISettingCollection::Register(&DAT_1436da0b8, 2.0f);
    FUN_142936bcc(DestroyINISetting_fDialogueHeadYawExaggeration_Audio);
}
}   // namespace f4m_1429b2980

// @f4 0x1429b29f0
namespace f4m_1429b29f0 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436da070;
void DestroyINISetting_fDialogueLookingExaggeration_Audio();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fDialogueLookingExaggeration:Audio"
void InitINISetting_fDialogueLookingExaggeration_Audio()
{
    INISettingCollection::Register(&DAT_1436da070, 0.0f);
    FUN_142936bcc(DestroyINISetting_fDialogueLookingExaggeration_Audio);
}
}   // namespace f4m_1429b29f0

// @f4 0x1429b2b40
namespace f4m_1429b2b40 {
float FUN_142936d92(float, float, uint64_t, uint64_t);

extern float DAT_142c5fdb4;
extern float DAT_142c4b1a0;
extern float DAT_1458de3d8;
extern float DAT_1458de3dc;
extern float DAT_1458de3e0;

float FUN_1429b2b40(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const float value1 = DAT_142c5fdb4;
    const float value2 = DAT_142c4b1a0;
    const float value3 = FUN_142936d92(value2, value1, arg3, arg4);
    DAT_1458de3d8 = value3;
    DAT_1458de3dc = value3;
    DAT_1458de3e0 = value3;
    return value3;
}
}   // namespace f4m_1429b2b40

// @f4 0x1429b2b80
namespace f4m_1429b2b80 {
extern float DAT_1458de3b8;
extern float DAT_142c494e8;
extern float DAT_1458de3c4;

void FUN_1429b2b80()
{
	DAT_1458de3c4 = DAT_142c494e8 * DAT_1458de3b8;
}
}   // namespace f4m_1429b2b80

// @f4 0x1429b2ba0
namespace f4m_1429b2ba0 {
extern float DAT_1436da588;
extern float DAT_1458de3b8;

void FUN_1429b2ba0()
{
    DAT_1458de3b8 = DAT_1436da588;
}
}   // namespace f4m_1429b2ba0

// @f4 0x1429b2bc0
namespace f4m_1429b2bc0 {
extern unsigned char DAT_1458de3b0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429b2bc0()
{
	FUN_1414a5bf0(DAT_1458de3b0, 0);
}
}   // namespace f4m_1429b2bc0

// @f4 0x1429b2c30
namespace f4m_1429b2c30 {
extern float DAT_1436da5bc;
extern float DAT_1458de3cc;

float FUN_1429b2c30()
{
    DAT_1458de3cc = 1.0f / DAT_1436da5bc;
    return 1.0f / DAT_1436da5bc;
}
}   // namespace f4m_1429b2c30

// @f4 0x1429b2c50
namespace f4m_1429b2c50 {
extern float DAT_1436da5c8;
extern float DAT_1458de3d0;

void FUN_1429b2c50()
{
    DAT_1458de3d0 = DAT_1436da5c8;
}
}   // namespace f4m_1429b2c50

// @f4 0x1429b2ce0
namespace f4m_1429b2ce0 {
extern float DAT_1458de3c4;
extern float DAT_1458de3c8;

void FUN_1429b2ce0()
{
    DAT_1458de3c8 = DAT_1458de3c4;
}
}   // namespace f4m_1429b2ce0

// @f4 0x1429b2d00
namespace f4m_1429b2d00 {
extern float DAT_1458de3b8;
extern float DAT_1458de3bc;

void FUN_1429b2d00()
{
    DAT_1458de3bc = DAT_1458de3b8;
}
}   // namespace f4m_1429b2d00

// @f4 0x1429b2d20
namespace f4m_1429b2d20 {
extern float DAT_1458de3b8;
extern float DAT_1458de3c0;

void FUN_1429b2d20()
{
    DAT_1458de3c0 = DAT_1458de3b8;
}
}   // namespace f4m_1429b2d20

// @f4 0x1429b2da0
namespace f4m_1429b2da0 {
extern "C" float DAT_1458de3cc;
extern "C" float DAT_1458de400;
extern "C" float DAT_1458de404;
extern "C" float DAT_1458de408;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429b2da0()
{
    float v = DAT_1458de3cc;
    DAT_1458de400 = v;
    DAT_1458de404 = v;
    DAT_1458de408 = v;
}
}   // namespace f4m_1429b2da0

// @f4 0x1429b2dd0
namespace f4m_1429b2dd0 {
extern "C" float DAT_1436da5bc;
extern "C" float DAT_1458de3f0;
extern "C" float DAT_1458de3f4;
extern "C" float DAT_1458de3f8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429b2dd0()
{
    float v = DAT_1436da5bc;
    DAT_1458de3f0 = v;
    DAT_1458de3f4 = v;
    DAT_1458de3f8 = v;
}
}   // namespace f4m_1429b2dd0

// @f4 0x1429b2e00
namespace f4m_1429b2e00 {
extern uint8_t DAT_142b5af70;
void* FUN_142936bcc(void*);

void* FUN_1429b2e00(void) {
    return FUN_142936bcc(&DAT_142b5af70);
}
}   // namespace f4m_1429b2e00

// @f4 0x1429b2e10
namespace f4m_1429b2e10 {
extern uint8_t DAT_142b5af80;
void* FUN_142936bcc(void*);

void* FUN_1429b2e10(void) {
    return FUN_142936bcc(&DAT_142b5af80);
}
}   // namespace f4m_1429b2e10

// @f4 0x1429b2e20
namespace f4m_1429b2e20 {
extern unsigned char DAT_1458de828[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429b2e20()
{
	FUN_1414a5bf0(DAT_1458de828, 0);
}
}   // namespace f4m_1429b2e20

// @f4 0x1429b2e30
namespace f4m_1429b2e30 {
extern unsigned char DAT_1458de838[];
extern unsigned char DAT_1458de848[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b5af90();

void FUN_1429b2e30()
{
    FUN_141b10fd0(DAT_1458de838);
    FUN_141b10d00(DAT_1458de848);
    FUN_142936bcc(FUN_142b5af90);
}
}   // namespace f4m_1429b2e30

// @f4 0x1429b2e60
namespace f4m_1429b2e60 {
extern float DAT_1436da6d8;
extern float DAT_1458de830;

float FUN_1429b2e60()
{
    DAT_1458de830 = 1.0f / DAT_1436da6d8;
    return 1.0f / DAT_1436da6d8;
}
}   // namespace f4m_1429b2e60

// @f4 0x1429b2e80
namespace f4m_1429b2e80 {
extern "C" float DAT_1458de830;
extern "C" float DAT_1458de860;
extern "C" float DAT_1458de864;
extern "C" float DAT_1458de868;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429b2e80()
{
    float v = DAT_1458de830;
    DAT_1458de860 = v;
    DAT_1458de864 = v;
    DAT_1458de868 = v;
}
}   // namespace f4m_1429b2e80

// @f4 0x1429b2eb0
namespace f4m_1429b2eb0 {
extern "C" float DAT_1436da6d8;
extern "C" float DAT_1458de850;
extern "C" float DAT_1458de854;
extern "C" float DAT_1458de858;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429b2eb0()
{
    float v = DAT_1436da6d8;
    DAT_1458de850 = v;
    DAT_1458de854 = v;
    DAT_1458de858 = v;
}
}   // namespace f4m_1429b2eb0

// @f4 0x1429b2ee0
namespace f4m_1429b2ee0 {
extern uint8_t DAT_142b5b010;
void* FUN_142936bcc(void*);

void* FUN_1429b2ee0(void) {
    return FUN_142936bcc(&DAT_142b5b010);
}
}   // namespace f4m_1429b2ee0

// @f4 0x1429b2ef0
namespace f4m_1429b2ef0 {
extern uint8_t DAT_142b5b020;
void* FUN_142936bcc(void*);

void* FUN_1429b2ef0(void) {
    return FUN_142936bcc(&DAT_142b5b020);
}
}   // namespace f4m_1429b2ef0

// @f4 0x1429b2f00
namespace f4m_1429b2f00 {
extern uint8_t DAT_142b5b030;
void* FUN_142936bcc(void*);

void* FUN_1429b2f00(void) {
    return FUN_142936bcc(&DAT_142b5b030);
}
}   // namespace f4m_1429b2f00

// @f4 0x1429b2f10
namespace f4m_1429b2f10 {
extern unsigned char DAT_1458de970[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b040();

void FUN_1429b2f10()
{
    FUN_1402d1b70(DAT_1458de970, "PowerArmorArmorKeyword_DO", 4, "Keyword found on armor made to be worn over the power armor frame");
    FUN_142936bcc(FUN_142b5b040);
}
}   // namespace f4m_1429b2f10

// @f4 0x1429b2f50
namespace f4m_1429b2f50 {
extern unsigned char DAT_1458decb8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b050();

void FUN_1429b2f50()
{
    FUN_1402d1b70(DAT_1458decb8, "PowerArmorBatteryAutoLoadSound_DO", 0x84, "Sound that plays when a fusion core is automatically inserted after one is completely drained while the user is in power armor");
    FUN_142936bcc(FUN_142b5b050);
}
}   // namespace f4m_1429b2f50

// @f4 0x1429b2f90
namespace f4m_1429b2f90 {
extern unsigned char DAT_1458deb68[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b060();

void FUN_1429b2f90()
{
    FUN_1402d1b70(DAT_1458deb68, "PowerArmorBatteryCriticalSound_DO", 0x84, "Sound played when the battery health becomes critically low");
    FUN_142936bcc(FUN_142b5b060);
}
}   // namespace f4m_1429b2f90

// @f4 0x1429b2fd0
namespace f4m_1429b2fd0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_1402d1b70(void* object, const char* name, uint8_t count, void* data);
int FUN_142936bcc(void* destructor);

extern unsigned char DAT_1458ded98[];
extern unsigned char DAT_142c60920[];
extern unsigned char DAT_142b5b070[];

void FUN_1429b2fd0()
{
    FUN_1402d1b70(DAT_1458ded98, "PowerArmorBatteryDamageRateValue_DO", 0x62, DAT_142c60920);
    FUN_142936bcc(DAT_142b5b070);
}
}   // namespace f4m_1429b2fd0
