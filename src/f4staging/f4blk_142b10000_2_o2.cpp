// src/f4staging/f4blk_142b10000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b12030
namespace f4m_142b12030 {
extern unsigned char DAT_142e92fc0[];
extern unsigned char DAT_146573200[];
extern unsigned char DAT_1465757e0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b12030()
{
    FUN_1414ff350(DAT_1465757e0, "hknpVehicleDriverInputAnalogStatus", DAT_146573200, 32, 0, 0, 0, 0, DAT_142e92fc0, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b12030

// @f4 0x142b120a0
namespace f4m_142b120a0 {
extern const char* DAT_146575830;
extern const char* DAT_146575838;
extern void* DAT_146575840;
extern void* DAT_146575848;
extern void* DAT_146575850;
extern unsigned __int64 DAT_146575858;
void* FUN_141e07f60();
void FUN_141e07f30(void* apObject);
void FUN_141e07f50(void* apObject);

void FUN_142b120a0()
{
	void* pType = FUN_141e07f60();
	DAT_146575830 = "hknpVehicleDriverInputAnalogStatus";
	DAT_146575838 = "!hknpVehicleDriverInputAnalogStatus";
	DAT_146575840 = FUN_141e07f30;
	DAT_146575848 = FUN_141e07f50;
	DAT_146575850 = pType;
	DAT_146575858 = 0x20;
}
}   // namespace f4m_142b120a0

// @f4 0x142b12100
namespace f4m_142b12100 {
extern unsigned char DAT_142e933a0[];
extern unsigned char DAT_146573160[];
extern unsigned char DAT_1465758b0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b12100()
{
    FUN_1414ff350(DAT_1465758b0, "hknpVehicleDefaultBrake", DAT_146573160, 40, 0, 0, 0, 0, DAT_142e933a0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b12100

// @f4 0x142b12170
namespace f4m_142b12170 {
// Reflection type info record of the Havok brake class.
struct hkTypeInfo
{
    const char* m_typeName;
    const char* m_scopedName;
    void (*m_finishLoadedObjectFunction)(void*, int);
    void (*m_cleanupLoadedObjectFunction)(void*);
    const void* m_vtable;
    unsigned __int64 m_size;
};

extern hkTypeInfo DAT_146575900;
extern const char DAT_142e93530[];  // "hknpVehicleDefaultBrake"
extern const char DAT_142e93548[];  // "!hknpVehicleDefaultBrake"

void** FUN_141e08330();          // getVtablehknpVehicleDefaultBrake
void FUN_141e08300(void*, int);  // finishLoadedObjecthknpVehicleDefaultBrake
void FUN_141e08320(void*);       // cleanupLoadedObjecthknpVehicleDefaultBrake

// dynamic initializer for 'hknpVehicleDefaultBrakeTypeInfo'  // src: PDB 1.10.155
void FUN_142b12170()
{
    void** vtable = FUN_141e08330();
    DAT_146575900.m_typeName = DAT_142e93530;
    DAT_146575900.m_size = 40;  // sizeof(hknpVehicleDefaultBrake)
    DAT_146575900.m_scopedName = DAT_142e93548;
    DAT_146575900.m_finishLoadedObjectFunction = FUN_141e08300;
    DAT_146575900.m_cleanupLoadedObjectFunction = FUN_141e08320;
    DAT_146575900.m_vtable = vtable;
}
}   // namespace f4m_142b12170

// @f4 0x142b121d0
namespace f4m_142b121d0 {
extern unsigned char DAT_142e93320[];
extern unsigned char DAT_146575860[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b121d0()
{
    FUN_1414ff350(DAT_146575860, "hknpVehicleDefaultBrakeWheelBrakingProperties", 0, 12, 0, 0, 0, 0, DAT_142e93320, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b121d0

// @f4 0x142b12230
namespace f4m_142b12230 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

void FUN_1414ff350(hkClass* klass, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                   int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                   uint32_t flags, uint32_t version);

extern hkClass DAT_146575930;                // hknpVehicleDefaultEngineClass
extern hkClass DAT_146573320;                // its parent class
extern const hkClassMember DAT_142e93570[]; // its member table

// src: STRING "hknpVehicleDefaultEngine" (static construction of its reflection class)
void InitHknpVehicleDefaultEngineClass()
{
    FUN_1414ff350(&DAT_146575930, "hknpVehicleDefaultEngine", &DAT_146573320, 0x38, 0, 0, 0, 0, DAT_142e93570, 10, 0, 0,
                  0, 0);
}
}   // namespace f4m_142b12230

// @f4 0x142b122a0
namespace f4m_142b122a0 {
extern const void* DAT_146575980;
extern const void* DAT_146575988;
extern void (*DAT_146575990)();
extern void (*DAT_146575998)();
extern void* DAT_1465759a0;
extern unsigned __int64 DAT_1465759a8;
extern char DAT_142e93828[];
extern char DAT_142e93848[];
void* FUN_141e08730();
void FUN_141e08700();
void FUN_141e08720();

void FUN_142b122a0()
{
	void* pResult = FUN_141e08730();
	DAT_146575980 = DAT_142e93828;
	DAT_146575988 = DAT_142e93848;
	DAT_146575990 = FUN_141e08700;
	DAT_146575998 = FUN_141e08720;
	DAT_1465759a0 = pResult;
	DAT_1465759a8 = 0x38;
}
}   // namespace f4m_142b122a0

// @f4 0x142b12300
namespace f4m_142b12300 {
extern unsigned char DAT_142e93870[];
extern unsigned char DAT_1465759b0[];
extern unsigned char DAT_1465733f0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b12300()
{
    FUN_1414ff350(DAT_1465759b0, "hknpVehicleDefaultSteering", DAT_1465733f0, 40, 0, 0, 0, 0, DAT_142e93870, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b12300

// @f4 0x142b12370
namespace f4m_142b12370 {
extern uint64_t DAT_146575a28;
extern const char* DAT_146575a00;
extern void* DAT_146575a20;
extern const char* DAT_146575a08;
extern void (*DAT_146575a10)();
extern void (*DAT_146575a18)();

void* FUN_141e08930();
void DAT_141e08900();
void DAT_141e08920();

// Fills a global class descriptor record.
void FUN_142b12370()
{
    void* parent = FUN_141e08930();
    DAT_146575a28 = 0x28;
    DAT_146575a00 = "hknpVehicleDefaultSteering";
    DAT_146575a08 = "!hknpVehicleDefaultSteering";
    DAT_146575a10 = DAT_141e08900;
    DAT_146575a18 = DAT_141e08920;
    DAT_146575a20 = parent;
}
}   // namespace f4m_142b12370

// @f4 0x142b123d0
namespace f4m_142b123d0 {
extern unsigned char DAT_142e93c38[];
extern unsigned char DAT_142e93e70[];
extern unsigned char DAT_146575df0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b123d0()
{
    FUN_1414ff350(DAT_146575df0, "hclObjectSpaceDeformer", 0, 88, 0, 0, DAT_142e93c38, 1, DAT_142e93e70, 9, 0, 0, 0, 0);
}
}   // namespace f4m_142b123d0

// @f4 0x142b12440
namespace f4m_142b12440 {
extern unsigned char DAT_142e94030[];
extern unsigned char DAT_146575a30[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b12440()
{
    FUN_1414ff350(DAT_146575a30, "hclObjectSpaceDeformerFourBlendEntryBlock", 0, 224, 0, 0, 0, 0, DAT_142e94030, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b12440

// @f4 0x142b124a0
namespace f4m_142b124a0 {
extern unsigned char DAT_142e93a58[];
extern unsigned char DAT_146575b70[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b124a0()
{
    FUN_1414ff350(DAT_146575b70, "hclObjectSpaceDeformerLocalBlockP", 0, 128, 0, 0, 0, 0, DAT_142e93a58, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b124a0

// @f4 0x142b12500
namespace f4m_142b12500 {
extern unsigned char DAT_142e93b70[];
extern unsigned char DAT_146575bc0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b12500()
{
    FUN_1414ff350(DAT_146575bc0, "hclObjectSpaceDeformerLocalBlockPN", 0, 256, 0, 0, 0, 0, DAT_142e93b70, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b12500

// @f4 0x142b12560
namespace f4m_142b12560 {
extern unsigned char DAT_142e93c60[];
extern unsigned char DAT_146575c60[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b12560()
{
    FUN_1414ff350(DAT_146575c60, "hclObjectSpaceDeformerLocalBlockPNTB", 0, 512, 0, 0, 0, 0, DAT_142e93c60, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b12560

// @f4 0x142b125c0
namespace f4m_142b125c0 {
extern unsigned char DAT_142e93bc0[];
extern unsigned char DAT_146575c10[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b125c0()
{
    FUN_1414ff350(DAT_146575c10, "hclObjectSpaceDeformerLocalBlockPNT", 0, 384, 0, 0, 0, 0, DAT_142e93bc0, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b125c0

// @f4 0x142b12620
namespace f4m_142b12620 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass DAT_146575cb0;
extern const hkClassMember DAT_142e93af8;

hkClass* FUN_1414ff350(hkClass* type, const char* name, const hkClass* parent,
    int objectSize, const hkClassInterface* interfaces, int interfaceCount,
    const hkClassEnum* enums, int enumCount, const hkClassMember* members,
    int memberCount, const void* defaults, const hkCustomAttributes* attributes,
    uint32_t flags, int version);

void FUN_142b12620() {
    FUN_1414ff350(&DAT_146575cb0, "hclObjectSpaceDeformerLocalBlockUnpackedP",
        0, 0x100, 0, 0, 0, 0, &DAT_142e93af8, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b12620

// @f4 0x142b12680
namespace f4m_142b12680 {
extern unsigned char DAT_142e93d00[];
extern unsigned char DAT_146575d00[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b12680()
{
    FUN_1414ff350(DAT_146575d00, "hclObjectSpaceDeformerLocalBlockUnpackedPN", 0, 512, 0, 0, 0, 0, DAT_142e93d00, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b12680

// @f4 0x142b126e0
namespace f4m_142b126e0 {
extern unsigned char DAT_142e93dd0[];
extern unsigned char DAT_146575da0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b126e0()
{
    FUN_1414ff350(DAT_146575da0, "hclObjectSpaceDeformerLocalBlockUnpackedPNTB", 0, 1024, 0, 0, 0, 0, DAT_142e93dd0, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b126e0

// @f4 0x142b12740
namespace f4m_142b12740 {
extern unsigned char DAT_142e93d50[];
extern unsigned char DAT_146575d50[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b12740()
{
    FUN_1414ff350(DAT_146575d50, "hclObjectSpaceDeformerLocalBlockUnpackedPNT", 0, 768, 0, 0, 0, 0, DAT_142e93d50, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b12740

// @f4 0x142b127a0
namespace f4m_142b127a0 {
extern unsigned char DAT_142e93b20[];
extern unsigned char DAT_146575b20[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b127a0()
{
    FUN_1414ff350(DAT_146575b20, "hclObjectSpaceDeformerOneBlendEntryBlock", 0, 64, 0, 0, 0, 0, DAT_142e93b20, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b127a0

// @f4 0x142b12800
namespace f4m_142b12800 {
extern unsigned char DAT_142e939e0[];
extern unsigned char DAT_146575a80[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b12800()
{
    FUN_1414ff350(DAT_146575a80, "hclObjectSpaceDeformerThreeBlendEntryBlock", 0, 176, 0, 0, 0, 0, DAT_142e939e0, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b12800

// @f4 0x142b12860
namespace f4m_142b12860 {
extern unsigned char DAT_142e93a80[];
extern unsigned char DAT_146575ad0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b12860()
{
    FUN_1414ff350(DAT_146575ad0, "hclObjectSpaceDeformerTwoBlendEntryBlock", 0, 128, 0, 0, 0, 0, DAT_142e93a80, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b12860

// @f4 0x142b128c0
namespace f4m_142b128c0 {
extern unsigned char DAT_142e94598[];
extern unsigned char DAT_146575e90[];
extern unsigned char DAT_146573490[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b128c0()
{
    FUN_1414ff350(DAT_146575e90, "hknpVehicleDefaultSuspension", DAT_146573490, 48, 0, 0, 0, 0, DAT_142e94598, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b128c0

// @f4 0x142b12930
namespace f4m_142b12930 {
void FUN_141e08e00(void* object);
void FUN_141e08e20(void* object);
void* FUN_141e08e30();

struct TypeInfo_142b12930
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142b12930 DAT_146575ee0;

// Registers the Havok type info for hknpVehicleDefaultSuspension (src: STRING "hknpVehicleDefaultSuspension").
void FUN_142b12930()
{
    void* classInfo = FUN_141e08e30();
    DAT_146575ee0.name = "hknpVehicleDefaultSuspension";
    DAT_146575ee0.scopedName = "!hknpVehicleDefaultSuspension";
    DAT_146575ee0.finishLoaded = FUN_141e08e00;
    DAT_146575ee0.cleanupLoaded = FUN_141e08e20;
    DAT_146575ee0.classInfo = classInfo;
    DAT_146575ee0.size = 0x30;
}
}   // namespace f4m_142b12930

// @f4 0x142b12990
namespace f4m_142b12990 {
extern unsigned char DAT_142e94520[];
extern unsigned char DAT_146575e40[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b12990()
{
    FUN_1414ff350(DAT_146575e40, "hknpVehicleDefaultSuspensionWheelSpringSuspensionParameters", 0, 12, 0, 0, 0, 0, DAT_142e94520, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b12990

// @f4 0x142b129f0
namespace f4m_142b129f0 {
extern unsigned char DAT_142e94730[];
extern unsigned char DAT_1465735b0[];
extern unsigned char DAT_146575f10[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b129f0()
{
    FUN_1414ff350(DAT_146575f10, "hknpVehicleDefaultTransmission", DAT_1465735b0, 72, 0, 0, 0, 0, DAT_142e94730, 7, 0, 0, 0, 0);
}
}   // namespace f4m_142b129f0

// @f4 0x142b12a60
namespace f4m_142b12a60 {
extern const void* DAT_146575f60;
extern const void* DAT_146575f68;
extern void (*DAT_146575f70)();
extern void (*DAT_146575f78)();
extern void* DAT_146575f80;
extern unsigned __int64 DAT_146575f88;
extern char DAT_142e94968[];
extern char DAT_142e94988[];
void* FUN_141e09430();
void FUN_141e09400();
void FUN_141e09420();

void FUN_142b12a60()
{
	void* pResult = FUN_141e09430();
	DAT_146575f60 = DAT_142e94968;
	DAT_146575f68 = DAT_142e94988;
	DAT_146575f70 = FUN_141e09400;
	DAT_146575f78 = FUN_141e09420;
	DAT_146575f80 = pResult;
	DAT_146575f88 = 0x48;
}
}   // namespace f4m_142b12a60

// @f4 0x142b12ac0
namespace f4m_142b12ac0 {
extern unsigned char DAT_142e949b0[];
extern unsigned char DAT_146573600[];
extern unsigned char DAT_146575f90[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b12ac0()
{
    FUN_1414ff350(DAT_146575f90, "hknpVehicleDefaultVelocityDamper", DAT_146573600, 32, 0, 0, 0, 0, DAT_142e949b0, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b12ac0

// @f4 0x142b12b30
namespace f4m_142b12b30 {
extern const char* DAT_146575fe0;
extern const char* DAT_146575fe8;
extern void* DAT_146575ff0;
extern void* DAT_146575ff8;
extern void* DAT_146576000;
extern unsigned __int64 DAT_146576008;
void* FUN_141e096c0();
void FUN_141e09690(void* apObject);
void FUN_141e096b0(void* apObject);

void FUN_142b12b30()
{
	void* pType = FUN_141e096c0();
	DAT_146575fe0 = "hknpVehicleDefaultVelocityDamper";
	DAT_146575fe8 = "!hknpVehicleDefaultVelocityDamper";
	DAT_146575ff0 = FUN_141e09690;
	DAT_146575ff8 = FUN_141e096b0;
	DAT_146576000 = pType;
	DAT_146576008 = 0x20;
}
}   // namespace f4m_142b12b30

// @f4 0x142b12b90
namespace f4m_142b12b90 {
extern unsigned char DAT_142e94df0[];
extern unsigned char DAT_146572830[];
extern unsigned char DAT_146576060[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b12b90()
{
    FUN_1414ff350(DAT_146576060, "hknpVehicleInstance", DAT_146572830, 288, 0, 0, 0, 0, DAT_142e94df0, 27, 0, 0, 0, 0);
}
}   // namespace f4m_142b12b90

// @f4 0x142b12c00
namespace f4m_142b12c00 {
extern const void* DAT_1465760b0;
extern const void* DAT_1465760b8;
extern void (*DAT_1465760c0)();
extern void (*DAT_1465760c8)();
extern void* DAT_1465760d0;
extern unsigned __int64 DAT_1465760d8;
extern char DAT_142e955e8[];
extern char DAT_142e95600[];
void* FUN_141e098e0();
void FUN_141e098b0();
void FUN_141e098d0();

void FUN_142b12c00()
{
	void* pResult = FUN_141e098e0();
	DAT_1465760b0 = DAT_142e955e8;
	DAT_1465760b8 = DAT_142e95600;
	DAT_1465760c0 = FUN_141e098b0;
	DAT_1465760c8 = FUN_141e098d0;
	DAT_1465760d0 = pResult;
	DAT_1465760d8 = 0x120;
}
}   // namespace f4m_142b12c00

// @f4 0x142b12c60
namespace f4m_142b12c60 {
extern unsigned char DAT_142e94b20[];
extern unsigned char DAT_146576010[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b12c60()
{
    FUN_1414ff350(DAT_146576010, "hknpVehicleInstanceWheelInfo", 0, 192, 0, 0, 0, 0, DAT_142e94b20, 18, 0, 0, 0, 0);
}
}   // namespace f4m_142b12c60

// @f4 0x142b12cc0
namespace f4m_142b12cc0 {
extern unsigned char DAT_142e956c0[];
extern unsigned char DAT_146573770[];
extern unsigned char DAT_146576130[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b12cc0()
{
    FUN_1414ff350(DAT_146576130, "hknpVehicleLinearCastWheelCollide", DAT_146573770, 56, 0, 0, 0, 0, DAT_142e956c0, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b12cc0

// @f4 0x142b12d30
namespace f4m_142b12d30 {
extern const void* DAT_146576180;
extern const void* DAT_146576188;
extern void (*DAT_146576190)();
extern void (*DAT_146576198)();
extern void* DAT_1465761a0;
extern unsigned __int64 DAT_1465761a8;
extern char DAT_142e958f8[];
extern char DAT_142e95920[];
void* FUN_141e09be0();
void FUN_141e09b90();
void FUN_141e09bd0();

void FUN_142b12d30()
{
	void* pResult = FUN_141e09be0();
	DAT_146576180 = DAT_142e958f8;
	DAT_146576188 = DAT_142e95920;
	DAT_146576190 = FUN_141e09b90;
	DAT_146576198 = FUN_141e09bd0;
	DAT_1465761a0 = pResult;
	DAT_1465761a8 = 0x38;
}
}   // namespace f4m_142b12d30

// @f4 0x142b12d90
namespace f4m_142b12d90 {
extern unsigned char DAT_142e95620[];
extern unsigned char DAT_1465760e0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b12d90()
{
    FUN_1414ff350(DAT_1465760e0, "hknpVehicleLinearCastWheelCollideWheelState", 0, 128, 0, 0, 0, 0, DAT_142e95620, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b12d90

// @f4 0x142b12df0
namespace f4m_142b12df0 {
extern unsigned char DAT_146573770[];
extern unsigned char DAT_1465761b0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, uint32_t);

void FUN_142b12df0()
{
    FUN_1414ff350(DAT_1465761b0, "hknpVehicleRayCastWheelCollide", DAT_146573770, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1);
}
}   // namespace f4m_142b12df0

// @f4 0x142b12e50
namespace f4m_142b12e50 {
extern const char* DAT_146576200;
extern const char* DAT_146576208;
extern void* DAT_146576210;
extern void* DAT_146576218;
extern void* DAT_146576220;
extern unsigned __int64 DAT_146576228;
void* FUN_141e09fd0();
void FUN_141e09f80(void* apObject);
void FUN_141e09fc0(void* apObject);

void FUN_142b12e50()
{
	void* pType = FUN_141e09fd0();
	DAT_146576200 = "hknpVehicleRayCastWheelCollide";
	DAT_146576208 = "!hknpVehicleRayCastWheelCollide";
	DAT_146576210 = FUN_141e09f80;
	DAT_146576218 = FUN_141e09fc0;
	DAT_146576220 = pType;
	DAT_146576228 = 0x18;
}
}   // namespace f4m_142b12e50

// @f4 0x142b12eb0
namespace f4m_142b12eb0 {
extern unsigned char DAT_142e95a10[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146576230[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b12eb0()
{
    FUN_1414ff350(DAT_146576230, "hknpWorldSnapshot", DAT_145b06e30, 336, 0, 0, 0, 0, DAT_142e95a10, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b12eb0

// @f4 0x142b12f20
namespace f4m_142b12f20 {
// Run-time type record of a serialisable class: names, load hooks, vtable and size.
struct TypeRecord {
    const char* name;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int flag);
    void (*cleanupLoadedObject)(void* object);
    const void* vtable;
    size_t size;
};

extern TypeRecord DAT_146576280;
const void* FUN_141e0a110();
void FUN_141e0a0e0(void* object, int flag);
void FUN_141e0a100(void* object);

// Registers the type record of hknpWorldSnapshot.
void FUN_142b12f20()
{
    const void* vtable = FUN_141e0a110();
    DAT_146576280.name = "hknpWorldSnapshot";
    DAT_146576280.scopedName = "!hknpWorldSnapshot";
    DAT_146576280.finishLoadedObject = FUN_141e0a0e0;
    DAT_146576280.cleanupLoadedObject = FUN_141e0a100;
    DAT_146576280.vtable = vtable;
    DAT_146576280.size = 0x150;
}
}   // namespace f4m_142b12f20

// @f4 0x142b12f80
namespace f4m_142b12f80 {
extern unsigned char DAT_142e95c50[];
extern unsigned char DAT_143862910[];
extern unsigned char DAT_1465762b0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b12f80()
{
    FUN_1414ff350(DAT_1465762b0, "hknpBodyQuality", 0, 16, 0, 0, DAT_142e95c50, 1, DAT_143862910, 4, 0, 0, 0, 1);
}
}   // namespace f4m_142b12f80

// @f4 0x142b12ff0
namespace f4m_142b12ff0 {
extern "C" uint64_t DAT_143862900;
extern "C" uint64_t DAT_143862948;
extern "C" uint64_t DAT_143862970;

extern "C" void FUN_142b12ff0()
{
    uint64_t value = DAT_143862900;
    DAT_143862948 = value;
    DAT_143862970 = value;
}
}   // namespace f4m_142b12ff0
