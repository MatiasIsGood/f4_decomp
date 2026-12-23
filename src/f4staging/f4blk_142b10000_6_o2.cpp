// src/f4staging/f4blk_142b10000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142b16010
namespace f4m_142b16010 {
extern float DAT_14657d3f4;
extern float DAT_14657d3ac;

// Derives one global setting from another at startup.
void FUN_142b16010()
{
    DAT_14657d3ac = DAT_14657d3f4 * 60.0f;
}
}   // namespace f4m_142b16010

// @f4 0x142b16030
namespace f4m_142b16030 {
extern float DAT_14657d3f4;
extern float DAT_14657d3cc;

// Derives one global setting from another at startup.
void FUN_142b16030()
{
    DAT_14657d3cc = DAT_14657d3f4 * 75.0f;
}
}   // namespace f4m_142b16030

// @f4 0x142b16050
namespace f4m_142b16050 {
extern float DAT_14657d3f4;
extern float DAT_14657d3c0;

// Derives one global setting from another at startup.
void FUN_142b16050()
{
    DAT_14657d3c0 = DAT_14657d3f4 * 90.0f;
}
}   // namespace f4m_142b16050

// @f4 0x142b16070
namespace f4m_142b16070 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b16070()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b16070

// @f4 0x142b160b0
namespace f4m_142b160b0 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b160b0()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b160b0

// @f4 0x142b160f0
namespace f4m_142b160f0 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b160f0()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b160f0

// @f4 0x142b16130
namespace f4m_142b16130 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142177f10();
};

extern void (Handler::*DAT_14657dab0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16130()
{
    DAT_14657dab0 = &Handler::FUN_142177f10;
}
}   // namespace f4m_142b16130

// @f4 0x142b16160
namespace f4m_142b16160 {
struct HavokCreateFlags
{
    HavokCreateFlags() : value(0) {}
    int value;
    int reserved;
};

struct HavokCreateEntry
{
    void* (*create)();
    HavokCreateFlags flags;
};

void* FUN_142179380();

extern HavokCreateEntry DAT_14657dad0;

// src: reasoned name (static initializer storing a create function and cleared flags)
void InitHavokCreateEntry_14657dad0()
{
    HavokCreateEntry entry = {FUN_142179380, HavokCreateFlags()};
    DAT_14657dad0 = entry;
}
}   // namespace f4m_142b16160

// @f4 0x142b16190
namespace f4m_142b16190 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_14217a880();
};

extern void (Handler::*DAT_14657daf0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16190()
{
    DAT_14657daf0 = &Handler::FUN_14217a880;
}
}   // namespace f4m_142b16190

// @f4 0x142b161c0
namespace f4m_142b161c0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1421a5df0();
};

extern void (Handler::*DAT_14657da80)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b161c0()
{
    DAT_14657da80 = &Handler::FUN_1421a5df0;
}
}   // namespace f4m_142b161c0

// @f4 0x142b161f0
namespace f4m_142b161f0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_14217e220();
};

extern void (Handler::*DAT_14657d4c0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b161f0()
{
    DAT_14657d4c0 = &Handler::FUN_14217e220;
}
}   // namespace f4m_142b161f0

// @f4 0x142b16220
namespace f4m_142b16220 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_14217d760();
};

extern void (Handler::*DAT_14657d4d0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16220()
{
    DAT_14657d4d0 = &Handler::FUN_14217d760;
}
}   // namespace f4m_142b16220

// @f4 0x142b16250
namespace f4m_142b16250 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_14217ec30();
};

extern void (Handler::*DAT_14657d4e0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16250()
{
    DAT_14657d4e0 = &Handler::FUN_14217ec30;
}
}   // namespace f4m_142b16250

// @f4 0x142b16280
namespace f4m_142b16280 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_14217dcd0();
};

extern void (Handler::*DAT_14657d4f0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16280()
{
    DAT_14657d4f0 = &Handler::DAT_14217dcd0;
}
}   // namespace f4m_142b16280

// @f4 0x142b162b0
namespace f4m_142b162b0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_14217dc40();
};

