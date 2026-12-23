// src/f4staging/f4blk_142a60000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142a60010
namespace f4m_142a60010 {
struct GlobalObject;
extern GlobalObject DAT_1458cd158;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbbd40();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60010()
{
    FUN_141b41ca0(&DAT_1458cd158);
    return FUN_142936bcc(FUN_142bbbd40);
}
}   // namespace f4m_142a60010

// @f4 0x142a60030
namespace f4m_142a60030 {
struct GlobalObject;
extern GlobalObject DAT_1458cd160;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbbd50();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60030()
{
    FUN_141b41ca0(&DAT_1458cd160);
    return FUN_142936bcc(FUN_142bbbd50);
}
}   // namespace f4m_142a60030

// @f4 0x142a60050
namespace f4m_142a60050 {
struct GlobalObject;
extern GlobalObject DAT_1458cd148;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbbd60();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60050()
{
    FUN_141b41ca0(&DAT_1458cd148);
    return FUN_142936bcc(FUN_142bbbd60);
}
}   // namespace f4m_142a60050

// @f4 0x142a60070
namespace f4m_142a60070 {
struct GlobalObject;
extern GlobalObject DAT_1458cd150;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbbd70();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60070()
{
    FUN_141b41ca0(&DAT_1458cd150);
    return FUN_142936bcc(FUN_142bbbd70);
}
}   // namespace f4m_142a60070

// @f4 0x142a60090
namespace f4m_142a60090 {
extern float DAT_145a058c4;
extern float DAT_145a058c0;

// Derives one global setting from another at startup.
void FUN_142a60090()
{
    DAT_145a058c0 = DAT_145a058c4 * 15.0f;
}
}   // namespace f4m_142a60090

// @f4 0x142a600b0
namespace f4m_142a600b0 {
extern float DAT_1437412a0;
extern float DAT_145a058c4;

void FUN_142a600b0()
{
    DAT_145a058c4 = DAT_1437412a0;
}
}   // namespace f4m_142a600b0

// @f4 0x142a600d0
namespace f4m_142a600d0 {
extern unsigned char DAT_145a058d8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a600d0()
{
	FUN_1414a5bf0(DAT_145a058d8, 0);
}
}   // namespace f4m_142a600d0

// @f4 0x142a600e0
namespace f4m_142a600e0 {
extern float DAT_14374137c;
extern float DAT_145a058e0;

// Derives one global setting from another at startup.
void FUN_142a600e0()
{
    DAT_145a058e0 = 1.0f / DAT_14374137c;
}
}   // namespace f4m_142a600e0

// @f4 0x142a60100
namespace f4m_142a60100 {
extern float DAT_145a058c0;
extern float DAT_145a058d4;

void FUN_142a60100()
{
    DAT_145a058d4 = DAT_145a058c0;
}
}   // namespace f4m_142a60100

// @f4 0x142a60120
namespace f4m_142a60120 {
extern float DAT_145a058c0;
extern float DAT_145a058c8;

void FUN_142a60120()
{
    DAT_145a058c8 = DAT_145a058c0;
}
}   // namespace f4m_142a60120

// @f4 0x142a60140
namespace f4m_142a60140 {
extern float DAT_145a058c4;
extern float DAT_145a058cc;

void FUN_142a60140()
{
    DAT_145a058cc = DAT_145a058c4;
}
}   // namespace f4m_142a60140

// @f4 0x142a60160
namespace f4m_142a60160 {
extern float DAT_145a058c4;
extern float DAT_145a058d0;

void FUN_142a60160()
{
    DAT_145a058d0 = DAT_145a058c4;
}
}   // namespace f4m_142a60160

