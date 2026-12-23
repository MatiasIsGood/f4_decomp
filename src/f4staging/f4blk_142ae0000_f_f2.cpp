// src/f4staging/f4blk_142ae0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x142aef010
namespace f4m_142aef010 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a0bc;

void FUN_142aef010()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0a0bc = result;
}
}   // namespace f4m_142aef010

// @f4 0x142aef060
namespace f4m_142aef060 {
extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float DAT_145c0a0c0;

// Stores the factor globals' ratio, scaled by the square root of the first.
void FUN_142aef060()
{
    float divisor = DAT_142d055b0;
    float factor = DAT_142d055b4;
    DAT_145c0a0c0 = factor / sqrtf(divisor);
}
}   // namespace f4m_142aef060

// @f4 0x142aef080
namespace f4m_142aef080 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a0c4;

void FUN_142aef080()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0a0c4 = result;
}
}   // namespace f4m_142aef080

// @f4 0x142aef0f0
namespace f4m_142aef0f0 {
extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float DAT_145c0a0e8;

// Stores the factor globals' ratio, scaled by the square root of the first.
void FUN_142aef0f0()
{
    float divisor = DAT_142d055b0;
    float factor = DAT_142d055b4;
    DAT_145c0a0e8 = factor / sqrtf(divisor);
}
}   // namespace f4m_142aef0f0

// @f4 0x142aef110
namespace f4m_142aef110 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a0ec;

void FUN_142aef110()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0a0ec = result;
}
}   // namespace f4m_142aef110

// @f4 0x142aef140
namespace f4m_142aef140 {
extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float DAT_145c0a100;

// Stores the factor globals' ratio, scaled by the square root of the first.
void FUN_142aef140()
{
    float divisor = DAT_142d055b0;
    float factor = DAT_142d055b4;
    DAT_145c0a100 = factor / sqrtf(divisor);
}
}   // namespace f4m_142aef140

// @f4 0x142aef160
namespace f4m_142aef160 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a104;

void FUN_142aef160()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0a104 = result;
}
}   // namespace f4m_142aef160

// @f4 0x142aef1d0
namespace f4m_142aef1d0 {
extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float DAT_145c0a108;

// Stores the factor globals' ratio, scaled by the square root of the first.
void FUN_142aef1d0()
{
    float divisor = DAT_142d055b0;
    float factor = DAT_142d055b4;
    DAT_145c0a108 = factor / sqrtf(divisor);
}
}   // namespace f4m_142aef1d0

// @f4 0x142aef1f0
namespace f4m_142aef1f0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a10c;

void FUN_142aef1f0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0a10c = result;
}
}   // namespace f4m_142aef1f0

// @f4 0x142aef270
namespace f4m_142aef270 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a140;

void FUN_142aef270()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0a140 = result;
}
}   // namespace f4m_142aef270

// @f4 0x142aef290
namespace f4m_142aef290 {
extern float DAT_142d055b0;
extern float DAT_142c5d278;
extern float DAT_142d055b4;
extern float DAT_145c0a144;

void FUN_142aef290()
{
    DAT_145c0a144 = DAT_142c5d278 / (sqrtf(DAT_142d055b0) * DAT_142d055b0) * DAT_142d055b4;
}
}   // namespace f4m_142aef290

// @f4 0x142aef2e0
namespace f4m_142aef2e0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a158;

void FUN_142aef2e0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0a158 = result;
}
}   // namespace f4m_142aef2e0

// @f4 0x142aef300
namespace f4m_142aef300 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a15c;

void FUN_142aef300()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0a15c = result;
}
}   // namespace f4m_142aef300

// @f4 0x142aef350
namespace f4m_142aef350 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a174;

void FUN_142aef350()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0a174 = result;
}
}   // namespace f4m_142aef350

// @f4 0x142aef370
namespace f4m_142aef370 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a178;

void FUN_142aef370()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0a178 = result;
}
}   // namespace f4m_142aef370

// @f4 0x142aef3d0
namespace f4m_142aef3d0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a1f0;

void FUN_142aef3d0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0a1f0 = result;
}
}   // namespace f4m_142aef3d0

// @f4 0x142aef3f0
namespace f4m_142aef3f0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a1f4;

void FUN_142aef3f0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0a1f4 = result;
}
}   // namespace f4m_142aef3f0

// @f4 0x142aef450
namespace f4m_142aef450 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a228;

void FUN_142aef450()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0a228 = result;
}
}   // namespace f4m_142aef450

// @f4 0x142aef4c0
namespace f4m_142aef4c0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a260;

void FUN_142aef4c0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0a260 = result;
}
}   // namespace f4m_142aef4c0

// @f4 0x142aef4e0
namespace f4m_142aef4e0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a264;

void FUN_142aef4e0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0a264 = result;
}
}   // namespace f4m_142aef4e0

// @f4 0x142aef530
namespace f4m_142aef530 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a278;

void FUN_142aef530()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0a278 = result;
}
}   // namespace f4m_142aef530

// @f4 0x142aef550
namespace f4m_142aef550 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a27c;

void FUN_142aef550()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0a27c = result;
}
}   // namespace f4m_142aef550

// @f4 0x142aef5a0
namespace f4m_142aef5a0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a290;

void FUN_142aef5a0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0a290 = result;
}
}   // namespace f4m_142aef5a0

// @f4 0x142aef5c0
namespace f4m_142aef5c0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a294;

