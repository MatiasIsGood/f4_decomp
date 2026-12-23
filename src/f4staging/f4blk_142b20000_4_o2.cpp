// src/f4staging/f4blk_142b20000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142b24010
namespace f4m_142b24010 {
extern void* DAT_143866658;
extern void* DAT_1438714f8;
extern void* DAT_143871528;
extern void* DAT_143871558;
extern void* DAT_143871588;
extern void* DAT_1438715b8;
extern void* DAT_1438715e8;
extern void* DAT_143871618;
extern void* DAT_143871648;
extern void* DAT_143871678;
extern void* DAT_1438716a8;
extern void* DAT_1438716d8;
extern void* DAT_143871708;
extern void* DAT_143871738;
extern void* DAT_143871768;
extern void* DAT_143871798;
extern void* DAT_1438717c8;
extern void* DAT_1438717f8;
extern void* DAT_143871828;
extern void* DAT_143871858;

void* FUN_142b24010()
{
    DAT_1438714f8 = DAT_143866658;
    DAT_143871528 = DAT_143866658;
    DAT_143871558 = DAT_143866658;
    DAT_143871588 = DAT_143866658;
    DAT_1438715b8 = DAT_143866658;
    DAT_1438715e8 = DAT_143866658;
    DAT_143871618 = DAT_143866658;
    DAT_143871648 = DAT_143866658;
    DAT_143871678 = DAT_143866658;
    DAT_1438716a8 = DAT_143866658;
    DAT_1438716d8 = DAT_143866658;
    DAT_143871708 = DAT_143866658;
    DAT_143871738 = DAT_143866658;
    DAT_143871768 = DAT_143866658;
    DAT_143871798 = DAT_143866658;
    DAT_1438717c8 = DAT_143866658;
    DAT_1438717f8 = DAT_143866658;
    DAT_143871828 = DAT_143866658;
    DAT_143871858 = DAT_143866658;
    return DAT_143866658;
}
}   // namespace f4m_142b24010

// @f4 0x142b240a0
namespace f4m_142b240a0 {
extern void* DAT_143866658;
extern void* DAT_143870808;
extern void* DAT_143870838;
extern void* DAT_143870868;
extern void* DAT_143870898;
extern void* DAT_1438708c8;
extern void* DAT_1438708f8;
extern void* DAT_143870928;
extern void* DAT_143870958;
extern void* DAT_143870988;
extern void* DAT_1438709b8;
extern void* DAT_1438709e8;
extern void* DAT_143870a18;
extern void* DAT_143870a48;
extern void* DAT_143870a78;
extern void* DAT_143870aa8;
extern void* DAT_143870ad8;
extern void* DAT_143870b08;
extern void* DAT_143870b38;
extern void* DAT_143870b68;

void* FUN_142b240a0()
{
    DAT_143870808 = DAT_143866658;
    DAT_143870838 = DAT_143866658;
    DAT_143870868 = DAT_143866658;
    DAT_143870898 = DAT_143866658;
    DAT_1438708c8 = DAT_143866658;
    DAT_1438708f8 = DAT_143866658;
    DAT_143870928 = DAT_143866658;
    DAT_143870958 = DAT_143866658;
    DAT_143870988 = DAT_143866658;
    DAT_1438709b8 = DAT_143866658;
    DAT_1438709e8 = DAT_143866658;
    DAT_143870a18 = DAT_143866658;
    DAT_143870a48 = DAT_143866658;
    DAT_143870a78 = DAT_143866658;
    DAT_143870aa8 = DAT_143866658;
    DAT_143870ad8 = DAT_143866658;
    DAT_143870b08 = DAT_143866658;
    DAT_143870b38 = DAT_143866658;
    DAT_143870b68 = DAT_143866658;
    return DAT_143866658;
}
}   // namespace f4m_142b240a0

// @f4 0x142b24130
namespace f4m_142b24130 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b24130()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b24130

