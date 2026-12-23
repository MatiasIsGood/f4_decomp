// src/f4staging/f4blk_142ab0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142ab7320
namespace f4m_142ab7320 {
extern float DAT_145ad7024;
extern float DAT_145ad7120;
extern float DAT_145ad7124;
extern float DAT_145ad7128;

// Fills three global settings from one at startup.
void FUN_142ab7320()
{
    DAT_145ad7120 = DAT_145ad7024;
    DAT_145ad7124 = DAT_145ad7024;
    DAT_145ad7128 = DAT_145ad7024;
}
}   // namespace f4m_142ab7320

// @f4 0x142ab7350
namespace f4m_142ab7350 {
extern float DAT_1437b3034;
extern float DAT_145ad7110;
extern float DAT_145ad7114;
extern float DAT_145ad7118;

// Fills three global settings from one at startup.
void FUN_142ab7350()
{
    DAT_145ad7110 = DAT_1437b3034;
    DAT_145ad7114 = DAT_1437b3034;
    DAT_145ad7118 = DAT_1437b3034;
}
}   // namespace f4m_142ab7350

// @f4 0x142ab7380
namespace f4m_142ab7380 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142be9ce0();
void FUN_142936bcc(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry DAT_1438cd038[];

void FUN_142ab7380()
{
    int count = 0x1fffff;
    Entry* entry = DAT_1438cd038;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    FUN_142936bcc(FUN_142be9ce0);
}
}   // namespace f4m_142ab7380

// @f4 0x142ab73b0
namespace f4m_142ab73b0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab73b0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab73b0

// @f4 0x142ab73c0
namespace f4m_142ab73c0 {
void FUN_142936bcc(void (*)());
void FUN_142be9d40();

void FUN_142ab73c0()
{
    FUN_142936bcc(FUN_142be9d40);
}
}   // namespace f4m_142ab73c0

// @f4 0x142ab73d0
namespace f4m_142ab73d0 {
void FUN_142936bcc(void (*)());
void FUN_142be9d50();

void FUN_142ab73d0()
{
    FUN_142936bcc(FUN_142be9d50);
}
}   // namespace f4m_142ab73d0

// @f4 0x142ab73e0
namespace f4m_142ab73e0 {
void FUN_142936bcc(void (*)());
void FUN_142be9d60();

void FUN_142ab73e0()
{
    FUN_142936bcc(FUN_142be9d60);
}
}   // namespace f4m_142ab73e0

// @f4 0x142ab73f0
namespace f4m_142ab73f0 {
void FUN_142936bcc(void (*)());
void FUN_142be9d70();

void FUN_142ab73f0()
{
    FUN_142936bcc(FUN_142be9d70);
}
}   // namespace f4m_142ab73f0

// @f4 0x142ab7400
namespace f4m_142ab7400 {
extern float DAT_145ad71f8;
extern float DAT_145ad7204;

// Derives one global setting from another at startup.
void FUN_142ab7400()
{
    DAT_145ad7204 = DAT_145ad71f8 * 15.0f;
}
}   // namespace f4m_142ab7400

// @f4 0x142ab7420
namespace f4m_142ab7420 {
extern float DAT_1437b363c;
extern float DAT_145ad71f8;

void FUN_142ab7420()
{
    DAT_145ad71f8 = DAT_1437b363c;
}
}   // namespace f4m_142ab7420

// @f4 0x142ab7440
namespace f4m_142ab7440 {
extern float DAT_145ad71f8;
extern float DAT_145ad7214;

// Derives one global setting from another at startup.
void FUN_142ab7440()
{
    DAT_145ad7214 = DAT_145ad71f8 * 360.0f;
}
}   // namespace f4m_142ab7440

// @f4 0x142ab7460
namespace f4m_142ab7460 {
extern unsigned char DAT_145ad71f0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab7460()
{
	FUN_1414a5bf0(DAT_145ad71f0, 0);
}
}   // namespace f4m_142ab7460

// @f4 0x142ab7470
namespace f4m_142ab7470 {
extern float DAT_1437b3670;
extern float DAT_145ad720c;

// Derives one global setting from another at startup.
void FUN_142ab7470()
{
    DAT_145ad720c = 1.0f / DAT_1437b3670;
}
}   // namespace f4m_142ab7470

