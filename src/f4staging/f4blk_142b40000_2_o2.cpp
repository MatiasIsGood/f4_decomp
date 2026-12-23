// src/f4staging/f4blk_142b40000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <stdlib.h>

// @f4 0x142b42050
namespace f4m_142b42050 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name FUN_142b42050 (dynamic initializer for 'uPersistentUuidData1', PC_PDB_2019 0x142b42050)

extern SettingT<INIPrefSettingCollection> DAT_1438b0ba0;
extern void FUN_142c04650();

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

int FUN_142b42050()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&DAT_1438b0ba0);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_1438b0ba0).SettingInit::SettingInit();
    return atexit(FUN_142c04650);
}
}   // namespace f4m_142b42050

// @f4 0x142b420c0
namespace f4m_142b420c0 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name FUN_142b420c0 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b420c0)

extern SettingT<INIPrefSettingCollection> DAT_1438b0bb8;
extern void FUN_142c046a0();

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

int FUN_142b420c0()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&DAT_1438b0bb8);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_1438b0bb8).SettingInit::SettingInit();
    return atexit(FUN_142c046a0);
}
}   // namespace f4m_142b420c0

// @f4 0x142b42130
namespace f4m_142b42130 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name FUN_142b42130 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42130)

extern SettingT<INIPrefSettingCollection> DAT_1438b0bd0;
extern void FUN_142c046f0();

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

int FUN_142b42130()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&DAT_1438b0bd0);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_1438b0bd0).SettingInit::SettingInit();
    return atexit(FUN_142c046f0);
}
}   // namespace f4m_142b42130

// @f4 0x142b421b0
namespace f4m_142b421b0 {
extern float DAT_1465a3268;
extern float DAT_142c52e94;
extern float DAT_1465a3270;

void FUN_142b421b0()
{
	DAT_1465a3270 = DAT_142c52e94 * DAT_1465a3268;
}
}   // namespace f4m_142b421b0

// @f4 0x142b421d0
namespace f4m_142b421d0 {
extern float DAT_1465a3268;
extern float DAT_142c5617c;
extern float DAT_1465a328c;

void FUN_142b421d0()
{
	DAT_1465a328c = DAT_142c5617c * DAT_1465a3268;
}
}   // namespace f4m_142b421d0

// @f4 0x142b421f0
namespace f4m_142b421f0 {
extern float DAT_1465a3268;
extern float DAT_142d39f80;
extern float DAT_1465a3290;

void FUN_142b421f0()
{
	DAT_1465a3290 = DAT_142d39f80 * DAT_1465a3268;
}
}   // namespace f4m_142b421f0

// @f4 0x142b42210
namespace f4m_142b42210 {
extern float DAT_1465a3268;
extern float DAT_142d2bb88;
extern float DAT_1465a3294;

void FUN_142b42210()
{
	DAT_1465a3294 = DAT_142d2bb88 * DAT_1465a3268;
}
}   // namespace f4m_142b42210

// @f4 0x142b42230
namespace f4m_142b42230 {
extern float DAT_1465a3268;
extern float DAT_142c494e8;
extern float DAT_1465a3274;

void FUN_142b42230()
{
	DAT_1465a3274 = DAT_142c494e8 * DAT_1465a3268;
}
}   // namespace f4m_142b42230

// @f4 0x142b42250
namespace f4m_142b42250 {
extern float DAT_1465a3268;
extern float DAT_142c54434;
extern float DAT_1465a3298;

void FUN_142b42250()
{
	DAT_1465a3298 = DAT_142c54434 * DAT_1465a3268;
}
}   // namespace f4m_142b42250

// @f4 0x142b42270
namespace f4m_142b42270 {
extern float DAT_1438b0d38;
extern float DAT_1465a3268;

void FUN_142b42270()
{
    DAT_1465a3268 = DAT_1438b0d38;
}
}   // namespace f4m_142b42270