// @f4 0x142b24170
namespace f4m_142b24170 {
struct Matrix_142b24170 {
    float m[4][4];
};
extern Matrix_142b24170 DAT_1465819b0;

// Sets the global matrix at 0x1465819b0 to the identity.
void FUN_142b24170()
{
    memset(&DAT_1465819b0, 0, sizeof(DAT_1465819b0));
    DAT_1465819b0.m[0][0] = 1.0f;
    DAT_1465819b0.m[1][1] = 1.0f;
    DAT_1465819b0.m[2][2] = 1.0f;
    DAT_1465819b0.m[3][3] = 1.0f;
}
}   // namespace f4m_142b24170

// @f4 0x142b241c0
namespace f4m_142b241c0 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b241c0()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b241c0

// @f4 0x142b24200
namespace f4m_142b24200 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b24200()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b24200

// @f4 0x142b243a0
namespace f4m_142b243a0 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b243a0()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b243a0

// @f4 0x142b243e0
namespace f4m_142b243e0 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b243e0()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b243e0

// @f4 0x142b24420
namespace f4m_142b24420 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b24420()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b24420

// @f4 0x142b24460
namespace f4m_142b24460 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b24460()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b24460

// @f4 0x142b244a0
namespace f4m_142b244a0 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b244a0()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b244a0

// @f4 0x142b244e0
namespace f4m_142b244e0 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b244e0()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b244e0

// @f4 0x142b24520
namespace f4m_142b24520 {
void FUN_142c01810();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b24520()
{
    FUN_142936bcc(FUN_142c01810);
}
}   // namespace f4m_142b24520

// @f4 0x142b24530
namespace f4m_142b24530 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b24530()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b24530

// @f4 0x142b24570
namespace f4m_142b24570 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b24570()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b24570

// @f4 0x142b245b0
namespace f4m_142b245b0 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b245b0()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b245b0

// @f4 0x142b245f0
namespace f4m_142b245f0 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b245f0()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b245f0

// @f4 0x142b24630
namespace f4m_142b24630 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b24630()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b24630

// @f4 0x142b24670
namespace f4m_142b24670 {
extern unsigned char DAT_142eeaf38[];
extern void* DAT_146591ad0;
void FUN_1421cb720(void*, int);
void FUN_142936bcc(void (*)());
void FUN_142c01850();

void FUN_142b24670()
{
    FUN_1421cb720(&DAT_146591ad0, 1);
    DAT_146591ad0 = DAT_142eeaf38;
    FUN_142936bcc(FUN_142c01850);
}
}   // namespace f4m_142b24670

// @f4 0x142b246b0
namespace f4m_142b246b0 {
extern unsigned char DAT_142eeaf50[];
extern void* DAT_146591a70;
void FUN_1421cb720(void*, int);
void FUN_142936bcc(void (*)());
void FUN_142c01860();

void FUN_142b246b0()
{
    FUN_1421cb720(&DAT_146591a70, 3);
    DAT_146591a70 = DAT_142eeaf50;
    FUN_142936bcc(FUN_142c01860);
}
}   // namespace f4m_142b246b0

// @f4 0x142b246f0
namespace f4m_142b246f0 {
extern unsigned char DAT_142eeaf38[];
extern void* DAT_146591b00;
void FUN_1421cb720(void*, int);
void FUN_142936bcc(void (*)());
void FUN_142c01870();

void FUN_142b246f0()
{
    FUN_1421cb720(&DAT_146591b00, 9);
    DAT_146591b00 = DAT_142eeaf38;
    FUN_142936bcc(FUN_142c01870);
}
}   // namespace f4m_142b246f0

// @f4 0x142b24730
namespace f4m_142b24730 {
extern unsigned char DAT_142eeaf68[];
extern void* DAT_146591af0;
void FUN_1421cb720(void*, int);
void FUN_142936bcc(void (*)());
void FUN_142c01880();

void FUN_142b24730()
{
    FUN_1421cb720(&DAT_146591af0, 4);
    DAT_146591af0 = DAT_142eeaf68;
    FUN_142936bcc(FUN_142c01880);
}
}   // namespace f4m_142b24730

