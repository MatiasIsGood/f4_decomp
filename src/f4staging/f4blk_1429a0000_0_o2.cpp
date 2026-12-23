// src/f4staging/f4blk_1429a0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429a0000
namespace f4m_1429a0000 {
extern unsigned char DAT_1458cd048[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a0000()
{
	FUN_1414a5bf0(DAT_1458cd048, 0);
}
}   // namespace f4m_1429a0000

// @f4 0x1429a0010
namespace f4m_1429a0010 {
extern unsigned char DAT_1438cd038[];
void FUN_142b517c0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429a0010() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b517c0);
}
}   // namespace f4m_1429a0010

// @f4 0x1429a0040
namespace f4m_1429a0040 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429a0040(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429a0040

// @f4 0x1429a0050
namespace f4m_1429a0050 {
void DAT_142b51820();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a0050()
{
    return FUN_142936bcc(DAT_142b51820);
}
}   // namespace f4m_1429a0050

// @f4 0x1429a0060
namespace f4m_1429a0060 {
void DAT_142b51830();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a0060()
{
    return FUN_142936bcc(DAT_142b51830);
}
}   // namespace f4m_1429a0060

// @f4 0x1429a0070
namespace f4m_1429a0070 {
void DAT_142b51840();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a0070()
{
    return FUN_142936bcc(DAT_142b51840);
}
}   // namespace f4m_1429a0070

// @f4 0x1429a0080
namespace f4m_1429a0080 {
extern float DAT_1458cd060;
extern float DAT_1458cd06c;

// Derives one global setting from another at startup.
void FUN_1429a0080()
{
    DAT_1458cd06c = DAT_1458cd060 * 15.0f;
}
}   // namespace f4m_1429a0080

// @f4 0x1429a00a0
namespace f4m_1429a00a0 {
extern float DAT_1436cb510;
extern float DAT_1458cd060;

void FUN_1429a00a0()
{
    DAT_1458cd060 = DAT_1436cb510;
}
}   // namespace f4m_1429a00a0

// @f4 0x1429a00c0
namespace f4m_1429a00c0 {
extern unsigned char DAT_1458cd078[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a00c0()
{
	FUN_1414a5bf0(DAT_1458cd078, 0);
}
}   // namespace f4m_1429a00c0

// @f4 0x1429a00d0
namespace f4m_1429a00d0 {
extern float DAT_1436cb544;
extern float DAT_1458cd074;

// Derives one global setting from another at startup.
void FUN_1429a00d0()
{
    DAT_1458cd074 = 1.0f / DAT_1436cb544;
}
}   // namespace f4m_1429a00d0

// @f4 0x1429a00f0
namespace f4m_1429a00f0 {
extern float DAT_1458cd06c;
extern float DAT_1458cd070;

void FUN_1429a00f0()
{
    DAT_1458cd070 = DAT_1458cd06c;
}
}   // namespace f4m_1429a00f0

// @f4 0x1429a0110
namespace f4m_1429a0110 {
extern float DAT_1458cd060;
extern float DAT_1458cd064;

void FUN_1429a0110()
{
    DAT_1458cd064 = DAT_1458cd060;
}
}   // namespace f4m_1429a0110

// @f4 0x1429a0130
namespace f4m_1429a0130 {
extern float DAT_1458cd060;
extern float DAT_1458cd068;

void FUN_1429a0130()
{
    DAT_1458cd068 = DAT_1458cd060;
}
}   // namespace f4m_1429a0130

// @f4 0x1429a0150
namespace f4m_1429a0150 {
extern "C" float DAT_1458cd074;
extern "C" float DAT_1458cd090;
extern "C" float DAT_1458cd094;
extern "C" float DAT_1458cd098;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a0150()
{
    float v = DAT_1458cd074;
    DAT_1458cd090 = v;
    DAT_1458cd094 = v;
    DAT_1458cd098 = v;
}
}   // namespace f4m_1429a0150

// @f4 0x1429a0180
namespace f4m_1429a0180 {
extern float DAT_1436cb544;
extern float DAT_1458cd080;
extern float DAT_1458cd084;
extern float DAT_1458cd088;

void FUN_1429a0180()
{
    const float defaultComponent = DAT_1436cb544;
    DAT_1458cd080 = defaultComponent;
    DAT_1458cd084 = defaultComponent;
    DAT_1458cd088 = defaultComponent;
}
}   // namespace f4m_1429a0180

// @f4 0x1429a01b0
namespace f4m_1429a01b0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b51860();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429a01b0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b51860);
}
}   // namespace f4m_1429a01b0

