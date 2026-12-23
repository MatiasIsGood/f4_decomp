// src/f4staging/f4blk_142a80000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a804b0
namespace f4m_142a804b0 {
extern unsigned char DAT_145a65188[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a804b0()
{
	FUN_1414a5bf0(DAT_145a65188, 0);
}
}   // namespace f4m_142a804b0

// @f4 0x142a804c0
namespace f4m_142a804c0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bca800();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a804c0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bca800);
}
}   // namespace f4m_142a804c0

// @f4 0x142a804f0
namespace f4m_142a804f0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a804f0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a804f0

// @f4 0x142a80500
namespace f4m_142a80500 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a80500()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a80500

// @f4 0x142a80550
namespace f4m_142a80550 {
void FUN_142936bcc(void* object);
extern char DAT_142bca860;

void FUN_142a80550()
{
    FUN_142936bcc(&DAT_142bca860);
}
}   // namespace f4m_142a80550

// @f4 0x142a80560
namespace f4m_142a80560 {
void FUN_142936bcc(void* object);
extern char DAT_142bca870;

void FUN_142a80560()
{
    FUN_142936bcc(&DAT_142bca870);
}
}   // namespace f4m_142a80560

// @f4 0x142a80570
namespace f4m_142a80570 {
extern unsigned char DAT_145a65368[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a80570()
{
	FUN_1414a5bf0(DAT_145a65368, 0);
}
}   // namespace f4m_142a80570

// @f4 0x142a80580
namespace f4m_142a80580 {
extern unsigned char DAT_1438cd038[];
void FUN_142bca880();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a80580() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bca880);
}
}   // namespace f4m_142a80580

// @f4 0x142a805b0
namespace f4m_142a805b0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a805b0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a805b0

// @f4 0x142a805c0
namespace f4m_142a805c0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a805c0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a805c0

// @f4 0x142a80610
namespace f4m_142a80610 {
void FUN_142936bcc(void* object);
extern char DAT_142bca8e0;

void FUN_142a80610()
{
    FUN_142936bcc(&DAT_142bca8e0);
}
}   // namespace f4m_142a80610

// @f4 0x142a80620
namespace f4m_142a80620 {
void FUN_142936bcc(void* object);
extern char DAT_142bca8f0;

void FUN_142a80620()
{
    FUN_142936bcc(&DAT_142bca8f0);
}
}   // namespace f4m_142a80620

// @f4 0x142a80630
namespace f4m_142a80630 {
void FUN_142936bcc(void* object);
extern char DAT_142bca900;

void FUN_142a80630()
{
    FUN_142936bcc(&DAT_142bca900);
}
}   // namespace f4m_142a80630

// @f4 0x142a80640
namespace f4m_142a80640 {
extern float DAT_145a655d8;
extern float DAT_145a655e4;

// Derives one global setting from another at startup.
void FUN_142a80640()
{
    DAT_145a655e4 = DAT_145a655d8 * 15.0f;
}
}   // namespace f4m_142a80640

// @f4 0x142a80660
namespace f4m_142a80660 {
extern float DAT_143771680;
extern float DAT_145a655d8;

void FUN_142a80660()
{
    DAT_145a655d8 = DAT_143771680;
}
}   // namespace f4m_142a80660

// @f4 0x142a80680
namespace f4m_142a80680 {
extern unsigned char DAT_145a655d0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a80680()
{
	FUN_1414a5bf0(DAT_145a655d0, 0);
}
}   // namespace f4m_142a80680

// @f4 0x142a80690
namespace f4m_142a80690 {
extern float DAT_1437716b4;
extern float DAT_145a655ec;

// Derives one global setting from another at startup.
void FUN_142a80690()
{
    DAT_145a655ec = 1.0f / DAT_1437716b4;
}
}   // namespace f4m_142a80690

// @f4 0x142a806b0
namespace f4m_142a806b0 {
extern float DAT_145a655e4;
extern float DAT_145a655e8;

void FUN_142a806b0()
{
    DAT_145a655e8 = DAT_145a655e4;
}
}   // namespace f4m_142a806b0

