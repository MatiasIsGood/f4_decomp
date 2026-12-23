// src/f4staging/f4blk_1429c0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429c2050
namespace f4m_1429c2050 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e20e0[];
void FUN_1400240b0();
void FUN_142b63260();
int FUN_142936bcc(void (*callback)());

// src: string sRankSuffix10; registers the game setting and its exit handler.
int RegisterSRankSuffix10() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e20e0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b63260);
}
}   // namespace f4m_1429c2050

// @f4 0x1429c20b0
namespace f4m_1429c20b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e20f8[];
void FUN_1400240b0();
void FUN_142b632a0();
int FUN_142936bcc(void (*callback)());

// src: string sRankSuffixXX; registers the game setting and its exit handler.
int RegisterSRankSuffixXX() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e20f8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b632a0);
}
}   // namespace f4m_1429c20b0

// @f4 0x1429c2160
namespace f4m_1429c2160 {
extern unsigned char DAT_1458e3080[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c2160()
{
	FUN_1414a5bf0(DAT_1458e3080, 0);
}
}   // namespace f4m_1429c2160

// @f4 0x1429c2170
namespace f4m_1429c2170 {
extern void* DAT_1436e2258;
extern void* DAT_142c72218[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b63360();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c2170()
{
	FUN_140151bd0(0x80, &DAT_1436e2258);
	DAT_1436e2258 = DAT_142c72218;
	FUN_142936bcc(FUN_142b63360);
}
}   // namespace f4m_1429c2170

// @f4 0x1429c21e0
namespace f4m_1429c21e0 {
extern unsigned char DAT_1458e3088[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c21e0()
{
	FUN_1414a5bf0(DAT_1458e3088, 0);
}
}   // namespace f4m_1429c21e0

// @f4 0x1429c21f0
namespace f4m_1429c21f0 {
extern void* DAT_1436e2320;
extern void* DAT_142c72518[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b633d0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c21f0()
{
	FUN_140151bd0(0x8b, &DAT_1436e2320);
	DAT_1436e2320 = DAT_142c72518;
	FUN_142936bcc(FUN_142b633d0);
}
}   // namespace f4m_1429c21f0

// @f4 0x1429c22e0
namespace f4m_1429c22e0 {
extern float DAT_1458e3098;
extern float DAT_142c494e8;
extern float DAT_1458e30a4;

void FUN_1429c22e0()
{
	DAT_1458e30a4 = DAT_142c494e8 * DAT_1458e3098;
}
}   // namespace f4m_1429c22e0

// @f4 0x1429c2300
namespace f4m_1429c2300 {
extern float DAT_1436e23f8;
extern float DAT_1458e3098;

void FUN_1429c2300()
{
    DAT_1458e3098 = DAT_1436e23f8;
}
}   // namespace f4m_1429c2300

// @f4 0x1429c2320
namespace f4m_1429c2320 {
extern unsigned char DAT_1458e30b0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b63490();

void FUN_1429c2320()
{
    FUN_1402d1b70(DAT_1458e30b0, "DefaultRicochetSound_DO", 0x84, "Default sound played when a projectile ricochets.");
    FUN_142936bcc(FUN_142b63490);
}
}   // namespace f4m_1429c2320

// @f4 0x1429c2360
namespace f4m_1429c2360 {
extern unsigned char DAT_1458e3090[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c2360()
{
	FUN_1414a5bf0(DAT_1458e3090, 0);
}
}   // namespace f4m_1429c2360

// @f4 0x1429c2530
namespace f4m_1429c2530 {
extern float DAT_1436e242c;
extern float DAT_1458e30ac;

float FUN_1429c2530()
{
    DAT_1458e30ac = 1.0f / DAT_1436e242c;
    return 1.0f / DAT_1436e242c;
}
}   // namespace f4m_1429c2530

// @f4 0x1429c25c0
namespace f4m_1429c25c0 {
extern float DAT_1458e30a4;
extern float DAT_1458e30a8;

void FUN_1429c25c0()
{
    DAT_1458e30a8 = DAT_1458e30a4;
}
}   // namespace f4m_1429c25c0

// @f4 0x1429c25e0
namespace f4m_1429c25e0 {
extern float DAT_1458e3098;
extern float DAT_1458e309c;

void FUN_1429c25e0()
{
    DAT_1458e309c = DAT_1458e3098;
}
}   // namespace f4m_1429c25e0

// @f4 0x1429c2600
namespace f4m_1429c2600 {
extern float DAT_1458e3098;
extern float DAT_1458e30a0;

void FUN_1429c2600()
{
    DAT_1458e30a0 = DAT_1458e3098;
}
}   // namespace f4m_1429c2600

// @f4 0x1429c2620
namespace f4m_1429c2620 {
extern void* DAT_1436e2430;
extern void* DAT_142c72b58[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b635e0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c2620()
{
	FUN_140151bd0(0x33, &DAT_1436e2430);
	DAT_1436e2430 = DAT_142c72b58;
	FUN_142936bcc(FUN_142b635e0);
}
}   // namespace f4m_1429c2620

// @f4 0x1429c2650
namespace f4m_1429c2650 {
extern "C" float DAT_1458e30ac;
extern "C" float DAT_1458e3100;
extern "C" float DAT_1458e3104;
extern "C" float DAT_1458e3108;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c2650()
{
    float v = DAT_1458e30ac;
    DAT_1458e3100 = v;
    DAT_1458e3104 = v;
    DAT_1458e3108 = v;
}
}   // namespace f4m_1429c2650

// @f4 0x1429c2680
namespace f4m_1429c2680 {
extern "C" float DAT_1436e242c;
extern "C" float DAT_1458e30f0;
extern "C" float DAT_1458e30f4;
extern "C" float DAT_1458e30f8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c2680()
{
    float v = DAT_1436e242c;
    DAT_1458e30f0 = v;
    DAT_1458e30f4 = v;
    DAT_1458e30f8 = v;
}
}   // namespace f4m_1429c2680

// @f4 0x1429c26b0
namespace f4m_1429c26b0 {
extern uint8_t DAT_142b63610;
void* FUN_142936bcc(void*);

void* FUN_1429c26b0(void) {
    return FUN_142936bcc(&DAT_142b63610);
}
}   // namespace f4m_1429c26b0

// @f4 0x1429c26c0
namespace f4m_1429c26c0 {
extern uint8_t DAT_142b63620;
void* FUN_142936bcc(void*);

void* FUN_1429c26c0(void) {
    return FUN_142936bcc(&DAT_142b63620);
}
}   // namespace f4m_1429c26c0

// @f4 0x1429c26d0
namespace f4m_1429c26d0 {
extern uint8_t DAT_142b63630;
void* FUN_142936bcc(void*);

void* FUN_1429c26d0(void) {
    return FUN_142936bcc(&DAT_142b63630);
}
}   // namespace f4m_1429c26d0

// @f4 0x1429c26e0
namespace f4m_1429c26e0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_141ba6400(void* object, const char* name, void* data);

extern unsigned char DAT_1458e3120[];
extern unsigned char DAT_146721a10[];

void FUN_1429c26e0()
{
    FUN_141ba6400(DAT_1458e3120, "BSFadeNode", DAT_146721a10);
}
}   // namespace f4m_1429c26e0

// @f4 0x1429c2700
namespace f4m_1429c2700 {
extern unsigned char DAT_1458e3110[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c2700()
{
	FUN_1414a5bf0(DAT_1458e3110, 0);
}
}   // namespace f4m_1429c2700

// @f4 0x1429c2710
namespace f4m_1429c2710 {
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
extern Setting DAT_1436e25c8;   // INISetting "bCombineStaticCollectionArtOnClone:General"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b63640();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bCombineStaticCollectionArtOnClone:General": registers it with the INISettingCollection.
// src: STRING "bCombineStaticCollectionArtOnClone:General" (the key of the setting at DAT_1436e25c8)
void InitINISetting_bCombineStaticCollectionArtOnClone_General()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436e25c8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b63640);
}
}   // namespace f4m_1429c2710

// @f4 0x1429c2770
namespace f4m_1429c2770 {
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
extern Setting DAT_1436e25b0;   // INISetting "bMergeHavokShape:General"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b63680();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bMergeHavokShape:General": registers it with the INISettingCollection.
// src: STRING "bMergeHavokShape:General" (the key of the setting at DAT_1436e25b0)
void InitINISetting_bMergeHavokShape_General()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436e25b0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b63680);
}
}   // namespace f4m_1429c2770

// @f4 0x1429c27d0
namespace f4m_1429c27d0 {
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
extern Setting DAT_1436e2598;   // INISetting "bUsePreCreatedSCOL:General"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b636c0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUsePreCreatedSCOL:General": registers it with the INISettingCollection.
// src: STRING "bUsePreCreatedSCOL:General" (the key of the setting at DAT_1436e2598)
void InitINISetting_bUsePreCreatedSCOL_General()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436e2598);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b636c0);
}
}   // namespace f4m_1429c27d0

