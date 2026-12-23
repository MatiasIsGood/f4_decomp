// src/f4staging/f4blk_142a70000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a77000
namespace f4m_142a77000 {
extern float DAT_145a5fd3c;
extern float DAT_145a5fd50;
extern float DAT_145a5fd54;
extern float DAT_145a5fd58;

void FUN_142a77000()
{
	DAT_145a5fd50 = DAT_145a5fd3c;
	DAT_145a5fd54 = DAT_145a5fd3c;
	DAT_145a5fd58 = DAT_145a5fd3c;
}
}   // namespace f4m_142a77000

// @f4 0x142a77030
namespace f4m_142a77030 {
extern float DAT_14375a184;
extern float DAT_145a5fd40;
extern float DAT_145a5fd44;
extern float DAT_145a5fd48;

void FUN_142a77030()
{
	DAT_145a5fd40 = DAT_14375a184;
	DAT_145a5fd44 = DAT_14375a184;
	DAT_145a5fd48 = DAT_14375a184;
}
}   // namespace f4m_142a77030

// @f4 0x142a77060
namespace f4m_142a77060 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc78a0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a77060() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc78a0);
}
}   // namespace f4m_142a77060

// @f4 0x142a77090
namespace f4m_142a77090 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a77090()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a77090

// @f4 0x142a770a0
namespace f4m_142a770a0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a770a0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a770a0

// @f4 0x142a770f0
namespace f4m_142a770f0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7900;

void FUN_142a770f0()
{
    FUN_142936bcc(&DAT_142bc7900);
}
}   // namespace f4m_142a770f0

// @f4 0x142a77100
namespace f4m_142a77100 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7910;

void FUN_142a77100()
{
    FUN_142936bcc(&DAT_142bc7910);
}
}   // namespace f4m_142a77100

// @f4 0x142a77110
namespace f4m_142a77110 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7920;

void FUN_142a77110()
{
    FUN_142936bcc(&DAT_142bc7920);
}
}   // namespace f4m_142a77110

// @f4 0x142a77120
namespace f4m_142a77120 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7930;

void FUN_142a77120()
{
    FUN_142936bcc(&DAT_142bc7930);
}
}   // namespace f4m_142a77120

// @f4 0x142a77130
namespace f4m_142a77130 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7940;

void FUN_142a77130()
{
    FUN_142936bcc(&DAT_142bc7940);
}
}   // namespace f4m_142a77130

// @f4 0x142a77140
namespace f4m_142a77140 {
extern float DAT_145a5fd68;
extern float DAT_142c494e8;
extern float DAT_145a5fd74;

void FUN_142a77140()
{
	DAT_145a5fd74 = DAT_142c494e8 * DAT_145a5fd68;
}
}   // namespace f4m_142a77140

// @f4 0x142a77160
namespace f4m_142a77160 {
extern float DAT_14375a1d0;
extern float DAT_145a5fd68;

void FUN_142a77160()
{
    DAT_145a5fd68 = DAT_14375a1d0;
}
}   // namespace f4m_142a77160

