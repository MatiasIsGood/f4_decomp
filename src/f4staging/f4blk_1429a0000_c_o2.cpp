// src/f4staging/f4blk_1429a0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429ac000
namespace f4m_1429ac000 {
struct BSFixedString;
extern BSFixedString DAT_1458d4118;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b57d20();
int FUN_142936bcc(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int FUN_1429ac000()
{
    FUN_141b41d40(&DAT_1458d4118, "ScriptObject");
    return FUN_142936bcc(FUN_142b57d20);
}
}   // namespace f4m_1429ac000

// @f4 0x1429ac030
namespace f4m_1429ac030 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d40f8[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142b57d30();

void FUN_1429ac030()
{
    FUN_141b41d40(DAT_1458d40f8, DAT_142c4bb83);
    FUN_142936bcc(FUN_142b57d30);
}
}   // namespace f4m_1429ac030

// @f4 0x1429ac060
namespace f4m_1429ac060 {
struct BSFixedString;
extern BSFixedString DAT_1458d4110;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b57d40();
int FUN_142936bcc(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int FUN_1429ac060()
{
    FUN_141b41d40(&DAT_1458d4110, "self");
    return FUN_142936bcc(FUN_142b57d40);
}
}   // namespace f4m_1429ac060

// @f4 0x1429ac090
namespace f4m_1429ac090 {
struct BSFixedString;
extern BSFixedString DAT_1458d4108;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b57d50();
int FUN_142936bcc(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int FUN_1429ac090()
{
    FUN_141b41d40(&DAT_1458d4108, "::State");
    return FUN_142936bcc(FUN_142b57d50);
}
}   // namespace f4m_1429ac090

// @f4 0x1429ac0c0
namespace f4m_1429ac0c0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4100[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142b57d60();

void FUN_1429ac0c0()
{
    FUN_141b41d40(DAT_1458d4100, DAT_142c4bb83);
    FUN_142936bcc(FUN_142b57d60);
}
}   // namespace f4m_1429ac0c0

// @f4 0x1429ac0f0
namespace f4m_1429ac0f0 {
extern "C" float DAT_1458d40f0;
extern "C" float DAT_1458d4160;
extern "C" float DAT_1458d4164;
extern "C" float DAT_1458d4168;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ac0f0()
{
    float v = DAT_1458d40f0;
    DAT_1458d4160 = v;
    DAT_1458d4164 = v;
    DAT_1458d4168 = v;
}
}   // namespace f4m_1429ac0f0

// @f4 0x1429ac120
namespace f4m_1429ac120 {
extern "C" float DAT_1436d76e8;
extern "C" float DAT_1458d4150;
extern "C" float DAT_1458d4154;
extern "C" float DAT_1458d4158;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ac120()
{
    float v = DAT_1436d76e8;
    DAT_1458d4150 = v;
    DAT_1458d4154 = v;
    DAT_1458d4158 = v;
}
}   // namespace f4m_1429ac120

// @f4 0x1429ac150
namespace f4m_1429ac150 {
extern uint8_t DAT_142b57d70;
void* FUN_142936bcc(void*);

void* FUN_1429ac150(void) {
    return FUN_142936bcc(&DAT_142b57d70);
}
}   // namespace f4m_1429ac150

// @f4 0x1429ac160
namespace f4m_1429ac160 {
extern uint8_t DAT_142b57d80;
void* FUN_142936bcc(void*);

void* FUN_1429ac160(void) {
    return FUN_142936bcc(&DAT_142b57d80);
}
}   // namespace f4m_1429ac160

// @f4 0x1429ac170
namespace f4m_1429ac170 {
extern unsigned char DAT_1438cd038[];
void FUN_142b57d90();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429ac170() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b57d90);
}
}   // namespace f4m_1429ac170

// @f4 0x1429ac1a0
namespace f4m_1429ac1a0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429ac1a0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429ac1a0

// @f4 0x1429ac1b0
namespace f4m_1429ac1b0 {
extern uint8_t DAT_142b57df0;
void* FUN_142936bcc(void*);

void* FUN_1429ac1b0(void) {
    return FUN_142936bcc(&DAT_142b57df0);
}
}   // namespace f4m_1429ac1b0

// @f4 0x1429ac1c0
namespace f4m_1429ac1c0 {
extern uint8_t DAT_142b57e00;
void* FUN_142936bcc(void*);

void* FUN_1429ac1c0(void) {
    return FUN_142936bcc(&DAT_142b57e00);
}
}   // namespace f4m_1429ac1c0

// @f4 0x1429ac1d0
namespace f4m_1429ac1d0 {
extern uint8_t DAT_142b57e10;
void* FUN_142936bcc(void*);

void* FUN_1429ac1d0(void) {
    return FUN_142936bcc(&DAT_142b57e10);
}
}   // namespace f4m_1429ac1d0

// @f4 0x1429ac1e0
namespace f4m_1429ac1e0 {
extern uint8_t DAT_142b57e20;
void* FUN_142936bcc(void*);

void* FUN_1429ac1e0(void) {
    return FUN_142936bcc(&DAT_142b57e20);
}
}   // namespace f4m_1429ac1e0

// @f4 0x1429ac1f0
namespace f4m_1429ac1f0 {
extern float DAT_1458d4198;
extern float DAT_1458d41a4;

// Derives one global setting from another at startup.
void FUN_1429ac1f0()
{
    DAT_1458d41a4 = DAT_1458d4198 * 15.0f;
}
}   // namespace f4m_1429ac1f0

// @f4 0x1429ac210
namespace f4m_1429ac210 {
extern float DAT_1436d78c0;
extern float DAT_1458d4198;

void FUN_1429ac210()
{
    DAT_1458d4198 = DAT_1436d78c0;
}
}   // namespace f4m_1429ac210

// @f4 0x1429ac230
namespace f4m_1429ac230 {
extern unsigned char DAT_1458d4190[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429ac230()
{
	FUN_1414a5bf0(DAT_1458d4190, 0);
}
}   // namespace f4m_1429ac230

// @f4 0x1429ac240
namespace f4m_1429ac240 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_1402d1b70(void* object, const char* name, uint8_t count, void* data);
int FUN_142936bcc(void* destructor);

extern unsigned char DAT_1458d41b0[];
extern unsigned char DAT_142c59f00[];
extern unsigned char DAT_142b57e30[];

void FUN_1429ac240()
{
    FUN_1402d1b70(DAT_1458d41b0, "EpicLootEpicKeyword", 4, DAT_142c59f00);
    FUN_142936bcc(DAT_142b57e30);
}
}   // namespace f4m_1429ac240

// @f4 0x1429ac280
namespace f4m_1429ac280 {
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
extern Setting DAT_1436d7a30;   // INISetting "bShowLLRandomRolls:Debug"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b57e40();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bShowLLRandomRolls:Debug": registers it with the INISettingCollection.
// src: STRING "bShowLLRandomRolls:Debug" (the key of the setting at DAT_1436d7a30)
void InitINISetting_bShowLLRandomRolls_Debug()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436d7a30);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b57e40);
}
}   // namespace f4m_1429ac280

