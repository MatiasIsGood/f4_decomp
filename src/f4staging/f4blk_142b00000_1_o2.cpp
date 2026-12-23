// src/f4staging/f4blk_142b00000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b01000
namespace f4m_142b01000 {
extern unsigned char DAT_142e61900[];
extern unsigned char DAT_14656a5c0[];
extern unsigned char DAT_14656a6e0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b01000()
{
    FUN_1414ff350(DAT_14656a5c0, "hkMemoryResourceHandle", DAT_14656a6e0, 48, 0, 0, 0, 0, DAT_142e61900, 3, 0, 0, 0, 3);
}
}   // namespace f4m_142b01000

// @f4 0x142b01070
namespace f4m_142b01070 {
// Registers a Havok memory-resource handle descriptor with the global link table.
extern char DAT_14656a570[];
extern char DAT_142e619a0[];

extern void* FUN_1414ff350(void* dest, const char* name, void* flags, uint32_t tag,
                           void* slot0, uint32_t field14, void* field18, uint32_t field20,
                           void* record, uint32_t kind, void* field38, void* field40,
                           uint32_t field48, uint32_t field4c);

void FUN_142b01070()
{
    FUN_1414ff350(&DAT_14656a570, "hkMemoryResourceHandleExternalLink", nullptr, 16,
                  nullptr, 0, nullptr, 0, &DAT_142e619a0, 2, nullptr, nullptr, 0, 1);
}
}   // namespace f4m_142b01070

// @f4 0x142b010e0
namespace f4m_142b010e0 {
extern const char* DAT_14656a610;
extern const char* DAT_14656a618;
extern void* DAT_14656a620;
extern void* DAT_14656a628;
extern void* DAT_14656a630;
extern unsigned __int64 DAT_14656a638;
void* FUN_141de90f0();
void FUN_141de90c0(void* apObject);
void FUN_141de90e0(void* apObject);

void FUN_142b010e0()
{
	void* pType = FUN_141de90f0();
	DAT_14656a610 = "hkMemoryResourceHandle";
	DAT_14656a618 = "!hkMemoryResourceHandle";
	DAT_14656a620 = FUN_141de90c0;
	DAT_14656a628 = FUN_141de90e0;
	DAT_14656a630 = pType;
	DAT_14656a638 = 0x30;
}
}   // namespace f4m_142b010e0

