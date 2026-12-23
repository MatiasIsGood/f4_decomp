// src/f4staging/f4blk_142b40000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b43010
namespace f4m_142b43010 {
extern float DAT_1465a3454;
extern float DAT_142c494e8;
extern float DAT_1465a3460;

void FUN_142b43010()
{
	DAT_1465a3460 = DAT_142c494e8 * DAT_1465a3454;
}
}   // namespace f4m_142b43010

// @f4 0x142b43030
namespace f4m_142b43030 {
extern float DAT_1465a3454;
extern float DAT_142c54434;
extern float DAT_1465a3484;

void FUN_142b43030()
{
	DAT_1465a3484 = DAT_142c54434 * DAT_1465a3454;
}
}   // namespace f4m_142b43030

// @f4 0x142b43050
namespace f4m_142b43050 {
extern float DAT_1438b564c;
extern float DAT_1465a3454;

void FUN_142b43050()
{
    DAT_1465a3454 = DAT_1438b564c;
}
}   // namespace f4m_142b43050

// @f4 0x142b43070
namespace f4m_142b43070 {
extern float DAT_1465a3454;
extern float DAT_142c97380;
extern float DAT_1465a3488;

void FUN_142b43070()
{
	DAT_1465a3488 = DAT_142c97380 * DAT_1465a3454;
}
}   // namespace f4m_142b43070

// @f4 0x142b43090
namespace f4m_142b43090 {
extern float DAT_1465a3454;
extern float DAT_142c6756c;
extern float DAT_1465a3464;

void FUN_142b43090()
{
	DAT_1465a3464 = DAT_142c6756c * DAT_1465a3454;
}
}   // namespace f4m_142b43090

// @f4 0x142b430b0
namespace f4m_142b430b0 {
extern float DAT_1465a3454;
extern float DAT_142c66a6c;
extern float DAT_1465a348c;

void FUN_142b430b0()
{
	DAT_1465a348c = DAT_142c66a6c * DAT_1465a3454;
}
}   // namespace f4m_142b430b0

// @f4 0x142b430d0
namespace f4m_142b430d0 {
extern float DAT_1465a3454;
extern float DAT_142c9737c;
extern float DAT_1465a3468;

void FUN_142b430d0()
{
	DAT_1465a3468 = DAT_142c9737c * DAT_1465a3454;
}
}   // namespace f4m_142b430d0

// @f4 0x142b430f0
namespace f4m_142b430f0 {
extern float DAT_1465a3454;
extern float DAT_142c4b1b8;
extern float DAT_1465a3458;

void FUN_142b430f0()
{
	DAT_1465a3458 = DAT_142c4b1b8 * DAT_1465a3454;
}
}   // namespace f4m_142b430f0

// @f4 0x142b43110
namespace f4m_142b43110 {
extern float DAT_1465a3454;
extern float DAT_142c4b1c0;
extern float DAT_1465a346c;

void FUN_142b43110()
{
	DAT_1465a346c = DAT_142c4b1c0 * DAT_1465a3454;
}
}   // namespace f4m_142b43110

// @f4 0x142b43130
namespace f4m_142b43130 {
extern float DAT_1465a3454;
extern float DAT_142d2bb84;
extern float DAT_1465a3470;

void FUN_142b43130()
{
	DAT_1465a3470 = DAT_142d2bb84 * DAT_1465a3454;
}
}   // namespace f4m_142b43130

// @f4 0x142b43150
namespace f4m_142b43150 {
extern float DAT_1465a3454;
extern float DAT_142c4cd98;
extern float DAT_1465a3474;

void FUN_142b43150()
{
	DAT_1465a3474 = DAT_142c4cd98 * DAT_1465a3454;
}
}   // namespace f4m_142b43150

// @f4 0x142b43170
namespace f4m_142b43170 {
void DAT_142c04c00();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b43170()
{
    return FUN_142936bcc(DAT_142c04c00);
}
}   // namespace f4m_142b43170

// @f4 0x142b43180
namespace f4m_142b43180 {
void DAT_142c04c10();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b43180()
{
    return FUN_142936bcc(DAT_142c04c10);
}
}   // namespace f4m_142b43180

// @f4 0x142b43190
namespace f4m_142b43190 {
void DAT_142c04c20();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b43190()
{
    return FUN_142936bcc(DAT_142c04c20);
}
}   // namespace f4m_142b43190