// @f4 0x142b24770
namespace f4m_142b24770 {
extern unsigned char DAT_142eeaf50[];
extern void* DAT_146591ac0;
void FUN_1421cb720(void*, int);
void FUN_142936bcc(void (*)());
void FUN_142c01890();

void FUN_142b24770()
{
    FUN_1421cb720(&DAT_146591ac0, 0xa);
    DAT_146591ac0 = DAT_142eeaf50;
    FUN_142936bcc(FUN_142c01890);
}
}   // namespace f4m_142b24770

// @f4 0x142b247b0
namespace f4m_142b247b0 {
extern unsigned char DAT_142eeaf80[];
extern void* DAT_146591aa0;
void FUN_1421cb720(void*, int);
void FUN_142936bcc(void (*)());
void FUN_142c018a0();

void FUN_142b247b0()
{
    FUN_1421cb720(&DAT_146591aa0, 8);
    DAT_146591aa0 = DAT_142eeaf80;
    FUN_142936bcc(FUN_142c018a0);
}
}   // namespace f4m_142b247b0

// @f4 0x142b247f0
namespace f4m_142b247f0 {
extern unsigned char DAT_142eeaf50[];
extern void* DAT_146591ab0;
void FUN_1421cb720(void*, int);
void FUN_142936bcc(void (*)());
void FUN_142c018b0();

void FUN_142b247f0()
{
    FUN_1421cb720(&DAT_146591ab0, 6);
    DAT_146591ab0 = DAT_142eeaf50;
    FUN_142936bcc(FUN_142c018b0);
}
}   // namespace f4m_142b247f0

// @f4 0x142b24830
namespace f4m_142b24830 {
extern unsigned char DAT_142eeaf50[];
extern void* DAT_146591a80;
void FUN_1421cb720(void*, int);
void FUN_142936bcc(void (*)());
void FUN_142c018c0();

void FUN_142b24830()
{
    FUN_1421cb720(&DAT_146591a80, 2);
    DAT_146591a80 = DAT_142eeaf50;
    FUN_142936bcc(FUN_142c018c0);
}
}   // namespace f4m_142b24830

// @f4 0x142b24870
namespace f4m_142b24870 {
extern unsigned char DAT_142eeaf50[];
extern void* DAT_146591a90;
void FUN_1421cb720(void*, int);
void FUN_142936bcc(void (*)());
void FUN_142c018d0();

void FUN_142b24870()
{
    FUN_1421cb720(&DAT_146591a90, 7);
    DAT_146591a90 = DAT_142eeaf50;
    FUN_142936bcc(FUN_142c018d0);
}
}   // namespace f4m_142b24870

// @f4 0x142b248b0
namespace f4m_142b248b0 {
extern unsigned char DAT_142eeaf50[];
extern void* DAT_146591ae0;
void FUN_1421cb720(void*, int);
void FUN_142936bcc(void (*)());
void FUN_142c018e0();

void FUN_142b248b0()
{
    FUN_1421cb720(&DAT_146591ae0, 5);
    DAT_146591ae0 = DAT_142eeaf50;
    FUN_142936bcc(FUN_142c018e0);
}
}   // namespace f4m_142b248b0

// @f4 0x142b248f0
namespace f4m_142b248f0 {
extern unsigned char DAT_142eeaf38[];
extern void* DAT_146591b10;
void FUN_1421cb720(void*, int);
void FUN_142936bcc(void (*)());
void FUN_142c018f0();

void FUN_142b248f0()
{
    FUN_1421cb720(&DAT_146591b10, 0);
    DAT_146591b10 = DAT_142eeaf38;
    FUN_142936bcc(FUN_142c018f0);
}
}   // namespace f4m_142b248f0

// @f4 0x142b24920
namespace f4m_142b24920 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b24920()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b24920

// @f4 0x142b24960
namespace f4m_142b24960 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b24960()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b24960

// @f4 0x142b249a0
namespace f4m_142b249a0 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b249a0()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b249a0

// @f4 0x142b249e0
namespace f4m_142b249e0 {
struct Matrix_142b24170 {
    float m[4][4];
};
extern Matrix_142b24170 DAT_1465819b0;

// Sets the global matrix at 0x1465819b0 to the identity (the same code as FUN_142b24170).
void FUN_142b249e0()
{
    memset(&DAT_1465819b0, 0, sizeof(DAT_1465819b0));
    DAT_1465819b0.m[0][0] = 1.0f;
    DAT_1465819b0.m[1][1] = 1.0f;
    DAT_1465819b0.m[2][2] = 1.0f;
    DAT_1465819b0.m[3][3] = 1.0f;
}
}   // namespace f4m_142b249e0

