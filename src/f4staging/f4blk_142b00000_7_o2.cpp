// src/f4staging/f4blk_142b00000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b07030
namespace f4m_142b07030 {
extern char DAT_14656e350[];
extern char DAT_142e776a8[];
extern char DAT_145b07140[];
extern char DAT_142e77650[];
extern char DAT_142e77698[];
void FUN_1414ff350(void*, void*, void*, unsigned int, unsigned __int64, unsigned int, unsigned __int64, unsigned int, void*, unsigned int, unsigned __int64, void*, unsigned int, unsigned int);

void FUN_142b07030()
{
	FUN_1414ff350(DAT_14656e350, DAT_142e776a8, DAT_145b07140, 0xd0, 0, 0, 0, 0, DAT_142e77650, 1, 0, DAT_142e77698, 0, 1);
}
}   // namespace f4m_142b07030

// @f4 0x142b070a0
namespace f4m_142b070a0 {
extern const void* DAT_14656e3a0;
extern const void* DAT_14656e3a8;
extern void (*DAT_14656e3b0)();
extern void (*DAT_14656e3b8)();
extern void* DAT_14656e3c0;
extern unsigned __int64 DAT_14656e3c8;
extern char DAT_142e776a8[];
extern char DAT_142e776c0[];
void* FUN_141df12f0();
void FUN_141df12c0();
void FUN_141df12e0();

void FUN_142b070a0()
{
	void* pResult = FUN_141df12f0();
	DAT_14656e3a0 = DAT_142e776a8;
	DAT_14656e3a8 = DAT_142e776c0;
	DAT_14656e3b0 = FUN_141df12c0;
	DAT_14656e3b8 = FUN_141df12e0;
	DAT_14656e3c0 = pResult;
	DAT_14656e3c8 = 0xd0;
}
}   // namespace f4m_142b070a0

