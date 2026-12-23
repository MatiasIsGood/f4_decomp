// src/f4staging/f4blk_1429c0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1429c4020
namespace f4m_1429c4020 {
extern uint8_t DAT_142b64210;
void* FUN_142936bcc(void*);

void* FUN_1429c4020(void) {
    return FUN_142936bcc(&DAT_142b64210);
}
}   // namespace f4m_1429c4020

// @f4 0x1429c4030
namespace f4m_1429c4030 {
extern void* DAT_1436e38b0;
extern void* DAT_142c78988[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b64220();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c4030()
{
	FUN_140151bd0(0x38, &DAT_1436e38b0);
	DAT_1436e38b0 = DAT_142c78988;
	FUN_142936bcc(FUN_142b64220);
}
}   // namespace f4m_1429c4030

// @f4 0x1429c40d0
namespace f4m_1429c40d0 {
extern float DAT_1458e36f8;
extern float DAT_142c494e8;
extern float DAT_1458e3704;

void FUN_1429c40d0()
{
	DAT_1458e3704 = DAT_142c494e8 * DAT_1458e36f8;
}
}   // namespace f4m_1429c40d0

// @f4 0x1429c40f0
namespace f4m_1429c40f0 {
extern float DAT_1436e3990;
extern float DAT_1458e36f8;

void FUN_1429c40f0()
{
    DAT_1458e36f8 = DAT_1436e3990;
}
}   // namespace f4m_1429c40f0

// @f4 0x1429c4110
namespace f4m_1429c4110 {
extern unsigned char DAT_1458e36f0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c4110()
{
	FUN_1414a5bf0(DAT_1458e36f0, 0);
}
}   // namespace f4m_1429c4110

// @f4 0x1429c4120
namespace f4m_1429c4120 {
extern float DAT_1436e39c4;
extern float DAT_1458e370c;

float FUN_1429c4120()
{
    DAT_1458e370c = 1.0f / DAT_1436e39c4;
    return 1.0f / DAT_1436e39c4;
}
}   // namespace f4m_1429c4120

// @f4 0x1429c4140
namespace f4m_1429c4140 {
extern float DAT_1458e3704;
extern float DAT_1458e3708;

void FUN_1429c4140()
{
    DAT_1458e3708 = DAT_1458e3704;
}
}   // namespace f4m_1429c4140

// @f4 0x1429c4160
namespace f4m_1429c4160 {
extern float DAT_1458e36f8;
extern float DAT_1458e36fc;

void FUN_1429c4160()
{
    DAT_1458e36fc = DAT_1458e36f8;
}
}   // namespace f4m_1429c4160

// @f4 0x1429c4180
namespace f4m_1429c4180 {
extern float DAT_1458e36f8;
extern float DAT_1458e3700;

void FUN_1429c4180()
{
    DAT_1458e3700 = DAT_1458e36f8;
}
}   // namespace f4m_1429c4180

// @f4 0x1429c41a0
namespace f4m_1429c41a0 {
extern void* DAT_1436e39c8;
extern void* DAT_142c78f28[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b642e0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c41a0()
{
	FUN_140151bd0(0x55, &DAT_1436e39c8);
	DAT_1436e39c8 = DAT_142c78f28;
	FUN_142936bcc(FUN_142b642e0);
}
}   // namespace f4m_1429c41a0

// @f4 0x1429c41d0
namespace f4m_1429c41d0 {
extern "C" float DAT_1458e370c;
extern "C" float DAT_1458e3720;
extern "C" float DAT_1458e3724;
extern "C" float DAT_1458e3728;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c41d0()
{
    float v = DAT_1458e370c;
    DAT_1458e3720 = v;
    DAT_1458e3724 = v;
    DAT_1458e3728 = v;
}
}   // namespace f4m_1429c41d0

// @f4 0x1429c4200
namespace f4m_1429c4200 {
extern "C" float DAT_1436e39c4;
extern "C" float DAT_1458e3710;
extern "C" float DAT_1458e3714;
extern "C" float DAT_1458e3718;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c4200()
{
    float v = DAT_1436e39c4;
    DAT_1458e3710 = v;
    DAT_1458e3714 = v;
    DAT_1458e3718 = v;
}
}   // namespace f4m_1429c4200

// @f4 0x1429c4230
namespace f4m_1429c4230 {
extern unsigned char DAT_1438cd038[];
void FUN_142b64310();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429c4230() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b64310);
}
}   // namespace f4m_1429c4230

