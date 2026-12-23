// src/f4staging/f4blk_142a80000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x142a84010
namespace f4m_142a84010 {
extern float DAT_14377dbfc;
extern float DAT_145a67238;

void FUN_142a84010()
{
    DAT_145a67238 = DAT_14377dbfc;
}
}   // namespace f4m_142a84010

// @f4 0x142a84030
namespace f4m_142a84030 {
extern unsigned char DAT_145a67230[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a84030()
{
	FUN_1414a5bf0(DAT_145a67230, 0);
}
}   // namespace f4m_142a84030

// @f4 0x142a84040
namespace f4m_142a84040 {
extern float DAT_14377dc30;
extern float DAT_145a6724c;

// Derives one global setting from another at startup.
void FUN_142a84040()
{
    DAT_145a6724c = 1.0f / DAT_14377dc30;
}
}   // namespace f4m_142a84040

// @f4 0x142a84060
namespace f4m_142a84060 {
extern float DAT_145a67244;
extern float DAT_145a67248;

void FUN_142a84060()
{
    DAT_145a67248 = DAT_145a67244;
}
}   // namespace f4m_142a84060

// @f4 0x142a84080
namespace f4m_142a84080 {
extern float DAT_145a67238;
extern float DAT_145a6723c;

void FUN_142a84080()
{
    DAT_145a6723c = DAT_145a67238;
}
}   // namespace f4m_142a84080

// @f4 0x142a840a0
namespace f4m_142a840a0 {
extern float DAT_145a67238;
extern float DAT_145a67240;

void FUN_142a840a0()
{
    DAT_145a67240 = DAT_145a67238;
}
}   // namespace f4m_142a840a0

// @f4 0x142a840c0
namespace f4m_142a840c0 {
extern "C" void* DAT_1458d0898;
extern "C" char DAT_145a66dd0;
extern "C" void* FUN_1420419c0(void* p);
extern "C" void FUN_142043cf0(void* p, const char* name, void (*fn)(), int flags);
extern "C" void FUN_140b34480();

void FUN_142a840c0()
{
    void* p = DAT_1458d0898;
    if (!p) {
        p = FUN_1420419c0(&DAT_145a66dd0);
        DAT_1458d0898 = p;
    }
    FUN_142043cf0(p, "GenericMenu", FUN_140b34480, 0);
}
}   // namespace f4m_142a840c0

// @f4 0x142a84100
namespace f4m_142a84100 {
extern "C" void* DAT_1458d0898;
extern "C" char DAT_145a66dd0;
extern "C" void* FUN_1420419c0(void* p);
extern "C" void FUN_142043cf0(void* p, const char* name, void (*fn)(), int flags);
extern "C" void FUN_140b34500();

void FUN_142a84100()
{
    void* p = DAT_1458d0898;
    if (!p) {
        p = FUN_1420419c0(&DAT_145a66dd0);
        DAT_1458d0898 = p;
    }
    FUN_142043cf0(p, "PipboyOpeningSequenceMenu", FUN_140b34500, 0);
}
}   // namespace f4m_142a84100

// @f4 0x142a84140
namespace f4m_142a84140 {
extern float DAT_145a6724c;
extern float DAT_145a67280;
extern float DAT_145a67284;
extern float DAT_145a67288;

// Fills three global settings from one at startup.
void FUN_142a84140()
{
    DAT_145a67280 = DAT_145a6724c;
    DAT_145a67284 = DAT_145a6724c;
    DAT_145a67288 = DAT_145a6724c;
}
}   // namespace f4m_142a84140

// @f4 0x142a84170
namespace f4m_142a84170 {
extern float DAT_14377dc30;
extern float DAT_145a67270;
extern float DAT_145a67274;
extern float DAT_145a67278;

// Fills three global settings from one at startup.
void FUN_142a84170()
{
    DAT_145a67270 = DAT_14377dc30;
    DAT_145a67274 = DAT_14377dc30;
    DAT_145a67278 = DAT_14377dc30;
}
}   // namespace f4m_142a84170

// @f4 0x142a841a0
namespace f4m_142a841a0 {
struct StartupSlot {
    void* value;
    uint32_t reserved;
};

extern StartupSlot DAT_1438cd038[0x200000];

extern "C" void FUN_142936bcc(void (*cleanup)());
extern "C" void FUN_142bcc490();

void FUN_142a841a0()
{
    int remaining = 0x1fffff;
    StartupSlot* slot = DAT_1438cd038;
    do {
        --remaining;
        slot->value = nullptr;
        ++slot;
    } while (remaining >= 0);

    FUN_142936bcc(&FUN_142bcc490);
}
}   // namespace f4m_142a841a0

// @f4 0x142a841d0
namespace f4m_142a841d0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a841d0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a841d0

// @f4 0x142a841e0
namespace f4m_142a841e0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a841e0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a841e0

// @f4 0x142a84230
namespace f4m_142a84230 {
void FUN_142936bcc(void (*)());
void FUN_142bcc4f0();

void FUN_142a84230()
{
    FUN_142936bcc(FUN_142bcc4f0);
}
}   // namespace f4m_142a84230

// @f4 0x142a84240
namespace f4m_142a84240 {
void FUN_142936bcc(void (*)());
void FUN_142bcc500();

void FUN_142a84240()
{
    FUN_142936bcc(FUN_142bcc500);
}
}   // namespace f4m_142a84240

// @f4 0x142a84250
namespace f4m_142a84250 {
extern unsigned char DAT_145a67290[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a84250()
{
	FUN_1414a5bf0(DAT_145a67290, 0);
}
}   // namespace f4m_142a84250

// @f4 0x142a842d0
namespace f4m_142a842d0 {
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
extern Setting DAT_14377dd18;   // INISetting "iMaxDirectionalHitIndicators:Interface"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bcc550();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iMaxDirectionalHitIndicators:Interface": registers it with the INISettingCollection.
// src: STRING "iMaxDirectionalHitIndicators:Interface" (the key of the setting at DAT_14377dd18)
void InitINISetting_iMaxDirectionalHitIndicators_Interface()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14377dd18);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bcc550);
}
}   // namespace f4m_142a842d0