// @f4 0x142a60180
namespace f4m_142a60180 {
class BGSPackageDataBool;
class BGSPackageDataLocation;
class IPackageDataAIWorldLocationHandle;


class PackageTypeInfo;
class IPackageDataTypeCheck {
public:
    virtual ~IPackageDataTypeCheck();
    virtual const PackageTypeInfo* GetInputType() const = 0;
    virtual const PackageTypeInfo* GetStorageType() const = 0;
};

template<class Input, class Storage>
class BGSPackageDataTypeCheck : public IPackageDataTypeCheck {
public:
    virtual const PackageTypeInfo* GetInputType() const;
    virtual const PackageTypeInfo* GetStorageType() const;
};

struct PackageParameter {
    const char* name;
    const IPackageDataTypeCheck* checker;
    bool required;
};

extern int FUN_142936bcc(void (*cleanup)());
extern PackageParameter DAT_1437412b0[];

typedef BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataLocation> LocationTypeCheck;
extern LocationTypeCheck DAT_145a05130;
extern unsigned DAT_145a05138;
extern void FUN_142bb9860();

typedef BGSPackageDataTypeCheck<BGSPackageDataBool, BGSPackageDataBool> BoolTypeCheck;
extern BoolTypeCheck DAT_1458cd1b8;
extern unsigned DAT_1458cd1c0;
extern void FUN_142b519d0();

void FUN_142a60180()
{
    if (!(DAT_145a05138 & 1)) {
        DAT_145a05138 |= 1;
        new (&DAT_145a05130) LocationTypeCheck;
        FUN_142936bcc(FUN_142bb9860);
    }
    DAT_1437412b0[0].checker = &DAT_145a05130;
    DAT_1437412b0[0].required = true;

    DAT_1437412b0[1].name = "RideHorseIfPossible";
    if (!(DAT_1458cd1c0 & 1)) {
        DAT_1458cd1c0 |= 1;
        new (&DAT_1458cd1b8) BoolTypeCheck;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_1437412b0[1].checker = &DAT_1458cd1b8;
    DAT_1437412b0[1].required = false;

    DAT_1437412b0[2].name = "PreferPreferredPath";
    if (!(DAT_1458cd1c0 & 1)) {
        DAT_1458cd1c0 |= 1;
        new (&DAT_1458cd1b8) BoolTypeCheck;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_1437412b0[2].checker = &DAT_1458cd1b8;
    DAT_1437412b0[2].required = false;

    DAT_1437412b0[3].name = "ForceSoftRadius";
    if (!(DAT_1458cd1c0 & 1)) {
        DAT_1458cd1c0 |= 1;
        new (&DAT_1458cd1b8) BoolTypeCheck;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_1437412b0[3].checker = &DAT_1458cd1b8;
    DAT_1437412b0[3].required = false;

    DAT_1437412b0[4].name = "IgnoreHeading";
    if (!(DAT_1458cd1c0 & 1)) {
        DAT_1458cd1c0 |= 1;
        new (&DAT_1458cd1b8) BoolTypeCheck;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_1437412b0[4].checker = &DAT_1458cd1b8;
    DAT_1437412b0[4].required = false;

    DAT_1437412b0[5].name = "SearchForLandingSite";
    if (!(DAT_1458cd1c0 & 1)) {
        DAT_1458cd1c0 |= 1;
        new (&DAT_1458cd1b8) BoolTypeCheck;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_1437412b0[5].checker = &DAT_1458cd1b8;
    DAT_1437412b0[5].required = false;

    DAT_1437412b0[6].name = "ForceHardRadius";
    if (!(DAT_1458cd1c0 & 1)) {
        DAT_1458cd1c0 |= 1;
        new (&DAT_1458cd1b8) BoolTypeCheck;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_1437412b0[6].checker = &DAT_1458cd1b8;
    DAT_1437412b0[6].required = false;

    DAT_1437412b0[7].name = "AllowWarpInDialogue";
    if (!(DAT_1458cd1c0 & 1)) {
        DAT_1458cd1c0 |= 1;
        new (&DAT_1458cd1b8) BoolTypeCheck;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_1437412b0[7].checker = &DAT_1458cd1b8;
    DAT_1437412b0[7].required = false;
}
}   // namespace f4m_142a60180

// @f4 0x142a603c0
namespace f4m_142a603c0 {
extern float DAT_145a058e0;
extern float DAT_145a05900;
extern float DAT_145a05904;
extern float DAT_145a05908;

// Fills three global settings from one at startup.
void FUN_142a603c0()
{
    DAT_145a05900 = DAT_145a058e0;
    DAT_145a05904 = DAT_145a058e0;
    DAT_145a05908 = DAT_145a058e0;
}
}   // namespace f4m_142a603c0

// @f4 0x142a603f0
namespace f4m_142a603f0 {
extern float DAT_14374137c;
extern float DAT_145a058f0;
extern float DAT_145a058f4;
extern float DAT_145a058f8;

// Fills three global settings from one at startup.
void FUN_142a603f0()
{
    DAT_145a058f0 = DAT_14374137c;
    DAT_145a058f4 = DAT_14374137c;
    DAT_145a058f8 = DAT_14374137c;
}
}   // namespace f4m_142a603f0

// @f4 0x142a60420
namespace f4m_142a60420 {
extern unsigned char DAT_1438cd038[];
void FUN_142bbbd90();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a60420() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bbbd90);
}
}   // namespace f4m_142a60420

// @f4 0x142a60450
namespace f4m_142a60450 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a60450()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a60450

// @f4 0x142a60460
namespace f4m_142a60460 {
void FUN_142bbbdf0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a60460()
{
    FUN_142936bcc(FUN_142bbbdf0);
}
}   // namespace f4m_142a60460

// @f4 0x142a60470
namespace f4m_142a60470 {
void FUN_142bbbe00();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a60470()
{
    FUN_142936bcc(FUN_142bbbe00);
}
}   // namespace f4m_142a60470

// @f4 0x142a60480
namespace f4m_142a60480 {
void FUN_142bbbe10();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a60480()
{
    FUN_142936bcc(FUN_142bbbe10);
}
}   // namespace f4m_142a60480

// @f4 0x142a60490
namespace f4m_142a60490 {
void FUN_142bbbe20();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a60490()
{
    FUN_142936bcc(FUN_142bbbe20);
}
}   // namespace f4m_142a60490

// @f4 0x142a604a0
namespace f4m_142a604a0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd128;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbbe30();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a604a0()
{
    FUN_141b41ca0(&DAT_1458cd128);
    return FUN_142936bcc(FUN_142bbbe30);
}
}   // namespace f4m_142a604a0

// @f4 0x142a604c0
namespace f4m_142a604c0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd120;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbbe40();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a604c0()
{
    FUN_141b41ca0(&DAT_1458cd120);
    return FUN_142936bcc(FUN_142bbbe40);
}
}   // namespace f4m_142a604c0

// @f4 0x142a604e0
namespace f4m_142a604e0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd130;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbbe50();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a604e0()
{
    FUN_141b41ca0(&DAT_1458cd130);
    return FUN_142936bcc(FUN_142bbbe50);
}
}   // namespace f4m_142a604e0

// @f4 0x142a60500
namespace f4m_142a60500 {
struct GlobalObject;
extern GlobalObject DAT_1458cd168;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbbe60();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60500()
{
    FUN_141b41ca0(&DAT_1458cd168);
    return FUN_142936bcc(FUN_142bbbe60);
}
}   // namespace f4m_142a60500

// @f4 0x142a60520
namespace f4m_142a60520 {
struct GlobalObject;
extern GlobalObject DAT_1458cd170;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbbe70();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60520()
{
    FUN_141b41ca0(&DAT_1458cd170);
    return FUN_142936bcc(FUN_142bbbe70);
}
}   // namespace f4m_142a60520

// @f4 0x142a60540
namespace f4m_142a60540 {
struct GlobalObject;
extern GlobalObject DAT_1458cd138;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbbe80();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60540()
{
    FUN_141b41ca0(&DAT_1458cd138);
    return FUN_142936bcc(FUN_142bbbe80);
}
}   // namespace f4m_142a60540

// @f4 0x142a60560
namespace f4m_142a60560 {
struct GlobalObject;
extern GlobalObject DAT_1458cd140;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbbe90();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60560()
{
    FUN_141b41ca0(&DAT_1458cd140);
    return FUN_142936bcc(FUN_142bbbe90);
}
}   // namespace f4m_142a60560

// @f4 0x142a60580
namespace f4m_142a60580 {
struct GlobalObject;
extern GlobalObject DAT_1458cd158;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbbea0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60580()
{
    FUN_141b41ca0(&DAT_1458cd158);
    return FUN_142936bcc(FUN_142bbbea0);
}
}   // namespace f4m_142a60580

// @f4 0x142a605a0
namespace f4m_142a605a0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd160;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbbeb0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a605a0()
{
    FUN_141b41ca0(&DAT_1458cd160);
    return FUN_142936bcc(FUN_142bbbeb0);
}
}   // namespace f4m_142a605a0

// @f4 0x142a605c0
namespace f4m_142a605c0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd148;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbbec0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a605c0()
{
    FUN_141b41ca0(&DAT_1458cd148);
    return FUN_142936bcc(FUN_142bbbec0);
}
}   // namespace f4m_142a605c0

