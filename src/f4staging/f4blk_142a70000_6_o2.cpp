// src/f4staging/f4blk_142a70000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a76010
namespace f4m_142a76010 {
extern float DAT_143759d08;
extern float DAT_145a5faf8;

void FUN_142a76010()
{
    DAT_145a5faf8 = DAT_143759d08;
}
}   // namespace f4m_142a76010

// @f4 0x142a76030
namespace f4m_142a76030 {
extern unsigned char DAT_145a5faf0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a76030()
{
	FUN_1414a5bf0(DAT_145a5faf0, 0);
}
}   // namespace f4m_142a76030

// @f4 0x142a76040
namespace f4m_142a76040 {
extern float DAT_143759d3c;
extern float DAT_145a5fb0c;

float FUN_142a76040()
{
    DAT_145a5fb0c = 1.0f / DAT_143759d3c;
    return 1.0f / DAT_143759d3c;
}
}   // namespace f4m_142a76040

// @f4 0x142a76060
namespace f4m_142a76060 {
extern float DAT_145a5fb04;
extern float DAT_145a5fb08;

void FUN_142a76060()
{
    DAT_145a5fb08 = DAT_145a5fb04;
}
}   // namespace f4m_142a76060

// @f4 0x142a76080
namespace f4m_142a76080 {
extern float DAT_145a5faf8;
extern float DAT_145a5fafc;

void FUN_142a76080()
{
    DAT_145a5fafc = DAT_145a5faf8;
}
}   // namespace f4m_142a76080

// @f4 0x142a760a0
namespace f4m_142a760a0 {
extern float DAT_145a5faf8;
extern float DAT_145a5fb00;

void FUN_142a760a0()
{
    DAT_145a5fb00 = DAT_145a5faf8;
}
}   // namespace f4m_142a760a0

// @f4 0x142a760c0
namespace f4m_142a760c0 {
// Fills a three-float global (x, y, z) with one value from another global.
// src: reasoned name unknown; kept as the placeholder.

extern float DAT_145a5fb0c;
extern float DAT_145a5fb20;
extern float DAT_145a5fb24;
extern float DAT_145a5fb28;

void FUN_142a760c0()
{
    float value = DAT_145a5fb0c;
    DAT_145a5fb20 = value;
    DAT_145a5fb24 = value;
    DAT_145a5fb28 = value;
}
}   // namespace f4m_142a760c0

// @f4 0x142a760f0
namespace f4m_142a760f0 {
extern float DAT_143759d3c;
extern float DAT_145a5fb10;
extern float DAT_145a5fb14;
extern float DAT_145a5fb18;

void FUN_142a760f0()
{
	DAT_145a5fb10 = DAT_143759d3c;
	DAT_145a5fb14 = DAT_143759d3c;
	DAT_145a5fb18 = DAT_143759d3c;
}
}   // namespace f4m_142a760f0

// @f4 0x142a76120
namespace f4m_142a76120 {
class BSFixedString;

extern BSFixedString DAT_145a5fb38;
extern void FUN_141b42740(BSFixedString* value, const char* text);
extern void FUN_142bc73a0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a76120()
{
    FUN_141b42740(&DAT_145a5fb38, "message");
    FUN_142936bcc(FUN_142bc73a0);
}
}   // namespace f4m_142a76120

// @f4 0x142a76150
namespace f4m_142a76150 {
class BSFixedString;

extern BSFixedString DAT_145a5fb30;
extern void FUN_141b42740(BSFixedString* value, const char* text);
extern void FUN_142bc73b0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a76150()
{
    FUN_141b42740(&DAT_145a5fb30, "allowed");
    FUN_142936bcc(FUN_142bc73b0);
}
}   // namespace f4m_142a76150

// @f4 0x142a761f0
namespace f4m_142a761f0 {
extern float DAT_145a5fb48;
extern float DAT_142c494e8;
extern float DAT_145a5fb54;

void FUN_142a761f0()
{
	DAT_145a5fb54 = DAT_142c494e8 * DAT_145a5fb48;
}
}   // namespace f4m_142a761f0

// @f4 0x142a76210
namespace f4m_142a76210 {
extern float DAT_143759e00;
extern float DAT_145a5fb48;

void FUN_142a76210()
{
    DAT_145a5fb48 = DAT_143759e00;
}
}   // namespace f4m_142a76210

