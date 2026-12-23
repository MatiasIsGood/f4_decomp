// src/f4staging/f4blk_1429b0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429bf020
namespace f4m_1429bf020 {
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

extern Setting DAT_1436decb0;
void DestroyINISetting_fLockToWalkTime_Controls();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fLockToWalkTime:Controls"
void InitINISetting_fLockToWalkTime_Controls()
{
    INISettingCollection::Register(&DAT_1436decb0, 0.5f);
    FUN_142936bcc(DestroyINISetting_fLockToWalkTime_Controls);
}
}   // namespace f4m_1429bf020

// @f4 0x1429bf090
namespace f4m_1429bf090 {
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

extern Setting DAT_1436dece0;
void DestroyINISetting_fAccelerationDampeningMult_Controls();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fAccelerationDampeningMult:Controls"
void InitINISetting_fAccelerationDampeningMult_Controls()
{
    INISettingCollection::Register(&DAT_1436dece0, 1.0f);
    FUN_142936bcc(DestroyINISetting_fAccelerationDampeningMult_Controls);
}
}   // namespace f4m_1429bf090

// @f4 0x1429bf100
namespace f4m_1429bf100 {
extern float DAT_1458e1b04;
extern float DAT_1458e1b08;

void FUN_1429bf100()
{
    DAT_1458e1b08 = DAT_1458e1b04;
}
}   // namespace f4m_1429bf100

// @f4 0x1429bf120
namespace f4m_1429bf120 {
extern float DAT_1458e1af8;
extern float DAT_1458e1afc;

void FUN_1429bf120()
{
    DAT_1458e1afc = DAT_1458e1af8;
}
}   // namespace f4m_1429bf120

// @f4 0x1429bf140
namespace f4m_1429bf140 {
extern float DAT_1458e1af8;
extern float DAT_1458e1b00;

void FUN_1429bf140()
{
    DAT_1458e1b00 = DAT_1458e1af8;
}
}   // namespace f4m_1429bf140

// @f4 0x1429bf160
namespace f4m_1429bf160 {
extern uint8_t DAT_142b61b00;
void* FUN_142936bcc(void*);

void* FUN_1429bf160(void) {
    return FUN_142936bcc(&DAT_142b61b00);
}
}   // namespace f4m_1429bf160

// @f4 0x1429bf170
namespace f4m_1429bf170 {
extern uint8_t DAT_142b61b10;
void* FUN_142936bcc(void*);

void* FUN_1429bf170(void) {
    return FUN_142936bcc(&DAT_142b61b10);
}
}   // namespace f4m_1429bf170

// @f4 0x1429bf180
namespace f4m_1429bf180 {
extern float DAT_1458e1b48;
extern float DAT_142c494e8;
extern float DAT_1458e1b54;

void FUN_1429bf180()
{
	DAT_1458e1b54 = DAT_142c494e8 * DAT_1458e1b48;
}
}   // namespace f4m_1429bf180

// @f4 0x1429bf1a0
namespace f4m_1429bf1a0 {
extern float DAT_1436df060;
extern float DAT_1458e1b48;

void FUN_1429bf1a0()
{
    DAT_1458e1b48 = DAT_1436df060;
}
}   // namespace f4m_1429bf1a0

// @f4 0x1429bf1c0
namespace f4m_1429bf1c0 {
extern unsigned char DAT_1458e1b40[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429bf1c0()
{
	FUN_1414a5bf0(DAT_1458e1b40, 0);
}
}   // namespace f4m_1429bf1c0

// @f4 0x1429bf1d0
namespace f4m_1429bf1d0 {
extern float DAT_1458e1b54;
extern float DAT_1458e1b58;

void FUN_1429bf1d0()
{
    DAT_1458e1b58 = DAT_1458e1b54;
}
}   // namespace f4m_1429bf1d0

// @f4 0x1429bf1f0
namespace f4m_1429bf1f0 {
extern float DAT_1458e1b48;
extern float DAT_1458e1b4c;

void FUN_1429bf1f0()
{
    DAT_1458e1b4c = DAT_1458e1b48;
}
}   // namespace f4m_1429bf1f0

// @f4 0x1429bf210
namespace f4m_1429bf210 {
extern float DAT_1458e1b48;
extern float DAT_1458e1b50;

void FUN_1429bf210()
{
    DAT_1458e1b50 = DAT_1458e1b48;
}
}   // namespace f4m_1429bf210

// @f4 0x1429bf230
namespace f4m_1429bf230 {
extern unsigned char DAT_1438cd038[];
void FUN_142b61b20();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429bf230() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b61b20);
}
}   // namespace f4m_1429bf230