// @f4 0x142ab7490
namespace f4m_142ab7490 {
extern float DAT_145ad7204;
extern float DAT_145ad7208;

void FUN_142ab7490()
{
    DAT_145ad7208 = DAT_145ad7204;
}
}   // namespace f4m_142ab7490

// @f4 0x142ab74b0
namespace f4m_142ab74b0 {
extern float DAT_145ad7204;
extern float DAT_145ad7210;

void FUN_142ab74b0()
{
    DAT_145ad7210 = DAT_145ad7204;
}
}   // namespace f4m_142ab74b0

// @f4 0x142ab74d0
namespace f4m_142ab74d0 {
extern float DAT_145ad71f8;
extern float DAT_145ad71fc;

void FUN_142ab74d0()
{
    DAT_145ad71fc = DAT_145ad71f8;
}
}   // namespace f4m_142ab74d0

// @f4 0x142ab74f0
namespace f4m_142ab74f0 {
extern float DAT_145ad71f8;
extern float DAT_145ad7200;

void FUN_142ab74f0()
{
    DAT_145ad7200 = DAT_145ad71f8;
}
}   // namespace f4m_142ab74f0

// @f4 0x142ab7510
namespace f4m_142ab7510 {
struct GlobalObject;
extern GlobalObject DAT_145ad7218;
void FUN_140ff66e0(GlobalObject* object);
void FUN_142be9d80();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142ab7510()
{
    FUN_140ff66e0(&DAT_145ad7218);
    return FUN_142936bcc(FUN_142be9d80);
}
}   // namespace f4m_142ab7510

// @f4 0x142ab7530
namespace f4m_142ab7530 {
struct GlobalObject;
extern GlobalObject DAT_145ad7238;
void FUN_140ff67d0(GlobalObject* object);
void FUN_142be9d90();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142ab7530()
{
    FUN_140ff67d0(&DAT_145ad7238);
    return FUN_142936bcc(FUN_142be9d90);
}
}   // namespace f4m_142ab7530

// @f4 0x142ab7550
namespace f4m_142ab7550 {
struct GlobalObject;
extern GlobalObject DAT_145ad7240;
void FUN_140ff68c0(GlobalObject* object);
void FUN_142be9da0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142ab7550()
{
    FUN_140ff68c0(&DAT_145ad7240);
    return FUN_142936bcc(FUN_142be9da0);
}
}   // namespace f4m_142ab7550

// @f4 0x142ab7570
namespace f4m_142ab7570 {
struct GlobalObject;
extern GlobalObject DAT_145ad7228;
void FUN_140ff69b0(GlobalObject* object);
void FUN_142be9db0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142ab7570()
{
    FUN_140ff69b0(&DAT_145ad7228);
    return FUN_142936bcc(FUN_142be9db0);
}
}   // namespace f4m_142ab7570

// @f4 0x142ab7590
namespace f4m_142ab7590 {
struct GlobalObject;
extern GlobalObject DAT_145ad7230;
void FUN_140ff6aa0(GlobalObject* object);
void FUN_142be9dc0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142ab7590()
{
    FUN_140ff6aa0(&DAT_145ad7230);
    return FUN_142936bcc(FUN_142be9dc0);
}
}   // namespace f4m_142ab7590

// @f4 0x142ab75b0
namespace f4m_142ab75b0 {
struct GlobalObject;
extern GlobalObject DAT_145ad7248;
void FUN_140ff6b90(GlobalObject* object);
void FUN_142be9dd0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142ab75b0()
{
    FUN_140ff6b90(&DAT_145ad7248);
    return FUN_142936bcc(FUN_142be9dd0);
}
}   // namespace f4m_142ab75b0

// @f4 0x142ab75d0
namespace f4m_142ab75d0 {
struct GlobalObject;
extern GlobalObject DAT_145ad7220;
void FUN_140ff6c80(GlobalObject* object);
void FUN_142be9de0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142ab75d0()
{
    FUN_140ff6c80(&DAT_145ad7220);
    return FUN_142936bcc(FUN_142be9de0);
}
}   // namespace f4m_142ab75d0

