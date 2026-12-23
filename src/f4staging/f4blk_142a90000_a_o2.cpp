// src/f4staging/f4blk_142a90000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a9a1e0
namespace f4m_142a9a1e0 {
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

extern Setting DAT_143787d98;
void SettingDestructor_fRegionLoopFadeInTime_Audio();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fRegionLoopFadeInTime:Audio"
void InitINISetting_fRegionLoopFadeInTime_Audio()
{
    INISettingCollection::Register(&DAT_143787d98, 6.0f);
    FUN_142936bcc(SettingDestructor_fRegionLoopFadeInTime_Audio);
}
}   // namespace f4m_142a9a1e0

// @f4 0x142a9a250
namespace f4m_142a9a250 {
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

extern Setting DAT_143787db0;
void SettingDestructor_fRegionLoopFadeOutTime_Audio();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fRegionLoopFadeOutTime:Audio"
void InitINISetting_fRegionLoopFadeOutTime_Audio()
{
    INISettingCollection::Register(&DAT_143787db0, 8.0f);
    FUN_142936bcc(SettingDestructor_fRegionLoopFadeOutTime_Audio);
}
}   // namespace f4m_142a9a250

// @f4 0x142a9a410
namespace f4m_142a9a410 {
extern float DAT_143787c88;
extern float DAT_142c4b1d8;
extern float DAT_145a6b108;

void FUN_142a9a410()
{
	DAT_145a6b108 = DAT_142c4b1d8 * DAT_143787c88;
}
}   // namespace f4m_142a9a410

// @f4 0x142a9a4a0
namespace f4m_142a9a4a0 {
extern float DAT_145a6b0ec;
extern float DAT_145a6b0f8;

void FUN_142a9a4a0()
{
    DAT_145a6b0f8 = DAT_145a6b0ec;
}
}   // namespace f4m_142a9a4a0

// @f4 0x142a9a4c0
namespace f4m_142a9a4c0 {
extern float DAT_145a6b0ec;
extern float DAT_145a6b0fc;

void FUN_142a9a4c0()
{
    DAT_145a6b0fc = DAT_145a6b0ec;
}
}   // namespace f4m_142a9a4c0

// @f4 0x142a9a550
namespace f4m_142a9a550 {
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

extern Setting DAT_143787ff8;
void SettingDestructor_fSnapshotTransitionSecsQuick_Audio();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fSnapshotTransitionSecsQuick:Audio"
void InitINISetting_fSnapshotTransitionSecsQuick_Audio()
{
    INISettingCollection::Register(&DAT_143787ff8, 0.125f);
    FUN_142936bcc(SettingDestructor_fSnapshotTransitionSecsQuick_Audio);
}
}   // namespace f4m_142a9a550

// @f4 0x142a9a5c0
namespace f4m_142a9a5c0 {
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

extern Setting DAT_143788070;
void SettingDestructor_fVoiceCategoryChangeFadeSecs_Audio();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fVoiceCategoryChangeFadeSecs:Audio"
void InitINISetting_fVoiceCategoryChangeFadeSecs_Audio()
{
    INISettingCollection::Register(&DAT_143788070, 1.0f);
    FUN_142936bcc(SettingDestructor_fVoiceCategoryChangeFadeSecs_Audio);
}
}   // namespace f4m_142a9a5c0

// @f4 0x142a9a630
namespace f4m_142a9a630 {
extern int DAT_1438cce04;
extern int DAT_145a6b10c;

void FUN_142a9a630()
{
	DAT_145a6b10c = DAT_1438cce04;
}
}   // namespace f4m_142a9a630

// @f4 0x142a9a640
namespace f4m_142a9a640 {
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
extern Setting DAT_143787e40;   // INISetting "uAudioThreadSleepTimeGameMode:Audio"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bd7090();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uAudioThreadSleepTimeGameMode:Audio": registers it with the INISettingCollection.
// src: STRING "uAudioThreadSleepTimeGameMode:Audio" (the key of the setting at DAT_143787e40)
void InitINISetting_uAudioThreadSleepTimeGameMode_Audio()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143787e40);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bd7090);
}
}   // namespace f4m_142a9a640

