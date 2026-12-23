// src/f4staging/f4blk_142af0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142aff040
namespace f4m_142aff040 {
extern const void* DAT_146568f90;
extern const void* DAT_146568f98;
extern void (*DAT_146568fa0)();
extern void (*DAT_146568fa8)();
extern void* DAT_146568fb0;
extern unsigned __int64 DAT_146568fb8;
extern char DAT_142e5b430[];
extern char DAT_142e5b448[];
void* FUN_141de6dd0();
void FUN_141de6da0();
void FUN_141de6dc0();

void FUN_142aff040()
{
	void* pResult = FUN_141de6dd0();
	DAT_146568f90 = DAT_142e5b430;
	DAT_146568f98 = DAT_142e5b448;
	DAT_146568fa0 = FUN_141de6da0;
	DAT_146568fa8 = FUN_141de6dc0;
	DAT_146568fb0 = pResult;
	DAT_146568fb8 = 0xd0;
}
}   // namespace f4m_142aff040

// @f4 0x142aff0a0
namespace f4m_142aff0a0 {
extern uint64_t DAT_143858ef0;
extern uint64_t DAT_143859118;

void FUN_142aff0a0()
{
    DAT_143859118 = DAT_143858ef0;
}
}   // namespace f4m_142aff0a0

// @f4 0x142aff0b0
namespace f4m_142aff0b0 {
// src: STRING "hkbSenseHandleModifier" (class name) and RTTI of hkbSenseHandleModifier.
// Fills in the class descriptor of hkbSenseHandleModifier at startup.

// Class descriptor constructor: (descriptor, name, parent, object size, interfaces, interface count,
// enums, enum count, members, member count, defaults, attributes, flags, version).
void FUN_1414ff350(void* descriptor, const char* name, const void* parent, int objectSize,
                   const void* interfaces, int interfaceCount, const void* enums, int enumCount,
                   const void* members, int memberCount, const void* defaults, const void* attributes,
                   int flags, int version);

extern char DAT_146569020[];
extern char DAT_145b0a110[];
extern char DAT_142e5b4c8[];
extern char DAT_143858f00[];
extern char DAT_142e5b460[];

void RegisterHkbSenseHandleModifierClass() {
    FUN_1414ff350(DAT_146569020, "hkbSenseHandleModifier", DAT_145b0a110, 0xf0, nullptr, 0,
                  DAT_142e5b4c8, 1, DAT_143858f00, 0x13, DAT_142e5b460, nullptr, 0, 2);
}
}   // namespace f4m_142aff0b0

// @f4 0x142aff130
namespace f4m_142aff130 {
extern unsigned char DAT_142e5b680[];
extern unsigned char DAT_142e5b720[];
extern unsigned char DAT_146568fc0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142aff130()
{
    FUN_1414ff350(DAT_146568fc0, "hkbSenseHandleModifierRange", 0, 32, 0, 0, 0, 0, DAT_142e5b680, 4, DAT_142e5b720, 0, 0, 0);
}
}   // namespace f4m_142aff130

// @f4 0x142aff1a0
namespace f4m_142aff1a0 {
extern const void* DAT_146569070;
extern const void* DAT_146569078;
extern void (*DAT_146569080)();
extern void (*DAT_146569088)();
extern void* DAT_146569090;
extern unsigned __int64 DAT_146569098;
extern char DAT_142ddae78[];
extern char DAT_142e5c3a8[];
void* FUN_141de6ed0();
void FUN_141de6ea0();
void FUN_141de6ec0();

void FUN_142aff1a0()
{
	void* pResult = FUN_141de6ed0();
	DAT_146569070 = DAT_142ddae78;
	DAT_146569078 = DAT_142e5c3a8;
	DAT_146569080 = FUN_141de6ea0;
	DAT_146569088 = FUN_141de6ec0;
	DAT_146569090 = pResult;
	DAT_146569098 = 0xf0;
}
}   // namespace f4m_142aff1a0