// @f4 0x1429a01e0
namespace f4m_1429a01e0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429a01e0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429a01e0

// @f4 0x1429a01f0
namespace f4m_1429a01f0 {
void DAT_142b518c0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a01f0()
{
    return FUN_142936bcc(DAT_142b518c0);
}
}   // namespace f4m_1429a01f0

// @f4 0x1429a0200
namespace f4m_1429a0200 {
void DAT_142b518d0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a0200()
{
    return FUN_142936bcc(DAT_142b518d0);
}
}   // namespace f4m_1429a0200

// @f4 0x1429a0210
namespace f4m_1429a0210 {
void DAT_142b518e0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a0210()
{
    return FUN_142936bcc(DAT_142b518e0);
}
}   // namespace f4m_1429a0210

// @f4 0x1429a0220
namespace f4m_1429a0220 {
void DAT_142b518f0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a0220()
{
    return FUN_142936bcc(DAT_142b518f0);
}
}   // namespace f4m_1429a0220

// @f4 0x1429a0230
namespace f4m_1429a0230 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51900();
extern uint64_t DAT_1458cd128;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a0230() {
    FUN_141b41ca0(&DAT_1458cd128);
    FUN_142936bcc(DAT_142b51900);
}
}   // namespace f4m_1429a0230

// @f4 0x1429a0250
namespace f4m_1429a0250 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51910();
extern uint64_t DAT_1458cd178;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a0250() {
    FUN_141b41ca0(&DAT_1458cd178);
    FUN_142936bcc(DAT_142b51910);
}
}   // namespace f4m_1429a0250

// @f4 0x1429a0270
namespace f4m_1429a0270 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51920();
extern uint64_t DAT_1458cd120;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a0270() {
    FUN_141b41ca0(&DAT_1458cd120);
    FUN_142936bcc(DAT_142b51920);
}
}   // namespace f4m_1429a0270

// @f4 0x1429a0290
namespace f4m_1429a0290 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51930();
extern uint64_t DAT_1458cd180;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a0290() {
    FUN_141b41ca0(&DAT_1458cd180);
    FUN_142936bcc(DAT_142b51930);
}
}   // namespace f4m_1429a0290

// @f4 0x1429a02b0
namespace f4m_1429a02b0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51940();
extern uint64_t DAT_1458cd130;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a02b0() {
    FUN_141b41ca0(&DAT_1458cd130);
    FUN_142936bcc(DAT_142b51940);
}
}   // namespace f4m_1429a02b0

// @f4 0x1429a02d0
namespace f4m_1429a02d0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51950();
extern uint64_t DAT_1458cd168;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a02d0() {
    FUN_141b41ca0(&DAT_1458cd168);
    FUN_142936bcc(DAT_142b51950);
}
}   // namespace f4m_1429a02d0

// @f4 0x1429a02f0
namespace f4m_1429a02f0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51960();
extern uint64_t DAT_1458cd170;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a02f0() {
    FUN_141b41ca0(&DAT_1458cd170);
    FUN_142936bcc(DAT_142b51960);
}
}   // namespace f4m_1429a02f0

// @f4 0x1429a0310
namespace f4m_1429a0310 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51970();
extern uint64_t DAT_1458cd138;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a0310() {
    FUN_141b41ca0(&DAT_1458cd138);
    FUN_142936bcc(DAT_142b51970);
}
}   // namespace f4m_1429a0310

// @f4 0x1429a0330
namespace f4m_1429a0330 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51980();
extern uint64_t DAT_1458cd140;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a0330() {
    FUN_141b41ca0(&DAT_1458cd140);
    FUN_142936bcc(DAT_142b51980);
}
}   // namespace f4m_1429a0330

// @f4 0x1429a0350
namespace f4m_1429a0350 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51990();
extern uint64_t DAT_1458cd158;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a0350() {
    FUN_141b41ca0(&DAT_1458cd158);
    FUN_142936bcc(DAT_142b51990);
}
}   // namespace f4m_1429a0350

// @f4 0x1429a0370
namespace f4m_1429a0370 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b519a0();
extern uint64_t DAT_1458cd160;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a0370() {
    FUN_141b41ca0(&DAT_1458cd160);
    FUN_142936bcc(DAT_142b519a0);
}
}   // namespace f4m_1429a0370