extern void (Handler::*DAT_14657d500)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b162b0()
{
    DAT_14657d500 = &Handler::DAT_14217dc40;
}
}   // namespace f4m_142b162b0

// @f4 0x142b162e0
namespace f4m_142b162e0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_14217dcf0();
};

extern void (Handler::*DAT_14657d510)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b162e0()
{
    DAT_14657d510 = &Handler::FUN_14217dcf0;
}
}   // namespace f4m_142b162e0

// @f4 0x142b16310
namespace f4m_142b16310 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_14217ecf0();
};

extern void (Handler::*DAT_14657d520)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16310()
{
    DAT_14657d520 = &Handler::FUN_14217ecf0;
}
}   // namespace f4m_142b16310

// @f4 0x142b16340
namespace f4m_142b16340 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142175650();
};

extern void (Handler::*DAT_14657d530)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16340()
{
    DAT_14657d530 = &Handler::FUN_142175650;
}
}   // namespace f4m_142b16340

// @f4 0x142b16370
namespace f4m_142b16370 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142175810();
};

extern void (Handler::*DAT_14657d540)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16370()
{
    DAT_14657d540 = &Handler::FUN_142175810;
}
}   // namespace f4m_142b16370

// @f4 0x142b163a0
namespace f4m_142b163a0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_14217f410();
};

extern void (Handler::*DAT_14657d4a0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b163a0()
{
    DAT_14657d4a0 = &Handler::DAT_14217f410;
}
}   // namespace f4m_142b163a0

// @f4 0x142b163d0
namespace f4m_142b163d0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142175720();
};

extern void (Handler::*DAT_14657d5a0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b163d0()
{
    DAT_14657d5a0 = &Handler::FUN_142175720;
}
}   // namespace f4m_142b163d0

// @f4 0x142b16400
namespace f4m_142b16400 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142175120();
};

extern void (Handler::*DAT_14657d5b0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16400()
{
    DAT_14657d5b0 = &Handler::FUN_142175120;
}
}   // namespace f4m_142b16400

// @f4 0x142b16430
namespace f4m_142b16430 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1421753a0();
};

extern void (Handler::*DAT_14657d5c0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16430()
{
    DAT_14657d5c0 = &Handler::FUN_1421753a0;
}
}   // namespace f4m_142b16430

// @f4 0x142b16460
namespace f4m_142b16460 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142174fe0();
};

extern void (Handler::*DAT_14657d5d0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16460()
{
    DAT_14657d5d0 = &Handler::FUN_142174fe0;
}
}   // namespace f4m_142b16460

// @f4 0x142b16490
namespace f4m_142b16490 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142175070();
};

extern void (Handler::*DAT_14657d5e0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16490()
{
    DAT_14657d5e0 = &Handler::FUN_142175070;
}
}   // namespace f4m_142b16490

// @f4 0x142b164c0
namespace f4m_142b164c0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1421751a0();
};

extern void (Handler::*DAT_14657d5f0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b164c0()
{
    DAT_14657d5f0 = &Handler::FUN_1421751a0;
}
}   // namespace f4m_142b164c0

// @f4 0x142b164f0
namespace f4m_142b164f0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1421752f0();
};

extern void (Handler::*DAT_14657d600)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b164f0()
{
    DAT_14657d600 = &Handler::FUN_1421752f0;
}
}   // namespace f4m_142b164f0

// @f4 0x142b16520
namespace f4m_142b16520 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142175430();
};

extern void (Handler::*DAT_14657d610)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16520()
{
    DAT_14657d610 = &Handler::FUN_142175430;
}
}   // namespace f4m_142b16520

// @f4 0x142b16550
namespace f4m_142b16550 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142175250();
};

extern void (Handler::*DAT_14657d620)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16550()
{
    DAT_14657d620 = &Handler::FUN_142175250;
}
}   // namespace f4m_142b16550

// @f4 0x142b16580
namespace f4m_142b16580 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1421754f0();
};