// @f4 0x142a76230
namespace f4m_142a76230 {
extern unsigned char DAT_145a5fb40[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a76230()
{
	FUN_1414a5bf0(DAT_145a5fb40, 0);
}
}   // namespace f4m_142a76230

// @f4 0x142a76240
namespace f4m_142a76240 {
extern float DAT_143759e34;
extern float DAT_145a5fb5c;

float FUN_142a76240()
{
    DAT_145a5fb5c = 1.0f / DAT_143759e34;
    return 1.0f / DAT_143759e34;
}
}   // namespace f4m_142a76240

// @f4 0x142a76260
namespace f4m_142a76260 {
extern float DAT_145a5fb54;
extern float DAT_145a5fb58;

void FUN_142a76260()
{
    DAT_145a5fb58 = DAT_145a5fb54;
}
}   // namespace f4m_142a76260

// @f4 0x142a76280
namespace f4m_142a76280 {
extern float DAT_145a5fb48;
extern float DAT_145a5fb4c;

void FUN_142a76280()
{
    DAT_145a5fb4c = DAT_145a5fb48;
}
}   // namespace f4m_142a76280

// @f4 0x142a762a0
namespace f4m_142a762a0 {
extern float DAT_145a5fb48;
extern float DAT_145a5fb50;

void FUN_142a762a0()
{
    DAT_145a5fb50 = DAT_145a5fb48;
}
}   // namespace f4m_142a762a0

// @f4 0x142a762c0
namespace f4m_142a762c0 {
extern float DAT_145a5fb5c;
extern float DAT_145a5fb70;
extern float DAT_145a5fb74;
extern float DAT_145a5fb78;

void FUN_142a762c0()
{
	DAT_145a5fb70 = DAT_145a5fb5c;
	DAT_145a5fb74 = DAT_145a5fb5c;
	DAT_145a5fb78 = DAT_145a5fb5c;
}
}   // namespace f4m_142a762c0

// @f4 0x142a762f0
namespace f4m_142a762f0 {
extern float DAT_143759e34;
extern float DAT_145a5fb60;
extern float DAT_145a5fb64;
extern float DAT_145a5fb68;

void FUN_142a762f0()
{
	DAT_145a5fb60 = DAT_143759e34;
	DAT_145a5fb64 = DAT_143759e34;
	DAT_145a5fb68 = DAT_143759e34;
}
}   // namespace f4m_142a762f0

// @f4 0x142a76320
namespace f4m_142a76320 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc7450();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a76320() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc7450);
}
}   // namespace f4m_142a76320

// @f4 0x142a76350
namespace f4m_142a76350 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a76350()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a76350

// @f4 0x142a76360
namespace f4m_142a76360 {
void FUN_142936bcc(void* object);
extern char DAT_142bc74b0;

void FUN_142a76360()
{
    FUN_142936bcc(&DAT_142bc74b0);
}
}   // namespace f4m_142a76360

// @f4 0x142a76370
namespace f4m_142a76370 {
void FUN_142936bcc(void* object);
extern char DAT_142bc74c0;

void FUN_142a76370()
{
    FUN_142936bcc(&DAT_142bc74c0);
}
}   // namespace f4m_142a76370

// @f4 0x142a76380
namespace f4m_142a76380 {
void FUN_142936bcc(void* object);
extern char DAT_142bc74d0;

void FUN_142a76380()
{
    FUN_142936bcc(&DAT_142bc74d0);
}
}   // namespace f4m_142a76380

// @f4 0x142a76390
namespace f4m_142a76390 {
extern float DAT_145a5fb88;
extern float DAT_142c494e8;
extern float DAT_145a5fb94;

void FUN_142a76390()
{
	DAT_145a5fb94 = DAT_142c494e8 * DAT_145a5fb88;
}
}   // namespace f4m_142a76390

// @f4 0x142a763b0
namespace f4m_142a763b0 {
extern float DAT_143759e68;
extern float DAT_145a5fb88;

void FUN_142a763b0()
{
    DAT_145a5fb88 = DAT_143759e68;
}
}   // namespace f4m_142a763b0

