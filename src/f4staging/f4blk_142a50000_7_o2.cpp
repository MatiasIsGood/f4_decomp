// src/f4staging/f4blk_142a50000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142a57010
namespace f4m_142a57010 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8960();
extern uint64_t DAT_145a03158;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57010() {
    FUN_141b41ca0(&DAT_145a03158);
    FUN_142936bcc(DAT_142bb8960);
}
}   // namespace f4m_142a57010

// @f4 0x142a57030
namespace f4m_142a57030 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8970();
extern uint64_t DAT_145a03150;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57030() {
    FUN_141b41ca0(&DAT_145a03150);
    FUN_142936bcc(DAT_142bb8970);
}
}   // namespace f4m_142a57030

// @f4 0x142a57050
namespace f4m_142a57050 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8980();
extern uint64_t DAT_1458cd178;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57050() {
    FUN_141b41ca0(&DAT_1458cd178);
    FUN_142936bcc(DAT_142bb8980);
}
}   // namespace f4m_142a57050

// @f4 0x142a57070
namespace f4m_142a57070 {
struct FixedString {
    const char* text;
};

extern FixedString DAT_145a03168;

void FUN_141b41ca0(FixedString*);
void DAT_142bb8990();
int FUN_142936bcc(void (*cleanup)());

int FUN_142a57070()
{
    FUN_141b41ca0(&DAT_145a03168);
    return FUN_142936bcc(DAT_142bb8990);
}
}   // namespace f4m_142a57070

// @f4 0x142a57090
namespace f4m_142a57090 {
struct FixedString
{
    const void* entry;
};

extern FixedString DAT_145a03178;

FixedString* FUN_141b41ca0(FixedString* string);
void FUN_142bb89a0();
int FUN_142936bcc(void (*cleanup)());

int FUN_142a57090()
{
    FUN_141b41ca0(&DAT_145a03178);
    return FUN_142936bcc(FUN_142bb89a0);
}
}   // namespace f4m_142a57090

// @f4 0x142a570b0
namespace f4m_142a570b0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb89b0();
extern uint64_t DAT_145a03188;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a570b0() {
    FUN_141b41ca0(&DAT_145a03188);
    FUN_142936bcc(DAT_142bb89b0);
}
}   // namespace f4m_142a570b0

// @f4 0x142a570d0
namespace f4m_142a570d0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb89c0();
extern uint64_t DAT_145a03198;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a570d0() {
    FUN_141b41ca0(&DAT_145a03198);
    FUN_142936bcc(DAT_142bb89c0);
}
}   // namespace f4m_142a570d0

// @f4 0x142a570f0
namespace f4m_142a570f0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb89d0();
extern uint64_t DAT_145a031b0;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a570f0() {
    FUN_141b41ca0(&DAT_145a031b0);
    FUN_142936bcc(DAT_142bb89d0);
}
}   // namespace f4m_142a570f0

// @f4 0x142a57110
namespace f4m_142a57110 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb89e0();
extern uint64_t DAT_145a031c0;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57110() {
    FUN_141b41ca0(&DAT_145a031c0);
    FUN_142936bcc(DAT_142bb89e0);
}
}   // namespace f4m_142a57110

// @f4 0x142a57130
namespace f4m_142a57130 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb89f0();
extern uint64_t DAT_1458cea60;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57130() {
    FUN_141b41ca0(&DAT_1458cea60);
    FUN_142936bcc(DAT_142bb89f0);
}
}   // namespace f4m_142a57130

// @f4 0x142a57150
namespace f4m_142a57150 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8a00();
extern uint64_t DAT_145a031d0;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57150() {
    FUN_141b41ca0(&DAT_145a031d0);
    FUN_142936bcc(DAT_142bb8a00);
}
}   // namespace f4m_142a57150

// @f4 0x142a57170
namespace f4m_142a57170 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8a10();
extern uint64_t DAT_1458ceae0;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57170() {
    FUN_141b41ca0(&DAT_1458ceae0);
    FUN_142936bcc(DAT_142bb8a10);
}
}   // namespace f4m_142a57170

// @f4 0x142a57190
namespace f4m_142a57190 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8a20();
extern uint64_t DAT_1459da1c0;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57190() {
    FUN_141b41ca0(&DAT_1459da1c0);
    FUN_142936bcc(DAT_142bb8a20);
}
}   // namespace f4m_142a57190

// @f4 0x142a571b0
namespace f4m_142a571b0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8a30();
extern uint64_t DAT_145a031d8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a571b0() {
    FUN_141b41ca0(&DAT_145a031d8);
    FUN_142936bcc(DAT_142bb8a30);
}
}   // namespace f4m_142a571b0

// @f4 0x142a571d0
namespace f4m_142a571d0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8a40();
extern uint64_t DAT_145a031e8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a571d0() {
    FUN_141b41ca0(&DAT_145a031e8);
    FUN_142936bcc(DAT_142bb8a40);
}
}   // namespace f4m_142a571d0

// @f4 0x142a571f0
namespace f4m_142a571f0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8a50();
extern uint64_t DAT_145a031f0;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a571f0() {
    FUN_141b41ca0(&DAT_145a031f0);
    FUN_142936bcc(DAT_142bb8a50);
}
}   // namespace f4m_142a571f0

