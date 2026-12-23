// src/f4staging/f4blk_1429a0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429ab0b0
namespace f4m_1429ab0b0 {
extern float DAT_1436d5f60;
extern float DAT_1458d34e8;

// Derives one global setting from another at startup.
void FUN_1429ab0b0()
{
    DAT_1458d34e8 = 1.0f / DAT_1436d5f60;
}
}   // namespace f4m_1429ab0b0

// @f4 0x1429ab0d0
namespace f4m_1429ab0d0 {
extern float DAT_1458d34f8;
extern float DAT_1458d34fc;

void FUN_1429ab0d0()
{
    DAT_1458d34fc = DAT_1458d34f8;
}
}   // namespace f4m_1429ab0d0

// @f4 0x1429ab0f0
namespace f4m_1429ab0f0 {
extern float DAT_1458d34ec;
extern float DAT_1458d34f0;

void FUN_1429ab0f0()
{
    DAT_1458d34f0 = DAT_1458d34ec;
}
}   // namespace f4m_1429ab0f0

// @f4 0x1429ab110
namespace f4m_1429ab110 {
extern float DAT_1458d34ec;
extern float DAT_1458d34f4;

void FUN_1429ab110()
{
    DAT_1458d34f4 = DAT_1458d34ec;
}
}   // namespace f4m_1429ab110

// @f4 0x1429ab130
namespace f4m_1429ab130 {
struct BSFixedString;
extern BSFixedString DAT_1458d3520;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b57540();
int FUN_142936bcc(void (*function)());

// Builds the global "IsOn" string and schedules its release.  src: STRING "IsOn"
int FUN_1429ab130()
{
    FUN_141b41d40(&DAT_1458d3520, "IsOn");
    return FUN_142936bcc(FUN_142b57540);
}
}   // namespace f4m_1429ab130

// @f4 0x1429ab160
namespace f4m_1429ab160 {
struct BSFixedString;
extern BSFixedString DAT_1458d3518;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b57550();
int FUN_142936bcc(void (*function)());

// Builds the global "IsOff" string and schedules its release.  src: STRING "IsOff"
int FUN_1429ab160()
{
    FUN_141b41d40(&DAT_1458d3518, "IsOff");
    return FUN_142936bcc(FUN_142b57550);
}
}   // namespace f4m_1429ab160

// @f4 0x1429ab190
namespace f4m_1429ab190 {
struct BSFixedString;
extern BSFixedString DAT_1458d3548;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b57560();
int FUN_142936bcc(void (*function)());

// Builds the global "TurnOn" string and schedules its release.  src: STRING "TurnOn"
int FUN_1429ab190()
{
    FUN_141b41d40(&DAT_1458d3548, "TurnOn");
    return FUN_142936bcc(FUN_142b57560);
}
}   // namespace f4m_1429ab190

// @f4 0x1429ab1c0
namespace f4m_1429ab1c0 {
struct BSFixedString;
extern BSFixedString DAT_1458d3540;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b57570();
int FUN_142936bcc(void (*function)());

// Builds the global "TurnOff" string and schedules its release.  src: STRING "TurnOff"
int FUN_1429ab1c0()
{
    FUN_141b41d40(&DAT_1458d3540, "TurnOff");
    return FUN_142936bcc(FUN_142b57570);
}
}   // namespace f4m_1429ab1c0

// @f4 0x1429ab1f0
namespace f4m_1429ab1f0 {
extern "C" float DAT_1458d34e8;
extern "C" float DAT_1458d3560;
extern "C" float DAT_1458d3564;
extern "C" float DAT_1458d3568;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ab1f0()
{
    float v = DAT_1458d34e8;
    DAT_1458d3560 = v;
    DAT_1458d3564 = v;
    DAT_1458d3568 = v;
}
}   // namespace f4m_1429ab1f0

// @f4 0x1429ab220
namespace f4m_1429ab220 {
extern "C" float DAT_1436d5f60;
extern "C" float DAT_1458d3550;
extern "C" float DAT_1458d3554;
extern "C" float DAT_1458d3558;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ab220()
{
    float v = DAT_1436d5f60;
    DAT_1458d3550 = v;
    DAT_1458d3554 = v;
    DAT_1458d3558 = v;
}
}   // namespace f4m_1429ab220

