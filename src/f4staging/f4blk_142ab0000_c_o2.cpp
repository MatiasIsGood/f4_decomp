// src/f4staging/f4blk_142ab0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142abc000
namespace f4m_142abc000 {
extern float DAT_1437cd38c;
extern float DAT_145ad8940;
extern float DAT_145ad8944;
extern float DAT_145ad8948;

void FUN_142abc000()
{
	DAT_145ad8940 = DAT_1437cd38c;
	DAT_145ad8944 = DAT_1437cd38c;
	DAT_145ad8948 = DAT_1437cd38c;
}
}   // namespace f4m_142abc000

// @f4 0x142abc030
namespace f4m_142abc030 {
extern unsigned char DAT_1438cd038[];
void FUN_142beb5a0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142abc030() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142beb5a0);
}
}   // namespace f4m_142abc030

// @f4 0x142abc060
namespace f4m_142abc060 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142abc060()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142abc060

// @f4 0x142abc070
namespace f4m_142abc070 {
void FUN_142936bcc(void (*)());
void FUN_142beb600();

void FUN_142abc070()
{
    FUN_142936bcc(FUN_142beb600);
}
}   // namespace f4m_142abc070

// @f4 0x142abc080
namespace f4m_142abc080 {
void FUN_142936bcc(void (*)());
void FUN_142beb610();

void FUN_142abc080()
{
    FUN_142936bcc(FUN_142beb610);
}
}   // namespace f4m_142abc080

// @f4 0x142abc090
namespace f4m_142abc090 {
void FUN_142936bcc(void (*)());
void FUN_142beb620();

void FUN_142abc090()
{
    FUN_142936bcc(FUN_142beb620);
}
}   // namespace f4m_142abc090

// @f4 0x142abc0a0
namespace f4m_142abc0a0 {
extern float DAT_145ad89e0;
extern float DAT_145ad89ec;

// Derives one global setting from another at startup.
void FUN_142abc0a0()
{
    DAT_145ad89ec = DAT_145ad89e0 * 15.0f;
}
}   // namespace f4m_142abc0a0

// @f4 0x142abc0c0
namespace f4m_142abc0c0 {
extern float DAT_1437cd390;
extern float DAT_145ad89e0;

void FUN_142abc0c0()
{
    DAT_145ad89e0 = DAT_1437cd390;
}
}   // namespace f4m_142abc0c0

// @f4 0x142abc0e0
namespace f4m_142abc0e0 {
extern unsigned char DAT_145ad89d8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142abc0e0()
{
	FUN_1414a5bf0(DAT_145ad89d8, 0);
}
}   // namespace f4m_142abc0e0

// @f4 0x142abc0f0
namespace f4m_142abc0f0 {
extern float DAT_1437cd3c4;
extern float DAT_145ad89f4;

// Derives one global setting from another at startup.
void FUN_142abc0f0()
{
    DAT_145ad89f4 = 1.0f / DAT_1437cd3c4;
}
}   // namespace f4m_142abc0f0

// @f4 0x142abc110
namespace f4m_142abc110 {
extern float DAT_145ad89ec;
extern float DAT_145ad89f0;

void FUN_142abc110()
{
    DAT_145ad89f0 = DAT_145ad89ec;
}
}   // namespace f4m_142abc110

// @f4 0x142abc130
namespace f4m_142abc130 {
extern float DAT_145ad89e0;
extern float DAT_145ad89e4;

void FUN_142abc130()
{
    DAT_145ad89e4 = DAT_145ad89e0;
}
}   // namespace f4m_142abc130

// @f4 0x142abc150
namespace f4m_142abc150 {
extern float DAT_145ad89e0;
extern float DAT_145ad89e8;

void FUN_142abc150()
{
    DAT_145ad89e8 = DAT_145ad89e0;
}
}   // namespace f4m_142abc150

// @f4 0x142abc170
namespace f4m_142abc170 {
extern float DAT_145ad89f4;
extern float DAT_145ad8a10;
extern float DAT_145ad8a14;
extern float DAT_145ad8a18;

void FUN_142abc170()
{
	DAT_145ad8a10 = DAT_145ad89f4;
	DAT_145ad8a14 = DAT_145ad89f4;
	DAT_145ad8a18 = DAT_145ad89f4;
}
}   // namespace f4m_142abc170

// @f4 0x142abc1a0
namespace f4m_142abc1a0 {
extern float DAT_1437cd3c4;
extern float DAT_145ad8a00;
extern float DAT_145ad8a04;
extern float DAT_145ad8a08;

void FUN_142abc1a0()
{
	DAT_145ad8a00 = DAT_1437cd3c4;
	DAT_145ad8a04 = DAT_1437cd3c4;
	DAT_145ad8a08 = DAT_1437cd3c4;
}
}   // namespace f4m_142abc1a0

// @f4 0x142abc1d0
namespace f4m_142abc1d0 {
extern unsigned char DAT_1438cd038[];
void FUN_142beb630();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142abc1d0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142beb630);
}
}   // namespace f4m_142abc1d0

// @f4 0x142abc200
namespace f4m_142abc200 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142abc200()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142abc200

// @f4 0x142abc210
namespace f4m_142abc210 {
void FUN_142936bcc(void (*)());
void FUN_142beb690();

void FUN_142abc210()
{
    FUN_142936bcc(FUN_142beb690);
}
}   // namespace f4m_142abc210