// @f4 0x142a57210
namespace f4m_142a57210 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8a60();
extern uint64_t DAT_1458ceb90;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57210() {
    FUN_141b41ca0(&DAT_1458ceb90);
    FUN_142936bcc(DAT_142bb8a60);
}
}   // namespace f4m_142a57210

// @f4 0x142a57230
namespace f4m_142a57230 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8a70();
extern uint64_t DAT_1458ceba0;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57230() {
    FUN_141b41ca0(&DAT_1458ceba0);
    FUN_142936bcc(DAT_142bb8a70);
}
}   // namespace f4m_142a57230

// @f4 0x142a57250
namespace f4m_142a57250 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8a80();
extern uint64_t DAT_145a031a0;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57250() {
    FUN_141b41ca0(&DAT_145a031a0);
    FUN_142936bcc(DAT_142bb8a80);
}
}   // namespace f4m_142a57250

// @f4 0x142a57270
namespace f4m_142a57270 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8a90();
extern uint64_t DAT_145a03200;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57270() {
    FUN_141b41ca0(&DAT_145a03200);
    FUN_142936bcc(DAT_142bb8a90);
}
}   // namespace f4m_142a57270

// @f4 0x142a57290
namespace f4m_142a57290 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8aa0();
extern uint64_t DAT_145a03210;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57290() {
    FUN_141b41ca0(&DAT_145a03210);
    FUN_142936bcc(DAT_142bb8aa0);
}
}   // namespace f4m_142a57290

// @f4 0x142a572b0
namespace f4m_142a572b0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8ab0();
extern uint64_t DAT_145a03220;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a572b0() {
    FUN_141b41ca0(&DAT_145a03220);
    FUN_142936bcc(DAT_142bb8ab0);
}
}   // namespace f4m_142a572b0

// @f4 0x142a572d0
namespace f4m_142a572d0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8ac0();
extern uint64_t DAT_145a03230;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a572d0() {
    FUN_141b41ca0(&DAT_145a03230);
    FUN_142936bcc(DAT_142bb8ac0);
}
}   // namespace f4m_142a572d0

// @f4 0x142a572f0
namespace f4m_142a572f0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8ad0();
extern uint64_t DAT_145a03240;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a572f0() {
    FUN_141b41ca0(&DAT_145a03240);
    FUN_142936bcc(DAT_142bb8ad0);
}
}   // namespace f4m_142a572f0

// @f4 0x142a57310
namespace f4m_142a57310 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8ae0();
extern uint64_t DAT_1438ccff0;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57310() {
    FUN_141b41ca0(&DAT_1438ccff0);
    FUN_142936bcc(DAT_142bb8ae0);
}
}   // namespace f4m_142a57310

// @f4 0x142a57330
namespace f4m_142a57330 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8af0();
extern uint64_t DAT_1438cd008;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57330() {
    FUN_141b41ca0(&DAT_1438cd008);
    FUN_142936bcc(DAT_142bb8af0);
}
}   // namespace f4m_142a57330

// @f4 0x142a57350
namespace f4m_142a57350 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8b00();
extern uint64_t DAT_1458cd030;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57350() {
    FUN_141b41ca0(&DAT_1458cd030);
    FUN_142936bcc(DAT_142bb8b00);
}
}   // namespace f4m_142a57350

// @f4 0x142a57370
namespace f4m_142a57370 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8b10();
extern uint64_t DAT_1458cd050;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57370() {
    FUN_141b41ca0(&DAT_1458cd050);
    FUN_142936bcc(DAT_142bb8b10);
}
}   // namespace f4m_142a57370

// @f4 0x142a57390
namespace f4m_142a57390 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8b20();
extern uint64_t DAT_145a030a8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57390() {
    FUN_141b41ca0(&DAT_145a030a8);
    FUN_142936bcc(DAT_142bb8b20);
}
}   // namespace f4m_142a57390

// @f4 0x142a573b0
namespace f4m_142a573b0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8b30();
extern uint64_t DAT_145a030b8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a573b0() {
    FUN_141b41ca0(&DAT_145a030b8);
    FUN_142936bcc(DAT_142bb8b30);
}
}   // namespace f4m_142a573b0

// @f4 0x142a573d0
namespace f4m_142a573d0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8b40();
extern uint64_t DAT_145a030d8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a573d0() {
    FUN_141b41ca0(&DAT_145a030d8);
    FUN_142936bcc(DAT_142bb8b40);
}
}   // namespace f4m_142a573d0

// @f4 0x142a573f0
namespace f4m_142a573f0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8b50();
extern uint64_t DAT_145a030c8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a573f0() {
    FUN_141b41ca0(&DAT_145a030c8);
    FUN_142936bcc(DAT_142bb8b50);
}
}   // namespace f4m_142a573f0

// @f4 0x142a57410
namespace f4m_142a57410 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8b60();
extern uint64_t DAT_1458cd120;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57410() {
    FUN_141b41ca0(&DAT_1458cd120);
    FUN_142936bcc(DAT_142bb8b60);
}
}   // namespace f4m_142a57410

