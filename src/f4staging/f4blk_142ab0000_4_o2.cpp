// src/f4staging/f4blk_142ab0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <cstdlib>
#include <cstring>

// @f4 0x142ab4010
namespace f4m_142ab4010 {
extern float DAT_1437b18fc;
extern float DAT_145ad6a80;
extern float DAT_145ad6a84;
extern float DAT_145ad6a88;

// Fills three global settings from one at startup.
void FUN_142ab4010()
{
    DAT_145ad6a80 = DAT_1437b18fc;
    DAT_145ad6a84 = DAT_1437b18fc;
    DAT_145ad6a88 = DAT_1437b18fc;
}
}   // namespace f4m_142ab4010

// @f4 0x142ab4040
namespace f4m_142ab4040 {
extern unsigned char DAT_1438cd038[];
void FUN_142be8010();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab4040() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be8010);
}
}   // namespace f4m_142ab4040

// @f4 0x142ab4070
namespace f4m_142ab4070 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab4070()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab4070

// @f4 0x142ab4080
namespace f4m_142ab4080 {
void FUN_142936bcc(void (*)());
void FUN_142be8070();

void FUN_142ab4080()
{
    FUN_142936bcc(FUN_142be8070);
}
}   // namespace f4m_142ab4080

// @f4 0x142ab4090
namespace f4m_142ab4090 {
void FUN_142936bcc(void (*)());
void FUN_142be8080();

void FUN_142ab4090()
{
    FUN_142936bcc(FUN_142be8080);
}
}   // namespace f4m_142ab4090

// @f4 0x142ab40a0
namespace f4m_142ab40a0 {
void FUN_142936bcc(void (*)());
void FUN_142be8090();

void FUN_142ab40a0()
{
    FUN_142936bcc(FUN_142be8090);
}
}   // namespace f4m_142ab40a0

// @f4 0x142ab40b0
namespace f4m_142ab40b0 {
extern float DAT_145ad6aa8;
extern float DAT_145ad6ab4;

// Derives one global setting from another at startup.
void FUN_142ab40b0()
{
    DAT_145ad6ab4 = DAT_145ad6aa8 * 15.0f;
}
}   // namespace f4m_142ab40b0

// @f4 0x142ab40d0
namespace f4m_142ab40d0 {
extern float DAT_1437b1b68;
extern float DAT_145ad6aa8;

void FUN_142ab40d0()
{
    DAT_145ad6aa8 = DAT_1437b1b68;
}
}   // namespace f4m_142ab40d0

// @f4 0x142ab40f0
namespace f4m_142ab40f0 {
extern unsigned char DAT_145ad6aa0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab40f0()
{
	FUN_1414a5bf0(DAT_145ad6aa0, 0);
}
}   // namespace f4m_142ab40f0

// @f4 0x142ab4100
namespace f4m_142ab4100 {
extern float DAT_1437b1b9c;
extern float DAT_145ad6abc;

// Derives one global setting from another at startup.
void FUN_142ab4100()
{
    DAT_145ad6abc = 1.0f / DAT_1437b1b9c;
}
}   // namespace f4m_142ab4100

// @f4 0x142ab4120
namespace f4m_142ab4120 {
extern float DAT_145ad6ab4;
extern float DAT_145ad6ab8;

void FUN_142ab4120()
{
    DAT_145ad6ab8 = DAT_145ad6ab4;
}
}   // namespace f4m_142ab4120

// @f4 0x142ab4140
namespace f4m_142ab4140 {
extern float DAT_145ad6aa8;
extern float DAT_145ad6aac;

void FUN_142ab4140()
{
    DAT_145ad6aac = DAT_145ad6aa8;
}
}   // namespace f4m_142ab4140

// @f4 0x142ab4160
namespace f4m_142ab4160 {
extern float DAT_145ad6aa8;
extern float DAT_145ad6ab0;

void FUN_142ab4160()
{
    DAT_145ad6ab0 = DAT_145ad6aa8;
}
}   // namespace f4m_142ab4160

// @f4 0x142ab4180
namespace f4m_142ab4180 {
extern float DAT_145ad6abc;
extern float DAT_145ad6ad0;
extern float DAT_145ad6ad4;
extern float DAT_145ad6ad8;

// Fills three global settings from one at startup.
void FUN_142ab4180()
{
    DAT_145ad6ad0 = DAT_145ad6abc;
    DAT_145ad6ad4 = DAT_145ad6abc;
    DAT_145ad6ad8 = DAT_145ad6abc;
}
}   // namespace f4m_142ab4180

// @f4 0x142ab41b0
namespace f4m_142ab41b0 {
extern float DAT_1437b1b9c;
extern float DAT_145ad6ac0;
extern float DAT_145ad6ac4;
extern float DAT_145ad6ac8;

// Fills three global settings from one at startup.
void FUN_142ab41b0()
{
    DAT_145ad6ac0 = DAT_1437b1b9c;
    DAT_145ad6ac4 = DAT_1437b1b9c;
    DAT_145ad6ac8 = DAT_1437b1b9c;
}
}   // namespace f4m_142ab41b0

