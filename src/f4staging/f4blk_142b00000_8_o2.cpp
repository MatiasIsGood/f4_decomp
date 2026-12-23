// src/f4staging/f4blk_142b00000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b08000
namespace f4m_142b08000 {
extern unsigned char DAT_142e7b938[];
extern unsigned char DAT_142e7b970[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_14656ed30[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142b08000()
{
    FUN_1414ff350(DAT_14656ed30, "BSPassByTargetTriggerModifier", DAT_145b0a110, 176, 0, 0, 0, 0, DAT_142e7b970, 5, DAT_142e7b938, 0, 0, 1);
}
}   // namespace f4m_142b08000

// @f4 0x142b08070
namespace f4m_142b08070 {
extern const void* DAT_14656ed80;
extern const void* DAT_14656ed88;
extern void (*DAT_14656ed90)();
extern void (*DAT_14656ed98)();
extern void* DAT_14656eda0;
extern unsigned __int64 DAT_14656eda8;
extern char DAT_142e7baf8[];
extern char DAT_142e7bb18[];
void* FUN_141df1e30();
void FUN_141df1e00();
void FUN_141df1e20();

void FUN_142b08070()
{
	void* pResult = FUN_141df1e30();
	DAT_14656ed80 = DAT_142e7baf8;
	DAT_14656ed88 = DAT_142e7bb18;
	DAT_14656ed90 = FUN_141df1e00;
	DAT_14656ed98 = FUN_141df1e20;
	DAT_14656eda0 = pResult;
	DAT_14656eda8 = 0xb0;
}
}   // namespace f4m_142b08070

// @f4 0x142b080d0
namespace f4m_142b080d0 {
extern unsigned char DAT_142e7bc80[];
extern unsigned char DAT_14656ee00[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b080d0()
{
    FUN_1414ff350(DAT_14656ee00, "hkpDeformableFixedConstraintDataAtoms", 0, 336, 0, 0, 0, 0, DAT_142e7bc80, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b080d0

// @f4 0x142b08130
namespace f4m_142b08130 {
// Builds the static hkClass descriptor for hkpDeformableFixedConstraintData: the
// hkClass named by the string below, derived from hkpConstraintData, 0x170 bytes
// large, with the single declared member "atoms".
// src: string "hkpDeformableFixedConstraintData" in the executable (reasoned name).

struct hkClass;
struct hkClassMember;
struct hkClassEnum;

// hkClass registration constructor: fills the class descriptor from its parts.
void FUN_1414ff350(hkClass* self, const char* name, const hkClass* parent, int objectSize,
                   const void* interfaces, int numImplementedInterfaces,
                   const hkClassEnum* enums, int numEnums, const hkClassMember* members,
                   int numMembers, const hkClass* describedClass, void* defaultObject,
                   uint32_t flags, int version);

// The descriptor this unit fills, its parent class, and the class's member table.
extern hkClass DAT_14656edb0;
extern const hkClass DAT_145b0bad0;
extern const hkClassMember DAT_142e7bcf8;

void hkpDeformableFixedConstraintData_RegisterClass()
{
    FUN_1414ff350(&DAT_14656edb0, "hkpDeformableFixedConstraintData", &DAT_145b0bad0, 0x170, 0, 0,
                  0, 0, &DAT_142e7bcf8, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b08130

// @f4 0x142b081a0
namespace f4m_142b081a0 {
extern const char* DAT_14656ee50;
extern const char* DAT_14656ee58;
extern void* DAT_14656ee60;
extern void* DAT_14656ee68;
extern void* DAT_14656ee70;
extern unsigned __int64 DAT_14656ee78;
void* FUN_141df1ee0();
void FUN_141df1ea0(void* apObject);
void FUN_141df1ed0(void* apObject);

void FUN_142b081a0()
{
	void* pType = FUN_141df1ee0();
	DAT_14656ee50 = "hkpDeformableFixedConstraintData";
	DAT_14656ee58 = "!hkpDeformableFixedConstraintData";
	DAT_14656ee60 = FUN_141df1ea0;
	DAT_14656ee68 = FUN_141df1ed0;
	DAT_14656ee70 = pType;
	DAT_14656ee78 = 0x170;
}
}   // namespace f4m_142b081a0

// @f4 0x142b08200
namespace f4m_142b08200 {
extern unsigned char DAT_142e7be50[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_14656ee80[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b08200()
{
    FUN_1414ff350(DAT_14656ee80, "BSRagdollContactListenerModifier", DAT_145b0a110, 120, 0, 0, 0, 0, DAT_142e7be50, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b08200

// @f4 0x142b08270
namespace f4m_142b08270 {
extern const void* DAT_14656eed0;
extern const void* DAT_14656eed8;
extern void (*DAT_14656eee0)();
extern void (*DAT_14656eee8)();
extern void* DAT_14656eef0;
extern unsigned __int64 DAT_14656eef8;
extern char DAT_142e7bf70[];
extern char DAT_142e7bf98[];
void* FUN_141df1fd0();
void FUN_141df1fa0();
void FUN_141df1fc0();

void FUN_142b08270()
{
	void* pResult = FUN_141df1fd0();
	DAT_14656eed0 = DAT_142e7bf70;
	DAT_14656eed8 = DAT_142e7bf98;
	DAT_14656eee0 = FUN_141df1fa0;
	DAT_14656eee8 = FUN_141df1fc0;
	DAT_14656eef0 = pResult;
	DAT_14656eef8 = 0x78;
}
}   // namespace f4m_142b08270

// @f4 0x142b082d0
namespace f4m_142b082d0 {
extern unsigned char DAT_142e7c100[];
extern unsigned char DAT_14656ef80[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b082d0()
{
    FUN_1414ff350(DAT_14656ef80, "hkpFixedConstraintDataAtoms", 0, 192, 0, 0, 0, 0, DAT_142e7c100, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b082d0

// @f4 0x142b08330
namespace f4m_142b08330 {
extern unsigned char DAT_142e7c1a0[];
extern unsigned char DAT_145b0bad0[];
extern unsigned char DAT_14656ef30[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b08330()
{
    FUN_1414ff350(DAT_14656ef30, "hkpFixedConstraintData", DAT_145b0bad0, 224, 0, 0, 0, 0, DAT_142e7c1a0, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b08330

// @f4 0x142b083a0
namespace f4m_142b083a0 {
// Havok's description of a serializable class.  src: Havok SDK naming (reasoned from the fields this code fills)
struct hkTypeInfo {
    const char* m_typeName;
    const char* m_scopedName;
    void (*m_finishLoadedObjectFunction)(void* object, int finishing);
    void (*m_cleanupLoadedObjectFunction)(void* object);
    const void* m_vtable;
    size_t m_size;
};

extern hkTypeInfo DAT_14656ef00;

void FUN_141df2040(void* object, int finishing);
void FUN_141df2070(void* object);
const void* FUN_141df2080();

// Start-up construction of the type description of hkpFixedConstraintData.
// src: STRING "hkpFixedConstraintData"
void FUN_142b083a0()
{
    const void* vtable = FUN_141df2080();
    DAT_14656ef00.m_typeName = "hkpFixedConstraintData";
    DAT_14656ef00.m_scopedName = "!hkpFixedConstraintData";
    DAT_14656ef00.m_finishLoadedObjectFunction = FUN_141df2040;
    DAT_14656ef00.m_cleanupLoadedObjectFunction = FUN_141df2070;
    DAT_14656ef00.m_vtable = vtable;
    DAT_14656ef00.m_size = 0xE0;
}
}   // namespace f4m_142b083a0

// @f4 0x142b08400
namespace f4m_142b08400 {
extern unsigned char DAT_142e7c240[];
extern unsigned char DAT_142e7c428[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_14656efd0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142b08400()
{
    FUN_1414ff350(DAT_14656efd0, "BSRandomAlarmModifier", DAT_145b0a110, 120, 0, 0, 0, 0, DAT_142e7c240, 5, DAT_142e7c428, 0, 0, 0);
}
}   // namespace f4m_142b08400

// @f4 0x142b08470
namespace f4m_142b08470 {
extern const void* DAT_14656f020;
extern const void* DAT_14656f028;
extern void (*DAT_14656f030)();
extern void (*DAT_14656f038)();
extern void* DAT_14656f040;
extern unsigned __int64 DAT_14656f048;
extern char DAT_142e7c548[];
extern char DAT_142e7c560[];
void* FUN_141df2160();
void FUN_141df2130();
void FUN_141df2150();

void FUN_142b08470()
{
	void* pResult = FUN_141df2160();
	DAT_14656f020 = DAT_142e7c548;
	DAT_14656f028 = DAT_142e7c560;
	DAT_14656f030 = FUN_141df2130;
	DAT_14656f038 = FUN_141df2150;
	DAT_14656f040 = pResult;
	DAT_14656f048 = 0x78;
}
}   // namespace f4m_142b08470

// @f4 0x142b084d0
namespace f4m_142b084d0 {
extern unsigned char DAT_142e7c6f0[];
extern unsigned char DAT_142e7c740[];
extern unsigned char DAT_14656f0d0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b084d0()
{
    FUN_1414ff350(DAT_14656f0d0, "hkpHingeLimitsDataAtoms", 0, 144, 0, 0, DAT_142e7c6f0, 1, DAT_142e7c740, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b084d0

// @f4 0x142b08540
namespace f4m_142b08540 {
extern unsigned char DAT_142e7c718[];
extern unsigned char DAT_145b0bad0[];
extern unsigned char DAT_14656f080[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b08540()
{
    FUN_1414ff350(DAT_14656f080, "hkpHingeLimitsData", DAT_145b0bad0, 176, 0, 0, 0, 0, DAT_142e7c718, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b08540

// @f4 0x142b085b0
namespace f4m_142b085b0 {
extern const void* DAT_14656f050;
extern const void* DAT_14656f058;
extern void (*DAT_14656f060)();
extern void (*DAT_14656f068)();
extern void* DAT_14656f070;
extern unsigned __int64 DAT_14656f078;
extern char DAT_142e7c830[];
extern char DAT_142e7c848[];
void* FUN_141df2210();
void FUN_141df21d0();
void FUN_141df2200();

void FUN_142b085b0()
{
	void* pResult = FUN_141df2210();
	DAT_14656f050 = DAT_142e7c830;
	DAT_14656f058 = DAT_142e7c848;
	DAT_14656f060 = FUN_141df21d0;
	DAT_14656f068 = FUN_141df2200;
	DAT_14656f070 = pResult;
	DAT_14656f078 = 0xb0;
}
}   // namespace f4m_142b085b0

// @f4 0x142b08610
namespace f4m_142b08610 {
extern unsigned char DAT_142e7c860[];
extern unsigned char DAT_145b077a0[];
extern unsigned char DAT_14656f120[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b08610()
{
    FUN_1414ff350(DAT_14656f120, "BSRetargetBodyBlend", DAT_145b077a0, 176, 0, 0, 0, 0, DAT_142e7c860, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b08610

// @f4 0x142b08680
namespace f4m_142b08680 {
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

extern hkTypeInfo DAT_14656f170;
const void* FUN_141df22e0();
void DAT_141df22b0(void* object, int finishing);
void DAT_141df22d0(void* object);

// src: string ("BSRetargetBodyBlend" type info registration)
void InitTypeInfo_BSRetargetBodyBlend()
{
    const void* vtable = FUN_141df22e0();
    DAT_14656f170.typeName = "BSRetargetBodyBlend";
    DAT_14656f170.scopedName = "!BSRetargetBodyBlend";
    DAT_14656f170.finishLoadedObject = DAT_141df22b0;
    DAT_14656f170.cleanupLoadedObject = DAT_141df22d0;
    DAT_14656f170.vtable = vtable;
    DAT_14656f170.size = 0xb0;
}
}   // namespace f4m_142b08680

// @f4 0x142b086e0
namespace f4m_142b086e0 {
extern unsigned char DAT_142e7ca70[];
extern unsigned char DAT_142e7cac0[];
extern unsigned char DAT_14656f220[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b086e0()
{
    FUN_1414ff350(DAT_14656f220, "hkpLimitedHingeConstraintDataAtoms", 0, 272, 0, 0, DAT_142e7ca70, 1, DAT_142e7cac0, 7, 0, 0, 0, 1);
}
}   // namespace f4m_142b086e0

// @f4 0x142b08750
namespace f4m_142b08750 {
extern unsigned char DAT_142e7ca98[];
extern unsigned char DAT_145b0bad0[];
extern unsigned char DAT_14656f1d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b08750()
{
    FUN_1414ff350(DAT_14656f1d0, "hkpLimitedHingeConstraintData", DAT_145b0bad0, 304, 0, 0, 0, 0, DAT_142e7ca98, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b08750

// @f4 0x142b087c0
namespace f4m_142b087c0 {
extern const char* DAT_14656f1a0;
extern const char* DAT_14656f1a8;
extern void* DAT_14656f1b0;
extern void* DAT_14656f1b8;
extern void* DAT_14656f1c0;
extern unsigned __int64 DAT_14656f1c8;
void* FUN_141df23b0();
void FUN_141df2360(void* apObject);
void FUN_141df23a0(void* apObject);

void FUN_142b087c0()
{
	void* pType = FUN_141df23b0();
	DAT_14656f1a0 = "hkpLimitedHingeConstraintData";
	DAT_14656f1a8 = "!hkpLimitedHingeConstraintData";
	DAT_14656f1b0 = FUN_141df2360;
	DAT_14656f1b8 = FUN_141df23a0;
	DAT_14656f1c0 = pType;
	DAT_14656f1c8 = 0x130;
}
}   // namespace f4m_142b087c0

// @f4 0x142b08820
namespace f4m_142b08820 {
extern unsigned char DAT_142e7cdd8[];
extern unsigned char DAT_142e7ce00[];
extern unsigned char DAT_14656f2f0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b08820()
{
    FUN_1414ff350(DAT_14656f2f0, "hkpLinearClearanceConstraintDataAtoms", 0, 288, 0, 0, DAT_142e7cdd8, 1, DAT_142e7ce00, 9, 0, 0, 0, 0);
}
}   // namespace f4m_142b08820

// @f4 0x142b08890
namespace f4m_142b08890 {
struct HavokClass142b08890;
// The class, its parent class, enum and member tables.
extern HavokClass142b08890 DAT_14656f2a0;
extern HavokClass142b08890 DAT_145b0bad0;
extern char DAT_142e7cd90[];
extern char DAT_142e7cf68[];
// hkClass constructor.
void FUN_1414ff350(HavokClass142b08890* klass, const char* name, const HavokClass142b08890* parent, int32_t objectSize,
                   const void* interfaces, int32_t interfaceCount, const void* enums, int32_t enumCount,
                   const void* members, int32_t memberCount, const void* defaults, const void* attributes,
                   uint32_t flags, uint32_t version);

// src: string "hkpLinearClearanceConstraintData" - static initializer of its hkClass.
void FUN_142b08890()
{
    FUN_1414ff350(&DAT_14656f2a0, "hkpLinearClearanceConstraintData", &DAT_145b0bad0, 0x140, NULL, 0,
                  DAT_142e7cd90, 1, DAT_142e7cf68, 1, NULL, NULL, 0, 0);
}
}   // namespace f4m_142b08890

// @f4 0x142b08900
namespace f4m_142b08900 {
extern const void* DAT_14656f270;
extern const void* DAT_14656f278;
extern void (*DAT_14656f280)();
extern void (*DAT_14656f288)();
extern void* DAT_14656f290;
extern unsigned __int64 DAT_14656f298;
extern char DAT_142e7d140[];
extern char DAT_142e7d168[];
void* FUN_141df24f0();
void FUN_141df24a0();
void FUN_141df24e0();

void FUN_142b08900()
{
	void* pResult = FUN_141df24f0();
	DAT_14656f270 = DAT_142e7d140;
	DAT_14656f278 = DAT_142e7d168;
	DAT_14656f280 = FUN_141df24a0;
	DAT_14656f288 = FUN_141df24e0;
	DAT_14656f290 = pResult;
	DAT_14656f298 = 0x140;
}
}   // namespace f4m_142b08900

// @f4 0x142b08960
namespace f4m_142b08960 {
extern const char DAT_142e7d5a0[];
extern unsigned char DAT_142e7d7c0[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_14656f340[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void FUN_142b08960()
{
    FUN_1414ff350(DAT_14656f340, "BSReverseSpineTwistModifier", DAT_145b0a110, 256, 0, 0, 0, 0, DAT_142e7d7c0, 18, DAT_142e7d5a0, 0, 0, 2);
}
}   // namespace f4m_142b08960

// @f4 0x142b089d0
namespace f4m_142b089d0 {
extern const void* DAT_14656f390;
extern const void* DAT_14656f398;
extern void (*DAT_14656f3a0)();
extern void (*DAT_14656f3a8)();
extern void* DAT_14656f3b0;
extern unsigned __int64 DAT_14656f3b8;
extern char DAT_142e7e108[];
extern char DAT_142e7e128[];
void* FUN_141df2690();
void FUN_141df2660();
void FUN_141df2680();

void FUN_142b089d0()
{
	void* pResult = FUN_141df2690();
	DAT_14656f390 = DAT_142e7e108;
	DAT_14656f398 = DAT_142e7e128;
	DAT_14656f3a0 = FUN_141df2660;
	DAT_14656f3a8 = FUN_141df2680;
	DAT_14656f3b0 = pResult;
	DAT_14656f3b8 = 0x100;
}
}   // namespace f4m_142b089d0

// @f4 0x142b08a30
namespace f4m_142b08a30 {
extern uint8_t       DAT_14656f3c0; // src: reasoned
extern const uint8_t DAT_142e7d6f0; // src: reasoned
extern const uint8_t DAT_142e7d6d8; // src: reasoned

// Havok reflection hkClass descriptor constructor for BSSpringState.
void FUN_1414ff350(
    void*       classOut,
    const char* name,
    const void* parentClass,
    int32_t     objectSizeInBytes,
    const void* implementedInterfaces,
    int32_t     numImplementedInterfaces,
    const void* declaredEnums,
    int32_t     numDeclaredEnums,
    const void* declaredMembers,
    int32_t     numDeclaredMembers,
    const void* defaults,
    const void* attributes,
    uint32_t    flags,
    uint32_t    describedVersion ); // src: reasoned

void FUN_142b08a30() // src: reasoned
{
    FUN_1414ff350(
        &DAT_14656f3c0,
        "BSSpringState",
        nullptr,
        0x14,
        nullptr,
        0,
        nullptr,
        0,
        &DAT_142e7d6f0,
        5,
        &DAT_142e7d6d8,
        nullptr,
        0,
        2 );
}
}   // namespace f4m_142b08a30

// @f4 0x142b08aa0
namespace f4m_142b08aa0 {
extern unsigned char DAT_142e7e2b0[];
extern unsigned char DAT_146569740[];
extern unsigned char DAT_14656f440[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b08aa0()
{
    FUN_1414ff350(DAT_14656f440, "hkpLinearParametricCurve", DAT_146569740, 80, 0, 0, 0, 0, DAT_142e7e2b0, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b08aa0

// @f4 0x142b08b10
namespace f4m_142b08b10 {
extern const void* DAT_14656f410;
extern const void* DAT_14656f418;
extern void (*DAT_14656f420)();
extern void (*DAT_14656f428)();
extern void* DAT_14656f430;
extern unsigned __int64 DAT_14656f438;
extern char DAT_142e7e4d0[];
extern char DAT_142e7e4f0[];
void* FUN_141df2750();
void FUN_141df2720();
void FUN_141df2740();

void FUN_142b08b10()
{
	void* pResult = FUN_141df2750();
	DAT_14656f410 = DAT_142e7e4d0;
	DAT_14656f418 = DAT_142e7e4f0;
	DAT_14656f420 = FUN_141df2720;
	DAT_14656f428 = FUN_141df2740;
	DAT_14656f430 = pResult;
	DAT_14656f438 = 0x50;
}
}   // namespace f4m_142b08b10

// @f4 0x142b08b70
namespace f4m_142b08b70 {
extern uint64_t DAT_14385e6b0;
extern uint64_t DAT_14385e6f8;

// src: REASONED; Copies the static scalar value.
void FUN_142b08b70() {
    DAT_14385e6f8 = DAT_14385e6b0;
}
}   // namespace f4m_142b08b70

// @f4 0x142b08b80
namespace f4m_142b08b80 {
extern const char DAT_142e7e530[];
extern unsigned char DAT_142e7e5d0[];
extern unsigned char DAT_14385e6c0[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_14656f4a0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, const char*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142b08b80()
{
    FUN_1414ff350(DAT_14656f4a0, "BSRootTwistModifier", DAT_145b0a110, 144, 0, 0, DAT_142e7e530, 1, DAT_14385e6c0, 3, DAT_142e7e5d0, 0, 0, 1);
}
}   // namespace f4m_142b08b80

// @f4 0x142b08c00
namespace f4m_142b08c00 {
extern const void* DAT_14656f4f0;
extern const void* DAT_14656f4f8;
extern void (*DAT_14656f500)();
extern void (*DAT_14656f508)();
extern void* DAT_14656f510;
extern unsigned __int64 DAT_14656f518;
extern char DAT_142e7e6d8[];
extern char DAT_142e7e6f0[];
void* FUN_141df29e0();
void FUN_141df29b0();
void FUN_141df29d0();

void FUN_142b08c00()
{
	void* pResult = FUN_141df29e0();
	DAT_14656f4f0 = DAT_142e7e6d8;
	DAT_14656f4f8 = DAT_142e7e6f0;
	DAT_14656f500 = FUN_141df29b0;
	DAT_14656f508 = FUN_141df29d0;
	DAT_14656f510 = pResult;
	DAT_14656f518 = 0x90;
}
}   // namespace f4m_142b08c00

// @f4 0x142b08c60
namespace f4m_142b08c60 {
extern unsigned char DAT_142e7e830[];
extern unsigned char DAT_142e7e8d0[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_14656f530[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142b08c60()
{
    FUN_1414ff350(DAT_14656f530, "BSSpeedSamplerModifier", DAT_145b0a110, 104, 0, 0, 0, 0, DAT_142e7e830, 4, DAT_142e7e8d0, 0, 0, 1);
}
}   // namespace f4m_142b08c60

// @f4 0x142b08cd0
namespace f4m_142b08cd0 {
extern const void* DAT_14656f580;
extern const void* DAT_14656f588;
extern void (*DAT_14656f590)();
extern void (*DAT_14656f598)();
extern void* DAT_14656f5a0;
extern unsigned __int64 DAT_14656f5a8;
extern char DAT_142e7ea40[];
extern char DAT_142e7ea58[];
void* FUN_141df2a50();
void FUN_141df2a20();
void FUN_141df2a40();

void FUN_142b08cd0()
{
	void* pResult = FUN_141df2a50();
	DAT_14656f580 = DAT_142e7ea40;
	DAT_14656f588 = DAT_142e7ea58;
	DAT_14656f590 = FUN_141df2a20;
	DAT_14656f598 = FUN_141df2a40;
	DAT_14656f5a0 = pResult;
	DAT_14656f5a8 = 0x68;
}
}   // namespace f4m_142b08cd0

// @f4 0x142b08d30
namespace f4m_142b08d30 {
extern unsigned char DAT_142e7ebb0[];
extern unsigned char DAT_14656f5e0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b08d30()
{
    FUN_1414ff350(DAT_14656f5e0, "hkpPointToPlaneConstraintDataAtoms", 0, 160, 0, 0, 0, 0, DAT_142e7ebb0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b08d30

// @f4 0x142b08d90
namespace f4m_142b08d90 {
extern unsigned char DAT_142e7ec00[];
extern unsigned char DAT_145b0bad0[];
extern unsigned char DAT_14656f630[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b08d90()
{
    FUN_1414ff350(DAT_14656f630, "hkpPointToPlaneConstraintData", DAT_145b0bad0, 192, 0, 0, 0, 0, DAT_142e7ec00, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b08d90

// @f4 0x142b08e00
namespace f4m_142b08e00 {
extern const void* DAT_14656f5b0;
extern const void* DAT_14656f5b8;
extern void (*DAT_14656f5c0)();
extern void (*DAT_14656f5c8)();
extern void* DAT_14656f5d0;
extern unsigned __int64 DAT_14656f5d8;
extern char DAT_142e7ec78[];
extern char DAT_142e7ec98[];
void* FUN_141df2b00();
void FUN_141df2ac0();
void FUN_141df2af0();

void FUN_142b08e00()
{
	void* pResult = FUN_141df2b00();
	DAT_14656f5b0 = DAT_142e7ec78;
	DAT_14656f5b8 = DAT_142e7ec98;
	DAT_14656f5c0 = FUN_141df2ac0;
	DAT_14656f5c8 = FUN_141df2af0;
	DAT_14656f5d0 = pResult;
	DAT_14656f5d8 = 0xc0;
}
}   // namespace f4m_142b08e00

// @f4 0x142b08e60
namespace f4m_142b08e60 {
extern unsigned char DAT_142e7ed80[];
extern unsigned char DAT_142e7ee20[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_14656f680[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142b08e60()
{
    FUN_1414ff350(DAT_14656f680, "BSTimerModifier", DAT_145b0a110, 120, 0, 0, 0, 0, DAT_142e7ed80, 4, DAT_142e7ee20, 0, 0, 0);
}
}   // namespace f4m_142b08e60

// @f4 0x142b08ed0
namespace f4m_142b08ed0 {
extern const void* DAT_14656f6d0;
extern const void* DAT_14656f6d8;
extern void (*DAT_14656f6e0)();
extern void (*DAT_14656f6e8)();
extern void* DAT_14656f6f0;
extern unsigned __int64 DAT_14656f6f8;
extern char DAT_142e7ee30[];
extern char DAT_142e7ee40[];
void* FUN_141df2bd0();
void FUN_141df2ba0();
void FUN_141df2bc0();

void FUN_142b08ed0()
{
	void* pResult = FUN_141df2bd0();
	DAT_14656f6d0 = DAT_142e7ee30;
	DAT_14656f6d8 = DAT_142e7ee40;
	DAT_14656f6e0 = FUN_141df2ba0;
	DAT_14656f6e8 = FUN_141df2bc0;
	DAT_14656f6f0 = pResult;
	DAT_14656f6f8 = 0x78;
}
}   // namespace f4m_142b08ed0

// @f4 0x142b08f30
namespace f4m_142b08f30 {
extern unsigned char DAT_142e7efa0[];
extern const char DAT_142e7f110[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_14656f700[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void FUN_142b08f30()
{
    FUN_1414ff350(DAT_14656f700, "BSTweenerModifier", DAT_145b0a110, 208, 0, 0, 0, 0, DAT_142e7efa0, 9, DAT_142e7f110, 0, 0, 1);
}
}   // namespace f4m_142b08f30

// @f4 0x142b08fa0
namespace f4m_142b08fa0 {
extern const void* DAT_14656f750;
extern const void* DAT_14656f758;
extern void (*DAT_14656f760)();
extern void (*DAT_14656f768)();
extern void* DAT_14656f770;
extern unsigned __int64 DAT_14656f778;
extern char DAT_142e7f308[];
extern char DAT_142e7f320[];
void* FUN_141df2c40();
void FUN_141df2c10();
void FUN_141df2c30();

void FUN_142b08fa0()
{
	void* pResult = FUN_141df2c40();
	DAT_14656f750 = DAT_142e7f308;
	DAT_14656f758 = DAT_142e7f320;
	DAT_14656f760 = FUN_141df2c10;
	DAT_14656f768 = FUN_141df2c30;
	DAT_14656f770 = pResult;
	DAT_14656f778 = 0xd0;
}
}   // namespace f4m_142b08fa0