// @f4 0x142a57430
namespace f4m_142a57430 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8b70();
extern uint64_t DAT_145a030e8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57430() {
    FUN_141b41ca0(&DAT_145a030e8);
    FUN_142936bcc(DAT_142bb8b70);
}
}   // namespace f4m_142a57430

// @f4 0x142a57450
namespace f4m_142a57450 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8b80();
extern uint64_t DAT_145a030f8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57450() {
    FUN_141b41ca0(&DAT_145a030f8);
    FUN_142936bcc(DAT_142bb8b80);
}
}   // namespace f4m_142a57450

// @f4 0x142a57470
namespace f4m_142a57470 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8b90();
extern uint64_t DAT_145a03108;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57470() {
    FUN_141b41ca0(&DAT_145a03108);
    FUN_142936bcc(DAT_142bb8b90);
}
}   // namespace f4m_142a57470

// @f4 0x142a57490
namespace f4m_142a57490 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8ba0();
extern uint64_t DAT_145a03118;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57490() {
    FUN_141b41ca0(&DAT_145a03118);
    FUN_142936bcc(DAT_142bb8ba0);
}
}   // namespace f4m_142a57490

// @f4 0x142a574b0
namespace f4m_142a574b0 {
// Static initializer: constructs the global object at DAT_145a03128 and registers its exit-time teardown.

struct StaticObject
{
	void FUN_141b41ca0();

	uint64_t unk00;  // 00
};

extern StaticObject DAT_145a03128;

void FUN_142bb8bb0();
int FUN_142936bcc(void (*a_func)());

void FUN_142a574b0()
{
	DAT_145a03128.FUN_141b41ca0();
	FUN_142936bcc(FUN_142bb8bb0);
}
}   // namespace f4m_142a574b0

// @f4 0x142a574d0
namespace f4m_142a574d0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8bc0();
extern uint64_t DAT_145a03140;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a574d0() {
    FUN_141b41ca0(&DAT_145a03140);
    FUN_142936bcc(DAT_142bb8bc0);
}
}   // namespace f4m_142a574d0

// @f4 0x142a574f0
namespace f4m_142a574f0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8bd0();
extern uint64_t DAT_145a03160;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a574f0() {
    FUN_141b41ca0(&DAT_145a03160);
    FUN_142936bcc(DAT_142bb8bd0);
}
}   // namespace f4m_142a574f0

// @f4 0x142a57510
namespace f4m_142a57510 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8be0();
extern uint64_t DAT_1458cd180;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57510() {
    FUN_141b41ca0(&DAT_1458cd180);
    FUN_142936bcc(DAT_142bb8be0);
}
}   // namespace f4m_142a57510

// @f4 0x142a57530
namespace f4m_142a57530 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8bf0();
extern uint64_t DAT_145a03170;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57530() {
    FUN_141b41ca0(&DAT_145a03170);
    FUN_142936bcc(DAT_142bb8bf0);
}
}   // namespace f4m_142a57530

// @f4 0x142a57550
namespace f4m_142a57550 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8c00();
extern uint64_t DAT_145a03180;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57550() {
    FUN_141b41ca0(&DAT_145a03180);
    FUN_142936bcc(DAT_142bb8c00);
}
}   // namespace f4m_142a57550

// @f4 0x142a57570
namespace f4m_142a57570 {
// dynamic initializer for 'BGSTypedItem<BGSProcedureKeepAnEyeOnExecState,IProcedureTreeExecState>::TypeName'  // src: PDB 1.10.155

extern unsigned char DAT_145a03190[];   // TypeName fixed string

void FUN_141b41ca0(void* thisPtr);      // BSFixedString::BSFixedString  // src: PDB 1.10.155
__int64 FUN_142936bcc(__int64 callback);// atexit registration
void FUN_142bb8c10();                   // atexit destructor for TypeName

__int64 FUN_142a57570()
{
	FUN_141b41ca0(DAT_145a03190);
	return FUN_142936bcc((__int64)FUN_142bb8c10);
}
}   // namespace f4m_142a57570

// @f4 0x142a57590
namespace f4m_142a57590 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8c20();
extern uint64_t DAT_145a031a8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57590() {
    FUN_141b41ca0(&DAT_145a031a8);
    FUN_142936bcc(DAT_142bb8c20);
}
}   // namespace f4m_142a57590

// @f4 0x142a575b0
namespace f4m_142a575b0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8c30();
extern uint64_t DAT_145a031b8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a575b0() {
    FUN_141b41ca0(&DAT_145a031b8);
    FUN_142936bcc(DAT_142bb8c30);
}
}   // namespace f4m_142a575b0

// @f4 0x142a575d0
namespace f4m_142a575d0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8c40();
extern uint64_t DAT_145a031c8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a575d0() {
    FUN_141b41ca0(&DAT_145a031c8);
    FUN_142936bcc(DAT_142bb8c40);
}
}   // namespace f4m_142a575d0