// @f4 0x142a84330
namespace f4m_142a84330 {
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
extern Setting DAT_14377dcd0;   // INISetting "iMaxExplosiveIndicators:Interface"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bcc590();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iMaxExplosiveIndicators:Interface": registers it with the INISettingCollection.
// src: STRING "iMaxExplosiveIndicators:Interface" (the key of the setting at DAT_14377dcd0)
void InitINISetting_iMaxExplosiveIndicators_Interface()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14377dcd0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bcc590);
}
}   // namespace f4m_142a84330

// @f4 0x142a843f0
namespace f4m_142a843f0 {
class BSFixedString;

extern BSFixedString DAT_145a672a8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bcc610();

// src: The initializer's string literal supplies the name.
void InitializeUIQuestCompleteFixedString()
{
    FUN_141b41d40(&DAT_145a672a8, "UIQuestComplete");
    FUN_142936bcc(FUN_142bcc610);
}
}   // namespace f4m_142a843f0

// @f4 0x142a84420
namespace f4m_142a84420 {
class BSFixedString;

extern BSFixedString DAT_145a67308;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bcc620();

// src: The initializer's string literal supplies the name.
void InitializeMUSQuestCompleteBrotherhoodFixedString()
{
    FUN_141b41d40(&DAT_145a67308, "MUSQuestCompleteBrotherhood");
    FUN_142936bcc(FUN_142bcc620);
}
}   // namespace f4m_142a84420