// @f4 0x142a605e0
namespace f4m_142a605e0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd150;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbbed0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a605e0()
{
    FUN_141b41ca0(&DAT_1458cd150);
    return FUN_142936bcc(FUN_142bbbed0);
}
}   // namespace f4m_142a605e0

// @f4 0x142a60600
namespace f4m_142a60600 {
extern float DAT_145a05928;
extern float DAT_145a05934;

// Derives one global setting from another at startup.
void FUN_142a60600()
{
    DAT_145a05934 = DAT_145a05928 * 15.0f;
}
}   // namespace f4m_142a60600

// @f4 0x142a60620
namespace f4m_142a60620 {
extern float DAT_143741680;
extern float DAT_145a05928;

void FUN_142a60620()
{
    DAT_145a05928 = DAT_143741680;
}
}   // namespace f4m_142a60620

// @f4 0x142a60640
namespace f4m_142a60640 {
extern unsigned char DAT_145a05920[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a60640()
{
	FUN_1414a5bf0(DAT_145a05920, 0);
}
}   // namespace f4m_142a60640

// @f4 0x142a60650
namespace f4m_142a60650 {
extern float DAT_1437416b4;
extern float DAT_145a0593c;

// Derives one global setting from another at startup.
void FUN_142a60650()
{
    DAT_145a0593c = 1.0f / DAT_1437416b4;
}
}   // namespace f4m_142a60650

// @f4 0x142a60670
namespace f4m_142a60670 {
extern float DAT_145a05934;
extern float DAT_145a05938;

void FUN_142a60670()
{
    DAT_145a05938 = DAT_145a05934;
}
}   // namespace f4m_142a60670

// @f4 0x142a60690
namespace f4m_142a60690 {
extern float DAT_145a05934;
extern float DAT_145a05940;

void FUN_142a60690()
{
    DAT_145a05940 = DAT_145a05934;
}
}   // namespace f4m_142a60690

// @f4 0x142a606b0
namespace f4m_142a606b0 {
extern float DAT_145a05928;
extern float DAT_145a0592c;

void FUN_142a606b0()
{
    DAT_145a0592c = DAT_145a05928;
}
}   // namespace f4m_142a606b0

// @f4 0x142a606d0
namespace f4m_142a606d0 {
extern float DAT_145a05928;
extern float DAT_145a05930;

void FUN_142a606d0()
{
    DAT_145a05930 = DAT_145a05928;
}
}   // namespace f4m_142a606d0

// @f4 0x142a606f0
namespace f4m_142a606f0 {
extern float DAT_145a0593c;
extern float DAT_145a05960;
extern float DAT_145a05964;
extern float DAT_145a05968;

// Fills three global settings from one at startup.
void FUN_142a606f0()
{
    DAT_145a05960 = DAT_145a0593c;
    DAT_145a05964 = DAT_145a0593c;
    DAT_145a05968 = DAT_145a0593c;
}
}   // namespace f4m_142a606f0

// @f4 0x142a60720
namespace f4m_142a60720 {
extern float DAT_1437416b4;
extern float DAT_145a05950;
extern float DAT_145a05954;
extern float DAT_145a05958;

// Fills three global settings from one at startup.
void FUN_142a60720()
{
    DAT_145a05950 = DAT_1437416b4;
    DAT_145a05954 = DAT_1437416b4;
    DAT_145a05958 = DAT_1437416b4;
}
}   // namespace f4m_142a60720

// @f4 0x142a60750
namespace f4m_142a60750 {
extern unsigned char DAT_1438cd038[];
void FUN_142bbbee0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a60750() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bbbee0);
}
}   // namespace f4m_142a60750

