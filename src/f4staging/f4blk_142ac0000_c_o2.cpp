// src/f4staging/f4blk_142ac0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142accb70
namespace f4m_142accb70 {
extern float DAT_145adbe2c;
extern float DAT_145adbe30;

void FUN_142accb70()
{
    DAT_145adbe30 = DAT_145adbe2c;
}
}   // namespace f4m_142accb70

// @f4 0x142accb90
namespace f4m_142accb90 {
extern float DAT_145adbe20;
extern float DAT_145adbe24;

void FUN_142accb90()
{
    DAT_145adbe24 = DAT_145adbe20;
}
}   // namespace f4m_142accb90

// @f4 0x142accbb0
namespace f4m_142accbb0 {
extern float DAT_145adbe20;
extern float DAT_145adbe28;

void FUN_142accbb0()
{
    DAT_145adbe28 = DAT_145adbe20;
}
}   // namespace f4m_142accbb0

// @f4 0x142accbd0
namespace f4m_142accbd0 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* FUN_1420419c0(const char* registry);
uint64_t FUN_142043cf0(void* manager, const char* name, void* callback, int flags);
void FUN_14129bb90();

uint64_t FUN_142accbd0()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    }

    return FUN_142043cf0(DAT_1458d0898, "LoadingMenu", (void*)&FUN_14129bb90, 0);
}
}   // namespace f4m_142accbd0

// @f4 0x142acccd0
namespace f4m_142acccd0 {
struct FixedString;

extern FixedString DAT_145adbe50;
extern void DAT_142bf3fc0();

FixedString* FUN_141b426a0(FixedString* destination);
int FUN_142936bcc(void (*cleanup)());

int FUN_142acccd0()
{
    FUN_141b426a0(&DAT_145adbe50);
    return FUN_142936bcc(DAT_142bf3fc0);
}
}   // namespace f4m_142acccd0

// @f4 0x142acccf0
namespace f4m_142acccf0 {
extern unsigned char DAT_145adbe48[];
void FUN_141b426a0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bf3fd0();

void FUN_142acccf0()
{
    FUN_141b426a0(DAT_145adbe48);
    FUN_142936bcc(FUN_142bf3fd0);
}
}   // namespace f4m_142acccf0

// @f4 0x142accd10
namespace f4m_142accd10 {
extern unsigned char DAT_145adbe58[];
void FUN_141b426a0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bf3fe0();

void FUN_142accd10()
{
    FUN_141b426a0(DAT_145adbe58);
    FUN_142936bcc(FUN_142bf3fe0);
}
}   // namespace f4m_142accd10

// @f4 0x142accd30
namespace f4m_142accd30 {
extern unsigned char DAT_145adbe60[];
void FUN_141b426a0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bf3ff0();

void FUN_142accd30()
{
    FUN_141b426a0(DAT_145adbe60);
    FUN_142936bcc(FUN_142bf3ff0);
}
}   // namespace f4m_142accd30

// @f4 0x142accd50
namespace f4m_142accd50 {
extern unsigned char DAT_145adbe68[];
void FUN_141b426a0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bf4000();

void FUN_142accd50()
{
    FUN_141b426a0(DAT_145adbe68);
    FUN_142936bcc(FUN_142bf4000);
}
}   // namespace f4m_142accd50

// @f4 0x142acce30
namespace f4m_142acce30 {
extern float DAT_145adbe34;
extern float DAT_145adbe80;
extern float DAT_145adbe84;
extern float DAT_145adbe88;

void FUN_142acce30()
{
	DAT_145adbe80 = DAT_145adbe34;
	DAT_145adbe84 = DAT_145adbe34;
	DAT_145adbe88 = DAT_145adbe34;
}
}   // namespace f4m_142acce30