// @f4 0x142a84450
namespace f4m_142a84450 {
class BSFixedString;

extern BSFixedString DAT_145a67310;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bcc630();

// src: The initializer's string literal supplies the name.
void InitializeMUSQuestCompleteInstituteFixedString()
{
    FUN_141b41d40(&DAT_145a67310, "MUSQuestCompleteInstitute");
    FUN_142936bcc(FUN_142bcc630);
}
}   // namespace f4m_142a84450

// @f4 0x142a84480
namespace f4m_142a84480 {
class BSFixedString;

extern BSFixedString DAT_145a67320;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bcc640();

// src: The initializer's string literal supplies the name.
void InitializeMUSQuestCompleteMinutemenFixedString()
{
    FUN_141b41d40(&DAT_145a67320, "MUSQuestCompleteMinutemen");
    FUN_142936bcc(FUN_142bcc640);
}
}   // namespace f4m_142a84480

// @f4 0x142a844b0
namespace f4m_142a844b0 {
class BSFixedString;

extern BSFixedString DAT_145a67318;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bcc650();

// src: The initializer's string literal supplies the name.
void InitializeMUSQuestCompleteMainQuestFixedString()
{
    FUN_141b41d40(&DAT_145a67318, "MUSQuestCompleteMainQuest");
    FUN_142936bcc(FUN_142bcc650);
}
}   // namespace f4m_142a844b0

// @f4 0x142a844e0
namespace f4m_142a844e0 {
class BSFixedString;

extern BSFixedString DAT_145a67328;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bcc660();

// src: The initializer's string literal supplies the name.
void InitializeMUSQuestCompleteRailroadFixedString()
{
    FUN_141b41d40(&DAT_145a67328, "MUSQuestCompleteRailroad");
    FUN_142936bcc(FUN_142bcc660);
}
}   // namespace f4m_142a844e0

// @f4 0x142a84510
namespace f4m_142a84510 {
class BSFixedString;

extern BSFixedString DAT_145a672e0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bcc670();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryBrotherhoodFixedString()
{
    FUN_141b41d40(&DAT_145a672e0, "MUSDiscoveryBrotherhood");
    FUN_142936bcc(FUN_142bcc670);
}
}   // namespace f4m_142a84510

// @f4 0x142a84540
namespace f4m_142a84540 {
class BSFixedString;

extern BSFixedString DAT_145a672c8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bcc680();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryCityFixedString()
{
    FUN_141b41d40(&DAT_145a672c8, "MUSDiscoveryCity");
    FUN_142936bcc(FUN_142bcc680);
}
}   // namespace f4m_142a84540

// @f4 0x142a84570
namespace f4m_142a84570 {
class BSFixedString;

extern BSFixedString DAT_145a672d0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bcc690();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryDungeonFixedString()
{
    FUN_141b41d40(&DAT_145a672d0, "MUSDiscoveryDungeon");
    FUN_142936bcc(FUN_142bcc690);
}
}   // namespace f4m_142a84570

// @f4 0x142a845a0
namespace f4m_142a845a0 {
class BSFixedString;

extern BSFixedString DAT_145a67300;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bcc6a0();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryGenericFixedString()
{
    FUN_141b41d40(&DAT_145a67300, "MUSDiscoveryGeneric");
    FUN_142936bcc(FUN_142bcc6a0);
}
}   // namespace f4m_142a845a0

// @f4 0x142a845d0
namespace f4m_142a845d0 {
class BSFixedString;

extern BSFixedString DAT_145a672e8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bcc6b0();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryInstituteFixedString()
{
    FUN_141b41d40(&DAT_145a672e8, "MUSDiscoveryInstitute");
    FUN_142936bcc(FUN_142bcc6b0);
}
}   // namespace f4m_142a845d0

// @f4 0x142a84600
namespace f4m_142a84600 {
class BSFixedString;

extern BSFixedString DAT_145a672f0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bcc6c0();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryMinutemenFixedString()
{
    FUN_141b41d40(&DAT_145a672f0, "MUSDiscoveryMinutemen");
    FUN_142936bcc(FUN_142bcc6c0);
}
}   // namespace f4m_142a84600

