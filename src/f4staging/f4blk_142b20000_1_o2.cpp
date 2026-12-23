// src/f4staging/f4blk_142b20000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142b21010
namespace f4m_142b21010 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_14225a050();
};

extern void (Handler::*DAT_146580130)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b21010()
{
    DAT_146580130 = &Handler::FUN_14225a050;
}
}   // namespace f4m_142b21010

// @f4 0x142b21040
namespace f4m_142b21040 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142257230();
};

extern void (Handler::*DAT_1465800a0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b21040()
{
    DAT_1465800a0 = &Handler::FUN_142257230;
}
}   // namespace f4m_142b21040

// @f4 0x142b21070
namespace f4m_142b21070 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142258c70();
};

extern void (Handler::*DAT_1465801e0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b21070()
{
    DAT_1465801e0 = &Handler::FUN_142258c70;
}
}   // namespace f4m_142b21070

// @f4 0x142b210a0
namespace f4m_142b210a0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142258230();
};

extern void (Handler::*DAT_14657f9b0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b210a0()
{
    DAT_14657f9b0 = &Handler::FUN_142258230;
}
}   // namespace f4m_142b210a0

// @f4 0x142b210d0
namespace f4m_142b210d0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_14225e7d0();
};

extern void (Handler::*DAT_14657fa70)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b210d0()
{
    DAT_14657fa70 = &Handler::FUN_14225e7d0;
}
}   // namespace f4m_142b210d0

// @f4 0x142b21100
namespace f4m_142b21100 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142260d40();
};

extern void (Handler::*DAT_14657fab0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b21100()
{
    DAT_14657fab0 = &Handler::FUN_142260d40;
}
}   // namespace f4m_142b21100

// @f4 0x142b21130
namespace f4m_142b21130 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142256880();
};

extern void (Handler::*DAT_146580ad0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b21130()
{
    DAT_146580ad0 = &Handler::FUN_142256880;
}
}   // namespace f4m_142b21130

// @f4 0x142b21160
namespace f4m_142b21160 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1422583e0();
};

extern void (Handler::*DAT_14657f9c0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b21160()
{
    DAT_14657f9c0 = &Handler::FUN_1422583e0;
}
}   // namespace f4m_142b21160

// @f4 0x142b21190
namespace f4m_142b21190 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1422618d0();
};

extern void (Handler::*DAT_14657fae0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b21190()
{
    DAT_14657fae0 = &Handler::FUN_1422618d0;
}
}   // namespace f4m_142b21190

// @f4 0x142b211c0
namespace f4m_142b211c0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142259000();
};

extern void (Handler::*DAT_14657f9e0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b211c0()
{
    DAT_14657f9e0 = &Handler::FUN_142259000;
}
}   // namespace f4m_142b211c0

// @f4 0x142b211f0
namespace f4m_142b211f0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_14225a1d0();
};

extern void (Handler::*DAT_146580140)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b211f0()
{
    DAT_146580140 = &Handler::FUN_14225a1d0;
}
}   // namespace f4m_142b211f0

// @f4 0x142b21220
namespace f4m_142b21220 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1422585e0();
};

extern void (Handler::*DAT_1465801d0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b21220()
{
    DAT_1465801d0 = &Handler::FUN_1422585e0;
}
}   // namespace f4m_142b21220

// @f4 0x142b21250
namespace f4m_142b21250 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b21250()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b21250

// @f4 0x142b21290
namespace f4m_142b21290 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b21290()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b21290

// @f4 0x142b212d0
namespace f4m_142b212d0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer setting a global 3x4 matrix to identity)
void InitIdentityMatrix142b212d0()
{
    memset(DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142b212d0

// @f4 0x142b21310
namespace f4m_142b21310 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b21310()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b21310

// @f4 0x142b21350
namespace f4m_142b21350 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b21350()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b21350

// @f4 0x142b21390
namespace f4m_142b21390 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b21390()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b21390

// @f4 0x142b213d0
namespace f4m_142b213d0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1422a5100();
};

extern void (Handler::*DAT_146580e60)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b213d0()
{
    DAT_146580e60 = &Handler::DAT_1422a5100;
}
}   // namespace f4m_142b213d0

// @f4 0x142b21400
namespace f4m_142b21400 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1422a51c0();
};