// @f4 0x142a77180
namespace f4m_142a77180 {
extern unsigned char DAT_145a5fd60[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a77180()
{
	FUN_1414a5bf0(DAT_145a5fd60, 0);
}
}   // namespace f4m_142a77180

// @f4 0x142a77190
namespace f4m_142a77190 {
extern float DAT_14375a204;
extern float DAT_145a5fd7c;

float FUN_142a77190()
{
    DAT_145a5fd7c = 1.0f / DAT_14375a204;
    return 1.0f / DAT_14375a204;
}
}   // namespace f4m_142a77190

// @f4 0x142a771b0
namespace f4m_142a771b0 {
extern float DAT_145a5fd74;
extern float DAT_145a5fd78;

void FUN_142a771b0()
{
    DAT_145a5fd78 = DAT_145a5fd74;
}
}   // namespace f4m_142a771b0

// @f4 0x142a771d0
namespace f4m_142a771d0 {
extern float DAT_145a5fd68;
extern float DAT_145a5fd6c;

void FUN_142a771d0()
{
    DAT_145a5fd6c = DAT_145a5fd68;
}
}   // namespace f4m_142a771d0

// @f4 0x142a771f0
namespace f4m_142a771f0 {
extern float DAT_145a5fd68;
extern float DAT_145a5fd70;

void FUN_142a771f0()
{
    DAT_145a5fd70 = DAT_145a5fd68;
}
}   // namespace f4m_142a771f0

// @f4 0x142a77210
namespace f4m_142a77210 {
extern float DAT_145a5fd7c;
extern float DAT_145a5fd90;
extern float DAT_145a5fd94;
extern float DAT_145a5fd98;

void FUN_142a77210()
{
	DAT_145a5fd90 = DAT_145a5fd7c;
	DAT_145a5fd94 = DAT_145a5fd7c;
	DAT_145a5fd98 = DAT_145a5fd7c;
}
}   // namespace f4m_142a77210

// @f4 0x142a77240
namespace f4m_142a77240 {
extern float DAT_14375a204;
extern float DAT_145a5fd80;
extern float DAT_145a5fd84;
extern float DAT_145a5fd88;

void FUN_142a77240()
{
	DAT_145a5fd80 = DAT_14375a204;
	DAT_145a5fd84 = DAT_14375a204;
	DAT_145a5fd88 = DAT_14375a204;
}
}   // namespace f4m_142a77240

// @f4 0x142a77270
namespace f4m_142a77270 {
class BSFixedString;

extern BSFixedString DAT_145a5fdd0;
extern void FUN_141b42740(BSFixedString* value, const char* text);
extern void FUN_142bc7950();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a77270()
{
    FUN_141b42740(&DAT_145a5fdd0, "args");
    FUN_142936bcc(FUN_142bc7950);
}
}   // namespace f4m_142a77270

// @f4 0x142a772a0
namespace f4m_142a772a0 {
extern unsigned char DAT_145a5fdc0[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc7960();

void FUN_142a772a0()
{
    FUN_141b42740(DAT_145a5fdc0, "id");
    FUN_142936bcc(FUN_142bc7960);
}
}   // namespace f4m_142a772a0

// @f4 0x142a772d0
namespace f4m_142a772d0 {
class BSFixedString;

extern BSFixedString DAT_145a5fdc8;
extern void FUN_141b42740(BSFixedString* value, const char* text);
extern void FUN_142bc7970();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a772d0()
{
    FUN_141b42740(&DAT_145a5fdc8, "type");
    FUN_142936bcc(FUN_142bc7970);
}
}   // namespace f4m_142a772d0

// @f4 0x142a773c0
namespace f4m_142a773c0 {
class BSFixedString;

extern BSFixedString DAT_145a5fde0;
extern void FUN_141b42740(BSFixedString* value, const char* text);
extern void FUN_142bc7a10();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a773c0()
{
    FUN_141b42740(&DAT_145a5fde0, "lang");
    FUN_142936bcc(FUN_142bc7a10);
}
}   // namespace f4m_142a773c0

// @f4 0x142a773f0
namespace f4m_142a773f0 {
class BSFixedString;

extern BSFixedString DAT_145a5fdd8;
extern void FUN_141b42740(BSFixedString* value, const char* text);
extern void FUN_142bc7a20();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a773f0()
{
    FUN_141b42740(&DAT_145a5fdd8, "version");
    FUN_142936bcc(FUN_142bc7a20);
}
}   // namespace f4m_142a773f0

// @f4 0x142a77420
namespace f4m_142a77420 {
extern float DAT_145a5fda8;
extern float DAT_142c494e8;
extern float DAT_145a5fdb4;

void FUN_142a77420()
{
	DAT_145a5fdb4 = DAT_142c494e8 * DAT_145a5fda8;
}
}   // namespace f4m_142a77420

// @f4 0x142a77440
namespace f4m_142a77440 {
extern float DAT_14375a248;
extern float DAT_145a5fda8;

void FUN_142a77440()
{
    DAT_145a5fda8 = DAT_14375a248;
}
}   // namespace f4m_142a77440

// @f4 0x142a77460
namespace f4m_142a77460 {
extern unsigned char DAT_145a5fda0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a77460()
{
	FUN_1414a5bf0(DAT_145a5fda0, 0);
}
}   // namespace f4m_142a77460

// @f4 0x142a77470
namespace f4m_142a77470 {
extern float DAT_14375a27c;
extern float DAT_145a5fdbc;

float FUN_142a77470()
{
    DAT_145a5fdbc = 1.0f / DAT_14375a27c;
    return 1.0f / DAT_14375a27c;
}
}   // namespace f4m_142a77470

// @f4 0x142a77490
namespace f4m_142a77490 {
extern float DAT_145a5fdb4;
extern float DAT_145a5fdb8;

void FUN_142a77490()
{
    DAT_145a5fdb8 = DAT_145a5fdb4;
}
}   // namespace f4m_142a77490

// @f4 0x142a774b0
namespace f4m_142a774b0 {
extern float DAT_145a5fda8;
extern float DAT_145a5fdac;

void FUN_142a774b0()
{
    DAT_145a5fdac = DAT_145a5fda8;
}
}   // namespace f4m_142a774b0

// @f4 0x142a774d0
namespace f4m_142a774d0 {
extern float DAT_145a5fda8;
extern float DAT_145a5fdb0;

void FUN_142a774d0()
{
    DAT_145a5fdb0 = DAT_145a5fda8;
}
}   // namespace f4m_142a774d0

// @f4 0x142a774f0
namespace f4m_142a774f0 {
extern float DAT_145a5fdbc;
extern float DAT_145a5fe00;
extern float DAT_145a5fe04;
extern float DAT_145a5fe08;

void FUN_142a774f0()
{
	DAT_145a5fe00 = DAT_145a5fdbc;
	DAT_145a5fe04 = DAT_145a5fdbc;
	DAT_145a5fe08 = DAT_145a5fdbc;
}
}   // namespace f4m_142a774f0

// @f4 0x142a77520
namespace f4m_142a77520 {
extern float DAT_14375a27c;
extern float DAT_145a5fdf0;
extern float DAT_145a5fdf4;
extern float DAT_145a5fdf8;

void FUN_142a77520()
{
	DAT_145a5fdf0 = DAT_14375a27c;
	DAT_145a5fdf4 = DAT_14375a27c;
	DAT_145a5fdf8 = DAT_14375a27c;
}
}   // namespace f4m_142a77520

// @f4 0x142a77550
namespace f4m_142a77550 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc7a30();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a77550() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc7a30);
}
}   // namespace f4m_142a77550