// @f4 0x142b42290
namespace f4m_142b42290 {
extern float DAT_1465a3268;
extern float DAT_142c97380;
extern float DAT_1465a329c;

void FUN_142b42290()
{
	DAT_1465a329c = DAT_142c97380 * DAT_1465a3268;
}
}   // namespace f4m_142b42290

// @f4 0x142b422b0
namespace f4m_142b422b0 {
extern float DAT_1465a3268;
extern float DAT_142c6756c;
extern float DAT_1465a3278;

void FUN_142b422b0()
{
	DAT_1465a3278 = DAT_142c6756c * DAT_1465a3268;
}
}   // namespace f4m_142b422b0

// @f4 0x142b422d0
namespace f4m_142b422d0 {
extern float DAT_1465a3268;
extern float DAT_142c66a6c;
extern float DAT_1465a32a0;

void FUN_142b422d0()
{
	DAT_1465a32a0 = DAT_142c66a6c * DAT_1465a3268;
}
}   // namespace f4m_142b422d0

// @f4 0x142b422f0
namespace f4m_142b422f0 {
extern float DAT_1465a3268;
extern float DAT_142c9737c;
extern float DAT_1465a327c;

void FUN_142b422f0()
{
	DAT_1465a327c = DAT_142c9737c * DAT_1465a3268;
}
}   // namespace f4m_142b422f0

// @f4 0x142b42310
namespace f4m_142b42310 {
extern float DAT_1465a3268;
extern float DAT_142c4b1b8;
extern float DAT_1465a326c;

void FUN_142b42310()
{
	DAT_1465a326c = DAT_142c4b1b8 * DAT_1465a3268;
}
}   // namespace f4m_142b42310

// @f4 0x142b42330
namespace f4m_142b42330 {
extern float DAT_1465a3268;
extern float DAT_142c4b1c0;
extern float DAT_1465a3280;

void FUN_142b42330()
{
	DAT_1465a3280 = DAT_142c4b1c0 * DAT_1465a3268;
}
}   // namespace f4m_142b42330

// @f4 0x142b42350
namespace f4m_142b42350 {
extern float DAT_1465a3268;
extern float DAT_142d2bb84;
extern float DAT_1465a3284;

void FUN_142b42350()
{
	DAT_1465a3284 = DAT_142d2bb84 * DAT_1465a3268;
}
}   // namespace f4m_142b42350

// @f4 0x142b42370
namespace f4m_142b42370 {
extern float DAT_1465a3268;
extern float DAT_142c4cd98;
extern float DAT_1465a3288;

void FUN_142b42370()
{
	DAT_1465a3288 = DAT_142c4cd98 * DAT_1465a3268;
}
}   // namespace f4m_142b42370

// @f4 0x142b42390
namespace f4m_142b42390 {
// src: placeholder name FUN_142b42390 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42390)

extern SettingT<INISettingCollection> DAT_1438b0d70;
extern void FUN_142c04750();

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
        IniSettingAccess::AddToCollection(&DAT_1438b0d70);
    }
};

int FUN_142b42390()
{
    reinterpret_cast<SettingInit &>(DAT_1438b0d70).SettingInit::SettingInit();
    return atexit(FUN_142c04750);
}
}   // namespace f4m_142b42390

// @f4 0x142b42400
namespace f4m_142b42400 {
// src: placeholder name FUN_142b42400 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42400)

extern SettingT<INISettingCollection> DAT_1438b0db8;
extern void FUN_142c047a0();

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
        IniSettingAccess::AddToCollection(&DAT_1438b0db8);
    }
};

int FUN_142b42400()
{
    reinterpret_cast<SettingInit &>(DAT_1438b0db8).SettingInit::SettingInit();
    return atexit(FUN_142c047a0);
}
}   // namespace f4m_142b42400

// @f4 0x142b42470
namespace f4m_142b42470 {
// src: placeholder name FUN_142b42470 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42470)

extern SettingT<INISettingCollection> DAT_1438b0d88;
extern void FUN_142c047f0();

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
        IniSettingAccess::AddToCollection(&DAT_1438b0d88);
    }
};