// @f4 0x142a763d0
namespace f4m_142a763d0 {
extern unsigned char DAT_145a5fb80[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a763d0()
{
	FUN_1414a5bf0(DAT_145a5fb80, 0);
}
}   // namespace f4m_142a763d0

// @f4 0x142a763e0
namespace f4m_142a763e0 {
extern float DAT_143759e9c;
extern float DAT_145a5fb9c;

float FUN_142a763e0()
{
    DAT_145a5fb9c = 1.0f / DAT_143759e9c;
    return 1.0f / DAT_143759e9c;
}
}   // namespace f4m_142a763e0

// @f4 0x142a76400
namespace f4m_142a76400 {
extern float DAT_145a5fb94;
extern float DAT_145a5fb98;

void FUN_142a76400()
{
    DAT_145a5fb98 = DAT_145a5fb94;
}
}   // namespace f4m_142a76400

// @f4 0x142a76420
namespace f4m_142a76420 {
extern float DAT_145a5fb88;
extern float DAT_145a5fb8c;

void FUN_142a76420()
{
    DAT_145a5fb8c = DAT_145a5fb88;
}
}   // namespace f4m_142a76420

// @f4 0x142a76440
namespace f4m_142a76440 {
extern float DAT_145a5fb88;
extern float DAT_145a5fb90;

void FUN_142a76440()
{
    DAT_145a5fb90 = DAT_145a5fb88;
}
}   // namespace f4m_142a76440

// @f4 0x142a76460
namespace f4m_142a76460 {
extern float DAT_145a5fb9c;
extern float DAT_145a5fbb0;
extern float DAT_145a5fbb4;
extern float DAT_145a5fbb8;

void FUN_142a76460()
{
	DAT_145a5fbb0 = DAT_145a5fb9c;
	DAT_145a5fbb4 = DAT_145a5fb9c;
	DAT_145a5fbb8 = DAT_145a5fb9c;
}
}   // namespace f4m_142a76460

// @f4 0x142a76490
namespace f4m_142a76490 {
extern float DAT_143759e9c;
extern float DAT_145a5fba0;
extern float DAT_145a5fba4;
extern float DAT_145a5fba8;

void FUN_142a76490()
{
	DAT_145a5fba0 = DAT_143759e9c;
	DAT_145a5fba4 = DAT_143759e9c;
	DAT_145a5fba8 = DAT_143759e9c;
}
}   // namespace f4m_142a76490

// @f4 0x142a764c0
namespace f4m_142a764c0 {
extern unsigned char DAT_145a5fbc0[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc74e0();

void FUN_142a764c0()
{
    FUN_141b42740(DAT_145a5fbc0, "id");
    FUN_142936bcc(FUN_142bc74e0);
}
}   // namespace f4m_142a764c0

// @f4 0x142a764f0
namespace f4m_142a764f0 {
class BSFixedString;

extern BSFixedString DAT_145a5fbc8;
extern void FUN_141b42740(BSFixedString* value, const char* text);
extern void FUN_142bc74f0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a764f0()
{
    FUN_141b42740(&DAT_145a5fbc8, "success");
    FUN_142936bcc(FUN_142bc74f0);
}
}   // namespace f4m_142a764f0

// @f4 0x142a76590
namespace f4m_142a76590 {
extern float DAT_145a5fbd8;
extern float DAT_142c494e8;
extern float DAT_145a5fbe4;

void FUN_142a76590()
{
	DAT_145a5fbe4 = DAT_142c494e8 * DAT_145a5fbd8;
}
}   // namespace f4m_142a76590

// @f4 0x142a765b0
namespace f4m_142a765b0 {
extern float DAT_143759ea0;
extern float DAT_145a5fbd8;

void FUN_142a765b0()
{
    DAT_145a5fbd8 = DAT_143759ea0;
}
}   // namespace f4m_142a765b0

// @f4 0x142a765d0
namespace f4m_142a765d0 {
extern unsigned char DAT_145a5fbd0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a765d0()
{
	FUN_1414a5bf0(DAT_145a5fbd0, 0);
}
}   // namespace f4m_142a765d0

// @f4 0x142a765e0
namespace f4m_142a765e0 {
extern float DAT_143759ed4;
extern float DAT_145a5fbec;

float FUN_142a765e0()
{
    DAT_145a5fbec = 1.0f / DAT_143759ed4;
    return 1.0f / DAT_143759ed4;
}
}   // namespace f4m_142a765e0

// @f4 0x142a76600
namespace f4m_142a76600 {
extern float DAT_145a5fbe4;
extern float DAT_145a5fbe8;

void FUN_142a76600()
{
    DAT_145a5fbe8 = DAT_145a5fbe4;
}
}   // namespace f4m_142a76600

// @f4 0x142a76620
namespace f4m_142a76620 {
extern float DAT_145a5fbd8;
extern float DAT_145a5fbdc;

void FUN_142a76620()
{
    DAT_145a5fbdc = DAT_145a5fbd8;
}
}   // namespace f4m_142a76620

// @f4 0x142a76640
namespace f4m_142a76640 {
extern float DAT_145a5fbd8;
extern float DAT_145a5fbe0;

void FUN_142a76640()
{
    DAT_145a5fbe0 = DAT_145a5fbd8;
}
}   // namespace f4m_142a76640

// @f4 0x142a76660
namespace f4m_142a76660 {
extern float DAT_145a5fbec;
extern float DAT_145a5fc00;
extern float DAT_145a5fc04;
extern float DAT_145a5fc08;

void FUN_142a76660()
{
	DAT_145a5fc00 = DAT_145a5fbec;
	DAT_145a5fc04 = DAT_145a5fbec;
	DAT_145a5fc08 = DAT_145a5fbec;
}
}   // namespace f4m_142a76660

// @f4 0x142a76690
namespace f4m_142a76690 {
extern float DAT_143759ed4;
extern float DAT_145a5fbf0;
extern float DAT_145a5fbf4;
extern float DAT_145a5fbf8;

void FUN_142a76690()
{
	DAT_145a5fbf0 = DAT_143759ed4;
	DAT_145a5fbf4 = DAT_143759ed4;
	DAT_145a5fbf8 = DAT_143759ed4;
}
}   // namespace f4m_142a76690

// @f4 0x142a766c0
namespace f4m_142a766c0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc7590();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a766c0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc7590);
}
}   // namespace f4m_142a766c0

