// src/f4staging/f4blk_142af0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142afc030
namespace f4m_142afc030 {
extern unsigned char DAT_142e50d60[];
extern unsigned char DAT_1465671c0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142afc030()
{
    FUN_1414ff350(DAT_1465671c0, "hkpStiffSpringConstraintDataAtoms", 0, 80, 0, 0, 0, 0, DAT_142e50d60, 3, 0, 0, 0, 1);
}
}   // namespace f4m_142afc030

// @f4 0x142afc0a0
namespace f4m_142afc0a0 {
extern unsigned char DAT_142e50dd8[];
extern unsigned char DAT_145b0bad0[];
extern unsigned char DAT_146567140[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afc0a0()
{
    FUN_1414ff350(DAT_146567140, "hkpStiffSpringConstraintData", DAT_145b0bad0, 112, 0, 0, 0, 0, DAT_142e50dd8, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afc0a0

// @f4 0x142afc110
namespace f4m_142afc110 {
struct HavokTypeInfo
{
    const char* name;
    const char* signature;
    void (*finishLoadedObject)(void*, int32_t);
    void (*cleanupLoadedObject)(void*);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo DAT_146567190;
void FUN_141de3420(void* object, int32_t finishing);
void DAT_141de3450(void* object);
const void* FUN_141de3460();

void FUN_142afc110()
{
    const void* vtable = FUN_141de3460();
    DAT_146567190.name = "hkpStiffSpringConstraintData";
    DAT_146567190.signature = "!hkpStiffSpringConstraintData";
    DAT_146567190.finishLoadedObject = FUN_141de3420;
    DAT_146567190.cleanupLoadedObject = DAT_141de3450;
    DAT_146567190.vtable = vtable;
    DAT_146567190.objectSize = 0x70;
}
}   // namespace f4m_142afc110

// @f4 0x142afc170
namespace f4m_142afc170 {
extern unsigned char DAT_142e50ff0[];
extern unsigned char DAT_142e51090[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_146567210[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142afc170()
{
    FUN_1414ff350(DAT_146567210, "hkbExtractRagdollPoseModifier", DAT_145b0a110, 96, 0, 0, 0, 0, DAT_142e50ff0, 4, DAT_142e51090, 0, 0, 1);
}
}   // namespace f4m_142afc170

// @f4 0x142afc1e0
namespace f4m_142afc1e0 {
extern const char* DAT_146567260;
extern const char* DAT_146567268;
extern void* DAT_146567270;
extern void* DAT_146567278;
extern void* DAT_146567280;
extern unsigned __int64 DAT_146567288;
void* FUN_141de3550();
void FUN_141de3520(void* apObject);
void FUN_141de3540(void* apObject);

void FUN_142afc1e0()
{
	void* pType = FUN_141de3550();
	DAT_146567260 = "hkbExtractRagdollPoseModifier";
	DAT_146567268 = "!hkbExtractRagdollPoseModifier";
	DAT_146567270 = FUN_141de3520;
	DAT_146567278 = FUN_141de3540;
	DAT_146567280 = pType;
	DAT_146567288 = 0x60;
}
}   // namespace f4m_142afc1e0

// @f4 0x142afc240
namespace f4m_142afc240 {
extern unsigned char DAT_142e511c0[];
extern unsigned char DAT_146565ce0[];
extern unsigned char DAT_146567290[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afc240()
{
    FUN_1414ff350(DAT_146567290, "hkbExtrapolatingTransitionEffect", DAT_146565ce0, 688, 0, 0, 0, 0, DAT_142e511c0, 11, 0, 0, 0, 0);
}
}   // namespace f4m_142afc240

// @f4 0x142afc2b0
namespace f4m_142afc2b0 {
extern const char* DAT_1465672e0;
extern const char* DAT_1465672e8;
extern void* DAT_1465672f0;
extern void* DAT_1465672f8;
extern void* DAT_146567300;
extern unsigned __int64 DAT_146567308;
void* FUN_141de35c0();
void FUN_141de3590(void* apObject);
void FUN_141de35b0(void* apObject);

void FUN_142afc2b0()
{
	void* pType = FUN_141de35c0();
	DAT_1465672e0 = "hkbExtrapolatingTransitionEffect";
	DAT_1465672e8 = "!hkbExtrapolatingTransitionEffect";
	DAT_1465672f0 = FUN_141de3590;
	DAT_1465672f8 = FUN_141de35b0;
	DAT_146567300 = pType;
	DAT_146567308 = 0x2b0;
}
}   // namespace f4m_142afc2b0

// @f4 0x142afc310
namespace f4m_142afc310 {
extern unsigned char DAT_142e515b0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146567310[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142afc310()
{
    FUN_1414ff350(DAT_146567310, "hkbExtrapolatingTransitionEffectInternalState", DAT_145b06e30, 384, 0, 0, 0, 0, DAT_142e515b0, 11, 0, 0, 0, 1);
}
}   // namespace f4m_142afc310

// @f4 0x142afc380
namespace f4m_142afc380 {
extern const char* DAT_146567360;
extern const char* DAT_146567368;
extern void* DAT_146567370;
extern void* DAT_146567378;
extern void* DAT_146567380;
extern unsigned __int64 DAT_146567388;
void* FUN_141de3920();
void FUN_141de38e0(void* apObject);
void FUN_141de3910(void* apObject);

void FUN_142afc380()
{
	void* pType = FUN_141de3920();
	DAT_146567360 = "hkbExtrapolatingTransitionEffectInternalState";
	DAT_146567368 = "!hkbExtrapolatingTransitionEffectInternalState";
	DAT_146567370 = FUN_141de38e0;
	DAT_146567378 = FUN_141de3910;
	DAT_146567380 = pType;
	DAT_146567388 = 0x180;
}
}   // namespace f4m_142afc380

// @f4 0x142afc3e0
namespace f4m_142afc3e0 {
extern unsigned char DAT_142e51b20[];
extern unsigned char DAT_142e51bc0[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_1465673e0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142afc3e0()
{
    FUN_1414ff350(DAT_1465673e0, "hkbFootIkControlsModifier", DAT_145b0a110, 224, 0, 0, 0, 0, DAT_142e51b20, 4, DAT_142e51bc0, 0, 0, 1);
}
}   // namespace f4m_142afc3e0

// @f4 0x142afc450
namespace f4m_142afc450 {
extern unsigned char DAT_142e51950[];
extern unsigned char DAT_142e51a40[];
extern unsigned char DAT_146567390[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142afc450()
{
    FUN_1414ff350(DAT_146567390, "hkbFootIkControlsModifierLeg", 0, 48, 0, 0, 0, 0, DAT_142e51950, 6, DAT_142e51a40, 0, 0, 1);
}
}   // namespace f4m_142afc450

// @f4 0x142afc4c0
namespace f4m_142afc4c0 {
extern const void* DAT_146567430;
extern const void* DAT_146567438;
extern void (*DAT_146567440)();
extern void (*DAT_146567448)();
extern void* DAT_146567450;
extern unsigned __int64 DAT_146567458;
extern char DAT_142ddc998[];
extern char DAT_142e51f88[];
void* FUN_141de3c10();
void FUN_141de3be0();
void FUN_141de3c00();

void FUN_142afc4c0()
{
	void* pResult = FUN_141de3c10();
	DAT_146567430 = DAT_142ddc998;
	DAT_146567438 = DAT_142e51f88;
	DAT_146567440 = FUN_141de3be0;
	DAT_146567448 = FUN_141de3c00;
	DAT_146567450 = pResult;
	DAT_146567458 = 0xe0;
}
}   // namespace f4m_142afc4c0

// @f4 0x142afc520
namespace f4m_142afc520 {
extern unsigned char DAT_142e52030[];
extern unsigned char DAT_1465674b0[];
extern unsigned char DAT_14656e620[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142afc520()
{
    FUN_1414ff350(DAT_1465674b0, "hknpConvexPolytopeShape", DAT_14656e620, 80, 0, 0, 0, 0, DAT_142e52030, 3, 0, 0, 0, 1);
}
}   // namespace f4m_142afc520

// @f4 0x142afc590
namespace f4m_142afc590 {
extern unsigned char DAT_142e51fb0[];
extern unsigned char DAT_146567460[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afc590()
{
    FUN_1414ff350(DAT_146567460, "hknpConvexPolytopeShapeFace", 0, 4, 0, 0, 0, 0, DAT_142e51fb0, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142afc590

// @f4 0x142afc5f0
namespace f4m_142afc5f0 {
extern const void* DAT_146567500;
extern const void* DAT_146567508;
extern void (*DAT_146567510)();
extern void (*DAT_146567518)();
extern void* DAT_146567520;
extern unsigned __int64 DAT_146567528;
extern char DAT_142e52110[];
extern char DAT_142e52128[];
void* FUN_141de3e10();
void FUN_141de3de0();
void FUN_141de3e00();

void FUN_142afc5f0()
{
	void* pResult = FUN_141de3e10();
	DAT_146567500 = DAT_142e52110;
	DAT_146567508 = DAT_142e52128;
	DAT_146567510 = FUN_141de3de0;
	DAT_146567518 = FUN_141de3e00;
	DAT_146567520 = pResult;
	DAT_146567528 = 0x50;
}
}   // namespace f4m_142afc5f0

// @f4 0x142afc650
namespace f4m_142afc650 {
extern uint64_t DAT_1438579a0;
extern uint64_t DAT_143857c18;

void FUN_142afc650()
{
    DAT_143857c18 = DAT_1438579a0;
}
}   // namespace f4m_142afc650

// @f4 0x142afc660
namespace f4m_142afc660 {
extern unsigned char DAT_142e52170[];
extern unsigned char DAT_142e52d80[];
extern unsigned char DAT_1438579b0[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_1465675d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142afc660()
{
    FUN_1414ff350(DAT_1465675d0, "hkbFootIkModifier", DAT_145b0a110, 224, 0, 0, DAT_142e52170, 1, DAT_1438579b0, 20, DAT_142e52d80, 0, 0, 4);
}
}   // namespace f4m_142afc660

// @f4 0x142afc6e0
namespace f4m_142afc6e0 {
extern unsigned char DAT_142e529c0[];
extern unsigned char DAT_146567580[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142afc6e0()
{
    FUN_1414ff350(DAT_146567580, "hkbFootIkModifierInternalLegData", 0, 32, 0, 0, 0, 0, DAT_142e529c0, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142afc6e0

// @f4 0x142afc750
namespace f4m_142afc750 {
extern unsigned char DAT_142e52650[];
extern const char DAT_142e52900[];
extern unsigned char DAT_146567530[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void FUN_142afc750()
{
    FUN_1414ff350(DAT_146567530, "hkbFootIkModifierLeg", 0, 144, 0, 0, 0, 0, DAT_142e52650, 17, DAT_142e52900, 0, 0, 2);
}
}   // namespace f4m_142afc750

// @f4 0x142afc7c0
namespace f4m_142afc7c0 {
extern const void* DAT_146567620;
extern const void* DAT_146567628;
extern void (*DAT_146567630)();
extern void (*DAT_146567638)();
extern void* DAT_146567640;
extern unsigned __int64 DAT_146567648;
extern char DAT_142ddd6e8[];
extern char DAT_142e533b8[];
void* FUN_141de3f20();
void FUN_141de3ef0();
void FUN_141de3f10();

void FUN_142afc7c0()
{
	void* pResult = FUN_141de3f20();
	DAT_146567620 = DAT_142ddd6e8;
	DAT_146567628 = DAT_142e533b8;
	DAT_146567630 = FUN_141de3ef0;
	DAT_146567638 = FUN_141de3f10;
	DAT_146567640 = pResult;
	DAT_146567648 = 0xe0;
}
}   // namespace f4m_142afc7c0

// @f4 0x142afc820
namespace f4m_142afc820 {
extern unsigned char DAT_142e533d0[];
extern unsigned char DAT_142e536e0[];
extern unsigned char DAT_142e53840[];
extern unsigned char DAT_145b07b10[];
extern unsigned char DAT_146567650[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142afc820()
{
    FUN_1414ff350(DAT_146567650, "hkbGeneratorTransitionEffect", DAT_145b07b10, 216, 0, 0, DAT_142e536e0, 3, DAT_142e533d0, 15, DAT_142e53840, 0, 0, 3);
}
}   // namespace f4m_142afc820

// @f4 0x142afc8a0
namespace f4m_142afc8a0 {
extern const char* DAT_1465676a0;
extern const char* DAT_1465676a8;
extern void* DAT_1465676b0;
extern void* DAT_1465676b8;
extern void* DAT_1465676c0;
extern unsigned __int64 DAT_1465676c8;
void* FUN_141de4100();
void FUN_141de40d0(void* apObject);
void FUN_141de40f0(void* apObject);

void FUN_142afc8a0()
{
	void* pType = FUN_141de4100();
	DAT_1465676a0 = "hkbGeneratorTransitionEffect";
	DAT_1465676a8 = "!hkbGeneratorTransitionEffect";
	DAT_1465676b0 = FUN_141de40d0;
	DAT_1465676b8 = FUN_141de40f0;
	DAT_1465676c0 = pType;
	DAT_1465676c8 = 0xd8;
}
}   // namespace f4m_142afc8a0

// @f4 0x142afc900
namespace f4m_142afc900 {
extern unsigned char DAT_143857e90[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_1465676d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142afc900()
{
    FUN_1414ff350(DAT_1465676d0, "hkbGeneratorTransitionEffectInternalState", DAT_145b06e30, 40, 0, 0, 0, 0, DAT_143857e90, 10, 0, 0, 0, 1);
}
}   // namespace f4m_142afc900

// @f4 0x142afc970
namespace f4m_142afc970 {
extern void* DAT_143833928;
extern void* DAT_143857e78;
extern void* DAT_143857e80;
extern void* DAT_143857f40;
extern void* DAT_143857f90;
extern void* DAT_143858008;

void* FUN_142afc970()
{
    DAT_143857f40 = DAT_143857e80;
    DAT_143857f90 = DAT_143833928;
    DAT_143858008 = DAT_143857e78;
    return DAT_143857e78;
}
}   // namespace f4m_142afc970

// @f4 0x142afc9a0
namespace f4m_142afc9a0 {
extern uint64_t DAT_146567748;
extern const char* DAT_146567720;
extern void* DAT_146567740;
extern const char* DAT_146567728;
extern void (*DAT_146567730)();
extern void (*DAT_146567738)();

void* FUN_141de4170();
void DAT_141de4140();
void DAT_141de4160();

// Fills a global class descriptor record.
void FUN_142afc9a0()
{
    void* parent = FUN_141de4170();
    DAT_146567748 = 0x28;
    DAT_146567720 = "hkbGeneratorTransitionEffectInternalState";
    DAT_146567728 = "!hkbGeneratorTransitionEffectInternalState";
    DAT_146567730 = DAT_141de4140;
    DAT_146567738 = DAT_141de4160;
    DAT_146567740 = parent;
}
}   // namespace f4m_142afc9a0

// @f4 0x142afca00
namespace f4m_142afca00 {
extern unsigned char DAT_142e53e50[];
extern unsigned char DAT_142e53e38[];
extern unsigned char DAT_146567750[];
extern unsigned char DAT_145b0a110[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142afca00()
{
    FUN_1414ff350(DAT_146567750, "hkbGetHandleOnBoneModifier", DAT_145b0a110, 112, 0, 0, 0, 0, DAT_142e53e50, 4, DAT_142e53e38, 0, 0, 0);
}
}   // namespace f4m_142afca00

// @f4 0x142afca70
namespace f4m_142afca70 {
// Havok's per-class type information record.
struct hkTypeInfo
{
    const char* typeName;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int finishing);
    void (*cleanupLoadedObject)(void* object);
    const void* vtable;
    unsigned __int64 size;
};

extern hkTypeInfo DAT_1465677a0;
const void* FUN_141de41e0();
void FUN_141de41b0(void* object, int finishing);
void FUN_141de41d0(void* object);

// src: string ("hkbGetHandleOnBoneModifier" type info registration)
void InitTypeInfo_hkbGetHandleOnBoneModifier()
{
    const void* vtable = FUN_141de41e0();
    DAT_1465677a0.typeName = "hkbGetHandleOnBoneModifier";
    DAT_1465677a0.scopedName = "!hkbGetHandleOnBoneModifier";
    DAT_1465677a0.finishLoadedObject = FUN_141de41b0;
    DAT_1465677a0.cleanupLoadedObject = FUN_141de41d0;
    DAT_1465677a0.vtable = vtable;
    DAT_1465677a0.size = 0x70;
}
}   // namespace f4m_142afca70

// @f4 0x142afcad0
namespace f4m_142afcad0 {
extern unsigned char DAT_142e54140[];
extern const char DAT_142e544c0[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_1465677d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void FUN_142afcad0()
{
    FUN_1414ff350(DAT_1465677d0, "hkbGetUpModifier", DAT_145b0a110, 144, 0, 0, 0, 0, DAT_142e54140, 9, DAT_142e544c0, 0, 0, 2);
}
}   // namespace f4m_142afcad0

// @f4 0x142afcb40
namespace f4m_142afcb40 {
extern const void* DAT_146567820;
extern const void* DAT_146567828;
extern void (*DAT_146567830)();
extern void (*DAT_146567838)();
extern void* DAT_146567840;
extern unsigned __int64 DAT_146567848;
extern char DAT_142ddebf8[];
extern char DAT_142e54668[];
void* FUN_141de4250();
void FUN_141de4220();
void FUN_141de4240();

void FUN_142afcb40()
{
	void* pResult = FUN_141de4250();
	DAT_146567820 = DAT_142ddebf8;
	DAT_146567828 = DAT_142e54668;
	DAT_146567830 = FUN_141de4220;
	DAT_146567838 = FUN_141de4240;
	DAT_146567840 = pResult;
	DAT_146567848 = 0x90;
}
}   // namespace f4m_142afcb40

// @f4 0x142afcba0
namespace f4m_142afcba0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_142e54680[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146567850[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142afcba0()
{
    FUN_1414ff350(DAT_146567850, "hkbGetUpModifierInternalState", DAT_145b06e30, 32,
                  0, 0, 0, 0, DAT_142e54680, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142afcba0

// @f4 0x142afcc10
namespace f4m_142afcc10 {
extern const char* DAT_1465678a0;
extern const char* DAT_1465678a8;
extern void* DAT_1465678b0;
extern void* DAT_1465678b8;
extern void* DAT_1465678c0;
extern unsigned __int64 DAT_1465678c8;
void* FUN_141de42c0();
void FUN_141de4290(void* apObject);
void FUN_141de42b0(void* apObject);

void FUN_142afcc10()
{
	void* pType = FUN_141de42c0();
	DAT_1465678a0 = "hkbGetUpModifierInternalState";
	DAT_1465678a8 = "!hkbGetUpModifierInternalState";
	DAT_1465678b0 = FUN_141de4290;
	DAT_1465678b8 = FUN_141de42b0;
	DAT_1465678c0 = pType;
	DAT_1465678c8 = 0x20;
}
}   // namespace f4m_142afcc10

// @f4 0x142afcc70
namespace f4m_142afcc70 {
extern unsigned char DAT_142e547f0[];
extern unsigned char DAT_142e54840[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_1465678d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142afcc70()
{
    FUN_1414ff350(DAT_1465678d0, "hkbGetWorldFromModelModifier", DAT_145b0a110, 128, 0, 0, 0, 0, DAT_142e547f0, 2, DAT_142e54840, 0, 0, 0);
}
}   // namespace f4m_142afcc70

// @f4 0x142afcce0
namespace f4m_142afcce0 {
extern const void* DAT_146567920;
extern const void* DAT_146567928;
extern void (*DAT_146567930)();
extern void (*DAT_146567938)();
extern void* DAT_146567940;
extern unsigned __int64 DAT_146567948;
extern char DAT_142e548c8[];
extern char DAT_142e548e8[];
void* FUN_141de43f0();
void FUN_141de43c0();
void FUN_141de43e0();

void FUN_142afcce0()
{
	void* pResult = FUN_141de43f0();
	DAT_146567920 = DAT_142e548c8;
	DAT_146567928 = DAT_142e548e8;
	DAT_146567930 = FUN_141de43c0;
	DAT_146567938 = FUN_141de43e0;
	DAT_146567940 = pResult;
	DAT_146567948 = 0x80;
}
}   // namespace f4m_142afcce0

// @f4 0x142afcd40
namespace f4m_142afcd40 {
extern unsigned char DAT_142e54910[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146567950[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afcd40()
{
    FUN_1414ff350(DAT_146567950, "hkbGetWorldFromModelModifierInternalState", DAT_145b06e30, 48, 0, 0, 0, 0, DAT_142e54910, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142afcd40

// @f4 0x142afcdb0
namespace f4m_142afcdb0 {
struct HavokTypeInfo
{
    const char* name;
    const char* signature;
    void (*finishLoadedObject)(void*, int32_t);
    void (*cleanupLoadedObject)(void*);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo DAT_1465679a0;
void FUN_141de4430(void* object, int32_t finishing);
void FUN_141de4450(void* object);
const void* FUN_141de4460();

void FUN_142afcdb0()
{
    const void* vtable = FUN_141de4460();
    DAT_1465679a0.name = "hkbGetWorldFromModelModifierInternalState";
    DAT_1465679a0.signature = "!hkbGetWorldFromModelModifierInternalState";
    DAT_1465679a0.finishLoadedObject = FUN_141de4430;
    DAT_1465679a0.cleanupLoadedObject = FUN_141de4450;
    DAT_1465679a0.vtable = vtable;
    DAT_1465679a0.objectSize = 0x30;
}
}   // namespace f4m_142afcdb0

// @f4 0x142afce10
namespace f4m_142afce10 {
extern unsigned char DAT_142e54b50[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_146567a20[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afce10()
{
    FUN_1414ff350(DAT_146567a20, "hkbHandIkControlsModifier", DAT_145b0a110, 104, 0, 0, 0, 0, DAT_142e54b50, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afce10

// @f4 0x142afce80
namespace f4m_142afce80 {
extern unsigned char DAT_142e54aa0[];
extern unsigned char DAT_142e54b18[];
extern unsigned char DAT_1465679d0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142afce80()
{
    FUN_1414ff350(DAT_1465679d0, "hkbHandIkControlsModifierHand", 0, 112, 0, 0, 0, 0, DAT_142e54aa0, 3, DAT_142e54b18, 0, 0, 0);
}
}   // namespace f4m_142afce80

// @f4 0x142afcef0
namespace f4m_142afcef0 {
extern const void* DAT_146567a70;
extern const void* DAT_146567a78;
extern void (*DAT_146567a80)();
extern void (*DAT_146567a88)();
extern void* DAT_146567a90;
extern unsigned __int64 DAT_146567a98;
extern char DAT_142e54cc0[];
extern char DAT_142e54ce0[];
void* FUN_141de45c0();
void FUN_141de4590();
void FUN_141de45b0();

void FUN_142afcef0()
{
	void* pResult = FUN_141de45c0();
	DAT_146567a70 = DAT_142e54cc0;
	DAT_146567a78 = DAT_142e54ce0;
	DAT_146567a80 = FUN_141de4590;
	DAT_146567a88 = FUN_141de45b0;
	DAT_146567a90 = pResult;
	DAT_146567a98 = 0x68;
}
}   // namespace f4m_142afcef0

// @f4 0x142afcf50
namespace f4m_142afcf50 {
extern uint64_t DAT_14383e608;
extern uint64_t DAT_143858228;

void FUN_142afcf50()
{
    DAT_143858228 = DAT_14383e608;
}
}   // namespace f4m_142afcf50

// @f4 0x142afcf60
namespace f4m_142afcf60 {
extern unsigned char DAT_142e553d8[];
extern unsigned char DAT_1438581f0[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_146567af0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142afcf60()
{
    FUN_1414ff350(DAT_146567af0, "hkbHandIkModifier", DAT_145b0a110, 128, 0, 0, 0, 0, DAT_1438581f0, 3, DAT_142e553d8, 0, 0, 0);
}
}   // namespace f4m_142afcf60

// @f4 0x142afcfd0
namespace f4m_142afcfd0 {
extern unsigned char DAT_142e550f0[];
extern const char DAT_142e55320[];
extern unsigned char DAT_146567aa0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void FUN_142afcfd0()
{
    FUN_1414ff350(DAT_146567aa0, "hkbHandIkModifierHand", 0, 96, 0, 0, 0, 0, DAT_142e550f0, 14, DAT_142e55320, 0, 0, 4);
}
}   // namespace f4m_142afcfd0
