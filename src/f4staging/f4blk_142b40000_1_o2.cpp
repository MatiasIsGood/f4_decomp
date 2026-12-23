// src/f4staging/f4blk_142b40000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <stdlib.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x142b41000
namespace f4m_142b41000 {
extern float DAT_14659529c;
extern float DAT_1465952c8;

// Derives one global setting from another at startup.
void FUN_142b41000()
{
    DAT_1465952c8 = DAT_14659529c * 150.0f;
}
}   // namespace f4m_142b41000

// @f4 0x142b41020
namespace f4m_142b41020 {
extern float DAT_14659529c;
extern float DAT_1465952a8;

// Derives one global setting from another at startup.
void FUN_142b41020()
{
    DAT_1465952a8 = DAT_14659529c * 15.0f;
}
}   // namespace f4m_142b41020

// @f4 0x142b41040
namespace f4m_142b41040 {
extern float DAT_14659529c;
extern float DAT_1465952cc;

// Derives one global setting from another at startup.
void FUN_142b41040()
{
    DAT_1465952cc = DAT_14659529c * 180.0f;
}
}   // namespace f4m_142b41040

// @f4 0x142b41060
namespace f4m_142b41060 {
extern "C" float DAT_1438ad910;
extern "C" float DAT_14659529c;

void FUN_142b41060()
{
    float val = DAT_1438ad910;
    DAT_14659529c = val;
}
}   // namespace f4m_142b41060

// @f4 0x142b41080
namespace f4m_142b41080 {
extern float DAT_14659529c;
extern float DAT_1465952d0;

// Derives one global setting from another at startup.
void FUN_142b41080()
{
    DAT_1465952d0 = DAT_14659529c * 270.0f;
}
}   // namespace f4m_142b41080

// @f4 0x142b410a0
namespace f4m_142b410a0 {
extern float DAT_14659529c;
extern const float DAT_142c6756c;
extern float DAT_1465952ac;

// Static initializer: the derived value is a scaled copy of the base value.
void FUN_142b410a0()
{
    DAT_1465952ac = DAT_142c6756c * DAT_14659529c;
}
}   // namespace f4m_142b410a0

// @f4 0x142b410c0
namespace f4m_142b410c0 {
extern float DAT_14659529c;
extern float DAT_1465952d4;

// Derives one global setting from another at startup.
void FUN_142b410c0()
{
    DAT_1465952d4 = DAT_14659529c * 360.0f;
}
}   // namespace f4m_142b410c0

// @f4 0x142b410e0
namespace f4m_142b410e0 {
extern float DAT_14659529c;
extern float DAT_1465952b0;

// Derives one global setting from another at startup.
void FUN_142b410e0()
{
    DAT_1465952b0 = DAT_14659529c * 45.0f;
}
}   // namespace f4m_142b410e0

// @f4 0x142b41100
namespace f4m_142b41100 {
extern float DAT_14659529c;
extern float DAT_1465952a0;

// Derives one global setting from another at startup.
void FUN_142b41100()
{
    DAT_1465952a0 = DAT_14659529c * 5.0f;
}
}   // namespace f4m_142b41100

// @f4 0x142b41120
namespace f4m_142b41120 {
extern float DAT_14659529c;
extern float DAT_1465952b4;

// Derives one global setting from another at startup.
void FUN_142b41120()
{
    DAT_1465952b4 = DAT_14659529c * 60.0f;
}
}   // namespace f4m_142b41120

// @f4 0x142b41140
namespace f4m_142b41140 {
extern float DAT_14659529c;
extern float DAT_1465952b8;

// Derives one global setting from another at startup.
void FUN_142b41140()
{
    DAT_1465952b8 = DAT_14659529c * 75.0f;
}
}   // namespace f4m_142b41140

// @f4 0x142b41160
namespace f4m_142b41160 {
extern float DAT_14659529c;
extern float DAT_1465952bc;

// Derives one global setting from another at startup.
void FUN_142b41160()
{
    DAT_1465952bc = DAT_14659529c * 90.0f;
}
}   // namespace f4m_142b41160

// @f4 0x142b41180
namespace f4m_142b41180 {
void DAT_142c04140();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b41180()
{
    return FUN_142936bcc(DAT_142c04140);
}
}   // namespace f4m_142b41180