int FUN_142b42470()
{
    reinterpret_cast<SettingInit &>(DAT_1438b0d88).SettingInit::SettingInit();
    return atexit(FUN_142c047f0);
}
}   // namespace f4m_142b42470

// @f4 0x142b424e0
namespace f4m_142b424e0 {
// src: placeholder name FUN_142b424e0 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b424e0)

extern SettingT<INISettingCollection> DAT_1438b0e00;
extern void FUN_142c04840();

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
        IniSettingAccess::AddToCollection(&DAT_1438b0e00);
    }
};

int FUN_142b424e0()
{
    reinterpret_cast<SettingInit &>(DAT_1438b0e00).SettingInit::SettingInit();
    return atexit(FUN_142c04840);
}
}   // namespace f4m_142b424e0

// @f4 0x142b42550
namespace f4m_142b42550 {
// src: placeholder name FUN_142b42550 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42550)

extern SettingT<INISettingCollection> DAT_1438b0dd0;
extern void FUN_142c04890();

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
        IniSettingAccess::AddToCollection(&DAT_1438b0dd0);
    }
};

int FUN_142b42550()
{
    reinterpret_cast<SettingInit &>(DAT_1438b0dd0).SettingInit::SettingInit();
    return atexit(FUN_142c04890);
}
}   // namespace f4m_142b42550

// @f4 0x142b425c0
namespace f4m_142b425c0 {
// src: placeholder name FUN_142b425c0 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b425c0)

extern SettingT<INISettingCollection> DAT_1438b0e18;
extern void FUN_142c048e0();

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
        IniSettingAccess::AddToCollection(&DAT_1438b0e18);
    }
};

int FUN_142b425c0()
{
    reinterpret_cast<SettingInit &>(DAT_1438b0e18).SettingInit::SettingInit();
    return atexit(FUN_142c048e0);
}
}   // namespace f4m_142b425c0

// @f4 0x142b42630
namespace f4m_142b42630 {
// src: placeholder name FUN_142b42630 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42630)

extern SettingT<INISettingCollection> DAT_1438b0de8;
extern void FUN_142c04930();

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
        IniSettingAccess::AddToCollection(&DAT_1438b0de8);
    }
};

int FUN_142b42630()
{
    reinterpret_cast<SettingInit &>(DAT_1438b0de8).SettingInit::SettingInit();
    return atexit(FUN_142c04930);
}
}   // namespace f4m_142b42630

// @f4 0x142b426a0
namespace f4m_142b426a0 {
// src: placeholder name FUN_142b426a0 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b426a0)

extern SettingT<INISettingCollection> DAT_1438b0e30;
extern void FUN_142c04980();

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
        IniSettingAccess::AddToCollection(&DAT_1438b0e30);
    }
};

int FUN_142b426a0()
{
    reinterpret_cast<SettingInit &>(DAT_1438b0e30).SettingInit::SettingInit();
    return atexit(FUN_142c04980);
}
}   // namespace f4m_142b426a0

// @f4 0x142b42710
namespace f4m_142b42710 {
// src: placeholder name FUN_142b42710 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42710)

extern SettingT<INISettingCollection> DAT_1438b0d40;
extern void FUN_142c049d0();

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
        IniSettingAccess::AddToCollection(&DAT_1438b0d40);
    }
};

int FUN_142b42710()
{
    reinterpret_cast<SettingInit &>(DAT_1438b0d40).SettingInit::SettingInit();
    return atexit(FUN_142c049d0);
}
}   // namespace f4m_142b42710

// @f4 0x142b42780
namespace f4m_142b42780 {
// src: placeholder name FUN_142b42780 (dynamic initializer for 'sBethesdaLoggingKey', PC_PDB_2019 0x142b42780)

extern SettingT<INISettingCollection> DAT_1438b0da0;
extern void FUN_142c04a20();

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
        IniSettingAccess::AddToCollection(&DAT_1438b0da0);
    }
};