// @f4 0x142a9a6a0
namespace f4m_142a9a6a0 {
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
extern Setting DAT_143787e28;   // INISetting "uAudioThreadSleepTimeMenuMode:Audio"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bd70d0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uAudioThreadSleepTimeMenuMode:Audio": registers it with the INISettingCollection.
// src: STRING "uAudioThreadSleepTimeMenuMode:Audio" (the key of the setting at DAT_143787e28)
void InitINISetting_uAudioThreadSleepTimeMenuMode_Audio()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143787e28);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bd70d0);
}
}   // namespace f4m_142a9a6a0

// @f4 0x142a9a700
namespace f4m_142a9a700 {
// Static initializer: with the thread's context value temporarily set to 99, registers the descriptor at
// DAT_143787d20 with the registry singleton, then queues its exit-time teardown.

extern __declspec(thread) int32_t DAT_146a8c9c0;

struct Registry
{
	virtual void Unk00();
	virtual void Register(const void* a_descriptor);
};

extern Registry* DAT_145edb528;

struct Descriptor
{
	uint64_t unk00;  // 00
};

extern Descriptor DAT_143787d20;

void FUN_140024120();
void FUN_142bd7110();
int FUN_142936bcc(void (*a_func)());

void FUN_142a9a700()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_143787d20);
	DAT_146a8c9c0 = saved;
	FUN_142936bcc(FUN_142bd7110);
}
}   // namespace f4m_142a9a700

// @f4 0x142a9a760
namespace f4m_142a9a760 {
struct IniSetting;
struct IniSettingCollection
{
    virtual void Destroy();
    virtual void Register(IniSetting* setting);
};

extern IniSetting DAT_143787dc8;
extern IniSettingCollection* DAT_145edb528;
extern __declspec(thread) int32_t DAT_146a8c9c0;

void FUN_140024120();
void FUN_142bd7150();
void FUN_142936bcc(void (*cleanup)());

void FUN_142a9a760()
{
    int32_t* context = &DAT_146a8c9c0;
    int32_t previous = DAT_146a8c9c0;
    *context = 0x63;
    FUN_140024120();
    DAT_145edb528->Register(&DAT_143787dc8);
    *context = previous;
    return FUN_142936bcc(FUN_142bd7150);
}
}   // namespace f4m_142a9a760

// @f4 0x142a9a7c0
namespace f4m_142a9a7c0 {
extern float DAT_145a6b0e8;
extern float DAT_145a6bab0;
extern float DAT_145a6bab4;
extern float DAT_145a6bab8;

void FUN_142a9a7c0()
{
	DAT_145a6bab0 = DAT_145a6b0e8;
	DAT_145a6bab4 = DAT_145a6b0e8;
	DAT_145a6bab8 = DAT_145a6b0e8;
}
}   // namespace f4m_142a9a7c0

// @f4 0x142a9a7f0
namespace f4m_142a9a7f0 {
extern float DAT_143787c54;
extern float DAT_145a6baa0;
extern float DAT_145a6baa4;
extern float DAT_145a6baa8;

void FUN_142a9a7f0()
{
	DAT_145a6baa0 = DAT_143787c54;
	DAT_145a6baa4 = DAT_143787c54;
	DAT_145a6baa8 = DAT_143787c54;
}
}   // namespace f4m_142a9a7f0

// @f4 0x142a9a820
namespace f4m_142a9a820 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd7190();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a9a820() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd7190);
}
}   // namespace f4m_142a9a820

// @f4 0x142a9a850
namespace f4m_142a9a850 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a9a850()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a9a850

// @f4 0x142a9a860
namespace f4m_142a9a860 {
void FUN_142bd71f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9a860()
{
    FUN_142936bcc(FUN_142bd71f0);
}
}   // namespace f4m_142a9a860

// @f4 0x142a9a870
namespace f4m_142a9a870 {
void FUN_142bd7200();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9a870()
{
    FUN_142936bcc(FUN_142bd7200);
}
}   // namespace f4m_142a9a870

// @f4 0x142a9a880
namespace f4m_142a9a880 {
extern unsigned char DAT_145a6bb30[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a9a880()
{
	FUN_1414a5bf0(DAT_145a6bb30, 0);
}
}   // namespace f4m_142a9a880

// @f4 0x142a9a890
namespace f4m_142a9a890 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd7210();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a9a890() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd7210);
}
}   // namespace f4m_142a9a890

// @f4 0x142a9a8c0
namespace f4m_142a9a8c0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a9a8c0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a9a8c0

// @f4 0x142a9a8d0
namespace f4m_142a9a8d0 {
void FUN_142bd7270();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9a8d0()
{
    FUN_142936bcc(FUN_142bd7270);
}
}   // namespace f4m_142a9a8d0