// @f4 0x1429c2830
namespace f4m_1429c2830 {
extern float DAT_1436e2584;
extern float DAT_1458e3118;

float FUN_1429c2830()
{
    DAT_1458e3118 = 1.0f / DAT_1436e2584;
    return 1.0f / DAT_1436e2584;
}
}   // namespace f4m_1429c2830

// @f4 0x1429c2850
namespace f4m_1429c2850 {
extern void* DAT_1436e2588;
extern void* DAT_142c731e8[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b63700();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c2850()
{
	FUN_140151bd0(0x25, &DAT_1436e2588);
	DAT_1436e2588 = DAT_142c731e8;
	FUN_142936bcc(FUN_142b63700);
}
}   // namespace f4m_1429c2850

// @f4 0x1429c2880
namespace f4m_1429c2880 {
extern "C" float DAT_1458e3118;
extern "C" float DAT_1458e3140;
extern "C" float DAT_1458e3144;
extern "C" float DAT_1458e3148;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c2880()
{
    float v = DAT_1458e3118;
    DAT_1458e3140 = v;
    DAT_1458e3144 = v;
    DAT_1458e3148 = v;
}
}   // namespace f4m_1429c2880

// @f4 0x1429c28b0
namespace f4m_1429c28b0 {
extern "C" float DAT_1436e2584;
extern "C" float DAT_1458e3130;
extern "C" float DAT_1458e3134;
extern "C" float DAT_1458e3138;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c28b0()
{
    float v = DAT_1436e2584;
    DAT_1458e3130 = v;
    DAT_1458e3134 = v;
    DAT_1458e3138 = v;
}
}   // namespace f4m_1429c28b0

// @f4 0x1429c28e0
namespace f4m_1429c28e0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b63730();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429c28e0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b63730);
}
}   // namespace f4m_1429c28e0