// @f4 0x1429bf260
namespace f4m_1429bf260 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429bf260(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429bf260

// @f4 0x1429bf270
namespace f4m_1429bf270 {
extern uint8_t DAT_142b61b80;
void* FUN_142936bcc(void*);

void* FUN_1429bf270(void) {
    return FUN_142936bcc(&DAT_142b61b80);
}
}   // namespace f4m_1429bf270

// @f4 0x1429bf280
namespace f4m_1429bf280 {
extern uint8_t DAT_142b61b90;
void* FUN_142936bcc(void*);

void* FUN_1429bf280(void) {
    return FUN_142936bcc(&DAT_142b61b90);
}
}   // namespace f4m_1429bf280

// @f4 0x1429bf290
namespace f4m_1429bf290 {
extern uint8_t DAT_142b61ba0;
void* FUN_142936bcc(void*);

void* FUN_1429bf290(void) {
    return FUN_142936bcc(&DAT_142b61ba0);
}
}   // namespace f4m_1429bf290

// @f4 0x1429bf2a0
namespace f4m_1429bf2a0 {
extern uint8_t DAT_142b61bb0;
void* FUN_142936bcc(void*);

void* FUN_1429bf2a0(void) {
    return FUN_142936bcc(&DAT_142b61bb0);
}
}   // namespace f4m_1429bf2a0

// @f4 0x1429bf2b0
namespace f4m_1429bf2b0 {
extern uint8_t DAT_142b61bc0;
void* FUN_142936bcc(void*);

void* FUN_1429bf2b0(void) {
    return FUN_142936bcc(&DAT_142b61bc0);
}
}   // namespace f4m_1429bf2b0

// @f4 0x1429bf2c0
namespace f4m_1429bf2c0 {
extern uint8_t DAT_142b61bd0;
void* FUN_142936bcc(void*);

void* FUN_1429bf2c0(void) {
    return FUN_142936bcc(&DAT_142b61bd0);
}
}   // namespace f4m_1429bf2c0

// @f4 0x1429bf2d0
namespace f4m_1429bf2d0 {
extern float DAT_1458e1b6c;
extern float DAT_142c494e8;
extern float DAT_1458e1b78;

void FUN_1429bf2d0()
{
	DAT_1458e1b78 = DAT_142c494e8 * DAT_1458e1b6c;
}
}   // namespace f4m_1429bf2d0

// @f4 0x1429bf2f0
namespace f4m_1429bf2f0 {
extern float DAT_1436df09c;
extern float DAT_1458e1b6c;

void FUN_1429bf2f0()
{
    DAT_1458e1b6c = DAT_1436df09c;
}
}   // namespace f4m_1429bf2f0

// @f4 0x1429bf310
namespace f4m_1429bf310 {
extern unsigned char DAT_1458e1b60[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429bf310()
{
	FUN_1414a5bf0(DAT_1458e1b60, 0);
}
}   // namespace f4m_1429bf310

// @f4 0x1429bf320
namespace f4m_1429bf320 {
extern float DAT_1436df0ac;
extern float DAT_1458e1b68;

float FUN_1429bf320()
{
    DAT_1458e1b68 = 1.0f / DAT_1436df0ac;
    return 1.0f / DAT_1436df0ac;
}
}   // namespace f4m_1429bf320

// @f4 0x1429bf340
namespace f4m_1429bf340 {
extern float DAT_1458e1b78;
extern float DAT_1458e1b7c;

void FUN_1429bf340()
{
    DAT_1458e1b7c = DAT_1458e1b78;
}
}   // namespace f4m_1429bf340

// @f4 0x1429bf360
namespace f4m_1429bf360 {
extern float DAT_1458e1b6c;
extern float DAT_1458e1b70;

void FUN_1429bf360()
{
    DAT_1458e1b70 = DAT_1458e1b6c;
}
}   // namespace f4m_1429bf360

// @f4 0x1429bf380
namespace f4m_1429bf380 {
extern float DAT_1458e1b6c;
extern float DAT_1458e1b74;

void FUN_1429bf380()
{
    DAT_1458e1b74 = DAT_1458e1b6c;
}
}   // namespace f4m_1429bf380

// @f4 0x1429bf3a0
namespace f4m_1429bf3a0 {
extern "C" float DAT_1458e1b68;
extern "C" float DAT_1458e1b90;
extern "C" float DAT_1458e1b94;
extern "C" float DAT_1458e1b98;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429bf3a0()
{
    float v = DAT_1458e1b68;
    DAT_1458e1b90 = v;
    DAT_1458e1b94 = v;
    DAT_1458e1b98 = v;
}
}   // namespace f4m_1429bf3a0

// @f4 0x1429bf3d0
namespace f4m_1429bf3d0 {
extern "C" float DAT_1436df0ac;
extern "C" float DAT_1458e1b80;
extern "C" float DAT_1458e1b84;
extern "C" float DAT_1458e1b88;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429bf3d0()
{
    float v = DAT_1436df0ac;
    DAT_1458e1b80 = v;
    DAT_1458e1b84 = v;
    DAT_1458e1b88 = v;
}
}   // namespace f4m_1429bf3d0

// @f4 0x1429bf400
namespace f4m_1429bf400 {
extern uint8_t DAT_142b61be0;
void* FUN_142936bcc(void*);

void* FUN_1429bf400(void) {
    return FUN_142936bcc(&DAT_142b61be0);
}
}   // namespace f4m_1429bf400

// @f4 0x1429bf410
namespace f4m_1429bf410 {
extern uint8_t DAT_142b61bf0;
void* FUN_142936bcc(void*);

void* FUN_1429bf410(void) {
    return FUN_142936bcc(&DAT_142b61bf0);
}
}   // namespace f4m_1429bf410

// @f4 0x1429bf420
namespace f4m_1429bf420 {
extern unsigned char DAT_1458e1ba0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429bf420()
{
	FUN_1414a5bf0(DAT_1458e1ba0, 0);
}
}   // namespace f4m_1429bf420

// @f4 0x1429bf430
namespace f4m_1429bf430 {
extern float DAT_1436df0f0;
extern float DAT_1458e1ba8;

float FUN_1429bf430()
{
    DAT_1458e1ba8 = 1.0f / DAT_1436df0f0;
    return 1.0f / DAT_1436df0f0;
}
}   // namespace f4m_1429bf430

// @f4 0x1429bf450
namespace f4m_1429bf450 {
extern "C" float DAT_1458e1ba8;
extern "C" float DAT_1458e1bc0;
extern "C" float DAT_1458e1bc4;
extern "C" float DAT_1458e1bc8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429bf450()
{
    float v = DAT_1458e1ba8;
    DAT_1458e1bc0 = v;
    DAT_1458e1bc4 = v;
    DAT_1458e1bc8 = v;
}
}   // namespace f4m_1429bf450

// @f4 0x1429bf480
namespace f4m_1429bf480 {
extern "C" float DAT_1436df0f0;
extern "C" float DAT_1458e1bb0;
extern "C" float DAT_1458e1bb4;
extern "C" float DAT_1458e1bb8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429bf480()
{
    float v = DAT_1436df0f0;
    DAT_1458e1bb0 = v;
    DAT_1458e1bb4 = v;
    DAT_1458e1bb8 = v;
}
}   // namespace f4m_1429bf480

// @f4 0x1429bf4b0
namespace f4m_1429bf4b0 {
extern float DAT_1458e1bd0;
extern float DAT_142c494e8;
extern float DAT_1458e1bdc;

void FUN_1429bf4b0()
{
	DAT_1458e1bdc = DAT_142c494e8 * DAT_1458e1bd0;
}
}   // namespace f4m_1429bf4b0

// @f4 0x1429bf4d0
namespace f4m_1429bf4d0 {
extern float DAT_1436df1ec;
extern float DAT_1458e1bd0;

void FUN_1429bf4d0()
{
    DAT_1458e1bd0 = DAT_1436df1ec;
}
}   // namespace f4m_1429bf4d0

// @f4 0x1429bf4f0
namespace f4m_1429bf4f0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_141b10470(uint32_t* object, const char* name, void* context, void* reserved);
void FUN_140289450(unsigned char* object, uint32_t value);
int FUN_142936bcc(void* destructor);

extern uint32_t DAT_1458e1bf8;
extern unsigned char DAT_1458e1bf0[];
extern unsigned char DAT_142b61c00[];

void FUN_1429bf4f0()
{
    if (DAT_1458e1bf8 == 0)
        FUN_141b10470(&DAT_1458e1bf8, "QuestPathingRequest", nullptr, nullptr);
    FUN_140289450(DAT_1458e1bf0, DAT_1458e1bf8);
    FUN_142936bcc(DAT_142b61c00);
}
}   // namespace f4m_1429bf4f0

// @f4 0x1429bf540
namespace f4m_1429bf540 {
extern int DAT_1458e1bf8;
extern unsigned char DAT_1458e1be8[];
void FUN_140289510(void*, int);
void FUN_141b10470(void*, const char*, int, int);
void FUN_142936bcc(void (*)());
void FUN_142b61c10();

void FUN_1429bf540()
{
    if (DAT_1458e1bf8 == 0)
    {
        FUN_141b10470(&DAT_1458e1bf8, "QuestPathingRequest", 0, 0);
    }
    FUN_140289510(DAT_1458e1be8, DAT_1458e1bf8);
    FUN_142936bcc(FUN_142b61c10);
}
}   // namespace f4m_1429bf540

// @f4 0x1429bf590
namespace f4m_1429bf590 {
extern float DAT_1458e1bdc;
extern float DAT_1458e1be0;

void FUN_1429bf590()
{
    DAT_1458e1be0 = DAT_1458e1bdc;
}
}   // namespace f4m_1429bf590

// @f4 0x1429bf5b0
namespace f4m_1429bf5b0 {
extern float DAT_1458e1bd0;
extern float DAT_1458e1bd4;

void FUN_1429bf5b0()
{
    DAT_1458e1bd4 = DAT_1458e1bd0;
}
}   // namespace f4m_1429bf5b0

// @f4 0x1429bf5d0
namespace f4m_1429bf5d0 {
extern float DAT_1458e1bd0;
extern float DAT_1458e1bd8;

void FUN_1429bf5d0()
{
    DAT_1458e1bd8 = DAT_1458e1bd0;
}
}   // namespace f4m_1429bf5d0

// @f4 0x1429bf5f0
namespace f4m_1429bf5f0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b61c40();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429bf5f0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b61c40);
}
}   // namespace f4m_1429bf5f0

