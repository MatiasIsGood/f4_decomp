// src/f4staging/f4blk_142ae0000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <cmath>

// @f4 0x142aeea30
namespace f4m_142aeea30 {
extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float DAT_145c08eb8;

// Stores the factor globals' ratio, scaled by the square root of the first.
void FUN_142aeea30()
{
    float divisor = DAT_142d055b0;
    float factor = DAT_142d055b4;
    DAT_145c08eb8 = factor / sqrtf(divisor);
}
}   // namespace f4m_142aeea30

// @f4 0x142aeea50
namespace f4m_142aeea50 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c08ebc;

void FUN_142aeea50()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c08ebc = result;
}
}   // namespace f4m_142aeea50

// @f4 0x142aeeb00
namespace f4m_142aeeb00 {
extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float DAT_145c08ee0;

// Stores the factor globals' ratio, scaled by the square root of the first.
void FUN_142aeeb00()
{
    float divisor = DAT_142d055b0;
    float factor = DAT_142d055b4;
    DAT_145c08ee0 = factor / sqrtf(divisor);
}
}   // namespace f4m_142aeeb00

// @f4 0x142aeeb20
namespace f4m_142aeeb20 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c08ee4;

void FUN_142aeeb20()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c08ee4 = result;
}
}   // namespace f4m_142aeeb20

// @f4 0x142aeeb70
namespace f4m_142aeeb70 {
extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float DAT_145c08f10;

// Stores the factor globals' ratio, scaled by the square root of the first.
void FUN_142aeeb70()
{
    float divisor = DAT_142d055b0;
    float factor = DAT_142d055b4;
    DAT_145c08f10 = factor / sqrtf(divisor);
}
}   // namespace f4m_142aeeb70

// @f4 0x142aeeb90
namespace f4m_142aeeb90 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c08f14;

void FUN_142aeeb90()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c08f14 = result;
}
}   // namespace f4m_142aeeb90

// @f4 0x142aeec80
namespace f4m_142aeec80 {
extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float DAT_145c08f30;

// Stores the factor globals' ratio, scaled by the square root of the first.
void FUN_142aeec80()
{
    float divisor = DAT_142d055b0;
    float factor = DAT_142d055b4;
    DAT_145c08f30 = factor / sqrtf(divisor);
}
}   // namespace f4m_142aeec80

// @f4 0x142aeeca0
namespace f4m_142aeeca0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c08f34;

void FUN_142aeeca0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c08f34 = result;
}
}   // namespace f4m_142aeeca0

// @f4 0x142aeed60
namespace f4m_142aeed60 {
extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float DAT_145c08fe0;

// Stores the factor globals' ratio, scaled by the square root of the first.
void FUN_142aeed60()
{
    float divisor = DAT_142d055b0;
    float factor = DAT_142d055b4;
    DAT_145c08fe0 = factor / sqrtf(divisor);
}
}   // namespace f4m_142aeed60

// @f4 0x142aeed80
namespace f4m_142aeed80 {
extern const float DAT_142d055b0;
extern const float DAT_142c5d278;
extern const float DAT_142d055b4;
extern float       DAT_145c08fe4;

// Static initialiser: scale / (base * sqrt(base)) * factor.
void FUN_142aeed80()
{
    DAT_145c08fe4 = DAT_142c5d278 / (sqrtf(DAT_142d055b0) * DAT_142d055b0) * DAT_142d055b4;
}
}   // namespace f4m_142aeed80

// @f4 0x142aeedd0
namespace f4m_142aeedd0 {
extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float DAT_145c08ff8;

// Stores the factor globals' ratio, scaled by the square root of the first.
void FUN_142aeedd0()
{
    float divisor = DAT_142d055b0;
    float factor = DAT_142d055b4;
    DAT_145c08ff8 = factor / sqrtf(divisor);
}
}   // namespace f4m_142aeedd0

// @f4 0x142aeedf0
namespace f4m_142aeedf0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c08ffc;

void FUN_142aeedf0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c08ffc = result;
}
}   // namespace f4m_142aeedf0

// @f4 0x142aeee40
namespace f4m_142aeee40 {
extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float DAT_145c09010;

// Stores the factor globals' ratio, scaled by the square root of the first.
void FUN_142aeee40()
{
    float divisor = DAT_142d055b0;
    float factor = DAT_142d055b4;
    DAT_145c09010 = factor / sqrtf(divisor);
}
}   // namespace f4m_142aeee40

// @f4 0x142aeee60
namespace f4m_142aeee60 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c09014;

void FUN_142aeee60()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c09014 = result;
}
}   // namespace f4m_142aeee60

// @f4 0x142aeee90
namespace f4m_142aeee90 {
extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float DAT_145c0a030;

// Stores the factor globals' ratio, scaled by the square root of the first.
void FUN_142aeee90()
{
    float divisor = DAT_142d055b0;
    float factor = DAT_142d055b4;
    DAT_145c0a030 = factor / sqrtf(divisor);
}
}   // namespace f4m_142aeee90

// @f4 0x142aeeeb0
namespace f4m_142aeeeb0 {
// Static initializer: DAT_145c0a034 = -0.5 / (a * sqrt(a)) * b for the constants a (DAT_142d055b0) and b
// (DAT_142d055b4).

extern const float DAT_142d055b0;
extern const float DAT_142d055b4;
extern const float DAT_142c5d278;  // -0.5
extern float DAT_145c0a034;

void FUN_142aeeeb0()
{
	DAT_145c0a034 = DAT_142c5d278 / (sqrtf(DAT_142d055b0) * DAT_142d055b0) * DAT_142d055b4;
}
}   // namespace f4m_142aeeeb0

// @f4 0x142aeef50
namespace f4m_142aeef50 {
extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float DAT_145c0a068;

// Stores the factor globals' ratio, scaled by the square root of the first.
void FUN_142aeef50()
{
    float divisor = DAT_142d055b0;
    float factor = DAT_142d055b4;
    DAT_145c0a068 = factor / sqrtf(divisor);
}
}   // namespace f4m_142aeef50

// @f4 0x142aeef70
namespace f4m_142aeef70 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145c0a06c;

void FUN_142aeef70()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145c0a06c = result;
}
}   // namespace f4m_142aeef70

// @f4 0x142aeeff0
namespace f4m_142aeeff0 {
extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float DAT_145c0a0b8;

// Stores the factor globals' ratio, scaled by the square root of the first.
void FUN_142aeeff0()
{
    float divisor = DAT_142d055b0;
    float factor = DAT_142d055b4;
    DAT_145c0a0b8 = factor / sqrtf(divisor);
}
}   // namespace f4m_142aeeff0
