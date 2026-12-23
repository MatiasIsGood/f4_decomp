// src/f4staging/f4blk_142ac0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142ace1e0
namespace f4m_142ace1e0 {
void FUN_142bf4c90();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ace1e0()
{
    FUN_142936bcc(FUN_142bf4c90);
}
}   // namespace f4m_142ace1e0

// @f4 0x142ace1f0
namespace f4m_142ace1f0 {
void FUN_142bf4cf0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ace1f0()
{
    FUN_142936bcc(FUN_142bf4cf0);
}
}   // namespace f4m_142ace1f0

// @f4 0x142ace200
namespace f4m_142ace200 {
void FUN_142bf4d50();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ace200()
{
    FUN_142936bcc(FUN_142bf4d50);
}
}   // namespace f4m_142ace200

// @f4 0x142ace210
namespace f4m_142ace210 {
void FUN_142bf4db0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ace210()
{
    FUN_142936bcc(FUN_142bf4db0);
}
}   // namespace f4m_142ace210

// @f4 0x142ace220
namespace f4m_142ace220 {
void FUN_142bf4e10();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ace220()
{
    FUN_142936bcc(FUN_142bf4e10);
}
}   // namespace f4m_142ace220

// @f4 0x142ace3b0
namespace f4m_142ace3b0 {
extern float DAT_145adbfc4;
extern float DAT_145adc1d0;
extern float DAT_145adc1d4;
extern float DAT_145adc1d8;

void FUN_142ace3b0()
{
	DAT_145adc1d0 = DAT_145adbfc4;
	DAT_145adc1d4 = DAT_145adbfc4;
	DAT_145adc1d8 = DAT_145adbfc4;
}
}   // namespace f4m_142ace3b0

// @f4 0x142ace3e0
namespace f4m_142ace3e0 {
extern float DAT_1438089f0;
extern float DAT_145adc1c0;
extern float DAT_145adc1c4;
extern float DAT_145adc1c8;

void FUN_142ace3e0()
{
	DAT_145adc1c0 = DAT_1438089f0;
	DAT_145adc1c4 = DAT_1438089f0;
	DAT_145adc1c8 = DAT_1438089f0;
}
}   // namespace f4m_142ace3e0

// @f4 0x142ace410
namespace f4m_142ace410 {
extern unsigned char DAT_1438cd038[];
void FUN_142bf4f20();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ace410() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bf4f20);
}
}   // namespace f4m_142ace410

// @f4 0x142ace440
namespace f4m_142ace440 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ace440()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ace440

// @f4 0x142ace450
namespace f4m_142ace450 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ace450()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142ace450

// @f4 0x142ace4a0
namespace f4m_142ace4a0 {
void FUN_142bf4f80();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ace4a0()
{
    FUN_142936bcc(FUN_142bf4f80);
}
}   // namespace f4m_142ace4a0

// @f4 0x142ace4b0
namespace f4m_142ace4b0 {
void FUN_142bf4f90();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ace4b0()
{
    FUN_142936bcc(FUN_142bf4f90);
}
}   // namespace f4m_142ace4b0

// @f4 0x142ace4c0
namespace f4m_142ace4c0 {
void FUN_142bf4fa0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ace4c0()
{
    FUN_142936bcc(FUN_142bf4fa0);
}
}   // namespace f4m_142ace4c0

// @f4 0x142ace4d0
namespace f4m_142ace4d0 {
void FUN_142bf4fb0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ace4d0()
{
    FUN_142936bcc(FUN_142bf4fb0);
}
}   // namespace f4m_142ace4d0

// @f4 0x142ace4e0
namespace f4m_142ace4e0 {
void FUN_142bf4fc0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ace4e0()
{
    FUN_142936bcc(FUN_142bf4fc0);
}
}   // namespace f4m_142ace4e0

// @f4 0x142ace4f0
namespace f4m_142ace4f0 {
void FUN_142bf4fd0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ace4f0()
{
    FUN_142936bcc(FUN_142bf4fd0);
}
}   // namespace f4m_142ace4f0

