// src/f4staging/f4blk_142a70000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a702b0
namespace f4m_142a702b0 {
// Dynamic initializer for vBS2HkScaleSC // src: PDB 1.10.155

extern float DAT_145a592e4; // fBS2HkScaleSC // src: PDB 1.10.155

struct __m128 // src: reasoned
{
    float m128_f32[4];
};

extern __m128 DAT_145a59340; // vBS2HkScaleSC // src: PDB 1.10.155

void FUN_142a702b0(void)
{
    DAT_145a59340.m128_f32[0] = DAT_145a592e4;
    DAT_145a59340.m128_f32[1] = DAT_145a592e4;
    DAT_145a59340.m128_f32[2] = DAT_145a592e4;
}
}   // namespace f4m_142a702b0

// @f4 0x142a702e0
namespace f4m_142a702e0 {
extern float DAT_14374d8bc;
extern float DAT_145a59330;
extern float DAT_145a59334;
extern float DAT_145a59338;

void FUN_142a702e0()
{
	DAT_145a59330 = DAT_14374d8bc;
	DAT_145a59334 = DAT_14374d8bc;
	DAT_145a59338 = DAT_14374d8bc;
}
}   // namespace f4m_142a702e0

// @f4 0x142a70310
namespace f4m_142a70310 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc46f0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a70310() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc46f0);
}
}   // namespace f4m_142a70310

// @f4 0x142a70340
namespace f4m_142a70340 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a70340()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a70340

// @f4 0x142a70350
namespace f4m_142a70350 {
void FUN_142bc4750();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a70350()
{
    FUN_142936bcc(FUN_142bc4750);
}
}   // namespace f4m_142a70350

// @f4 0x142a70360
namespace f4m_142a70360 {
void FUN_142bc4760();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a70360()
{
    FUN_142936bcc(FUN_142bc4760);
}
}   // namespace f4m_142a70360

// @f4 0x142a70370
namespace f4m_142a70370 {
void FUN_142bc4770();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a70370()
{
    FUN_142936bcc(FUN_142bc4770);
}
}   // namespace f4m_142a70370

// @f4 0x142a70380
namespace f4m_142a70380 {
void FUN_142bc4780();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a70380()
{
    FUN_142936bcc(FUN_142bc4780);
}
}   // namespace f4m_142a70380

// @f4 0x142a70390
namespace f4m_142a70390 {
extern float DAT_145a59354;
extern float DAT_142c494e8;
extern float DAT_145a59350;

void FUN_142a70390()
{
	DAT_145a59350 = DAT_142c494e8 * DAT_145a59354;
}
}   // namespace f4m_142a70390

// @f4 0x142a703b0
namespace f4m_142a703b0 {
extern float DAT_14374d9fc;
extern float DAT_145a59354;

void FUN_142a703b0()
{
    DAT_145a59354 = DAT_14374d9fc;
}
}   // namespace f4m_142a703b0

// @f4 0x142a703d0
namespace f4m_142a703d0 {
extern unsigned char DAT_145a59360[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a703d0()
{
	FUN_1414a5bf0(DAT_145a59360, 0);
}
}   // namespace f4m_142a703d0

// @f4 0x142a70910
namespace f4m_142a70910 {
extern float DAT_14374da30;
extern float DAT_145a59370;

float FUN_142a70910()
{
    DAT_145a59370 = 1.0f / DAT_14374da30;
    return 1.0f / DAT_14374da30;
}
}   // namespace f4m_142a70910

// @f4 0x142a70930
namespace f4m_142a70930 {
extern float DAT_145a59350;
extern float DAT_145a5936c;

void FUN_142a70930()
{
    DAT_145a5936c = DAT_145a59350;
}
}   // namespace f4m_142a70930

// @f4 0x142a70950
namespace f4m_142a70950 {
extern float DAT_145a59350;
extern float DAT_145a59358;

void FUN_142a70950()
{
    DAT_145a59358 = DAT_145a59350;
}
}   // namespace f4m_142a70950

// @f4 0x142a70970
namespace f4m_142a70970 {
extern float DAT_145a59354;
extern float DAT_145a5935c;

void FUN_142a70970()
{
    DAT_145a5935c = DAT_145a59354;
}
}   // namespace f4m_142a70970

// @f4 0x142a70990
namespace f4m_142a70990 {
extern float DAT_145a59354;
extern float DAT_145a59368;

void FUN_142a70990()
{
    DAT_145a59368 = DAT_145a59354;
}
}   // namespace f4m_142a70990

// @f4 0x142a70a70
namespace f4m_142a70a70 {
extern float DAT_145a59370;
extern float DAT_145a59390;
extern float DAT_145a59394;
extern float DAT_145a59398;

void FUN_142a70a70()
{
	DAT_145a59390 = DAT_145a59370;
	DAT_145a59394 = DAT_145a59370;
	DAT_145a59398 = DAT_145a59370;
}
}   // namespace f4m_142a70a70

// @f4 0x142a70aa0
namespace f4m_142a70aa0 {
extern float DAT_14374da30;
extern float DAT_145a59380;
extern float DAT_145a59384;
extern float DAT_145a59388;

void FUN_142a70aa0()
{
	DAT_145a59380 = DAT_14374da30;
	DAT_145a59384 = DAT_14374da30;
	DAT_145a59388 = DAT_14374da30;
}
}   // namespace f4m_142a70aa0

// @f4 0x142a70ad0
namespace f4m_142a70ad0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc4b10();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a70ad0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc4b10);
}
}   // namespace f4m_142a70ad0