// @f4 0x142a766f0
namespace f4m_142a766f0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a766f0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a766f0

// @f4 0x142a76700
namespace f4m_142a76700 {
void FUN_142936bcc(void* object);
extern char DAT_142bc75f0;

void FUN_142a76700()
{
    FUN_142936bcc(&DAT_142bc75f0);
}
}   // namespace f4m_142a76700

// @f4 0x142a76710
namespace f4m_142a76710 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7600;

void FUN_142a76710()
{
    FUN_142936bcc(&DAT_142bc7600);
}
}   // namespace f4m_142a76710

// @f4 0x142a76720
namespace f4m_142a76720 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7610;

void FUN_142a76720()
{
    FUN_142936bcc(&DAT_142bc7610);
}
}   // namespace f4m_142a76720

// @f4 0x142a76730
namespace f4m_142a76730 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7620;

void FUN_142a76730()
{
    FUN_142936bcc(&DAT_142bc7620);
}
}   // namespace f4m_142a76730

// @f4 0x142a76740
namespace f4m_142a76740 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7630;

void FUN_142a76740()
{
    FUN_142936bcc(&DAT_142bc7630);
}
}   // namespace f4m_142a76740

// @f4 0x142a76750
namespace f4m_142a76750 {
extern float DAT_145a5fc18;
extern float DAT_142c494e8;
extern float DAT_145a5fc24;

void FUN_142a76750()
{
	DAT_145a5fc24 = DAT_142c494e8 * DAT_145a5fc18;
}
}   // namespace f4m_142a76750

// @f4 0x142a76770
namespace f4m_142a76770 {
extern float DAT_143759f10;
extern float DAT_145a5fc18;

void FUN_142a76770()
{
    DAT_145a5fc18 = DAT_143759f10;
}
}   // namespace f4m_142a76770