// @f4 0x1429bf620
namespace f4m_1429bf620 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429bf620(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429bf620

// @f4 0x1429bf630
namespace f4m_1429bf630 {
extern uint8_t DAT_142b61ca0;
void* FUN_142936bcc(void*);

void* FUN_1429bf630(void) {
    return FUN_142936bcc(&DAT_142b61ca0);
}
}   // namespace f4m_1429bf630

// @f4 0x1429bf640
namespace f4m_1429bf640 {
extern uint8_t DAT_142b61cb0;
void* FUN_142936bcc(void*);

void* FUN_1429bf640(void) {
    return FUN_142936bcc(&DAT_142b61cb0);
}
}   // namespace f4m_1429bf640

// @f4 0x1429bf650
namespace f4m_1429bf650 {
extern uint8_t DAT_142b61cc0;
void* FUN_142936bcc(void*);

void* FUN_1429bf650(void) {
    return FUN_142936bcc(&DAT_142b61cc0);
}
}   // namespace f4m_1429bf650

// @f4 0x1429bf660
namespace f4m_1429bf660 {
extern uint8_t DAT_142b61cd0;
void* FUN_142936bcc(void*);

void* FUN_1429bf660(void) {
    return FUN_142936bcc(&DAT_142b61cd0);
}
}   // namespace f4m_1429bf660

// @f4 0x1429bf670
namespace f4m_1429bf670 {
extern unsigned char DAT_1458e2860[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429bf670()
{
	FUN_1414a5bf0(DAT_1458e2860, 0);
}
}   // namespace f4m_1429bf670

// @f4 0x1429bf680
namespace f4m_1429bf680 {
extern unsigned char DAT_1436df598[];
void FUN_140151bd0(unsigned char, void*);
void FUN_142936bcc(void (*)());
void FUN_142b61ce0();

void FUN_1429bf680()
{
    FUN_140151bd0(0x3d, DAT_1436df598);
    FUN_142936bcc(FUN_142b61ce0);
}
}   // namespace f4m_1429bf680

// @f4 0x1429bf6e0
namespace f4m_1429bf6e0 {
class BSFixedString;

extern BSFixedString DAT_1458e2870;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b61d40();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429bf6e0()
{
    FUN_141b41d40(&DAT_1458e2870, "Default Region Name");
    FUN_142936bcc(FUN_142b61d40);
}
}   // namespace f4m_1429bf6e0

// @f4 0x1429bf790
namespace f4m_1429bf790 {
extern unsigned char DAT_1458e2910[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429bf790()
{
	FUN_1414a5bf0(DAT_1458e2910, 0);
}
}   // namespace f4m_1429bf790

// @f4 0x1429bf7a0
namespace f4m_1429bf7a0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b61dd0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429bf7a0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b61dd0);
}
}   // namespace f4m_1429bf7a0