// @f4 0x142ab41e0
namespace f4m_142ab41e0 {
void FUN_142936bcc(void (*)());
void FUN_142be80a0();

void FUN_142ab41e0()
{
    FUN_142936bcc(FUN_142be80a0);
}
}   // namespace f4m_142ab41e0

// @f4 0x142ab41f0
namespace f4m_142ab41f0 {
void FUN_142936bcc(void (*)());
void FUN_142be80b0();

void FUN_142ab41f0()
{
    FUN_142936bcc(FUN_142be80b0);
}
}   // namespace f4m_142ab41f0

// @f4 0x142ab4200
namespace f4m_142ab4200 {
struct GlobalObject;
extern GlobalObject DAT_1437b2558;
void FUN_141b10d00(GlobalObject* object);
void FUN_142be80c0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142ab4200()
{
    FUN_141b10d00(&DAT_1437b2558);
    return FUN_142936bcc(FUN_142be80c0);
}
}   // namespace f4m_142ab4200

// @f4 0x142ab4220
namespace f4m_142ab4220 {
extern unsigned char DAT_145ad6ae0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab4220()
{
	FUN_1414a5bf0(DAT_145ad6ae0, 0);
}
}   // namespace f4m_142ab4220

// @f4 0x142ab4230
namespace f4m_142ab4230 {
extern uint32_t DAT_145ad6af4;

void FUN_142ab4230()
{
    DAT_145ad6af4 = 0;
}
}   // namespace f4m_142ab4230

// @f4 0x142ab4240
namespace f4m_142ab4240 {
extern float DAT_1437b1e64;
extern float DAT_145ad6ae8;

// Derives one global setting from another at startup.
void FUN_142ab4240()
{
    DAT_145ad6ae8 = 1.0f / DAT_1437b1e64;
}
}   // namespace f4m_142ab4240

// @f4 0x142ab4260
namespace f4m_142ab4260 {
extern float DAT_145ad6ae8;
extern float DAT_145ad6b10;
extern float DAT_145ad6b14;
extern float DAT_145ad6b18;

// Fills three global settings from one at startup.
void FUN_142ab4260()
{
    DAT_145ad6b10 = DAT_145ad6ae8;
    DAT_145ad6b14 = DAT_145ad6ae8;
    DAT_145ad6b18 = DAT_145ad6ae8;
}
}   // namespace f4m_142ab4260

// @f4 0x142ab4290
namespace f4m_142ab4290 {
extern float DAT_1437b1e64;
extern float DAT_145ad6b00;
extern float DAT_145ad6b04;
extern float DAT_145ad6b08;

// Fills three global settings from one at startup.
void FUN_142ab4290()
{
    DAT_145ad6b00 = DAT_1437b1e64;
    DAT_145ad6b04 = DAT_1437b1e64;
    DAT_145ad6b08 = DAT_1437b1e64;
}
}   // namespace f4m_142ab4290

// @f4 0x142ab42c0
namespace f4m_142ab42c0 {
extern unsigned char DAT_1438cd038[];
void FUN_142be8150();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab42c0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be8150);
}
}   // namespace f4m_142ab42c0

// @f4 0x142ab42f0
namespace f4m_142ab42f0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab42f0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab42f0

// @f4 0x142ab4300
namespace f4m_142ab4300 {
void FUN_142936bcc(void (*)());
void FUN_142be81b0();

void FUN_142ab4300()
{
    FUN_142936bcc(FUN_142be81b0);
}
}   // namespace f4m_142ab4300

// @f4 0x142ab4310
namespace f4m_142ab4310 {
void FUN_142936bcc(void (*)());
void FUN_142be81c0();

void FUN_142ab4310()
{
    FUN_142936bcc(FUN_142be81c0);
}
}   // namespace f4m_142ab4310

// @f4 0x142ab4320
namespace f4m_142ab4320 {
void FUN_142936bcc(void (*)());
void FUN_142be81d0();

void FUN_142ab4320()
{
    FUN_142936bcc(FUN_142be81d0);
}
}   // namespace f4m_142ab4320

// @f4 0x142ab4330
namespace f4m_142ab4330 {
extern float DAT_145ad6b2c;
extern float DAT_145ad6b38;

// Derives one global setting from another at startup.
void FUN_142ab4330()
{
    DAT_145ad6b38 = DAT_145ad6b2c * 15.0f;
}
}   // namespace f4m_142ab4330

// @f4 0x142ab4350
namespace f4m_142ab4350 {
extern float DAT_1437b28b8;
extern float DAT_145ad6b2c;

void FUN_142ab4350()
{
    DAT_145ad6b2c = DAT_1437b28b8;
}
}   // namespace f4m_142ab4350