// @f4 0x142ace500
namespace f4m_142ace500 {
extern float DAT_145adc1f0;
extern float DAT_142c494e8;
extern float DAT_145adc1fc;

void FUN_142ace500()
{
	DAT_145adc1fc = DAT_142c494e8 * DAT_145adc1f0;
}
}   // namespace f4m_142ace500

// @f4 0x142ace520
namespace f4m_142ace520 {
extern float DAT_1438093f8;
extern float DAT_145adc1f0;

void FUN_142ace520()
{
    DAT_145adc1f0 = DAT_1438093f8;
}
}   // namespace f4m_142ace520

// @f4 0x142ace540
namespace f4m_142ace540 {
extern unsigned char DAT_145adc1e8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ace540()
{
	FUN_1414a5bf0(DAT_145adc1e8, 0);
}
}   // namespace f4m_142ace540

// @f4 0x142ace550
namespace f4m_142ace550 {
extern float DAT_14380945c;
extern float DAT_145adc204;

float FUN_142ace550()
{
    DAT_145adc204 = 1.0f / DAT_14380945c;
    return 1.0f / DAT_14380945c;
}
}   // namespace f4m_142ace550

// @f4 0x142ace6c0
namespace f4m_142ace6c0 {
extern float DAT_145adc1fc;
extern float DAT_145adc200;

void FUN_142ace6c0()
{
    DAT_145adc200 = DAT_145adc1fc;
}
}   // namespace f4m_142ace6c0

// @f4 0x142ace6e0
namespace f4m_142ace6e0 {
extern float DAT_145adc1fc;
extern float DAT_145adc208;

void FUN_142ace6e0()
{
    DAT_145adc208 = DAT_145adc1fc;
}
}   // namespace f4m_142ace6e0

// @f4 0x142ace7e0
namespace f4m_142ace7e0 {
extern float DAT_145adc1f0;
extern float DAT_145adc1f4;

void FUN_142ace7e0()
{
    DAT_145adc1f4 = DAT_145adc1f0;
}
}   // namespace f4m_142ace7e0

// @f4 0x142ace800
namespace f4m_142ace800 {
extern float DAT_145adc1f0;
extern float DAT_145adc1f8;

void FUN_142ace800()
{
    DAT_145adc1f8 = DAT_145adc1f0;
}
}   // namespace f4m_142ace800

// @f4 0x142ace820
namespace f4m_142ace820 {
extern float DAT_145adc204;
extern float DAT_145adc220;
extern float DAT_145adc224;
extern float DAT_145adc228;

void FUN_142ace820()
{
	DAT_145adc220 = DAT_145adc204;
	DAT_145adc224 = DAT_145adc204;
	DAT_145adc228 = DAT_145adc204;
}
}   // namespace f4m_142ace820

// @f4 0x142ace850
namespace f4m_142ace850 {
extern float DAT_14380945c;
extern float DAT_145adc210;
extern float DAT_145adc214;
extern float DAT_145adc218;

void FUN_142ace850()
{
	DAT_145adc210 = DAT_14380945c;
	DAT_145adc214 = DAT_14380945c;
	DAT_145adc218 = DAT_14380945c;
}
}   // namespace f4m_142ace850

// @f4 0x142ace880
namespace f4m_142ace880 {
extern unsigned char DAT_1438cd038[];
void FUN_142bf51d0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ace880() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bf51d0);
}
}   // namespace f4m_142ace880

// @f4 0x142ace8b0
namespace f4m_142ace8b0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ace8b0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ace8b0

// @f4 0x142ace8c0
namespace f4m_142ace8c0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ace8c0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142ace8c0

// @f4 0x142ace910
namespace f4m_142ace910 {
void FUN_142bf5230();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ace910()
{
    FUN_142936bcc(FUN_142bf5230);
}
}   // namespace f4m_142ace910