// @f4 0x1429ac2e0
namespace f4m_1429ac2e0 {
extern float DAT_1436d78f4;
extern float DAT_1458d41ac;

// Derives one global setting from another at startup.
void FUN_1429ac2e0()
{
    DAT_1458d41ac = 1.0f / DAT_1436d78f4;
}
}   // namespace f4m_1429ac2e0

// @f4 0x1429ac300
namespace f4m_1429ac300 {
extern float DAT_1458d41a4;
extern float DAT_1458d41a8;

void FUN_1429ac300()
{
    DAT_1458d41a8 = DAT_1458d41a4;
}
}   // namespace f4m_1429ac300

// @f4 0x1429ac320
namespace f4m_1429ac320 {
extern float DAT_1458d4198;
extern float DAT_1458d419c;

void FUN_1429ac320()
{
    DAT_1458d419c = DAT_1458d4198;
}
}   // namespace f4m_1429ac320

// @f4 0x1429ac340
namespace f4m_1429ac340 {
extern float DAT_1458d4198;
extern float DAT_1458d41a0;

void FUN_1429ac340()
{
    DAT_1458d41a0 = DAT_1458d4198;
}
}   // namespace f4m_1429ac340

// @f4 0x1429ac810
namespace f4m_1429ac810 {
extern "C" float DAT_1458d41ac;
extern "C" float DAT_1458d4200;
extern "C" float DAT_1458d4204;
extern "C" float DAT_1458d4208;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ac810()
{
    float v = DAT_1458d41ac;
    DAT_1458d4200 = v;
    DAT_1458d4204 = v;
    DAT_1458d4208 = v;
}
}   // namespace f4m_1429ac810