// @f4 0x142a70b00
namespace f4m_142a70b00 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a70b00()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a70b00

// @f4 0x142a70b10
namespace f4m_142a70b10 {
void FUN_142bc4b70();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a70b10()
{
    FUN_142936bcc(FUN_142bc4b70);
}
}   // namespace f4m_142a70b10

// @f4 0x142a70b20
namespace f4m_142a70b20 {
void FUN_142bc4b80();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a70b20()
{
    FUN_142936bcc(FUN_142bc4b80);
}
}   // namespace f4m_142a70b20

// @f4 0x142a70b30
namespace f4m_142a70b30 {
void FUN_142bc4b90();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a70b30()
{
    FUN_142936bcc(FUN_142bc4b90);
}
}   // namespace f4m_142a70b30

// @f4 0x142a70b40
namespace f4m_142a70b40 {
void FUN_142bc4ba0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a70b40()
{
    FUN_142936bcc(FUN_142bc4ba0);
}
}   // namespace f4m_142a70b40

// @f4 0x142a70b50
namespace f4m_142a70b50 {
void FUN_142bc4bb0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a70b50()
{
    FUN_142936bcc(FUN_142bc4bb0);
}
}   // namespace f4m_142a70b50

// @f4 0x142a70b60
namespace f4m_142a70b60 {
void FUN_142bc4bc0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a70b60()
{
    FUN_142936bcc(FUN_142bc4bc0);
}
}   // namespace f4m_142a70b60

// @f4 0x142a70b70
namespace f4m_142a70b70 {
extern float DAT_145a593a4;
extern float DAT_142c494e8;
extern float DAT_145a593a0;

void FUN_142a70b70()
{
	DAT_145a593a0 = DAT_142c494e8 * DAT_145a593a4;
}
}   // namespace f4m_142a70b70

// @f4 0x142a70b90
namespace f4m_142a70b90 {
extern float DAT_14374dbb8;
extern float DAT_145a593a4;

void FUN_142a70b90()
{
    DAT_145a593a4 = DAT_14374dbb8;
}
}   // namespace f4m_142a70b90

// @f4 0x142a70bb0
namespace f4m_142a70bb0 {
extern unsigned char DAT_145a593b0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a70bb0()
{
	FUN_1414a5bf0(DAT_145a593b0, 0);
}
}   // namespace f4m_142a70bb0

// @f4 0x142a70df0
namespace f4m_142a70df0 {
extern float DAT_14374dbec;
extern float DAT_145a593c0;

float FUN_142a70df0()
{
    DAT_145a593c0 = 1.0f / DAT_14374dbec;
    return 1.0f / DAT_14374dbec;
}
}   // namespace f4m_142a70df0

// @f4 0x142a70e10
namespace f4m_142a70e10 {
extern float DAT_145a593a0;
extern float DAT_145a593bc;

void FUN_142a70e10()
{
    DAT_145a593bc = DAT_145a593a0;
}
}   // namespace f4m_142a70e10

// @f4 0x142a70e30
namespace f4m_142a70e30 {
extern float DAT_145a593a0;
extern float DAT_145a593a8;

void FUN_142a70e30()
{
    DAT_145a593a8 = DAT_145a593a0;
}
}   // namespace f4m_142a70e30

