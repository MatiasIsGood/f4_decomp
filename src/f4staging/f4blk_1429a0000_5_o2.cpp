// src/f4staging/f4blk_1429a0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1429a5b30
namespace f4m_1429a5b30 {
extern "C" float DAT_1458d0504;
extern "C" float DAT_1458d0530;
extern "C" float DAT_1458d0534;
extern "C" float DAT_1458d0538;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a5b30()
{
    float v = DAT_1458d0504;
    DAT_1458d0530 = v;
    DAT_1458d0534 = v;
    DAT_1458d0538 = v;
}
}   // namespace f4m_1429a5b30

// @f4 0x1429a5b60
namespace f4m_1429a5b60 {
extern "C" float DAT_1436d05a4;
extern "C" float DAT_1458d0520;
extern "C" float DAT_1458d0524;
extern "C" float DAT_1458d0528;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a5b60()
{
    float v = DAT_1436d05a4;
    DAT_1458d0520 = v;
    DAT_1458d0524 = v;
    DAT_1458d0528 = v;
}
}   // namespace f4m_1429a5b60

// @f4 0x1429a5b90
namespace f4m_1429a5b90 {
void DAT_142b541e0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a5b90()
{
    return FUN_142936bcc(DAT_142b541e0);
}
}   // namespace f4m_1429a5b90

// @f4 0x1429a5ba0
namespace f4m_1429a5ba0 {
void DAT_142b541f0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a5ba0()
{
    return FUN_142936bcc(DAT_142b541f0);
}
}   // namespace f4m_1429a5ba0