// @f4 0x142a575f0
namespace f4m_142a575f0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8c50();
extern uint64_t DAT_1458cea68;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a575f0() {
    FUN_141b41ca0(&DAT_1458cea68);
    FUN_142936bcc(DAT_142bb8c50);
}
}   // namespace f4m_142a575f0

// @f4 0x142a57610
namespace f4m_142a57610 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8c60();
extern uint64_t DAT_1458ceae8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57610() {
    FUN_141b41ca0(&DAT_1458ceae8);
    FUN_142936bcc(DAT_142bb8c60);
}
}   // namespace f4m_142a57610

// @f4 0x142a57630
namespace f4m_142a57630 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8c70();
extern uint64_t DAT_1459da1c8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57630() {
    FUN_141b41ca0(&DAT_1459da1c8);
    FUN_142936bcc(DAT_142bb8c70);
}
}   // namespace f4m_142a57630

// @f4 0x142a57650
namespace f4m_142a57650 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8c80();
extern uint64_t DAT_145a031e0;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57650() {
    FUN_141b41ca0(&DAT_145a031e0);
    FUN_142936bcc(DAT_142bb8c80);
}
}   // namespace f4m_142a57650

// @f4 0x142a57670
namespace f4m_142a57670 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8c90();
extern uint64_t DAT_145a031f8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57670() {
    FUN_141b41ca0(&DAT_145a031f8);
    FUN_142936bcc(DAT_142bb8c90);
}
}   // namespace f4m_142a57670

// @f4 0x142a57690
namespace f4m_142a57690 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8ca0();
extern uint64_t DAT_1458ceb98;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57690() {
    FUN_141b41ca0(&DAT_1458ceb98);
    FUN_142936bcc(DAT_142bb8ca0);
}
}   // namespace f4m_142a57690

// @f4 0x142a576b0
namespace f4m_142a576b0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8cb0();
extern uint64_t DAT_1458ceba8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a576b0() {
    FUN_141b41ca0(&DAT_1458ceba8);
    FUN_142936bcc(DAT_142bb8cb0);
}
}   // namespace f4m_142a576b0

// @f4 0x142a576d0
namespace f4m_142a576d0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8cc0();
extern uint64_t DAT_1458cd130;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a576d0() {
    FUN_141b41ca0(&DAT_1458cd130);
    FUN_142936bcc(DAT_142bb8cc0);
}
}   // namespace f4m_142a576d0

// @f4 0x142a576f0
namespace f4m_142a576f0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8cd0();
extern uint64_t DAT_1458cd168;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a576f0() {
    FUN_141b41ca0(&DAT_1458cd168);
    FUN_142936bcc(DAT_142bb8cd0);
}
}   // namespace f4m_142a576f0

// @f4 0x142a57710
namespace f4m_142a57710 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8ce0();
extern uint64_t DAT_1458cd170;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57710() {
    FUN_141b41ca0(&DAT_1458cd170);
    FUN_142936bcc(DAT_142bb8ce0);
}
}   // namespace f4m_142a57710

// @f4 0x142a57730
namespace f4m_142a57730 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8cf0();
extern uint64_t DAT_1458cd138;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57730() {
    FUN_141b41ca0(&DAT_1458cd138);
    FUN_142936bcc(DAT_142bb8cf0);
}
}   // namespace f4m_142a57730

// @f4 0x142a57750
namespace f4m_142a57750 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8d00();
extern uint64_t DAT_1458cd140;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57750() {
    FUN_141b41ca0(&DAT_1458cd140);
    FUN_142936bcc(DAT_142bb8d00);
}
}   // namespace f4m_142a57750

// @f4 0x142a57770
namespace f4m_142a57770 {
extern char DAT_1458cd158;
extern char DAT_142bb8d10;
extern void FUN_141b41ca0(void*);
extern void FUN_142936bcc(void*);

void FUN_142a57770()
{
    FUN_141b41ca0(&DAT_1458cd158);
    FUN_142936bcc(&DAT_142bb8d10);
}
}   // namespace f4m_142a57770

// @f4 0x142a57790
namespace f4m_142a57790 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8d20();
extern uint64_t DAT_1458cd160;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57790() {
    FUN_141b41ca0(&DAT_1458cd160);
    FUN_142936bcc(DAT_142bb8d20);
}
}   // namespace f4m_142a57790

// @f4 0x142a577b0
namespace f4m_142a577b0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8d30();
extern uint64_t DAT_1458cd148;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a577b0() {
    FUN_141b41ca0(&DAT_1458cd148);
    FUN_142936bcc(DAT_142bb8d30);
}
}   // namespace f4m_142a577b0

// @f4 0x142a577d0
namespace f4m_142a577d0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8d40();
extern uint64_t DAT_1458cd150;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a577d0() {
    FUN_141b41ca0(&DAT_1458cd150);
    FUN_142936bcc(DAT_142bb8d40);
}
}   // namespace f4m_142a577d0

// @f4 0x142a577f0
namespace f4m_142a577f0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8d50();
extern uint64_t DAT_145a03208;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a577f0() {
    FUN_141b41ca0(&DAT_145a03208);
    FUN_142936bcc(DAT_142bb8d50);
}
}   // namespace f4m_142a577f0