extern void (Handler::*DAT_146580bc0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b21400()
{
    DAT_146580bc0 = &Handler::FUN_1422a51c0;
}
}   // namespace f4m_142b21400

// @f4 0x142b21430
namespace f4m_142b21430 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1422a5610();
};

extern void (Handler::*DAT_146580be0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b21430()
{
    DAT_146580be0 = &Handler::DAT_1422a5610;
}
}   // namespace f4m_142b21430

// @f4 0x142b21460
namespace f4m_142b21460 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1422a5630();
};

extern void (Handler::*DAT_146580c00)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b21460()
{
    DAT_146580c00 = &Handler::FUN_1422a5630;
}
}   // namespace f4m_142b21460

// @f4 0x142b21490
namespace f4m_142b21490 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1422a56b0();
};

extern void (Handler::*DAT_146580c20)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b21490()
{
    DAT_146580c20 = &Handler::DAT_1422a56b0;
}
}   // namespace f4m_142b21490

// @f4 0x142b214c0
namespace f4m_142b214c0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1422a5000();
};

extern void (Handler::*DAT_146580c40)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b214c0()
{
    DAT_146580c40 = &Handler::FUN_1422a5000;
}
}   // namespace f4m_142b214c0

// @f4 0x142b214f0
namespace f4m_142b214f0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1422a4ff0();
};

extern void (Handler::*DAT_146580bb0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b214f0()
{
    DAT_146580bb0 = &Handler::FUN_1422a4ff0;
}
}   // namespace f4m_142b214f0

// @f4 0x142b21520
namespace f4m_142b21520 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1422a5800();
};

extern void (Handler::*DAT_146580cb0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b21520()
{
    DAT_146580cb0 = &Handler::FUN_1422a5800;
}
}   // namespace f4m_142b21520

// @f4 0x142b21550
namespace f4m_142b21550 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1422a5ad0();
};

extern void (Handler::*DAT_146580cc0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b21550()
{
    DAT_146580cc0 = &Handler::DAT_1422a5ad0;
}
}   // namespace f4m_142b21550

// @f4 0x142b21580
namespace f4m_142b21580 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1422a5b50();
};

extern void (Handler::*DAT_146580cd0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b21580()
{
    DAT_146580cd0 = &Handler::DAT_1422a5b50;
}
}   // namespace f4m_142b21580

// @f4 0x142b215b0
namespace f4m_142b215b0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1422a5e80();
};

extern void (Handler::*DAT_146580cf0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b215b0()
{
    DAT_146580cf0 = &Handler::FUN_1422a5e80;
}
}   // namespace f4m_142b215b0

// @f4 0x142b215e0
namespace f4m_142b215e0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1422a5ed0();
};

extern void (Handler::*DAT_146580d00)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b215e0()
{
    DAT_146580d00 = &Handler::FUN_1422a5ed0;
}
}   // namespace f4m_142b215e0

// @f4 0x142b21610
namespace f4m_142b21610 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1422a5fc0();
};

extern void (Handler::*DAT_146580d10)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b21610()
{
    DAT_146580d10 = &Handler::DAT_1422a5fc0;
}
}   // namespace f4m_142b21610

// @f4 0x142b21640
namespace f4m_142b21640 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1422a5ff0();
};

extern void (Handler::*DAT_146580d20)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b21640()
{
    DAT_146580d20 = &Handler::FUN_1422a5ff0;
}
}   // namespace f4m_142b21640

// @f4 0x142b21670
namespace f4m_142b21670 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1422a6050();
};

extern void (Handler::*DAT_146580d30)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b21670()
{
    DAT_146580d30 = &Handler::FUN_1422a6050;
}
}   // namespace f4m_142b21670

// @f4 0x142b216a0
namespace f4m_142b216a0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1422a5f30();
};

extern void (Handler::*DAT_146580d40)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b216a0()
{
    DAT_146580d40 = &Handler::FUN_1422a5f30;
}
}   // namespace f4m_142b216a0

// @f4 0x142b216d0
namespace f4m_142b216d0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1422a6470();
};

extern void (Handler::*DAT_146580d60)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b216d0()
{
    DAT_146580d60 = &Handler::FUN_1422a6470;
}
}   // namespace f4m_142b216d0

// @f4 0x142b21700
namespace f4m_142b21700 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1422a5170();
};

extern void (Handler::*DAT_146580c60)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b21700()
{
    DAT_146580c60 = &Handler::DAT_1422a5170;
}
}   // namespace f4m_142b21700