// @f4 0x1429c2910
namespace f4m_1429c2910 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429c2910(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429c2910

// @f4 0x1429c2920
namespace f4m_1429c2920 {
extern uint8_t DAT_142b63790;
void* FUN_142936bcc(void*);

void* FUN_1429c2920(void) {
    return FUN_142936bcc(&DAT_142b63790);
}
}   // namespace f4m_1429c2920

// @f4 0x1429c2930
namespace f4m_1429c2930 {
extern uint8_t DAT_142b637a0;
void* FUN_142936bcc(void*);

void* FUN_1429c2930(void) {
    return FUN_142936bcc(&DAT_142b637a0);
}
}   // namespace f4m_1429c2930

// @f4 0x1429c2940
namespace f4m_1429c2940 {
extern uint8_t DAT_142b637b0;
void* FUN_142936bcc(void*);

void* FUN_1429c2940(void) {
    return FUN_142936bcc(&DAT_142b637b0);
}
}   // namespace f4m_1429c2940

// @f4 0x1429c2950
namespace f4m_1429c2950 {
extern uint8_t DAT_142b637c0;
void* FUN_142936bcc(void*);

void* FUN_1429c2950(void) {
    return FUN_142936bcc(&DAT_142b637c0);
}
}   // namespace f4m_1429c2950

// @f4 0x1429c2960
namespace f4m_1429c2960 {
extern float DAT_1458e3158;
extern float DAT_142c494e8;
extern float DAT_1458e3164;

void FUN_1429c2960()
{
	DAT_1458e3164 = DAT_142c494e8 * DAT_1458e3158;
}
}   // namespace f4m_1429c2960

// @f4 0x1429c2980
namespace f4m_1429c2980 {
extern float DAT_1436e27dc;
extern float DAT_1458e3158;

void FUN_1429c2980()
{
    DAT_1458e3158 = DAT_1436e27dc;
}
}   // namespace f4m_1429c2980

// @f4 0x1429c29a0
namespace f4m_1429c29a0 {
extern unsigned char DAT_1458e3150[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c29a0()
{
	FUN_1414a5bf0(DAT_1458e3150, 0);
}
}   // namespace f4m_1429c29a0

// @f4 0x1429c29b0
namespace f4m_1429c29b0 {
extern float DAT_1436e2818;
extern float DAT_1458e316c;

float FUN_1429c29b0()
{
    DAT_1458e316c = 1.0f / DAT_1436e2818;
    return 1.0f / DAT_1436e2818;
}
}   // namespace f4m_1429c29b0

// @f4 0x1429c29d0
namespace f4m_1429c29d0 {
extern float DAT_1458e3164;
extern float DAT_1458e3168;

void FUN_1429c29d0()
{
    DAT_1458e3168 = DAT_1458e3164;
}
}   // namespace f4m_1429c29d0

// @f4 0x1429c29f0
namespace f4m_1429c29f0 {
extern float DAT_1458e3164;
extern float DAT_1458e3170;

void FUN_1429c29f0()
{
    DAT_1458e3170 = DAT_1458e3164;
}
}   // namespace f4m_1429c29f0

// @f4 0x1429c2a10
namespace f4m_1429c2a10 {
extern float DAT_1458e3158;
extern float DAT_1458e315c;

void FUN_1429c2a10()
{
    DAT_1458e315c = DAT_1458e3158;
}
}   // namespace f4m_1429c2a10

// @f4 0x1429c2a30
namespace f4m_1429c2a30 {
extern float DAT_1458e3158;
extern float DAT_1458e3160;

void FUN_1429c2a30()
{
    DAT_1458e3160 = DAT_1458e3158;
}
}   // namespace f4m_1429c2a30

// @f4 0x1429c2a50
namespace f4m_1429c2a50 {
extern const unsigned char DAT_142c73d68[]; // src: PDB 1.10.155 (ConcreteObjectFormFactory<BGSTalkingActivator,28,33,0>::vftable)
extern unsigned __int64 DAT_1436e2820; // src: PDB 1.10.155 (sTalkingActivatorFactory)

void FUN_140151bd0(unsigned char formType, void* factory); // src: PDB 1.10.155 (IFormFactory::RegisterFormFactory)
__int64 FUN_142936bcc(__int64 func); // src: PDB 1.10.155 (atexit)
void FUN_142b637d0(void); // src: PDB 1.10.155 (dynamic atexit destructor for sTalkingActivatorFactory)

// src: PDB 1.10.155 (anonymous namespace dynamic initializer for sTalkingActivatorFactory)
__int64 FUN_1429c2a50()
{
    FUN_140151bd0(0x1Cu, &DAT_1436e2820);
    DAT_1436e2820 = (unsigned __int64)DAT_142c73d68;
    return FUN_142936bcc((__int64)FUN_142b637d0);
}
}   // namespace f4m_1429c2a50

// @f4 0x1429c2a80
namespace f4m_1429c2a80 {
extern "C" float DAT_1458e316c;
extern "C" float DAT_1458e3190;
extern "C" float DAT_1458e3194;
extern "C" float DAT_1458e3198;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c2a80()
{
    float v = DAT_1458e316c;
    DAT_1458e3190 = v;
    DAT_1458e3194 = v;
    DAT_1458e3198 = v;
}
}   // namespace f4m_1429c2a80

// @f4 0x1429c2ab0
namespace f4m_1429c2ab0 {
extern "C" float DAT_1436e2818;
extern "C" float DAT_1458e3180;
extern "C" float DAT_1458e3184;
extern "C" float DAT_1458e3188;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c2ab0()
{
    float v = DAT_1436e2818;
    DAT_1458e3180 = v;
    DAT_1458e3184 = v;
    DAT_1458e3188 = v;
}
}   // namespace f4m_1429c2ab0

// @f4 0x1429c2ae0
namespace f4m_1429c2ae0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b63800();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429c2ae0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b63800);
}
}   // namespace f4m_1429c2ae0