// @f4 0x142ab4370
namespace f4m_142ab4370 {
extern unsigned char DAT_145ad6b20[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab4370()
{
	FUN_1414a5bf0(DAT_145ad6b20, 0);
}
}   // namespace f4m_142ab4370

// @f4 0x142ab4380
namespace f4m_142ab4380 {
class BSFixedString;

extern BSFixedString DAT_145ad6b60;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142be81e0();

// src: The initializer's string literal supplies the name.
void InitializeMWorldFromModelFeedbackGainFixedString()
{
    FUN_141b41d40(&DAT_145ad6b60, "m_worldFromModelFeedbackGain");
    FUN_142936bcc(FUN_142be81e0);
}
}   // namespace f4m_142ab4380

// @f4 0x142ab43b0
namespace f4m_142ab43b0 {
class BSFixedString;

extern BSFixedString DAT_145ad6b40;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142be81f0();

// src: The initializer's string literal supplies the name.
void InitializeMAlignWithGroundRotationFixedString()
{
    FUN_141b41d40(&DAT_145ad6b40, "m_alignWithGroundRotation");
    FUN_142936bcc(FUN_142be81f0);
}
}   // namespace f4m_142ab43b0

// @f4 0x142ab43e0
namespace f4m_142ab43e0 {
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
extern Setting DAT_1437b28f8;   // INISetting "bFootIKFeedback:Animation"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142be8200();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bFootIKFeedback:Animation": registers it with the INISettingCollection.
// src: STRING "bFootIKFeedback:Animation" (the key of the setting at DAT_1437b28f8)
void InitINISetting_bFootIKFeedback_Animation()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1437b28f8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142be8200);
}
}   // namespace f4m_142ab43e0

// @f4 0x142ab4440
namespace f4m_142ab4440 {
class BSFixedString;

extern BSFixedString DAT_145ad6b48;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142be8240();

// src: The initializer's string literal supplies the name.
void InitializeMErrorOutTranslationFixedString()
{
    FUN_141b41d40(&DAT_145ad6b48, "m_errorOutTranslation");
    FUN_142936bcc(FUN_142be8240);
}
}   // namespace f4m_142ab4440

// @f4 0x142ab4470
namespace f4m_142ab4470 {
extern float DAT_1437b28c0;
extern float DAT_145ad6b28;

// Derives one global setting from another at startup.
void FUN_142ab4470()
{
    DAT_145ad6b28 = 1.0f / DAT_1437b28c0;
}
}   // namespace f4m_142ab4470

// @f4 0x142ab4490
namespace f4m_142ab4490 {
extern float DAT_145ad6b38;
extern float DAT_145ad6b3c;

void FUN_142ab4490()
{
    DAT_145ad6b3c = DAT_145ad6b38;
}
}   // namespace f4m_142ab4490

// @f4 0x142ab44b0
namespace f4m_142ab44b0 {
extern float DAT_145ad6b2c;
extern float DAT_145ad6b30;

void FUN_142ab44b0()
{
    DAT_145ad6b30 = DAT_145ad6b2c;
}
}   // namespace f4m_142ab44b0

// @f4 0x142ab44d0
namespace f4m_142ab44d0 {
extern float DAT_145ad6b2c;
extern float DAT_145ad6b34;

void FUN_142ab44d0()
{
    DAT_145ad6b34 = DAT_145ad6b2c;
}
}   // namespace f4m_142ab44d0

// @f4 0x142ab44f0
namespace f4m_142ab44f0 {
class BSFixedString;

extern BSFixedString DAT_145ad6b58;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142be8250();

// src: The initializer's string literal supplies the name.
void InitializeFikFootplantedgainFixedString()
{
    FUN_141b41d40(&DAT_145ad6b58, "fik_footplantedgain");
    FUN_142936bcc(FUN_142be8250);
}
}   // namespace f4m_142ab44f0

// @f4 0x142ab4520
namespace f4m_142ab4520 {
class BSFixedString;

extern BSFixedString DAT_145ad6b50;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142be8260();

// src: The initializer's string literal supplies the name.
void InitializeBHumanoidFootIKDisableFixedString()
{
    FUN_141b41d40(&DAT_145ad6b50, "bHumanoidFootIKDisable");
    FUN_142936bcc(FUN_142be8260);
}
}   // namespace f4m_142ab4520

// @f4 0x142ab4550
namespace f4m_142ab4550 {
extern float DAT_145ad6b28;
extern float DAT_145ad6b80;
extern float DAT_145ad6b84;
extern float DAT_145ad6b88;

// Fills three global settings from one at startup.
void FUN_142ab4550()
{
    DAT_145ad6b80 = DAT_145ad6b28;
    DAT_145ad6b84 = DAT_145ad6b28;
    DAT_145ad6b88 = DAT_145ad6b28;
}
}   // namespace f4m_142ab4550

// @f4 0x142ab4580
namespace f4m_142ab4580 {
extern float DAT_1437b28c0;
extern float DAT_145ad6b70;
extern float DAT_145ad6b74;
extern float DAT_145ad6b78;

// Fills three global settings from one at startup.
void FUN_142ab4580()
{
    DAT_145ad6b70 = DAT_1437b28c0;
    DAT_145ad6b74 = DAT_1437b28c0;
    DAT_145ad6b78 = DAT_1437b28c0;
}
}   // namespace f4m_142ab4580

// @f4 0x142ab45b0
namespace f4m_142ab45b0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142be8270();
void FUN_142936bcc(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry DAT_1438cd038[];

void FUN_142ab45b0()
{
    int count = 0x1fffff;
    Entry* entry = DAT_1438cd038;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    FUN_142936bcc(FUN_142be8270);
}
}   // namespace f4m_142ab45b0