// @f4 0x142a9a8e0
namespace f4m_142a9a8e0 {
void FUN_142bd7280();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9a8e0()
{
    FUN_142936bcc(FUN_142bd7280);
}
}   // namespace f4m_142a9a8e0

// @f4 0x142a9a8f0
namespace f4m_142a9a8f0 {
void FUN_142bd7290();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9a8f0()
{
    FUN_142936bcc(FUN_142bd7290);
}
}   // namespace f4m_142a9a8f0

// @f4 0x142a9a900
namespace f4m_142a9a900 {
extern float DAT_145a6bb48;
extern float DAT_142c494e8;
extern float DAT_145a6bb54;

void FUN_142a9a900()
{
	DAT_145a6bb54 = DAT_142c494e8 * DAT_145a6bb48;
}
}   // namespace f4m_142a9a900

// @f4 0x142a9a920
namespace f4m_142a9a920 {
extern float DAT_143788850;
extern float DAT_145a6bb48;

void FUN_142a9a920()
{
    DAT_145a6bb48 = DAT_143788850;
}
}   // namespace f4m_142a9a920

// @f4 0x142a9a940
namespace f4m_142a9a940 {
extern unsigned char DAT_145a6bb40[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a9a940()
{
	FUN_1414a5bf0(DAT_145a6bb40, 0);
}
}   // namespace f4m_142a9a940

// @f4 0x142a9a950
namespace f4m_142a9a950 {
extern float DAT_143788884;
extern float DAT_145a6bb5c;

float FUN_142a9a950()
{
    DAT_145a6bb5c = 1.0f / DAT_143788884;
    return 1.0f / DAT_143788884;
}
}   // namespace f4m_142a9a950

// @f4 0x142a9a970
namespace f4m_142a9a970 {
extern float DAT_145a6bb54;
extern float DAT_145a6bb58;

void FUN_142a9a970()
{
    DAT_145a6bb58 = DAT_145a6bb54;
}
}   // namespace f4m_142a9a970

// @f4 0x142a9a990
namespace f4m_142a9a990 {
extern float DAT_145a6bb48;
extern float DAT_145a6bb4c;

void FUN_142a9a990()
{
    DAT_145a6bb4c = DAT_145a6bb48;
}
}   // namespace f4m_142a9a990

// @f4 0x142a9a9b0
namespace f4m_142a9a9b0 {
extern float DAT_145a6bb48;
extern float DAT_145a6bb50;

void FUN_142a9a9b0()
{
    DAT_145a6bb50 = DAT_145a6bb48;
}
}   // namespace f4m_142a9a9b0

// @f4 0x142a9a9d0
namespace f4m_142a9a9d0 {
extern float DAT_145a6bb5c;
extern float DAT_145a6bb70;
extern float DAT_145a6bb74;
extern float DAT_145a6bb78;

void FUN_142a9a9d0()
{
	DAT_145a6bb70 = DAT_145a6bb5c;
	DAT_145a6bb74 = DAT_145a6bb5c;
	DAT_145a6bb78 = DAT_145a6bb5c;
}
}   // namespace f4m_142a9a9d0

// @f4 0x142a9aa00
namespace f4m_142a9aa00 {
extern float DAT_143788884;
extern float DAT_145a6bb60;
extern float DAT_145a6bb64;
extern float DAT_145a6bb68;

void FUN_142a9aa00()
{
	DAT_145a6bb60 = DAT_143788884;
	DAT_145a6bb64 = DAT_143788884;
	DAT_145a6bb68 = DAT_143788884;
}
}   // namespace f4m_142a9aa00

// @f4 0x142a9aa30
namespace f4m_142a9aa30 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd72a0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a9aa30() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd72a0);
}
}   // namespace f4m_142a9aa30

// @f4 0x142a9aa60
namespace f4m_142a9aa60 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a9aa60()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a9aa60

// @f4 0x142a9aa70
namespace f4m_142a9aa70 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a9aa70()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a9aa70

// @f4 0x142a9aac0
namespace f4m_142a9aac0 {
void FUN_142bd7300();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9aac0()
{
    FUN_142936bcc(FUN_142bd7300);
}
}   // namespace f4m_142a9aac0