// @f4 0x142ab75f0
namespace f4m_142ab75f0 {
extern float DAT_145ad720c;
extern float DAT_145ad7260;
extern float DAT_145ad7264;
extern float DAT_145ad7268;

// Fills three global settings from one at startup.
void FUN_142ab75f0()
{
    DAT_145ad7260 = DAT_145ad720c;
    DAT_145ad7264 = DAT_145ad720c;
    DAT_145ad7268 = DAT_145ad720c;
}
}   // namespace f4m_142ab75f0

// @f4 0x142ab7620
namespace f4m_142ab7620 {
extern float DAT_1437b3670;
extern float DAT_145ad7250;
extern float DAT_145ad7254;
extern float DAT_145ad7258;

void FUN_142ab7620()
{
	DAT_145ad7250 = DAT_1437b3670;
	DAT_145ad7254 = DAT_1437b3670;
	DAT_145ad7258 = DAT_1437b3670;
}
}   // namespace f4m_142ab7620

// @f4 0x142ab7650
namespace f4m_142ab7650 {
extern unsigned char DAT_1438cd038[];
void FUN_142be9df0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab7650() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be9df0);
}
}   // namespace f4m_142ab7650

// @f4 0x142ab7680
namespace f4m_142ab7680 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab7680()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab7680

// @f4 0x142ab7690
namespace f4m_142ab7690 {
void FUN_142936bcc(void (*)());
void FUN_142be9e50();

void FUN_142ab7690()
{
    FUN_142936bcc(FUN_142be9e50);
}
}   // namespace f4m_142ab7690

// @f4 0x142ab76a0
namespace f4m_142ab76a0 {
void FUN_142936bcc(void (*)());
void FUN_142be9e60();

void FUN_142ab76a0()
{
    FUN_142936bcc(FUN_142be9e60);
}
}   // namespace f4m_142ab76a0

// @f4 0x142ab76b0
namespace f4m_142ab76b0 {
void FUN_142936bcc(void (*)());
void FUN_142be9e70();

void FUN_142ab76b0()
{
    FUN_142936bcc(FUN_142be9e70);
}
}   // namespace f4m_142ab76b0

// @f4 0x142ab76c0
namespace f4m_142ab76c0 {
extern float DAT_145ad72b8;
extern float DAT_145ad72c4;

// Derives one global setting from another at startup.
void FUN_142ab76c0()
{
    DAT_145ad72c4 = DAT_145ad72b8 * 15.0f;
}
}   // namespace f4m_142ab76c0

// @f4 0x142ab76e0
namespace f4m_142ab76e0 {
extern float DAT_145ad72b8;
extern float DAT_145ad72d4;

// Derives one global setting from another at startup.
void FUN_142ab76e0()
{
    DAT_145ad72d4 = DAT_145ad72b8 * 180.0f;
}
}   // namespace f4m_142ab76e0

// @f4 0x142ab7700
namespace f4m_142ab7700 {
extern float DAT_1437b4658;
extern float DAT_145ad72b8;

void FUN_142ab7700()
{
    DAT_145ad72b8 = DAT_1437b4658;
}
}   // namespace f4m_142ab7700

// @f4 0x142ab7720
namespace f4m_142ab7720 {
extern float DAT_145ad72b8;
extern float DAT_145ad72d0;

// Derives one global setting from another at startup.
void FUN_142ab7720()
{
    DAT_145ad72d0 = DAT_145ad72b8 * 360.0f;
}
}   // namespace f4m_142ab7720

// @f4 0x142ab7740
namespace f4m_142ab7740 {
extern unsigned char DAT_145ad72b0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab7740()
{
	FUN_1414a5bf0(DAT_145ad72b0, 0);
}
}   // namespace f4m_142ab7740

// @f4 0x142ab7750
namespace f4m_142ab7750 {
extern float DAT_1437b468c;
extern float DAT_145ad72cc;

// Derives one global setting from another at startup.
void FUN_142ab7750()
{
    DAT_145ad72cc = 1.0f / DAT_1437b468c;
}
}   // namespace f4m_142ab7750

// @f4 0x142ab7770
namespace f4m_142ab7770 {
extern float DAT_145ad72c4;
extern float DAT_145ad72c8;

void FUN_142ab7770()
{
    DAT_145ad72c8 = DAT_145ad72c4;
}
}   // namespace f4m_142ab7770

