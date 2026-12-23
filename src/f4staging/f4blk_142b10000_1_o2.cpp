// src/f4staging/f4blk_142b10000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b11030
namespace f4m_142b11030 {
extern const char DAT_142e91220[];
extern unsigned char DAT_146574d40[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b11030()
{
    FUN_1414ff350(DAT_146574d40, "hknpLodShapeLevelOfDetailInfo", 0, 8, 0, 0, 0, 0, DAT_142e91220, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b11030

// @f4 0x142b11090
namespace f4m_142b11090 {
extern const void* DAT_146574de0;
extern const void* DAT_146574de8;
extern void (*DAT_146574df0)();
extern void (*DAT_146574df8)();
extern void* DAT_146574e00;
extern unsigned __int64 DAT_146574e08;
extern char DAT_142e91460[];
extern char DAT_142e91470[];
void* FUN_141e06480();
void FUN_141e06450();
void FUN_141e06470();

void FUN_142b11090()
{
	void* pResult = FUN_141e06480();
	DAT_146574de0 = DAT_142e91460;
	DAT_146574de8 = DAT_142e91470;
	DAT_146574df0 = FUN_141e06450;
	DAT_146574df8 = FUN_141e06470;
	DAT_146574e00 = pResult;
	DAT_146574e08 = 0x140;
}
}   // namespace f4m_142b11090

// @f4 0x142b110f0
namespace f4m_142b110f0 {
extern unsigned char DAT_142e91480[];
extern unsigned char DAT_1465703c0[];
extern unsigned char DAT_146574e10[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b110f0()
{
    FUN_1414ff350(DAT_146574e10, "hknpBridgeConstraintAtom", DAT_1465703c0, 24, 0, 0, 0, 0, DAT_142e91480, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b110f0

// @f4 0x142b11160
namespace f4m_142b11160 {
struct ReflectionClass;
struct ReflectionMember;

extern ReflectionClass DAT_146574e60;
extern const ReflectionClass DAT_14656e9c0;
extern const ReflectionMember DAT_142e91500[];

void FUN_1414ff350(ReflectionClass* type, const char* name,
    const ReflectionClass* base, int32_t objectSize,
    const void* interfaces, int32_t interfaceCount,
    const void* enums, int32_t enumCount,
    const ReflectionMember* members, int32_t memberCount,
    const void* defaults, const void* attributes,
    uint32_t flags, int32_t version);

void FUN_142b11160()
{
    FUN_1414ff350(&DAT_146574e60, "hknpMalleableConstraintData",
        &DAT_14656e9c0, 0x40, 0, 0, 0, 0, DAT_142e91500, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b11160

// @f4 0x142b111d0
namespace f4m_142b111d0 {
extern const char* DAT_146574eb0;
extern const char* DAT_146574eb8;
extern void* DAT_146574ec0;
extern void* DAT_146574ec8;
extern void* DAT_146574ed0;
extern unsigned __int64 DAT_146574ed8;
void* FUN_141e06520();
void FUN_141e064f0(void* apObject);
void FUN_141e06510(void* apObject);

void FUN_142b111d0()
{
	void* pType = FUN_141e06520();
	DAT_146574eb0 = "hknpMalleableConstraintData";
	DAT_146574eb8 = "!hknpMalleableConstraintData";
	DAT_146574ec0 = FUN_141e064f0;
	DAT_146574ec8 = FUN_141e06510;
	DAT_146574ed0 = pType;
	DAT_146574ed8 = 0x40;
}
}   // namespace f4m_142b111d0

// @f4 0x142b11230
namespace f4m_142b11230 {
extern unsigned char DAT_142e91630[];
extern unsigned char DAT_142e91640[];
extern unsigned char DAT_146574530[];
extern unsigned char DAT_146574f60[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, void*, int, int);

void FUN_142b11230()
{
    FUN_1414ff350(DAT_146574f60, "hknpMaskedShape", DAT_146574530, 112, 0, 0, 0, 0, DAT_142e91640, 4, 0, DAT_142e91630, 0, 0);
}
}   // namespace f4m_142b11230

// @f4 0x142b112a0
namespace f4m_142b112a0 {
extern unsigned char DAT_142e916e0[];
extern unsigned char DAT_146574ee0[];
extern unsigned char DAT_145b08510[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b112a0()
{
    FUN_1414ff350(DAT_146574ee0, "hknpMaskedShapeMaskWrapper", DAT_145b08510, 16, 0, 0, 0, 0, DAT_142e916e0, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b112a0

// @f4 0x142b11310
namespace f4m_142b11310 {
extern const void* DAT_146574f30;
extern const void* DAT_146574f38;
extern void (*DAT_146574f40)();
extern void (*DAT_146574f48)();
extern void* DAT_146574f50;
extern unsigned __int64 DAT_146574f58;
extern char DAT_142e91740[];
extern char DAT_142e91760[];
void* FUN_141e065c0();
void FUN_141e06590();
void FUN_141e065b0();

void FUN_142b11310()
{
	void* pResult = FUN_141e065c0();
	DAT_146574f30 = DAT_142e91740;
	DAT_146574f38 = DAT_142e91760;
	DAT_146574f40 = FUN_141e06590;
	DAT_146574f48 = FUN_141e065b0;
	DAT_146574f50 = pResult;
	DAT_146574f58 = 0x10;
}
}   // namespace f4m_142b11310

// @f4 0x142b11370
namespace f4m_142b11370 {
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

extern hkTypeInfo DAT_146574fb0;
const void* FUN_141e06610();
void DAT_141e065e0(void* object, int finishing);
void DAT_141e06600(void* object);

// src: string ("hknpMaskedShape" type info registration)
void InitTypeInfo_hknpMaskedShape()
{
    const void* vtable = FUN_141e06610();
    DAT_146574fb0.typeName = "hknpMaskedShape";
    DAT_146574fb0.scopedName = "!hknpMaskedShape";
    DAT_146574fb0.finishLoadedObject = DAT_141e065e0;
    DAT_146574fb0.cleanupLoadedObject = DAT_141e06600;
    DAT_146574fb0.vtable = vtable;
    DAT_146574fb0.size = 0x70;
}
}   // namespace f4m_142b11370

// @f4 0x142b113d0
namespace f4m_142b113d0 {
extern unsigned char DAT_142e917b0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146574fe0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b113d0()
{
    FUN_1414ff350(DAT_146574fe0, "hknpMaterialLibrary", DAT_145b06e30, 64, 0, 0, 0, 0, DAT_142e917b0, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b113d0

// @f4 0x142b11440
namespace f4m_142b11440 {
extern const char DAT_142e91898[];  // "hknpMaterialLibrary"
extern const char DAT_142e918b0[];  // "!hknpMaterialLibrary"
extern unsigned __int64 DAT_146575030;
extern unsigned __int64 DAT_146575038;
extern unsigned __int64 DAT_146575040;
extern unsigned __int64 DAT_146575048;
extern unsigned __int64 DAT_146575050;
extern unsigned __int64 DAT_146575058;

void* FUN_141e066a0(void);          // getVtablehknpMaterialLibrary
void FUN_141e06660(void*, int);     // finishLoadedObjecthknpMaterialLibrary
void FUN_141e06690(void*);          // cleanupLoadedObjecthknpMaterialLibrary

// dynamic initializer for 'hknpMaterialLibraryTypeInfo'  // src: PDB 1.10.155
void* FUN_142b11440()
{
    void* vtable = FUN_141e066a0();
    DAT_146575058 = 0x40;
    DAT_146575030 = (unsigned __int64)DAT_142e91898;
    DAT_146575050 = (unsigned __int64)vtable;
    DAT_146575038 = (unsigned __int64)DAT_142e918b0;
    DAT_146575040 = (unsigned __int64)FUN_141e06660;
    DAT_146575048 = (unsigned __int64)FUN_141e06690;
    return vtable;
}
}   // namespace f4m_142b11440

// @f4 0x142b114a0
namespace f4m_142b114a0 {
extern unsigned char DAT_142e918c8[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146575060[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b114a0()
{
    FUN_1414ff350(DAT_146575060, "hknpMaterialPalette", DAT_145b06e30, 32, 0, 0, 0, 0, DAT_142e918c8, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b114a0

// @f4 0x142b11510
namespace f4m_142b11510 {
extern const char* DAT_1465750b0;
extern const char* DAT_1465750b8;
extern void* DAT_1465750c0;
extern void* DAT_1465750c8;
extern void* DAT_1465750d0;
extern unsigned __int64 DAT_1465750d8;
void* FUN_141e06720();
void FUN_141e066f0(void* apObject);
void FUN_141e06710(void* apObject);

void FUN_142b11510()
{
	void* pType = FUN_141e06720();
	DAT_1465750b0 = "hknpMaterialPalette";
	DAT_1465750b8 = "!hknpMaterialPalette";
	DAT_1465750c0 = FUN_141e066f0;
	DAT_1465750c8 = FUN_141e06710;
	DAT_1465750d0 = pType;
	DAT_1465750d8 = 0x20;
}
}   // namespace f4m_142b11510

// @f4 0x142b11570
namespace f4m_142b11570 {
extern unsigned char DAT_142e91990[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_1465750e0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b11570()
{
    FUN_1414ff350(DAT_1465750e0, "hknpMotionPropertiesLibrary", DAT_145b06e30, 64, 0, 0, 0, 0, DAT_142e91990, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b11570

// @f4 0x142b115e0
namespace f4m_142b115e0 {
extern const char* DAT_146575130;
extern const char* DAT_146575138;
extern void* DAT_146575140;
extern void* DAT_146575148;
extern void* DAT_146575150;
extern unsigned __int64 DAT_146575158;
void* FUN_141e06d80();
void FUN_141e06d50(void* apObject);
void FUN_141e06d70(void* apObject);

void FUN_142b115e0()
{
	void* pType = FUN_141e06d80();
	DAT_146575130 = "hknpMotionPropertiesLibrary";
	DAT_146575138 = "!hknpMotionPropertiesLibrary";
	DAT_146575140 = FUN_141e06d50;
	DAT_146575148 = FUN_141e06d70;
	DAT_146575150 = pType;
	DAT_146575158 = 0x40;
}
}   // namespace f4m_142b115e0

// @f4 0x142b11640
namespace f4m_142b11640 {
extern unsigned char DAT_142e91af0[];
extern unsigned char DAT_146572aa0[];
extern unsigned char DAT_1465751b0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b11640()
{
    FUN_1414ff350(DAT_1465751b0, "hknpPairCollisionFilter", DAT_146572aa0, 48, 0, 0, 0, 0, DAT_142e91af0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b11640

// @f4 0x142b116b0
namespace f4m_142b116b0 {
extern uint8_t DAT_146575160[];   // descriptor of the registered type
extern uint8_t DAT_142e91a70[];   // its member layout table

// Fills a type descriptor from the parts of its definition.  src: reasoned name
void FUN_1414ff350(void* descriptor, const char* name, void* base, uint32_t typeSize, void* reserved,
                   uint32_t field14, void* field18, uint32_t field20, void* layout, uint32_t field30,
                   void* field38, void* field40, uint32_t field48, uint32_t field4C);

// Registers the pair-filter key override type with the descriptor table.
// src: STRING "hknpPairCollisionFilterMapPairFilterKeyOverrideType"
void initPairFilterKeyOverrideType()
{
    FUN_1414ff350(DAT_146575160, "hknpPairCollisionFilterMapPairFilterKeyOverrideType", 0, 0x10, 0, 0, 0, 0,
                  DAT_142e91a70, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b116b0

// @f4 0x142b11710
namespace f4m_142b11710 {
extern const char* DAT_146575200;
extern const char* DAT_146575208;
extern void* DAT_146575210;
extern void* DAT_146575218;
extern void* DAT_146575220;
extern unsigned __int64 DAT_146575228;
void* FUN_141e06e10();
void FUN_141e06de0(void* apObject);
void FUN_141e06e00(void* apObject);

void FUN_142b11710()
{
	void* pType = FUN_141e06e10();
	DAT_146575200 = "hknpPairCollisionFilter";
	DAT_146575208 = "!hknpPairCollisionFilter";
	DAT_146575210 = FUN_141e06de0;
	DAT_146575218 = FUN_141e06e00;
	DAT_146575220 = pType;
	DAT_146575228 = 0x30;
}
}   // namespace f4m_142b11710

// @f4 0x142b11770
namespace f4m_142b11770 {
extern unsigned char DAT_142e91db0[];
extern unsigned char DAT_143861db0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146575230[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b11770()
{
    FUN_1414ff350(DAT_146575230, "hkpConstraintMotor", DAT_145b06e30, 24, 0, 0, DAT_142e91db0, 1, DAT_143861db0, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b11770

// @f4 0x142b117e0
namespace f4m_142b117e0 {
extern uint64_t DAT_143861da8;
extern uint64_t DAT_143861dc0;

void FUN_142b117e0()
{
    DAT_143861dc0 = DAT_143861da8;
}
}   // namespace f4m_142b117e0

// @f4 0x142b117f0
namespace f4m_142b117f0 {
extern unsigned char DAT_142e91e30[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146575280[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b117f0()
{
    FUN_1414ff350(DAT_146575280, "hknpPhysicsSceneData", DAT_145b06e30, 40, 0, 0, 0, 0, DAT_142e91e30, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b117f0

// @f4 0x142b11860
namespace f4m_142b11860 {
extern uint64_t DAT_1465752f8;
extern const char* DAT_1465752d0;
extern void* DAT_1465752f0;
extern const char* DAT_1465752d8;
extern void (*DAT_1465752e0)();
extern void (*DAT_1465752e8)();

void* FUN_141e06ea0();
void DAT_141e06e70();
void DAT_141e06e90();

// Fills a global class descriptor record.
void FUN_142b11860()
{
    void* parent = FUN_141e06ea0();
    DAT_1465752f8 = 0x28;
    DAT_1465752d0 = "hknpPhysicsSceneData";
    DAT_1465752d8 = "!hknpPhysicsSceneData";
    DAT_1465752e0 = DAT_141e06e70;
    DAT_1465752e8 = DAT_141e06e90;
    DAT_1465752f0 = parent;
}
}   // namespace f4m_142b11860

// @f4 0x142b118c0
namespace f4m_142b118c0 {
extern unsigned char DAT_142e91e80[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146575300[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b118c0()
{
    FUN_1414ff350(DAT_146575300, "hknpRefWorldCinfo", DAT_145b06e30, 272, 0, 0, 0, 0, DAT_142e91e80, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b118c0

// @f4 0x142b11930
namespace f4m_142b11930 {
struct HavokTypeInfo
{
    const char* name;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int finishing);
    void (*cleanupLoadedObject)(void* object);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo DAT_146575350;

void FUN_141e06ec0(void* object, int finishing);
void FUN_141e06ef0(void* object);
const void* FUN_141e06f00();

void FUN_142b11930()
{
    const void* vtable = FUN_141e06f00();
    DAT_146575350.name = "hknpRefWorldCinfo";
    DAT_146575350.scopedName = "!hknpRefWorldCinfo";
    DAT_146575350.finishLoadedObject = FUN_141e06ec0;
    DAT_146575350.cleanupLoadedObject = FUN_141e06ef0;
    DAT_146575350.vtable = vtable;
    DAT_146575350.objectSize = 0x110;
}
}   // namespace f4m_142b11930

// @f4 0x142b11990
namespace f4m_142b11990 {
extern unsigned char DAT_143861e10[];
extern unsigned char DAT_146575380[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b11990()
{
    FUN_1414ff350(DAT_146575380, "hclBufferLayoutBufferElement", 0, 4, 0, 0, 0, 0, DAT_143861e10, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b11990

// @f4 0x142b119f0
namespace f4m_142b119f0 {
extern unsigned char DAT_142e91fa0[];
extern unsigned char DAT_143861f60[];
extern unsigned char DAT_146575420[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b119f0()
{
    FUN_1414ff350(DAT_146575420, "hclBufferLayout", 0, 26, 0, 0, DAT_142e91fa0, 2, DAT_143861f60, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b119f0

// @f4 0x142b11a60
namespace f4m_142b11a60 {
extern uint64_t DAT_143861e08;
extern uint64_t DAT_143861fe8;

void FUN_142b11a60()
{
    DAT_143861fe8 = DAT_143861e08;
}
}   // namespace f4m_142b11a60

// @f4 0x142b11a70
namespace f4m_142b11a70 {
extern unsigned char DAT_143861ee0[];
extern unsigned char DAT_1465753d0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b11a70()
{
    FUN_1414ff350(DAT_1465753d0, "hclBufferLayoutSlot", 0, 2, 0, 0, 0, 0, DAT_143861ee0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b11a70

// @f4 0x142b11ad0
namespace f4m_142b11ad0 {
extern uint64_t DAT_1438629e0;
extern uint64_t DAT_143861e20;

void FUN_142b11ad0()
{
    DAT_143861e20 = DAT_1438629e0;
}
}   // namespace f4m_142b11ad0

// @f4 0x142b11ae0
namespace f4m_142b11ae0 {
extern uint64_t DAT_143861e00;
extern uint64_t DAT_143861ef0;

void FUN_142b11ae0()
{
    DAT_143861ef0 = DAT_143861e00;
}
}   // namespace f4m_142b11ae0

// @f4 0x142b11af0
namespace f4m_142b11af0 {
extern unsigned char DAT_142e92230[];
extern unsigned char DAT_142e92280[];
extern unsigned char DAT_146575470[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b11af0()
{
    FUN_1414ff350(DAT_146575470, "hclBufferUsage", 0, 5, 0, 0, DAT_142e92230, 2, DAT_142e92280, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b11af0

// @f4 0x142b11b60
namespace f4m_142b11b60 {
extern unsigned char DAT_142e923a0[];
extern unsigned char DAT_1465754c0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b11b60()
{
    FUN_1414ff350(DAT_1465754c0, "hknpTyremarkPoint", 0, 32, 0, 0, 0, 0, DAT_142e923a0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b11b60

// @f4 0x142b11bc0
namespace f4m_142b11bc0 {
extern unsigned char DAT_142e923f0[];
extern unsigned char DAT_146575510[];
extern unsigned char DAT_145b06e30[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b11bc0()
{
    FUN_1414ff350(DAT_146575510, "hknpTyremarksInfo", DAT_145b06e30, 40, 0, 0, 0, 0, DAT_142e923f0, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b11bc0

// @f4 0x142b11c30
namespace f4m_142b11c30 {
extern uint64_t DAT_146575588;
extern const char* DAT_146575560;
extern void* DAT_146575580;
extern const char* DAT_146575568;
extern void (*DAT_146575570)();
extern void (*DAT_146575578)();

void* FUN_141e071f0();
void FUN_141e071c0();
void FUN_141e071e0();

// Fills a global class descriptor record.
void FUN_142b11c30()
{
    void* parent = FUN_141e071f0();
    DAT_146575588 = 0x28;
    DAT_146575560 = "hknpTyremarksInfo";
    DAT_146575568 = "!hknpTyremarksInfo";
    DAT_146575570 = FUN_141e071c0;
    DAT_146575578 = FUN_141e071e0;
    DAT_146575580 = parent;
}
}   // namespace f4m_142b11c30

// @f4 0x142b11c90
namespace f4m_142b11c90 {
extern unsigned char DAT_142e92470[];
extern unsigned char DAT_146575590[];
extern unsigned char DAT_145b06e30[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b11c90()
{
    FUN_1414ff350(DAT_146575590, "hknpTyremarksWheel", DAT_145b06e30, 40, 0, 0, 0, 0, DAT_142e92470, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b11c90

// @f4 0x142b11d00
namespace f4m_142b11d00 {
extern uint64_t DAT_146575608;
extern const char* DAT_1465755e0;
extern void* DAT_146575600;
extern const char* DAT_1465755e8;
extern void (*DAT_1465755f0)();
extern void (*DAT_1465755f8)();

void* FUN_141e07230();
void FUN_141e07200();
void FUN_141e07220();

// Fills a global class descriptor record.
void FUN_142b11d00()
{
    void* parent = FUN_141e07230();
    DAT_146575608 = 0x28;
    DAT_1465755e0 = "hknpTyremarksWheel";
    DAT_1465755e8 = "!hknpTyremarksWheel";
    DAT_1465755f0 = FUN_141e07200;
    DAT_1465755f8 = FUN_141e07220;
    DAT_146575600 = parent;
}
}   // namespace f4m_142b11d00

// @f4 0x142b11d60
namespace f4m_142b11d60 {
extern unsigned char DAT_142e927f0[];
extern unsigned char DAT_142e92af0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146575660[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142b11d60()
{
    FUN_1414ff350(DAT_146575660, "hknpVehicleData", DAT_145b06e30, 432, 0, 0, 0, 0, DAT_142e927f0, 19, DAT_142e92af0, 0, 0, 0);
}
}   // namespace f4m_142b11d60

// @f4 0x142b11dd0
namespace f4m_142b11dd0 {
// Havok's description of a serializable class.  src: Havok SDK naming (reasoned from the fields this code fills)
struct hkTypeInfo {
    const char* m_typeName;
    const char* m_scopedName;
    void (*m_finishLoadedObjectFunction)(void* object, int finishing);
    void (*m_cleanupLoadedObjectFunction)(void* object);
    const void* m_vtable;
    size_t m_size;
};

extern hkTypeInfo DAT_1465756b0;

void FUN_141e077f0(void* object, int finishing);
void FUN_141e07820(void* object);
const void* FUN_141e07830();

// Start-up construction of the type description of hknpVehicleData.
// src: STRING "hknpVehicleData"
void FUN_142b11dd0()
{
    const void* vtable = FUN_141e07830();
    DAT_1465756b0.m_typeName = "hknpVehicleData";
    DAT_1465756b0.m_scopedName = "!hknpVehicleData";
    DAT_1465756b0.m_finishLoadedObjectFunction = FUN_141e077f0;
    DAT_1465756b0.m_cleanupLoadedObjectFunction = FUN_141e07820;
    DAT_1465756b0.m_vtable = vtable;
    DAT_1465756b0.m_size = 0x1B0;
}
}   // namespace f4m_142b11dd0

// @f4 0x142b11e30
namespace f4m_142b11e30 {
extern unsigned char DAT_142e92660[];
extern unsigned char DAT_146575610[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b11e30()
{
    FUN_1414ff350(DAT_146575610, "hknpVehicleDataWheelComponentParams", 0, 40, 0, 0, 0, 0, DAT_142e92660, 10, 0, 0, 0, 0);
}
}   // namespace f4m_142b11e30

// @f4 0x142b11e90
namespace f4m_142b11e90 {
extern unsigned char DAT_142e92df0[];
extern unsigned char DAT_146573090[];
extern unsigned char DAT_1465756e0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b11e90()
{
    FUN_1414ff350(DAT_1465756e0, "hknpVehicleDefaultAerodynamics", DAT_146573090, 48, 0, 0, 0, 0, DAT_142e92df0, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b11e90

// @f4 0x142b11f00
namespace f4m_142b11f00 {
extern const char DAT_142e92f80[];  // "hknpVehicleDefaultAerodynamics"
extern const char DAT_142e92fa0[];  // "!hknpVehicleDefaultAerodynamics"
extern unsigned __int64 DAT_146575730;
extern unsigned __int64 DAT_146575738;
extern unsigned __int64 DAT_146575740;
extern unsigned __int64 DAT_146575748;
extern unsigned __int64 DAT_146575750;
extern unsigned __int64 DAT_146575758;

extern void *FUN_141e07d10(void);
extern void FUN_141e07ce0(void *obj, int size);
extern void FUN_141e07d00(void *obj);

void *FUN_142b11f00(void)
{
  void *vtable = FUN_141e07d10();
  DAT_146575758 = 0x30;
  DAT_146575730 = (unsigned __int64)DAT_142e92f80;
  DAT_146575750 = (unsigned __int64)vtable;
  DAT_146575738 = (unsigned __int64)DAT_142e92fa0;
  DAT_146575740 = (unsigned __int64)FUN_141e07ce0;
  DAT_146575748 = (unsigned __int64)FUN_141e07d00;
  return vtable;
}
}   // namespace f4m_142b11f00

// @f4 0x142b11f60
namespace f4m_142b11f60 {
extern unsigned char DAT_142e93060[];
extern unsigned char DAT_1465731b0[];
extern unsigned char DAT_146575760[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b11f60()
{
    FUN_1414ff350(DAT_146575760, "hknpVehicleDefaultAnalogDriverInput", DAT_1465731b0, 32, 0, 0, 0, 0, DAT_142e93060, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b11f60

// @f4 0x142b11fd0
namespace f4m_142b11fd0 {
extern const char* DAT_1465757b0;
extern const char* DAT_1465757b8;
extern void* DAT_1465757c0;
extern void* DAT_1465757c8;
extern void* DAT_1465757d0;
extern unsigned __int64 DAT_1465757d8;
void* FUN_141e07f20();
void FUN_141e07ef0(void* apObject);
void FUN_141e07f10(void* apObject);

void FUN_142b11fd0()
{
	void* pType = FUN_141e07f20();
	DAT_1465757b0 = "hknpVehicleDefaultAnalogDriverInput";
	DAT_1465757b8 = "!hknpVehicleDefaultAnalogDriverInput";
	DAT_1465757c0 = FUN_141e07ef0;
	DAT_1465757c8 = FUN_141e07f10;
	DAT_1465757d0 = pType;
	DAT_1465757d8 = 0x20;
}
}   // namespace f4m_142b11fd0
