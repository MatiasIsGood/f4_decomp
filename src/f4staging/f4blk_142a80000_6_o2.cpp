// src/f4staging/f4blk_142a80000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a86000
namespace f4m_142a86000 {
void FUN_142936bcc(void (*)());
void FUN_142bcd990();

void FUN_142a86000()
{
    FUN_142936bcc(FUN_142bcd990);
}
}   // namespace f4m_142a86000

// @f4 0x142a86010
namespace f4m_142a86010 {
void FUN_142936bcc(void (*)());
void FUN_142bcd9f0();

void FUN_142a86010()
{
    FUN_142936bcc(FUN_142bcd9f0);
}
}   // namespace f4m_142a86010

// @f4 0x142a86020
namespace f4m_142a86020 {
extern unsigned char DAT_1438cd038[];
void FUN_142bcda50();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a86020() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bcda50);
}
}   // namespace f4m_142a86020

// @f4 0x142a86050
namespace f4m_142a86050 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a86050()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a86050

// @f4 0x142a86060
namespace f4m_142a86060 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a86060()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a86060

// @f4 0x142a860b0
namespace f4m_142a860b0 {
void FUN_142936bcc(void (*)());
void FUN_142bcdab0();

void FUN_142a860b0()
{
    FUN_142936bcc(FUN_142bcdab0);
}
}   // namespace f4m_142a860b0

// @f4 0x142a860c0
namespace f4m_142a860c0 {
void FUN_142936bcc(void (*)());
void FUN_142bcdac0();

void FUN_142a860c0()
{
    FUN_142936bcc(FUN_142bcdac0);
}
}   // namespace f4m_142a860c0

// @f4 0x142a860d0
namespace f4m_142a860d0 {
void FUN_142936bcc(void (*)());
void FUN_142bcdad0();

void FUN_142a860d0()
{
    FUN_142936bcc(FUN_142bcdad0);
}
}   // namespace f4m_142a860d0

// @f4 0x142a860e0
namespace f4m_142a860e0 {
extern unsigned char DAT_145a67c00[];
void FUN_141b10910(void*);

void FUN_142a860e0()
{
    FUN_141b10910(DAT_145a67c00);
}
}   // namespace f4m_142a860e0