// @f4 0x142ab7790
namespace f4m_142ab7790 {
extern float DAT_145ad72b8;
extern float DAT_145ad72bc;

void FUN_142ab7790()
{
    DAT_145ad72bc = DAT_145ad72b8;
}
}   // namespace f4m_142ab7790

// @f4 0x142ab77b0
namespace f4m_142ab77b0 {
extern float DAT_145ad72b8;
extern float DAT_145ad72c0;

void FUN_142ab77b0()
{
    DAT_145ad72c0 = DAT_145ad72b8;
}
}   // namespace f4m_142ab77b0

// @f4 0x142ab77d0
namespace f4m_142ab77d0 {
extern float DAT_145ad72cc;
extern float DAT_145ad72f0;
extern float DAT_145ad72f4;
extern float DAT_145ad72f8;

void FUN_142ab77d0()
{
	DAT_145ad72f0 = DAT_145ad72cc;
	DAT_145ad72f4 = DAT_145ad72cc;
	DAT_145ad72f8 = DAT_145ad72cc;
}
}   // namespace f4m_142ab77d0

// @f4 0x142ab7800
namespace f4m_142ab7800 {
extern float DAT_1437b468c;
extern float DAT_145ad72e0;
extern float DAT_145ad72e4;
extern float DAT_145ad72e8;

void FUN_142ab7800()
{
	DAT_145ad72e0 = DAT_1437b468c;
	DAT_145ad72e4 = DAT_1437b468c;
	DAT_145ad72e8 = DAT_1437b468c;
}
}   // namespace f4m_142ab7800

// @f4 0x142ab7830
namespace f4m_142ab7830 {
extern unsigned char DAT_1438cd038[];
void FUN_142be9e80();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab7830() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be9e80);
}
}   // namespace f4m_142ab7830

// @f4 0x142ab7860
namespace f4m_142ab7860 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab7860()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab7860

// @f4 0x142ab7870
namespace f4m_142ab7870 {
void FUN_142936bcc(void (*)());
void FUN_142be9ee0();

void FUN_142ab7870()
{
    FUN_142936bcc(FUN_142be9ee0);
}
}   // namespace f4m_142ab7870

// @f4 0x142ab7880
namespace f4m_142ab7880 {
void FUN_142936bcc(void (*)());
void FUN_142be9ef0();

void FUN_142ab7880()
{
    FUN_142936bcc(FUN_142be9ef0);
}
}   // namespace f4m_142ab7880

// @f4 0x142ab7890
namespace f4m_142ab7890 {
void FUN_142936bcc(void (*)());
void FUN_142be9f00();

void FUN_142ab7890()
{
    FUN_142936bcc(FUN_142be9f00);
}
}   // namespace f4m_142ab7890

// @f4 0x142ab78a0
namespace f4m_142ab78a0 {
extern "C" uint32_t DAT_145a594e0;
extern "C" uint32_t DAT_145ad739c;

extern "C" uint32_t FUN_142ab78a0()
{
    uint32_t value = DAT_145a594e0;
    DAT_145ad739c = value;
    value++;
    DAT_145a594e0 = value;

    return value;
}
}   // namespace f4m_142ab78a0

// @f4 0x142ab78c0
namespace f4m_142ab78c0 {
extern "C" uint32_t DAT_145a594e0;
extern "C" uint32_t DAT_145a5ccf4;

extern "C" uint32_t FUN_142ab78c0()
{
    uint32_t value = DAT_145a594e0;
    DAT_145a5ccf4 = value;
    value++;
    DAT_145a594e0 = value;

    return value;
}
}   // namespace f4m_142ab78c0

// @f4 0x142ab78e0
namespace f4m_142ab78e0 {
extern "C" uint32_t DAT_145a594e0;
extern "C" uint32_t DAT_145ad73a0;

extern "C" uint32_t FUN_142ab78e0()
{
    uint32_t value = DAT_145a594e0;
    DAT_145ad73a0 = value;
    value++;
    DAT_145a594e0 = value;

    return value;
}
}   // namespace f4m_142ab78e0

// @f4 0x142ab7900
namespace f4m_142ab7900 {
extern "C" uint32_t DAT_145a594e0;
extern "C" uint32_t DAT_145ad7398;

extern "C" uint32_t FUN_142ab7900()
{
    uint32_t value = DAT_145a594e0;
    DAT_145ad7398 = value;
    value++;
    DAT_145a594e0 = value;

    return value;
}
}   // namespace f4m_142ab7900