// @f4 0x142a57810
namespace f4m_142a57810 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8d60();
extern uint64_t DAT_145a03218;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57810() {
    FUN_141b41ca0(&DAT_145a03218);
    FUN_142936bcc(DAT_142bb8d60);
}
}   // namespace f4m_142a57810

// @f4 0x142a57830
namespace f4m_142a57830 {
// Global object built at startup; only its address is used here.
struct GlobalObject
{
    uint64_t objectData;
};

extern GlobalObject DAT_145a03228;

void FUN_141b41ca0(GlobalObject* object);
int FUN_142936bcc(void (*function)());
void DAT_142bb8d70();

// Startup initializer: constructs the global object and registers its teardown to run at exit.
void FUN_142a57830()
{
    FUN_141b41ca0(&DAT_145a03228);
    FUN_142936bcc(DAT_142bb8d70);
}
}   // namespace f4m_142a57830

// @f4 0x142a57850
namespace f4m_142a57850 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8d80();
extern uint64_t DAT_145a03238;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57850() {
    FUN_141b41ca0(&DAT_145a03238);
    FUN_142936bcc(DAT_142bb8d80);
}
}   // namespace f4m_142a57850

// @f4 0x142a57870
namespace f4m_142a57870 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb8d90();
extern uint64_t DAT_145a03248;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57870() {
    FUN_141b41ca0(&DAT_145a03248);
    FUN_142936bcc(DAT_142bb8d90);
}
}   // namespace f4m_142a57870

// @f4 0x142a57890
namespace f4m_142a57890 {
extern float DAT_145a03058;
extern float DAT_142c494e8;
extern float DAT_145a03054;

void FUN_142a57890()
{
	DAT_145a03054 = DAT_142c494e8 * DAT_145a03058;
}
}   // namespace f4m_142a57890

// @f4 0x142a578b0
namespace f4m_142a578b0 {
extern float DAT_143736760;
extern float DAT_145a03058;

void FUN_142a578b0()
{
    DAT_145a03058 = DAT_143736760;
}
}   // namespace f4m_142a578b0

// @f4 0x142a578d0
namespace f4m_142a578d0 {
extern unsigned char DAT_145a03070[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a578d0()
{
	FUN_1414a5bf0(DAT_145a03070, 0);
}
}   // namespace f4m_142a578d0

// @f4 0x142a578e0
namespace f4m_142a578e0 {
extern float DAT_143736794;
extern float DAT_145a0306c;

float FUN_142a578e0()
{
    DAT_145a0306c = 1.0f / DAT_143736794;
    return 1.0f / DAT_143736794;
}
}   // namespace f4m_142a578e0

// @f4 0x142a57900
namespace f4m_142a57900 {
extern float DAT_145a03054;
extern float DAT_145a03068;

void FUN_142a57900()
{
    DAT_145a03068 = DAT_145a03054;
}
}   // namespace f4m_142a57900

// @f4 0x142a57920
namespace f4m_142a57920 {
extern float DAT_145a03054;
extern float DAT_145a0305c;

void FUN_142a57920()
{
    DAT_145a0305c = DAT_145a03054;
}
}   // namespace f4m_142a57920

// @f4 0x142a57940
namespace f4m_142a57940 {
extern float DAT_145a03058;
extern float DAT_145a03060;

void FUN_142a57940()
{
    DAT_145a03060 = DAT_145a03058;
}
}   // namespace f4m_142a57940

// @f4 0x142a57960
namespace f4m_142a57960 {
extern float DAT_145a03058;
extern float DAT_145a03064;

void FUN_142a57960()
{
    DAT_145a03064 = DAT_145a03058;
}
}   // namespace f4m_142a57960

// @f4 0x142a57980
namespace f4m_142a57980 {
extern float DAT_145a0306c;
extern float DAT_145a03090;
extern float DAT_145a03094;
extern float DAT_145a03098;

void FUN_142a57980()
{
	DAT_145a03090 = DAT_145a0306c;
	DAT_145a03094 = DAT_145a0306c;
	DAT_145a03098 = DAT_145a0306c;
}
}   // namespace f4m_142a57980

// @f4 0x142a579b0
namespace f4m_142a579b0 {
extern float DAT_143736794;
extern float DAT_145a03080;
extern float DAT_145a03084;
extern float DAT_145a03088;

void FUN_142a579b0()
{
	DAT_145a03080 = DAT_143736794;
	DAT_145a03084 = DAT_143736794;
	DAT_145a03088 = DAT_143736794;
}
}   // namespace f4m_142a579b0

// @f4 0x142a579e0
namespace f4m_142a579e0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bb9080();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a579e0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bb9080);
}
}   // namespace f4m_142a579e0