// @f4 0x142abc220
namespace f4m_142abc220 {
void FUN_142936bcc(void (*)());
void FUN_142beb6a0();

void FUN_142abc220()
{
    FUN_142936bcc(FUN_142beb6a0);
}
}   // namespace f4m_142abc220

// @f4 0x142abc230
namespace f4m_142abc230 {
void FUN_142936bcc(void (*)());
void FUN_142beb6b0();

void FUN_142abc230()
{
    FUN_142936bcc(FUN_142beb6b0);
}
}   // namespace f4m_142abc230

// @f4 0x142abc240
namespace f4m_142abc240 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeCombat {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeCombat DAT_145ad8a40;
// vtable of CombatBehaviorTreeCombat (src: RTTI)
extern const void* const DAT_142d664d8[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);
// destroys the global tree at exit
extern void DAT_142beb6c0();
int FUN_142936bcc(void (*func)());

// src: RTTI + STRING "Combat": dynamic initializer of the global CombatBehaviorTreeCombat
void InitCombatBehaviorTreeCombat()
{
    FUN_1410c9500(&DAT_145ad8a40, "Combat");
    DAT_145ad8a40.vtable = DAT_142d664d8;
    FUN_142936bcc(DAT_142beb6c0);
}
}   // namespace f4m_142abc240

// @f4 0x142abc280
namespace f4m_142abc280 {
extern float DAT_145ad8a28;
extern float DAT_145ad8a34;

// Derives one global setting from another at startup.
void FUN_142abc280()
{
    DAT_145ad8a34 = DAT_145ad8a28 * 15.0f;
}
}   // namespace f4m_142abc280

// @f4 0x142abc2a0
namespace f4m_142abc2a0 {
extern float DAT_1437cd438;
extern float DAT_145ad8a28;

void FUN_142abc2a0()
{
    DAT_145ad8a28 = DAT_1437cd438;
}
}   // namespace f4m_142abc2a0

// @f4 0x142abc2c0
namespace f4m_142abc2c0 {
extern unsigned char DAT_145ad8a20[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142abc2c0()
{
	FUN_1414a5bf0(DAT_145ad8a20, 0);
}
}   // namespace f4m_142abc2c0

// @f4 0x142abc2d0
namespace f4m_142abc2d0 {
extern float DAT_1437cd46c;
extern float DAT_145ad8a3c;

// Derives one global setting from another at startup.
void FUN_142abc2d0()
{
    DAT_145ad8a3c = 1.0f / DAT_1437cd46c;
}
}   // namespace f4m_142abc2d0

// @f4 0x142abc2f0
namespace f4m_142abc2f0 {
extern float DAT_145ad8a34;
extern float DAT_145ad8a38;

void FUN_142abc2f0()
{
    DAT_145ad8a38 = DAT_145ad8a34;
}
}   // namespace f4m_142abc2f0

// @f4 0x142abc310
namespace f4m_142abc310 {
extern float DAT_145ad8a28;
extern float DAT_145ad8a2c;

void FUN_142abc310()
{
    DAT_145ad8a2c = DAT_145ad8a28;
}
}   // namespace f4m_142abc310

// @f4 0x142abc330
namespace f4m_142abc330 {
extern float DAT_145ad8a28;
extern float DAT_145ad8a30;

void FUN_142abc330()
{
    DAT_145ad8a30 = DAT_145ad8a28;
}
}   // namespace f4m_142abc330

// @f4 0x142abc350
namespace f4m_142abc350 {
extern float DAT_145ad8a3c;
extern float DAT_145ad8a70;
extern float DAT_145ad8a74;
extern float DAT_145ad8a78;

void FUN_142abc350()
{
	DAT_145ad8a70 = DAT_145ad8a3c;
	DAT_145ad8a74 = DAT_145ad8a3c;
	DAT_145ad8a78 = DAT_145ad8a3c;
}
}   // namespace f4m_142abc350

// @f4 0x142abc380
namespace f4m_142abc380 {
extern float DAT_1437cd46c;
extern float DAT_145ad8a60;
extern float DAT_145ad8a64;
extern float DAT_145ad8a68;

void FUN_142abc380()
{
	DAT_145ad8a60 = DAT_1437cd46c;
	DAT_145ad8a64 = DAT_1437cd46c;
	DAT_145ad8a68 = DAT_1437cd46c;
}
}   // namespace f4m_142abc380

// @f4 0x142abc3b0
namespace f4m_142abc3b0 {
extern unsigned char DAT_1438cd038[];
void FUN_142beb6e0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142abc3b0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142beb6e0);
}
}   // namespace f4m_142abc3b0

// @f4 0x142abc3e0
namespace f4m_142abc3e0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142abc3e0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142abc3e0

// @f4 0x142abc3f0
namespace f4m_142abc3f0 {
void FUN_142936bcc(void (*)());
void FUN_142beb740();

void FUN_142abc3f0()
{
    FUN_142936bcc(FUN_142beb740);
}
}   // namespace f4m_142abc3f0

// @f4 0x142abc400
namespace f4m_142abc400 {
void FUN_142936bcc(void (*)());
void FUN_142beb750();

void FUN_142abc400()
{
    FUN_142936bcc(FUN_142beb750);
}
}   // namespace f4m_142abc400