// @f4 0x142b24a30
namespace f4m_142b24a30 {
void FUN_142c01900();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b24a30()
{
    FUN_142936bcc(FUN_142c01900);
}
}   // namespace f4m_142b24a30

// @f4 0x142b24a40
namespace f4m_142b24a40 {
void FUN_142c01910();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b24a40()
{
    FUN_142936bcc(FUN_142c01910);
}
}   // namespace f4m_142b24a40

// @f4 0x142b24a50
namespace f4m_142b24a50 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b24a50()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b24a50

// @f4 0x142b24a90
namespace f4m_142b24a90 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b24a90()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b24a90

// @f4 0x142b24ad0
namespace f4m_142b24ad0 {
void FUN_142c01930();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b24ad0()
{
    FUN_142936bcc(FUN_142c01930);
}
}   // namespace f4m_142b24ad0

// @f4 0x142b24ae0
namespace f4m_142b24ae0 {
void FUN_142c01950();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b24ae0()
{
    FUN_142936bcc(FUN_142c01950);
}
}   // namespace f4m_142b24ae0

// @f4 0x142b24af0
namespace f4m_142b24af0 {
void FUN_142c01970();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b24af0()
{
    FUN_142936bcc(FUN_142c01970);
}
}   // namespace f4m_142b24af0

// @f4 0x142b24b00
namespace f4m_142b24b00 {
void FUN_142c01990();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b24b00()
{
    FUN_142936bcc(FUN_142c01990);
}
}   // namespace f4m_142b24b00

// @f4 0x142b24b10
namespace f4m_142b24b10 {
void FUN_142c019b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b24b10()
{
    FUN_142936bcc(FUN_142c019b0);
}
}   // namespace f4m_142b24b10

// @f4 0x142b24b20
namespace f4m_142b24b20 {
void FUN_142c019d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b24b20()
{
    FUN_142936bcc(FUN_142c019d0);
}
}   // namespace f4m_142b24b20

// @f4 0x142b24b30
namespace f4m_142b24b30 {
void FUN_142c019f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b24b30()
{
    FUN_142936bcc(FUN_142c019f0);
}
}   // namespace f4m_142b24b30

// @f4 0x142b24b40
namespace f4m_142b24b40 {
void FUN_142c01a10();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b24b40()
{
    FUN_142936bcc(FUN_142c01a10);
}
}   // namespace f4m_142b24b40

// @f4 0x142b24b50
namespace f4m_142b24b50 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b24b50()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b24b50

// @f4 0x142b24b90
namespace f4m_142b24b90 {
struct Object;

struct Object
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
    float mc; // +0xc
    float m10; // +0x10
    float m14; // +0x14
    float m18; // +0x18
    float m1c; // +0x1c
};

extern float DAT_1436d4300;
extern float DAT_1436d4304;
extern float DAT_1436d4308;
extern float DAT_1436d430c;
extern float DAT_1436d4310;
extern float DAT_1436d4314;
extern float DAT_1436d4318;
extern float DAT_1436d431c;
extern unsigned char DAT_143872fd4;
extern unsigned char DAT_143873038[];

void* FUN_142b24b90()
{
    Object* sub;
    auto t1 = (uint8_t*)DAT_143873038;
    sub = (Object*)(t1 + ((__int64)(DAT_143872fd4 << 4)));
    sub->m0 = DAT_1436d4300;
    sub->m4 = DAT_1436d4304;
    sub->m8 = DAT_1436d4308;
    sub->mc = DAT_1436d430c;
    sub->m10 = DAT_1436d4310;
    sub->m14 = DAT_1436d4314;
    sub->m18 = DAT_1436d4318;
    sub->m1c = DAT_1436d431c;
    return DAT_143873038;
}
}   // namespace f4m_142b24b90

// @f4 0x142b24c10
namespace f4m_142b24c10 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b24c10()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b24c10