// @f4 0x142a806d0
namespace f4m_142a806d0 {
extern float DAT_145a655d8;
extern float DAT_145a655dc;

void FUN_142a806d0()
{
    DAT_145a655dc = DAT_145a655d8;
}
}   // namespace f4m_142a806d0

// @f4 0x142a806f0
namespace f4m_142a806f0 {
extern float DAT_145a655d8;
extern float DAT_145a655e0;

void FUN_142a806f0()
{
    DAT_145a655e0 = DAT_145a655d8;
}
}   // namespace f4m_142a806f0

// @f4 0x142a80710
namespace f4m_142a80710 {
extern float DAT_145a655ec;
extern float DAT_145a65600;
extern float DAT_145a65604;
extern float DAT_145a65608;

// Fills three global settings from one at startup.
void FUN_142a80710()
{
    DAT_145a65600 = DAT_145a655ec;
    DAT_145a65604 = DAT_145a655ec;
    DAT_145a65608 = DAT_145a655ec;
}
}   // namespace f4m_142a80710

// @f4 0x142a80740
namespace f4m_142a80740 {
extern float DAT_1437716b4;
extern float DAT_145a655f0;
extern float DAT_145a655f4;
extern float DAT_145a655f8;

// Fills three global settings from one at startup.
void FUN_142a80740()
{
    DAT_145a655f0 = DAT_1437716b4;
    DAT_145a655f4 = DAT_1437716b4;
    DAT_145a655f8 = DAT_1437716b4;
}
}   // namespace f4m_142a80740

// @f4 0x142a80770
namespace f4m_142a80770 {
extern unsigned char DAT_1438cd038[];
void FUN_142bca910();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a80770() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bca910);
}
}   // namespace f4m_142a80770

// @f4 0x142a807a0
namespace f4m_142a807a0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a807a0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a807a0

// @f4 0x142a807b0
namespace f4m_142a807b0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a807b0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a807b0

// @f4 0x142a80800
namespace f4m_142a80800 {
void FUN_142936bcc(void* object);
extern char DAT_142bca970;

void FUN_142a80800()
{
    FUN_142936bcc(&DAT_142bca970);
}
}   // namespace f4m_142a80800

// @f4 0x142a80810
namespace f4m_142a80810 {
void FUN_142936bcc(void* object);
extern char DAT_142bca980;

void FUN_142a80810()
{
    FUN_142936bcc(&DAT_142bca980);
}
}   // namespace f4m_142a80810

// @f4 0x142a80820
namespace f4m_142a80820 {
extern unsigned char DAT_145a656f8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a80820()
{
	FUN_1414a5bf0(DAT_145a656f8, 0);
}
}   // namespace f4m_142a80820

// @f4 0x142a80830
namespace f4m_142a80830 {
extern unsigned char DAT_1438cd038[];
void FUN_142bca990();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a80830() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bca990);
}
}   // namespace f4m_142a80830

// @f4 0x142a80860
namespace f4m_142a80860 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a80860()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a80860

// @f4 0x142a80870
namespace f4m_142a80870 {
union FUN_142a80870_Row {
    float f[4];
    uint64_t q[2];
};

extern FUN_142a80870_Row DAT_1458d0810[3];

// Static initializer: sets the global 3x4 matrix to the identity.
void FUN_142a80870()
{
    DAT_1458d0810[0].q[0] = 0;
    DAT_1458d0810[1].q[0] = 0;
    DAT_1458d0810[2].q[1] = 0;
    DAT_1458d0810[0].f[0] = 1.0f;
    DAT_1458d0810[1].f[1] = 1.0f;
    DAT_1458d0810[2].f[2] = 1.0f;
    DAT_1458d0810[0].q[1] = 0;
    DAT_1458d0810[1].q[1] = 0;
    DAT_1458d0810[2].q[0] = 0;
}
}   // namespace f4m_142a80870

// @f4 0x142a808c0
namespace f4m_142a808c0 {
void FUN_142936bcc(void* object);
extern char DAT_142bca9f0;

void FUN_142a808c0()
{
    FUN_142936bcc(&DAT_142bca9f0);
}
}   // namespace f4m_142a808c0