// @f4 0x142abc410
namespace f4m_142abc410 {
void FUN_142936bcc(void (*)());
void FUN_142beb760();

void FUN_142abc410()
{
    FUN_142936bcc(FUN_142beb760);
}
}   // namespace f4m_142abc410

// @f4 0x142abc420
namespace f4m_142abc420 {
extern float DAT_145ad8a98;
extern float DAT_145ad8aa4;

// Derives one global setting from another at startup.
void FUN_142abc420()
{
    DAT_145ad8aa4 = DAT_145ad8a98 * 15.0f;
}
}   // namespace f4m_142abc420

// @f4 0x142abc440
namespace f4m_142abc440 {
extern float DAT_1437cd548;
extern float DAT_145ad8a98;

void FUN_142abc440()
{
    DAT_145ad8a98 = DAT_1437cd548;
}
}   // namespace f4m_142abc440

// @f4 0x142abc460
namespace f4m_142abc460 {
extern unsigned char DAT_145ad8a90[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142abc460()
{
	FUN_1414a5bf0(DAT_145ad8a90, 0);
}
}   // namespace f4m_142abc460

// @f4 0x142abc470
namespace f4m_142abc470 {
extern float DAT_1437cd57c;
extern float DAT_145ad8aac;

// Derives one global setting from another at startup.
void FUN_142abc470()
{
    DAT_145ad8aac = 1.0f / DAT_1437cd57c;
}
}   // namespace f4m_142abc470

// @f4 0x142abc490
namespace f4m_142abc490 {
extern float DAT_145ad8aa4;
extern float DAT_145ad8aa8;

void FUN_142abc490()
{
    DAT_145ad8aa8 = DAT_145ad8aa4;
}
}   // namespace f4m_142abc490

// @f4 0x142abc4b0
namespace f4m_142abc4b0 {
extern float DAT_145ad8a98;
extern float DAT_145ad8a9c;

void FUN_142abc4b0()
{
    DAT_145ad8a9c = DAT_145ad8a98;
}
}   // namespace f4m_142abc4b0

// @f4 0x142abc4d0
namespace f4m_142abc4d0 {
extern float DAT_145ad8a98;
extern float DAT_145ad8aa0;

void FUN_142abc4d0()
{
    DAT_145ad8aa0 = DAT_145ad8a98;
}
}   // namespace f4m_142abc4d0

// @f4 0x142abc4f0
namespace f4m_142abc4f0 {
extern float DAT_145ad8aac;
extern float DAT_145ad8ac0;
extern float DAT_145ad8ac4;
extern float DAT_145ad8ac8;

void FUN_142abc4f0()
{
	DAT_145ad8ac0 = DAT_145ad8aac;
	DAT_145ad8ac4 = DAT_145ad8aac;
	DAT_145ad8ac8 = DAT_145ad8aac;
}
}   // namespace f4m_142abc4f0

// @f4 0x142abc520
namespace f4m_142abc520 {
extern float DAT_1437cd57c;
extern float DAT_145ad8ab0;
extern float DAT_145ad8ab4;
extern float DAT_145ad8ab8;

void FUN_142abc520()
{
	DAT_145ad8ab0 = DAT_1437cd57c;
	DAT_145ad8ab4 = DAT_1437cd57c;
	DAT_145ad8ab8 = DAT_1437cd57c;
}
}   // namespace f4m_142abc520

// @f4 0x142abc550
namespace f4m_142abc550 {
extern unsigned char DAT_1438cd038[];
void FUN_142beb790();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142abc550() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142beb790);
}
}   // namespace f4m_142abc550

// @f4 0x142abc580
namespace f4m_142abc580 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142abc580()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142abc580

// @f4 0x142abc590
namespace f4m_142abc590 {
void FUN_142936bcc(void (*)());
void FUN_142beb7f0();

void FUN_142abc590()
{
    FUN_142936bcc(FUN_142beb7f0);
}
}   // namespace f4m_142abc590

// @f4 0x142abc5a0
namespace f4m_142abc5a0 {
void FUN_142936bcc(void (*)());
void FUN_142beb800();

void FUN_142abc5a0()
{
    FUN_142936bcc(FUN_142beb800);
}
}   // namespace f4m_142abc5a0

// @f4 0x142abc5b0
namespace f4m_142abc5b0 {
void FUN_142936bcc(void (*)());
void FUN_142beb810();

void FUN_142abc5b0()
{
    FUN_142936bcc(FUN_142beb810);
}
}   // namespace f4m_142abc5b0

// @f4 0x142abc5c0
namespace f4m_142abc5c0 {
void FUN_142936bcc(void (*)());
void FUN_142beb820();

void FUN_142abc5c0()
{
    FUN_142936bcc(FUN_142beb820);
}
}   // namespace f4m_142abc5c0

// @f4 0x142abc5d0
namespace f4m_142abc5d0 {
extern char DAT_142d66958;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad8b18;
extern char DAT_142d10218;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141001360(KeyObject* object, const char* name);
void* FUN_14088d9d0();
void FUN_141001b70(void* manager, KeyObject* key);
void FUN_142beb830();
int FUN_142936bcc(void (*callback)());

// Registers one static key object and returns the registrar's result.
int FUN_142abc5d0() {
    FUN_141001360(&DAT_145ad8b18, &DAT_142d66958);
    DAT_145ad8b18.vtable = &DAT_142d10218;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    void* manager = FUN_14088d9d0();
    FUN_141001b70(manager, &DAT_145ad8b18);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142beb830);
}
}   // namespace f4m_142abc5d0