// @f4 0x142ab45e0
namespace f4m_142ab45e0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab45e0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab45e0

// @f4 0x142ab45f0
namespace f4m_142ab45f0 {
void FUN_142936bcc(void (*)());
void FUN_142be82d0();

void FUN_142ab45f0()
{
    FUN_142936bcc(FUN_142be82d0);
}
}   // namespace f4m_142ab45f0

// @f4 0x142ab4600
namespace f4m_142ab4600 {
void FUN_142936bcc(void (*)());
void FUN_142be82e0();

void FUN_142ab4600()
{
    FUN_142936bcc(FUN_142be82e0);
}
}   // namespace f4m_142ab4600

// @f4 0x142ab4610
namespace f4m_142ab4610 {
void FUN_142936bcc(void (*)());
void FUN_142be82f0();

void FUN_142ab4610()
{
    FUN_142936bcc(FUN_142be82f0);
}
}   // namespace f4m_142ab4610

// @f4 0x142ab4620
namespace f4m_142ab4620 {
extern float DAT_145ad6b98;
extern float DAT_145ad6ba4;

// Derives one global setting from another at startup.
void FUN_142ab4620()
{
    DAT_145ad6ba4 = DAT_145ad6b98 * 15.0f;
}
}   // namespace f4m_142ab4620

// @f4 0x142ab4640
namespace f4m_142ab4640 {
extern float DAT_1437b2910;
extern float DAT_145ad6b98;

void FUN_142ab4640()
{
    DAT_145ad6b98 = DAT_1437b2910;
}
}   // namespace f4m_142ab4640

// @f4 0x142ab4660
namespace f4m_142ab4660 {
extern unsigned char DAT_145ad6b90[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab4660()
{
	FUN_1414a5bf0(DAT_145ad6b90, 0);
}
}   // namespace f4m_142ab4660

// @f4 0x142ab4670
namespace f4m_142ab4670 {
extern float DAT_1437b2944;
extern float DAT_145ad6bac;

// Derives one global setting from another at startup.
void FUN_142ab4670()
{
    DAT_145ad6bac = 1.0f / DAT_1437b2944;
}
}   // namespace f4m_142ab4670

// @f4 0x142ab4690
namespace f4m_142ab4690 {
extern float DAT_145ad6ba4;
extern float DAT_145ad6ba8;

void FUN_142ab4690()
{
    DAT_145ad6ba8 = DAT_145ad6ba4;
}
}   // namespace f4m_142ab4690

// @f4 0x142ab46b0
namespace f4m_142ab46b0 {
extern float DAT_145ad6b98;
extern float DAT_145ad6b9c;

void FUN_142ab46b0()
{
    DAT_145ad6b9c = DAT_145ad6b98;
}
}   // namespace f4m_142ab46b0

// @f4 0x142ab46d0
namespace f4m_142ab46d0 {
extern float DAT_145ad6b98;
extern float DAT_145ad6ba0;

void FUN_142ab46d0()
{
    DAT_145ad6ba0 = DAT_145ad6b98;
}
}   // namespace f4m_142ab46d0

// @f4 0x142ab46f0
namespace f4m_142ab46f0 {
extern float DAT_145ad6bac;
extern float DAT_145ad6bc0;
extern float DAT_145ad6bc4;
extern float DAT_145ad6bc8;

// Fills three global settings from one at startup.
void FUN_142ab46f0()
{
    DAT_145ad6bc0 = DAT_145ad6bac;
    DAT_145ad6bc4 = DAT_145ad6bac;
    DAT_145ad6bc8 = DAT_145ad6bac;
}
}   // namespace f4m_142ab46f0

// @f4 0x142ab4720
namespace f4m_142ab4720 {
extern float DAT_1437b2944;
extern float DAT_145ad6bb0;
extern float DAT_145ad6bb4;
extern float DAT_145ad6bb8;

// Fills three global settings from one at startup.
void FUN_142ab4720()
{
    DAT_145ad6bb0 = DAT_1437b2944;
    DAT_145ad6bb4 = DAT_1437b2944;
    DAT_145ad6bb8 = DAT_1437b2944;
}
}   // namespace f4m_142ab4720

// @f4 0x142ab4750
namespace f4m_142ab4750 {
extern unsigned char DAT_1438cd038[];
void FUN_142be8300();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab4750() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be8300);
}
}   // namespace f4m_142ab4750

// @f4 0x142ab4780
namespace f4m_142ab4780 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab4780()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab4780

// @f4 0x142ab4790
namespace f4m_142ab4790 {
void FUN_142936bcc(void (*)());
void FUN_142be8360();

void FUN_142ab4790()
{
    FUN_142936bcc(FUN_142be8360);
}
}   // namespace f4m_142ab4790

// @f4 0x142ab47a0
namespace f4m_142ab47a0 {
void FUN_142936bcc(void (*)());
void FUN_142be8370();

void FUN_142ab47a0()
{
    FUN_142936bcc(FUN_142be8370);
}
}   // namespace f4m_142ab47a0