// @f4 0x142b41190
namespace f4m_142b41190 {
extern float DAT_1465952fc;
extern float DAT_146595304;

// Derives one global setting from another at startup.
void FUN_142b41190()
{
    DAT_146595304 = DAT_1465952fc * 10.0f;
}
}   // namespace f4m_142b41190

// @f4 0x142b411b0
namespace f4m_142b411b0 {
extern float DAT_1465952fc;
extern float DAT_146595320;

// Derives one global setting from another at startup.
void FUN_142b411b0()
{
    DAT_146595320 = DAT_1465952fc * 120.0f;
}
}   // namespace f4m_142b411b0

// @f4 0x142b411d0
namespace f4m_142b411d0 {
extern float DAT_1465952fc;
extern float DAT_146595324;

// Derives one global setting from another at startup.
void FUN_142b411d0()
{
    DAT_146595324 = DAT_1465952fc * 135.0f;
}
}   // namespace f4m_142b411d0

// @f4 0x142b411f0
namespace f4m_142b411f0 {
extern float DAT_1465952fc;
extern float DAT_146595328;

// Derives one global setting from another at startup.
void FUN_142b411f0()
{
    DAT_146595328 = DAT_1465952fc * 150.0f;
}
}   // namespace f4m_142b411f0

// @f4 0x142b41210
namespace f4m_142b41210 {
extern float DAT_1465952fc;
extern float DAT_146595308;

// Derives one global setting from another at startup.
void FUN_142b41210()
{
    DAT_146595308 = DAT_1465952fc * 15.0f;
}
}   // namespace f4m_142b41210

// @f4 0x142b41230
namespace f4m_142b41230 {
extern float DAT_1465952fc;
extern float DAT_14659532c;

// Derives one global setting from another at startup.
void FUN_142b41230()
{
    DAT_14659532c = DAT_1465952fc * 180.0f;
}
}   // namespace f4m_142b41230

// @f4 0x142b41250
namespace f4m_142b41250 {
extern float DAT_1438ad924;
extern float DAT_1465952fc;

void FUN_142b41250()
{
    DAT_1465952fc = DAT_1438ad924;
}
}   // namespace f4m_142b41250

// @f4 0x142b41270
namespace f4m_142b41270 {
extern float DAT_1465952fc;
extern float DAT_146595330;

// Derives one global setting from another at startup.
void FUN_142b41270()
{
    DAT_146595330 = DAT_1465952fc * 270.0f;
}
}   // namespace f4m_142b41270

// @f4 0x142b41290
namespace f4m_142b41290 {
extern float DAT_1465952fc;
extern float DAT_14659530c;

// Derives one global setting from another at startup.
void FUN_142b41290()
{
    DAT_14659530c = DAT_1465952fc * 30.0f;
}
}   // namespace f4m_142b41290

// @f4 0x142b412b0
namespace f4m_142b412b0 {
extern float DAT_1465952fc;
extern float DAT_146595334;

// Derives one global setting from another at startup.
void FUN_142b412b0()
{
    DAT_146595334 = DAT_1465952fc * 360.0f;
}
}   // namespace f4m_142b412b0

// @f4 0x142b412d0
namespace f4m_142b412d0 {
extern float DAT_1465952fc;
extern float DAT_146595310;

// Derives one global setting from another at startup.
void FUN_142b412d0()
{
    DAT_146595310 = DAT_1465952fc * 45.0f;
}
}   // namespace f4m_142b412d0

// @f4 0x142b412f0
namespace f4m_142b412f0 {
extern float DAT_1465952fc;
extern float DAT_146595300;

// Derives one global setting from another at startup.
void FUN_142b412f0()
{
    DAT_146595300 = DAT_1465952fc * 5.0f;
}
}   // namespace f4m_142b412f0

// @f4 0x142b41310
namespace f4m_142b41310 {
extern float DAT_1465952fc;
extern float DAT_146595314;

// Derives one global setting from another at startup.
void FUN_142b41310()
{
    DAT_146595314 = DAT_1465952fc * 60.0f;
}
}   // namespace f4m_142b41310