// @f4 0x1429a5bb0
namespace f4m_1429a5bb0 {
extern void* DAT_1436d0b20;
extern void* DAT_142c51178[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b54200();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429a5bb0()
{
	FUN_140151bd0(0x1a, &DAT_1436d0b20);
	DAT_1436d0b20 = DAT_142c51178;
	FUN_142936bcc(FUN_142b54200);
}
}   // namespace f4m_1429a5bb0

// @f4 0x1429a5c50
namespace f4m_1429a5c50 {
extern float DAT_1458d0548;
extern float DAT_1458d0554;

// Derives one global setting from another at startup.
void FUN_1429a5c50()
{
    DAT_1458d0554 = DAT_1458d0548 * 15.0f;
}
}   // namespace f4m_1429a5c50

// @f4 0x1429a5c70
namespace f4m_1429a5c70 {
extern float DAT_1436d0bf0;
extern float DAT_1458d0548;

void FUN_1429a5c70()
{
    DAT_1458d0548 = DAT_1436d0bf0;
}
}   // namespace f4m_1429a5c70

// @f4 0x1429a5c90
namespace f4m_1429a5c90 {
extern unsigned char DAT_1458d0540[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a5c90()
{
	FUN_1414a5bf0(DAT_1458d0540, 0);
}
}   // namespace f4m_1429a5c90

// @f4 0x1429a5ca0
namespace f4m_1429a5ca0 {
extern unsigned char DAT_1458d0598[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b542c0();

void FUN_1429a5ca0()
{
    FUN_1402d1b70(DAT_1458d0598, "NukaColaSpell_DO", 0x19, "Dummy spell indicating the effect of a nuka cola");
    FUN_142936bcc(FUN_142b542c0);
}
}   // namespace f4m_1429a5ca0

// @f4 0x1429a5ce0
namespace f4m_1429a5ce0 {
extern unsigned char DAT_1458d0560[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b542d0();

void FUN_1429a5ce0()
{
    FUN_1402d1b70(DAT_1458d0560, "Spell Equip Slot", 0x7c, "Default Equip Slot for spells");
    FUN_142936bcc(FUN_142b542d0);
}
}   // namespace f4m_1429a5ce0

// @f4 0x1429a5d20
namespace f4m_1429a5d20 {
extern float DAT_1436d0c24;
extern float DAT_1458d055c;

// Derives one global setting from another at startup.
void FUN_1429a5d20()
{
    DAT_1458d055c = 1.0f / DAT_1436d0c24;
}
}   // namespace f4m_1429a5d20

// @f4 0x1429a5d40
namespace f4m_1429a5d40 {
extern float DAT_1458d0554;
extern float DAT_1458d0558;

void FUN_1429a5d40()
{
    DAT_1458d0558 = DAT_1458d0554;
}
}   // namespace f4m_1429a5d40

// @f4 0x1429a5d60
namespace f4m_1429a5d60 {
extern float DAT_1458d0548;
extern float DAT_1458d054c;

void FUN_1429a5d60()
{
    DAT_1458d054c = DAT_1458d0548;
}
}   // namespace f4m_1429a5d60

// @f4 0x1429a5d80
namespace f4m_1429a5d80 {
extern float DAT_1458d0548;
extern float DAT_1458d0550;

void FUN_1429a5d80()
{
    DAT_1458d0550 = DAT_1458d0548;
}
}   // namespace f4m_1429a5d80

// @f4 0x1429a5da0
namespace f4m_1429a5da0 {
extern void* DAT_1436d0c28;
extern void* DAT_142c51998[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b542e0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429a5da0()
{
	FUN_140151bd0(0x19, &DAT_1436d0c28);
	DAT_1436d0c28 = DAT_142c51998;
	FUN_142936bcc(FUN_142b542e0);
}
}   // namespace f4m_1429a5da0

// @f4 0x1429a5dd0
namespace f4m_1429a5dd0 {
extern "C" float DAT_1458d055c;
extern "C" float DAT_1458d05e0;
extern "C" float DAT_1458d05e4;
extern "C" float DAT_1458d05e8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a5dd0()
{
    float v = DAT_1458d055c;
    DAT_1458d05e0 = v;
    DAT_1458d05e4 = v;
    DAT_1458d05e8 = v;
}
}   // namespace f4m_1429a5dd0

// @f4 0x1429a5e00
namespace f4m_1429a5e00 {
extern "C" float DAT_1436d0c24;
extern "C" float DAT_1458d05d0;
extern "C" float DAT_1458d05d4;
extern "C" float DAT_1458d05d8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a5e00()
{
    float v = DAT_1436d0c24;
    DAT_1458d05d0 = v;
    DAT_1458d05d4 = v;
    DAT_1458d05d8 = v;
}
}   // namespace f4m_1429a5e00

// @f4 0x1429a5e30
namespace f4m_1429a5e30 {
void DAT_142b54310();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a5e30()
{
    return FUN_142936bcc(DAT_142b54310);
}
}   // namespace f4m_1429a5e30

// @f4 0x1429a5e40
namespace f4m_1429a5e40 {
extern float DAT_1436d0cf4;
extern float DAT_1458d05f0;

// Derives one global setting from another at startup.
void FUN_1429a5e40()
{
    DAT_1458d05f0 = 1.0f / DAT_1436d0cf4;
}
}   // namespace f4m_1429a5e40

// @f4 0x1429a5e60
namespace f4m_1429a5e60 {
extern "C" float DAT_1458d05f0;
extern "C" float DAT_1458d0610;
extern "C" float DAT_1458d0614;
extern "C" float DAT_1458d0618;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a5e60()
{
    float v = DAT_1458d05f0;
    DAT_1458d0610 = v;
    DAT_1458d0614 = v;
    DAT_1458d0618 = v;
}
}   // namespace f4m_1429a5e60

// @f4 0x1429a5e90
namespace f4m_1429a5e90 {
extern "C" float DAT_1436d0cf4;
extern "C" float DAT_1458d0600;
extern "C" float DAT_1458d0604;
extern "C" float DAT_1458d0608;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a5e90()
{
    float v = DAT_1436d0cf4;
    DAT_1458d0600 = v;
    DAT_1458d0604 = v;
    DAT_1458d0608 = v;
}
}   // namespace f4m_1429a5e90

// @f4 0x1429a5ec0
namespace f4m_1429a5ec0 {
extern uint32_t DAT_1458d0654;

void FUN_1429a5ec0()
{
    DAT_1458d0654 = 0;
}
}   // namespace f4m_1429a5ec0

// @f4 0x1429a5ed0
namespace f4m_1429a5ed0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b54320();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429a5ed0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b54320);
}
}   // namespace f4m_1429a5ed0

// @f4 0x1429a5f00
namespace f4m_1429a5f00 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429a5f00(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429a5f00

// @f4 0x1429a5f10
namespace f4m_1429a5f10 {
extern uint32_t DAT_1458d065c;

void FUN_1429a5f10()
{
    DAT_1458d065c = 0;
}
}   // namespace f4m_1429a5f10

// @f4 0x1429a5f20
namespace f4m_1429a5f20 {
void DAT_142b54380();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a5f20()
{
    return FUN_142936bcc(DAT_142b54380);
}
}   // namespace f4m_1429a5f20

// @f4 0x1429a5f30
namespace f4m_1429a5f30 {
void DAT_142b54390();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a5f30()
{
    return FUN_142936bcc(DAT_142b54390);
}
}   // namespace f4m_1429a5f30

// @f4 0x1429a5f40
namespace f4m_1429a5f40 {
void DAT_142b543a0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a5f40()
{
    return FUN_142936bcc(DAT_142b543a0);
}
}   // namespace f4m_1429a5f40

// @f4 0x1429a5f50
namespace f4m_1429a5f50 {
void DAT_142b543b0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a5f50()
{
    return FUN_142936bcc(DAT_142b543b0);
}
}   // namespace f4m_1429a5f50

// @f4 0x1429a5f60
namespace f4m_1429a5f60 {
void DAT_142b543c0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a5f60()
{
    return FUN_142936bcc(DAT_142b543c0);
}
}   // namespace f4m_1429a5f60

// @f4 0x1429a5f70
namespace f4m_1429a5f70 {
void DAT_142b543d0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a5f70()
{
    return FUN_142936bcc(DAT_142b543d0);
}
}   // namespace f4m_1429a5f70

// @f4 0x1429a5f80
namespace f4m_1429a5f80 {
extern float DAT_1458d0630;
extern float DAT_1458d063c;

// Derives one global setting from another at startup.
void FUN_1429a5f80()
{
    DAT_1458d063c = DAT_1458d0630 * 15.0f;
}
}   // namespace f4m_1429a5f80

// @f4 0x1429a5fa0
namespace f4m_1429a5fa0 {
extern float DAT_1436d1298;
extern float DAT_1458d0630;

void FUN_1429a5fa0()
{
    DAT_1458d0630 = DAT_1436d1298;
}
}   // namespace f4m_1429a5fa0

// @f4 0x1429a5fc0
namespace f4m_1429a5fc0 {
extern unsigned char DAT_1458d0628[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a5fc0()
{
	FUN_1414a5bf0(DAT_1458d0628, 0);
}
}   // namespace f4m_1429a5fc0

// @f4 0x1429a5fd0
namespace f4m_1429a5fd0 {
extern float DAT_1436d12a8;
extern float DAT_1458d0624;

// Derives one global setting from another at startup.
void FUN_1429a5fd0()
{
    DAT_1458d0624 = 1.0f / DAT_1436d12a8;
}
}   // namespace f4m_1429a5fd0

// @f4 0x1429a5ff0
namespace f4m_1429a5ff0 {
extern float DAT_1458d063c;
extern float DAT_1458d0640;

void FUN_1429a5ff0()
{
    DAT_1458d0640 = DAT_1458d063c;
}
}   // namespace f4m_1429a5ff0