int FUN_142b42780()
{
    reinterpret_cast<SettingInit &>(DAT_1438b0da0).SettingInit::SettingInit();
    return atexit(FUN_142c04a20);
}
}   // namespace f4m_142b42780

// @f4 0x142b427f0
namespace f4m_142b427f0 {
// src: placeholder name FUN_142b427f0 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b427f0)

extern SettingT<INISettingCollection> DAT_1438b0d58;
extern void FUN_142c04a70();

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
        IniSettingAccess::AddToCollection(&DAT_1438b0d58);
    }
};

int FUN_142b427f0()
{
    reinterpret_cast<SettingInit &>(DAT_1438b0d58).SettingInit::SettingInit();
    return atexit(FUN_142c04a70);
}
}   // namespace f4m_142b427f0

// @f4 0x142b42860
namespace f4m_142b42860 {
// src: placeholder name FUN_142b42860 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42860)

extern SettingT<INISettingCollection> DAT_1438b0e48;
extern void FUN_142c04ac0();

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
        IniSettingAccess::AddToCollection(&DAT_1438b0e48);
    }
};

int FUN_142b42860()
{
    reinterpret_cast<SettingInit &>(DAT_1438b0e48).SettingInit::SettingInit();
    return atexit(FUN_142c04ac0);
}
}   // namespace f4m_142b42860

// @f4 0x142b428e0
namespace f4m_142b428e0 {
extern float DAT_1465a32cc;
extern float DAT_142c52e94;
extern float DAT_1465a32d4;

void FUN_142b428e0()
{
	DAT_1465a32d4 = DAT_142c52e94 * DAT_1465a32cc;
}
}   // namespace f4m_142b428e0

// @f4 0x142b42900
namespace f4m_142b42900 {
extern float DAT_1465a32cc;
extern float DAT_142c5617c;
extern float DAT_1465a32f0;

void FUN_142b42900()
{
	DAT_1465a32f0 = DAT_142c5617c * DAT_1465a32cc;
}
}   // namespace f4m_142b42900

// @f4 0x142b42920
namespace f4m_142b42920 {
extern float DAT_1465a32cc;
extern float DAT_142d39f80;
extern float DAT_1465a32f4;

void FUN_142b42920()
{
	DAT_1465a32f4 = DAT_142d39f80 * DAT_1465a32cc;
}
}   // namespace f4m_142b42920

// @f4 0x142b42940
namespace f4m_142b42940 {
extern float DAT_1465a32cc;
extern float DAT_142d2bb88;
extern float DAT_1465a32f8;

void FUN_142b42940()
{
	DAT_1465a32f8 = DAT_142d2bb88 * DAT_1465a32cc;
}
}   // namespace f4m_142b42940

// @f4 0x142b42960
namespace f4m_142b42960 {
extern float DAT_1465a32cc;
extern float DAT_142c494e8;
extern float DAT_1465a32d8;

void FUN_142b42960()
{
	DAT_1465a32d8 = DAT_142c494e8 * DAT_1465a32cc;
}
}   // namespace f4m_142b42960

// @f4 0x142b42980
namespace f4m_142b42980 {
extern float DAT_1465a32cc;
extern float DAT_142c54434;
extern float DAT_1465a32fc;

void FUN_142b42980()
{
	DAT_1465a32fc = DAT_142c54434 * DAT_1465a32cc;
}
}   // namespace f4m_142b42980

// @f4 0x142b429a0
namespace f4m_142b429a0 {
extern float DAT_1438b0ecc;
extern float DAT_1465a32cc;

void FUN_142b429a0()
{
    DAT_1465a32cc = DAT_1438b0ecc;
}
}   // namespace f4m_142b429a0

// @f4 0x142b429c0
namespace f4m_142b429c0 {
extern float DAT_1465a32cc;
extern float DAT_142c97380;
extern float DAT_1465a3300;

void FUN_142b429c0()
{
	DAT_1465a3300 = DAT_142c97380 * DAT_1465a32cc;
}
}   // namespace f4m_142b429c0