// @f4 0x142ab47b0
namespace f4m_142ab47b0 {
void FUN_142936bcc(void (*)());
void FUN_142be8380();

void FUN_142ab47b0()
{
    FUN_142936bcc(FUN_142be8380);
}
}   // namespace f4m_142ab47b0

// @f4 0x142ab47c0
namespace f4m_142ab47c0 {
void FUN_142936bcc(void (*)());
void FUN_142be8390();

void FUN_142ab47c0()
{
    FUN_142936bcc(FUN_142be8390);
}
}   // namespace f4m_142ab47c0

// @f4 0x142ab47d0
namespace f4m_142ab47d0 {
void FUN_142936bcc(void (*)());
void FUN_142be83a0();

void FUN_142ab47d0()
{
    FUN_142936bcc(FUN_142be83a0);
}
}   // namespace f4m_142ab47d0

// @f4 0x142ab47e0
namespace f4m_142ab47e0 {
extern unsigned char DAT_145ad6bd0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab47e0()
{
	FUN_1414a5bf0(DAT_145ad6bd0, 0);
}
}   // namespace f4m_142ab47e0

// @f4 0x142ab47f0
namespace f4m_142ab47f0 {
extern float DAT_1437b299c;
extern float DAT_145ad6bd8;

// Derives one global setting from another at startup.
void FUN_142ab47f0()
{
    DAT_145ad6bd8 = 1.0f / DAT_1437b299c;
}
}   // namespace f4m_142ab47f0

// @f4 0x142ab4810
namespace f4m_142ab4810 {
extern float DAT_145ad6bd8;
extern float DAT_145ad6bf0;
extern float DAT_145ad6bf4;
extern float DAT_145ad6bf8;

// Fills three global settings from one at startup.
void FUN_142ab4810()
{
    DAT_145ad6bf0 = DAT_145ad6bd8;
    DAT_145ad6bf4 = DAT_145ad6bd8;
    DAT_145ad6bf8 = DAT_145ad6bd8;
}
}   // namespace f4m_142ab4810

// @f4 0x142ab4840
namespace f4m_142ab4840 {
extern float DAT_1437b299c;
extern float DAT_145ad6be0;
extern float DAT_145ad6be4;
extern float DAT_145ad6be8;

// Fills three global settings from one at startup.
void FUN_142ab4840()
{
    DAT_145ad6be0 = DAT_1437b299c;
    DAT_145ad6be4 = DAT_1437b299c;
    DAT_145ad6be8 = DAT_1437b299c;
}
}   // namespace f4m_142ab4840

// @f4 0x142ab4870
namespace f4m_142ab4870 {
extern unsigned char DAT_1438cd038[];
void FUN_142be83b0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab4870() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be83b0);
}
}   // namespace f4m_142ab4870

// @f4 0x142ab48a0
namespace f4m_142ab48a0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab48a0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab48a0

// @f4 0x142ab48b0
namespace f4m_142ab48b0 {
void FUN_142936bcc(void (*)());
void FUN_142be8410();

void FUN_142ab48b0()
{
    FUN_142936bcc(FUN_142be8410);
}
}   // namespace f4m_142ab48b0

// @f4 0x142ab48c0
namespace f4m_142ab48c0 {
void FUN_142936bcc(void (*)());
void FUN_142be8420();

void FUN_142ab48c0()
{
    FUN_142936bcc(FUN_142be8420);
}
}   // namespace f4m_142ab48c0

// @f4 0x142ab48d0
namespace f4m_142ab48d0 {
void FUN_142936bcc(void (*)());
void FUN_142be8430();

void FUN_142ab48d0()
{
    FUN_142936bcc(FUN_142be8430);
}
}   // namespace f4m_142ab48d0

// @f4 0x142ab48e0
namespace f4m_142ab48e0 {
void FUN_142936bcc(void (*)());
void FUN_142be8440();

void FUN_142ab48e0()
{
    FUN_142936bcc(FUN_142be8440);
}
}   // namespace f4m_142ab48e0

// @f4 0x142ab48f0
namespace f4m_142ab48f0 {
void FUN_142936bcc(void (*)());
void FUN_142be8450();

void FUN_142ab48f0()
{
    FUN_142936bcc(FUN_142be8450);
}
}   // namespace f4m_142ab48f0

// @f4 0x142ab4900
namespace f4m_142ab4900 {
extern float DAT_145ad6c08;
extern float DAT_145ad6c14;

// Derives one global setting from another at startup.
void FUN_142ab4900()
{
    DAT_145ad6c14 = DAT_145ad6c08 * 15.0f;
}
}   // namespace f4m_142ab4900

// @f4 0x142ab4920
namespace f4m_142ab4920 {
extern float DAT_1437b29d0;
extern float DAT_145ad6c08;

void FUN_142ab4920()
{
    DAT_145ad6c08 = DAT_1437b29d0;
}
}   // namespace f4m_142ab4920