// @f4 0x1429bf7d0
namespace f4m_1429bf7d0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429bf7d0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429bf7d0

// @f4 0x1429bf7e0
namespace f4m_1429bf7e0 {
extern void DAT_142b61e30();
extern void FUN_142936bcc(void (*cleanup)());

void FUN_1429bf7e0() {
    FUN_142936bcc(DAT_142b61e30);
}
}   // namespace f4m_1429bf7e0

// @f4 0x1429bf7f0
namespace f4m_1429bf7f0 {
extern uint8_t DAT_142b61e40;
void* FUN_142936bcc(void*);

void* FUN_1429bf7f0(void) {
    return FUN_142936bcc(&DAT_142b61e40);
}
}   // namespace f4m_1429bf7f0

// @f4 0x1429bf800
namespace f4m_1429bf800 {
extern uint8_t DAT_142b61e50;
void* FUN_142936bcc(void*);

void* FUN_1429bf800(void) {
    return FUN_142936bcc(&DAT_142b61e50);
}
}   // namespace f4m_1429bf800

// @f4 0x1429bf810
namespace f4m_1429bf810 {
extern float DAT_1458e2920;
extern float DAT_142c494e8;
extern float DAT_1458e292c;

void FUN_1429bf810()
{
	DAT_1458e292c = DAT_142c494e8 * DAT_1458e2920;
}
}   // namespace f4m_1429bf810

