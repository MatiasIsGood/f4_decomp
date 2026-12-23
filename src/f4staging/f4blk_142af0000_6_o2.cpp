// src/f4staging/f4blk_142af0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x142af65f0
namespace f4m_142af65f0 {
extern uint64_t DAT_14609bf80;
extern volatile uint64_t DAT_1461ddc68;
extern uint64_t DAT_1461e0910;
extern uint64_t DAT_1461e2658;
extern uint64_t DAT_1461e2660;
extern uint64_t DAT_1461e2668;
extern uint64_t DAT_1461e2670;
extern uint64_t DAT_1461e2678;
extern uint64_t DAT_1461e2680;
extern uint64_t DAT_1461e2688;
extern uint64_t DAT_1461e2690;
extern uint64_t DAT_1461e2698;
extern uint64_t DAT_1461e26a0;
extern uint64_t DAT_1461e26a8;
extern uint64_t DAT_1461e26b0;
extern uint64_t DAT_1461e26b8;
extern uint64_t DAT_1461e26c0;
extern uint64_t DAT_1461e26c8;
extern uint64_t DAT_1461e26d0;
extern uint64_t DAT_1461e26d8;
extern __m128i DAT_1461e26e0;

extern __declspec(thread) uint64_t DAT_146a8cb20;

extern "C" void FUN_141d1d5f0(uint64_t self);
extern "C" void FUN_142936bcc(void* fn);
extern "C" void DAT_142bff2d0(void);

void FUN_142af65f0(void)
{
    FUN_141d1d5f0((uint64_t)&DAT_1461e0910);
    DAT_14609bf80 = (uint64_t)&DAT_1461e0910;
    uint64_t mem = DAT_146a8cb20;
    if (mem == 0)
        mem = DAT_1461ddc68;
    mem += 0x1b70;
    __m128i zero = _mm_setzero_si128();
    DAT_1461e0910 = mem;
    DAT_1461e2660 = 0;
    DAT_1461e2680 = 0;
    DAT_1461e26a0 = 0;
    DAT_1461e26e0 = zero;
    DAT_1461e26c0 = 0;
    DAT_1461e2668 = 0;
    DAT_1461e2688 = 0;
    DAT_1461e26a8 = 0;
    DAT_1461e26c8 = 0;
    DAT_1461e2670 = 0;
    DAT_1461e2690 = 0;
    DAT_1461e26b0 = 0;
    DAT_1461e26d0 = 0;
    DAT_1461e2678 = 0;
    DAT_1461e2698 = 0;
    DAT_1461e26b8 = 0;
    DAT_1461e26d8 = 0;
    DAT_1461e2658 = 0;
    FUN_142936bcc((void*)&DAT_142bff2d0);
}
}   // namespace f4m_142af65f0

// @f4 0x142af66e0
namespace f4m_142af66e0 {
extern unsigned char DAT_146425328[];

void FUN_142af66e0()
{
    uint32_t loopValue1 = 0x3fff;
    uint64_t loopValue2 = reinterpret_cast<uintptr_t>(DAT_146425328);
    do {
        loopValue1 = (loopValue1 - 1);
        *reinterpret_cast<uint64_t*>(loopValue2 - 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(loopValue2) = static_cast<uint64_t>(0);
        loopValue2 = loopValue2 + 0x38;
    } while (static_cast<int32_t>(loopValue1) >= 0);
}
}   // namespace f4m_142af66e0

// @f4 0x142af6710
namespace f4m_142af6710 {
struct Slot48 { void* pad; void* a; void* b; char rest[0x30]; };
extern Slot48 DAT_1461e5328[];
void ClearSlotTable_142af6710() { Slot48* p = DAT_1461e5328; for (int i = 0x3fff; i >= 0; --i, ++p) { p->a = 0; p->b = 0; } }
}   // namespace f4m_142af6710

// @f4 0x142af6740
namespace f4m_142af6740 {
extern unsigned char DAT_146305338[];

void FUN_142af6740()
{
    uint32_t loopValue1 = 0x3fff;
    uint64_t loopValue2 = reinterpret_cast<uintptr_t>(DAT_146305338);
    do {
        loopValue1 = (loopValue1 - 1);
        *reinterpret_cast<uint64_t*>(loopValue2 - 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(loopValue2) = static_cast<uint64_t>(0);
        loopValue2 = loopValue2 + 0x48;
    } while (static_cast<int32_t>(loopValue1) >= 0);
}
}   // namespace f4m_142af6740

// @f4 0x142af6770
namespace f4m_142af6770 {
// src: placeholder name FUN_142af6770 (dynamic initializer for 'strShaderIDPath', PC_PDB_2019 0x142af6770)

extern SettingT<INISettingCollection> DAT_14384f8a0;
extern void FUN_142bff2e0();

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
        IniSettingAccess::AddToCollection(&DAT_14384f8a0);
    }
};

int FUN_142af6770()
{
    reinterpret_cast<SettingInit &>(DAT_14384f8a0).SettingInit::SettingInit();
    return atexit(FUN_142bff2e0);
}
}   // namespace f4m_142af6770