// @f4 0x142a60780
namespace f4m_142a60780 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a60780()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a60780

// @f4 0x142a60790
namespace f4m_142a60790 {
void FUN_142bbbf40();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a60790()
{
    FUN_142936bcc(FUN_142bbbf40);
}
}   // namespace f4m_142a60790

// @f4 0x142a607a0
namespace f4m_142a607a0 {
void FUN_142bbbf50();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a607a0()
{
    FUN_142936bcc(FUN_142bbbf50);
}
}   // namespace f4m_142a607a0

// @f4 0x142a607b0
namespace f4m_142a607b0 {
void FUN_142bbbf60();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a607b0()
{
    FUN_142936bcc(FUN_142bbbf60);
}
}   // namespace f4m_142a607b0

// @f4 0x142a607c0
namespace f4m_142a607c0 {
void FUN_142bbbf70();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a607c0()
{
    FUN_142936bcc(FUN_142bbbf70);
}
}   // namespace f4m_142a607c0

// @f4 0x142a607d0
namespace f4m_142a607d0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd128;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbbf80();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a607d0()
{
    FUN_141b41ca0(&DAT_1458cd128);
    return FUN_142936bcc(FUN_142bbbf80);
}
}   // namespace f4m_142a607d0

// @f4 0x142a607f0
namespace f4m_142a607f0 {
struct GlobalObject;
extern GlobalObject DAT_145a03200;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbbf90();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a607f0()
{
    FUN_141b41ca0(&DAT_145a03200);
    return FUN_142936bcc(FUN_142bbbf90);
}
}   // namespace f4m_142a607f0

// @f4 0x142a60810
namespace f4m_142a60810 {
struct GlobalObject;
extern GlobalObject DAT_1458cd120;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbbfa0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60810()
{
    FUN_141b41ca0(&DAT_1458cd120);
    return FUN_142936bcc(FUN_142bbbfa0);
}
}   // namespace f4m_142a60810

// @f4 0x142a60830
namespace f4m_142a60830 {
struct GlobalObject;
extern GlobalObject DAT_1458cd130;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbbfb0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60830()
{
    FUN_141b41ca0(&DAT_1458cd130);
    return FUN_142936bcc(FUN_142bbbfb0);
}
}   // namespace f4m_142a60830

// @f4 0x142a60850
namespace f4m_142a60850 {
struct GlobalObject;
extern GlobalObject DAT_1458cd168;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbbfc0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60850()
{
    FUN_141b41ca0(&DAT_1458cd168);
    return FUN_142936bcc(FUN_142bbbfc0);
}
}   // namespace f4m_142a60850

// @f4 0x142a60870
namespace f4m_142a60870 {
struct GlobalObject;
extern GlobalObject DAT_1458cd170;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbbfd0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60870()
{
    FUN_141b41ca0(&DAT_1458cd170);
    return FUN_142936bcc(FUN_142bbbfd0);
}
}   // namespace f4m_142a60870

// @f4 0x142a60890
namespace f4m_142a60890 {
struct GlobalObject;
extern GlobalObject DAT_1458cd138;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbbfe0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60890()
{
    FUN_141b41ca0(&DAT_1458cd138);
    return FUN_142936bcc(FUN_142bbbfe0);
}
}   // namespace f4m_142a60890

// @f4 0x142a608b0
namespace f4m_142a608b0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd140;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbbff0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a608b0()
{
    FUN_141b41ca0(&DAT_1458cd140);
    return FUN_142936bcc(FUN_142bbbff0);
}
}   // namespace f4m_142a608b0

// @f4 0x142a608d0
namespace f4m_142a608d0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd158;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc000();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a608d0()
{
    FUN_141b41ca0(&DAT_1458cd158);
    return FUN_142936bcc(FUN_142bbc000);
}
}   // namespace f4m_142a608d0