// @f4 0x142ab4940
namespace f4m_142ab4940 {
extern unsigned char DAT_145ad6c00[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab4940()
{
	FUN_1414a5bf0(DAT_145ad6c00, 0);
}
}   // namespace f4m_142ab4940

// @f4 0x142ab4950
namespace f4m_142ab4950 {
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
extern Setting DAT_1437b2a10;   // INISetting "cBeamProjectileMaxRaycastResults:Combat"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142be8460();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "cBeamProjectileMaxRaycastResults:Combat": registers it with the INISettingCollection.
// src: STRING "cBeamProjectileMaxRaycastResults:Combat" (the key of the setting at DAT_1437b2a10)
void InitINISetting_cBeamProjectileMaxRaycastResults_Combat()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1437b2a10);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142be8460);
}
}   // namespace f4m_142ab4950

// @f4 0x142ab49b0
namespace f4m_142ab49b0 {
extern float DAT_1437b2a04;
extern float DAT_145ad6c1c;

// Derives one global setting from another at startup.
void FUN_142ab49b0()
{
    DAT_145ad6c1c = 1.0f / DAT_1437b2a04;
}
}   // namespace f4m_142ab49b0

// @f4 0x142ab49d0
namespace f4m_142ab49d0 {
extern float DAT_145ad6c14;
extern float DAT_145ad6c18;

void FUN_142ab49d0()
{
    DAT_145ad6c18 = DAT_145ad6c14;
}
}   // namespace f4m_142ab49d0

// @f4 0x142ab49f0
namespace f4m_142ab49f0 {
extern float DAT_145ad6c08;
extern float DAT_145ad6c0c;

void FUN_142ab49f0()
{
    DAT_145ad6c0c = DAT_145ad6c08;
}
}   // namespace f4m_142ab49f0

// @f4 0x142ab4a10
namespace f4m_142ab4a10 {
extern float DAT_145ad6c08;
extern float DAT_145ad6c10;

void FUN_142ab4a10()
{
    DAT_145ad6c10 = DAT_145ad6c08;
}
}   // namespace f4m_142ab4a10

// @f4 0x142ab4a30
namespace f4m_142ab4a30 {
extern float DAT_145ad6c1c;
extern float DAT_145ad6c30;
extern float DAT_145ad6c34;
extern float DAT_145ad6c38;

// Fills three global settings from one at startup.
void FUN_142ab4a30()
{
    DAT_145ad6c30 = DAT_145ad6c1c;
    DAT_145ad6c34 = DAT_145ad6c1c;
    DAT_145ad6c38 = DAT_145ad6c1c;
}
}   // namespace f4m_142ab4a30

// @f4 0x142ab4a60
namespace f4m_142ab4a60 {
extern float DAT_1437b2a04;
extern float DAT_145ad6c20;
extern float DAT_145ad6c24;
extern float DAT_145ad6c28;

// Fills three global settings from one at startup.
void FUN_142ab4a60()
{
    DAT_145ad6c20 = DAT_1437b2a04;
    DAT_145ad6c24 = DAT_1437b2a04;
    DAT_145ad6c28 = DAT_1437b2a04;
}
}   // namespace f4m_142ab4a60

// @f4 0x142ab4a90
namespace f4m_142ab4a90 {
extern unsigned char DAT_1438cd038[];
void FUN_142be84b0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab4a90() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be84b0);
}
}   // namespace f4m_142ab4a90

// @f4 0x142ab4ac0
namespace f4m_142ab4ac0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab4ac0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab4ac0

// @f4 0x142ab4ad0
namespace f4m_142ab4ad0 {
void FUN_142936bcc(void (*)());
void FUN_142be8510();

void FUN_142ab4ad0()
{
    FUN_142936bcc(FUN_142be8510);
}
}   // namespace f4m_142ab4ad0

// @f4 0x142ab4ae0
namespace f4m_142ab4ae0 {
void FUN_142936bcc(void (*)());
void FUN_142be8520();

void FUN_142ab4ae0()
{
    FUN_142936bcc(FUN_142be8520);
}
}   // namespace f4m_142ab4ae0

// @f4 0x142ab4af0
namespace f4m_142ab4af0 {
void FUN_142936bcc(void (*)());
void FUN_142be8530();

void FUN_142ab4af0()
{
    FUN_142936bcc(FUN_142be8530);
}
}   // namespace f4m_142ab4af0

// @f4 0x142ab4b00
namespace f4m_142ab4b00 {
void FUN_142936bcc(void (*)());
void FUN_142be8540();

void FUN_142ab4b00()
{
    FUN_142936bcc(FUN_142be8540);
}
}   // namespace f4m_142ab4b00

// @f4 0x142ab4b10
namespace f4m_142ab4b10 {
void FUN_142936bcc(void (*)());
void FUN_142be8550();

void FUN_142ab4b10()
{
    FUN_142936bcc(FUN_142be8550);
}
}   // namespace f4m_142ab4b10

// @f4 0x142ab4b20
namespace f4m_142ab4b20 {
extern float DAT_145ad6c5c;
extern float DAT_145ad6c68;

// Derives one global setting from another at startup.
void FUN_142ab4b20()
{
    DAT_145ad6c68 = DAT_145ad6c5c * 15.0f;
}
}   // namespace f4m_142ab4b20