// @f4 0x142a57a10
namespace f4m_142a57a10 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_142a57a10(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a57a10

// @f4 0x142a57a20
namespace f4m_142a57a20 {
extern uint8_t DAT_142bb90e0;
void* FUN_142936bcc(void*);

void* FUN_142a57a20(void) {
    return FUN_142936bcc(&DAT_142bb90e0);
}
}   // namespace f4m_142a57a20

// @f4 0x142a57a30
namespace f4m_142a57a30 {
extern uint8_t DAT_142bb90f0;
void* FUN_142936bcc(void*);

void* FUN_142a57a30(void) {
    return FUN_142936bcc(&DAT_142bb90f0);
}
}   // namespace f4m_142a57a30

// @f4 0x142a57a40
namespace f4m_142a57a40 {
extern uint8_t DAT_142bb9100;
void* FUN_142936bcc(void*);

void* FUN_142a57a40(void) {
    return FUN_142936bcc(&DAT_142bb9100);
}
}   // namespace f4m_142a57a40

// @f4 0x142a57a50
namespace f4m_142a57a50 {
extern uint8_t DAT_142bb9110;
void* FUN_142936bcc(void*);

void* FUN_142a57a50(void) {
    return FUN_142936bcc(&DAT_142bb9110);
}
}   // namespace f4m_142a57a50

// @f4 0x142a57a60
namespace f4m_142a57a60 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb9120();
extern uint64_t DAT_1458cd128;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57a60() {
    FUN_141b41ca0(&DAT_1458cd128);
    FUN_142936bcc(DAT_142bb9120);
}
}   // namespace f4m_142a57a60

// @f4 0x142a57a80
namespace f4m_142a57a80 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb9130();
extern uint64_t DAT_1458cd120;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57a80() {
    FUN_141b41ca0(&DAT_1458cd120);
    FUN_142936bcc(DAT_142bb9130);
}
}   // namespace f4m_142a57a80

// @f4 0x142a57aa0
namespace f4m_142a57aa0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb9140();
extern uint64_t DAT_1458cd130;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57aa0() {
    FUN_141b41ca0(&DAT_1458cd130);
    FUN_142936bcc(DAT_142bb9140);
}
}   // namespace f4m_142a57aa0

// @f4 0x142a57ac0
namespace f4m_142a57ac0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb9150();
extern uint64_t DAT_1458cd168;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57ac0() {
    FUN_141b41ca0(&DAT_1458cd168);
    FUN_142936bcc(DAT_142bb9150);
}
}   // namespace f4m_142a57ac0

// @f4 0x142a57ae0
namespace f4m_142a57ae0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb9160();
extern uint64_t DAT_1458cd170;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57ae0() {
    FUN_141b41ca0(&DAT_1458cd170);
    FUN_142936bcc(DAT_142bb9160);
}
}   // namespace f4m_142a57ae0

// @f4 0x142a57b00
namespace f4m_142a57b00 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb9170();
extern uint64_t DAT_1458cd138;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57b00() {
    FUN_141b41ca0(&DAT_1458cd138);
    FUN_142936bcc(DAT_142bb9170);
}
}   // namespace f4m_142a57b00

// @f4 0x142a57b20
namespace f4m_142a57b20 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb9180();
extern uint64_t DAT_1458cd140;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57b20() {
    FUN_141b41ca0(&DAT_1458cd140);
    FUN_142936bcc(DAT_142bb9180);
}
}   // namespace f4m_142a57b20

// @f4 0x142a57b40
namespace f4m_142a57b40 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb9190();
extern uint64_t DAT_1458cd158;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57b40() {
    FUN_141b41ca0(&DAT_1458cd158);
    FUN_142936bcc(DAT_142bb9190);
}
}   // namespace f4m_142a57b40

// @f4 0x142a57b60
namespace f4m_142a57b60 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb91a0();
extern uint64_t DAT_1458cd160;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57b60() {
    FUN_141b41ca0(&DAT_1458cd160);
    FUN_142936bcc(DAT_142bb91a0);
}
}   // namespace f4m_142a57b60

// @f4 0x142a57b80
namespace f4m_142a57b80 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb91b0();
extern uint64_t DAT_1458cd148;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57b80() {
    FUN_141b41ca0(&DAT_1458cd148);
    FUN_142936bcc(DAT_142bb91b0);
}
}   // namespace f4m_142a57b80

// @f4 0x142a57ba0
namespace f4m_142a57ba0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb91c0();
extern uint64_t DAT_1458cd150;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57ba0() {
    FUN_141b41ca0(&DAT_1458cd150);
    FUN_142936bcc(DAT_142bb91c0);
}
}   // namespace f4m_142a57ba0

// @f4 0x142a57bc0
namespace f4m_142a57bc0 {
extern float DAT_145a04f34;
extern float DAT_142c494e8;
extern float DAT_145a04f30;

void FUN_142a57bc0()
{
	DAT_145a04f30 = DAT_142c494e8 * DAT_145a04f34;
}
}   // namespace f4m_142a57bc0

// @f4 0x142a57be0
namespace f4m_142a57be0 {
extern float DAT_14373b768;
extern float DAT_145a04f34;

void FUN_142a57be0()
{
    DAT_145a04f34 = DAT_14373b768;
}
}   // namespace f4m_142a57be0