// @f4 0x142a84630
namespace f4m_142a84630 {
class BSFixedString;

extern BSFixedString DAT_145a672f8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bcc6d0();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryRailroadFixedString()
{
    FUN_141b41d40(&DAT_145a672f8, "MUSDiscoveryRailroad");
    FUN_142936bcc(FUN_142bcc6d0);
}
}   // namespace f4m_142a84630

// @f4 0x142a84660
namespace f4m_142a84660 {
class BSFixedString;

extern BSFixedString DAT_145a672d8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bcc6e0();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryTownSanctuaryReturnFixedString()
{
    FUN_141b41d40(&DAT_145a672d8, "MUSDiscoveryTownSanctuaryReturn");
    FUN_142936bcc(FUN_142bcc6e0);
}
}   // namespace f4m_142a84660

// @f4 0x142a84690
namespace f4m_142a84690 {
class BSFixedString;

extern BSFixedString DAT_145a672c0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bcc6f0();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryTownFixedString()
{
    FUN_141b41d40(&DAT_145a672c0, "MUSDiscoveryTown");
    FUN_142936bcc(FUN_142bcc6f0);
}
}   // namespace f4m_142a84690

// @f4 0x142a846c0
namespace f4m_142a846c0 {
class BSFixedString;

extern BSFixedString DAT_145a672a0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bcc700();

// src: The initializer's string literal supplies the name.
void InitializeUIQuestNewFixedString()
{
    FUN_141b41d40(&DAT_145a672a0, "UIQuestNew");
    FUN_142936bcc(FUN_142bcc700);
}
}   // namespace f4m_142a846c0

// @f4 0x142a846f0
namespace f4m_142a846f0 {
class BSFixedString;

extern BSFixedString DAT_145a672b0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bcc710();

// src: The initializer's string literal supplies the name.
void InitializeUIQuestUpdateFixedString()
{
    FUN_141b41d40(&DAT_145a672b0, "UIQuestUpdate");
    FUN_142936bcc(FUN_142bcc710);
}
}   // namespace f4m_142a846f0

// @f4 0x142a84720
namespace f4m_142a84720 {
class BSFixedString;

extern BSFixedString DAT_145a672b8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bcc720();

// src: The initializer's string literal supplies the name.
void InitializeUISkillIncreaseFixedString()
{
    FUN_141b41d40(&DAT_145a672b8, "UISkillIncrease");
    FUN_142936bcc(FUN_142bcc720);
}
}   // namespace f4m_142a84720

// @f4 0x142a84830
namespace f4m_142a84830 {
extern float DAT_145a67340;
extern float DAT_145a6734c;

// Derives one global setting from another at startup.
void FUN_142a84830()
{
    DAT_145a6734c = DAT_145a67340 * 15.0f;
}
}   // namespace f4m_142a84830

// @f4 0x142a84850
namespace f4m_142a84850 {
extern float DAT_14377dfd0;
extern float DAT_145a67340;

void FUN_142a84850()
{
    DAT_145a67340 = DAT_14377dfd0;
}
}   // namespace f4m_142a84850

