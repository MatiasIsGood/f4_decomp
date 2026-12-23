// src/f4staging/f4blk_142b00000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b09000
namespace f4m_142b09000 {
extern unsigned char DAT_142e7f480[];
extern unsigned char DAT_14656f7b0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b09000()
{
    FUN_1414ff350(DAT_14656f7b0, "hkpPulleyConstraintDataAtoms", 0, 112, 0, 0, 0, 0, DAT_142e7f480, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b09000

// @f4 0x142b09060
namespace f4m_142b09060 {
extern unsigned char DAT_142e7f4d0[];
extern unsigned char DAT_145b0bad0[];
extern unsigned char DAT_14656f800[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b09060()
{
    FUN_1414ff350(DAT_14656f800, "hkpPulleyConstraintData", DAT_145b0bad0, 144, 0, 0, 0, 0, DAT_142e7f4d0, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b09060

// @f4 0x142b090d0
namespace f4m_142b090d0 {
extern const void* DAT_14656f780;
extern const void* DAT_14656f788;
extern void (*DAT_14656f790)();
extern void (*DAT_14656f798)();
extern void* DAT_14656f7a0;
extern unsigned __int64 DAT_14656f7a8;
extern char DAT_142e7f550[];
extern char DAT_142e7f568[];
void* FUN_141df2cf0();
void FUN_141df2cb0();
void FUN_141df2ce0();

void FUN_142b090d0()
{
	void* pResult = FUN_141df2cf0();
	DAT_14656f780 = DAT_142e7f550;
	DAT_14656f788 = DAT_142e7f568;
	DAT_14656f790 = FUN_141df2cb0;
	DAT_14656f798 = FUN_141df2ce0;
	DAT_14656f7a0 = pResult;
	DAT_14656f7a8 = 0x90;
}
}   // namespace f4m_142b090d0

// @f4 0x142b09130
namespace f4m_142b09130 {
extern unsigned char DAT_142e7f740[];
extern unsigned char DAT_14656f8d0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b09130()
{
    FUN_1414ff350(DAT_14656f8d0, "hkpRackAndPinionConstraintDataAtoms", 0, 160, 0, 0, 0, 0, DAT_142e7f740, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b09130

// @f4 0x142b09190
namespace f4m_142b09190 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_14656f880;
extern const hkClass DAT_145b0bad0;
extern const hkClassEnum DAT_142e7f6f0;
extern const hkClassMember DAT_142e7f718;

hkClass* FUN_1414ff350(hkClass* descriptor, const char* name, const hkClass* parent,
                       int32_t objectSize, const hkClass* const* interfaces,
                       int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
                       const hkClassMember* members, int32_t memberCount, const void* defaults,
                       const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void FUN_142b09190()
{
    FUN_1414ff350(&DAT_14656f880, "hkpRackAndPinionConstraintData", &DAT_145b0bad0,
                  0xc0, 0, 0, &DAT_142e7f6f0, 1, &DAT_142e7f718, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b09190

// @f4 0x142b09200
namespace f4m_142b09200 {
extern const void* DAT_14656f850;
extern const void* DAT_14656f858;
extern void (*DAT_14656f860)();
extern void (*DAT_14656f868)();
extern void* DAT_14656f870;
extern unsigned __int64 DAT_14656f878;
extern char DAT_142e7f8e8[];
extern char DAT_142e7f908[];
void* FUN_141df2e10();
void FUN_141df2dd0();
void FUN_141df2e00();

void FUN_142b09200()
{
	void* pResult = FUN_141df2e10();
	DAT_14656f850 = DAT_142e7f8e8;
	DAT_14656f858 = DAT_142e7f908;
	DAT_14656f860 = FUN_141df2dd0;
	DAT_14656f868 = FUN_141df2e00;
	DAT_14656f870 = pResult;
	DAT_14656f878 = 0xc0;
}
}   // namespace f4m_142b09200

// @f4 0x142b09260
namespace f4m_142b09260 {
extern char DAT_14656f950[];
extern char DAT_142e7fb90[];
extern char DAT_142e7faa0[];
extern char DAT_142e7faf0[];
void FUN_1414ff350(void*, void*, unsigned int, unsigned int, unsigned __int64, unsigned int, void*, unsigned int, void*, unsigned int, unsigned __int64, unsigned __int64, unsigned int, unsigned int);

void FUN_142b09260()
{
	FUN_1414ff350(DAT_14656f950, DAT_142e7fb90, 0, 0xd0, 0, 0, DAT_142e7faa0, 1, DAT_142e7faf0, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b09260

// @f4 0x142b092d0
namespace f4m_142b092d0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_14656f9a0;
extern const hkClass DAT_145b0bad0;
extern const hkClassMember DAT_142e7fac8;

hkClass* FUN_1414ff350(hkClass* descriptor, const char* name, const hkClass* parent,
                       int32_t objectSize, const hkClass* const* interfaces,
                       int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
                       const hkClassMember* members, int32_t memberCount, const void* defaults,
                       const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void FUN_142b092d0()
{
    FUN_1414ff350(&DAT_14656f9a0, "hkpRagdollLimitsData", &DAT_145b0bad0,
                  0xf0, 0, 0, 0, 0, &DAT_142e7fac8, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b092d0

// @f4 0x142b09340
namespace f4m_142b09340 {
void FUN_141df2fb0(void* object);
void FUN_141df3000(void* object);
void* FUN_141df3010();

struct TypeInfo_142b09340
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142b09340 DAT_14656f920;

// Registers the Havok type info for hkpRagdollLimitsData (src: STRING "hkpRagdollLimitsData").
void FUN_142b09340()
{
    void* classInfo = FUN_141df3010();
    DAT_14656f920.name = "hkpRagdollLimitsData";
    DAT_14656f920.scopedName = "!hkpRagdollLimitsData";
    DAT_14656f920.finishLoaded = FUN_141df2fb0;
    DAT_14656f920.cleanupLoaded = FUN_141df3000;
    DAT_14656f920.classInfo = classInfo;
    DAT_14656f920.size = 0xf0;
}
}   // namespace f4m_142b09340

// @f4 0x142b093a0
namespace f4m_142b093a0 {
extern char DAT_14656f9f0[];
extern char DAT_142e7fc90[];
extern char DAT_145b077a0[];
extern char DAT_142e7fc30[];
extern char DAT_142e7fc58[];
void FUN_1414ff350(void*, void*, void*, unsigned int, unsigned __int64, unsigned int, unsigned __int64, unsigned int, void*, unsigned int, void*, unsigned __int64, unsigned int, unsigned int);

void FUN_142b093a0()
{
	FUN_1414ff350(DAT_14656f9f0, DAT_142e7fc90, DAT_145b077a0, 0xa0, 0, 0, 0, 0, DAT_142e7fc30, 1, DAT_142e7fc58, 0, 0, 1);
}
}   // namespace f4m_142b093a0

// @f4 0x142b09410
namespace f4m_142b09410 {
extern const void* DAT_14656fa40;
extern const void* DAT_14656fa48;
extern void (*DAT_14656fa50)();
extern void (*DAT_14656fa58)();
extern void* DAT_14656fa60;
extern unsigned __int64 DAT_14656fa68;
extern char DAT_142e7fc90[];
extern char DAT_142e7fcb8[];
void* FUN_141df3100();
void FUN_141df30d0();
void FUN_141df30f0();

void FUN_142b09410()
{
	void* pResult = FUN_141df3100();
	DAT_14656fa40 = DAT_142e7fc90;
	DAT_14656fa48 = DAT_142e7fcb8;
	DAT_14656fa50 = FUN_141df30d0;
	DAT_14656fa58 = FUN_141df30f0;
	DAT_14656fa60 = pResult;
	DAT_14656fa68 = 0xa0;
}
}   // namespace f4m_142b09410

// @f4 0x142b09470
namespace f4m_142b09470 {
extern unsigned char DAT_142e7fe20[];
extern unsigned char DAT_14656faf0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b09470()
{
    FUN_1414ff350(DAT_14656faf0, "hkpRotationalConstraintDataAtoms", 0, 128, 0, 0, 0, 0, DAT_142e7fe20, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b09470

// @f4 0x142b094d0
namespace f4m_142b094d0 {
extern unsigned char DAT_142e7fe70[];
extern unsigned char DAT_145b0bad0[];
extern unsigned char DAT_14656faa0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b094d0()
{
    FUN_1414ff350(DAT_14656faa0, "hkpRotationalConstraintData", DAT_145b0bad0, 160, 0, 0, 0, 0, DAT_142e7fe70, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b094d0

// @f4 0x142b09540
namespace f4m_142b09540 {
extern const void* DAT_14656fa70;
extern const void* DAT_14656fa78;
extern void (*DAT_14656fa80)();
extern void (*DAT_14656fa88)();
extern void* DAT_14656fa90;
extern unsigned __int64 DAT_14656fa98;
extern char DAT_142e7ffb8[];
extern char DAT_142e7ffd8[];
void* FUN_141df31b0();
void FUN_141df3170();
void FUN_141df31a0();

void FUN_142b09540()
{
	void* pResult = FUN_141df31b0();
	DAT_14656fa70 = DAT_142e7ffb8;
	DAT_14656fa78 = DAT_142e7ffd8;
	DAT_14656fa80 = FUN_141df3170;
	DAT_14656fa88 = FUN_141df31a0;
	DAT_14656fa90 = pResult;
	DAT_14656fa98 = 0xa0;
}
}   // namespace f4m_142b09540

// @f4 0x142b095a0
namespace f4m_142b095a0 {
extern unsigned char DAT_142e80438[];
extern unsigned char DAT_142e80460[];
extern unsigned char DAT_14385e990[];
extern unsigned char DAT_14656fb40[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142b095a0()
{
    FUN_1414ff350(DAT_14656fb40, "BSLookAtModifierBoneData", 0, 528, 0, 0, DAT_142e80438, 1, DAT_14385e990, 36, DAT_142e80460, 0, 0, 2);
}
}   // namespace f4m_142b095a0

// @f4 0x142b09620
namespace f4m_142b09620 {
extern void* DAT_14385e8e0;
extern void* DAT_14385ea40;
extern void* DAT_14385ea68;

void* FUN_142b09620()
{
    DAT_14385ea40 = DAT_14385e8e0;
    DAT_14385ea68 = DAT_14385e8e0;
    return DAT_14385e8e0;
}
}   // namespace f4m_142b09620

// @f4 0x142b09640
namespace f4m_142b09640 {
extern unsigned char DAT_142e80db0[];
extern unsigned char DAT_14656fb90[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b09640()
{
    FUN_1414ff350(DAT_14656fb90, "hkpWheelFrictionConstraintDataAtoms", 0, 192, 0, 0, 0, 0, DAT_142e80db0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b09640

// @f4 0x142b096a0
namespace f4m_142b096a0 {
extern unsigned char DAT_142e80e00[];
extern unsigned char DAT_145b0bad0[];
extern unsigned char DAT_14656fc60[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b096a0()
{
    FUN_1414ff350(DAT_14656fc60, "hkpWheelFrictionConstraintData", DAT_145b0bad0, 224, 0, 0, 0, 0, DAT_142e80e00, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b096a0

// @f4 0x142b09710
namespace f4m_142b09710 {
extern unsigned char DAT_14656fbe0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142b09710()
{
    FUN_1414ff350(DAT_14656fbe0, "hkpWheelFrictionConstraintDataRuntime", 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b09710

// @f4 0x142b09770
namespace f4m_142b09770 {
extern "C" {
extern uint64_t DAT_14656fc30;
extern uint64_t DAT_14656fc38;
extern uint64_t DAT_14656fc40;
extern uint64_t DAT_14656fc48;
extern uint64_t DAT_14656fc50;
extern uint64_t DAT_14656fc58;
extern uint64_t DAT_141df3420;
extern uint64_t FUN_141df3430();
extern void FUN_141df33d0();
}

// Registers the hkpWheelFrictionConstraintData class-info record.
extern "C" void FUN_142b09770()
{
    uint64_t result = FUN_141df3430();
    DAT_14656fc58 = 0xe0;
    DAT_14656fc30 = (uint64_t) "hkpWheelFrictionConstraintData";
    DAT_14656fc38 = (uint64_t) "!hkpWheelFrictionConstraintData";
    DAT_14656fc40 = (uint64_t) &FUN_141df33d0;
    DAT_14656fc48 = (uint64_t) &DAT_141df3420;
    DAT_14656fc50 = result;
}
}   // namespace f4m_142b09770

// @f4 0x142b097d0
namespace f4m_142b097d0 {
extern unsigned char DAT_142e80fe0[];
extern unsigned char DAT_14656b2e0[];
extern unsigned char DAT_14656fcb0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b097d0()
{
    FUN_1414ff350(DAT_14656fcb0, "hkbnpPhysicsInterface", DAT_14656b2e0, 160, 0, 0, 0, 0, DAT_142e80fe0, 11, 0, 0, 0, 0);
}
}   // namespace f4m_142b097d0

// @f4 0x142b09840
namespace f4m_142b09840 {
extern const char DAT_142dd1b70[];  // "hkbnpPhysicsInterface"
extern const char DAT_142e81250[];  // "!hkbnpPhysicsInterface"
extern unsigned __int64 DAT_14656fd00;
extern unsigned __int64 DAT_14656fd08;
extern unsigned __int64 DAT_14656fd10;
extern unsigned __int64 DAT_14656fd18;
extern unsigned __int64 DAT_14656fd20;
extern unsigned __int64 DAT_14656fd28;

void* FUN_141df3610(void);
void FUN_141df35e0(void);
void FUN_141df3600(void);

// dynamic initializer for 'hkbnpPhysicsInterfaceTypeInfo'  // src: PDB 1.10.155
void* FUN_142b09840()
{
    void* vtable = FUN_141df3610();
    DAT_14656fd28 = 0xa0;
    DAT_14656fd00 = (unsigned __int64)DAT_142dd1b70;
    DAT_14656fd20 = (unsigned __int64)vtable;
    DAT_14656fd08 = (unsigned __int64)DAT_142e81250;
    DAT_14656fd10 = (unsigned __int64)FUN_141df35e0;
    DAT_14656fd18 = (unsigned __int64)FUN_141df3600;
    return vtable;
}
}   // namespace f4m_142b09840

// @f4 0x142b098a0
namespace f4m_142b098a0 {
extern void* DAT_14385f018;
extern void* DAT_14385f030;

void* FUN_142b098a0()
{
    DAT_14385f030 = DAT_14385f018;
    return DAT_14385f018;
}
}   // namespace f4m_142b098a0

// @f4 0x142b098b0
namespace f4m_142b098b0 {
// Havok reflection descriptors.
struct hkClass;
struct hkClassEnum;
struct hkClassMember;
struct hkCustomAttributes;

extern hkClass DAT_146570230;
extern hkClass DAT_1465703c0;
extern hkClassMember DAT_142e82230;

hkClass* FUN_1414ff350(hkClass* self, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                       const hkClass** implementedInterfaces, int numImplementedInterfaces,
                       const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                       int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                       uint32_t flags, uint32_t describedVersion);

// Dynamic initializer: builds the reflection class for hkp2dAngConstraintAtom (2 members, 0x10 bytes).
void FUN_142b098b0()
{
    FUN_1414ff350(&DAT_146570230, "hkp2dAngConstraintAtom", &DAT_1465703c0, 0x10, 0, 0, 0, 0, &DAT_142e82230, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b098b0

// @f4 0x142b09920
namespace f4m_142b09920 {
extern unsigned char DAT_142e82410[];
extern unsigned char DAT_1465703c0[];
extern unsigned char DAT_1465704b0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b09920()
{
    FUN_1414ff350(DAT_1465704b0, "hkp3dAngConstraintAtom", DAT_1465703c0, 16, 0, 0, 0, 0, DAT_142e82410, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142b09920

// @f4 0x142b09990
namespace f4m_142b09990 {
extern unsigned char DAT_142e82440[];
extern unsigned char DAT_146570320[];
extern unsigned char DAT_1465703c0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b09990()
{
    FUN_1414ff350(DAT_146570320, "hkpAngConstraintAtom", DAT_1465703c0, 16, 0, 0, 0, 0, DAT_142e82440, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b09990

// @f4 0x142b09a00
namespace f4m_142b09a00 {
extern unsigned char DAT_142e82590[];
extern unsigned char DAT_14656fdd0[];
extern unsigned char DAT_1465703c0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b09a00()
{
    FUN_1414ff350(DAT_14656fdd0, "hkpAngFrictionConstraintAtom", DAT_1465703c0, 16, 0, 0, 0, 0, DAT_142e82590, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b09a00

// @f4 0x142b09a70
namespace f4m_142b09a70 {
extern unsigned char DAT_142e826b0[];
extern unsigned char DAT_142e827d0[];
extern unsigned char DAT_146570190[];
extern unsigned char DAT_1465703c0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142b09a70()
{
    FUN_1414ff350(DAT_146570190, "hkpAngLimitConstraintAtom", DAT_1465703c0, 16, 0, 0, 0, 0, DAT_142e826b0, 5, DAT_142e827d0, 0, 0, 0);
}
}   // namespace f4m_142b09a70

// @f4 0x142b09ae0
namespace f4m_142b09ae0 {
extern unsigned char DAT_142e82840[];
extern unsigned char DAT_1465700f0[];
extern unsigned char DAT_1465703c0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b09ae0()
{
    FUN_1414ff350(DAT_1465700f0, "hkpAngMotorConstraintAtom", DAT_1465703c0, 40, 0, 0, 0, 0, DAT_142e82840, 8, 0, 0, 0, 1);
}
}   // namespace f4m_142b09ae0

// @f4 0x142b09b50
namespace f4m_142b09b50 {
extern unsigned char DAT_142e82ac0[];
extern unsigned char DAT_14385f020[];
extern unsigned char DAT_14656fec0[];
extern unsigned char DAT_1465703c0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142b09b50()
{
    FUN_1414ff350(DAT_14656fec0, "hkpBallSocketConstraintAtom", DAT_1465703c0, 16, 0, 0, 0, 0, DAT_14385f020, 6, DAT_142e82ac0, 0, 0, 5);
}
}   // namespace f4m_142b09b50

// @f4 0x142b09bc0
namespace f4m_142b09bc0 {
extern unsigned char DAT_142e813f0[];
extern unsigned char DAT_146570050[];
extern unsigned char DAT_1465703c0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b09bc0()
{
    FUN_1414ff350(DAT_146570050, "hkpCogWheelConstraintAtom", DAT_1465703c0, 16, 0, 0, 0, 0, DAT_142e813f0, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142b09bc0

// @f4 0x142b09c30
namespace f4m_142b09c30 {
extern unsigned char DAT_142e81388[];
extern unsigned char DAT_142e817d8[];
extern unsigned char DAT_14385f290[];
extern unsigned char DAT_1465701e0[];
extern unsigned char DAT_1465703c0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void FUN_142b09c30()
{
    FUN_1414ff350(DAT_1465701e0, "hkpConeLimitConstraintAtom", DAT_1465703c0, 32, 0, 0, DAT_142e81388, 1, DAT_14385f290, 9, DAT_142e817d8, 0, 0, 0);
}
}   // namespace f4m_142b09c30

// @f4 0x142b09cb0
namespace f4m_142b09cb0 {
extern void* DAT_14385f008;
extern void* DAT_14385f318;

void* FUN_142b09cb0()
{
    DAT_14385f318 = DAT_14385f008;
    return DAT_14385f008;
}
}   // namespace f4m_142b09cb0

// @f4 0x142b09cc0
namespace f4m_142b09cc0 {
extern unsigned char DAT_142e81c60[];
extern unsigned char DAT_14385f428[];
extern unsigned char DAT_1465703c0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b09cc0()
{
    FUN_1414ff350(DAT_1465703c0, "hkpConstraintAtom", 0, 2, 0, 0, DAT_142e81c60, 3, DAT_14385f428, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b09cc0

// @f4 0x142b09d30
namespace f4m_142b09d30 {
extern uint64_t DAT_14385f010;
extern uint64_t DAT_14385f438;

// src: REASONED; Copies the static scalar value.
void FUN_142b09d30() {
    DAT_14385f438 = DAT_14385f010;
}
}   // namespace f4m_142b09d30

// @f4 0x142b09d40
namespace f4m_142b09d40 {
extern unsigned char DAT_142e81ce0[];
extern unsigned char DAT_142e81da8[];
extern unsigned char DAT_14656fe20[];
extern unsigned char DAT_1465703c0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142b09d40()
{
    FUN_1414ff350(DAT_14656fe20, "hkpDeformableAngConstraintAtom", DAT_1465703c0, 96, 0, 0, 0, 0, DAT_142e81ce0, 5, DAT_142e81da8, 0, 0, 1);
}
}   // namespace f4m_142b09d40

// @f4 0x142b09db0
namespace f4m_142b09db0 {
extern unsigned char DAT_142e81dd0[];
extern unsigned char DAT_142e81e98[];
extern unsigned char DAT_146570550[];
extern unsigned char DAT_1465703c0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142b09db0()
{
    FUN_1414ff350(DAT_146570550, "hkpDeformableLinConstraintAtom", DAT_1465703c0, 96, 0, 0, 0, 0, DAT_142e81dd0, 5, DAT_142e81e98, 0, 0, 1);
}
}   // namespace f4m_142b09db0

// @f4 0x142b09e20
namespace f4m_142b09e20 {
extern unsigned char DAT_142e81ec0[];
extern unsigned char DAT_14656fd30[];
extern unsigned char DAT_1465703c0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b09e20()
{
    FUN_1414ff350(DAT_14656fd30, "hkpLinConstraintAtom", DAT_1465703c0, 16, 0, 0, 0, 0, DAT_142e81ec0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b09e20

// @f4 0x142b09e90
namespace f4m_142b09e90 {
extern unsigned char DAT_142e81f10[];
extern unsigned char DAT_14656fe70[];
extern unsigned char DAT_1465703c0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b09e90()
{
    FUN_1414ff350(DAT_14656fe70, "hkpLinFrictionConstraintAtom", DAT_1465703c0, 16, 0, 0, 0, 0, DAT_142e81f10, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b09e90

// @f4 0x142b09f00
namespace f4m_142b09f00 {
extern unsigned char DAT_142e81fb0[];
extern unsigned char DAT_146570460[];
extern unsigned char DAT_1465703c0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b09f00()
{
    FUN_1414ff350(DAT_146570460, "hkpLinLimitConstraintAtom", DAT_1465703c0, 16, 0, 0, 0, 0, DAT_142e81fb0, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b09f00

// @f4 0x142b09f70
namespace f4m_142b09f70 {
extern unsigned char DAT_142e82050[];
extern unsigned char DAT_1465700a0[];
extern unsigned char DAT_1465703c0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b09f70()
{
    FUN_1414ff350(DAT_1465700a0, "hkpLinMotorConstraintAtom", DAT_1465703c0, 24, 0, 0, 0, 0, DAT_142e82050, 6, 0, 0, 0, 1);
}
}   // namespace f4m_142b09f70

// @f4 0x142b09fe0
namespace f4m_142b09fe0 {
extern unsigned char DAT_142e82140[];
extern unsigned char DAT_1465702d0[];
extern unsigned char DAT_1465703c0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b09fe0()
{
    FUN_1414ff350(DAT_1465702d0, "hkpLinSoftConstraintAtom", DAT_1465703c0, 16, 0, 0, 0, 0, DAT_142e82140, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b09fe0