// @f4 0x142b41330
namespace f4m_142b41330 {
extern float DAT_1465952fc;
extern float DAT_146595318;

// Derives one global setting from another at startup.
void FUN_142b41330()
{
    DAT_146595318 = DAT_1465952fc * 75.0f;
}
}   // namespace f4m_142b41330

// @f4 0x142b41350
namespace f4m_142b41350 {
extern float DAT_1465952fc;
extern float DAT_14659531c;

// Derives one global setting from another at startup.
void FUN_142b41350()
{
    DAT_14659531c = DAT_1465952fc * 90.0f;
}
}   // namespace f4m_142b41350

// @f4 0x142b41370
namespace f4m_142b41370 {
// src: placeholder name FUN_142b41370 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b41370)

extern SettingT<INISettingCollection> DAT_1438ad928;
extern void FUN_142c04150();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope() { DAT_146a8c9c0 = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&DAT_1438ad928);
    }
};

int FUN_142b41370()
{
    reinterpret_cast<SettingInit &>(DAT_1438ad928).SettingInit::SettingInit();
    return atexit(FUN_142c04150);
}
}   // namespace f4m_142b41370

// @f4 0x142b413e0
namespace f4m_142b413e0 {
// src: placeholder name FUN_142b413e0 (dynamic initializer for 'sBNetEnvironment', PC_PDB_2019 0x142b413e0)

extern SettingT<INISettingCollection> DAT_1438ad940;
extern void FUN_142c041a0();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope() { DAT_146a8c9c0 = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&DAT_1438ad940);
    }
};

int FUN_142b413e0()
{
    reinterpret_cast<SettingInit &>(DAT_1438ad940).SettingInit::SettingInit();
    return atexit(FUN_142c041a0);
}
}   // namespace f4m_142b413e0

// @f4 0x142b41460
namespace f4m_142b41460 {
extern float DAT_1465954ec;
extern float DAT_1465954f4;

// Derives one global setting from another at startup.
void FUN_142b41460()
{
    DAT_1465954f4 = DAT_1465954ec * 10.0f;
}
}   // namespace f4m_142b41460

// @f4 0x142b41480
namespace f4m_142b41480 {
extern float DAT_1465954ec;
extern float DAT_146595510;

// Derives one global setting from another at startup.
void FUN_142b41480()
{
    DAT_146595510 = DAT_1465954ec * 120.0f;
}
}   // namespace f4m_142b41480

// @f4 0x142b414a0
namespace f4m_142b414a0 {
extern float DAT_1465954ec;
extern float DAT_146595514;

// Derives one global setting from another at startup.
void FUN_142b414a0()
{
    DAT_146595514 = DAT_1465954ec * 135.0f;
}
}   // namespace f4m_142b414a0

// @f4 0x142b414c0
namespace f4m_142b414c0 {
extern float DAT_1465954ec;
extern float DAT_146595518;

// Derives one global setting from another at startup.
void FUN_142b414c0()
{
    DAT_146595518 = DAT_1465954ec * 150.0f;
}
}   // namespace f4m_142b414c0

// @f4 0x142b414e0
namespace f4m_142b414e0 {
extern float DAT_1465954ec;
extern float DAT_1465954f8;

// Derives one global setting from another at startup.
void FUN_142b414e0()
{
    DAT_1465954f8 = DAT_1465954ec * 15.0f;
}
}   // namespace f4m_142b414e0

// @f4 0x142b41500
namespace f4m_142b41500 {
extern float DAT_1465954ec;
extern float DAT_14659551c;

// Derives one global setting from another at startup.
void FUN_142b41500()
{
    DAT_14659551c = DAT_1465954ec * 180.0f;
}
}   // namespace f4m_142b41500

// @f4 0x142b41520
namespace f4m_142b41520 {
extern "C" float DAT_1438add50;
extern "C" float DAT_1465954ec;

void FUN_142b41520()
{
    float val = DAT_1438add50;
    DAT_1465954ec = val;
}
}   // namespace f4m_142b41520

// @f4 0x142b41540
namespace f4m_142b41540 {
extern float DAT_1465954ec;
extern float DAT_146595520;

// Derives one global setting from another at startup.
void FUN_142b41540()
{
    DAT_146595520 = DAT_1465954ec * 270.0f;
}
}   // namespace f4m_142b41540