// @f4 0x1429c4260
namespace f4m_1429c4260 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429c4260(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429c4260

// @f4 0x1429c4270
namespace f4m_1429c4270 {
extern uint8_t DAT_142b64370;
void* FUN_142936bcc(void*);

void* FUN_1429c4270(void) {
    return FUN_142936bcc(&DAT_142b64370);
}
}   // namespace f4m_1429c4270

// @f4 0x1429c4280
namespace f4m_1429c4280 {
extern uint8_t DAT_142b64380;
void* FUN_142936bcc(void*);

void* FUN_1429c4280(void) {
    return FUN_142936bcc(&DAT_142b64380);
}
}   // namespace f4m_1429c4280

// @f4 0x1429c4290
namespace f4m_1429c4290 {
extern uint8_t DAT_142b64390;
void* FUN_142936bcc(void*);

void* FUN_1429c4290(void) {
    return FUN_142936bcc(&DAT_142b64390);
}
}   // namespace f4m_1429c4290

// @f4 0x1429c42a0
namespace f4m_1429c42a0 {
extern uint8_t DAT_142b643a0;
void* FUN_142936bcc(void*);

void* FUN_1429c42a0(void) {
    return FUN_142936bcc(&DAT_142b643a0);
}
}   // namespace f4m_1429c42a0

// @f4 0x1429c42b0
namespace f4m_1429c42b0 {
extern uint8_t DAT_142b643b0;
void* FUN_142936bcc(void*);

void* FUN_1429c42b0(void) {
    return FUN_142936bcc(&DAT_142b643b0);
}
}   // namespace f4m_1429c42b0

// @f4 0x1429c42c0
namespace f4m_1429c42c0 {
extern uint8_t DAT_142b643c0;
void* FUN_142936bcc(void*);

void* FUN_1429c42c0(void) {
    return FUN_142936bcc(&DAT_142b643c0);
}
}   // namespace f4m_1429c42c0

// @f4 0x1429c42d0
namespace f4m_1429c42d0 {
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
extern Setting DAT_1436e3b38;   // INISetting "bOutQuadInLin:bLightAttenuation"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b643d0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bOutQuadInLin:bLightAttenuation": registers it with the INISettingCollection.
// src: STRING "bOutQuadInLin:bLightAttenuation" (the key of the setting at DAT_1436e3b38)
void InitINISetting_bOutQuadInLin_bLightAttenuation()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436e3b38);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b643d0);
}
}   // namespace f4m_1429c42d0

// @f4 0x1429c4330
namespace f4m_1429c4330 {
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
extern Setting DAT_1436e3ac0;   // INISetting "uLinearMethod:bLightAttenuation"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b64410();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uLinearMethod:bLightAttenuation": registers it with the INISettingCollection.
// src: STRING "uLinearMethod:bLightAttenuation" (the key of the setting at DAT_1436e3ac0)
void InitINISetting_uLinearMethod_bLightAttenuation()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436e3ac0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b64410);
}
}   // namespace f4m_1429c4330

// @f4 0x1429c4390
namespace f4m_1429c4390 {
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
extern Setting DAT_1436e3ad8;   // INISetting "uQuadraticMethod:bLightAttenuation"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b64450();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uQuadraticMethod:bLightAttenuation": registers it with the INISettingCollection.
// src: STRING "uQuadraticMethod:bLightAttenuation" (the key of the setting at DAT_1436e3ad8)
void InitINISetting_uQuadraticMethod_bLightAttenuation()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436e3ad8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b64450);
}
}   // namespace f4m_1429c4390