// @f4 0x142af6830
namespace f4m_142af6830 {
// src: placeholder name FUN_142af6830 (dynamic initializer for 'bAsyncResourceCopies', PC_PDB_2019 0x142af6830)

extern SettingT<INISettingCollection> DAT_14384fcc8;
extern void FUN_142bff330();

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
        IniSettingAccess::AddToCollection(&DAT_14384fcc8);
    }
};

int FUN_142af6830()
{
    reinterpret_cast<SettingInit &>(DAT_14384fcc8).SettingInit::SettingInit();
    return atexit(FUN_142bff330);
}
}   // namespace f4m_142af6830

// @f4 0x142af68a0
namespace f4m_142af68a0 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name FUN_142af68a0 (dynamic initializer for 'bBorderless', PC_PDB_2019 0x142af68a0)

extern SettingT<INIPrefSettingCollection> DAT_14384fc68;
extern void FUN_142bff380();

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

int FUN_142af68a0()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&DAT_14384fc68);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_14384fc68).SettingInit::SettingInit();
    return atexit(FUN_142bff380);
}
}   // namespace f4m_142af68a0

// @f4 0x142af6910
namespace f4m_142af6910 {
// src: placeholder name FUN_142af6910 (dynamic initializer for 'bEnableCameraCache', PC_PDB_2019 0x142af6910)

extern SettingT<INISettingCollection> DAT_14384fce0;
extern void FUN_142bff3d0();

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
        IniSettingAccess::AddToCollection(&DAT_14384fce0);
    }
};

int FUN_142af6910()
{
    reinterpret_cast<SettingInit &>(DAT_14384fce0).SettingInit::SettingInit();
    return atexit(FUN_142bff3d0);
}
}   // namespace f4m_142af6910

// @f4 0x142af6980
namespace f4m_142af6980 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name FUN_142af6980 (dynamic initializer for 'bFullScreen', PC_PDB_2019 0x142af6980)

extern SettingT<INIPrefSettingCollection> DAT_14384fc50;
extern void FUN_142bff420();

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

int FUN_142af6980()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&DAT_14384fc50);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_14384fc50).SettingInit::SettingInit();
    return atexit(FUN_142bff420);
}
}   // namespace f4m_142af6980

// @f4 0x142af69f0
namespace f4m_142af69f0 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name FUN_142af69f0 (dynamic initializer for 'bMaximizeWindow', PC_PDB_2019 0x142af69f0)

extern SettingT<INIPrefSettingCollection> DAT_14384fc80;
extern void FUN_142bff470();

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

int FUN_142af69f0()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&DAT_14384fc80);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_14384fc80).SettingInit::SettingInit();
    return atexit(FUN_142bff470);
}
}   // namespace f4m_142af69f0

// @f4 0x142af6a60
namespace f4m_142af6a60 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name FUN_142af6a60 (dynamic initializer for 'bTopMostWindow', PC_PDB_2019 0x142af6a60)

extern SettingT<INIPrefSettingCollection> DAT_14384fc98;
extern void FUN_142bff4c0();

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

int FUN_142af6a60()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&DAT_14384fc98);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_14384fc98).SettingInit::SettingInit();
    return atexit(FUN_142bff4c0);
}
}   // namespace f4m_142af6a60

