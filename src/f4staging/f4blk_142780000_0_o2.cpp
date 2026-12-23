// src/f4staging/f4blk_142780000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142780490
namespace f4m_142780490 {
uint64_t FUN_1400244d0(uint64_t, uint32_t);

uint64_t FUN_142780490(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    FUN_1400244d0(arg2 + 0x4, 0);
    return arg1;
}
}   // namespace f4m_142780490

// @f4 0x1427805c0
namespace f4m_1427805c0 {
extern void* DAT_143080f78[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427805c0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143080f78;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427805c0

// @f4 0x142780600
namespace f4m_142780600 {
extern void* DAT_143081068[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780600(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081068;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780600

// @f4 0x142780640
namespace f4m_142780640 {
extern void* DAT_1430810f8[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780640(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430810f8;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780640

// @f4 0x142780680
namespace f4m_142780680 {
extern void* DAT_143080f48[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780680(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143080f48;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780680

// @f4 0x1427806c0
namespace f4m_1427806c0 {
extern void* DAT_143081170[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427806c0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081170;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427806c0

// @f4 0x142780700
namespace f4m_142780700 {
extern void* DAT_143081278[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780700(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081278;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780700

// @f4 0x142780740
namespace f4m_142780740 {
extern void* DAT_143080f18[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780740(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143080f18;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780740

// @f4 0x142780780
namespace f4m_142780780 {
extern void* DAT_143081020[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780780(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081020;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780780

// @f4 0x1427807c0
namespace f4m_1427807c0 {
extern void* DAT_1430813e0[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427807c0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430813e0;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427807c0

// @f4 0x142780800
namespace f4m_142780800 {
extern void* DAT_143081260[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780800(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081260;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780800

// @f4 0x142780840
namespace f4m_142780840 {
extern void* DAT_1430813c8[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780840(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430813c8;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780840

// @f4 0x142780880
namespace f4m_142780880 {
extern void* DAT_1430812c0[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780880(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430812c0;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780880

// @f4 0x1427808c0
namespace f4m_1427808c0 {
extern void* DAT_143081428[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427808c0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081428;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427808c0

// @f4 0x142780900
namespace f4m_142780900 {
// Storage for the message text a cached error builds; only its address is used here.
struct CachedMessageText {
    void* data;  // 0x00
};

// A cached error message: a vtable, the callable that produces the text, and the text itself.
struct CachedErrorMessageImpl {
    void* vtable;               // 0x00
    void* callable;             // 0x08
    CachedMessageText text;     // 0x10
};

// The class's vtable.
extern char DAT_143081050;

// Initialises the shared error-message base.
void FUN_14270a120(CachedErrorMessageImpl* self);
// Constructs the message text storage.
void FUN_141b41ca0(CachedMessageText* text);

CachedErrorMessageImpl* FUN_142780900(CachedErrorMessageImpl* self, void* callable)
{
    FUN_14270a120(self);
    self->callable = callable;
    self->vtable = &DAT_143081050;
    FUN_141b41ca0(&self->text);
    return self;
}
}   // namespace f4m_142780900

// @f4 0x142780940
namespace f4m_142780940 {
extern void* DAT_143081140[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780940(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081140;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780940

// @f4 0x142780980
namespace f4m_142780980 {
extern void* DAT_143081398[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780980(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081398;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780980

// @f4 0x1427809c0
namespace f4m_1427809c0 {
extern void* DAT_143081128[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427809c0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081128;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427809c0

// @f4 0x142780a00
namespace f4m_142780a00 {
extern void* DAT_143080f90[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780a00(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143080f90;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780a00

// @f4 0x142780a40
namespace f4m_142780a40 {
extern void* DAT_143081440[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780a40(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081440;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780a40

// @f4 0x142780a80
namespace f4m_142780a80 {
extern void* DAT_143081218[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780a80(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081218;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780a80

// @f4 0x142780ac0
namespace f4m_142780ac0 {
extern void* DAT_143081518[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780ac0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081518;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780ac0

// @f4 0x142780b00
namespace f4m_142780b00 {
extern void* DAT_143080fd8[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780b00(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143080fd8;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780b00

// @f4 0x142780b40
namespace f4m_142780b40 {
extern void* DAT_143081530[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780b40(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081530;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780b40

// @f4 0x142780b80
namespace f4m_142780b80 {
extern void* DAT_1430810b0[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780b80(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430810b0;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780b80

// @f4 0x142780bc0
namespace f4m_142780bc0 {
extern void* DAT_143081158[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780bc0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081158;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780bc0

// @f4 0x142780c00
namespace f4m_142780c00 {
extern void* DAT_143081380[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780c00(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081380;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780c00

// @f4 0x142780c40
namespace f4m_142780c40 {
extern void* DAT_1430811e8[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780c40(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430811e8;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780c40

// @f4 0x142780c80
namespace f4m_142780c80 {
extern void* DAT_143080f60[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780c80(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143080f60;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780c80

// @f4 0x142780cc0
namespace f4m_142780cc0 {
extern void* DAT_143081038[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780cc0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081038;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780cc0

// @f4 0x142780d00
namespace f4m_142780d00 {
extern void* DAT_143080f30[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780d00(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143080f30;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780d00

// @f4 0x142780d40
namespace f4m_142780d40 {
extern void* DAT_1430812d8[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780d40(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430812d8;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780d40

// @f4 0x142780d80
namespace f4m_142780d80 {
extern void* DAT_1430814b8[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780d80(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430814b8;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780d80

// @f4 0x142780dc0
namespace f4m_142780dc0 {
extern void* DAT_1430814a0[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780dc0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430814a0;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780dc0

// @f4 0x142780e00
namespace f4m_142780e00 {
extern void* DAT_143080fc0[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780e00(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143080fc0;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780e00

// @f4 0x142780e40
namespace f4m_142780e40 {
extern void* DAT_143081308[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780e40(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081308;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780e40

// @f4 0x142780e80
namespace f4m_142780e80 {
extern void* DAT_143081110[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780e80(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081110;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780e80

// @f4 0x142780ec0
namespace f4m_142780ec0 {
extern void* DAT_143081350[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780ec0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081350;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780ec0

// @f4 0x142780f00
namespace f4m_142780f00 {
extern void* DAT_143081098[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780f00(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081098;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780f00

// @f4 0x142780f40
namespace f4m_142780f40 {
extern void* DAT_1430810c8[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780f40(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430810c8;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780f40

// @f4 0x142780f80
namespace f4m_142780f80 {
extern void* DAT_1430813f8[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780f80(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430813f8;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780f80

// @f4 0x142780fc0
namespace f4m_142780fc0 {
extern void* DAT_143081230[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142780fc0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081230;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780fc0
