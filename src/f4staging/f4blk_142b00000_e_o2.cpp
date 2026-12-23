// src/f4staging/f4blk_142b00000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b0e010
namespace f4m_142b0e010 {
extern unsigned char DAT_142e8b100[];
extern unsigned char DAT_146572c80[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0e010()
{
    FUN_1414ff350(DAT_146572c80, "hclSimClothDataTransferMotionData", 0, 48, 0, 0, 0, 0, DAT_142e8b100, 12, 0, 0, 0, 0);
}
}   // namespace f4m_142b0e010

// @f4 0x142b0e070
namespace f4m_142b0e070 {
struct hkClass;

// Registration record of one serializable Havok type.
struct TypeRegistration
{
    const char* name;
    const char* finishName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    const hkClass* typeClass;             // 0x20
    uint64_t size;                        // 0x28
};

extern TypeRegistration DAT_146572d20;

const hkClass* FUN_141e001a0();
void FUN_141e00160(void* object);
void FUN_141e00190(void* object);

// Static initializer: fills in the hclSimClothData type registration.
void FUN_142b0e070()
{
    const hkClass* typeClass = FUN_141e001a0();
    DAT_146572d20.name = "hclSimClothData";
    DAT_146572d20.finishName = "!hclSimClothData";
    DAT_146572d20.finishLoaded = FUN_141e00160;
    DAT_146572d20.cleanupLoaded = FUN_141e00190;
    DAT_146572d20.typeClass = typeClass;
    DAT_146572d20.size = 0x180;
}
}   // namespace f4m_142b0e070

// @f4 0x142b0e0d0
namespace f4m_142b0e0d0 {
extern unsigned char DAT_142e8bab0[];
extern unsigned char DAT_142e8bb20[];
extern unsigned char DAT_145b06ff0[];
extern unsigned char DAT_146572d50[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0e0d0()
{
    FUN_1414ff350(DAT_146572d50, "hknpExternMeshShape", DAT_145b06ff0, 112, 0, 0, DAT_142e8bb20, 1, DAT_142e8bab0, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0e0d0

// @f4 0x142b0e140
namespace f4m_142b0e140 {
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146572dd0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142b0e140()
{
    FUN_1414ff350(DAT_146572dd0, "hknpExternMeshShapeGeometry", DAT_145b06e30, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b0e140

// @f4 0x142b0e1a0
namespace f4m_142b0e1a0 {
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

extern hkTypeInfo DAT_146572da0;
const void* FUN_141e00af0();
void DAT_141e00ac0(void* object, int finishing);
void DAT_141e00ae0(void* object);

// src: string ("hknpExternMeshShape" type info registration)
void InitTypeInfo_hknpExternMeshShape()
{
    const void* vtable = FUN_141e00af0();
    DAT_146572da0.typeName = "hknpExternMeshShape";
    DAT_146572da0.scopedName = "!hknpExternMeshShape";
    DAT_146572da0.finishLoadedObject = DAT_141e00ac0;
    DAT_146572da0.cleanupLoadedObject = DAT_141e00ae0;
    DAT_146572da0.vtable = vtable;
    DAT_146572da0.size = 0x70;
}
}   // namespace f4m_142b0e1a0

// @f4 0x142b0e200
namespace f4m_142b0e200 {
extern unsigned char DAT_142e8bbf0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146572e20[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0e200()
{
    FUN_1414ff350(DAT_146572e20, "hclSimClothPose", DAT_145b06e30, 40, 0, 0, 0, 0, DAT_142e8bbf0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0e200

// @f4 0x142b0e270
namespace f4m_142b0e270 {
void FUN_141e00b30(void* object);
void FUN_141e00b60(void* object);
void* FUN_141e00b70();

struct TypeInfo_142b0e270
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142b0e270 DAT_146572e70;

// Registers the Havok type info for hclSimClothPose (src: STRING "hclSimClothPose").
void FUN_142b0e270()
{
    void* classInfo = FUN_141e00b70();
    DAT_146572e70.name = "hclSimClothPose";
    DAT_146572e70.scopedName = "!hclSimClothPose";
    DAT_146572e70.finishLoaded = FUN_141e00b30;
    DAT_146572e70.cleanupLoaded = FUN_141e00b60;
    DAT_146572e70.classInfo = classInfo;
    DAT_146572e70.size = 0x28;
}
}   // namespace f4m_142b0e270

// @f4 0x142b0e2d0
namespace f4m_142b0e2d0 {
extern unsigned char DAT_142e8bc80[];
extern unsigned char DAT_145b06ff0[];
extern unsigned char DAT_146572ea0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0e2d0()
{
    FUN_1414ff350(DAT_146572ea0, "hknpHeightFieldShape", DAT_145b06ff0, 240, 0, 0, 0, 0, DAT_142e8bc80, 10, 0, 0, 0, 2);
}
}   // namespace f4m_142b0e2d0

// @f4 0x142b0e340
namespace f4m_142b0e340 {
extern unsigned char DAT_142e8bf20[];
extern unsigned char DAT_1465708a0[];
extern unsigned char DAT_146572f40[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0e340()
{
    FUN_1414ff350(DAT_146572f40, "hclSimpleMeshBoneDeformOperator", DAT_1465708a0, 72, 0, 0, 0, 0, DAT_142e8bf20, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b0e340

// @f4 0x142b0e3b0
namespace f4m_142b0e3b0 {
extern unsigned char DAT_142e8bed0[];
extern unsigned char DAT_146572ef0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0e3b0()
{
    FUN_1414ff350(DAT_146572ef0, "hclSimpleMeshBoneDeformOperatorTriangleBonePair", 0, 4, 0, 0, 0, 0, DAT_142e8bed0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0e3b0

// @f4 0x142b0e410
namespace f4m_142b0e410 {
extern const void* DAT_146572f90;
extern const void* DAT_146572f98;
extern void (*DAT_146572fa0)();
extern void (*DAT_146572fa8)();
extern void* DAT_146572fb0;
extern unsigned __int64 DAT_146572fb8;
extern char DAT_142e8c0c8[];
extern char DAT_142e8c0e8[];
void* FUN_141e00d90();
void FUN_141e00d40();
void FUN_141e00d80();

void FUN_142b0e410()
{
	void* pResult = FUN_141e00d90();
	DAT_146572f90 = DAT_142e8c0c8;
	DAT_146572f98 = DAT_142e8c0e8;
	DAT_146572fa0 = FUN_141e00d40;
	DAT_146572fa8 = FUN_141e00d80;
	DAT_146572fb0 = pResult;
	DAT_146572fb8 = 0x48;
}
}   // namespace f4m_142b0e410

// @f4 0x142b0e470
namespace f4m_142b0e470 {
extern unsigned char DAT_142e8c150[];
extern unsigned char DAT_143860f78[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146572fc0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0e470()
{
    FUN_1414ff350(DAT_146572fc0, "hknpShapeTagCodec", DAT_145b06e30, 24, 0, 0, DAT_142e8c150, 1, DAT_143860f78, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142b0e470

// @f4 0x142b0e4e0
namespace f4m_142b0e4e0 {
extern uint64_t DAT_143860f70;
extern uint64_t DAT_143860f88;

// src: REASONED; Copies the static scalar value.
void FUN_142b0e4e0() {
    DAT_143860f88 = DAT_143860f70;
}
}   // namespace f4m_142b0e4e0

// @f4 0x142b0e4f0
namespace f4m_142b0e4f0 {
extern unsigned char DAT_142e8c1d0[];
extern unsigned char DAT_1465706c0[];
extern unsigned char DAT_146573010[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0e4f0()
{
    FUN_1414ff350(DAT_146573010, "hclSimpleWindAction", DAT_1465706c0, 80, 0, 0, 0, 0, DAT_142e8c1d0, 7, 0, 0, 0, 0);
}
}   // namespace f4m_142b0e4f0

// @f4 0x142b0e560
namespace f4m_142b0e560 {
extern const void* DAT_146573060;
extern const void* DAT_146573068;
extern void (*DAT_146573070)();
extern void (*DAT_146573078)();
extern void* DAT_146573080;
extern unsigned __int64 DAT_146573088;
extern char DAT_142e8c3e8[];
extern char DAT_142e8c400[];
void* FUN_141e01140();
void FUN_141e01110();
void FUN_141e01130();

void FUN_142b0e560()
{
	void* pResult = FUN_141e01140();
	DAT_146573060 = DAT_142e8c3e8;
	DAT_146573068 = DAT_142e8c400;
	DAT_146573070 = FUN_141e01110;
	DAT_146573078 = FUN_141e01130;
	DAT_146573080 = pResult;
	DAT_146573088 = 0x50;
}
}   // namespace f4m_142b0e560

// @f4 0x142b0e5c0
namespace f4m_142b0e5c0 {
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146573090[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142b0e5c0()
{
    FUN_1414ff350(DAT_146573090, "hknpVehicleAerodynamics", DAT_145b06e30, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b0e5c0

// @f4 0x142b0e620
namespace f4m_142b0e620 {
extern unsigned char DAT_142e8c430[];
extern unsigned char DAT_1465708a0[];
extern unsigned char DAT_1465730e0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0e620()
{
    FUN_1414ff350(DAT_1465730e0, "hclSimulateOperator", DAT_1465708a0, 72, 0, 0, 0, 0, DAT_142e8c430, 5, 0, 0, 0, 3);
}
}   // namespace f4m_142b0e620

// @f4 0x142b0e690
namespace f4m_142b0e690 {
extern const void* DAT_146573130;
extern const void* DAT_146573138;
extern void (*DAT_146573140)();
extern void (*DAT_146573148)();
extern void* DAT_146573150;
extern unsigned __int64 DAT_146573158;
extern char DAT_142ddfde8[];
extern char DAT_142e8c590[];
void* FUN_141e01300();
void FUN_141e012b0();
void FUN_141e012f0();

void FUN_142b0e690()
{
	void* pResult = FUN_141e01300();
	DAT_146573130 = DAT_142ddfde8;
	DAT_146573138 = DAT_142e8c590;
	DAT_146573140 = FUN_141e012b0;
	DAT_146573148 = FUN_141e012f0;
	DAT_146573150 = pResult;
	DAT_146573158 = 0x48;
}
}   // namespace f4m_142b0e690

// @f4 0x142b0e6f0
namespace f4m_142b0e6f0 {
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146573160[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142b0e6f0()
{
    FUN_1414ff350(DAT_146573160, "hknpVehicleBrake", DAT_145b06e30, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b0e6f0

// @f4 0x142b0e750
namespace f4m_142b0e750 {
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_1465731b0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142b0e750()
{
    FUN_1414ff350(DAT_1465731b0, "hknpVehicleDriverInput", DAT_145b06e30, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b0e750

// @f4 0x142b0e7b0
namespace f4m_142b0e7b0 {
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146573200[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142b0e7b0()
{
    FUN_1414ff350(DAT_146573200, "hknpVehicleDriverInputStatus", DAT_145b06e30, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b0e7b0

// @f4 0x142b0e810
namespace f4m_142b0e810 {
extern unsigned char DAT_142e8c670[];
extern unsigned char DAT_146573250[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0e810()
{
    FUN_1414ff350(DAT_146573250, "hclSkinOperatorBoneInfluence", 0, 2, 0, 0, 0, 0, DAT_142e8c670, 2, 0, 0, 0, 2);
}
}   // namespace f4m_142b0e810

// @f4 0x142b0e880
namespace f4m_142b0e880 {
extern unsigned char DAT_142e8c640[];
extern unsigned char DAT_142e8c6c0[];
extern unsigned char DAT_1465708a0[];
extern unsigned char DAT_1465732a0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0e880()
{
    FUN_1414ff350(DAT_1465732a0, "hclSkinOperator", DAT_1465708a0, 120, 0, 0, DAT_142e8c640, 1, DAT_142e8c6c0, 16, 0, 0, 0, 4);
}
}   // namespace f4m_142b0e880

// @f4 0x142b0e8f0
namespace f4m_142b0e8f0 {
extern const void* DAT_1465732f0;
extern const void* DAT_1465732f8;
extern void (*DAT_146573300)();
extern void (*DAT_146573308)();
extern void* DAT_146573310;
extern unsigned __int64 DAT_146573318;
extern char DAT_142ddfe60[];
extern char DAT_142e8ca60[];
void* FUN_141e01560();
void FUN_141e01510();
void FUN_141e01550();

void FUN_142b0e8f0()
{
	void* pResult = FUN_141e01560();
	DAT_1465732f0 = DAT_142ddfe60;
	DAT_1465732f8 = DAT_142e8ca60;
	DAT_146573300 = FUN_141e01510;
	DAT_146573308 = FUN_141e01550;
	DAT_146573310 = pResult;
	DAT_146573318 = 0x78;
}
}   // namespace f4m_142b0e8f0

// @f4 0x142b0e950
namespace f4m_142b0e950 {
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146573320[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142b0e950()
{
    FUN_1414ff350(DAT_146573320, "hknpVehicleEngine", DAT_145b06e30, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b0e950

// @f4 0x142b0e9b0
namespace f4m_142b0e9b0 {
extern unsigned char DAT_142e8cb90[];
extern unsigned char DAT_146573370[];
extern unsigned char DAT_1465708f0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0e9b0()
{
    FUN_1414ff350(DAT_146573370, "hclSphereShape", DAT_1465708f0, 48, 0, 0, 0, 0, DAT_142e8cb90, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b0e9b0

// @f4 0x142b0ea20
namespace f4m_142b0ea20 {
extern const char* DAT_1465733c0;
extern const char* DAT_1465733c8;
extern void* DAT_1465733d0;
extern void* DAT_1465733d8;
extern void* DAT_1465733e0;
extern unsigned __int64 DAT_1465733e8;
void* FUN_141e01890();
void FUN_141e01860(void* apObject);
void FUN_141e01880(void* apObject);

void FUN_142b0ea20()
{
	void* pType = FUN_141e01890();
	DAT_1465733c0 = "hclSphereShape";
	DAT_1465733c8 = "!hclSphereShape";
	DAT_1465733d0 = FUN_141e01860;
	DAT_1465733d8 = FUN_141e01880;
	DAT_1465733e0 = pType;
	DAT_1465733e8 = 0x30;
}
}   // namespace f4m_142b0ea20

// @f4 0x142b0ea80
namespace f4m_142b0ea80 {
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_1465733f0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142b0ea80()
{
    FUN_1414ff350(DAT_1465733f0, "hknpVehicleSteering", DAT_145b06e30, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b0ea80

// @f4 0x142b0eae0
namespace f4m_142b0eae0 {
extern unsigned char DAT_142e8cca8[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146573490[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0eae0()
{
    FUN_1414ff350(DAT_146573490, "hknpVehicleSuspension", DAT_145b06e30, 32, 0, 0, 0, 0, DAT_142e8cca8, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b0eae0

// @f4 0x142b0eb50
namespace f4m_142b0eb50 {
extern unsigned char DAT_142e8cc30[];
extern unsigned char DAT_146573440[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0eb50()
{
    FUN_1414ff350(DAT_146573440, "hknpVehicleSuspensionSuspensionWheelParameters", 0, 48, 0, 0, 0, 0, DAT_142e8cc30, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b0eb50

// @f4 0x142b0ebb0
namespace f4m_142b0ebb0 {
extern unsigned char DAT_142e8cd90[];
extern unsigned char DAT_146573530[];
extern unsigned char DAT_1465707b0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0ebb0()
{
    FUN_1414ff350(DAT_146573530, "hclStandardLinkConstraintSet", DAT_1465707b0, 48, 0, 0, 0, 0, DAT_142e8cd90, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b0ebb0

// @f4 0x142b0ec20
namespace f4m_142b0ec20 {
extern unsigned char DAT_142e8cdc0[];
extern unsigned char DAT_1465734e0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0ec20()
{
    FUN_1414ff350(DAT_1465734e0, "hclStandardLinkConstraintSetLink", 0, 12, 0, 0, 0, 0, DAT_142e8cdc0, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b0ec20

// @f4 0x142b0ec80
namespace f4m_142b0ec80 {
extern const char* DAT_146573580;
extern const char* DAT_146573588;
extern void* DAT_146573590;
extern void* DAT_146573598;
extern void* DAT_1465735a0;
extern unsigned __int64 DAT_1465735a8;
void* FUN_141e021d0();
void FUN_141e02180(void* apObject);
void FUN_141e021c0(void* apObject);

void FUN_142b0ec80()
{
	void* pType = FUN_141e021d0();
	DAT_146573580 = "hclStandardLinkConstraintSet";
	DAT_146573588 = "!hclStandardLinkConstraintSet";
	DAT_146573590 = FUN_141e02180;
	DAT_146573598 = FUN_141e021c0;
	DAT_1465735a0 = pType;
	DAT_1465735a8 = 0x30;
}
}   // namespace f4m_142b0ec80

// @f4 0x142b0ece0
namespace f4m_142b0ece0 {
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_1465735b0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142b0ece0()
{
    FUN_1414ff350(DAT_1465735b0, "hknpVehicleTransmission", DAT_145b06e30, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b0ece0

// @f4 0x142b0ed40
namespace f4m_142b0ed40 {
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146573600[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142b0ed40()
{
    FUN_1414ff350(DAT_146573600, "hknpVehicleVelocityDamper", DAT_145b06e30, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b0ed40

// @f4 0x142b0eda0
namespace f4m_142b0eda0 {
extern unsigned char DAT_142e8cf40[];
extern unsigned char DAT_146573650[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0eda0()
{
    FUN_1414ff350(DAT_146573650, "hclStandardLinkConstraintSetMxBatch", 0, 256, 0, 0, 0, 0, DAT_142e8cf40, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b0eda0

// @f4 0x142b0ee00
namespace f4m_142b0ee00 {
extern unsigned char DAT_142e8d0e0[];
extern unsigned char DAT_1465707b0[];
extern unsigned char DAT_1465736f0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0ee00()
{
    FUN_1414ff350(DAT_1465736f0, "hclStandardLinkConstraintSetMx", DAT_1465707b0, 64, 0, 0, 0, 0, DAT_142e8d0e0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0ee00

// @f4 0x142b0ee70
namespace f4m_142b0ee70 {
extern "C" {
    extern char DAT_1465736a0;
    extern char DAT_142e8d010;
    void FUN_1414ff350(void* dst, const char* name, void* p, int a,
                       unsigned long long a5, unsigned int a6,
                       unsigned long long a7, unsigned int a8,
                       void* a9, unsigned int a10,
                       unsigned long long a11, unsigned long long a12,
                       unsigned int a13, unsigned int a14);
}

void FUN_142b0ee70()
{
    FUN_1414ff350(&DAT_1465736a0, "hclStandardLinkConstraintSetMxSingle", 0, 0x10,
                  0ULL, 0U, 0ULL, 0U, &DAT_142e8d010, 5U, 0ULL, 0ULL, 0U, 0U);
}
}   // namespace f4m_142b0ee70

// @f4 0x142b0eed0
namespace f4m_142b0eed0 {
extern const char* DAT_146573740;
extern const char* DAT_146573748;
extern void* DAT_146573750;
extern void* DAT_146573758;
extern void* DAT_146573760;
extern unsigned __int64 DAT_146573768;
void* FUN_141e025d0();
void FUN_141e02580(void* apObject);
void FUN_141e025c0(void* apObject);

void FUN_142b0eed0()
{
	void* pType = FUN_141e025d0();
	DAT_146573740 = "hclStandardLinkConstraintSetMx";
	DAT_146573748 = "!hclStandardLinkConstraintSetMx";
	DAT_146573750 = FUN_141e02580;
	DAT_146573758 = FUN_141e025c0;
	DAT_146573760 = pType;
	DAT_146573768 = 0x40;
}
}   // namespace f4m_142b0eed0

// @f4 0x142b0ef30
namespace f4m_142b0ef30 {
extern unsigned char DAT_142e8d300[];
extern unsigned char DAT_142e8d330[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146573770[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0ef30()
{
    FUN_1414ff350(DAT_146573770, "hknpVehicleWheelCollide", DAT_145b06e30, 24, 0, 0, DAT_142e8d300, 1, DAT_142e8d330, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b0ef30

// @f4 0x142b0efa0
namespace f4m_142b0efa0 {
extern unsigned char DAT_142e8d4d0[];
extern const char DAT_142e8d830[];
extern unsigned char DAT_1465737c0[];
extern unsigned char DAT_1465738c0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, int);

void FUN_142b0efa0()
{
    FUN_1414ff350(DAT_1465737c0, "hknpBallGun", DAT_1465738c0, 144, 0, 0, 0, 0, DAT_142e8d4d0, 11, DAT_142e8d830, 0, 0, 0);
}
}   // namespace f4m_142b0efa0