// @f4 0x142b21730
namespace f4m_142b21730 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1422a55e0();
};

extern void (Handler::*DAT_146580c70)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b21730()
{
    DAT_146580c70 = &Handler::DAT_1422a55e0;
}
}   // namespace f4m_142b21730

// @f4 0x142b21760
namespace f4m_142b21760 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1422a56d0();
};

extern void (Handler::*DAT_146580c80)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b21760()
{
    DAT_146580c80 = &Handler::DAT_1422a56d0;
}
}   // namespace f4m_142b21760

// @f4 0x142b21790
namespace f4m_142b21790 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1422a5700();
};

extern void (Handler::*DAT_146580c90)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b21790()
{
    DAT_146580c90 = &Handler::DAT_1422a5700;
}
}   // namespace f4m_142b21790

// @f4 0x142b217c0
namespace f4m_142b217c0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1422a51a0();
};

extern void (Handler::*DAT_146580f30)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b217c0()
{
    DAT_146580f30 = &Handler::DAT_1422a51a0;
}
}   // namespace f4m_142b217c0

// @f4 0x142b217f0
namespace f4m_142b217f0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1422a60b0();
};

extern void (Handler::*DAT_146580f50)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b217f0()
{
    DAT_146580f50 = &Handler::DAT_1422a60b0;
}
}   // namespace f4m_142b217f0

// @f4 0x142b21820
namespace f4m_142b21820 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1422a6140();
};

extern void (Handler::*DAT_146580f70)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b21820()
{
    DAT_146580f70 = &Handler::FUN_1422a6140;
}
}   // namespace f4m_142b21820

// @f4 0x142b21850
namespace f4m_142b21850 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1422a60d0();
};

extern void (Handler::*DAT_146580f80)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b21850()
{
    DAT_146580f80 = &Handler::FUN_1422a60d0;
}
}   // namespace f4m_142b21850

// @f4 0x142b21880
namespace f4m_142b21880 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1422a6320();
};

extern void (Handler::*DAT_146580f90)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b21880()
{
    DAT_146580f90 = &Handler::FUN_1422a6320;
}
}   // namespace f4m_142b21880

// @f4 0x142b218b0
namespace f4m_142b218b0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1422a6400();
};

extern void (Handler::*DAT_146580fa0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b218b0()
{
    DAT_146580fa0 = &Handler::FUN_1422a6400;
}
}   // namespace f4m_142b218b0

// @f4 0x142b218e0
namespace f4m_142b218e0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1422a50e0();
};

extern void (Handler::*DAT_146580f20)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b218e0()
{
    DAT_146580f20 = &Handler::DAT_1422a50e0;
}
}   // namespace f4m_142b218e0

// @f4 0x142b21910
namespace f4m_142b21910 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1422a5850();
};

extern void (Handler::*DAT_146580e70)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b21910()
{
    DAT_146580e70 = &Handler::FUN_1422a5850;
}
}   // namespace f4m_142b21910

// @f4 0x142b21940
namespace f4m_142b21940 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1422a5110();
};

extern void (Handler::*DAT_146580e50)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b21940()
{
    DAT_146580e50 = &Handler::FUN_1422a5110;
}
}   // namespace f4m_142b21940

// @f4 0x142b21970
namespace f4m_142b21970 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1422a5240();
};

extern void (Handler::*DAT_146580bd0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b21970()
{
    DAT_146580bd0 = &Handler::FUN_1422a5240;
}
}   // namespace f4m_142b21970

// @f4 0x142b219a0
namespace f4m_142b219a0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1422a5620();
};

extern void (Handler::*DAT_146580bf0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b219a0()
{
    DAT_146580bf0 = &Handler::FUN_1422a5620;
}
}   // namespace f4m_142b219a0

// @f4 0x142b219d0
namespace f4m_142b219d0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1422a5640();
};

extern void (Handler::*DAT_146580c10)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b219d0()
{
    DAT_146580c10 = &Handler::FUN_1422a5640;
}
}   // namespace f4m_142b219d0

// @f4 0x142b21a00
namespace f4m_142b21a00 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1422a56c0();
};

extern void (Handler::*DAT_146580c30)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b21a00()
{
    DAT_146580c30 = &Handler::DAT_1422a56c0;
}
}   // namespace f4m_142b21a00