// @f4 0x142acce60
namespace f4m_142acce60 {
extern float DAT_143808234;
extern float DAT_145adbe70;
extern float DAT_145adbe74;
extern float DAT_145adbe78;

void FUN_142acce60()
{
	DAT_145adbe70 = DAT_143808234;
	DAT_145adbe74 = DAT_143808234;
	DAT_145adbe78 = DAT_143808234;
}
}   // namespace f4m_142acce60

// @f4 0x142acce90
namespace f4m_142acce90 {
extern unsigned char DAT_1438cd038[];
void FUN_142bf4090();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142acce90() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bf4090);
}
}   // namespace f4m_142acce90

// @f4 0x142accec0
namespace f4m_142accec0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142accec0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142accec0

// @f4 0x142acced0
namespace f4m_142acced0 {
union Pair_142acced0 { float f[2]; uint64_t q; };

extern Pair_142acced0 DAT_1458d0810;
extern uint64_t DAT_1458d0818;
extern Pair_142acced0 DAT_1458d0820;
extern uint64_t DAT_1458d0828;
extern uint64_t DAT_1458d0830;
extern Pair_142acced0 DAT_1458d0838;

void FUN_142acced0()
{
    DAT_1458d0810.q = 0;
    DAT_1458d0820.q = 0;
    DAT_1458d0838.q = 0;
    DAT_1458d0810.f[0] = 1.0f;
    DAT_1458d0820.f[1] = 1.0f;
    DAT_1458d0838.f[0] = 1.0f;
    DAT_1458d0818 = 0;
    DAT_1458d0828 = 0;
    DAT_1458d0830 = 0;
}
}   // namespace f4m_142acced0

// @f4 0x142accf20
namespace f4m_142accf20 {
void FUN_142bf40f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142accf20()
{
    FUN_142936bcc(FUN_142bf40f0);
}
}   // namespace f4m_142accf20

// @f4 0x142accf30
namespace f4m_142accf30 {
void FUN_142bf4100();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142accf30()
{
    FUN_142936bcc(FUN_142bf4100);
}
}   // namespace f4m_142accf30

// @f4 0x142accf40
namespace f4m_142accf40 {
void FUN_142bf4110();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142accf40()
{
    FUN_142936bcc(FUN_142bf4110);
}
}   // namespace f4m_142accf40

// @f4 0x142accf50
namespace f4m_142accf50 {
void FUN_142bf4120();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142accf50()
{
    FUN_142936bcc(FUN_142bf4120);
}
}   // namespace f4m_142accf50

// @f4 0x142accf60
namespace f4m_142accf60 {
void FUN_142bf4130();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142accf60()
{
    FUN_142936bcc(FUN_142bf4130);
}
}   // namespace f4m_142accf60

// @f4 0x142accf70
namespace f4m_142accf70 {
void FUN_142bf4140();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142accf70()
{
    FUN_142936bcc(FUN_142bf4140);
}
}   // namespace f4m_142accf70

// @f4 0x142accf80
namespace f4m_142accf80 {
extern float DAT_145adbec8;
extern float DAT_142c494e8;
extern float DAT_145adbed4;

void FUN_142accf80()
{
	DAT_145adbed4 = DAT_142c494e8 * DAT_145adbec8;
}
}   // namespace f4m_142accf80

// @f4 0x142accfa0
namespace f4m_142accfa0 {
extern float DAT_143808730;
extern float DAT_145adbec8;

void FUN_142accfa0()
{
    DAT_145adbec8 = DAT_143808730;
}
}   // namespace f4m_142accfa0

// @f4 0x142accfc0
namespace f4m_142accfc0 {
extern unsigned char DAT_145adbec0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142accfc0()
{
	FUN_1414a5bf0(DAT_145adbec0, 0);
}
}   // namespace f4m_142accfc0

// @f4 0x142accfd0
namespace f4m_142accfd0 {
extern float DAT_14380876c;
extern float DAT_145adbedc;

float FUN_142accfd0()
{
    DAT_145adbedc = 1.0f / DAT_14380876c;
    return 1.0f / DAT_14380876c;
}
}   // namespace f4m_142accfd0
