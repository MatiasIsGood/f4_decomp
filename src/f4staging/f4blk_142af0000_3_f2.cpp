// src/f4staging/f4blk_142af0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x142af3010
namespace f4m_142af3010 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0bff8;

void FUN_142af3010()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0bff8 = result;
}
}   // namespace f4m_142af3010

// @f4 0x142af3030
namespace f4m_142af3030 {
extern const float DAT_142d055b0;
extern const float DAT_142c5d278;
extern const float DAT_142d055b4;
extern float       DAT_145c0bffc;

// Static initialiser: scale / (base * sqrt(base)) * factor.
void FUN_142af3030()
{
    DAT_145c0bffc = DAT_142c5d278 / (sqrtf(DAT_142d055b0) * DAT_142d055b0) * DAT_142d055b4;
}
}   // namespace f4m_142af3030

// @f4 0x142af3080
namespace f4m_142af3080 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c010;

void FUN_142af3080()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c010 = result;
}
}   // namespace f4m_142af3080

// @f4 0x142af30a0
namespace f4m_142af30a0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c014;

void FUN_142af30a0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c014 = result;
}
}   // namespace f4m_142af30a0

// @f4 0x142af30f0
namespace f4m_142af30f0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c028;

void FUN_142af30f0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c028 = result;
}
}   // namespace f4m_142af30f0

// @f4 0x142af3110
namespace f4m_142af3110 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c02c;

void FUN_142af3110()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c02c = result;
}
}   // namespace f4m_142af3110

// @f4 0x142af3160
namespace f4m_142af3160 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c040;

void FUN_142af3160()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c040 = result;
}
}   // namespace f4m_142af3160

// @f4 0x142af3180
namespace f4m_142af3180 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c044;

void FUN_142af3180()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c044 = result;
}
}   // namespace f4m_142af3180

// @f4 0x142af31d0
namespace f4m_142af31d0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c058;

void FUN_142af31d0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c058 = result;
}
}   // namespace f4m_142af31d0

// @f4 0x142af31f0
namespace f4m_142af31f0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c05c;

void FUN_142af31f0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c05c = result;
}
}   // namespace f4m_142af31f0

// @f4 0x142af3240
namespace f4m_142af3240 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c070;

void FUN_142af3240()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c070 = result;
}
}   // namespace f4m_142af3240

// @f4 0x142af3260
namespace f4m_142af3260 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c074;

void FUN_142af3260()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c074 = result;
}
}   // namespace f4m_142af3260

// @f4 0x142af32d0
namespace f4m_142af32d0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c098;

void FUN_142af32d0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c098 = result;
}
}   // namespace f4m_142af32d0

// @f4 0x142af32f0
namespace f4m_142af32f0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c09c;

void FUN_142af32f0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c09c = result;
}
}   // namespace f4m_142af32f0

// @f4 0x142af3340
namespace f4m_142af3340 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c0b0;

void FUN_142af3340()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c0b0 = result;
}
}   // namespace f4m_142af3340

// @f4 0x142af3360
namespace f4m_142af3360 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c0b4;

void FUN_142af3360()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c0b4 = result;
}
}   // namespace f4m_142af3360

// @f4 0x142af33b0
namespace f4m_142af33b0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c0c8;

void FUN_142af33b0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c0c8 = result;
}
}   // namespace f4m_142af33b0

// @f4 0x142af33d0
namespace f4m_142af33d0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c0cc;

void FUN_142af33d0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c0cc = result;
}
}   // namespace f4m_142af33d0

// @f4 0x142af3420
namespace f4m_142af3420 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c0e0;

void FUN_142af3420()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c0e0 = result;
}
}   // namespace f4m_142af3420

// @f4 0x142af3440
namespace f4m_142af3440 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c0e4;

void FUN_142af3440()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c0e4 = result;
}
}   // namespace f4m_142af3440

// @f4 0x142af3490
namespace f4m_142af3490 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c0f8;

void FUN_142af3490()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c0f8 = result;
}
}   // namespace f4m_142af3490

// @f4 0x142af34b0
namespace f4m_142af34b0 {
extern const float DAT_142d055b0;
extern const float DAT_142c5d278;
extern const float DAT_142d055b4;
extern float DAT_145c0c0fc;

// Static initializer: derives a constant from the first value as scale / (sqrt(v) * v) times the second value.
void FUN_142af34b0()
{
    float value = DAT_142d055b0;
    DAT_145c0c0fc = DAT_142c5d278 / (sqrtf(value) * value) * DAT_142d055b4;
}
}   // namespace f4m_142af34b0

