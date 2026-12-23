// src/f4staging/f4blk_1429b0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429bd0f0
namespace f4m_1429bd0f0 {
extern "C" float DAT_1458df638;
extern "C" float DAT_1458e0a10;
extern "C" float DAT_1458e0a14;
extern "C" float DAT_1458e0a18;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429bd0f0()
{
    float v = DAT_1458df638;
    DAT_1458e0a10 = v;
    DAT_1458e0a14 = v;
    DAT_1458e0a18 = v;
}
}   // namespace f4m_1429bd0f0

// @f4 0x1429bd120
namespace f4m_1429bd120 {
extern "C" float DAT_1436dba9c;
extern "C" float DAT_1458e0a00;
extern "C" float DAT_1458e0a04;
extern "C" float DAT_1458e0a08;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429bd120()
{
    float v = DAT_1436dba9c;
    DAT_1458e0a00 = v;
    DAT_1458e0a04 = v;
    DAT_1458e0a08 = v;
}
}   // namespace f4m_1429bd120

// @f4 0x1429bd150
namespace f4m_1429bd150 {
extern uint8_t DAT_142b60b80;
void* FUN_142936bcc(void*);

void* FUN_1429bd150(void) {
    return FUN_142936bcc(&DAT_142b60b80);
}
}   // namespace f4m_1429bd150

// @f4 0x1429bd160
namespace f4m_1429bd160 {
extern uint8_t DAT_142b60b90;
void* FUN_142936bcc(void*);

void* FUN_1429bd160(void) {
    return FUN_142936bcc(&DAT_142b60b90);
}
}   // namespace f4m_1429bd160

// @f4 0x1429bd170
namespace f4m_1429bd170 {
extern uint8_t DAT_142b60ba0;
void* FUN_142936bcc(void*);

void* FUN_1429bd170(void) {
    return FUN_142936bcc(&DAT_142b60ba0);
}
}   // namespace f4m_1429bd170

