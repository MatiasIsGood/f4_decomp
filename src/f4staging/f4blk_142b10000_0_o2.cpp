// src/f4staging/f4blk_142b10000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x142b10040
namespace f4m_142b10040 {
extern unsigned char DAT_142e8f9e0[];
extern unsigned char DAT_146572ea0[];
extern unsigned char DAT_146574270[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b10040()
{
    FUN_1414ff350(DAT_146574270, "hknpCompressedHeightFieldShape", DAT_146572ea0, 288, 0, 0, 0, 0, DAT_142e8f9e0, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b10040

// @f4 0x142b100b0
namespace f4m_142b100b0 {
extern const void* DAT_1465742c0;
extern const void* DAT_1465742c8;
extern void (*DAT_1465742d0)();
extern void (*DAT_1465742d8)();
extern void* DAT_1465742e0;
extern unsigned __int64 DAT_1465742e8;
extern char DAT_142e8fac8[];
extern char DAT_142e8fae8[];
void* FUN_141e05050();
void FUN_141e05020();
void FUN_141e05040();

void FUN_142b100b0()
{
	void* pResult = FUN_141e05050();
	DAT_1465742c0 = DAT_142e8fac8;
	DAT_1465742c8 = DAT_142e8fae8;
	DAT_1465742d0 = FUN_141e05020;
	DAT_1465742d8 = FUN_141e05040;
	DAT_1465742e0 = pResult;
	DAT_1465742e8 = 0x120;
}
}   // namespace f4m_142b100b0

// @f4 0x142b10110
namespace f4m_142b10110 {
struct HkClass;
struct HkClassInterface;
struct HkClassEnum;
struct HkClassMember;
struct HkCustomAttributes;

extern HkClass DAT_146574390;
extern const HkClassMember DAT_142e8fc10[];

HkClass* FUN_1414ff350(HkClass* descriptor, const char* name, const HkClass* parent,
                      int32_t objectSize, const HkClassInterface* interfaces, int32_t interfaceCount,
                      const HkClassEnum* enums, int32_t enumCount,
                      const HkClassMember* members, int32_t memberCount,
                      const void* defaults, const HkCustomAttributes* attributes,
                      uint32_t flags, int32_t version);

void FUN_142b10110()
{
    FUN_1414ff350(&DAT_146574390, "hclVolumeConstraintMxApplyBatchData", 0, 0x160,
                  0, 0, 0, 0, DAT_142e8fc10, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b10110

// @f4 0x142b10170
namespace f4m_142b10170 {
extern unsigned char DAT_142e8fc90[];
extern unsigned char DAT_1465743e0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b10170()
{
    FUN_1414ff350(DAT_1465743e0, "hclVolumeConstraintMxApplySingleData", 0, 32, 0, 0, 0, 0, DAT_142e8fc90, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b10170

// @f4 0x142b101d0
namespace f4m_142b101d0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_146574430;
extern const hkClass DAT_1465707b0;
extern const hkClassMember DAT_142e8fd10;

hkClass* FUN_1414ff350(hkClass* destination, const char* name, const hkClass* parent, int objectSize,
                     const hkClass* const* interfaces, int interfaceCount, const hkClassEnum* enums,
                     int enumCount, const hkClassMember* members, int memberCount, const void* defaults,
                     const hkCustomAttributes* attributes, unsigned int flags, int version);

// src: string "hclVolumeConstraintMx" in the reflection descriptor.
void InitializeHclVolumeConstraintMxClass()
{
    FUN_1414ff350(&DAT_146574430, "hclVolumeConstraintMx", &DAT_1465707b0, 0x60,
                 nullptr, 0, nullptr, 0, &DAT_142e8fd10, 4, nullptr, nullptr, 0, 0);
}
}   // namespace f4m_142b101d0

// @f4 0x142b10240
namespace f4m_142b10240 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_142e8fb10[];
extern unsigned char DAT_1465742f0[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142b10240()
{
    FUN_1414ff350(DAT_1465742f0, "hclVolumeConstraintMxFrameBatchData", 0, 352,
                  0, 0, 0, 0, DAT_142e8fb10, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b10240

// @f4 0x142b102a0
namespace f4m_142b102a0 {
extern unsigned char DAT_142e8fb90[];
extern unsigned char DAT_146574340[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b102a0()
{
    FUN_1414ff350(DAT_146574340, "hclVolumeConstraintMxFrameSingleData", 0, 32, 0, 0, 0, 0, DAT_142e8fb90, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b102a0

// @f4 0x142b10300
namespace f4m_142b10300 {
extern const char* DAT_146574480;
extern const char* DAT_146574488;
extern void* DAT_146574490;
extern void* DAT_146574498;
extern void* DAT_1465744a0;
extern unsigned __int64 DAT_1465744a8;
void* FUN_141e05160();
void FUN_141e05110(void* apObject);
void FUN_141e05150(void* apObject);

void FUN_142b10300()
{
	void* pType = FUN_141e05160();
	DAT_146574480 = "hclVolumeConstraintMx";
	DAT_146574488 = "!hclVolumeConstraintMx";
	DAT_146574490 = FUN_141e05110;
	DAT_146574498 = FUN_141e05150;
	DAT_1465744a0 = pType;
	DAT_1465744a8 = 0x60;
}
}   // namespace f4m_142b10300

// @f4 0x142b10360
namespace f4m_142b10360 {
extern unsigned char DAT_142e8ffc8[];
extern unsigned char DAT_1465751b0[];
extern unsigned char DAT_1465744b0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b10360()
{
    FUN_1414ff350(DAT_1465744b0, "hknpConstraintCollisionFilter", DAT_1465751b0, 56, 0, 0, 0, 0, DAT_142e8ffc8, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b10360

// @f4 0x142b103d0
namespace f4m_142b103d0 {
extern const void* DAT_146574500;
extern const void* DAT_146574508;
extern void (*DAT_146574510)();
extern void (*DAT_146574518)();
extern void* DAT_146574520;
extern unsigned __int64 DAT_146574528;
extern char DAT_142dc4890[];
extern char DAT_142e90000[];
void* FUN_141e05a20();
void FUN_141e059f0();
void FUN_141e05a10();

void FUN_142b103d0()
{
	void* pResult = FUN_141e05a20();
	DAT_146574500 = DAT_142dc4890;
	DAT_146574508 = DAT_142e90000;
	DAT_146574510 = FUN_141e059f0;
	DAT_146574518 = FUN_141e05a10;
	DAT_146574520 = pResult;
	DAT_146574528 = 0x38;
}
}   // namespace f4m_142b103d0

// @f4 0x142b10430
namespace f4m_142b10430 {
// Globals used to register the decorator shape type with the Havok type registry.
extern char DAT_142e90020;
extern char DAT_145b02a90;
extern char DAT_146574530;

// Registers a shape type: the registry, the type name, its virtual table, the
// instance size, and the type's descriptor fields passed as individual values.
extern void FUN_1414ff350(void* registry, const char* typeName, const void* vtable,
                          uint32_t instanceSize,
                          void* parentType, uint32_t flagsA,
                          void* allocator, uint32_t flagsB,
                          void* typeData, uint32_t variant,
                          void* defaultShape, void* factory,
                          uint32_t flagsC, uint32_t flagsD);

// Registers the hknpDecoratorShape type with the global shape registry.
void FUN_142b10430()
{
    FUN_1414ff350(&DAT_146574530, "hknpDecoratorShape", &DAT_145b02a90, 0x40,
                  0, 0, 0, 0,
                  &DAT_142e90020, 2,
                  0, 0, 0, 0);
}
}   // namespace f4m_142b10430

// @f4 0x142b104a0
namespace f4m_142b104a0 {
// One Havok class-registration record: the type name, its negated name, the two
// registration hooks, the class vtable and the class size.  src: reasoned name
struct ClassRecord
{
    const char* m_pName;      // 0x00
    const char* m_pNegName;   // 0x08
    void* m_pHook1;           // 0x10
    void* m_pHook2;           // 0x18
    void* m_pVtable;          // 0x20
    uint64_t m_uiSize;        // 0x28
};

// The record the hknpDecoratorShape registration fills.  src: reasoned name
extern "C" uint8_t DAT_146574580[];

// Builds the class vtable.  src: reasoned name
extern "C" uint64_t FUN_141e05a90();

// Registration hooks stored in the record.  src: reasoned name
extern "C" uint8_t DAT_141e05a60[];
extern "C" uint8_t DAT_141e05a80[];

// src: reasoned name — registers hknpDecoratorShape with the Havok type system.
void FUN_142b104a0()
{
    void* vtable = (void*)FUN_141e05a90();

    ClassRecord* record = (ClassRecord*)DAT_146574580;
    record->m_pName = "hknpDecoratorShape";
    record->m_pNegName = "!hknpDecoratorShape";
    record->m_pHook1 = DAT_141e05a60;
    record->m_pHook2 = DAT_141e05a80;
    record->m_pVtable = vtable;
    record->m_uiSize = 0x40;
}
}   // namespace f4m_142b104a0

// @f4 0x142b10500
namespace f4m_142b10500 {
extern unsigned char DAT_142e900c0[];
extern unsigned char DAT_146572dd0[];
extern unsigned char DAT_1465745b0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b10500()
{
    FUN_1414ff350(DAT_1465745b0, "hknpDefaultExternMeshShapeGeometry", DAT_146572dd0, 32, 0, 0, 0, 0, DAT_142e900c0, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b10500

// @f4 0x142b10570
namespace f4m_142b10570 {
extern const char* DAT_146574600;
extern const char* DAT_146574608;
extern void* DAT_146574610;
extern void* DAT_146574618;
extern void* DAT_146574620;
extern unsigned __int64 DAT_146574628;
void* FUN_141e05b00();
void FUN_141e05ad0(void* apObject);
void FUN_141e05af0(void* apObject);

void FUN_142b10570()
{
	void* pType = FUN_141e05b00();
	DAT_146574600 = "hknpDefaultExternMeshShapeGeometry";
	DAT_146574608 = "!hknpDefaultExternMeshShapeGeometry";
	DAT_146574610 = FUN_141e05ad0;
	DAT_146574618 = FUN_141e05af0;
	DAT_146574620 = pType;
	DAT_146574628 = 0x20;
}
}   // namespace f4m_142b10570

// @f4 0x142b105d0
namespace f4m_142b105d0 {
extern unsigned char DAT_142e901e0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146574630[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b105d0()
{
    FUN_1414ff350(DAT_146574630, "hknpDestructionShapeProperties", DAT_145b06e30, 96, 0, 0, 0, 0, DAT_142e901e0, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b105d0

// @f4 0x142b10640
namespace f4m_142b10640 {
extern const char* DAT_146574680;
extern const char* DAT_146574688;
extern void* DAT_146574690;
extern void* DAT_146574698;
extern void* DAT_1465746a0;
extern unsigned __int64 DAT_1465746a8;
void* FUN_141e05ec0();
void FUN_141e05e90(void* apObject);
void FUN_141e05eb0(void* apObject);

void FUN_142b10640()
{
	void* pType = FUN_141e05ec0();
	DAT_146574680 = "hknpDestructionShapeProperties";
	DAT_146574688 = "!hknpDestructionShapeProperties";
	DAT_146574690 = FUN_141e05e90;
	DAT_146574698 = FUN_141e05eb0;
	DAT_1465746a0 = pType;
	DAT_1465746a8 = 0x60;
}
}   // namespace f4m_142b10640

// @f4 0x142b106a0
namespace f4m_142b106a0 {
extern unsigned char DAT_1465746b0[];
extern unsigned char DAT_146572aa0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142b106a0()
{
    FUN_1414ff350(DAT_1465746b0, "hknpDisableCollisionFilter", DAT_146572aa0, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b106a0

// @f4 0x142b10700
namespace f4m_142b10700 {
extern const char* DAT_146574700;
extern const char* DAT_146574708;
extern void* DAT_146574710;
extern void* DAT_146574718;
extern void* DAT_146574720;
extern unsigned __int64 DAT_146574728;
void* FUN_141e05f30();
void FUN_141e05f00(void* apObject);
void FUN_141e05f20(void* apObject);

void FUN_142b10700()
{
	void* pType = FUN_141e05f30();
	DAT_146574700 = "hknpDisableCollisionFilter";
	DAT_146574708 = "!hknpDisableCollisionFilter";
	DAT_146574710 = FUN_141e05f00;
	DAT_146574718 = FUN_141e05f20;
	DAT_146574720 = pType;
	DAT_146574728 = 0x18;
}
}   // namespace f4m_142b10700

// @f4 0x142b10760
namespace f4m_142b10760 {
extern unsigned char DAT_142e90350[];
extern unsigned char DAT_145b02a90[];
extern unsigned char DAT_146574730[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b10760()
{
    FUN_1414ff350(DAT_146574730, "hknpDummyShape", DAT_145b02a90, 96, 0, 0, 0, 0, DAT_142e90350, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b10760

// @f4 0x142b107d0
namespace f4m_142b107d0 {
// The class information registered for the dummy shape.  src: reasoned name
struct ClassInfo {
    const char* name;      // 0x00
    const char* typeName;  // 0x08
    void* destroy;         // 0x10
    void* create;          // 0x18
    void* type;            // 0x20
    size_t size;           // 0x28
};

extern "C" ClassInfo DAT_146574780;
extern "C" char DAT_142e903a8[];  // "hknpDummyShape"
extern "C" char DAT_142e903b8[];  // "!hknpDummyShape"
extern "C" void* DAT_141e06030;
extern "C" void* DAT_141e06050;
extern "C" void* FUN_141e06060();

// Fills in the dummy shape's class information.  src: reasoned name
void RegisterDummyShape()
{
    void* type = FUN_141e06060();
    DAT_146574780.size = 0x60;
    DAT_146574780.name = DAT_142e903a8;
    DAT_146574780.typeName = DAT_142e903b8;
    DAT_146574780.destroy = &DAT_141e06030;
    DAT_146574780.create = &DAT_141e06050;
    DAT_146574780.type = type;
}
}   // namespace f4m_142b107d0

// @f4 0x142b10830
namespace f4m_142b10830 {
extern unsigned char DAT_142e90768[];
extern unsigned char DAT_142e90830[];
extern unsigned char DAT_146574b70[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b10830()
{
    FUN_1414ff350(DAT_146574b70, "hclBoneSpaceDeformer", 0, 88, 0, 0, DAT_142e90768, 1, DAT_142e90830, 9, 0, 0, 0, 0);
}
}   // namespace f4m_142b10830

// @f4 0x142b108a0
namespace f4m_142b108a0 {
extern unsigned char DAT_142e909f0[];
extern unsigned char DAT_1465747b0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b108a0()
{
    FUN_1414ff350(DAT_1465747b0, "hclBoneSpaceDeformerFourBlendEntryBlock", 0, 48, 0, 0, 0, 0, DAT_142e909f0, 3, 0, 0, 0, 1);
}
}   // namespace f4m_142b108a0

// @f4 0x142b10910
namespace f4m_142b10910 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass DAT_1465748f0;
extern const hkClassMember DAT_142e90448;

hkClass* FUN_1414ff350(hkClass* type, const char* name, const hkClass* parent,
    int objectSize, const hkClassInterface* interfaces, int interfaceCount,
    const hkClassEnum* enums, int enumCount, const hkClassMember* members,
    int memberCount, const void* defaults, const hkCustomAttributes* attributes,
    uint32_t flags, int version);

void FUN_142b10910()
{
    FUN_1414ff350(&DAT_1465748f0, "hclBoneSpaceDeformerLocalBlockP",
        0, 0x100, 0, 0, 0, 0, &DAT_142e90448, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b10910

// @f4 0x142b10970
namespace f4m_142b10970 {
// Static initializer of the Havok class description for hclBoneSpaceDeformer::LocalBlockPN (0x180 bytes, two
// members, no parent).

struct hkClassMember;
struct hkClassEnum;
struct hkCustomAttributes;

struct hkClass
{
	// The hkClass constructor (by placeholder until hkClass arrives).
	void FUN_1414ff350(const char* a_className, const hkClass* a_parentClass, int32_t a_objectSizeInBytes,
	                   const hkClass** a_implementedInterfaces, int32_t a_numImplementedInterfaces,
	                   const hkClassEnum* a_declaredEnums, int32_t a_numDeclaredEnums,
	                   const hkClassMember* a_declaredMembers, int32_t a_numDeclaredMembers, const void* a_defaults,
	                   const hkCustomAttributes* a_attributes, uint32_t a_flags, uint32_t a_describedVersion);

	uint64_t unk00;  // 00
};

extern hkClass DAT_146574940;
extern const hkClassMember DAT_142e90510[2];   // declared members

void FUN_142b10970()
{
	DAT_146574940.FUN_1414ff350("hclBoneSpaceDeformerLocalBlockPN", 0, 0x180, 0, 0, 0, 0, DAT_142e90510, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b10970

// @f4 0x142b109d0
namespace f4m_142b109d0 {
extern unsigned char DAT_142e90600[];
extern unsigned char DAT_1465749e0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b109d0()
{
    FUN_1414ff350(DAT_1465749e0, "hclBoneSpaceDeformerLocalBlockPNTB", 0, 640, 0, 0, 0, 0, DAT_142e90600, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b109d0

// @f4 0x142b10a30
namespace f4m_142b10a30 {
extern unsigned char DAT_142e90560[];
extern unsigned char DAT_146574990[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b10a30()
{
    FUN_1414ff350(DAT_146574990, "hclBoneSpaceDeformerLocalBlockPNT", 0, 512, 0, 0, 0, 0, DAT_142e90560, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b10a30

// @f4 0x142b10a90
namespace f4m_142b10a90 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_142e905d8[];
extern unsigned char DAT_146574a30[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142b10a90()
{
    FUN_1414ff350(DAT_146574a30, "hclBoneSpaceDeformerLocalBlockUnpackedP", 0, 0x100,
                  0, 0, 0, 0, DAT_142e905d8, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b10a90

// @f4 0x142b10af0
namespace f4m_142b10af0 {
extern unsigned char DAT_142e906a0[];
extern unsigned char DAT_146574a80[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b10af0()
{
    FUN_1414ff350(DAT_146574a80, "hclBoneSpaceDeformerLocalBlockUnpackedPN", 0, 512, 0, 0, 0, 0, DAT_142e906a0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b10af0

// @f4 0x142b10b50
namespace f4m_142b10b50 {
extern unsigned char DAT_142e90790[];
extern unsigned char DAT_146574b20[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b10b50()
{
    FUN_1414ff350(DAT_146574b20, "hclBoneSpaceDeformerLocalBlockUnpackedPNTB", 0, 1024, 0, 0, 0, 0, DAT_142e90790, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b10b50

// @f4 0x142b10bb0
namespace f4m_142b10bb0 {
extern unsigned char DAT_142e906f0[];
extern unsigned char DAT_146574ad0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b10bb0()
{
    FUN_1414ff350(DAT_146574ad0, "hclBoneSpaceDeformerLocalBlockUnpackedPNT", 0, 768, 0, 0, 0, 0, DAT_142e906f0, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b10bb0

// @f4 0x142b10c10
namespace f4m_142b10c10 {
extern unsigned char DAT_142e904c0[];
extern unsigned char DAT_1465748a0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b10c10()
{
    FUN_1414ff350(DAT_1465748a0, "hclBoneSpaceDeformerOneBlendEntryBlock", 0, 64, 0, 0, 0, 0, DAT_142e904c0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b10c10

// @f4 0x142b10c70
namespace f4m_142b10c70 {
extern unsigned char DAT_142e903d0[];
extern unsigned char DAT_146574800[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b10c70()
{
    FUN_1414ff350(DAT_146574800, "hclBoneSpaceDeformerThreeBlendEntryBlock", 0, 48, 0, 0, 0, 0, DAT_142e903d0, 3, 0, 0, 0, 1);
}
}   // namespace f4m_142b10c70

// @f4 0x142b10ce0
namespace f4m_142b10ce0 {
extern unsigned char DAT_142e90470[];
extern unsigned char DAT_146574850[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b10ce0()
{
    FUN_1414ff350(DAT_146574850, "hclBoneSpaceDeformerTwoBlendEntryBlock", 0, 48, 0, 0, 0, 0, DAT_142e90470, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b10ce0

// @f4 0x142b10d40
namespace f4m_142b10d40 {
extern unsigned char DAT_142e90fe0[];
extern unsigned char DAT_146572aa0[];
extern unsigned char DAT_146574c40[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b10d40()
{
    FUN_1414ff350(DAT_146574c40, "hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516", DAT_146572aa0, 176, 0, 0, 0, 0, DAT_142e90fe0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b10d40

// @f4 0x142b10db0
namespace f4m_142b10db0 {
extern const void* DAT_146574c90;
extern const void* DAT_146574c98;
extern void (*DAT_146574ca0)();
extern void (*DAT_146574ca8)();
extern void* DAT_146574cb0;
extern unsigned __int64 DAT_146574cb8;
extern char DAT_142e91070[];
extern char DAT_142e910c0[];
void* FUN_141e06360();
void FUN_141e06330();
void FUN_141e06350();

void FUN_142b10db0()
{
	void* pResult = FUN_141e06360();
	DAT_146574c90 = DAT_142e91070;
	DAT_146574c98 = DAT_142e910c0;
	DAT_146574ca0 = FUN_141e06330;
	DAT_146574ca8 = FUN_141e06350;
	DAT_146574cb0 = pResult;
	DAT_146574cb8 = 0xb0;
}
}   // namespace f4m_142b10db0

// @f4 0x142b10e10
namespace f4m_142b10e10 {
extern unsigned char DAT_146574bc0[];
extern unsigned char DAT_146574c40[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, uint32_t);

void FUN_142b10e10()
{
    FUN_1414ff350(DAT_146574bc0, "hknpGroupCollisionFilter", DAT_146574c40, 176, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2);
}
}   // namespace f4m_142b10e10

// @f4 0x142b10e70
namespace f4m_142b10e70 {
extern const void* DAT_146574c10;
extern const void* DAT_146574c18;
extern void (*DAT_146574c20)();
extern void (*DAT_146574c28)();
extern void* DAT_146574c30;
extern unsigned __int64 DAT_146574c38;
extern char DAT_142e91030[];
extern char DAT_142e91050[];
void* FUN_141e06320();
void FUN_141e062f0();
void FUN_141e06310();

void FUN_142b10e70()
{
	void* pResult = FUN_141e06320();
	DAT_146574c10 = DAT_142e91030;
	DAT_146574c18 = DAT_142e91050;
	DAT_146574c20 = FUN_141e062f0;
	DAT_146574c28 = FUN_141e06310;
	DAT_146574c30 = pResult;
	DAT_146574c38 = 0xb0;
}
}   // namespace f4m_142b10e70

// @f4 0x142b10ed0
namespace f4m_142b10ed0 {
extern unsigned char DAT_142e91130[];
extern unsigned char DAT_143861c20[];
extern unsigned char DAT_145b0b2e0[];
extern unsigned char DAT_146574cc0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b10ed0()
{
    FUN_1414ff350(DAT_146574cc0, "hknpLinearSurfaceVelocity", DAT_145b0b2e0, 64, 0, 0, DAT_142e91130, 1, DAT_143861c20, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b10ed0

// @f4 0x142b10f40
namespace f4m_142b10f40 {
extern uint64_t DAT_14383f2c0;
extern uint64_t DAT_143861c30;
extern uint64_t DAT_143861c10;
extern uint64_t DAT_143861c58;

// src: REASONED; Copies two static values in order.
void FUN_142b10f40() {
    DAT_143861c30 = DAT_14383f2c0;
    DAT_143861c58 = DAT_143861c10;
}
}   // namespace f4m_142b10f40

// @f4 0x142b10f60
namespace f4m_142b10f60 {
void FUN_141e063c0(void* object);
void FUN_141e063e0(void* object);
void* FUN_141e063f0();

struct TypeInfo_142b10f60
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142b10f60 DAT_146574d10;

// Registers the Havok type info for hknpLinearSurfaceVelocity (src: STRING "hknpLinearSurfaceVelocity").
void FUN_142b10f60()
{
    void* classInfo = FUN_141e063f0();
    DAT_146574d10.name = "hknpLinearSurfaceVelocity";
    DAT_146574d10.scopedName = "!hknpLinearSurfaceVelocity";
    DAT_146574d10.finishLoaded = FUN_141e063c0;
    DAT_146574d10.cleanupLoaded = FUN_141e063e0;
    DAT_146574d10.classInfo = classInfo;
    DAT_146574d10.size = 0x40;
}
}   // namespace f4m_142b10f60

// @f4 0x142b10fc0
namespace f4m_142b10fc0 {
extern unsigned char DAT_142e91270[];
extern unsigned char DAT_145b06ff0[];
extern unsigned char DAT_146574d90[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b10fc0()
{
    FUN_1414ff350(DAT_146574d90, "hknpLodShape", DAT_145b06ff0, 320, 0, 0, 0, 0, DAT_142e91270, 7, 0, 0, 0, 1);
}
}   // namespace f4m_142b10fc0