// @f4 0x142ab7920
namespace f4m_142ab7920 {
extern char DAT_142d59e68;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad7328;
extern char DAT_142d59e28;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141001360(KeyObject* object, const char* name);
void* FUN_14088d9d0();
void FUN_141001b70(void* manager, KeyObject* key);
void FUN_142be9f10();
int FUN_142936bcc(void (*callback)());

// Registers one static key object and returns the registrar's result.
int FUN_142ab7920() {
    FUN_141001360(&DAT_145ad7328, &DAT_142d59e68);
    DAT_145ad7328.vtable = &DAT_142d59e28;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    void* manager = FUN_14088d9d0();
    FUN_141001b70(manager, &DAT_145ad7328);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142be9f10);
}
}   // namespace f4m_142ab7920

// @f4 0x142ab79a0
namespace f4m_142ab79a0 {
extern float DAT_145ad7308;
extern float DAT_145ad7314;

// Derives one global setting from another at startup.
void FUN_142ab79a0()
{
    DAT_145ad7314 = DAT_145ad7308 * 15.0f;
}
}   // namespace f4m_142ab79a0

// @f4 0x142ab79c0
namespace f4m_142ab79c0 {
extern float DAT_1437b4694;
extern float DAT_145ad7308;

void FUN_142ab79c0()
{
    DAT_145ad7308 = DAT_1437b4694;
}
}   // namespace f4m_142ab79c0

// @f4 0x142ab79e0
namespace f4m_142ab79e0 {
extern float DAT_145ad7308;
extern float DAT_145ad7358;

// Derives one global setting from another at startup.
void FUN_142ab79e0()
{
    DAT_145ad7358 = DAT_145ad7308 * 30.0f;
}
}   // namespace f4m_142ab79e0

// @f4 0x142ab7a00
namespace f4m_142ab7a00 {
extern float DAT_145ad7308;
extern float DAT_145ad7320;

// Derives one global setting from another at startup.
void FUN_142ab7a00()
{
    DAT_145ad7320 = DAT_145ad7308 * 360.0f;
}
}   // namespace f4m_142ab7a00