extern void (Handler::*DAT_14657d630)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16580()
{
    DAT_14657d630 = &Handler::FUN_1421754f0;
}
}   // namespace f4m_142b16580

// @f4 0x142b165b0
namespace f4m_142b165b0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1421754e0();
};

extern void (Handler::*DAT_14657d640)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b165b0()
{
    DAT_14657d640 = &Handler::DAT_1421754e0;
}
}   // namespace f4m_142b165b0

// @f4 0x142b165e0
namespace f4m_142b165e0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1421a5390();
};

extern void (Handler::*DAT_14657d730)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b165e0()
{
    DAT_14657d730 = &Handler::DAT_1421a5390;
}
}   // namespace f4m_142b165e0

// @f4 0x142b16610
namespace f4m_142b16610 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1421a6910();
};

extern void (Handler::*DAT_14657d750)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16610()
{
    DAT_14657d750 = &Handler::DAT_1421a6910;
}
}   // namespace f4m_142b16610

// @f4 0x142b16640
namespace f4m_142b16640 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1421a4600();
};

extern void (Handler::*DAT_14657d770)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16640()
{
    DAT_14657d770 = &Handler::DAT_1421a4600;
}
}   // namespace f4m_142b16640

// @f4 0x142b16670
namespace f4m_142b16670 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1421a58a0();
};

extern void (Handler::*DAT_14657d790)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16670()
{
    DAT_14657d790 = &Handler::DAT_1421a58a0;
}
}   // namespace f4m_142b16670

// @f4 0x142b166a0
namespace f4m_142b166a0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1421a68a0();
};

extern void (Handler::*DAT_14657d7b0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b166a0()
{
    DAT_14657d7b0 = &Handler::DAT_1421a68a0;
}
}   // namespace f4m_142b166a0

// @f4 0x142b166d0
namespace f4m_142b166d0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1421a7460();
};

extern void (Handler::*DAT_14657d7d0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b166d0()
{
    DAT_14657d7d0 = &Handler::DAT_1421a7460;
}
}   // namespace f4m_142b166d0

// @f4 0x142b16700
namespace f4m_142b16700 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1421a6690();
};

extern void (Handler::*DAT_14657d7f0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16700()
{
    DAT_14657d7f0 = &Handler::DAT_1421a6690;
}
}   // namespace f4m_142b16700

// @f4 0x142b16730
namespace f4m_142b16730 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1421a53e0();
};

extern void (Handler::*DAT_14657d810)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16730()
{
    DAT_14657d810 = &Handler::FUN_1421a53e0;
}
}   // namespace f4m_142b16730

// @f4 0x142b16760
namespace f4m_142b16760 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1421a6960();
};

extern void (Handler::*DAT_14657d830)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16760()
{
    DAT_14657d830 = &Handler::FUN_1421a6960;
}
}   // namespace f4m_142b16760

// @f4 0x142b16790
namespace f4m_142b16790 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1421a4650();
};

extern void (Handler::*DAT_14657d850)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16790()
{
    DAT_14657d850 = &Handler::FUN_1421a4650;
}
}   // namespace f4m_142b16790

// @f4 0x142b167c0
namespace f4m_142b167c0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1421a58f0();
};

extern void (Handler::*DAT_14657d870)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b167c0()
{
    DAT_14657d870 = &Handler::DAT_1421a58f0;
}
}   // namespace f4m_142b167c0

// @f4 0x142b167f0
namespace f4m_142b167f0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1421a68f0();
};

extern void (Handler::*DAT_14657d890)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b167f0()
{
    DAT_14657d890 = &Handler::DAT_1421a68f0;
}
}   // namespace f4m_142b167f0

// @f4 0x142b16820
namespace f4m_142b16820 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1421a74b0();
};

extern void (Handler::*DAT_14657d8b0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16820()
{
    DAT_14657d8b0 = &Handler::DAT_1421a74b0;
}
}   // namespace f4m_142b16820

// @f4 0x142b16850
namespace f4m_142b16850 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1421a66e0();
};