// @f4 0x142a608f0
namespace f4m_142a608f0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd160;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc010();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a608f0()
{
    FUN_141b41ca0(&DAT_1458cd160);
    return FUN_142936bcc(FUN_142bbc010);
}
}   // namespace f4m_142a608f0

// @f4 0x142a60910
namespace f4m_142a60910 {
struct GlobalObject;
extern GlobalObject DAT_1458cd148;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc020();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60910()
{
    FUN_141b41ca0(&DAT_1458cd148);
    return FUN_142936bcc(FUN_142bbc020);
}
}   // namespace f4m_142a60910

// @f4 0x142a60930
namespace f4m_142a60930 {
struct GlobalObject;
extern GlobalObject DAT_1458cd150;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc030();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60930()
{
    FUN_141b41ca0(&DAT_1458cd150);
    return FUN_142936bcc(FUN_142bbc030);
}
}   // namespace f4m_142a60930

// @f4 0x142a60950
namespace f4m_142a60950 {
struct GlobalObject;
extern GlobalObject DAT_145a03208;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc040();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60950()
{
    FUN_141b41ca0(&DAT_145a03208);
    return FUN_142936bcc(FUN_142bbc040);
}
}   // namespace f4m_142a60950

// @f4 0x142a60970
namespace f4m_142a60970 {
extern float DAT_145a05974;
extern float DAT_145a05970;

// Derives one global setting from another at startup.
void FUN_142a60970()
{
    DAT_145a05970 = DAT_145a05974 * 15.0f;
}
}   // namespace f4m_142a60970

// @f4 0x142a60990
namespace f4m_142a60990 {
extern float DAT_143741758;
extern float DAT_145a05974;

void FUN_142a60990()
{
    DAT_145a05974 = DAT_143741758;
}
}   // namespace f4m_142a60990

// @f4 0x142a609b0
namespace f4m_142a609b0 {
extern unsigned char DAT_145a05980[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a609b0()
{
	FUN_1414a5bf0(DAT_145a05980, 0);
}
}   // namespace f4m_142a609b0

// @f4 0x142a609c0
namespace f4m_142a609c0 {
extern float DAT_143741778;
extern float DAT_145a0597c;

// Derives one global setting from another at startup.
void FUN_142a609c0()
{
    DAT_145a0597c = 1.0f / DAT_143741778;
}
}   // namespace f4m_142a609c0

// @f4 0x142a609e0
namespace f4m_142a609e0 {
extern float DAT_145a05970;
extern float DAT_145a05990;

void FUN_142a609e0()
{
    DAT_145a05990 = DAT_145a05970;
}
}   // namespace f4m_142a609e0

// @f4 0x142a60a00
namespace f4m_142a60a00 {
extern float DAT_145a05970;
extern float DAT_145a05978;

void FUN_142a60a00()
{
    DAT_145a05978 = DAT_145a05970;
}
}   // namespace f4m_142a60a00

// @f4 0x142a60a20
namespace f4m_142a60a20 {
extern float DAT_145a05974;
extern float DAT_145a05988;

void FUN_142a60a20()
{
    DAT_145a05988 = DAT_145a05974;
}
}   // namespace f4m_142a60a20

// @f4 0x142a60a40
namespace f4m_142a60a40 {
extern float DAT_145a05974;
extern float DAT_145a0598c;

void FUN_142a60a40()
{
    DAT_145a0598c = DAT_145a05974;
}
}   // namespace f4m_142a60a40

// @f4 0x142a60a60
namespace f4m_142a60a60 {
extern int DAT_1458cd1b0;
extern unsigned char DAT_142c49c98[];
extern unsigned char DAT_143741770;
extern void* DAT_143741768;
extern void* DAT_1458cd1a8;
void* FUN_142936bcc(void (*)());
void FUN_142b519f0();

void* FUN_142a60a60()
{
    if ((DAT_1458cd1b0 & 1) == 0)
    {
        DAT_1458cd1b0 = DAT_1458cd1b0 | 1;
        DAT_1458cd1a8 = DAT_142c49c98;
        FUN_142936bcc(FUN_142b519f0);
    }
    DAT_143741770 = 1;
    DAT_143741768 = &DAT_1458cd1a8;
    return &DAT_1458cd1a8;
}
}   // namespace f4m_142a60a60

// @f4 0x142a60ab0
namespace f4m_142a60ab0 {
extern float DAT_145a0597c;
extern float DAT_145a059b0;
extern float DAT_145a059b4;
extern float DAT_145a059b8;

// Fills three global settings from one at startup.
void FUN_142a60ab0()
{
    DAT_145a059b0 = DAT_145a0597c;
    DAT_145a059b4 = DAT_145a0597c;
    DAT_145a059b8 = DAT_145a0597c;
}
}   // namespace f4m_142a60ab0

// @f4 0x142a60ae0
namespace f4m_142a60ae0 {
extern float DAT_143741778;
extern float DAT_145a059a0;
extern float DAT_145a059a4;
extern float DAT_145a059a8;

// Fills three global settings from one at startup.
void FUN_142a60ae0()
{
    DAT_145a059a0 = DAT_143741778;
    DAT_145a059a4 = DAT_143741778;
    DAT_145a059a8 = DAT_143741778;
}
}   // namespace f4m_142a60ae0

// @f4 0x142a60b10
namespace f4m_142a60b10 {
extern unsigned char DAT_1438cd038[];
void FUN_142bbc060();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a60b10() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bbc060);
}
}   // namespace f4m_142a60b10