// @f4 0x142ab7a20
namespace f4m_142ab7a20 {
extern unsigned char DAT_145ad7300[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab7a20()
{
	FUN_1414a5bf0(DAT_145ad7300, 0);
}
}   // namespace f4m_142ab7a20

// @f4 0x142ab7a30
namespace f4m_142ab7a30 {
extern float DAT_1437b46c8;
extern float DAT_145ad731c;

// Derives one global setting from another at startup.
void FUN_142ab7a30()
{
    DAT_145ad731c = 1.0f / DAT_1437b46c8;
}
}   // namespace f4m_142ab7a30

// @f4 0x142ab7a50
namespace f4m_142ab7a50 {
extern float DAT_145ad7314;
extern float DAT_145ad7318;

void FUN_142ab7a50()
{
    DAT_145ad7318 = DAT_145ad7314;
}
}   // namespace f4m_142ab7a50

// @f4 0x142ab7a70
namespace f4m_142ab7a70 {
extern float DAT_145ad7308;
extern float DAT_145ad730c;

void FUN_142ab7a70()
{
    DAT_145ad730c = DAT_145ad7308;
}
}   // namespace f4m_142ab7a70

// @f4 0x142ab7a90
namespace f4m_142ab7a90 {
extern float DAT_145ad7308;
extern float DAT_145ad7310;

void FUN_142ab7a90()
{
    DAT_145ad7310 = DAT_145ad7308;
}
}   // namespace f4m_142ab7a90

// @f4 0x142ab7ab0
namespace f4m_142ab7ab0 {
struct GlobalObject;
extern GlobalObject DAT_145ad7350;
void FUN_140fff5a0(GlobalObject* object);
void FUN_142be9f20();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142ab7ab0()
{
    FUN_140fff5a0(&DAT_145ad7350);
    return FUN_142936bcc(FUN_142be9f20);
}
}   // namespace f4m_142ab7ab0

// @f4 0x142ab7ad0
namespace f4m_142ab7ad0 {
struct GlobalObject;
extern GlobalObject DAT_145ad7340;
void FUN_140fff690(GlobalObject* object);
void FUN_142be9f30();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142ab7ad0()
{
    FUN_140fff690(&DAT_145ad7340);
    return FUN_142936bcc(FUN_142be9f30);
}
}   // namespace f4m_142ab7ad0

// @f4 0x142ab7af0
namespace f4m_142ab7af0 {
struct GlobalObject;
extern GlobalObject DAT_145ad7338;
void FUN_140fff780(GlobalObject* object);
void FUN_142be9f40();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142ab7af0()
{
    FUN_140fff780(&DAT_145ad7338);
    return FUN_142936bcc(FUN_142be9f40);
}
}   // namespace f4m_142ab7af0

// @f4 0x142ab7b10
namespace f4m_142ab7b10 {
struct GlobalObject;
extern GlobalObject DAT_145ad7348;
void FUN_140fff870(GlobalObject* object);
void FUN_142be9f50();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142ab7b10()
{
    FUN_140fff870(&DAT_145ad7348);
    return FUN_142936bcc(FUN_142be9f50);
}
}   // namespace f4m_142ab7b10

// @f4 0x142ab7b30
namespace f4m_142ab7b30 {
extern unsigned short DAT_145ad7324;
unsigned short FUN_14108a550(const char*);

void FUN_142ab7b30()
{
    DAT_145ad7324 = FUN_14108a550("Combat Area Shape");
}
}   // namespace f4m_142ab7b30

// @f4 0x142ab7b50
namespace f4m_142ab7b50 {
extern float DAT_145ad731c;
extern float DAT_145ad7370;
extern float DAT_145ad7374;
extern float DAT_145ad7378;

void FUN_142ab7b50()
{
	DAT_145ad7370 = DAT_145ad731c;
	DAT_145ad7374 = DAT_145ad731c;
	DAT_145ad7378 = DAT_145ad731c;
}
}   // namespace f4m_142ab7b50

// @f4 0x142ab7b80
namespace f4m_142ab7b80 {
extern float DAT_1437b46c8;
extern float DAT_145ad7360;
extern float DAT_145ad7364;
extern float DAT_145ad7368;

void FUN_142ab7b80()
{
	DAT_145ad7360 = DAT_1437b46c8;
	DAT_145ad7364 = DAT_1437b46c8;
	DAT_145ad7368 = DAT_1437b46c8;
}
}   // namespace f4m_142ab7b80

// @f4 0x142ab7bb0
namespace f4m_142ab7bb0 {
extern unsigned char DAT_1438cd038[];
void FUN_142be9f60();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab7bb0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be9f60);
}
}   // namespace f4m_142ab7bb0

// @f4 0x142ab7be0
namespace f4m_142ab7be0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab7be0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab7be0

// @f4 0x142ab7bf0
namespace f4m_142ab7bf0 {
void FUN_142936bcc(void (*)());
void FUN_142be9fc0();

void FUN_142ab7bf0()
{
    FUN_142936bcc(FUN_142be9fc0);
}
}   // namespace f4m_142ab7bf0

// @f4 0x142ab7c00
namespace f4m_142ab7c00 {
void FUN_142936bcc(void (*)());
void FUN_142be9fd0();

void FUN_142ab7c00()
{
    FUN_142936bcc(FUN_142be9fd0);
}
}   // namespace f4m_142ab7c00

// @f4 0x142ab7c10
namespace f4m_142ab7c10 {
void FUN_142936bcc(void (*)());
void FUN_142be9fe0();

void FUN_142ab7c10()
{
    FUN_142936bcc(FUN_142be9fe0);
}
}   // namespace f4m_142ab7c10

// @f4 0x142ab7c20
namespace f4m_142ab7c20 {
extern float DAT_145ad73b0;
extern float DAT_145ad73bc;

// Derives one global setting from another at startup.
void FUN_142ab7c20()
{
    DAT_145ad73bc = DAT_145ad73b0 * 15.0f;
}
}   // namespace f4m_142ab7c20

// @f4 0x142ab7c40
namespace f4m_142ab7c40 {
extern float DAT_1437b5044;
extern float DAT_145ad73b0;

void FUN_142ab7c40()
{
    DAT_145ad73b0 = DAT_1437b5044;
}
}   // namespace f4m_142ab7c40