// @f4 0x1429c43f0
namespace f4m_1429c43f0 {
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

extern Setting DAT_1436e3b20;
void DestroyINISetting_fConstantValue_bLightAttenuation();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fConstantValue:bLightAttenuation"
void InitINISetting_fConstantValue_bLightAttenuation()
{
    INISettingCollection::Register(&DAT_1436e3b20, 0.0f);
    FUN_142936bcc(DestroyINISetting_fConstantValue_bLightAttenuation);
}
}   // namespace f4m_1429c43f0

// @f4 0x1429c4460
namespace f4m_1429c4460 {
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

extern Setting DAT_1436e3b50;
void DestroyINISetting_fLinearRadiusMult_bLightAttenuation();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fLinearRadiusMult:bLightAttenuation"
void InitINISetting_fLinearRadiusMult_bLightAttenuation()
{
    INISettingCollection::Register(&DAT_1436e3b50, 1.0f);
    FUN_142936bcc(DestroyINISetting_fLinearRadiusMult_bLightAttenuation);
}
}   // namespace f4m_1429c4460

// @f4 0x1429c44d0
namespace f4m_1429c44d0 {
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

extern Setting DAT_1436e3af0;
void DestroyINISetting_fLinearValue_bLightAttenuation();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fLinearValue:bLightAttenuation"
void InitINISetting_fLinearValue_bLightAttenuation()
{
    INISettingCollection::Register(&DAT_1436e3af0, 3.0f);
    FUN_142936bcc(DestroyINISetting_fLinearValue_bLightAttenuation);
}
}   // namespace f4m_1429c44d0

// @f4 0x1429c4540
namespace f4m_1429c4540 {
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

extern Setting DAT_1436e3b68;
void DestroyINISetting_fQuadraticRadiusMult_bLightAttenuation();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fQuadraticRadiusMult:bLightAttenuation"
void InitINISetting_fQuadraticRadiusMult_bLightAttenuation()
{
    INISettingCollection::Register(&DAT_1436e3b68, 1.0f);
    FUN_142936bcc(DestroyINISetting_fQuadraticRadiusMult_bLightAttenuation);
}
}   // namespace f4m_1429c4540

// @f4 0x1429c45b0
namespace f4m_1429c45b0 {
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

extern Setting DAT_1436e3b08;
void DestroyINISetting_fQuadraticValue_bLightAttenuation();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fQuadraticValue:bLightAttenuation"
void InitINISetting_fQuadraticValue_bLightAttenuation()
{
    INISettingCollection::Register(&DAT_1436e3b08, 16.0f);
    FUN_142936bcc(DestroyINISetting_fQuadraticValue_bLightAttenuation);
}
}   // namespace f4m_1429c45b0

// @f4 0x1429c4620
namespace f4m_1429c4620 {
extern float DAT_1458e3750;
extern float DAT_142c494e8;
extern float DAT_1458e375c;

void FUN_1429c4620()
{
	DAT_1458e375c = DAT_142c494e8 * DAT_1458e3750;
}
}   // namespace f4m_1429c4620

// @f4 0x1429c4640
namespace f4m_1429c4640 {
extern float DAT_1436e3a74;
extern float DAT_1458e3750;

void FUN_1429c4640()
{
    DAT_1458e3750 = DAT_1436e3a74;
}
}   // namespace f4m_1429c4640