// @f4 0x142a9aad0
namespace f4m_142a9aad0 {
void FUN_142bd7310();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9aad0()
{
    FUN_142936bcc(FUN_142bd7310);
}
}   // namespace f4m_142a9aad0

// @f4 0x142a9aae0
namespace f4m_142a9aae0 {
void FUN_142bd7320();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9aae0()
{
    FUN_142936bcc(FUN_142bd7320);
}
}   // namespace f4m_142a9aae0

// @f4 0x142a9aaf0
namespace f4m_142a9aaf0 {
void FUN_142bd7330();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9aaf0()
{
    FUN_142936bcc(FUN_142bd7330);
}
}   // namespace f4m_142a9aaf0

// @f4 0x142a9ab00
namespace f4m_142a9ab00 {
void FUN_142bd7340();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9ab00()
{
    FUN_142936bcc(FUN_142bd7340);
}
}   // namespace f4m_142a9ab00

// @f4 0x142a9ab10
namespace f4m_142a9ab10 {
void FUN_142bd7350();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9ab10()
{
    FUN_142936bcc(FUN_142bd7350);
}
}   // namespace f4m_142a9ab10

// @f4 0x142a9ab20
namespace f4m_142a9ab20 {
extern float DAT_145a6bb94;
extern float DAT_142c494e8;
extern float DAT_145a6bb90;

void FUN_142a9ab20()
{
	DAT_145a6bb90 = DAT_142c494e8 * DAT_145a6bb94;
}
}   // namespace f4m_142a9ab20

// @f4 0x142a9ab40
namespace f4m_142a9ab40 {
extern float DAT_1437888a0;
extern float DAT_145a6bb94;

void FUN_142a9ab40()
{
    DAT_145a6bb94 = DAT_1437888a0;
}
}   // namespace f4m_142a9ab40

// @f4 0x142a9ab60
namespace f4m_142a9ab60 {
extern unsigned char DAT_145a6bb88[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a9ab60()
{
	FUN_1414a5bf0(DAT_145a6bb88, 0);
}
}   // namespace f4m_142a9ab60

// @f4 0x142a9ac90
namespace f4m_142a9ac90 {
extern float DAT_1437888d4;
extern float DAT_145a6bba8;

float FUN_142a9ac90()
{
    DAT_145a6bba8 = 1.0f / DAT_1437888d4;
    return 1.0f / DAT_1437888d4;
}
}   // namespace f4m_142a9ac90

// @f4 0x142a9acb0
namespace f4m_142a9acb0 {
extern float DAT_145a6bb90;
extern float DAT_145a6bba4;

void FUN_142a9acb0()
{
    DAT_145a6bba4 = DAT_145a6bb90;
}
}   // namespace f4m_142a9acb0

// @f4 0x142a9acd0
namespace f4m_142a9acd0 {
extern float DAT_145a6bb90;
extern float DAT_145a6bb98;

void FUN_142a9acd0()
{
    DAT_145a6bb98 = DAT_145a6bb90;
}
}   // namespace f4m_142a9acd0

// @f4 0x142a9acf0
namespace f4m_142a9acf0 {
extern float DAT_145a6bb94;
extern float DAT_145a6bb9c;

void FUN_142a9acf0()
{
    DAT_145a6bb9c = DAT_145a6bb94;
}
}   // namespace f4m_142a9acf0

// @f4 0x142a9ad10
namespace f4m_142a9ad10 {
extern float DAT_145a6bb94;
extern float DAT_145a6bba0;

void FUN_142a9ad10()
{
    DAT_145a6bba0 = DAT_145a6bb94;
}
}   // namespace f4m_142a9ad10

// @f4 0x142a9ad30
namespace f4m_142a9ad30 {
extern float DAT_145a6bba8;
extern float DAT_145a6bbc0;
extern float DAT_145a6bbc4;
extern float DAT_145a6bbc8;

void FUN_142a9ad30()
{
	DAT_145a6bbc0 = DAT_145a6bba8;
	DAT_145a6bbc4 = DAT_145a6bba8;
	DAT_145a6bbc8 = DAT_145a6bba8;
}
}   // namespace f4m_142a9ad30

// @f4 0x142a9ad60
namespace f4m_142a9ad60 {
extern float DAT_1437888d4;
extern float DAT_145a6bbb0;
extern float DAT_145a6bbb4;
extern float DAT_145a6bbb8;

void FUN_142a9ad60()
{
	DAT_145a6bbb0 = DAT_1437888d4;
	DAT_145a6bbb4 = DAT_1437888d4;
	DAT_145a6bbb8 = DAT_1437888d4;
}
}   // namespace f4m_142a9ad60

// @f4 0x142a9ad90
namespace f4m_142a9ad90 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd7420();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a9ad90() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd7420);
}
}   // namespace f4m_142a9ad90