// @f4 0x142abc650
namespace f4m_142abc650 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeAcquireObject {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeAcquireObject DAT_145ad8b28;
// vtable of CombatBehaviorTreeAcquireObject (src: RTTI)
extern const void* const DAT_142d66978[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);
// destroys the global tree at exit
extern void DAT_142beb840();
int FUN_142936bcc(void (*func)());

// src: RTTI + STRING "AcquireObject": dynamic initializer of the global CombatBehaviorTreeAcquireObject
void InitCombatBehaviorTreeAcquireObject()
{
    FUN_1410c9500(&DAT_145ad8b28, "AcquireObject");
    DAT_145ad8b28.vtable = DAT_142d66978;
    FUN_142936bcc(DAT_142beb840);
}
}   // namespace f4m_142abc650

// @f4 0x142abc690
namespace f4m_142abc690 {
extern float DAT_145ad8af8;
extern float DAT_145ad8b04;

// Derives one global setting from another at startup.
void FUN_142abc690()
{
    DAT_145ad8b04 = DAT_145ad8af8 * 15.0f;
}
}   // namespace f4m_142abc690

// @f4 0x142abc6b0
namespace f4m_142abc6b0 {
extern float DAT_1437cd584;
extern float DAT_145ad8af8;

void FUN_142abc6b0()
{
    DAT_145ad8af8 = DAT_1437cd584;
}
}   // namespace f4m_142abc6b0

// @f4 0x142abc6d0
namespace f4m_142abc6d0 {
extern unsigned char DAT_145ad8af0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142abc6d0()
{
	FUN_1414a5bf0(DAT_145ad8af0, 0);
}
}   // namespace f4m_142abc6d0

// @f4 0x142abc6e0
namespace f4m_142abc6e0 {
extern float DAT_1437cd5b8;
extern float DAT_145ad8b0c;

// Derives one global setting from another at startup.
void FUN_142abc6e0()
{
    DAT_145ad8b0c = 1.0f / DAT_1437cd5b8;
}
}   // namespace f4m_142abc6e0

// @f4 0x142abc700
namespace f4m_142abc700 {
extern float DAT_145ad8b04;
extern float DAT_145ad8b08;

void FUN_142abc700()
{
    DAT_145ad8b08 = DAT_145ad8b04;
}
}   // namespace f4m_142abc700

// @f4 0x142abc720
namespace f4m_142abc720 {
extern float DAT_145ad8b04;
extern float DAT_145ad8b10;

void FUN_142abc720()
{
    DAT_145ad8b10 = DAT_145ad8b04;
}
}   // namespace f4m_142abc720

// @f4 0x142abc740
namespace f4m_142abc740 {
extern float DAT_145ad8af8;
extern float DAT_145ad8afc;

void FUN_142abc740()
{
    DAT_145ad8afc = DAT_145ad8af8;
}
}   // namespace f4m_142abc740

// @f4 0x142abc760
namespace f4m_142abc760 {
extern float DAT_145ad8af8;
extern float DAT_145ad8b00;

void FUN_142abc760()
{
    DAT_145ad8b00 = DAT_145ad8af8;
}
}   // namespace f4m_142abc760

// @f4 0x142abc780
namespace f4m_142abc780 {
struct GlobalObject;
extern GlobalObject DAT_145ad8b40;
void FUN_1410d4ec0(GlobalObject* object);
void FUN_142beb8b0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142abc780()
{
    FUN_1410d4ec0(&DAT_145ad8b40);
    return FUN_142936bcc(FUN_142beb8b0);
}
}   // namespace f4m_142abc780

// @f4 0x142abc7a0
namespace f4m_142abc7a0 {
extern float DAT_145ad8b0c;
extern float DAT_145ad8b60;
extern float DAT_145ad8b64;
extern float DAT_145ad8b68;

void FUN_142abc7a0()
{
	DAT_145ad8b60 = DAT_145ad8b0c;
	DAT_145ad8b64 = DAT_145ad8b0c;
	DAT_145ad8b68 = DAT_145ad8b0c;
}
}   // namespace f4m_142abc7a0

// @f4 0x142abc7d0
namespace f4m_142abc7d0 {
extern float DAT_1437cd5b8;
extern float DAT_145ad8b50;
extern float DAT_145ad8b54;
extern float DAT_145ad8b58;

void FUN_142abc7d0()
{
	DAT_145ad8b50 = DAT_1437cd5b8;
	DAT_145ad8b54 = DAT_1437cd5b8;
	DAT_145ad8b58 = DAT_1437cd5b8;
}
}   // namespace f4m_142abc7d0

// @f4 0x142abc800
namespace f4m_142abc800 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142beb940();
void FUN_142936bcc(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry DAT_1438cd038[];

void FUN_142abc800()
{
    int count = 0x1fffff;
    Entry* entry = DAT_1438cd038;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    FUN_142936bcc(FUN_142beb940);
}
}   // namespace f4m_142abc800

// @f4 0x142abc830
namespace f4m_142abc830 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142abc830()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142abc830

