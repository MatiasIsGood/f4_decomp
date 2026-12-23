// src/f4staging/f4blk_142b30000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xlocale>

// @f4 0x142b38020
namespace f4m_142b38020 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 DAT_1458d0810;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b38020()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.rows[0][0] = 1.0f;
    DAT_1458d0810.rows[1][1] = 1.0f;
    DAT_1458d0810.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b38020

// @f4 0x142b38060
namespace f4m_142b38060 {
void FUN_142c01c00();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b38060()
{
    FUN_142936bcc(FUN_142c01c00);
}
}   // namespace f4m_142b38060

// @f4 0x142b38070
namespace f4m_142b38070 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 DAT_1458d0810;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b38070()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.rows[0][0] = 1.0f;
    DAT_1458d0810.rows[1][1] = 1.0f;
    DAT_1458d0810.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b38070

// @f4 0x142b380b0
namespace f4m_142b380b0 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 DAT_1458d0810;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b380b0()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.rows[0][0] = 1.0f;
    DAT_1458d0810.rows[1][1] = 1.0f;
    DAT_1458d0810.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b380b0

// @f4 0x142b380f0
namespace f4m_142b380f0 {
void FUN_142c01c20();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b380f0()
{
    FUN_142936bcc(FUN_142c01c20);
}
}   // namespace f4m_142b380f0

// @f4 0x142b38100
namespace f4m_142b38100 {
void FUN_142c01c30();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b38100()
{
    FUN_142936bcc(FUN_142c01c30);
}
}   // namespace f4m_142b38100

// @f4 0x142b382e0
namespace f4m_142b382e0 {
void DAT_142c01d40();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b382e0()
{
    return FUN_142936bcc(DAT_142c01d40);
}
}   // namespace f4m_142b382e0

// @f4 0x142b382f0
namespace f4m_142b382f0 {
void DAT_142c01d50();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b382f0()
{
    return FUN_142936bcc(DAT_142c01d50);
}
}   // namespace f4m_142b382f0

// @f4 0x142b38300
namespace f4m_142b38300 {
void DAT_142c01d60();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b38300()
{
    return FUN_142936bcc(DAT_142c01d60);
}
}   // namespace f4m_142b38300

// @f4 0x142b38310
namespace f4m_142b38310 {
extern std::locale::id DAT_145a73890;
extern std::locale::id DAT_145a73898;

// src: Imported std::locale::id constructor.
extern std::locale::id* (*const PTR_142c17798)(std::locale::id* facetId, size_t value);

void FUN_142b38310()
{
    PTR_142c17798(&DAT_145a73890, 0);
}

void FUN_142b38320()
{
    PTR_142c17798(&DAT_145a73898, 0);
}
}   // namespace f4m_142b38310

// @f4 0x142b38330
namespace f4m_142b38330 {
extern float DAT_146593c6c;
extern float DAT_142c52e94;
extern float DAT_146593c34;

void FUN_142b38330()
{
	DAT_146593c34 = DAT_142c52e94 * DAT_146593c6c;
}
}   // namespace f4m_142b38330

// @f4 0x142b38350
namespace f4m_142b38350 {
extern float DAT_146593c6c;
extern float DAT_142c5617c;
extern float DAT_146593c1c;

void FUN_142b38350()
{
	DAT_146593c1c = DAT_142c5617c * DAT_146593c6c;
}
}   // namespace f4m_142b38350

// @f4 0x142b38370
namespace f4m_142b38370 {
extern float DAT_146593c6c;
extern float DAT_142d39f80;
extern float DAT_146593c48;

void FUN_142b38370()
{
	DAT_146593c48 = DAT_142d39f80 * DAT_146593c6c;
}
}   // namespace f4m_142b38370

// @f4 0x142b38390
namespace f4m_142b38390 {
extern float DAT_146593c6c;
extern float DAT_142d2bb88;
extern float DAT_146593c4c;

void FUN_142b38390()
{
	DAT_146593c4c = DAT_142d2bb88 * DAT_146593c6c;
}
}   // namespace f4m_142b38390

// @f4 0x142b383b0
namespace f4m_142b383b0 {
extern float DAT_146593c6c;
extern float DAT_142c494e8;
extern float DAT_146593c28;

void FUN_142b383b0()
{
	DAT_146593c28 = DAT_142c494e8 * DAT_146593c6c;
}
}   // namespace f4m_142b383b0