// @f4 0x142a808d0
namespace f4m_142a808d0 {
void FUN_142936bcc(void* object);
extern char DAT_142bcaa00;

void FUN_142a808d0()
{
    FUN_142936bcc(&DAT_142bcaa00);
}
}   // namespace f4m_142a808d0

// @f4 0x142a808e0
namespace f4m_142a808e0 {
void FUN_142936bcc(void* object);
extern char DAT_142bcaa10;

void FUN_142a808e0()
{
    FUN_142936bcc(&DAT_142bcaa10);
}
}   // namespace f4m_142a808e0

// @f4 0x142a808f0
namespace f4m_142a808f0 {
extern float DAT_145a657f8;
extern float DAT_145a65804;

// Derives one global setting from another at startup.
void FUN_142a808f0()
{
    DAT_145a65804 = DAT_145a657f8 * 15.0f;
}
}   // namespace f4m_142a808f0

// @f4 0x142a80910
namespace f4m_142a80910 {
extern float DAT_1437729f8;
extern float DAT_145a657f8;

void FUN_142a80910()
{
    DAT_145a657f8 = DAT_1437729f8;
}
}   // namespace f4m_142a80910

// @f4 0x142a80930
namespace f4m_142a80930 {
extern unsigned char DAT_145a657f0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a80930()
{
	FUN_1414a5bf0(DAT_145a657f0, 0);
}
}   // namespace f4m_142a80930

// @f4 0x142a809a0
namespace f4m_142a809a0 {
extern float DAT_143772a2c;
extern float DAT_145a6580c;

// Derives one global setting from another at startup.
void FUN_142a809a0()
{
    DAT_145a6580c = 1.0f / DAT_143772a2c;
}
}   // namespace f4m_142a809a0

// @f4 0x142a809c0
namespace f4m_142a809c0 {
extern float DAT_145a65804;
extern float DAT_145a65808;

void FUN_142a809c0()
{
    DAT_145a65808 = DAT_145a65804;
}
}   // namespace f4m_142a809c0

// @f4 0x142a809e0
namespace f4m_142a809e0 {
extern float DAT_145a657f8;
extern float DAT_145a657fc;

void FUN_142a809e0()
{
    DAT_145a657fc = DAT_145a657f8;
}
}   // namespace f4m_142a809e0

// @f4 0x142a80a00
namespace f4m_142a80a00 {
extern float DAT_145a657f8;
extern float DAT_145a65800;

void FUN_142a80a00()
{
    DAT_145a65800 = DAT_145a657f8;
}
}   // namespace f4m_142a80a00

// @f4 0x142a80a20
namespace f4m_142a80a20 {
extern float DAT_145a6580c;
extern float DAT_145a65820;
extern float DAT_145a65824;
extern float DAT_145a65828;

// Fills three global settings from one at startup.
void FUN_142a80a20()
{
    DAT_145a65820 = DAT_145a6580c;
    DAT_145a65824 = DAT_145a6580c;
    DAT_145a65828 = DAT_145a6580c;
}
}   // namespace f4m_142a80a20

// @f4 0x142a80a50
namespace f4m_142a80a50 {
extern float DAT_143772a2c;
extern float DAT_145a65810;
extern float DAT_145a65814;
extern float DAT_145a65818;

// Fills three global settings from one at startup.
void FUN_142a80a50()
{
    DAT_145a65810 = DAT_143772a2c;
    DAT_145a65814 = DAT_143772a2c;
    DAT_145a65818 = DAT_143772a2c;
}
}   // namespace f4m_142a80a50

// @f4 0x142a80a80
namespace f4m_142a80a80 {
extern unsigned char DAT_1438cd038[];
void FUN_142bcaa90();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a80a80() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bcaa90);
}
}   // namespace f4m_142a80a80

// @f4 0x142a80ab0
namespace f4m_142a80ab0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a80ab0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a80ab0

// @f4 0x142a80ac0
namespace f4m_142a80ac0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a80ac0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a80ac0

