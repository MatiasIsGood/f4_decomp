// src/f4staging/f4blk_142a60000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a66000
namespace f4m_142a66000 {
extern unsigned char DAT_145a07508[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a66000()
{
	FUN_1414a5bf0(DAT_145a07508, 0);
}
}   // namespace f4m_142a66000

// @f4 0x142a66010
namespace f4m_142a66010 {
extern int DAT_145a07540;
extern unsigned char DAT_145a07510[];
void FUN_140791aa0(void*, int);
void FUN_141b10470(void*, const char*, int, int);
void FUN_142936bcc(void (*)());
void FUN_142bbe390();

void FUN_142a66010()
{
    if (DAT_145a07540 == 0)
    {
        FUN_141b10470(&DAT_145a07540, "PathingRequestCover", 0, 0);
    }
    FUN_140791aa0(DAT_145a07510, DAT_145a07540);
    FUN_142936bcc(FUN_142bbe390);
}
}   // namespace f4m_142a66010

// @f4 0x142a66060
namespace f4m_142a66060 {
extern float DAT_143745f6c;
extern float DAT_145a07500;

// Derives one global setting from another at startup.
void FUN_142a66060()
{
    DAT_145a07500 = 1.0f / DAT_143745f6c;
}
}   // namespace f4m_142a66060

// @f4 0x142a66080
namespace f4m_142a66080 {
extern float DAT_145a07500;
extern float DAT_145a07530;
extern float DAT_145a07534;
extern float DAT_145a07538;

// Fills three global settings from one at startup.
void FUN_142a66080()
{
    DAT_145a07530 = DAT_145a07500;
    DAT_145a07534 = DAT_145a07500;
    DAT_145a07538 = DAT_145a07500;
}
}   // namespace f4m_142a66080

// @f4 0x142a660b0
namespace f4m_142a660b0 {
extern float DAT_143745f6c;
extern float DAT_145a07520;
extern float DAT_145a07524;
extern float DAT_145a07528;

// Fills three global settings from one at startup.
void FUN_142a660b0()
{
    DAT_145a07520 = DAT_143745f6c;
    DAT_145a07524 = DAT_143745f6c;
    DAT_145a07528 = DAT_143745f6c;
}
}   // namespace f4m_142a660b0

// @f4 0x142a660e0
namespace f4m_142a660e0 {
extern int DAT_145a07550;
extern unsigned char DAT_145a07548[];
void FUN_140792160(void*, int);
void FUN_141b10470(void*, const char*, int, int);
void FUN_142936bcc(void (*)());
void FUN_142bbe3a0();

void FUN_142a660e0()
{
    if (DAT_145a07550 == 0)
    {
        FUN_141b10470(&DAT_145a07550, "PathingRequestFlee", 0, 0);
    }
    FUN_140792160(DAT_145a07548, DAT_145a07550);
    FUN_142936bcc(FUN_142bbe3a0);
}
}   // namespace f4m_142a660e0

// @f4 0x142a66190
namespace f4m_142a66190 {
extern unsigned char DAT_145a07558[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a66190()
{
	FUN_1414a5bf0(DAT_145a07558, 0);
}
}   // namespace f4m_142a66190

// @f4 0x142a661a0
namespace f4m_142a661a0 {
extern int DAT_145a07568;
extern unsigned char DAT_145a07560[];
void FUN_140792c20(void*, int);
void FUN_141b10470(void*, const char*, int, int);
void FUN_142936bcc(void (*)());
void FUN_142bbe430();

void FUN_142a661a0()
{
    if (DAT_145a07568 == 0)
    {
        FUN_141b10470(&DAT_145a07568, "PathingRequestFly", 0, 0);
    }
    FUN_140792c20(DAT_145a07560, DAT_145a07568);
    FUN_142936bcc(FUN_142bbe430);
}
}   // namespace f4m_142a661a0

// @f4 0x142a66250
namespace f4m_142a66250 {
extern unsigned char DAT_145a07570[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a66250()
{
	FUN_1414a5bf0(DAT_145a07570, 0);
}
}   // namespace f4m_142a66250

// @f4 0x142a66260
namespace f4m_142a66260 {
extern int DAT_145a07580;
extern unsigned char DAT_145a07578[];
void FUN_140793930(void*, int);
void FUN_141b10470(void*, const char*, int, int);
void FUN_142936bcc(void (*)());
void FUN_142bbe4c0();

void FUN_142a66260()
{
    if (DAT_145a07580 == 0)
    {
        FUN_141b10470(&DAT_145a07580, "PathingRequestFlyAction", 0, 0);
    }
    FUN_140793930(DAT_145a07578, DAT_145a07580);
    FUN_142936bcc(FUN_142bbe4c0);
}
}   // namespace f4m_142a66260

// @f4 0x142a662b0
namespace f4m_142a662b0 {
extern int DAT_145a07590;
extern unsigned char DAT_145a07588[];
void FUN_140794320(void*, int);
void FUN_141b10470(void*, const char*, int, int);
void FUN_142936bcc(void (*)());
void FUN_142bbe4d0();

void FUN_142a662b0()
{
    if (DAT_145a07590 == 0)
    {
        FUN_141b10470(&DAT_145a07590, "PathingRequestFlyHover", 0, 0);
    }
    FUN_140794320(DAT_145a07588, DAT_145a07590);
    FUN_142936bcc(FUN_142bbe4d0);
}
}   // namespace f4m_142a662b0

// @f4 0x142a66360
namespace f4m_142a66360 {
extern unsigned char DAT_145a07598[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a66360()
{
	FUN_1414a5bf0(DAT_145a07598, 0);
}
}   // namespace f4m_142a66360

// @f4 0x142a66370
namespace f4m_142a66370 {
extern int DAT_145a075a8;
extern unsigned char DAT_145a075a0[];
void FUN_140795710(void*, int);
void FUN_141b10470(void*, const char*, int, int);
void FUN_142936bcc(void (*)());
void FUN_142bbe560();

void FUN_142a66370()
{
    if (DAT_145a075a8 == 0)
    {
        FUN_141b10470(&DAT_145a075a8, "PathingRequestFlyLand", 0, 0);
    }
    FUN_140795710(DAT_145a075a0, DAT_145a075a8);
    FUN_142936bcc(FUN_142bbe560);
}
}   // namespace f4m_142a66370

// @f4 0x142a663c0
namespace f4m_142a663c0 {
extern int DAT_145a075b8;
extern unsigned char DAT_145a075b0[];
void FUN_140795d50(void*, int);
void FUN_141b10470(void*, const char*, int, int);
void FUN_142936bcc(void (*)());
void FUN_142bbe570();

void FUN_142a663c0()
{
    if (DAT_145a075b8 == 0)
    {
        FUN_141b10470(&DAT_145a075b8, "PathingRequestFlyOrbit", 0, 0);
    }
    FUN_140795d50(DAT_145a075b0, DAT_145a075b8);
    FUN_142936bcc(FUN_142bbe570);
}
}   // namespace f4m_142a663c0

// @f4 0x142a66410
namespace f4m_142a66410 {
extern int DAT_145a075c8;
extern unsigned char DAT_145a075c0[];
void FUN_140796280(void*, int);
void FUN_141b10470(void*, const char*, int, int);
void FUN_142936bcc(void (*)());
void FUN_142bbe580();

void FUN_142a66410()
{
    if (DAT_145a075c8 == 0)
    {
        FUN_141b10470(&DAT_145a075c8, "PathingRequestFlyTakeOff", 0, 0);
    }
    FUN_140796280(DAT_145a075c0, DAT_145a075c8);
    FUN_142936bcc(FUN_142bbe580);
}
}   // namespace f4m_142a66410

// @f4 0x142a66460
namespace f4m_142a66460 {
extern int DAT_145a075d8;
extern unsigned char DAT_145a075d0[];
void FUN_1407968c0(void*, int);
void FUN_141b10470(void*, const char*, int, int);
void FUN_142936bcc(void (*)());
void FUN_142bbe590();

void FUN_142a66460()
{
    if (DAT_145a075d8 == 0)
    {
        FUN_141b10470(&DAT_145a075d8, "PathingRequestHide", 0, 0);
    }
    FUN_1407968c0(DAT_145a075d0, DAT_145a075d8);
    FUN_142936bcc(FUN_142bbe590);
}
}   // namespace f4m_142a66460

// @f4 0x142a664b0
namespace f4m_142a664b0 {
extern int DAT_145a075e8;
extern unsigned char DAT_145a075e0[];
void FUN_140797270(void*, int);
void FUN_141b10470(void*, const char*, int, int);
void FUN_142936bcc(void (*)());
void FUN_142bbe5a0();

void FUN_142a664b0()
{
    if (DAT_145a075e8 == 0)
    {
        FUN_141b10470(&DAT_145a075e8, "PathingRequestLOS", 0, 0);
    }
    FUN_140797270(DAT_145a075e0, DAT_145a075e8);
    FUN_142936bcc(FUN_142bbe5a0);
}
}   // namespace f4m_142a664b0

// @f4 0x142a66500
namespace f4m_142a66500 {
extern int DAT_145a075f8;
extern unsigned char DAT_145a075f0[];
void FUN_140797cb0(void*, int);
void FUN_141b10470(void*, const char*, int, int);
void FUN_142936bcc(void (*)());
void FUN_142bbe5b0();

void FUN_142a66500()
{
    if (DAT_145a075f8 == 0)
    {
        FUN_141b10470(&DAT_145a075f8, "PathingRequestOptimalLocation", 0, 0);
    }
    FUN_140797cb0(DAT_145a075f0, DAT_145a075f8);
    FUN_142936bcc(FUN_142bbe5b0);
}
}   // namespace f4m_142a66500

// @f4 0x142a66550
namespace f4m_142a66550 {
extern int DAT_145a07608;
extern unsigned char DAT_145a07600[];
void FUN_140798260(void*, int);
void FUN_141b10470(void*, const char*, int, int);
void FUN_142936bcc(void (*)());
void FUN_142bbe5c0();

void FUN_142a66550()
{
    if (DAT_145a07608 == 0)
    {
        FUN_141b10470(&DAT_145a07608, "PathingRequestRotate", 0, 0);
    }
    FUN_140798260(DAT_145a07600, DAT_145a07608);
    FUN_142936bcc(FUN_142bbe5c0);
}
}   // namespace f4m_142a66550

// @f4 0x142a665a0
namespace f4m_142a665a0 {
extern int DAT_145a07618;
extern unsigned char DAT_145a07610[];
void FUN_140798830(void*, int);
void FUN_141b10470(void*, const char*, int, int);
void FUN_142936bcc(void (*)());
void FUN_142bbe5d0();

void FUN_142a665a0()
{
    if (DAT_145a07618 == 0)
    {
        FUN_141b10470(&DAT_145a07618, "PathingRequestSafeStraightLine", 0, 0);
    }
    FUN_140798830(DAT_145a07610, DAT_145a07618);
    FUN_142936bcc(FUN_142bbe5d0);
}
}   // namespace f4m_142a665a0

// @f4 0x142a665f0
namespace f4m_142a665f0 {
extern int DAT_145a07628;
extern unsigned char DAT_145a07620[];
void FUN_140798d30(void*, int);
void FUN_141b10470(void*, const char*, int, int);
void FUN_142936bcc(void (*)());
void FUN_142bbe5e0();

void FUN_142a665f0()
{
    if (DAT_145a07628 == 0)
    {
        FUN_141b10470(&DAT_145a07628, "PathingRequestStopMoving", 0, 0);
    }
    FUN_140798d30(DAT_145a07620, DAT_145a07628);
    FUN_142936bcc(FUN_142bbe5e0);
}
}   // namespace f4m_142a665f0

// @f4 0x142a66640
namespace f4m_142a66640 {
extern float DAT_145a07630;
extern float DAT_145a0763c;

// Derives one global setting from another at startup.
void FUN_142a66640()
{
    DAT_145a0763c = DAT_145a07630 * 15.0f;
}
}   // namespace f4m_142a66640

// @f4 0x142a66660
namespace f4m_142a66660 {
extern float DAT_143747fa4;
extern float DAT_145a07630;

void FUN_142a66660()
{
    DAT_145a07630 = DAT_143747fa4;
}
}   // namespace f4m_142a66660

// @f4 0x142a66680
namespace f4m_142a66680 {
extern "C" {
int FUN_14078e840();
void FUN_140799210(void* factory, int typeId);
int FUN_142936bcc(void* obj);
extern char DAT_145a07648[];
extern char DAT_142bbe5f0[];
}

int FUN_142a66680() {
    int typeId = FUN_14078e840();
    FUN_140799210(DAT_145a07648, typeId);
    return FUN_142936bcc(DAT_142bbe5f0);
}
}   // namespace f4m_142a66680

// @f4 0x142a666b0
namespace f4m_142a666b0 {
extern float DAT_145a0763c;
extern float DAT_145a07640;

void FUN_142a666b0()
{
    DAT_145a07640 = DAT_145a0763c;
}
}   // namespace f4m_142a666b0

// @f4 0x142a666d0
namespace f4m_142a666d0 {
extern float DAT_145a07630;
extern float DAT_145a07634;

void FUN_142a666d0()
{
    DAT_145a07634 = DAT_145a07630;
}
}   // namespace f4m_142a666d0

// @f4 0x142a666f0
namespace f4m_142a666f0 {
extern float DAT_145a07630;
extern float DAT_145a07638;

void FUN_142a666f0()
{
    DAT_145a07638 = DAT_145a07630;
}
}   // namespace f4m_142a666f0

// @f4 0x142a66710
namespace f4m_142a66710 {
extern float DAT_145a07650;
extern float DAT_145a0765c;

// Derives one global setting from another at startup.
void FUN_142a66710()
{
    DAT_145a0765c = DAT_145a07650 * 15.0f;
}
}   // namespace f4m_142a66710

// @f4 0x142a66730
namespace f4m_142a66730 {
extern float DAT_1437480a4;
extern float DAT_145a07650;

void FUN_142a66730()
{
    DAT_145a07650 = DAT_1437480a4;
}
}   // namespace f4m_142a66730

// @f4 0x142a66750
namespace f4m_142a66750 {
// Static registration of the pathing request builder factory: it asks for the
// class id of PathingRequest, builds the registrar object, and hands the
// registrar's teardown to the runtime's exit table.
uint32_t FUN_14077b640();
void FUN_140799ab0(void* registrar, uint32_t classID);
int FUN_142936bcc(void* teardown);

extern unsigned char DAT_145a07668[];
extern unsigned char DAT_142bbe600[];

// src: reasoned name (dynamic initializer of the AutoRegisterPathBuilderFactory
// object for PathingRequest; RTTI names the registered builder class)
int RegisterPathingRequestBuilderFactory()
{
    uint32_t classID = FUN_14077b640();
    FUN_140799ab0(DAT_145a07668, classID);
    return FUN_142936bcc(DAT_142bbe600);
}
}   // namespace f4m_142a66750

// @f4 0x142a66780
namespace f4m_142a66780 {
extern char DAT_145a07678;
int FUN_140798180();
void FUN_140799b70(void* apThis, int aiValue);
void FUN_142bbe610();
int FUN_142936bcc(void (*apFunc)());

void FUN_142a66780()
{
	FUN_140799b70(&DAT_145a07678, FUN_140798180());
	FUN_142936bcc(FUN_142bbe610);
}
}   // namespace f4m_142a66780

// @f4 0x142a667b0
namespace f4m_142a667b0 {
extern char DAT_145a07670;
int FUN_140798c50();
void FUN_140799c30(void* apThis, int aiValue);
void FUN_142bbe620();
int FUN_142936bcc(void (*apFunc)());

void FUN_142a667b0()
{
	FUN_140799c30(&DAT_145a07670, FUN_140798c50());
	FUN_142936bcc(FUN_142bbe620);
}
}   // namespace f4m_142a667b0

// @f4 0x142a667e0
namespace f4m_142a667e0 {
extern float DAT_145a0765c;
extern float DAT_145a07660;

void FUN_142a667e0()
{
    DAT_145a07660 = DAT_145a0765c;
}
}   // namespace f4m_142a667e0

// @f4 0x142a66800
namespace f4m_142a66800 {
extern float DAT_145a07650;
extern float DAT_145a07654;

void FUN_142a66800()
{
    DAT_145a07654 = DAT_145a07650;
}
}   // namespace f4m_142a66800

// @f4 0x142a66820
namespace f4m_142a66820 {
extern float DAT_145a07650;
extern float DAT_145a07658;

void FUN_142a66820()
{
    DAT_145a07658 = DAT_145a07650;
}
}   // namespace f4m_142a66820

// @f4 0x142a66840
namespace f4m_142a66840 {
void FUN_142bbe630();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a66840()
{
    FUN_142936bcc(FUN_142bbe630);
}
}   // namespace f4m_142a66840

// @f4 0x142a66850
namespace f4m_142a66850 {
void FUN_142bbe640();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a66850()
{
    FUN_142936bcc(FUN_142bbe640);
}
}   // namespace f4m_142a66850

// @f4 0x142a66860
namespace f4m_142a66860 {
extern float DAT_145a07680;
extern float DAT_145a0768c;

// Derives one global setting from another at startup.
void FUN_142a66860()
{
    DAT_145a0768c = DAT_145a07680 * 15.0f;
}
}   // namespace f4m_142a66860

// @f4 0x142a66880
namespace f4m_142a66880 {
extern float DAT_14374831c;
extern float DAT_145a07680;

void FUN_142a66880()
{
    DAT_145a07680 = DAT_14374831c;
}
}   // namespace f4m_142a66880

// @f4 0x142a668a0
namespace f4m_142a668a0 {
extern char DAT_145a07698;
int FUN_140792010();
void FUN_14079b090(void* apThis, int aiValue);
void FUN_142bbe650();
int FUN_142936bcc(void (*apFunc)());

void FUN_142a668a0()
{
	FUN_14079b090(&DAT_145a07698, FUN_140792010());
	FUN_142936bcc(FUN_142bbe650);
}
}   // namespace f4m_142a668a0

// @f4 0x142a668d0
namespace f4m_142a668d0 {
extern float DAT_145a0768c;
extern float DAT_145a07690;

void FUN_142a668d0()
{
    DAT_145a07690 = DAT_145a0768c;
}
}   // namespace f4m_142a668d0

// @f4 0x142a668f0
namespace f4m_142a668f0 {
extern float DAT_145a07680;
extern float DAT_145a07684;

void FUN_142a668f0()
{
    DAT_145a07684 = DAT_145a07680;
}
}   // namespace f4m_142a668f0

// @f4 0x142a66910
namespace f4m_142a66910 {
extern float DAT_145a07680;
extern float DAT_145a07688;

void FUN_142a66910()
{
    DAT_145a07688 = DAT_145a07680;
}
}   // namespace f4m_142a66910

// @f4 0x142a66930
namespace f4m_142a66930 {
extern unsigned char DAT_1438cd038[];
void FUN_142bbe660();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a66930() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bbe660);
}
}   // namespace f4m_142a66930

// @f4 0x142a66960
namespace f4m_142a66960 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a66960()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a66960

// @f4 0x142a66970
namespace f4m_142a66970 {
void FUN_142bbe6c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a66970()
{
    FUN_142936bcc(FUN_142bbe6c0);
}
}   // namespace f4m_142a66970

// @f4 0x142a66980
namespace f4m_142a66980 {
void FUN_142bbe6d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a66980()
{
    FUN_142936bcc(FUN_142bbe6d0);
}
}   // namespace f4m_142a66980

// @f4 0x142a66990
namespace f4m_142a66990 {
void FUN_142bbe6e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a66990()
{
    FUN_142936bcc(FUN_142bbe6e0);
}
}   // namespace f4m_142a66990

// @f4 0x142a669a0
namespace f4m_142a669a0 {
void FUN_142bbe6f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a669a0()
{
    FUN_142936bcc(FUN_142bbe6f0);
}
}   // namespace f4m_142a669a0

// @f4 0x142a669b0
namespace f4m_142a669b0 {
extern float DAT_145a076a0;
extern float DAT_145a076ac;

// Derives one global setting from another at startup.
void FUN_142a669b0()
{
    DAT_145a076ac = DAT_145a076a0 * 15.0f;
}
}   // namespace f4m_142a669b0

// @f4 0x142a669d0
namespace f4m_142a669d0 {
extern float DAT_14374841c;
extern float DAT_145a076a0;

void FUN_142a669d0()
{
    DAT_145a076a0 = DAT_14374841c;
}
}   // namespace f4m_142a669d0

// @f4 0x142a669f0
namespace f4m_142a669f0 {
extern float DAT_145a076a0;
extern float DAT_145a076cc;

// Derives one global setting from another at startup.
void FUN_142a669f0()
{
    DAT_145a076cc = DAT_145a076a0 * 360.0f;
}
}   // namespace f4m_142a669f0

// @f4 0x142a66a10
namespace f4m_142a66a10 {
extern float DAT_145a076a0;
extern float DAT_145a076c4;

// Derives one global setting from another at startup.
void FUN_142a66a10()
{
    DAT_145a076c4 = DAT_145a076a0 * 90.0f;
}
}   // namespace f4m_142a66a10

// @f4 0x142a66a30
namespace f4m_142a66a30 {
extern unsigned char DAT_145a076b8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a66a30()
{
	FUN_1414a5bf0(DAT_145a076b8, 0);
}
}   // namespace f4m_142a66a30

// @f4 0x142a66a40
namespace f4m_142a66a40 {

extern unsigned char DAT_145a076d8[];

uint32_t FUN_1407932a0();
void FUN_1407a28f0(void*, uint32_t);
void FUN_142936bcc(void (*)());
void FUN_142bbe700();

void FUN_142a66a40()
{
    FUN_1407a28f0(DAT_145a076d8, FUN_1407932a0());
    FUN_142936bcc(FUN_142bbe700);
}
}   // namespace f4m_142a66a40

// @f4 0x142a66a70
namespace f4m_142a66a70 {
extern char DAT_145a076e0;
int FUN_140793e60();
void FUN_1407a29b0(void* apThis, int aiValue);
void FUN_142bbe710();
int FUN_142936bcc(void (*apFunc)());

void FUN_142a66a70()
{
	FUN_1407a29b0(&DAT_145a076e0, FUN_140793e60());
	FUN_142936bcc(FUN_142bbe710);
}
}   // namespace f4m_142a66a70

// @f4 0x142a66aa0
namespace f4m_142a66aa0 {
extern char DAT_145a076f0;
int FUN_140795140();
void FUN_1407a2a70(void* apThis, int aiValue);
void FUN_142bbe720();
int FUN_142936bcc(void (*apFunc)());

void FUN_142a66aa0()
{
	FUN_1407a2a70(&DAT_145a076f0, FUN_140795140());
	FUN_142936bcc(FUN_142bbe720);
}
}   // namespace f4m_142a66aa0

// @f4 0x142a66ad0
namespace f4m_142a66ad0 {
extern char DAT_145a076e8;
int FUN_140795bd0();
void FUN_1407a2b30(void* apThis, int aiValue);
void FUN_142bbe730();
int FUN_142936bcc(void (*apFunc)());

void FUN_142a66ad0()
{
	FUN_1407a2b30(&DAT_145a076e8, FUN_140795bd0());
	FUN_142936bcc(FUN_142bbe730);
}
}   // namespace f4m_142a66ad0

// @f4 0x142a66b00
namespace f4m_142a66b00 {
extern char DAT_145a076d0;
int FUN_1407926c0();
void FUN_1407a2830(void* apThis, int aiValue);
void FUN_142bbe740();
int FUN_142936bcc(void (*apFunc)());

void FUN_142a66b00()
{
	FUN_1407a2830(&DAT_145a076d0, FUN_1407926c0());
	FUN_142936bcc(FUN_142bbe740);
}
}   // namespace f4m_142a66b00

// @f4 0x142a66b30
namespace f4m_142a66b30 {
extern char DAT_145a076f8;
int FUN_140796180();
void FUN_1407a2bf0(void* apThis, int aiValue);
void FUN_142bbe750();
int FUN_142936bcc(void (*apFunc)());

void FUN_142a66b30()
{
	FUN_1407a2bf0(&DAT_145a076f8, FUN_140796180());
	FUN_142936bcc(FUN_142bbe750);
}
}   // namespace f4m_142a66b30

// @f4 0x142a66b60
namespace f4m_142a66b60 {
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
extern Setting DAT_143748470;   // INISetting "bFlightFavorXYCorrectionOnPathFailure:Pathfinding"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bbe760();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bFlightFavorXYCorrectionOnPathFailure:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bFlightFavorXYCorrectionOnPathFailure:Pathfinding" (the key of the setting at DAT_143748470)
void InitINISetting_bFlightFavorXYCorrectionOnPathFailure_Pathfinding()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143748470);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bbe760);
}
}   // namespace f4m_142a66b60