// @f4 0x1429bf830
namespace f4m_1429bf830 {
extern float DAT_1436df9c0;
extern float DAT_1458e2920;

void FUN_1429bf830()
{
    DAT_1458e2920 = DAT_1436df9c0;
}
}   // namespace f4m_1429bf830

// @f4 0x1429bf850
namespace f4m_1429bf850 {
extern unsigned char DAT_1458e2938[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429bf850()
{
	FUN_1414a5bf0(DAT_1458e2938, 0);
}
}   // namespace f4m_1429bf850

// @f4 0x1429bf860
namespace f4m_1429bf860 {
extern float DAT_1436df9f4;
extern float DAT_1458e2934;

float FUN_1429bf860()
{
    DAT_1458e2934 = 1.0f / DAT_1436df9f4;
    return 1.0f / DAT_1436df9f4;
}
}   // namespace f4m_1429bf860

// @f4 0x1429bf880
namespace f4m_1429bf880 {
extern float DAT_1458e292c;
extern float DAT_1458e2930;

void FUN_1429bf880()
{
    DAT_1458e2930 = DAT_1458e292c;
}
}   // namespace f4m_1429bf880

// @f4 0x1429bf8a0
namespace f4m_1429bf8a0 {
extern float DAT_1458e2920;
extern float DAT_1458e2924;

void FUN_1429bf8a0()
{
    DAT_1458e2924 = DAT_1458e2920;
}
}   // namespace f4m_1429bf8a0

// @f4 0x1429bf8c0
namespace f4m_1429bf8c0 {
extern float DAT_1458e2920;
extern float DAT_1458e2928;

void FUN_1429bf8c0()
{
    DAT_1458e2928 = DAT_1458e2920;
}
}   // namespace f4m_1429bf8c0

// @f4 0x1429bf8e0
namespace f4m_1429bf8e0 {
extern "C" float DAT_1458e2934;
extern "C" float DAT_1458e2950;
extern "C" float DAT_1458e2954;
extern "C" float DAT_1458e2958;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429bf8e0()
{
    float v = DAT_1458e2934;
    DAT_1458e2950 = v;
    DAT_1458e2954 = v;
    DAT_1458e2958 = v;
}
}   // namespace f4m_1429bf8e0

// @f4 0x1429bf910
namespace f4m_1429bf910 {
extern "C" float DAT_1436df9f4;
extern "C" float DAT_1458e2940;
extern "C" float DAT_1458e2944;
extern "C" float DAT_1458e2948;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429bf910()
{
    float v = DAT_1436df9f4;
    DAT_1458e2940 = v;
    DAT_1458e2944 = v;
    DAT_1458e2948 = v;
}
}   // namespace f4m_1429bf910

// @f4 0x1429bf940
namespace f4m_1429bf940 {
extern void* DAT_1436dfbf8;
extern void* DAT_142c6aa28[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b61e60();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429bf940()
{
	FUN_140151bd0(0x97, &DAT_1436dfbf8);
	DAT_1436dfbf8 = DAT_142c6aa28;
	FUN_142936bcc(FUN_142b61e60);
}
}   // namespace f4m_1429bf940

// @f4 0x1429bf990
namespace f4m_1429bf990 {
extern float DAT_1458e2978;
extern float DAT_142c494e8;
extern float DAT_1458e2984;

void FUN_1429bf990()
{
	DAT_1458e2984 = DAT_142c494e8 * DAT_1458e2978;
}
}   // namespace f4m_1429bf990

// @f4 0x1429bf9b0
namespace f4m_1429bf9b0 {
extern float DAT_1436dfdf0;
extern float DAT_1458e2978;

void FUN_1429bf9b0()
{
    DAT_1458e2978 = DAT_1436dfdf0;
}
}   // namespace f4m_1429bf9b0

// @f4 0x1429bf9d0
namespace f4m_1429bf9d0 {
extern unsigned char DAT_1458e2990[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429bf9d0()
{
	FUN_1414a5bf0(DAT_1458e2990, 0);
}
}   // namespace f4m_1429bf9d0

// @f4 0x1429bf9e0
namespace f4m_1429bf9e0 {
extern float DAT_1458e2984;
extern float DAT_1458e2988;

void FUN_1429bf9e0()
{
    DAT_1458e2988 = DAT_1458e2984;
}
}   // namespace f4m_1429bf9e0

// @f4 0x1429bfa00
namespace f4m_1429bfa00 {
extern float DAT_1458e2978;
extern float DAT_1458e297c;

void FUN_1429bfa00()
{
    DAT_1458e297c = DAT_1458e2978;
}
}   // namespace f4m_1429bfa00

// @f4 0x1429bfa20
namespace f4m_1429bfa20 {
extern float DAT_1458e2978;
extern float DAT_1458e2980;

void FUN_1429bfa20()
{
    DAT_1458e2980 = DAT_1458e2978;
}
}   // namespace f4m_1429bfa20

// @f4 0x1429bfa40
namespace f4m_1429bfa40 {
class BSFixedString;

extern BSFixedString DAT_1458e29a8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b61eb0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429bfa40()
{
    FUN_141b41d40(&DAT_1458e29a8, "RefColl");
    FUN_142936bcc(FUN_142b61eb0);
}
}   // namespace f4m_1429bfa40

// @f4 0x1429bfac0
namespace f4m_1429bfac0 {
extern unsigned char DAT_1458e29a0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429bfac0()
{
	FUN_1414a5bf0(DAT_1458e29a0, 0);
}
}   // namespace f4m_1429bfac0

// @f4 0x1429bfad0
namespace f4m_1429bfad0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b61f40();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429bfad0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b61f40);
}
}   // namespace f4m_1429bfad0

