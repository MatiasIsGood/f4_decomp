// src/f4staging/f4blk_142aa0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142aacda0
namespace f4m_142aacda0 {
extern float DAT_145ac8d88;
extern float DAT_145ac8d8c;

void FUN_142aacda0()
{
    DAT_145ac8d8c = DAT_145ac8d88;
}
}   // namespace f4m_142aacda0

// @f4 0x142aacdc0
namespace f4m_142aacdc0 {
extern float DAT_145ac8d88;
extern float DAT_145ac8d94;

void FUN_142aacdc0()
{
    DAT_145ac8d94 = DAT_145ac8d88;
}
}   // namespace f4m_142aacdc0

// @f4 0x142aace50
namespace f4m_142aace50 {
extern float DAT_145ac8d74;
extern float DAT_145ac8d80;

void FUN_142aace50()
{
    DAT_145ac8d80 = DAT_145ac8d74;
}
}   // namespace f4m_142aace50

// @f4 0x142aace70
namespace f4m_142aace70 {
extern float DAT_145ac8d74;
extern float DAT_145ac8d84;

void FUN_142aace70()
{
    DAT_145ac8d84 = DAT_145ac8d74;
}
}   // namespace f4m_142aace70

// @f4 0x142aacf00
namespace f4m_142aacf00 {
extern float DAT_145ac8d90;
extern float DAT_145ac8dc0;
extern float DAT_145ac8dc4;
extern float DAT_145ac8dc8;

void FUN_142aacf00()
{
	DAT_145ac8dc0 = DAT_145ac8d90;
	DAT_145ac8dc4 = DAT_145ac8d90;
	DAT_145ac8dc8 = DAT_145ac8d90;
}
}   // namespace f4m_142aacf00

// @f4 0x142aacf30
namespace f4m_142aacf30 {
extern float DAT_143796d90;
extern float DAT_145ac8db0;
extern float DAT_145ac8db4;
extern float DAT_145ac8db8;

void FUN_142aacf30()
{
	DAT_145ac8db0 = DAT_143796d90;
	DAT_145ac8db4 = DAT_143796d90;
	DAT_145ac8db8 = DAT_143796d90;
}
}   // namespace f4m_142aacf30

// @f4 0x142aacf60
namespace f4m_142aacf60 {
extern unsigned char DAT_1438cd038[];
void FUN_142be4400();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aacf60() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be4400);
}
}   // namespace f4m_142aacf60

// @f4 0x142aacf90
namespace f4m_142aacf90 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aacf90()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aacf90

// @f4 0x142aacfa0
namespace f4m_142aacfa0 {
void FUN_142936bcc(void (*)());
void FUN_142be4460();

void FUN_142aacfa0()
{
    FUN_142936bcc(FUN_142be4460);
}
}   // namespace f4m_142aacfa0

// @f4 0x142aacfb0
namespace f4m_142aacfb0 {
void FUN_142936bcc(void (*)());
void FUN_142be4470();

void FUN_142aacfb0()
{
    FUN_142936bcc(FUN_142be4470);
}
}   // namespace f4m_142aacfb0

// @f4 0x142aacfc0
namespace f4m_142aacfc0 {
void FUN_142936bcc(void (*)());
void FUN_142be4480();

void FUN_142aacfc0()
{
    FUN_142936bcc(FUN_142be4480);
}
}   // namespace f4m_142aacfc0

// @f4 0x142aacfd0
namespace f4m_142aacfd0 {
void FUN_142936bcc(void (*)());
void FUN_142be4490();

void FUN_142aacfd0()
{
    FUN_142936bcc(FUN_142be4490);
}
}   // namespace f4m_142aacfd0

// @f4 0x142aacfe0
namespace f4m_142aacfe0 {
void FUN_142936bcc(void (*)());
void FUN_142be44a0();

void FUN_142aacfe0()
{
    FUN_142936bcc(FUN_142be44a0);
}
}   // namespace f4m_142aacfe0

// @f4 0x142aacff0
namespace f4m_142aacff0 {
extern float DAT_145ac8dd8;
extern float DAT_142c494e8;
extern float DAT_145ac8de4;

void FUN_142aacff0()
{
	DAT_145ac8de4 = DAT_142c494e8 * DAT_145ac8dd8;
}
}   // namespace f4m_142aacff0
