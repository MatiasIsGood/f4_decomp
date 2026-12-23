// src/f4staging/f4blk_1429a0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1429a9850
namespace f4m_1429a9850 {
extern "C" float DAT_1458d08d0;
extern "C" float DAT_1458d0960;
extern "C" float DAT_1458d0964;
extern "C" float DAT_1458d0968;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a9850()
{
    float v = DAT_1458d08d0;
    DAT_1458d0960 = v;
    DAT_1458d0964 = v;
    DAT_1458d0968 = v;
}
}   // namespace f4m_1429a9850

// @f4 0x1429a9880
namespace f4m_1429a9880 {
extern "C" float DAT_1436d480c;
extern "C" float DAT_1458d0950;
extern "C" float DAT_1458d0954;
extern "C" float DAT_1458d0958;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a9880()
{
    float v = DAT_1436d480c;
    DAT_1458d0950 = v;
    DAT_1458d0954 = v;
    DAT_1458d0958 = v;
}
}   // namespace f4m_1429a9880

// @f4 0x1429a98b0
namespace f4m_1429a98b0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b56830();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429a98b0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b56830);
}
}   // namespace f4m_1429a98b0

// @f4 0x1429a98e0
namespace f4m_1429a98e0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429a98e0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429a98e0

// @f4 0x1429a98f0
namespace f4m_1429a98f0 {
extern uint8_t DAT_142b56890;
void* FUN_142936bcc(void*);

void* FUN_1429a98f0(void) {
    return FUN_142936bcc(&DAT_142b56890);
}
}   // namespace f4m_1429a98f0

// @f4 0x1429a9900
namespace f4m_1429a9900 {
extern uint8_t DAT_142b568a0;
void* FUN_142936bcc(void*);

void* FUN_1429a9900(void) {
    return FUN_142936bcc(&DAT_142b568a0);
}
}   // namespace f4m_1429a9900

// @f4 0x1429a9910
namespace f4m_1429a9910 {
extern uint8_t DAT_142b568b0;
void* FUN_142936bcc(void*);

void* FUN_1429a9910(void) {
    return FUN_142936bcc(&DAT_142b568b0);
}
}   // namespace f4m_1429a9910

// @f4 0x1429a9920
namespace f4m_1429a9920 {
extern uint8_t DAT_142b568c0;
void* FUN_142936bcc(void*);

void* FUN_1429a9920(void) {
    return FUN_142936bcc(&DAT_142b568c0);
}
}   // namespace f4m_1429a9920

// @f4 0x1429a9930
namespace f4m_1429a9930 {
extern uint8_t DAT_142b568d0;
void* FUN_142936bcc(void*);

void* FUN_1429a9930(void) {
    return FUN_142936bcc(&DAT_142b568d0);
}
}   // namespace f4m_1429a9930

// @f4 0x1429a9940
namespace f4m_1429a9940 {
extern uint8_t DAT_142b568e0;
void* FUN_142936bcc(void*);

void* FUN_1429a9940(void) {
    return FUN_142936bcc(&DAT_142b568e0);
}
}   // namespace f4m_1429a9940

// @f4 0x1429a9950
namespace f4m_1429a9950 {
extern uint8_t DAT_142b568f0;
void* FUN_142936bcc(void*);

void* FUN_1429a9950(void) {
    return FUN_142936bcc(&DAT_142b568f0);
}
}   // namespace f4m_1429a9950

// @f4 0x1429a9960
namespace f4m_1429a9960 {
extern uint8_t DAT_142b56900;
void* FUN_142936bcc(void*);

void* FUN_1429a9960(void) {
    return FUN_142936bcc(&DAT_142b56900);
}
}   // namespace f4m_1429a9960

// @f4 0x1429a9970
namespace f4m_1429a9970 {
extern uint8_t DAT_142b56910;
void* FUN_142936bcc(void*);

void* FUN_1429a9970(void) {
    return FUN_142936bcc(&DAT_142b56910);
}
}   // namespace f4m_1429a9970

// @f4 0x1429a9980
namespace f4m_1429a9980 {
void FUN_142b56940();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429a9980()
{
    FUN_142936bcc(FUN_142b56940);
}
}   // namespace f4m_1429a9980

// @f4 0x1429a9990
namespace f4m_1429a9990 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_1402d1b70(void* object, const char* name, uint8_t flag, const char* description);
int FUN_142936bcc(void* destructor);

extern unsigned char DAT_1458d3108[];
extern unsigned char DAT_142b569a0[];

void FUN_1429a9990()
{
    FUN_1402d1b70(DAT_1458d3108, "CraftingLoopSound_Chemlab_DO", 0x84, "Loop played while cooking a recipe.");
    FUN_142936bcc(DAT_142b569a0);
}
}   // namespace f4m_1429a9990

// @f4 0x1429a99d0
namespace f4m_1429a99d0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_1458d30d0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b569b0();