// @f4 0x142b41560
namespace f4m_142b41560 {
extern float DAT_1465954ec;
extern float DAT_1465954fc;

// Derives one global setting from another at startup.
void FUN_142b41560()
{
    DAT_1465954fc = DAT_1465954ec * 30.0f;
}
}   // namespace f4m_142b41560

// @f4 0x142b41580
namespace f4m_142b41580 {
extern float DAT_1465954ec;
extern float DAT_146595524;

// Derives one global setting from another at startup.
void FUN_142b41580()
{
    DAT_146595524 = DAT_1465954ec * 360.0f;
}
}   // namespace f4m_142b41580

// @f4 0x142b415a0
namespace f4m_142b415a0 {
extern float DAT_1465954ec;
extern float DAT_146595500;

// Derives one global setting from another at startup.
void FUN_142b415a0()
{
    DAT_146595500 = DAT_1465954ec * 45.0f;
}
}   // namespace f4m_142b415a0

// @f4 0x142b415c0
namespace f4m_142b415c0 {
extern float DAT_1465954ec;
extern float DAT_1465954f0;

// Derives one global setting from another at startup.
void FUN_142b415c0()
{
    DAT_1465954f0 = DAT_1465954ec * 5.0f;
}
}   // namespace f4m_142b415c0

// @f4 0x142b415e0
namespace f4m_142b415e0 {
extern float DAT_1465954ec;
extern float DAT_146595504;

// Derives one global setting from another at startup.
void FUN_142b415e0()
{
    DAT_146595504 = DAT_1465954ec * 60.0f;
}
}   // namespace f4m_142b415e0

// @f4 0x142b41600
namespace f4m_142b41600 {
extern float DAT_1465954ec;
extern float DAT_146595508;

// Derives one global setting from another at startup.
void FUN_142b41600()
{
    DAT_146595508 = DAT_1465954ec * 75.0f;
}
}   // namespace f4m_142b41600

// @f4 0x142b41620
namespace f4m_142b41620 {
extern float DAT_1465954ec;
extern float DAT_14659550c;

// Derives one global setting from another at startup.
void FUN_142b41620()
{
    DAT_14659550c = DAT_1465954ec * 90.0f;
}
}   // namespace f4m_142b41620

// @f4 0x142b41640
namespace f4m_142b41640 {
// src: placeholder name FUN_142b41640 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b41640)

extern SettingT<INISettingCollection> DAT_1438add88;
extern void FUN_142c04200();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope() { DAT_146a8c9c0 = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&DAT_1438add88);
    }
};

int FUN_142b41640()
{
    reinterpret_cast<SettingInit &>(DAT_1438add88).SettingInit::SettingInit();
    return atexit(FUN_142c04200);
}
}   // namespace f4m_142b41640

// @f4 0x142b416b0
namespace f4m_142b416b0 {
// src: placeholder name FUN_142b416b0 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b416b0)

extern SettingT<INISettingCollection> DAT_1438add70;
extern void FUN_142c04250();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope() { DAT_146a8c9c0 = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&DAT_1438add70);
    }
};

int FUN_142b416b0()
{
    reinterpret_cast<SettingInit &>(DAT_1438add70).SettingInit::SettingInit();
    return atexit(FUN_142c04250);
}
}   // namespace f4m_142b416b0

// @f4 0x142b41720
namespace f4m_142b41720 {
// src: placeholder name FUN_142b41720 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b41720)

extern SettingT<INISettingCollection> DAT_1438add58;
extern void FUN_142c042a0();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope() { DAT_146a8c9c0 = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&DAT_1438add58);
    }
};

int FUN_142b41720()
{
    reinterpret_cast<SettingInit &>(DAT_1438add58).SettingInit::SettingInit();
    return atexit(FUN_142c042a0);
}
}   // namespace f4m_142b41720

// @f4 0x142b418e0
namespace f4m_142b418e0 {
extern float DAT_14659555c;
extern float DAT_146595564;

// Derives one global setting from another at startup.
void FUN_142b418e0()
{
    DAT_146595564 = DAT_14659555c * 10.0f;
}
}   // namespace f4m_142b418e0