// @f4 0x142b21a30
namespace f4m_142b21a30 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422a5fa0();
};

extern void (PmfOwner::*DAT_146580d50)();

// stores a pointer to member
void FUN_142b21a30()
{
    DAT_146580d50 = &PmfOwner::FUN_1422a5fa0;
}
}   // namespace f4m_142b21a30

// @f4 0x142b21a60
namespace f4m_142b21a60 {
struct CallbackBaseFirst142b21a60 { int firstBase; };
struct CallbackBaseSecond142b21a60 { int secondBase; };
class CallbackOwner142b21a60 : public CallbackBaseFirst142b21a60, public CallbackBaseSecond142b21a60 {
public:
    void FUN_1422a66c0();
};
extern void (CallbackOwner142b21a60::*DAT_146580d80)();

void FUN_142b21a60()
{
    DAT_146580d80 = &CallbackOwner142b21a60::FUN_1422a66c0;
}
}   // namespace f4m_142b21a60

// @f4 0x142b21a90
namespace f4m_142b21a90 {
struct CallbackBaseFirst142b21a90 { int firstBase; };
struct CallbackBaseSecond142b21a90 { int secondBase; };
class CallbackOwner142b21a90 : public CallbackBaseFirst142b21a90, public CallbackBaseSecond142b21a90 {
public:
    void FUN_1422a66d0();
};
extern void (CallbackOwner142b21a90::*DAT_146580d90)();

void FUN_142b21a90()
{
    DAT_146580d90 = &CallbackOwner142b21a90::FUN_1422a66d0;
}
}   // namespace f4m_142b21a90

// @f4 0x142b21ac0
namespace f4m_142b21ac0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422a6770();
};

extern void (PmfOwner::*DAT_146580db0)();

// stores a pointer to member
void FUN_142b21ac0()
{
    DAT_146580db0 = &PmfOwner::FUN_1422a6770;
}
}   // namespace f4m_142b21ac0

// @f4 0x142b21af0
namespace f4m_142b21af0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422a68f0();
};

extern void (PmfOwner::*DAT_146580dc0)();

// stores a pointer to member
void FUN_142b21af0()
{
    DAT_146580dc0 = &PmfOwner::FUN_1422a68f0;
}
}   // namespace f4m_142b21af0

// @f4 0x142b21b20
namespace f4m_142b21b20 {
struct MovieTextField;
struct MovieValue;

typedef void (*SetTextColor)(MovieTextField*, MovieValue*, uint32_t);

struct __declspec(align(8)) CallbackState
{
    uint32_t index;
};

struct TextColorBinding
{
    SetTextColor setter;
    CallbackState state;
};

void FUN_1422a69d0(MovieTextField* field, MovieValue* receiver, uint32_t color);
extern TextColorBinding DAT_146580dd0;

void FUN_142b21b20()
{
    TextColorBinding binding;
    binding.state.index = 0;
    binding.setter = FUN_1422a69d0;
    DAT_146580dd0 = binding;
}
}   // namespace f4m_142b21b20

// @f4 0x142b21b50
namespace f4m_142b21b50 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422a6bc0();
};

extern void (PmfOwner::*DAT_146580df0)();

// stores a pointer to member
void FUN_142b21b50()
{
    DAT_146580df0 = &PmfOwner::FUN_1422a6bc0;
}
}   // namespace f4m_142b21b50

// @f4 0x142b21b80
namespace f4m_142b21b80 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422a6c10();
};

extern void (PmfOwner::*DAT_146580e00)();

// stores a pointer to member
void FUN_142b21b80()
{
    DAT_146580e00 = &PmfOwner::FUN_1422a6c10;
}
}   // namespace f4m_142b21b80

// @f4 0x142b21bb0
namespace f4m_142b21bb0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422a6e40();
};

extern void (PmfOwner::*DAT_146580e10)();

// stores a pointer to member
void FUN_142b21bb0()
{
    DAT_146580e10 = &PmfOwner::FUN_1422a6e40;
}
}   // namespace f4m_142b21bb0

// @f4 0x142b21be0
namespace f4m_142b21be0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422a6cc0();
};

extern void (PmfOwner::*DAT_146580e20)();

// stores a pointer to member
void FUN_142b21be0()
{
    DAT_146580e20 = &PmfOwner::FUN_1422a6cc0;
}
}   // namespace f4m_142b21be0