// @f4 0x142ab4b40
namespace f4m_142ab4b40 {
extern float DAT_1437b2ad8;
extern float DAT_145ad6c5c;

void FUN_142ab4b40()
{
    DAT_145ad6c5c = DAT_1437b2ad8;
}
}   // namespace f4m_142ab4b40

// @f4 0x142ab4b60
namespace f4m_142ab4b60 {
extern unsigned char DAT_145ad6c50[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab4b60()
{
	FUN_1414a5bf0(DAT_145ad6c50, 0);
}
}   // namespace f4m_142ab4b60

// @f4 0x142ab4b70
namespace f4m_142ab4b70 {
extern float DAT_1437b2ae0;
extern float DAT_145ad6c58;

// Derives one global setting from another at startup.
void FUN_142ab4b70()
{
    DAT_145ad6c58 = 1.0f / DAT_1437b2ae0;
}
}   // namespace f4m_142ab4b70

// @f4 0x142ab4b90
namespace f4m_142ab4b90 {
extern float DAT_145ad6c68;
extern float DAT_145ad6c6c;

void FUN_142ab4b90()
{
    DAT_145ad6c6c = DAT_145ad6c68;
}
}   // namespace f4m_142ab4b90

// @f4 0x142ab4bb0
namespace f4m_142ab4bb0 {
extern float DAT_145ad6c5c;
extern float DAT_145ad6c60;

void FUN_142ab4bb0()
{
    DAT_145ad6c60 = DAT_145ad6c5c;
}
}   // namespace f4m_142ab4bb0

// @f4 0x142ab4bd0
namespace f4m_142ab4bd0 {
extern float DAT_145ad6c5c;
extern float DAT_145ad6c64;

void FUN_142ab4bd0()
{
    DAT_145ad6c64 = DAT_145ad6c5c;
}
}   // namespace f4m_142ab4bd0

// @f4 0x142ab4bf0
namespace f4m_142ab4bf0 {
extern float DAT_145ad6c58;
extern float DAT_145ad6c80;
extern float DAT_145ad6c84;
extern float DAT_145ad6c88;

// Fills three global settings from one at startup.
void FUN_142ab4bf0()
{
    DAT_145ad6c80 = DAT_145ad6c58;
    DAT_145ad6c84 = DAT_145ad6c58;
    DAT_145ad6c88 = DAT_145ad6c58;
}
}   // namespace f4m_142ab4bf0

// @f4 0x142ab4c20
namespace f4m_142ab4c20 {
extern float DAT_1437b2ae0;
extern float DAT_145ad6c70;
extern float DAT_145ad6c74;
extern float DAT_145ad6c78;

// Fills three global settings from one at startup.
void FUN_142ab4c20()
{
    DAT_145ad6c70 = DAT_1437b2ae0;
    DAT_145ad6c74 = DAT_1437b2ae0;
    DAT_145ad6c78 = DAT_1437b2ae0;
}
}   // namespace f4m_142ab4c20

// @f4 0x142ab4c50
namespace f4m_142ab4c50 {
extern unsigned char DAT_1438cd038[];
void FUN_142be8560();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab4c50() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be8560);
}
}   // namespace f4m_142ab4c50

// @f4 0x142ab4c80
namespace f4m_142ab4c80 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab4c80()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab4c80

// @f4 0x142ab4c90
namespace f4m_142ab4c90 {
void FUN_142936bcc(void (*)());
void FUN_142be85c0();

void FUN_142ab4c90()
{
    FUN_142936bcc(FUN_142be85c0);
}
}   // namespace f4m_142ab4c90

// @f4 0x142ab4ca0
namespace f4m_142ab4ca0 {
void FUN_142936bcc(void (*)());
void FUN_142be85d0();

void FUN_142ab4ca0()
{
    FUN_142936bcc(FUN_142be85d0);
}
}   // namespace f4m_142ab4ca0

// @f4 0x142ab4cb0
namespace f4m_142ab4cb0 {
void FUN_142936bcc(void (*)());
void FUN_142be85e0();

void FUN_142ab4cb0()
{
    FUN_142936bcc(FUN_142be85e0);
}
}   // namespace f4m_142ab4cb0

// @f4 0x142ab4cc0
namespace f4m_142ab4cc0 {
void FUN_142936bcc(void (*)());
void FUN_142be85f0();

void FUN_142ab4cc0()
{
    FUN_142936bcc(FUN_142be85f0);
}
}   // namespace f4m_142ab4cc0

// @f4 0x142ab4cd0
namespace f4m_142ab4cd0 {
void FUN_142936bcc(void (*)());
void FUN_142be8600();

void FUN_142ab4cd0()
{
    FUN_142936bcc(FUN_142be8600);
}
}   // namespace f4m_142ab4cd0

// @f4 0x142ab4ce0
namespace f4m_142ab4ce0 {
void FUN_142936bcc(void (*)());
void FUN_142be8610();

void FUN_142ab4ce0()
{
    FUN_142936bcc(FUN_142be8610);
}
}   // namespace f4m_142ab4ce0

