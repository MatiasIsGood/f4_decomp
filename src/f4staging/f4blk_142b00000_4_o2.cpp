// src/f4staging/f4blk_142b00000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b04020
namespace f4m_142b04020 {
extern const char* DAT_14656c4c0;
extern const char* DAT_14656c4c8;
extern void* DAT_14656c4d0;
extern void* DAT_14656c4d8;
extern void* DAT_14656c4e0;
extern unsigned __int64 DAT_14656c4e8;
void* FUN_141dee020();
void FUN_141dedff0(void* apObject);
void FUN_141dee010(void* apObject);

void FUN_142b04020()
{
	void* pType = FUN_141dee020();
	DAT_14656c4c0 = "hkbCustomTestGeneratorBoneTypes";
	DAT_14656c4c8 = "!hkbCustomTestGeneratorBoneTypes";
	DAT_14656c4d0 = FUN_141dedff0;
	DAT_14656c4d8 = FUN_141dee010;
	DAT_14656c4e0 = pType;
	DAT_14656c4e8 = 0x5c0;
}
}   // namespace f4m_142b04020

// @f4 0x142b04080
namespace f4m_142b04080 {
extern unsigned char DAT_142e68250[];
extern unsigned char DAT_142e684e0[];
extern unsigned char DAT_14656c370[];
extern unsigned char DAT_14656c3f0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, void*, int, uint32_t);

void FUN_142b04080()
{
    FUN_1414ff350(DAT_14656c370, "hkbCustomTestGenerator", DAT_14656c3f0, 1680, 0, 0, 0, 0, DAT_142e68250, 2, 0, DAT_142e684e0, 0, 4);
}
}   // namespace f4m_142b04080

// @f4 0x142b040f0
namespace f4m_142b040f0 {
extern unsigned char DAT_142e6b2c0[];
extern unsigned char DAT_14385bb20[];
extern unsigned char DAT_14656c4f0[];
extern unsigned char DAT_14656c6f0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b040f0()
{
    FUN_1414ff350(DAT_14656c4f0, "hkbCustomTestGeneratorComplexTypes", DAT_14656c6f0, 384, 0, 0, DAT_142e6b2c0, 2, DAT_14385bb20, 29, 0, 0, 0, 0);
}
}   // namespace f4m_142b040f0

// @f4 0x142b04160
namespace f4m_142b04160 {
extern void* DAT_14385b8c0;
extern void* DAT_14385b8c8;
extern void* DAT_14385bbd0;
extern void* DAT_14385bbf8;
extern void* DAT_14385bc20;
extern void* DAT_14385bc48;
extern void* DAT_14385bc70;
extern void* DAT_14385bc98;
extern void* DAT_14385bcc0;
extern void* DAT_14385bce8;
extern void* DAT_14385bd10;
extern void* DAT_14385bd38;
extern void* DAT_14385bd60;
extern void* DAT_14385bd88;
extern void* DAT_14385bdb0;
extern void* DAT_14385bdd8;
extern void* DAT_14385be00;
extern void* DAT_14385be28;
extern void* DAT_14385be50;
extern void* DAT_14385be78;
extern void* DAT_14385bea0;
extern void* DAT_14385bec8;
extern void* DAT_14385bef0;
extern void* DAT_14385bf18;
extern void* DAT_14385bf40;
extern void* DAT_14385bf68;

void* FUN_142b04160()
{
    DAT_14385bbd0 = DAT_14385b8c0;
    DAT_14385bbf8 = DAT_14385b8c0;
    DAT_14385bc20 = DAT_14385b8c0;
    DAT_14385bc48 = DAT_14385b8c0;
    DAT_14385bc70 = DAT_14385b8c0;
    DAT_14385bc98 = DAT_14385b8c0;
    DAT_14385bcc0 = DAT_14385b8c0;
    DAT_14385bce8 = DAT_14385b8c0;
    DAT_14385bd10 = DAT_14385b8c0;
    DAT_14385bd38 = DAT_14385b8c0;
    DAT_14385bd60 = DAT_14385b8c0;
    DAT_14385bd88 = DAT_14385b8c0;
    DAT_14385bdb0 = DAT_14385b8c8;
    DAT_14385bdd8 = DAT_14385b8c8;
    DAT_14385be00 = DAT_14385b8c8;
    DAT_14385be28 = DAT_14385b8c8;
    DAT_14385be50 = DAT_14385b8c8;
    DAT_14385be78 = DAT_14385b8c8;
    DAT_14385bea0 = DAT_14385b8c8;
    DAT_14385bec8 = DAT_14385b8c8;
    DAT_14385bef0 = DAT_14385b8c8;
    DAT_14385bf18 = DAT_14385b8c8;
    DAT_14385bf40 = DAT_14385b8c8;
    DAT_14385bf68 = DAT_14385b8c8;
    return DAT_14385b8c8;
}
}   // namespace f4m_142b04160