// @f4 0x142b429e0
namespace f4m_142b429e0 {
extern float DAT_1465a32cc;
extern float DAT_142c6756c;
extern float DAT_1465a32dc;

void FUN_142b429e0()
{
	DAT_1465a32dc = DAT_142c6756c * DAT_1465a32cc;
}
}   // namespace f4m_142b429e0

// @f4 0x142b42a00
namespace f4m_142b42a00 {
extern float DAT_1465a32cc;
extern float DAT_142c66a6c;
extern float DAT_1465a3304;

void FUN_142b42a00()
{
	DAT_1465a3304 = DAT_142c66a6c * DAT_1465a32cc;
}
}   // namespace f4m_142b42a00

// @f4 0x142b42a20
namespace f4m_142b42a20 {
extern float DAT_1465a32cc;
extern float DAT_142c9737c;
extern float DAT_1465a32e0;

void FUN_142b42a20()
{
	DAT_1465a32e0 = DAT_142c9737c * DAT_1465a32cc;
}
}   // namespace f4m_142b42a20

// @f4 0x142b42a40
namespace f4m_142b42a40 {
extern float DAT_1465a32cc;
extern float DAT_142c4b1b8;
extern float DAT_1465a32d0;

void FUN_142b42a40()
{
	DAT_1465a32d0 = DAT_142c4b1b8 * DAT_1465a32cc;
}
}   // namespace f4m_142b42a40

// @f4 0x142b42a60
namespace f4m_142b42a60 {
extern float DAT_1465a32cc;
extern float DAT_142c4b1c0;
extern float DAT_1465a32e4;

void FUN_142b42a60()
{
	DAT_1465a32e4 = DAT_142c4b1c0 * DAT_1465a32cc;
}
}   // namespace f4m_142b42a60

// @f4 0x142b42a80
namespace f4m_142b42a80 {
extern float DAT_1465a32cc;
extern float DAT_142d2bb84;
extern float DAT_1465a32e8;

void FUN_142b42a80()
{
	DAT_1465a32e8 = DAT_142d2bb84 * DAT_1465a32cc;
}
}   // namespace f4m_142b42a80

// @f4 0x142b42aa0
namespace f4m_142b42aa0 {
extern float DAT_1465a32cc;
extern float DAT_142c4cd98;
extern float DAT_1465a32ec;

void FUN_142b42aa0()
{
	DAT_1465a32ec = DAT_142c4cd98 * DAT_1465a32cc;
}
}   // namespace f4m_142b42aa0

// @f4 0x142b42ac0
namespace f4m_142b42ac0 {
void DAT_142c04b20();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b42ac0()
{
    return FUN_142936bcc(DAT_142c04b20);
}
}   // namespace f4m_142b42ac0

// @f4 0x142b42ad0
namespace f4m_142b42ad0 {
extern float DAT_1465a332c;
extern float DAT_142c52e94;
extern float DAT_1465a3334;

void FUN_142b42ad0()
{
	DAT_1465a3334 = DAT_142c52e94 * DAT_1465a332c;
}
}   // namespace f4m_142b42ad0

// @f4 0x142b42af0
namespace f4m_142b42af0 {
extern float DAT_1465a332c;
extern float DAT_142c5617c;
extern float DAT_1465a3350;

void FUN_142b42af0()
{
	DAT_1465a3350 = DAT_142c5617c * DAT_1465a332c;
}
}   // namespace f4m_142b42af0

// @f4 0x142b42b10
namespace f4m_142b42b10 {
extern float DAT_1465a332c;
extern float DAT_142d39f80;
extern float DAT_1465a3354;

void FUN_142b42b10()
{
	DAT_1465a3354 = DAT_142d39f80 * DAT_1465a332c;
}
}   // namespace f4m_142b42b10