// @f4 0x1429bfb00
namespace f4m_1429bfb00 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429bfb00(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429bfb00

// @f4 0x1429bfb10
namespace f4m_1429bfb10 {
extern uint8_t DAT_142b61fa0;
void* FUN_142936bcc(void*);

void* FUN_1429bfb10(void) {
    return FUN_142936bcc(&DAT_142b61fa0);
}
}   // namespace f4m_1429bfb10

// @f4 0x1429bfb20
namespace f4m_1429bfb20 {
extern uint8_t DAT_142b61fb0;
void* FUN_142936bcc(void*);

void* FUN_1429bfb20(void) {
    return FUN_142936bcc(&DAT_142b61fb0);
}
}   // namespace f4m_1429bfb20

// @f4 0x1429bfb30
namespace f4m_1429bfb30 {
extern uint8_t DAT_142b61fc0;
void* FUN_142936bcc(void*);

void* FUN_1429bfb30(void) {
    return FUN_142936bcc(&DAT_142b61fc0);
}
}   // namespace f4m_1429bfb30

// @f4 0x1429bfb40
namespace f4m_1429bfb40 {
extern uint8_t DAT_142b61fd0;
void* FUN_142936bcc(void*);

void* FUN_1429bfb40(void) {
    return FUN_142936bcc(&DAT_142b61fd0);
}
}   // namespace f4m_1429bfb40

// @f4 0x1429bfb50
namespace f4m_1429bfb50 {
extern uint8_t DAT_142b61fe0;
void* FUN_142936bcc(void*);

void* FUN_1429bfb50(void) {
    return FUN_142936bcc(&DAT_142b61fe0);
}
}   // namespace f4m_1429bfb50

// @f4 0x1429bfb60
namespace f4m_1429bfb60 {
extern uint8_t DAT_142b61ff0;
void* FUN_142936bcc(void*);

void* FUN_1429bfb60(void) {
    return FUN_142936bcc(&DAT_142b61ff0);
}
}   // namespace f4m_1429bfb60

// @f4 0x1429bfb70
namespace f4m_1429bfb70 {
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
extern Setting DAT_1436e00c8;   // INISetting "bDisplayCutPlanes:Dismemberment"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b62000();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDisplayCutPlanes:Dismemberment": registers it with the INISettingCollection.
// src: STRING "bDisplayCutPlanes:Dismemberment" (the key of the setting at DAT_1436e00c8)
void InitINISetting_bDisplayCutPlanes_Dismemberment()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436e00c8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b62000);
}
}   // namespace f4m_1429bfb70

// @f4 0x1429bfbd0
namespace f4m_1429bfbd0 {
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
extern Setting DAT_1436e00b0;   // INISetting "iNumSteps:Dismemberment"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b62040();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iNumSteps:Dismemberment": registers it with the INISettingCollection.
// src: STRING "iNumSteps:Dismemberment" (the key of the setting at DAT_1436e00b0)
void InitINISetting_iNumSteps_Dismemberment()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436e00b0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b62040);
}
}   // namespace f4m_1429bfbd0

// @f4 0x1429bfc30
namespace f4m_1429bfc30 {
void FUN_141ba6400(void* typeInfo, const char* typeName, void* typeData);
extern uint8_t DAT_1458e29d8;
extern uint8_t DAT_145c0a130;

// Registers the BSDismembermentExtraData type.
// src: string "BSDismembermentExtraData" in the executable
void FUN_1429bfc30()
{
    FUN_141ba6400(&DAT_1458e29d8, "BSDismembermentExtraData", &DAT_145c0a130);
}
}   // namespace f4m_1429bfc30