// @f4 0x1429ab250
namespace f4m_1429ab250 {
extern uint8_t DAT_142b57580;
void* FUN_142936bcc(void*);

void* FUN_1429ab250(void) {
    return FUN_142936bcc(&DAT_142b57580);
}
}   // namespace f4m_1429ab250

// @f4 0x1429ab260
namespace f4m_1429ab260 {
extern unsigned char DAT_1438cd038[];
void FUN_142b57590();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429ab260() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b57590);
}
}   // namespace f4m_1429ab260

// @f4 0x1429ab290
namespace f4m_1429ab290 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429ab290(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429ab290

// @f4 0x1429ab2a0
namespace f4m_1429ab2a0 {
extern uint8_t DAT_142b575f0;
void* FUN_142936bcc(void*);

void* FUN_1429ab2a0(void) {
    return FUN_142936bcc(&DAT_142b575f0);
}
}   // namespace f4m_1429ab2a0

// @f4 0x1429ab2b0
namespace f4m_1429ab2b0 {
extern uint8_t DAT_142b57600;
void* FUN_142936bcc(void*);

void* FUN_1429ab2b0(void) {
    return FUN_142936bcc(&DAT_142b57600);
}
}   // namespace f4m_1429ab2b0

// @f4 0x1429ab2c0
namespace f4m_1429ab2c0 {
extern uint8_t DAT_142b57610;
void* FUN_142936bcc(void*);

void* FUN_1429ab2c0(void) {
    return FUN_142936bcc(&DAT_142b57610);
}
}   // namespace f4m_1429ab2c0

// @f4 0x1429ab2d0
namespace f4m_1429ab2d0 {
extern uint8_t DAT_142b57620;
void* FUN_142936bcc(void*);

void* FUN_1429ab2d0(void) {
    return FUN_142936bcc(&DAT_142b57620);
}
}   // namespace f4m_1429ab2d0

// @f4 0x1429ab2e0
namespace f4m_1429ab2e0 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1400240b0();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* DAT_1458e1030;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436d63e8;
void DestroyGameSetting_fAlignEvilMaxKarma();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fAlignEvilMaxKarma"
void InitGameSetting_fAlignEvilMaxKarma()
{
    GameSettingCollection::Register(&DAT_1436d63e8, -250.0f);
    FUN_142936bcc(DestroyGameSetting_fAlignEvilMaxKarma);
}
}   // namespace f4m_1429ab2e0

// @f4 0x1429ab3c0
namespace f4m_1429ab3c0 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1400240b0();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* DAT_1458e1030;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436d63d0;
void DestroyGameSetting_fAlignVeryEvilMaxKarma();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fAlignVeryEvilMaxKarma"
void InitGameSetting_fAlignVeryEvilMaxKarma()
{
    GameSettingCollection::Register(&DAT_1436d63d0, -750.0f);
    FUN_142936bcc(DestroyGameSetting_fAlignVeryEvilMaxKarma);
}
}   // namespace f4m_1429ab3c0

// @f4 0x1429ab430
namespace f4m_1429ab430 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1400240b0();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* DAT_1458e1030;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436d6418;
void DestroyGameSetting_fAlignVeryGoodMinKarma();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fAlignVeryGoodMinKarma"
void InitGameSetting_fAlignVeryGoodMinKarma()
{
    GameSettingCollection::Register(&DAT_1436d6418, 750.0f);
    FUN_142936bcc(DestroyGameSetting_fAlignVeryGoodMinKarma);
}
}   // namespace f4m_1429ab430

// @f4 0x1429ab4a0
namespace f4m_1429ab4a0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436d6430[];
void FUN_1400240b0();
void FUN_142b57730();
int FUN_142936bcc(void (*callback)());

// src: string iBaseDisposition; registers the game setting and its exit handler.
int RegisterIBaseDisposition() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436d6430);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b57730);
}
}   // namespace f4m_1429ab4a0

// @f4 0x1429ab500
namespace f4m_1429ab500 {
extern float DAT_1458d3578;
extern float DAT_1458d3584;

// Derives one global setting from another at startup.
void FUN_1429ab500()
{
    DAT_1458d3584 = DAT_1458d3578 * 15.0f;
}
}   // namespace f4m_1429ab500

// @f4 0x1429ab520
namespace f4m_1429ab520 {
extern float DAT_1436d63cc;
extern float DAT_1458d3578;

void FUN_1429ab520()
{
    DAT_1458d3578 = DAT_1436d63cc;
}
}   // namespace f4m_1429ab520