// @f4 0x142b41900
namespace f4m_142b41900 {
extern float DAT_14659555c;
extern float DAT_146595580;

// Derives one global setting from another at startup.
void FUN_142b41900()
{
    DAT_146595580 = DAT_14659555c * 120.0f;
}
}   // namespace f4m_142b41900

// @f4 0x142b41920
namespace f4m_142b41920 {
extern float DAT_14659555c;
extern float DAT_146595584;

// Derives one global setting from another at startup.
void FUN_142b41920()
{
    DAT_146595584 = DAT_14659555c * 135.0f;
}
}   // namespace f4m_142b41920

// @f4 0x142b41940
namespace f4m_142b41940 {
extern float DAT_14659555c;
extern float DAT_146595588;

// Derives one global setting from another at startup.
void FUN_142b41940()
{
    DAT_146595588 = DAT_14659555c * 150.0f;
}
}   // namespace f4m_142b41940

// @f4 0x142b41960
namespace f4m_142b41960 {
extern float DAT_14659555c;
extern float DAT_146595568;

// Derives one global setting from another at startup.
void FUN_142b41960()
{
    DAT_146595568 = DAT_14659555c * 15.0f;
}
}   // namespace f4m_142b41960

// @f4 0x142b41980
namespace f4m_142b41980 {
extern float DAT_14659555c;
extern float DAT_14659558c;

// Derives one global setting from another at startup.
void FUN_142b41980()
{
    DAT_14659558c = DAT_14659555c * 180.0f;
}
}   // namespace f4m_142b41980

// @f4 0x142b419a0
namespace f4m_142b419a0 {
extern float DAT_1438b09a0;
extern float DAT_14659555c;

void FUN_142b419a0()
{
    DAT_14659555c = DAT_1438b09a0;
}
}   // namespace f4m_142b419a0

// @f4 0x142b419c0
namespace f4m_142b419c0 {
extern float DAT_14659555c;
extern float DAT_142c97380;
extern float DAT_146595590;

void FUN_142b419c0()
{
    float v = DAT_142c97380;
    DAT_146595590 = DAT_14659555c * v;
}
}   // namespace f4m_142b419c0

// @f4 0x142b419e0
namespace f4m_142b419e0 {
extern float DAT_14659555c;
extern float DAT_142c6756c;
extern float DAT_14659556c;

void FUN_142b419e0()
{
	DAT_14659556c = DAT_142c6756c * DAT_14659555c;
}
}   // namespace f4m_142b419e0

// @f4 0x142b41a00
namespace f4m_142b41a00 {
extern float DAT_14659555c;
extern float DAT_142c66a6c;
extern float DAT_146595594;

void FUN_142b41a00()
{
	DAT_146595594 = DAT_142c66a6c * DAT_14659555c;
}
}   // namespace f4m_142b41a00

// @f4 0x142b41a20
namespace f4m_142b41a20 {
extern float DAT_14659555c;
extern float DAT_142c9737c;
extern float DAT_146595570;

void FUN_142b41a20()
{
	DAT_146595570 = DAT_142c9737c * DAT_14659555c;
}
}   // namespace f4m_142b41a20

// @f4 0x142b41a40
namespace f4m_142b41a40 {
extern float DAT_14659555c;
extern float DAT_142c4b1b8;
extern float DAT_146595560;

void FUN_142b41a40()
{
	DAT_146595560 = DAT_142c4b1b8 * DAT_14659555c;
}
}   // namespace f4m_142b41a40

// @f4 0x142b41a60
namespace f4m_142b41a60 {
extern float DAT_14659555c;
extern float DAT_142c4b1c0;
extern float DAT_146595574;

void FUN_142b41a60()
{
	DAT_146595574 = DAT_142c4b1c0 * DAT_14659555c;
}
}   // namespace f4m_142b41a60

// @f4 0x142b41a80
namespace f4m_142b41a80 {
extern float DAT_14659555c;
extern float DAT_142d2bb84;
extern float DAT_146595578;

void FUN_142b41a80()
{
	DAT_146595578 = DAT_142d2bb84 * DAT_14659555c;
}
}   // namespace f4m_142b41a80