// @f4 0x142b04220
namespace f4m_142b04220 {
extern const void* DAT_14656c540;
extern const void* DAT_14656c548;
extern void (*DAT_14656c550)();
extern void (*DAT_14656c558)();
extern void* DAT_14656c560;
extern unsigned __int64 DAT_14656c568;
extern char DAT_142e6d480[];
extern char DAT_142e6d4a8[];
void* FUN_141dee080();
void FUN_141dee050();
void FUN_141dee070();

void FUN_142b04220()
{
	void* pResult = FUN_141dee080();
	DAT_14656c540 = DAT_142e6d480;
	DAT_14656c548 = DAT_142e6d4a8;
	DAT_14656c550 = FUN_141dee050;
	DAT_14656c558 = FUN_141dee070;
	DAT_14656c560 = pResult;
	DAT_14656c568 = 0x180;
}
}   // namespace f4m_142b04220

// @f4 0x142b04280
namespace f4m_142b04280 {
extern unsigned char DAT_142e6acb0[];
extern unsigned char DAT_1465688f0[];
extern unsigned char DAT_14656c570[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b04280()
{
    FUN_1414ff350(DAT_14656c570, "hkbCustomTestGeneratorHiddenTypes", DAT_1465688f0, 152, 0, 0, 0, 0, DAT_142e6acb0, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b04280

// @f4 0x142b042f0
namespace f4m_142b042f0 {
extern const void* DAT_14656c5c0;
extern const void* DAT_14656c5c8;
extern void (*DAT_14656c5d0)();
extern void (*DAT_14656c5d8)();
extern void* DAT_14656c5e0;
extern unsigned __int64 DAT_14656c5e8;
extern char DAT_142e6d4d0[];
extern char DAT_142e6d4f8[];
void* FUN_141dee0e0();
void FUN_141dee0b0();
void FUN_141dee0d0();

void FUN_142b042f0()
{
	void* pResult = FUN_141dee0e0();
	DAT_14656c5c0 = DAT_142e6d4d0;
	DAT_14656c5c8 = DAT_142e6d4f8;
	DAT_14656c5d0 = FUN_141dee0b0;
	DAT_14656c5d8 = FUN_141dee0d0;
	DAT_14656c5e0 = pResult;
	DAT_14656c5e8 = 0x98;
}
}   // namespace f4m_142b042f0

// @f4 0x142b04350
namespace f4m_142b04350 {
extern unsigned char DAT_142e69370[];
extern unsigned char DAT_14656c4f0[];
extern unsigned char DAT_14656c670[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b04350()
{
    FUN_1414ff350(DAT_14656c670, "hkbCustomTestGeneratorNestedTypesBase", DAT_14656c4f0, 704, 0, 0, 0, 0, DAT_142e69370, 23, 0, 0, 0, 0);
}
}   // namespace f4m_142b04350

// @f4 0x142b043c0
namespace f4m_142b043c0 {
extern const char* DAT_14656c6c0;
extern const char* DAT_14656c6c8;
extern void* DAT_14656c6d0;
extern void* DAT_14656c6d8;
extern void* DAT_14656c6e0;
extern unsigned __int64 DAT_14656c6e8;
void* FUN_141dee1a0();
void FUN_141dee170(void* apObject);
void FUN_141dee190(void* apObject);

void FUN_142b043c0()
{
	void* pType = FUN_141dee1a0();
	DAT_14656c6c0 = "hkbCustomTestGeneratorNestedTypesBase";
	DAT_14656c6c8 = "!hkbCustomTestGeneratorNestedTypesBase";
	DAT_14656c6d0 = FUN_141dee170;
	DAT_14656c6d8 = FUN_141dee190;
	DAT_14656c6e0 = pType;
	DAT_14656c6e8 = 0x2c0;
}
}   // namespace f4m_142b043c0

// @f4 0x142b04420
namespace f4m_142b04420 {
extern unsigned char DAT_142e68990[];
extern unsigned char DAT_14656c5f0[];
extern unsigned char DAT_14656c670[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b04420()
{
    FUN_1414ff350(DAT_14656c5f0, "hkbCustomTestGeneratorNestedTypes", DAT_14656c670, 1424, 0, 0, 0, 0, DAT_142e68990, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b04420

// @f4 0x142b04490
namespace f4m_142b04490 {
extern const char* DAT_14656c640;
extern const char* DAT_14656c648;
extern void* DAT_14656c650;
extern void* DAT_14656c658;
extern void* DAT_14656c660;
extern unsigned __int64 DAT_14656c668;
void* FUN_141dee140();
void FUN_141dee110(void* apObject);
void FUN_141dee130(void* apObject);

void FUN_142b04490()
{
	void* pType = FUN_141dee140();
	DAT_14656c640 = "hkbCustomTestGeneratorNestedTypes";
	DAT_14656c648 = "!hkbCustomTestGeneratorNestedTypes";
	DAT_14656c650 = FUN_141dee110;
	DAT_14656c658 = FUN_141dee130;
	DAT_14656c660 = pType;
	DAT_14656c668 = 0x590;
}
}   // namespace f4m_142b04490

// @f4 0x142b044f0
namespace f4m_142b044f0 {
extern unsigned char DAT_142e6a7c0[];
extern unsigned char DAT_142e6af40[];
extern unsigned char DAT_14656c570[];
extern unsigned char DAT_14656c6f0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142b044f0()
{
    FUN_1414ff350(DAT_14656c6f0, "hkbCustomTestGeneratorSimpleTypes", DAT_14656c570, 256, 0, 0, 0, 0, DAT_142e6a7c0, 29, DAT_142e6af40, 0, 0, 0);
}
}   // namespace f4m_142b044f0

// @f4 0x142b04560
namespace f4m_142b04560 {
extern const void* DAT_14656c740;
extern const void* DAT_14656c748;
extern void (*DAT_14656c750)();
extern void (*DAT_14656c758)();
extern void* DAT_14656c760;
extern unsigned __int64 DAT_14656c768;
extern char DAT_142e6d5c0[];
extern char DAT_142e6d5e8[];
void* FUN_141dee200();
void FUN_141dee1d0();
void FUN_141dee1f0();

void FUN_142b04560()
{
	void* pResult = FUN_141dee200();
	DAT_14656c740 = DAT_142e6d5c0;
	DAT_14656c748 = DAT_142e6d5e8;
	DAT_14656c750 = FUN_141dee1d0;
	DAT_14656c758 = FUN_141dee1f0;
	DAT_14656c760 = pResult;
	DAT_14656c768 = 0x100;
}
}   // namespace f4m_142b04560

// @f4 0x142b045c0
namespace f4m_142b045c0 {
extern const char* DAT_14656c3c0;
extern const char* DAT_14656c3c8;
extern void* DAT_14656c3d0;
extern void* DAT_14656c3d8;
extern void* DAT_14656c3e0;
extern unsigned __int64 DAT_14656c3e8;
void* FUN_141dedf60();
void FUN_141dedf30(void* apObject);
void FUN_141dedf50(void* apObject);

void FUN_142b045c0()
{
	void* pType = FUN_141dedf60();
	DAT_14656c3c0 = "hkbCustomTestGenerator";
	DAT_14656c3c8 = "!hkbCustomTestGenerator";
	DAT_14656c3d0 = FUN_141dedf30;
	DAT_14656c3d8 = FUN_141dedf50;
	DAT_14656c3e0 = pType;
	DAT_14656c3e8 = 0x690;
}
}   // namespace f4m_142b045c0

// @f4 0x142b04620
namespace f4m_142b04620 {
extern unsigned char DAT_1465674b0[];
extern unsigned char DAT_14656c770[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, uint32_t);

void FUN_142b04620()
{
    FUN_1414ff350(DAT_14656c770, "hknpTriangleShape", DAT_1465674b0, 80, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1);
}
}   // namespace f4m_142b04620

// @f4 0x142b04680
namespace f4m_142b04680 {
extern const void* DAT_14656c7c0;
extern const void* DAT_14656c7c8;
extern void (*DAT_14656c7d0)();
extern void (*DAT_14656c7d8)();
extern void* DAT_14656c7e0;
extern unsigned __int64 DAT_14656c7e8;
extern char DAT_142e6d610[];
extern char DAT_142e6d628[];
void* FUN_141dee2e0();
void FUN_141dee2b0();
void FUN_141dee2d0();

void FUN_142b04680()
{
	void* pResult = FUN_141dee2e0();
	DAT_14656c7c0 = DAT_142e6d610;
	DAT_14656c7c8 = DAT_142e6d628;
	DAT_14656c7d0 = FUN_141dee2b0;
	DAT_14656c7d8 = FUN_141dee2d0;
	DAT_14656c7e0 = pResult;
	DAT_14656c7e8 = 0x50;
}
}   // namespace f4m_142b04680

// @f4 0x142b046e0
namespace f4m_142b046e0 {
extern unsigned char DAT_142e6d7a0[];
extern unsigned char DAT_142e6d7d0[];
extern unsigned char DAT_14656c7f0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b046e0()
{
    FUN_1414ff350(DAT_14656c7f0, "hkcdFourAabb", 0, 96, 0, 0, DAT_142e6d7a0, 1, DAT_142e6d7d0, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142b046e0

// @f4 0x142b04750
namespace f4m_142b04750 {
extern unsigned char DAT_142e6da80[];
extern unsigned char DAT_142e6dd60[];
extern unsigned char DAT_145b0ab30[];
extern unsigned char DAT_14656c9d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b04750()
{
    FUN_1414ff350(DAT_14656c9d0, "hkcdStaticMeshTreeBase", DAT_145b0ab30, 112, 0, 0, DAT_142e6da80, 1, DAT_142e6dd60, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142b04750

// @f4 0x142b047c0
namespace f4m_142b047c0 {
extern unsigned char DAT_142e6dd10[];
extern unsigned char DAT_142e6dd38[];
extern unsigned char DAT_14656c980[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b047c0()
{
    FUN_1414ff350(DAT_14656c980, "hkcdStaticMeshTreeBasePrimitive", 0, 4, 0, 0, DAT_142e6dd10, 1, DAT_142e6dd38, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b047c0

// @f4 0x142b04830
namespace f4m_142b04830 {
extern unsigned char DAT_142e6ded0[];
extern unsigned char DAT_14656ca20[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b04830()
{
    FUN_1414ff350(DAT_14656ca20, "hkcdStaticMeshTreeBasePrimitiveDataRunBaseunsignedshort", 0, 4, 0, 0, 0, 0, DAT_142e6ded0, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b04830

// @f4 0x142b04890
namespace f4m_142b04890 {
extern unsigned char DAT_142e6dab8[];
extern unsigned char DAT_142e6dae0[];
extern unsigned char DAT_145b0aae0[];
extern unsigned char DAT_14656c930[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b04890()
{
    FUN_1414ff350(DAT_14656c930, "hkcdStaticMeshTreeBaseSection", DAT_145b0aae0, 96, 0, 0, DAT_142e6dab8, 1, DAT_142e6dae0, 12, 0, 0, 0, 3);
}
}   // namespace f4m_142b04890

// @f4 0x142b04900
namespace f4m_142b04900 {
extern unsigned char DAT_142e6dea0[];
extern unsigned char DAT_14656c8e0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b04900()
{
    FUN_1414ff350(DAT_14656c8e0, "hkcdStaticMeshTreeBaseSectionDataRuns", 0, 4, 0, 0, 0, 0, DAT_142e6dea0, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b04900

// @f4 0x142b04960
namespace f4m_142b04960 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass DAT_14656c890;
extern const hkClassMember DAT_142e6de78;

hkClass* FUN_1414ff350(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
    const hkClassInterface* interfaces, int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
    const hkClassMember* members, int32_t memberCount, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void FUN_142b04960()
{
    FUN_1414ff350(&DAT_14656c890, "hkcdStaticMeshTreeBaseSectionPrimitives", 0, 4,
        0, 0, 0, 0, &DAT_142e6de78, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b04960

// @f4 0x142b049c0
namespace f4m_142b049c0 {
extern unsigned char DAT_142e6de50[];
extern unsigned char DAT_14656c840[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b049c0()
{
    FUN_1414ff350(DAT_14656c840, "hkcdStaticMeshTreeBaseSectionSharedVertices", 0, 4, 0, 0, 0, 0, DAT_142e6de50, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b049c0

// @f4 0x142b04a20
namespace f4m_142b04a20 {
extern unsigned char DAT_14656ca20[];
extern unsigned char DAT_14656ca70[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142b04a20()
{
    FUN_1414ff350(DAT_14656ca70, "hkcdStaticMeshTreeDefaultDataRun", DAT_14656ca20, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b04a20

// @f4 0x142b04a80
namespace f4m_142b04a80 {
// hkClass constructor used by the Havok reflection registration.
extern void* FUN_1414ff350(void* self, const char* className, const void* parentClass, int objectSize,
                           const void* arg5, int arg6, const void* arg7, int arg8,
                           const void* arg9, int arg10, const void* arg11, const void* arg12, int arg13,
                           int arg14);

extern const unsigned char DAT_142e6e360[];
extern const unsigned char DAT_142e6e478[];
extern const char DAT_142e6e598[];  // "hkbGravityModifier"
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_14656cac0[];

// Dynamic initializer for 'hkbGravityModifierClass'  // src: PDB 1.10.155
// Constructs the hkClass reflection descriptor for the hkbGravityModifier
// behavior node: class name, base class (hkbModifierClass), object size (160),
// member table with 4 members, and the default instance.
void FUN_142b04a80()
{
	FUN_1414ff350(DAT_14656cac0, DAT_142e6e598, DAT_145b0a110, 160, nullptr, 0, nullptr, 0, DAT_142e6e360, 4,
	              DAT_142e6e478, nullptr, 0, 0);
}
}   // namespace f4m_142b04a80

// @f4 0x142b04af0
namespace f4m_142b04af0 {
extern const void* DAT_14656cb10;
extern const void* DAT_14656cb18;
extern void (*DAT_14656cb20)();
extern void (*DAT_14656cb28)();
extern void* DAT_14656cb30;
extern unsigned __int64 DAT_14656cb38;
extern char DAT_142e6e598[];
extern char DAT_142e6e5b0[];
void* FUN_141dee5c0();
void FUN_141dee590();
void FUN_141dee5b0();

void FUN_142b04af0()
{
	void* pResult = FUN_141dee5c0();
	DAT_14656cb10 = DAT_142e6e598;
	DAT_14656cb18 = DAT_142e6e5b0;
	DAT_14656cb20 = FUN_141dee590;
	DAT_14656cb28 = FUN_141dee5b0;
	DAT_14656cb30 = pResult;
	DAT_14656cb38 = 0xa0;
}
}   // namespace f4m_142b04af0

// @f4 0x142b04b50
namespace f4m_142b04b50 {
extern unsigned char DAT_142e6e5d0[];
extern unsigned char DAT_142e6e670[];
extern unsigned char DAT_146565ce0[];
extern unsigned char DAT_14656cb40[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142b04b50()
{
    FUN_1414ff350(DAT_14656cb40, "hkbHoldFromBlendingTransitionEffect", DAT_146565ce0, 400, 0, 0, 0, 0, DAT_142e6e5d0, 4, DAT_142e6e670, 0, 0, 0);
}
}   // namespace f4m_142b04b50

// @f4 0x142b04bc0
namespace f4m_142b04bc0 {
extern const void* DAT_14656cb90;
extern const void* DAT_14656cb98;
extern void (*DAT_14656cba0)();
extern void (*DAT_14656cba8)();
extern void* DAT_14656cbb0;
extern unsigned __int64 DAT_14656cbb8;
extern char DAT_142ddb530[];
extern char DAT_142e6e7c8[];
void* FUN_141dee640();
void FUN_141dee600();
void FUN_141dee630();

void FUN_142b04bc0()
{
	void* pResult = FUN_141dee640();
	DAT_14656cb90 = DAT_142ddb530;
	DAT_14656cb98 = DAT_142e6e7c8;
	DAT_14656cba0 = FUN_141dee600;
	DAT_14656cba8 = FUN_141dee630;
	DAT_14656cbb0 = pResult;
	DAT_14656cbb8 = 0x190;
}
}   // namespace f4m_142b04bc0

// @f4 0x142b04c20
namespace f4m_142b04c20 {
extern unsigned char DAT_14656b2e0[];
extern unsigned char DAT_14656cbc0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, uint32_t, int);

void FUN_142b04c20()
{
    FUN_1414ff350(DAT_14656cbc0, "hkbNullPhysicsInterface", DAT_14656b2e0, 24, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0);
}
}   // namespace f4m_142b04c20

// @f4 0x142b04c80
namespace f4m_142b04c80 {
extern const char* DAT_14656cc10;
extern const char* DAT_14656cc18;
extern void* DAT_14656cc20;
extern void* DAT_14656cc28;
extern void* DAT_14656cc30;
extern unsigned __int64 DAT_14656cc38;
void* FUN_141dee7c0();
void FUN_141dee780(void* apObject);
void FUN_141dee7b0(void* apObject);

void FUN_142b04c80()
{
	void* pType = FUN_141dee7c0();
	DAT_14656cc10 = "hkbNullPhysicsInterface";
	DAT_14656cc18 = "!hkbNullPhysicsInterface";
	DAT_14656cc20 = FUN_141dee780;
	DAT_14656cc28 = FUN_141dee7b0;
	DAT_14656cc30 = pType;
	DAT_14656cc38 = 0x18;
}
}   // namespace f4m_142b04c80

// @f4 0x142b04ce0
namespace f4m_142b04ce0 {
extern unsigned char DAT_142e6e9b0[];
extern unsigned char DAT_142e6eb40[];
extern unsigned char DAT_14385c280[];
extern unsigned char DAT_145b07eb0[];
extern unsigned char DAT_14656cc50[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void FUN_142b04ce0()
{
    FUN_1414ff350(DAT_14656cc50, "hkbParticleSystemEventPayload", DAT_145b07eb0, 80, 0, 0, DAT_142e6e9b0, 1, DAT_14385c280, 6, DAT_142e6eb40, 0, 0, 0);
}
}   // namespace f4m_142b04ce0

// @f4 0x142b04d60
namespace f4m_142b04d60 {
extern void* DAT_14385c270;
extern void* DAT_14385c290;

void* FUN_142b04d60()
{
    DAT_14385c290 = DAT_14385c270;
    return DAT_14385c270;
}
}   // namespace f4m_142b04d60

// @f4 0x142b04d70
namespace f4m_142b04d70 {
extern const void* DAT_14656cca0;
extern const void* DAT_14656cca8;
extern void (*DAT_14656ccb0)();
extern void (*DAT_14656ccb8)();
extern void* DAT_14656ccc0;
extern unsigned __int64 DAT_14656ccc8;
extern char DAT_142e6ed30[];
extern char DAT_142e6ed50[];
void* FUN_141dee930();
void FUN_141dee900();
void FUN_141dee920();

void FUN_142b04d70()
{
	void* pResult = FUN_141dee930();
	DAT_14656cca0 = DAT_142e6ed30;
	DAT_14656cca8 = DAT_142e6ed50;
	DAT_14656ccb0 = FUN_141dee900;
	DAT_14656ccb8 = FUN_141dee920;
	DAT_14656ccc0 = pResult;
	DAT_14656ccc8 = 0x50;
}
}   // namespace f4m_142b04d70

// @f4 0x142b04dd0
namespace f4m_142b04dd0 {
extern unsigned char DAT_142e6ee60[];
extern unsigned char DAT_142e6ef00[];
extern unsigned char DAT_145b077a0[];
extern unsigned char DAT_14656ccd0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142b04dd0()
{
    FUN_1414ff350(DAT_14656ccd0, "hkbPinBonesGenerator", DAT_145b077a0, 168, 0, 0, 0, 0, DAT_142e6ee60, 4, DAT_142e6ef00, 0, 0, 0);
}
}   // namespace f4m_142b04dd0

// @f4 0x142b04e40
namespace f4m_142b04e40 {
// dynamic initializer for 'hkbPinBonesGeneratorTypeInfo' // src: PDB 1.10.155

extern const char DAT_142e6f020[];  // "hkbPinBonesGenerator"
extern const char DAT_142e6f038[];  // "!hkbPinBonesGenerator"
extern unsigned __int64 DAT_14656cd20;
extern unsigned __int64 DAT_14656cd28;
extern unsigned __int64 DAT_14656cd30;
extern unsigned __int64 DAT_14656cd38;
extern unsigned __int64 DAT_14656cd40;
extern unsigned __int64 DAT_14656cd48;

extern unsigned __int64 __fastcall FUN_141deea70(void);  // getVtablehkbPinBonesGenerator // src: PDB 1.10.155
extern void __fastcall FUN_141deea40(void*, int);  // finishLoadedObjecthkbPinBonesGenerator // src: PDB 1.10.155
extern void __fastcall FUN_141deea60(void*);  // cleanupLoadedObjecthkbPinBonesGenerator // src: PDB 1.10.155

unsigned __int64 __fastcall FUN_142b04e40(void)
{
    unsigned __int64 vtable = FUN_141deea70();
    DAT_14656cd48 = 0xa8;
    DAT_14656cd20 = (unsigned __int64)DAT_142e6f020;
    DAT_14656cd40 = vtable;
    DAT_14656cd28 = (unsigned __int64)DAT_142e6f038;
    DAT_14656cd30 = (unsigned __int64)&FUN_141deea40;
    DAT_14656cd38 = (unsigned __int64)&FUN_141deea60;
    return vtable;
}
}   // namespace f4m_142b04e40

// @f4 0x142b04ea0
namespace f4m_142b04ea0 {
extern unsigned char DAT_142e6f0f0[];
extern unsigned char DAT_146565820[];
extern unsigned char DAT_14656cdd0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b04ea0()
{
    FUN_1414ff350(DAT_14656cdd0, "hkbPoseStoringGeneratorOutputListener", DAT_146565820, 48, 0, 0, 0, 0, DAT_142e6f0f0, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b04ea0

// @f4 0x142b04f10
namespace f4m_142b04f10 {
extern unsigned char DAT_142e6f050[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656cd50[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b04f10()
{
    FUN_1414ff350(DAT_14656cd50, "hkbPoseStoringGeneratorOutputListenerStoredPose", DAT_145b06e30, 112, 0, 0, 0, 0, DAT_142e6f050, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b04f10

// @f4 0x142b04f80
namespace f4m_142b04f80 {
extern const void* DAT_14656cda0;
extern const void* DAT_14656cda8;
extern void (*DAT_14656cdb0)();
extern void (*DAT_14656cdb8)();
extern void* DAT_14656cdc0;
extern unsigned __int64 DAT_14656cdc8;
extern char DAT_142e6f218[];
extern char DAT_142e6f248[];
void* FUN_141deeaf0();
void FUN_141deeac0();
void FUN_141deeae0();

void FUN_142b04f80()
{
	void* pResult = FUN_141deeaf0();
	DAT_14656cda0 = DAT_142e6f218;
	DAT_14656cda8 = DAT_142e6f248;
	DAT_14656cdb0 = FUN_141deeac0;
	DAT_14656cdb8 = FUN_141deeae0;
	DAT_14656cdc0 = pResult;
	DAT_14656cdc8 = 0x70;
}
}   // namespace f4m_142b04f80

// @f4 0x142b04fe0
namespace f4m_142b04fe0 {
// src: modding community (Havok hkTypeInfo)
struct hkTypeInfo_142b04fe0
{
    const char* typeName;       // 0x00
    const char* scopedName;     // 0x08
    void (*finishLoaded)();     // 0x10
    void (*cleanupLoaded)();    // 0x18
    const void* vtable;         // 0x20
    uint64_t    size;           // 0x28
};

extern hkTypeInfo_142b04fe0 DAT_14656ce20;

const void* FUN_141deeb30(); // the class's vtable
void        FUN_141deeb00(); // finishes a loaded object
void        FUN_141deeb20(); // cleans up a loaded object

// Static initialiser: the type info of hkbPoseStoringGeneratorOutputListener.
void FUN_142b04fe0()
{
    const void* vtable = FUN_141deeb30();
    DAT_14656ce20.typeName = "hkbPoseStoringGeneratorOutputListener";
    DAT_14656ce20.scopedName = "!hkbPoseStoringGeneratorOutputListener";
    DAT_14656ce20.finishLoaded = FUN_141deeb00;
    DAT_14656ce20.cleanupLoaded = FUN_141deeb20;
    DAT_14656ce20.vtable = vtable;
    DAT_14656ce20.size = 0x30;
}
}   // namespace f4m_142b04fe0