// @f4 0x142b383d0
namespace f4m_142b383d0 {
extern float DAT_146593c6c;
extern float DAT_142c54434;
extern float DAT_146593c2c;

void FUN_142b383d0()
{
	DAT_146593c2c = DAT_142c54434 * DAT_146593c6c;
}
}   // namespace f4m_142b383d0

// @f4 0x142b383f0
namespace f4m_142b383f0 {
extern float DAT_1438a3170;
extern float DAT_146593c6c;

void FUN_142b383f0()
{
    DAT_146593c6c = DAT_1438a3170;
}
}   // namespace f4m_142b383f0

// @f4 0x142b38410
namespace f4m_142b38410 {
extern float DAT_146593c6c;
extern float DAT_142c97380;
extern float DAT_146593c30;

void FUN_142b38410()
{
	DAT_146593c30 = DAT_142c97380 * DAT_146593c6c;
}
}   // namespace f4m_142b38410

// @f4 0x142b38430
namespace f4m_142b38430 {
extern float DAT_146593c6c;
extern float DAT_142c6756c;
extern float DAT_146593c14;

void FUN_142b38430()
{
	DAT_146593c14 = DAT_142c6756c * DAT_146593c6c;
}
}   // namespace f4m_142b38430

// @f4 0x142b38450
namespace f4m_142b38450 {
extern float DAT_146593c6c;
extern float DAT_142c66a6c;
extern float DAT_146593c40;

void FUN_142b38450()
{
	DAT_146593c40 = DAT_142c66a6c * DAT_146593c6c;
}
}   // namespace f4m_142b38450

// @f4 0x142b38470
namespace f4m_142b38470 {
extern float DAT_146593c6c;
extern float DAT_142c9737c;
extern float DAT_146593c20;

void FUN_142b38470()
{
	DAT_146593c20 = DAT_142c9737c * DAT_146593c6c;
}
}   // namespace f4m_142b38470

// @f4 0x142b38490
namespace f4m_142b38490 {
extern float DAT_146593c6c;
extern float DAT_142c4b1b8;
extern float DAT_146593c18;

void FUN_142b38490()
{
	DAT_146593c18 = DAT_142c4b1b8 * DAT_146593c6c;
}
}   // namespace f4m_142b38490

// @f4 0x142b384b0
namespace f4m_142b384b0 {
extern float DAT_146593c6c;
extern float DAT_142c4b1c0;
extern float DAT_146593c24;

void FUN_142b384b0()
{
	DAT_146593c24 = DAT_142c4b1c0 * DAT_146593c6c;
}
}   // namespace f4m_142b384b0

// @f4 0x142b384d0
namespace f4m_142b384d0 {
extern float DAT_146593c6c;
extern float DAT_142d2bb84;
extern float DAT_146593c44;

void FUN_142b384d0()
{
	DAT_146593c44 = DAT_142d2bb84 * DAT_146593c6c;
}
}   // namespace f4m_142b384d0

// @f4 0x142b384f0
namespace f4m_142b384f0 {
extern float DAT_146593c6c;
extern float DAT_142c4cd98;
extern float DAT_146593c38;

void FUN_142b384f0()
{
	DAT_146593c38 = DAT_142c4cd98 * DAT_146593c6c;
}
}   // namespace f4m_142b384f0

// @f4 0x142b38510
namespace f4m_142b38510 {
void DAT_142c01d70();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1438a31d0 is statically initialised with the `anonymous namespace'::MusicEventSink vtable)
// Registers the exit-time destructor of that `anonymous namespace'::MusicEventSink object.
int RegisterExitDestructor_MusicEventSink()
{
    return FUN_142936bcc(DAT_142c01d70);
}
}   // namespace f4m_142b38510

// @f4 0x142b38520
namespace f4m_142b38520 {
extern void *volatile DAT_146593ca0;
extern volatile uint32_t DAT_146593ca4;
extern char DAT_146593ca8;
extern char DAT_146593cb8;
extern char DAT_146593cc0;
extern char DAT_146593cd0;
extern char DAT_146593cd8;
extern char DAT_146593ce8;
extern bool DAT_146593cf0;
extern char DAT_142c01d80;

void FUN_141b10fd0(void *object);
void FUN_141b10d00(void *object);
void FUN_142936bcc(void *object);

// src: reasoned name: initializes a group of global engine objects.
void FUN_142b38520() {
  DAT_146593ca4 = 0;
  (void)DAT_146593ca0;
  FUN_141b10fd0(&DAT_146593ca8);
  FUN_141b10d00(&DAT_146593cb8);
  FUN_141b10fd0(&DAT_146593cc0);
  FUN_141b10d00(&DAT_146593cd0);
  FUN_141b10fd0(&DAT_146593cd8);
  FUN_141b10d00(&DAT_146593ce8);
  DAT_146593cf0 = false;
  FUN_142936bcc(&DAT_142c01d80);
}
}   // namespace f4m_142b38520