// @f4 0x142b24c50
namespace f4m_142b24c50 {
extern int DAT_142f27ddc;
extern int DAT_1438999c0;

void FUN_142b24c50()
{
	DAT_1438999c0 = DAT_142f27ddc;
}
}   // namespace f4m_142b24c50

// @f4 0x142b24c60
namespace f4m_142b24c60 {
extern int DAT_142f28ec8;
extern int DAT_143899a20;

void FUN_142b24c60()
{
	DAT_143899a20 = DAT_142f28ec8;
}
}   // namespace f4m_142b24c60

// @f4 0x142b24c70
namespace f4m_142b24c70 {
extern int DAT_142f2874c;
extern int DAT_1438999f0;

void FUN_142b24c70()
{
	DAT_1438999f0 = DAT_142f2874c;
}
}   // namespace f4m_142b24c70

// @f4 0x142b24c80
namespace f4m_142b24c80 {
extern int DAT_142fa9c34;
extern int DAT_143897b30;

void FUN_142b24c80()
{
	DAT_143897b30 = DAT_142fa9c34;
}
}   // namespace f4m_142b24c80

// @f4 0x142b24c90
namespace f4m_142b24c90 {
extern int DAT_142fac7fc;
extern int DAT_143897cb0;

void FUN_142b24c90()
{
	DAT_143897cb0 = DAT_142fac7fc;
}
}   // namespace f4m_142b24c90

// @f4 0x142b24ca0
namespace f4m_142b24ca0 {
extern uint32_t DAT_142fae16c;
extern uint32_t DAT_143897dd0;

void FUN_142b24ca0() { DAT_143897dd0 = DAT_142fae16c; }
}   // namespace f4m_142b24ca0

// @f4 0x142b24cb0
namespace f4m_142b24cb0 {
extern int DAT_142faeb84;
extern int DAT_143897e60;

void FUN_142b24cb0()
{
	DAT_143897e60 = DAT_142faeb84;
}
}   // namespace f4m_142b24cb0

// @f4 0x142b24cc0
namespace f4m_142b24cc0 {
extern int DAT_142faeb8c;
extern int DAT_143897ec0;

void FUN_142b24cc0()
{
	DAT_143897ec0 = DAT_142faeb8c;
}
}   // namespace f4m_142b24cc0

// @f4 0x142b24cd0
namespace f4m_142b24cd0 {
extern int DAT_142faeb88;
extern int DAT_143897e90;

void FUN_142b24cd0()
{
	DAT_143897e90 = DAT_142faeb88;
}
}   // namespace f4m_142b24cd0

// @f4 0x142b24ce0
namespace f4m_142b24ce0 {
extern int DAT_142fae68c;
extern int DAT_143897e30;

void FUN_142b24ce0()
{
	DAT_143897e30 = DAT_142fae68c;
}
}   // namespace f4m_142b24ce0

// @f4 0x142b24cf0
namespace f4m_142b24cf0 {
extern int DAT_142fae688;
extern int DAT_143897e00;

void FUN_142b24cf0()
{
	DAT_143897e00 = DAT_142fae688;
}
}   // namespace f4m_142b24cf0

// @f4 0x142b24d00
namespace f4m_142b24d00 {
extern int DAT_142fadcb4;
extern int DAT_143897d40;

void FUN_142b24d00()
{
	DAT_143897d40 = DAT_142fadcb4;
}
}   // namespace f4m_142b24d00

// @f4 0x142b24d10
namespace f4m_142b24d10 {
extern int DAT_142fae164;
extern int DAT_143897da0;

void FUN_142b24d10()
{
	DAT_143897da0 = DAT_142fae164;
}
}   // namespace f4m_142b24d10

// @f4 0x142b24d20
namespace f4m_142b24d20 {
extern int DAT_142fadcb8;
extern int DAT_143897d70;

void FUN_142b24d20()
{
	DAT_143897d70 = DAT_142fadcb8;
}
}   // namespace f4m_142b24d20

// @f4 0x142b24d30
namespace f4m_142b24d30 {
extern int DAT_142fad1dc;
extern int DAT_143897d10;

void FUN_142b24d30()
{
	DAT_143897d10 = DAT_142fad1dc;
}
}   // namespace f4m_142b24d30

