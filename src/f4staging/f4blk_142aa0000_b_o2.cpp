// src/f4staging/f4blk_142aa0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142aab220
namespace f4m_142aab220 {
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

extern Setting DAT_143795ee8;
void DestroyINISetting_fPlayerFirstPowerArmorDecelerationDampenTime_Controls();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPlayerFirstPowerArmorDecelerationDampenTime:Controls"
void InitINISetting_fPlayerFirstPowerArmorDecelerationDampenTime_Controls()
{
    INISettingCollection::Register(&DAT_143795ee8, 0.1f);
    FUN_142936bcc(DestroyINISetting_fPlayerFirstPowerArmorDecelerationDampenTime_Controls);
}
}   // namespace f4m_142aab220

// @f4 0x142aab290
namespace f4m_142aab290 {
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

extern Setting DAT_1437960e8;
void DestroyINISetting_fPlayerGrabThrowImpulseBase_Gameplay();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPlayerGrabThrowImpulseBase:Gameplay"
void InitINISetting_fPlayerGrabThrowImpulseBase_Gameplay()
{
    INISettingCollection::Register(&DAT_1437960e8, 250.0f);
    FUN_142936bcc(DestroyINISetting_fPlayerGrabThrowImpulseBase_Gameplay);
}
}   // namespace f4m_142aab290

// @f4 0x142aab300
namespace f4m_142aab300 {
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

extern Setting DAT_143796118;
void DestroyINISetting_fPlayerGrabThrowImpulseMax_Gameplay();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPlayerGrabThrowImpulseMax:Gameplay"
void InitINISetting_fPlayerGrabThrowImpulseMax_Gameplay()
{
    INISettingCollection::Register(&DAT_143796118, 1000.0f);
    FUN_142936bcc(DestroyINISetting_fPlayerGrabThrowImpulseMax_Gameplay);
}
}   // namespace f4m_142aab300

// @f4 0x142aab3e0
namespace f4m_142aab3e0 {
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

extern Setting DAT_143795d18;
void DestroyINISetting_fPlayerHealthSaveOnPauseLimit_GamePlay();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPlayerHealthSaveOnPauseLimit:GamePlay"
void InitINISetting_fPlayerHealthSaveOnPauseLimit_GamePlay()
{
    INISettingCollection::Register(&DAT_143795d18, 0.25f);
    FUN_142936bcc(DestroyINISetting_fPlayerHealthSaveOnPauseLimit_GamePlay);
}
}   // namespace f4m_142aab3e0

// @f4 0x142aab450
namespace f4m_142aab450 {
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

extern Setting DAT_143795e40;
void DestroyINISetting_fPlayerThirdAccelerationDampenTime_Controls();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPlayerThirdAccelerationDampenTime:Controls"
void InitINISetting_fPlayerThirdAccelerationDampenTime_Controls()
{
    INISettingCollection::Register(&DAT_143795e40, 0.25f);
    FUN_142936bcc(DestroyINISetting_fPlayerThirdAccelerationDampenTime_Controls);
}
}   // namespace f4m_142aab450

// @f4 0x142aab7d0
namespace f4m_142aab7d0 {
extern float DAT_145ac7bd8;
extern float DAT_145ac7bdc;

void FUN_142aab7d0()
{
    DAT_145ac7bdc = DAT_145ac7bd8;
}
}   // namespace f4m_142aab7d0

// @f4 0x142aab7f0
namespace f4m_142aab7f0 {
extern float DAT_145ac7bd8;
extern float DAT_145ac7be0;

void FUN_142aab7f0()
{
    DAT_145ac7be0 = DAT_145ac7bd8;
}
}   // namespace f4m_142aab7f0

// @f4 0x142aab9d0
namespace f4m_142aab9d0 {
extern int DAT_1438cce04;
extern int DAT_145ac7c1c;

void FUN_142aab9d0()
{
	DAT_145ac7c1c = DAT_1438cce04;
}
}   // namespace f4m_142aab9d0

// @f4 0x142aab9e0
namespace f4m_142aab9e0 {
void FUN_142936bcc(void (*)());
void FUN_142be37a0();

void FUN_142aab9e0()
{
    FUN_142936bcc(FUN_142be37a0);
}
}   // namespace f4m_142aab9e0

// @f4 0x142aab9f0
namespace f4m_142aab9f0 {
class Setting;

// INISettingCollection (src: RTTI): the registry the game's INI settings add themselves to.
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void AddSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;   // the collection singleton
extern Setting DAT_143795c28;                 // a statically initialised INI setting
extern __declspec(thread) int DAT_146a8c9c0;  // the thread's current memory context

void FUN_140024120();                 // creates the collection singleton on first use
void FUN_142be3800();                 // removes the setting again at exit
int FUN_142936bcc(void (*func)());    // registers an exit callback

// Registers the setting with the INI collection under memory context 99 and schedules its removal at exit.
void FUN_142aab9f0()
{
    int savedContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_140024120();
    DAT_145edb528->AddSetting(&DAT_143795c28);
    DAT_146a8c9c0 = savedContext;
    FUN_142936bcc(FUN_142be3800);
}
}   // namespace f4m_142aab9f0