// @f4 0x142ace920
namespace f4m_142ace920 {
void FUN_142bf5240();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ace920()
{
    FUN_142936bcc(FUN_142bf5240);
}
}   // namespace f4m_142ace920

// @f4 0x142ace930
namespace f4m_142ace930 {
extern unsigned char DAT_145adc358[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ace930()
{
	FUN_1414a5bf0(DAT_145adc358, 0);
}
}   // namespace f4m_142ace930

// @f4 0x142ace940
namespace f4m_142ace940 {
struct MenuRegistry_142ace940;

extern MenuRegistry_142ace940* DAT_1458d0898;
extern char DAT_145a66dd0;

MenuRegistry_142ace940* FUN_1420419c0(void* source);
void FUN_1412af7f0();
void FUN_142043cf0(MenuRegistry_142ace940* registry, const char* name, void (*creator)(), void* arg);

// Registers the "MessageBoxMenu" creator with the lazily fetched registry.
void FUN_142ace940()
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "MessageBoxMenu", FUN_1412af7f0, 0);
}
}   // namespace f4m_142ace940

// @f4 0x142ace9d0
namespace f4m_142ace9d0 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* FUN_1420419c0(const char* registry);
uint64_t FUN_142043cf0(void* manager, const char* name, void* callback, int flags);
void FUN_1412afb70();

uint64_t FUN_142ace9d0()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    }

    return FUN_142043cf0(DAT_1458d0898, "SafeZoneMenu", (void*)&FUN_1412afb70, 0);
}
}   // namespace f4m_142ace9d0

// @f4 0x142aceaf0
namespace f4m_142aceaf0 {
extern int DAT_1438cce04;
extern int DAT_145adc3b4;

void FUN_142aceaf0()
{
	DAT_145adc3b4 = DAT_1438cce04;
}
}   // namespace f4m_142aceaf0

// @f4 0x142aceb00
namespace f4m_142aceb00 {
extern float DAT_145adc398;
extern float DAT_142c494e8;
extern float DAT_145adc3a4;

void FUN_142aceb00()
{
	DAT_145adc3a4 = DAT_142c494e8 * DAT_145adc398;
}
}   // namespace f4m_142aceb00

// @f4 0x142aceb20
namespace f4m_142aceb20 {
extern float DAT_143809c84;
extern float DAT_145adc398;

void FUN_142aceb20()
{
    DAT_145adc398 = DAT_143809c84;
}
}   // namespace f4m_142aceb20

// @f4 0x142aceb40
namespace f4m_142aceb40 {
extern unsigned char DAT_145adc390[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aceb40()
{
	FUN_1414a5bf0(DAT_145adc390, 0);
}
}   // namespace f4m_142aceb40

// @f4 0x142aceb50
namespace f4m_142aceb50 {
extern float DAT_143809cb8;
extern float DAT_145adc3ac;

float FUN_142aceb50()
{
    DAT_145adc3ac = 1.0f / DAT_143809cb8;
    return 1.0f / DAT_143809cb8;
}
}   // namespace f4m_142aceb50

// @f4 0x142aceb70
namespace f4m_142aceb70 {
extern float DAT_145adc3a4;
extern float DAT_145adc3a8;

void FUN_142aceb70()
{
    DAT_145adc3a8 = DAT_145adc3a4;
}
}   // namespace f4m_142aceb70

// @f4 0x142aceb90
namespace f4m_142aceb90 {
extern float DAT_145adc398;
extern float DAT_145adc39c;

void FUN_142aceb90()
{
    DAT_145adc39c = DAT_145adc398;
}
}   // namespace f4m_142aceb90

// @f4 0x142acebb0
namespace f4m_142acebb0 {
extern float DAT_145adc398;
extern float DAT_145adc3a0;

void FUN_142acebb0()
{
    DAT_145adc3a0 = DAT_145adc398;
}
}   // namespace f4m_142acebb0

// @f4 0x142acebd0
namespace f4m_142acebd0 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* FUN_1420419c0(const char* registry);
uint64_t FUN_142043cf0(void* manager, const char* name, void* callback, int flags);
void FUN_1412b09b0();

uint64_t FUN_142acebd0()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    }

    return FUN_142043cf0(DAT_1458d0898, "SitWaitMenu", (void*)&FUN_1412b09b0, 0);
}
}   // namespace f4m_142acebd0

