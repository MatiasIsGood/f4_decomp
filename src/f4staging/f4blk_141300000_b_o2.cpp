// src/f4staging/f4blk_141300000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14130b100
namespace f4m_14130b100 {
void FUN_1412c5980(void* apThis);

void* FUN_14130b100(void* apThis)
{
	FUN_1412c5980(apThis);
	return apThis;
}
}   // namespace f4m_14130b100

// @f4 0x14130b120
namespace f4m_14130b120 {
void FUN_1412c5980(void* apThis);

void* FUN_14130b120(void* apThis)
{
	FUN_1412c5980(apThis);
	return apThis;
}
}   // namespace f4m_14130b120

// @f4 0x14130b140
namespace f4m_14130b140 {
extern void* DAT_142d8f198[];
void FUN_1412c5980(void* apThis);

void** FUN_14130b140(void** apThis)
{
	*apThis = DAT_142d8f198;
	FUN_1412c5980(apThis + 1);
	return apThis;
}
}   // namespace f4m_14130b140

// @f4 0x14130b170
namespace f4m_14130b170 {
void FUN_1412c5870(void* apThis);

void* FUN_14130b170(void* apThis)
{
	FUN_1412c5870(apThis);
	return apThis;
}
}   // namespace f4m_14130b170

// @f4 0x14130b190
namespace f4m_14130b190 {
void FUN_1412c5870(void* apThis);

void* FUN_14130b190(void* apThis)
{
	FUN_1412c5870(apThis);
	return apThis;
}
}   // namespace f4m_14130b190

// @f4 0x14130b1b0
namespace f4m_14130b1b0 {
extern void* DAT_142d8f458[];
void FUN_1412c5870(void* apThis);

void** FUN_14130b1b0(void** apThis)
{
	*apThis = DAT_142d8f458;
	FUN_1412c5870(apThis + 1);
	return apThis;
}
}   // namespace f4m_14130b1b0

// @f4 0x14130b5d0
namespace f4m_14130b5d0 {
extern void* DAT_142d8f198[];
void FUN_1412c5980(void* apThis);

void** FUN_14130b5d0(void** apThis)
{
	*apThis = DAT_142d8f198;
	FUN_1412c5980(apThis + 1);
	return apThis;
}
}   // namespace f4m_14130b5d0

// @f4 0x14130b600
namespace f4m_14130b600 {
extern void* DAT_142d8f458[];
void FUN_1412c5870(void* apThis);

void** FUN_14130b600(void** apThis)
{
	*apThis = DAT_142d8f458;
	FUN_1412c5870(apThis + 1);
	return apThis;
}
}   // namespace f4m_14130b600