// @f4 0x142b21c10
namespace f4m_142b21c10 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422a6d80();
};

extern void (PmfOwner::*DAT_146580e30)();

// stores a pointer to member
void FUN_142b21c10()
{
    DAT_146580e30 = &PmfOwner::FUN_1422a6d80;
}
}   // namespace f4m_142b21c10

// @f4 0x142b21c40
namespace f4m_142b21c40 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422a67b0();
};

extern void (PmfOwner::*DAT_146580e40)();

// stores a pointer to member
void FUN_142b21c40()
{
    DAT_146580e40 = &PmfOwner::FUN_1422a67b0;
}
}   // namespace f4m_142b21c40

// @f4 0x142b21c70
namespace f4m_142b21c70 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422a5330();
};

extern void (PmfOwner::*DAT_146580e90)();

// stores a pointer to member
void FUN_142b21c70()
{
    DAT_146580e90 = &PmfOwner::FUN_1422a5330;
}
}   // namespace f4m_142b21c70

// @f4 0x142b21ca0
namespace f4m_142b21ca0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422a5380();
};

extern void (PmfOwner::*DAT_146580ea0)();

// stores a pointer to member
void FUN_142b21ca0()
{
    DAT_146580ea0 = &PmfOwner::FUN_1422a5380;
}
}   // namespace f4m_142b21ca0

// @f4 0x142b21cd0
namespace f4m_142b21cd0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422a53d0();
};

extern void (PmfOwner::*DAT_146580eb0)();

// stores a pointer to member
void FUN_142b21cd0()
{
    DAT_146580eb0 = &PmfOwner::FUN_1422a53d0;
}
}   // namespace f4m_142b21cd0

// @f4 0x142b21d00
namespace f4m_142b21d00 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422a5420();
};

extern void (PmfOwner::*DAT_146580ec0)();

// stores a pointer to member
void FUN_142b21d00()
{
    DAT_146580ec0 = &PmfOwner::FUN_1422a5420;
}
}   // namespace f4m_142b21d00

// @f4 0x142b21d30
namespace f4m_142b21d30 {
struct CallbackBaseFirst142b21d30 { int firstBase; };
struct CallbackBaseSecond142b21d30 { int secondBase; };
class CallbackOwner142b21d30 : public CallbackBaseFirst142b21d30, public CallbackBaseSecond142b21d30 {
public:
    void FUN_1422a5470();
};
extern void (CallbackOwner142b21d30::*DAT_146580ed0)();

void FUN_142b21d30()
{
    DAT_146580ed0 = &CallbackOwner142b21d30::FUN_1422a5470;
}
}   // namespace f4m_142b21d30

// @f4 0x142b21d60
namespace f4m_142b21d60 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422a54a0();
};

extern void (PmfOwner::*DAT_146580ee0)();

// stores a pointer to member
void FUN_142b21d60()
{
    DAT_146580ee0 = &PmfOwner::FUN_1422a54a0;
}
}   // namespace f4m_142b21d60

// @f4 0x142b21d90
namespace f4m_142b21d90 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422a54f0();
};

extern void (PmfOwner::*DAT_146580ef0)();

// stores a pointer to member
void FUN_142b21d90()
{
    DAT_146580ef0 = &PmfOwner::FUN_1422a54f0;
}
}   // namespace f4m_142b21d90

// @f4 0x142b21dc0
namespace f4m_142b21dc0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422a5540();
};

extern void (PmfOwner::*DAT_146580f00)();

// stores a pointer to member
void FUN_142b21dc0()
{
    DAT_146580f00 = &PmfOwner::FUN_1422a5540;
}
}   // namespace f4m_142b21dc0

// @f4 0x142b21df0
namespace f4m_142b21df0 {
struct CallbackBaseFirst142b21df0 { int firstBase; };
struct CallbackBaseSecond142b21df0 { int secondBase; };
class CallbackOwner142b21df0 : public CallbackBaseFirst142b21df0, public CallbackBaseSecond142b21df0 {
public:
    void FUN_1422a51b0();
};
extern void (CallbackOwner142b21df0::*DAT_146580f40)();

void FUN_142b21df0()
{
    DAT_146580f40 = &CallbackOwner142b21df0::FUN_1422a51b0;
}
}   // namespace f4m_142b21df0

