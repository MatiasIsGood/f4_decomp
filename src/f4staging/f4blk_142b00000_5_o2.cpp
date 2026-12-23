// src/f4staging/f4blk_142b00000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b05040
namespace f4m_142b05040 {
extern const char DAT_142e6f3d0[];
extern unsigned char DAT_14656ce50[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b05040()
{
    FUN_1414ff350(DAT_14656ce50, "hkcdStaticPvsBlockHeader", 0, 8, 0, 0, 0, 0, DAT_142e6f3d0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b05040

// @f4 0x142b050a0
namespace f4m_142b050a0 {
extern unsigned char DAT_142e6f420[];
extern unsigned char DAT_14656cea0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b050a0()
{
    FUN_1414ff350(DAT_14656cea0, "hkcdStaticPvs", 0, 112, 0, 0, 0, 0, DAT_142e6f420, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142b050a0

// @f4 0x142b05100
namespace f4m_142b05100 {
extern unsigned char DAT_142e6f7b8[];
extern unsigned char DAT_142e6f7e0[];
extern unsigned char DAT_145b077a0[];
extern unsigned char DAT_14656cf90[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142b05100()
{
    FUN_1414ff350(DAT_14656cf90, "hkbRadialSelectorGenerator", DAT_145b077a0, 184, 0, 0, 0, 0, DAT_142e6f7e0, 8, DAT_142e6f7b8, 0, 0, 0);
}
}   // namespace f4m_142b05100

// @f4 0x142b05170
namespace f4m_142b05170 {
extern unsigned char DAT_142e6f600[];
extern unsigned char DAT_142e6f678[];
extern unsigned char DAT_14656cef0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142b05170()
{
    FUN_1414ff350(DAT_14656cef0, "hkbRadialSelectorGeneratorGeneratorInfo", 0, 16, 0, 0, 0, 0, DAT_142e6f600, 3, DAT_142e6f678, 0, 0, 0);
}
}   // namespace f4m_142b05170

// @f4 0x142b051e0
namespace f4m_142b051e0 {
extern unsigned char DAT_142e6f6e0[];
extern unsigned char DAT_142e6f758[];
extern unsigned char DAT_14656cf40[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142b051e0()
{
    FUN_1414ff350(DAT_14656cf40, "hkbRadialSelectorGeneratorGeneratorPair", 0, 40, 0, 0, 0, 0, DAT_142e6f6e0, 3, DAT_142e6f758, 0, 0, 0);
}
}   // namespace f4m_142b051e0

// @f4 0x142b05250
namespace f4m_142b05250 {
extern const void* DAT_14656cfe0;
extern const void* DAT_14656cfe8;
extern void (*DAT_14656cff0)();
extern void (*DAT_14656cff8)();
extern void* DAT_14656d000;
extern unsigned __int64 DAT_14656d008;
extern char DAT_142e6fa48[];
extern char DAT_142e6fa68[];
void* FUN_141def460();
void FUN_141def430();
void FUN_141def450();

void FUN_142b05250()
{
	void* pResult = FUN_141def460();
	DAT_14656cfe0 = DAT_142e6fa48;
	DAT_14656cfe8 = DAT_142e6fa68;
	DAT_14656cff0 = FUN_141def430;
	DAT_14656cff8 = FUN_141def450;
	DAT_14656d000 = pResult;
	DAT_14656d008 = 0xb8;
}
}   // namespace f4m_142b05250

// @f4 0x142b052b0
namespace f4m_142b052b0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass DAT_14656d010;
extern const hkClass DAT_145b0a110;
extern const hkClassMember DAT_142e6fa90[];

hkClass* FUN_1414ff350(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
    const hkClassInterface* interfaces, int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
    const hkClassMember* members, int32_t memberCount, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void FUN_142b052b0()
{
    FUN_1414ff350(&DAT_14656d010, "hkbStateDependentModifier", &DAT_145b0a110, 0x88,
        0, 0, 0, 0, DAT_142e6fa90, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b052b0

// @f4 0x142b05320
namespace f4m_142b05320 {
extern const void* DAT_14656d060;
extern const void* DAT_14656d068;
extern void (*DAT_14656d070)();
extern void (*DAT_14656d078)();
extern void* DAT_14656d080;
extern unsigned __int64 DAT_14656d088;
extern char DAT_142e6fb98[];
extern char DAT_142e6fbb8[];
void* FUN_141def4d0();
void FUN_141def4a0();
void FUN_141def4c0();

void FUN_142b05320()
{
	void* pResult = FUN_141def4d0();
	DAT_14656d060 = DAT_142e6fb98;
	DAT_14656d068 = DAT_142e6fbb8;
	DAT_14656d070 = FUN_141def4a0;
	DAT_14656d078 = FUN_141def4c0;
	DAT_14656d080 = pResult;
	DAT_14656d088 = 0x88;
}
}   // namespace f4m_142b05320

// @f4 0x142b05380
namespace f4m_142b05380 {
extern unsigned char DAT_142e6fbe0[];
extern unsigned char DAT_1465657d0[];
extern unsigned char DAT_14656d090[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b05380()
{
    FUN_1414ff350(DAT_14656d090, "hkbTestIdSelector", DAT_1465657d0, 32, 0, 0, 0, 0, DAT_142e6fbe0, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b05380

// @f4 0x142b053f0
namespace f4m_142b053f0 {
extern const char* DAT_14656d0e0;
extern const char* DAT_14656d0e8;
extern void* DAT_14656d0f0;
extern void* DAT_14656d0f8;
extern void* DAT_14656d100;
extern unsigned __int64 DAT_14656d108;
void* FUN_141def550();
void FUN_141def510(void* apObject);
void FUN_141def540(void* apObject);

void FUN_142b053f0()
{
	void* pType = FUN_141def550();
	DAT_14656d0e0 = "hkbTestIdSelector";
	DAT_14656d0e8 = "!hkbTestIdSelector";
	DAT_14656d0f0 = FUN_141def510;
	DAT_14656d0f8 = FUN_141def540;
	DAT_14656d100 = pType;
	DAT_14656d108 = 0x20;
}
}   // namespace f4m_142b053f0

// @f4 0x142b05450
namespace f4m_142b05450 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_14656d110;
extern const hkClassMember DAT_142e6fcc0[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkVariableTweakingHelperBoolVariableInfo"); named like the bound hkClassInit_ siblings
void hkClassInit_hkVariableTweakingHelperBoolVariableInfo()
{
    FUN_1414ff350(&DAT_14656d110, "hkVariableTweakingHelperBoolVariableInfo", 0, 0x10,
                  0, 0, 0, 0, DAT_142e6fcc0, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b05450

// @f4 0x142b054b0
namespace f4m_142b054b0 {
struct hkClass;
struct hkClassMember;
struct hkClassEnum;

extern hkClass DAT_14656d250;
extern const hkClassMember DAT_142e6ff30[];

void FUN_1414ff350(hkClass* klass, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces, const hkClassEnum* declaredEnums,
                   int numDeclaredEnums, const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const void* attributes, uint32_t flags, int describedVersion);

// Constructs the reflection class of hkVariableTweakingHelper at startup.
void FUN_142b054b0()
{
    FUN_1414ff350(&DAT_14656d250, "hkVariableTweakingHelper", 0, 0x88, 0, 0, 0, 0, DAT_142e6ff30, 9, 0, 0, 0, 0);
}
}   // namespace f4m_142b054b0

// @f4 0x142b05510
namespace f4m_142b05510 {
extern unsigned char DAT_142e6fd40[];
extern unsigned char DAT_14656d160[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b05510()
{
    FUN_1414ff350(DAT_14656d160, "hkVariableTweakingHelperIntVariableInfo", 0, 16, 0, 0, 0, 0, DAT_142e6fd40, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b05510

// @f4 0x142b05570
namespace f4m_142b05570 {
extern unsigned char DAT_142e6fdc0[];
extern unsigned char DAT_14656d1b0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b05570()
{
    FUN_1414ff350(DAT_14656d1b0, "hkVariableTweakingHelperRealVariableInfo", 0, 16, 0, 0, 0, 0, DAT_142e6fdc0, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b05570

// @f4 0x142b055d0
namespace f4m_142b055d0 {
extern unsigned char DAT_142e6fe40[];
extern unsigned char DAT_14656d200[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b055d0()
{
    FUN_1414ff350(DAT_14656d200, "hkVariableTweakingHelperVector4VariableInfo", 0, 32, 0, 0, 0, 0, DAT_142e6fe40, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142b055d0

// @f4 0x142b05630
namespace f4m_142b05630 {
extern unsigned char DAT_142e702f0[];
extern unsigned char DAT_14656d320[];
extern unsigned char DAT_146574530[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b05630()
{
    FUN_1414ff350(DAT_14656d320, "hknpScaledConvexShapeBase", DAT_146574530, 96, 0, 0, 0, 0, DAT_142e702f0, 2, 0, 0, 0, 2);
}
}   // namespace f4m_142b05630

// @f4 0x142b056a0
namespace f4m_142b056a0 {
extern const char* DAT_14656d370;
extern const char* DAT_14656d378;
extern void* DAT_14656d380;
extern void* DAT_14656d388;
extern void* DAT_14656d390;
extern unsigned __int64 DAT_14656d398;
void* FUN_141defcb0();
void FUN_141defc80(void* apObject);
void FUN_141defca0(void* apObject);

void FUN_142b056a0()
{
	void* pType = FUN_141defcb0();
	DAT_14656d370 = "hknpScaledConvexShapeBase";
	DAT_14656d378 = "!hknpScaledConvexShapeBase";
	DAT_14656d380 = FUN_141defc80;
	DAT_14656d388 = FUN_141defca0;
	DAT_14656d390 = pType;
	DAT_14656d398 = 0x60;
}
}   // namespace f4m_142b056a0

// @f4 0x142b05700
namespace f4m_142b05700 {
struct HavokClass;
struct HavokMember;
struct HavokEnum;
struct HavokInterface;
struct HavokAttribute;

extern HavokClass DAT_14656d2a0;
extern HavokClass DAT_14656d320;
extern const HavokMember DAT_142e70340;

void FUN_1414ff350(HavokClass* descriptor, const char* name, const HavokClass* parent,
                   uint32_t objectSize, const HavokInterface* interfaces, uint32_t interfaceCount,
                   const HavokEnum* enums, uint32_t enumCount, const HavokMember* members,
                   uint32_t memberCount, const void* defaults, const HavokAttribute* attributes,
                   uint32_t flags, uint32_t version);

void FUN_142b05700()
{
    FUN_1414ff350(&DAT_14656d2a0, "hknpScaledConvexShape", &DAT_14656d320,
                   0x70, 0, 0, 0, 0, &DAT_142e70340, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b05700

// @f4 0x142b05770
namespace f4m_142b05770 {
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

extern hkTypeInfo DAT_14656d2f0;
const void* FUN_141defc50();
void DAT_141defc20(void* object, int finishing);
void DAT_141defc40(void* object);

// src: string ("hknpScaledConvexShape" type info registration)
void InitTypeInfo_hknpScaledConvexShape()
{
    const void* vtable = FUN_141defc50();
    DAT_14656d2f0.typeName = "hknpScaledConvexShape";
    DAT_14656d2f0.scopedName = "!hknpScaledConvexShape";
    DAT_14656d2f0.finishLoadedObject = DAT_141defc20;
    DAT_14656d2f0.cleanupLoadedObject = DAT_141defc40;
    DAT_14656d2f0.vtable = vtable;
    DAT_14656d2f0.size = 0x70;
}
}   // namespace f4m_142b05770

// @f4 0x142b057d0
namespace f4m_142b057d0 {
extern char DAT_142e70550[];
extern char DAT_145b06e30[];
extern char DAT_14656d3f0[];
void FUN_1414ff350(void* klass, const char* name, void* parent, int size, void* interfaces, int numInterfaces, void* enums, int numEnums, void* members, int numMembers, void* defaults, void* attributes, uint32_t flags, uint32_t version);

// Registers the reflection class hkMeshTexture (FUN_1414ff350).
void FUN_142b057d0()
{
    FUN_1414ff350(DAT_14656d3f0, "hkMeshTexture", DAT_145b06e30, 0x10, 0, 0, DAT_142e70550, 3, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b057d0

// @f4 0x142b05830
namespace f4m_142b05830 {
extern unsigned char DAT_142e705d0[];
extern unsigned char DAT_14656d3a0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b05830()
{
    FUN_1414ff350(DAT_14656d3a0, "hkMeshTextureRawBufferDescriptor", 0, 16, 0, 0, 0, 0, DAT_142e705d0, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b05830

// @f4 0x142b05890
namespace f4m_142b05890 {
extern unsigned char DAT_142e70800[];
extern unsigned char DAT_14656d490[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b05890()
{
    FUN_1414ff350(DAT_14656d490, "hkSkinnedMeshShapeBoneSection", 0, 16, 0, 0, 0, 0, DAT_142e70800, 3, 0, 0, 0, 1);
}
}   // namespace f4m_142b05890

// @f4 0x142b05900
namespace f4m_142b05900 {
extern unsigned char DAT_142e707b0[];
extern unsigned char DAT_14656d440[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b05900()
{
    FUN_1414ff350(DAT_14656d440, "hkSkinnedMeshShapeBoneSet", 0, 4, 0, 0, 0, 0, DAT_142e707b0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b05900

// @f4 0x142b05960
namespace f4m_142b05960 {
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656d530[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142b05960()
{
    FUN_1414ff350(DAT_14656d530, "hkSkinnedMeshShape", DAT_145b06e30, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b05960

// @f4 0x142b059c0
namespace f4m_142b059c0 {
extern unsigned char DAT_142e70880[];
extern unsigned char DAT_14656d4e0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b059c0()
{
    FUN_1414ff350(DAT_14656d4e0, "hkSkinnedMeshShapePart", 0, 48, 0, 0, 0, 0, DAT_142e70880, 7, 0, 0, 0, 1);
}
}   // namespace f4m_142b059c0

// @f4 0x142b05a30
namespace f4m_142b05a30 {
extern unsigned char DAT_142e709a0[];
extern unsigned char DAT_14656d530[];
extern unsigned char DAT_14656d580[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b05a30()
{
    FUN_1414ff350(DAT_14656d580, "hkStorageSkinnedMeshShape", DAT_14656d530, 88, 0, 0, 0, 0, DAT_142e709a0, 5, 0, 0, 0, 1);
}
}   // namespace f4m_142b05a30

// @f4 0x142b05aa0
namespace f4m_142b05aa0 {
extern const void* DAT_14656d5d0;
extern const void* DAT_14656d5d8;
extern void (*DAT_14656d5e0)();
extern void (*DAT_14656d5e8)();
extern void* DAT_14656d5f0;
extern unsigned __int64 DAT_14656d5f8;
extern char DAT_142e70c08[];
extern char DAT_142e70c28[];
void* FUN_141defe70();
void FUN_141defe40();
void FUN_141defe60();

void FUN_142b05aa0()
{
	void* pResult = FUN_141defe70();
	DAT_14656d5d0 = DAT_142e70c08;
	DAT_14656d5d8 = DAT_142e70c28;
	DAT_14656d5e0 = FUN_141defe40;
	DAT_14656d5e8 = FUN_141defe60;
	DAT_14656d5f0 = pResult;
	DAT_14656d5f8 = 0x58;
}
}   // namespace f4m_142b05aa0

// @f4 0x142b05b00
namespace f4m_142b05b00 {
extern unsigned char DAT_142e70e18[];
extern unsigned char DAT_142e70e40[];
extern unsigned char DAT_14656d680[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b05b00()
{
    FUN_1414ff350(DAT_14656d680, "hkpRagdollConstraintDataAtoms", 0, 384, 0, 0, DAT_142e70e18, 1, DAT_142e70e40, 8, 0, 0, 0, 1);
}
}   // namespace f4m_142b05b00

// @f4 0x142b05b70
namespace f4m_142b05b70 {
extern unsigned char DAT_142e70dc0[];
extern unsigned char DAT_142e70f80[];
extern unsigned char DAT_145b0bad0[];
extern unsigned char DAT_14656d600[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b05b70()
{
    FUN_1414ff350(DAT_14656d600, "hkpRagdollConstraintData", DAT_145b0bad0, 416, 0, 0, DAT_142e70dc0, 1, DAT_142e70f80, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b05b70

// @f4 0x142b05be0
namespace f4m_142b05be0 {
extern const char* DAT_14656d650;
extern const char* DAT_14656d658;
extern void* DAT_14656d660;
extern void* DAT_14656d668;
extern void* DAT_14656d670;
extern unsigned __int64 DAT_14656d678;
void* FUN_141df0100();
void FUN_141df0090(void* apObject);
void FUN_141df00f0(void* apObject);

void FUN_142b05be0()
{
	void* pType = FUN_141df0100();
	DAT_14656d650 = "hkpRagdollConstraintData";
	DAT_14656d658 = "!hkpRagdollConstraintData";
	DAT_14656d660 = FUN_141df0090;
	DAT_14656d668 = FUN_141df00f0;
	DAT_14656d670 = pType;
	DAT_14656d678 = 0x1a0;
}
}   // namespace f4m_142b05be0

// @f4 0x142b05c40
namespace f4m_142b05c40 {
extern uint64_t DAT_14385c7e0;
extern uint64_t DAT_14385c828;
extern uint64_t DAT_14385c7e8;
extern uint64_t DAT_14385c878;

// src: REASONED; Copies two static values in order.
void FUN_142b05c40() {
    DAT_14385c828 = DAT_14385c7e0;
    DAT_14385c878 = DAT_14385c7e8;
}
}   // namespace f4m_142b05c40

// @f4 0x142b05c60
namespace f4m_142b05c60 {
extern unsigned char DAT_142e710c0[];
extern unsigned char DAT_142e71230[];
extern unsigned char DAT_14385c7f0[];
extern unsigned char DAT_145b077a0[];
extern unsigned char DAT_14656d6d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142b05c60()
{
    FUN_1414ff350(DAT_14656d6d0, "BGSGamebryoSequenceGenerator", DAT_145b077a0, 184, 0, 0, DAT_142e710c0, 2, DAT_14385c7f0, 9, DAT_142e71230, 0, 0, 2);
}
}   // namespace f4m_142b05c60

// @f4 0x142b05ce0
namespace f4m_142b05ce0 {
extern const void* DAT_14656d720;
extern const void* DAT_14656d728;
extern void (*DAT_14656d730)();
extern void (*DAT_14656d738)();
extern void* DAT_14656d740;
extern unsigned __int64 DAT_14656d748;
extern char DAT_142e71520[];
extern char DAT_142e71540[];
void* FUN_141df01f0();
void FUN_141df01c0();
void FUN_141df01e0();

void FUN_142b05ce0()
{
	void* pResult = FUN_141df01f0();
	DAT_14656d720 = DAT_142e71520;
	DAT_14656d728 = DAT_142e71540;
	DAT_14656d730 = FUN_141df01c0;
	DAT_14656d738 = FUN_141df01e0;
	DAT_14656d740 = pResult;
	DAT_14656d748 = 0xb8;
}
}   // namespace f4m_142b05ce0

// @f4 0x142b05d40
namespace f4m_142b05d40 {
extern unsigned char DAT_142e71560[];
extern unsigned char DAT_145b0cee0[];
extern unsigned char DAT_14656d750[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b05d40()
{
    FUN_1414ff350(DAT_14656d750, "hkMemoryMeshMaterial", DAT_145b0cee0, 128, 0, 0, 0, 0, DAT_142e71560, 9, 0, 0, 0, 2);
}
}   // namespace f4m_142b05d40

// @f4 0x142b05db0
namespace f4m_142b05db0 {
extern const void* DAT_14656d7a0;
extern const void* DAT_14656d7a8;
extern void (*DAT_14656d7b0)();
extern void (*DAT_14656d7b8)();
extern void* DAT_14656d7c0;
extern unsigned __int64 DAT_14656d7c8;
extern char DAT_142e71718[];
extern char DAT_142e71730[];
void* FUN_141df0260();
void FUN_141df0230();
void FUN_141df0250();

void FUN_142b05db0()
{
	void* pResult = FUN_141df0260();
	DAT_14656d7a0 = DAT_142e71718;
	DAT_14656d7a8 = DAT_142e71730;
	DAT_14656d7b0 = FUN_141df0230;
	DAT_14656d7b8 = FUN_141df0250;
	DAT_14656d7c0 = pResult;
	DAT_14656d7c8 = 0x80;
}
}   // namespace f4m_142b05db0

// @f4 0x142b05e10
namespace f4m_142b05e10 {
extern void* DAT_14385c980;
extern void* DAT_14385c9a0;

void* FUN_142b05e10()
{
    DAT_14385c9a0 = DAT_14385c980;
    return DAT_14385c980;
}
}   // namespace f4m_142b05e10

// @f4 0x142b05e20
namespace f4m_142b05e20 {
extern unsigned char DAT_142e71770[];
extern unsigned char DAT_142e71a20[];
extern unsigned char DAT_14385c990[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_14656d7d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142b05e20()
{
    FUN_1414ff350(DAT_14656d7d0, "BSAlignBoneModifier", DAT_145b0a110, 224, 0, 0, DAT_142e71770, 1, DAT_14385c990, 14, DAT_142e71a20, 0, 0, 1);
}
}   // namespace f4m_142b05e20

// @f4 0x142b05ea0
namespace f4m_142b05ea0 {
extern const void* DAT_14656d820;
extern const void* DAT_14656d828;
extern void (*DAT_14656d830)();
extern void (*DAT_14656d838)();
extern void* DAT_14656d840;
extern unsigned __int64 DAT_14656d848;
extern char DAT_142e71d60[];
extern char DAT_142e71d78[];
void* FUN_141df02d0();
void FUN_141df02a0();
void FUN_141df02c0();

void FUN_142b05ea0()
{
	void* pResult = FUN_141df02d0();
	DAT_14656d820 = DAT_142e71d60;
	DAT_14656d828 = DAT_142e71d78;
	DAT_14656d830 = FUN_141df02a0;
	DAT_14656d838 = FUN_141df02c0;
	DAT_14656d840 = pResult;
	DAT_14656d848 = 0xe0;
}
}   // namespace f4m_142b05ea0

// @f4 0x142b05f00
namespace f4m_142b05f00 {
extern unsigned char DAT_142e71d90[];
extern unsigned char DAT_145b0cfd0[];
extern unsigned char DAT_14656d8a0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b05f00()
{
    FUN_1414ff350(DAT_14656d8a0, "hkMemoryMeshShape", DAT_145b0cfd0, 72, 0, 0, 0, 0, DAT_142e71d90, 4, 0, 0, 0, 1);
}
}   // namespace f4m_142b05f00

// @f4 0x142b05f70
namespace f4m_142b05f70 {
extern unsigned char DAT_14385cbd0[];
extern unsigned char DAT_14656d850[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b05f70()
{
    FUN_1414ff350(DAT_14656d850, "hkMemoryMeshShapeSection", 0, 56, 0, 0, 0, 0, DAT_14385cbd0, 9, 0, 0, 0, 0);
}
}   // namespace f4m_142b05f70

// @f4 0x142b05fd0
namespace f4m_142b05fd0 {
extern const void* DAT_14656d8f0;
extern const void* DAT_14656d8f8;
extern void (*DAT_14656d900)();
extern void (*DAT_14656d908)();
extern void* DAT_14656d910;
extern unsigned __int64 DAT_14656d918;
extern char DAT_142e71e88[];
extern char DAT_142e71ea0[];
void* FUN_141df0370();
void FUN_141df0340();
void FUN_141df0360();

void FUN_142b05fd0()
{
	void* pResult = FUN_141df0370();
	DAT_14656d8f0 = DAT_142e71e88;
	DAT_14656d8f8 = DAT_142e71ea0;
	DAT_14656d900 = FUN_141df0340;
	DAT_14656d908 = FUN_141df0360;
	DAT_14656d910 = pResult;
	DAT_14656d918 = 0x48;
}
}   // namespace f4m_142b05fd0