// @f4 0x1429a0390
namespace f4m_1429a0390 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b519b0();
extern uint64_t DAT_1458cd148;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a0390() {
    FUN_141b41ca0(&DAT_1458cd148);
    FUN_142936bcc(DAT_142b519b0);
}
}   // namespace f4m_1429a0390

// @f4 0x1429a03b0
namespace f4m_1429a03b0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b519c0();
extern uint64_t DAT_1458cd150;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a03b0() {
    FUN_141b41ca0(&DAT_1458cd150);
    FUN_142936bcc(DAT_142b519c0);
}
}   // namespace f4m_1429a03b0

// @f4 0x1429a03d0
namespace f4m_1429a03d0 {
extern float DAT_1458cd0d4;
extern float DAT_1458cd0d0;

// Derives one global setting from another at startup.
void FUN_1429a03d0()
{
    DAT_1458cd0d0 = DAT_1458cd0d4 * 15.0f;
}
}   // namespace f4m_1429a03d0

// @f4 0x1429a03f0
namespace f4m_1429a03f0 {
extern float DAT_1436cb5c4;
extern float DAT_1458cd0d4;

void FUN_1429a03f0()
{
    DAT_1458cd0d4 = DAT_1436cb5c4;
}
}   // namespace f4m_1429a03f0

// @f4 0x1429a0410
namespace f4m_1429a0410 {
extern unsigned char DAT_1458cd0e0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a0410()
{
	FUN_1414a5bf0(DAT_1458cd0e0, 0);
}
}   // namespace f4m_1429a0410

// @f4 0x1429a0420
namespace f4m_1429a0420 {
extern float DAT_1436cb664;
extern float DAT_1458cd0f0;

// Derives one global setting from another at startup.
void FUN_1429a0420()
{
    DAT_1458cd0f0 = 1.0f / DAT_1436cb664;
}
}   // namespace f4m_1429a0420

// @f4 0x1429a0440
namespace f4m_1429a0440 {
extern float DAT_1458cd0d0;
extern float DAT_1458cd0ec;

void FUN_1429a0440()
{
    DAT_1458cd0ec = DAT_1458cd0d0;
}
}   // namespace f4m_1429a0440

// @f4 0x1429a0460
namespace f4m_1429a0460 {
extern float DAT_1458cd0d0;
extern float DAT_1458cd0d8;

void FUN_1429a0460()
{
    DAT_1458cd0d8 = DAT_1458cd0d0;
}
}   // namespace f4m_1429a0460

// @f4 0x1429a0480
namespace f4m_1429a0480 {
extern float DAT_1458cd0d4;
extern float DAT_1458cd0dc;

void FUN_1429a0480()
{
    DAT_1458cd0dc = DAT_1458cd0d4;
}
}   // namespace f4m_1429a0480

// @f4 0x1429a04a0
namespace f4m_1429a04a0 {
extern float DAT_1458cd0d4;
extern float DAT_1458cd0e8;

void FUN_1429a04a0()
{
    DAT_1458cd0e8 = DAT_1458cd0d4;
}
}   // namespace f4m_1429a04a0