// @f4 0x1429ac840
namespace f4m_1429ac840 {
extern "C" float DAT_1436d78f4;
extern "C" float DAT_1458d41f0;
extern "C" float DAT_1458d41f4;
extern "C" float DAT_1458d41f8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ac840()
{
    float v = DAT_1436d78f4;
    DAT_1458d41f0 = v;
    DAT_1458d41f4 = v;
    DAT_1458d41f8 = v;
}
}   // namespace f4m_1429ac840

// @f4 0x1429ac870
namespace f4m_1429ac870 {
extern uint8_t DAT_142b58140;
void* FUN_142936bcc(void*);

void* FUN_1429ac870(void) {
    return FUN_142936bcc(&DAT_142b58140);
}
}   // namespace f4m_1429ac870

// @f4 0x1429ac880
namespace f4m_1429ac880 {
extern uint8_t DAT_142b58150;
void* FUN_142936bcc(void*);

void* FUN_1429ac880(void) {
    return FUN_142936bcc(&DAT_142b58150);
}
}   // namespace f4m_1429ac880

// @f4 0x1429ac890
namespace f4m_1429ac890 {
extern uint8_t DAT_142b58160;
void* FUN_142936bcc(void*);

void* FUN_1429ac890(void) {
    return FUN_142936bcc(&DAT_142b58160);
}
}   // namespace f4m_1429ac890

// @f4 0x1429ac8a0
namespace f4m_1429ac8a0 {
extern unsigned char DAT_1458d4210[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429ac8a0()
{
	FUN_1414a5bf0(DAT_1458d4210, 0);
}
}   // namespace f4m_1429ac8a0

// @f4 0x1429aca30
namespace f4m_1429aca30 {
extern float DAT_1458d4228;
extern float DAT_1458d4234;

// Derives one global setting from another at startup.
void FUN_1429aca30()
{
    DAT_1458d4234 = DAT_1458d4228 * 15.0f;
}
}   // namespace f4m_1429aca30

// @f4 0x1429aca50
namespace f4m_1429aca50 {
extern float DAT_1436d7a98;
extern float DAT_1458d4228;

void FUN_1429aca50()
{
    DAT_1458d4228 = DAT_1436d7a98;
}
}   // namespace f4m_1429aca50

// @f4 0x1429aca70
namespace f4m_1429aca70 {
extern unsigned char DAT_1458d4220[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429aca70()
{
	FUN_1414a5bf0(DAT_1458d4220, 0);
}
}   // namespace f4m_1429aca70

// @f4 0x1429aca80
namespace f4m_1429aca80 {
extern float DAT_1436d7acc;
extern float DAT_1458d423c;

// Derives one global setting from another at startup.
void FUN_1429aca80()
{
    DAT_1458d423c = 1.0f / DAT_1436d7acc;
}
}   // namespace f4m_1429aca80

// @f4 0x1429acaa0
namespace f4m_1429acaa0 {
extern float DAT_1458d4234;
extern float DAT_1458d4238;

void FUN_1429acaa0()
{
    DAT_1458d4238 = DAT_1458d4234;
}
}   // namespace f4m_1429acaa0

// @f4 0x1429acac0
namespace f4m_1429acac0 {
extern float DAT_1458d4228;
extern float DAT_1458d422c;

void FUN_1429acac0()
{
    DAT_1458d422c = DAT_1458d4228;
}
}   // namespace f4m_1429acac0

// @f4 0x1429acae0
namespace f4m_1429acae0 {
extern float DAT_1458d4228;
extern float DAT_1458d4230;

void FUN_1429acae0()
{
    DAT_1458d4230 = DAT_1458d4228;
}
}   // namespace f4m_1429acae0

// @f4 0x1429acb00
namespace f4m_1429acb00 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436d7ad0[];
void FUN_1400240b0();
void FUN_142b58370();
int FUN_142936bcc(void (*callback)());

// src: string iFloraEmptyAlpha; registers the game setting and its exit handler.
int RegisterIFloraEmptyAlpha() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436d7ad0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b58370);
}
}   // namespace f4m_1429acb00

