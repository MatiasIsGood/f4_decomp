// src/f4staging/f4blk_142a30000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a37bc0
namespace f4m_142a37bc0 {
extern float DAT_1459dc304;
extern float DAT_1459dc320;
extern float DAT_1459dc324;
extern float DAT_1459dc328;

void FUN_142a37bc0()
{
	DAT_1459dc320 = DAT_1459dc304;
	DAT_1459dc324 = DAT_1459dc304;
	DAT_1459dc328 = DAT_1459dc304;
}
}   // namespace f4m_142a37bc0

// @f4 0x142a37bf0
namespace f4m_142a37bf0 {
extern float DAT_14372a8b4;
extern float DAT_1459dc310;
extern float DAT_1459dc314;
extern float DAT_1459dc318;

void FUN_142a37bf0()
{
	DAT_1459dc310 = DAT_14372a8b4;
	DAT_1459dc314 = DAT_14372a8b4;
	DAT_1459dc318 = DAT_14372a8b4;
}
}   // namespace f4m_142a37bf0

// @f4 0x142a37c20
namespace f4m_142a37c20 {
extern unsigned char DAT_1438cd038[];
void FUN_142ba66f0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a37c20() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142ba66f0);
}
}   // namespace f4m_142a37c20

// @f4 0x142a37c50
namespace f4m_142a37c50 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_142a37c50(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a37c50

// @f4 0x142a37c60
namespace f4m_142a37c60 {
extern uint8_t DAT_142ba6750;
void* FUN_142936bcc(void*);

void* FUN_142a37c60(void) {
    return FUN_142936bcc(&DAT_142ba6750);
}
}   // namespace f4m_142a37c60

// @f4 0x142a37c70
namespace f4m_142a37c70 {
extern uint8_t DAT_142ba6760;
void* FUN_142936bcc(void*);

void* FUN_142a37c70(void) {
    return FUN_142936bcc(&DAT_142ba6760);
}
}   // namespace f4m_142a37c70

// @f4 0x142a37c80
namespace f4m_142a37c80 {
extern uint8_t DAT_142ba6770;
void* FUN_142936bcc(void*);

void* FUN_142a37c80(void) {
    return FUN_142936bcc(&DAT_142ba6770);
}
}   // namespace f4m_142a37c80

// @f4 0x142a37c90
namespace f4m_142a37c90 {
extern uint8_t DAT_142ba6780;
void* FUN_142936bcc(void*);

void* FUN_142a37c90(void) {
    return FUN_142936bcc(&DAT_142ba6780);
}
}   // namespace f4m_142a37c90

// @f4 0x142a37ca0
namespace f4m_142a37ca0 {
extern float DAT_1459dc338;
extern float DAT_142c494e8;
extern float DAT_1459dc344;

void FUN_142a37ca0()
{
	DAT_1459dc344 = DAT_142c494e8 * DAT_1459dc338;
}
}   // namespace f4m_142a37ca0

// @f4 0x142a37cc0
namespace f4m_142a37cc0 {
extern float DAT_14372d280;
extern float DAT_1459dc338;

void FUN_142a37cc0()
{
    DAT_1459dc338 = DAT_14372d280;
}
}   // namespace f4m_142a37cc0

// @f4 0x142a37ce0
namespace f4m_142a37ce0 {
extern unsigned char DAT_1459dc330[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a37ce0()
{
	FUN_1414a5bf0(DAT_1459dc330, 0);
}
}   // namespace f4m_142a37ce0

// @f4 0x142a37cf0
namespace f4m_142a37cf0 {
extern unsigned char DAT_1459dc350[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba6790();

void FUN_142a37cf0()
{
    FUN_1402d1b70(DAT_1459dc350, "VANSpellObject", 0x19, "Spell used for the VANS perk effect. Should be Concentration on Self.");
    FUN_142936bcc(FUN_142ba6790);
}
}   // namespace f4m_142a37cf0

// @f4 0x142a37e80
namespace f4m_142a37e80 {
extern float DAT_14372d31c;
extern float DAT_1459dc34c;

float FUN_142a37e80()
{
    DAT_1459dc34c = 1.0f / DAT_14372d31c;
    return 1.0f / DAT_14372d31c;
}
}   // namespace f4m_142a37e80