// @f4 0x142a66bc0
namespace f4m_142a66bc0 {
extern float DAT_143748450;
extern float DAT_145a076b4;

// Derives one global setting from another at startup.
void FUN_142a66bc0()
{
    DAT_145a076b4 = 1.0f / DAT_143748450;
}
}   // namespace f4m_142a66bc0

// @f4 0x142a66c50
namespace f4m_142a66c50 {
extern float DAT_145a076c4;
extern float DAT_145a076c8;

void FUN_142a66c50()
{
    DAT_145a076c8 = DAT_145a076c4;
}
}   // namespace f4m_142a66c50

// @f4 0x142a66c70
namespace f4m_142a66c70 {
extern float DAT_145a076ac;
extern float DAT_145a076b0;

void FUN_142a66c70()
{
    DAT_145a076b0 = DAT_145a076ac;
}
}   // namespace f4m_142a66c70

// @f4 0x142a66c90
namespace f4m_142a66c90 {
extern float DAT_145a076ac;
extern float DAT_145a076c0;

void FUN_142a66c90()
{
    DAT_145a076c0 = DAT_145a076ac;
}
}   // namespace f4m_142a66c90

// @f4 0x142a66cb0
namespace f4m_142a66cb0 {
extern float DAT_145a076a0;
extern float DAT_145a076a4;

void FUN_142a66cb0()
{
    DAT_145a076a4 = DAT_145a076a0;
}
}   // namespace f4m_142a66cb0