// @f4 0x1429acb60
namespace f4m_1429acb60 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436d7ae8[];
void FUN_1400240b0();
void FUN_142b583b0();
int FUN_142936bcc(void (*callback)());

// src: string iFloraFullAlpha; registers the game setting and its exit handler.
int RegisterIFloraFullAlpha() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436d7ae8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b583b0);
}
}   // namespace f4m_1429acb60

// @f4 0x1429acbc0
namespace f4m_1429acbc0 {
extern "C" float DAT_1458d423c;
extern "C" float DAT_1458d4250;
extern "C" float DAT_1458d4254;
extern "C" float DAT_1458d4258;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429acbc0()
{
    float v = DAT_1458d423c;
    DAT_1458d4250 = v;
    DAT_1458d4254 = v;
    DAT_1458d4258 = v;
}
}   // namespace f4m_1429acbc0

// @f4 0x1429acbf0
namespace f4m_1429acbf0 {
extern "C" float DAT_1436d7acc;
extern "C" float DAT_1458d4240;
extern "C" float DAT_1458d4244;
extern "C" float DAT_1458d4248;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429acbf0()
{
    float v = DAT_1436d7acc;
    DAT_1458d4240 = v;
    DAT_1458d4244 = v;
    DAT_1458d4248 = v;
}
}   // namespace f4m_1429acbf0

// @f4 0x1429acc20
namespace f4m_1429acc20 {
extern uint8_t DAT_142b583f0;
void* FUN_142936bcc(void*);

void* FUN_1429acc20(void) {
    return FUN_142936bcc(&DAT_142b583f0);
}
}   // namespace f4m_1429acc20

// @f4 0x1429acc30
namespace f4m_1429acc30 {
extern uint8_t DAT_142b58400;
void* FUN_142936bcc(void*);

void* FUN_1429acc30(void) {
    return FUN_142936bcc(&DAT_142b58400);
}
}   // namespace f4m_1429acc30

// @f4 0x1429acc40
namespace f4m_1429acc40 {
extern uint8_t DAT_142b58410;
void* FUN_142936bcc(void*);

void* FUN_1429acc40(void) {
    return FUN_142936bcc(&DAT_142b58410);
}
}   // namespace f4m_1429acc40

// @f4 0x1429acc50
namespace f4m_1429acc50 {
extern float DAT_1458d4338;
extern float DAT_1458d4344;

// Derives one global setting from another at startup.
void FUN_1429acc50()
{
    DAT_1458d4344 = DAT_1458d4338 * 15.0f;
}
}   // namespace f4m_1429acc50

// @f4 0x1429acc70
namespace f4m_1429acc70 {
extern float DAT_1436d7e48;
extern float DAT_1458d4338;

void FUN_1429acc70()
{
    DAT_1458d4338 = DAT_1436d7e48;
}
}   // namespace f4m_1429acc70

// @f4 0x1429acc90
namespace f4m_1429acc90 {
extern unsigned char DAT_1458d4350[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429acc90()
{
	FUN_1414a5bf0(DAT_1458d4350, 0);
}
}   // namespace f4m_1429acc90

// @f4 0x1429acca0
namespace f4m_1429acca0 {
extern float DAT_1458d4344;
extern float DAT_1458d4348;

void FUN_1429acca0()
{
    DAT_1458d4348 = DAT_1458d4344;
}
}   // namespace f4m_1429acca0

// @f4 0x1429accc0
namespace f4m_1429accc0 {
extern float DAT_1458d4338;
extern float DAT_1458d433c;

void FUN_1429accc0()
{
    DAT_1458d433c = DAT_1458d4338;
}
}   // namespace f4m_1429accc0

// @f4 0x1429acce0
namespace f4m_1429acce0 {
extern float DAT_1458d4338;
extern float DAT_1458d4340;

void FUN_1429acce0()
{
    DAT_1458d4340 = DAT_1458d4338;
}
}   // namespace f4m_1429acce0

// @f4 0x1429acd00
namespace f4m_1429acd00 {
extern unsigned char DAT_1438cd038[];
void FUN_142b58420();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429acd00() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b58420);
}
}   // namespace f4m_1429acd00