// @f4 0x142a76790
namespace f4m_142a76790 {
extern unsigned char DAT_145a5fc10[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a76790()
{
	FUN_1414a5bf0(DAT_145a5fc10, 0);
}
}   // namespace f4m_142a76790

// @f4 0x142a767a0
namespace f4m_142a767a0 {
extern float DAT_143759f44;
extern float DAT_145a5fc2c;

float FUN_142a767a0()
{
    DAT_145a5fc2c = 1.0f / DAT_143759f44;
    return 1.0f / DAT_143759f44;
}
}   // namespace f4m_142a767a0

// @f4 0x142a767c0
namespace f4m_142a767c0 {
extern float DAT_145a5fc24;
extern float DAT_145a5fc28;

void FUN_142a767c0()
{
    DAT_145a5fc28 = DAT_145a5fc24;
}
}   // namespace f4m_142a767c0

// @f4 0x142a767e0
namespace f4m_142a767e0 {
extern float DAT_145a5fc18;
extern float DAT_145a5fc1c;

void FUN_142a767e0()
{
    DAT_145a5fc1c = DAT_145a5fc18;
}
}   // namespace f4m_142a767e0

// @f4 0x142a76800
namespace f4m_142a76800 {
extern float DAT_145a5fc18;
extern float DAT_145a5fc20;

void FUN_142a76800()
{
    DAT_145a5fc20 = DAT_145a5fc18;
}
}   // namespace f4m_142a76800

// @f4 0x142a76820
namespace f4m_142a76820 {
extern float DAT_145a5fc2c;
extern float DAT_145a5fc40;
extern float DAT_145a5fc44;
extern float DAT_145a5fc48;

void FUN_142a76820()
{
	DAT_145a5fc40 = DAT_145a5fc2c;
	DAT_145a5fc44 = DAT_145a5fc2c;
	DAT_145a5fc48 = DAT_145a5fc2c;
}
}   // namespace f4m_142a76820

// @f4 0x142a76850
namespace f4m_142a76850 {
extern float DAT_143759f44;
extern float DAT_145a5fc30;
extern float DAT_145a5fc34;
extern float DAT_145a5fc38;

void FUN_142a76850()
{
	DAT_145a5fc30 = DAT_143759f44;
	DAT_145a5fc34 = DAT_143759f44;
	DAT_145a5fc38 = DAT_143759f44;
}
}   // namespace f4m_142a76850

// @f4 0x142a76880
namespace f4m_142a76880 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc7640();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a76880() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc7640);
}
}   // namespace f4m_142a76880

// @f4 0x142a768b0
namespace f4m_142a768b0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a768b0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a768b0

// @f4 0x142a768c0
namespace f4m_142a768c0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a768c0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a768c0

// @f4 0x142a76910
namespace f4m_142a76910 {
void FUN_142936bcc(void* object);
extern char DAT_142bc76a0;

void FUN_142a76910()
{
    FUN_142936bcc(&DAT_142bc76a0);
}
}   // namespace f4m_142a76910

// @f4 0x142a76920
namespace f4m_142a76920 {
void FUN_142936bcc(void* object);
extern char DAT_142bc76b0;

void FUN_142a76920()
{
    FUN_142936bcc(&DAT_142bc76b0);
}
}   // namespace f4m_142a76920

// @f4 0x142a76930
namespace f4m_142a76930 {
void FUN_142936bcc(void* object);
extern char DAT_142bc76c0;

void FUN_142a76930()
{
    FUN_142936bcc(&DAT_142bc76c0);
}
}   // namespace f4m_142a76930

// @f4 0x142a76940
namespace f4m_142a76940 {
extern float DAT_145a5fc58;
extern float DAT_145a5fc64;

void FUN_142a76940()
{
    DAT_145a5fc64 = DAT_145a5fc58 * 15.0f;
}
}   // namespace f4m_142a76940

// @f4 0x142a76960
namespace f4m_142a76960 {
extern float DAT_143759f90;
extern float DAT_145a5fc58;

void FUN_142a76960()
{
    DAT_145a5fc58 = DAT_143759f90;
}
}   // namespace f4m_142a76960