// @f4 0x142aabc30
namespace f4m_142aabc30 {
extern int DAT_1438cce04;
extern unsigned char DAT_145ac7bf8[];
void FUN_140023870(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142be3980();

void FUN_142aabc30()
{
    {
        int tmp;
        tmp = DAT_1438cce04;
        FUN_140023870(&tmp, DAT_145ac7bf8);
    }
    FUN_142936bcc(FUN_142be3980);
}
}   // namespace f4m_142aabc30

// @f4 0x142aabc60
namespace f4m_142aabc60 {
void FUN_142936bcc(void (*)());
void FUN_142be39b0();

void FUN_142aabc60()
{
    FUN_142936bcc(FUN_142be39b0);
}
}   // namespace f4m_142aabc60

// @f4 0x142aabc70
namespace f4m_142aabc70 {
void FUN_142936bcc(void (*)());
void FUN_142be39d0();

void FUN_142aabc70()
{
    FUN_142936bcc(FUN_142be39d0);
}
}   // namespace f4m_142aabc70

// @f4 0x142aabce0
namespace f4m_142aabce0 {
extern float DAT_145ac7bec;
extern float DAT_145ac7c70;
extern float DAT_145ac7c74;
extern float DAT_145ac7c78;

void FUN_142aabce0()
{
	DAT_145ac7c70 = DAT_145ac7bec;
	DAT_145ac7c74 = DAT_145ac7bec;
	DAT_145ac7c78 = DAT_145ac7bec;
}
}   // namespace f4m_142aabce0

// @f4 0x142aabd10
namespace f4m_142aabd10 {
extern float DAT_143795a40;
extern float DAT_145ac7c60;
extern float DAT_145ac7c64;
extern float DAT_145ac7c68;

void FUN_142aabd10()
{
	DAT_145ac7c60 = DAT_143795a40;
	DAT_145ac7c64 = DAT_143795a40;
	DAT_145ac7c68 = DAT_143795a40;
}
}   // namespace f4m_142aabd10

// @f4 0x142aabd40
namespace f4m_142aabd40 {
extern unsigned char DAT_1438cd038[];
void FUN_142be3a40();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aabd40() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be3a40);
}
}   // namespace f4m_142aabd40

// @f4 0x142aabd70
namespace f4m_142aabd70 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aabd70()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aabd70

// @f4 0x142aabd80
namespace f4m_142aabd80 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142aabd80()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142aabd80

// @f4 0x142aabdd0
namespace f4m_142aabdd0 {
void FUN_142936bcc(void (*)());
void FUN_142be3aa0();

void FUN_142aabdd0()
{
    FUN_142936bcc(FUN_142be3aa0);
}
}   // namespace f4m_142aabdd0

// @f4 0x142aabde0
namespace f4m_142aabde0 {
void FUN_142936bcc(void (*)());
void FUN_142be3ab0();

void FUN_142aabde0()
{
    FUN_142936bcc(FUN_142be3ab0);
}
}   // namespace f4m_142aabde0

// @f4 0x142aabdf0
namespace f4m_142aabdf0 {
void FUN_142936bcc(void (*)());
void FUN_142be3ac0();

void FUN_142aabdf0()
{
    FUN_142936bcc(FUN_142be3ac0);
}
}   // namespace f4m_142aabdf0

// @f4 0x142aabe00
namespace f4m_142aabe00 {
void FUN_142936bcc(void (*)());
void FUN_142be3ad0();

void FUN_142aabe00()
{
    FUN_142936bcc(FUN_142be3ad0);
}
}   // namespace f4m_142aabe00

// @f4 0x142aabe10
namespace f4m_142aabe10 {
void FUN_142936bcc(void (*)());
void FUN_142be3ae0();

void FUN_142aabe10()
{
    FUN_142936bcc(FUN_142be3ae0);
}
}   // namespace f4m_142aabe10

// @f4 0x142aabe20
namespace f4m_142aabe20 {
void FUN_142936bcc(void (*)());
void FUN_142be3af0();

void FUN_142aabe20()
{
    FUN_142936bcc(FUN_142be3af0);
}
}   // namespace f4m_142aabe20

// @f4 0x142aabe30
namespace f4m_142aabe30 {
extern float DAT_145ac8d74;
extern float DAT_142c494e8;
extern float DAT_145ac8d88;

void FUN_142aabe30()
{
	DAT_145ac8d88 = DAT_142c494e8 * DAT_145ac8d74;
}
}   // namespace f4m_142aabe30

// @f4 0x142aabe50
namespace f4m_142aabe50 {
extern float DAT_145ac8d74;
extern float DAT_142c54434;
extern float DAT_145ac8d98;

void FUN_142aabe50()
{
	DAT_145ac8d98 = DAT_142c54434 * DAT_145ac8d74;
}
}   // namespace f4m_142aabe50

// @f4 0x142aabe70
namespace f4m_142aabe70 {
extern float DAT_143796d5c;
extern float DAT_145ac8d74;

void FUN_142aabe70()
{
    DAT_145ac8d74 = DAT_143796d5c;
}
}   // namespace f4m_142aabe70

// @f4 0x142aabe90
namespace f4m_142aabe90 {
extern float DAT_145ac8d74;
extern float DAT_142c66a6c;
extern float DAT_145ac8d9c;

void FUN_142aabe90()
{
	DAT_145ac8d9c = DAT_142c66a6c * DAT_145ac8d74;
}
}   // namespace f4m_142aabe90

// @f4 0x142aabeb0
namespace f4m_142aabeb0 {
extern unsigned char DAT_145ac8d78[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aabeb0()
{
	FUN_1414a5bf0(DAT_145ac8d78, 0);
}
}   // namespace f4m_142aabeb0

// @f4 0x142aabf80
namespace f4m_142aabf80 {
extern float DAT_143796d90;
extern float DAT_145ac8d90;

float FUN_142aabf80()
{
    DAT_145ac8d90 = 1.0f / DAT_143796d90;
    return 1.0f / DAT_143796d90;
}
}   // namespace f4m_142aabf80