// @f4 0x142b42b30
namespace f4m_142b42b30 {
extern float DAT_1465a332c;
extern float DAT_1465a3358;

void FUN_142b42b30()
{
    DAT_1465a3358 = DAT_1465a332c * 150.0f;
}
}   // namespace f4m_142b42b30

// @f4 0x142b42b50
namespace f4m_142b42b50 {
extern float DAT_1465a332c;
extern float DAT_142c494e8;
extern float DAT_1465a3338;

void FUN_142b42b50()
{
	DAT_1465a3338 = DAT_142c494e8 * DAT_1465a332c;
}
}   // namespace f4m_142b42b50

// @f4 0x142b42b70
namespace f4m_142b42b70 {
extern float DAT_1465a332c;
extern float DAT_142c54434;
extern float DAT_1465a335c;

void FUN_142b42b70()
{
	DAT_1465a335c = DAT_142c54434 * DAT_1465a332c;
}
}   // namespace f4m_142b42b70

// @f4 0x142b42b90
namespace f4m_142b42b90 {
extern float DAT_1438b28a8;
extern float DAT_1465a332c;

void FUN_142b42b90()
{
    DAT_1465a332c = DAT_1438b28a8;
}
}   // namespace f4m_142b42b90

// @f4 0x142b42bb0
namespace f4m_142b42bb0 {
extern float DAT_1465a332c;
extern float DAT_142c97380;
extern float DAT_1465a3360;

void FUN_142b42bb0()
{
	DAT_1465a3360 = DAT_142c97380 * DAT_1465a332c;
}
}   // namespace f4m_142b42bb0

// @f4 0x142b42bd0
namespace f4m_142b42bd0 {
extern float DAT_1465a332c;
extern float DAT_142c6756c;
extern float DAT_1465a333c;

void FUN_142b42bd0()
{
	DAT_1465a333c = DAT_142c6756c * DAT_1465a332c;
}
}   // namespace f4m_142b42bd0

// @f4 0x142b42bf0
namespace f4m_142b42bf0 {
extern float DAT_1465a332c;
extern float DAT_142c66a6c;
extern float DAT_1465a3364;

void FUN_142b42bf0()
{
	DAT_1465a3364 = DAT_142c66a6c * DAT_1465a332c;
}
}   // namespace f4m_142b42bf0

// @f4 0x142b42c10
namespace f4m_142b42c10 {
extern float DAT_1465a332c;
extern float DAT_142c9737c;
extern float DAT_1465a3340;

void FUN_142b42c10()
{
	DAT_1465a3340 = DAT_142c9737c * DAT_1465a332c;
}
}   // namespace f4m_142b42c10

// @f4 0x142b42c30
namespace f4m_142b42c30 {
extern float DAT_1465a332c;
extern float DAT_142c4b1b8;
extern float DAT_1465a3330;

void FUN_142b42c30()
{
	DAT_1465a3330 = DAT_142c4b1b8 * DAT_1465a332c;
}
}   // namespace f4m_142b42c30

// @f4 0x142b42c50
namespace f4m_142b42c50 {
extern float DAT_1465a332c;
extern float DAT_142c4b1c0;
extern float DAT_1465a3344;

void FUN_142b42c50()
{
	DAT_1465a3344 = DAT_142c4b1c0 * DAT_1465a332c;
}
}   // namespace f4m_142b42c50

// @f4 0x142b42c70
namespace f4m_142b42c70 {
extern float DAT_1465a332c;
extern float DAT_142d2bb84;
extern float DAT_1465a3348;

void FUN_142b42c70()
{
	DAT_1465a3348 = DAT_142d2bb84 * DAT_1465a332c;
}
}   // namespace f4m_142b42c70

// @f4 0x142b42c90
namespace f4m_142b42c90 {
extern float DAT_1465a332c;
extern float DAT_142c4cd98;
extern float DAT_1465a334c;

void FUN_142b42c90()
{
	DAT_1465a334c = DAT_142c4cd98 * DAT_1465a332c;
}
}   // namespace f4m_142b42c90