extern void (Handler::*DAT_14657d8d0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16850()
{
    DAT_14657d8d0 = &Handler::FUN_1421a66e0;
}
}   // namespace f4m_142b16850

// @f4 0x142b16880
namespace f4m_142b16880 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1421a7f00();
};

extern void (Handler::*DAT_14657d8f0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16880()
{
    DAT_14657d8f0 = &Handler::DAT_1421a7f00;
}
}   // namespace f4m_142b16880

// @f4 0x142b168b0
namespace f4m_142b168b0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1421a7fa0();
};

extern void (Handler::*DAT_14657d910)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b168b0()
{
    DAT_14657d910 = &Handler::DAT_1421a7fa0;
}
}   // namespace f4m_142b168b0

// @f4 0x142b168e0
namespace f4m_142b168e0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1421a46c0();
};

extern void (Handler::*DAT_14657d920)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b168e0()
{
    DAT_14657d920 = &Handler::DAT_1421a46c0;
}
}   // namespace f4m_142b168e0

// @f4 0x142b16910
namespace f4m_142b16910 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1421a46d0();
};

extern void (Handler::*DAT_14657d930)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16910()
{
    DAT_14657d930 = &Handler::DAT_1421a46d0;
}
}   // namespace f4m_142b16910

// @f4 0x142b16940
namespace f4m_142b16940 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142175570();
};

extern void (Handler::*DAT_14657d550)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16940()
{
    DAT_14657d550 = &Handler::FUN_142175570;
}
}   // namespace f4m_142b16940

// @f4 0x142b16970
namespace f4m_142b16970 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1421755d0();
};

extern void (Handler::*DAT_14657d560)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16970()
{
    DAT_14657d560 = &Handler::FUN_1421755d0;
}
}   // namespace f4m_142b16970

// @f4 0x142b169a0
namespace f4m_142b169a0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1421756a0();
};

extern void (Handler::*DAT_14657d570)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b169a0()
{
    DAT_14657d570 = &Handler::FUN_1421756a0;
}
}   // namespace f4m_142b169a0

// @f4 0x142b169d0
namespace f4m_142b169d0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142175790();
};

extern void (Handler::*DAT_14657d580)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b169d0()
{
    DAT_14657d580 = &Handler::FUN_142175790;
}
}   // namespace f4m_142b169d0

// @f4 0x142b16a00
namespace f4m_142b16a00 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142175870();
};

extern void (Handler::*DAT_14657d590)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16a00()
{
    DAT_14657d590 = &Handler::FUN_142175870;
}
}   // namespace f4m_142b16a00

// @f4 0x142b16a30
namespace f4m_142b16a30 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1421a4500();
};

extern void (Handler::*DAT_14657e250)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16a30()
{
    DAT_14657e250 = &Handler::FUN_1421a4500;
}
}   // namespace f4m_142b16a30

// @f4 0x142b16a60
namespace f4m_142b16a60 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1421a6c90();
};

extern void (Handler::*DAT_14657e220)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16a60()
{
    DAT_14657e220 = &Handler::FUN_1421a6c90;
}
}   // namespace f4m_142b16a60

// @f4 0x142b16a90
namespace f4m_142b16a90 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1421a57f0();
};

extern void (Handler::*DAT_14657d460)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16a90()
{
    DAT_14657d460 = &Handler::FUN_1421a57f0;
}
}   // namespace f4m_142b16a90

// @f4 0x142b16ac0
namespace f4m_142b16ac0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1421a7fe0();
};

extern void (Handler::*DAT_14657d470)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16ac0()
{
    DAT_14657d470 = &Handler::FUN_1421a7fe0;
}
}   // namespace f4m_142b16ac0

// @f4 0x142b16af0
namespace f4m_142b16af0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1421a4ca0();
};

extern void (Handler::*DAT_14657d450)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16af0()
{
    DAT_14657d450 = &Handler::DAT_1421a4ca0;
}
}   // namespace f4m_142b16af0

// @f4 0x142b16b20
namespace f4m_142b16b20 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1421a5e00();
};