// @f4 0x142b01140
namespace f4m_142b01140 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_14656a640;
extern const hkClass DAT_145b06e30;
extern hkClassEnum const DAT_142e61978[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkResourceBase"); named like the bound hkClassInit_ siblings
void hkClassInit_hkResourceBase()
{
    FUN_1414ff350(&DAT_14656a640, "hkResourceBase", &DAT_145b06e30, 0x10, 0, 0, DAT_142e61978, 1, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b01140

// @f4 0x142b011a0
namespace f4m_142b011a0 {
extern unsigned char DAT_14656a640[];
extern unsigned char DAT_14656a690[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142b011a0()
{
    FUN_1414ff350(DAT_14656a690, "hkResourceContainer", DAT_14656a640, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b011a0

// @f4 0x142b01200
namespace f4m_142b01200 {
extern unsigned char DAT_14656a640[];
extern unsigned char DAT_14656a6e0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142b01200()
{
    FUN_1414ff350(DAT_14656a6e0, "hkResourceHandle", DAT_14656a640, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b01200

// @f4 0x142b01260
namespace f4m_142b01260 {
extern const char DAT_142e61c80[];
extern unsigned char DAT_142e61d10[];
extern unsigned char DAT_14385a520[];
extern unsigned char DAT_14656a730[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, const char*, int64_t, int, uint32_t);

void FUN_142b01260()
{
    FUN_1414ff350(DAT_14656a730, "hkbHandIkControlData", 0, 96, 0, 0, DAT_142e61d10, 1, DAT_14385a520, 12, DAT_142e61c80, 0, 0, 2);
}
}   // namespace f4m_142b01260

// @f4 0x142b012e0
namespace f4m_142b012e0 {
extern void* DAT_14385a4d0;
extern void* DAT_14385a6c0;

void* FUN_142b012e0()
{
    DAT_14385a6c0 = DAT_14385a4d0;
    return DAT_14385a4d0;
}
}   // namespace f4m_142b012e0

// @f4 0x142b012f0
namespace f4m_142b012f0 {
extern unsigned char DAT_14656a780[];
extern unsigned char DAT_14656e620[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142b012f0()
{
    FUN_1414ff350(DAT_14656a780, "hknpSphereShape", DAT_14656e620, 64, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b012f0

// @f4 0x142b01350
namespace f4m_142b01350 {
extern const char* DAT_14656a7d0;
extern const char* DAT_14656a7d8;
extern void* DAT_14656a7e0;
extern void* DAT_14656a7e8;
extern void* DAT_14656a7f0;
extern unsigned __int64 DAT_14656a7f8;
void* FUN_141de92b0();
void FUN_141de9280(void* apObject);
void FUN_141de92a0(void* apObject);

void FUN_142b01350()
{
	void* pType = FUN_141de92b0();
	DAT_14656a7d0 = "hknpSphereShape";
	DAT_14656a7d8 = "!hknpSphereShape";
	DAT_14656a7e0 = FUN_141de9280;
	DAT_14656a7e8 = FUN_141de92a0;
	DAT_14656a7f0 = pType;
	DAT_14656a7f8 = 0x40;
}
}   // namespace f4m_142b01350

// @f4 0x142b013b0
namespace f4m_142b013b0 {
extern unsigned char DAT_142e62160[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656a850[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b013b0()
{
    FUN_1414ff350(DAT_14656a850, "hkcdPlanarCsgOperand", DAT_145b06e30, 64, 0, 0, 0, 0, DAT_142e62160, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b013b0

// @f4 0x142b01420
namespace f4m_142b01420 {
extern unsigned char DAT_142e62370[];
extern unsigned char DAT_14656a800[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b01420()
{
    FUN_1414ff350(DAT_14656a800, "hkcdPlanarCsgOperandGeomSource", 0, 24, 0, 0, 0, 0, DAT_142e62370, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b01420

// @f4 0x142b01480
namespace f4m_142b01480 {
extern const char* DAT_14656a8a0;
extern const char* DAT_14656a8a8;
extern void* DAT_14656a8b0;
extern void* DAT_14656a8b8;
extern void* DAT_14656a8c0;
extern unsigned __int64 DAT_14656a8c8;
void* FUN_141de9350();
void FUN_141de9320(void* apObject);
void FUN_141de9340(void* apObject);

void FUN_142b01480()
{
	void* pType = FUN_141de9350();
	DAT_14656a8a0 = "hkcdPlanarCsgOperand";
	DAT_14656a8a8 = "!hkcdPlanarCsgOperand";
	DAT_14656a8b0 = FUN_141de9320;
	DAT_14656a8b8 = FUN_141de9340;
	DAT_14656a8c0 = pType;
	DAT_14656a8c8 = 0x40;
}
}   // namespace f4m_142b01480

// @f4 0x142b014e0
namespace f4m_142b014e0 {
extern unsigned char DAT_142e62630[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656a8d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b014e0()
{
    FUN_1414ff350(DAT_14656a8d0, "hkcdPlanarEntity", DAT_145b06e30, 24, 0, 0, 0, 0, DAT_142e62630, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b014e0

// @f4 0x142b01550
namespace f4m_142b01550 {
extern const char* DAT_14656a920;
extern const char* DAT_14656a928;
extern void* DAT_14656a930;
extern void* DAT_14656a938;
extern void* DAT_14656a940;
extern unsigned __int64 DAT_14656a948;
void* FUN_141de9460();
void FUN_141de9430(void* apObject);
void FUN_141de9450(void* apObject);

void FUN_142b01550()
{
	void* pType = FUN_141de9460();
	DAT_14656a920 = "hkcdPlanarEntity";
	DAT_14656a928 = "!hkcdPlanarEntity";
	DAT_14656a930 = FUN_141de9430;
	DAT_14656a938 = FUN_141de9450;
	DAT_14656a940 = pType;
	DAT_14656a948 = 0x18;
}
}   // namespace f4m_142b01550

// @f4 0x142b015b0
namespace f4m_142b015b0 {
extern unsigned char DAT_142e62950[];
extern const char DAT_142e62b30[];
extern unsigned char DAT_14656a950[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, int);

void FUN_142b015b0()
{
    FUN_1414ff350(DAT_14656a950, "hkbKeyFrameControlData", 0, 48, 0, 0, 0, 0, DAT_142e62950, 12, DAT_142e62b30, 0, 0, 0);
}
}   // namespace f4m_142b015b0

// @f4 0x142b01620
namespace f4m_142b01620 {
extern unsigned char DAT_142e62bc8[];
extern unsigned char DAT_142e62c30[];
extern unsigned char DAT_14656a9a0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142b01620()
{
    FUN_1414ff350(DAT_14656a9a0, "hkbRigidBodyRagdollControlData", 0, 64, 0, 0, 0, 0, DAT_142e62c30, 2, DAT_142e62bc8, 0, 0, 2);
}
}   // namespace f4m_142b01620

// @f4 0x142b01690
namespace f4m_142b01690 {
extern unsigned char DAT_142e630c0[];
extern unsigned char DAT_14656a8d0[];
extern unsigned char DAT_14656a9f0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b01690()
{
    FUN_1414ff350(DAT_14656a9f0, "hkcdPlanarGeometry", DAT_14656a8d0, 48, 0, 0, 0, 0, DAT_142e630c0, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b01690

// @f4 0x142b01700
namespace f4m_142b01700 {
extern const char* DAT_14656aa40;
extern const char* DAT_14656aa48;
extern void* DAT_14656aa50;
extern void* DAT_14656aa58;
extern void* DAT_14656aa60;
extern unsigned __int64 DAT_14656aa68;
void* FUN_141de9760();
void FUN_141de9730(void* apObject);
void FUN_141de9750(void* apObject);

void FUN_142b01700()
{
	void* pType = FUN_141de9760();
	DAT_14656aa40 = "hkcdPlanarGeometry";
	DAT_14656aa48 = "!hkcdPlanarGeometry";
	DAT_14656aa50 = FUN_141de9730;
	DAT_14656aa58 = FUN_141de9750;
	DAT_14656aa60 = pType;
	DAT_14656aa68 = 0x30;
}
}   // namespace f4m_142b01700

// @f4 0x142b01760
namespace f4m_142b01760 {
extern unsigned char DAT_142e63320[];
extern unsigned char DAT_142e63350[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656aa70[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b01760()
{
    FUN_1414ff350(DAT_14656aa70, "hkcdPlanarGeometryPlanesCollection", DAT_145b06e30, 64, 0, 0, DAT_142e63320, 1, DAT_142e63350, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b01760

// @f4 0x142b017d0
namespace f4m_142b017d0 {
extern const char* DAT_14656aac0;
extern const char* DAT_14656aac8;
extern void* DAT_14656aad0;
extern void* DAT_14656aad8;
extern void* DAT_14656aae0;
extern unsigned __int64 DAT_14656aae8;
void* FUN_141de97d0();
void FUN_141de97a0(void* apObject);
void FUN_141de97c0(void* apObject);

void FUN_142b017d0()
{
	void* pType = FUN_141de97d0();
	DAT_14656aac0 = "hkcdPlanarGeometryPlanesCollection";
	DAT_14656aac8 = "!hkcdPlanarGeometryPlanesCollection";
	DAT_14656aad0 = FUN_141de97a0;
	DAT_14656aad8 = FUN_141de97c0;
	DAT_14656aae0 = pType;
	DAT_14656aae8 = 0x40;
}
}   // namespace f4m_142b017d0

// @f4 0x142b01830
namespace f4m_142b01830 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass DAT_14656aaf0;
extern const hkClass DAT_14656abc0;

hkClass* FUN_1414ff350(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
    const hkClassInterface* interfaces, int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
    const hkClassMember* members, int32_t memberCount, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void FUN_142b01830()
{
    FUN_1414ff350(&DAT_14656aaf0, "hkcdPlanarGeometryPolygonCollection", &DAT_14656abc0, 0xd90,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b01830

// @f4 0x142b01890
namespace f4m_142b01890 {
extern const char* DAT_14656ab40;
extern const char* DAT_14656ab48;
extern void* DAT_14656ab50;
extern void* DAT_14656ab58;
extern void* DAT_14656ab60;
extern unsigned __int64 DAT_14656ab68;
void* FUN_141de9840();
void FUN_141de9810(void* apObject);
void FUN_141de9830(void* apObject);

void FUN_142b01890()
{
	void* pType = FUN_141de9840();
	DAT_14656ab40 = "hkcdPlanarGeometryPolygonCollection";
	DAT_14656ab48 = "!hkcdPlanarGeometryPolygonCollection";
	DAT_14656ab50 = FUN_141de9810;
	DAT_14656ab58 = FUN_141de9830;
	DAT_14656ab60 = pType;
	DAT_14656ab68 = 0xd90;
}
}   // namespace f4m_142b01890

// @f4 0x142b018f0
namespace f4m_142b018f0 {
extern unsigned char DAT_142e63630[];
extern unsigned char DAT_14656ab70[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b018f0()
{
    FUN_1414ff350(DAT_14656ab70, "hkbMessageLog", 0, 16, 0, 0, 0, 0, DAT_142e63630, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b018f0

// @f4 0x142b01950
namespace f4m_142b01950 {
extern unsigned char DAT_142e637c0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656abc0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b01950()
{
    FUN_1414ff350(DAT_14656abc0, "hkcdPlanarGeometryPrimitivesCollection28", DAT_145b06e30, 3472, 0, 0, 0, 0, DAT_142e637c0, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b01950

// @f4 0x142b019c0
namespace f4m_142b019c0 {
extern const void* DAT_14656ac10;
extern const void* DAT_14656ac18;
extern void (*DAT_14656ac20)();
extern void (*DAT_14656ac28)();
extern void* DAT_14656ac30;
extern unsigned __int64 DAT_14656ac38;
extern char DAT_142e638c0[];
extern char DAT_142e638f0[];
void* FUN_141de9980();
void FUN_141de9950();
void FUN_141de9970();

void FUN_142b019c0()
{
	void* pResult = FUN_141de9980();
	DAT_14656ac10 = DAT_142e638c0;
	DAT_14656ac18 = DAT_142e638f0;
	DAT_14656ac20 = FUN_141de9950;
	DAT_14656ac28 = FUN_141de9970;
	DAT_14656ac30 = pResult;
	DAT_14656ac38 = 0xd90;
}
}   // namespace f4m_142b019c0

// @f4 0x142b01a20
namespace f4m_142b01a20 {
extern unsigned char DAT_142e63a98[];
extern unsigned char DAT_142e63ac0[];
extern unsigned char DAT_14656ac40[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142b01a20()
{
    FUN_1414ff350(DAT_14656ac40, "hkbPoweredRagdollControlData", 0, 32, 0, 0, 0, 0, DAT_142e63ac0, 5, DAT_142e63a98, 0, 0, 3);
}
}   // namespace f4m_142b01a20

// @f4 0x142b01a90
namespace f4m_142b01a90 {
extern unsigned char DAT_142e63ed0[];
extern unsigned char DAT_142e64020[];
extern unsigned char DAT_14656a8d0[];
extern unsigned char DAT_14656ad60[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b01a90()
{
    FUN_1414ff350(DAT_14656ad60, "hkcdPlanarSolid", DAT_14656a8d0, 48, 0, 0, DAT_142e63ed0, 1, DAT_142e64020, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b01a90

// @f4 0x142b01b00
namespace f4m_142b01b00 {
extern unsigned char DAT_142e63f00[];
extern unsigned char DAT_14656ad10[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b01b00()
{
    FUN_1414ff350(DAT_14656ad10, "hkcdPlanarSolidNode", 0, 28, 0, 0, 0, 0, DAT_142e63f00, 7, 0, 0, 0, 0);
}
}   // namespace f4m_142b01b00

// @f4 0x142b01b60
namespace f4m_142b01b60 {
extern unsigned char DAT_142e640a0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656ac90[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b01b60()
{
    FUN_1414ff350(DAT_14656ac90, "hkcdPlanarSolidNodeStorage", DAT_145b06e30, 40, 0, 0, 0, 0, DAT_142e640a0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b01b60

// @f4 0x142b01bd0
namespace f4m_142b01bd0 {
// Havok's run-time type information for one class: names, the post-load and clean-up callbacks, the vtable and the
// object size.
struct hkTypeInfo
{
	const char* m_typeName;
	const char* m_scopedName;
	void (*m_finishLoadedObjectFunction)();
	void (*m_cleanupLoadedObjectFunction)();
	const void* m_vtable;
	unsigned long long m_size;
};

extern hkTypeInfo DAT_14656ace0;

const void* FUN_141de9b50();
void FUN_141de9b20();
void FUN_141de9b40();

// Dynamic initialiser of the type information of hkcdPlanarSolid::NodeStorage.
void FUN_142b01bd0()
{
	const void* vtable = FUN_141de9b50();
	DAT_14656ace0.m_typeName = "hkcdPlanarSolidNodeStorage";
	DAT_14656ace0.m_scopedName = "!hkcdPlanarSolid::NodeStorage";
	DAT_14656ace0.m_finishLoadedObjectFunction = FUN_141de9b20;
	DAT_14656ace0.m_cleanupLoadedObjectFunction = FUN_141de9b40;
	DAT_14656ace0.m_vtable = vtable;
	DAT_14656ace0.m_size = 0x28;
}
}   // namespace f4m_142b01bd0

// @f4 0x142b01c30
namespace f4m_142b01c30 {
extern const char* DAT_14656adb0;
extern const char* DAT_14656adb8;
extern void* DAT_14656adc0;
extern void* DAT_14656adc8;
extern void* DAT_14656add0;
extern unsigned __int64 DAT_14656add8;
void* FUN_141de9bb0();
void FUN_141de9b80(void* apObject);
void FUN_141de9ba0(void* apObject);

void FUN_142b01c30()
{
	void* pType = FUN_141de9bb0();
	DAT_14656adb0 = "hkcdPlanarSolid";
	DAT_14656adb8 = "!hkcdPlanarSolid";
	DAT_14656adc0 = FUN_141de9b80;
	DAT_14656adc8 = FUN_141de9ba0;
	DAT_14656add0 = pType;
	DAT_14656add8 = 0x30;
}
}   // namespace f4m_142b01c30

// @f4 0x142b01c90
namespace f4m_142b01c90 {
extern unsigned char DAT_14385aa60[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656ade0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b01c90()
{
    FUN_1414ff350(DAT_14656ade0, "hkcdShape", DAT_145b06e30, 24, 0, 0, 0, 0, DAT_14385aa60, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b01c90

// @f4 0x142b01d00
namespace f4m_142b01d00 {
extern uint64_t DAT_14385aa40;
extern uint64_t DAT_14385aa98;
extern uint64_t DAT_14385aa48;
extern uint64_t DAT_14385aae8;

// src: REASONED; Copies two static values in order.
void FUN_142b01d00() {
    DAT_14385aa98 = DAT_14385aa40;
    DAT_14385aae8 = DAT_14385aa48;
}
}   // namespace f4m_142b01d00

// @f4 0x142b01d20
namespace f4m_142b01d20 {
extern char DAT_142e642e0[];
extern char DAT_14656ae60[];
void FUN_1414ff350(void* klass, const char* name, void* parent, int size, void* interfaces, int numInterfaces, void* enums, int numEnums, void* members, int numMembers, void* defaults, void* attributes, uint32_t flags, uint32_t version);

// Registers the reflection class hkcdShapeDispatchType (FUN_1414ff350).
void FUN_142b01d20()
{
    FUN_1414ff350(DAT_14656ae60, "hkcdShapeDispatchType", 0, 1, 0, 0, DAT_142e642e0, 1, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b01d20

// @f4 0x142b01d80
namespace f4m_142b01d80 {
extern char DAT_142e64338[];
extern char DAT_14656aeb0[];
void FUN_1414ff350(void* klass, const char* name, void* parent, int size, void* interfaces, int numInterfaces, void* enums, int numEnums, void* members, int numMembers, void* defaults, void* attributes, uint32_t flags, uint32_t version);

// Registers the reflection class hkcdShapeInfoCodecType (FUN_1414ff350).
void FUN_142b01d80()
{
    FUN_1414ff350(DAT_14656aeb0, "hkcdShapeInfoCodecType", 0, 1, 0, 0, DAT_142e64338, 1, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b01d80

// @f4 0x142b01de0
namespace f4m_142b01de0 {
extern char DAT_142e645d0[];
extern char DAT_14656af00[];
void FUN_1414ff350(void* klass, const char* name, void* parent, int size, void* interfaces, int numInterfaces, void* enums, int numEnums, void* members, int numMembers, void* defaults, void* attributes, uint32_t flags, uint32_t version);

// Registers the reflection class hkcdShapeType (FUN_1414ff350).
void FUN_142b01de0()
{
    FUN_1414ff350(DAT_14656af00, "hkcdShapeType", 0, 1, 0, 0, DAT_142e645d0, 1, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b01de0

// @f4 0x142b01e40
namespace f4m_142b01e40 {
extern const char* DAT_14656ae30;
extern const char* DAT_14656ae38;
extern void* DAT_14656ae40;
extern void* DAT_14656ae48;
extern void* DAT_14656ae50;
extern unsigned __int64 DAT_14656ae58;
void* FUN_141de9fb0();
void FUN_141de9f80(void* apObject);
void FUN_141de9fa0(void* apObject);

void FUN_142b01e40()
{
	void* pType = FUN_141de9fb0();
	DAT_14656ae30 = "hkcdShape";
	DAT_14656ae38 = "!hkcdShape";
	DAT_14656ae40 = FUN_141de9f80;
	DAT_14656ae48 = FUN_141de9fa0;
	DAT_14656ae50 = pType;
	DAT_14656ae58 = 0x18;
}
}   // namespace f4m_142b01e40

// @f4 0x142b01ea0
namespace f4m_142b01ea0 {
// src: reasoned
extern uint8_t DAT_14656af50[];
// src: reasoned
extern uint8_t DAT_142e64a60[];

// src: reasoned
extern void* FUN_1414ff350(
    void* outClass,
    const char* className,
    const void* parentClass,
    int32_t objectSize,
    const void* implementedInterfaces,
    int32_t numImplementedInterfaces,
    const void* declaredEnums,
    int32_t numDeclaredEnums,
    const void* declaredMembers,
    int32_t numDeclaredMembers,
    const void* defaults,
    const void* attributes,
    uint32_t flags,
    uint32_t describedVersion);

// hkcdPlanarGeometryPrimitivesPlane  // src: string in executable
void RegisterHkClass_hkcdPlanarGeometryPrimitivesPlane() {
    FUN_1414ff350(
        DAT_14656af50,
        "hkcdPlanarGeometryPrimitivesPlane",
        0,
        0x40,
        0,
        0,
        0,
        0,
        DAT_142e64a60,
        2,
        0,
        0,
        0,
        0);
}
}   // namespace f4m_142b01ea0

// @f4 0x142b01f00
namespace f4m_142b01f00 {
extern unsigned char DAT_142e64c10[];
extern unsigned char DAT_1465674b0[];
extern unsigned char DAT_14656afa0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b01f00()
{
    FUN_1414ff350(DAT_14656afa0, "hknpCapsuleShape", DAT_1465674b0, 112, 0, 0, 0, 0, DAT_142e64c10, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b01f00

// @f4 0x142b01f70
namespace f4m_142b01f70 {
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

extern hkTypeInfo DAT_14656aff0;
const void* FUN_141dea0a0();
void FUN_141dea070(void* object, int finishing);
void FUN_141dea090(void* object);

// src: string ("hknpCapsuleShape" type info registration)
void InitTypeInfo_hknpCapsuleShape()
{
    const void* vtable = FUN_141dea0a0();
    DAT_14656aff0.typeName = "hknpCapsuleShape";
    DAT_14656aff0.scopedName = "!hknpCapsuleShape";
    DAT_14656aff0.finishLoadedObject = FUN_141dea070;
    DAT_14656aff0.cleanupLoadedObject = FUN_141dea090;
    DAT_14656aff0.vtable = vtable;
    DAT_14656aff0.size = 0x70;
}
}   // namespace f4m_142b01f70

// @f4 0x142b01fd0
namespace f4m_142b01fd0 {
// Havok reflection descriptors.
struct hkClass;
struct hkClassEnum;
struct hkClassMember;
struct hkCustomAttributes;

extern hkClass DAT_14656b020;
extern hkClass DAT_145b06e30;
extern hkClassMember DAT_142e64c90;

hkClass* FUN_1414ff350(hkClass* self, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                       const hkClass** implementedInterfaces, int numImplementedInterfaces,
                       const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                       int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                       uint32_t flags, uint32_t describedVersion);

// Dynamic initializer: builds the reflection class for hkcdDynamicAabbTree (2 members, 0x20 bytes).
void FUN_142b01fd0()
{
    FUN_1414ff350(&DAT_14656b020, "hkcdDynamicAabbTree", &DAT_145b06e30, 0x20, 0, 0, 0, 0, &DAT_142e64c90, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b01fd0