// @f4 0x142a77580
namespace f4m_142a77580 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a77580()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a77580

// @f4 0x142a77590
namespace f4m_142a77590 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a77590()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a77590

// @f4 0x142a775e0
namespace f4m_142a775e0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7a90;

void FUN_142a775e0()
{
    FUN_142936bcc(&DAT_142bc7a90);
}
}   // namespace f4m_142a775e0

// @f4 0x142a775f0
namespace f4m_142a775f0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7aa0;

void FUN_142a775f0()
{
    FUN_142936bcc(&DAT_142bc7aa0);
}
}   // namespace f4m_142a775f0

// @f4 0x142a77600
namespace f4m_142a77600 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7ab0;

void FUN_142a77600()
{
    FUN_142936bcc(&DAT_142bc7ab0);
}
}   // namespace f4m_142a77600

// @f4 0x142a77610
namespace f4m_142a77610 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7ac0;

void FUN_142a77610()
{
    FUN_142936bcc(&DAT_142bc7ac0);
}
}   // namespace f4m_142a77610

// @f4 0x142a77620
namespace f4m_142a77620 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7ad0;

void FUN_142a77620()
{
    FUN_142936bcc(&DAT_142bc7ad0);
}
}   // namespace f4m_142a77620

// @f4 0x142a77630
namespace f4m_142a77630 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7ae0;

void FUN_142a77630()
{
    FUN_142936bcc(&DAT_142bc7ae0);
}
}   // namespace f4m_142a77630

// @f4 0x142a77640
namespace f4m_142a77640 {
extern float DAT_145a60030;
extern float DAT_142c494e8;
extern float DAT_145a6003c;

void FUN_142a77640()
{
	DAT_145a6003c = DAT_142c494e8 * DAT_145a60030;
}
}   // namespace f4m_142a77640

// @f4 0x142a77660
namespace f4m_142a77660 {
extern float DAT_14375a620;
extern float DAT_145a60030;

void FUN_142a77660()
{
    DAT_145a60030 = DAT_14375a620;
}
}   // namespace f4m_142a77660