// @f4 0x1429a04c0
namespace f4m_1429a04c0 {
extern const char* DAT_1436cb5e8;
extern const char* DAT_1436cb600;
extern const char* DAT_1436cb618;
extern const char* DAT_1436cb630;
extern int DAT_1458cd1b0;
extern int DAT_1458cd1c0;
extern int DAT_1458cd1d0;
extern unsigned char DAT_142c49c98[];
extern unsigned char DAT_142c49cc8[];
extern unsigned char DAT_142c49cf0[];
extern unsigned char DAT_1436cb5e0;
extern unsigned char DAT_1436cb5f8;
extern unsigned char DAT_1436cb610;
extern unsigned char DAT_1436cb628;
extern unsigned char DAT_1436cb640;
extern void* DAT_1436cb5d8;
extern void* DAT_1436cb5f0;
extern void* DAT_1436cb608;
extern void* DAT_1436cb620;
extern void* DAT_1436cb638;
extern void* DAT_1458cd1a8;
extern void* DAT_1458cd1b8;
extern void* DAT_1458cd1c8;
void* FUN_142936bcc(void (*)());
void FUN_142b519d0();
void FUN_142b519e0();
void FUN_142b519f0();

void FUN_1429a04c0()
{
    if ((DAT_1458cd1b0 & 1) == 0)
    {
        DAT_1458cd1b0 = DAT_1458cd1b0 | 1;
        DAT_1458cd1a8 = DAT_142c49c98;
        FUN_142936bcc(FUN_142b519f0);
    }
    DAT_1436cb5e0 = 1;
    DAT_1436cb5d8 = &DAT_1458cd1a8;
    DAT_1436cb5e8 = "RotateToTrack";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1b8 = DAT_142c49cc8;
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_1436cb5f8 = 0;
    DAT_1436cb600 = "MinTime";
    DAT_1436cb5f0 = &DAT_1458cd1b8;
    if ((DAT_1458cd1d0 & 1) == 0)
    {
        DAT_1458cd1c8 = DAT_142c49cf0;
        DAT_1458cd1d0 = DAT_1458cd1d0 | 1;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_1436cb610 = 0;
    DAT_1436cb608 = &DAT_1458cd1c8;
    DAT_1436cb618 = "MaxTime";
    if ((DAT_1458cd1d0 & 1) == 0)
    {
        DAT_1458cd1c8 = DAT_142c49cf0;
        DAT_1458cd1d0 = DAT_1458cd1d0 | 1;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_1436cb620 = &DAT_1458cd1c8;
    DAT_1436cb628 = 0;
    DAT_1436cb630 = "FullBodyTurn";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1b8 = DAT_142c49cc8;
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_1436cb638 = &DAT_1458cd1b8;
    DAT_1436cb640 = 0;
}
}   // namespace f4m_1429a04c0

// @f4 0x1429a0660
namespace f4m_1429a0660 {
extern "C" float DAT_1458cd0f0;
extern "C" float DAT_1458cd110;
extern "C" float DAT_1458cd114;
extern "C" float DAT_1458cd118;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a0660()
{
    float v = DAT_1458cd0f0;
    DAT_1458cd110 = v;
    DAT_1458cd114 = v;
    DAT_1458cd118 = v;
}
}   // namespace f4m_1429a0660

// @f4 0x1429a0690
namespace f4m_1429a0690 {
extern "C" float DAT_1436cb664;
extern "C" float DAT_1458cd100;
extern "C" float DAT_1458cd104;
extern "C" float DAT_1458cd108;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a0690()
{
    float v = DAT_1436cb664;
    DAT_1458cd100 = v;
    DAT_1458cd104 = v;
    DAT_1458cd108 = v;
}
}   // namespace f4m_1429a0690

// @f4 0x1429a06c0
namespace f4m_1429a06c0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b51a30();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429a06c0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b51a30);
}
}   // namespace f4m_1429a06c0

// @f4 0x1429a06f0
namespace f4m_1429a06f0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429a06f0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429a06f0

// @f4 0x1429a0700
namespace f4m_1429a0700 {
void DAT_142b51a90();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a0700()
{
    return FUN_142936bcc(DAT_142b51a90);
}
}   // namespace f4m_1429a0700

// @f4 0x1429a0710
namespace f4m_1429a0710 {
void DAT_142b51aa0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a0710()
{
    return FUN_142936bcc(DAT_142b51aa0);
}
}   // namespace f4m_1429a0710

// @f4 0x1429a0720
namespace f4m_1429a0720 {
void DAT_142b51ab0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a0720()
{
    return FUN_142936bcc(DAT_142b51ab0);
}
}   // namespace f4m_1429a0720

// @f4 0x1429a0730
namespace f4m_1429a0730 {
void DAT_142b51ac0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a0730()
{
    return FUN_142936bcc(DAT_142b51ac0);
}
}   // namespace f4m_1429a0730

// @f4 0x1429a0740
namespace f4m_1429a0740 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51ad0();
extern uint64_t DAT_1458cd128;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a0740() {
    FUN_141b41ca0(&DAT_1458cd128);
    FUN_142936bcc(DAT_142b51ad0);
}
}   // namespace f4m_1429a0740

// @f4 0x1429a0760
namespace f4m_1429a0760 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51ae0();
extern uint64_t DAT_1458cea60;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a0760() {
    FUN_141b41ca0(&DAT_1458cea60);
    FUN_142936bcc(DAT_142b51ae0);
}
}   // namespace f4m_1429a0760

