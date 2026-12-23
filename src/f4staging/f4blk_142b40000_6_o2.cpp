// src/f4staging/f4blk_142b40000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142b462b0
namespace f4m_142b462b0 {
extern void* DAT_1438bbd88;
void* FUN_14259b760(const char*);

void FUN_142b462b0()
{
    DAT_1438bbd88 = FUN_14259b760(":");
}
}   // namespace f4m_142b462b0

// @f4 0x142b46410
namespace f4m_142b46410 {
extern volatile int64_t DAT_1466a4c30;

// Sets the global flag at 0x1466a4c30 to 1 atomically and returns the old value.
int64_t FUN_142b46410()
{
    return _InterlockedExchange64(&DAT_1466a4c30, 1);
}
}   // namespace f4m_142b46410

// @f4 0x142b46420
namespace f4m_142b46420 {
void DAT_142c067d0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b46420()
{
    return FUN_142936bcc(DAT_142c067d0);
}
}   // namespace f4m_142b46420

// @f4 0x142b46430
namespace f4m_142b46430 {
void DAT_142c067e0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b46430()
{
    return FUN_142936bcc(DAT_142c067e0);
}
}   // namespace f4m_142b46430

// @f4 0x142b46440
namespace f4m_142b46440 {
void DAT_142c067f0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b46440()
{
    return FUN_142936bcc(DAT_142c067f0);
}
}   // namespace f4m_142b46440