// @f4 0x142a60b40
namespace f4m_142a60b40 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a60b40()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a60b40

// @f4 0x142a60b50
namespace f4m_142a60b50 {
void FUN_142bbc0c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a60b50()
{
    FUN_142936bcc(FUN_142bbc0c0);
}
}   // namespace f4m_142a60b50

// @f4 0x142a60b60
namespace f4m_142a60b60 {
void FUN_142bbc0d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a60b60()
{
    FUN_142936bcc(FUN_142bbc0d0);
}
}   // namespace f4m_142a60b60

// @f4 0x142a60b70
namespace f4m_142a60b70 {
void FUN_142bbc0e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a60b70()
{
    FUN_142936bcc(FUN_142bbc0e0);
}
}   // namespace f4m_142a60b70

// @f4 0x142a60b80
namespace f4m_142a60b80 {
void FUN_142bbc0f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a60b80()
{
    FUN_142936bcc(FUN_142bbc0f0);
}
}   // namespace f4m_142a60b80

// @f4 0x142a60b90
namespace f4m_142a60b90 {
struct GlobalObject;
extern GlobalObject DAT_1458cd128;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc100();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60b90()
{
    FUN_141b41ca0(&DAT_1458cd128);
    return FUN_142936bcc(FUN_142bbc100);
}
}   // namespace f4m_142a60b90

// @f4 0x142a60bb0
namespace f4m_142a60bb0 {
struct GlobalObject;
extern GlobalObject DAT_1458ceba0;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc110();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60bb0()
{
    FUN_141b41ca0(&DAT_1458ceba0);
    return FUN_142936bcc(FUN_142bbc110);
}
}   // namespace f4m_142a60bb0

// @f4 0x142a60bd0
namespace f4m_142a60bd0 {
struct GlobalObject;
extern GlobalObject DAT_145a03210;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc120();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60bd0()
{
    FUN_141b41ca0(&DAT_145a03210);
    return FUN_142936bcc(FUN_142bbc120);
}
}   // namespace f4m_142a60bd0

// @f4 0x142a60bf0
namespace f4m_142a60bf0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd120;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc130();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60bf0()
{
    FUN_141b41ca0(&DAT_1458cd120);
    return FUN_142936bcc(FUN_142bbc130);
}
}   // namespace f4m_142a60bf0

// @f4 0x142a60c10
namespace f4m_142a60c10 {
struct GlobalObject;
extern GlobalObject DAT_1458ceba8;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc140();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60c10()
{
    FUN_141b41ca0(&DAT_1458ceba8);
    return FUN_142936bcc(FUN_142bbc140);
}
}   // namespace f4m_142a60c10

// @f4 0x142a60c30
namespace f4m_142a60c30 {
struct GlobalObject;
extern GlobalObject DAT_1458cd130;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc150();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60c30()
{
    FUN_141b41ca0(&DAT_1458cd130);
    return FUN_142936bcc(FUN_142bbc150);
}
}   // namespace f4m_142a60c30

// @f4 0x142a60c50
namespace f4m_142a60c50 {
struct GlobalObject;
extern GlobalObject DAT_1458cd168;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc160();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60c50()
{
    FUN_141b41ca0(&DAT_1458cd168);
    return FUN_142936bcc(FUN_142bbc160);
}
}   // namespace f4m_142a60c50

// @f4 0x142a60c70
namespace f4m_142a60c70 {
struct GlobalObject;
extern GlobalObject DAT_1458cd170;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc170();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60c70()
{
    FUN_141b41ca0(&DAT_1458cd170);
    return FUN_142936bcc(FUN_142bbc170);
}
}   // namespace f4m_142a60c70

// @f4 0x142a60c90
namespace f4m_142a60c90 {
struct GlobalObject;
extern GlobalObject DAT_1458cd138;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc180();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60c90()
{
    FUN_141b41ca0(&DAT_1458cd138);
    return FUN_142936bcc(FUN_142bbc180);
}
}   // namespace f4m_142a60c90

// @f4 0x142a60cb0
namespace f4m_142a60cb0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd140;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc190();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60cb0()
{
    FUN_141b41ca0(&DAT_1458cd140);
    return FUN_142936bcc(FUN_142bbc190);
}
}   // namespace f4m_142a60cb0

// @f4 0x142a60cd0
namespace f4m_142a60cd0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd158;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc1a0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60cd0()
{
    FUN_141b41ca0(&DAT_1458cd158);
    return FUN_142936bcc(FUN_142bbc1a0);
}
}   // namespace f4m_142a60cd0

// @f4 0x142a60cf0
namespace f4m_142a60cf0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd160;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc1b0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60cf0()
{
    FUN_141b41ca0(&DAT_1458cd160);
    return FUN_142936bcc(FUN_142bbc1b0);
}
}   // namespace f4m_142a60cf0