// @f4 0x142b07100
namespace f4m_142b07100 {
extern unsigned char DAT_142e776e0[];
extern unsigned char DAT_142e77a70[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_14656e3d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142b07100()
{
    FUN_1414ff350(DAT_14656e3d0, "BSEventOnFalseToTrueModifier", DAT_145b0a110, 168, 0, 0, 0, 0, DAT_142e776e0, 12, DAT_142e77a70, 0, 0, 1);
}
}   // namespace f4m_142b07100

// @f4 0x142b07170
namespace f4m_142b07170 {
extern const void* DAT_14656e420;
extern const void* DAT_14656e428;
extern void (*DAT_14656e430)();
extern void (*DAT_14656e438)();
extern void* DAT_14656e440;
extern unsigned __int64 DAT_14656e448;
extern char DAT_142e77c88[];
extern char DAT_142e77ca8[];
void* FUN_141df1360();
void FUN_141df1330();
void FUN_141df1350();

void FUN_142b07170()
{
	void* pResult = FUN_141df1360();
	DAT_14656e420 = DAT_142e77c88;
	DAT_14656e428 = DAT_142e77ca8;
	DAT_14656e430 = FUN_141df1330;
	DAT_14656e438 = FUN_141df1350;
	DAT_14656e440 = pResult;
	DAT_14656e448 = 0xa8;
}
}   // namespace f4m_142b07170

// @f4 0x142b071d0
namespace f4m_142b071d0 {
extern unsigned char DAT_142e77d10[];
extern unsigned char DAT_142e77d38[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_14656e450[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142b071d0()
{
    FUN_1414ff350(DAT_14656e450, "BSGetTimeStepModifier", DAT_145b0a110, 96, 0, 0, 0, 0, DAT_142e77d10, 1, DAT_142e77d38, 0, 0, 0);
}
}   // namespace f4m_142b071d0

// @f4 0x142b07240
namespace f4m_142b07240 {
extern const char* DAT_14656e4a0;
extern const char* DAT_14656e4a8;
extern void* DAT_14656e4b0;
extern void* DAT_14656e4b8;
extern void* DAT_14656e4c0;
extern unsigned __int64 DAT_14656e4c8;
void* FUN_141df13d0();
void FUN_141df13a0(void* apObject);
void FUN_141df13c0(void* apObject);

void FUN_142b07240()
{
	void* pType = FUN_141df13d0();
	DAT_14656e4a0 = "BSGetTimeStepModifier";
	DAT_14656e4a8 = "!BSGetTimeStepModifier";
	DAT_14656e4b0 = FUN_141df13a0;
	DAT_14656e4b8 = FUN_141df13c0;
	DAT_14656e4c0 = pType;
	DAT_14656e4c8 = 0x60;
}
}   // namespace f4m_142b07240

// @f4 0x142b072a0
namespace f4m_142b072a0 {
struct hkClass;
struct hkClassMember;
struct hkClassEnum;

extern hkClass DAT_14656e520;
extern hkClass DAT_145b09750;
extern const char DAT_142e78218[];
extern const hkClassMember DAT_142e77d90[];

void FUN_1414ff350(hkClass* klass, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces, const hkClassEnum* declaredEnums,
                   int numDeclaredEnums, const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const void* attributes, uint32_t flags, int describedVersion);

// Constructs the reflection class of BSIStateManagerModifier at startup.
void FUN_142b072a0()
{
    FUN_1414ff350(&DAT_14656e520, DAT_142e78218, &DAT_145b09750, 0x18, 0, 0, 0, 0, DAT_142e77d90, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b072a0

// @f4 0x142b07310
namespace f4m_142b07310 {
extern const char* DAT_14656e570;
extern const char* DAT_14656e578;
extern void* DAT_14656e580;
extern void* DAT_14656e588;
extern void* DAT_14656e590;
extern unsigned __int64 DAT_14656e598;
void* FUN_141df1470();
void FUN_141df1440(void* apObject);
void FUN_141df1460(void* apObject);

void FUN_142b07310()
{
	void* pType = FUN_141df1470();
	DAT_14656e570 = "BSIStateManagerModifierBSIStateManagerStateListener";
	DAT_14656e578 = "!BSIStateManagerModifier::BSIStateManagerStateListener";
	DAT_14656e580 = FUN_141df1440;
	DAT_14656e588 = FUN_141df1460;
	DAT_14656e590 = pType;
	DAT_14656e598 = 0x18;
}
}   // namespace f4m_142b07310

// @f4 0x142b07370
namespace f4m_142b07370 {
extern unsigned char DAT_142e77e50[];
extern unsigned char DAT_142e77ec8[];
extern unsigned char DAT_14656e4d0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142b07370()
{
    FUN_1414ff350(DAT_14656e4d0, "BSIStateManagerModifierBSiStateData", 0, 16, 0, 0, 0, 0, DAT_142e77e50, 3, DAT_142e77ec8, 0, 0, 0);
}
}   // namespace f4m_142b07370

// @f4 0x142b073e0
namespace f4m_142b073e0 {
extern unsigned char DAT_142e77f48[];
extern unsigned char DAT_142e77f60[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_14656e5a0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142b073e0()
{
    FUN_1414ff350(DAT_14656e5a0, "BSIStateManagerModifier", DAT_145b0a110, 136, 0, 0, 0, 0, DAT_142e77f60, 3, DAT_142e77f48, 0, 0, 1);
}
}   // namespace f4m_142b073e0

// @f4 0x142b07450
namespace f4m_142b07450 {
struct HavokTypeInfo
{
    const char* name;
    const char* scopedName;
    void (*finish)(void* object, int finishing);
    void (*cleanup)(void* object);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo DAT_14656e5f0;
void FUN_141df1480(void* object, int finishing);
void FUN_141df14a0(void* object);
const void* FUN_141df14b0();

void FUN_142b07450()
{
    const void* modifierVtable = FUN_141df14b0();
    DAT_14656e5f0.name = "BSIStateManagerModifier";
    DAT_14656e5f0.scopedName = "!BSIStateManagerModifier";
    DAT_14656e5f0.finish = FUN_141df1480;
    DAT_14656e5f0.cleanup = FUN_141df14a0;
    DAT_14656e5f0.vtable = modifierVtable;
    DAT_14656e5f0.objectSize = 0x88;
}
}   // namespace f4m_142b07450

// @f4 0x142b074b0
namespace f4m_142b074b0 {
extern unsigned char DAT_142e782c0[];
extern unsigned char DAT_145b02a90[];
extern unsigned char DAT_14656e620[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b074b0()
{
    FUN_1414ff350(DAT_14656e620, "hknpConvexShape", DAT_145b02a90, 64, 0, 0, 0, 0, DAT_142e782c0, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b074b0

// @f4 0x142b07520
namespace f4m_142b07520 {
extern const char* DAT_14656e670;
extern const char* DAT_14656e678;
extern void* DAT_14656e680;
extern void* DAT_14656e688;
extern void* DAT_14656e690;
extern unsigned __int64 DAT_14656e698;
void* FUN_141df1610();
void FUN_141df15e0(void* apObject);
void FUN_141df1600(void* apObject);

void FUN_142b07520()
{
	void* pType = FUN_141df1610();
	DAT_14656e670 = "hknpConvexShape";
	DAT_14656e678 = "!hknpConvexShape";
	DAT_14656e680 = FUN_141df15e0;
	DAT_14656e688 = FUN_141df1600;
	DAT_14656e690 = pType;
	DAT_14656e698 = 0x40;
}
}   // namespace f4m_142b07520

// @f4 0x142b07580
namespace f4m_142b07580 {
extern unsigned char DAT_142e78400[];
extern unsigned char DAT_142e784c8[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_14656e6a0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142b07580()
{
    FUN_1414ff350(DAT_14656e6a0, "BSInterpValueModifier", DAT_145b0a110, 112, 0, 0, 0, 0, DAT_142e78400, 5, DAT_142e784c8, 0, 0, 0);
}
}   // namespace f4m_142b07580

// @f4 0x142b075f0
namespace f4m_142b075f0 {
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

extern hkTypeInfo DAT_14656e6f0;
const void* FUN_141df1670();
void DAT_141df1640(void* object, int finishing);
void DAT_141df1660(void* object);

// src: string ("BSInterpValueModifier" type info registration)
void InitTypeInfo_BSInterpValueModifier()
{
    const void* vtable = FUN_141df1670();
    DAT_14656e6f0.typeName = "BSInterpValueModifier";
    DAT_14656e6f0.scopedName = "!BSInterpValueModifier";
    DAT_14656e6f0.finishLoadedObject = DAT_141df1640;
    DAT_14656e6f0.cleanupLoadedObject = DAT_141df1660;
    DAT_14656e6f0.vtable = vtable;
    DAT_14656e6f0.size = 0x70;
}
}   // namespace f4m_142b075f0

// @f4 0x142b07650
namespace f4m_142b07650 {
extern unsigned char DAT_142e78840[];
extern unsigned char DAT_142e789d0[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_14656e740[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142b07650()
{
    FUN_1414ff350(DAT_14656e740, "BSIsActiveModifier", DAT_145b0a110, 104, 0, 0, 0, 0, DAT_142e78840, 10, DAT_142e789d0, 0, 0, 1);
}
}   // namespace f4m_142b07650

// @f4 0x142b076c0
namespace f4m_142b076c0 {
extern const void* DAT_14656e790;
extern const void* DAT_14656e798;
extern void (*DAT_14656e7a0)();
extern void (*DAT_14656e7a8)();
extern void* DAT_14656e7b0;
extern unsigned __int64 DAT_14656e7b8;
extern char DAT_142e78ba8[];
extern char DAT_142e78bc0[];
void* FUN_141df16e0();
void FUN_141df16b0();
void FUN_141df16d0();

void FUN_142b076c0()
{
	void* pResult = FUN_141df16e0();
	DAT_14656e790 = DAT_142e78ba8;
	DAT_14656e798 = DAT_142e78bc0;
	DAT_14656e7a0 = FUN_141df16b0;
	DAT_14656e7a8 = FUN_141df16d0;
	DAT_14656e7b0 = pResult;
	DAT_14656e7b8 = 0x68;
}
}   // namespace f4m_142b076c0

// @f4 0x142b07720
namespace f4m_142b07720 {
extern uint8_t DAT_14656e7c0[];   // descriptor of the registered type
extern uint8_t DAT_145b0a110[];   // the type it derives from
extern uint8_t DAT_142e78cc0[];   // its member layout table

// Fills a type descriptor from the parts of its definition.  src: reasoned name
void FUN_1414ff350(void* descriptor, const char* name, void* base, uint32_t typeSize, void* reserved, uint32_t field14,
                   void* field18, uint32_t field20, void* layout, uint32_t field30, void* field38, void* field40,
                   uint32_t field48, uint32_t field4C);

// Registers the BSLimbCycleModifier type with the descriptor table.  src: STRING "BSLimbCycleModifier"
void initLimbCycleModifier()
{
    FUN_1414ff350(DAT_14656e7c0, "BSLimbCycleModifier", DAT_145b0a110, 0xa8, 0, 0, 0, 0, DAT_142e78cc0, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142b07720

// @f4 0x142b07790
namespace f4m_142b07790 {
extern const void* DAT_14656e810;
extern const void* DAT_14656e818;
extern void (*DAT_14656e820)();
extern void (*DAT_14656e828)();
extern void* DAT_14656e830;
extern unsigned __int64 DAT_14656e838;
extern char DAT_142e78ec8[];
extern char DAT_142e78ee0[];
void* FUN_141df1750();
void FUN_141df1720();
void FUN_141df1740();

void FUN_142b07790()
{
	void* pResult = FUN_141df1750();
	DAT_14656e810 = DAT_142e78ec8;
	DAT_14656e818 = DAT_142e78ee0;
	DAT_14656e820 = FUN_141df1720;
	DAT_14656e828 = FUN_141df1740;
	DAT_14656e830 = pResult;
	DAT_14656e838 = 0xa8;
}
}   // namespace f4m_142b07790

// @f4 0x142b077f0
namespace f4m_142b077f0 {
extern unsigned char DAT_142e78f00[];
extern const char DAT_142e79218[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_14656e840[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, int);

void FUN_142b077f0()
{
    FUN_1414ff350(DAT_14656e840, "BSLimbIKModifier", DAT_145b0a110, 128, 0, 0, 0, 0, DAT_142e78f00, 9, DAT_142e79218, 0, 0, 0);
}
}   // namespace f4m_142b077f0

// @f4 0x142b07860
namespace f4m_142b07860 {
extern const void* DAT_14656e890;
extern const void* DAT_14656e898;
extern void (*DAT_14656e8a0)();
extern void (*DAT_14656e8a8)();
extern void* DAT_14656e8b0;
extern unsigned __int64 DAT_14656e8b8;
extern char DAT_142e793f8[];
extern char DAT_142e79410[];
void* FUN_141df17c0();
void FUN_141df1790();
void FUN_141df17b0();

void FUN_142b07860()
{
	void* pResult = FUN_141df17c0();
	DAT_14656e890 = DAT_142e793f8;
	DAT_14656e898 = DAT_142e79410;
	DAT_14656e8a0 = FUN_141df1790;
	DAT_14656e8a8 = FUN_141df17b0;
	DAT_14656e8b0 = pResult;
	DAT_14656e8b8 = 0x80;
}
}   // namespace f4m_142b07860

// @f4 0x142b078c0
namespace f4m_142b078c0 {
class hkClass;
class hkClassMember;

extern hkClass DAT_14656e8c0;                 // BSLookAtCapturePoseModifier's class
extern hkClass DAT_145b0a110;                 // its parent class
extern const hkClassMember DAT_142e79430[];   // its declared members
extern const uint8_t DAT_142e79520[];         // its default values
// hkClass constructor
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces, const void* declaredEnums,
                   int numDeclaredEnums, const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const void* attributes, uint32_t flags, uint32_t describedVersion);

// src: STRING "BSLookAtCapturePoseModifier" (dynamic initializer of the class's reflection data)
void InitBSLookAtCapturePoseModifierClass()
{
    FUN_1414ff350(&DAT_14656e8c0, "BSLookAtCapturePoseModifier", &DAT_145b0a110, 0x60, nullptr, 0, nullptr, 0,
                  DAT_142e79430, 3, DAT_142e79520, nullptr, 0, 0);
}
}   // namespace f4m_142b078c0

// @f4 0x142b07930
namespace f4m_142b07930 {
extern const char* DAT_14656e910;
extern const char* DAT_14656e918;
extern void* DAT_14656e920;
extern void* DAT_14656e928;
extern void* DAT_14656e930;
extern unsigned __int64 DAT_14656e938;
void* FUN_141df1830();
void FUN_141df1800(void* apObject);
void FUN_141df1820(void* apObject);

void FUN_142b07930()
{
	void* pType = FUN_141df1830();
	DAT_14656e910 = "BSLookAtCapturePoseModifier";
	DAT_14656e918 = "!BSLookAtCapturePoseModifier";
	DAT_14656e920 = FUN_141df1800;
	DAT_14656e928 = FUN_141df1820;
	DAT_14656e930 = pType;
	DAT_14656e938 = 0x60;
}
}   // namespace f4m_142b07930

// @f4 0x142b07990
namespace f4m_142b07990 {
extern unsigned char DAT_142e795c0[];
extern unsigned char DAT_142e79cd0[];
extern unsigned char DAT_14385dc60[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_14656e940[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142b07990()
{
    FUN_1414ff350(DAT_14656e940, "BSLookAtModifier", DAT_145b0a110, 816, 0, 0, DAT_142e795c0, 2, DAT_14385dc60, 38, DAT_142e79cd0, 0, 0, 5);
}
}   // namespace f4m_142b07990

// @f4 0x142b07a10
namespace f4m_142b07a10 {
extern uint64_t DAT_14385dba8;
extern uint64_t DAT_14385dcc0;
extern uint64_t DAT_14385dba0;
extern uint64_t DAT_14385dd38;

// src: REASONED; Copies two static values in order.
void FUN_142b07a10() {
    DAT_14385dcc0 = DAT_14385dba8;
    DAT_14385dd38 = DAT_14385dba0;
}
}   // namespace f4m_142b07a10

// @f4 0x142b07a30
namespace f4m_142b07a30 {
extern const char* DAT_14656e990;
extern const char* DAT_14656e998;
extern void* DAT_14656e9a0;
extern void* DAT_14656e9a8;
extern void* DAT_14656e9b0;
extern unsigned __int64 DAT_14656e9b8;
void* FUN_141df18a0();
void FUN_141df1870(void* apObject);
void FUN_141df1890(void* apObject);

void FUN_142b07a30()
{
	void* pType = FUN_141df18a0();
	DAT_14656e990 = "BSLookAtModifier";
	DAT_14656e998 = "!BSLookAtModifier";
	DAT_14656e9a0 = FUN_141df1870;
	DAT_14656e9a8 = FUN_141df1890;
	DAT_14656e9b0 = pType;
	DAT_14656e9b8 = 0x330;
}
}   // namespace f4m_142b07a30

// @f4 0x142b07a90
namespace f4m_142b07a90 {
extern unsigned char DAT_142e7a840[];
extern unsigned char DAT_145b0bad0[];
extern unsigned char DAT_14656e9c0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b07a90()
{
    FUN_1414ff350(DAT_14656e9c0, "hkpWrappedConstraintData", DAT_145b0bad0, 32, 0, 0, 0, 0, DAT_142e7a840, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b07a90

// @f4 0x142b07b00
namespace f4m_142b07b00 {
extern unsigned char DAT_142e7a9d0[];
extern unsigned char DAT_14656ea60[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b07b00()
{
    FUN_1414ff350(DAT_14656ea60, "hkpBallAndSocketConstraintDataAtoms", 0, 80, 0, 0, 0, 0, DAT_142e7a9d0, 3, 0, 0, 0, 1);
}
}   // namespace f4m_142b07b00

// @f4 0x142b07b70
namespace f4m_142b07b70 {
extern unsigned char DAT_142e7aa48[];
extern unsigned char DAT_145b0bad0[];
extern unsigned char DAT_14656ea10[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b07b70()
{
    FUN_1414ff350(DAT_14656ea10, "hkpBallAndSocketConstraintData", DAT_145b0bad0, 112, 0, 0, 0, 0, DAT_142e7aa48, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b07b70

// @f4 0x142b07be0
namespace f4m_142b07be0 {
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

extern hkTypeInfo DAT_14656eab0;
const void* FUN_141df1960();
void FUN_141df1920(void* object, int finishing);
void DAT_141df1950(void* object);

// src: string ("hkpBallAndSocketConstraintData" type info registration)
void InitTypeInfo_hkpBallAndSocketConstraintData()
{
    const void* vtable = FUN_141df1960();
    DAT_14656eab0.typeName = "hkpBallAndSocketConstraintData";
    DAT_14656eab0.scopedName = "!hkpBallAndSocketConstraintData";
    DAT_14656eab0.finishLoadedObject = FUN_141df1920;
    DAT_14656eab0.cleanupLoadedObject = DAT_141df1950;
    DAT_14656eab0.vtable = vtable;
    DAT_14656eab0.size = 0x70;
}
}   // namespace f4m_142b07be0

// @f4 0x142b07c40
namespace f4m_142b07c40 {
// FUN_142b07c40: static initialiser for the reflection class record of "BSModifyOnceModifier".

struct hkClassRecord
{
    unsigned char pad00[0x50];
};

extern unsigned char DAT_142e7ab20[];
extern unsigned char DAT_142e7ab70[];
extern hkClassRecord DAT_145b0a110;
extern hkClassRecord DAT_14656eae0;

void FUN_1414ff350(hkClassRecord* a_class, const char* a_name, const hkClassRecord* a_parent, int a_objectSize,
                   const void* a_interfaces, int a_numInterfaces, const void* a_enums, int a_numEnums,
                   const void* a_members, int a_numMembers, const void* a_defaults, const void* a_attributes,
                   uint32_t a_flags, int a_version);

void FUN_142b07c40()
{
    FUN_1414ff350(&DAT_14656eae0, "BSModifyOnceModifier", &DAT_145b0a110, 0x80, 0, 0, 0, 0, DAT_142e7ab20, 2, DAT_142e7ab70, 0, 0, 1);
}
}   // namespace f4m_142b07c40

// @f4 0x142b07cb0
namespace f4m_142b07cb0 {
extern const void* DAT_14656eb30;
extern const void* DAT_14656eb38;
extern void (*DAT_14656eb40)();
extern void (*DAT_14656eb48)();
extern void* DAT_14656eb50;
extern unsigned __int64 DAT_14656eb58;
extern char DAT_142e7abd0[];
extern char DAT_142e7abe8[];
void* FUN_141df1a30();
void FUN_141df1a00();
void FUN_141df1a20();

void FUN_142b07cb0()
{
	void* pResult = FUN_141df1a30();
	DAT_14656eb30 = DAT_142e7abd0;
	DAT_14656eb38 = DAT_142e7abe8;
	DAT_14656eb40 = FUN_141df1a00;
	DAT_14656eb48 = FUN_141df1a20;
	DAT_14656eb50 = pResult;
	DAT_14656eb58 = 0x80;
}
}   // namespace f4m_142b07cb0

// @f4 0x142b07d10
namespace f4m_142b07d10 {
extern unsigned char DAT_142e7ad90[];
extern unsigned char DAT_142e7adb8[];
extern unsigned char DAT_14385e290[];
extern unsigned char DAT_14656eb90[];
extern unsigned char DAT_146576ae0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void FUN_142b07d10()
{
    FUN_1414ff350(DAT_14656eb90, "hkpCallbackConstraintMotor", DAT_146576ae0, 72, 0, 0, DAT_142e7ad90, 1, DAT_14385e290, 5, DAT_142e7adb8, 0, 0, 0);
}
}   // namespace f4m_142b07d10

// @f4 0x142b07d90
namespace f4m_142b07d90 {
extern uint64_t DAT_14385e280;
extern uint64_t DAT_14385e2c8;

// src: REASONED; Copies the static scalar value.
void FUN_142b07d90() {
    DAT_14385e2c8 = DAT_14385e280;
}
}   // namespace f4m_142b07d90

// @f4 0x142b07da0
namespace f4m_142b07da0 {
extern const void* DAT_14656eb60;
extern const void* DAT_14656eb68;
extern void (*DAT_14656eb70)();
extern void (*DAT_14656eb78)();
extern void* DAT_14656eb80;
extern unsigned __int64 DAT_14656eb88;
extern char DAT_142e7af10[];
extern char DAT_142e7af30[];
void* FUN_141df1aa0();
void FUN_141df1a70();
void FUN_141df1a90();

void FUN_142b07da0()
{
	void* pResult = FUN_141df1aa0();
	DAT_14656eb60 = DAT_142e7af10;
	DAT_14656eb68 = DAT_142e7af30;
	DAT_14656eb70 = FUN_141df1a70;
	DAT_14656eb78 = FUN_141df1a90;
	DAT_14656eb80 = pResult;
	DAT_14656eb88 = 0x48;
}
}   // namespace f4m_142b07da0

// @f4 0x142b07e00
namespace f4m_142b07e00 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_14656ebe0;
extern const hkClass DAT_145b077a0;
extern const hkClassMember DAT_142e7b010; extern const char DAT_142e7afd8;

hkClass* FUN_1414ff350(hkClass* descriptor, const char* name, const hkClass* parent,
                       int32_t objectSize, const hkClass* const* interfaces,
                       int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
                       const hkClassMember* members, int32_t memberCount, const void* defaults,
                       const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void FUN_142b07e00()
{
    FUN_1414ff350(&DAT_14656ebe0, "BSOffsetAnimationGenerator", &DAT_145b077a0,
                  0xf0, 0, 0, 0, 0, &DAT_142e7b010, 11, &DAT_142e7afd8, 0, 0, 1);
}
}   // namespace f4m_142b07e00

// @f4 0x142b07e70
namespace f4m_142b07e70 {
extern const void* DAT_14656ec30;
extern const void* DAT_14656ec38;
extern void (*DAT_14656ec40)();
extern void (*DAT_14656ec48)();
extern void* DAT_14656ec50;
extern unsigned __int64 DAT_14656ec58;
extern char DAT_142e7b4f8[];
extern char DAT_142e7b518[];
void* FUN_141df1be0();
void FUN_141df1bb0();
void FUN_141df1bd0();

void FUN_142b07e70()
{
	void* pResult = FUN_141df1be0();
	DAT_14656ec30 = DAT_142e7b4f8;
	DAT_14656ec38 = DAT_142e7b518;
	DAT_14656ec40 = FUN_141df1bb0;
	DAT_14656ec48 = FUN_141df1bd0;
	DAT_14656ec50 = pResult;
	DAT_14656ec58 = 0xf0;
}
}   // namespace f4m_142b07e70

// @f4 0x142b07ed0
namespace f4m_142b07ed0 {
extern unsigned char DAT_142e7b680[];
extern unsigned char DAT_14656ec60[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b07ed0()
{
    FUN_1414ff350(DAT_14656ec60, "hkpCogWheelConstraintDataAtoms", 0, 160, 0, 0, 0, 0, DAT_142e7b680, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b07ed0

// @f4 0x142b07f30
namespace f4m_142b07f30 {
extern unsigned char DAT_142e7b6d0[];
extern unsigned char DAT_145b0bad0[];
extern unsigned char DAT_14656ece0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b07f30()
{
    FUN_1414ff350(DAT_14656ece0, "hkpCogWheelConstraintData", DAT_145b0bad0, 192, 0, 0, 0, 0, DAT_142e7b6d0, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b07f30

// @f4 0x142b07fa0
namespace f4m_142b07fa0 {
extern const void* DAT_14656ecb0;
extern const void* DAT_14656ecb8;
extern void (*DAT_14656ecc0)();
extern void (*DAT_14656ecc8)();
extern void* DAT_14656ecd0;
extern unsigned __int64 DAT_14656ecd8;
extern char DAT_142e7b820[];
extern char DAT_142e7b840[];
void* FUN_141df1c90();
void FUN_141df1c50();
void FUN_141df1c80();

void FUN_142b07fa0()
{
	void* pResult = FUN_141df1c90();
	DAT_14656ecb0 = DAT_142e7b820;
	DAT_14656ecb8 = DAT_142e7b840;
	DAT_14656ecc0 = FUN_141df1c50;
	DAT_14656ecc8 = FUN_141df1c80;
	DAT_14656ecd0 = pResult;
	DAT_14656ecd8 = 0xc0;
}
}   // namespace f4m_142b07fa0