// @f4 0x1429c4660
namespace f4m_1429c4660 {
extern unsigned char DAT_1458e3748[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c4660()
{
	FUN_1414a5bf0(DAT_1458e3748, 0);
}
}   // namespace f4m_1429c4660

// @f4 0x1429c4670
namespace f4m_1429c4670 {
extern unsigned char DAT_1458e3768[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b645d0();

void FUN_1429c4670()
{
    FUN_1402d1b70(DAT_1458e3768, "LightBoxLink_DO", 4, "Keyword for linking a light to a light box");
    FUN_142936bcc(FUN_142b645d0);
}
}   // namespace f4m_1429c4670

// @f4 0x1429c46b0
namespace f4m_1429c46b0 {
extern unsigned char DAT_1458e37a0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b645e0();

void FUN_1429c46b0()
{
    FUN_1402d1b70(DAT_1458e37a0, "Light Equip Slot", 0x7c, "Default Equip Slot for lights");
    FUN_142936bcc(FUN_142b645e0);
}
}   // namespace f4m_1429c46b0

// @f4 0x1429c46f0
namespace f4m_1429c46f0 {
extern unsigned char DAT_1458e3742[];

typedef void (*GetComponentsFunc)(void*, unsigned int);

void __fastcall FUN_140151e10(void* a1, unsigned char a2, GetComponentsFunc a3);
void FUN_140322280(void);

void __fastcall FUN_1429c46f0(void)
{
    FUN_140151e10(DAT_1458e3742, 0x22u, (GetComponentsFunc)FUN_140322280);
}
}   // namespace f4m_1429c46f0

// @f4 0x1429c4710
namespace f4m_1429c4710 {
extern unsigned char DAT_1458e3741;
unsigned char FUN_140321fa0();

void FUN_1429c4710()
{
    DAT_1458e3741 = FUN_140321fa0();
}
}   // namespace f4m_1429c4710

// @f4 0x1429c4850
namespace f4m_1429c4850 {
extern float DAT_1436e3ab8;
extern float DAT_1458e3764;

float FUN_1429c4850()
{
    DAT_1458e3764 = 1.0f / DAT_1436e3ab8;
    return 1.0f / DAT_1436e3ab8;
}
}   // namespace f4m_1429c4850

// @f4 0x1429c4870
namespace f4m_1429c4870 {
extern float DAT_1458e375c;
extern float DAT_1458e3760;

void FUN_1429c4870()
{
    DAT_1458e3760 = DAT_1458e375c;
}
}   // namespace f4m_1429c4870

// @f4 0x1429c4890
namespace f4m_1429c4890 {
extern float DAT_1458e3750;
extern float DAT_1458e3754;

void FUN_1429c4890()
{
    DAT_1458e3754 = DAT_1458e3750;
}
}   // namespace f4m_1429c4890

// @f4 0x1429c48b0
namespace f4m_1429c48b0 {
extern float DAT_1458e3750;
extern float DAT_1458e3758;

void FUN_1429c48b0()
{
    DAT_1458e3758 = DAT_1458e3750;
}
}   // namespace f4m_1429c48b0

// @f4 0x1429c48d0
namespace f4m_1429c48d0 {
extern void* DAT_1436e3bc8;
extern void* DAT_142c79978[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b646b0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c48d0()
{
	FUN_140151bd0(0x22, &DAT_1436e3bc8);
	DAT_1436e3bc8 = DAT_142c79978;
	FUN_142936bcc(FUN_142b646b0);
}
}   // namespace f4m_1429c48d0

// @f4 0x1429c4900
namespace f4m_1429c4900 {
extern "C" float DAT_1458e3764;
extern "C" float DAT_1458e37f0;
extern "C" float DAT_1458e37f4;
extern "C" float DAT_1458e37f8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c4900()
{
    float v = DAT_1458e3764;
    DAT_1458e37f0 = v;
    DAT_1458e37f4 = v;
    DAT_1458e37f8 = v;
}
}   // namespace f4m_1429c4900

// @f4 0x1429c4930
namespace f4m_1429c4930 {
extern "C" float DAT_1436e3ab8;
extern "C" float DAT_1458e37e0;
extern "C" float DAT_1458e37e4;
extern "C" float DAT_1458e37e8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c4930()
{
    float v = DAT_1436e3ab8;
    DAT_1458e37e0 = v;
    DAT_1458e37e4 = v;
    DAT_1458e37e8 = v;
}
}   // namespace f4m_1429c4930

// @f4 0x1429c4960
namespace f4m_1429c4960 {
extern unsigned char DAT_1438cd038[];
void FUN_142b646e0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429c4960() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b646e0);
}
}   // namespace f4m_1429c4960

// @f4 0x1429c4990
namespace f4m_1429c4990 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429c4990(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429c4990

// @f4 0x1429c49a0
namespace f4m_1429c49a0 {
extern uint8_t DAT_142b64740;
void* FUN_142936bcc(void*);

void* FUN_1429c49a0(void) {
    return FUN_142936bcc(&DAT_142b64740);
}
}   // namespace f4m_1429c49a0

// @f4 0x1429c49b0
namespace f4m_1429c49b0 {
extern uint8_t DAT_142b64750;
void* FUN_142936bcc(void*);

void* FUN_1429c49b0(void) {
    return FUN_142936bcc(&DAT_142b64750);
}
}   // namespace f4m_1429c49b0

// @f4 0x1429c49c0
namespace f4m_1429c49c0 {
extern uint8_t DAT_142b64760;
void* FUN_142936bcc(void*);

void* FUN_1429c49c0(void) {
    return FUN_142936bcc(&DAT_142b64760);
}
}   // namespace f4m_1429c49c0

// @f4 0x1429c49d0
namespace f4m_1429c49d0 {
extern uint8_t DAT_142b64770;
void* FUN_142936bcc(void*);

void* FUN_1429c49d0(void) {
    return FUN_142936bcc(&DAT_142b64770);
}
}   // namespace f4m_1429c49d0

// @f4 0x1429c49e0
namespace f4m_1429c49e0 {
extern uint8_t DAT_142b64780;
void* FUN_142936bcc(void*);

void* FUN_1429c49e0(void) {
    return FUN_142936bcc(&DAT_142b64780);
}
}   // namespace f4m_1429c49e0

// @f4 0x1429c49f0
namespace f4m_1429c49f0 {
extern uint8_t DAT_142b64790;
void* FUN_142936bcc(void*);

void* FUN_1429c49f0(void) {
    return FUN_142936bcc(&DAT_142b64790);
}
}   // namespace f4m_1429c49f0

// @f4 0x1429c4a00
namespace f4m_1429c4a00 {
extern float DAT_1458e3810;
extern float DAT_142c494e8;
extern float DAT_1458e381c;

void FUN_1429c4a00()
{
	DAT_1458e381c = DAT_142c494e8 * DAT_1458e3810;
}
}   // namespace f4m_1429c4a00

// @f4 0x1429c4a20
namespace f4m_1429c4a20 {
extern float DAT_1436e3cc8;
extern float DAT_1458e3810;

void FUN_1429c4a20()
{
    DAT_1458e3810 = DAT_1436e3cc8;
}
}   // namespace f4m_1429c4a20

// @f4 0x1429c4a40
namespace f4m_1429c4a40 {
extern unsigned char DAT_1458e3808[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c4a40()
{
	FUN_1414a5bf0(DAT_1458e3808, 0);
}
}   // namespace f4m_1429c4a40

// @f4 0x1429c4a50
namespace f4m_1429c4a50 {
extern float DAT_1436e3d04;
extern float DAT_1458e3828;

float FUN_1429c4a50()
{
    DAT_1458e3828 = 1.0f / DAT_1436e3d04;
    return 1.0f / DAT_1436e3d04;
}
}   // namespace f4m_1429c4a50

// @f4 0x1429c4a70
namespace f4m_1429c4a70 {
extern float DAT_1458e381c;
extern float DAT_1458e3820;

void FUN_1429c4a70()
{
    DAT_1458e3820 = DAT_1458e381c;
}
}   // namespace f4m_1429c4a70

// @f4 0x1429c4a90
namespace f4m_1429c4a90 {
extern float DAT_1458e381c;
extern float DAT_1458e3824;

void FUN_1429c4a90()
{
    DAT_1458e3824 = DAT_1458e381c;
}
}   // namespace f4m_1429c4a90

// @f4 0x1429c4ab0
namespace f4m_1429c4ab0 {
extern float DAT_1458e3810;
extern float DAT_1458e3814;

void FUN_1429c4ab0()
{
    DAT_1458e3814 = DAT_1458e3810;
}
}   // namespace f4m_1429c4ab0

// @f4 0x1429c4ad0
namespace f4m_1429c4ad0 {
extern float DAT_1458e3810;
extern float DAT_1458e3818;

void FUN_1429c4ad0()
{
    DAT_1458e3818 = DAT_1458e3810;
}
}   // namespace f4m_1429c4ad0

// @f4 0x1429c4af0
namespace f4m_1429c4af0 {
extern "C" float DAT_1458e3828;
extern "C" float DAT_1458e3840;
extern "C" float DAT_1458e3844;
extern "C" float DAT_1458e3848;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c4af0()
{
    float v = DAT_1458e3828;
    DAT_1458e3840 = v;
    DAT_1458e3844 = v;
    DAT_1458e3848 = v;
}
}   // namespace f4m_1429c4af0

// @f4 0x1429c4b20
namespace f4m_1429c4b20 {
extern "C" float DAT_1436e3d04;
extern "C" float DAT_1458e3830;
extern "C" float DAT_1458e3834;
extern "C" float DAT_1458e3838;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c4b20()
{
    float v = DAT_1436e3d04;
    DAT_1458e3830 = v;
    DAT_1458e3834 = v;
    DAT_1458e3838 = v;
}
}   // namespace f4m_1429c4b20

// @f4 0x1429c4b50
namespace f4m_1429c4b50 {
extern unsigned char DAT_1438cd038[];
void FUN_142b647a0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429c4b50() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b647a0);
}
}   // namespace f4m_1429c4b50

// @f4 0x1429c4b80
namespace f4m_1429c4b80 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429c4b80(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429c4b80

// @f4 0x1429c4b90
namespace f4m_1429c4b90 {
extern uint8_t DAT_142b64800;
void* FUN_142936bcc(void*);

void* FUN_1429c4b90(void) {
    return FUN_142936bcc(&DAT_142b64800);
}
}   // namespace f4m_1429c4b90

// @f4 0x1429c4ba0
namespace f4m_1429c4ba0 {
extern uint8_t DAT_142b64810;
void* FUN_142936bcc(void*);

void* FUN_1429c4ba0(void) {
    return FUN_142936bcc(&DAT_142b64810);
}
}   // namespace f4m_1429c4ba0

// @f4 0x1429c4bb0
namespace f4m_1429c4bb0 {
extern uint8_t DAT_142b64820;
void* FUN_142936bcc(void*);

void* FUN_1429c4bb0(void) {
    return FUN_142936bcc(&DAT_142b64820);
}
}   // namespace f4m_1429c4bb0

// @f4 0x1429c4bc0
namespace f4m_1429c4bc0 {
extern uint8_t DAT_142b64830;
void* FUN_142936bcc(void*);

void* FUN_1429c4bc0(void) {
    return FUN_142936bcc(&DAT_142b64830);
}
}   // namespace f4m_1429c4bc0

// @f4 0x1429c4bd0
namespace f4m_1429c4bd0 {
extern uint8_t DAT_142b64840;
void* FUN_142936bcc(void*);

void* FUN_1429c4bd0(void) {
    return FUN_142936bcc(&DAT_142b64840);
}
}   // namespace f4m_1429c4bd0

// @f4 0x1429c4be0
namespace f4m_1429c4be0 {
extern uint8_t DAT_142b64850;
void* FUN_142936bcc(void*);

void* FUN_1429c4be0(void) {
    return FUN_142936bcc(&DAT_142b64850);
}
}   // namespace f4m_1429c4be0

// @f4 0x1429c4bf0
namespace f4m_1429c4bf0 {
extern float DAT_1458e3868;
extern const float DAT_142c494e8;
extern float DAT_1458e3874;

// Static initialiser: derives one value from another by a constant scale.
void FUN_1429c4bf0()
{
    DAT_1458e3874 = DAT_142c494e8 * DAT_1458e3868;
}
}   // namespace f4m_1429c4bf0

// @f4 0x1429c4c10
namespace f4m_1429c4c10 {
extern float DAT_1436e3d30;
extern float DAT_1458e3868;

void FUN_1429c4c10()
{
    DAT_1458e3868 = DAT_1436e3d30;
}
}   // namespace f4m_1429c4c10

// @f4 0x1429c4c30
namespace f4m_1429c4c30 {
extern unsigned char DAT_1458e3860[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c4c30()
{
	FUN_1414a5bf0(DAT_1458e3860, 0);
}
}   // namespace f4m_1429c4c30

// @f4 0x1429c4c40
namespace f4m_1429c4c40 {
extern uint8_t DAT_142b64860;
void* FUN_142936bcc(void*);

void* FUN_1429c4c40(void) {
    return FUN_142936bcc(&DAT_142b64860);
}
}   // namespace f4m_1429c4c40

// @f4 0x1429c4c50
namespace f4m_1429c4c50 {
extern uint8_t DAT_142b64870;
void* FUN_142936bcc(void*);

void* FUN_1429c4c50(void) {
    return FUN_142936bcc(&DAT_142b64870);
}
}   // namespace f4m_1429c4c50

// @f4 0x1429c4c60
namespace f4m_1429c4c60 {
extern unsigned char DAT_1458e3884[];
void FUN_140151e10(void*, unsigned char, void (*)());
void FUN_1403299b0();

void FUN_1429c4c60()
{
    FUN_140151e10(DAT_1458e3884, 0x1b, FUN_1403299b0);
}
}   // namespace f4m_1429c4c60

// @f4 0x1429c4c80
namespace f4m_1429c4c80 {
extern float DAT_1436e3d6c;
extern float DAT_1458e387c;

float FUN_1429c4c80()
{
    DAT_1458e387c = 1.0f / DAT_1436e3d6c;
    return 1.0f / DAT_1436e3d6c;
}
}   // namespace f4m_1429c4c80

// @f4 0x1429c4ca0
namespace f4m_1429c4ca0 {
extern float DAT_1458e3874;
extern float DAT_1458e3878;

void FUN_1429c4ca0()
{
    DAT_1458e3878 = DAT_1458e3874;
}
}   // namespace f4m_1429c4ca0

// @f4 0x1429c4cc0
namespace f4m_1429c4cc0 {
extern float DAT_1458e3874;
extern float DAT_1458e3880;

void FUN_1429c4cc0()
{
    DAT_1458e3880 = DAT_1458e3874;
}
}   // namespace f4m_1429c4cc0

// @f4 0x1429c4ce0
namespace f4m_1429c4ce0 {
extern float DAT_1458e3868;
extern float DAT_1458e386c;

void FUN_1429c4ce0()
{
    DAT_1458e386c = DAT_1458e3868;
}
}   // namespace f4m_1429c4ce0

// @f4 0x1429c4d00
namespace f4m_1429c4d00 {
extern float DAT_1458e3868;
extern float DAT_1458e3870;

void FUN_1429c4d00()
{
    DAT_1458e3870 = DAT_1458e3868;
}
}   // namespace f4m_1429c4d00

// @f4 0x1429c4d20
namespace f4m_1429c4d20 {
extern unsigned char DAT_1458e3888[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b64880();

void FUN_1429c4d20()
{
    FUN_1402d1b70(DAT_1458e3888, "ActivatorIsSwitch", 4, "Keyword to signify whether an Activator is a switch.");
    FUN_142936bcc(FUN_142b64880);
}
}   // namespace f4m_1429c4d20

// @f4 0x1429c4d60
namespace f4m_1429c4d60 {
extern void* DAT_1436e3d88;
extern void* DAT_142c7ad28[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b64890();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c4d60()
{
	FUN_140151bd0(0x1b, &DAT_1436e3d88);
	DAT_1436e3d88 = DAT_142c7ad28;
	FUN_142936bcc(FUN_142b64890);
}
}   // namespace f4m_1429c4d60

// @f4 0x1429c4df0
namespace f4m_1429c4df0 {
extern "C" float DAT_1458e387c;
extern "C" float DAT_1458e38d0;
extern "C" float DAT_1458e38d4;
extern "C" float DAT_1458e38d8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c4df0()
{
    float v = DAT_1458e387c;
    DAT_1458e38d0 = v;
    DAT_1458e38d4 = v;
    DAT_1458e38d8 = v;
}
}   // namespace f4m_1429c4df0

// @f4 0x1429c4e20
namespace f4m_1429c4e20 {
extern "C" float DAT_1436e3d6c;
extern "C" float DAT_1458e38c0;
extern "C" float DAT_1458e38c4;
extern "C" float DAT_1458e38c8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c4e20()
{
    float v = DAT_1436e3d6c;
    DAT_1458e38c0 = v;
    DAT_1458e38c4 = v;
    DAT_1458e38c8 = v;
}
}   // namespace f4m_1429c4e20

// @f4 0x1429c4e50
namespace f4m_1429c4e50 {
// Static initializer of the TESObjectANIO object factory: constructs it in place (registering it for form type
// 0x56) and registers its exit-time teardown.

class TESObjectANIO;  // src: RTTI
class IFormFactory;

void FUN_140151bd0(uint8_t a_formType, IFormFactory* a_factory) throw();

class __declspec(novtable) IFormFactory  // src: RTTI
{
public:
	virtual void* Create();
};

template <class T, int FORM_TYPE>
class __declspec(novtable) ConcreteFormFactory : public IFormFactory  // src: RTTI
{
public:
	ConcreteFormFactory() { FUN_140151bd0((uint8_t)FORM_TYPE, this); }

	virtual void* Create();
};

template <class T, int FORM_TYPE, int UNK1, int UNK2>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE>  // src: RTTI
{
public:
	virtual void* Create();
};

extern ConcreteObjectFormFactory<TESObjectANIO, 0x56, 0x1C, 4> DAT_1436e3f18;

void FUN_142b64900();
int FUN_142936bcc(void (*a_func)());

void FUN_1429c4e50()
{
	new (&DAT_1436e3f18) ConcreteObjectFormFactory<TESObjectANIO, 0x56, 0x1C, 4>();
	FUN_142936bcc(FUN_142b64900);
}
}   // namespace f4m_1429c4e50

// @f4 0x1429c4f00
namespace f4m_1429c4f00 {
extern float DAT_1458e38e8;
extern float DAT_142c494e8;
extern float DAT_1458e38f4;

void FUN_1429c4f00()
{
	DAT_1458e38f4 = DAT_142c494e8 * DAT_1458e38e8;
}
}   // namespace f4m_1429c4f00

// @f4 0x1429c4f20
namespace f4m_1429c4f20 {
extern float DAT_1436e3fe8;
extern float DAT_1458e38e8;

void FUN_1429c4f20()
{
    DAT_1458e38e8 = DAT_1436e3fe8;
}
}   // namespace f4m_1429c4f20

// @f4 0x1429c4f40
namespace f4m_1429c4f40 {
extern unsigned char DAT_1458e38e0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c4f40()
{
	FUN_1414a5bf0(DAT_1458e38e0, 0);
}
}   // namespace f4m_1429c4f40