// @f4 0x142a66cd0
namespace f4m_142a66cd0 {
extern float DAT_145a076a0;
extern float DAT_145a076a8;

void FUN_142a66cd0()
{
    DAT_145a076a8 = DAT_145a076a0;
}
}   // namespace f4m_142a66cd0

// @f4 0x142a66cf0
namespace f4m_142a66cf0 {
extern float DAT_145a076b4;
extern float DAT_145a07710;
extern float DAT_145a07714;
extern float DAT_145a07718;

// Fills three global settings from one at startup.
void FUN_142a66cf0()
{
    DAT_145a07710 = DAT_145a076b4;
    DAT_145a07714 = DAT_145a076b4;
    DAT_145a07718 = DAT_145a076b4;
}
}   // namespace f4m_142a66cf0

// @f4 0x142a66d20
namespace f4m_142a66d20 {
extern float DAT_143748450;
extern float DAT_145a07700;
extern float DAT_145a07704;
extern float DAT_145a07708;

// Fills three global settings from one at startup.
void FUN_142a66d20()
{
    DAT_145a07700 = DAT_143748450;
    DAT_145a07704 = DAT_143748450;
    DAT_145a07708 = DAT_143748450;
}
}   // namespace f4m_142a66d20

// @f4 0x142a66d50
namespace f4m_142a66d50 {
extern float DAT_145a07720;
extern float DAT_145a0772c;

// Derives one global setting from another at startup.
void FUN_142a66d50()
{
    DAT_145a0772c = DAT_145a07720 * 15.0f;
}
}   // namespace f4m_142a66d50