// @f4 0x142af3500
namespace f4m_142af3500 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c110;

void FUN_142af3500()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c110 = result;
}
}   // namespace f4m_142af3500

// @f4 0x142af3520
namespace f4m_142af3520 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c114;

void FUN_142af3520()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c114 = result;
}
}   // namespace f4m_142af3520

// @f4 0x142af3570
namespace f4m_142af3570 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c128;

void FUN_142af3570()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c128 = result;
}
}   // namespace f4m_142af3570

// @f4 0x142af3590
namespace f4m_142af3590 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c12c;

void FUN_142af3590()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c12c = result;
}
}   // namespace f4m_142af3590

// @f4 0x142af35e0
namespace f4m_142af35e0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c140;

void FUN_142af35e0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c140 = result;
}
}   // namespace f4m_142af35e0

// @f4 0x142af3600
namespace f4m_142af3600 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c144;

void FUN_142af3600()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c144 = result;
}
}   // namespace f4m_142af3600

// @f4 0x142af3650
namespace f4m_142af3650 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c158;

void FUN_142af3650()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c158 = result;
}
}   // namespace f4m_142af3650

// @f4 0x142af3670
namespace f4m_142af3670 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c15c;

void FUN_142af3670()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c15c = result;
}
}   // namespace f4m_142af3670

// @f4 0x142af36c0
namespace f4m_142af36c0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c170;

void FUN_142af36c0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c170 = result;
}
}   // namespace f4m_142af36c0

// @f4 0x142af36e0
namespace f4m_142af36e0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c174;

void FUN_142af36e0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c174 = result;
}
}   // namespace f4m_142af36e0

// @f4 0x142af3730
namespace f4m_142af3730 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c188;

void FUN_142af3730()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c188 = result;
}
}   // namespace f4m_142af3730

// @f4 0x142af3750
namespace f4m_142af3750 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c18c;

void FUN_142af3750()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c18c = result;
}
}   // namespace f4m_142af3750

// @f4 0x142af37a0
namespace f4m_142af37a0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c1a0;

void FUN_142af37a0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c1a0 = result;
}
}   // namespace f4m_142af37a0

// @f4 0x142af37c0
namespace f4m_142af37c0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c1a4;

void FUN_142af37c0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c1a4 = result;
}
}   // namespace f4m_142af37c0

// @f4 0x142af3810
namespace f4m_142af3810 {
extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float DAT_145c0c1b8;

// Stores the factor globals' ratio, scaled by the square root of the first.
void FUN_142af3810()
{
    float divisor = DAT_142d055b0;
    float factor = DAT_142d055b4;
    DAT_145c0c1b8 = factor / sqrtf(divisor);
}
}   // namespace f4m_142af3810

// @f4 0x142af3830
namespace f4m_142af3830 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c1bc;

void FUN_142af3830()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c1bc = result;
}
}   // namespace f4m_142af3830

// @f4 0x142af3880
namespace f4m_142af3880 {
// Reciprocal of the square root of a stored scale, cached back to a global.
// src: reasoned name - reads two globals, stores 1/sqrt(scale) into DAT_145c0c1d0.
extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float DAT_145c0c1d0;

void ComputeInverseSquareRoot()
{
    DAT_145c0c1d0 = DAT_142d055b4 / sqrtf(DAT_142d055b0);
}
}   // namespace f4m_142af3880

// @f4 0x142af38a0
namespace f4m_142af38a0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c1d4;

void FUN_142af38a0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c1d4 = result;
}
}   // namespace f4m_142af38a0

// @f4 0x142af38f0
namespace f4m_142af38f0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c1e8;

void FUN_142af38f0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c1e8 = result;
}
}   // namespace f4m_142af38f0

// @f4 0x142af3910
namespace f4m_142af3910 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c1ec;

void FUN_142af3910()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c1ec = result;
}
}   // namespace f4m_142af3910

// @f4 0x142af3960
namespace f4m_142af3960 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c200;

void FUN_142af3960()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c200 = result;
}
}   // namespace f4m_142af3960

// @f4 0x142af3980
namespace f4m_142af3980 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c204;

void FUN_142af3980()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c204 = result;
}
}   // namespace f4m_142af3980

// @f4 0x142af39d0
namespace f4m_142af39d0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c218;

void FUN_142af39d0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c218 = result;
}
}   // namespace f4m_142af39d0

// @f4 0x142af39f0
namespace f4m_142af39f0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c21c;

void FUN_142af39f0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c21c = result;
}
}   // namespace f4m_142af39f0