// @f4 0x142abc840
namespace f4m_142abc840 {
void FUN_142936bcc(void (*)());
void FUN_142beb9a0();

void FUN_142abc840()
{
    FUN_142936bcc(FUN_142beb9a0);
}
}   // namespace f4m_142abc840

// @f4 0x142abc850
namespace f4m_142abc850 {
void FUN_142936bcc(void (*)());
void FUN_142beb9b0();

void FUN_142abc850()
{
    FUN_142936bcc(FUN_142beb9b0);
}
}   // namespace f4m_142abc850

// @f4 0x142abc860
namespace f4m_142abc860 {
void FUN_142936bcc(void (*)());
void FUN_142beb9c0();

void FUN_142abc860()
{
    FUN_142936bcc(FUN_142beb9c0);
}
}   // namespace f4m_142abc860

// @f4 0x142abc870
namespace f4m_142abc870 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeActionEquipmentSelector {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeActionEquipmentSelector DAT_145ad8c50;
// vtable of CombatBehaviorTreeActionEquipmentSelector (src: RTTI)
extern const void* const DAT_142d67348[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);
// destroys the global tree at exit
extern void DAT_142beb9d0();
int FUN_142936bcc(void (*func)());

// src: RTTI + STRING "ActionEquipmentSelector": dynamic initializer of the global CombatBehaviorTreeActionEquipmentSelector
void InitCombatBehaviorTreeActionEquipmentSelector()
{
    FUN_1410c9500(&DAT_145ad8c50, "ActionEquipmentSelector");
    DAT_145ad8c50.vtable = DAT_142d67348;
    FUN_142936bcc(DAT_142beb9d0);
}
}   // namespace f4m_142abc870

// @f4 0x142abc8b0
namespace f4m_142abc8b0 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeAction {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeAction DAT_145ad8c38;
// vtable of CombatBehaviorTreeAction (src: RTTI)
extern const void* const DAT_142d672c0[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);
// destroys the global tree at exit
extern void DAT_142beb9e0();
int FUN_142936bcc(void (*func)());

// src: RTTI + STRING "Action": dynamic initializer of the global CombatBehaviorTreeAction
void InitCombatBehaviorTreeAction()
{
    FUN_1410c9500(&DAT_145ad8c38, "Action");
    DAT_145ad8c38.vtable = DAT_142d672c0;
    FUN_142936bcc(DAT_142beb9e0);
}
}   // namespace f4m_142abc8b0

// @f4 0x142abc8f0
namespace f4m_142abc8f0 {
class BSFixedString;

extern BSFixedString DAT_145ad8c30;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142beb9f0();

// src: The initializer's string literal supplies the name.
void InitializeActionFixedString()
{
    FUN_141b41d40(&DAT_145ad8c30, "Action");
    FUN_142936bcc(FUN_142beb9f0);
}
}   // namespace f4m_142abc8f0

// @f4 0x142abc920
namespace f4m_142abc920 {
extern float DAT_145ad8c18;
extern float DAT_145ad8c24;

// Derives one global setting from another at startup.
void FUN_142abc920()
{
    DAT_145ad8c24 = DAT_145ad8c18 * 15.0f;
}
}   // namespace f4m_142abc920

// @f4 0x142abc940
namespace f4m_142abc940 {
extern float DAT_1437ce0f0;
extern float DAT_145ad8c18;

void FUN_142abc940()
{
    DAT_145ad8c18 = DAT_1437ce0f0;
}
}   // namespace f4m_142abc940

// @f4 0x142abc960
namespace f4m_142abc960 {
extern unsigned char DAT_145ad8c10[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142abc960()
{
	FUN_1414a5bf0(DAT_145ad8c10, 0);
}
}   // namespace f4m_142abc960

// @f4 0x142abc970
namespace f4m_142abc970 {
extern float DAT_1437ce124;
extern float DAT_145ad8c2c;

// Derives one global setting from another at startup.
void FUN_142abc970()
{
    DAT_145ad8c2c = 1.0f / DAT_1437ce124;
}
}   // namespace f4m_142abc970

// @f4 0x142abc990
namespace f4m_142abc990 {
extern float DAT_145ad8c24;
extern float DAT_145ad8c28;

void FUN_142abc990()
{
    DAT_145ad8c28 = DAT_145ad8c24;
}
}   // namespace f4m_142abc990

// @f4 0x142abc9b0
namespace f4m_142abc9b0 {
extern float DAT_145ad8c18;
extern float DAT_145ad8c1c;

void FUN_142abc9b0()
{
    DAT_145ad8c1c = DAT_145ad8c18;
}
}   // namespace f4m_142abc9b0

// @f4 0x142abc9d0
namespace f4m_142abc9d0 {
extern float DAT_145ad8c18;
extern float DAT_145ad8c20;

void FUN_142abc9d0()
{
    DAT_145ad8c20 = DAT_145ad8c18;
}
}   // namespace f4m_142abc9d0

// @f4 0x142abc9f0
namespace f4m_142abc9f0 {
extern float DAT_145ad8c2c;
extern float DAT_145ad8c80;
extern float DAT_145ad8c84;
extern float DAT_145ad8c88;

void FUN_142abc9f0()
{
	DAT_145ad8c80 = DAT_145ad8c2c;
	DAT_145ad8c84 = DAT_145ad8c2c;
	DAT_145ad8c88 = DAT_145ad8c2c;
}
}   // namespace f4m_142abc9f0

// @f4 0x142abca20
namespace f4m_142abca20 {
extern float DAT_1437ce124;
extern float DAT_145ad8c70;
extern float DAT_145ad8c74;
extern float DAT_145ad8c78;

void FUN_142abca20()
{
	DAT_145ad8c70 = DAT_1437ce124;
	DAT_145ad8c74 = DAT_1437ce124;
	DAT_145ad8c78 = DAT_1437ce124;
}
}   // namespace f4m_142abca20

// @f4 0x142abca50
namespace f4m_142abca50 {
extern unsigned char DAT_1438cd038[];
void FUN_142bebb00();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142abca50() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bebb00);
}
}   // namespace f4m_142abca50

