// src/f4staging/f4blk_142ac0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142acb4c0
namespace f4m_142acb4c0 {
extern float DAT_145adbdcc;
extern float DAT_145adbdd0;

void FUN_142acb4c0()
{
    DAT_145adbdd0 = DAT_145adbdcc;
}
}   // namespace f4m_142acb4c0

// @f4 0x142acb5c0
namespace f4m_142acb5c0 {
extern float DAT_145adbdc0;
extern float DAT_145adbdc4;

void FUN_142acb5c0()
{
    DAT_145adbdc4 = DAT_145adbdc0;
}
}   // namespace f4m_142acb5c0

// @f4 0x142acb5e0
namespace f4m_142acb5e0 {
extern float DAT_145adbdc0;
extern float DAT_145adbdc8;

void FUN_142acb5e0()
{
    DAT_145adbdc8 = DAT_145adbdc0;
}
}   // namespace f4m_142acb5e0

// @f4 0x142acb600
namespace f4m_142acb600 {
extern float DAT_145adbdd4;
extern float DAT_145adbdf0;
extern float DAT_145adbdf4;
extern float DAT_145adbdf8;

void FUN_142acb600()
{
	DAT_145adbdf0 = DAT_145adbdd4;
	DAT_145adbdf4 = DAT_145adbdd4;
	DAT_145adbdf8 = DAT_145adbdd4;
}
}   // namespace f4m_142acb600

// @f4 0x142acb630
namespace f4m_142acb630 {
extern float DAT_143807af4;
extern float DAT_145adbde0;
extern float DAT_145adbde4;
extern float DAT_145adbde8;

void FUN_142acb630()
{
	DAT_145adbde0 = DAT_143807af4;
	DAT_145adbde4 = DAT_143807af4;
	DAT_145adbde8 = DAT_143807af4;
}
}   // namespace f4m_142acb630

// @f4 0x142acb660
namespace f4m_142acb660 {
extern unsigned char DAT_1438cd038[];
void FUN_142bf3310();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142acb660() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bf3310);
}
}   // namespace f4m_142acb660

// @f4 0x142acb690
namespace f4m_142acb690 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142acb690()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142acb690

// @f4 0x142acb6a0
namespace f4m_142acb6a0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142acb6a0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142acb6a0

// @f4 0x142acb6f0
namespace f4m_142acb6f0 {
void FUN_142bf3370();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142acb6f0()
{
    FUN_142936bcc(FUN_142bf3370);
}
}   // namespace f4m_142acb6f0

// @f4 0x142acb700
namespace f4m_142acb700 {
void FUN_142bf3380();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142acb700()
{
    FUN_142936bcc(FUN_142bf3380);
}
}   // namespace f4m_142acb700

// @f4 0x142acb710
namespace f4m_142acb710 {
void FUN_142bf3390();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142acb710()
{
    FUN_142936bcc(FUN_142bf3390);
}
}   // namespace f4m_142acb710

// @f4 0x142acb720
namespace f4m_142acb720 {
void FUN_142bf33a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142acb720()
{
    FUN_142936bcc(FUN_142bf33a0);
}
}   // namespace f4m_142acb720

// @f4 0x142acb730
namespace f4m_142acb730 {
void FUN_142bf33b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142acb730()
{
    FUN_142936bcc(FUN_142bf33b0);
}
}   // namespace f4m_142acb730

// @f4 0x142acb740
namespace f4m_142acb740 {
void FUN_142bf33c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142acb740()
{
    FUN_142936bcc(FUN_142bf33c0);
}
}   // namespace f4m_142acb740

// @f4 0x142acb750
namespace f4m_142acb750 {
extern float DAT_145adbe20;
extern float DAT_142c494e8;
extern float DAT_145adbe2c;

void FUN_142acb750()
{
	DAT_145adbe2c = DAT_142c494e8 * DAT_145adbe20;
}
}   // namespace f4m_142acb750

// @f4 0x142acb770
namespace f4m_142acb770 {
extern float DAT_143808200;
extern float DAT_145adbe20;

void FUN_142acb770()
{
    DAT_145adbe20 = DAT_143808200;
}
}   // namespace f4m_142acb770

// @f4 0x142acb790
namespace f4m_142acb790 {
extern unsigned char DAT_145adbe18[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142acb790()
{
	FUN_1414a5bf0(DAT_145adbe18, 0);
}
}   // namespace f4m_142acb790

// @f4 0x142acb7a0
namespace f4m_142acb7a0 {
class BSFixedString;

extern BSFixedString DAT_145adbe40;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bf33e0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142acb7a0()
{
    FUN_141b41d40(&DAT_145adbe40, "LoadingMenuZoomTarget");
    FUN_142936bcc(FUN_142bf33e0);
}
}   // namespace f4m_142acb7a0

// @f4 0x142acb8f0
namespace f4m_142acb8f0 {
extern float DAT_143808234;
extern float DAT_145adbe34;

float FUN_142acb8f0()
{
    DAT_145adbe34 = 1.0f / DAT_143808234;
    return 1.0f / DAT_143808234;
}
}   // namespace f4m_142acb8f0