// @f4 0x142a9adc0
namespace f4m_142a9adc0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a9adc0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a9adc0

// @f4 0x142a9add0
namespace f4m_142a9add0 {
void FUN_142bd7480();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9add0()
{
    FUN_142936bcc(FUN_142bd7480);
}
}   // namespace f4m_142a9add0

// @f4 0x142a9ade0
namespace f4m_142a9ade0 {
void FUN_142bd7490();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9ade0()
{
    FUN_142936bcc(FUN_142bd7490);
}
}   // namespace f4m_142a9ade0

// @f4 0x142a9adf0
namespace f4m_142a9adf0 {
void FUN_142bd74a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9adf0()
{
    FUN_142936bcc(FUN_142bd74a0);
}
}   // namespace f4m_142a9adf0

// @f4 0x142a9ae00
namespace f4m_142a9ae00 {
void FUN_142bd74b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9ae00()
{
    FUN_142936bcc(FUN_142bd74b0);
}
}   // namespace f4m_142a9ae00

// @f4 0x142a9ae10
namespace f4m_142a9ae10 {
extern float DAT_145a6bbd0;
extern float DAT_142c494e8;
extern float DAT_145a6bbdc;

void FUN_142a9ae10()
{
	DAT_145a6bbdc = DAT_142c494e8 * DAT_145a6bbd0;
}
}   // namespace f4m_142a9ae10

// @f4 0x142a9ae30
namespace f4m_142a9ae30 {
extern float DAT_143788b70;
extern float DAT_145a6bbd0;

void FUN_142a9ae30()
{
    DAT_145a6bbd0 = DAT_143788b70;
}
}   // namespace f4m_142a9ae30

// @f4 0x142a9ae50
namespace f4m_142a9ae50 {
extern unsigned char DAT_145a6bbe8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a9ae50()
{
	FUN_1414a5bf0(DAT_145a6bbe8, 0);
}
}   // namespace f4m_142a9ae50

// @f4 0x142a9ae60
namespace f4m_142a9ae60 {
extern float DAT_143788bb0;
extern float DAT_145a6bbe4;

float FUN_142a9ae60()
{
    DAT_145a6bbe4 = 1.0f / DAT_143788bb0;
    return 1.0f / DAT_143788bb0;
}
}   // namespace f4m_142a9ae60

// @f4 0x142a9ae80
namespace f4m_142a9ae80 {
extern float DAT_145a6bbdc;
extern float DAT_145a6bbe0;

void FUN_142a9ae80()
{
    DAT_145a6bbe0 = DAT_145a6bbdc;
}
}   // namespace f4m_142a9ae80

// @f4 0x142a9aea0
namespace f4m_142a9aea0 {
extern float DAT_145a6bbdc;
extern float DAT_145a6bbf0;

void FUN_142a9aea0()
{
    DAT_145a6bbf0 = DAT_145a6bbdc;
}
}   // namespace f4m_142a9aea0

// @f4 0x142a9aec0
namespace f4m_142a9aec0 {
extern float DAT_145a6bbd0;
extern float DAT_145a6bbd4;

void FUN_142a9aec0()
{
    DAT_145a6bbd4 = DAT_145a6bbd0;
}
}   // namespace f4m_142a9aec0

// @f4 0x142a9aee0
namespace f4m_142a9aee0 {
extern float DAT_145a6bbd0;
extern float DAT_145a6bbd8;

void FUN_142a9aee0()
{
    DAT_145a6bbd8 = DAT_145a6bbd0;
}
}   // namespace f4m_142a9aee0

// @f4 0x142a9afe0
namespace f4m_142a9afe0 {
extern float DAT_145a6bbe4;
extern float DAT_145a6bc10;
extern float DAT_145a6bc14;
extern float DAT_145a6bc18;

void FUN_142a9afe0()
{
	DAT_145a6bc10 = DAT_145a6bbe4;
	DAT_145a6bc14 = DAT_145a6bbe4;
	DAT_145a6bc18 = DAT_145a6bbe4;
}
}   // namespace f4m_142a9afe0