// @f4 0x142b431a0
namespace f4m_142b431a0 {
extern void* DAT_145a73890;

void FUN_142b431a0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b431a0

// @f4 0x142b431b0
namespace f4m_142b431b0 {
extern void* DAT_145a73898;

void FUN_142b431b0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b431b0

// @f4 0x142b431c0
namespace f4m_142b431c0 {
extern unsigned char DAT_1465a34b8[];
void FUN_1425a7e70(void*);

void FUN_142b431c0()
{
    FUN_1425a7e70(DAT_1465a34b8);
}
}   // namespace f4m_142b431c0

// @f4 0x142b431d0
namespace f4m_142b431d0 {
void DAT_142c04c30();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b431d0()
{
    return FUN_142936bcc(DAT_142c04c30);
}
}   // namespace f4m_142b431d0

// @f4 0x142b431e0
namespace f4m_142b431e0 {
void DAT_142c04c40();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b431e0()
{
    return FUN_142936bcc(DAT_142c04c40);
}
}   // namespace f4m_142b431e0

// @f4 0x142b431f0
namespace f4m_142b431f0 {
void DAT_142c04c50();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b431f0()
{
    return FUN_142936bcc(DAT_142c04c50);
}
}   // namespace f4m_142b431f0

// @f4 0x142b43200
namespace f4m_142b43200 {
extern void* DAT_145a73890;

void FUN_142b43200()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b43200

// @f4 0x142b43210
namespace f4m_142b43210 {
extern void* DAT_145a73898;

void FUN_142b43210()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b43210

// @f4 0x142b43220
namespace f4m_142b43220 {
void DAT_142c04c60();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b43220()
{
    return FUN_142936bcc(DAT_142c04c60);
}
}   // namespace f4m_142b43220

// @f4 0x142b43230
namespace f4m_142b43230 {
void DAT_142c04c70();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b43230()
{
    return FUN_142936bcc(DAT_142c04c70);
}
}   // namespace f4m_142b43230

// @f4 0x142b43240
namespace f4m_142b43240 {
void FUN_142c04c80();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b43240()
{
    FUN_142936bcc(FUN_142c04c80);
}
}   // namespace f4m_142b43240

// @f4 0x142b43250
namespace f4m_142b43250 {
extern void* DAT_145a73890;

void FUN_142b43250()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b43250

// @f4 0x142b43260
namespace f4m_142b43260 {
extern void* DAT_145a73898;

void FUN_142b43260()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b43260

// @f4 0x142b43270
namespace f4m_142b43270 {
void DAT_142c04c90();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b43270()
{
    return FUN_142936bcc(DAT_142c04c90);
}
}   // namespace f4m_142b43270

// @f4 0x142b43280
namespace f4m_142b43280 {
void DAT_142c04ca0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b43280()
{
    return FUN_142936bcc(DAT_142c04ca0);
}
}   // namespace f4m_142b43280

// @f4 0x142b43290
namespace f4m_142b43290 {
void DAT_142c04cb0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b43290()
{
    return FUN_142936bcc(DAT_142c04cb0);
}
}   // namespace f4m_142b43290

// @f4 0x142b432a0
namespace f4m_142b432a0 {
extern void* DAT_145a73890;

void FUN_142b432a0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b432a0

// @f4 0x142b432b0
namespace f4m_142b432b0 {
extern void* DAT_145a73898;

void FUN_142b432b0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b432b0

// @f4 0x142b432c0
namespace f4m_142b432c0 {
extern char DAT_142c04cc0;
void FUN_142936bcc(void *object);

void FUN_142b432c0() { FUN_142936bcc(&DAT_142c04cc0); }
}   // namespace f4m_142b432c0

// @f4 0x142b432d0
namespace f4m_142b432d0 {
void DAT_142c04cd0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b432d0()
{
    return FUN_142936bcc(DAT_142c04cd0);
}
}   // namespace f4m_142b432d0

// @f4 0x142b432e0
namespace f4m_142b432e0 {
void DAT_142c04ce0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b432e0()
{
    return FUN_142936bcc(DAT_142c04ce0);
}
}   // namespace f4m_142b432e0

// @f4 0x142b432f0
namespace f4m_142b432f0 {
extern void* DAT_145a73890;

void FUN_142b432f0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b432f0

// @f4 0x142b43300
namespace f4m_142b43300 {
extern void* DAT_145a73898;

void FUN_142b43300()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b43300

// @f4 0x142b43310
namespace f4m_142b43310 {
void DAT_142c04cf0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b43310()
{
    return FUN_142936bcc(DAT_142c04cf0);
}
}   // namespace f4m_142b43310

// @f4 0x142b43320
namespace f4m_142b43320 {
void DAT_142c04d00();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b43320()
{
    return FUN_142936bcc(DAT_142c04d00);
}
}   // namespace f4m_142b43320

// @f4 0x142b43330
namespace f4m_142b43330 {
void DAT_142c04d10();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b43330()
{
    return FUN_142936bcc(DAT_142c04d10);
}
}   // namespace f4m_142b43330

// @f4 0x142b43340
namespace f4m_142b43340 {
extern void* DAT_145a73890;

void FUN_142b43340()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b43340

// @f4 0x142b43350
namespace f4m_142b43350 {
extern void* DAT_145a73898;

void FUN_142b43350()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b43350

// @f4 0x142b43360
namespace f4m_142b43360 {
void DAT_142c04d20();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b43360()
{
    return FUN_142936bcc(DAT_142c04d20);
}
}   // namespace f4m_142b43360

// @f4 0x142b43370
namespace f4m_142b43370 {
void DAT_142c04d30();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b43370()
{
    return FUN_142936bcc(DAT_142c04d30);
}
}   // namespace f4m_142b43370

// @f4 0x142b43380
namespace f4m_142b43380 {
void DAT_142c04d40();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b43380()
{
    return FUN_142936bcc(DAT_142c04d40);
}
}   // namespace f4m_142b43380

// @f4 0x142b43390
namespace f4m_142b43390 {
extern void* DAT_145a73890;

void FUN_142b43390()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b43390

// @f4 0x142b433a0
namespace f4m_142b433a0 {
extern void* DAT_145a73898;

void FUN_142b433a0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b433a0

// @f4 0x142b433b0
namespace f4m_142b433b0 {
void DAT_142c04d50();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b433b0()
{
    return FUN_142936bcc(DAT_142c04d50);
}
}   // namespace f4m_142b433b0

// @f4 0x142b433c0
namespace f4m_142b433c0 {
extern float DAT_1466a391c;
extern float DAT_142c52e94;
extern float DAT_1466a3924;

void FUN_142b433c0()
{
	DAT_1466a3924 = DAT_142c52e94 * DAT_1466a391c;
}
}   // namespace f4m_142b433c0

// @f4 0x142b433e0
namespace f4m_142b433e0 {
extern float DAT_1466a391c;
extern float DAT_142c5617c;
extern float DAT_1466a3940;

void FUN_142b433e0()
{
	DAT_1466a3940 = DAT_142c5617c * DAT_1466a391c;
}
}   // namespace f4m_142b433e0

// @f4 0x142b43400
namespace f4m_142b43400 {
extern float DAT_1466a391c;
extern float DAT_142d39f80;
extern float DAT_1466a3944;

void FUN_142b43400()
{
	DAT_1466a3944 = DAT_142d39f80 * DAT_1466a391c;
}
}   // namespace f4m_142b43400

// @f4 0x142b43420
namespace f4m_142b43420 {
extern float DAT_1466a391c;
extern float DAT_142d2bb88;
extern float DAT_1466a3948;

void FUN_142b43420()
{
	DAT_1466a3948 = DAT_142d2bb88 * DAT_1466a391c;
}
}   // namespace f4m_142b43420

// @f4 0x142b43440
namespace f4m_142b43440 {
extern float DAT_1466a391c;
extern float DAT_142c494e8;
extern float DAT_1466a3928;

void FUN_142b43440()
{
	DAT_1466a3928 = DAT_142c494e8 * DAT_1466a391c;
}
}   // namespace f4m_142b43440

// @f4 0x142b43460
namespace f4m_142b43460 {
extern float DAT_1466a391c;
extern float DAT_142c54434;
extern float DAT_1466a394c;

void FUN_142b43460()
{
	DAT_1466a394c = DAT_142c54434 * DAT_1466a391c;
}
}   // namespace f4m_142b43460

// @f4 0x142b43480
namespace f4m_142b43480 {
extern float DAT_1438b5ea0;
extern float DAT_1466a391c;

void FUN_142b43480()
{
    DAT_1466a391c = DAT_1438b5ea0;
}
}   // namespace f4m_142b43480

// @f4 0x142b434a0
namespace f4m_142b434a0 {
extern float DAT_1466a391c;
extern float DAT_142c97380;
extern float DAT_1466a3950;

void FUN_142b434a0()
{
	DAT_1466a3950 = DAT_142c97380 * DAT_1466a391c;
}
}   // namespace f4m_142b434a0

// @f4 0x142b434c0
namespace f4m_142b434c0 {
extern float DAT_1466a391c;
extern float DAT_142c6756c;
extern float DAT_1466a392c;

void FUN_142b434c0()
{
	DAT_1466a392c = DAT_142c6756c * DAT_1466a391c;
}
}   // namespace f4m_142b434c0

// @f4 0x142b434e0
namespace f4m_142b434e0 {
extern float DAT_1466a391c;
extern float DAT_142c66a6c;
extern float DAT_1466a3954;

void FUN_142b434e0()
{
	DAT_1466a3954 = DAT_142c66a6c * DAT_1466a391c;
}
}   // namespace f4m_142b434e0

// @f4 0x142b43500
namespace f4m_142b43500 {
extern float DAT_1466a391c;
extern float DAT_142c9737c;
extern float DAT_1466a3930;

void FUN_142b43500()
{
	DAT_1466a3930 = DAT_142c9737c * DAT_1466a391c;
}
}   // namespace f4m_142b43500

// @f4 0x142b43520
namespace f4m_142b43520 {
extern float DAT_1466a391c;
extern float DAT_142c4b1b8;
extern float DAT_1466a3920;

void FUN_142b43520()
{
	DAT_1466a3920 = DAT_142c4b1b8 * DAT_1466a391c;
}
}   // namespace f4m_142b43520

// @f4 0x142b43540
namespace f4m_142b43540 {
extern float DAT_1466a391c;
extern float DAT_142c4b1c0;
extern float DAT_1466a3934;

void FUN_142b43540()
{
	DAT_1466a3934 = DAT_142c4b1c0 * DAT_1466a391c;
}
}   // namespace f4m_142b43540

// @f4 0x142b43560
namespace f4m_142b43560 {
extern float DAT_1466a391c;
extern float DAT_142d2bb84;
extern float DAT_1466a3938;

void FUN_142b43560()
{
	DAT_1466a3938 = DAT_142d2bb84 * DAT_1466a391c;
}
}   // namespace f4m_142b43560

// @f4 0x142b43580
namespace f4m_142b43580 {
extern float DAT_1466a391c;
extern float DAT_142c4cd98;
extern float DAT_1466a393c;

void FUN_142b43580()
{
	DAT_1466a393c = DAT_142c4cd98 * DAT_1466a391c;
}
}   // namespace f4m_142b43580

// @f4 0x142b435a0
namespace f4m_142b435a0 {
extern void DAT_142c04d60();
int FUN_142936bcc(void (*cleanup)());

int FUN_142b435a0()
{
    return FUN_142936bcc(DAT_142c04d60);
}
}   // namespace f4m_142b435a0

// @f4 0x142b435b0
namespace f4m_142b435b0 {
void DAT_142c04d70();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b435b0()
{
    return FUN_142936bcc(DAT_142c04d70);
}
}   // namespace f4m_142b435b0

// @f4 0x142b435c0
namespace f4m_142b435c0 {
void DAT_142c04d80();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b435c0()
{
    return FUN_142936bcc(DAT_142c04d80);
}
}   // namespace f4m_142b435c0

// @f4 0x142b435d0
namespace f4m_142b435d0 {
extern void* DAT_145a73890;

void FUN_142b435d0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b435d0

// @f4 0x142b435e0
namespace f4m_142b435e0 {
extern void* DAT_145a73898;

void FUN_142b435e0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b435e0

// @f4 0x142b435f0
namespace f4m_142b435f0 {
void DAT_142c04d90();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b435f0()
{
    return FUN_142936bcc(DAT_142c04d90);
}
}   // namespace f4m_142b435f0

// @f4 0x142b43600
namespace f4m_142b43600 {
void DAT_142c04da0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b43600()
{
    return FUN_142936bcc(DAT_142c04da0);
}
}   // namespace f4m_142b43600

// @f4 0x142b43610
namespace f4m_142b43610 {
void DAT_142c04db0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b43610()
{
    return FUN_142936bcc(DAT_142c04db0);
}
}   // namespace f4m_142b43610

// @f4 0x142b43620
namespace f4m_142b43620 {
extern void* DAT_145a73890;

void FUN_142b43620()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b43620

// @f4 0x142b43630
namespace f4m_142b43630 {
extern void* DAT_145a73898;

void FUN_142b43630()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b43630

// @f4 0x142b43640
namespace f4m_142b43640 {
void DAT_142c04dc0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142b43640()
{
    FUN_142936bcc(DAT_142c04dc0);
}
}   // namespace f4m_142b43640

// @f4 0x142b43650
namespace f4m_142b43650 {
void DAT_142c04dd0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b43650()
{
    return FUN_142936bcc(DAT_142c04dd0);
}
}   // namespace f4m_142b43650

// @f4 0x142b43660
namespace f4m_142b43660 {
void DAT_142c04de0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b43660()
{
    return FUN_142936bcc(DAT_142c04de0);
}
}   // namespace f4m_142b43660

// @f4 0x142b43670
namespace f4m_142b43670 {
extern void* DAT_145a73890;

void FUN_142b43670()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b43670

// @f4 0x142b43680
namespace f4m_142b43680 {
extern void* DAT_145a73898;

void FUN_142b43680()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b43680

// @f4 0x142b43690
namespace f4m_142b43690 {
void DAT_142c04df0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b43690()
{
    return FUN_142936bcc(DAT_142c04df0);
}
}   // namespace f4m_142b43690

// @f4 0x142b436a0
namespace f4m_142b436a0 {
void DAT_142c04e00();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b436a0()
{
    return FUN_142936bcc(DAT_142c04e00);
}
}   // namespace f4m_142b436a0

// @f4 0x142b436b0
namespace f4m_142b436b0 {
void DAT_142c04e10();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b436b0()
{
    return FUN_142936bcc(DAT_142c04e10);
}
}   // namespace f4m_142b436b0

// @f4 0x142b436c0
namespace f4m_142b436c0 {
extern void* DAT_145a73890;

void FUN_142b436c0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b436c0

// @f4 0x142b436d0
namespace f4m_142b436d0 {
extern void* DAT_145a73898;

void FUN_142b436d0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b436d0

// @f4 0x142b436e0
namespace f4m_142b436e0 {
void DAT_142c04e20();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b436e0()
{
    return FUN_142936bcc(DAT_142c04e20);
}
}   // namespace f4m_142b436e0

// @f4 0x142b436f0
namespace f4m_142b436f0 {
void DAT_142c04e30();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b436f0()
{
    return FUN_142936bcc(DAT_142c04e30);
}
}   // namespace f4m_142b436f0

// @f4 0x142b43700
namespace f4m_142b43700 {
void DAT_142c04e40();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b43700()
{
    return FUN_142936bcc(DAT_142c04e40);
}
}   // namespace f4m_142b43700

// @f4 0x142b43710
namespace f4m_142b43710 {
extern void* DAT_145a73890;

void FUN_142b43710()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b43710

// @f4 0x142b43720
namespace f4m_142b43720 {
extern void* DAT_145a73898;

void FUN_142b43720()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b43720

// @f4 0x142b43730
namespace f4m_142b43730 {
void DAT_142c04e50();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b43730()
{
    return FUN_142936bcc(DAT_142c04e50);
}
}   // namespace f4m_142b43730

// @f4 0x142b43740
namespace f4m_142b43740 {
void DAT_142c04e60();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b43740()
{
    return FUN_142936bcc(DAT_142c04e60);
}
}   // namespace f4m_142b43740

// @f4 0x142b43750
namespace f4m_142b43750 {
void DAT_142c04e70();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b43750()
{
    return FUN_142936bcc(DAT_142c04e70);
}
}   // namespace f4m_142b43750

// @f4 0x142b43760
namespace f4m_142b43760 {
extern void* DAT_145a73890;

void FUN_142b43760()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b43760

// @f4 0x142b43770
namespace f4m_142b43770 {
extern void* DAT_145a73898;

void FUN_142b43770()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b43770

// @f4 0x142b43780
namespace f4m_142b43780 {
void DAT_142c04e80();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b43780()
{
    return FUN_142936bcc(DAT_142c04e80);
}
}   // namespace f4m_142b43780

// @f4 0x142b43790
namespace f4m_142b43790 {
void DAT_142c04e90();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b43790()
{
    return FUN_142936bcc(DAT_142c04e90);
}
}   // namespace f4m_142b43790

// @f4 0x142b437a0
namespace f4m_142b437a0 {
void DAT_142c04ea0();
int FUN_142936bcc(void (*cleanup)());

int FUN_142b437a0()
{
    return FUN_142936bcc(DAT_142c04ea0);
}
}   // namespace f4m_142b437a0

// @f4 0x142b437b0
namespace f4m_142b437b0 {
extern void* DAT_145a73890;

void FUN_142b437b0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b437b0

// @f4 0x142b437c0
namespace f4m_142b437c0 {
struct Manager;

extern Manager* DAT_145a73898;

// Static initializer: the global instance pointer starts out empty.
void FUN_142b437c0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b437c0

// @f4 0x142b437d0
namespace f4m_142b437d0 {
void DAT_142c04eb0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b437d0()
{
    return FUN_142936bcc(DAT_142c04eb0);
}
}   // namespace f4m_142b437d0

// @f4 0x142b437e0
namespace f4m_142b437e0 {
void DAT_142c04ec0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b437e0()
{
    return FUN_142936bcc(DAT_142c04ec0);
}
}   // namespace f4m_142b437e0

// @f4 0x142b437f0
namespace f4m_142b437f0 {
void DAT_142c04ed0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b437f0()
{
    return FUN_142936bcc(DAT_142c04ed0);
}
}   // namespace f4m_142b437f0

// @f4 0x142b43800
namespace f4m_142b43800 {
extern void* DAT_145a73890;

void FUN_142b43800()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b43800

// @f4 0x142b43810
namespace f4m_142b43810 {
extern void* DAT_145a73898;

void FUN_142b43810()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b43810

// @f4 0x142b43820
namespace f4m_142b43820 {
void DAT_142c04ee0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b43820()
{
    return FUN_142936bcc(DAT_142c04ee0);
}
}   // namespace f4m_142b43820

// @f4 0x142b43830
namespace f4m_142b43830 {
void DAT_142c04ef0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b43830()
{
    return FUN_142936bcc(DAT_142c04ef0);
}
}   // namespace f4m_142b43830

// @f4 0x142b43840
namespace f4m_142b43840 {
void DAT_142c04f00();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b43840()
{
    return FUN_142936bcc(DAT_142c04f00);
}
}   // namespace f4m_142b43840

// @f4 0x142b43850
namespace f4m_142b43850 {
extern void* DAT_145a73890;

void FUN_142b43850()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b43850

// @f4 0x142b43860
namespace f4m_142b43860 {
extern uint64_t DAT_145a73898;

void FUN_142b43860()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b43860

// @f4 0x142b43870
namespace f4m_142b43870 {
void DAT_142c04f10();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b43870()
{
    return FUN_142936bcc(DAT_142c04f10);
}
}   // namespace f4m_142b43870

// @f4 0x142b43880
namespace f4m_142b43880 {
void DAT_142c04f20();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b43880()
{
    return FUN_142936bcc(DAT_142c04f20);
}
}   // namespace f4m_142b43880

// @f4 0x142b43890
namespace f4m_142b43890 {
void DAT_142c04f30();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b43890()
{
    return FUN_142936bcc(DAT_142c04f30);
}
}   // namespace f4m_142b43890

// @f4 0x142b438a0
namespace f4m_142b438a0 {
extern uint64_t DAT_145a73890;

void FUN_142b438a0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b438a0

// @f4 0x142b438b0
namespace f4m_142b438b0 {
extern uint64_t DAT_145a73898;

void FUN_142b438b0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b438b0

// @f4 0x142b438c0
namespace f4m_142b438c0 {
void DAT_142c04f40();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b438c0()
{
    return FUN_142936bcc(DAT_142c04f40);
}
}   // namespace f4m_142b438c0

// @f4 0x142b438d0
namespace f4m_142b438d0 {
void DAT_142c04f50();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b438d0()
{
    return FUN_142936bcc(DAT_142c04f50);
}
}   // namespace f4m_142b438d0

// @f4 0x142b438e0
namespace f4m_142b438e0 {
void DAT_142c04f60();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b438e0()
{
    return FUN_142936bcc(DAT_142c04f60);
}
}   // namespace f4m_142b438e0

// @f4 0x142b438f0
namespace f4m_142b438f0 {
extern uint64_t DAT_145a73890;

void FUN_142b438f0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b438f0

// @f4 0x142b43900
namespace f4m_142b43900 {
extern uint64_t DAT_145a73898;

void FUN_142b43900()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b43900

// @f4 0x142b43910
namespace f4m_142b43910 {
void DAT_142c04f70();
int FUN_142936bcc(void (*cleanup)());

int FUN_142b43910()
{
    return FUN_142936bcc(DAT_142c04f70);
}
}   // namespace f4m_142b43910

// @f4 0x142b43920
namespace f4m_142b43920 {
void DAT_142c04f80();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b43920()
{
    return FUN_142936bcc(DAT_142c04f80);
}
}   // namespace f4m_142b43920

// @f4 0x142b43930
namespace f4m_142b43930 {
void DAT_142c04f90();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b43930()
{
    return FUN_142936bcc(DAT_142c04f90);
}
}   // namespace f4m_142b43930

// @f4 0x142b43940
namespace f4m_142b43940 {
extern uint64_t DAT_145a73890;

void FUN_142b43940()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b43940

// @f4 0x142b43950
namespace f4m_142b43950 {
extern uint64_t DAT_145a73898;

void FUN_142b43950()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b43950

// @f4 0x142b43960
namespace f4m_142b43960 {
void DAT_142c04fa0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b43960()
{
    return FUN_142936bcc(DAT_142c04fa0);
}
}   // namespace f4m_142b43960

// @f4 0x142b43970
namespace f4m_142b43970 {
void DAT_142c04fb0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b43970()
{
    return FUN_142936bcc(DAT_142c04fb0);
}
}   // namespace f4m_142b43970

// @f4 0x142b43980
namespace f4m_142b43980 {
void DAT_142c04fc0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b43980()
{
    return FUN_142936bcc(DAT_142c04fc0);
}
}   // namespace f4m_142b43980

// @f4 0x142b43990
namespace f4m_142b43990 {
struct RuntimeObject;
extern RuntimeObject* DAT_145a73890;

void FUN_142b43990() {
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b43990

// @f4 0x142b439a0
namespace f4m_142b439a0 {
extern void* DAT_145a73898;

// Static initialiser: starts the pointer out null.
void FUN_142b439a0()
{
    DAT_145a73898 = NULL;
}
}   // namespace f4m_142b439a0

// @f4 0x142b439b0
namespace f4m_142b439b0 {
extern float       DAT_1466a39c4;
extern const float DAT_142c52e94;
extern float       DAT_1466a39cc;

// Static initialiser: a value scaled by a constant factor.
void FUN_142b439b0()
{
    DAT_1466a39cc = DAT_142c52e94 * DAT_1466a39c4;
}
}   // namespace f4m_142b439b0

// @f4 0x142b439d0
namespace f4m_142b439d0 {
extern float DAT_1466a39c4;
extern float DAT_142c5617c;
extern float DAT_1466a39e8;

void FUN_142b439d0()
{
	DAT_1466a39e8 = DAT_142c5617c * DAT_1466a39c4;
}
}   // namespace f4m_142b439d0

// @f4 0x142b439f0
namespace f4m_142b439f0 {
extern float DAT_1466a39c4;
extern float DAT_142d39f80;
extern float DAT_1466a39ec;

void FUN_142b439f0()
{
	DAT_1466a39ec = DAT_142d39f80 * DAT_1466a39c4;
}
}   // namespace f4m_142b439f0

// @f4 0x142b43a10
namespace f4m_142b43a10 {
extern float DAT_1466a39c4;
extern float DAT_142d2bb88;
extern float DAT_1466a39f0;

void FUN_142b43a10()
{
	DAT_1466a39f0 = DAT_142d2bb88 * DAT_1466a39c4;
}
}   // namespace f4m_142b43a10

// @f4 0x142b43a30
namespace f4m_142b43a30 {
extern float DAT_1466a39c4;
extern float DAT_142c494e8;
extern float DAT_1466a39d0;

void FUN_142b43a30()
{
	DAT_1466a39d0 = DAT_142c494e8 * DAT_1466a39c4;
}
}   // namespace f4m_142b43a30

// @f4 0x142b43a50
namespace f4m_142b43a50 {
extern float DAT_1466a39c4;
extern float DAT_142c54434;
extern float DAT_1466a39f4;

void FUN_142b43a50()
{
	DAT_1466a39f4 = DAT_142c54434 * DAT_1466a39c4;
}
}   // namespace f4m_142b43a50

// @f4 0x142b43a70
namespace f4m_142b43a70 {
extern float DAT_1438b7240;
extern float DAT_1466a39c4;

void FUN_142b43a70()
{
    DAT_1466a39c4 = DAT_1438b7240;
}
}   // namespace f4m_142b43a70

// @f4 0x142b43a90
namespace f4m_142b43a90 {
extern float DAT_1466a39c4;
extern float DAT_142c97380;
extern float DAT_1466a39f8;

void FUN_142b43a90()
{
	DAT_1466a39f8 = DAT_142c97380 * DAT_1466a39c4;
}
}   // namespace f4m_142b43a90

// @f4 0x142b43ab0
namespace f4m_142b43ab0 {
extern float DAT_1466a39c4;
extern float DAT_142c6756c;
extern float DAT_1466a39d4;

void FUN_142b43ab0()
{
	DAT_1466a39d4 = DAT_142c6756c * DAT_1466a39c4;
}
}   // namespace f4m_142b43ab0

// @f4 0x142b43ad0
namespace f4m_142b43ad0 {
extern float DAT_1466a39c4;
extern float DAT_142c66a6c;
extern float DAT_1466a39fc;

void FUN_142b43ad0()
{
	DAT_1466a39fc = DAT_142c66a6c * DAT_1466a39c4;
}
}   // namespace f4m_142b43ad0

// @f4 0x142b43af0
namespace f4m_142b43af0 {
extern float DAT_1466a39c4;
extern float DAT_142c9737c;
extern float DAT_1466a39d8;

void FUN_142b43af0()
{
	DAT_1466a39d8 = DAT_142c9737c * DAT_1466a39c4;
}
}   // namespace f4m_142b43af0

// @f4 0x142b43b10
namespace f4m_142b43b10 {
extern float DAT_1466a39c4;
extern float DAT_142c4b1b8;
extern float DAT_1466a39c8;

void FUN_142b43b10()
{
	DAT_1466a39c8 = DAT_142c4b1b8 * DAT_1466a39c4;
}
}   // namespace f4m_142b43b10

// @f4 0x142b43b30
namespace f4m_142b43b30 {
extern float DAT_1466a39c4;
extern float DAT_142c4b1c0;
extern float DAT_1466a39dc;

void FUN_142b43b30()
{
	DAT_1466a39dc = DAT_142c4b1c0 * DAT_1466a39c4;
}
}   // namespace f4m_142b43b30

// @f4 0x142b43b50
namespace f4m_142b43b50 {
extern float DAT_1466a39c4;
extern float DAT_142d2bb84;
extern float DAT_1466a39e0;

void FUN_142b43b50()
{
	DAT_1466a39e0 = DAT_142d2bb84 * DAT_1466a39c4;
}
}   // namespace f4m_142b43b50

// @f4 0x142b43b70
namespace f4m_142b43b70 {
extern float DAT_1466a39c4;
extern float DAT_142c4cd98;
extern float DAT_1466a39e4;

void FUN_142b43b70()
{
	DAT_1466a39e4 = DAT_142c4cd98 * DAT_1466a39c4;
}
}   // namespace f4m_142b43b70

// @f4 0x142b43b90
namespace f4m_142b43b90 {
void DAT_142c04fd0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b43b90()
{
    return FUN_142936bcc(DAT_142c04fd0);
}
}   // namespace f4m_142b43b90

// @f4 0x142b43ba0
namespace f4m_142b43ba0 {
void DAT_142c04fe0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b43ba0()
{
    return FUN_142936bcc(DAT_142c04fe0);
}
}   // namespace f4m_142b43ba0

// @f4 0x142b43bb0
namespace f4m_142b43bb0 {
void DAT_142c04ff0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b43bb0()
{
    return FUN_142936bcc(DAT_142c04ff0);
}
}   // namespace f4m_142b43bb0

// @f4 0x142b43bc0
namespace f4m_142b43bc0 {
extern uint64_t DAT_145a73890;

void FUN_142b43bc0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b43bc0

// @f4 0x142b43bd0
namespace f4m_142b43bd0 {
extern uint64_t DAT_145a73898;

void FUN_142b43bd0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b43bd0

// @f4 0x142b43be0
namespace f4m_142b43be0 {
void DAT_142c05000();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b43be0()
{
    return FUN_142936bcc(DAT_142c05000);
}
}   // namespace f4m_142b43be0

// @f4 0x142b43bf0
namespace f4m_142b43bf0 {
void DAT_142c05010();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b43bf0()
{
    return FUN_142936bcc(DAT_142c05010);
}
}   // namespace f4m_142b43bf0

// @f4 0x142b43c00
namespace f4m_142b43c00 {
void DAT_142c05020();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b43c00()
{
    return FUN_142936bcc(DAT_142c05020);
}
}   // namespace f4m_142b43c00

// @f4 0x142b43c10
namespace f4m_142b43c10 {
extern void* DAT_145a73890;

// Clears a global pointer.
void FUN_142b43c10()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b43c10

// @f4 0x142b43c20
namespace f4m_142b43c20 {
extern uint64_t DAT_145a73898;

void FUN_142b43c20()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b43c20

// @f4 0x142b43c30
namespace f4m_142b43c30 {
void DAT_142c05030();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b43c30()
{
    return FUN_142936bcc(DAT_142c05030);
}
}   // namespace f4m_142b43c30

// @f4 0x142b43c40
namespace f4m_142b43c40 {
void DAT_142c05040();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b43c40()
{
    return FUN_142936bcc(DAT_142c05040);
}
}   // namespace f4m_142b43c40

// @f4 0x142b43c50
namespace f4m_142b43c50 {
void DAT_142c05050();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b43c50()
{
    return FUN_142936bcc(DAT_142c05050);
}
}   // namespace f4m_142b43c50

// @f4 0x142b43c60
namespace f4m_142b43c60 {
extern uint64_t DAT_145a73890;

void FUN_142b43c60()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b43c60

// @f4 0x142b43c70
namespace f4m_142b43c70 {
extern uint64_t DAT_145a73898;

void FUN_142b43c70()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b43c70

// @f4 0x142b43c80
namespace f4m_142b43c80 {
void DAT_142c05060();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b43c80()
{
    return FUN_142936bcc(DAT_142c05060);
}
}   // namespace f4m_142b43c80

// @f4 0x142b43c90
namespace f4m_142b43c90 {
void DAT_142c05070();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b43c90()
{
    return FUN_142936bcc(DAT_142c05070);
}
}   // namespace f4m_142b43c90

// @f4 0x142b43ca0
namespace f4m_142b43ca0 {
void DAT_142c05080();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b43ca0()
{
    return FUN_142936bcc(DAT_142c05080);
}
}   // namespace f4m_142b43ca0

// @f4 0x142b43cb0
namespace f4m_142b43cb0 {
extern uint64_t DAT_145a73890;

void FUN_142b43cb0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b43cb0

// @f4 0x142b43cc0
namespace f4m_142b43cc0 {
extern uint64_t DAT_145a73898;

void FUN_142b43cc0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b43cc0

// @f4 0x142b43cd0
namespace f4m_142b43cd0 {
void DAT_142c05090();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b43cd0()
{
    return FUN_142936bcc(DAT_142c05090);
}
}   // namespace f4m_142b43cd0

// @f4 0x142b43ce0
namespace f4m_142b43ce0 {
void DAT_142c050a0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b43ce0()
{
    return FUN_142936bcc(DAT_142c050a0);
}
}   // namespace f4m_142b43ce0

// @f4 0x142b43cf0
namespace f4m_142b43cf0 {
void DAT_142c050b0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b43cf0()
{
    return FUN_142936bcc(DAT_142c050b0);
}
}   // namespace f4m_142b43cf0

// @f4 0x142b43d00
namespace f4m_142b43d00 {
extern uint64_t DAT_145a73890;

void FUN_142b43d00()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b43d00

// @f4 0x142b43d10
namespace f4m_142b43d10 {
extern uint64_t DAT_145a73898;

void FUN_142b43d10()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b43d10

// @f4 0x142b43d20
namespace f4m_142b43d20 {
void DAT_142c050c0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b43d20()
{
    return FUN_142936bcc(DAT_142c050c0);
}
}   // namespace f4m_142b43d20

// @f4 0x142b43d30
namespace f4m_142b43d30 {
void DAT_142c050d0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b43d30()
{
    return FUN_142936bcc(DAT_142c050d0);
}
}   // namespace f4m_142b43d30

// @f4 0x142b43d40
namespace f4m_142b43d40 {
void DAT_142c050e0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b43d40()
{
    return FUN_142936bcc(DAT_142c050e0);
}
}   // namespace f4m_142b43d40

// @f4 0x142b43d50
namespace f4m_142b43d50 {
extern uint64_t DAT_145a73890;

void FUN_142b43d50()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b43d50

// @f4 0x142b43d60
namespace f4m_142b43d60 {
extern uint64_t DAT_145a73898;

void FUN_142b43d60()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b43d60

// @f4 0x142b43d70
namespace f4m_142b43d70 {
void DAT_142c050f0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b43d70()
{
    return FUN_142936bcc(DAT_142c050f0);
}
}   // namespace f4m_142b43d70

// @f4 0x142b43d80
namespace f4m_142b43d80 {
void DAT_142c05100();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b43d80()
{
    return FUN_142936bcc(DAT_142c05100);
}
}   // namespace f4m_142b43d80

// @f4 0x142b43d90
namespace f4m_142b43d90 {
void DAT_142c05110();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b43d90()
{
    return FUN_142936bcc(DAT_142c05110);
}
}   // namespace f4m_142b43d90

// @f4 0x142b43da0
namespace f4m_142b43da0 {
extern uint64_t DAT_145a73890;

void FUN_142b43da0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b43da0

// @f4 0x142b43db0
namespace f4m_142b43db0 {
extern uint64_t DAT_145a73898;

void FUN_142b43db0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b43db0

// @f4 0x142b43dc0
namespace f4m_142b43dc0 {
void DAT_142c05120();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b43dc0()
{
    return FUN_142936bcc(DAT_142c05120);
}
}   // namespace f4m_142b43dc0

// @f4 0x142b43dd0
namespace f4m_142b43dd0 {
void DAT_142c05130();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b43dd0()
{
    return FUN_142936bcc(DAT_142c05130);
}
}   // namespace f4m_142b43dd0

// @f4 0x142b43de0
namespace f4m_142b43de0 {
void DAT_142c05140();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b43de0()
{
    return FUN_142936bcc(DAT_142c05140);
}
}   // namespace f4m_142b43de0

// @f4 0x142b43df0
namespace f4m_142b43df0 {
extern uint64_t DAT_145a73890;

void FUN_142b43df0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b43df0

// @f4 0x142b43e00
namespace f4m_142b43e00 {
extern uint64_t DAT_145a73898;

void FUN_142b43e00() { DAT_145a73898 = 0; }
}   // namespace f4m_142b43e00

// @f4 0x142b43e10
namespace f4m_142b43e10 {
void DAT_142c05150();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b43e10()
{
    return FUN_142936bcc(DAT_142c05150);
}
}   // namespace f4m_142b43e10

// @f4 0x142b43e20
namespace f4m_142b43e20 {
void DAT_142c05160();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b43e20()
{
    return FUN_142936bcc(DAT_142c05160);
}
}   // namespace f4m_142b43e20

// @f4 0x142b43e30
namespace f4m_142b43e30 {
void DAT_142c05170();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b43e30()
{
    return FUN_142936bcc(DAT_142c05170);
}
}   // namespace f4m_142b43e30

// @f4 0x142b43e40
namespace f4m_142b43e40 {
extern uint64_t DAT_145a73890;

void FUN_142b43e40()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b43e40

// @f4 0x142b43e50
namespace f4m_142b43e50 {
extern uint64_t DAT_145a73898;

void FUN_142b43e50()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b43e50

// @f4 0x142b43e60
namespace f4m_142b43e60 {
void DAT_142c05180();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b43e60()
{
    return FUN_142936bcc(DAT_142c05180);
}
}   // namespace f4m_142b43e60

// @f4 0x142b43e70
namespace f4m_142b43e70 {
void DAT_142c05190();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b43e70()
{
    return FUN_142936bcc(DAT_142c05190);
}
}   // namespace f4m_142b43e70

// @f4 0x142b43e80
namespace f4m_142b43e80 {
void DAT_142c051a0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b43e80()
{
    return FUN_142936bcc(DAT_142c051a0);
}
}   // namespace f4m_142b43e80

// @f4 0x142b43e90
namespace f4m_142b43e90 {
extern uint64_t DAT_145a73890;

void FUN_142b43e90()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b43e90

// @f4 0x142b43ea0
namespace f4m_142b43ea0 {
extern uint64_t DAT_145a73898;

void FUN_142b43ea0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b43ea0

// @f4 0x142b43eb0
namespace f4m_142b43eb0 {
void DAT_142c051b0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b43eb0()
{
    return FUN_142936bcc(DAT_142c051b0);
}
}   // namespace f4m_142b43eb0

// @f4 0x142b43ec0
namespace f4m_142b43ec0 {
void DAT_142c051c0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b43ec0()
{
    return FUN_142936bcc(DAT_142c051c0);
}
}   // namespace f4m_142b43ec0

// @f4 0x142b43ed0
namespace f4m_142b43ed0 {
void DAT_142c051d0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b43ed0()
{
    return FUN_142936bcc(DAT_142c051d0);
}
}   // namespace f4m_142b43ed0

// @f4 0x142b43ee0
namespace f4m_142b43ee0 {
extern uint64_t DAT_145a73890;

void FUN_142b43ee0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b43ee0

// @f4 0x142b43ef0
namespace f4m_142b43ef0 {
extern uint64_t DAT_145a73898;

void FUN_142b43ef0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b43ef0

// @f4 0x142b43f00
namespace f4m_142b43f00 {
void DAT_142c051e0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b43f00()
{
    return FUN_142936bcc(DAT_142c051e0);
}
}   // namespace f4m_142b43f00

// @f4 0x142b43f10
namespace f4m_142b43f10 {
void DAT_142c051f0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b43f10()
{
    return FUN_142936bcc(DAT_142c051f0);
}
}   // namespace f4m_142b43f10

// @f4 0x142b43f20
namespace f4m_142b43f20 {
void DAT_142c05200();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b43f20()
{
    return FUN_142936bcc(DAT_142c05200);
}
}   // namespace f4m_142b43f20

// @f4 0x142b43f30
namespace f4m_142b43f30 {
extern uint64_t DAT_145a73890;

void FUN_142b43f30()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b43f30

// @f4 0x142b43f40
namespace f4m_142b43f40 {
extern uint64_t DAT_145a73898;

void FUN_142b43f40()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b43f40

// @f4 0x142b43f50
namespace f4m_142b43f50 {
void DAT_142c05210();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b43f50()
{
    return FUN_142936bcc(DAT_142c05210);
}
}   // namespace f4m_142b43f50

// @f4 0x142b43f60
namespace f4m_142b43f60 {
void DAT_142c05220();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b43f60()
{
    return FUN_142936bcc(DAT_142c05220);
}
}   // namespace f4m_142b43f60

// @f4 0x142b43f70
namespace f4m_142b43f70 {
void DAT_142c05230();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b43f70()
{
    return FUN_142936bcc(DAT_142c05230);
}
}   // namespace f4m_142b43f70

// @f4 0x142b43f80
namespace f4m_142b43f80 {
extern uint64_t DAT_145a73890;

void FUN_142b43f80()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b43f80

// @f4 0x142b43f90
namespace f4m_142b43f90 {
extern uint64_t DAT_145a73898;

void FUN_142b43f90()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b43f90

// @f4 0x142b43fa0
namespace f4m_142b43fa0 {
void DAT_142c05240();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b43fa0()
{
    return FUN_142936bcc(DAT_142c05240);
}
}   // namespace f4m_142b43fa0

// @f4 0x142b43fb0
namespace f4m_142b43fb0 {
void DAT_142c05250();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b43fb0()
{
    return FUN_142936bcc(DAT_142c05250);
}
}   // namespace f4m_142b43fb0

// @f4 0x142b43fc0
namespace f4m_142b43fc0 {
void DAT_142c05260();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b43fc0()
{
    return FUN_142936bcc(DAT_142c05260);
}
}   // namespace f4m_142b43fc0

// @f4 0x142b43fd0
namespace f4m_142b43fd0 {
extern uint64_t DAT_145a73890;

void FUN_142b43fd0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b43fd0

// @f4 0x142b43fe0
namespace f4m_142b43fe0 {
extern uint64_t DAT_145a73898;

void FUN_142b43fe0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b43fe0

// @f4 0x142b43ff0
namespace f4m_142b43ff0 {
void DAT_142c05270();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b43ff0()
{
    return FUN_142936bcc(DAT_142c05270);
}
}   // namespace f4m_142b43ff0