// @f4 0x142b385a0
namespace f4m_142b385a0 {
extern int DAT_146593c84;

void FUN_142b385a0()
{
    DAT_146593c84 = 0;
}
}   // namespace f4m_142b385a0

// @f4 0x142b385b0
namespace f4m_142b385b0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_146593c88[];
extern unsigned char DAT_146593c98[];
void FUN_141b10d00(void*);
void FUN_141b10d50(void*, void*, int, int);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142c01d90();

void FUN_142b385b0()
{
    FUN_141b10fd0(DAT_146593c88);
    FUN_141b10d00(DAT_146593c98);
    {
        StackObj20 tmp;
        tmp.m0 = DAT_142c4a948;
        tmp.m8 = DAT_146593c88;
        FUN_141b10d50(DAT_146593c98, &tmp, 0, 8);
    }
    FUN_142936bcc(FUN_142c01d90);
}
}   // namespace f4m_142b385b0

// @f4 0x142b38610
namespace f4m_142b38610 {
extern int DAT_1438a31c8;
extern unsigned char DAT_14302dca8[];
extern unsigned char DAT_1438a318c;
extern unsigned char DAT_1438a3198[];
extern unsigned char DAT_1438a31a8[];
extern unsigned char DAT_1438a31b0[];
extern unsigned char DAT_1438a31c0[];
extern void* DAT_1438a3180;
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142c01df0();

void FUN_142b38610()
{
    FUN_141b10fd0(DAT_1438a3198);
    FUN_141b10d00(DAT_1438a31a8);
    FUN_141b10fd0(DAT_1438a31b0);
    FUN_141b10d00(DAT_1438a31c0);
    DAT_1438a3180 = DAT_14302dca8;
    DAT_1438a31c8 = 0;
    DAT_1438a318c = 0x64;
    FUN_142936bcc(FUN_142c01df0);
}
}   // namespace f4m_142b38610

// @f4 0x142b386d0
namespace f4m_142b386d0 {
extern float DAT_146593d5c;
extern float DAT_142c52e94;
extern float DAT_146593d24;

void FUN_142b386d0()
{
	DAT_146593d24 = DAT_142c52e94 * DAT_146593d5c;
}
}   // namespace f4m_142b386d0

// @f4 0x142b386f0
namespace f4m_142b386f0 {
extern float DAT_146593d5c;
extern float DAT_142c5617c;
extern float DAT_146593d0c;

void FUN_142b386f0()
{
	DAT_146593d0c = DAT_142c5617c * DAT_146593d5c;
}
}   // namespace f4m_142b386f0

// @f4 0x142b38710
namespace f4m_142b38710 {
extern float DAT_146593d5c;
extern float DAT_142d39f80;
extern float DAT_146593d38;

void FUN_142b38710()
{
	DAT_146593d38 = DAT_142d39f80 * DAT_146593d5c;
}
}   // namespace f4m_142b38710

// @f4 0x142b38730
namespace f4m_142b38730 {
extern float DAT_146593d5c;
extern float DAT_142d2bb88;
extern float DAT_146593d3c;

void FUN_142b38730()
{
	DAT_146593d3c = DAT_142d2bb88 * DAT_146593d5c;
}
}   // namespace f4m_142b38730

// @f4 0x142b38750
namespace f4m_142b38750 {
extern float DAT_146593d5c;
extern float DAT_142c494e8;
extern float DAT_146593d18;

void FUN_142b38750()
{
	DAT_146593d18 = DAT_142c494e8 * DAT_146593d5c;
}
}   // namespace f4m_142b38750

// @f4 0x142b38770
namespace f4m_142b38770 {
extern float DAT_146593d5c;
extern float DAT_142c54434;
extern float DAT_146593d1c;

void FUN_142b38770()
{
	DAT_146593d1c = DAT_142c54434 * DAT_146593d5c;
}
}   // namespace f4m_142b38770

// @f4 0x142b38790
namespace f4m_142b38790 {
extern float DAT_1438a327c;
extern float DAT_146593d5c;

void FUN_142b38790()
{
    DAT_146593d5c = DAT_1438a327c;
}
}   // namespace f4m_142b38790

// @f4 0x142b387b0
namespace f4m_142b387b0 {
extern float DAT_146593d5c;
extern float DAT_142c97380;
extern float DAT_146593d20;

void FUN_142b387b0()
{
	DAT_146593d20 = DAT_142c97380 * DAT_146593d5c;
}
}   // namespace f4m_142b387b0

