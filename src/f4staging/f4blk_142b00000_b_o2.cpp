// src/f4staging/f4blk_142b00000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b0b050
namespace f4m_142b0b050 {
extern unsigned char DAT_142e85450[];
extern unsigned char DAT_1465707b0[];
extern unsigned char DAT_146570e10[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0b050()
{
    FUN_1414ff350(DAT_146570e10, "hclBendStiffnessConstraintSetMx", DAT_1465707b0, 72, 0, 0, 0, 0, DAT_142e85450, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b0b050

// @f4 0x142b0b0c0
namespace f4m_142b0b0c0 {
extern unsigned char DAT_142e85220[];
extern unsigned char DAT_146570dc0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0b0c0()
{
    FUN_1414ff350(DAT_146570dc0, "hclBendStiffnessConstraintSetMxSingle", 0, 48, 0, 0, 0, 0, DAT_142e85220, 14, 0, 0, 0, 0);
}
}   // namespace f4m_142b0b0c0

// @f4 0x142b0b120
namespace f4m_142b0b120 {
extern const void* DAT_146570e60;
extern const void* DAT_146570e68;
extern void (*DAT_146570e70)();
extern void (*DAT_146570e78)();
extern void* DAT_146570e80;
extern unsigned __int64 DAT_146570e88;
extern char DAT_142e85680[];
extern char DAT_142e856a0[];
void* FUN_141df5160();
void FUN_141df5110();
void FUN_141df5150();

void FUN_142b0b120()
{
	void* pResult = FUN_141df5160();
	DAT_146570e60 = DAT_142e85680;
	DAT_146570e68 = DAT_142e856a0;
	DAT_146570e70 = FUN_141df5110;
	DAT_146570e78 = FUN_141df5150;
	DAT_146570e80 = pResult;
	DAT_146570e88 = 0x48;
}
}   // namespace f4m_142b0b120

// @f4 0x142b0b180
namespace f4m_142b0b180 {
struct hkClass;
struct hkClassEnum;
struct hkClassInterface;
struct hkClassMember;
struct hkCustomAttributes;

extern hkClass DAT_146570e90;
extern const hkClassMember DAT_142e85720[];

hkClass* FUN_1414ff350(hkClass* type, const char* name, const hkClass* parent,
    int32_t objectSize, const hkClassInterface* interfaces, int32_t interfaceCount,
    const hkClassEnum* enums, int32_t enumCount, const hkClassMember* members,
    int32_t memberCount, const void* defaults, const hkCustomAttributes* attributes,
    uint32_t flags, int32_t version);

void FUN_142b0b180()
{
    FUN_1414ff350(&DAT_146570e90, "hclBlendSomeVerticesOperatorBlendEntry",
        0, 8, 0, 0, 0, 0, DAT_142e85720, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0b180

// @f4 0x142b0b1e0
namespace f4m_142b0b1e0 {
extern unsigned char DAT_142e856f0[];
extern unsigned char DAT_142e85770[];
extern unsigned char DAT_1465708a0[];
extern unsigned char DAT_146570ee0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0b1e0()
{
    FUN_1414ff350(DAT_146570ee0, "hclBlendSomeVerticesOperator", DAT_1465708a0, 64, 0, 0, DAT_142e856f0, 1, DAT_142e85770, 7, 0, 0, 0, 1);
}
}   // namespace f4m_142b0b1e0

// @f4 0x142b0b250
namespace f4m_142b0b250 {
extern const char* DAT_146570f30;
extern const char* DAT_146570f38;
extern void* DAT_146570f40;
extern void* DAT_146570f48;
extern void* DAT_146570f50;
extern unsigned __int64 DAT_146570f58;
void* FUN_141df5680();
void FUN_141df5630(void* apObject);
void FUN_141df5670(void* apObject);

void FUN_142b0b250()
{
	void* pType = FUN_141df5680();
	DAT_146570f30 = "hclBlendSomeVerticesOperator";
	DAT_146570f38 = "!hclBlendSomeVerticesOperator";
	DAT_146570f40 = FUN_141df5630;
	DAT_146570f48 = FUN_141df5670;
	DAT_146570f50 = pType;
	DAT_146570f58 = 0x40;
}
}   // namespace f4m_142b0b250

// @f4 0x142b0b2b0
namespace f4m_142b0b2b0 {
extern unsigned char DAT_142e85a20[];
extern unsigned char DAT_146570f60[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0b2b0()
{
    FUN_1414ff350(DAT_146570f60, "hclBonePlanesConstraintSetBonePlane", 0, 32, 0, 0, 0, 0, DAT_142e85a20, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b0b2b0

// @f4 0x142b0b310
namespace f4m_142b0b310 {
extern unsigned char DAT_142e85ac0[];
extern unsigned char DAT_1465707b0[];
extern unsigned char DAT_146570fb0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0b310()
{
    FUN_1414ff350(DAT_146570fb0, "hclBonePlanesConstraintSet", DAT_1465707b0, 56, 0, 0, 0, 0, DAT_142e85ac0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0b310

// @f4 0x142b0b380
namespace f4m_142b0b380 {
extern const void* DAT_146571000;
extern const void* DAT_146571008;
extern void (*DAT_146571010)();
extern void (*DAT_146571018)();
extern void* DAT_146571020;
extern unsigned __int64 DAT_146571028;
extern char DAT_142ddfad0[];
extern char DAT_142e85b90[];
void* FUN_141df5b80();
void FUN_141df5b30();
void FUN_141df5b70();

void FUN_142b0b380()
{
	void* pResult = FUN_141df5b80();
	DAT_146571000 = DAT_142ddfad0;
	DAT_146571008 = DAT_142e85b90;
	DAT_146571010 = FUN_141df5b30;
	DAT_146571018 = FUN_141df5b70;
	DAT_146571020 = pResult;
	DAT_146571028 = 0x38;
}
}   // namespace f4m_142b0b380

// @f4 0x142b0b3e0
namespace f4m_142b0b3e0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_142e85bb0[];
extern unsigned char DAT_146570710[];
extern unsigned char DAT_146571030[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142b0b3e0()
{
    FUN_1414ff350(DAT_146571030, "hclBoneSpaceMeshMeshDeformPNOperator", DAT_146570710, 0xb8,
                  0, 0, 0, 0, DAT_142e85bb0, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0b3e0

// @f4 0x142b0b450
namespace f4m_142b0b450 {
extern const void* DAT_146571080;
extern const void* DAT_146571088;
extern void (*DAT_146571090)();
extern void (*DAT_146571098)();
extern void* DAT_1465710a0;
extern unsigned __int64 DAT_1465710a8;
extern char DAT_142e85d10[];
extern char DAT_142e85d38[];
void* FUN_141df5e90();
void FUN_141df5e40();
void FUN_141df5e80();

void FUN_142b0b450()
{
	void* pResult = FUN_141df5e90();
	DAT_146571080 = DAT_142e85d10;
	DAT_146571088 = DAT_142e85d38;
	DAT_146571090 = FUN_141df5e40;
	DAT_146571098 = FUN_141df5e80;
	DAT_1465710a0 = pResult;
	DAT_1465710a8 = 0xb8;
}
}   // namespace f4m_142b0b450

// @f4 0x142b0b4b0
namespace f4m_142b0b4b0 {
extern const char DAT_142e85d60[];
extern unsigned char DAT_146570710[];
extern unsigned char DAT_1465710b0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0b4b0()
{
    FUN_1414ff350(DAT_1465710b0, "hclBoneSpaceMeshMeshDeformPNTBOperator", DAT_146570710, 184, 0, 0, 0, 0, DAT_142e85d60, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0b4b0

// @f4 0x142b0b520
namespace f4m_142b0b520 {
extern const void* DAT_146571100;
extern const void* DAT_146571108;
extern void (*DAT_146571110)();
extern void (*DAT_146571118)();
extern void* DAT_146571120;
extern unsigned __int64 DAT_146571128;
extern char DAT_142e85e50[];
extern char DAT_142e85e78[];
void* FUN_141df6b20();
void FUN_141df6ad0();
void FUN_141df6b10();

void FUN_142b0b520()
{
	void* pResult = FUN_141df6b20();
	DAT_146571100 = DAT_142e85e50;
	DAT_146571108 = DAT_142e85e78;
	DAT_146571110 = FUN_141df6ad0;
	DAT_146571118 = FUN_141df6b10;
	DAT_146571120 = pResult;
	DAT_146571128 = 0xb8;
}
}   // namespace f4m_142b0b520

// @f4 0x142b0b580
namespace f4m_142b0b580 {
extern const char DAT_142e85ea0[];
extern unsigned char DAT_146570710[];
extern unsigned char DAT_146571130[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0b580()
{
    FUN_1414ff350(DAT_146571130, "hclBoneSpaceMeshMeshDeformPNTOperator", DAT_146570710, 184, 0, 0, 0, 0, DAT_142e85ea0, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0b580

// @f4 0x142b0b5f0
namespace f4m_142b0b5f0 {
extern const void* DAT_146571180;
extern const void* DAT_146571188;
extern void (*DAT_146571190)();
extern void (*DAT_146571198)();
extern void* DAT_1465711a0;
extern unsigned __int64 DAT_1465711a8;
extern char DAT_142e85f90[];
extern char DAT_142e85fb8[];
void* FUN_141df6fa0();
void FUN_141df6f50();
void FUN_141df6f90();

void FUN_142b0b5f0()
{
	void* pResult = FUN_141df6fa0();
	DAT_146571180 = DAT_142e85f90;
	DAT_146571188 = DAT_142e85fb8;
	DAT_146571190 = FUN_141df6f50;
	DAT_146571198 = FUN_141df6f90;
	DAT_1465711a0 = pResult;
	DAT_1465711a8 = 0xb8;
}
}   // namespace f4m_142b0b5f0

// @f4 0x142b0b650
namespace f4m_142b0b650 {
extern const char DAT_142e85fe0[];
extern unsigned char DAT_146570710[];
extern unsigned char DAT_1465711b0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0b650()
{
    FUN_1414ff350(DAT_1465711b0, "hclBoneSpaceMeshMeshDeformPOperator", DAT_146570710, 184, 0, 0, 0, 0, DAT_142e85fe0, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0b650

// @f4 0x142b0b6c0
namespace f4m_142b0b6c0 {
extern const void* DAT_146571200;
extern const void* DAT_146571208;
extern void (*DAT_146571210)();
extern void (*DAT_146571218)();
extern void* DAT_146571220;
extern unsigned __int64 DAT_146571228;
extern char DAT_142e860c0[];
extern char DAT_142e860e8[];
void* FUN_141df7420();
void FUN_141df73d0();
void FUN_141df7410();

void FUN_142b0b6c0()
{
	void* pResult = FUN_141df7420();
	DAT_146571200 = DAT_142e860c0;
	DAT_146571208 = DAT_142e860e8;
	DAT_146571210 = FUN_141df73d0;
	DAT_146571218 = FUN_141df7410;
	DAT_146571220 = pResult;
	DAT_146571228 = 0xb8;
}
}   // namespace f4m_142b0b6c0

// @f4 0x142b0b720
namespace f4m_142b0b720 {
extern unsigned char DAT_142e86110[];
extern unsigned char DAT_146570760[];
extern unsigned char DAT_146571230[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0b720()
{
    FUN_1414ff350(DAT_146571230, "hclBoneSpaceSkinPNOperator", DAT_146570760, 176, 0, 0, 0, 0, DAT_142e86110, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0b720

// @f4 0x142b0b790
namespace f4m_142b0b790 {
extern const void* DAT_146571280;
extern const void* DAT_146571288;
extern void (*DAT_146571290)();
extern void (*DAT_146571298)();
extern void* DAT_1465712a0;
extern unsigned __int64 DAT_1465712a8;
extern char DAT_142e86240[];
extern char DAT_142e86260[];
void* FUN_141df78b0();
void FUN_141df7860();
void FUN_141df78a0();

void FUN_142b0b790()
{
	void* pResult = FUN_141df78b0();
	DAT_146571280 = DAT_142e86240;
	DAT_146571288 = DAT_142e86260;
	DAT_146571290 = FUN_141df7860;
	DAT_146571298 = FUN_141df78a0;
	DAT_1465712a0 = pResult;
	DAT_1465712a8 = 0xb0;
}
}   // namespace f4m_142b0b790

// @f4 0x142b0b7f0
namespace f4m_142b0b7f0 {
extern unsigned char DAT_142e86280[];
extern unsigned char DAT_146570760[];
extern unsigned char DAT_1465712b0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0b7f0()
{
    FUN_1414ff350(DAT_1465712b0, "hclBoneSpaceSkinPNTBOperator", DAT_146570760, 176, 0, 0, 0, 0, DAT_142e86280, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0b7f0

// @f4 0x142b0b860
namespace f4m_142b0b860 {
extern const void* DAT_146571300;
extern const void* DAT_146571308;
extern void (*DAT_146571310)();
extern void (*DAT_146571318)();
extern void* DAT_146571320;
extern unsigned __int64 DAT_146571328;
extern char DAT_142e86340[];
extern char DAT_142e86360[];
void* FUN_141df7b30();
void FUN_141df7ae0();
void FUN_141df7b20();

void FUN_142b0b860()
{
	void* pResult = FUN_141df7b30();
	DAT_146571300 = DAT_142e86340;
	DAT_146571308 = DAT_142e86360;
	DAT_146571310 = FUN_141df7ae0;
	DAT_146571318 = FUN_141df7b20;
	DAT_146571320 = pResult;
	DAT_146571328 = 0xb0;
}
}   // namespace f4m_142b0b860

// @f4 0x142b0b8c0
namespace f4m_142b0b8c0 {
extern const unsigned char DAT_142e86380[];
extern const char DAT_142e86440[];
extern unsigned char DAT_146570760[];
extern unsigned char DAT_146571330[];

void* FUN_1414ff350(unsigned char* thisPtr, const char* className,
                    const unsigned char* parentClass, int objectSize,
                    const void* interfaces, int numInterfaces,
                    const void* enums, int numEnums,
                    const unsigned char* members, int numMembers,
                    const void* defaults, const void* attributes,
                    unsigned int flags, unsigned int version);

// dynamic initializer for 'hclBoneSpaceSkinPNTOperatorClass'  // src: PDB 1.10.155
void* FUN_142b0b8c0()
{
    return FUN_1414ff350(DAT_146571330, DAT_142e86440, DAT_146570760, 176,
                         nullptr, 0, nullptr, 0, DAT_142e86380, 2,
                         nullptr, nullptr, 0, 1u);
}
}   // namespace f4m_142b0b8c0

// @f4 0x142b0b930
namespace f4m_142b0b930 {
extern const void* DAT_146571380;
extern const void* DAT_146571388;
extern void (*DAT_146571390)();
extern void (*DAT_146571398)();
extern void* DAT_1465713a0;
extern unsigned __int64 DAT_1465713a8;
extern char DAT_142e86440[];
extern char DAT_142e86460[];
void* FUN_141df7cc0();
void FUN_141df7c70();
void FUN_141df7cb0();

void FUN_142b0b930()
{
	void* pResult = FUN_141df7cc0();
	DAT_146571380 = DAT_142e86440;
	DAT_146571388 = DAT_142e86460;
	DAT_146571390 = FUN_141df7c70;
	DAT_146571398 = FUN_141df7cb0;
	DAT_1465713a0 = pResult;
	DAT_1465713a8 = 0xb0;
}
}   // namespace f4m_142b0b930

// @f4 0x142b0b990
namespace f4m_142b0b990 {
extern unsigned char DAT_142e86480[];
extern unsigned char DAT_146570760[];
extern unsigned char DAT_1465713b0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0b990()
{
    FUN_1414ff350(DAT_1465713b0, "hclBoneSpaceSkinPOperator", DAT_146570760, 176, 0, 0, 0, 0, DAT_142e86480, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0b990

// @f4 0x142b0ba00
namespace f4m_142b0ba00 {
typedef void (*FinishObject)(void*, int);
typedef void (*CleanupObject)(void*);

struct ClothTypeInfo
{
    const char* name;
    const char* scopedName;
    FinishObject finish;
    CleanupObject cleanup;
    const void* vtable;
    size_t size;

    void Initialize(const char* typeName, const char* scopedTypeName, FinishObject finishObject,
                    CleanupObject cleanupObject, const void* virtualTable, size_t objectSize)
    {
        name = typeName;
        scopedName = scopedTypeName;
        finish = finishObject;
        cleanup = cleanupObject;
        vtable = virtualTable;
        size = objectSize;
    }
};

extern ClothTypeInfo DAT_146571400;
void FUN_141df7e00(void* object, int finishing);
void DAT_141df7e40(void* object);
const void* FUN_141df7e50();

void FUN_142b0ba00()
{
    DAT_146571400.Initialize("hclBoneSpaceSkinPOperator", "!hclBoneSpaceSkinPOperator",
                             FUN_141df7e00, DAT_141df7e40, FUN_141df7e50(), 0xb0);
}
}   // namespace f4m_142b0ba00

// @f4 0x142b0ba60
namespace f4m_142b0ba60 {
extern const char DAT_142ddff60[];          // "hclBufferDefinition"
extern const unsigned char DAT_142e86660[]; // member descriptions
extern unsigned char DAT_145b06e30[];       // hkReferencedObjectClass
extern unsigned char DAT_146571430[];       // hclBufferDefinitionClass

extern "C" void* FUN_1414ff350(const void* cls, const char* name, const void* parent,
                               int size, const void* a5, int a6, const void* a7, int a8,
                               const void* members, int memberCount, const void* a11,
                               const void* a12, int a13, unsigned int a14);

void* FUN_142b0ba60() // src: PDB 1.10.155 dynamic initializer for 'hclBufferDefinitionClass'
{
    return FUN_1414ff350(DAT_146571430, DAT_142ddff60, DAT_145b06e30, 72,
                         nullptr, 0, nullptr, 0, DAT_142e86660, 6,
                         nullptr, nullptr, 0, 1u);
}
}   // namespace f4m_142b0ba60

// @f4 0x142b0bad0
namespace f4m_142b0bad0 {
extern const void* DAT_146571480;
extern const void* DAT_146571488;
extern void (*DAT_146571490)();
extern void (*DAT_146571498)();
extern void* DAT_1465714a0;
extern unsigned __int64 DAT_1465714a8;
extern char DAT_142ddff60[];
extern char DAT_142e868f8[];
void* FUN_141df7fd0();
void FUN_141df7f90();
void FUN_141df7fc0();

void FUN_142b0bad0()
{
	void* pResult = FUN_141df7fd0();
	DAT_146571480 = DAT_142ddff60;
	DAT_146571488 = DAT_142e868f8;
	DAT_146571490 = FUN_141df7f90;
	DAT_146571498 = FUN_141df7fc0;
	DAT_1465714a0 = pResult;
	DAT_1465714a8 = 0x48;
}
}   // namespace f4m_142b0bad0

// @f4 0x142b0bb30
namespace f4m_142b0bb30 {
extern unsigned char DAT_142e86910[];
extern unsigned char DAT_1465708f0[];
extern unsigned char DAT_1465714b0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0bb30()
{
    FUN_1414ff350(DAT_1465714b0, "hclCapsuleShape", DAT_1465708f0, 96, 0, 0, 0, 0, DAT_142e86910, 5, 0, 0, 0, 1);
}
}   // namespace f4m_142b0bb30

// @f4 0x142b0bba0
namespace f4m_142b0bba0 {
extern const char* DAT_146571500;
extern const char* DAT_146571508;
extern void* DAT_146571510;
extern void* DAT_146571518;
extern void* DAT_146571520;
extern unsigned __int64 DAT_146571528;
void* FUN_141df8200();
void FUN_141df81d0(void* apObject);
void FUN_141df81f0(void* apObject);

void FUN_142b0bba0()
{
	void* pType = FUN_141df8200();
	DAT_146571500 = "hclCapsuleShape";
	DAT_146571508 = "!hclCapsuleShape";
	DAT_146571510 = FUN_141df81d0;
	DAT_146571518 = FUN_141df81f0;
	DAT_146571520 = pType;
	DAT_146571528 = 0x60;
}
}   // namespace f4m_142b0bba0

// @f4 0x142b0bc00
namespace f4m_142b0bc00 {
extern unsigned char DAT_142e86c90[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146571530[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0bc00()
{
    FUN_1414ff350(DAT_146571530, "hclClothContainer", DAT_145b06e30, 48, 0, 0, 0, 0, DAT_142e86c90, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0bc00

// @f4 0x142b0bc70
namespace f4m_142b0bc70 {
extern "C" void* FUN_141df8e80();
extern const char* DAT_146571580;
extern const char* DAT_146571588;
extern void* DAT_146571590;
extern void* DAT_146571598;
extern void* DAT_1465715a0;
extern uint64_t DAT_1465715a8;
extern char DAT_141df8e50;
extern char DAT_141df8e70;
// Initialize the hclClothContainer type descriptor. src: RTTI symbol ??_R0?AUhclClothContainer@@@8
// and the string literals "hclClothContainer" / "!hclClothContainer" in the image.
void InitHclClothContainerTypeInfo() {
    void* v = FUN_141df8e80();
    DAT_1465715a8 = 0x30;
    DAT_146571580 = "hclClothContainer";
    DAT_146571588 = "!hclClothContainer";
    DAT_146571590 = (void*)&DAT_141df8e50;
    DAT_146571598 = (void*)&DAT_141df8e70;
    DAT_1465715a0 = v;
}
}   // namespace f4m_142b0bc70

// @f4 0x142b0bcd0
namespace f4m_142b0bcd0 {
extern unsigned char DAT_142e86e10[];
extern unsigned char DAT_1438600b0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_1465715b0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0bcd0()
{
    FUN_1414ff350(DAT_1465715b0, "hclClothData", DAT_145b06e30, 128, 0, 0, DAT_142e86e10, 1, DAT_1438600b0, 8, 0, 0, 0, 1);
}
}   // namespace f4m_142b0bcd0

// @f4 0x142b0bd50
namespace f4m_142b0bd50 {
extern uint64_t DAT_1438600a0;
extern uint64_t DAT_1438601d8;

// src: REASONED; Copies the static scalar value.
void FUN_142b0bd50() {
    DAT_1438601d8 = DAT_1438600a0;
}
}   // namespace f4m_142b0bd50

// @f4 0x142b0bd60
namespace f4m_142b0bd60 {
extern const void* DAT_146571600;
extern const void* DAT_146571608;
extern void (*DAT_146571610)();
extern void (*DAT_146571618)();
extern void* DAT_146571620;
extern unsigned __int64 DAT_146571628;
extern char DAT_142de00b8[];
extern char DAT_142e87008[];
void* FUN_141df8f00();
void FUN_141df8ec0();
void FUN_141df8ef0();

void FUN_142b0bd60()
{
	void* pResult = FUN_141df8f00();
	DAT_146571600 = DAT_142de00b8;
	DAT_146571608 = DAT_142e87008;
	DAT_146571610 = FUN_141df8ec0;
	DAT_146571618 = FUN_141df8ef0;
	DAT_146571620 = pResult;
	DAT_146571628 = 0x80;
}
}   // namespace f4m_142b0bd60

// @f4 0x142b0bdc0
namespace f4m_142b0bdc0 {
extern unsigned char DAT_142e87020[];
extern unsigned char DAT_146571630[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0bdc0()
{
    FUN_1414ff350(DAT_146571630, "hclClothStateBufferAccess", 0, 16, 0, 0, 0, 0, DAT_142e87020, 3, 0, 0, 0, 2);
}
}   // namespace f4m_142b0bdc0

// @f4 0x142b0be30
namespace f4m_142b0be30 {
extern unsigned char DAT_142e870f0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_1465716d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0be30()
{
    FUN_1414ff350(DAT_1465716d0, "hclClothState", DAT_145b06e30, 88, 0, 0, 0, 0, DAT_142e870f0, 5, 0, 0, 0, 1);
}
}   // namespace f4m_142b0be30

// @f4 0x142b0bea0
namespace f4m_142b0bea0 {
extern unsigned char DAT_142e870a0[];
extern unsigned char DAT_146571680[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0bea0()
{
    FUN_1414ff350(DAT_146571680, "hclClothStateTransformSetAccess", 0, 32, 0, 0, 0, 0, DAT_142e870a0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0bea0

// @f4 0x142b0bf00
namespace f4m_142b0bf00 {
extern const void* DAT_146571720;
extern const void* DAT_146571728;
extern void (*DAT_146571730)();
extern void (*DAT_146571738)();
extern void* DAT_146571740;
extern unsigned __int64 DAT_146571748;
extern char DAT_142de0030[];
extern char DAT_142e87260[];
void* FUN_141df9870();
void FUN_141df9830();
void FUN_141df9860();

void FUN_142b0bf00()
{
	void* pResult = FUN_141df9870();
	DAT_146571720 = DAT_142de0030;
	DAT_146571728 = DAT_142e87260;
	DAT_146571730 = FUN_141df9830;
	DAT_146571738 = FUN_141df9860;
	DAT_146571740 = pResult;
	DAT_146571748 = 0x58;
}
}   // namespace f4m_142b0bf00

// @f4 0x142b0bf60
namespace f4m_142b0bf60 {
extern unsigned char DAT_142e87370[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146571750[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0bf60()
{
    FUN_1414ff350(DAT_146571750, "hclCollidable", DAT_145b06e30, 144, 0, 0, 0, 0, DAT_142e87370, 8, 0, 0, 0, 3);
}
}   // namespace f4m_142b0bf60

// @f4 0x142b0bfd0
namespace f4m_142b0bfd0 {
extern const void* DAT_1465717a0;
extern const void* DAT_1465717a8;
extern void (*DAT_1465717b0)();
extern void (*DAT_1465717b8)();
extern void* DAT_1465717c0;
extern unsigned __int64 DAT_1465717c8;
extern char DAT_142ddfdc0[];
extern char DAT_142e874f8[];
void* FUN_141dfa310();
void FUN_141dfa2d0();
void FUN_141dfa300();

void FUN_142b0bfd0()
{
	void* pResult = FUN_141dfa310();
	DAT_1465717a0 = DAT_142ddfdc0;
	DAT_1465717a8 = DAT_142e874f8;
	DAT_1465717b0 = FUN_141dfa2d0;
	DAT_1465717b8 = FUN_141dfa300;
	DAT_1465717c0 = pResult;
	DAT_1465717c8 = 0x90;
}
}   // namespace f4m_142b0bfd0