// @f4 0x142af6ad0
namespace f4m_142af6ad0 {
struct GlobalObject;
extern GlobalObject DAT_146541ef0;
void FUN_141d21220(GlobalObject* object);
void FUN_142bff510();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142af6ad0()
{
    FUN_141d21220(&DAT_146541ef0);
    return FUN_142936bcc(FUN_142bff510);
}
}   // namespace f4m_142af6ad0

// @f4 0x142af6af0
namespace f4m_142af6af0 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name FUN_142af6af0 (dynamic initializer for 'iINIScreenHeight', PC_PDB_2019 0x142af6af0)

extern SettingT<INIPrefSettingCollection> DAT_14384fc08;
extern void FUN_142bff520();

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

int FUN_142af6af0()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&DAT_14384fc08);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_14384fc08).SettingInit::SettingInit();
    return atexit(FUN_142bff520);
}
}   // namespace f4m_142af6af0

// @f4 0x142af6b60
namespace f4m_142af6b60 {
// src: placeholder name FUN_142af6b60 (dynamic initializer for 'iINIScreenPosX', PC_PDB_2019 0x142af6b60)

extern SettingT<INISettingCollection> DAT_14384fc20;
extern void FUN_142bff570();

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
        IniSettingAccess::AddToCollection(&DAT_14384fc20);
    }
};

int FUN_142af6b60()
{
    reinterpret_cast<SettingInit &>(DAT_14384fc20).SettingInit::SettingInit();
    return atexit(FUN_142bff570);
}
}   // namespace f4m_142af6b60

// @f4 0x142af6bd0
namespace f4m_142af6bd0 {
// src: placeholder name FUN_142af6bd0 (dynamic initializer for 'iINIScreenPosY', PC_PDB_2019 0x142af6bd0)

extern SettingT<INISettingCollection> DAT_14384fc38;
extern void FUN_142bff5c0();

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
        IniSettingAccess::AddToCollection(&DAT_14384fc38);
    }
};

int FUN_142af6bd0()
{
    reinterpret_cast<SettingInit &>(DAT_14384fc38).SettingInit::SettingInit();
    return atexit(FUN_142bff5c0);
}
}   // namespace f4m_142af6bd0

// @f4 0x142af6c40
namespace f4m_142af6c40 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name FUN_142af6c40 (dynamic initializer for 'iINIScreenWidth', PC_PDB_2019 0x142af6c40)

extern SettingT<INIPrefSettingCollection> DAT_14384fbf0;
extern void FUN_142bff610();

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

int FUN_142af6c40()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&DAT_14384fbf0);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_14384fbf0).SettingInit::SettingInit();
    return atexit(FUN_142bff610);
}
}   // namespace f4m_142af6c40

// @f4 0x142af6cb0
namespace f4m_142af6cb0 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name FUN_142af6cb0 (dynamic initializer for 'iPresentInterval', PC_PDB_2019 0x142af6cb0)

extern SettingT<INIPrefSettingCollection> DAT_14384fcb0;
extern void FUN_142bff660();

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

int FUN_142af6cb0()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&DAT_14384fcb0);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_14384fcb0).SettingInit::SettingInit();
    return atexit(FUN_142bff660);
}
}   // namespace f4m_142af6cb0

// @f4 0x142af6d30
namespace f4m_142af6d30 {
class BSFixedString;

extern BSFixedString DAT_1465422b8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bff6c0();

// src: The initializer's string literal supplies the name.
void InitializeCustomizationRemapDataFixedString()
{
    FUN_141b41d40(&DAT_1465422b8, "CustomizationRemapData");
    FUN_142936bcc(FUN_142bff6c0);
}
}   // namespace f4m_142af6d30

// @f4 0x142af6d60
namespace f4m_142af6d60 {
class BSFixedString;

extern BSFixedString DAT_1465422c0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bff6d0();

// src: The initializer's string literal supplies the name.
void InitializeCustomizationRemapNewBonesDataFixedString()
{
    FUN_141b41d40(&DAT_1465422c0, "CustomizationRemapNewBonesData");
    FUN_142936bcc(FUN_142bff6d0);
}
}   // namespace f4m_142af6d60