// @f4 0x142a76980
namespace f4m_142a76980 {
extern unsigned char DAT_145a5fc50[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a76980()
{
	FUN_1414a5bf0(DAT_145a5fc50, 0);
}
}   // namespace f4m_142a76980

// @f4 0x142a76990
namespace f4m_142a76990 {
extern float DAT_143759fc4;
extern float DAT_145a5fc6c;

float FUN_142a76990()
{
    DAT_145a5fc6c = 1.0f / DAT_143759fc4;
    return 1.0f / DAT_143759fc4;
}
}   // namespace f4m_142a76990

// @f4 0x142a769b0
namespace f4m_142a769b0 {
extern float DAT_145a5fc64;
extern float DAT_145a5fc68;

void FUN_142a769b0()
{
    DAT_145a5fc68 = DAT_145a5fc64;
}
}   // namespace f4m_142a769b0

// @f4 0x142a769d0
namespace f4m_142a769d0 {
extern float DAT_145a5fc58;
extern float DAT_145a5fc5c;

void FUN_142a769d0()
{
    DAT_145a5fc5c = DAT_145a5fc58;
}
}   // namespace f4m_142a769d0

// @f4 0x142a769f0
namespace f4m_142a769f0 {
extern float DAT_145a5fc58;
extern float DAT_145a5fc60;

void FUN_142a769f0()
{
    DAT_145a5fc60 = DAT_145a5fc58;
}
}   // namespace f4m_142a769f0

// @f4 0x142a76a10
namespace f4m_142a76a10 {
extern float DAT_145a5fc6c;
extern float DAT_145a5fc80;
extern float DAT_145a5fc84;
extern float DAT_145a5fc88;

void FUN_142a76a10()
{
	DAT_145a5fc80 = DAT_145a5fc6c;
	DAT_145a5fc84 = DAT_145a5fc6c;
	DAT_145a5fc88 = DAT_145a5fc6c;
}
}   // namespace f4m_142a76a10

// @f4 0x142a76a40
namespace f4m_142a76a40 {
extern float DAT_143759fc4;
extern float DAT_145a5fc70;
extern float DAT_145a5fc74;
extern float DAT_145a5fc78;

void FUN_142a76a40()
{
	DAT_145a5fc70 = DAT_143759fc4;
	DAT_145a5fc74 = DAT_143759fc4;
	DAT_145a5fc78 = DAT_143759fc4;
}
}   // namespace f4m_142a76a40

// @f4 0x142a76a70
namespace f4m_142a76a70 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc76d0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a76a70() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc76d0);
}
}   // namespace f4m_142a76a70

// @f4 0x142a76aa0
namespace f4m_142a76aa0 {
extern char DAT_1438cd028;
extern void FUN_141b10910(void* object);

void FUN_142a76aa0() {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a76aa0

// @f4 0x142a76ab0
namespace f4m_142a76ab0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a76ab0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a76ab0

// @f4 0x142a76b00
namespace f4m_142a76b00 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7730;

void FUN_142a76b00()
{
    FUN_142936bcc(&DAT_142bc7730);
}
}   // namespace f4m_142a76b00

// @f4 0x142a76b10
namespace f4m_142a76b10 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7740;

void FUN_142a76b10()
{
    FUN_142936bcc(&DAT_142bc7740);
}
}   // namespace f4m_142a76b10

// @f4 0x142a76b20
namespace f4m_142a76b20 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7750;

void FUN_142a76b20()
{
    FUN_142936bcc(&DAT_142bc7750);
}
}   // namespace f4m_142a76b20

// @f4 0x142a76b30
namespace f4m_142a76b30 {
extern float DAT_145a5fca8;
extern float DAT_142c494e8;
extern float DAT_145a5fcb4;

void FUN_142a76b30()
{
	DAT_145a5fcb4 = DAT_142c494e8 * DAT_145a5fca8;
}
}   // namespace f4m_142a76b30

// @f4 0x142a76b50
namespace f4m_142a76b50 {
extern float DAT_14375a010;
extern float DAT_145a5fca8;

void FUN_142a76b50()
{
    DAT_145a5fca8 = DAT_14375a010;
}
}   // namespace f4m_142a76b50

// @f4 0x142a76b70
namespace f4m_142a76b70 {
extern unsigned char DAT_145a5fca0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a76b70()
{
	FUN_1414a5bf0(DAT_145a5fca0, 0);
}
}   // namespace f4m_142a76b70

// @f4 0x142a76b80
namespace f4m_142a76b80 {
extern float DAT_14375a044;
extern float DAT_145a5fcbc;

float FUN_142a76b80()
{
    DAT_145a5fcbc = 1.0f / DAT_14375a044;
    return 1.0f / DAT_14375a044;
}
}   // namespace f4m_142a76b80

// @f4 0x142a76ba0
namespace f4m_142a76ba0 {
extern float DAT_145a5fcb4;
extern float DAT_145a5fcb8;

void FUN_142a76ba0()
{
    DAT_145a5fcb8 = DAT_145a5fcb4;
}
}   // namespace f4m_142a76ba0

// @f4 0x142a76bc0
namespace f4m_142a76bc0 {
extern float DAT_145a5fca8;
extern float DAT_145a5fcac;

void FUN_142a76bc0()
{
    DAT_145a5fcac = DAT_145a5fca8;
}
}   // namespace f4m_142a76bc0

// @f4 0x142a76be0
namespace f4m_142a76be0 {
extern float DAT_145a5fca8;
extern float DAT_145a5fcb0;

void FUN_142a76be0()
{
    DAT_145a5fcb0 = DAT_145a5fca8;
}
}   // namespace f4m_142a76be0