// @f4 0x142a84870
namespace f4m_142a84870 {
extern unsigned char DAT_145a67338[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a84870()
{
	FUN_1414a5bf0(DAT_145a67338, 0);
}
}   // namespace f4m_142a84870

// @f4 0x142a848e0
namespace f4m_142a848e0 {
extern float DAT_14377e004;
extern float DAT_145a67354;

// Derives one global setting from another at startup.
void FUN_142a848e0()
{
    DAT_145a67354 = 1.0f / DAT_14377e004;
}
}   // namespace f4m_142a848e0

// @f4 0x142a84900
namespace f4m_142a84900 {
extern float DAT_145a6734c;
extern float DAT_145a67350;

void FUN_142a84900()
{
    DAT_145a67350 = DAT_145a6734c;
}
}   // namespace f4m_142a84900

// @f4 0x142a84a70
namespace f4m_142a84a70 {
extern float DAT_145a67340;
extern float DAT_145a67344;

void FUN_142a84a70()
{
    DAT_145a67344 = DAT_145a67340;
}
}   // namespace f4m_142a84a70

// @f4 0x142a84a90
namespace f4m_142a84a90 {
extern float DAT_145a67340;
extern float DAT_145a67348;

void FUN_142a84a90()
{
    DAT_145a67348 = DAT_145a67340;
}
}   // namespace f4m_142a84a90

// @f4 0x142a84ab0
namespace f4m_142a84ab0 {
extern "C" void* DAT_1458d0898;
extern "C" char DAT_145a66dd0;
extern "C" void* FUN_1420419c0(void* p);
extern "C" void FUN_142043cf0(void* p, const char* name, void (*fn)(), int flags);
extern "C" void FUN_140b3b7e0();

void FUN_142a84ab0()
{
    void* p = DAT_1458d0898;
    if (!p) {
        p = FUN_1420419c0(&DAT_145a66dd0);
        DAT_1458d0898 = p;
    }
    FUN_142043cf0(p, "LevelUpMenu", FUN_140b3b7e0, 0);
}
}   // namespace f4m_142a84ab0

// @f4 0x142a84af0
namespace f4m_142a84af0 {
extern float DAT_145a67354;
extern float DAT_145a67370;
extern float DAT_145a67374;
extern float DAT_145a67378;

// Fills three global settings from one at startup.
void FUN_142a84af0()
{
    DAT_145a67370 = DAT_145a67354;
    DAT_145a67374 = DAT_145a67354;
    DAT_145a67378 = DAT_145a67354;
}
}   // namespace f4m_142a84af0

// @f4 0x142a84b20
namespace f4m_142a84b20 {
extern float DAT_14377e004;
extern float DAT_145a67360;
extern float DAT_145a67364;
extern float DAT_145a67368;

// Fills three global settings from one at startup.
void FUN_142a84b20()
{
    DAT_145a67360 = DAT_14377e004;
    DAT_145a67364 = DAT_14377e004;
    DAT_145a67368 = DAT_14377e004;
}
}   // namespace f4m_142a84b20

// @f4 0x142a84b50
namespace f4m_142a84b50 {
extern unsigned char DAT_1438cd038[];
void FUN_142bcc960();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a84b50() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bcc960);
}
}   // namespace f4m_142a84b50

// @f4 0x142a84b80
namespace f4m_142a84b80 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a84b80()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a84b80

// @f4 0x142a84b90
namespace f4m_142a84b90 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a84b90()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a84b90

// @f4 0x142a84be0
namespace f4m_142a84be0 {
void FUN_142936bcc(void (*)());
void FUN_142bcc9c0();

void FUN_142a84be0()
{
    FUN_142936bcc(FUN_142bcc9c0);
}
}   // namespace f4m_142a84be0

// @f4 0x142a84bf0
namespace f4m_142a84bf0 {
void FUN_142936bcc(void (*)());
void FUN_142bcc9d0();

void FUN_142a84bf0()
{
    FUN_142936bcc(FUN_142bcc9d0);
}
}   // namespace f4m_142a84bf0

// @f4 0x142a84c00
namespace f4m_142a84c00 {
void FUN_142936bcc(void (*)());
void FUN_142bcc9e0();

void FUN_142a84c00()
{
    FUN_142936bcc(FUN_142bcc9e0);
}
}   // namespace f4m_142a84c00

// @f4 0x142a84c10
namespace f4m_142a84c10 {
void FUN_142936bcc(void (*)());
void FUN_142bcc9f0();

void FUN_142a84c10()
{
    FUN_142936bcc(FUN_142bcc9f0);
}
}   // namespace f4m_142a84c10