// @f4 0x142ab7c60
namespace f4m_142ab7c60 {
extern unsigned char DAT_145ad73c8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab7c60()
{
	FUN_1414a5bf0(DAT_145ad73c8, 0);
}
}   // namespace f4m_142ab7c60

// @f4 0x142ab7cd0
namespace f4m_142ab7cd0 {
extern float DAT_1437b5080;
extern float DAT_145ad73c4;

// Derives one global setting from another at startup.
void FUN_142ab7cd0()
{
    DAT_145ad73c4 = 1.0f / DAT_1437b5080;
}
}   // namespace f4m_142ab7cd0

// @f4 0x142ab7cf0
namespace f4m_142ab7cf0 {
extern float DAT_145ad73bc;
extern float DAT_145ad73c0;

void FUN_142ab7cf0()
{
    DAT_145ad73c0 = DAT_145ad73bc;
}
}   // namespace f4m_142ab7cf0

// @f4 0x142ab7d10
namespace f4m_142ab7d10 {
extern float DAT_145ad73b0;
extern float DAT_145ad73b4;

void FUN_142ab7d10()
{
    DAT_145ad73b4 = DAT_145ad73b0;
}
}   // namespace f4m_142ab7d10

// @f4 0x142ab7d30
namespace f4m_142ab7d30 {
extern float DAT_145ad73b0;
extern float DAT_145ad73b8;

void FUN_142ab7d30()
{
    DAT_145ad73b8 = DAT_145ad73b0;
}
}   // namespace f4m_142ab7d30

// @f4 0x142ab7d50
namespace f4m_142ab7d50 {
extern float DAT_145ad73c4;
extern float DAT_145ad73e0;
extern float DAT_145ad73e4;
extern float DAT_145ad73e8;

void FUN_142ab7d50()
{
	DAT_145ad73e0 = DAT_145ad73c4;
	DAT_145ad73e4 = DAT_145ad73c4;
	DAT_145ad73e8 = DAT_145ad73c4;
}
}   // namespace f4m_142ab7d50

// @f4 0x142ab7d80
namespace f4m_142ab7d80 {
extern float DAT_1437b5080;
extern float DAT_145ad73d0;
extern float DAT_145ad73d4;
extern float DAT_145ad73d8;

void FUN_142ab7d80()
{
	DAT_145ad73d0 = DAT_1437b5080;
	DAT_145ad73d4 = DAT_1437b5080;
	DAT_145ad73d8 = DAT_1437b5080;
}
}   // namespace f4m_142ab7d80

// @f4 0x142ab7db0
namespace f4m_142ab7db0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bea030();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab7db0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bea030);
}
}   // namespace f4m_142ab7db0

// @f4 0x142ab7de0
namespace f4m_142ab7de0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab7de0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab7de0

// @f4 0x142ab7df0
namespace f4m_142ab7df0 {
void FUN_142936bcc(void (*)());
void FUN_142bea090();

void FUN_142ab7df0()
{
    FUN_142936bcc(FUN_142bea090);
}
}   // namespace f4m_142ab7df0

// @f4 0x142ab7e00
namespace f4m_142ab7e00 {
void FUN_142936bcc(void (*)());
void FUN_142bea0a0();

void FUN_142ab7e00()
{
    FUN_142936bcc(FUN_142bea0a0);
}
}   // namespace f4m_142ab7e00

// @f4 0x142ab7e10
namespace f4m_142ab7e10 {
void FUN_142936bcc(void (*)());
void FUN_142bea0b0();

void FUN_142ab7e10()
{
    FUN_142936bcc(FUN_142bea0b0);
}
}   // namespace f4m_142ab7e10

// @f4 0x142ab7e20
namespace f4m_142ab7e20 {
void FUN_142936bcc(void (*)());
void FUN_142bea0c0();

void FUN_142ab7e20()
{
    FUN_142936bcc(FUN_142bea0c0);
}
}   // namespace f4m_142ab7e20