// @f4 0x1429a0780
namespace f4m_1429a0780 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51af0();
extern uint64_t DAT_1458cd120;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a0780() {
    FUN_141b41ca0(&DAT_1458cd120);
    FUN_142936bcc(DAT_142b51af0);
}
}   // namespace f4m_1429a0780

// @f4 0x1429a07a0
namespace f4m_1429a07a0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51b00();
extern uint64_t DAT_1458cea68;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a07a0() {
    FUN_141b41ca0(&DAT_1458cea68);
    FUN_142936bcc(DAT_142b51b00);
}
}   // namespace f4m_1429a07a0

// @f4 0x1429a07c0
namespace f4m_1429a07c0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51b10();
extern uint64_t DAT_1458cd130;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a07c0() {
    FUN_141b41ca0(&DAT_1458cd130);
    FUN_142936bcc(DAT_142b51b10);
}
}   // namespace f4m_1429a07c0

// @f4 0x1429a07e0
namespace f4m_1429a07e0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51b20();
extern uint64_t DAT_1458cd168;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a07e0() {
    FUN_141b41ca0(&DAT_1458cd168);
    FUN_142936bcc(DAT_142b51b20);
}
}   // namespace f4m_1429a07e0

// @f4 0x1429a0800
namespace f4m_1429a0800 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51b30();
extern uint64_t DAT_1458cd170;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a0800() {
    FUN_141b41ca0(&DAT_1458cd170);
    FUN_142936bcc(DAT_142b51b30);
}
}   // namespace f4m_1429a0800

// @f4 0x1429a0820
namespace f4m_1429a0820 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51b40();
extern uint64_t DAT_1458cd138;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a0820() {
    FUN_141b41ca0(&DAT_1458cd138);
    FUN_142936bcc(DAT_142b51b40);
}
}   // namespace f4m_1429a0820

// @f4 0x1429a0840
namespace f4m_1429a0840 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51b50();
extern uint64_t DAT_1458cd140;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a0840() {
    FUN_141b41ca0(&DAT_1458cd140);
    FUN_142936bcc(DAT_142b51b50);
}
}   // namespace f4m_1429a0840

// @f4 0x1429a0860
namespace f4m_1429a0860 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51b60();
extern uint64_t DAT_1458cd158;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a0860() {
    FUN_141b41ca0(&DAT_1458cd158);
    FUN_142936bcc(DAT_142b51b60);
}
}   // namespace f4m_1429a0860

// @f4 0x1429a0880
namespace f4m_1429a0880 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51b70();
extern uint64_t DAT_1458cd160;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a0880() {
    FUN_141b41ca0(&DAT_1458cd160);
    FUN_142936bcc(DAT_142b51b70);
}
}   // namespace f4m_1429a0880

// @f4 0x1429a08a0
namespace f4m_1429a08a0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51b80();
extern uint64_t DAT_1458cd148;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a08a0() {
    FUN_141b41ca0(&DAT_1458cd148);
    FUN_142936bcc(DAT_142b51b80);
}
}   // namespace f4m_1429a08a0

// @f4 0x1429a08c0
namespace f4m_1429a08c0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51b90();
extern uint64_t DAT_1458cd150;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a08c0() {
    FUN_141b41ca0(&DAT_1458cd150);
    FUN_142936bcc(DAT_142b51b90);
}
}   // namespace f4m_1429a08c0

// @f4 0x1429a08e0
namespace f4m_1429a08e0 {
extern float DAT_1458cea14;
extern float DAT_1458cea10;

// Derives one global setting from another at startup.
void FUN_1429a08e0()
{
    DAT_1458cea10 = DAT_1458cea14 * 15.0f;
}
}   // namespace f4m_1429a08e0

// @f4 0x1429a0900
namespace f4m_1429a0900 {
extern float DAT_1436cbc40;
extern float DAT_1458cea14;

void FUN_1429a0900()
{
    DAT_1458cea14 = DAT_1436cbc40;
}
}   // namespace f4m_1429a0900