// @f4 0x142a860f0
namespace f4m_142a860f0 {
extern unsigned char DAT_145a67bd0[];
extern unsigned char DAT_145a67be0[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bcdae0();

void FUN_142a860f0()
{
    FUN_141b10fd0(DAT_145a67bd0);
    FUN_141b10d00(DAT_145a67be0);
    FUN_142936bcc(FUN_142bcdae0);
}
}   // namespace f4m_142a860f0

// @f4 0x142a86120
namespace f4m_142a86120 {
void FUN_142936bcc(void (*)());
void FUN_142bcdb40();

void FUN_142a86120()
{
    FUN_142936bcc(FUN_142bcdb40);
}
}   // namespace f4m_142a86120

// @f4 0x142a86130
namespace f4m_142a86130 {
extern unsigned char DAT_145a67a38[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a86130()
{
	FUN_1414a5bf0(DAT_145a67a38, 0);
}
}   // namespace f4m_142a86130

// @f4 0x142a86140
namespace f4m_142a86140 {
void FUN_142936bcc(void (*)());
void FUN_142bcdb90();

void FUN_142a86140()
{
    FUN_142936bcc(FUN_142bcdb90);
}
}   // namespace f4m_142a86140

// @f4 0x142a86150
namespace f4m_142a86150 {
extern unsigned char DAT_145a67bb0[];
void FUN_141b10910(void*);

void FUN_142a86150()
{
    FUN_141b10910(DAT_145a67bb0);
}
}   // namespace f4m_142a86150

// @f4 0x142a86160
namespace f4m_142a86160 {
void FUN_142936bcc(void (*)());
void FUN_142bcdbe0();

void FUN_142a86160()
{
    FUN_142936bcc(FUN_142bcdbe0);
}
}   // namespace f4m_142a86160

// @f4 0x142a86170
namespace f4m_142a86170 {
void FUN_142936bcc(void (*)());
void FUN_142bcdc30();

void FUN_142a86170()
{
    FUN_142936bcc(FUN_142bcdc30);
}
}   // namespace f4m_142a86170

// @f4 0x142a86180
namespace f4m_142a86180 {
void FUN_142936bcc(void (*)());
void FUN_142bcdc80();

void FUN_142a86180()
{
    FUN_142936bcc(FUN_142bcdc80);
}
}   // namespace f4m_142a86180

// @f4 0x142a86190
namespace f4m_142a86190 {
void FUN_142936bcc(void (*)());
void FUN_142bcdcd0();

void FUN_142a86190()
{
    FUN_142936bcc(FUN_142bcdcd0);
}
}   // namespace f4m_142a86190

// @f4 0x142a861a0
namespace f4m_142a861a0 {
extern unsigned char DAT_145a67bb8[];
extern unsigned char DAT_145a67bc8[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bcdd20();

void FUN_142a861a0()
{
    FUN_141b10fd0(DAT_145a67bb8);
    FUN_141b10d00(DAT_145a67bc8);
    FUN_142936bcc(FUN_142bcdd20);
}
}   // namespace f4m_142a861a0

// @f4 0x142a861d0
namespace f4m_142a861d0 {
extern unsigned char DAT_145a67be8[];
extern unsigned char DAT_145a67bf8[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bcdd80();

void FUN_142a861d0()
{
    FUN_141b10fd0(DAT_145a67be8);
    FUN_141b10d00(DAT_145a67bf8);
    FUN_142936bcc(FUN_142bcdd80);
}
}   // namespace f4m_142a861d0

// @f4 0x142a86200
namespace f4m_142a86200 {
extern unsigned char DAT_145a67b80[];
extern unsigned char DAT_145a67b90[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bcdde0();

void FUN_142a86200()
{
    FUN_141b10fd0(DAT_145a67b80);
    FUN_141b10d00(DAT_145a67b90);
    FUN_142936bcc(FUN_142bcdde0);
}
}   // namespace f4m_142a86200

// @f4 0x142a86230
namespace f4m_142a86230 {
extern unsigned char DAT_145a67b98[];
extern unsigned char DAT_145a67ba8[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bcddf0();

void FUN_142a86230()
{
    FUN_141b10fd0(DAT_145a67b98);
    FUN_141b10d00(DAT_145a67ba8);
    FUN_142936bcc(FUN_142bcddf0);
}
}   // namespace f4m_142a86230

// @f4 0x142a86260
namespace f4m_142a86260 {
extern unsigned char DAT_145a67b18[];
extern unsigned char DAT_145a67b28[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bcde60();

void FUN_142a86260()
{
    FUN_141b10fd0(DAT_145a67b18);
    FUN_141b10d00(DAT_145a67b28);
    FUN_142936bcc(FUN_142bcde60);
}
}   // namespace f4m_142a86260

// @f4 0x142a86290
namespace f4m_142a86290 {
extern unsigned char DAT_145a67b00[];
extern unsigned char DAT_145a67b10[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bcdec0();

void FUN_142a86290()
{
    FUN_141b10fd0(DAT_145a67b00);
    FUN_141b10d00(DAT_145a67b10);
    FUN_142936bcc(FUN_142bcdec0);
}
}   // namespace f4m_142a86290

// @f4 0x142a86580
namespace f4m_142a86580 {
void FUN_142936bcc(void (*)());
void FUN_142bce0f0();

void FUN_142a86580()
{
    FUN_142936bcc(FUN_142bce0f0);
}
}   // namespace f4m_142a86580

// @f4 0x142a86590
namespace f4m_142a86590 {
void FUN_142936bcc(void (*)());
void FUN_142bce150();

void FUN_142a86590()
{
    FUN_142936bcc(FUN_142bce150);
}
}   // namespace f4m_142a86590

// @f4 0x142a865a0
namespace f4m_142a865a0 {
void FUN_142936bcc(void (*)());
void FUN_142bce1b0();

void FUN_142a865a0()
{
    FUN_142936bcc(FUN_142bce1b0);
}
}   // namespace f4m_142a865a0

// @f4 0x142a865b0
namespace f4m_142a865b0 {
void FUN_142936bcc(void (*)());
void FUN_142bce210();

void FUN_142a865b0()
{
    FUN_142936bcc(FUN_142bce210);
}
}   // namespace f4m_142a865b0

// @f4 0x142a865c0
namespace f4m_142a865c0 {
void FUN_142936bcc(void (*)());
void FUN_142bce270();

void FUN_142a865c0()
{
    FUN_142936bcc(FUN_142bce270);
}
}   // namespace f4m_142a865c0

// @f4 0x142a86750
namespace f4m_142a86750 {
extern float DAT_145a67d58;
extern float DAT_145a67d64;

// Derives one global setting from another at startup.
void FUN_142a86750()
{
    DAT_145a67d64 = DAT_145a67d58 * 15.0f;
}
}   // namespace f4m_142a86750

// @f4 0x142a86770
namespace f4m_142a86770 {
extern float DAT_143780838;
extern float DAT_145a67d58;

void FUN_142a86770()
{
    DAT_145a67d58 = DAT_143780838;
}
}   // namespace f4m_142a86770

// @f4 0x142a86790
namespace f4m_142a86790 {
extern unsigned char DAT_145a67d50[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a86790()
{
	FUN_1414a5bf0(DAT_145a67d50, 0);
}
}   // namespace f4m_142a86790

// @f4 0x142a867a0
namespace f4m_142a867a0 {
extern float DAT_14378086c;
extern float DAT_145a67d6c;

// Derives one global setting from another at startup.
void FUN_142a867a0()
{
    DAT_145a67d6c = 1.0f / DAT_14378086c;
}
}   // namespace f4m_142a867a0

// @f4 0x142a867c0
namespace f4m_142a867c0 {
extern float DAT_145a67d64;
extern float DAT_145a67d68;

void FUN_142a867c0()
{
    DAT_145a67d68 = DAT_145a67d64;
}
}   // namespace f4m_142a867c0

// @f4 0x142a867e0
namespace f4m_142a867e0 {
extern float DAT_145a67d58;
extern float DAT_145a67d5c;

void FUN_142a867e0()
{
    DAT_145a67d5c = DAT_145a67d58;
}
}   // namespace f4m_142a867e0

// @f4 0x142a86800
namespace f4m_142a86800 {
extern float DAT_145a67d58;
extern float DAT_145a67d60;

void FUN_142a86800()
{
    DAT_145a67d60 = DAT_145a67d58;
}
}   // namespace f4m_142a86800

// @f4 0x142a86820
namespace f4m_142a86820 {
extern "C" void* DAT_1458d0898;
extern "C" char DAT_145a66dd0;
extern "C" void* FUN_1420419c0(void* p);
extern "C" void FUN_142043cf0(void* p, const char* name, void (*fn)(), int flags);
extern "C" void FUN_140b7d670();

void FUN_142a86820()
{
    void* p = DAT_1458d0898;
    if (!p) {
        p = FUN_1420419c0(&DAT_145a66dd0);
        DAT_1458d0898 = p;
    }
    FUN_142043cf0(p, "MultiActivateMenu", FUN_140b7d670, 0);
}
}   // namespace f4m_142a86820

// @f4 0x142a86860
namespace f4m_142a86860 {
extern float DAT_145a67d6c;
extern float DAT_145a67d90;
extern float DAT_145a67d94;
extern float DAT_145a67d98;

// Fills three global settings from one at startup.
void FUN_142a86860()
{
    DAT_145a67d90 = DAT_145a67d6c;
    DAT_145a67d94 = DAT_145a67d6c;
    DAT_145a67d98 = DAT_145a67d6c;
}
}   // namespace f4m_142a86860

// @f4 0x142a86890
namespace f4m_142a86890 {
extern float DAT_14378086c;
extern float DAT_145a67d80;
extern float DAT_145a67d84;
extern float DAT_145a67d88;

// Fills three global settings from one at startup.
void FUN_142a86890()
{
    DAT_145a67d80 = DAT_14378086c;
    DAT_145a67d84 = DAT_14378086c;
    DAT_145a67d88 = DAT_14378086c;
}
}   // namespace f4m_142a86890

// @f4 0x142a868c0
namespace f4m_142a868c0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bce3e0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a868c0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bce3e0);
}
}   // namespace f4m_142a868c0

// @f4 0x142a868f0
namespace f4m_142a868f0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a868f0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a868f0

// @f4 0x142a86900
namespace f4m_142a86900 {
// A row-major 3x4 transform matrix: three rows of four floats, with the
// rotation in the first three columns and the translation in the fourth.
// src: reasoned name (48 bytes read and copied as twelve floats by its users)
struct Matrix34 {
    union {
        float m[3][4];
        uint64_t words[6];   // the same storage as two floats per 64-bit word
    };
};

// The shared transform that this engine path resets.
extern "C" Matrix34 DAT_1458d0810;

// Sets the matrix to the identity transform.
void FUN_142a86900()
{
    DAT_1458d0810.words[0] = 0;
    DAT_1458d0810.words[1] = 0;
    DAT_1458d0810.words[2] = 0;
    DAT_1458d0810.words[3] = 0;
    DAT_1458d0810.words[4] = 0;
    DAT_1458d0810.words[5] = 0;
    DAT_1458d0810.m[0][0] = 1.0f;
    DAT_1458d0810.m[1][1] = 1.0f;
    DAT_1458d0810.m[2][2] = 1.0f;
}
}   // namespace f4m_142a86900

// @f4 0x142a86950
namespace f4m_142a86950 {
void FUN_142936bcc(void (*)());
void FUN_142bce440();

void FUN_142a86950()
{
    FUN_142936bcc(FUN_142bce440);
}
}   // namespace f4m_142a86950

// @f4 0x142a86960
namespace f4m_142a86960 {
void FUN_142936bcc(void (*)());
void FUN_142bce450();

void FUN_142a86960()
{
    FUN_142936bcc(FUN_142bce450);
}
}   // namespace f4m_142a86960

// @f4 0x142a86970
namespace f4m_142a86970 {
void FUN_142936bcc(void (*)());
void FUN_142bce460();

void FUN_142a86970()
{
    FUN_142936bcc(FUN_142bce460);
}
}   // namespace f4m_142a86970

// @f4 0x142a86980
namespace f4m_142a86980 {
void FUN_142936bcc(void (*)());
void FUN_142bce470();

void FUN_142a86980()
{
    FUN_142936bcc(FUN_142bce470);
}
}   // namespace f4m_142a86980

// @f4 0x142a86990
namespace f4m_142a86990 {
void FUN_142936bcc(void (*)());
void FUN_142bce480();

void FUN_142a86990()
{
    FUN_142936bcc(FUN_142bce480);
}
}   // namespace f4m_142a86990

// @f4 0x142a869a0
namespace f4m_142a869a0 {
extern float DAT_145a67db0;
extern float DAT_145a67dbc;

// Derives one global setting from another at startup.
void FUN_142a869a0()
{
    DAT_145a67dbc = DAT_145a67db0 * 15.0f;
}
}   // namespace f4m_142a869a0

// @f4 0x142a869c0
namespace f4m_142a869c0 {
extern float DAT_143780cd0;
extern float DAT_145a67db0;

void FUN_142a869c0()
{
    DAT_145a67db0 = DAT_143780cd0;
}
}   // namespace f4m_142a869c0

// @f4 0x142a869e0
namespace f4m_142a869e0 {
extern unsigned char DAT_145a67da8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a869e0()
{
	FUN_1414a5bf0(DAT_145a67da8, 0);
}
}   // namespace f4m_142a869e0

// @f4 0x142a869f0
namespace f4m_142a869f0 {
class BSFixedString;

extern BSFixedString DAT_145a67dc8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bce4a0();

// src: The initializer's string literal supplies the name.
void InitializeTogglePauseFSFixedString()
{
    FUN_141b41d40(&DAT_145a67dc8, "TogglePauseFS");
    FUN_142936bcc(FUN_142bce4a0);
}
}   // namespace f4m_142a869f0

// @f4 0x142a86a80
namespace f4m_142a86a80 {
extern float DAT_143780d04;
extern float DAT_145a67dc4;

// Derives one global setting from another at startup.
void FUN_142a86a80()
{
    DAT_145a67dc4 = 1.0f / DAT_143780d04;
}
}   // namespace f4m_142a86a80

// @f4 0x142a86b10
namespace f4m_142a86b10 {
extern float DAT_145a67dbc;
extern float DAT_145a67dc0;

void FUN_142a86b10()
{
    DAT_145a67dc0 = DAT_145a67dbc;
}
}   // namespace f4m_142a86b10

// @f4 0x142a86b30
namespace f4m_142a86b30 {
extern float DAT_145a67db0;
extern float DAT_145a67db4;

void FUN_142a86b30()
{
    DAT_145a67db4 = DAT_145a67db0;
}
}   // namespace f4m_142a86b30

// @f4 0x142a86b50
namespace f4m_142a86b50 {
extern float DAT_145a67db0;
extern float DAT_145a67db8;

void FUN_142a86b50()
{
    DAT_145a67db8 = DAT_145a67db0;
}
}   // namespace f4m_142a86b50

// @f4 0x142a86b70
namespace f4m_142a86b70 {
extern "C" void* DAT_1458d0898;
extern "C" char DAT_145a66dd0;
extern "C" void* FUN_1420419c0(void* p);
extern "C" void FUN_142043cf0(void* p, const char* name, void (*fn)(), int flags);
extern "C" void FUN_140b819c0();

void FUN_142a86b70()
{
    void* p = DAT_1458d0898;
    if (!p) {
        p = FUN_1420419c0(&DAT_145a66dd0);
        DAT_1458d0898 = p;
    }
    FUN_142043cf0(p, "PauseMenu", FUN_140b819c0, 0);
}
}   // namespace f4m_142a86b70

// @f4 0x142a86bb0
namespace f4m_142a86bb0 {
extern float DAT_145a67dc4;
extern float DAT_145a67de0;
extern float DAT_145a67de4;
extern float DAT_145a67de8;

// Fills three global settings from one at startup.
void FUN_142a86bb0()
{
    DAT_145a67de0 = DAT_145a67dc4;
    DAT_145a67de4 = DAT_145a67dc4;
    DAT_145a67de8 = DAT_145a67dc4;
}
}   // namespace f4m_142a86bb0

// @f4 0x142a86be0
namespace f4m_142a86be0 {
extern float DAT_143780d04;
extern float DAT_145a67dd0;
extern float DAT_145a67dd4;
extern float DAT_145a67dd8;

// Fills three global settings from one at startup.
void FUN_142a86be0()
{
    DAT_145a67dd0 = DAT_143780d04;
    DAT_145a67dd4 = DAT_143780d04;
    DAT_145a67dd8 = DAT_143780d04;
}
}   // namespace f4m_142a86be0

// @f4 0x142a86c10
namespace f4m_142a86c10 {
extern unsigned char DAT_1438cd038[];
void FUN_142bce530();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a86c10() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bce530);
}
}   // namespace f4m_142a86c10

// @f4 0x142a86c40
namespace f4m_142a86c40 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a86c40()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a86c40

// @f4 0x142a86c50
namespace f4m_142a86c50 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a86c50()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a86c50

// @f4 0x142a86ca0
namespace f4m_142a86ca0 {
void FUN_142936bcc(void (*)());
void FUN_142bce590();

void FUN_142a86ca0()
{
    FUN_142936bcc(FUN_142bce590);
}
}   // namespace f4m_142a86ca0

// @f4 0x142a86cb0
namespace f4m_142a86cb0 {
void FUN_142936bcc(void (*)());
void FUN_142bce5a0();

void FUN_142a86cb0()
{
    FUN_142936bcc(FUN_142bce5a0);
}
}   // namespace f4m_142a86cb0

// @f4 0x142a86cc0
namespace f4m_142a86cc0 {
void FUN_142936bcc(void (*)());
void FUN_142bce5b0();

void FUN_142a86cc0()
{
    FUN_142936bcc(FUN_142bce5b0);
}
}   // namespace f4m_142a86cc0

// @f4 0x142a86cd0
namespace f4m_142a86cd0 {
void FUN_142936bcc(void (*)());
void FUN_142bce5c0();

void FUN_142a86cd0()
{
    FUN_142936bcc(FUN_142bce5c0);
}
}   // namespace f4m_142a86cd0

// @f4 0x142a86ce0
namespace f4m_142a86ce0 {
void FUN_142936bcc(void (*)());
void FUN_142bce5d0();

void FUN_142a86ce0()
{
    FUN_142936bcc(FUN_142bce5d0);
}
}   // namespace f4m_142a86ce0

// @f4 0x142a86cf0
namespace f4m_142a86cf0 {
void FUN_142936bcc(void (*)());
void FUN_142bce5e0();

void FUN_142a86cf0()
{
    FUN_142936bcc(FUN_142bce5e0);
}
}   // namespace f4m_142a86cf0

// @f4 0x142a86d00
namespace f4m_142a86d00 {
struct BSFixedString;
extern BSFixedString DAT_145a67e28;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bce5f0();
int FUN_142936bcc(void (*function)());

// Builds the global "$LeaveMinigame" string and schedules its release.  src: STRING "$LeaveMinigame"
int FUN_142a86d00()
{
    FUN_141b42740(&DAT_145a67e28, "$LeaveMinigame");
    return FUN_142936bcc(FUN_142bce5f0);
}
}   // namespace f4m_142a86d00

// @f4 0x142a86d30
namespace f4m_142a86d30 {
struct GlobalObject;
extern GlobalObject DAT_145a67e20;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bce600();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a86d30()
{
    FUN_141b41ca0(&DAT_145a67e20);
    return FUN_142936bcc(FUN_142bce600);
}
}   // namespace f4m_142a86d30

// @f4 0x142a86d50
namespace f4m_142a86d50 {
extern float DAT_145a67e08;
extern float DAT_145a67e14;

// Derives one global setting from another at startup.
void FUN_142a86d50()
{
    DAT_145a67e14 = DAT_145a67e08 * 15.0f;
}
}   // namespace f4m_142a86d50

// @f4 0x142a86d70
namespace f4m_142a86d70 {
extern float DAT_143780f18;
extern float DAT_145a67e08;

void FUN_142a86d70()
{
    DAT_145a67e08 = DAT_143780f18;
}
}   // namespace f4m_142a86d70

// @f4 0x142a86d90
namespace f4m_142a86d90 {
extern unsigned char DAT_145a67e00[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a86d90()
{
	FUN_1414a5bf0(DAT_145a67e00, 0);
}
}   // namespace f4m_142a86d90

// @f4 0x142a86da0
namespace f4m_142a86da0 {
extern float DAT_143780f4c;
extern float DAT_145a67e1c;

// Derives one global setting from another at startup.
void FUN_142a86da0()
{
    DAT_145a67e1c = 1.0f / DAT_143780f4c;
}
}   // namespace f4m_142a86da0

// @f4 0x142a86dc0
namespace f4m_142a86dc0 {
extern float DAT_145a67e14;
extern float DAT_145a67e18;

void FUN_142a86dc0()
{
    DAT_145a67e18 = DAT_145a67e14;
}
}   // namespace f4m_142a86dc0

// @f4 0x142a86de0
namespace f4m_142a86de0 {
extern float DAT_145a67e08;
extern float DAT_145a67e0c;

void FUN_142a86de0()
{
    DAT_145a67e0c = DAT_145a67e08;
}
}   // namespace f4m_142a86de0

// @f4 0x142a86e00
namespace f4m_142a86e00 {
extern float DAT_145a67e08;
extern float DAT_145a67e10;

void FUN_142a86e00()
{
    DAT_145a67e10 = DAT_145a67e08;
}
}   // namespace f4m_142a86e00

// @f4 0x142a86e20
namespace f4m_142a86e20 {
extern "C" void* DAT_1458d0898;
extern "C" char DAT_145a66dd0;
extern "C" void* FUN_1420419c0(void* p);
extern "C" void FUN_142043cf0(void* p, const char* name, void (*fn)(), int flags);
extern "C" void FUN_140b848e0();

void FUN_142a86e20()
{
    void* p = DAT_1458d0898;
    if (!p) {
        p = FUN_1420419c0(&DAT_145a66dd0);
        DAT_1458d0898 = p;
    }
    FUN_142043cf0(p, "PipboyHolotapeMenu", FUN_140b848e0, 0);
}
}   // namespace f4m_142a86e20

// @f4 0x142a86e60
namespace f4m_142a86e60 {
extern "C" void* DAT_1458d0898;
extern "C" char DAT_145a66dd0;
extern "C" void* FUN_1420419c0(void* p);
extern "C" void FUN_142043cf0(void* p, const char* name, void (*fn)(), int flags);
extern "C" void FUN_140b84960();

void FUN_142a86e60()
{
    void* p = DAT_1458d0898;
    if (!p) {
        p = FUN_1420419c0(&DAT_145a66dd0);
        DAT_1458d0898 = p;
    }
    FUN_142043cf0(p, "TerminalHolotapeMenu", FUN_140b84960, 0);
}
}   // namespace f4m_142a86e60

// @f4 0x142a86ea0
namespace f4m_142a86ea0 {
extern float DAT_145a67e1c;
extern float DAT_145a67e50;
extern float DAT_145a67e54;
extern float DAT_145a67e58;

// Fills three global settings from one at startup.
void FUN_142a86ea0()
{
    DAT_145a67e50 = DAT_145a67e1c;
    DAT_145a67e54 = DAT_145a67e1c;
    DAT_145a67e58 = DAT_145a67e1c;
}
}   // namespace f4m_142a86ea0

// @f4 0x142a86ed0
namespace f4m_142a86ed0 {
extern float DAT_143780f4c;
extern float DAT_145a67e40;
extern float DAT_145a67e44;
extern float DAT_145a67e48;

// Fills three global settings from one at startup.
void FUN_142a86ed0()
{
    DAT_145a67e40 = DAT_143780f4c;
    DAT_145a67e44 = DAT_143780f4c;
    DAT_145a67e48 = DAT_143780f4c;
}
}   // namespace f4m_142a86ed0

// @f4 0x142a86f00
namespace f4m_142a86f00 {
extern unsigned char DAT_1438cd038[];
void FUN_142bce610();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a86f00() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bce610);
}
}   // namespace f4m_142a86f00

// @f4 0x142a86f30
namespace f4m_142a86f30 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a86f30()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a86f30

// @f4 0x142a86f40
namespace f4m_142a86f40 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a86f40()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a86f40

// @f4 0x142a86f90
namespace f4m_142a86f90 {
void FUN_142936bcc(void (*)());
void FUN_142bce670();

void FUN_142a86f90()
{
    FUN_142936bcc(FUN_142bce670);
}
}   // namespace f4m_142a86f90

// @f4 0x142a86fa0
namespace f4m_142a86fa0 {
void FUN_142936bcc(void (*)());
void FUN_142bce680();

void FUN_142a86fa0()
{
    FUN_142936bcc(FUN_142bce680);
}
}   // namespace f4m_142a86fa0

// @f4 0x142a86fb0
namespace f4m_142a86fb0 {
void FUN_142936bcc(void (*)());
void FUN_142bce690();

void FUN_142a86fb0()
{
    FUN_142936bcc(FUN_142bce690);
}
}   // namespace f4m_142a86fb0

// @f4 0x142a86fc0
namespace f4m_142a86fc0 {
extern float DAT_145a67e78;
extern float DAT_145a67e84;

// Derives one global setting from another at startup.
void FUN_142a86fc0()
{
    DAT_145a67e84 = DAT_145a67e78 * 15.0f;
}
}   // namespace f4m_142a86fc0

// @f4 0x142a86fe0
namespace f4m_142a86fe0 {
extern float DAT_143781210;
extern float DAT_145a67e78;

void FUN_142a86fe0()
{
    DAT_145a67e78 = DAT_143781210;
}
}   // namespace f4m_142a86fe0
