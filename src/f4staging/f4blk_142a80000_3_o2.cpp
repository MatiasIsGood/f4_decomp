// src/f4staging/f4blk_142a80000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a83040
namespace f4m_142a83040 {
extern float DAT_145a670cc;
extern float DAT_145a670d0;

void FUN_142a83040()
{
    DAT_145a670d0 = DAT_145a670cc;
}
}   // namespace f4m_142a83040

// @f4 0x142a83060
namespace f4m_142a83060 {
extern float DAT_145a670cc;
extern float DAT_145a670d8;

void FUN_142a83060()
{
    DAT_145a670d8 = DAT_145a670cc;
}
}   // namespace f4m_142a83060

// @f4 0x142a83080
namespace f4m_142a83080 {
extern float DAT_145a670c0;
extern float DAT_145a670c4;

void FUN_142a83080()
{
    DAT_145a670c4 = DAT_145a670c0;
}
}   // namespace f4m_142a83080

// @f4 0x142a830a0
namespace f4m_142a830a0 {
extern float DAT_145a670c0;
extern float DAT_145a670c8;

void FUN_142a830a0()
{
    DAT_145a670c8 = DAT_145a670c0;
}
}   // namespace f4m_142a830a0

// @f4 0x142a832d0
namespace f4m_142a832d0 {
class BSFixedString;

extern BSFixedString DAT_145a670e0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bcbe50();

// src: The initializer's string literal supplies the name.
void InitializeContainer3DFixedString()
{
    FUN_141b41d40(&DAT_145a670e0, "Container3D");
    FUN_142936bcc(FUN_142bcbe50);
}
}   // namespace f4m_142a832d0

// @f4 0x142a83300
namespace f4m_142a83300 {
extern float DAT_145a670d4;
extern float DAT_145a67110;
extern float DAT_145a67114;
extern float DAT_145a67118;

// Fills three global settings from one at startup.
void FUN_142a83300()
{
    DAT_145a67110 = DAT_145a670d4;
    DAT_145a67114 = DAT_145a670d4;
    DAT_145a67118 = DAT_145a670d4;
}
}   // namespace f4m_142a83300

// @f4 0x142a83330
namespace f4m_142a83330 {
extern float DAT_14377d2b4;
extern float DAT_145a67100;
extern float DAT_145a67104;
extern float DAT_145a67108;

// Fills three global settings from one at startup.
void FUN_142a83330()
{
    DAT_145a67100 = DAT_14377d2b4;
    DAT_145a67104 = DAT_14377d2b4;
    DAT_145a67108 = DAT_14377d2b4;
}
}   // namespace f4m_142a83330

// @f4 0x142a83360
namespace f4m_142a83360 {
extern unsigned char DAT_1438cd038[];
void FUN_142bcbe60();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a83360() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bcbe60);
}
}   // namespace f4m_142a83360

// @f4 0x142a83390
namespace f4m_142a83390 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a83390()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a83390

// @f4 0x142a833a0
namespace f4m_142a833a0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a833a0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a833a0

// @f4 0x142a833f0
namespace f4m_142a833f0 {
void FUN_142936bcc(void (*)());
void FUN_142bcbec0();

void FUN_142a833f0()
{
    FUN_142936bcc(FUN_142bcbec0);
}
}   // namespace f4m_142a833f0

// @f4 0x142a83400
namespace f4m_142a83400 {
void FUN_142936bcc(void (*)());
void FUN_142bcbed0();

void FUN_142a83400()
{
    FUN_142936bcc(FUN_142bcbed0);
}
}   // namespace f4m_142a83400

// @f4 0x142a83410
namespace f4m_142a83410 {
void FUN_142936bcc(void (*)());
void FUN_142bcbee0();

void FUN_142a83410()
{
    FUN_142936bcc(FUN_142bcbee0);
}
}   // namespace f4m_142a83410