// @f4 0x142b21e20
namespace f4m_142b21e20 {
struct CallbackBaseFirst142b21e20 { int firstBase; };
struct CallbackBaseSecond142b21e20 { int secondBase; };
class CallbackOwner142b21e20 : public CallbackBaseFirst142b21e20, public CallbackBaseSecond142b21e20 {
public:
    void FUN_1422a60c0();
};
extern void (CallbackOwner142b21e20::*DAT_146580f60)();

void FUN_142b21e20()
{
    DAT_146580f60 = &CallbackOwner142b21e20::FUN_1422a60c0;
}
}   // namespace f4m_142b21e20

// @f4 0x142b21e50
namespace f4m_142b21e50 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422a5050();
};

extern void (PmfOwner::*DAT_146580c50)();

// stores a pointer to member
void FUN_142b21e50()
{
    DAT_146580c50 = &PmfOwner::FUN_1422a5050;
}
}   // namespace f4m_142b21e50

// @f4 0x142b21e80
namespace f4m_142b21e80 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422a5bb0();
};

extern void (PmfOwner::*DAT_146580ce0)();

// stores a pointer to member
void FUN_142b21e80()
{
    DAT_146580ce0 = &PmfOwner::FUN_1422a5bb0;
}
}   // namespace f4m_142b21e80

// @f4 0x142b21eb0
namespace f4m_142b21eb0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422a6540();
};

extern void (PmfOwner::*DAT_146580d70)();

// stores a pointer to member
void FUN_142b21eb0()
{
    DAT_146580d70 = &PmfOwner::FUN_1422a6540;
}
}   // namespace f4m_142b21eb0

// @f4 0x142b21ee0
namespace f4m_142b21ee0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422a6a30();
};

extern void (PmfOwner::*DAT_146580de0)();

// stores a pointer to member
void FUN_142b21ee0()
{
    DAT_146580de0 = &PmfOwner::FUN_1422a6a30;
}
}   // namespace f4m_142b21ee0

// @f4 0x142b21f10
namespace f4m_142b21f10 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422a5590();
};

extern void (PmfOwner::*DAT_146580f10)();

// stores a pointer to member
void FUN_142b21f10()
{
    DAT_146580f10 = &PmfOwner::FUN_1422a5590;
}
}   // namespace f4m_142b21f10

// @f4 0x142b21f40
namespace f4m_142b21f40 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422a52e0();
};

extern void (PmfOwner::*DAT_146580e80)();

// stores a pointer to member
void FUN_142b21f40()
{
    DAT_146580e80 = &PmfOwner::FUN_1422a52e0;
}
}   // namespace f4m_142b21f40

// @f4 0x142b21f70
namespace f4m_142b21f70 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422a66e0();
};

extern void (PmfOwner::*DAT_146580da0)();

// stores a pointer to member
void FUN_142b21f70()
{
    DAT_146580da0 = &PmfOwner::FUN_1422a66e0;
}
}   // namespace f4m_142b21f70

// @f4 0x142b21fa0
namespace f4m_142b21fa0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422a5730();
};

extern void (PmfOwner::*DAT_146580ca0)();

// stores a pointer to member
void FUN_142b21fa0()
{
    DAT_146580ca0 = &PmfOwner::FUN_1422a5730;
}
}   // namespace f4m_142b21fa0

// @f4 0x142b21fd0
namespace f4m_142b21fd0 {
extern void* DAT_143866660;
extern void* DAT_14386f838;
extern void* DAT_14386f868;
extern void* DAT_14386f898;
extern void* DAT_14386f8c8;
extern void* DAT_14386f8f8;
extern void* DAT_14386f928;
extern void* DAT_14386f958;
extern void* DAT_14386f988;
extern void* DAT_14386f9b8;
extern void* DAT_14386f9e8;

void* FUN_142b21fd0()
{
    DAT_14386f838 = DAT_143866660;
    DAT_14386f868 = DAT_143866660;
    DAT_14386f898 = DAT_143866660;
    DAT_14386f8c8 = DAT_143866660;
    DAT_14386f8f8 = DAT_143866660;
    DAT_14386f928 = DAT_143866660;
    DAT_14386f958 = DAT_143866660;
    DAT_14386f988 = DAT_143866660;
    DAT_14386f9b8 = DAT_143866660;
    DAT_14386f9e8 = DAT_143866660;
    return DAT_143866660;
}
}   // namespace f4m_142b21fd0