// @f4 0x142a76c00
namespace f4m_142a76c00 {
extern float DAT_145a5fcbc;
extern float DAT_145a5fcd0;
extern float DAT_145a5fcd4;
extern float DAT_145a5fcd8;

void FUN_142a76c00()
{
	DAT_145a5fcd0 = DAT_145a5fcbc;
	DAT_145a5fcd4 = DAT_145a5fcbc;
	DAT_145a5fcd8 = DAT_145a5fcbc;
}
}   // namespace f4m_142a76c00

// @f4 0x142a76c30
namespace f4m_142a76c30 {
extern float DAT_14375a044;
extern float DAT_145a5fcc0;
extern float DAT_145a5fcc4;
extern float DAT_145a5fcc8;

void FUN_142a76c30()
{
	DAT_145a5fcc0 = DAT_14375a044;
	DAT_145a5fcc4 = DAT_14375a044;
	DAT_145a5fcc8 = DAT_14375a044;
}
}   // namespace f4m_142a76c30

// @f4 0x142a76c60
namespace f4m_142a76c60 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc7760();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a76c60() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc7760);
}
}   // namespace f4m_142a76c60

// @f4 0x142a76c90
namespace f4m_142a76c90 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a76c90()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a76c90

// @f4 0x142a76ca0
namespace f4m_142a76ca0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a76ca0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a76ca0

// @f4 0x142a76cf0
namespace f4m_142a76cf0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc77c0;

void FUN_142a76cf0()
{
    FUN_142936bcc(&DAT_142bc77c0);
}
}   // namespace f4m_142a76cf0

// @f4 0x142a76d00
namespace f4m_142a76d00 {
void FUN_142936bcc(void* object);
extern char DAT_142bc77d0;

void FUN_142a76d00()
{
    FUN_142936bcc(&DAT_142bc77d0);
}
}   // namespace f4m_142a76d00

// @f4 0x142a76d10
namespace f4m_142a76d10 {
void FUN_142936bcc(void* object);
extern char DAT_142bc77e0;

void FUN_142a76d10()
{
    FUN_142936bcc(&DAT_142bc77e0);
}
}   // namespace f4m_142a76d10

// @f4 0x142a76d20
namespace f4m_142a76d20 {
extern float DAT_145a5fce8;
extern float DAT_142c494e8;
extern float DAT_145a5fcf4;

void FUN_142a76d20()
{
	DAT_145a5fcf4 = DAT_142c494e8 * DAT_145a5fce8;
}
}   // namespace f4m_142a76d20

// @f4 0x142a76d40
namespace f4m_142a76d40 {
extern float DAT_14375a090;
extern float DAT_145a5fce8;

void FUN_142a76d40()
{
    DAT_145a5fce8 = DAT_14375a090;
}
}   // namespace f4m_142a76d40

// @f4 0x142a76d60
namespace f4m_142a76d60 {
extern unsigned char DAT_145a5fce0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a76d60()
{
	FUN_1414a5bf0(DAT_145a5fce0, 0);
}
}   // namespace f4m_142a76d60

// @f4 0x142a76d70
namespace f4m_142a76d70 {
extern float DAT_14375a0c4;
extern float DAT_145a5fcfc;

float FUN_142a76d70()
{
    DAT_145a5fcfc = 1.0f / DAT_14375a0c4;
    return 1.0f / DAT_14375a0c4;
}
}   // namespace f4m_142a76d70

// @f4 0x142a76d90
namespace f4m_142a76d90 {
extern float DAT_145a5fcf4;
extern float DAT_145a5fcf8;

void FUN_142a76d90()
{
    DAT_145a5fcf8 = DAT_145a5fcf4;
}
}   // namespace f4m_142a76d90

// @f4 0x142a76db0
namespace f4m_142a76db0 {
extern float DAT_145a5fce8;
extern float DAT_145a5fcec;

void FUN_142a76db0()
{
    DAT_145a5fcec = DAT_145a5fce8;
}
}   // namespace f4m_142a76db0

// @f4 0x142a76dd0
namespace f4m_142a76dd0 {
extern float DAT_145a5fce8;
extern float DAT_145a5fcf0;

void FUN_142a76dd0()
{
    DAT_145a5fcf0 = DAT_145a5fce8;
}
}   // namespace f4m_142a76dd0