// @f4 0x142a83420
namespace f4m_142a83420 {
void FUN_142936bcc(void (*)());
void FUN_142bcbef0();

void FUN_142a83420()
{
    FUN_142936bcc(FUN_142bcbef0);
}
}   // namespace f4m_142a83420

// @f4 0x142a83430
namespace f4m_142a83430 {
void FUN_142936bcc(void (*)());
void FUN_142bcbf00();

void FUN_142a83430()
{
    FUN_142936bcc(FUN_142bcbf00);
}
}   // namespace f4m_142a83430

// @f4 0x142a83440
namespace f4m_142a83440 {
extern float DAT_145a67138;
extern float DAT_145a67144;

// Derives one global setting from another at startup.
void FUN_142a83440()
{
    DAT_145a67144 = DAT_145a67138 * 15.0f;
}
}   // namespace f4m_142a83440

// @f4 0x142a83460
namespace f4m_142a83460 {
extern float DAT_14377d424;
extern float DAT_145a67138;

void FUN_142a83460()
{
    DAT_145a67138 = DAT_14377d424;
}
}   // namespace f4m_142a83460

// @f4 0x142a83480
namespace f4m_142a83480 {
extern unsigned char DAT_145a67130[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a83480()
{
	FUN_1414a5bf0(DAT_145a67130, 0);
}
}   // namespace f4m_142a83480

// @f4 0x142a83490
namespace f4m_142a83490 {
extern float DAT_14377d458;
extern float DAT_145a6714c;

// Derives one global setting from another at startup.
void FUN_142a83490()
{
    DAT_145a6714c = 1.0f / DAT_14377d458;
}
}   // namespace f4m_142a83490

// @f4 0x142a834b0
namespace f4m_142a834b0 {
extern float DAT_145a67144;
extern float DAT_145a67148;

void FUN_142a834b0()
{
    DAT_145a67148 = DAT_145a67144;
}
}   // namespace f4m_142a834b0

// @f4 0x142a834d0
namespace f4m_142a834d0 {
extern float DAT_145a67138;
extern float DAT_145a6713c;

void FUN_142a834d0()
{
    DAT_145a6713c = DAT_145a67138;
}
}   // namespace f4m_142a834d0

// @f4 0x142a834f0
namespace f4m_142a834f0 {
extern float DAT_145a67138;
extern float DAT_145a67140;

void FUN_142a834f0()
{
    DAT_145a67140 = DAT_145a67138;
}
}   // namespace f4m_142a834f0

// @f4 0x142a83510
namespace f4m_142a83510 {
extern "C" void* DAT_1458d0898;
extern "C" char DAT_145a66dd0;
extern "C" void* FUN_1420419c0(void* p);
extern "C" void FUN_142043cf0(void* p, const char* name, void (*fn)(), int flags);
extern "C" void FUN_140b14380();

void FUN_142a83510()
{
    void* p = DAT_1458d0898;
    if (!p) {
        p = FUN_1420419c0(&DAT_145a66dd0);
        DAT_1458d0898 = p;
    }
    FUN_142043cf0(p, "CookingMenu", FUN_140b14380, 0);
}
}   // namespace f4m_142a83510

// @f4 0x142a83550
namespace f4m_142a83550 {
extern float DAT_145a6714c;
extern float DAT_145a67170;
extern float DAT_145a67174;
extern float DAT_145a67178;

// Fills three global settings from one at startup.
void FUN_142a83550()
{
    DAT_145a67170 = DAT_145a6714c;
    DAT_145a67174 = DAT_145a6714c;
    DAT_145a67178 = DAT_145a6714c;
}
}   // namespace f4m_142a83550

// @f4 0x142a83580
namespace f4m_142a83580 {
extern float DAT_14377d458;
extern float DAT_145a67160;
extern float DAT_145a67164;
extern float DAT_145a67168;

// Fills three global settings from one at startup.
void FUN_142a83580()
{
    DAT_145a67160 = DAT_14377d458;
    DAT_145a67164 = DAT_14377d458;
    DAT_145a67168 = DAT_14377d458;
}
}   // namespace f4m_142a83580

// @f4 0x142a835b0
namespace f4m_142a835b0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bcbf10();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a835b0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bcbf10);
}
}   // namespace f4m_142a835b0