// @f4 0x142a60d10
namespace f4m_142a60d10 {
struct GlobalObject;
extern GlobalObject DAT_1458cd148;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc1c0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60d10()
{
    FUN_141b41ca0(&DAT_1458cd148);
    return FUN_142936bcc(FUN_142bbc1c0);
}
}   // namespace f4m_142a60d10

// @f4 0x142a60d30
namespace f4m_142a60d30 {
struct GlobalObject;
extern GlobalObject DAT_1458cd150;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc1d0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60d30()
{
    FUN_141b41ca0(&DAT_1458cd150);
    return FUN_142936bcc(FUN_142bbc1d0);
}
}   // namespace f4m_142a60d30

// @f4 0x142a60d50
namespace f4m_142a60d50 {
struct GlobalObject;
extern GlobalObject DAT_145a03218;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc1e0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a60d50()
{
    FUN_141b41ca0(&DAT_145a03218);
    return FUN_142936bcc(FUN_142bbc1e0);
}
}   // namespace f4m_142a60d50

// @f4 0x142a60d70
namespace f4m_142a60d70 {
void FUN_142bbc1f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a60d70()
{
    FUN_142936bcc(FUN_142bbc1f0);
}
}   // namespace f4m_142a60d70

// @f4 0x142a60d80
namespace f4m_142a60d80 {
extern float DAT_145a059d4;
extern float DAT_145a059d0;

// Derives one global setting from another at startup.
void FUN_142a60d80()
{
    DAT_145a059d0 = DAT_145a059d4 * 15.0f;
}
}   // namespace f4m_142a60d80

// @f4 0x142a60da0
namespace f4m_142a60da0 {
extern float DAT_143741b34;
extern float DAT_145a059d4;

void FUN_142a60da0()
{
    DAT_145a059d4 = DAT_143741b34;
}
}   // namespace f4m_142a60da0

// @f4 0x142a60dc0
namespace f4m_142a60dc0 {
extern unsigned char DAT_145a059e0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a60dc0()
{
	FUN_1414a5bf0(DAT_145a059e0, 0);
}
}   // namespace f4m_142a60dc0

// @f4 0x142a60dd0
namespace f4m_142a60dd0 {
extern float DAT_143741b3c;
extern float DAT_145a059dc;

// Derives one global setting from another at startup.
void FUN_142a60dd0()
{
    DAT_145a059dc = 1.0f / DAT_143741b3c;
}
}   // namespace f4m_142a60dd0

// @f4 0x142a60df0
namespace f4m_142a60df0 {
extern float DAT_145a059d0;
extern float DAT_145a059f0;

void FUN_142a60df0()
{
    DAT_145a059f0 = DAT_145a059d0;
}
}   // namespace f4m_142a60df0

// @f4 0x142a60e10
namespace f4m_142a60e10 {
extern float DAT_145a059d0;
extern float DAT_145a059d8;

void FUN_142a60e10()
{
    DAT_145a059d8 = DAT_145a059d0;
}
}   // namespace f4m_142a60e10

// @f4 0x142a60e30
namespace f4m_142a60e30 {
extern float DAT_145a059d4;
extern float DAT_145a059e8;

void FUN_142a60e30()
{
    DAT_145a059e8 = DAT_145a059d4;
}
}   // namespace f4m_142a60e30

// @f4 0x142a60e50
namespace f4m_142a60e50 {
extern float DAT_145a059d4;
extern float DAT_145a059ec;

void FUN_142a60e50()
{
    DAT_145a059ec = DAT_145a059d4;
}
}   // namespace f4m_142a60e50