// @f4 0x142af3a40
namespace f4m_142af3a40 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c230;

void FUN_142af3a40()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c230 = result;
}
}   // namespace f4m_142af3a40

// @f4 0x142af3a60
namespace f4m_142af3a60 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c234;

void FUN_142af3a60()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c234 = result;
}
}   // namespace f4m_142af3a60

// @f4 0x142af3ab0
namespace f4m_142af3ab0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c248;

void FUN_142af3ab0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c248 = result;
}
}   // namespace f4m_142af3ab0

// @f4 0x142af3ad0
namespace f4m_142af3ad0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c24c;

void FUN_142af3ad0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c24c = result;
}
}   // namespace f4m_142af3ad0

// @f4 0x142af3b20
namespace f4m_142af3b20 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c268;

void FUN_142af3b20()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c268 = result;
}
}   // namespace f4m_142af3b20

// @f4 0x142af3b40
namespace f4m_142af3b40 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c26c;

void FUN_142af3b40()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c26c = result;
}
}   // namespace f4m_142af3b40

// @f4 0x142af3b90
namespace f4m_142af3b90 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c280;

void FUN_142af3b90()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c280 = result;
}
}   // namespace f4m_142af3b90

// @f4 0x142af3bb0
namespace f4m_142af3bb0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c284;

void FUN_142af3bb0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c284 = result;
}
}   // namespace f4m_142af3bb0

// @f4 0x142af3c00
namespace f4m_142af3c00 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c298;

void FUN_142af3c00()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c298 = result;
}
}   // namespace f4m_142af3c00

// @f4 0x142af3c20
namespace f4m_142af3c20 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c29c;

void FUN_142af3c20()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c29c = result;
}
}   // namespace f4m_142af3c20

// @f4 0x142af3c70
namespace f4m_142af3c70 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c2b0;

void FUN_142af3c70()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c2b0 = result;
}
}   // namespace f4m_142af3c70

// @f4 0x142af3c90
namespace f4m_142af3c90 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c2b4;

void FUN_142af3c90()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c2b4 = result;
}
}   // namespace f4m_142af3c90

// @f4 0x142af3ce0
namespace f4m_142af3ce0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c2d0;

void FUN_142af3ce0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c2d0 = result;
}
}   // namespace f4m_142af3ce0

// @f4 0x142af3d00
namespace f4m_142af3d00 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c2d4;

void FUN_142af3d00()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c2d4 = result;
}
}   // namespace f4m_142af3d00

// @f4 0x142af3d50
namespace f4m_142af3d50 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c2e8;

void FUN_142af3d50()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c2e8 = result;
}
}   // namespace f4m_142af3d50

// @f4 0x142af3d70
namespace f4m_142af3d70 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c2ec;

void FUN_142af3d70()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c2ec = result;
}
}   // namespace f4m_142af3d70

// @f4 0x142af3dc0
namespace f4m_142af3dc0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c300;

void FUN_142af3dc0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c300 = result;
}
}   // namespace f4m_142af3dc0

// @f4 0x142af3de0
namespace f4m_142af3de0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c304;

void FUN_142af3de0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c304 = result;
}
}   // namespace f4m_142af3de0

// @f4 0x142af3e30
namespace f4m_142af3e30 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c318;

void FUN_142af3e30()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c318 = result;
}
}   // namespace f4m_142af3e30

// @f4 0x142af3e50
namespace f4m_142af3e50 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c31c;

void FUN_142af3e50()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c31c = result;
}
}   // namespace f4m_142af3e50

// @f4 0x142af3ea0
namespace f4m_142af3ea0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c330;

void FUN_142af3ea0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c330 = result;
}
}   // namespace f4m_142af3ea0

// @f4 0x142af3ec0
namespace f4m_142af3ec0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c334;

void FUN_142af3ec0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c334 = result;
}
}   // namespace f4m_142af3ec0

// @f4 0x142af3f10
namespace f4m_142af3f10 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c348;

void FUN_142af3f10()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c348 = result;
}
}   // namespace f4m_142af3f10

// @f4 0x142af3f30
namespace f4m_142af3f30 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c34c;

void FUN_142af3f30()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c34c = result;
}
}   // namespace f4m_142af3f30

// @f4 0x142af3fb0
namespace f4m_142af3fb0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c360;

void FUN_142af3fb0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_145c0c360 = result;
}
}   // namespace f4m_142af3fb0

// @f4 0x142af3fd0
namespace f4m_142af3fd0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0c364;

void FUN_142af3fd0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0c364 = result;
}
}   // namespace f4m_142af3fd0