// @f4 0x142a77680
namespace f4m_142a77680 {
extern unsigned char DAT_145a60028[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a77680()
{
	FUN_1414a5bf0(DAT_145a60028, 0);
}
}   // namespace f4m_142a77680

// @f4 0x142a77690
namespace f4m_142a77690 {
extern float DAT_14375a654;
extern float DAT_145a60044;

float FUN_142a77690()
{
    DAT_145a60044 = 1.0f / DAT_14375a654;
    return 1.0f / DAT_14375a654;
}
}   // namespace f4m_142a77690

// @f4 0x142a776b0
namespace f4m_142a776b0 {
extern float DAT_145a6003c;
extern float DAT_145a60040;

void FUN_142a776b0()
{
    DAT_145a60040 = DAT_145a6003c;
}
}   // namespace f4m_142a776b0

// @f4 0x142a776d0
namespace f4m_142a776d0 {
extern float DAT_145a6003c;
extern float DAT_145a60048;

void FUN_142a776d0()
{
    DAT_145a60048 = DAT_145a6003c;
}
}   // namespace f4m_142a776d0

// @f4 0x142a776f0
namespace f4m_142a776f0 {
extern float DAT_145a60030;
extern float DAT_145a60034;

void FUN_142a776f0()
{
    DAT_145a60034 = DAT_145a60030;
}
}   // namespace f4m_142a776f0

// @f4 0x142a77710
namespace f4m_142a77710 {
extern float DAT_145a60030;
extern float DAT_145a60038;

void FUN_142a77710()
{
    DAT_145a60038 = DAT_145a60030;
}
}   // namespace f4m_142a77710

// @f4 0x142a77730
namespace f4m_142a77730 {
extern float DAT_145a60044;
extern float DAT_145a60060;
extern float DAT_145a60064;
extern float DAT_145a60068;

void FUN_142a77730()
{
	DAT_145a60060 = DAT_145a60044;
	DAT_145a60064 = DAT_145a60044;
	DAT_145a60068 = DAT_145a60044;
}
}   // namespace f4m_142a77730

// @f4 0x142a77760
namespace f4m_142a77760 {
extern float DAT_14375a654;
extern float DAT_145a60050;
extern float DAT_145a60054;
extern float DAT_145a60058;

void FUN_142a77760()
{
    const float component = DAT_14375a654;
    DAT_145a60050 = component;
    DAT_145a60054 = component;
    DAT_145a60058 = component;
}
}   // namespace f4m_142a77760

// @f4 0x142a77790
namespace f4m_142a77790 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc7af0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a77790() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc7af0);
}
}   // namespace f4m_142a77790

// @f4 0x142a777c0
namespace f4m_142a777c0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a777c0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a777c0

// @f4 0x142a777d0
namespace f4m_142a777d0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a777d0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a777d0

// @f4 0x142a77820
namespace f4m_142a77820 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7b50;

void FUN_142a77820()
{
    FUN_142936bcc(&DAT_142bc7b50);
}
}   // namespace f4m_142a77820

// @f4 0x142a77830
namespace f4m_142a77830 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7b60;

void FUN_142a77830()
{
    FUN_142936bcc(&DAT_142bc7b60);
}
}   // namespace f4m_142a77830

// @f4 0x142a77840
namespace f4m_142a77840 {
extern unsigned char DAT_145a600e8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a77840()
{
	FUN_1414a5bf0(DAT_145a600e8, 0);
}
}   // namespace f4m_142a77840

// @f4 0x142a77850
namespace f4m_142a77850 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a77850()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a77850

// @f4 0x142a77d40
namespace f4m_142a77d40 {
extern float DAT_145a60178;
extern float DAT_142c494e8;
extern float DAT_145a60184;

void FUN_142a77d40()
{
	DAT_145a60184 = DAT_142c494e8 * DAT_145a60178;
}
}   // namespace f4m_142a77d40

// @f4 0x142a77d60
namespace f4m_142a77d60 {
extern float DAT_14375b3e0;
extern float DAT_145a60178;

void FUN_142a77d60()
{
    DAT_145a60178 = DAT_14375b3e0;
}
}   // namespace f4m_142a77d60