// @f4 0x1429bd180
namespace f4m_1429bd180 {
extern unsigned char DAT_1458e1040[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429bd180()
{
	FUN_1414a5bf0(DAT_1458e1040, 0);
}
}   // namespace f4m_1429bd180

// @f4 0x1429bd190
namespace f4m_1429bd190 {
extern float DAT_1458e104c;
extern float DAT_142c4b1a0;
extern float DAT_1458e1050;

void FUN_1429bd190()
{
	DAT_1458e1050 = DAT_142c4b1a0 * DAT_1458e104c;
}
}   // namespace f4m_1429bd190

// @f4 0x1429bd1b0
namespace f4m_1429bd1b0 {
extern float DAT_1436ddda4;
extern float DAT_142c66c20;
extern float DAT_1458e1060;

void FUN_1429bd1b0()
{
	DAT_1458e1060 = DAT_142c66c20 * DAT_1436ddda4;
}
}   // namespace f4m_1429bd1b0

// @f4 0x1429bd1d0
namespace f4m_1429bd1d0 {
extern float DAT_1436ddda4;
extern float DAT_142c66c1c;
extern float DAT_1458e1054;

void FUN_1429bd1d0()
{
	DAT_1458e1054 = DAT_142c66c1c * DAT_1436ddda4;
}
}   // namespace f4m_1429bd1d0

// @f4 0x1429bd1f0
namespace f4m_1429bd1f0 {
extern float DAT_1436ddda4;
extern float DAT_142c54428;
extern float DAT_1458e104c;

void FUN_1429bd1f0()
{
	DAT_1458e104c = DAT_142c54428 * DAT_1436ddda4;
}
}   // namespace f4m_1429bd1f0

// @f4 0x1429bd210
namespace f4m_1429bd210 {
extern float DAT_1458e104c;
extern float DAT_142c56178;
extern float DAT_1458e1058;

void FUN_1429bd210()
{
	DAT_1458e1058 = DAT_142c56178 * DAT_1458e104c;
}
}   // namespace f4m_1429bd210

// @f4 0x1429bd230
namespace f4m_1429bd230 {
extern float DAT_1458e104c;
extern float DAT_1458e105c;

void FUN_1429bd230()
{
    DAT_1458e105c = DAT_1458e104c;
}
}   // namespace f4m_1429bd230

// @f4 0x1429bd250
namespace f4m_1429bd250 {
extern float DAT_1436ddda4;
extern float DAT_1458e1048;

float FUN_1429bd250()
{
    DAT_1458e1048 = 1.0f / DAT_1436ddda4;
    return 1.0f / DAT_1436ddda4;
}
}   // namespace f4m_1429bd250

// @f4 0x1429bd270
namespace f4m_1429bd270 {
extern "C" float DAT_1458e1048;
extern "C" float DAT_1458e1080;
extern "C" float DAT_1458e1084;
extern "C" float DAT_1458e1088;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429bd270()
{
    float v = DAT_1458e1048;
    DAT_1458e1080 = v;
    DAT_1458e1084 = v;
    DAT_1458e1088 = v;
}
}   // namespace f4m_1429bd270

// @f4 0x1429bd2a0
namespace f4m_1429bd2a0 {
extern "C" float DAT_1436ddda4;
extern "C" float DAT_1458e1070;
extern "C" float DAT_1458e1074;
extern "C" float DAT_1458e1078;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429bd2a0()
{
    float v = DAT_1436ddda4;
    DAT_1458e1070 = v;
    DAT_1458e1074 = v;
    DAT_1458e1078 = v;
}
}   // namespace f4m_1429bd2a0

// @f4 0x1429bd2d0
namespace f4m_1429bd2d0 {
extern uint8_t DAT_142b60bb0;
void* FUN_142936bcc(void*);

void* FUN_1429bd2d0(void) {
    return FUN_142936bcc(&DAT_142b60bb0);
}
}   // namespace f4m_1429bd2d0

// @f4 0x1429bd2e0
namespace f4m_1429bd2e0 {
extern uint8_t DAT_142b60bc0;
void* FUN_142936bcc(void*);

void* FUN_1429bd2e0(void) {
    return FUN_142936bcc(&DAT_142b60bc0);
}
}   // namespace f4m_1429bd2e0

// @f4 0x1429bd2f0
namespace f4m_1429bd2f0 {
extern unsigned char DAT_1458e1090[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429bd2f0()
{
	FUN_1414a5bf0(DAT_1458e1090, 0);
}
}   // namespace f4m_1429bd2f0

// @f4 0x1429bd300
namespace f4m_1429bd300 {
extern float DAT_1436dddac;
extern float DAT_1458e1098;

float FUN_1429bd300()
{
    DAT_1458e1098 = 1.0f / DAT_1436dddac;
    return 1.0f / DAT_1436dddac;
}
}   // namespace f4m_1429bd300

// @f4 0x1429bd320
namespace f4m_1429bd320 {
extern "C" float DAT_1458e1098;
extern "C" float DAT_1458e10b0;
extern "C" float DAT_1458e10b4;
extern "C" float DAT_1458e10b8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429bd320()
{
    float v = DAT_1458e1098;
    DAT_1458e10b0 = v;
    DAT_1458e10b4 = v;
    DAT_1458e10b8 = v;
}
}   // namespace f4m_1429bd320

// @f4 0x1429bd350
namespace f4m_1429bd350 {
extern "C" float DAT_1436dddac;
extern "C" float DAT_1458e10a0;
extern "C" float DAT_1458e10a4;
extern "C" float DAT_1458e10a8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429bd350()
{
    float v = DAT_1436dddac;
    DAT_1458e10a0 = v;
    DAT_1458e10a4 = v;
    DAT_1458e10a8 = v;
}
}   // namespace f4m_1429bd350

// @f4 0x1429bd380
namespace f4m_1429bd380 {
extern uint8_t DAT_142b60bd0;
void* FUN_142936bcc(void*);

void* FUN_1429bd380(void) {
    return FUN_142936bcc(&DAT_142b60bd0);
}
}   // namespace f4m_1429bd380

// @f4 0x1429bd390
namespace f4m_1429bd390 {
extern uint8_t DAT_142b60be0;
void* FUN_142936bcc(void*);

void* FUN_1429bd390(void) {
    return FUN_142936bcc(&DAT_142b60be0);
}
}   // namespace f4m_1429bd390

// @f4 0x1429bd3a0
namespace f4m_1429bd3a0 {
void DAT_142b60bf0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_1429bd3a0()
{
    return FUN_142936bcc(DAT_142b60bf0);
}
}   // namespace f4m_1429bd3a0

// @f4 0x1429bd3b0
namespace f4m_1429bd3b0 {
extern unsigned char DAT_1458e10c0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429bd3b0()
{
	FUN_1414a5bf0(DAT_1458e10c0, 0);
}
}   // namespace f4m_1429bd3b0

// @f4 0x1429bd3c0
namespace f4m_1429bd3c0 {
extern unsigned char DAT_1458e1118[];
extern unsigned char DAT_1458e1128[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b60c00();

void FUN_1429bd3c0()
{
    FUN_141b10fd0(DAT_1458e1118);
    FUN_141b10d00(DAT_1458e1128);
    FUN_142936bcc(FUN_142b60c00);
}
}   // namespace f4m_1429bd3c0

// @f4 0x1429bd3f0
namespace f4m_1429bd3f0 {
extern unsigned char DAT_1458e10e8[];
extern unsigned char DAT_1458e10f8[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b60c60();

void FUN_1429bd3f0()
{
    FUN_141b10fd0(DAT_1458e10e8);
    FUN_141b10d00(DAT_1458e10f8);
    FUN_142936bcc(FUN_142b60c60);
}
}   // namespace f4m_1429bd3f0

// @f4 0x1429bd420
namespace f4m_1429bd420 {
extern float DAT_1458e10cc;
extern float DAT_142c4b1a0;
extern float DAT_1458e10d0;

void FUN_1429bd420()
{
	DAT_1458e10d0 = DAT_142c4b1a0 * DAT_1458e10cc;
}
}   // namespace f4m_1429bd420

// @f4 0x1429bd440
namespace f4m_1429bd440 {
extern float DAT_1436ddf88;
extern float DAT_142c66c20;
extern float DAT_1458e10e0;

void FUN_1429bd440()
{
	DAT_1458e10e0 = DAT_142c66c20 * DAT_1436ddf88;
}
}   // namespace f4m_1429bd440

// @f4 0x1429bd460
namespace f4m_1429bd460 {
extern float DAT_1436ddf88;
extern float DAT_142c66c1c;
extern float DAT_1458e10d4;

void FUN_1429bd460()
{
	DAT_1458e10d4 = DAT_142c66c1c * DAT_1436ddf88;
}
}   // namespace f4m_1429bd460

// @f4 0x1429bd480
namespace f4m_1429bd480 {
extern float DAT_1436ddf88;
extern float DAT_142c54428;
extern float DAT_1458e10cc;

void FUN_1429bd480()
{
	DAT_1458e10cc = DAT_142c54428 * DAT_1436ddf88;
}
}   // namespace f4m_1429bd480

// @f4 0x1429bd4a0
namespace f4m_1429bd4a0 {
extern float DAT_1458e10cc;
extern float DAT_142c56178;
extern float DAT_1458e10d8;

void FUN_1429bd4a0()
{
	DAT_1458e10d8 = DAT_142c56178 * DAT_1458e10cc;
}
}   // namespace f4m_1429bd4a0

// @f4 0x1429bd4c0
namespace f4m_1429bd4c0 {
extern float DAT_1458e10cc;
extern float DAT_1458e10dc;

void FUN_1429bd4c0()
{
    DAT_1458e10dc = DAT_1458e10cc;
}
}   // namespace f4m_1429bd4c0

// @f4 0x1429bd4e0
namespace f4m_1429bd4e0 {
extern unsigned char DAT_1458e1100[];
extern unsigned char DAT_1458e1110[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b60c70();

void FUN_1429bd4e0()
{
    FUN_141b10fd0(DAT_1458e1100);
    FUN_141b10d00(DAT_1458e1110);
    FUN_142936bcc(FUN_142b60c70);
}
}   // namespace f4m_1429bd4e0

// @f4 0x1429bd510
namespace f4m_1429bd510 {
extern float DAT_1436ddf88;
extern float DAT_1458e10c8;

float FUN_1429bd510()
{
    DAT_1458e10c8 = 1.0f / DAT_1436ddf88;
    return 1.0f / DAT_1436ddf88;
}
}   // namespace f4m_1429bd510

// @f4 0x1429bd530
namespace f4m_1429bd530 {
extern "C" float DAT_1458e10c8;
extern "C" float DAT_1458e1140;
extern "C" float DAT_1458e1144;
extern "C" float DAT_1458e1148;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429bd530()
{
    float v = DAT_1458e10c8;
    DAT_1458e1140 = v;
    DAT_1458e1144 = v;
    DAT_1458e1148 = v;
}
}   // namespace f4m_1429bd530

// @f4 0x1429bd560
namespace f4m_1429bd560 {
extern "C" float DAT_1436ddf88;
extern "C" float DAT_1458e1130;
extern "C" float DAT_1458e1134;
extern "C" float DAT_1458e1138;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429bd560()
{
    float v = DAT_1436ddf88;
    DAT_1458e1130 = v;
    DAT_1458e1134 = v;
    DAT_1458e1138 = v;
}
}   // namespace f4m_1429bd560

// @f4 0x1429bd590
namespace f4m_1429bd590 {
extern uint8_t DAT_142b60cd0;
void* FUN_142936bcc(void*);

void* FUN_1429bd590(void) {
    return FUN_142936bcc(&DAT_142b60cd0);
}
}   // namespace f4m_1429bd590

// @f4 0x1429bd5a0
namespace f4m_1429bd5a0 {
extern uint8_t DAT_142b60ce0;
void* FUN_142936bcc(void*);

void* FUN_1429bd5a0(void) {
    return FUN_142936bcc(&DAT_142b60ce0);
}
}   // namespace f4m_1429bd5a0

// @f4 0x1429bd5b0
namespace f4m_1429bd5b0 {
extern "C" {
void FUN_141ba6400(void* a, const char* name, void* c);
extern uint8_t DAT_1458e1168;
extern uint8_t DAT_146099ff8;
}

// src: string DebrisNode; registers this Gamebryo type.
void RegisterType_DebrisNode()
{
    FUN_141ba6400(&DAT_1458e1168, "DebrisNode", &DAT_146099ff8);
}
}   // namespace f4m_1429bd5b0

// @f4 0x1429bd5d0
namespace f4m_1429bd5d0 {
extern uint8_t DAT_142b60cf0;
void* FUN_142936bcc(void*);

void* FUN_1429bd5d0(void) {
    return FUN_142936bcc(&DAT_142b60cf0);
}
}   // namespace f4m_1429bd5d0

// @f4 0x1429bd5e0
namespace f4m_1429bd5e0 {
extern uint8_t DAT_142b60d00;
void* FUN_142936bcc(void*);

void* FUN_1429bd5e0(void) {
    return FUN_142936bcc(&DAT_142b60d00);
}
}   // namespace f4m_1429bd5e0

// @f4 0x1429bd5f0
namespace f4m_1429bd5f0 {
extern uint8_t DAT_142b60d10;
void* FUN_142936bcc(void*);

void* FUN_1429bd5f0(void) {
    return FUN_142936bcc(&DAT_142b60d10);
}
}   // namespace f4m_1429bd5f0

// @f4 0x1429bd600
namespace f4m_1429bd600 {
extern uint8_t DAT_142b60d20;
void* FUN_142936bcc(void*);

void* FUN_1429bd600(void) {
    return FUN_142936bcc(&DAT_142b60d20);
}
}   // namespace f4m_1429bd600

// @f4 0x1429bd610
namespace f4m_1429bd610 {
extern unsigned char DAT_1458e1180[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429bd610()
{
	FUN_1414a5bf0(DAT_1458e1180, 0);
}
}   // namespace f4m_1429bd610

// @f4 0x1429bd6e0
namespace f4m_1429bd6e0 {
extern float DAT_1458e118c;
extern float DAT_142c4b1a0;
extern float DAT_1458e1190;

void FUN_1429bd6e0()
{
	DAT_1458e1190 = DAT_142c4b1a0 * DAT_1458e118c;
}
}   // namespace f4m_1429bd6e0

// @f4 0x1429bd700
namespace f4m_1429bd700 {
extern float DAT_1436de284;
extern float DAT_142c66c20;
extern float DAT_1458e11a0;

void FUN_1429bd700()
{
	DAT_1458e11a0 = DAT_142c66c20 * DAT_1436de284;
}
}   // namespace f4m_1429bd700

// @f4 0x1429bd720
namespace f4m_1429bd720 {
extern float DAT_1436de284;
extern float DAT_142c66c1c;
extern float DAT_1458e1194;

void FUN_1429bd720()
{
	DAT_1458e1194 = DAT_142c66c1c * DAT_1436de284;
}
}   // namespace f4m_1429bd720

// @f4 0x1429bd740
namespace f4m_1429bd740 {
extern float DAT_1436de284;
extern float DAT_142c54428;
extern float DAT_1458e118c;

void FUN_1429bd740()
{
	DAT_1458e118c = DAT_142c54428 * DAT_1436de284;
}
}   // namespace f4m_1429bd740

// @f4 0x1429bd760
namespace f4m_1429bd760 {
extern float DAT_1458e118c;
extern float DAT_142c56178;
extern float DAT_1458e1198;

void FUN_1429bd760()
{
	DAT_1458e1198 = DAT_142c56178 * DAT_1458e118c;
}
}   // namespace f4m_1429bd760

// @f4 0x1429bd780
namespace f4m_1429bd780 {
extern float DAT_1458e118c;
extern float DAT_1458e119c;

void FUN_1429bd780()
{
    DAT_1458e119c = DAT_1458e118c;
}
}   // namespace f4m_1429bd780

// @f4 0x1429bd7a0
namespace f4m_1429bd7a0 {
extern float DAT_1436de284;
extern float DAT_1458e1188;

float FUN_1429bd7a0()
{
    DAT_1458e1188 = 1.0f / DAT_1436de284;
    return 1.0f / DAT_1436de284;
}
}   // namespace f4m_1429bd7a0

// @f4 0x1429bd7c0
namespace f4m_1429bd7c0 {
extern "C" float DAT_1458e1188;
extern "C" float DAT_1458e11c0;
extern "C" float DAT_1458e11c4;
extern "C" float DAT_1458e11c8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429bd7c0()
{
    float v = DAT_1458e1188;
    DAT_1458e11c0 = v;
    DAT_1458e11c4 = v;
    DAT_1458e11c8 = v;
}
}   // namespace f4m_1429bd7c0

// @f4 0x1429bd7f0
namespace f4m_1429bd7f0 {
extern "C" float DAT_1436de284;
extern "C" float DAT_1458e11b0;
extern "C" float DAT_1458e11b4;
extern "C" float DAT_1458e11b8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429bd7f0()
{
    float v = DAT_1436de284;
    DAT_1458e11b0 = v;
    DAT_1458e11b4 = v;
    DAT_1458e11b8 = v;
}
}   // namespace f4m_1429bd7f0

// @f4 0x1429bd820
namespace f4m_1429bd820 {
extern unsigned char DAT_1438cd038[];
void FUN_142b60db0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429bd820() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b60db0);
}
}   // namespace f4m_1429bd820

// @f4 0x1429bd850
namespace f4m_1429bd850 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429bd850(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429bd850

// @f4 0x1429bd860
namespace f4m_1429bd860 {
extern uint8_t DAT_142b60e10;
void* FUN_142936bcc(void*);

void* FUN_1429bd860(void) {
    return FUN_142936bcc(&DAT_142b60e10);
}
}   // namespace f4m_1429bd860

// @f4 0x1429bd870
namespace f4m_1429bd870 {
extern uint8_t DAT_142b60e20;
void* FUN_142936bcc(void*);

void* FUN_1429bd870(void) {
    return FUN_142936bcc(&DAT_142b60e20);
}
}   // namespace f4m_1429bd870

// @f4 0x1429bd880
namespace f4m_1429bd880 {
extern uint8_t DAT_142b60e30;
void* FUN_142936bcc(void*);

void* FUN_1429bd880(void) {
    return FUN_142936bcc(&DAT_142b60e30);
}
}   // namespace f4m_1429bd880

// @f4 0x1429bd890
namespace f4m_1429bd890 {
extern uint8_t DAT_142b60e40;
void* FUN_142936bcc(void*);

void* FUN_1429bd890(void) {
    return FUN_142936bcc(&DAT_142b60e40);
}
}   // namespace f4m_1429bd890

// @f4 0x1429bd8a0
namespace f4m_1429bd8a0 {
extern uint8_t DAT_142b60e50;
void* FUN_142936bcc(void*);

void* FUN_1429bd8a0(void) {
    return FUN_142936bcc(&DAT_142b60e50);
}
}   // namespace f4m_1429bd8a0

// @f4 0x1429bd8b0
namespace f4m_1429bd8b0 {
extern uint8_t DAT_142b60e60;
void* FUN_142936bcc(void*);

void* FUN_1429bd8b0(void) {
    return FUN_142936bcc(&DAT_142b60e60);
}
}   // namespace f4m_1429bd8b0

// @f4 0x1429bd8c0
namespace f4m_1429bd8c0 {
extern float DAT_1458e120c;
extern float DAT_142c494e8;
extern float DAT_1458e1218;

void FUN_1429bd8c0()
{
	DAT_1458e1218 = DAT_142c494e8 * DAT_1458e120c;
}
}   // namespace f4m_1429bd8c0

// @f4 0x1429bd8e0
namespace f4m_1429bd8e0 {
extern float DAT_1436de308;
extern float DAT_1458e120c;

void FUN_1429bd8e0()
{
    DAT_1458e120c = DAT_1436de308;
}
}   // namespace f4m_1429bd8e0

// @f4 0x1429bd900
namespace f4m_1429bd900 {
extern unsigned char DAT_1458e11e8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429bd900()
{
	FUN_1414a5bf0(DAT_1458e11e8, 0);
}
}   // namespace f4m_1429bd900

// @f4 0x1429bd970
namespace f4m_1429bd970 {
extern float DAT_1458e11f8;
extern float DAT_1458e1220;

void FUN_1429bd970()
{
    DAT_1458e1220 = DAT_1458e11f8;
}
}   // namespace f4m_1429bd970

// @f4 0x1429bd990
namespace f4m_1429bd990 {
extern unsigned char DAT_1458e1280[];
extern unsigned char DAT_1458e1290[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b60ec0();

void FUN_1429bd990()
{
    FUN_141b10fd0(DAT_1458e1280);
    FUN_141b10d00(DAT_1458e1290);
    FUN_142936bcc(FUN_142b60ec0);
}
}   // namespace f4m_1429bd990

// @f4 0x1429bd9c0
namespace f4m_1429bd9c0 {
extern unsigned char DAT_1458e1298[];
extern unsigned char DAT_142b60f20[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void FUN_142936bcc(void (*)());

void FUN_1429bd9c0()
{
    InitializeCriticalSection(&DAT_1458e1298);
    FUN_142936bcc((void (*)())&DAT_142b60f20);
}
}   // namespace f4m_1429bd9c0

// @f4 0x1429bd9f0
namespace f4m_1429bd9f0 {
extern unsigned char DAT_1458e1250[];
extern unsigned char DAT_1458e1260[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b60f30();

void FUN_1429bd9f0()
{
    FUN_141b10fd0(DAT_1458e1250);
    FUN_141b10d00(DAT_1458e1260);
    FUN_142936bcc(FUN_142b60f30);
}
}   // namespace f4m_1429bd9f0

// @f4 0x1429bda20
namespace f4m_1429bda20 {
extern float DAT_1458e11f4;
extern float DAT_142c4b1a0;
extern float DAT_1458e11f8;

void FUN_1429bda20()
{
	DAT_1458e11f8 = DAT_142c4b1a0 * DAT_1458e11f4;
}
}   // namespace f4m_1429bda20

// @f4 0x1429bda40
namespace f4m_1429bda40 {
extern float DAT_1436de324;
extern float DAT_142c66c20;
extern float DAT_1458e1208;

void FUN_1429bda40()
{
	DAT_1458e1208 = DAT_142c66c20 * DAT_1436de324;
}
}   // namespace f4m_1429bda40

// @f4 0x1429bda60
namespace f4m_1429bda60 {
extern float DAT_1436de324;
extern float DAT_142c66c1c;
extern float DAT_1458e11fc;

void FUN_1429bda60()
{
	DAT_1458e11fc = DAT_142c66c1c * DAT_1436de324;
}
}   // namespace f4m_1429bda60

// @f4 0x1429bda80
namespace f4m_1429bda80 {
extern float DAT_1436de324;
extern float DAT_142c54428;
extern float DAT_1458e11f4;

void FUN_1429bda80()
{
	DAT_1458e11f4 = DAT_142c54428 * DAT_1436de324;
}
}   // namespace f4m_1429bda80

// @f4 0x1429bdaa0
namespace f4m_1429bdaa0 {
extern float DAT_1458e11f4;
extern float DAT_142c56178;
extern float DAT_1458e1200;

void FUN_1429bdaa0()
{
	DAT_1458e1200 = DAT_142c56178 * DAT_1458e11f4;
}
}   // namespace f4m_1429bdaa0

// @f4 0x1429bdac0
namespace f4m_1429bdac0 {
extern float DAT_1458e11f4;
extern float DAT_1458e1204;

void FUN_1429bdac0()
{
    DAT_1458e1204 = DAT_1458e11f4;
}
}   // namespace f4m_1429bdac0

// @f4 0x1429bdae0
namespace f4m_1429bdae0 {
extern unsigned char DAT_1458e1268[];
extern unsigned char DAT_1458e1278[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b60fa0();

void FUN_1429bdae0()
{
    FUN_141b10fd0(DAT_1458e1268);
    FUN_141b10d00(DAT_1458e1278);
    FUN_142936bcc(FUN_142b60fa0);
}
}   // namespace f4m_1429bdae0

// @f4 0x1429bdb10
namespace f4m_1429bdb10 {
extern const float DAT_142c48d60;
extern float DAT_1436de324;
extern float DAT_1458e11f0;

// Static initializer: derives the scaled value from its base and divisor.
void FUN_1429bdb10()
{
    DAT_1458e11f0 = DAT_142c48d60 / DAT_1436de324;
}
}   // namespace f4m_1429bdb10

// @f4 0x1429bdb30
namespace f4m_1429bdb30 {
extern float DAT_1458e1218;
extern float DAT_1458e121c;

void FUN_1429bdb30()
{
    DAT_1458e121c = DAT_1458e1218;
}
}   // namespace f4m_1429bdb30

// @f4 0x1429bdb50
namespace f4m_1429bdb50 {
extern float DAT_1458e120c;
extern float DAT_1458e1210;

void FUN_1429bdb50()
{
    DAT_1458e1210 = DAT_1458e120c;
}
}   // namespace f4m_1429bdb50

// @f4 0x1429bdb70
namespace f4m_1429bdb70 {
extern float DAT_1458e120c;
extern float DAT_1458e1214;

void FUN_1429bdb70()
{
    DAT_1458e1214 = DAT_1458e120c;
}
}   // namespace f4m_1429bdb70

// @f4 0x1429bdb90
namespace f4m_1429bdb90 {
extern float DAT_1458e11fc;
extern float DAT_1458e1224;

void FUN_1429bdb90()
{
    DAT_1458e1224 = DAT_1458e11fc;
}
}   // namespace f4m_1429bdb90

// @f4 0x1429bdbb0
namespace f4m_1429bdbb0 {
extern float DAT_1458e11f4;
extern float DAT_1458e1228;

void FUN_1429bdbb0()
{
    DAT_1458e1228 = DAT_1458e11f4;
}
}   // namespace f4m_1429bdbb0

// @f4 0x1429bdbd0
namespace f4m_1429bdbd0 {
extern unsigned char DAT_1458e1238[];
extern unsigned char DAT_1458e1248[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b61000();

void FUN_1429bdbd0()
{
    FUN_141b10fd0(DAT_1458e1238);
    FUN_141b10d00(DAT_1458e1248);
    FUN_142936bcc(FUN_142b61000);
}
}   // namespace f4m_1429bdbd0

// @f4 0x1429bdc00
namespace f4m_1429bdc00 {
extern float DAT_1458e1200;
extern float DAT_1458e122c;

void FUN_1429bdc00()
{
    DAT_1458e122c = DAT_1458e1200;
}
}   // namespace f4m_1429bdc00

// @f4 0x1429bdc20
namespace f4m_1429bdc20 {
extern float DAT_1458e1204;
extern float DAT_1458e1230;

void FUN_1429bdc20()
{
    DAT_1458e1230 = DAT_1458e1204;
}
}   // namespace f4m_1429bdc20

// @f4 0x1429bdc40
namespace f4m_1429bdc40 {
extern unsigned char DAT_1458e12c0[];
extern unsigned char DAT_142b61060[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void FUN_142936bcc(void (*)());

void FUN_1429bdc40()
{
    InitializeCriticalSection(&DAT_1458e12c0);
    FUN_142936bcc((void (*)())&DAT_142b61060);
}
}   // namespace f4m_1429bdc40

// @f4 0x1429bdc70
namespace f4m_1429bdc70 {
extern "C" float DAT_1458e11f0;
extern "C" float DAT_1458e1300;
extern "C" float DAT_1458e1304;
extern "C" float DAT_1458e1308;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429bdc70()
{
    float v = DAT_1458e11f0;
    DAT_1458e1300 = v;
    DAT_1458e1304 = v;
    DAT_1458e1308 = v;
}
}   // namespace f4m_1429bdc70

// @f4 0x1429bdca0
namespace f4m_1429bdca0 {
extern "C" float DAT_1436de324;
extern "C" float DAT_1458e12f0;
extern "C" float DAT_1458e12f4;
extern "C" float DAT_1458e12f8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429bdca0()
{
    float v = DAT_1436de324;
    DAT_1458e12f0 = v;
    DAT_1458e12f4 = v;
    DAT_1458e12f8 = v;
}
}   // namespace f4m_1429bdca0

// @f4 0x1429bdcd0
namespace f4m_1429bdcd0 {
extern uint8_t DAT_142b61070;
void* FUN_142936bcc(void*);

void* FUN_1429bdcd0(void) {
    return FUN_142936bcc(&DAT_142b61070);
}
}   // namespace f4m_1429bdcd0

// @f4 0x1429bdce0
namespace f4m_1429bdce0 {
extern uint8_t DAT_142b61080;
void* FUN_142936bcc(void*);

void* FUN_1429bdce0(void) {
    return FUN_142936bcc(&DAT_142b61080);
}
}   // namespace f4m_1429bdce0

// @f4 0x1429bdcf0
namespace f4m_1429bdcf0 {
extern unsigned char DAT_1458e1318[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429bdcf0()
{
	FUN_1414a5bf0(DAT_1458e1318, 0);
}
}   // namespace f4m_1429bdcf0

// @f4 0x1429bdd00
namespace f4m_1429bdd00 {
extern unsigned char DAT_1438cd038[];
void FUN_142b61090();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429bdd00() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b61090);
}
}   // namespace f4m_1429bdd00

// @f4 0x1429bdd30
namespace f4m_1429bdd30 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429bdd30(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429bdd30

// @f4 0x1429bdd40
namespace f4m_1429bdd40 {
extern uint8_t DAT_142b610f0;
void* FUN_142936bcc(void*);

void* FUN_1429bdd40(void) {
    return FUN_142936bcc(&DAT_142b610f0);
}
}   // namespace f4m_1429bdd40

// @f4 0x1429bdd50
namespace f4m_1429bdd50 {
extern uint8_t DAT_142b61100;
void* FUN_142936bcc(void*);

void* FUN_1429bdd50(void) {
    return FUN_142936bcc(&DAT_142b61100);
}
}   // namespace f4m_1429bdd50

// @f4 0x1429bdd60
namespace f4m_1429bdd60 {
extern uint8_t DAT_142b61110;
void* FUN_142936bcc(void*);

void* FUN_1429bdd60(void) {
    return FUN_142936bcc(&DAT_142b61110);
}
}   // namespace f4m_1429bdd60

// @f4 0x1429bdd70
namespace f4m_1429bdd70 {
extern uint8_t DAT_142b61120;
void* FUN_142936bcc(void*);

void* FUN_1429bdd70(void) {
    return FUN_142936bcc(&DAT_142b61120);
}
}   // namespace f4m_1429bdd70

// @f4 0x1429bdd80
namespace f4m_1429bdd80 {
extern uint8_t DAT_142b61130;
void* FUN_142936bcc(void*);

void* FUN_1429bdd80(void) {
    return FUN_142936bcc(&DAT_142b61130);
}
}   // namespace f4m_1429bdd80

// @f4 0x1429bdd90
namespace f4m_1429bdd90 {
extern float DAT_1458e1344;
extern float DAT_142c494e8;
extern float DAT_1458e1350;

void FUN_1429bdd90()
{
	DAT_1458e1350 = DAT_142c494e8 * DAT_1458e1344;
}
}   // namespace f4m_1429bdd90

// @f4 0x1429bddb0
namespace f4m_1429bddb0 {
extern float DAT_1436de3a0;
extern float DAT_1458e1344;

void FUN_1429bddb0()
{
    DAT_1458e1344 = DAT_1436de3a0;
}
}   // namespace f4m_1429bddb0

// @f4 0x1429bddd0
namespace f4m_1429bddd0 {
extern unsigned char DAT_1458e1320[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429bddd0()
{
	FUN_1414a5bf0(DAT_1458e1320, 0);
}
}   // namespace f4m_1429bddd0

// @f4 0x1429bdde0
namespace f4m_1429bdde0 {
extern float DAT_1458e132c;
extern float DAT_142c4b1a0;
extern float DAT_1458e1330;

void FUN_1429bdde0()
{
	DAT_1458e1330 = DAT_142c4b1a0 * DAT_1458e132c;
}
}   // namespace f4m_1429bdde0

// @f4 0x1429bde00
namespace f4m_1429bde00 {
extern float DAT_1436de3a8;
extern float DAT_142c66c20;
extern float DAT_1458e1340;

void FUN_1429bde00()
{
	DAT_1458e1340 = DAT_142c66c20 * DAT_1436de3a8;
}
}   // namespace f4m_1429bde00

// @f4 0x1429bde20
namespace f4m_1429bde20 {
extern float DAT_1436de3a8;
extern float DAT_142c66c1c;
extern float DAT_1458e1334;

void FUN_1429bde20()
{
	DAT_1458e1334 = DAT_142c66c1c * DAT_1436de3a8;
}
}   // namespace f4m_1429bde20

// @f4 0x1429bde40
namespace f4m_1429bde40 {
extern float DAT_1436de3a8;
extern float DAT_142c54428;
extern float DAT_1458e132c;

void FUN_1429bde40()
{
	DAT_1458e132c = DAT_142c54428 * DAT_1436de3a8;
}
}   // namespace f4m_1429bde40

// @f4 0x1429bde60
namespace f4m_1429bde60 {
extern float DAT_1458e132c;
extern float DAT_142c56178;
extern float DAT_1458e1338;

void FUN_1429bde60()
{
	DAT_1458e1338 = DAT_142c56178 * DAT_1458e132c;
}
}   // namespace f4m_1429bde60

// @f4 0x1429bde80
namespace f4m_1429bde80 {
extern float DAT_1458e132c;
extern float DAT_1458e133c;

void FUN_1429bde80()
{
    DAT_1458e133c = DAT_1458e132c;
}
}   // namespace f4m_1429bde80

// @f4 0x1429bdea0
namespace f4m_1429bdea0 {
extern float DAT_1436de3a8;
extern float DAT_1458e1328;

float FUN_1429bdea0()
{
    DAT_1458e1328 = 1.0f / DAT_1436de3a8;
    return 1.0f / DAT_1436de3a8;
}
}   // namespace f4m_1429bdea0

// @f4 0x1429bdec0
namespace f4m_1429bdec0 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14010a0a0();

class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INIPrefSettingCollection* DAT_145b5be58;

inline void INIPrefSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    DAT_145b5be58->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436de3f8;
void SettingDestructor_fKillRadius0_NVFlex();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fKillRadius0:NVFlex"
void InitINIPrefSetting_fKillRadius0_NVFlex()
{
    INIPrefSettingCollection::Register(&DAT_1436de3f8, 2000.0f);
    FUN_142936bcc(SettingDestructor_fKillRadius0_NVFlex);
}
}   // namespace f4m_1429bdec0

// @f4 0x1429bdf30
namespace f4m_1429bdf30 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14010a0a0();

class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INIPrefSettingCollection* DAT_145b5be58;

inline void INIPrefSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    DAT_145b5be58->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436de410;
void SettingDestructor_fKillRadius1_NVFlex();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fKillRadius1:NVFlex"
void InitINIPrefSetting_fKillRadius1_NVFlex()
{
    INIPrefSettingCollection::Register(&DAT_1436de410, 3000.0f);
    FUN_142936bcc(SettingDestructor_fKillRadius1_NVFlex);
}
}   // namespace f4m_1429bdf30

// @f4 0x1429bdfa0
namespace f4m_1429bdfa0 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14010a0a0();

class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INIPrefSettingCollection* DAT_145b5be58;

inline void INIPrefSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    DAT_145b5be58->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436de428;
void SettingDestructor_fKillRadius2_NVFlex();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fKillRadius2:NVFlex"
void InitINIPrefSetting_fKillRadius2_NVFlex()
{
    INIPrefSettingCollection::Register(&DAT_1436de428, 4000.0f);
    FUN_142936bcc(SettingDestructor_fKillRadius2_NVFlex);
}
}   // namespace f4m_1429bdfa0