// @f4 0x142b387d0
namespace f4m_142b387d0 {
extern float DAT_146593d5c;
extern float DAT_142c6756c;
extern float DAT_146593d04;

void FUN_142b387d0()
{
	DAT_146593d04 = DAT_142c6756c * DAT_146593d5c;
}
}   // namespace f4m_142b387d0

// @f4 0x142b387f0
namespace f4m_142b387f0 {
extern float DAT_146593d5c;
extern float DAT_142c66a6c;
extern float DAT_146593d30;

void FUN_142b387f0()
{
	DAT_146593d30 = DAT_142c66a6c * DAT_146593d5c;
}
}   // namespace f4m_142b387f0

// @f4 0x142b38810
namespace f4m_142b38810 {
extern float DAT_146593d5c;
extern float DAT_142c9737c;
extern float DAT_146593d10;

void FUN_142b38810()
{
	DAT_146593d10 = DAT_142c9737c * DAT_146593d5c;
}
}   // namespace f4m_142b38810

// @f4 0x142b38830
namespace f4m_142b38830 {
extern float DAT_146593d5c;
extern float DAT_142c4b1b8;
extern float DAT_146593d08;

void FUN_142b38830()
{
	DAT_146593d08 = DAT_142c4b1b8 * DAT_146593d5c;
}
}   // namespace f4m_142b38830

// @f4 0x142b38850
namespace f4m_142b38850 {
extern float DAT_146593d5c;
extern float DAT_142c4b1c0;
extern float DAT_146593d14;

void FUN_142b38850()
{
	DAT_146593d14 = DAT_142c4b1c0 * DAT_146593d5c;
}
}   // namespace f4m_142b38850

// @f4 0x142b38870
namespace f4m_142b38870 {
extern float DAT_146593d5c;
extern float DAT_142d2bb84;
extern float DAT_146593d34;

void FUN_142b38870()
{
	DAT_146593d34 = DAT_142d2bb84 * DAT_146593d5c;
}
}   // namespace f4m_142b38870

// @f4 0x142b38890
namespace f4m_142b38890 {
extern float DAT_146593d5c;
extern float DAT_142c4cd98;
extern float DAT_146593d28;

void FUN_142b38890()
{
	DAT_146593d28 = DAT_142c4cd98 * DAT_146593d5c;
}
}   // namespace f4m_142b38890

// @f4 0x142b388b0
namespace f4m_142b388b0 {
extern float DAT_146593d64;
extern float DAT_142c494e8;
extern float DAT_146593d70;

void FUN_142b388b0()
{
	DAT_146593d70 = DAT_142c494e8 * DAT_146593d64;
}
}   // namespace f4m_142b388b0

// @f4 0x142b388d0
namespace f4m_142b388d0 {
extern float DAT_1438a32d4;
extern float DAT_146593d64;

void FUN_142b388d0()
{
    DAT_146593d64 = DAT_1438a32d4;
}
}   // namespace f4m_142b388d0

// @f4 0x142b389d0
namespace f4m_142b389d0 {
extern float DAT_146593d70;
extern float DAT_146593d74;

void FUN_142b389d0()
{
    DAT_146593d74 = DAT_146593d70;
}
}   // namespace f4m_142b389d0

// @f4 0x142b38a60
namespace f4m_142b38a60 {
extern float DAT_146593d64;
extern float DAT_146593d68;

void FUN_142b38a60()
{
    DAT_146593d68 = DAT_146593d64;
}
}   // namespace f4m_142b38a60

// @f4 0x142b38a80
namespace f4m_142b38a80 {
extern float DAT_146593d64;
extern float DAT_146593d6c;

void FUN_142b38a80()
{
    DAT_146593d6c = DAT_146593d64;
}
}   // namespace f4m_142b38a80

// @f4 0x142b38b80
namespace f4m_142b38b80 {
extern float DAT_146593d80;
extern float DAT_142c494e8;
extern float DAT_146593d8c;

void FUN_142b38b80()
{
	DAT_146593d8c = DAT_142c494e8 * DAT_146593d80;
}
}   // namespace f4m_142b38b80

// @f4 0x142b38ba0
namespace f4m_142b38ba0 {
extern float DAT_1438a3644;
extern float DAT_146593d80;

void FUN_142b38ba0()
{
    DAT_146593d80 = DAT_1438a3644;
}
}   // namespace f4m_142b38ba0