// @f4 0x1429ab540
namespace f4m_1429ab540 {
extern unsigned char DAT_1458d3570[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429ab540()
{
	FUN_1414a5bf0(DAT_1458d3570, 0);
}
}   // namespace f4m_1429ab540

// @f4 0x1429ab550
namespace f4m_1429ab550 {
extern unsigned char DAT_1458d3590[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b57770();

void FUN_1429ab550()
{
    FUN_1402d1b70(DAT_1458d3590, "FallBackLeveledActorBase_DO", 0x2d, "If a leveled actor fails to calculate a base object in game, use this instead.");
    FUN_142936bcc(FUN_142b57770);
}
}   // namespace f4m_1429ab550

// @f4 0x1429ab670
namespace f4m_1429ab670 {
extern float DAT_1436d6478;
extern float DAT_1458d358c;

// Derives one global setting from another at startup.
void FUN_1429ab670()
{
    DAT_1458d358c = 1.0f / DAT_1436d6478;
}
}   // namespace f4m_1429ab670

// @f4 0x1429ab690
namespace f4m_1429ab690 {
extern float DAT_1458d3584;
extern float DAT_1458d3588;

void FUN_1429ab690()
{
    DAT_1458d3588 = DAT_1458d3584;
}
}   // namespace f4m_1429ab690

// @f4 0x1429ab6b0
namespace f4m_1429ab6b0 {
extern float DAT_1458d3578;
extern float DAT_1458d357c;

void FUN_1429ab6b0()
{
    DAT_1458d357c = DAT_1458d3578;
}
}   // namespace f4m_1429ab6b0

// @f4 0x1429ab6d0
namespace f4m_1429ab6d0 {
extern float DAT_1458d3578;
extern float DAT_1458d3580;

void FUN_1429ab6d0()
{
    DAT_1458d3580 = DAT_1458d3578;
}
}   // namespace f4m_1429ab6d0

// @f4 0x1429ab750
namespace f4m_1429ab750 {
extern "C" float DAT_1458d358c;
extern "C" float DAT_1458d35e0;
extern "C" float DAT_1458d35e4;
extern "C" float DAT_1458d35e8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ab750()
{
    float v = DAT_1458d358c;
    DAT_1458d35e0 = v;
    DAT_1458d35e4 = v;
    DAT_1458d35e8 = v;
}
}   // namespace f4m_1429ab750

// @f4 0x1429ab780
namespace f4m_1429ab780 {
extern "C" float DAT_1436d6478;
extern "C" float DAT_1458d35d0;
extern "C" float DAT_1458d35d4;
extern "C" float DAT_1458d35d8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ab780()
{
    float v = DAT_1436d6478;
    DAT_1458d35d0 = v;
    DAT_1458d35d4 = v;
    DAT_1458d35d8 = v;
}
}   // namespace f4m_1429ab780

// @f4 0x1429ab7b0
namespace f4m_1429ab7b0 {
extern uint8_t DAT_142b57890;
void* FUN_142936bcc(void*);

void* FUN_1429ab7b0(void) {
    return FUN_142936bcc(&DAT_142b57890);
}
}   // namespace f4m_1429ab7b0

// @f4 0x1429ab7c0
namespace f4m_1429ab7c0 {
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
extern Setting DAT_1436d6618;   // INISetting "bFixAIPackagesOnLoad:General"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b578a0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bFixAIPackagesOnLoad:General": registers it with the INISettingCollection.
// src: STRING "bFixAIPackagesOnLoad:General" (the key of the setting at DAT_1436d6618)
void InitINISetting_bFixAIPackagesOnLoad_General()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436d6618);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b578a0);
}
}   // namespace f4m_1429ab7c0

// @f4 0x1429abac0
namespace f4m_1429abac0 {
extern float DAT_1458d3628;
extern float DAT_1458d3634;

// Derives one global setting from another at startup.
void FUN_1429abac0()
{
    DAT_1458d3634 = DAT_1458d3628 * 15.0f;
}
}   // namespace f4m_1429abac0

// @f4 0x1429abae0
namespace f4m_1429abae0 {
extern float DAT_1436d66a8;
extern float DAT_1458d3628;

void FUN_1429abae0()
{
    DAT_1458d3628 = DAT_1436d66a8;
}
}   // namespace f4m_1429abae0