// @f4 0x142b24d40
namespace f4m_142b24d40 {
extern int DAT_142facc98;
extern int DAT_143897ce0;

void FUN_142b24d40()
{
	DAT_143897ce0 = DAT_142facc98;
}
}   // namespace f4m_142b24d40

// @f4 0x142b24d50
namespace f4m_142b24d50 {
extern int DAT_142fab3bc;
extern int DAT_143897bf0;

void FUN_142b24d50()
{
	DAT_143897bf0 = DAT_142fab3bc;
}
}   // namespace f4m_142b24d50

// @f4 0x142b24d60
namespace f4m_142b24d60 {
extern int DAT_142fac278;
extern int DAT_143897c80;

void FUN_142b24d60()
{
	DAT_143897c80 = DAT_142fac278;
}
}   // namespace f4m_142b24d60

// @f4 0x142b24d70
namespace f4m_142b24d70 {
extern int DAT_142fabdfc;
extern int DAT_143897c50;

void FUN_142b24d70()
{
	DAT_143897c50 = DAT_142fabdfc;
}
}   // namespace f4m_142b24d70

// @f4 0x142b24d80
namespace f4m_142b24d80 {
extern int DAT_142fab8b8;
extern int DAT_143897c20;

void FUN_142b24d80()
{
	DAT_143897c20 = DAT_142fab8b8;
}
}   // namespace f4m_142b24d80

// @f4 0x142b24d90
namespace f4m_142b24d90 {
extern int DAT_142faaeb8;
extern int DAT_143897bc0;

void FUN_142b24d90()
{
	DAT_143897bc0 = DAT_142faaeb8;
}
}   // namespace f4m_142b24d90

// @f4 0x142b24da0
namespace f4m_142b24da0 {
extern int DAT_142faa4e8;
extern int DAT_143897b90;

void FUN_142b24da0()
{
	DAT_143897b90 = DAT_142faa4e8;
}
}   // namespace f4m_142b24da0

// @f4 0x142b24db0
namespace f4m_142b24db0 {
extern int DAT_142fa9c38;
extern int DAT_143897b60;

void FUN_142b24db0()
{
	DAT_143897b60 = DAT_142fa9c38;
}
}   // namespace f4m_142b24db0

// @f4 0x142b24dc0
namespace f4m_142b24dc0 {
extern int DAT_142fb4fa8;
extern int DAT_143898250;

void FUN_142b24dc0()
{
	DAT_143898250 = DAT_142fb4fa8;
}
}   // namespace f4m_142b24dc0

// @f4 0x142b24dd0
namespace f4m_142b24dd0 {
extern int DAT_142fb679c;
extern int DAT_1438983d0;

void FUN_142b24dd0()
{
	DAT_1438983d0 = DAT_142fb679c;
}
}   // namespace f4m_142b24dd0

// @f4 0x142b24de0
namespace f4m_142b24de0 {
extern int DAT_142fb7a68;
extern int DAT_1438984f0;

void FUN_142b24de0()
{
	DAT_1438984f0 = DAT_142fb7a68;
}
}   // namespace f4m_142b24de0

// @f4 0x142b24df0
namespace f4m_142b24df0 {
extern int DAT_142fb7f68;
extern int DAT_143898580;

void FUN_142b24df0()
{
	DAT_143898580 = DAT_142fb7f68;
}
}   // namespace f4m_142b24df0

// @f4 0x142b24e00
namespace f4m_142b24e00 {
extern int DAT_142fb8814;
extern int DAT_1438985e0;

void FUN_142b24e00()
{
	DAT_1438985e0 = DAT_142fb8814;
}
}   // namespace f4m_142b24e00

// @f4 0x142b24e10
namespace f4m_142b24e10 {
extern int DAT_142fb7f6c;
extern int DAT_1438985b0;

void FUN_142b24e10()
{
	DAT_1438985b0 = DAT_142fb7f6c;
}
}   // namespace f4m_142b24e10