// @f4 0x142a835e0
namespace f4m_142a835e0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a835e0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a835e0

// @f4 0x142a835f0
namespace f4m_142a835f0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a835f0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a835f0

// @f4 0x142a83640
namespace f4m_142a83640 {
void FUN_142936bcc(void (*)());
void FUN_142bcbf70();

void FUN_142a83640()
{
    FUN_142936bcc(FUN_142bcbf70);
}
}   // namespace f4m_142a83640

// @f4 0x142a83650
namespace f4m_142a83650 {
void FUN_142936bcc(void (*)());
void FUN_142bcbf80();

void FUN_142a83650()
{
    FUN_142936bcc(FUN_142bcbf80);
}
}   // namespace f4m_142a83650

// @f4 0x142a83660
namespace f4m_142a83660 {
extern unsigned char DAT_145a67190[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a83660()
{
	FUN_1414a5bf0(DAT_145a67190, 0);
}
}   // namespace f4m_142a83660

// @f4 0x142a83670
namespace f4m_142a83670 {
extern "C" void* DAT_1458d0898;
extern "C" char DAT_145a66dd0;
extern "C" void* FUN_1420419c0(void* p);
extern "C" void FUN_142043cf0(void* p, const char* name, void (*fn)(), int flags);
extern "C" void FUN_140b17220();

void FUN_142a83670()
{
    void* p = DAT_1458d0898;
    if (!p) {
        p = FUN_1420419c0(&DAT_145a66dd0);
        DAT_1458d0898 = p;
    }
    FUN_142043cf0(p, "ExamineConfirmMenu", FUN_140b17220, 0);
}
}   // namespace f4m_142a83670

// @f4 0x142a837a0
namespace f4m_142a837a0 {
extern float DAT_145a671c8;
extern float DAT_145a671d4;

// Derives one global setting from another at startup.
void FUN_142a837a0()
{
    DAT_145a671d4 = DAT_145a671c8 * 15.0f;
}
}   // namespace f4m_142a837a0

// @f4 0x142a837c0
namespace f4m_142a837c0 {
extern float DAT_14377d658;
extern float DAT_145a671c8;

void FUN_142a837c0()
{
    DAT_145a671c8 = DAT_14377d658;
}
}   // namespace f4m_142a837c0

// @f4 0x142a837e0
namespace f4m_142a837e0 {
extern unsigned char DAT_145a671c0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a837e0()
{
	FUN_1414a5bf0(DAT_145a671c0, 0);
}
}   // namespace f4m_142a837e0

// @f4 0x142a837f0
namespace f4m_142a837f0 {
extern float DAT_14377d76c;
extern char DAT_142bcc070[];
void FUN_142936bcc(void*);

void FUN_142a837f0()
{
	DAT_14377d76c = 0.016666f;
	FUN_142936bcc(DAT_142bcc070);
}
}   // namespace f4m_142a837f0

// @f4 0x142a83870
namespace f4m_142a83870 {
extern float DAT_14377d68c;
extern float DAT_145a671dc;

// Derives one global setting from another at startup.
void FUN_142a83870()
{
    DAT_145a671dc = 1.0f / DAT_14377d68c;
}
}   // namespace f4m_142a83870

// @f4 0x142a83cf0
namespace f4m_142a83cf0 {
extern float DAT_145a671d4;
extern float DAT_145a671d8;

void FUN_142a83cf0()
{
    DAT_145a671d8 = DAT_145a671d4;
}
}   // namespace f4m_142a83cf0

// @f4 0x142a83d10
namespace f4m_142a83d10 {
extern float DAT_145a671c8;
extern float DAT_145a671cc;

void FUN_142a83d10()
{
    DAT_145a671cc = DAT_145a671c8;
}
}   // namespace f4m_142a83d10

// @f4 0x142a83d30
namespace f4m_142a83d30 {
extern float DAT_145a671c8;
extern float DAT_145a671d0;

void FUN_142a83d30()
{
    DAT_145a671d0 = DAT_145a671c8;
}
}   // namespace f4m_142a83d30

// @f4 0x142a83d50
namespace f4m_142a83d50 {
extern "C" void* DAT_1458d0898;
extern "C" char DAT_145a66dd0;
extern "C" void* FUN_1420419c0(void* p);
extern "C" void FUN_142043cf0(void* p, const char* name, void (*fn)(), int flags);
extern "C" void FUN_140b308a0();

void FUN_142a83d50()
{
    void* p = DAT_1458d0898;
    if (!p) {
        p = FUN_1420419c0(&DAT_145a66dd0);
        DAT_1458d0898 = p;
    }
    FUN_142043cf0(p, "ExamineMenu", FUN_140b308a0, 0);
}
}   // namespace f4m_142a83d50

// @f4 0x142a83d90
namespace f4m_142a83d90 {
extern float DAT_145a671dc;
extern float DAT_145a67200;
extern float DAT_145a67204;
extern float DAT_145a67208;

// Fills three global settings from one at startup.
void FUN_142a83d90()
{
    DAT_145a67200 = DAT_145a671dc;
    DAT_145a67204 = DAT_145a671dc;
    DAT_145a67208 = DAT_145a671dc;
}
}   // namespace f4m_142a83d90

// @f4 0x142a83dc0
namespace f4m_142a83dc0 {
extern float DAT_14377d68c;
extern float DAT_145a671f0;
extern float DAT_145a671f4;
extern float DAT_145a671f8;

// Fills three global settings from one at startup.
void FUN_142a83dc0()
{
    DAT_145a671f0 = DAT_14377d68c;
    DAT_145a671f4 = DAT_14377d68c;
    DAT_145a671f8 = DAT_14377d68c;
}
}   // namespace f4m_142a83dc0

// @f4 0x142a83df0
namespace f4m_142a83df0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a83df0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a83df0

// @f4 0x142a83f80
namespace f4m_142a83f80 {
void FUN_142936bcc(void (*)());
void FUN_142bcc430();

void FUN_142a83f80()
{
    FUN_142936bcc(FUN_142bcc430);
}
}   // namespace f4m_142a83f80

// @f4 0x142a83f90
namespace f4m_142a83f90 {
struct GlobalObject;
extern GlobalObject DAT_145a67260;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bcc460();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a83f90()
{
    FUN_141b41ca0(&DAT_145a67260);
    return FUN_142936bcc(FUN_142bcc460);
}
}   // namespace f4m_142a83f90

// @f4 0x142a83fb0
namespace f4m_142a83fb0 {
struct GlobalObject;
extern GlobalObject DAT_145a67268;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bcc470();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a83fb0()
{
    FUN_141b41ca0(&DAT_145a67268);
    return FUN_142936bcc(FUN_142bcc470);
}
}   // namespace f4m_142a83fb0

// @f4 0x142a83fd0
namespace f4m_142a83fd0 {
struct GlobalObject;
extern GlobalObject DAT_145a67258;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bcc480();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a83fd0()
{
    FUN_141b41ca0(&DAT_145a67258);
    return FUN_142936bcc(FUN_142bcc480);
}
}   // namespace f4m_142a83fd0

// @f4 0x142a83ff0
namespace f4m_142a83ff0 {
extern float DAT_145a67238;
extern float DAT_145a67244;

// Derives one global setting from another at startup.
void FUN_142a83ff0()
{
    DAT_145a67244 = DAT_145a67238 * 15.0f;
}
}   // namespace f4m_142a83ff0