// @f4 0x1429abb00
namespace f4m_1429abb00 {
extern unsigned char DAT_1458d3620[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429abb00()
{
	FUN_1414a5bf0(DAT_1458d3620, 0);
}
}   // namespace f4m_1429abb00

// @f4 0x1429abb10
namespace f4m_1429abb10 {
extern float DAT_1436d66dc;
extern float DAT_1458d363c;

// Derives one global setting from another at startup.
void FUN_1429abb10()
{
    DAT_1458d363c = 1.0f / DAT_1436d66dc;
}
}   // namespace f4m_1429abb10

// @f4 0x1429abb30
namespace f4m_1429abb30 {
extern float DAT_1458d3634;
extern float DAT_1458d3638;

void FUN_1429abb30()
{
    DAT_1458d3638 = DAT_1458d3634;
}
}   // namespace f4m_1429abb30

// @f4 0x1429abb50
namespace f4m_1429abb50 {
extern float DAT_1458d3628;
extern float DAT_1458d362c;

void FUN_1429abb50()
{
    DAT_1458d362c = DAT_1458d3628;
}
}   // namespace f4m_1429abb50

// @f4 0x1429abb70
namespace f4m_1429abb70 {
extern float DAT_1458d3628;
extern float DAT_1458d3630;

void FUN_1429abb70()
{
    DAT_1458d3630 = DAT_1458d3628;
}
}   // namespace f4m_1429abb70

// @f4 0x1429abb90
namespace f4m_1429abb90 {
extern "C" float DAT_1458d363c;
extern "C" float DAT_1458d3650;
extern "C" float DAT_1458d3654;
extern "C" float DAT_1458d3658;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429abb90()
{
    float v = DAT_1458d363c;
    DAT_1458d3650 = v;
    DAT_1458d3654 = v;
    DAT_1458d3658 = v;
}
}   // namespace f4m_1429abb90

// @f4 0x1429abbc0
namespace f4m_1429abbc0 {
extern "C" float DAT_1436d66dc;
extern "C" float DAT_1458d3640;
extern "C" float DAT_1458d3644;
extern "C" float DAT_1458d3648;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429abbc0()
{
    float v = DAT_1436d66dc;
    DAT_1458d3640 = v;
    DAT_1458d3644 = v;
    DAT_1458d3648 = v;
}
}   // namespace f4m_1429abbc0

// @f4 0x1429abbf0
namespace f4m_1429abbf0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b57ab0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429abbf0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b57ab0);
}
}   // namespace f4m_1429abbf0

// @f4 0x1429abc20
namespace f4m_1429abc20 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429abc20(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429abc20

// @f4 0x1429abc30
namespace f4m_1429abc30 {
extern uint8_t DAT_142b57b10;
void* FUN_142936bcc(void*);

void* FUN_1429abc30(void) {
    return FUN_142936bcc(&DAT_142b57b10);
}
}   // namespace f4m_1429abc30

// @f4 0x1429abc40
namespace f4m_1429abc40 {
extern uint8_t DAT_142b57b20;
void* FUN_142936bcc(void*);

void* FUN_1429abc40(void) {
    return FUN_142936bcc(&DAT_142b57b20);
}
}   // namespace f4m_1429abc40

// @f4 0x1429abc50
namespace f4m_1429abc50 {
extern uint8_t DAT_142b57b30;
void* FUN_142936bcc(void*);

void* FUN_1429abc50(void) {
    return FUN_142936bcc(&DAT_142b57b30);
}
}   // namespace f4m_1429abc50

// @f4 0x1429abc60
namespace f4m_1429abc60 {
void FUN_142b57b40();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436d6740 is statically initialised with the TESContainer vtable)
// Registers the exit-time destructor of that TESContainer object.
int RegisterExitDestructor_TESContainer()
{
    return FUN_142936bcc(FUN_142b57b40);
}
}   // namespace f4m_1429abc60

// @f4 0x1429abc70
namespace f4m_1429abc70 {
extern float DAT_1458d3668;
extern float DAT_1458d3674;

// Derives one global setting from another at startup.
void FUN_1429abc70()
{
    DAT_1458d3674 = DAT_1458d3668 * 15.0f;
}
}   // namespace f4m_1429abc70

// @f4 0x1429abc90
namespace f4m_1429abc90 {
extern float DAT_1436d6708;
extern float DAT_1458d3668;

void FUN_1429abc90()
{
    DAT_1458d3668 = DAT_1436d6708;
}
}   // namespace f4m_1429abc90