// @f4 0x142acec10
namespace f4m_142acec10 {
extern float DAT_145adc3ac;
extern float DAT_145adc3d0;
extern float DAT_145adc3d4;
extern float DAT_145adc3d8;

void FUN_142acec10()
{
	DAT_145adc3d0 = DAT_145adc3ac;
	DAT_145adc3d4 = DAT_145adc3ac;
	DAT_145adc3d8 = DAT_145adc3ac;
}
}   // namespace f4m_142acec10

// @f4 0x142acec40
namespace f4m_142acec40 {
extern float DAT_143809cb8;
extern float DAT_145adc3c0;
extern float DAT_145adc3c4;
extern float DAT_145adc3c8;

void FUN_142acec40()
{
	DAT_145adc3c0 = DAT_143809cb8;
	DAT_145adc3c4 = DAT_143809cb8;
	DAT_145adc3c8 = DAT_143809cb8;
}
}   // namespace f4m_142acec40

// @f4 0x142acec70
namespace f4m_142acec70 {
extern unsigned char DAT_1438cd038[];
void FUN_142bf5370();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142acec70() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bf5370);
}
}   // namespace f4m_142acec70

// @f4 0x142aceca0
namespace f4m_142aceca0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aceca0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aceca0

// @f4 0x142acecb0
namespace f4m_142acecb0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142acecb0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142acecb0

// @f4 0x142aced00
namespace f4m_142aced00 {
void FUN_142936bcc(void (*)());
void FUN_142bf53d0();

void FUN_142aced00()
{
    FUN_142936bcc(FUN_142bf53d0);
}
}   // namespace f4m_142aced00

// @f4 0x142aced10
namespace f4m_142aced10 {
void FUN_142936bcc(void (*)());
void FUN_142bf53e0();

void FUN_142aced10()
{
    FUN_142936bcc(FUN_142bf53e0);
}
}   // namespace f4m_142aced10

// @f4 0x142aced20
namespace f4m_142aced20 {
void FUN_142936bcc(void (*)());
void FUN_142bf53f0();

void FUN_142aced20()
{
    FUN_142936bcc(FUN_142bf53f0);
}
}   // namespace f4m_142aced20

// @f4 0x142aced30
namespace f4m_142aced30 {
void FUN_142936bcc(void (*)());
void FUN_142bf5400();

void FUN_142aced30()
{
    FUN_142936bcc(FUN_142bf5400);
}
}   // namespace f4m_142aced30

// @f4 0x142aced40
namespace f4m_142aced40 {
extern float DAT_145adc3e8;
extern float DAT_142c494e8;
extern float DAT_145adc3f4;

void FUN_142aced40()
{
	DAT_145adc3f4 = DAT_142c494e8 * DAT_145adc3e8;
}
}   // namespace f4m_142aced40

// @f4 0x142aced60
namespace f4m_142aced60 {
extern float DAT_143809d18;
extern float DAT_145adc3e8;

void FUN_142aced60()
{
    DAT_145adc3e8 = DAT_143809d18;
}
}   // namespace f4m_142aced60

// @f4 0x142aced80
namespace f4m_142aced80 {
extern unsigned char DAT_145adc3e0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aced80()
{
	FUN_1414a5bf0(DAT_145adc3e0, 0);
}
}   // namespace f4m_142aced80

// @f4 0x142aced90
namespace f4m_142aced90 {
extern const float DAT_142c48d60;
extern float DAT_143809d4c;
extern float DAT_145adc3fc;

// Initializes the cached scale from the configured divisor.
void FUN_142aced90()
{
    DAT_145adc3fc = DAT_142c48d60 / DAT_143809d4c;
}
}   // namespace f4m_142aced90