// @f4 0x142a60e70
namespace f4m_142a60e70 {
class BGSPackageDataBool;
class BGSPackageDataFloat;
class BGSPackageDataInt;
class BGSPackageDataLocation;
class BGSPackageDataRef;
class BGSPackageDataTargetSelector;
class IAITarget;
class IPackageDataAIWorldLocationHandle;

class PackageTypeInfo;
class IPackageDataTypeCheck {
public:
    virtual ~IPackageDataTypeCheck();
    virtual const PackageTypeInfo* GetInputType() const = 0;
    virtual const PackageTypeInfo* GetStorageType() const = 0;
};

template<class Input, class Storage>
class BGSPackageDataTypeCheck : public IPackageDataTypeCheck {
public:
    virtual const PackageTypeInfo* GetInputType() const;
    virtual const PackageTypeInfo* GetStorageType() const;
};

struct PackageParameter {
    const char* name;
    const IPackageDataTypeCheck* checker;
    bool required;
};

extern int FUN_142936bcc(void (*cleanup)());
extern PackageParameter DAT_143741b40[];

typedef BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataLocation> LocationTypeCheck;
extern LocationTypeCheck DAT_145a05130;
extern unsigned DAT_145a05138;
extern void FUN_142bb9860();

typedef BGSPackageDataTypeCheck<BGSPackageDataTargetSelector, BGSPackageDataTargetSelector> TargetSelectorTypeCheck;
extern TargetSelectorTypeCheck DAT_1458cea80;
extern unsigned DAT_1458cea88;
extern void FUN_142b51ba0();

typedef BGSPackageDataTypeCheck<IAITarget, BGSPackageDataRef> RefTypeCheck;
extern RefTypeCheck DAT_1458cd1a8;
extern unsigned DAT_1458cd1b0;
extern void FUN_142b519f0();

typedef BGSPackageDataTypeCheck<BGSPackageDataBool, BGSPackageDataBool> BoolTypeCheck;
extern BoolTypeCheck DAT_1458cd1b8;
extern unsigned DAT_1458cd1c0;
extern void FUN_142b519d0();

typedef BGSPackageDataTypeCheck<BGSPackageDataFloat, BGSPackageDataFloat> FloatTypeCheck;
extern FloatTypeCheck DAT_1458cd1c8;
extern unsigned DAT_1458cd1d0;
extern void FUN_142b519e0();

typedef BGSPackageDataTypeCheck<BGSPackageDataInt, BGSPackageDataInt> IntTypeCheck;
extern IntTypeCheck DAT_1458ceb08;
extern unsigned DAT_1458ceb10;
extern void FUN_142b51d60();

void FUN_142a60e70()
{
    if (!(DAT_145a05138 & 1)) {
        DAT_145a05138 |= 1;
        new (&DAT_145a05130) LocationTypeCheck;
        FUN_142936bcc(FUN_142bb9860);
    }
    DAT_143741b40[0].checker = &DAT_145a05130;
    DAT_143741b40[0].required = true;

    DAT_143741b40[1].name = "Spell";
    if (!(DAT_1458cea88 & 1)) {
        DAT_1458cea88 |= 1;
        new (&DAT_1458cea80) TargetSelectorTypeCheck;
        FUN_142936bcc(FUN_142b51ba0);
    }
    DAT_143741b40[1].checker = &DAT_1458cea80;
    DAT_143741b40[1].required = true;

    DAT_143741b40[2].name = "Target";
    if (!(DAT_1458cd1b0 & 1)) {
        DAT_1458cd1b0 |= 1;
        new (&DAT_1458cd1a8) RefTypeCheck;
        FUN_142936bcc(FUN_142b519f0);
    }
    DAT_143741b40[2].checker = &DAT_1458cd1a8;
    DAT_143741b40[2].required = true;

    DAT_143741b40[3].name = "HoldWhenBlocked";
    if (!(DAT_1458cd1c0 & 1)) {
        DAT_1458cd1c0 |= 1;
        new (&DAT_1458cd1b8) BoolTypeCheck;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_143741b40[3].checker = &DAT_1458cd1b8;
    DAT_143741b40[3].required = true;

    DAT_143741b40[4].name = "CastTimeMin";
    if (!(DAT_1458cd1d0 & 1)) {
        DAT_1458cd1d0 |= 1;
        new (&DAT_1458cd1c8) FloatTypeCheck;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_143741b40[4].checker = &DAT_1458cd1c8;
    DAT_143741b40[4].required = true;

    DAT_143741b40[5].name = "CastTimeMax";
    if (!(DAT_1458cd1d0 & 1)) {
        DAT_1458cd1d0 |= 1;
        new (&DAT_1458cd1c8) FloatTypeCheck;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_143741b40[5].checker = &DAT_1458cd1c8;
    DAT_143741b40[5].required = true;

    DAT_143741b40[6].name = "CooldownTimeMin";
    if (!(DAT_1458cd1d0 & 1)) {
        DAT_1458cd1d0 |= 1;
        new (&DAT_1458cd1c8) FloatTypeCheck;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_143741b40[6].checker = &DAT_1458cd1c8;
    DAT_143741b40[6].required = true;

    DAT_143741b40[7].name = "CooldownTimeMax";
    if (!(DAT_1458cd1d0 & 1)) {
        DAT_1458cd1d0 |= 1;
        new (&DAT_1458cd1c8) FloatTypeCheck;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_143741b40[7].checker = &DAT_1458cd1c8;
    DAT_143741b40[7].required = true;

    DAT_143741b40[8].name = "NumToCastMin";
    if (!(DAT_1458ceb10 & 1)) {
        DAT_1458ceb10 |= 1;
        new (&DAT_1458ceb08) IntTypeCheck;
        FUN_142936bcc(FUN_142b51d60);
    }
    DAT_143741b40[8].checker = &DAT_1458ceb08;
    DAT_143741b40[8].required = true;

    DAT_143741b40[9].name = "NumToCastMax";
    if (!(DAT_1458ceb10 & 1)) {
        DAT_1458ceb10 |= 1;
        new (&DAT_1458ceb08) IntTypeCheck;
        FUN_142936bcc(FUN_142b51d60);
    }
    DAT_143741b40[9].checker = &DAT_1458ceb08;
    DAT_143741b40[9].required = true;

    DAT_143741b40[10].name = "DualCast";
    if (!(DAT_1458cd1c0 & 1)) {
        DAT_1458cd1c0 |= 1;
        new (&DAT_1458cd1b8) BoolTypeCheck;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_143741b40[10].checker = &DAT_1458cd1b8;
    DAT_143741b40[10].required = false;
}
}   // namespace f4m_142a60e70