extern void (Handler::*DAT_14657e430)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16b20()
{
    DAT_14657e430 = &Handler::FUN_1421a5e00;
}
}   // namespace f4m_142b16b20

// @f4 0x142b16b50
namespace f4m_142b16b50 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1421a5840();
};

extern void (Handler::*DAT_14657e3e0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16b50()
{
    DAT_14657e3e0 = &Handler::FUN_1421a5840;
}
}   // namespace f4m_142b16b50

// @f4 0x142b16b80
namespace f4m_142b16b80 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1421a7350();
};

extern void (Handler::*DAT_14657da70)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16b80()
{
    DAT_14657da70 = &Handler::FUN_1421a7350;
}
}   // namespace f4m_142b16b80

// @f4 0x142b16bb0
namespace f4m_142b16bb0 {
struct HandlerBase {
    virtual void HandleEvent();
};

struct EventReceiver {
    virtual void ReceiveEvent();
};

struct CallbackTarget : HandlerBase, EventReceiver {
    void FUN_1421a8560();
};

typedef void (CallbackTarget::*EventCallback)();
extern "C" EventCallback DAT_14657e1e0;

void FUN_142b16bb0()
{
    DAT_14657e1e0 = &CallbackTarget::FUN_1421a8560;
}
}   // namespace f4m_142b16bb0

// @f4 0x142b16be0
namespace f4m_142b16be0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_14217f480();
};

extern void (Handler::*DAT_14657e1f0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16be0()
{
    DAT_14657e1f0 = &Handler::DAT_14217f480;
}
}   // namespace f4m_142b16be0

// @f4 0x142b16c10
namespace f4m_142b16c10 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_14217e580();
};

extern void (Handler::*DAT_14657e200)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16c10()
{
    DAT_14657e200 = &Handler::FUN_14217e580;
}
}   // namespace f4m_142b16c10

// @f4 0x142b16c40
namespace f4m_142b16c40 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1421a64f0();
};

extern void (Handler::*DAT_14657e1d0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16c40()
{
    DAT_14657e1d0 = &Handler::FUN_1421a64f0;
}
}   // namespace f4m_142b16c40

// @f4 0x142b16c70
namespace f4m_142b16c70 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1421a5870();
};

extern void (Handler::*DAT_14657dbd0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16c70()
{
    DAT_14657dbd0 = &Handler::DAT_1421a5870;
}
}   // namespace f4m_142b16c70

// @f4 0x142b16ca0
namespace f4m_142b16ca0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1421a5910();
};

extern void (Handler::*DAT_14657dbe0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16ca0()
{
    DAT_14657dbe0 = &Handler::DAT_1421a5910;
}
}   // namespace f4m_142b16ca0

// @f4 0x142b16cd0
namespace f4m_142b16cd0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1421a69d0();
};

extern void (Handler::*DAT_14657dbf0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16cd0()
{
    DAT_14657dbf0 = &Handler::DAT_1421a69d0;
}
}   // namespace f4m_142b16cd0

// @f4 0x142b16d00
namespace f4m_142b16d00 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1421a5d00();
};

extern void (Handler::*DAT_14657dc00)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16d00()
{
    DAT_14657dc00 = &Handler::DAT_1421a5d00;
}
}   // namespace f4m_142b16d00

// @f4 0x142b16d30
namespace f4m_142b16d30 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1421a4b00();
};

extern void (Handler::*DAT_14657dc20)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16d30()
{
    DAT_14657dc20 = &Handler::DAT_1421a4b00;
}
}   // namespace f4m_142b16d30

// @f4 0x142b16d60
namespace f4m_142b16d60 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1421a4e60();
};

extern void (Handler::*DAT_14657dc30)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16d60()
{
    DAT_14657dc30 = &Handler::DAT_1421a4e60;
}
}   // namespace f4m_142b16d60