// @f4 0x142abca80
namespace f4m_142abca80 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142abca80()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142abca80

// @f4 0x142abca90
namespace f4m_142abca90 {
void FUN_142936bcc(void (*)());
void FUN_142bebb60();

void FUN_142abca90()
{
    FUN_142936bcc(FUN_142bebb60);
}
}   // namespace f4m_142abca90

// @f4 0x142abcaa0
namespace f4m_142abcaa0 {
void FUN_142936bcc(void (*)());
void FUN_142bebb70();

void FUN_142abcaa0()
{
    FUN_142936bcc(FUN_142bebb70);
}
}   // namespace f4m_142abcaa0

// @f4 0x142abcab0
namespace f4m_142abcab0 {
void FUN_142936bcc(void (*)());
void FUN_142bebb80();

void FUN_142abcab0()
{
    FUN_142936bcc(FUN_142bebb80);
}
}   // namespace f4m_142abcab0

// @f4 0x142abcac0
namespace f4m_142abcac0 {
extern "C" uint32_t DAT_145a594e0;
extern "C" uint32_t DAT_145ad85a0;

extern "C" uint32_t FUN_142abcac0()
{
    uint32_t value = DAT_145a594e0;
    DAT_145ad85a0 = value;
    value++;
    DAT_145a594e0 = value;

    return value;
}
}   // namespace f4m_142abcac0

// @f4 0x142abcae0
namespace f4m_142abcae0 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeAvoidThreat {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeAvoidThreat DAT_145ad8d70;
// vtable of CombatBehaviorTreeAvoidThreat (src: RTTI)
extern const void* const DAT_142d67fd0[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);
// destroys the global tree at exit
extern void DAT_142bebb90();
int FUN_142936bcc(void (*func)());

// src: RTTI + STRING "AvoidThreat": dynamic initializer of the global CombatBehaviorTreeAvoidThreat
void InitCombatBehaviorTreeAvoidThreat()
{
    FUN_1410c9500(&DAT_145ad8d70, "AvoidThreat");
    DAT_145ad8d70.vtable = DAT_142d67fd0;
    FUN_142936bcc(DAT_142bebb90);
}
}   // namespace f4m_142abcae0

// @f4 0x142abcb20
namespace f4m_142abcb20 {
extern float DAT_145ad8d58;
extern float DAT_145ad8d64;

// Derives one global setting from another at startup.
void FUN_142abcb20()
{
    DAT_145ad8d64 = DAT_145ad8d58 * 15.0f;
}
}   // namespace f4m_142abcb20

// @f4 0x142abcb40
namespace f4m_142abcb40 {
extern float DAT_1437ced60;
extern float DAT_145ad8d58;

void FUN_142abcb40()
{
    DAT_145ad8d58 = DAT_1437ced60;
}
}   // namespace f4m_142abcb40