// @f4 0x142a66d70
namespace f4m_142a66d70 {
extern float DAT_14374893c;
extern float DAT_145a07720;

void FUN_142a66d70()
{
    DAT_145a07720 = DAT_14374893c;
}
}   // namespace f4m_142a66d70

// @f4 0x142a66d90
namespace f4m_142a66d90 {
extern char DAT_145a07738;
int FUN_140796750();
void FUN_1407a4cd0(void* apThis, int aiValue);
void FUN_142bbe7e0();
int FUN_142936bcc(void (*apFunc)());

void FUN_142a66d90()
{
	FUN_1407a4cd0(&DAT_145a07738, FUN_140796750());
	FUN_142936bcc(FUN_142bbe7e0);
}
}   // namespace f4m_142a66d90

// @f4 0x142a66dc0
namespace f4m_142a66dc0 {
extern float DAT_145a0772c;
extern float DAT_145a07730;

void FUN_142a66dc0()
{
    DAT_145a07730 = DAT_145a0772c;
}
}   // namespace f4m_142a66dc0

// @f4 0x142a66de0
namespace f4m_142a66de0 {
extern float DAT_145a07720;
extern float DAT_145a07724;

void FUN_142a66de0()
{
    DAT_145a07724 = DAT_145a07720;
}
}   // namespace f4m_142a66de0