// @f4 0x142b16d90
namespace f4m_142b16d90 {
struct HavokCreateFlags
{
    HavokCreateFlags() : value(0) {}
    int value;
    int reserved;
};

struct HavokCreateEntry
{
    void* (*create)();
    HavokCreateFlags flags;
};

void* FUN_1421a7df0();

extern HavokCreateEntry DAT_14657dbc0;

// src: reasoned name (static initializer storing a create function and cleared flags)
void FUN_142b16d90()
{
    HavokCreateEntry entry = {FUN_1421a7df0, HavokCreateFlags()};
    DAT_14657dbc0 = entry;
}
}   // namespace f4m_142b16d90

// @f4 0x142b16dc0
namespace f4m_142b16dc0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1421a7d50();
};

extern void (Handler::*DAT_14657df00)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16dc0()
{
    DAT_14657df00 = &Handler::DAT_1421a7d50;
}
}   // namespace f4m_142b16dc0

// @f4 0x142b16df0
namespace f4m_142b16df0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142172f40();
};

extern void (Handler::*DAT_14657df30)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16df0()
{
    DAT_14657df30 = &Handler::FUN_142172f40;
}
}   // namespace f4m_142b16df0

// @f4 0x142b16e20
namespace f4m_142b16e20 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1421a4ad0();
};

extern void (Handler::*DAT_14657df40)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16e20()
{
    DAT_14657df40 = &Handler::DAT_1421a4ad0;
}
}   // namespace f4m_142b16e20

// @f4 0x142b16e50
namespace f4m_142b16e50 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_14217a5a0();
};

extern void (Handler::*DAT_14657def0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16e50()
{
    DAT_14657def0 = &Handler::FUN_14217a5a0;
}
}   // namespace f4m_142b16e50

// @f4 0x142b16e80
namespace f4m_142b16e80 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_14217e740();
};

extern void (Handler::*DAT_14657dc80)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16e80()
{
    DAT_14657dc80 = &Handler::FUN_14217e740;
}
}   // namespace f4m_142b16e80

// @f4 0x142b16eb0
namespace f4m_142b16eb0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142171b80();
};

extern void (Handler::*DAT_14657dce0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16eb0()
{
    DAT_14657dce0 = &Handler::FUN_142171b80;
}
}   // namespace f4m_142b16eb0

// @f4 0x142b16ee0
namespace f4m_142b16ee0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142172460();
};

extern void (Handler::*DAT_14657dd00)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16ee0()
{
    DAT_14657dd00 = &Handler::FUN_142172460;
}
}   // namespace f4m_142b16ee0

// @f4 0x142b16f10
namespace f4m_142b16f10 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1421a70f0();
};

extern void (Handler::*DAT_14657dc60)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16f10()
{
    DAT_14657dc60 = &Handler::FUN_1421a70f0;
}
}   // namespace f4m_142b16f10

// @f4 0x142b16f40
namespace f4m_142b16f40 {
struct __declspec(align(8)) CallbackState
{
    uint32_t index;
    CallbackState() : index(0) {}
};

struct CallbackBinding
{
    void (*invoke)();
    CallbackState state;
};

extern CallbackBinding DAT_14657dd70;
void FUN_1421758f0();

void FUN_142b16f40()
{
    CallbackBinding binding = { FUN_1421758f0, CallbackState() };
    DAT_14657dd70 = binding;
}
}   // namespace f4m_142b16f40

// @f4 0x142b16f70
namespace f4m_142b16f70 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142175b40();
};

extern void (Handler::*DAT_14657dd80)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16f70()
{
    DAT_14657dd80 = &Handler::FUN_142175b40;
}
}   // namespace f4m_142b16f70

// @f4 0x142b16fa0
namespace f4m_142b16fa0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142175c30();
};

extern void (Handler::*DAT_14657dd90)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16fa0()
{
    DAT_14657dd90 = &Handler::FUN_142175c30;
}
}   // namespace f4m_142b16fa0

// @f4 0x142b16fd0
namespace f4m_142b16fd0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_142176890();
};

extern void (Handler::*DAT_14657ddc0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b16fd0()
{
    DAT_14657ddc0 = &Handler::DAT_142176890;
}
}   // namespace f4m_142b16fd0