// @f4 0x142abcb60
namespace f4m_142abcb60 {
extern unsigned char DAT_145ad8d50[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142abcb60()
{
	FUN_1414a5bf0(DAT_145ad8d50, 0);
}
}   // namespace f4m_142abcb60

// @f4 0x142abcb70
namespace f4m_142abcb70 {

struct StaticSlot {
    void* vtable;
};

int FUN_1410ed720();
void FUN_1410e7a20(StaticSlot* slot, int value);
void FUN_1410e7960(StaticSlot* slot, int value);
void FUN_1410e75c0(StaticSlot* slot);
int FUN_142936bcc(void (*callback)());
void FUN_142bebba0();

extern StaticSlot DAT_145ad8d88;
extern StaticSlot DAT_145ad8d90;
extern StaticSlot DAT_145ad8d98;
extern StaticSlot DAT_145ad8da0;
extern StaticSlot DAT_145ad8da8;
extern StaticSlot DAT_145ad8db0;
extern char DAT_142d68458;
extern char DAT_142d68478;
extern char DAT_142d68490;
extern char DAT_142d684b0;
extern char DAT_142d684d0;
extern char DAT_142d684f0;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void FUN_142abcb70() {
    FUN_1410e7a20(&DAT_145ad8d88, FUN_1410ed720());
    FUN_1410e7960(&DAT_145ad8d90, FUN_1410ed720());
    FUN_1410e75c0(&DAT_145ad8d98);
    DAT_145ad8d88.vtable = &DAT_142d68458;
    DAT_145ad8d90.vtable = &DAT_142d68478;
    DAT_145ad8d98.vtable = &DAT_142d68490;
    DAT_145ad8da0.vtable = &DAT_142d684b0;
    DAT_145ad8da8.vtable = &DAT_142d684d0;
    DAT_145ad8db0.vtable = &DAT_142d684f0;
    FUN_142936bcc(FUN_142bebba0);
}
}   // namespace f4m_142abcb70

// @f4 0x142abcc10
namespace f4m_142abcc10 {
extern float DAT_1437ced94;
extern float DAT_145ad8d6c;

// Derives one global setting from another at startup.
void FUN_142abcc10()
{
    DAT_145ad8d6c = 1.0f / DAT_1437ced94;
}
}   // namespace f4m_142abcc10

// @f4 0x142abcc30
namespace f4m_142abcc30 {
extern float DAT_145ad8d64;
extern float DAT_145ad8d68;

void FUN_142abcc30()
{
    DAT_145ad8d68 = DAT_145ad8d64;
}
}   // namespace f4m_142abcc30

// @f4 0x142abcc50
namespace f4m_142abcc50 {
extern float DAT_145ad8d58;
extern float DAT_145ad8d5c;

void FUN_142abcc50()
{
    DAT_145ad8d5c = DAT_145ad8d58;
}
}   // namespace f4m_142abcc50

// @f4 0x142abcc70
namespace f4m_142abcc70 {
extern float DAT_145ad8d58;
extern float DAT_145ad8d60;

void FUN_142abcc70()
{
    DAT_145ad8d60 = DAT_145ad8d58;
}
}   // namespace f4m_142abcc70

// @f4 0x142abcc90
namespace f4m_142abcc90 {
extern float DAT_145ad8d6c;
extern float DAT_145ad8dd0;
extern float DAT_145ad8dd4;
extern float DAT_145ad8dd8;

void FUN_142abcc90()
{
	DAT_145ad8dd0 = DAT_145ad8d6c;
	DAT_145ad8dd4 = DAT_145ad8d6c;
	DAT_145ad8dd8 = DAT_145ad8d6c;
}
}   // namespace f4m_142abcc90

// @f4 0x142abccc0
namespace f4m_142abccc0 {
extern float DAT_1437ced94;
extern float DAT_145ad8dc0;
extern float DAT_145ad8dc4;
extern float DAT_145ad8dc8;

void FUN_142abccc0()
{
	DAT_145ad8dc0 = DAT_1437ced94;
	DAT_145ad8dc4 = DAT_1437ced94;
	DAT_145ad8dc8 = DAT_1437ced94;
}
}   // namespace f4m_142abccc0

// @f4 0x142abccf0
namespace f4m_142abccf0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bebce0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142abccf0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bebce0);
}
}   // namespace f4m_142abccf0

// @f4 0x142abcd20
namespace f4m_142abcd20 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142abcd20()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142abcd20

// @f4 0x142abcd30
namespace f4m_142abcd30 {
void FUN_142936bcc(void (*)());
void FUN_142bebd40();

void FUN_142abcd30()
{
    FUN_142936bcc(FUN_142bebd40);
}
}   // namespace f4m_142abcd30

// @f4 0x142abcd40
namespace f4m_142abcd40 {
void FUN_142936bcc(void (*)());
void FUN_142bebd50();

void FUN_142abcd40()
{
    FUN_142936bcc(FUN_142bebd50);
}
}   // namespace f4m_142abcd40

// @f4 0x142abcd50
namespace f4m_142abcd50 {
void FUN_142936bcc(void (*)());
void FUN_142bebd60();

void FUN_142abcd50()
{
    FUN_142936bcc(FUN_142bebd60);
}
}   // namespace f4m_142abcd50

// @f4 0x142abcd60
namespace f4m_142abcd60 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeBlock {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeBlock DAT_145ad8ef0;
// vtable of CombatBehaviorTreeBlock (src: RTTI)
extern const void* const DAT_142d69308[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);
// destroys the global tree at exit
extern void DAT_142bebd70();
int FUN_142936bcc(void (*func)());

// src: RTTI + STRING "Block": dynamic initializer of the global CombatBehaviorTreeBlock
void InitCombatBehaviorTreeBlock()
{
    FUN_1410c9500(&DAT_145ad8ef0, "Block");
    DAT_145ad8ef0.vtable = DAT_142d69308;
    FUN_142936bcc(DAT_142bebd70);
}
}   // namespace f4m_142abcd60

// @f4 0x142abcda0
namespace f4m_142abcda0 {
extern float DAT_145ad8ed8;
extern float DAT_145ad8ee4;

// Derives one global setting from another at startup.
void FUN_142abcda0()
{
    DAT_145ad8ee4 = DAT_145ad8ed8 * 15.0f;
}
}   // namespace f4m_142abcda0

// @f4 0x142abcdc0
namespace f4m_142abcdc0 {
extern float DAT_1437d1410;
extern float DAT_145ad8ed8;

void FUN_142abcdc0()
{
    DAT_145ad8ed8 = DAT_1437d1410;
}
}   // namespace f4m_142abcdc0

// @f4 0x142abcde0
namespace f4m_142abcde0 {
extern float DAT_145ad8ed8;
extern float DAT_145ad8f08;

// Derives one global setting from another at startup.
void FUN_142abcde0()
{
    DAT_145ad8f08 = DAT_145ad8ed8 * 90.0f;
}
}   // namespace f4m_142abcde0