// @f4 0x1429a0920
namespace f4m_1429a0920 {
extern unsigned char DAT_1458cea20[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a0920()
{
	FUN_1414a5bf0(DAT_1458cea20, 0);
}
}   // namespace f4m_1429a0920

// @f4 0x1429a0930
namespace f4m_1429a0930 {
extern float DAT_1436cbc60;
extern float DAT_1458cea1c;

// Derives one global setting from another at startup.
void FUN_1429a0930()
{
    DAT_1458cea1c = 1.0f / DAT_1436cbc60;
}
}   // namespace f4m_1429a0930

// @f4 0x1429a0950
namespace f4m_1429a0950 {
extern float DAT_1458cea10;
extern float DAT_1458cea30;

void FUN_1429a0950()
{
    DAT_1458cea30 = DAT_1458cea10;
}
}   // namespace f4m_1429a0950

// @f4 0x1429a0970
namespace f4m_1429a0970 {
extern float DAT_1458cea10;
extern float DAT_1458cea18;

void FUN_1429a0970()
{
    DAT_1458cea18 = DAT_1458cea10;
}
}   // namespace f4m_1429a0970

// @f4 0x1429a0990
namespace f4m_1429a0990 {
extern float DAT_1458cea14;
extern float DAT_1458cea28;

void FUN_1429a0990()
{
    DAT_1458cea28 = DAT_1458cea14;
}
}   // namespace f4m_1429a0990

// @f4 0x1429a09b0
namespace f4m_1429a09b0 {
extern float DAT_1458cea14;
extern float DAT_1458cea2c;

void FUN_1429a09b0()
{
    DAT_1458cea2c = DAT_1458cea14;
}
}   // namespace f4m_1429a09b0

// @f4 0x1429a09d0
namespace f4m_1429a09d0 {
extern int DAT_1458cea88;
extern unsigned char DAT_142c4a2e0[];
extern unsigned char DAT_1436cbc58;
extern void* DAT_1436cbc50;
extern void* DAT_1458cea80;
void* FUN_142936bcc(void (*)());
void FUN_142b51ba0();

void* FUN_1429a09d0()
{
    if ((DAT_1458cea88 & 1) == 0)
    {
        DAT_1458cea88 = DAT_1458cea88 | 1;
        DAT_1458cea80 = DAT_142c4a2e0;
        FUN_142936bcc(FUN_142b51ba0);
    }
    DAT_1436cbc58 = 0;
    DAT_1436cbc50 = &DAT_1458cea80;
    return &DAT_1458cea80;
}
}   // namespace f4m_1429a09d0

// @f4 0x1429a0a20
namespace f4m_1429a0a20 {
extern "C" float DAT_1458cea1c;
extern "C" float DAT_1458cea50;
extern "C" float DAT_1458cea54;
extern "C" float DAT_1458cea58;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a0a20()
{
    float v = DAT_1458cea1c;
    DAT_1458cea50 = v;
    DAT_1458cea54 = v;
    DAT_1458cea58 = v;
}
}   // namespace f4m_1429a0a20

// @f4 0x1429a0a50
namespace f4m_1429a0a50 {
extern "C" float DAT_1436cbc60;
extern "C" float DAT_1458cea40;
extern "C" float DAT_1458cea44;
extern "C" float DAT_1458cea48;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a0a50()
{
    float v = DAT_1436cbc60;
    DAT_1458cea40 = v;
    DAT_1458cea44 = v;
    DAT_1458cea48 = v;
}
}   // namespace f4m_1429a0a50

// @f4 0x1429a0a80
namespace f4m_1429a0a80 {
extern unsigned char DAT_1438cd038[];
void FUN_142b51bc0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429a0a80() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b51bc0);
}
}   // namespace f4m_1429a0a80

// @f4 0x1429a0ab0
namespace f4m_1429a0ab0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429a0ab0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429a0ab0

// @f4 0x1429a0ac0
namespace f4m_1429a0ac0 {
void DAT_142b51c20();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a0ac0()
{
    return FUN_142936bcc(DAT_142b51c20);
}
}   // namespace f4m_1429a0ac0

// @f4 0x1429a0ad0
namespace f4m_1429a0ad0 {
void DAT_142b51c30();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a0ad0()
{
    return FUN_142936bcc(DAT_142b51c30);
}
}   // namespace f4m_1429a0ad0

// @f4 0x1429a0ae0
namespace f4m_1429a0ae0 {
void DAT_142b51c40();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a0ae0()
{
    return FUN_142936bcc(DAT_142b51c40);
}
}   // namespace f4m_1429a0ae0

// @f4 0x1429a0af0
namespace f4m_1429a0af0 {
void DAT_142b51c50();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a0af0()
{
    return FUN_142936bcc(DAT_142b51c50);
}
}   // namespace f4m_1429a0af0