void FUN_1429a99d0()
{
    FUN_1402d1b70(DAT_1458d30d0, "CraftingLoopSound_Cooking_DO", 0x84, "Loop played while cooking a recipe.");
    FUN_142936bcc(FUN_142b569b0);
}
}   // namespace f4m_1429a99d0

// @f4 0x1429a9a10
namespace f4m_1429a9a10 {
extern float DAT_1458d3088;
extern float DAT_1458d3094;

// Derives one global setting from another at startup.
void FUN_1429a9a10()
{
    DAT_1458d3094 = DAT_1458d3088 * 15.0f;
}
}   // namespace f4m_1429a9a10

// @f4 0x1429a9a30
namespace f4m_1429a9a30 {
extern float DAT_1436d5144;
extern float DAT_1458d3088;

void FUN_1429a9a30()
{
    DAT_1458d3088 = DAT_1436d5144;
}
}   // namespace f4m_1429a9a30

// @f4 0x1429a9a50
namespace f4m_1429a9a50 {
extern unsigned char DAT_1458d3080[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a9a50()
{
	FUN_1414a5bf0(DAT_1458d3080, 0);
}
}   // namespace f4m_1429a9a50

// @f4 0x1429a9a60
namespace f4m_1429a9a60 {
extern unsigned char DAT_1458d3140[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b569c0();

void FUN_1429a9a60()
{
    FUN_1402d1b70(DAT_1458d3140, "CraftingLoopSound_Examine_DO", 0x84, "Loop played while crafting a mod via the examine menu.");
    FUN_142936bcc(FUN_142b569c0);
}
}   // namespace f4m_1429a9a60

// @f4 0x1429a9aa0
namespace f4m_1429a9aa0 {
extern uint32_t DAT_1458d31c4;

void FUN_1429a9aa0()
{
    DAT_1458d31c4 = 0;
}
}   // namespace f4m_1429a9aa0

// @f4 0x1429a9ab0
namespace f4m_1429a9ab0 {
extern uint8_t DAT_142b569d0;
void* FUN_142936bcc(void*);

void* FUN_1429a9ab0(void) {
    return FUN_142936bcc(&DAT_142b569d0);
}
}   // namespace f4m_1429a9ab0

// @f4 0x1429a9ac0
namespace f4m_1429a9ac0 {
void FUN_142b569e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429a9ac0()
{
    FUN_142936bcc(FUN_142b569e0);
}
}   // namespace f4m_1429a9ac0

// @f4 0x1429a9ad0
namespace f4m_1429a9ad0 {
void DAT_142b56a10();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436d5380 is statically initialised with the `anonymous namespace'::ArchiveClearRegistrationListener vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ArchiveClearRegistrationListener object.
int RegisterExitDestructor_ArchiveClearRegistrationListener()
{
    return FUN_142936bcc(DAT_142b56a10);
}
}   // namespace f4m_1429a9ad0

// @f4 0x1429a9ae0
namespace f4m_1429a9ae0 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1436d5394;
extern uint32_t DAT_1436d5398;
extern uint32_t DAT_1436d539c;
extern uint8_t* DAT_1436d53b0;
extern uint8_t DAT_142b56a20[];

extern "C" void FUN_141b0f450(void* manager, int* state);
extern "C" void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void FUN_142936bcc(void* object);

struct QuestStartEntry {
    uint64_t unk00;
    uint64_t unk08;
};

// src: PC_PDB_2019 0x1429a9ae0
void FUN_1429a9ae0()
{
    uint32_t capacity = 1;
    uint32_t remaining = 31;
    do {
        uint32_t current = remaining;
        --remaining;
        if (current == 0)
            break;
        capacity += capacity;
    } while (capacity < 0x200);

    DAT_1436d5394 = capacity;
    DAT_1436d5398 = capacity;
    DAT_1436d539c = capacity;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    uint8_t* buffer = (uint8_t*)FUN_141b0efd0(DAT_1438cc980, (size_t)capacity << 4, 0, false);
    DAT_1436d53b0 = buffer;

    if (buffer) {
        uint32_t count = DAT_1436d5394;
        if (count) {
            QuestStartEntry* entry = (QuestStartEntry*)buffer;
            do {
                entry->unk08 = 0;
                ++entry;
            } while (--count);
        }
    }

    FUN_142936bcc(DAT_142b56a20);
}
}   // namespace f4m_1429a9ae0

// @f4 0x1429a9b80
namespace f4m_1429a9b80 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_1402d1b70(void* object, const char* name, uint8_t flag, void* data);
int FUN_142936bcc(void* destructor);

extern unsigned char DAT_1458d3178[];
extern unsigned char DAT_142c56e28[];
extern unsigned char DAT_142b56a30[];

void FUN_1429a9b80()
{
    FUN_1402d1b70(DAT_1458d3178, "VendorKeywordLinkedRefFormList", 0x5e, DAT_142c56e28);
    FUN_142936bcc(DAT_142b56a30);
}
}   // namespace f4m_1429a9b80