// @f4 0x142b46450
namespace f4m_142b46450 {
extern void* DAT_145a73890;

void FUN_142b46450()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b46450

// @f4 0x142b46460
namespace f4m_142b46460 {
extern void* DAT_145a73898;

void FUN_142b46460()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b46460

// @f4 0x142b46470
namespace f4m_142b46470 {
void DAT_142c06800();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b46470()
{
    return FUN_142936bcc(DAT_142c06800);
}
}   // namespace f4m_142b46470

// @f4 0x142b46480
namespace f4m_142b46480 {
void DAT_142c06810();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b46480()
{
    return FUN_142936bcc(DAT_142c06810);
}
}   // namespace f4m_142b46480

// @f4 0x142b46490
namespace f4m_142b46490 {
void DAT_142c06820();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b46490()
{
    return FUN_142936bcc(DAT_142c06820);
}
}   // namespace f4m_142b46490

// @f4 0x142b464a0
namespace f4m_142b464a0 {
extern void* DAT_145a73890;

void FUN_142b464a0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b464a0

// @f4 0x142b464b0
namespace f4m_142b464b0 {
extern __int64 DAT_145a73898;

void FUN_142b464b0()
{
	DAT_145a73898 = 0;
}
}   // namespace f4m_142b464b0

// @f4 0x142b464c0
namespace f4m_142b464c0 {
void DAT_142c06830();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b464c0()
{
    return FUN_142936bcc(DAT_142c06830);
}
}   // namespace f4m_142b464c0

// @f4 0x142b464d0
namespace f4m_142b464d0 {
void DAT_142c06840();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b464d0()
{
    return FUN_142936bcc(DAT_142c06840);
}
}   // namespace f4m_142b464d0

// @f4 0x142b464e0
namespace f4m_142b464e0 {
void DAT_142c06850();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b464e0()
{
    return FUN_142936bcc(DAT_142c06850);
}
}   // namespace f4m_142b464e0

// @f4 0x142b464f0
namespace f4m_142b464f0 {
extern void* DAT_145a73890;

void FUN_142b464f0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b464f0

// @f4 0x142b46500
namespace f4m_142b46500 {
extern void* DAT_145a73898;

void FUN_142b46500()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b46500

// @f4 0x142b46510
namespace f4m_142b46510 {
void DAT_142c06860();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b46510()
{
    return FUN_142936bcc(DAT_142c06860);
}
}   // namespace f4m_142b46510

// @f4 0x142b46520
namespace f4m_142b46520 {
void DAT_142c06870();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b46520()
{
    return FUN_142936bcc(DAT_142c06870);
}
}   // namespace f4m_142b46520

// @f4 0x142b46530
namespace f4m_142b46530 {
void DAT_142c06880();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b46530()
{
    return FUN_142936bcc(DAT_142c06880);
}
}   // namespace f4m_142b46530

// @f4 0x142b46540
namespace f4m_142b46540 {
extern void* DAT_145a73890;

void FUN_142b46540()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b46540

// @f4 0x142b46550
namespace f4m_142b46550 {
extern void* DAT_145a73898;

void FUN_142b46550()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b46550

// @f4 0x142b46560
namespace f4m_142b46560 {
void DAT_142c06890();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b46560()
{
    return FUN_142936bcc(DAT_142c06890);
}
}   // namespace f4m_142b46560

// @f4 0x142b46570
namespace f4m_142b46570 {
void DAT_142c068a0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b46570()
{
    return FUN_142936bcc(DAT_142c068a0);
}
}   // namespace f4m_142b46570

// @f4 0x142b46580
namespace f4m_142b46580 {
void DAT_142c068b0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b46580()
{
    return FUN_142936bcc(DAT_142c068b0);
}
}   // namespace f4m_142b46580

// @f4 0x142b46590
namespace f4m_142b46590 {
extern void* DAT_145a73890;

void FUN_142b46590()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b46590

// @f4 0x142b465a0
namespace f4m_142b465a0 {
extern void* DAT_145a73898;

void FUN_142b465a0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b465a0

// @f4 0x142b465b0
namespace f4m_142b465b0 {
void DAT_142c068c0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b465b0()
{
    return FUN_142936bcc(DAT_142c068c0);
}
}   // namespace f4m_142b465b0

// @f4 0x142b465c0
namespace f4m_142b465c0 {
extern char DAT_142c068d0;
void FUN_142936bcc(void *object);

void FUN_142b465c0() { FUN_142936bcc(&DAT_142c068d0); }
}   // namespace f4m_142b465c0

// @f4 0x142b465d0
namespace f4m_142b465d0 {
void DAT_142c068e0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b465d0()
{
    return FUN_142936bcc(DAT_142c068e0);
}
}   // namespace f4m_142b465d0

// @f4 0x142b465e0
namespace f4m_142b465e0 {
extern void* DAT_145a73890;

void FUN_142b465e0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b465e0

// @f4 0x142b465f0
namespace f4m_142b465f0 {
extern uint64_t DAT_145a73898;

void FUN_142b465f0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b465f0

// @f4 0x142b46600
namespace f4m_142b46600 {
void DAT_142c068f0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b46600()
{
    return FUN_142936bcc(DAT_142c068f0);
}
}   // namespace f4m_142b46600

// @f4 0x142b46610
namespace f4m_142b46610 {
void DAT_142c06900();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b46610()
{
    return FUN_142936bcc(DAT_142c06900);
}
}   // namespace f4m_142b46610

// @f4 0x142b46620
namespace f4m_142b46620 {
void DAT_142c06910();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b46620()
{
    return FUN_142936bcc(DAT_142c06910);
}
}   // namespace f4m_142b46620

// @f4 0x142b46630
namespace f4m_142b46630 {
extern uint64_t DAT_145a73890;

void FUN_142b46630()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b46630

// @f4 0x142b46640
namespace f4m_142b46640 {
extern uint64_t DAT_145a73898;

void FUN_142b46640()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b46640

// @f4 0x142b46650
namespace f4m_142b46650 {
void DAT_142c06920();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b46650()
{
    return FUN_142936bcc(DAT_142c06920);
}
}   // namespace f4m_142b46650

// @f4 0x142b46660
namespace f4m_142b46660 {
void DAT_142c06930();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b46660()
{
    return FUN_142936bcc(DAT_142c06930);
}
}   // namespace f4m_142b46660

// @f4 0x142b46670
namespace f4m_142b46670 {
void DAT_142c06940();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b46670()
{
    return FUN_142936bcc(DAT_142c06940);
}
}   // namespace f4m_142b46670

// @f4 0x142b46680
namespace f4m_142b46680 {
extern void* DAT_145a73890;

void FUN_142b46680()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b46680

// @f4 0x142b46690
namespace f4m_142b46690 {
extern void* DAT_145a73898;

void FUN_142b46690()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b46690

// @f4 0x142b466a0
namespace f4m_142b466a0 {
void DAT_142c06950();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b466a0()
{
    return FUN_142936bcc(DAT_142c06950);
}
}   // namespace f4m_142b466a0

// @f4 0x142b466b0
namespace f4m_142b466b0 {
void DAT_142c06960();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b466b0()
{
    return FUN_142936bcc(DAT_142c06960);
}
}   // namespace f4m_142b466b0

// @f4 0x142b466c0
namespace f4m_142b466c0 {
void DAT_142c06970();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b466c0()
{
    return FUN_142936bcc(DAT_142c06970);
}
}   // namespace f4m_142b466c0

// @f4 0x142b466d0
namespace f4m_142b466d0 {
extern uint64_t DAT_145a73890;

void FUN_142b466d0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b466d0

// @f4 0x142b466e0
namespace f4m_142b466e0 {
extern uint64_t DAT_145a73898;

void FUN_142b466e0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b466e0

// @f4 0x142b466f0
namespace f4m_142b466f0 {
void DAT_142c06980();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b466f0()
{
    return FUN_142936bcc(DAT_142c06980);
}
}   // namespace f4m_142b466f0

// @f4 0x142b46700
namespace f4m_142b46700 {
void DAT_142c06990();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b46700()
{
    return FUN_142936bcc(DAT_142c06990);
}
}   // namespace f4m_142b46700

// @f4 0x142b46710
namespace f4m_142b46710 {
void DAT_142c069a0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b46710()
{
    return FUN_142936bcc(DAT_142c069a0);
}
}   // namespace f4m_142b46710

// @f4 0x142b46720
namespace f4m_142b46720 {
extern void* DAT_145a73890;

void FUN_142b46720()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b46720

// @f4 0x142b46730
namespace f4m_142b46730 {
extern void* DAT_145a73898;

void FUN_142b46730()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b46730

// @f4 0x142b46740
namespace f4m_142b46740 {
void DAT_142c069b0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b46740()
{
    return FUN_142936bcc(DAT_142c069b0);
}
}   // namespace f4m_142b46740

// @f4 0x142b46750
namespace f4m_142b46750 {
void DAT_142c069c0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b46750()
{
    return FUN_142936bcc(DAT_142c069c0);
}
}   // namespace f4m_142b46750

// @f4 0x142b46760
namespace f4m_142b46760 {
void DAT_142c069d0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b46760()
{
    return FUN_142936bcc(DAT_142c069d0);
}
}   // namespace f4m_142b46760

// @f4 0x142b46770
namespace f4m_142b46770 {
extern void* DAT_145a73890;

void FUN_142b46770()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b46770

// @f4 0x142b46780
namespace f4m_142b46780 {
extern void* DAT_145a73898;

void FUN_142b46780()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b46780

// @f4 0x142b46790
namespace f4m_142b46790 {
void DAT_142c069e0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b46790()
{
    return FUN_142936bcc(DAT_142c069e0);
}
}   // namespace f4m_142b46790

// @f4 0x142b467a0
namespace f4m_142b467a0 {
void DAT_142c069f0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b467a0()
{
    return FUN_142936bcc(DAT_142c069f0);
}
}   // namespace f4m_142b467a0

// @f4 0x142b467b0
namespace f4m_142b467b0 {
void DAT_142c06a00();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b467b0()
{
    return FUN_142936bcc(DAT_142c06a00);
}
}   // namespace f4m_142b467b0

// @f4 0x142b467c0
namespace f4m_142b467c0 {
extern void* DAT_145a73890;

void FUN_142b467c0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b467c0

// @f4 0x142b467d0
namespace f4m_142b467d0 {
extern void* DAT_145a73898;

void FUN_142b467d0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b467d0

// @f4 0x142b467e0
namespace f4m_142b467e0 {
void DAT_142c06a10();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b467e0()
{
    return FUN_142936bcc(DAT_142c06a10);
}
}   // namespace f4m_142b467e0

// @f4 0x142b467f0
namespace f4m_142b467f0 {
void DAT_142c06a20();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b467f0()
{
    return FUN_142936bcc(DAT_142c06a20);
}
}   // namespace f4m_142b467f0

// @f4 0x142b46800
namespace f4m_142b46800 {
void DAT_142c06a30();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b46800()
{
    return FUN_142936bcc(DAT_142c06a30);
}
}   // namespace f4m_142b46800

// @f4 0x142b46810
namespace f4m_142b46810 {
extern void* DAT_145a73890;

void FUN_142b46810()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b46810

// @f4 0x142b46820
namespace f4m_142b46820 {
extern void* DAT_145a73898;

void FUN_142b46820()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b46820

// @f4 0x142b46830
namespace f4m_142b46830 {
void DAT_142c06a40();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b46830()
{
    return FUN_142936bcc(DAT_142c06a40);
}
}   // namespace f4m_142b46830

// @f4 0x142b46840
namespace f4m_142b46840 {
void DAT_142c06a50();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b46840()
{
    return FUN_142936bcc(DAT_142c06a50);
}
}   // namespace f4m_142b46840

// @f4 0x142b46850
namespace f4m_142b46850 {
void DAT_142c06a60();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b46850()
{
    return FUN_142936bcc(DAT_142c06a60);
}
}   // namespace f4m_142b46850

// @f4 0x142b46860
namespace f4m_142b46860 {
extern void* DAT_145a73890;

void FUN_142b46860()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b46860

// @f4 0x142b46870
namespace f4m_142b46870 {
extern void* DAT_145a73898;

void FUN_142b46870()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b46870

// @f4 0x142b46880
namespace f4m_142b46880 {
void DAT_142c06a70();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b46880()
{
    return FUN_142936bcc(DAT_142c06a70);
}
}   // namespace f4m_142b46880

// @f4 0x142b46890
namespace f4m_142b46890 {
void DAT_142c06a80();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b46890()
{
    return FUN_142936bcc(DAT_142c06a80);
}
}   // namespace f4m_142b46890

// @f4 0x142b468a0
namespace f4m_142b468a0 {
void DAT_142c06a90();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b468a0()
{
    return FUN_142936bcc(DAT_142c06a90);
}
}   // namespace f4m_142b468a0

// @f4 0x142b468b0
namespace f4m_142b468b0 {
extern void* DAT_145a73890;

void FUN_142b468b0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b468b0

// @f4 0x142b468c0
namespace f4m_142b468c0 {
extern void* DAT_145a73898;

void FUN_142b468c0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b468c0

// @f4 0x142b468d0
namespace f4m_142b468d0 {
void DAT_142c06aa0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b468d0()
{
    return FUN_142936bcc(DAT_142c06aa0);
}
}   // namespace f4m_142b468d0

// @f4 0x142b468e0
namespace f4m_142b468e0 {
void DAT_142c06ab0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b468e0()
{
    return FUN_142936bcc(DAT_142c06ab0);
}
}   // namespace f4m_142b468e0

// @f4 0x142b468f0
namespace f4m_142b468f0 {
void DAT_142c06ac0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b468f0()
{
    return FUN_142936bcc(DAT_142c06ac0);
}
}   // namespace f4m_142b468f0

// @f4 0x142b46900
namespace f4m_142b46900 {
extern void* DAT_145a73890;

void FUN_142b46900()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b46900

// @f4 0x142b46910
namespace f4m_142b46910 {
extern void* DAT_145a73898;

void FUN_142b46910()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b46910

// @f4 0x142b46920
namespace f4m_142b46920 {
void DAT_142c06ad0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b46920()
{
    return FUN_142936bcc(DAT_142c06ad0);
}
}   // namespace f4m_142b46920

// @f4 0x142b46930
namespace f4m_142b46930 {
void DAT_142c06ae0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b46930()
{
    return FUN_142936bcc(DAT_142c06ae0);
}
}   // namespace f4m_142b46930

// @f4 0x142b46940
namespace f4m_142b46940 {
void DAT_142c06af0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b46940()
{
    return FUN_142936bcc(DAT_142c06af0);
}
}   // namespace f4m_142b46940

// @f4 0x142b46950
namespace f4m_142b46950 {
extern void* DAT_145a73890;

void FUN_142b46950()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b46950

// @f4 0x142b46960
namespace f4m_142b46960 {
extern void* DAT_145a73898;

void FUN_142b46960()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b46960

// @f4 0x142b46970
namespace f4m_142b46970 {
void DAT_142c06b00();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b46970()
{
    return FUN_142936bcc(DAT_142c06b00);
}
}   // namespace f4m_142b46970

// @f4 0x142b46980
namespace f4m_142b46980 {
void DAT_142c06b10();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b46980()
{
    return FUN_142936bcc(DAT_142c06b10);
}
}   // namespace f4m_142b46980

// @f4 0x142b46990
namespace f4m_142b46990 {
void DAT_142c06b20();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b46990()
{
    return FUN_142936bcc(DAT_142c06b20);
}
}   // namespace f4m_142b46990

// @f4 0x142b469a0
namespace f4m_142b469a0 {
extern void* DAT_145a73890;

void FUN_142b469a0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b469a0

// @f4 0x142b469b0
namespace f4m_142b469b0 {
extern void* DAT_145a73898;

void FUN_142b469b0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b469b0

// @f4 0x142b469c0
namespace f4m_142b469c0 {
void DAT_142c06b30();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b469c0()
{
    return FUN_142936bcc(DAT_142c06b30);
}
}   // namespace f4m_142b469c0

// @f4 0x142b469d0
namespace f4m_142b469d0 {
void DAT_142c06b40();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b469d0()
{
    return FUN_142936bcc(DAT_142c06b40);
}
}   // namespace f4m_142b469d0

// @f4 0x142b469e0
namespace f4m_142b469e0 {
void DAT_142c06b50();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b469e0()
{
    return FUN_142936bcc(DAT_142c06b50);
}
}   // namespace f4m_142b469e0

// @f4 0x142b469f0
namespace f4m_142b469f0 {
extern void* DAT_145a73890;

void FUN_142b469f0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b469f0

// @f4 0x142b46a00
namespace f4m_142b46a00 {
extern void* DAT_145a73898;

void FUN_142b46a00()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b46a00

// @f4 0x142b46a10
namespace f4m_142b46a10 {
void DAT_142c06b60();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b46a10()
{
    return FUN_142936bcc(DAT_142c06b60);
}
}   // namespace f4m_142b46a10

// @f4 0x142b46a20
namespace f4m_142b46a20 {
void DAT_142c06b70();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b46a20()
{
    return FUN_142936bcc(DAT_142c06b70);
}
}   // namespace f4m_142b46a20

// @f4 0x142b46a30
namespace f4m_142b46a30 {
void DAT_142c06b80();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b46a30()
{
    return FUN_142936bcc(DAT_142c06b80);
}
}   // namespace f4m_142b46a30

// @f4 0x142b46a40
namespace f4m_142b46a40 {
extern void* DAT_145a73890;

void FUN_142b46a40()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b46a40

// @f4 0x142b46a50
namespace f4m_142b46a50 {
extern void* DAT_145a73898;

void FUN_142b46a50()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b46a50

// @f4 0x142b46a60
namespace f4m_142b46a60 {
void DAT_142c06b90();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b46a60()
{
    return FUN_142936bcc(DAT_142c06b90);
}
}   // namespace f4m_142b46a60

// @f4 0x142b46a70
namespace f4m_142b46a70 {
void DAT_142c06ba0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b46a70()
{
    return FUN_142936bcc(DAT_142c06ba0);
}
}   // namespace f4m_142b46a70

// @f4 0x142b46a80
namespace f4m_142b46a80 {
void DAT_142c06bb0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b46a80()
{
    return FUN_142936bcc(DAT_142c06bb0);
}
}   // namespace f4m_142b46a80

// @f4 0x142b46a90
namespace f4m_142b46a90 {
extern void* DAT_145a73890;

void FUN_142b46a90()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b46a90

// @f4 0x142b46aa0
namespace f4m_142b46aa0 {
extern void* DAT_145a73898;

void FUN_142b46aa0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b46aa0

// @f4 0x142b46ab0
namespace f4m_142b46ab0 {
void DAT_142c06bc0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b46ab0()
{
    return FUN_142936bcc(DAT_142c06bc0);
}
}   // namespace f4m_142b46ab0

// @f4 0x142b46ac0
namespace f4m_142b46ac0 {
void DAT_142c06bd0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b46ac0()
{
    return FUN_142936bcc(DAT_142c06bd0);
}
}   // namespace f4m_142b46ac0

// @f4 0x142b46ad0
namespace f4m_142b46ad0 {
void DAT_142c06be0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b46ad0()
{
    return FUN_142936bcc(DAT_142c06be0);
}
}   // namespace f4m_142b46ad0

// @f4 0x142b46ae0
namespace f4m_142b46ae0 {
extern void* DAT_145a73890;

void FUN_142b46ae0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b46ae0

// @f4 0x142b46af0
namespace f4m_142b46af0 {
extern void* DAT_145a73898;

void FUN_142b46af0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b46af0

// @f4 0x142b46b00
namespace f4m_142b46b00 {
void DAT_142c06bf0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b46b00()
{
    return FUN_142936bcc(DAT_142c06bf0);
}
}   // namespace f4m_142b46b00

// @f4 0x142b46b10
namespace f4m_142b46b10 {
void DAT_142c06c00();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b46b10()
{
    return FUN_142936bcc(DAT_142c06c00);
}
}   // namespace f4m_142b46b10

// @f4 0x142b46b20
namespace f4m_142b46b20 {
void DAT_142c06c10();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b46b20()
{
    return FUN_142936bcc(DAT_142c06c10);
}
}   // namespace f4m_142b46b20

// @f4 0x142b46b30
namespace f4m_142b46b30 {
extern void* DAT_145a73890;

void FUN_142b46b30()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b46b30

// @f4 0x142b46b40
namespace f4m_142b46b40 {
extern void* DAT_145a73898;

void FUN_142b46b40()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b46b40

// @f4 0x142b46b50
namespace f4m_142b46b50 {
void DAT_142c06c20();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b46b50()
{
    return FUN_142936bcc(DAT_142c06c20);
}
}   // namespace f4m_142b46b50

// @f4 0x142b46b60
namespace f4m_142b46b60 {
void DAT_142c06c30();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b46b60()
{
    return FUN_142936bcc(DAT_142c06c30);
}
}   // namespace f4m_142b46b60

// @f4 0x142b46b70
namespace f4m_142b46b70 {
void DAT_142c06c40();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b46b70()
{
    return FUN_142936bcc(DAT_142c06c40);
}
}   // namespace f4m_142b46b70

// @f4 0x142b46b80
namespace f4m_142b46b80 {
extern void* DAT_145a73890;

void FUN_142b46b80()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b46b80

// @f4 0x142b46b90
namespace f4m_142b46b90 {
extern void* DAT_145a73898;

void FUN_142b46b90()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b46b90

// @f4 0x142b46ba0
namespace f4m_142b46ba0 {
void DAT_142c06c50();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b46ba0()
{
    return FUN_142936bcc(DAT_142c06c50);
}
}   // namespace f4m_142b46ba0

// @f4 0x142b46bb0
namespace f4m_142b46bb0 {
void DAT_142c06c60();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b46bb0()
{
    return FUN_142936bcc(DAT_142c06c60);
}
}   // namespace f4m_142b46bb0

// @f4 0x142b46bc0
namespace f4m_142b46bc0 {
void DAT_142c06c70();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b46bc0()
{
    return FUN_142936bcc(DAT_142c06c70);
}
}   // namespace f4m_142b46bc0

// @f4 0x142b46bd0
namespace f4m_142b46bd0 {
extern void* DAT_145a73890;

void FUN_142b46bd0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b46bd0

// @f4 0x142b46be0
namespace f4m_142b46be0 {
extern void* DAT_145a73898;

void FUN_142b46be0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b46be0

// @f4 0x142b46bf0
namespace f4m_142b46bf0 {
void DAT_142c06c80();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b46bf0()
{
    return FUN_142936bcc(DAT_142c06c80);
}
}   // namespace f4m_142b46bf0

// @f4 0x142b46c00
namespace f4m_142b46c00 {
extern char DAT_142c06c90;
void FUN_142936bcc(void *object);

void FUN_142b46c00() { FUN_142936bcc(&DAT_142c06c90); }
}   // namespace f4m_142b46c00

// @f4 0x142b46c10
namespace f4m_142b46c10 {
void DAT_142c06ca0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b46c10()
{
    return FUN_142936bcc(DAT_142c06ca0);
}
}   // namespace f4m_142b46c10

// @f4 0x142b46c20
namespace f4m_142b46c20 {
extern void* DAT_145a73890;

void FUN_142b46c20()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b46c20

// @f4 0x142b46c30
namespace f4m_142b46c30 {
extern void* DAT_145a73898;

void FUN_142b46c30()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b46c30

// @f4 0x142b46c40
namespace f4m_142b46c40 {
void DAT_142c06cb0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b46c40()
{
    return FUN_142936bcc(DAT_142c06cb0);
}
}   // namespace f4m_142b46c40

// @f4 0x142b46c50
namespace f4m_142b46c50 {
void DAT_142c06cc0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b46c50()
{
    return FUN_142936bcc(DAT_142c06cc0);
}
}   // namespace f4m_142b46c50

// @f4 0x142b46c60
namespace f4m_142b46c60 {
void DAT_142c06cd0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b46c60()
{
    return FUN_142936bcc(DAT_142c06cd0);
}
}   // namespace f4m_142b46c60

// @f4 0x142b46c70
namespace f4m_142b46c70 {
extern void* DAT_145a73890;

void FUN_142b46c70()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b46c70

// @f4 0x142b46c80
namespace f4m_142b46c80 {
extern void* DAT_145a73898;

void FUN_142b46c80()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b46c80

// @f4 0x142b46c90
namespace f4m_142b46c90 {
void DAT_142c06ce0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b46c90()
{
    return FUN_142936bcc(DAT_142c06ce0);
}
}   // namespace f4m_142b46c90

// @f4 0x142b46ca0
namespace f4m_142b46ca0 {
void DAT_142c06cf0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b46ca0()
{
    return FUN_142936bcc(DAT_142c06cf0);
}
}   // namespace f4m_142b46ca0

// @f4 0x142b46cb0
namespace f4m_142b46cb0 {
void DAT_142c06d00();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b46cb0()
{
    return FUN_142936bcc(DAT_142c06d00);
}
}   // namespace f4m_142b46cb0

// @f4 0x142b46cc0
namespace f4m_142b46cc0 {
extern void* DAT_145a73890;

void FUN_142b46cc0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b46cc0

// @f4 0x142b46cd0
namespace f4m_142b46cd0 {
extern void* DAT_145a73898;

void FUN_142b46cd0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b46cd0

// @f4 0x142b46ce0
namespace f4m_142b46ce0 {
void DAT_142c06d10();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b46ce0()
{
    return FUN_142936bcc(DAT_142c06d10);
}
}   // namespace f4m_142b46ce0

// @f4 0x142b46cf0
namespace f4m_142b46cf0 {
void DAT_142c06d20();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b46cf0()
{
    return FUN_142936bcc(DAT_142c06d20);
}
}   // namespace f4m_142b46cf0

// @f4 0x142b46d00
namespace f4m_142b46d00 {
void DAT_142c06d30();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b46d00()
{
    return FUN_142936bcc(DAT_142c06d30);
}
}   // namespace f4m_142b46d00

// @f4 0x142b46d10
namespace f4m_142b46d10 {
extern void* DAT_145a73890;

void FUN_142b46d10()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b46d10

// @f4 0x142b46d20
namespace f4m_142b46d20 {
extern void* DAT_145a73898;

void FUN_142b46d20()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b46d20

// @f4 0x142b46d30
namespace f4m_142b46d30 {
void DAT_142c06d40();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b46d30()
{
    return FUN_142936bcc(DAT_142c06d40);
}
}   // namespace f4m_142b46d30

// @f4 0x142b46d40
namespace f4m_142b46d40 {
void FUN_142936bcc(void (*)());
void FUN_142c06d50();

void FUN_142b46d40()
{
    FUN_142936bcc(FUN_142c06d50);
}
}   // namespace f4m_142b46d40

// @f4 0x142b46d50
namespace f4m_142b46d50 {
void FUN_142936bcc(void (*)());
void FUN_142c06d60();

void FUN_142b46d50()
{
    FUN_142936bcc(FUN_142c06d60);
}
}   // namespace f4m_142b46d50

// @f4 0x142b46d60
namespace f4m_142b46d60 {
extern void* DAT_145a73890;

void FUN_142b46d60()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b46d60

// @f4 0x142b46d70
namespace f4m_142b46d70 {
extern void* DAT_145a73898;

void FUN_142b46d70()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b46d70

// @f4 0x142b46d80
namespace f4m_142b46d80 {
void FUN_142936bcc(void (*)());
void FUN_142c06d70();

void FUN_142b46d80()
{
    FUN_142936bcc(FUN_142c06d70);
}
}   // namespace f4m_142b46d80

// @f4 0x142b46d90
namespace f4m_142b46d90 {
void FUN_142936bcc(void (*)());
void FUN_142c06d80();

void FUN_142b46d90()
{
    FUN_142936bcc(FUN_142c06d80);
}
}   // namespace f4m_142b46d90

// @f4 0x142b46da0
namespace f4m_142b46da0 {
void FUN_142936bcc(void (*)());
void FUN_142c06d90();

void FUN_142b46da0()
{
    FUN_142936bcc(FUN_142c06d90);
}
}   // namespace f4m_142b46da0

// @f4 0x142b46db0
namespace f4m_142b46db0 {
extern void* DAT_145a73890;

void FUN_142b46db0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b46db0

// @f4 0x142b46dc0
namespace f4m_142b46dc0 {
extern void* DAT_145a73898;

void FUN_142b46dc0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b46dc0

// @f4 0x142b46dd0
namespace f4m_142b46dd0 {
void FUN_142936bcc(void (*)());
void FUN_142c06da0();

void FUN_142b46dd0()
{
    FUN_142936bcc(FUN_142c06da0);
}
}   // namespace f4m_142b46dd0

// @f4 0x142b46de0
namespace f4m_142b46de0 {
void FUN_142936bcc(void (*)());
void FUN_142c06db0();

void FUN_142b46de0()
{
    FUN_142936bcc(FUN_142c06db0);
}
}   // namespace f4m_142b46de0

// @f4 0x142b46df0
namespace f4m_142b46df0 {
void FUN_142936bcc(void (*)());
void FUN_142c06dc0();

void FUN_142b46df0()
{
    FUN_142936bcc(FUN_142c06dc0);
}
}   // namespace f4m_142b46df0

// @f4 0x142b46e00
namespace f4m_142b46e00 {
extern void* DAT_145a73890;

void FUN_142b46e00()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b46e00

// @f4 0x142b46e10
namespace f4m_142b46e10 {
extern void* DAT_145a73898;

void FUN_142b46e10()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b46e10

// @f4 0x142b46e20
namespace f4m_142b46e20 {
void FUN_142936bcc(void (*)());
void FUN_142c06dd0();

void FUN_142b46e20()
{
    FUN_142936bcc(FUN_142c06dd0);
}
}   // namespace f4m_142b46e20

// @f4 0x142b46e30
namespace f4m_142b46e30 {
void FUN_142936bcc(void (*)());
void FUN_142c06de0();

void FUN_142b46e30()
{
    FUN_142936bcc(FUN_142c06de0);
}
}   // namespace f4m_142b46e30

// @f4 0x142b46e40
namespace f4m_142b46e40 {
void FUN_142936bcc(void (*)());
void FUN_142c06df0();

void FUN_142b46e40()
{
    FUN_142936bcc(FUN_142c06df0);
}
}   // namespace f4m_142b46e40

// @f4 0x142b46e50
namespace f4m_142b46e50 {
extern void* DAT_145a73890;

void FUN_142b46e50()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b46e50

// @f4 0x142b46e60
namespace f4m_142b46e60 {
extern void* DAT_145a73898;

void FUN_142b46e60()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b46e60

// @f4 0x142b46e70
namespace f4m_142b46e70 {
void FUN_142936bcc(void (*)());
void FUN_142c06e00();

void FUN_142b46e70()
{
    FUN_142936bcc(FUN_142c06e00);
}
}   // namespace f4m_142b46e70

// @f4 0x142b46e80
namespace f4m_142b46e80 {
void FUN_142936bcc(void (*)());
void FUN_142c06e10();

void FUN_142b46e80()
{
    FUN_142936bcc(FUN_142c06e10);
}
}   // namespace f4m_142b46e80

// @f4 0x142b46e90
namespace f4m_142b46e90 {
void FUN_142936bcc(void (*)());
void FUN_142c06e20();

void FUN_142b46e90()
{
    FUN_142936bcc(FUN_142c06e20);
}
}   // namespace f4m_142b46e90

// @f4 0x142b46ea0
namespace f4m_142b46ea0 {
extern void* DAT_145a73890;

void FUN_142b46ea0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b46ea0

// @f4 0x142b46eb0
namespace f4m_142b46eb0 {
extern void* DAT_145a73898;

void FUN_142b46eb0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b46eb0

// @f4 0x142b46ec0
namespace f4m_142b46ec0 {
void FUN_142936bcc(void (*)());
void FUN_142c06e30();

void FUN_142b46ec0()
{
    FUN_142936bcc(FUN_142c06e30);
}
}   // namespace f4m_142b46ec0

// @f4 0x142b46ed0
namespace f4m_142b46ed0 {
// Forward the exit-callback registration to the shared helper.
extern "C" int FUN_142936bcc(void* callback);
extern "C" char DAT_142c06e40;

int FUN_142b46ed0()
{
    return FUN_142936bcc(&DAT_142c06e40);
}
}   // namespace f4m_142b46ed0

// @f4 0x142b46ee0
namespace f4m_142b46ee0 {
void FUN_142936bcc(void (*)());
void FUN_142c06e50();

void FUN_142b46ee0()
{
    FUN_142936bcc(FUN_142c06e50);
}
}   // namespace f4m_142b46ee0

// @f4 0x142b46ef0
namespace f4m_142b46ef0 {
extern void* DAT_145a73890;

void FUN_142b46ef0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b46ef0

// @f4 0x142b46f00
namespace f4m_142b46f00 {
extern void* DAT_145a73898;

void FUN_142b46f00()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b46f00

// @f4 0x142b46f10
namespace f4m_142b46f10 {
void FUN_142936bcc(void (*)());
void FUN_142c06e60();

void FUN_142b46f10()
{
    FUN_142936bcc(FUN_142c06e60);
}
}   // namespace f4m_142b46f10

// @f4 0x142b46f20
namespace f4m_142b46f20 {
void FUN_142936bcc(void (*)());
void FUN_142c06e70();

void FUN_142b46f20()
{
    FUN_142936bcc(FUN_142c06e70);
}
}   // namespace f4m_142b46f20

// @f4 0x142b46f30
namespace f4m_142b46f30 {
void FUN_142936bcc(void (*)());
void FUN_142c06e80();

void FUN_142b46f30()
{
    FUN_142936bcc(FUN_142c06e80);
}
}   // namespace f4m_142b46f30

// @f4 0x142b46f40
namespace f4m_142b46f40 {
extern void* DAT_145a73890;

void FUN_142b46f40()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b46f40

// @f4 0x142b46f50
namespace f4m_142b46f50 {
extern void* DAT_145a73898;

void FUN_142b46f50()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b46f50

// @f4 0x142b46f60
namespace f4m_142b46f60 {
void FUN_142936bcc(void (*)());
void FUN_142c06e90();

void FUN_142b46f60()
{
    FUN_142936bcc(FUN_142c06e90);
}
}   // namespace f4m_142b46f60

// @f4 0x142b46f70
namespace f4m_142b46f70 {
void FUN_142936bcc(void (*)());
void FUN_142c06ea0();

void FUN_142b46f70()
{
    FUN_142936bcc(FUN_142c06ea0);
}
}   // namespace f4m_142b46f70

// @f4 0x142b46f80
namespace f4m_142b46f80 {
void FUN_142936bcc(void (*)());
void FUN_142c06eb0();

void FUN_142b46f80()
{
    FUN_142936bcc(FUN_142c06eb0);
}
}   // namespace f4m_142b46f80

// @f4 0x142b46f90
namespace f4m_142b46f90 {
extern void* DAT_145a73890;

void FUN_142b46f90()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b46f90

// @f4 0x142b46fa0
namespace f4m_142b46fa0 {
extern void* DAT_145a73898;

void FUN_142b46fa0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b46fa0

// @f4 0x142b46fb0
namespace f4m_142b46fb0 {
void FUN_142936bcc(void (*)());
void FUN_142c06ec0();

void FUN_142b46fb0()
{
    FUN_142936bcc(FUN_142c06ec0);
}
}   // namespace f4m_142b46fb0

// @f4 0x142b46fc0
namespace f4m_142b46fc0 {
void FUN_142936bcc(void (*)());
void FUN_142c06ed0();

void FUN_142b46fc0()
{
    FUN_142936bcc(FUN_142c06ed0);
}
}   // namespace f4m_142b46fc0

// @f4 0x142b46fd0
namespace f4m_142b46fd0 {
void FUN_142936bcc(void (*)());
void FUN_142c06ee0();

void FUN_142b46fd0()
{
    FUN_142936bcc(FUN_142c06ee0);
}
}   // namespace f4m_142b46fd0

// @f4 0x142b46fe0
namespace f4m_142b46fe0 {
extern void* DAT_145a73890;

void FUN_142b46fe0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b46fe0

// @f4 0x142b46ff0
namespace f4m_142b46ff0 {
extern void* DAT_145a73898;

void FUN_142b46ff0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b46ff0