// @f4 0x142a66e00
namespace f4m_142a66e00 {
extern float DAT_145a07720;
extern float DAT_145a07728;

void FUN_142a66e00()
{
    DAT_145a07728 = DAT_145a07720;
}
}   // namespace f4m_142a66e00

// @f4 0x142a66e20
namespace f4m_142a66e20 {
extern float DAT_145a07740;
extern float DAT_145a0774c;

// Derives one global setting from another at startup.
void FUN_142a66e20()
{
    DAT_145a0774c = DAT_145a07740 * 15.0f;
}
}   // namespace f4m_142a66e20

// @f4 0x142a66e40
namespace f4m_142a66e40 {
extern float DAT_143748a3c;
extern float DAT_145a07740;

void FUN_142a66e40()
{
    DAT_145a07740 = DAT_143748a3c;
}
}   // namespace f4m_142a66e40

// @f4 0x142a66e60
namespace f4m_142a66e60 {
extern char DAT_145a07758;
int FUN_140796ef0();
void FUN_1407a5650(void* apThis, int aiValue);
void FUN_142bbe7f0();
int FUN_142936bcc(void (*apFunc)());

void FUN_142a66e60()
{
	FUN_1407a5650(&DAT_145a07758, FUN_140796ef0());
	FUN_142936bcc(FUN_142bbe7f0);
}
}   // namespace f4m_142a66e60