// @f4 0x142a77d80
namespace f4m_142a77d80 {
extern unsigned char DAT_145a60170[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a77d80()
{
	FUN_1414a5bf0(DAT_145a60170, 0);
}
}   // namespace f4m_142a77d80

// @f4 0x142a77d90
namespace f4m_142a77d90 {
extern float DAT_14375b414;
extern float DAT_145a6018c;

float FUN_142a77d90()
{
    DAT_145a6018c = 1.0f / DAT_14375b414;
    return 1.0f / DAT_14375b414;
}
}   // namespace f4m_142a77d90

// @f4 0x142a77db0
namespace f4m_142a77db0 {
extern float DAT_145a60184;
extern float DAT_145a60188;

void FUN_142a77db0()
{
    DAT_145a60188 = DAT_145a60184;
}
}   // namespace f4m_142a77db0

// @f4 0x142a77dd0
namespace f4m_142a77dd0 {
extern float DAT_145a60178;
extern float DAT_145a6017c;

void FUN_142a77dd0()
{
    DAT_145a6017c = DAT_145a60178;
}
}   // namespace f4m_142a77dd0

// @f4 0x142a77df0
namespace f4m_142a77df0 {
extern float DAT_145a60178;
extern float DAT_145a60180;

void FUN_142a77df0()
{
    DAT_145a60180 = DAT_145a60178;
}
}   // namespace f4m_142a77df0

// @f4 0x142a77e10
namespace f4m_142a77e10 {
extern float DAT_145a6018c;
extern float DAT_145a601a0;
extern float DAT_145a601a4;
extern float DAT_145a601a8;

void FUN_142a77e10()
{
	DAT_145a601a0 = DAT_145a6018c;
	DAT_145a601a4 = DAT_145a6018c;
	DAT_145a601a8 = DAT_145a6018c;
}
}   // namespace f4m_142a77e10

// @f4 0x142a77e40
namespace f4m_142a77e40 {
// src: PDB 1.10.155 -- bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''
extern float DAT_14375b414;   // fHk2BSScaleSC
extern float DAT_145a60190;   // vHk2BSScaleSC[0]
extern float DAT_145a60194;   // vHk2BSScaleSC[1]
extern float DAT_145a60198;   // vHk2BSScaleSC[2]

void FUN_142a77e40()
{
    float scale = DAT_14375b414;
    DAT_145a60190 = scale;
    DAT_145a60194 = scale;
    DAT_145a60198 = scale;
}
}   // namespace f4m_142a77e40

// @f4 0x142a77e70
namespace f4m_142a77e70 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc7e40();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a77e70() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc7e40);
}
}   // namespace f4m_142a77e70

// @f4 0x142a77ea0
namespace f4m_142a77ea0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a77ea0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a77ea0

// @f4 0x142a77eb0
namespace f4m_142a77eb0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a77eb0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a77eb0

// @f4 0x142a77f00
namespace f4m_142a77f00 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7ea0;

void FUN_142a77f00()
{
    FUN_142936bcc(&DAT_142bc7ea0);
}
}   // namespace f4m_142a77f00

// @f4 0x142a77f10
namespace f4m_142a77f10 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7eb0;

void FUN_142a77f10()
{
    FUN_142936bcc(&DAT_142bc7eb0);
}
}   // namespace f4m_142a77f10

// @f4 0x142a77f20
namespace f4m_142a77f20 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7ec0;

void FUN_142a77f20()
{
    FUN_142936bcc(&DAT_142bc7ec0);
}
}   // namespace f4m_142a77f20

// @f4 0x142a77f30
namespace f4m_142a77f30 {
extern float DAT_145a60328;
extern float DAT_142c494e8;
extern float DAT_145a60334;

void FUN_142a77f30()
{
	DAT_145a60334 = DAT_142c494e8 * DAT_145a60328;
}
}   // namespace f4m_142a77f30

// @f4 0x142a77f50
namespace f4m_142a77f50 {
extern float DAT_14375c0c8;
extern float DAT_145a60328;

void FUN_142a77f50()
{
    DAT_145a60328 = DAT_14375c0c8;
}
}   // namespace f4m_142a77f50

// @f4 0x142a77f70
namespace f4m_142a77f70 {
extern unsigned char DAT_145a60320[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a77f70()
{
	FUN_1414a5bf0(DAT_145a60320, 0);
}
}   // namespace f4m_142a77f70

// @f4 0x142a77f80
namespace f4m_142a77f80 {
extern float DAT_14375c0fc;
extern float DAT_145a6033c;

float FUN_142a77f80()
{
    DAT_145a6033c = 1.0f / DAT_14375c0fc;
    return 1.0f / DAT_14375c0fc;
}
}   // namespace f4m_142a77f80

// @f4 0x142a77fa0
namespace f4m_142a77fa0 {
extern float DAT_145a60334;
extern float DAT_145a60338;

void FUN_142a77fa0()
{
    DAT_145a60338 = DAT_145a60334;
}
}   // namespace f4m_142a77fa0

// @f4 0x142a77fc0
namespace f4m_142a77fc0 {
extern float DAT_145a60328;
extern float DAT_145a6032c;

void FUN_142a77fc0()
{
    DAT_145a6032c = DAT_145a60328;
}
}   // namespace f4m_142a77fc0

// @f4 0x142a77fe0
namespace f4m_142a77fe0 {
extern float DAT_145a60328;
extern float DAT_145a60330;

void FUN_142a77fe0()
{
    DAT_145a60330 = DAT_145a60328;
}
}   // namespace f4m_142a77fe0