// @f4 0x1429a0b00
namespace f4m_1429a0b00 {
void DAT_142b51c60();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a0b00()
{
    return FUN_142936bcc(DAT_142b51c60);
}
}   // namespace f4m_1429a0b00

// @f4 0x1429a0b10
namespace f4m_1429a0b10 {
void DAT_142b51c70();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a0b10()
{
    return FUN_142936bcc(DAT_142b51c70);
}
}   // namespace f4m_1429a0b10

// @f4 0x1429a0b20
namespace f4m_1429a0b20 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51c80();
extern uint64_t DAT_1458cd128;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a0b20() {
    FUN_141b41ca0(&DAT_1458cd128);
    FUN_142936bcc(DAT_142b51c80);
}
}   // namespace f4m_1429a0b20

// @f4 0x1429a0b40
namespace f4m_1429a0b40 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51c90();
extern uint64_t DAT_1458ceae0;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a0b40() {
    FUN_141b41ca0(&DAT_1458ceae0);
    FUN_142936bcc(DAT_142b51c90);
}
}   // namespace f4m_1429a0b40

// @f4 0x1429a0b60
namespace f4m_1429a0b60 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51ca0();
extern uint64_t DAT_1458cd050;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a0b60() {
    FUN_141b41ca0(&DAT_1458cd050);
    FUN_142936bcc(DAT_142b51ca0);
}
}   // namespace f4m_1429a0b60

// @f4 0x1429a0b80
namespace f4m_1429a0b80 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51cb0();
extern uint64_t DAT_1458cd120;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a0b80() {
    FUN_141b41ca0(&DAT_1458cd120);
    FUN_142936bcc(DAT_142b51cb0);
}
}   // namespace f4m_1429a0b80

// @f4 0x1429a0ba0
namespace f4m_1429a0ba0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51cc0();
extern uint64_t DAT_1458ceae8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a0ba0() {
    FUN_141b41ca0(&DAT_1458ceae8);
    FUN_142936bcc(DAT_142b51cc0);
}
}   // namespace f4m_1429a0ba0

// @f4 0x1429a0bc0
namespace f4m_1429a0bc0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51cd0();
extern uint64_t DAT_1458cd130;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a0bc0() {
    FUN_141b41ca0(&DAT_1458cd130);
    FUN_142936bcc(DAT_142b51cd0);
}
}   // namespace f4m_1429a0bc0

// @f4 0x1429a0be0
namespace f4m_1429a0be0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51ce0();
extern uint64_t DAT_1458cd168;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a0be0() {
    FUN_141b41ca0(&DAT_1458cd168);
    FUN_142936bcc(DAT_142b51ce0);
}
}   // namespace f4m_1429a0be0

// @f4 0x1429a0c00
namespace f4m_1429a0c00 {
struct GlobalObject;
extern GlobalObject DAT_1458cd170;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142b51cf0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_1429a0c00()
{
    FUN_141b41ca0(&DAT_1458cd170);
    return FUN_142936bcc(FUN_142b51cf0);
}
}   // namespace f4m_1429a0c00

// @f4 0x1429a0c20
namespace f4m_1429a0c20 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51d00();
extern uint64_t DAT_1458cd138;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a0c20() {
    FUN_141b41ca0(&DAT_1458cd138);
    FUN_142936bcc(DAT_142b51d00);
}
}   // namespace f4m_1429a0c20

// @f4 0x1429a0c40
namespace f4m_1429a0c40 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51d10();
extern uint64_t DAT_1458cd140;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a0c40() {
    FUN_141b41ca0(&DAT_1458cd140);
    FUN_142936bcc(DAT_142b51d10);
}
}   // namespace f4m_1429a0c40

// @f4 0x1429a0c60
namespace f4m_1429a0c60 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51d20();
extern uint64_t DAT_1458cd158;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a0c60() {
    FUN_141b41ca0(&DAT_1458cd158);
    FUN_142936bcc(DAT_142b51d20);
}
}   // namespace f4m_1429a0c60

// @f4 0x1429a0c80
namespace f4m_1429a0c80 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51d30();
extern uint64_t DAT_1458cd160;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a0c80() {
    FUN_141b41ca0(&DAT_1458cd160);
    FUN_142936bcc(DAT_142b51d30);
}
}   // namespace f4m_1429a0c80