// @f4 0x142a66e90
namespace f4m_142a66e90 {
extern float DAT_145a0774c;
extern float DAT_145a07750;

void FUN_142a66e90()
{
    DAT_145a07750 = DAT_145a0774c;
}
}   // namespace f4m_142a66e90

// @f4 0x142a66eb0
namespace f4m_142a66eb0 {
extern float DAT_145a07740;
extern float DAT_145a07744;

void FUN_142a66eb0()
{
    DAT_145a07744 = DAT_145a07740;
}
}   // namespace f4m_142a66eb0

// @f4 0x142a66ed0
namespace f4m_142a66ed0 {
extern float DAT_145a07740;
extern float DAT_145a07748;

void FUN_142a66ed0()
{
    DAT_145a07748 = DAT_145a07740;
}
}   // namespace f4m_142a66ed0

// @f4 0x142a66ef0
namespace f4m_142a66ef0 {
extern float DAT_145a07760;
extern float DAT_145a0776c;

// Derives one global setting from another at startup.
void FUN_142a66ef0()
{
    DAT_145a0776c = DAT_145a07760 * 15.0f;
}
}   // namespace f4m_142a66ef0

// @f4 0x142a66f10
namespace f4m_142a66f10 {
extern float DAT_143748b2c;
extern float DAT_145a07760;

void FUN_142a66f10()
{
    DAT_145a07760 = DAT_143748b2c;
}
}   // namespace f4m_142a66f10