// @f4 0x1429acd30
namespace f4m_1429acd30 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429acd30(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429acd30

// @f4 0x1429acd40
namespace f4m_1429acd40 {
extern uint8_t DAT_142b58480;
void* FUN_142936bcc(void*);

void* FUN_1429acd40(void) {
    return FUN_142936bcc(&DAT_142b58480);
}
}   // namespace f4m_1429acd40

// @f4 0x1429acd50
namespace f4m_1429acd50 {
extern uint8_t DAT_142b58490;
void* FUN_142936bcc(void*);

void* FUN_1429acd50(void) {
    return FUN_142936bcc(&DAT_142b58490);
}
}   // namespace f4m_1429acd50

// @f4 0x1429acd60
namespace f4m_1429acd60 {
extern uint8_t DAT_142b584a0;
void* FUN_142936bcc(void*);

void* FUN_1429acd60(void) {
    return FUN_142936bcc(&DAT_142b584a0);
}
}   // namespace f4m_1429acd60

// @f4 0x1429acd70
namespace f4m_1429acd70 {
extern float DAT_1458d4368;
extern float DAT_1458d4374;

// Derives one global setting from another at startup.
void FUN_1429acd70()
{
    DAT_1458d4374 = DAT_1458d4368 * 15.0f;
}
}   // namespace f4m_1429acd70

// @f4 0x1429acd90
namespace f4m_1429acd90 {
extern float DAT_1436d7ea0;
extern float DAT_1458d4368;

void FUN_1429acd90()
{
    DAT_1458d4368 = DAT_1436d7ea0;
}
}   // namespace f4m_1429acd90

// @f4 0x1429acdb0
namespace f4m_1429acdb0 {
extern unsigned char DAT_1458d4360[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429acdb0()
{
	FUN_1414a5bf0(DAT_1458d4360, 0);
}
}   // namespace f4m_1429acdb0

// @f4 0x1429acdc0
namespace f4m_1429acdc0 {
extern float DAT_1436d7ed4;
extern float DAT_1458d437c;

// Derives one global setting from another at startup.
void FUN_1429acdc0()
{
    DAT_1458d437c = 1.0f / DAT_1436d7ed4;
}
}   // namespace f4m_1429acdc0

// @f4 0x1429acde0
namespace f4m_1429acde0 {
extern float DAT_1458d4374;
extern float DAT_1458d4378;

void FUN_1429acde0()
{
    DAT_1458d4378 = DAT_1458d4374;
}
}   // namespace f4m_1429acde0

// @f4 0x1429ace00
namespace f4m_1429ace00 {
extern float DAT_1458d4368;
extern float DAT_1458d436c;

void FUN_1429ace00()
{
    DAT_1458d436c = DAT_1458d4368;
}
}   // namespace f4m_1429ace00

// @f4 0x1429ace20
namespace f4m_1429ace20 {
extern float DAT_1458d4368;
extern float DAT_1458d4370;

void FUN_1429ace20()
{
    DAT_1458d4370 = DAT_1458d4368;
}
}   // namespace f4m_1429ace20

// @f4 0x1429ace40
namespace f4m_1429ace40 {
extern "C" float DAT_1458d437c;
extern "C" float DAT_1458d4390;
extern "C" float DAT_1458d4394;
extern "C" float DAT_1458d4398;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ace40()
{
    float v = DAT_1458d437c;
    DAT_1458d4390 = v;
    DAT_1458d4394 = v;
    DAT_1458d4398 = v;
}
}   // namespace f4m_1429ace40

// @f4 0x1429ace70
namespace f4m_1429ace70 {
extern "C" float DAT_1436d7ed4;
extern "C" float DAT_1458d4380;
extern "C" float DAT_1458d4384;
extern "C" float DAT_1458d4388;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ace70()
{
    float v = DAT_1436d7ed4;
    DAT_1458d4380 = v;
    DAT_1458d4384 = v;
    DAT_1458d4388 = v;
}
}   // namespace f4m_1429ace70

// @f4 0x1429acea0
namespace f4m_1429acea0 {
extern uint8_t DAT_142b584b0;
void* FUN_142936bcc(void*);

void* FUN_1429acea0(void) {
    return FUN_142936bcc(&DAT_142b584b0);
}
}   // namespace f4m_1429acea0

// @f4 0x1429aceb0
namespace f4m_1429aceb0 {
extern uint8_t DAT_142b584c0;
void* FUN_142936bcc(void*);

void* FUN_1429aceb0(void) {
    return FUN_142936bcc(&DAT_142b584c0);
}
}   // namespace f4m_1429aceb0

// @f4 0x1429acec0
namespace f4m_1429acec0 {
extern unsigned char DAT_1458d43a0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429acec0()
{
	FUN_1414a5bf0(DAT_1458d43a0, 0);
}
}   // namespace f4m_1429acec0

// @f4 0x1429aced0
namespace f4m_1429aced0 {
extern uint8_t DAT_142b584d0;
void* FUN_142936bcc(void*);

void* FUN_1429aced0(void) {
    return FUN_142936bcc(&DAT_142b584d0);
}
}   // namespace f4m_1429aced0

// @f4 0x1429acee0
namespace f4m_1429acee0 {
extern uint8_t DAT_142b584e0;
void* FUN_142936bcc(void*);

void* FUN_1429acee0(void) {
    return FUN_142936bcc(&DAT_142b584e0);
}
}   // namespace f4m_1429acee0

// @f4 0x1429acef0
namespace f4m_1429acef0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b584f0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429acef0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b584f0);
}
}   // namespace f4m_1429acef0