// @f4 0x142a76df0
namespace f4m_142a76df0 {
extern float DAT_145a5fcfc;
extern float DAT_145a5fd10;
extern float DAT_145a5fd14;
extern float DAT_145a5fd18;

void FUN_142a76df0()
{
	DAT_145a5fd10 = DAT_145a5fcfc;
	DAT_145a5fd14 = DAT_145a5fcfc;
	DAT_145a5fd18 = DAT_145a5fcfc;
}
}   // namespace f4m_142a76df0

// @f4 0x142a76e20
namespace f4m_142a76e20 {
extern float DAT_14375a0c4;
extern float DAT_145a5fd00;
extern float DAT_145a5fd04;
extern float DAT_145a5fd08;

void FUN_142a76e20()
{
	DAT_145a5fd00 = DAT_14375a0c4;
	DAT_145a5fd04 = DAT_14375a0c4;
	DAT_145a5fd08 = DAT_14375a0c4;
}
}   // namespace f4m_142a76e20

// @f4 0x142a76e50
namespace f4m_142a76e50 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc77f0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a76e50() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc77f0);
}
}   // namespace f4m_142a76e50

// @f4 0x142a76e80
namespace f4m_142a76e80 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a76e80()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a76e80

// @f4 0x142a76e90
namespace f4m_142a76e90 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a76e90()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a76e90

// @f4 0x142a76ee0
namespace f4m_142a76ee0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7850;

void FUN_142a76ee0()
{
    FUN_142936bcc(&DAT_142bc7850);
}
}   // namespace f4m_142a76ee0

// @f4 0x142a76ef0
namespace f4m_142a76ef0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7860;

void FUN_142a76ef0()
{
    FUN_142936bcc(&DAT_142bc7860);
}
}   // namespace f4m_142a76ef0

// @f4 0x142a76f00
namespace f4m_142a76f00 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7870;

void FUN_142a76f00()
{
    FUN_142936bcc(&DAT_142bc7870);
}
}   // namespace f4m_142a76f00

// @f4 0x142a76f10
namespace f4m_142a76f10 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7880;

void FUN_142a76f10()
{
    FUN_142936bcc(&DAT_142bc7880);
}
}   // namespace f4m_142a76f10

// @f4 0x142a76f20
namespace f4m_142a76f20 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7890;

void FUN_142a76f20()
{
    FUN_142936bcc(&DAT_142bc7890);
}
}   // namespace f4m_142a76f20

// @f4 0x142a76f30
namespace f4m_142a76f30 {
extern float DAT_145a5fd28;
extern float DAT_142c494e8;
extern float DAT_145a5fd34;

void FUN_142a76f30()
{
	DAT_145a5fd34 = DAT_142c494e8 * DAT_145a5fd28;
}
}   // namespace f4m_142a76f30

// @f4 0x142a76f50
namespace f4m_142a76f50 {
extern float DAT_14375a150;
extern float DAT_145a5fd28;

void FUN_142a76f50()
{
    DAT_145a5fd28 = DAT_14375a150;
}
}   // namespace f4m_142a76f50

// @f4 0x142a76f70
namespace f4m_142a76f70 {
extern unsigned char DAT_145a5fd20[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a76f70()
{
	FUN_1414a5bf0(DAT_145a5fd20, 0);
}
}   // namespace f4m_142a76f70

// @f4 0x142a76f80
namespace f4m_142a76f80 {
extern float DAT_14375a184;
extern float DAT_145a5fd3c;

float FUN_142a76f80()
{
    DAT_145a5fd3c = 1.0f / DAT_14375a184;
    return 1.0f / DAT_14375a184;
}
}   // namespace f4m_142a76f80

// @f4 0x142a76fa0
namespace f4m_142a76fa0 {
extern float DAT_145a5fd34;
extern float DAT_145a5fd38;

void FUN_142a76fa0()
{
    DAT_145a5fd38 = DAT_145a5fd34;
}
}   // namespace f4m_142a76fa0

// @f4 0x142a76fc0
namespace f4m_142a76fc0 {
extern float DAT_145a5fd28;
extern float DAT_145a5fd2c;

void FUN_142a76fc0()
{
    DAT_145a5fd2c = DAT_145a5fd28;
}
}   // namespace f4m_142a76fc0

// @f4 0x142a76fe0
namespace f4m_142a76fe0 {
extern float DAT_145a5fd28;
extern float DAT_145a5fd30;

void FUN_142a76fe0()
{
    DAT_145a5fd30 = DAT_145a5fd28;
}
}   // namespace f4m_142a76fe0