// @f4 0x1429a0ca0
namespace f4m_1429a0ca0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51d40();
extern uint64_t DAT_1458cd148;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a0ca0() {
    FUN_141b41ca0(&DAT_1458cd148);
    FUN_142936bcc(DAT_142b51d40);
}
}   // namespace f4m_1429a0ca0

// @f4 0x1429a0cc0
namespace f4m_1429a0cc0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b51d50();
extern uint64_t DAT_1458cd150;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a0cc0() {
    FUN_141b41ca0(&DAT_1458cd150);
    FUN_142936bcc(DAT_142b51d50);
}
}   // namespace f4m_1429a0cc0

// @f4 0x1429a0ce0
namespace f4m_1429a0ce0 {
extern float DAT_1458cea94;
extern float DAT_1458cea90;

// Derives one global setting from another at startup.
void FUN_1429a0ce0()
{
    DAT_1458cea90 = DAT_1458cea94 * 15.0f;
}
}   // namespace f4m_1429a0ce0

// @f4 0x1429a0d00
namespace f4m_1429a0d00 {
extern float DAT_1436cc134;
extern float DAT_1458cea94;

void FUN_1429a0d00()
{
    DAT_1458cea94 = DAT_1436cc134;
}
}   // namespace f4m_1429a0d00

// @f4 0x1429a0d20
namespace f4m_1429a0d20 {
extern unsigned char DAT_1458ceaa8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a0d20()
{
	FUN_1414a5bf0(DAT_1458ceaa8, 0);
}
}   // namespace f4m_1429a0d20

// @f4 0x1429a0d30
namespace f4m_1429a0d30 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_1436cc2e0;   // INISetting "bRangingDebugDraw:Pathfinding"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b51d80();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bRangingDebugDraw:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bRangingDebugDraw:Pathfinding" (the key of the setting at DAT_1436cc2e0)
void InitINISetting_bRangingDebugDraw_Pathfinding()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436cc2e0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b51d80);
}
}   // namespace f4m_1429a0d30

// @f4 0x1429a0df0
namespace f4m_1429a0df0 {
extern float DAT_1436cc2d8;
extern float DAT_1458ceab0;

// Derives one global setting from another at startup.
void FUN_1429a0df0()
{
    DAT_1458ceab0 = 1.0f / DAT_1436cc2d8;
}
}   // namespace f4m_1429a0df0

// @f4 0x1429a0e10
namespace f4m_1429a0e10 {
extern float DAT_1458cea90;
extern float DAT_1458ceaa4;

void FUN_1429a0e10()
{
    DAT_1458ceaa4 = DAT_1458cea90;
}
}   // namespace f4m_1429a0e10

// @f4 0x1429a0e30
namespace f4m_1429a0e30 {
extern float DAT_1458cea90;
extern float DAT_1458cea98;

void FUN_1429a0e30()
{
    DAT_1458cea98 = DAT_1458cea90;
}
}   // namespace f4m_1429a0e30

// @f4 0x1429a0ec0
namespace f4m_1429a0ec0 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436cc460;
void DestroyINISetting_fMinDistToRun_Pathing();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fMinDistToRun:Pathing"
void InitINISetting_fMinDistToRun_Pathing()
{
    INISettingCollection::Register(&DAT_1436cc460, 1400.0f);
    FUN_142936bcc(DestroyINISetting_fMinDistToRun_Pathing);
}
}   // namespace f4m_1429a0ec0

// @f4 0x1429a0f30
namespace f4m_1429a0f30 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436cc490;
void DestroyINISetting_fMinDistToWalkFast_Pathing();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fMinDistToWalkFast:Pathing"
void InitINISetting_fMinDistToWalkFast_Pathing()
{
    INISettingCollection::Register(&DAT_1436cc490, 500.0f);
    FUN_142936bcc(DestroyINISetting_fMinDistToWalkFast_Pathing);
}
}   // namespace f4m_1429a0f30

// @f4 0x1429a0fa0
namespace f4m_1429a0fa0 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1400240b0();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* DAT_1458e1030;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436cc3e8;
void DestroyGameSetting_fRangingComfortZoneEndSC();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fRangingComfortZoneEndSC"
void InitGameSetting_fRangingComfortZoneEndSC()
{
    GameSettingCollection::Register(&DAT_1436cc3e8, 640.0f);
    FUN_142936bcc(DestroyGameSetting_fRangingComfortZoneEndSC);
}
}   // namespace f4m_1429a0fa0