// @f4 0x1429acf20
namespace f4m_1429acf20 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429acf20(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429acf20

// @f4 0x1429acf30
namespace f4m_1429acf30 {
extern uint8_t DAT_142b58550;
void* FUN_142936bcc(void*);

void* FUN_1429acf30(void) {
    return FUN_142936bcc(&DAT_142b58550);
}
}   // namespace f4m_1429acf30

// @f4 0x1429acf40
namespace f4m_1429acf40 {
extern uint8_t DAT_142b58560;
void* FUN_142936bcc(void*);

void* FUN_1429acf40(void) {
    return FUN_142936bcc(&DAT_142b58560);
}
}   // namespace f4m_1429acf40

// @f4 0x1429acf50
namespace f4m_1429acf50 {
extern uint8_t DAT_142b58570;
void* FUN_142936bcc(void*);

void* FUN_1429acf50(void) {
    return FUN_142936bcc(&DAT_142b58570);
}
}   // namespace f4m_1429acf50

// @f4 0x1429acf60
namespace f4m_1429acf60 {
extern float DAT_1458d43b8;
extern float DAT_1458d43c4;

// Derives one global setting from another at startup.
void FUN_1429acf60()
{
    DAT_1458d43c4 = DAT_1458d43b8 * 15.0f;
}
}   // namespace f4m_1429acf60

// @f4 0x1429acf80
namespace f4m_1429acf80 {
extern float DAT_1436d7f20;
extern float DAT_1458d43b8;

void FUN_1429acf80()
{
    DAT_1458d43b8 = DAT_1436d7f20;
}
}   // namespace f4m_1429acf80

// @f4 0x1429acfa0
namespace f4m_1429acfa0 {
extern unsigned char DAT_1458d43b0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429acfa0()
{
	FUN_1414a5bf0(DAT_1458d43b0, 0);
}
}   // namespace f4m_1429acfa0

// @f4 0x1429acfb0
namespace f4m_1429acfb0 {
extern float DAT_1436d7f54;
extern float DAT_1458d43cc;

// Derives one global setting from another at startup.
void FUN_1429acfb0()
{
    DAT_1458d43cc = 1.0f / DAT_1436d7f54;
}
}   // namespace f4m_1429acfb0

// @f4 0x1429acfd0
namespace f4m_1429acfd0 {
extern float DAT_1458d43c4;
extern float DAT_1458d43c8;

void FUN_1429acfd0()
{
    DAT_1458d43c8 = DAT_1458d43c4;
}
}   // namespace f4m_1429acfd0

// @f4 0x1429acff0
namespace f4m_1429acff0 {
extern float DAT_1458d43b8;
extern float DAT_1458d43bc;

void FUN_1429acff0()
{
    DAT_1458d43bc = DAT_1458d43b8;
}
}   // namespace f4m_1429acff0