// @f4 0x142ab4cf0
namespace f4m_142ab4cf0 {
extern float DAT_145ad6ca4;
extern float DAT_145ad6cb0;

// Derives one global setting from another at startup.
void FUN_142ab4cf0()
{
    DAT_145ad6cb0 = DAT_145ad6ca4 * 15.0f;
}
}   // namespace f4m_142ab4cf0

// @f4 0x142ab4d10
namespace f4m_142ab4d10 {
extern float DAT_1437b2b40;
extern float DAT_145ad6ca4;

void FUN_142ab4d10()
{
    DAT_145ad6ca4 = DAT_1437b2b40;
}
}   // namespace f4m_142ab4d10

// @f4 0x142ab4d30
namespace f4m_142ab4d30 {
extern float DAT_145ad6ca4;
extern float DAT_145ad6cd0;

// Derives one global setting from another at startup.
void FUN_142ab4d30()
{
    DAT_145ad6cd0 = DAT_145ad6ca4 * 360.0f;
}
}   // namespace f4m_142ab4d30

// @f4 0x142ab4d50
namespace f4m_142ab4d50 {
extern float DAT_145ad6ca4;
extern float DAT_145ad6cbc;

// Derives one global setting from another at startup.
void FUN_142ab4d50()
{
    DAT_145ad6cbc = DAT_145ad6ca4 * 90.0f;
}
}   // namespace f4m_142ab4d50

// @f4 0x142ab4d70
namespace f4m_142ab4d70 {
extern unsigned char DAT_145ad6c98[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab4d70()
{
	FUN_1414a5bf0(DAT_145ad6c98, 0);
}
}   // namespace f4m_142ab4d70

// @f4 0x142ab4d80
namespace f4m_142ab4d80 {
extern float DAT_1437b2b48;
extern float DAT_145ad6ca0;

// Derives one global setting from another at startup.
void FUN_142ab4d80()
{
    DAT_145ad6ca0 = 1.0f / DAT_1437b2b48;
}
}   // namespace f4m_142ab4d80

// @f4 0x142ab4e10
namespace f4m_142ab4e10 {
extern float DAT_145ad6cb0;
extern float DAT_145ad6cb4;

void FUN_142ab4e10()
{
    DAT_145ad6cb4 = DAT_145ad6cb0;
}
}   // namespace f4m_142ab4e10

// @f4 0x142ab4e30
namespace f4m_142ab4e30 {
extern float DAT_145ad6cb0;
extern float DAT_145ad6cb8;

void FUN_142ab4e30()
{
    DAT_145ad6cb8 = DAT_145ad6cb0;
}
}   // namespace f4m_142ab4e30

// @f4 0x142ab4ec0
namespace f4m_142ab4ec0 {
extern float DAT_145ad6ca4;
extern float DAT_145ad6ca8;

void FUN_142ab4ec0()
{
    DAT_145ad6ca8 = DAT_145ad6ca4;
}
}   // namespace f4m_142ab4ec0

// @f4 0x142ab4ee0
namespace f4m_142ab4ee0 {
extern float DAT_145ad6ca4;
extern float DAT_145ad6cac;

void FUN_142ab4ee0()
{
    DAT_145ad6cac = DAT_145ad6ca4;
}
}   // namespace f4m_142ab4ee0

// @f4 0x142ab4f60
namespace f4m_142ab4f60 {
class IExplosionFactory;

struct ExplosionFactoryLink
{
    const void* first;
    const void* last;
};

extern bool DAT_145ad6c90;
extern ExplosionFactoryLink DAT_145ad6d00;
extern IExplosionFactory DAT_1437b2bb8;
extern "C" void FUN_142be86e0();

// src: reasoned from the explosion factory storage and its exit handler
void RegisterDefaultExplosionFactory()
{
    if (!DAT_145ad6c90)
    {
        DAT_145ad6c90 = true;
        std::memset(&DAT_145ad6d00, 0, sizeof DAT_145ad6d00);
    }
    DAT_145ad6d00.first = &DAT_1437b2bb8;
    std::atexit(FUN_142be86e0);
}
}   // namespace f4m_142ab4f60

// @f4 0x142ab4fa0
namespace f4m_142ab4fa0 {
extern float DAT_145ad6ca0;
extern float DAT_145ad6cf0;
extern float DAT_145ad6cf4;
extern float DAT_145ad6cf8;

// Fills three global settings from one at startup.
void FUN_142ab4fa0()
{
    DAT_145ad6cf0 = DAT_145ad6ca0;
    DAT_145ad6cf4 = DAT_145ad6ca0;
    DAT_145ad6cf8 = DAT_145ad6ca0;
}
}   // namespace f4m_142ab4fa0

// @f4 0x142ab4fd0
namespace f4m_142ab4fd0 {
extern const float DAT_1437b2b48;
extern float DAT_145ad6ce0;
extern float DAT_145ad6ce4;
extern float DAT_145ad6ce8;

// Static initialiser: sets the three components of a vector to the same value.
void FUN_142ab4fd0()
{
    float value = DAT_1437b2b48;
    DAT_145ad6ce0 = value;
    DAT_145ad6ce4 = value;
    DAT_145ad6ce8 = value;
}
}   // namespace f4m_142ab4fd0