// @f4 0x142b24e20
namespace f4m_142b24e20 {
extern int DAT_142fb7f64;
extern int DAT_143898550;

void FUN_142b24e20()
{
	DAT_143898550 = DAT_142fb7f64;
}
}   // namespace f4m_142b24e20

// @f4 0x142b24e30
namespace f4m_142b24e30 {
extern int DAT_142fb7a6c;
extern int DAT_143898520;

void FUN_142b24e30()
{
	DAT_143898520 = DAT_142fb7a6c;
}
}   // namespace f4m_142b24e30

// @f4 0x142b24e40
namespace f4m_142b24e40 {
extern int DAT_142fb7648;
extern int DAT_143898460;

void FUN_142b24e40()
{
	DAT_143898460 = DAT_142fb7648;
}
}   // namespace f4m_142b24e40

// @f4 0x142b24e50
namespace f4m_142b24e50 {
extern int DAT_142fb7a64;
extern int DAT_1438984c0;

void FUN_142b24e50()
{
	DAT_1438984c0 = DAT_142fb7a64;
}
}   // namespace f4m_142b24e50

// @f4 0x142b24e60
namespace f4m_142b24e60 {
extern int DAT_142fb764c;
extern int DAT_143898490;

void FUN_142b24e60()
{
	DAT_143898490 = DAT_142fb764c;
}
}   // namespace f4m_142b24e60

// @f4 0x142b24e70
namespace f4m_142b24e70 {
extern int DAT_142fb7644;
extern int DAT_143898430;

void FUN_142b24e70()
{
	DAT_143898430 = DAT_142fb7644;
}
}   // namespace f4m_142b24e70

// @f4 0x142b24e80
namespace f4m_142b24e80 {
extern int DAT_142fb718c;
extern int DAT_143898400;

void FUN_142b24e80()
{
    DAT_143898400 = DAT_142fb718c;
}
}   // namespace f4m_142b24e80

// @f4 0x142b24e90
namespace f4m_142b24e90 {
extern int DAT_142fb58ac;
extern int DAT_143898310;

void FUN_142b24e90()
{
	DAT_143898310 = DAT_142fb58ac;
}
}   // namespace f4m_142b24e90

// @f4 0x142b24ea0
namespace f4m_142b24ea0 {
extern int DAT_142fb623c;
extern int DAT_1438983a0;

void FUN_142b24ea0()
{
	DAT_1438983a0 = DAT_142fb623c;
}
}   // namespace f4m_142b24ea0

// @f4 0x142b24eb0
namespace f4m_142b24eb0 {
extern int DAT_142fb6238;
extern int DAT_143898370;

void FUN_142b24eb0()
{
	DAT_143898370 = DAT_142fb6238;
}
}   // namespace f4m_142b24eb0

// @f4 0x142b24ec0
namespace f4m_142b24ec0 {
extern int DAT_142fb6234;
extern int DAT_143898340;

void FUN_142b24ec0()
{
	DAT_143898340 = DAT_142fb6234;
}
}   // namespace f4m_142b24ec0

// @f4 0x142b24ed0
namespace f4m_142b24ed0 {
extern int DAT_142fb58a8;
extern int DAT_1438982e0;

void FUN_142b24ed0()
{
	DAT_1438982e0 = DAT_142fb58a8;
}
}   // namespace f4m_142b24ed0

// @f4 0x142b24ee0
namespace f4m_142b24ee0 {
extern int DAT_142fb58a4;
extern int DAT_1438982b0;

void FUN_142b24ee0()
{
	DAT_1438982b0 = DAT_142fb58a4;
}
}   // namespace f4m_142b24ee0

// @f4 0x142b24ef0
namespace f4m_142b24ef0 {
extern int DAT_142fb4fac;
extern int DAT_143898280;

void FUN_142b24ef0()
{
	DAT_143898280 = DAT_142fb4fac;
}
}   // namespace f4m_142b24ef0

// @f4 0x142b24f00
namespace f4m_142b24f00 {
extern int DAT_142fb881c;
extern int DAT_143898610;

void FUN_142b24f00()
{
	DAT_143898610 = DAT_142fb881c;
}
}   // namespace f4m_142b24f00

