// src/f4staging/f4blk_142b10000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b13010
namespace f4m_142b13010 {
extern unsigned char DAT_142e95fb0[];
extern unsigned char DAT_142e96080[];
extern unsigned char DAT_1465763a0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b13010()
{
    FUN_1414ff350(DAT_1465763a0, "hclRuntimeConversionInfo", 0, 42, 0, 0, DAT_142e95fb0, 1, DAT_142e96080, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b13010

// @f4 0x142b13080
namespace f4m_142b13080 {
extern unsigned char DAT_143862a20[];
extern unsigned char DAT_146576350[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b13080()
{
    FUN_1414ff350(DAT_146576350, "hclRuntimeConversionInfoElementConversion", 0, 3, 0, 0, 0, 0, DAT_143862a20, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b13080

// @f4 0x142b130e0
namespace f4m_142b130e0 {
extern unsigned char DAT_142e95fe0[];
extern unsigned char DAT_146576300[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b130e0()
{
    FUN_1414ff350(DAT_146576300, "hclRuntimeConversionInfoSlotConversion", 0, 7, 0, 0, 0, 0, DAT_142e95fe0, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b130e0

// @f4 0x142b13140
namespace f4m_142b13140 {
extern uint64_t DAT_1438629e0;
extern uint64_t DAT_143862a80;

void FUN_142b13140()
{
    DAT_143862a80 = DAT_1438629e0;
}
}   // namespace f4m_142b13140

// @f4 0x142b13150
namespace f4m_142b13150 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass DAT_146576440;
extern const hkClassMember DAT_142e963c0;

hkClass* FUN_1414ff350(hkClass* type, const char* name, const hkClass* parent,
    int objectSize, const hkClassInterface* interfaces, int interfaceCount,
    const hkClassEnum* enums, int enumCount, const hkClassMember* members,
    int memberCount, const void* defaults, const hkCustomAttributes* attributes,
    uint32_t flags, int version);

void FUN_142b13150()
{
    FUN_1414ff350(&DAT_146576440, "hknpMinMaxQuadTree", 0, 48,
        0, 0, 0, 0, &DAT_142e963c0, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b13150

// @f4 0x142b131b0
namespace f4m_142b131b0 {
extern unsigned char DAT_142e96340[];
extern unsigned char DAT_1465763f0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b131b0()
{
    FUN_1414ff350(DAT_1465763f0, "hknpMinMaxQuadTreeMinMaxLevel", 0, 24, 0, 0, 0, 0, DAT_142e96340, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b131b0

// @f4 0x142b13210
namespace f4m_142b13210 {
extern unsigned char DAT_142e96620[];
extern unsigned char DAT_146576490[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b13210()
{
    FUN_1414ff350(DAT_146576490, "hknpMotion", 0, 128, 0, 0, 0, 0, DAT_142e96620, 16, 0, 0, 0, 2);
}
}   // namespace f4m_142b13210

// @f4 0x142b13280
namespace f4m_142b13280 {
extern unsigned char DAT_142e96940[];
extern unsigned char DAT_142e96a10[];
extern unsigned char DAT_146576530[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b13280()
{
    FUN_1414ff350(DAT_146576530, "hclTransformSetUsage", 0, 24, 0, 0, DAT_142e96940, 2, DAT_142e96a10, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b13280

// @f4 0x142b132f0
namespace f4m_142b132f0 {
extern unsigned char DAT_142e96990[];
extern unsigned char DAT_1465764e0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b132f0()
{
    FUN_1414ff350(DAT_1465764e0, "hclTransformSetUsageTransformTracker", 0, 72, 0, 0, 0, 0, DAT_142e96990, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b132f0

// @f4 0x142b13350
namespace f4m_142b13350 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;
struct WorldDefaults;

extern hkClass DAT_146576580;
extern const hkClassEnum DAT_142e96c60;
extern const hkClassMember DAT_143862c20;
extern const WorldDefaults DAT_142e96ce0;

hkClass* FUN_1414ff350(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
    const hkClassInterface* interfaces, int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
    const hkClassMember* members, int32_t memberCount, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void FUN_142b13350()
{
    FUN_1414ff350(&DAT_146576580, "hknpWorldCinfo", 0, 0x100,
        0, 0, &DAT_142e96c60, 3, &DAT_143862c20, 37, &DAT_142e96ce0, 0, 0, 5);
}
}   // namespace f4m_142b13350

// @f4 0x142b133d0
namespace f4m_142b133d0 {
extern uint64_t DAT_143862c08;
extern uint64_t DAT_143862dc0;
extern uint64_t DAT_143862c00;
extern uint64_t DAT_143862e88;

// src: REASONED; Copies two static values in order.
void FUN_142b133d0() {
    DAT_143862dc0 = DAT_143862c08;
    DAT_143862e88 = DAT_143862c00;
}
}   // namespace f4m_142b133d0

// @f4 0x142b133f0
namespace f4m_142b133f0 {
extern unsigned char DAT_142e97450[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_1465765d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b133f0()
{
    FUN_1414ff350(DAT_1465765d0, "hknpCompressedMeshShapeData", DAT_145b06e30, 208, 0, 0, 0, 0, DAT_142e97450, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b133f0

// @f4 0x142b13460
namespace f4m_142b13460 {
extern const void* DAT_146576620;
extern const void* DAT_146576628;
extern void (*DAT_146576630)();
extern void (*DAT_146576638)();
extern void* DAT_146576640;
extern unsigned __int64 DAT_146576648;
extern char DAT_142e974c0[];
extern char DAT_142e974e0[];
void* FUN_141e0c2d0();
void FUN_141e0c270();
void FUN_141e0c2c0();

void FUN_142b13460()
{
	void* pResult = FUN_141e0c2d0();
	DAT_146576620 = DAT_142e974c0;
	DAT_146576628 = DAT_142e974e0;
	DAT_146576630 = FUN_141e0c270;
	DAT_146576638 = FUN_141e0c2c0;
	DAT_146576640 = pResult;
	DAT_146576648 = 0xd0;
}
}   // namespace f4m_142b13460

// @f4 0x142b134c0
namespace f4m_142b134c0 {
extern unsigned char DAT_142e973d0[];
extern unsigned char DAT_145b08510[];
extern unsigned char DAT_146576650[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b134c0()
{
    FUN_1414ff350(DAT_146576650, "hknpCompressedMeshShapeInternalsKeyMask", DAT_145b08510, 32, 0, 0, 0, 0, DAT_142e973d0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b134c0

// @f4 0x142b13530
namespace f4m_142b13530 {
extern const char* DAT_1465766a0;
extern const char* DAT_1465766a8;
extern void* DAT_1465766b0;
extern void* DAT_1465766b8;
extern void* DAT_1465766c0;
extern unsigned __int64 DAT_1465766c8;
void* FUN_141e0c350();
void FUN_141e0c320(void* apObject);
void FUN_141e0c340(void* apObject);

void FUN_142b13530()
{
	void* pType = FUN_141e0c350();
	DAT_1465766a0 = "hknpCompressedMeshShapeInternalsKeyMask";
	DAT_1465766a8 = "!hknpCompressedMeshShapeInternals::KeyMask";
	DAT_1465766b0 = FUN_141e0c320;
	DAT_1465766b8 = FUN_141e0c340;
	DAT_1465766c0 = pType;
	DAT_1465766c8 = 0x20;
}
}   // namespace f4m_142b13530

// @f4 0x142b13590
namespace f4m_142b13590 {
extern unsigned char DAT_1465766d0[];
extern unsigned char DAT_146576990[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142b13590()
{
    FUN_1414ff350(DAT_1465766d0, "hknpCompressedMeshShapeTree", DAT_146576990, 160, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b13590

// @f4 0x142b135f0
namespace f4m_142b135f0 {
extern unsigned char DAT_146576940[];
extern unsigned char DAT_146576720[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142b135f0()
{
    FUN_1414ff350(DAT_146576720, "hknpCompressedMeshShapeTreeDataRun", DAT_146576940, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b135f0

// @f4 0x142b13650
namespace f4m_142b13650 {
extern unsigned char DAT_142e97420[];
extern unsigned char DAT_146576770[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b13650()
{
    FUN_1414ff350(DAT_146576770, "hknpCompressedMeshShapeTreeDataRunData", 0, 2, 0, 0, 0, 0, DAT_142e97420, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b13650

// @f4 0x142b136b0
namespace f4m_142b136b0 {
extern unsigned char DAT_142e97740[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_1465767c0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b136b0()
{
    FUN_1414ff350(DAT_1465767c0, "hknpExternMeshShapeData", DAT_145b06e30, 96, 0, 0, 0, 0, DAT_142e97740, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b136b0

// @f4 0x142b13720
namespace f4m_142b13720 {
extern const char* DAT_146576810;
extern const char* DAT_146576818;
extern void* DAT_146576820;
extern void* DAT_146576828;
extern void* DAT_146576830;
extern unsigned __int64 DAT_146576838;
void* FUN_141e0e3d0();
void FUN_141e0e380(void* apObject);
void FUN_141e0e3c0(void* apObject);

void FUN_142b13720()
{
	void* pType = FUN_141e0e3d0();
	DAT_146576810 = "hknpExternMeshShapeData";
	DAT_146576818 = "!hknpExternMeshShapeData";
	DAT_146576820 = FUN_141e0e380;
	DAT_146576828 = FUN_141e0e3c0;
	DAT_146576830 = pType;
	DAT_146576838 = 0x60;
}
}   // namespace f4m_142b13720

// @f4 0x142b13780
namespace f4m_142b13780 {
extern unsigned char DAT_14656e350[];
extern unsigned char DAT_146576840[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142b13780()
{
    FUN_1414ff350(DAT_146576840, "hknpStaticCompoundShapeInternals", DAT_14656e350, 208, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b13780

// @f4 0x142b137e0
namespace f4m_142b137e0 {
extern const void* DAT_146576890;
extern const void* DAT_146576898;
extern void (*DAT_1465768a0)();
extern void (*DAT_1465768a8)();
extern void* DAT_1465768b0;
extern unsigned __int64 DAT_1465768b8;
extern char DAT_142e97a08[];
extern char DAT_142e97a30[];
void* FUN_141e102f0();
void FUN_141e102b0();
void FUN_141e102e0();

void FUN_142b137e0()
{
	void* pResult = FUN_141e102f0();
	DAT_146576890 = DAT_142e97a08;
	DAT_146576898 = DAT_142e97a30;
	DAT_1465768a0 = FUN_141e102b0;
	DAT_1465768a8 = FUN_141e102e0;
	DAT_1465768b0 = pResult;
	DAT_1465768b8 = 0xd0;
}
}   // namespace f4m_142b137e0

// @f4 0x142b13840
namespace f4m_142b13840 {
extern unsigned char DAT_1465768c0[];
extern unsigned char DAT_145b08970[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142b13840()
{
    FUN_1414ff350(DAT_1465768c0, "hknpStaticCompoundShapeKeyMask", DAT_145b08970, 48, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b13840

// @f4 0x142b138a0
namespace f4m_142b138a0 {
extern const char* DAT_146576910;
extern const char* DAT_146576918;
extern void* DAT_146576920;
extern void* DAT_146576928;
extern void* DAT_146576930;
extern unsigned __int64 DAT_146576938;
void* FUN_141e10350();
void FUN_141e10320(void* apObject);
void FUN_141e10340(void* apObject);

void FUN_142b138a0()
{
	void* pType = FUN_141e10350();
	DAT_146576910 = "hknpStaticCompoundShapeKeyMask";
	DAT_146576918 = "!hknpStaticCompoundShapeKeyMask";
	DAT_146576920 = FUN_141e10320;
	DAT_146576928 = FUN_141e10340;
	DAT_146576930 = pType;
	DAT_146576938 = 0x30;
}
}   // namespace f4m_142b138a0

// @f4 0x142b13900
namespace f4m_142b13900 {
// Havok reflection metadata objects, declared as opaque types here.
struct hkClass;
struct hkClassMember;
struct hkClassEnum;
struct hkCustomAttributes;

extern hkClass DAT_146576940;                 // hkcdStaticMeshTreeBasePrimitiveDataRunBase<...>DataClass
extern const char DAT_142e97d70[];            // "hkcdStaticMeshTreeBasePrimitiveDataRunBasehknpCompressedMeshShapeTreeDataRunData"
extern const unsigned char DAT_142e97cf0[];   // PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>::Members

// hkClass::hkClass  // src: PDB 1.10.155
extern void FUN_1414ff350(
	hkClass* self,
	const char* className,
	const hkClass* parentClass,
	int objectSizeInBytes,
	const hkClass* const* implementedInterfaces,
	int numImplementedInterfaces,
	const hkClassEnum* declaredEnums,
	int numDeclaredEnums,
	const hkClassMember* declaredMembers,
	int numDeclaredMembers,
	const void* defaults,
	const hkCustomAttributes* attributes,
	unsigned int flags,
	unsigned int version);

// Dynamic initializer for
// hkcdStaticMeshTreeBasePrimitiveDataRunBasehknpCompressedMeshShapeTreeDataRunDataClass  // src: PDB 1.10.155
void FUN_142b13900()
{
	FUN_1414ff350(
		&DAT_146576940,
		DAT_142e97d70,
		nullptr,
		4,
		nullptr,
		0,
		nullptr,
		0,
		(const hkClassMember*)DAT_142e97cf0,
		3,
		nullptr,
		nullptr,
		0,
		0);
}
}   // namespace f4m_142b13900

// @f4 0x142b13960
namespace f4m_142b13960 {
extern unsigned char DAT_142e97ac0[];
extern unsigned char DAT_142e97af0[];
extern unsigned char DAT_14656c9d0[];
extern unsigned char DAT_146576990[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b13960()
{
    FUN_1414ff350(DAT_146576990, "hkcdStaticMeshTreehkcdStaticMeshTreeCommonConfigunsignedintunsignedlonglong1121hknpCompressedMeshShapeTreeDataRun", DAT_14656c9d0, 160, 0, 0, DAT_142e97ac0, 1, DAT_142e97af0, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b13960

// @f4 0x142b139d0
namespace f4m_142b139d0 {
// Havok type-info registration tables filled in by this helper.
extern uint8_t DAT_1465769e0[];
extern uint8_t DAT_145b06e30[];
extern uint8_t DAT_142e97f30[];

void FUN_1414ff350(void* dst, const char* name, void* parent, uint32_t size,
                   uint64_t a5, uint32_t a6, uint64_t a7, uint32_t a8,
                   const void* info, uint32_t flags, uint64_t a11, uint64_t a12,
                   uint32_t a13, uint32_t a14);

// src: "hknpBSMaterial" string in the executable
void hknpBSMaterial_RegisterClass()
{
    FUN_1414ff350(&DAT_1465769e0, "hknpBSMaterial", &DAT_145b06e30, 0x18,
                  0, 0, 0, 0, &DAT_142e97f30, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b139d0

// @f4 0x142b13a40
namespace f4m_142b13a40 {
extern unsigned char DAT_142e97fa0[];
extern unsigned char DAT_142e97fb0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146576a60[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, void*, int, int);

void FUN_142b13a40()
{
    FUN_1414ff350(DAT_146576a60, "hknpBSMaterialProperties", DAT_145b06e30, 32, 0, 0, 0, 0, DAT_142e97fb0, 1, 0, DAT_142e97fa0, 0, 0);
}
}   // namespace f4m_142b13a40

// @f4 0x142b13ab0
namespace f4m_142b13ab0 {
extern const char* DAT_146576ab0;
extern const char* DAT_146576ab8;
extern void* DAT_146576ac0;
extern void* DAT_146576ac8;
extern void* DAT_146576ad0;
extern unsigned __int64 DAT_146576ad8;
void* FUN_141e12600();
void FUN_141e125d0(void* apObject);
void FUN_141e125f0(void* apObject);

void FUN_142b13ab0()
{
	void* pType = FUN_141e12600();
	DAT_146576ab0 = "hknpBSMaterialProperties";
	DAT_146576ab8 = "!hknpBSMaterialProperties";
	DAT_146576ac0 = FUN_141e125d0;
	DAT_146576ac8 = FUN_141e125f0;
	DAT_146576ad0 = pType;
	DAT_146576ad8 = 0x20;
}
}   // namespace f4m_142b13ab0

// @f4 0x142b13b10
namespace f4m_142b13b10 {
struct HavokTypeInfo
{
    const char* name;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int finishing);
    void (*cleanupLoadedObject)(void* object);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo DAT_146576a30;

void FUN_141e12590(void* object, int finishing);
void FUN_141e125b0(void* object);
const void* FUN_141e125c0();

void FUN_142b13b10()
{
    const void* vtable = FUN_141e125c0();
    DAT_146576a30.name = "hknpBSMaterial";
    DAT_146576a30.scopedName = "!hknpBSMaterial";
    DAT_146576a30.finishLoadedObject = FUN_141e12590;
    DAT_146576a30.cleanupLoadedObject = FUN_141e125b0;
    DAT_146576a30.vtable = vtable;
    DAT_146576a30.objectSize = 0x18;
}
}   // namespace f4m_142b13b10

// @f4 0x142b13b70
namespace f4m_142b13b70 {
extern unsigned char DAT_142e981b0[];
extern unsigned char DAT_146575230[];
extern unsigned char DAT_146576ae0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b13b70()
{
    FUN_1414ff350(DAT_146576ae0, "hkpLimitedForceConstraintMotor", DAT_146575230, 32, 0, 0, 0, 0, DAT_142e981b0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b13b70

// @f4 0x142b13be0
namespace f4m_142b13be0 {
extern unsigned char DAT_146576b30[];
extern unsigned char DAT_146576c80[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142b13be0()
{
    FUN_1414ff350(DAT_146576b30, "hkaParameterizedReferenceFrame", DAT_146576c80, 96, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b13be0

// @f4 0x142b13c40
namespace f4m_142b13c40 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass DAT_146576b80;
extern const hkClass DAT_146576b30;
extern const hkClassMember DAT_142e98220[];

hkClass* FUN_1414ff350(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
    const hkClassInterface* interfaces, int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
    const hkClassMember* members, int32_t memberCount, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void FUN_142b13c40()
{
    FUN_1414ff350(&DAT_146576b80, "hkaAngularReferenceFrame", &DAT_146576b30, 0x70,
        0, 0, 0, 0, DAT_142e98220, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b13c40

// @f4 0x142b13cb0
namespace f4m_142b13cb0 {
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

extern hkTypeInfo DAT_146576bd0;
const void* FUN_141e126d0();
void FUN_141e126a0(void* object, int finishing);
void FUN_141e126c0(void* object);

// src: string ("hkaAngularReferenceFrame" type info registration)
void InitTypeInfo_hkaAngularReferenceFrame()
{
    const void* vtable = FUN_141e126d0();
    DAT_146576bd0.typeName = "hkaAngularReferenceFrame";
    DAT_146576bd0.scopedName = "!hkaAngularReferenceFrame";
    DAT_146576bd0.finishLoadedObject = FUN_141e126a0;
    DAT_146576bd0.cleanupLoadedObject = FUN_141e126c0;
    DAT_146576bd0.vtable = vtable;
    DAT_146576bd0.size = 0x70;
}
}   // namespace f4m_142b13cb0

// @f4 0x142b13d10
namespace f4m_142b13d10 {
// Havok reflection class object; FUN_1414ff350 is its constructor (hkClass::hkClass), called here by the
// static initializer of the class object (a defined global cannot be bound by f4check, so it is declared extern).
struct hkClass_142b13d10
{
    void FUN_1414ff350(const char* name, const hkClass_142b13d10* parent, int objectSize,
                       const void* interfaces, int numInterfaces, const void* enums, int numEnums,
                       const void* members, int numMembers, const void* defaults,
                       const void* attributes, uint32_t flags, int version);
};

extern hkClass_142b13d10 DAT_146576c00;     // hkaAnimationPreviewColorContainerClass
extern hkClass_142b13d10 DAT_145b06e30;     // hkReferencedObjectClass
extern char DAT_142e982c0;                  // its member table

// Static initializer of hkaAnimationPreviewColorContainerClass.
void FUN_142b13d10()
{
    DAT_146576c00.FUN_1414ff350("hkaAnimationPreviewColorContainer", &DAT_145b06e30, 0x20,
                                0, 0, 0, 0, &DAT_142e982c0, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142b13d10

// @f4 0x142b13d80
namespace f4m_142b13d80 {
extern const char* DAT_146576c50;
extern const char* DAT_146576c58;
extern void* DAT_146576c60;
extern void* DAT_146576c68;
extern void* DAT_146576c70;
extern unsigned __int64 DAT_146576c78;
void* FUN_141e12740();
void FUN_141e12710(void* apObject);
void FUN_141e12730(void* apObject);

void FUN_142b13d80()
{
	void* pType = FUN_141e12740();
	DAT_146576c50 = "hkaAnimationPreviewColorContainer";
	DAT_146576c58 = "!hkaAnimationPreviewColorContainer";
	DAT_146576c60 = FUN_141e12710;
	DAT_146576c68 = FUN_141e12730;
	DAT_146576c70 = pType;
	DAT_146576c78 = 0x20;
}
}   // namespace f4m_142b13d80

// @f4 0x142b13de0
namespace f4m_142b13de0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_142e98370[];
extern unsigned char DAT_145b0acd0[];
extern unsigned char DAT_146576c80[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142b13de0()
{
    FUN_1414ff350(DAT_146576c80, "hkaDefaultAnimatedReferenceFrame", DAT_145b0acd0, 96,
                  0, 0, 0, 0, DAT_142e98370, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b13de0

// @f4 0x142b13e50
namespace f4m_142b13e50 {
extern const char* DAT_146576cd0;
extern const char* DAT_146576cd8;
extern void* DAT_146576ce0;
extern void* DAT_146576ce8;
extern void* DAT_146576cf0;
extern unsigned __int64 DAT_146576cf8;
void* FUN_141e12860();
void FUN_141e12830(void* apObject);
void FUN_141e12850(void* apObject);

void FUN_142b13e50()
{
	void* pType = FUN_141e12860();
	DAT_146576cd0 = "hkaDefaultAnimatedReferenceFrame";
	DAT_146576cd8 = "!hkaDefaultAnimatedReferenceFrame";
	DAT_146576ce0 = FUN_141e12830;
	DAT_146576ce8 = FUN_141e12850;
	DAT_146576cf0 = pType;
	DAT_146576cf8 = 0x60;
}
}   // namespace f4m_142b13e50

// @f4 0x142b13eb0
namespace f4m_142b13eb0 {
extern unsigned char DAT_142e984b8[];
extern unsigned char DAT_146576b30[];
extern unsigned char DAT_146576d00[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b13eb0()
{
    FUN_1414ff350(DAT_146576d00, "hkaDirectionalReferenceFrame", DAT_146576b30, 112, 0, 0, 0, 0, DAT_142e984b8, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b13eb0

// @f4 0x142b13f20
namespace f4m_142b13f20 {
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

extern hkTypeInfo DAT_146576d50;
const void* FUN_141e12b20();
void DAT_141e12af0(void* object, int finishing);
void DAT_141e12b10(void* object);

// src: string ("hkaDirectionalReferenceFrame" type info registration)
void InitTypeInfo_hkaDirectionalReferenceFrame()
{
    const void* vtable = FUN_141e12b20();
    DAT_146576d50.typeName = "hkaDirectionalReferenceFrame";
    DAT_146576d50.scopedName = "!hkaDirectionalReferenceFrame";
    DAT_146576d50.finishLoadedObject = DAT_141e12af0;
    DAT_146576d50.cleanupLoadedObject = DAT_141e12b10;
    DAT_146576d50.vtable = vtable;
    DAT_146576d50.size = 0x70;
}
}   // namespace f4m_142b13f20

// @f4 0x142b13f80
namespace f4m_142b13f80 {
extern unsigned char DAT_142e98530[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146576d80[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b13f80()
{
    FUN_1414ff350(DAT_146576d80, "hkaFootstepAnalysisInfo", DAT_145b06e30, 208, 0, 0, 0, 0, DAT_142e98530, 14, 0, 0, 0, 1);
}
}   // namespace f4m_142b13f80

// @f4 0x142b13ff0
namespace f4m_142b13ff0 {
extern unsigned char DAT_142e98760[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146576e00[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b13ff0()
{
    FUN_1414ff350(DAT_146576e00, "hkaFootstepAnalysisInfoContainer", DAT_145b06e30, 32, 0, 0, 0, 0, DAT_142e98760, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142b13ff0