// @f4 0x142b41aa0
namespace f4m_142b41aa0 {
extern float DAT_14659555c;
extern float DAT_142c4cd98;
extern float DAT_14659557c;

void FUN_142b41aa0()
{
	DAT_14659557c = DAT_142c4cd98 * DAT_14659555c;
}
}   // namespace f4m_142b41aa0

// @f4 0x142b41ac0
namespace f4m_142b41ac0 {
void DAT_142c043f0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b41ac0()
{
    return FUN_142936bcc(DAT_142c043f0);
}
}   // namespace f4m_142b41ac0

// @f4 0x142b41ad0
namespace f4m_142b41ad0 {
void DAT_142c04400();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b41ad0()
{
    return FUN_142936bcc(DAT_142c04400);
}
}   // namespace f4m_142b41ad0

// @f4 0x142b41ae0
namespace f4m_142b41ae0 {
void DAT_142c04410();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b41ae0()
{
    return FUN_142936bcc(DAT_142c04410);
}
}   // namespace f4m_142b41ae0

// @f4 0x142b41af0
namespace f4m_142b41af0 {
extern void* DAT_145a73890;

void FUN_142b41af0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b41af0

// @f4 0x142b41b00
namespace f4m_142b41b00 {
extern void* DAT_145a73898;

void FUN_142b41b00()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b41b00

// @f4 0x142b41b10
namespace f4m_142b41b10 {
void DAT_142c04420();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b41b10()
{
    return FUN_142936bcc(DAT_142c04420);
}
}   // namespace f4m_142b41b10

// @f4 0x142b41b20
namespace f4m_142b41b20 {
void DAT_142c04430();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b41b20()
{
    return FUN_142936bcc(DAT_142c04430);
}
}   // namespace f4m_142b41b20

// @f4 0x142b41b30
namespace f4m_142b41b30 {
void DAT_142c04440();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b41b30()
{
    return FUN_142936bcc(DAT_142c04440);
}
}   // namespace f4m_142b41b30

// @f4 0x142b41b40
namespace f4m_142b41b40 {
extern void* DAT_145a73890;

void FUN_142b41b40()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b41b40

// @f4 0x142b41b50
namespace f4m_142b41b50 {
extern void* DAT_145a73898;

void FUN_142b41b50()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b41b50

// @f4 0x142b41b60
namespace f4m_142b41b60 {
void DAT_142c04450();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b41b60()
{
    return FUN_142936bcc(DAT_142c04450);
}
}   // namespace f4m_142b41b60

// @f4 0x142b41b70
namespace f4m_142b41b70 {
void DAT_142c04460();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b41b70()
{
    return FUN_142936bcc(DAT_142c04460);
}
}   // namespace f4m_142b41b70

// @f4 0x142b41b80
namespace f4m_142b41b80 {
void DAT_142c04470();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b41b80()
{
    return FUN_142936bcc(DAT_142c04470);
}
}   // namespace f4m_142b41b80

// @f4 0x142b41b90
namespace f4m_142b41b90 {
extern void* DAT_145a73890;

void FUN_142b41b90()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b41b90

// @f4 0x142b41ba0
namespace f4m_142b41ba0 {
extern void* DAT_145a73898;

void FUN_142b41ba0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b41ba0

// @f4 0x142b41bb0
namespace f4m_142b41bb0 {
extern void FUN_142c04480();

namespace {

struct Flag_142b41bb0 {
    bool value;
};

extern Flag_142b41bb0 DAT_1465a22f0;

void FUN_1425a91f0(Flag_142b41bb0* flag, const Flag_142b41bb0& other);

}

void FUN_142b41bb0()
{
    {
        Flag_142b41bb0 flag = {};
        FUN_1425a91f0(&flag, DAT_1465a22f0);
    }
    atexit(FUN_142c04480);
}
}   // namespace f4m_142b41bb0

// @f4 0x142b41d20
namespace f4m_142b41d20 {
extern uint64_t DAT_14304b070;
extern uint64_t DAT_1465a31d8;

void FUN_142b41d20()
{
    DAT_1465a31d8 = DAT_14304b070;
}
}   // namespace f4m_142b41d20

// @f4 0x142b41d30
namespace f4m_142b41d30 {
extern int DAT_14304b078;
extern int DAT_1465a31e4;

void FUN_142b41d30()
{
	DAT_1465a31e4 = DAT_14304b078;
}
}   // namespace f4m_142b41d30

// @f4 0x142b41d40
namespace f4m_142b41d40 {
void DAT_142c04560();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b41d40()
{
    return FUN_142936bcc(DAT_142c04560);
}
}   // namespace f4m_142b41d40

// @f4 0x142b41d50
namespace f4m_142b41d50 {
void DAT_142c04570();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b41d50()
{
    return FUN_142936bcc(DAT_142c04570);
}
}   // namespace f4m_142b41d50

// @f4 0x142b41d60
namespace f4m_142b41d60 {
void DAT_142c04580();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b41d60()
{
    return FUN_142936bcc(DAT_142c04580);
}
}   // namespace f4m_142b41d60

// @f4 0x142b41d70
namespace f4m_142b41d70 {
extern void* DAT_145a73890;

void FUN_142b41d70()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b41d70

// @f4 0x142b41d80
namespace f4m_142b41d80 {
extern void* DAT_145a73898;

void FUN_142b41d80()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b41d80

// @f4 0x142b41d90
namespace f4m_142b41d90 {
void DAT_142c04590();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b41d90()
{
    return FUN_142936bcc(DAT_142c04590);
}
}   // namespace f4m_142b41d90

// @f4 0x142b41da0
namespace f4m_142b41da0 {
void DAT_142c045a0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b41da0()
{
    return FUN_142936bcc(DAT_142c045a0);
}
}   // namespace f4m_142b41da0

// @f4 0x142b41db0
namespace f4m_142b41db0 {
void DAT_142c045b0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b41db0()
{
    return FUN_142936bcc(DAT_142c045b0);
}
}   // namespace f4m_142b41db0

// @f4 0x142b41dc0
namespace f4m_142b41dc0 {
extern void* DAT_145a73890;

void FUN_142b41dc0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b41dc0

// @f4 0x142b41dd0
namespace f4m_142b41dd0 {
extern void* DAT_145a73898;

void FUN_142b41dd0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b41dd0

// @f4 0x142b41de0
namespace f4m_142b41de0 {
void FUN_142c045c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b41de0()
{
    FUN_142936bcc(FUN_142c045c0);
}
}   // namespace f4m_142b41de0

// @f4 0x142b41df0
namespace f4m_142b41df0 {
void DAT_142c045f0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b41df0()
{
    return FUN_142936bcc(DAT_142c045f0);
}
}   // namespace f4m_142b41df0

// @f4 0x142b41e00
namespace f4m_142b41e00 {
extern float DAT_1465a3204;
extern float DAT_142c52e94;
extern float DAT_1465a320c;

void FUN_142b41e00()
{
	DAT_1465a320c = DAT_142c52e94 * DAT_1465a3204;
}
}   // namespace f4m_142b41e00

// @f4 0x142b41e20
namespace f4m_142b41e20 {
extern float DAT_1465a3204;
extern float DAT_142c5617c;
extern float DAT_1465a3228;

void FUN_142b41e20()
{
	DAT_1465a3228 = DAT_142c5617c * DAT_1465a3204;
}
}   // namespace f4m_142b41e20

// @f4 0x142b41e40
namespace f4m_142b41e40 {
extern float DAT_1465a3204;
extern float DAT_142d39f80;
extern float DAT_1465a322c;

void FUN_142b41e40()
{
	DAT_1465a322c = DAT_142d39f80 * DAT_1465a3204;
}
}   // namespace f4m_142b41e40

// @f4 0x142b41e60
namespace f4m_142b41e60 {
extern float DAT_1465a3204;
extern float DAT_1465a3230;

void FUN_142b41e60()
{
    const float scale = 150.0f;
    DAT_1465a3230 = DAT_1465a3204 * scale;
}
}   // namespace f4m_142b41e60

// @f4 0x142b41e80
namespace f4m_142b41e80 {
extern float DAT_1465a3204;
extern float DAT_142c494e8;
extern float DAT_1465a3210;

void FUN_142b41e80()
{
	DAT_1465a3210 = DAT_142c494e8 * DAT_1465a3204;
}
}   // namespace f4m_142b41e80

// @f4 0x142b41ea0
namespace f4m_142b41ea0 {
extern float DAT_1465a3204;
extern float DAT_142c54434;
extern float DAT_1465a3234;

void FUN_142b41ea0()
{
	DAT_1465a3234 = DAT_142c54434 * DAT_1465a3204;
}
}   // namespace f4m_142b41ea0

// @f4 0x142b41ec0
namespace f4m_142b41ec0 {
extern "C" float DAT_1438b0b80;
extern "C" float DAT_1465a3204;

void FUN_142b41ec0()
{
    float val = DAT_1438b0b80;
    DAT_1465a3204 = val;
}
}   // namespace f4m_142b41ec0

// @f4 0x142b41ee0
namespace f4m_142b41ee0 {
extern float DAT_1465a3204;
extern float DAT_142c97380;
extern float DAT_1465a3238;

void FUN_142b41ee0()
{
	DAT_1465a3238 = DAT_142c97380 * DAT_1465a3204;
}
}   // namespace f4m_142b41ee0

// @f4 0x142b41f00
namespace f4m_142b41f00 {
extern float DAT_1465a3204;
extern float DAT_142c6756c;
extern float DAT_1465a3214;

void FUN_142b41f00()
{
	DAT_1465a3214 = DAT_142c6756c * DAT_1465a3204;
}
}   // namespace f4m_142b41f00

// @f4 0x142b41f20
namespace f4m_142b41f20 {
extern float DAT_1465a3204;
extern float DAT_142c66a6c;
extern float DAT_1465a323c;

void FUN_142b41f20()
{
	DAT_1465a323c = DAT_142c66a6c * DAT_1465a3204;
}
}   // namespace f4m_142b41f20

// @f4 0x142b41f40
namespace f4m_142b41f40 {
extern float DAT_1465a3204;
extern float DAT_142c9737c;
extern float DAT_1465a3218;

void FUN_142b41f40()
{
	DAT_1465a3218 = DAT_142c9737c * DAT_1465a3204;
}
}   // namespace f4m_142b41f40

// @f4 0x142b41f60
namespace f4m_142b41f60 {
extern float DAT_1465a3204;
extern float DAT_142c4b1b8;
extern float DAT_1465a3208;

void FUN_142b41f60()
{
	DAT_1465a3208 = DAT_142c4b1b8 * DAT_1465a3204;
}
}   // namespace f4m_142b41f60

// @f4 0x142b41f80
namespace f4m_142b41f80 {
extern float DAT_1465a3204;
extern float DAT_142c4b1c0;
extern float DAT_1465a321c;

void FUN_142b41f80()
{
	DAT_1465a321c = DAT_142c4b1c0 * DAT_1465a3204;
}
}   // namespace f4m_142b41f80

// @f4 0x142b41fa0
namespace f4m_142b41fa0 {
extern float DAT_1465a3204;
extern float DAT_142d2bb84;
extern float DAT_1465a3220;

void FUN_142b41fa0()
{
	DAT_1465a3220 = DAT_142d2bb84 * DAT_1465a3204;
}
}   // namespace f4m_142b41fa0

// @f4 0x142b41fc0
namespace f4m_142b41fc0 {
extern float DAT_1465a3204;
extern float DAT_142c4cd98;
extern float DAT_1465a3224;

void FUN_142b41fc0()
{
	DAT_1465a3224 = DAT_142c4cd98 * DAT_1465a3204;
}
}   // namespace f4m_142b41fc0

// @f4 0x142b41fe0
namespace f4m_142b41fe0 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name FUN_142b41fe0 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b41fe0)

extern SettingT<INIPrefSettingCollection> DAT_1438b0b88;
extern void FUN_142c04600();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope() { DAT_146a8c9c0 = previous; }
};

int FUN_142b41fe0()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&DAT_1438b0b88);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_1438b0b88).SettingInit::SettingInit();
    return atexit(FUN_142c04600);
}
}   // namespace f4m_142b41fe0