// @f4 0x142a57c00
namespace f4m_142a57c00 {
extern unsigned char DAT_145a04f40[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a57c00()
{
	FUN_1414a5bf0(DAT_145a04f40, 0);
}
}   // namespace f4m_142a57c00

// @f4 0x142a57c10
namespace f4m_142a57c10 {
extern float DAT_14373b79c;
extern float DAT_145a04f50;

float FUN_142a57c10()
{
    DAT_145a04f50 = 1.0f / DAT_14373b79c;
    return 1.0f / DAT_14373b79c;
}
}   // namespace f4m_142a57c10

// @f4 0x142a57c30
namespace f4m_142a57c30 {
extern float DAT_145a04f30;
extern float DAT_145a04f4c;

void FUN_142a57c30()
{
    DAT_145a04f4c = DAT_145a04f30;
}
}   // namespace f4m_142a57c30

// @f4 0x142a57c50
namespace f4m_142a57c50 {
extern float DAT_145a04f30;
extern float DAT_145a04f38;

void FUN_142a57c50()
{
    DAT_145a04f38 = DAT_145a04f30;
}
}   // namespace f4m_142a57c50

// @f4 0x142a57c70
namespace f4m_142a57c70 {
extern float DAT_145a04f34;
extern float DAT_145a04f3c;

void FUN_142a57c70()
{
    DAT_145a04f3c = DAT_145a04f34;
}
}   // namespace f4m_142a57c70

// @f4 0x142a57c90
namespace f4m_142a57c90 {
extern float DAT_145a04f34;
extern float DAT_145a04f48;

void FUN_142a57c90()
{
    DAT_145a04f48 = DAT_145a04f34;
}
}   // namespace f4m_142a57c90

// @f4 0x142a57cb0
namespace f4m_142a57cb0 {
extern float DAT_145a04f50;
extern float DAT_145a04f70;
extern float DAT_145a04f74;
extern float DAT_145a04f78;

void FUN_142a57cb0()
{
	DAT_145a04f70 = DAT_145a04f50;
	DAT_145a04f74 = DAT_145a04f50;
	DAT_145a04f78 = DAT_145a04f50;
}
}   // namespace f4m_142a57cb0

// @f4 0x142a57ce0
namespace f4m_142a57ce0 {
extern float DAT_14373b79c;
extern float DAT_145a04f60;
extern float DAT_145a04f64;
extern float DAT_145a04f68;

void FUN_142a57ce0()
{
	DAT_145a04f60 = DAT_14373b79c;
	DAT_145a04f64 = DAT_14373b79c;
	DAT_145a04f68 = DAT_14373b79c;
}
}   // namespace f4m_142a57ce0

// @f4 0x142a57d10
namespace f4m_142a57d10 {
extern unsigned char DAT_1438cd038[];
void FUN_142bb91e0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a57d10() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bb91e0);
}
}   // namespace f4m_142a57d10

// @f4 0x142a57d40
namespace f4m_142a57d40 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_142a57d40(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a57d40

// @f4 0x142a57d50
namespace f4m_142a57d50 {
extern uint8_t DAT_142bb9240;
void* FUN_142936bcc(void*);

void* FUN_142a57d50(void) {
    return FUN_142936bcc(&DAT_142bb9240);
}
}   // namespace f4m_142a57d50

// @f4 0x142a57d60
namespace f4m_142a57d60 {
extern uint8_t DAT_142bb9250;
void* FUN_142936bcc(void*);

void* FUN_142a57d60(void) {
    return FUN_142936bcc(&DAT_142bb9250);
}
}   // namespace f4m_142a57d60

// @f4 0x142a57d70
namespace f4m_142a57d70 {
extern uint8_t DAT_142bb9260;
void* FUN_142936bcc(void*);

void* FUN_142a57d70(void) {
    return FUN_142936bcc(&DAT_142bb9260);
}
}   // namespace f4m_142a57d70

// @f4 0x142a57d80
namespace f4m_142a57d80 {
extern uint8_t DAT_142bb9270;
void* FUN_142936bcc(void*);

void* FUN_142a57d80(void) {
    return FUN_142936bcc(&DAT_142bb9270);
}
}   // namespace f4m_142a57d80

// @f4 0x142a57d90
namespace f4m_142a57d90 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb9280();
extern uint64_t DAT_145a030a0;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57d90() {
    FUN_141b41ca0(&DAT_145a030a0);
    FUN_142936bcc(DAT_142bb9280);
}
}   // namespace f4m_142a57d90

// @f4 0x142a57db0
namespace f4m_142a57db0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb9290();
extern uint64_t DAT_145a030b0;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57db0() {
    FUN_141b41ca0(&DAT_145a030b0);
    FUN_142936bcc(DAT_142bb9290);
}
}   // namespace f4m_142a57db0

// @f4 0x142a57dd0
namespace f4m_142a57dd0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb92a0();
extern uint64_t DAT_1458cd128;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57dd0() {
    FUN_141b41ca0(&DAT_1458cd128);
    FUN_142936bcc(DAT_142bb92a0);
}
}   // namespace f4m_142a57dd0

// @f4 0x142a57df0
namespace f4m_142a57df0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb92b0();
extern uint64_t DAT_1458cd050;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57df0() {
    FUN_141b41ca0(&DAT_1458cd050);
    FUN_142936bcc(DAT_142bb92b0);
}
}   // namespace f4m_142a57df0