// @f4 0x142ab7e30
namespace f4m_142ab7e30 {
extern char DAT_142d5ada8;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad7480;
extern char DAT_142d5ad68;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141001360(KeyObject* object, const char* name);
void* FUN_14088d9d0();
void FUN_141001b70(void* manager, KeyObject* key);
void FUN_142bea0d0();
int FUN_142936bcc(void (*callback)());

// Registers one static key object and returns the registrar's result.
int FUN_142ab7e30() {
    FUN_141001360(&DAT_145ad7480, &DAT_142d5ada8);
    DAT_145ad7480.vtable = &DAT_142d5ad68;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    void* manager = FUN_14088d9d0();
    FUN_141001b70(manager, &DAT_145ad7480);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142bea0d0);
}
}   // namespace f4m_142ab7e30

// @f4 0x142ab7eb0
namespace f4m_142ab7eb0 {
extern float DAT_145ad7400;
extern float DAT_145ad740c;

// Derives one global setting from another at startup.
void FUN_142ab7eb0()
{
    DAT_145ad740c = DAT_145ad7400 * 15.0f;
}
}   // namespace f4m_142ab7eb0

// @f4 0x142ab7ed0
namespace f4m_142ab7ed0 {
extern float DAT_145ad7400;
extern float DAT_145ad7490;

// Derives one global setting from another at startup.
void FUN_142ab7ed0()
{
    DAT_145ad7490 = DAT_145ad7400 * 180.0f;
}
}   // namespace f4m_142ab7ed0

// @f4 0x142ab7ef0
namespace f4m_142ab7ef0 {
extern float DAT_1437b50ac;
extern float DAT_145ad7400;

void FUN_142ab7ef0()
{
    DAT_145ad7400 = DAT_1437b50ac;
}
}   // namespace f4m_142ab7ef0

// @f4 0x142ab7f10
namespace f4m_142ab7f10 {
extern float DAT_145ad7400;
extern float DAT_145ad7498;

// Derives one global setting from another at startup.
void FUN_142ab7f10()
{
    DAT_145ad7498 = DAT_145ad7400 * 30.0f;
}
}   // namespace f4m_142ab7f10

// @f4 0x142ab7f30
namespace f4m_142ab7f30 {
extern float DAT_145ad7400;
extern float DAT_145ad7494;

// Derives one global setting from another at startup.
void FUN_142ab7f30()
{
    DAT_145ad7494 = DAT_145ad7400 * 90.0f;
}
}   // namespace f4m_142ab7f30

// @f4 0x142ab7f50
namespace f4m_142ab7f50 {
extern unsigned char DAT_145ad7418[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab7f50()
{
	FUN_1414a5bf0(DAT_145ad7418, 0);
}
}   // namespace f4m_142ab7f50

// @f4 0x142ab7f60
namespace f4m_142ab7f60 {
struct StaticSlot {
    void* vtable;
};

int FUN_14101e2d0();
void FUN_141017ca0(StaticSlot* slot, int value);
void FUN_141017be0(StaticSlot* slot, int value);
void FUN_141017480(StaticSlot* slot);
int FUN_142936bcc(void (*callback)());
void FUN_142bea0e0();

extern StaticSlot DAT_145ad7450;
extern StaticSlot DAT_145ad7458;
extern StaticSlot DAT_145ad7460;
extern StaticSlot DAT_145ad7468;
extern StaticSlot DAT_145ad7470;
extern StaticSlot DAT_145ad7478;
extern char DAT_142d5ac60;
extern char DAT_142d5ac80;
extern char DAT_142d5ac98;
extern char DAT_142d5acb8;
extern char DAT_142d5acd8;
extern char DAT_142d5acf8;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void FUN_142ab7f60() {
    FUN_141017ca0(&DAT_145ad7450, FUN_14101e2d0());
    FUN_141017be0(&DAT_145ad7458, FUN_14101e2d0());
    FUN_141017480(&DAT_145ad7460);
    DAT_145ad7450.vtable = &DAT_142d5ac60;
    DAT_145ad7458.vtable = &DAT_142d5ac80;
    DAT_145ad7460.vtable = &DAT_142d5ac98;
    DAT_145ad7468.vtable = &DAT_142d5acb8;
    DAT_145ad7470.vtable = &DAT_142d5acd8;
    DAT_145ad7478.vtable = &DAT_142d5acf8;
    FUN_142936bcc(FUN_142bea0e0);
}
}   // namespace f4m_142ab7f60