// @f4 0x1429c2b10
namespace f4m_1429c2b10 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429c2b10(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429c2b10

// @f4 0x1429c2b20
namespace f4m_1429c2b20 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429c2b20()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_1429c2b20

// @f4 0x1429c2b70
namespace f4m_1429c2b70 {
extern uint8_t DAT_142b63860;
void* FUN_142936bcc(void*);

void* FUN_1429c2b70(void) {
    return FUN_142936bcc(&DAT_142b63860);
}
}   // namespace f4m_1429c2b70

// @f4 0x1429c2b80
namespace f4m_1429c2b80 {
extern uint8_t DAT_142b63870;
void* FUN_142936bcc(void*);

void* FUN_1429c2b80(void) {
    return FUN_142936bcc(&DAT_142b63870);
}
}   // namespace f4m_1429c2b80

// @f4 0x1429c2b90
namespace f4m_1429c2b90 {
extern uint8_t DAT_142b63880;
void* FUN_142936bcc(void*);

void* FUN_1429c2b90(void) {
    return FUN_142936bcc(&DAT_142b63880);
}
}   // namespace f4m_1429c2b90

// @f4 0x1429c2ba0
namespace f4m_1429c2ba0 {
extern uint8_t DAT_142b63890;
void* FUN_142936bcc(void*);

void* FUN_1429c2ba0(void) {
    return FUN_142936bcc(&DAT_142b63890);
}
}   // namespace f4m_1429c2ba0

// @f4 0x1429c2bb0
namespace f4m_1429c2bb0 {
extern float DAT_1458e31ac;
extern float DAT_142c494e8;
extern float DAT_1458e31b8;

void FUN_1429c2bb0()
{
	DAT_1458e31b8 = DAT_142c494e8 * DAT_1458e31ac;
}
}   // namespace f4m_1429c2bb0

// @f4 0x1429c2bd0
namespace f4m_1429c2bd0 {
extern float DAT_1436e29b0;
extern float DAT_1458e31ac;

void FUN_1429c2bd0()
{
    DAT_1458e31ac = DAT_1436e29b0;
}
}   // namespace f4m_1429c2bd0

// @f4 0x1429c2bf0
namespace f4m_1429c2bf0 {
extern unsigned char DAT_1458e31a0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c2bf0()
{
	FUN_1414a5bf0(DAT_1458e31a0, 0);
}
}   // namespace f4m_1429c2bf0

// @f4 0x1429c2c00
namespace f4m_1429c2c00 {
extern unsigned char DAT_1458e31c4[];
void FUN_140151e10(void*, unsigned char, void (*)());
void FUN_140308690();

void FUN_1429c2c00()
{
    FUN_140151e10(DAT_1458e31c4, 0x37, FUN_140308690);
}
}   // namespace f4m_1429c2c00

// @f4 0x1429c2c20
namespace f4m_1429c2c20 {
extern float DAT_1436e29c0;
extern float DAT_1458e31a8;

float FUN_1429c2c20()
{
    DAT_1458e31a8 = 1.0f / DAT_1436e29c0;
    return 1.0f / DAT_1436e29c0;
}
}   // namespace f4m_1429c2c20

// @f4 0x1429c2cb0
namespace f4m_1429c2cb0 {
extern float DAT_1458e31b8;
extern float DAT_1458e31bc;

void FUN_1429c2cb0()
{
    DAT_1458e31bc = DAT_1458e31b8;
}
}   // namespace f4m_1429c2cb0

// @f4 0x1429c2cd0
namespace f4m_1429c2cd0 {
extern float DAT_1458e31b8;
extern float DAT_1458e31c0;

void FUN_1429c2cd0()
{
    DAT_1458e31c0 = DAT_1458e31b8;
}
}   // namespace f4m_1429c2cd0

// @f4 0x1429c2cf0
namespace f4m_1429c2cf0 {
extern float DAT_1458e31ac;
extern float DAT_1458e31b0;

void FUN_1429c2cf0()
{
    DAT_1458e31b0 = DAT_1458e31ac;
}
}   // namespace f4m_1429c2cf0

// @f4 0x1429c2d10
namespace f4m_1429c2d10 {
extern float DAT_1458e31ac;
extern float DAT_1458e31b4;

void FUN_1429c2d10()
{
    DAT_1458e31b4 = DAT_1458e31ac;
}
}   // namespace f4m_1429c2d10

// @f4 0x1429c2e50
namespace f4m_1429c2e50 {
extern void* DAT_1436e2a58;
extern void* DAT_142c74598[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b639a0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c2e50()
{
	FUN_140151bd0(0x37, &DAT_1436e2a58);
	DAT_1436e2a58 = DAT_142c74598;
	FUN_142936bcc(FUN_142b639a0);
}
}   // namespace f4m_1429c2e50

// @f4 0x1429c2e80
namespace f4m_1429c2e80 {
extern "C" float DAT_1458e31a8;
extern "C" float DAT_1458e31e0;
extern "C" float DAT_1458e31e4;
extern "C" float DAT_1458e31e8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c2e80()
{
    float v = DAT_1458e31a8;
    DAT_1458e31e0 = v;
    DAT_1458e31e4 = v;
    DAT_1458e31e8 = v;
}
}   // namespace f4m_1429c2e80

// @f4 0x1429c2eb0
namespace f4m_1429c2eb0 {
extern "C" float DAT_1436e29c0;
extern "C" float DAT_1458e31d0;
extern "C" float DAT_1458e31d4;
extern "C" float DAT_1458e31d8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c2eb0()
{
    float v = DAT_1436e29c0;
    DAT_1458e31d0 = v;
    DAT_1458e31d4 = v;
    DAT_1458e31d8 = v;
}
}   // namespace f4m_1429c2eb0

// @f4 0x1429c2ee0
namespace f4m_1429c2ee0 {
extern void* DAT_1436e2b40;
extern void* DAT_142c748a8[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b639d0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c2ee0()
{
	FUN_140151bd0(0x92, &DAT_1436e2b40);
	DAT_1436e2b40 = DAT_142c748a8;
	FUN_142936bcc(FUN_142b639d0);
}
}   // namespace f4m_1429c2ee0

// @f4 0x1429c2fb0
namespace f4m_1429c2fb0 {
extern float DAT_1458e31f8;
extern float DAT_142c494e8;
extern float DAT_1458e3204;

void FUN_1429c2fb0()
{
	DAT_1458e3204 = DAT_142c494e8 * DAT_1458e31f8;
}
}   // namespace f4m_1429c2fb0

// @f4 0x1429c2fd0
namespace f4m_1429c2fd0 {
extern float DAT_1436e2c10;
extern float DAT_1458e31f8;

void FUN_1429c2fd0()
{
    DAT_1458e31f8 = DAT_1436e2c10;
}
}   // namespace f4m_1429c2fd0

// @f4 0x1429c2ff0
namespace f4m_1429c2ff0 {
extern unsigned char DAT_1458e31f0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c2ff0()
{
	FUN_1414a5bf0(DAT_1458e31f0, 0);
}
}   // namespace f4m_1429c2ff0