// @f4 0x142a57e10
namespace f4m_142a57e10 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb92c0();
extern uint64_t DAT_145a030a8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57e10() {
    FUN_141b41ca0(&DAT_145a030a8);
    FUN_142936bcc(DAT_142bb92c0);
}
}   // namespace f4m_142a57e10

// @f4 0x142a57e30
namespace f4m_142a57e30 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb92d0();
extern uint64_t DAT_145a030b8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57e30() {
    FUN_141b41ca0(&DAT_145a030b8);
    FUN_142936bcc(DAT_142bb92d0);
}
}   // namespace f4m_142a57e30

// @f4 0x142a57e50
namespace f4m_142a57e50 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb92e0();
extern uint64_t DAT_1458cd120;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57e50() {
    FUN_141b41ca0(&DAT_1458cd120);
    FUN_142936bcc(DAT_142bb92e0);
}
}   // namespace f4m_142a57e50

// @f4 0x142a57e70
namespace f4m_142a57e70 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb92f0();
extern uint64_t DAT_1458cd130;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57e70() {
    FUN_141b41ca0(&DAT_1458cd130);
    FUN_142936bcc(DAT_142bb92f0);
}
}   // namespace f4m_142a57e70

// @f4 0x142a57e90
namespace f4m_142a57e90 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb9300();
extern uint64_t DAT_1458cd168;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57e90() {
    FUN_141b41ca0(&DAT_1458cd168);
    FUN_142936bcc(DAT_142bb9300);
}
}   // namespace f4m_142a57e90

// @f4 0x142a57eb0
namespace f4m_142a57eb0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb9310();
extern uint64_t DAT_1458cd170;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57eb0() {
    FUN_141b41ca0(&DAT_1458cd170);
    FUN_142936bcc(DAT_142bb9310);
}
}   // namespace f4m_142a57eb0

// @f4 0x142a57ed0
namespace f4m_142a57ed0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb9320();
extern uint64_t DAT_1458cd138;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57ed0() {
    FUN_141b41ca0(&DAT_1458cd138);
    FUN_142936bcc(DAT_142bb9320);
}
}   // namespace f4m_142a57ed0

// @f4 0x142a57ef0
namespace f4m_142a57ef0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb9330();
extern uint64_t DAT_1458cd140;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57ef0() {
    FUN_141b41ca0(&DAT_1458cd140);
    FUN_142936bcc(DAT_142bb9330);
}
}   // namespace f4m_142a57ef0

// @f4 0x142a57f10
namespace f4m_142a57f10 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb9340();
extern uint64_t DAT_1458cd158;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57f10() {
    FUN_141b41ca0(&DAT_1458cd158);
    FUN_142936bcc(DAT_142bb9340);
}
}   // namespace f4m_142a57f10

// @f4 0x142a57f30
namespace f4m_142a57f30 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb9350();
extern uint64_t DAT_1458cd160;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57f30() {
    FUN_141b41ca0(&DAT_1458cd160);
    FUN_142936bcc(DAT_142bb9350);
}
}   // namespace f4m_142a57f30

// @f4 0x142a57f50
namespace f4m_142a57f50 {
extern char DAT_1458cd148[8];
void FUN_141b41ca0(void* str);
void DAT_142bb9360();
int FUN_142936bcc(void (*fn)());

// Constructs a global string and registers its exit-time destructor.
int FUN_142a57f50()
{
    FUN_141b41ca0(DAT_1458cd148);
    return FUN_142936bcc(DAT_142bb9360);
}
}   // namespace f4m_142a57f50

// @f4 0x142a57f70
namespace f4m_142a57f70 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb9370();
extern uint64_t DAT_1458cd150;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a57f70() {
    FUN_141b41ca0(&DAT_1458cd150);
    FUN_142936bcc(DAT_142bb9370);
}
}   // namespace f4m_142a57f70

// @f4 0x142a57f90
namespace f4m_142a57f90 {
extern float DAT_145a04f94;
extern float DAT_142c494e8;
extern float DAT_145a04f90;

void FUN_142a57f90()
{
	DAT_145a04f90 = DAT_142c494e8 * DAT_145a04f94;
}
}   // namespace f4m_142a57f90

// @f4 0x142a57fb0
namespace f4m_142a57fb0 {
extern float DAT_14373b9d0;
extern float DAT_145a04f94;

void FUN_142a57fb0()
{
    DAT_145a04f94 = DAT_14373b9d0;
}
}   // namespace f4m_142a57fb0

// @f4 0x142a57fd0
namespace f4m_142a57fd0 {
extern unsigned char DAT_145a04fa8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a57fd0()
{
	FUN_1414a5bf0(DAT_145a04fa8, 0);
}
}   // namespace f4m_142a57fd0

// @f4 0x142a57fe0
namespace f4m_142a57fe0 {
extern float DAT_14373ba64;
extern float DAT_145a04fb0;

float FUN_142a57fe0()
{
    DAT_145a04fb0 = 1.0f / DAT_14373ba64;
    return 1.0f / DAT_14373ba64;
}
}   // namespace f4m_142a57fe0