// @f4 0x142a70e50
namespace f4m_142a70e50 {
extern float DAT_145a593a4;
extern float DAT_145a593ac;

void FUN_142a70e50()
{
    DAT_145a593ac = DAT_145a593a4;
}
}   // namespace f4m_142a70e50

// @f4 0x142a70e70
namespace f4m_142a70e70 {
extern float DAT_145a593a4;
extern float DAT_145a593b8;

void FUN_142a70e70()
{
    DAT_145a593b8 = DAT_145a593a4;
}
}   // namespace f4m_142a70e70

// @f4 0x142a70e90
namespace f4m_142a70e90 {
extern float DAT_145a593c0;
extern float DAT_145a593e0;
extern float DAT_145a593e4;
extern float DAT_145a593e8;

void FUN_142a70e90()
{
	DAT_145a593e0 = DAT_145a593c0;
	DAT_145a593e4 = DAT_145a593c0;
	DAT_145a593e8 = DAT_145a593c0;
}
}   // namespace f4m_142a70e90

// @f4 0x142a70ec0
namespace f4m_142a70ec0 {
extern float DAT_14374dbec;
extern float DAT_145a593d0;
extern float DAT_145a593d4;
extern float DAT_145a593d8;
void FUN_142a70ec0()
{
    const float value = DAT_14374dbec;
    DAT_145a593d0 = value;
    DAT_145a593d4 = value;
    DAT_145a593d8 = value;
}
}   // namespace f4m_142a70ec0

// @f4 0x142a70ef0
namespace f4m_142a70ef0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc4d10();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a70ef0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc4d10);
}
}   // namespace f4m_142a70ef0

// @f4 0x142a70f20
namespace f4m_142a70f20 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a70f20()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a70f20

// @f4 0x142a70f30
namespace f4m_142a70f30 {
void FUN_142bc4d70();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a70f30()
{
    FUN_142936bcc(FUN_142bc4d70);
}
}   // namespace f4m_142a70f30

// @f4 0x142a70f40
namespace f4m_142a70f40 {
void FUN_142bc4d80();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a70f40()
{
    FUN_142936bcc(FUN_142bc4d80);
}
}   // namespace f4m_142a70f40

// @f4 0x142a70f50
namespace f4m_142a70f50 {
void FUN_142bc4d90();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a70f50()
{
    FUN_142936bcc(FUN_142bc4d90);
}
}   // namespace f4m_142a70f50

// @f4 0x142a70f60
namespace f4m_142a70f60 {
void FUN_142bc4da0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a70f60()
{
    FUN_142936bcc(FUN_142bc4da0);
}
}   // namespace f4m_142a70f60

// @f4 0x142a70f70
namespace f4m_142a70f70 {
void FUN_142bc4db0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a70f70()
{
    FUN_142936bcc(FUN_142bc4db0);
}
}   // namespace f4m_142a70f70

// @f4 0x142a70f80
namespace f4m_142a70f80 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern int DAT_145a594e0;
extern int DAT_145a594e4;

void FUN_142a70f80()
{
    DAT_145a594e4 = DAT_145a594e0++;
}
}   // namespace f4m_142a70f80

// @f4 0x142a70fa0
namespace f4m_142a70fa0 {
extern uint32_t DAT_145a594e0;
extern uint32_t DAT_145a594ec;

void FUN_142a70fa0()
{
    uint32_t value = DAT_145a594e0;
    DAT_145a594ec = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142a70fa0

// @f4 0x142a70fc0
namespace f4m_142a70fc0 {
extern uint32_t DAT_145a594e0;
extern uint32_t DAT_145a594e8;

void FUN_142a70fc0()
{
    uint32_t value = DAT_145a594e0;
    DAT_145a594e8 = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142a70fc0

// @f4 0x142a70fe0
namespace f4m_142a70fe0 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeChargingCloseMovement {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeChargingCloseMovement DAT_145a59440;
// vtable of CombatBehaviorTreeChargingCloseMovement (src: RTTI)
extern const void* const DAT_142d09488[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);
// destroys the global tree at exit
extern void DAT_142bc4dc0();
int FUN_142936bcc(void (*func)());

// src: RTTI + STRING "ChargingCloseMovement": dynamic initializer of the global CombatBehaviorTreeChargingCloseMovement
void InitCombatBehaviorTreeChargingCloseMovement()
{
    FUN_1410c9500(&DAT_145a59440, "ChargingCloseMovement");
    DAT_145a59440.vtable = DAT_142d09488;
    FUN_142936bcc(DAT_142bc4dc0);
}
}   // namespace f4m_142a70fe0