// @f4 0x142b24f10
namespace f4m_142b24f10 {
extern int DAT_142fbb124;
extern int DAT_143898790;

void FUN_142b24f10()
{
	DAT_143898790 = DAT_142fbb124;
}
}   // namespace f4m_142b24f10

// @f4 0x142b24f20
namespace f4m_142b24f20 {
extern int DAT_142fbc638;
extern int DAT_1438988b0;

void FUN_142b24f20()
{
	DAT_1438988b0 = DAT_142fbc638;
}
}   // namespace f4m_142b24f20

// @f4 0x142b24f30
namespace f4m_142b24f30 {
extern int DAT_142fbd0d8;
extern int DAT_143898940;

void FUN_142b24f30()
{
	DAT_143898940 = DAT_142fbd0d8;
}
}   // namespace f4m_142b24f30

// @f4 0x142b24f40
namespace f4m_142b24f40 {
extern int DAT_142fbd4b4;
extern int DAT_1438989a0;

void FUN_142b24f40()
{
	DAT_1438989a0 = DAT_142fbd4b4;
}
}   // namespace f4m_142b24f40

// @f4 0x142b24f50
namespace f4m_142b24f50 {
extern int DAT_142fbd0dc;
extern int DAT_143898970;

void FUN_142b24f50()
{
	DAT_143898970 = DAT_142fbd0dc;
}
}   // namespace f4m_142b24f50

// @f4 0x142b24f60
namespace f4m_142b24f60 {
extern int DAT_142fbd0d4;
extern int DAT_143898910;

void FUN_142b24f60()
{
	DAT_143898910 = DAT_142fbd0d4;
}
}   // namespace f4m_142b24f60

// @f4 0x142b24f70
namespace f4m_142b24f70 {
extern int DAT_142fbc63c;
extern int DAT_1438988e0;

void FUN_142b24f70()
{
	DAT_1438988e0 = DAT_142fbc63c;
}
}   // namespace f4m_142b24f70

// @f4 0x142b24f80
namespace f4m_142b24f80 {
extern int DAT_142fbc138;
extern int DAT_143898820;

void FUN_142b24f80()
{
	DAT_143898820 = DAT_142fbc138;
}
}   // namespace f4m_142b24f80

// @f4 0x142b24f90
namespace f4m_142b24f90 {
extern int DAT_142fbc634;
extern int DAT_143898880;

void FUN_142b24f90()
{
	DAT_143898880 = DAT_142fbc634;
}
}   // namespace f4m_142b24f90

// @f4 0x142b24fa0
namespace f4m_142b24fa0 {
extern int DAT_142fbc13c;
extern int DAT_143898850;

void FUN_142b24fa0()
{
	DAT_143898850 = DAT_142fbc13c;
}
}   // namespace f4m_142b24fa0

// @f4 0x142b24fb0
namespace f4m_142b24fb0 {
extern int DAT_142fbb12c;
extern int DAT_1438987f0;

void FUN_142b24fb0()
{
	DAT_1438987f0 = DAT_142fbb12c;
}
}   // namespace f4m_142b24fb0

// @f4 0x142b24fc0
namespace f4m_142b24fc0 {
extern int DAT_142fbb128;
extern int DAT_1438987c0;

void FUN_142b24fc0()
{
	DAT_1438987c0 = DAT_142fbb128;
}
}   // namespace f4m_142b24fc0

// @f4 0x142b24fd0
namespace f4m_142b24fd0 {
extern int DAT_142fb97dc;
extern int DAT_1438986d0;

void FUN_142b24fd0()
{
	DAT_1438986d0 = DAT_142fb97dc;
}
}   // namespace f4m_142b24fd0

// @f4 0x142b24fe0
namespace f4m_142b24fe0 {
extern int DAT_142fbaad8;
extern int DAT_143898760;

void FUN_142b24fe0()
{
	DAT_143898760 = DAT_142fbaad8;
}
}   // namespace f4m_142b24fe0

// @f4 0x142b24ff0
namespace f4m_142b24ff0 {
extern int DAT_142fbaad4;
extern int DAT_143898730;

void FUN_142b24ff0()
{
	DAT_143898730 = DAT_142fbaad4;
}
}   // namespace f4m_142b24ff0