// @f4 0x142b42cb0
namespace f4m_142b42cb0 {
// src: placeholder name FUN_142b42cb0 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42cb0)

extern SettingT<INISettingCollection> DAT_1438b28b0;
extern void FUN_142c04b30();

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
        IniSettingAccess::AddToCollection(&DAT_1438b28b0);
    }
};

int FUN_142b42cb0()
{
    reinterpret_cast<SettingInit &>(DAT_1438b28b0).SettingInit::SettingInit();
    return atexit(FUN_142c04b30);
}
}   // namespace f4m_142b42cb0

// @f4 0x142b42d30
namespace f4m_142b42d30 {
extern float DAT_1465a33f4;
extern float DAT_142c52e94;
extern float DAT_1465a33fc;

void FUN_142b42d30()
{
	DAT_1465a33fc = DAT_142c52e94 * DAT_1465a33f4;
}
}   // namespace f4m_142b42d30

// @f4 0x142b42d50
namespace f4m_142b42d50 {
extern float DAT_1465a33f4;
extern float DAT_142c5617c;
extern float DAT_1465a3418;

void FUN_142b42d50()
{
	DAT_1465a3418 = DAT_142c5617c * DAT_1465a33f4;
}
}   // namespace f4m_142b42d50

// @f4 0x142b42d70
namespace f4m_142b42d70 {
extern float DAT_1465a33f4;
extern float DAT_142d39f80;
extern float DAT_1465a341c;

void FUN_142b42d70()
{
	DAT_1465a341c = DAT_142d39f80 * DAT_1465a33f4;
}
}   // namespace f4m_142b42d70

// @f4 0x142b42d90
namespace f4m_142b42d90 {
extern float DAT_1465a33f4;
extern float DAT_142d2bb88;
extern float DAT_1465a3420;

void FUN_142b42d90()
{
	DAT_1465a3420 = DAT_142d2bb88 * DAT_1465a33f4;
}
}   // namespace f4m_142b42d90

// @f4 0x142b42db0
namespace f4m_142b42db0 {
extern float DAT_1465a33f4;
extern float DAT_142c494e8;
extern float DAT_1465a3400;

void FUN_142b42db0()
{
	DAT_1465a3400 = DAT_142c494e8 * DAT_1465a33f4;
}
}   // namespace f4m_142b42db0

// @f4 0x142b42dd0
namespace f4m_142b42dd0 {
extern float DAT_1465a33f4;
extern float DAT_142c54434;
extern float DAT_1465a3424;

void FUN_142b42dd0()
{
	DAT_1465a3424 = DAT_142c54434 * DAT_1465a33f4;
}
}   // namespace f4m_142b42dd0

// @f4 0x142b42df0
namespace f4m_142b42df0 {
extern float DAT_1438b28d8;
extern float DAT_1465a33f4;

void FUN_142b42df0()
{
    DAT_1465a33f4 = DAT_1438b28d8;
}
}   // namespace f4m_142b42df0

// @f4 0x142b42e10
namespace f4m_142b42e10 {
extern float DAT_1465a33f4;
extern float DAT_1465a3428;

// Dynamic initializer: derives the scaled value from its base (times 270).
void FUN_142b42e10()
{
    DAT_1465a3428 = DAT_1465a33f4 * 270.0f;
}
}   // namespace f4m_142b42e10

// @f4 0x142b42e30
namespace f4m_142b42e30 {
extern float DAT_1465a33f4;
extern float DAT_142c6756c;
extern float DAT_1465a3404;

void FUN_142b42e30()
{
	DAT_1465a3404 = DAT_142c6756c * DAT_1465a33f4;
}
}   // namespace f4m_142b42e30

// @f4 0x142b42e50
namespace f4m_142b42e50 {
extern float DAT_1465a33f4;
extern float DAT_142c66a6c;
extern float DAT_1465a342c;

void FUN_142b42e50()
{
	DAT_1465a342c = DAT_142c66a6c * DAT_1465a33f4;
}
}   // namespace f4m_142b42e50