// @f4 0x142aff200
namespace f4m_142aff200 {
extern unsigned char DAT_142e5c3d0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_1465690a0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142aff200()
{
    FUN_1414ff350(DAT_1465690a0, "hkbSequenceInternalState", DAT_145b06e30, 88, 0, 0, 0, 0, DAT_142e5c3d0, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142aff200

// @f4 0x142aff270
namespace f4m_142aff270 {
extern const void* DAT_1465690f0;
extern const void* DAT_1465690f8;
extern void (*DAT_146569100)();
extern void (*DAT_146569108)();
extern void* DAT_146569110;
extern unsigned __int64 DAT_146569118;
extern char DAT_142e5c4c0[];
extern char DAT_142e5c4e0[];
void* FUN_141de70a0();
void FUN_141de7070();
void FUN_141de7090();

void FUN_142aff270()
{
	void* pResult = FUN_141de70a0();
	DAT_1465690f0 = DAT_142e5c4c0;
	DAT_1465690f8 = DAT_142e5c4e0;
	DAT_146569100 = FUN_141de7070;
	DAT_146569108 = FUN_141de7090;
	DAT_146569110 = pResult;
	DAT_146569118 = 0x58;
}
}   // namespace f4m_142aff270

// @f4 0x142aff2d0
namespace f4m_142aff2d0 {
extern unsigned char DAT_146569120[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142aff2d0()
{
    FUN_1414ff350(DAT_146569120, "hkColor", 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142aff2d0

// @f4 0x142aff330
namespace f4m_142aff330 {
extern unsigned char DAT_142e5c5e0[];
extern unsigned char DAT_142e5c680[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_146569170[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142aff330()
{
    FUN_1414ff350(DAT_146569170, "hkbSetWorldFromModelModifier", DAT_145b0a110, 144, 0, 0, 0, 0, DAT_142e5c5e0, 4, DAT_142e5c680, 0, 0, 0);
}
}   // namespace f4m_142aff330

// @f4 0x142aff3a0
namespace f4m_142aff3a0 {
extern const void* DAT_1465691c0;
extern const void* DAT_1465691c8;
extern void (*DAT_1465691d0)();
extern void (*DAT_1465691d8)();
extern void* DAT_1465691e0;
extern unsigned __int64 DAT_1465691e8;
extern char DAT_142e5c7f0[];
extern char DAT_142e5c810[];
void* FUN_141de7130();
void FUN_141de7100();
void FUN_141de7120();

void FUN_142aff3a0()
{
	void* pResult = FUN_141de7130();
	DAT_1465691c0 = DAT_142e5c7f0;
	DAT_1465691c8 = DAT_142e5c810;
	DAT_1465691d0 = FUN_141de7100;
	DAT_1465691d8 = FUN_141de7120;
	DAT_1465691e0 = pResult;
	DAT_1465691e8 = 0x90;
}
}   // namespace f4m_142aff3a0

// @f4 0x142aff400
namespace f4m_142aff400 {
extern unsigned char DAT_142e5c830[];
extern unsigned char DAT_1465691f0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142aff400()
{
    FUN_1414ff350(DAT_1465691f0, "hkContactPoint", 0, 32, 0, 0, 0, 0, DAT_142e5c830, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142aff400

// @f4 0x142aff460
namespace f4m_142aff460 {
extern unsigned char DAT_142e5c8a0[];
extern unsigned char DAT_142e5c968[];
extern unsigned char DAT_142e5c9d0[];
extern unsigned char DAT_146569240[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142aff460()
{
    FUN_1414ff350(DAT_146569240, "hkContactPointMaterial", 0, 16, 0, 0, DAT_142e5c968, 1, DAT_142e5c8a0, 5, DAT_142e5c9d0, 0, 0, 1);
}
}   // namespace f4m_142aff460

// @f4 0x142aff4e0
namespace f4m_142aff4e0 {
extern uint64_t DAT_143859370;
extern uint64_t DAT_143859378;
extern uint64_t DAT_143859558;
extern uint64_t DAT_143859580;

// Copies two 64-bit globals into their counterparts.
void FUN_142aff4e0()
{
    DAT_143859558 = DAT_143859370;
    DAT_143859580 = DAT_143859378;
}
}   // namespace f4m_142aff4e0

// @f4 0x142aff500
namespace f4m_142aff500 {
extern unsigned char DAT_142e5d2b0[];
extern unsigned char DAT_146569380[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142aff500()
{
    FUN_1414ff350(DAT_146569380, "hkbStateMachineActiveTransitionInfo", 0, 40, 0, 0, 0, 0, DAT_142e5d2b0, 7, 0, 0, 0, 1);
}
}   // namespace f4m_142aff500

// @f4 0x142aff570
namespace f4m_142aff570 {
extern unsigned char DAT_142e5cc90[];
extern unsigned char DAT_142e5cf20[];
extern unsigned char DAT_143859390[];
extern unsigned char DAT_145b077a0[];
extern unsigned char DAT_146569640[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142aff570()
{
    FUN_1414ff350(DAT_146569640, "hkbStateMachine", DAT_145b077a0, 328, 0, 0, DAT_142e5cf20, 2, DAT_143859390, 29, DAT_142e5cc90, 0, 0, 5);
}
}   // namespace f4m_142aff570

// @f4 0x142aff5f0
namespace f4m_142aff5f0 {
extern unsigned char DAT_142e5caf0[];
extern unsigned char DAT_1465695f0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142aff5f0()
{
    FUN_1414ff350(DAT_1465695f0, "hkbStateMachineDelayedTransitionInfo", 0, 24, 0, 0, 0, 0, DAT_142e5caf0, 4, 0, 0, 0, 1);
}
}   // namespace f4m_142aff5f0

// @f4 0x142aff660
namespace f4m_142aff660 {
extern unsigned char DAT_142e5d4c8[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_1465694a0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142aff660()
{
    FUN_1414ff350(DAT_1465694a0, "hkbStateMachineEventPropertyArray", DAT_145b06e30, 32, 0, 0, 0, 0, DAT_142e5d4c8, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142aff660

// @f4 0x142aff6d0
namespace f4m_142aff6d0 {
extern const char* DAT_1465694f0;
extern const char* DAT_1465694f8;
extern void* DAT_146569500;
extern void* DAT_146569508;
extern void* DAT_146569510;
extern unsigned __int64 DAT_146569518;
void* FUN_141de7350();
void FUN_141de7320(void* apObject);
void FUN_141de7340(void* apObject);

void FUN_142aff6d0()
{
	void* pType = FUN_141de7350();
	DAT_1465694f0 = "hkbStateMachineEventPropertyArray";
	DAT_1465694f8 = "!hkbStateMachine::EventPropertyArray";
	DAT_146569500 = FUN_141de7320;
	DAT_146569508 = FUN_141de7340;
	DAT_146569510 = pType;
	DAT_146569518 = 0x20;
}
}   // namespace f4m_142aff6d0

// @f4 0x142aff730
namespace f4m_142aff730 {
extern unsigned char DAT_142e5caa0[];
extern unsigned char DAT_1465695a0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142aff730()
{
    FUN_1414ff350(DAT_1465695a0, "hkbStateMachineNestedStateMachineData", 0, 16, 0, 0, 0, 0, DAT_142e5caa0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142aff730

// @f4 0x142aff790
namespace f4m_142aff790 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

void FUN_1414ff350(hkClass* klass, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                   int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                   uint32_t flags, uint32_t version);

extern hkClass DAT_1465693d0;                // hkbStateMachineProspectiveTransitionInfoClass
extern const hkClassMember DAT_142e5d3d0[]; // its member table

// src: STRING "hkbStateMachineProspectiveTransitionInfo" (static construction of its reflection class)
void InitHkbStateMachineProspectiveTransitionInfoClass()
{
    FUN_1414ff350(&DAT_1465693d0, "hkbStateMachineProspectiveTransitionInfo", 0, 0x10, 0, 0, 0, 0, DAT_142e5d3d0, 3, 0, 0,
                  0, 2);
}
}   // namespace f4m_142aff790

// @f4 0x142aff800
namespace f4m_142aff800 {
extern unsigned char DAT_142e5cd20[];
extern unsigned char DAT_142e5d4f0[];
extern unsigned char DAT_145b0b200[];
extern unsigned char DAT_146569520[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142aff800()
{
    FUN_1414ff350(DAT_146569520, "hkbStateMachineStateInfo", DAT_145b0b200, 120, 0, 0, 0, 0, DAT_142e5cd20, 10, DAT_142e5d4f0, 0, 0, 4);
}
}   // namespace f4m_142aff800

// @f4 0x142aff870
namespace f4m_142aff870 {
extern const void* DAT_146569570;
extern const void* DAT_146569578;
extern void (*DAT_146569580)();
extern void (*DAT_146569588)();
extern void* DAT_146569590;
extern unsigned __int64 DAT_146569598;
extern char DAT_142ddeeb8[];
extern char DAT_142e5dd00[];
void* FUN_141de73b0();
void FUN_141de7360();
void FUN_141de73a0();

void FUN_142aff870()
{
	void* pResult = FUN_141de73b0();
	DAT_146569570 = DAT_142ddeeb8;
	DAT_146569578 = DAT_142e5dd00;
	DAT_146569580 = FUN_141de7360;
	DAT_146569588 = FUN_141de73a0;
	DAT_146569590 = pResult;
	DAT_146569598 = 0x78;
}
}   // namespace f4m_142aff870

// @f4 0x142aff8d0
namespace f4m_142aff8d0 {
extern unsigned char DAT_142e5d000[];
extern unsigned char DAT_146569290[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142aff8d0()
{
    FUN_1414ff350(DAT_146569290, "hkbStateMachineTimeInterval", 0, 16, 0, 0, 0, 0, DAT_142e5d000, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142aff8d0

// @f4 0x142aff930
namespace f4m_142aff930 {
extern unsigned char DAT_142e5d450[];
extern unsigned char DAT_146569420[];
extern unsigned char DAT_145b06e30[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142aff930()
{
    FUN_1414ff350(DAT_146569420, "hkbStateMachineTransitionInfoArray", DAT_145b06e30, 40, 0, 0, 0, 0, DAT_142e5d450, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142aff930

// @f4 0x142aff9a0
namespace f4m_142aff9a0 {
extern uint64_t DAT_146569498;
extern const char* DAT_146569470;
extern void* DAT_146569490;
extern const char* DAT_146569478;
extern void (*DAT_146569480)();
extern void (*DAT_146569488)();

void* FUN_141de7300();
void FUN_141de72d0();
void FUN_141de72f0();

// Fills a global class descriptor record.
void FUN_142aff9a0()
{
    void* parent = FUN_141de7300();
    DAT_146569498 = 0x28;
    DAT_146569470 = "hkbStateMachineTransitionInfoArray";
    DAT_146569478 = "!hkbStateMachine::TransitionInfoArray";
    DAT_146569480 = FUN_141de72d0;
    DAT_146569488 = FUN_141de72f0;
    DAT_146569490 = parent;
}
}   // namespace f4m_142aff9a0

// @f4 0x142affa00
namespace f4m_142affa00 {
extern unsigned char DAT_142e5d1b0[];
extern unsigned char DAT_143859860[];
extern unsigned char DAT_1465692e0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142affa00()
{
    FUN_1414ff350(DAT_1465692e0, "hkbStateMachineTransitionInfo", 0, 72, 0, 0, DAT_142e5d1b0, 2, DAT_143859860, 10, 0, 0, 0, 1);
}
}   // namespace f4m_142affa00

// @f4 0x142affa70
namespace f4m_142affa70 {
extern const char DAT_142e5d230[];
extern unsigned char DAT_146569330[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142affa70()
{
    FUN_1414ff350(DAT_146569330, "hkbStateMachineTransitionInfoReference", 0, 6, 0, 0, 0, 0, DAT_142e5d230, 3, 0, 0, 0, 1);
}
}   // namespace f4m_142affa70

// @f4 0x142affae0
namespace f4m_142affae0 {
extern const char* DAT_146569690;
extern const char* DAT_146569698;
extern void* DAT_1465696a0;
extern void* DAT_1465696a8;
extern void* DAT_1465696b0;
extern unsigned __int64 DAT_1465696b8;
void* FUN_141de7460();
void FUN_141de7430(void* apObject);
void FUN_141de7450(void* apObject);

void FUN_142affae0()
{
	void* pType = FUN_141de7460();
	DAT_146569690 = "hkbStateMachine";
	DAT_146569698 = "!hkbStateMachine";
	DAT_1465696a0 = FUN_141de7430;
	DAT_1465696a8 = FUN_141de7450;
	DAT_1465696b0 = pType;
	DAT_1465696b8 = 0x148;
}
}   // namespace f4m_142affae0

// @f4 0x142affb40
namespace f4m_142affb40 {
extern uint64_t DAT_143859380;
extern uint64_t DAT_1438599d8;

void FUN_142affb40() { DAT_1438599d8 = DAT_143859380; }
}   // namespace f4m_142affb40

// @f4 0x142affb50
namespace f4m_142affb50 {
extern unsigned char DAT_142e5de30[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_1465696c0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142affb50()
{
    FUN_1414ff350(DAT_1465696c0, "hkbStateMachineInternalState", DAT_145b06e30, 104, 0, 0, 0, 0, DAT_142e5de30, 12, 0, 0, 0, 0);
}
}   // namespace f4m_142affb50

// @f4 0x142affbc0
namespace f4m_142affbc0 {
extern const void* DAT_146569710;
extern const void* DAT_146569718;
extern void (*DAT_146569720)();
extern void (*DAT_146569728)();
extern void* DAT_146569730;
extern unsigned __int64 DAT_146569738;
extern char DAT_142e5e010[];
extern char DAT_142e5e030[];
void* FUN_141de7630();
void FUN_141de7600();
void FUN_141de7620();

void FUN_142affbc0()
{
	void* pResult = FUN_141de7630();
	DAT_146569710 = DAT_142e5e010;
	DAT_146569718 = DAT_142e5e030;
	DAT_146569720 = FUN_141de7600;
	DAT_146569728 = FUN_141de7620;
	DAT_146569730 = pResult;
	DAT_146569738 = 0x68;
}
}   // namespace f4m_142affbc0

// @f4 0x142affc20
namespace f4m_142affc20 {
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146569740[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142affc20()
{
    FUN_1414ff350(DAT_146569740, "hkpParametricCurve", DAT_145b06e30, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142affc20

// @f4 0x142affc80
namespace f4m_142affc80 {
extern unsigned char DAT_142e5e230[];
extern unsigned char DAT_146569790[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142affc80()
{
    FUN_1414ff350(DAT_146569790, "hkFloat16", 0, 2, 0, 0, 0, 0, DAT_142e5e230, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142affc80

// @f4 0x142affce0
namespace f4m_142affce0 {
// The static class-info object this initialiser fills in.  src: reasoned name
extern "C" uint8_t DAT_1465697e0[];

// The class's single member descriptor ("conditionString").  src: reasoned name
extern "C" uint8_t DAT_142e5e300[];

// The parent class info.  src: reasoned name
extern "C" uint8_t DAT_145b0abe0[];

// Fills in a behaviour-graph class description: name, parent and size, then the
// optional default, member and interface tables with their counts.
// src: reasoned name
extern "C" void FUN_1414ff350(void* info, const char* name, void* parent, uint32_t size,
                              void* reserved, uint32_t parentId, void* defaults, uint32_t flags,
                              void* members, uint32_t memberCount, void* interfaces,
                              void* attributes, uint32_t interfaceCount, uint32_t version);

// Initialises the class description of hkbStringCondition, which has one
// member, "conditionString".  src: STRING "hkbStringCondition"
void RegisterStringCondition()
{
    FUN_1414ff350(DAT_1465697e0, "hkbStringCondition", DAT_145b0abe0, 0x18,
                  NULL, 0, NULL, 0, DAT_142e5e300, 1, NULL, NULL, 0, 0);
}
}   // namespace f4m_142affce0

// @f4 0x142affd50
namespace f4m_142affd50 {
extern const char* DAT_146569830;
extern const char* DAT_146569838;
extern void* DAT_146569840;
extern void* DAT_146569848;
extern void* DAT_146569850;
extern unsigned __int64 DAT_146569858;
void* FUN_141de7700();
void FUN_141de76c0(void* apObject);
void FUN_141de76f0(void* apObject);

void FUN_142affd50()
{
	void* pType = FUN_141de7700();
	DAT_146569830 = "hkbStringCondition";
	DAT_146569838 = "!hkbStringCondition";
	DAT_146569840 = FUN_141de76c0;
	DAT_146569848 = FUN_141de76f0;
	DAT_146569850 = pType;
	DAT_146569858 = 0x18;
}
}   // namespace f4m_142affd50

// @f4 0x142affdb0
namespace f4m_142affdb0 {
extern unsigned char DAT_142e5e3e0[];
extern unsigned char DAT_146569860[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142affdb0()
{
    FUN_1414ff350(DAT_146569860, "hkFloat16Transform", 0, 24, 0, 0, 0, 0, DAT_142e5e3e0, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142affdb0

// @f4 0x142affe10
namespace f4m_142affe10 {
extern const char DAT_142e5e540[];
extern unsigned char DAT_1465698b0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, int);

void FUN_142affe10()
{
    FUN_1414ff350(DAT_1465698b0, "hkFourTransposedPointsf", 0, 48, 0, 0, 0, 0, DAT_142e5e540, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142affe10

// @f4 0x142affe70
namespace f4m_142affe70 {
extern unsigned char DAT_142e5e5a0[];
extern unsigned char DAT_142e5e6a8[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_146569900[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142affe70()
{
    FUN_1414ff350(DAT_146569900, "hkbTimerModifier", DAT_145b0a110, 120, 0, 0, 0, 0, DAT_142e5e5a0, 3, DAT_142e5e6a8, 0, 0, 1);
}
}   // namespace f4m_142affe70

// @f4 0x142affee0
namespace f4m_142affee0 {
extern const void* DAT_146569950;
extern const void* DAT_146569958;
extern void (*DAT_146569960)();
extern void (*DAT_146569968)();
extern void* DAT_146569970;
extern unsigned __int64 DAT_146569978;
extern char DAT_142ddea38[];
extern char DAT_142e5e708[];
void* FUN_141de78e0();
void FUN_141de78b0();
void FUN_141de78d0();

void FUN_142affee0()
{
	void* pResult = FUN_141de78e0();
	DAT_146569950 = DAT_142ddea38;
	DAT_146569958 = DAT_142e5e708;
	DAT_146569960 = FUN_141de78b0;
	DAT_146569968 = FUN_141de78d0;
	DAT_146569970 = pResult;
	DAT_146569978 = 0x78;
}
}   // namespace f4m_142affee0

// @f4 0x142afff40
namespace f4m_142afff40 {
extern unsigned char DAT_142e5e720[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146569980[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afff40()
{
    FUN_1414ff350(DAT_146569980, "hkbTimerModifierInternalState", DAT_145b06e30, 24, 0, 0, 0, 0, DAT_142e5e720, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afff40

// @f4 0x142afffb0
namespace f4m_142afffb0 {
void FUN_141de7920(void* object);
void FUN_141de7940(void* object);
void* FUN_141de7950();

struct TypeInfo_142afffb0
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142afffb0 DAT_1465699d0;

// Registers the Havok type info for hkbTimerModifierInternalState (src: STRING "hkbTimerModifierInternalState").
void FUN_142afffb0()
{
    void* classInfo = FUN_141de7950();
    DAT_1465699d0.name = "hkbTimerModifierInternalState";
    DAT_1465699d0.scopedName = "!hkbTimerModifierInternalState";
    DAT_1465699d0.finishLoaded = FUN_141de7920;
    DAT_1465699d0.cleanupLoaded = FUN_141de7940;
    DAT_1465699d0.classInfo = classInfo;
    DAT_1465699d0.size = 0x18;
}
}   // namespace f4m_142afffb0
