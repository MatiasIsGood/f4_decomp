// src/f4staging/f4blk_142ac0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142ac5000
namespace f4m_142ac5000 {
extern unsigned char DAT_145adb0c0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac5000()
{
	FUN_1414a5bf0(DAT_145adb0c0, 0);
}
}   // namespace f4m_142ac5000

// @f4 0x142ac5300
namespace f4m_142ac5300 {
extern float DAT_1438050e8;
extern float DAT_145adb0d4;

float FUN_142ac5300()
{
    DAT_145adb0d4 = 1.0f / DAT_1438050e8;
    return 1.0f / DAT_1438050e8;
}
}   // namespace f4m_142ac5300

// @f4 0x142ac55c0
namespace f4m_142ac55c0 {
extern float DAT_145adb0b4;
extern float DAT_145adb0d0;

void FUN_142ac55c0()
{
    DAT_145adb0d0 = DAT_145adb0b4;
}
}   // namespace f4m_142ac55c0

// @f4 0x142ac55e0
namespace f4m_142ac55e0 {
extern float DAT_145adb0b4;
extern float DAT_145adb0bc;

void FUN_142ac55e0()
{
    DAT_145adb0bc = DAT_145adb0b4;
}
}   // namespace f4m_142ac55e0

// @f4 0x142ac5c90
namespace f4m_142ac5c90 {
extern float DAT_145adb0b8;
extern float DAT_145adb0c8;

void FUN_142ac5c90()
{
    DAT_145adb0c8 = DAT_145adb0b8;
}
}   // namespace f4m_142ac5c90

// @f4 0x142ac5cb0
namespace f4m_142ac5cb0 {
extern float DAT_145adb0b8;
extern float DAT_145adb0cc;

void FUN_142ac5cb0()
{
    DAT_145adb0cc = DAT_145adb0b8;
}
}   // namespace f4m_142ac5cb0

// @f4 0x142ac5f00
namespace f4m_142ac5f00 {
extern float DAT_145adb0d4;
extern float DAT_145adb100;
extern float DAT_145adb104;
extern float DAT_145adb108;

// Copies one float setting into three consecutive globals.
void FUN_142ac5f00()
{
    float value = DAT_145adb0d4;
    DAT_145adb100 = value;
    DAT_145adb104 = value;
    DAT_145adb108 = value;
}
}   // namespace f4m_142ac5f00

// @f4 0x142ac5f30
namespace f4m_142ac5f30 {
extern float DAT_1438050e8;
extern float DAT_145adb0f0;
extern float DAT_145adb0f4;
extern float DAT_145adb0f8;

void FUN_142ac5f30()
{
	DAT_145adb0f0 = DAT_1438050e8;
	DAT_145adb0f4 = DAT_1438050e8;
	DAT_145adb0f8 = DAT_1438050e8;
}
}   // namespace f4m_142ac5f30

// @f4 0x142ac5f60
namespace f4m_142ac5f60 {
extern float DAT_143805410;
extern float DAT_145adb120;

void FUN_142ac5f60()
{
    DAT_145adb120 = DAT_143805410;
}
}   // namespace f4m_142ac5f60

// @f4 0x142ac5f80
namespace f4m_142ac5f80 {
extern float DAT_145adb120;
extern float DAT_142c9737c;
extern float DAT_145adb11c;

void FUN_142ac5f80()
{
	DAT_145adb11c = DAT_142c9737c * DAT_145adb120;
}
}   // namespace f4m_142ac5f80