// @f4 0x1429bfc50
namespace f4m_1429bfc50 {
extern "C" {
void FUN_141ba6400(void* a, const char* name, void* c);
extern uint8_t DAT_1458e29f0;
extern uint8_t DAT_145c0a130;
}

// src: string BSDismembermentLimbExtraData; registers this Gamebryo type.
void RegisterType_BSDismembermentLimbExtraData()
{
    FUN_141ba6400(&DAT_1458e29f0, "BSDismembermentLimbExtraData", &DAT_145c0a130);
}
}   // namespace f4m_1429bfc50

// @f4 0x1429bfc70
namespace f4m_1429bfc70 {
extern unsigned char DAT_1458e29e8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b62080();

void FUN_1429bfc70()
{
    FUN_141b41d40(DAT_1458e29e8, "BDY");
    FUN_142936bcc(FUN_142b62080);
}
}   // namespace f4m_1429bfc70

// @f4 0x1429bfca0
namespace f4m_1429bfca0 {
extern unsigned char DAT_1458e2a00[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b62090();

void FUN_1429bfca0()
{
    FUN_141b41d40(DAT_1458e2a00, "LMB");
    FUN_142936bcc(FUN_142b62090);
}
}   // namespace f4m_1429bfca0

// @f4 0x1429bfcd0
namespace f4m_1429bfcd0 {
extern float DAT_1458e29bc;
extern float DAT_142c494e8;
extern float DAT_1458e29c8;

void FUN_1429bfcd0()
{
	DAT_1458e29c8 = DAT_142c494e8 * DAT_1458e29bc;
}
}   // namespace f4m_1429bfcd0

// @f4 0x1429bfcf0
namespace f4m_1429bfcf0 {
extern float DAT_1436e0090;
extern float DAT_1458e29bc;

void FUN_1429bfcf0()
{
    DAT_1458e29bc = DAT_1436e0090;
}
}   // namespace f4m_1429bfcf0

// @f4 0x1429bfd10
namespace f4m_1429bfd10 {
extern float DAT_1458e29bc;
extern float DAT_142c4cd98;
extern float DAT_1458e29d4;

void FUN_1429bfd10()
{
	DAT_1458e29d4 = DAT_142c4cd98 * DAT_1458e29bc;
}
}   // namespace f4m_1429bfd10

// @f4 0x1429bfd30
namespace f4m_1429bfd30 {
extern unsigned char DAT_1458e29b0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429bfd30()
{
	FUN_1414a5bf0(DAT_1458e29b0, 0);
}
}   // namespace f4m_1429bfd30

// @f4 0x1429bfd40
namespace f4m_1429bfd40 {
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
extern Setting DAT_1436e0098;   // INISetting "bDebugDismemberments:General"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b620a0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDebugDismemberments:General": registers it with the INISettingCollection.
// src: STRING "bDebugDismemberments:General" (the key of the setting at DAT_1436e0098)
void InitINISetting_bDebugDismemberments_General()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436e0098);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b620a0);
}
}   // namespace f4m_1429bfd40

// @f4 0x1429bfda0
namespace f4m_1429bfda0 {
extern float DAT_1436e00f0;
extern float DAT_1458e29b8;

float FUN_1429bfda0()
{
    DAT_1458e29b8 = 1.0f / DAT_1436e00f0;
    return 1.0f / DAT_1436e00f0;
}
}   // namespace f4m_1429bfda0

// @f4 0x1429bfdc0
namespace f4m_1429bfdc0 {
extern float DAT_1458e29c8;
extern float DAT_1458e29cc;

void FUN_1429bfdc0()
{
    DAT_1458e29cc = DAT_1458e29c8;
}
}   // namespace f4m_1429bfdc0

// @f4 0x1429bfde0
namespace f4m_1429bfde0 {
extern float DAT_1458e29c8;
extern float DAT_1458e29d0;

void FUN_1429bfde0()
{
    DAT_1458e29d0 = DAT_1458e29c8;
}
}   // namespace f4m_1429bfde0

// @f4 0x1429bfe00
namespace f4m_1429bfe00 {
extern float DAT_1458e29bc;
extern float DAT_1458e29c0;

void FUN_1429bfe00()
{
    DAT_1458e29c0 = DAT_1458e29bc;
}
}   // namespace f4m_1429bfe00

// @f4 0x1429bfe20
namespace f4m_1429bfe20 {
extern float DAT_1458e29bc;
extern float DAT_1458e29c4;

void FUN_1429bfe20()
{
    DAT_1458e29c4 = DAT_1458e29bc;
}
}   // namespace f4m_1429bfe20