// @f4 0x142b42e70
namespace f4m_142b42e70 {
extern float DAT_1465a33f4;
extern float DAT_142c9737c;
extern float DAT_1465a3408;

void FUN_142b42e70()
{
	DAT_1465a3408 = DAT_142c9737c * DAT_1465a33f4;
}
}   // namespace f4m_142b42e70

// @f4 0x142b42e90
namespace f4m_142b42e90 {
extern float DAT_1465a33f4;
extern float DAT_142c4b1b8;
extern float DAT_1465a33f8;

void FUN_142b42e90()
{
	DAT_1465a33f8 = DAT_142c4b1b8 * DAT_1465a33f4;
}
}   // namespace f4m_142b42e90

// @f4 0x142b42eb0
namespace f4m_142b42eb0 {
extern float DAT_1465a33f4;
extern float DAT_142c4b1c0;
extern float DAT_1465a340c;

void FUN_142b42eb0()
{
	DAT_1465a340c = DAT_142c4b1c0 * DAT_1465a33f4;
}
}   // namespace f4m_142b42eb0

// @f4 0x142b42ed0
namespace f4m_142b42ed0 {
// dynamic initializer for 'DEG_75' // src: PDB 1.10.155
extern float DAT_1465a33f4;
extern float DAT_1465a3410;

void FUN_142b42ed0()
{
    DAT_1465a3410 = DAT_1465a33f4 * 75.0f;
}
}   // namespace f4m_142b42ed0

// @f4 0x142b42ef0
namespace f4m_142b42ef0 {
extern float DAT_1465a33f4;
extern float DAT_142c4cd98;
extern float DAT_1465a3414;

void FUN_142b42ef0()
{
	DAT_1465a3414 = DAT_142c4cd98 * DAT_1465a33f4;
}
}   // namespace f4m_142b42ef0

// @f4 0x142b42f10
namespace f4m_142b42f10 {
// src: placeholder name FUN_142b42f10 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42f10)

extern SettingT<INISettingCollection> DAT_1438b28e0;
extern void FUN_142c04ba0();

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
        IniSettingAccess::AddToCollection(&DAT_1438b28e0);
    }
};

int FUN_142b42f10()
{
    reinterpret_cast<SettingInit &>(DAT_1438b28e0).SettingInit::SettingInit();
    return atexit(FUN_142c04ba0);
}
}   // namespace f4m_142b42f10

// @f4 0x142b42f90
namespace f4m_142b42f90 {
extern float DAT_1465a3454;
extern float DAT_142c52e94;
extern float DAT_1465a345c;

void FUN_142b42f90()
{
	DAT_1465a345c = DAT_142c52e94 * DAT_1465a3454;
}
}   // namespace f4m_142b42f90

// @f4 0x142b42fb0
namespace f4m_142b42fb0 {
extern float DAT_1465a3454;
extern float DAT_142c5617c;
extern float DAT_1465a3478;

void FUN_142b42fb0()
{
	DAT_1465a3478 = DAT_142c5617c * DAT_1465a3454;
}
}   // namespace f4m_142b42fb0

// @f4 0x142b42fd0
namespace f4m_142b42fd0 {
extern float DAT_1465a3454;
extern float DAT_142d39f80;
extern float DAT_1465a347c;

void FUN_142b42fd0()
{
	DAT_1465a347c = DAT_142d39f80 * DAT_1465a3454;
}
}   // namespace f4m_142b42fd0

// @f4 0x142b42ff0
namespace f4m_142b42ff0 {
extern float DAT_1465a3454;
extern float DAT_142d2bb88;
extern float DAT_1465a3480;

void FUN_142b42ff0()
{
	DAT_1465a3480 = DAT_142d2bb88 * DAT_1465a3454;
}
}   // namespace f4m_142b42ff0
