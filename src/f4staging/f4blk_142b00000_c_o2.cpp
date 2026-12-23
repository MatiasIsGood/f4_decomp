// src/f4staging/f4blk_142b00000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b0c030
namespace f4m_142b0c030 {
extern unsigned char DAT_142e87520[];
extern unsigned char DAT_146571820[];
extern unsigned char DAT_1465707b0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0c030()
{
    FUN_1414ff350(DAT_146571820, "hclCompressibleLinkConstraintSet", DAT_1465707b0, 48, 0, 0, 0, 0, DAT_142e87520, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b0c030

// @f4 0x142b0c0a0
namespace f4m_142b0c0a0 {
extern unsigned char DAT_142e87550[];
extern unsigned char DAT_1465717d0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0c0a0()
{
    FUN_1414ff350(DAT_1465717d0, "hclCompressibleLinkConstraintSetLink", 0, 16, 0, 0, 0, 0, DAT_142e87550, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b0c0a0

// @f4 0x142b0c100
namespace f4m_142b0c100 {
extern const char* DAT_146571870;
extern const char* DAT_146571878;
extern void* DAT_146571880;
extern void* DAT_146571888;
extern void* DAT_146571890;
extern unsigned __int64 DAT_146571898;
void* FUN_141dfa400();
void FUN_141dfa3b0(void* apObject);
void FUN_141dfa3f0(void* apObject);

void FUN_142b0c100()
{
	void* pType = FUN_141dfa400();
	DAT_146571870 = "hclCompressibleLinkConstraintSet";
	DAT_146571878 = "!hclCompressibleLinkConstraintSet";
	DAT_146571880 = FUN_141dfa3b0;
	DAT_146571888 = FUN_141dfa3f0;
	DAT_146571890 = pType;
	DAT_146571898 = 0x30;
}
}   // namespace f4m_142b0c100

// @f4 0x142b0c160
namespace f4m_142b0c160 {
extern unsigned char DAT_142e87720[];
extern unsigned char DAT_1465718a0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0c160()
{
    FUN_1414ff350(DAT_1465718a0, "hclCompressibleLinkConstraintSetMxBatch", 0, 320, 0, 0, 0, 0, DAT_142e87720, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142b0c160

// @f4 0x142b0c1c0
namespace f4m_142b0c1c0 {
extern unsigned char DAT_142e87900[];
extern unsigned char DAT_1465707b0[];
extern unsigned char DAT_146571940[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0c1c0()
{
    FUN_1414ff350(DAT_146571940, "hclCompressibleLinkConstraintSetMx", DAT_1465707b0, 64, 0, 0, 0, 0, DAT_142e87900, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0c1c0

// @f4 0x142b0c230
namespace f4m_142b0c230 {
extern unsigned char DAT_142e87810[];
extern unsigned char DAT_1465718f0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0c230()
{
    FUN_1414ff350(DAT_1465718f0, "hclCompressibleLinkConstraintSetMxSingle", 0, 20, 0, 0, 0, 0, DAT_142e87810, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142b0c230

// @f4 0x142b0c290
namespace f4m_142b0c290 {
extern const char* DAT_146571990;
extern const char* DAT_146571998;
extern void* DAT_1465719a0;
extern void* DAT_1465719a8;
extern void* DAT_1465719b0;
extern unsigned __int64 DAT_1465719b8;
void* FUN_141dfa7f0();
void FUN_141dfa7a0(void* apObject);
void FUN_141dfa7e0(void* apObject);

void FUN_142b0c290()
{
	void* pType = FUN_141dfa7f0();
	DAT_146571990 = "hclCompressibleLinkConstraintSetMx";
	DAT_146571998 = "!hclCompressibleLinkConstraintSetMx";
	DAT_1465719a0 = FUN_141dfa7a0;
	DAT_1465719a8 = FUN_141dfa7e0;
	DAT_1465719b0 = pType;
	DAT_1465719b8 = 0x40;
}
}   // namespace f4m_142b0c290

// @f4 0x142b0c2f0
namespace f4m_142b0c2f0 {
extern unsigned char DAT_142e87b30[];
extern unsigned char DAT_1465708f0[];
extern unsigned char DAT_1465719c0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0c2f0()
{
    FUN_1414ff350(DAT_1465719c0, "hclConvexGeometryShape", DAT_1465708f0, 288, 0, 0, 0, 0, DAT_142e87b30, 9, 0, 0, 0, 0);
}
}   // namespace f4m_142b0c2f0

// @f4 0x142b0c360
namespace f4m_142b0c360 {
extern const void* DAT_146571a10;
extern const void* DAT_146571a18;
extern void (*DAT_146571a20)();
extern void (*DAT_146571a28)();
extern void* DAT_146571a30;
extern unsigned __int64 DAT_146571a38;
extern char DAT_142e87e70[];
extern char DAT_142e87e88[];
void* FUN_141dfacd0();
void FUN_141dfaca0();
void FUN_141dfacc0();

void FUN_142b0c360()
{
	void* pResult = FUN_141dfacd0();
	DAT_146571a10 = DAT_142e87e70;
	DAT_146571a18 = DAT_142e87e88;
	DAT_146571a20 = FUN_141dfaca0;
	DAT_146571a28 = FUN_141dfacc0;
	DAT_146571a30 = pResult;
	DAT_146571a38 = 0x120;
}
}   // namespace f4m_142b0c360

// @f4 0x142b0c3c0
namespace f4m_142b0c3c0 {
struct hkClass;
struct hkClassMember;
struct hkClassEnum;
struct hkCustomAttributes;

extern hkClass DAT_146571a40;
extern hkClass DAT_1465708f0;
extern const hkClassMember DAT_142e87ea0[];

// hkClass constructor: name, parent, object size, interfaces, enums, members, defaults, attributes, flags, version.
hkClass* FUN_1414ff350(hkClass* klass, const char* className, const hkClass* parentClass, int objectSize,
    const hkClass** implementedInterfaces, int numImplementedInterfaces, const hkClassEnum* declaredEnums,
    int numDeclaredEnums, const hkClassMember* declaredMembers, int numDeclaredMembers, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int describedVersion);

// Static initializer: registers the reflection class of hclConvexHeightFieldShape.
void FUN_142b0c3c0()
{
    FUN_1414ff350(&DAT_146571a40, "hclConvexHeightFieldShape", &DAT_1465708f0, 0xb0, 0, 0, 0, 0,
        DAT_142e87ea0, 7, 0, 0, 0, 1);
}
}   // namespace f4m_142b0c3c0

// @f4 0x142b0c430
namespace f4m_142b0c430 {
const void* FUN_141dfb100();
void FUN_141dfb0d0(void* object, int32_t finishing);
void FUN_141dfb0f0(void* object);

extern const char* DAT_146571a90;
extern const char* DAT_146571a98;
extern void (*DAT_146571aa0)(void*, int32_t);
extern void (*DAT_146571aa8)(void*);
extern const void* DAT_146571ab0;
extern size_t DAT_146571ab8;

void FUN_142b0c430()
{
    const void* vtable = FUN_141dfb100();
    DAT_146571a90 = "hclConvexHeightFieldShape";
    DAT_146571a98 = "!hclConvexHeightFieldShape";
    DAT_146571aa0 = FUN_141dfb0d0;
    DAT_146571aa8 = FUN_141dfb0f0;
    DAT_146571ab0 = vtable;
    DAT_146571ab8 = 0xb0;
}
}   // namespace f4m_142b0c430

// @f4 0x142b0c490
namespace f4m_142b0c490 {
extern unsigned char DAT_142e88120[];
extern unsigned char DAT_1465708f0[];
extern unsigned char DAT_146571ac0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0c490()
{
    FUN_1414ff350(DAT_146571ac0, "hclConvexPlanesShape", DAT_1465708f0, 224, 0, 0, 0, 0, DAT_142e88120, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b0c490

// @f4 0x142b0c500
namespace f4m_142b0c500 {
extern const void* DAT_146571b10;
extern const void* DAT_146571b18;
extern void (*DAT_146571b20)();
extern void (*DAT_146571b28)();
extern void* DAT_146571b30;
extern unsigned __int64 DAT_146571b38;
extern char DAT_142e88330[];
extern char DAT_142e88348[];
void* FUN_141dfb260();
void FUN_141dfb230();
void FUN_141dfb250();

void FUN_142b0c500()
{
	void* pResult = FUN_141dfb260();
	DAT_146571b10 = DAT_142e88330;
	DAT_146571b18 = DAT_142e88348;
	DAT_146571b20 = FUN_141dfb230;
	DAT_146571b28 = FUN_141dfb250;
	DAT_146571b30 = pResult;
	DAT_146571b38 = 0xe0;
}
}   // namespace f4m_142b0c500

// @f4 0x142b0c560
namespace f4m_142b0c560 {
extern unsigned char DAT_142e88360[];
extern unsigned char DAT_1465708a0[];
extern unsigned char DAT_146571b40[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0c560()
{
    FUN_1414ff350(DAT_146571b40, "hclCopyVerticesOperator", DAT_1465708a0, 56, 0, 0, 0, 0, DAT_142e88360, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142b0c560

// @f4 0x142b0c5d0
namespace f4m_142b0c5d0 {
extern const void* DAT_146571b90;
extern const void* DAT_146571b98;
extern void (*DAT_146571ba0)();
extern void (*DAT_146571ba8)();
extern void* DAT_146571bb0;
extern unsigned __int64 DAT_146571bb8;
extern char DAT_142ddf320[];
extern char DAT_142e884c0[];
void* FUN_141dfb6b0();
void FUN_141dfb660();
void FUN_141dfb6a0();

void FUN_142b0c5d0()
{
	void* pResult = FUN_141dfb6b0();
	DAT_146571b90 = DAT_142ddf320;
	DAT_146571b98 = DAT_142e884c0;
	DAT_146571ba0 = FUN_141dfb660;
	DAT_146571ba8 = FUN_141dfb6a0;
	DAT_146571bb0 = pResult;
	DAT_146571bb8 = 0x38;
}
}   // namespace f4m_142b0c5d0

// @f4 0x142b0c630
namespace f4m_142b0c630 {
extern unsigned char DAT_142e884e0[];
extern unsigned char DAT_1465708a0[];
extern unsigned char DAT_146571bc0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0c630()
{
    FUN_1414ff350(DAT_146571bc0, "hclGatherAllVerticesOperator", DAT_1465708a0, 64, 0, 0, 0, 0, DAT_142e884e0, 5, 0, 0, 0, 1);
}
}   // namespace f4m_142b0c630

// @f4 0x142b0c6a0
namespace f4m_142b0c6a0 {
extern const char* DAT_146571c10;
extern const char* DAT_146571c18;
extern void* DAT_146571c20;
extern void* DAT_146571c28;
extern void* DAT_146571c30;
extern unsigned __int64 DAT_146571c38;
void* FUN_141dfb890();
void FUN_141dfb840(void* apObject);
void FUN_141dfb880(void* apObject);

void FUN_142b0c6a0()
{
	void* pType = FUN_141dfb890();
	DAT_146571c10 = "hclGatherAllVerticesOperator";
	DAT_146571c18 = "!hclGatherAllVerticesOperator";
	DAT_146571c20 = FUN_141dfb840;
	DAT_146571c28 = FUN_141dfb880;
	DAT_146571c30 = pType;
	DAT_146571c38 = 0x40;
}
}   // namespace f4m_142b0c6a0

// @f4 0x142b0c700
namespace f4m_142b0c700 {
extern unsigned char DAT_142e88690[];
extern unsigned char DAT_1465708a0[];
extern unsigned char DAT_146571c90[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0c700()
{
    FUN_1414ff350(DAT_146571c90, "hclGatherSomeVerticesOperator", DAT_1465708a0, 64, 0, 0, 0, 0, DAT_142e88690, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b0c700

// @f4 0x142b0c770
namespace f4m_142b0c770 {
extern const char* DAT_146571ce0;
extern const char* DAT_146571ce8;
extern void* DAT_146571cf0;
extern void* DAT_146571cf8;
extern void* DAT_146571d00;
extern unsigned __int64 DAT_146571d08;
void* FUN_141dfbac0();
void FUN_141dfba70(void* apObject);
void FUN_141dfbab0(void* apObject);

void FUN_142b0c770()
{
	void* pType = FUN_141dfbac0();
	DAT_146571ce0 = "hclGatherSomeVerticesOperator";
	DAT_146571ce8 = "!hclGatherSomeVerticesOperator";
	DAT_146571cf0 = FUN_141dfba70;
	DAT_146571cf8 = FUN_141dfbab0;
	DAT_146571d00 = pType;
	DAT_146571d08 = 0x40;
}
}   // namespace f4m_142b0c770

// @f4 0x142b0c7d0
namespace f4m_142b0c7d0 {
struct hkClass;
struct hkClassInterface;
struct hkClassEnum;
struct hkClassMember;
struct hkClassDefaults;
struct hkCustomAttributes;

extern hkClass DAT_146571c40;
extern const hkClassMember DAT_142e88640[];
hkClass* FUN_1414ff350(hkClass* descriptor, const char* name, const hkClass* parent, int objectSize,
                       const hkClassInterface* interfaces, int interfaceCount,
                       const hkClassEnum* enums, int enumCount,
                       const hkClassMember* members, int memberCount,
                       const hkClassDefaults* defaults, const hkCustomAttributes* attributes,
                       uint32_t flags, int version);

void FUN_142b0c7d0()
{
    FUN_1414ff350(&DAT_146571c40, "hclGatherSomeVerticesOperatorVertexPair", 0, 4,
                  0, 0, 0, 0, DAT_142e88640, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0c7d0

// @f4 0x142b0c830
namespace f4m_142b0c830 {
extern unsigned char DAT_142e887f0[];
extern unsigned char DAT_1465708a0[];
extern unsigned char DAT_146571d10[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0c830()
{
    FUN_1414ff350(DAT_146571d10, "hclInputConvertOperator", DAT_1465708a0, 88, 0, 0, 0, 0, DAT_142e887f0, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b0c830

// @f4 0x142b0c8a0
namespace f4m_142b0c8a0 {
extern const void* DAT_146571d60;
extern const void* DAT_146571d68;
extern void (*DAT_146571d70)();
extern void (*DAT_146571d78)();
extern void* DAT_146571d80;
extern unsigned __int64 DAT_146571d88;
extern char DAT_142e88900[];
extern char DAT_142e88918[];
void* FUN_141dfbe50();
void FUN_141dfbe00();
void FUN_141dfbe40();

void FUN_142b0c8a0()
{
	void* pResult = FUN_141dfbe50();
	DAT_146571d60 = DAT_142e88900;
	DAT_146571d68 = DAT_142e88918;
	DAT_146571d70 = FUN_141dfbe00;
	DAT_146571d78 = FUN_141dfbe40;
	DAT_146571d80 = pResult;
	DAT_146571d88 = 0x58;
}
}   // namespace f4m_142b0c8a0

// @f4 0x142b0c900
namespace f4m_142b0c900 {
extern unsigned char DAT_142e88970[];
extern unsigned char DAT_143860580[];
extern unsigned char DAT_1465707b0[];
extern unsigned char DAT_146571de0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0c900()
{
    FUN_1414ff350(DAT_146571de0, "hclLocalRangeConstraintSet", DAT_1465707b0, 64, 0, 0, DAT_142e88970, 2, DAT_143860580, 5, 0, 0, 0, 3);
}
}   // namespace f4m_142b0c900

// @f4 0x142b0c970
namespace f4m_142b0c970 {
extern uint64_t DAT_143860540;
extern uint64_t DAT_143860608;

// src: REASONED; Copies the static scalar value.
void FUN_142b0c970() {
    DAT_143860608 = DAT_143860540;
}
}   // namespace f4m_142b0c970

// @f4 0x142b0c980
namespace f4m_142b0c980 {
extern unsigned char DAT_142e889c0[];
extern unsigned char DAT_146571d90[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0c980()
{
    FUN_1414ff350(DAT_146571d90, "hclLocalRangeConstraintSetLocalConstraint", 0, 16, 0, 0, 0, 0, DAT_142e889c0, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b0c980

// @f4 0x142b0c9e0
namespace f4m_142b0c9e0 {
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

extern ClothTypeInfo DAT_146571e30;
void FUN_141dfbfe0(void* object, int finishing);
void DAT_141dfc020(void* object);
const void* FUN_141dfc030();

void FUN_142b0c9e0()
{
    DAT_146571e30.Initialize("hclLocalRangeConstraintSet", "!hclLocalRangeConstraintSet",
                             FUN_141dfbfe0, DAT_141dfc020, FUN_141dfc030(), 0x40);
}
}   // namespace f4m_142b0c9e0

// @f4 0x142b0ca40
namespace f4m_142b0ca40 {
extern unsigned char DAT_142e88c30[];
extern unsigned char DAT_1465708a0[];
extern unsigned char DAT_146571eb0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0ca40()
{
    FUN_1414ff350(DAT_146571eb0, "hclMeshBoneDeformOperator", DAT_1465708a0, 72, 0, 0, 0, 0, DAT_142e88c30, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b0ca40

// @f4 0x142b0cab0
namespace f4m_142b0cab0 {
extern unsigned char DAT_142e88bb0[];
extern unsigned char DAT_146571e60[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0cab0()
{
    FUN_1414ff350(DAT_146571e60, "hclMeshBoneDeformOperatorTriangleBonePair", 0, 80, 0, 0, 0, 0, DAT_142e88bb0, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b0cab0

// @f4 0x142b0cb10
namespace f4m_142b0cb10 {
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

extern ClothTypeInfo DAT_146571f00;
void FUN_141dfc320(void* object, int finishing);
void DAT_141dfc360(void* object);
const void* FUN_141dfc370();

void FUN_142b0cb10()
{
    DAT_146571f00.Initialize("hclMeshBoneDeformOperator", "!hclMeshBoneDeformOperator",
                             FUN_141dfc320, DAT_141dfc360, FUN_141dfc370(), 0x48);
}
}   // namespace f4m_142b0cb10

// @f4 0x142b0cb70
namespace f4m_142b0cb70 {
extern unsigned char DAT_142e88e50[];
extern unsigned char DAT_142e88ea8[];
extern unsigned char DAT_143860720[];
extern unsigned char DAT_1465708a0[];
extern unsigned char DAT_146571f80[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142b0cb70()
{
    FUN_1414ff350(DAT_146571f80, "hclMeshMeshDeformOperator", DAT_1465708a0, 104, 0, 0, DAT_142e88ea8, 1, DAT_143860720, 10, DAT_142e88e50, 0, 0, 2);
}
}   // namespace f4m_142b0cb70

// @f4 0x142b0cbf0
namespace f4m_142b0cbf0 {
extern uint64_t DAT_1438606e0;
extern uint64_t DAT_143860848;

// src: REASONED; Copies the static scalar value.
void FUN_142b0cbf0() {
    DAT_143860848 = DAT_1438606e0;
}
}   // namespace f4m_142b0cbf0

// @f4 0x142b0cc00
namespace f4m_142b0cc00 {
// FUN_142b0cc00: static initialiser for the reflection class record of
// hclMeshMeshDeformOperatorTriangleVertexPair (object size 0x30, 4 members, with defaults).

struct hkClassRecord
{
    unsigned char pad00[0x50];
};

extern hkClassRecord DAT_146571f30;
extern unsigned char DAT_142e88ed0[];
extern unsigned char DAT_142e88f70[];

void FUN_1414ff350(hkClassRecord* a_class, const char* a_name, const hkClassRecord* a_parent, int a_objectSize,
                   const void* a_interfaces, int a_numInterfaces, const void* a_enums, int a_numEnums,
                   const void* a_members, int a_numMembers, const void* a_defaults, const void* a_attributes,
                   uint32_t a_flags, int a_version);

void FUN_142b0cc00()
{
    FUN_1414ff350(&DAT_146571f30, "hclMeshMeshDeformOperatorTriangleVertexPair", 0, 0x30, 0, 0, 0, 0,
                  DAT_142e88ed0, 4, DAT_142e88f70, 0, 0, 0);
}
}   // namespace f4m_142b0cc00

// @f4 0x142b0cc70
namespace f4m_142b0cc70 {
extern const void* DAT_146571fd0;
extern const void* DAT_146571fd8;
extern void (*DAT_146571fe0)();
extern void (*DAT_146571fe8)();
extern void* DAT_146571ff0;
extern unsigned __int64 DAT_146571ff8;
extern char DAT_142ddfa28[];
extern char DAT_142e89030[];
void* FUN_141dfc740();
void FUN_141dfc6f0();
void FUN_141dfc730();

void FUN_142b0cc70()
{
	void* pResult = FUN_141dfc740();
	DAT_146571fd0 = DAT_142ddfa28;
	DAT_146571fd8 = DAT_142e89030;
	DAT_146571fe0 = FUN_141dfc6f0;
	DAT_146571fe8 = FUN_141dfc730;
	DAT_146571ff0 = pResult;
	DAT_146571ff8 = 0x68;
}
}   // namespace f4m_142b0cc70

// @f4 0x142b0ccd0
namespace f4m_142b0ccd0 {
extern char DAT_146572050;
extern char DAT_1465708a0;
extern char DAT_142e89060;
extern char DAT_142e890e0;

extern void FUN_1414ff350(void* registry, const char* name, void* owner, int size,
                          void* a5, int a6, void* a7, int a8, void* a9, int a10,
                          void* a11, void* a12, int a13, int a14);

void FUN_142b0ccd0(void)
{
    FUN_1414ff350(&DAT_146572050, "hclMoveParticlesOperator", &DAT_1465708a0, 0x38,
                  nullptr, 0, &DAT_142e89060, 1, &DAT_142e890e0, 3,
                  nullptr, nullptr, 0, 0);
}
}   // namespace f4m_142b0ccd0

// @f4 0x142b0cd40
namespace f4m_142b0cd40 {
extern const void* DAT_1465720a0;
extern const void* DAT_1465720a8;
extern void (*DAT_1465720b0)();
extern void (*DAT_1465720b8)();
extern void* DAT_1465720c0;
extern unsigned __int64 DAT_1465720c8;
extern char DAT_142ddf970[];
extern char DAT_142e89220[];
void* FUN_141dfcb60();
void FUN_141dfcb10();
void FUN_141dfcb50();

void FUN_142b0cd40()
{
	void* pResult = FUN_141dfcb60();
	DAT_1465720a0 = DAT_142ddf970;
	DAT_1465720a8 = DAT_142e89220;
	DAT_1465720b0 = FUN_141dfcb10;
	DAT_1465720b8 = FUN_141dfcb50;
	DAT_1465720c0 = pResult;
	DAT_1465720c8 = 0x38;
}
}   // namespace f4m_142b0cd40

// @f4 0x142b0cda0
namespace f4m_142b0cda0 {
extern unsigned char DAT_142e89090[];
extern unsigned char DAT_146572000[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0cda0()
{
    FUN_1414ff350(DAT_146572000, "hclMoveParticlesOperatorVertexParticlePair", 0, 4, 0, 0, 0, 0, DAT_142e89090, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0cda0

// @f4 0x142b0ce00
namespace f4m_142b0ce00 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_142e89240[];
extern unsigned char DAT_146570800[];
extern unsigned char DAT_1465720d0[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142b0ce00()
{
    FUN_1414ff350(DAT_1465720d0, "hclObjectSpaceMeshMeshDeformPNOperator", DAT_146570800, 0xc8,
                  0, 0, 0, 0, DAT_142e89240, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0ce00

// @f4 0x142b0ce70
namespace f4m_142b0ce70 {
uint64_t FUN_141dfcef0(uint64_t, uint64_t, uint64_t, uint64_t);

extern unsigned char DAT_142e89370[];
extern uint64_t DAT_146572148;
extern uint64_t DAT_146572120;
extern unsigned char DAT_142e89398[];
extern uint64_t DAT_146572140;
extern uint64_t DAT_146572128;
extern unsigned char DAT_141dfcea0[];
extern uint64_t DAT_146572130;
extern unsigned char DAT_141dfcee0[];
extern uint64_t DAT_146572138;

uint64_t FUN_142b0ce70(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = FUN_141dfcef0(arg1, arg2, arg3, arg4);
    DAT_146572148 = 0xc8;
    DAT_146572120 = reinterpret_cast<uintptr_t>(DAT_142e89370);
    DAT_146572140 = value1;
    DAT_146572128 = reinterpret_cast<uintptr_t>(DAT_142e89398);
    DAT_146572130 = reinterpret_cast<uintptr_t>(DAT_141dfcea0);
    DAT_146572138 = reinterpret_cast<uintptr_t>(DAT_141dfcee0);
    return value1;
}
}   // namespace f4m_142b0ce70

// @f4 0x142b0ced0
namespace f4m_142b0ced0 {
extern const char DAT_142e893c0[];
extern unsigned char DAT_146570800[];
extern unsigned char DAT_146572150[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0ced0()
{
    FUN_1414ff350(DAT_146572150, "hclObjectSpaceMeshMeshDeformPNTBOperator", DAT_146570800, 200, 0, 0, 0, 0, DAT_142e893c0, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0ced0

// @f4 0x142b0cf40
namespace f4m_142b0cf40 {
extern const char* DAT_1465721a0;
extern const char* DAT_1465721a8;
extern void* DAT_1465721b0;
extern void* DAT_1465721b8;
extern void* DAT_1465721c0;
extern unsigned __int64 DAT_1465721c8;
void* FUN_141dfdc00();
void FUN_141dfdbb0(void* apObject);
void FUN_141dfdbf0(void* apObject);

void FUN_142b0cf40()
{
	void* pType = FUN_141dfdc00();
	DAT_1465721a0 = "hclObjectSpaceMeshMeshDeformPNTBOperator";
	DAT_1465721a8 = "!hclObjectSpaceMeshMeshDeformPNTBOperator";
	DAT_1465721b0 = FUN_141dfdbb0;
	DAT_1465721b8 = FUN_141dfdbf0;
	DAT_1465721c0 = pType;
	DAT_1465721c8 = 0xc8;
}
}   // namespace f4m_142b0cf40

// @f4 0x142b0cfa0
namespace f4m_142b0cfa0 {
extern const char DAT_142e894e0[];
extern unsigned char DAT_146570800[];
extern unsigned char DAT_1465721d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0cfa0()
{
    FUN_1414ff350(DAT_1465721d0, "hclObjectSpaceMeshMeshDeformPNTOperator", DAT_146570800, 200, 0, 0, 0, 0, DAT_142e894e0, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0cfa0
