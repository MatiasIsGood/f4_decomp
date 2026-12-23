// src/f4staging/f4blk_142a20000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a29780
namespace f4m_142a29780 {
// A point or scale vector.
struct Point3
{
    float x;
    float y;
    float z;
};

extern float DAT_1459dbba0;
extern Point3 DAT_1459dc2c0;

// Static initializer: a uniform vector built from the base value.
void FUN_142a29780()
{
    float value = DAT_1459dbba0;
    DAT_1459dc2c0.x = value;
    DAT_1459dc2c0.y = value;
    DAT_1459dc2c0.z = value;
}
}   // namespace f4m_142a29780

// @f4 0x142a297b0
namespace f4m_142a297b0 {
extern float DAT_143725844;
extern float DAT_1459dc2b0;
extern float DAT_1459dc2b4;
extern float DAT_1459dc2b8;

void FUN_142a297b0()
{
	DAT_1459dc2b0 = DAT_143725844;
	DAT_1459dc2b4 = DAT_143725844;
	DAT_1459dc2b8 = DAT_143725844;
}
}   // namespace f4m_142a297b0

// @f4 0x142a297e0
namespace f4m_142a297e0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b9e1b0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a297e0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b9e1b0);
}
}   // namespace f4m_142a297e0

// @f4 0x142a29810
namespace f4m_142a29810 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_142a29810(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a29810

// @f4 0x142a29820
namespace f4m_142a29820 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a29820()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a29820

// @f4 0x142a29870
namespace f4m_142a29870 {
extern uint8_t DAT_142b9e210;
void* FUN_142936bcc(void*);

void* FUN_142a29870(void) {
    return FUN_142936bcc(&DAT_142b9e210);
}
}   // namespace f4m_142a29870

// @f4 0x142a29880
namespace f4m_142a29880 {
extern uint8_t DAT_142b9e220;
void* FUN_142936bcc(void*);

void* FUN_142a29880(void) {
    return FUN_142936bcc(&DAT_142b9e220);
}
}   // namespace f4m_142a29880

// @f4 0x142a29890
namespace f4m_142a29890 {
extern uint8_t DAT_142b9e230;
void* FUN_142936bcc(void*);

void* FUN_142a29890(void) {
    return FUN_142936bcc(&DAT_142b9e230);
}
}   // namespace f4m_142a29890

// @f4 0x142a298a0
namespace f4m_142a298a0 {
extern uint8_t DAT_142b9e240;
void* FUN_142936bcc(void*);

void* FUN_142a298a0(void) {
    return FUN_142936bcc(&DAT_142b9e240);
}
}   // namespace f4m_142a298a0

// @f4 0x142a298b0
namespace f4m_142a298b0 {
extern uint8_t DAT_142b9e250;
void* FUN_142936bcc(void*);

void* FUN_142a298b0(void) {
    return FUN_142936bcc(&DAT_142b9e250);
}
}   // namespace f4m_142a298b0

// @f4 0x142a298c0
namespace f4m_142a298c0 {
extern uint8_t DAT_142b9e260;
void* FUN_142936bcc(void*);

void* FUN_142a298c0(void) {
    return FUN_142936bcc(&DAT_142b9e260);
}
}   // namespace f4m_142a298c0

// @f4 0x142a298d0
namespace f4m_142a298d0 {
extern float DAT_1459dc2f0;
extern float DAT_142c494e8;
extern float DAT_1459dc2fc;

void FUN_142a298d0()
{
	DAT_1459dc2fc = DAT_142c494e8 * DAT_1459dc2f0;
}
}   // namespace f4m_142a298d0

// @f4 0x142a298f0
namespace f4m_142a298f0 {
extern float DAT_14372a080;
extern float DAT_1459dc2f0;

void FUN_142a298f0()
{
    DAT_1459dc2f0 = DAT_14372a080;
}
}   // namespace f4m_142a298f0

// @f4 0x142a29910
namespace f4m_142a29910 {
extern unsigned char DAT_1459dc2e8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a29910()
{
	FUN_1414a5bf0(DAT_1459dc2e8, 0);
}
}   // namespace f4m_142a29910

// @f4 0x142a29f40
namespace f4m_142a29f40 {
extern float DAT_14372a8b4;
extern float DAT_1459dc304;

float FUN_142a29f40()
{
    DAT_1459dc304 = 1.0f / DAT_14372a8b4;
    return 1.0f / DAT_14372a8b4;
}
}   // namespace f4m_142a29f40