// @f4 0x142a66f30
namespace f4m_142a66f30 {
extern char DAT_145a07778;
int FUN_140797b00();
void FUN_1407a6390(void* apThis, int aiValue);
void FUN_142bbe800();
int FUN_142936bcc(void (*apFunc)());

void FUN_142a66f30()
{
	FUN_1407a6390(&DAT_145a07778, FUN_140797b00());
	FUN_142936bcc(FUN_142bbe800);
}
}   // namespace f4m_142a66f30

// @f4 0x142a66f60
namespace f4m_142a66f60 {
extern float DAT_145a0776c;
extern float DAT_145a07770;

void FUN_142a66f60()
{
    DAT_145a07770 = DAT_145a0776c;
}
}   // namespace f4m_142a66f60

// @f4 0x142a66f80
namespace f4m_142a66f80 {
extern float DAT_145a07760;
extern float DAT_145a07764;

void FUN_142a66f80()
{
    DAT_145a07764 = DAT_145a07760;
}
}   // namespace f4m_142a66f80

// @f4 0x142a66fa0
namespace f4m_142a66fa0 {
extern float DAT_145a07760;
extern float DAT_145a07768;

void FUN_142a66fa0()
{
    DAT_145a07768 = DAT_145a07760;
}
}   // namespace f4m_142a66fa0

// @f4 0x142a66fc0
namespace f4m_142a66fc0 {
extern float DAT_145a07780;
extern float DAT_145a0778c;

// Derives one global setting from another at startup.
void FUN_142a66fc0()
{
    DAT_145a0778c = DAT_145a07780 * 15.0f;
}
}   // namespace f4m_142a66fc0

// @f4 0x142a66fe0
namespace f4m_142a66fe0 {
extern float DAT_143748c64;
extern float DAT_145a07780;

void FUN_142a66fe0()
{
    DAT_145a07780 = DAT_143748c64;
}
}   // namespace f4m_142a66fe0