// @f4 0x142a80b10
namespace f4m_142a80b10 {
void FUN_142936bcc(void* object);
extern char DAT_142bcaaf0;

void FUN_142a80b10()
{
    FUN_142936bcc(&DAT_142bcaaf0);
}
}   // namespace f4m_142a80b10

// @f4 0x142a80b20
namespace f4m_142a80b20 {
void FUN_142936bcc(void* object);
extern char DAT_142bcab00;

void FUN_142a80b20()
{
    FUN_142936bcc(&DAT_142bcab00);
}
}   // namespace f4m_142a80b20

// @f4 0x142a80b30
namespace f4m_142a80b30 {
void FUN_142936bcc(void* object);
extern char DAT_142bcab10;

void FUN_142a80b30()
{
    FUN_142936bcc(&DAT_142bcab10);
}
}   // namespace f4m_142a80b30

// @f4 0x142a80b40
namespace f4m_142a80b40 {
void FUN_142936bcc(void* object);
extern char DAT_142bcab20;

void FUN_142a80b40()
{
    FUN_142936bcc(&DAT_142bcab20);
}
}   // namespace f4m_142a80b40

// @f4 0x142a80b50
namespace f4m_142a80b50 {
void FUN_142936bcc(void* object);
extern char DAT_142bcab30;

void FUN_142a80b50()
{
    FUN_142936bcc(&DAT_142bcab30);
}
}   // namespace f4m_142a80b50

// @f4 0x142a80b60
namespace f4m_142a80b60 {
void FUN_142936bcc(void* object);
extern char DAT_142bcab40;

void FUN_142a80b60()
{
    FUN_142936bcc(&DAT_142bcab40);
}
}   // namespace f4m_142a80b60

// @f4 0x142a80b70
namespace f4m_142a80b70 {
extern float DAT_145a65a48;
extern float DAT_145a65a54;

// Derives one global setting from another at startup.
void FUN_142a80b70()
{
    DAT_145a65a54 = DAT_145a65a48 * 15.0f;
}
}   // namespace f4m_142a80b70

// @f4 0x142a80b90
namespace f4m_142a80b90 {
extern float DAT_143773aa8;
extern float DAT_145a65a48;

void FUN_142a80b90()
{
    DAT_145a65a48 = DAT_143773aa8;
}
}   // namespace f4m_142a80b90

