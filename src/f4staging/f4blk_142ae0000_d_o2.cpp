// src/f4staging/f4blk_142ae0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142aed000
namespace f4m_142aed000 {
extern float DAT_145b5bd2c;
extern float DAT_145b5bce4;

// Derives one global setting from another at startup.
void FUN_142aed000()
{
    DAT_145b5bce4 = DAT_145b5bd2c * 60.0f;
}
}   // namespace f4m_142aed000

// @f4 0x142aed020
namespace f4m_142aed020 {
extern float DAT_145b5bd2c;
extern float DAT_145b5bd04;

// Derives one global setting from another at startup.
void FUN_142aed020()
{
    DAT_145b5bd04 = DAT_145b5bd2c * 75.0f;
}
}   // namespace f4m_142aed020

// @f4 0x142aed040
namespace f4m_142aed040 {
extern float DAT_145b5bd2c;
extern float DAT_145b5bcf8;

// Derives one global setting from another at startup.
void FUN_142aed040()
{
    DAT_145b5bcf8 = DAT_145b5bd2c * 90.0f;
}
}   // namespace f4m_142aed040

// @f4 0x142aed060
namespace f4m_142aed060 {
extern unsigned char DAT_145b5bdf0[];
extern unsigned char DAT_145b5be00[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bfd420();

void FUN_142aed060()
{
    FUN_141b10fd0(DAT_145b5bdf0);
    FUN_141b10d00(DAT_145b5be00);
    FUN_142936bcc(FUN_142bfd420);
}
}   // namespace f4m_142aed060

// @f4 0x142aed090
namespace f4m_142aed090 {
extern unsigned char DAT_145b5bdc0[];
extern unsigned char DAT_145b5bdd0[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bfd480();

void FUN_142aed090()
{
    FUN_141b10fd0(DAT_145b5bdc0);
    FUN_141b10d00(DAT_145b5bdd0);
    FUN_142936bcc(FUN_142bfd480);
}
}   // namespace f4m_142aed090

// @f4 0x142aed0c0
namespace f4m_142aed0c0 {
extern unsigned char DAT_145b5be20[];
extern unsigned char DAT_145b5be30[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bfd4e0();

void FUN_142aed0c0()
{
    FUN_141b10fd0(DAT_145b5be20);
    FUN_141b10d00(DAT_145b5be30);
    FUN_142936bcc(FUN_142bfd4e0);
}
}   // namespace f4m_142aed0c0

// @f4 0x142aed0f0
namespace f4m_142aed0f0 {
extern uint32_t DAT_145b5be54;

void FUN_142aed0f0()
{
    DAT_145b5be54 = 0;
}
}   // namespace f4m_142aed0f0

// @f4 0x142aed100
namespace f4m_142aed100 {
// anonymous namespace dynamic initializer for 'SmallMotorContinuousA'  // src: PDB 1.10.155

extern unsigned char DAT_145b5be08[];
extern unsigned char DAT_145b5be18[];

void FUN_141b10d00(__int64);    // BSTArrayBase::BSTArrayBase
void FUN_141b10fd0(__int64);    // BSTArrayHeapAllocator::BSTArrayHeapAllocator
__int64 FUN_142936bcc(__int64); // register an atexit callback
void FUN_142bfd540();           // dynamic atexit destructor for 'SmallMotorContinuousA'  // src: PDB 1.10.155

__int64 FUN_142aed100()
{
    FUN_141b10fd0((__int64)DAT_145b5be08);
    FUN_141b10d00((__int64)DAT_145b5be18);
    return FUN_142936bcc((__int64)FUN_142bfd540);
}
}   // namespace f4m_142aed100

// @f4 0x142aed130
namespace f4m_142aed130 {
extern unsigned char DAT_145b5bdd8[];
extern unsigned char DAT_145b5bde8[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bfd5a0();

void FUN_142aed130()
{
    FUN_141b10fd0(DAT_145b5bdd8);
    FUN_141b10d00(DAT_145b5bde8);
    FUN_142936bcc(FUN_142bfd5a0);
}
}   // namespace f4m_142aed130

// @f4 0x142aed160
namespace f4m_142aed160 {
extern unsigned char DAT_145b5be38[];
extern unsigned char DAT_145b5be48[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bfd600();

void FUN_142aed160()
{
    FUN_141b10fd0(DAT_145b5be38);
    FUN_141b10d00(DAT_145b5be48);
    FUN_142936bcc(FUN_142bfd600);
}
}   // namespace f4m_142aed160

// @f4 0x142aed270
namespace f4m_142aed270 {
extern unsigned char DAT_145b5be70[];
void FUN_141b10910(void*);

void FUN_142aed270()
{
    FUN_141b10910(DAT_145b5be70);
}
}   // namespace f4m_142aed270

// @f4 0x142aed280
namespace f4m_142aed280 {
// dynamic initializer for 'sControlsRemapFile'  // src: PDB 1.10.155

extern unsigned DAT_1467347b4;                        // _tls_index
extern unsigned __int64 DAT_145edb528;                // INISettingCollection instance
extern unsigned char DAT_143846320[];                 // sControlsRemapFile setting
extern "C" __declspec(thread) int DAT_146a8c9c0;      // dynamic-initialization guard

void FUN_140024120();                    // initialize the INI settings collection
__int64 FUN_142936bcc(__int64);          // register an atexit callback
void FUN_142bfd6f0();                    // atexit destructor for the setting

typedef void (*AddSettingFn)(void* collection, void* setting);

__int64 FUN_142aed280()
{
    int savedGuard = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;

    FUN_140024120();

    void* collection = (void*)DAT_145edb528;
    AddSettingFn* vtable = *(AddSettingFn**)collection;
    vtable[1](collection, DAT_143846320);

    DAT_146a8c9c0 = savedGuard;

    return FUN_142936bcc((__int64)FUN_142bfd6f0);
}
}   // namespace f4m_142aed280

// @f4 0x142aed700
namespace f4m_142aed700 {
class BSFixedString;

extern BSFixedString DAT_145b5cd80;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bfd9f0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142aed700()
{
    FUN_141b41d40(&DAT_145b5cd80, "DISABLED");
    FUN_142936bcc(FUN_142bfd9f0);
}
}   // namespace f4m_142aed700

// @f4 0x142aed730
namespace f4m_142aed730 {
class BSFixedString;

extern BSFixedString DAT_145b5cd78;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bfda00();

// src: The initializer's string literal supplies the name.
void InitializeUnmappedFixedString()
{
    FUN_141b41d40(&DAT_145b5cd78, "Unmapped");
    FUN_142936bcc(FUN_142bfda00);
}
}   // namespace f4m_142aed730

// @f4 0x142aedbf0
namespace f4m_142aedbf0 {
extern float DAT_145b5cdec;
extern float DAT_145b5cdb4;

// Derives one global setting from another at startup.
void FUN_142aedbf0()
{
    DAT_145b5cdb4 = DAT_145b5cdec * 10.0f;
}
}   // namespace f4m_142aedbf0

// @f4 0x142aedc10
namespace f4m_142aedc10 {
extern float DAT_145b5cdec;
extern float DAT_145b5cd9c;

// Derives one global setting from another at startup.
void FUN_142aedc10()
{
    DAT_145b5cd9c = DAT_145b5cdec * 120.0f;
}
}   // namespace f4m_142aedc10

// @f4 0x142aedc30
namespace f4m_142aedc30 {
extern float DAT_145b5cdec;
extern float DAT_145b5cdc8;

// Derives one global setting from another at startup.
void FUN_142aedc30()
{
    DAT_145b5cdc8 = DAT_145b5cdec * 135.0f;
}
}   // namespace f4m_142aedc30

// @f4 0x142aedc50
namespace f4m_142aedc50 {
extern float DAT_145b5cdec;
extern float DAT_145b5cdcc;

// Derives one global setting from another at startup.
void FUN_142aedc50()
{
    DAT_145b5cdcc = DAT_145b5cdec * 150.0f;
}
}   // namespace f4m_142aedc50

// @f4 0x142aedc70
namespace f4m_142aedc70 {
extern float DAT_145b5cdec;
extern float DAT_145b5cda8;

// Derives one global setting from another at startup.
void FUN_142aedc70()
{
    DAT_145b5cda8 = DAT_145b5cdec * 15.0f;
}
}   // namespace f4m_142aedc70

// @f4 0x142aedc90
namespace f4m_142aedc90 {
extern float DAT_145b5cdec;
extern float DAT_145b5cdac;

// Derives one global setting from another at startup.
void FUN_142aedc90()
{
    DAT_145b5cdac = DAT_145b5cdec * 180.0f;
}
}   // namespace f4m_142aedc90

// @f4 0x142aedcb0
namespace f4m_142aedcb0 {
extern float DAT_143846688;
extern float DAT_145b5cdec;

void FUN_142aedcb0()
{
    DAT_145b5cdec = DAT_143846688;
}
}   // namespace f4m_142aedcb0

// @f4 0x142aedcd0
namespace f4m_142aedcd0 {
extern float DAT_145b5cdec;
extern float DAT_145b5cdb0;

// Derives one global setting from another at startup.
void FUN_142aedcd0()
{
    DAT_145b5cdb0 = DAT_145b5cdec * 270.0f;
}
}   // namespace f4m_142aedcd0

// @f4 0x142aedcf0
namespace f4m_142aedcf0 {
extern float DAT_145b5cdec;
extern float DAT_145b5cd94;

// Derives one global setting from another at startup.
void FUN_142aedcf0()
{
    DAT_145b5cd94 = DAT_145b5cdec * 30.0f;
}
}   // namespace f4m_142aedcf0

// @f4 0x142aedd10
namespace f4m_142aedd10 {
extern float DAT_145b5cdec;
extern float DAT_145b5cdc0;

// Derives one global setting from another at startup.
void FUN_142aedd10()
{
    DAT_145b5cdc0 = DAT_145b5cdec * 360.0f;
}
}   // namespace f4m_142aedd10

// @f4 0x142aedd30
namespace f4m_142aedd30 {
extern float DAT_145b5cdec;
extern float DAT_145b5cda0;

// Derives one global setting from another at startup.
void FUN_142aedd30()
{
    DAT_145b5cda0 = DAT_145b5cdec * 45.0f;
}
}   // namespace f4m_142aedd30

// @f4 0x142aedd50
namespace f4m_142aedd50 {
extern float DAT_145b5cdec;
extern float DAT_145b5cd98;

// Derives one global setting from another at startup.
void FUN_142aedd50()
{
    DAT_145b5cd98 = DAT_145b5cdec * 5.0f;
}
}   // namespace f4m_142aedd50

// @f4 0x142aedd70
namespace f4m_142aedd70 {
extern float DAT_145b5cdec;
extern float DAT_145b5cda4;

// Derives one global setting from another at startup.
void FUN_142aedd70()
{
    DAT_145b5cda4 = DAT_145b5cdec * 60.0f;
}
}   // namespace f4m_142aedd70

// @f4 0x142aedd90
namespace f4m_142aedd90 {
extern float DAT_145b5cdec;
extern float DAT_142d2bb84;
extern float DAT_145b5cdc4;

void FUN_142aedd90()
{
	DAT_145b5cdc4 = DAT_142d2bb84 * DAT_145b5cdec;
}
}   // namespace f4m_142aedd90

// @f4 0x142aeddb0
namespace f4m_142aeddb0 {
extern float DAT_145b5cdec;
extern float DAT_145b5cdb8;

// Derives one global setting from another at startup.
void FUN_142aeddb0()
{
    DAT_145b5cdb8 = DAT_145b5cdec * 90.0f;
}
}   // namespace f4m_142aeddb0

// @f4 0x142aeddd0
namespace f4m_142aeddd0 {
void DAT_142bfdcc0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142aeddd0()
{
    return FUN_142936bcc(DAT_142bfdcc0);
}
}   // namespace f4m_142aeddd0

// @f4 0x142aedde0
namespace f4m_142aedde0 {
void DAT_142bfdcd0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142aedde0()
{
    return FUN_142936bcc(DAT_142bfdcd0);
}
}   // namespace f4m_142aedde0

// @f4 0x142aeddf0
namespace f4m_142aeddf0 {
void DAT_142bfdce0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142aeddf0()
{
    return FUN_142936bcc(DAT_142bfdce0);
}
}   // namespace f4m_142aeddf0

// @f4 0x142aede00
namespace f4m_142aede00 {
extern void* DAT_145a73890;

void FUN_142aede00()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142aede00

// @f4 0x142aede10
namespace f4m_142aede10 {
extern void* DAT_145a73898;

void FUN_142aede10()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142aede10

// @f4 0x142aede20
namespace f4m_142aede20 {
void DAT_142bfdcf0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142aede20()
{
    return FUN_142936bcc(DAT_142bfdcf0);
}
}   // namespace f4m_142aede20

// @f4 0x142aede30
namespace f4m_142aede30 {
void DAT_142bfdd00();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142aede30()
{
    return FUN_142936bcc(DAT_142bfdd00);
}
}   // namespace f4m_142aede30

// @f4 0x142aede40
namespace f4m_142aede40 {
void DAT_142bfdd10();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142aede40()
{
    return FUN_142936bcc(DAT_142bfdd10);
}
}   // namespace f4m_142aede40

// @f4 0x142aede50
namespace f4m_142aede50 {
namespace std
{
class locale
{
public:
    class id
    {
    public:
        __declspec(dllimport) id(unsigned __int64 index);
    };
};
}

extern std::locale::id DAT_145a73890;

// src: PDB 1.10.155 dynamic initializer for std::num_put<char, std::back_insert_iterator<std::string> >::id
void FUN_142aede50()
{
    DAT_145a73890.std::locale::id::id(0);
}
}   // namespace f4m_142aede50

// @f4 0x142aede70
namespace f4m_142aede70 {
extern float DAT_145b67544;
extern float DAT_145b6750c;

// Derives one global setting from another at startup.
void FUN_142aede70()
{
    DAT_145b6750c = DAT_145b67544 * 10.0f;
}
}   // namespace f4m_142aede70

// @f4 0x142aede90
namespace f4m_142aede90 {
extern float DAT_145b67544;
extern float DAT_145b674f4;

// Derives one global setting from another at startup.
void FUN_142aede90()
{
    DAT_145b674f4 = DAT_145b67544 * 120.0f;
}
}   // namespace f4m_142aede90

// @f4 0x142aedeb0
namespace f4m_142aedeb0 {
extern float DAT_145b67544;
extern float DAT_145b67520;

// Derives one global setting from another at startup.
void FUN_142aedeb0()
{
    DAT_145b67520 = DAT_145b67544 * 135.0f;
}
}   // namespace f4m_142aedeb0

// @f4 0x142aeded0
namespace f4m_142aeded0 {
extern float DAT_145b67544;
extern float DAT_145b67524;

// Derives one global setting from another at startup.
void FUN_142aeded0()
{
    DAT_145b67524 = DAT_145b67544 * 150.0f;
}
}   // namespace f4m_142aeded0

// @f4 0x142aedef0
namespace f4m_142aedef0 {
// Engine globals: a cached scale is recomputed from a live value and a fixed factor.
extern float DAT_145b67544;   // live scale input
extern float DAT_142c494e8;   // fixed multiplier
extern float DAT_145b67500;   // cached output

// RecomputeCachedScale — caches the product of a live engine float and a fixed factor.
// src: reasoned name (multiplies two engine globals and stores the cached result).
void RecomputeCachedScale() {
    DAT_145b67500 = DAT_142c494e8 * DAT_145b67544;
}
}   // namespace f4m_142aedef0

// @f4 0x142aedf10
namespace f4m_142aedf10 {
extern float DAT_145b67544;
extern float DAT_145b67504;

// Derives one global setting from another at startup.
void FUN_142aedf10()
{
    DAT_145b67504 = DAT_145b67544 * 180.0f;
}
}   // namespace f4m_142aedf10

// @f4 0x142aedf30
namespace f4m_142aedf30 {
extern float DAT_143846964;
extern float DAT_145b67544;

void FUN_142aedf30()
{
    DAT_145b67544 = DAT_143846964;
}
}   // namespace f4m_142aedf30

// @f4 0x142aedf50
namespace f4m_142aedf50 {
extern float DAT_145b67544;
extern float DAT_145b67508;

// Derives one global setting from another at startup.
void FUN_142aedf50()
{
    DAT_145b67508 = DAT_145b67544 * 270.0f;
}
}   // namespace f4m_142aedf50

// @f4 0x142aedf70
namespace f4m_142aedf70 {
extern float DAT_145b67544;
extern float DAT_145b674ec;

// Derives one global setting from another at startup.
void FUN_142aedf70()
{
    DAT_145b674ec = DAT_145b67544 * 30.0f;
}
}   // namespace f4m_142aedf70

// @f4 0x142aedf90
namespace f4m_142aedf90 {
extern float DAT_145b67544;
extern float DAT_145b67518;

// Derives one global setting from another at startup.
void FUN_142aedf90()
{
    DAT_145b67518 = DAT_145b67544 * 360.0f;
}
}   // namespace f4m_142aedf90

// @f4 0x142aedfb0
namespace f4m_142aedfb0 {
extern float DAT_145b67544;
extern float DAT_145b674f8;

// Derives one global setting from another at startup.
void FUN_142aedfb0()
{
    DAT_145b674f8 = DAT_145b67544 * 45.0f;
}
}   // namespace f4m_142aedfb0

// @f4 0x142aedfd0
namespace f4m_142aedfd0 {
extern float DAT_145b67544;
extern float DAT_145b674f0;

// Derives one global setting from another at startup.
void FUN_142aedfd0()
{
    DAT_145b674f0 = DAT_145b67544 * 5.0f;
}
}   // namespace f4m_142aedfd0

// @f4 0x142aedff0
namespace f4m_142aedff0 {
extern float DAT_145b67544;
extern float DAT_145b674fc;

// Derives one global setting from another at startup.
void FUN_142aedff0()
{
    DAT_145b674fc = DAT_145b67544 * 60.0f;
}
}   // namespace f4m_142aedff0