// @f4 0x1429abcb0
namespace f4m_1429abcb0 {
extern unsigned char DAT_1458d3660[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429abcb0()
{
	FUN_1414a5bf0(DAT_1458d3660, 0);
}
}   // namespace f4m_1429abcb0

// @f4 0x1429abcc0
namespace f4m_1429abcc0 {
extern float DAT_1436d673c;
extern float DAT_1458d367c;

// Derives one global setting from another at startup.
void FUN_1429abcc0()
{
    DAT_1458d367c = 1.0f / DAT_1436d673c;
}
}   // namespace f4m_1429abcc0

// @f4 0x1429abce0
namespace f4m_1429abce0 {
extern float DAT_1458d3674;
extern float DAT_1458d3678;

void FUN_1429abce0()
{
    DAT_1458d3678 = DAT_1458d3674;
}
}   // namespace f4m_1429abce0

// @f4 0x1429abd00
namespace f4m_1429abd00 {
extern float DAT_1458d3668;
extern float DAT_1458d366c;

void FUN_1429abd00()
{
    DAT_1458d366c = DAT_1458d3668;
}
}   // namespace f4m_1429abd00

// @f4 0x1429abd20
namespace f4m_1429abd20 {
extern float DAT_1458d3668;
extern float DAT_1458d3670;

void FUN_1429abd20()
{
    DAT_1458d3670 = DAT_1458d3668;
}
}   // namespace f4m_1429abd20

// @f4 0x1429abd40
namespace f4m_1429abd40 {
extern "C" float DAT_1458d367c;
extern "C" float DAT_1458d3690;
extern "C" float DAT_1458d3694;
extern "C" float DAT_1458d3698;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429abd40()
{
    float v = DAT_1458d367c;
    DAT_1458d3690 = v;
    DAT_1458d3694 = v;
    DAT_1458d3698 = v;
}
}   // namespace f4m_1429abd40

// @f4 0x1429abd70
namespace f4m_1429abd70 {
struct Vector3
{
    float x;
    float y;
    float z;
};

extern float DAT_1436d673c;
extern Vector3 DAT_1458d3680;

void FUN_1429abd70()
{
    const float component = DAT_1436d673c;
    DAT_1458d3680.x = component;
    DAT_1458d3680.y = component;
    DAT_1458d3680.z = component;
}
}   // namespace f4m_1429abd70

// @f4 0x1429abda0
namespace f4m_1429abda0 {
extern uint8_t DAT_142b57b80;
void* FUN_142936bcc(void*);

void* FUN_1429abda0(void) {
    return FUN_142936bcc(&DAT_142b57b80);
}
}   // namespace f4m_1429abda0

// @f4 0x1429abdb0
namespace f4m_1429abdb0 {
extern uint8_t DAT_142b57b90;
void* FUN_142936bcc(void*);

void* FUN_1429abdb0(void) {
    return FUN_142936bcc(&DAT_142b57b90);
}
}   // namespace f4m_1429abdb0

// @f4 0x1429abdc0
namespace f4m_1429abdc0 {
extern uint8_t DAT_142b57ba0;
void* FUN_142936bcc(void*);

void* FUN_1429abdc0(void) {
    return FUN_142936bcc(&DAT_142b57ba0);
}
}   // namespace f4m_1429abdc0

// @f4 0x1429abdd0
namespace f4m_1429abdd0 {
extern unsigned char DAT_1458d36a0[];
extern unsigned char DAT_1458d36b0[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b57bb0();

void FUN_1429abdd0()
{
    FUN_141b10fd0(DAT_1458d36a0);
    FUN_141b10d00(DAT_1458d36b0);
    FUN_142936bcc(FUN_142b57bb0);
}
}   // namespace f4m_1429abdd0

// @f4 0x1429abe00
namespace f4m_1429abe00 {
extern uint8_t DAT_1458d4138;
void* FUN_141b10910(void*);

void* FUN_1429abe00(void) {
    return FUN_141b10910(&DAT_1458d4138);
}
}   // namespace f4m_1429abe00

// @f4 0x1429abe10
namespace f4m_1429abe10 {
extern uint8_t DAT_1458d4130;
void* FUN_141b10910(void*);

void* FUN_1429abe10(void) {
    return FUN_141b10910(&DAT_1458d4130);
}
}   // namespace f4m_1429abe10

// @f4 0x1429abe20
namespace f4m_1429abe20 {
extern unsigned char DAT_1438cd038[];
void FUN_142b57c10();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429abe20() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b57c10);
}
}   // namespace f4m_1429abe20