// @f4 0x142a80bb0
namespace f4m_142a80bb0 {
extern unsigned char DAT_145a65a40[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a80bb0()
{
	FUN_1414a5bf0(DAT_145a65a40, 0);
}
}   // namespace f4m_142a80bb0

// @f4 0x142a80bc0
namespace f4m_142a80bc0 {
struct BSFixedString;
extern BSFixedString DAT_145a65a80;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcaba0();
int FUN_142936bcc(void (*function)());

// Builds the global "$CRAFT" string and schedules its release.  src: STRING "$CRAFT"
int FUN_142a80bc0()
{
    FUN_141b42740(&DAT_145a65a80, "$CRAFT");
    return FUN_142936bcc(FUN_142bcaba0);
}
}   // namespace f4m_142a80bc0

// @f4 0x142a80bf0
namespace f4m_142a80bf0 {
struct BSFixedString;
extern BSFixedString DAT_145a65a68;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcabb0();
int FUN_142936bcc(void (*function)());

// Builds the global "$ENTER" string and schedules its release.  src: STRING "$ENTER"
int FUN_142a80bf0()
{
    FUN_141b42740(&DAT_145a65a68, "$ENTER");
    return FUN_142936bcc(FUN_142bcabb0);
}
}   // namespace f4m_142a80bf0

// @f4 0x142a80c20
namespace f4m_142a80c20 {
extern float DAT_143773adc;
extern float DAT_145a65a5c;

// Derives one global setting from another at startup.
void FUN_142a80c20()
{
    DAT_145a65a5c = 1.0f / DAT_143773adc;
}
}   // namespace f4m_142a80c20

// @f4 0x142a80c40
namespace f4m_142a80c40 {
extern float DAT_145a65a54;
extern float DAT_145a65a58;

void FUN_142a80c40()
{
    DAT_145a65a58 = DAT_145a65a54;
}
}   // namespace f4m_142a80c40

// @f4 0x142a80c60
namespace f4m_142a80c60 {
extern float DAT_145a65a48;
extern float DAT_145a65a4c;

void FUN_142a80c60()
{
    DAT_145a65a4c = DAT_145a65a48;
}
}   // namespace f4m_142a80c60

// @f4 0x142a80c80
namespace f4m_142a80c80 {
extern float DAT_145a65a48;
extern float DAT_145a65a50;

void FUN_142a80c80()
{
    DAT_145a65a50 = DAT_145a65a48;
}
}   // namespace f4m_142a80c80

// @f4 0x142a80ca0
namespace f4m_142a80ca0 {
struct BSFixedString;
extern BSFixedString DAT_145a65a88;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcabc0();
int FUN_142936bcc(void (*function)());

// Builds the global "$STEAL" string and schedules its release.  src: STRING "$STEAL"
int FUN_142a80ca0()
{
    FUN_141b42740(&DAT_145a65a88, "$STEAL");
    return FUN_142936bcc(FUN_142bcabc0);
}
}   // namespace f4m_142a80ca0

// @f4 0x142a80cd0
namespace f4m_142a80cd0 {
struct BSFixedString;
extern BSFixedString DAT_145a65a60;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcabd0();
int FUN_142936bcc(void (*function)());

// Builds the global "$TAKE" string and schedules its release.  src: STRING "$TAKE"
int FUN_142a80cd0()
{
    FUN_141b42740(&DAT_145a65a60, "$TAKE");
    return FUN_142936bcc(FUN_142bcabd0);
}
}   // namespace f4m_142a80cd0

// @f4 0x142a80d00
namespace f4m_142a80d00 {
struct BSFixedString;
extern BSFixedString DAT_145a65a70;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcabe0();
int FUN_142936bcc(void (*function)());

// Builds the global "$TALK" string and schedules its release.  src: STRING "$TALK"
int FUN_142a80d00()
{
    FUN_141b42740(&DAT_145a65a70, "$TALK");
    return FUN_142936bcc(FUN_142bcabe0);
}
}   // namespace f4m_142a80d00

// @f4 0x142a80d90
namespace f4m_142a80d90 {
extern float DAT_145a65a5c;
extern float DAT_145a65aa0;
extern float DAT_145a65aa4;
extern float DAT_145a65aa8;

// Fills three global settings from one at startup.
void FUN_142a80d90()
{
    DAT_145a65aa0 = DAT_145a65a5c;
    DAT_145a65aa4 = DAT_145a65a5c;
    DAT_145a65aa8 = DAT_145a65a5c;
}
}   // namespace f4m_142a80d90

// @f4 0x142a80dc0
namespace f4m_142a80dc0 {
extern float DAT_143773adc;
extern float DAT_145a65a90;
extern float DAT_145a65a94;
extern float DAT_145a65a98;

// Fills three global settings from one at startup.
void FUN_142a80dc0()
{
    DAT_145a65a90 = DAT_143773adc;
    DAT_145a65a94 = DAT_143773adc;
    DAT_145a65a98 = DAT_143773adc;
}
}   // namespace f4m_142a80dc0

// @f4 0x142a80df0
namespace f4m_142a80df0 {
struct BSFixedString;
extern BSFixedString DAT_145a65a78;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcac30();
int FUN_142936bcc(void (*function)());

// Builds the global "$WORKSHOP" string and schedules its release.  src: STRING "$WORKSHOP"
int FUN_142a80df0()
{
    FUN_141b42740(&DAT_145a65a78, "$WORKSHOP");
    return FUN_142936bcc(FUN_142bcac30);
}
}   // namespace f4m_142a80df0

// @f4 0x142a80ed0
namespace f4m_142a80ed0 {
extern unsigned char DAT_145a65ec8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a80ed0()
{
	FUN_1414a5bf0(DAT_145a65ec8, 0);
}
}   // namespace f4m_142a80ed0