// @f4 0x142acedb0
namespace f4m_142acedb0 {
extern float DAT_145adc3f4;
extern float DAT_145adc3f8;

void FUN_142acedb0()
{
    DAT_145adc3f8 = DAT_145adc3f4;
}
}   // namespace f4m_142acedb0

// @f4 0x142acedd0
namespace f4m_142acedd0 {
extern float DAT_145adc3f4;
extern float DAT_145adc400;

void FUN_142acedd0()
{
    DAT_145adc400 = DAT_145adc3f4;
}
}   // namespace f4m_142acedd0

// @f4 0x142acedf0
namespace f4m_142acedf0 {
extern float DAT_145adc3e8;
extern float DAT_145adc3ec;

void FUN_142acedf0()
{
    DAT_145adc3ec = DAT_145adc3e8;
}
}   // namespace f4m_142acedf0

// @f4 0x142acee10
namespace f4m_142acee10 {
extern float DAT_145adc3e8;
extern float DAT_145adc3f0;

void FUN_142acee10()
{
    DAT_145adc3f0 = DAT_145adc3e8;
}
}   // namespace f4m_142acee10

// @f4 0x142acee30
namespace f4m_142acee30 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* FUN_1420419c0(const char* registry);
uint64_t FUN_142043cf0(void* manager, const char* name, void* callback, int flags);
void FUN_1412b2340();

uint64_t FUN_142acee30()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    }

    return FUN_142043cf0(DAT_1458d0898, "SleepWaitMenu", (void*)&FUN_1412b2340, 0);
}
}   // namespace f4m_142acee30

// @f4 0x142aceed0
namespace f4m_142aceed0 {
extern float DAT_145adc3fc;
extern float DAT_145adc420;
extern float DAT_145adc424;
extern float DAT_145adc428;

void FUN_142aceed0()
{
	DAT_145adc420 = DAT_145adc3fc;
	DAT_145adc424 = DAT_145adc3fc;
	DAT_145adc428 = DAT_145adc3fc;
}
}   // namespace f4m_142aceed0

// @f4 0x142acef00
namespace f4m_142acef00 {
extern float DAT_143809d4c;
extern float DAT_145adc410;
extern float DAT_145adc414;
extern float DAT_145adc418;

void FUN_142acef00()
{
	DAT_145adc410 = DAT_143809d4c;
	DAT_145adc414 = DAT_143809d4c;
	DAT_145adc418 = DAT_143809d4c;
}
}   // namespace f4m_142acef00

// @f4 0x142acef30
namespace f4m_142acef30 {
extern unsigned char DAT_1438cd038[];
void FUN_142bf5540();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142acef30() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bf5540);
}
}   // namespace f4m_142acef30

// @f4 0x142acef60
namespace f4m_142acef60 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142acef60()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142acef60

// @f4 0x142acef70
namespace f4m_142acef70 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142acef70()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142acef70

// @f4 0x142acefc0
namespace f4m_142acefc0 {
void FUN_142936bcc(void (*)());
void FUN_142bf55a0();

void FUN_142acefc0()
{
    FUN_142936bcc(FUN_142bf55a0);
}
}   // namespace f4m_142acefc0

// @f4 0x142acefd0
namespace f4m_142acefd0 {
void FUN_142936bcc(void (*)());
void FUN_142bf55b0();

void FUN_142acefd0()
{
    FUN_142936bcc(FUN_142bf55b0);
}
}   // namespace f4m_142acefd0

// @f4 0x142acefe0
namespace f4m_142acefe0 {
void FUN_142936bcc(void (*)());
void FUN_142bf55c0();

void FUN_142acefe0()
{
    FUN_142936bcc(FUN_142bf55c0);
}
}   // namespace f4m_142acefe0

// @f4 0x142aceff0
namespace f4m_142aceff0 {
void FUN_142bf55d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aceff0()
{
    FUN_142936bcc(FUN_142bf55d0);
}
}   // namespace f4m_142aceff0