// @f4 0x142a84c20
namespace f4m_142a84c20 {
void FUN_142936bcc(void (*)());
void FUN_142bcca00();

void FUN_142a84c20()
{
    FUN_142936bcc(FUN_142bcca00);
}
}   // namespace f4m_142a84c20

// @f4 0x142a84c30
namespace f4m_142a84c30 {
void FUN_142936bcc(void (*)());
void FUN_142bcca10();

void FUN_142a84c30()
{
    FUN_142936bcc(FUN_142bcca10);
}
}   // namespace f4m_142a84c30

// @f4 0x142a84c40
namespace f4m_142a84c40 {
class BSFixedString;

extern BSFixedString DAT_145a674e8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bcca20();

// src: The initializer's string literal supplies the name.
void InitializeFBodyCameraRotationFixedString()
{
    FUN_141b41d40(&DAT_145a674e8, "fBodyCameraRotation");
    FUN_142936bcc(FUN_142bcca20);
}
}   // namespace f4m_142a84c40

// @f4 0x142a84c70
namespace f4m_142a84c70 {
extern float DAT_145a67460;
extern float DAT_145a6745c;

// Derives one global setting from another at startup.
void FUN_142a84c70()
{
    DAT_145a6745c = DAT_145a67460 * 15.0f;
}
}   // namespace f4m_142a84c70

// @f4 0x142a84c90
namespace f4m_142a84c90 {
extern float DAT_14377e194;
extern float DAT_145a67460;

void FUN_142a84c90()
{
    DAT_145a67460 = DAT_14377e194;
}
}   // namespace f4m_142a84c90

// @f4 0x142a84cb0
namespace f4m_142a84cb0 {
extern float DAT_145a67460;
extern float DAT_145a674f8;

// Derives one global setting from another at startup.
void FUN_142a84cb0()
{
    DAT_145a674f8 = DAT_145a67460 * 60.0f;
}
}   // namespace f4m_142a84cb0

// @f4 0x142a84cd0
namespace f4m_142a84cd0 {
class BSFixedString;

extern BSFixedString DAT_145a674e0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bcca30();

// src: The initializer's string literal supplies the name.
void InitializeBDoNotInterruptFixedString()
{
    FUN_141b41d40(&DAT_145a674e0, "bDoNotInterrupt");
    FUN_142936bcc(FUN_142bcca30);
}
}   // namespace f4m_142a84cd0

// @f4 0x142a84d00
namespace f4m_142a84d00 {
extern unsigned char DAT_145a67468[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a84d00()
{
	FUN_1414a5bf0(DAT_145a67468, 0);
}
}   // namespace f4m_142a84d00

// @f4 0x142a84d10
namespace f4m_142a84d10 {
// One array: its heap block and its count.
struct HeapArray
{
    BSTArrayHeapAllocator block;  // 0x00
    BSTArrayBase count;           // 0x10
};

extern HeapArray DAT_145a674b0[2];

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* array);
int FUN_142936bcc(void (*function)());
void FUN_142bcca50();

// Builds the pair of static arrays and registers their destruction at exit.
void FUN_142a84d10()
{
    HeapArray* array = DAT_145a674b0;
    for (int i = 1; i >= 0; --i)
    {
        FUN_141b10fd0(&array->block);
        FUN_141b10d00(&array->count);
        ++array;
    }
    FUN_142936bcc(FUN_142bcca50);
}
}   // namespace f4m_142a84d10

// @f4 0x142a84d60
namespace f4m_142a84d60 {
extern float DAT_14377e1d0;
extern float DAT_145a6747c;

// Derives one global setting from another at startup.
void FUN_142a84d60()
{
    DAT_145a6747c = 1.0f / DAT_14377e1d0;
}
}   // namespace f4m_142a84d60