// @f4 0x1429bfe40
namespace f4m_1429bfe40 {
extern "C" float DAT_1458e29b8;
extern "C" float DAT_1458e2a20;
extern "C" float DAT_1458e2a24;
extern "C" float DAT_1458e2a28;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429bfe40()
{
    float v = DAT_1458e29b8;
    DAT_1458e2a20 = v;
    DAT_1458e2a24 = v;
    DAT_1458e2a28 = v;
}
}   // namespace f4m_1429bfe40

// @f4 0x1429bfe70
namespace f4m_1429bfe70 {
extern "C" float DAT_1436e00f0;
extern "C" float DAT_1458e2a10;
extern "C" float DAT_1458e2a14;
extern "C" float DAT_1458e2a18;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429bfe70()
{
    float v = DAT_1436e00f0;
    DAT_1458e2a10 = v;
    DAT_1458e2a14 = v;
    DAT_1458e2a18 = v;
}
}   // namespace f4m_1429bfe70

// @f4 0x1429bfea0
namespace f4m_1429bfea0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b620e0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429bfea0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b620e0);
}
}   // namespace f4m_1429bfea0

// @f4 0x1429bfed0
namespace f4m_1429bfed0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429bfed0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429bfed0

// @f4 0x1429bfee0
namespace f4m_1429bfee0 {
extern uint8_t DAT_142b62140;
void* FUN_142936bcc(void*);

void* FUN_1429bfee0(void) {
    return FUN_142936bcc(&DAT_142b62140);
}
}   // namespace f4m_1429bfee0

// @f4 0x1429bfef0
namespace f4m_1429bfef0 {
extern uint8_t DAT_142b62150;
void* FUN_142936bcc(void*);

void* FUN_1429bfef0(void) {
    return FUN_142936bcc(&DAT_142b62150);
}
}   // namespace f4m_1429bfef0

// @f4 0x1429bff00
namespace f4m_1429bff00 {
extern uint8_t DAT_142b62160;
void* FUN_142936bcc(void*);

void* FUN_1429bff00(void) {
    return FUN_142936bcc(&DAT_142b62160);
}
}   // namespace f4m_1429bff00

// @f4 0x1429bff10
namespace f4m_1429bff10 {
extern uint8_t DAT_142b62170;
void* FUN_142936bcc(void*);

void* FUN_1429bff10(void) {
    return FUN_142936bcc(&DAT_142b62170);
}
}   // namespace f4m_1429bff10

// @f4 0x1429bff20
namespace f4m_1429bff20 {
extern float DAT_1458e2a4c;
extern float DAT_142c494e8;
extern float DAT_1458e2a48;

void FUN_1429bff20()
{
	DAT_1458e2a48 = DAT_142c494e8 * DAT_1458e2a4c;
}
}   // namespace f4m_1429bff20

// @f4 0x1429bff40
namespace f4m_1429bff40 {
extern float DAT_1436e0258;
extern float DAT_1458e2a4c;

void FUN_1429bff40()
{
    DAT_1458e2a4c = DAT_1436e0258;
}
}   // namespace f4m_1429bff40

// @f4 0x1429bff60
namespace f4m_1429bff60 {
extern unsigned char DAT_1458e2a40[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429bff60()
{
	FUN_1414a5bf0(DAT_1458e2a40, 0);
}
}   // namespace f4m_1429bff60

// @f4 0x1429bff70
namespace f4m_1429bff70 {
extern float DAT_1436e0294;
extern float DAT_1458e2a60;

float FUN_1429bff70()
{
    DAT_1458e2a60 = 1.0f / DAT_1436e0294;
    return 1.0f / DAT_1436e0294;
}
}   // namespace f4m_1429bff70

// @f4 0x1429bff90
namespace f4m_1429bff90 {
extern float DAT_1458e2a48;
extern float DAT_1458e2a5c;

void FUN_1429bff90()
{
    DAT_1458e2a5c = DAT_1458e2a48;
}
}   // namespace f4m_1429bff90

// @f4 0x1429bffb0
namespace f4m_1429bffb0 {
extern float DAT_1458e2a48;
extern float DAT_1458e2a50;

void FUN_1429bffb0()
{
    DAT_1458e2a50 = DAT_1458e2a48;
}
}   // namespace f4m_1429bffb0

// @f4 0x1429bffd0
namespace f4m_1429bffd0 {
extern float DAT_1458e2a4c;
extern float DAT_1458e2a54;

void FUN_1429bffd0()
{
    DAT_1458e2a54 = DAT_1458e2a4c;
}
}   // namespace f4m_1429bffd0

// @f4 0x1429bfff0
namespace f4m_1429bfff0 {
extern float DAT_1458e2a4c;
extern float DAT_1458e2a58;

void FUN_1429bfff0()
{
    DAT_1458e2a58 = DAT_1458e2a4c;
}
}   // namespace f4m_1429bfff0