void FUN_142aef5c0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0a294 = result;
}
}   // namespace f4m_142aef5c0

// @f4 0x142aef630
namespace f4m_142aef630 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a2b8;

void FUN_142aef630()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0a2b8 = result;
}
}   // namespace f4m_142aef630

// @f4 0x142aef650
namespace f4m_142aef650 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a2bc;

void FUN_142aef650()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0a2bc = result;
}
}   // namespace f4m_142aef650

// @f4 0x142aef6a0
namespace f4m_142aef6a0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a2d4;

void FUN_142aef6a0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0a2d4 = result;
}
}   // namespace f4m_142aef6a0

// @f4 0x142aef6c0
namespace f4m_142aef6c0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a2d8;

void FUN_142aef6c0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0a2d8 = result;
}
}   // namespace f4m_142aef6c0

// @f4 0x142aef920
namespace f4m_142aef920 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a364;

void FUN_142aef920()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0a364 = result;
}
}   // namespace f4m_142aef920

// @f4 0x142aef940
namespace f4m_142aef940 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a368;

void FUN_142aef940()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0a368 = result;
}
}   // namespace f4m_142aef940

// @f4 0x142aef970
namespace f4m_142aef970 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a370;

void FUN_142aef970()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0a370 = result;
}
}   // namespace f4m_142aef970

// @f4 0x142aef990
namespace f4m_142aef990 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a374;

void FUN_142aef990()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0a374 = result;
}
}   // namespace f4m_142aef990

// @f4 0x142aef9c0
namespace f4m_142aef9c0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a378;

void FUN_142aef9c0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0a378 = result;
}
}   // namespace f4m_142aef9c0

// @f4 0x142aef9e0
namespace f4m_142aef9e0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a37c;

void FUN_142aef9e0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0a37c = result;
}
}   // namespace f4m_142aef9e0

// @f4 0x142aefa80
namespace f4m_142aefa80 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a398;

void FUN_142aefa80()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0a398 = result;
}
}   // namespace f4m_142aefa80

// @f4 0x142aefaa0
namespace f4m_142aefaa0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a39c;

void FUN_142aefaa0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0a39c = result;
}
}   // namespace f4m_142aefaa0

// @f4 0x142aefb10
namespace f4m_142aefb10 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a3c8;

void FUN_142aefb10()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0a3c8 = result;
}
}   // namespace f4m_142aefb10

// @f4 0x142aefb30
namespace f4m_142aefb30 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a3cc;

void FUN_142aefb30()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0a3cc = result;
}
}   // namespace f4m_142aefb30

// @f4 0x142aefb80
namespace f4m_142aefb80 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a3e0;

void FUN_142aefb80()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0a3e0 = result;
}
}   // namespace f4m_142aefb80

// @f4 0x142aefba0
namespace f4m_142aefba0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a3e4;

void FUN_142aefba0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0a3e4 = result;
}
}   // namespace f4m_142aefba0

// @f4 0x142aefbf0
namespace f4m_142aefbf0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a3f8;

void FUN_142aefbf0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0a3f8 = result;
}
}   // namespace f4m_142aefbf0

// @f4 0x142aefc10
namespace f4m_142aefc10 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a3fc;

void FUN_142aefc10()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0a3fc = result;
}
}   // namespace f4m_142aefc10

// @f4 0x142aefc60
namespace f4m_142aefc60 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a410;

void FUN_142aefc60()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0a410 = result;
}
}   // namespace f4m_142aefc60

// @f4 0x142aefc80
namespace f4m_142aefc80 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a414;

void FUN_142aefc80()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0a414 = result;
}
}   // namespace f4m_142aefc80

// @f4 0x142aefcd0
namespace f4m_142aefcd0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a428;

void FUN_142aefcd0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0a428 = result;
}
}   // namespace f4m_142aefcd0

// @f4 0x142aefcf0
namespace f4m_142aefcf0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a42c;

void FUN_142aefcf0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0a42c = result;
}
}   // namespace f4m_142aefcf0

// @f4 0x142aefd70
namespace f4m_142aefd70 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a458;

void FUN_142aefd70()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0a458 = result;
}
}   // namespace f4m_142aefd70

// @f4 0x142aefd90
namespace f4m_142aefd90 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a45c;

void FUN_142aefd90()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0a45c = result;
}
}   // namespace f4m_142aefd90

// @f4 0x142aefde0
namespace f4m_142aefde0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a470;

void FUN_142aefde0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0a470 = result;
}
}   // namespace f4m_142aefde0

// @f4 0x142aefe00
namespace f4m_142aefe00 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a474;

void FUN_142aefe00()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0a474 = result;
}
}   // namespace f4m_142aefe00

// @f4 0x142aefe90
namespace f4m_142aefe90 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a4a8;

void FUN_142aefe90()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0a4a8 = result;
}
}   // namespace f4m_142aefe90

// @f4 0x142aefeb0
namespace f4m_142aefeb0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a4ac;

void FUN_142aefeb0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0a4ac = result;
}
}   // namespace f4m_142aefeb0

// @f4 0x142aeff90
namespace f4m_142aeff90 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a508;

void FUN_142aeff90()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0a508 = result;
}
}   // namespace f4m_142aeff90

// @f4 0x142aeffb0
namespace f4m_142aeffb0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a50c;

void FUN_142aeffb0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0a50c = result;
}
}   // namespace f4m_142aeffb0