// @f4 0x142b38bc0
namespace f4m_142b38bc0 {
extern int DAT_146593da0;
extern unsigned char DAT_146593d98[];
void FUN_141b10470(void*, const char*, int, int);
void FUN_1424a2bf0(void*, int);
void FUN_142936bcc(void (*)());
void FUN_142c02010();

void FUN_142b38bc0()
{
    if (DAT_146593da0 == 0)
    {
        FUN_141b10470(&DAT_146593da0, "BSPathingSolution", 0, 0);
    }
    FUN_1424a2bf0(DAT_146593d98, DAT_146593da0);
    FUN_142936bcc(FUN_142c02010);
}
}   // namespace f4m_142b38bc0

// @f4 0x142b38c80
namespace f4m_142b38c80 {
extern float DAT_146593d8c;
extern float DAT_146593d90;

void FUN_142b38c80()
{
    DAT_146593d90 = DAT_146593d8c;
}
}   // namespace f4m_142b38c80

// @f4 0x142b38ca0
namespace f4m_142b38ca0 {
extern float DAT_146593d80;
extern float DAT_146593d84;

void FUN_142b38ca0()
{
    DAT_146593d84 = DAT_146593d80;
}
}   // namespace f4m_142b38ca0

// @f4 0x142b38cc0
namespace f4m_142b38cc0 {
extern float DAT_146593d80;
extern float DAT_146593d88;

void FUN_142b38cc0()
{
    DAT_146593d88 = DAT_146593d80;
}
}   // namespace f4m_142b38cc0

// @f4 0x142b38d40
namespace f4m_142b38d40 {
extern float DAT_146593da8;
extern float DAT_142c494e8;
extern float DAT_146593db4;

void FUN_142b38d40()
{
	DAT_146593db4 = DAT_142c494e8 * DAT_146593da8;
}
}   // namespace f4m_142b38d40

// @f4 0x142b38d60
namespace f4m_142b38d60 {
extern float DAT_1438a38fc;
extern float DAT_146593da8;

void FUN_142b38d60()
{
    DAT_146593da8 = DAT_1438a38fc;
}
}   // namespace f4m_142b38d60

// @f4 0x142b38e40
namespace f4m_142b38e40 {
extern float DAT_146593db4;
extern float DAT_146593db8;

void FUN_142b38e40()
{
    DAT_146593db8 = DAT_146593db4;
}
}   // namespace f4m_142b38e40

// @f4 0x142b38ed0
namespace f4m_142b38ed0 {
extern float DAT_146593da8;
extern float DAT_146593dac;

void FUN_142b38ed0()
{
    DAT_146593dac = DAT_146593da8;
}
}   // namespace f4m_142b38ed0

// @f4 0x142b38ef0
namespace f4m_142b38ef0 {
extern float DAT_146593da8;
extern float DAT_146593db0;

void FUN_142b38ef0()
{
    DAT_146593db0 = DAT_146593da8;
}
}   // namespace f4m_142b38ef0

// @f4 0x142b38f70
namespace f4m_142b38f70 {
extern float DAT_142c48d60;
extern float DAT_1438a3a88;
extern float DAT_146593dd0;

void FUN_142b38f70()
{
	DAT_146593dd0 = DAT_142c48d60 / DAT_1438a3a88;
}
}   // namespace f4m_142b38f70

// @f4 0x142b38f90
namespace f4m_142b38f90 {
extern float DAT_146593dd0;
extern float DAT_146593df0;
extern float DAT_146593df4;
extern float DAT_146593df8;

void FUN_142b38f90()
{
	DAT_146593df0 = DAT_146593dd0;
	DAT_146593df4 = DAT_146593dd0;
	DAT_146593df8 = DAT_146593dd0;
}
}   // namespace f4m_142b38f90

// @f4 0x142b38fc0
namespace f4m_142b38fc0 {
extern float DAT_1438a3a88;
extern float DAT_146593de0;
extern float DAT_146593de4;
extern float DAT_146593de8;

void FUN_142b38fc0()
{
	DAT_146593de0 = DAT_1438a3a88;
	DAT_146593de4 = DAT_1438a3a88;
	DAT_146593de8 = DAT_1438a3a88;
}
}   // namespace f4m_142b38fc0

// @f4 0x142b38ff0
namespace f4m_142b38ff0 {
extern float DAT_146593e80;
extern float DAT_142c494e8;
extern float DAT_146593e8c;

void FUN_142b38ff0()
{
	DAT_146593e8c = DAT_142c494e8 * DAT_146593e80;
}
}   // namespace f4m_142b38ff0