// @f4 0x1429abe50
namespace f4m_1429abe50 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429abe50(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429abe50

// @f4 0x1429abe60
namespace f4m_1429abe60 {
extern uint8_t DAT_142b57c70;
void* FUN_142936bcc(void*);

void* FUN_1429abe60(void) {
    return FUN_142936bcc(&DAT_142b57c70);
}
}   // namespace f4m_1429abe60

// @f4 0x1429abe70
namespace f4m_1429abe70 {
extern uint8_t DAT_142b57c80;
void* FUN_142936bcc(void*);

void* FUN_1429abe70(void) {
    return FUN_142936bcc(&DAT_142b57c80);
}
}   // namespace f4m_1429abe70

// @f4 0x1429abe80
namespace f4m_1429abe80 {
extern uint8_t DAT_142b57c90;
void* FUN_142936bcc(void*);

void* FUN_1429abe80(void) {
    return FUN_142936bcc(&DAT_142b57c90);
}
}   // namespace f4m_1429abe80

// @f4 0x1429abe90
namespace f4m_1429abe90 {
extern uint8_t DAT_142b57ca0;
void* FUN_142936bcc(void*);

void* FUN_1429abe90(void) {
    return FUN_142936bcc(&DAT_142b57ca0);
}
}   // namespace f4m_1429abe90

// @f4 0x1429abea0
namespace f4m_1429abea0 {
extern uint8_t DAT_142b57cb0;
void* FUN_142936bcc(void*);

void* FUN_1429abea0(void) {
    return FUN_142936bcc(&DAT_142b57cb0);
}
}   // namespace f4m_1429abea0

// @f4 0x1429abeb0
namespace f4m_1429abeb0 {
extern float DAT_1458d40f4;
extern float DAT_1458d4128;

// Derives one global setting from another at startup.
void FUN_1429abeb0()
{
    DAT_1458d4128 = DAT_1458d40f4 * 15.0f;
}
}   // namespace f4m_1429abeb0

// @f4 0x1429abed0
namespace f4m_1429abed0 {
extern float DAT_1436d76e0;
extern float DAT_1458d40f4;

void FUN_1429abed0()
{
    DAT_1458d40f4 = DAT_1436d76e0;
}
}   // namespace f4m_1429abed0

// @f4 0x1429abef0
namespace f4m_1429abef0 {
extern unsigned char DAT_1458d40e8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429abef0()
{
	FUN_1414a5bf0(DAT_1458d40e8, 0);
}
}   // namespace f4m_1429abef0

// @f4 0x1429abf00
namespace f4m_1429abf00 {
extern uint8_t DAT_142b57cc0;
void* FUN_142936bcc(void*);

void* FUN_1429abf00(void) {
    return FUN_142936bcc(&DAT_142b57cc0);
}
}   // namespace f4m_1429abf00

// @f4 0x1429abf10
namespace f4m_1429abf10 {
extern uint8_t DAT_1458d4140;
void* FUN_141b10910(void*);

void* FUN_1429abf10(void) {
    return FUN_141b10910(&DAT_1458d4140);
}
}   // namespace f4m_1429abf10

// @f4 0x1429abf80
namespace f4m_1429abf80 {
extern float DAT_1436d76e8;
extern float DAT_1458d40f0;

// Derives one global setting from another at startup.
void FUN_1429abf80()
{
    DAT_1458d40f0 = 1.0f / DAT_1436d76e8;
}
}   // namespace f4m_1429abf80

// @f4 0x1429abfa0
namespace f4m_1429abfa0 {
extern float DAT_1458d4128;
extern float DAT_1458d412c;

void FUN_1429abfa0()
{
    DAT_1458d412c = DAT_1458d4128;
}
}   // namespace f4m_1429abfa0

// @f4 0x1429abfc0
namespace f4m_1429abfc0 {
extern float DAT_1458d40f4;
extern float DAT_1458d4120;

void FUN_1429abfc0()
{
    DAT_1458d4120 = DAT_1458d40f4;
}
}   // namespace f4m_1429abfc0

// @f4 0x1429abfe0
namespace f4m_1429abfe0 {
extern float DAT_1458d40f4;
extern float DAT_1458d4124;

void FUN_1429abfe0()
{
    DAT_1458d4124 = DAT_1458d40f4;
}
}   // namespace f4m_1429abfe0