// @f4 0x142af6de0
namespace f4m_142af6de0 {
class BSTArrayHeapAllocator;
class BSTArrayBase;

extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern void FUN_141b10d00(BSTArrayBase*);
extern BSTArrayHeapAllocator DAT_146542af8;
extern BSTArrayBase DAT_146542b08;
extern void FUN_142bff6e0();
extern "C" int atexit(void (*)());

void FUN_142af6de0()
{
    try {
        FUN_141b10fd0(&DAT_146542af8);
    } catch (...) {
    }
    try {
        FUN_141b10d00(&DAT_146542b08);
    } catch (...) {
    }
    atexit(FUN_142bff6e0);
}
}   // namespace f4m_142af6de0

// @f4 0x142af6e20
namespace f4m_142af6e20 {
class BSTArrayHeapAllocator;
class BSTArrayBase;

extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern void FUN_141b10d00(BSTArrayBase*);
extern BSTArrayHeapAllocator DAT_146542ae0;
extern BSTArrayBase DAT_146542af0;
extern void FUN_142bff740();
extern "C" int atexit(void (*)());

void FUN_142af6e20()
{
    try {
        FUN_141b10fd0(&DAT_146542ae0);
    } catch (...) {
    }
    try {
        FUN_141b10d00(&DAT_146542af0);
    } catch (...) {
    }
    atexit(FUN_142bff740);
}
}   // namespace f4m_142af6e20

// @f4 0x142af6e60
namespace f4m_142af6e60 {
class BSTArrayHeapAllocator;
class BSTArrayBase;

extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern void FUN_141b10d00(BSTArrayBase*);
extern BSTArrayHeapAllocator DAT_146542ac8;
extern BSTArrayBase DAT_146542ad8;
extern void FUN_142bff7a0();
extern "C" int atexit(void (*)());

void FUN_142af6e60()
{
    try {
        FUN_141b10fd0(&DAT_146542ac8);
    } catch (...) {
    }
    try {
        FUN_141b10d00(&DAT_146542ad8);
    } catch (...) {
    }
    atexit(FUN_142bff7a0);
}
}   // namespace f4m_142af6e60

// @f4 0x142af6ea0
namespace f4m_142af6ea0 {
// src: placeholder name FUN_142af6ea0 (dynamic initializer for 'bForceAllRenderTarget', PC_PDB_2019 0x142af6ea0)

extern SettingT<INISettingCollection> DAT_14384fd18;
extern void FUN_142bff800();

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
        IniSettingAccess::AddToCollection(&DAT_14384fd18);
    }
};

int FUN_142af6ea0()
{
    reinterpret_cast<SettingInit &>(DAT_14384fd18).SettingInit::SettingInit();
    return atexit(FUN_142bff800);
}
}   // namespace f4m_142af6ea0

// @f4 0x142af6f10
namespace f4m_142af6f10 {
struct GlobalObject;
extern GlobalObject DAT_14384fd30;
void FUN_141d33170(GlobalObject* object);
void FUN_142bff850();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142af6f10()
{
    FUN_141d33170(&DAT_14384fd30);
    return FUN_142936bcc(FUN_142bff850);
}
}   // namespace f4m_142af6f10

// @f4 0x142af6f30
namespace f4m_142af6f30 {
class BSFixedString;

extern BSFixedString DAT_146542b10;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bff860();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142af6f30()
{
    FUN_141b41d40(&DAT_146542b10, "Frame Duration");
    FUN_142936bcc(FUN_142bff860);
}
}   // namespace f4m_142af6f30

// @f4 0x142af6f60
namespace f4m_142af6f60 {
// src: placeholder name FUN_142af6f60 (dynamic initializer for 'iUseDXDeviceDebug', PC_PDB_2019 0x142af6f60)

extern SettingT<INISettingCollection> DAT_143850cf8;
extern void FUN_142bff870();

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
        IniSettingAccess::AddToCollection(&DAT_143850cf8);
    }
};

int FUN_142af6f60()
{
    reinterpret_cast<SettingInit &>(DAT_143850cf8).SettingInit::SettingInit();
    return atexit(FUN_142bff870);
}
}   // namespace f4m_142af6f60
