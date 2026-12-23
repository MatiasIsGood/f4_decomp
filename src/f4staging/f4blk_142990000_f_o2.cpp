// src/f4staging/f4blk_142990000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14299fda0
namespace f4m_14299fda0 {
void FUN_142b51590();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_14299fda0()
{
    return FUN_142936bcc(FUN_142b51590);
}
}   // namespace f4m_14299fda0

// @f4 0x14299fdb0
namespace f4m_14299fdb0 {
void FUN_142b515a0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_14299fdb0()
{
    return FUN_142936bcc(FUN_142b515a0);
}
}   // namespace f4m_14299fdb0

// @f4 0x14299fdc0
namespace f4m_14299fdc0 {
void FUN_142b515b0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_14299fdc0()
{
    return FUN_142936bcc(FUN_142b515b0);
}
}   // namespace f4m_14299fdc0

// @f4 0x14299fdd0
namespace f4m_14299fdd0 {
void FUN_142b515c0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_14299fdd0()
{
    return FUN_142936bcc(FUN_142b515c0);
}
}   // namespace f4m_14299fdd0

// @f4 0x14299fde0
namespace f4m_14299fde0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_1438cce08[];

void FUN_1414a5bf0(unsigned char* data, int flags);

void FUN_14299fde0()
{
    FUN_1414a5bf0(DAT_1438cce08, 0);
}
}   // namespace f4m_14299fde0

// @f4 0x14299fdf0
namespace f4m_14299fdf0 {
void FUN_142b515e0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_14299fdf0()
{
    return FUN_142936bcc(FUN_142b515e0);
}
}   // namespace f4m_14299fdf0

// @f4 0x14299fe00
namespace f4m_14299fe00 {
void FUN_142b515f0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_14299fe00()
{
    return FUN_142936bcc(FUN_142b515f0);
}
}   // namespace f4m_14299fe00

// @f4 0x14299fe10
namespace f4m_14299fe10 {
void FUN_142b51600();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_14299fe10()
{
    return FUN_142936bcc(FUN_142b51600);
}
}   // namespace f4m_14299fe10

// @f4 0x14299fe20
namespace f4m_14299fe20 {
void FUN_142b51610();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_14299fe20()
{
    return FUN_142936bcc(FUN_142b51610);
}
}   // namespace f4m_14299fe20

// @f4 0x14299fe30
namespace f4m_14299fe30 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void FUN_142b51620();
extern uint64_t DAT_1438ccff0;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_14299fe30() {
    FUN_141b41ca0(&DAT_1438ccff0);
    FUN_142936bcc(FUN_142b51620);
}
}   // namespace f4m_14299fe30

// @f4 0x14299fe50
namespace f4m_14299fe50 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_1438ccfe8[];
void FUN_1414a5bf0(void*, int);

void FUN_14299fe50()
{
    FUN_1414a5bf0(DAT_1438ccfe8, 0);
}
}   // namespace f4m_14299fe50

// @f4 0x14299fe60
namespace f4m_14299fe60 {
void FUN_142b51630();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_14299fe60()
{
    return FUN_142936bcc(FUN_142b51630);
}
}   // namespace f4m_14299fe60

// @f4 0x14299fe70
namespace f4m_14299fe70 {
void FUN_142b51640();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_14299fe70()
{
    return FUN_142936bcc(FUN_142b51640);
}
}   // namespace f4m_14299fe70

// @f4 0x14299fe80
namespace f4m_14299fe80 {
void FUN_142b51650();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_14299fe80()
{
    return FUN_142936bcc(FUN_142b51650);
}
}   // namespace f4m_14299fe80

// @f4 0x14299fe90
namespace f4m_14299fe90 {
void FUN_142b51660();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_14299fe90()
{
    return FUN_142936bcc(FUN_142b51660);
}
}   // namespace f4m_14299fe90

// @f4 0x14299fea0
namespace f4m_14299fea0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void FUN_142b51670();
extern uint64_t DAT_1438cd008;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_14299fea0() {
    FUN_141b41ca0(&DAT_1438cd008);
    FUN_142936bcc(FUN_142b51670);
}
}   // namespace f4m_14299fea0

// @f4 0x14299fec0
namespace f4m_14299fec0 {
extern unsigned char DAT_1438cd000[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_14299fec0()
{
	FUN_1414a5bf0(DAT_1438cd000, 0);
}
}   // namespace f4m_14299fec0

// @f4 0x14299fed0
namespace f4m_14299fed0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142b51680();
void FUN_142936bcc(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry DAT_1438cd038[];

void FUN_14299fed0()
{
    int count = 0x1fffff;
    Entry* entry = DAT_1438cd038;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    FUN_142936bcc(FUN_142b51680);
}
}   // namespace f4m_14299fed0

// @f4 0x14299ff00
namespace f4m_14299ff00 {
extern uint8_t DAT_1438cd028;

void FUN_141b10910(void* object);

// Forwards the address of a global object to FUN_141b10910 in tail position.
void FUN_14299ff00() {
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_14299ff00

// @f4 0x14299ff10
namespace f4m_14299ff10 {
void DAT_142b516e0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_14299ff10()
{
    return FUN_142936bcc(DAT_142b516e0);
}
}   // namespace f4m_14299ff10

// @f4 0x14299ff20
namespace f4m_14299ff20 {
void DAT_142b516f0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_14299ff20()
{
    return FUN_142936bcc(DAT_142b516f0);
}
}   // namespace f4m_14299ff20

// @f4 0x14299ff30
namespace f4m_14299ff30 {
void DAT_142b51700();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_14299ff30()
{
    return FUN_142936bcc(DAT_142b51700);
}
}   // namespace f4m_14299ff30

// @f4 0x14299ff40
namespace f4m_14299ff40 {
void DAT_142b51710();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_14299ff40()
{
    return FUN_142936bcc(DAT_142b51710);
}
}   // namespace f4m_14299ff40

// @f4 0x14299ff50
namespace f4m_14299ff50 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51720();
extern uint64_t DAT_1458cd030;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_14299ff50() {
    FUN_141b41ca0(&DAT_1458cd030);
    FUN_142936bcc(DAT_142b51720);
}
}   // namespace f4m_14299ff50

// @f4 0x14299ff70
namespace f4m_14299ff70 {
extern unsigned char DAT_1438cd018[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_14299ff70()
{
	FUN_1414a5bf0(DAT_1438cd018, 0);
}
}   // namespace f4m_14299ff70

// @f4 0x14299ff80
namespace f4m_14299ff80 {
extern unsigned char DAT_1438cd038[];
void FUN_142b51730();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_14299ff80() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b51730);
}
}   // namespace f4m_14299ff80

// @f4 0x14299ffb0
namespace f4m_14299ffb0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_14299ffb0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_14299ffb0

// @f4 0x14299ffc0
namespace f4m_14299ffc0 {
void DAT_142b51790();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_14299ffc0()
{
    return FUN_142936bcc(DAT_142b51790);
}
}   // namespace f4m_14299ffc0

// @f4 0x14299ffd0
namespace f4m_14299ffd0 {
void DAT_142b517a0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_14299ffd0()
{
    return FUN_142936bcc(DAT_142b517a0);
}
}   // namespace f4m_14299ffd0

// @f4 0x14299ffe0
namespace f4m_14299ffe0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b517b0();
extern uint64_t DAT_1458cd050;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_14299ffe0() {
    FUN_141b41ca0(&DAT_1458cd050);
    FUN_142936bcc(DAT_142b517b0);
}
}   // namespace f4m_14299ffe0