// @f4 0x142abce00
namespace f4m_142abce00 {
extern unsigned char DAT_145ad8ed0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142abce00()
{
	FUN_1414a5bf0(DAT_145ad8ed0, 0);
}
}   // namespace f4m_142abce00

// @f4 0x142abce10
namespace f4m_142abce10 {
extern float DAT_1437d1444;
extern float DAT_145ad8eec;

// Derives one global setting from another at startup.
void FUN_142abce10()
{
    DAT_145ad8eec = 1.0f / DAT_1437d1444;
}
}   // namespace f4m_142abce10

// @f4 0x142abce30
namespace f4m_142abce30 {
extern float DAT_145ad8ee4;
extern float DAT_145ad8ee8;

void FUN_142abce30()
{
    DAT_145ad8ee8 = DAT_145ad8ee4;
}
}   // namespace f4m_142abce30

// @f4 0x142abce50
namespace f4m_142abce50 {
extern float DAT_145ad8ed8;
extern float DAT_145ad8edc;

void FUN_142abce50()
{
    DAT_145ad8edc = DAT_145ad8ed8;
}
}   // namespace f4m_142abce50

// @f4 0x142abce70
namespace f4m_142abce70 {
extern float DAT_145ad8ed8;
extern float DAT_145ad8ee0;

void FUN_142abce70()
{
    DAT_145ad8ee0 = DAT_145ad8ed8;
}
}   // namespace f4m_142abce70

// @f4 0x142abce90
namespace f4m_142abce90 {
extern float DAT_145ad8eec;
extern float DAT_145ad8f20;
extern float DAT_145ad8f24;
extern float DAT_145ad8f28;

void FUN_142abce90()
{
	DAT_145ad8f20 = DAT_145ad8eec;
	DAT_145ad8f24 = DAT_145ad8eec;
	DAT_145ad8f28 = DAT_145ad8eec;
}
}   // namespace f4m_142abce90

// @f4 0x142abcec0
namespace f4m_142abcec0 {
extern float DAT_1437d1444;
extern float DAT_145ad8f10;
extern float DAT_145ad8f14;
extern float DAT_145ad8f18;

void FUN_142abcec0()
{
	DAT_145ad8f10 = DAT_1437d1444;
	DAT_145ad8f14 = DAT_1437d1444;
	DAT_145ad8f18 = DAT_1437d1444;
}
}   // namespace f4m_142abcec0

// @f4 0x142abcef0
namespace f4m_142abcef0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bebe50();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142abcef0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bebe50);
}
}   // namespace f4m_142abcef0

// @f4 0x142abcf20
namespace f4m_142abcf20 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142abcf20()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142abcf20

// @f4 0x142abcf30
namespace f4m_142abcf30 {
void FUN_142936bcc(void (*)());
void FUN_142bebeb0();

void FUN_142abcf30()
{
    FUN_142936bcc(FUN_142bebeb0);
}
}   // namespace f4m_142abcf30

// @f4 0x142abcf40
namespace f4m_142abcf40 {
void FUN_142936bcc(void (*)());
void FUN_142bebec0();

void FUN_142abcf40()
{
    FUN_142936bcc(FUN_142bebec0);
}
}   // namespace f4m_142abcf40

// @f4 0x142abcf50
namespace f4m_142abcf50 {
void FUN_142936bcc(void (*)());
void FUN_142bebed0();

void FUN_142abcf50()
{
    FUN_142936bcc(FUN_142bebed0);
}
}   // namespace f4m_142abcf50

// @f4 0x142abcf60
namespace f4m_142abcf60 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeCloseMovement {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeCloseMovement DAT_145ad8fe8;
// vtable of CombatBehaviorTreeCloseMovement (src: RTTI)
extern const void* const DAT_142d69b20[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);
// destroys the global tree at exit
extern void DAT_142bebee0();
int FUN_142936bcc(void (*func)());

// src: RTTI + STRING "CloseMovement": dynamic initializer of the global CombatBehaviorTreeCloseMovement
void InitCombatBehaviorTreeCloseMovement()
{
    FUN_1410c9500(&DAT_145ad8fe8, "CloseMovement");
    DAT_145ad8fe8.vtable = DAT_142d69b20;
    FUN_142936bcc(DAT_142bebee0);
}
}   // namespace f4m_142abcf60

// @f4 0x142abcfa0
namespace f4m_142abcfa0 {
extern float DAT_145ad8fc8;
extern float DAT_145ad8fd4;

// Derives one global setting from another at startup.
void FUN_142abcfa0()
{
    DAT_145ad8fd4 = DAT_145ad8fc8 * 15.0f;
}
}   // namespace f4m_142abcfa0

// @f4 0x142abcfc0
namespace f4m_142abcfc0 {
extern float DAT_1437d1afc;
extern float DAT_145ad8fc8;

void FUN_142abcfc0()
{
    DAT_145ad8fc8 = DAT_1437d1afc;
}
}   // namespace f4m_142abcfc0

// @f4 0x142abcfe0
namespace f4m_142abcfe0 {
extern float DAT_145ad8fc8;
extern float DAT_145ad8fe0;

// Derives one global setting from another at startup.
void FUN_142abcfe0()
{
    DAT_145ad8fe0 = DAT_145ad8fc8 * 360.0f;
}
}   // namespace f4m_142abcfe0
