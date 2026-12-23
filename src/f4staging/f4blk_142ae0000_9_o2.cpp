// src/f4staging/f4blk_142ae0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae9000
namespace f4m_142ae9000 {
extern const char* DAT_145b0b9d0;
extern const char* DAT_145b0b9d8;
extern void* DAT_145b0b9e0;
extern void* DAT_145b0b9e8;
extern void* DAT_145b0b9f0;
extern unsigned __int64 DAT_145b0b9f8;
void* FUN_141a86410();
void FUN_141a863e0(void* apObject);
void FUN_141a86400(void* apObject);

void FUN_142ae9000()
{
	void* pType = FUN_141a86410();
	DAT_145b0b9d0 = "hkxMeshSection";
	DAT_145b0b9d8 = "!hkxMeshSection";
	DAT_145b0b9e0 = FUN_141a863e0;
	DAT_145b0b9e8 = FUN_141a86400;
	DAT_145b0b9f0 = pType;
	DAT_145b0b9f8 = 0x70;
}
}   // namespace f4m_142ae9000

// @f4 0x142ae9060
namespace f4m_142ae9060 {
extern unsigned char DAT_142e01d18[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b0ba00[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142ae9060()
{
    FUN_1414ff350(DAT_145b0ba00, "hkxAttributeHolder", DAT_145b06e30, 32, 0, 0, 0, 0, DAT_142e01d18, 1, 0, 0, 0, 2);
}
}   // namespace f4m_142ae9060

// @f4 0x142ae90d0
namespace f4m_142ae90d0 {
// Reflection type info record of the Havok attribute holder class.
struct hkTypeInfo
{
    const char* m_typeName;
    const char* m_scopedName;
    void (*m_finishLoadedObjectFunction)(void*, int);
    void (*m_cleanupLoadedObjectFunction)(void*);
    const void* m_vtable;
    unsigned __int64 m_size;
};

extern hkTypeInfo DAT_145b0ba50;
extern const char DAT_142dd8940[];  // "hkxAttributeHolder"
extern const char DAT_142e01d40[];  // "!hkxAttributeHolder"

void** FUN_141a894f0();          // getVtablehkxAttributeHolder
void FUN_141a894c0(void*, int);  // finishLoadedObjecthkxAttributeHolder
void FUN_141a894e0(void*);       // cleanupLoadedObjecthkxAttributeHolder

// dynamic initializer for 'hkxAttributeHolderTypeInfo'  // src: PDB 1.10.155
void FUN_142ae90d0()
{
    void** vtable = FUN_141a894f0();
    DAT_145b0ba50.m_typeName = DAT_142dd8940;
    DAT_145b0ba50.m_size = 32;  // sizeof(hkxAttributeHolder)
    DAT_145b0ba50.m_scopedName = DAT_142e01d40;
    DAT_145b0ba50.m_finishLoadedObjectFunction = FUN_141a894c0;
    DAT_145b0ba50.m_cleanupLoadedObjectFunction = FUN_141a894e0;
    DAT_145b0ba50.m_vtable = vtable;
}
}   // namespace f4m_142ae90d0

// @f4 0x142ae9130
namespace f4m_142ae9130 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0ba80;
extern hkClassMember const DAT_142e01d60[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkAabb16"); named like the bound hkClassInit_ siblings
void hkClassInit_hkAabb16()
{
    FUN_1414ff350(&DAT_145b0ba80, "hkAabb16", 0, 0x10, 0, 0, 0, 0, DAT_142e01d60, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142ae9130

// @f4 0x142ae9190
namespace f4m_142ae9190 {
extern unsigned char DAT_142e02120[];
extern unsigned char DAT_142e02148[];
extern unsigned char DAT_142e02170[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b0bad0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void FUN_142ae9190()
{
    FUN_1414ff350(DAT_145b0bad0, "hkpConstraintData", DAT_145b06e30, 24, 0, 0, DAT_142e02120, 1, DAT_142e02148, 1, DAT_142e02170, 0, 0, 0);
}
}   // namespace f4m_142ae9190

// @f4 0x142ae9210
namespace f4m_142ae9210 {
extern unsigned char DAT_142e02550[];
extern unsigned char DAT_14383f720[];
extern unsigned char DAT_145b0bb20[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae9210()
{
    FUN_1414ff350(DAT_145b0bb20, "hknpConstraint", 0, 56, 0, 0, DAT_142e02550, 1, DAT_14383f720, 15, 0, 0, 0, 0);
}
}   // namespace f4m_142ae9210

// @f4 0x142ae9280
namespace f4m_142ae9280 {
extern uint64_t DAT_14383f710;
extern uint64_t DAT_14383f7f8;
extern uint64_t DAT_14383f700;
extern uint64_t DAT_14383f820;

// src: REASONED; Copies two static values in order.
void FUN_142ae9280() {
    DAT_14383f7f8 = DAT_14383f710;
    DAT_14383f820 = DAT_14383f700;
}
}   // namespace f4m_142ae9280

// @f4 0x142ae92a0
namespace f4m_142ae92a0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0bb70;
extern const hkClass DAT_145b0b200;
extern hkClassMember const DAT_142e02738[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbBoneWeightArray"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbBoneWeightArray()
{
    FUN_1414ff350(&DAT_145b0bb70, "hkbBoneWeightArray", &DAT_145b0b200, 0x40, 0, 0,
                  0, 0, DAT_142e02738, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae92a0

// @f4 0x142ae9310
namespace f4m_142ae9310 {
extern const char* DAT_145b0bbc0;
extern const char* DAT_145b0bbc8;
extern void* DAT_145b0bbd0;
extern void* DAT_145b0bbd8;
extern void* DAT_145b0bbe0;
extern unsigned __int64 DAT_145b0bbe8;
void* FUN_141a89fc0();
void FUN_141a89f80(void* apObject);
void FUN_141a89fb0(void* apObject);

void FUN_142ae9310()
{
	void* pType = FUN_141a89fc0();
	DAT_145b0bbc0 = "hkbBoneWeightArray";
	DAT_145b0bbc8 = "!hkbBoneWeightArray";
	DAT_145b0bbd0 = FUN_141a89f80;
	DAT_145b0bbd8 = FUN_141a89fb0;
	DAT_145b0bbe0 = pType;
	DAT_145b0bbe8 = 0x40;
}
}   // namespace f4m_142ae9310

// @f4 0x142ae9370
namespace f4m_142ae9370 {
extern uint64_t DAT_14383fb50;
extern uint64_t DAT_14383fc88;

void FUN_142ae9370()
{
    DAT_14383fc88 = DAT_14383fb50;
}
}   // namespace f4m_142ae9370

// @f4 0x142ae9380
namespace f4m_142ae9380 {
extern unsigned char DAT_142e02fa0[];
extern unsigned char DAT_142e02ff0[];
extern unsigned char DAT_14383fb60[];
extern unsigned char DAT_145b0bc10[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142ae9380()
{
    FUN_1414ff350(DAT_145b0bc10, "hkbVariableBindingSetBinding", 0, 40, 0, 0, DAT_142e02fa0, 2, DAT_14383fb60, 11, DAT_142e02ff0, 0, 0, 1);
}
}   // namespace f4m_142ae9380

// @f4 0x142ae9400
namespace f4m_142ae9400 {
extern unsigned char DAT_142e03020[];
extern unsigned char DAT_142e03040[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b0bc60[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142ae9400()
{
    FUN_1414ff350(DAT_145b0bc60, "hkbVariableBindingSet", DAT_145b06e30, 40, 0, 0, 0, 0, DAT_142e03040, 4, DAT_142e03020, 0, 0, 2);
}
}   // namespace f4m_142ae9400

// @f4 0x142ae9470
namespace f4m_142ae9470 {
extern uint64_t DAT_145b0bcd8;
extern const char* DAT_145b0bcb0;
extern void* DAT_145b0bcd0;
extern const char* DAT_145b0bcb8;
extern void (*DAT_145b0bcc0)();
extern void (*DAT_145b0bcc8)();

void* FUN_141a95da0();
void FUN_141a95d70();
void FUN_141a95d90();

// Fills a global class descriptor record.
void FUN_142ae9470()
{
    void* parent = FUN_141a95da0();
    DAT_145b0bcd8 = 0x28;
    DAT_145b0bcb0 = "hkbVariableBindingSet";
    DAT_145b0bcb8 = "!hkbVariableBindingSet";
    DAT_145b0bcc0 = FUN_141a95d70;
    DAT_145b0bcc8 = FUN_141a95d90;
    DAT_145b0bcd0 = parent;
}
}   // namespace f4m_142ae9470

// @f4 0x142ae94d0
namespace f4m_142ae94d0 {
extern unsigned char DAT_142e03340[];
extern unsigned char DAT_145b0bce0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae94d0()
{
    FUN_1414ff350(DAT_145b0bce0, "hkcdDynamicTreeCodec18", 0, 18, 0, 0, 0, 0, DAT_142e03340, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae94d0

// @f4 0x142ae9530
namespace f4m_142ae9530 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass DAT_145b0bd30;
extern const hkClassMember DAT_142e03310;

hkClass* FUN_1414ff350(hkClass* type, const char* name, const hkClass* parent,
    int objectSize, const hkClassInterface* interfaces, int interfaceCount,
    const hkClassEnum* enums, int enumCount, const hkClassMember* members,
    int memberCount, const void* defaults, const hkCustomAttributes* attributes,
    uint32_t flags, int version);

void FUN_142ae9530()
{
    FUN_1414ff350(&DAT_145b0bd30, "hkcdDynamicTreeCodec32", 0, 32,
        0, 0, 0, 0, &DAT_142e03310, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae9530

// @f4 0x142ae9590
namespace f4m_142ae9590 {
extern unsigned char DAT_142e03390[];
extern unsigned char DAT_145b0bdd0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae9590()
{
    FUN_1414ff350(DAT_145b0bdd0, "hkcdDynamicTreeCodecInt16", 0, 32, 0, 0, 0, 0, DAT_142e03390, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142ae9590

// @f4 0x142ae95f0
namespace f4m_142ae95f0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0bd80;
extern const hkClass DAT_145b0ba80;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdDynamicTreeCodecInt16IntAabb"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdDynamicTreeCodecInt16IntAabb()
{
    FUN_1414ff350(&DAT_145b0bd80, "hkcdDynamicTreeCodecInt16IntAabb", &DAT_145b0ba80, 0x10, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae95f0

// @f4 0x142ae9650
namespace f4m_142ae9650 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0be20;
extern const hkClass DAT_145b0bec0;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdDynamicTreeCodecRawUint"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdDynamicTreeCodecRawUint()
{
    FUN_1414ff350(&DAT_145b0be20, "hkcdDynamicTreeCodecRawUint", &DAT_145b0bec0, 0x30, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae9650

// @f4 0x142ae96b0
namespace f4m_142ae96b0 {
extern unsigned char DAT_145b0be70[];
extern unsigned char DAT_145b0bf10[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142ae96b0()
{
    FUN_1414ff350(DAT_145b0be70, "hkcdDynamicTreeCodecRawUlong", DAT_145b0bf10, 64, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae96b0

// @f4 0x142ae9710
namespace f4m_142ae9710 {
extern unsigned char DAT_142e034b0[];
extern unsigned char DAT_145b0bec0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae9710()
{
    FUN_1414ff350(DAT_145b0bec0, "hkcdDynamicTreeCodecRawunsignedint", 0, 48, 0, 0, 0, 0, DAT_142e034b0, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142ae9710

// @f4 0x142ae9770
namespace f4m_142ae9770 {
extern unsigned char DAT_142e03430[];
extern unsigned char DAT_145b0bf10[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae9770()
{
    FUN_1414ff350(DAT_145b0bf10, "hkcdDynamicTreeCodecRawunsignedlong", 0, 64, 0, 0, 0, 0, DAT_142e03430, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142ae9770

// @f4 0x142ae97d0
namespace f4m_142ae97d0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0bf60;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdDynamicTreeAnisotropicMetric"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdDynamicTreeAnisotropicMetric()
{
    FUN_1414ff350(&DAT_145b0bf60, "hkcdDynamicTreeAnisotropicMetric", 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae97d0

// @f4 0x142ae9830
namespace f4m_142ae9830 {
// Havok reflection descriptors.
struct hkClass;
struct hkClassEnum;
struct hkClassMember;
struct hkCustomAttributes;

extern hkClass DAT_145b0bfb0;

hkClass* FUN_1414ff350(hkClass* self, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                       const hkClass** implementedInterfaces, int numImplementedInterfaces,
                       const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                       int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                       uint32_t flags, uint32_t describedVersion);

// Dynamic initializer: builds the reflection class for hkcdDynamicTreeBalanceMetric (no parent, no members, 1 byte).
void FUN_142ae9830()
{
    FUN_1414ff350(&DAT_145b0bfb0, "hkcdDynamicTreeBalanceMetric", 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae9830

// @f4 0x142ae9890
namespace f4m_142ae9890 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0c000;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdDynamicTreeCentroidMetric"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdDynamicTreeCentroidMetric()
{
    FUN_1414ff350(&DAT_145b0c000, "hkcdDynamicTreeCentroidMetric", 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae9890

// @f4 0x142ae98f0
namespace f4m_142ae98f0 {
extern unsigned char DAT_142e03a68[];
extern unsigned char DAT_145b0c050[];
extern unsigned char DAT_145b0c0a0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae98f0()
{
    FUN_1414ff350(DAT_145b0c0a0, "hkcdStaticTreeCodec3Axis4", DAT_145b0c050, 4, 0, 0, 0, 0, DAT_142e03a68, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae98f0

// @f4 0x142ae9960
namespace f4m_142ae9960 {
extern unsigned char DAT_142e03a90[];
extern unsigned char DAT_145b0c050[];
extern unsigned char DAT_145b0c0f0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae9960()
{
    FUN_1414ff350(DAT_145b0c0f0, "hkcdStaticTreeCodec3Axis5", DAT_145b0c050, 5, 0, 0, 0, 0, DAT_142e03a90, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae9960

// @f4 0x142ae99d0
namespace f4m_142ae99d0 {
extern unsigned char DAT_142e03ae0[];
extern unsigned char DAT_145b0c050[];
extern unsigned char DAT_145b0c140[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae99d0()
{
    FUN_1414ff350(DAT_145b0c140, "hkcdStaticTreeCodec3Axis6", DAT_145b0c050, 6, 0, 0, 0, 0, DAT_142e03ae0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae99d0

// @f4 0x142ae9a40
namespace f4m_142ae9a40 {
extern unsigned char DAT_142e03a40[];
extern unsigned char DAT_145b0c050[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae9a40()
{
    FUN_1414ff350(DAT_145b0c050, "hkcdStaticTreeCodec3Axis", 0, 3, 0, 0, 0, 0, DAT_142e03a40, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae9a40

// @f4 0x142ae9aa0
namespace f4m_142ae9aa0 {
extern unsigned char DAT_142e03b30[];
extern unsigned char DAT_145b0c190[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae9aa0()
{
    FUN_1414ff350(DAT_145b0c190, "hkcdStaticTreeCodecRaw", 0, 32, 0, 0, 0, 0, DAT_142e03b30, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae9aa0

// @f4 0x142ae9b00
namespace f4m_142ae9b00 {
extern unsigned char DAT_142e03d00[];
extern unsigned char DAT_143840060[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b0c1e0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142ae9b00()
{
    FUN_1414ff350(DAT_145b0c1e0, "hkxIndexBuffer", DAT_145b06e30, 64, 0, 0, DAT_142e03d00, 1, DAT_143840060, 5, 0, 0, 0, 1);
}
}   // namespace f4m_142ae9b00

// @f4 0x142ae9b70
namespace f4m_142ae9b70 {
extern uint64_t DAT_143840050;
extern uint64_t DAT_143840070;

void FUN_142ae9b70()
{
    DAT_143840070 = DAT_143840050;
}
}   // namespace f4m_142ae9b70

// @f4 0x142ae9b80
namespace f4m_142ae9b80 {
extern const char* DAT_145b0c230;
extern const char* DAT_145b0c238;
extern void* DAT_145b0c240;
extern void* DAT_145b0c248;
extern void* DAT_145b0c250;
extern unsigned __int64 DAT_145b0c258;
void* FUN_141a97780();
void FUN_141a97750(void* apObject);
void FUN_141a97770(void* apObject);

void FUN_142ae9b80()
{
	void* pType = FUN_141a97780();
	DAT_145b0c230 = "hkxIndexBuffer";
	DAT_145b0c238 = "!hkxIndexBuffer";
	DAT_145b0c240 = FUN_141a97750;
	DAT_145b0c248 = FUN_141a97770;
	DAT_145b0c250 = pType;
	DAT_145b0c258 = 0x40;
}
}   // namespace f4m_142ae9b80

// @f4 0x142ae9be0
namespace f4m_142ae9be0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass DAT_145b0c2b0;
extern const hkClass DAT_145b06e30;
extern const hkClassMember DAT_142e03fb0;

hkClass* FUN_1414ff350(hkClass* descriptor, const char* name, const hkClass* parent,
                       int32_t objectSize, const hkClassInterface* interfaces,
                       int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
                       const hkClassMember* members, int32_t memberCount, const void* defaults,
                       const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void FUN_142ae9be0()
{
    FUN_1414ff350(&DAT_145b0c2b0, "hkxVertexBuffer", &DAT_145b06e30,
                  0x88, 0, 0, 0, 0, &DAT_142e03fb0, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142ae9be0

// @f4 0x142ae9c50
namespace f4m_142ae9c50 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* FUN_141a97980();
void FUN_141a97950();
void FUN_141a97970();

extern const char* DAT_145b0c300;
extern const char* DAT_145b0c308;
extern void (*DAT_145b0c310)();
extern void (*DAT_145b0c318)();
extern void* DAT_145b0c320;
extern uint64_t DAT_145b0c328;

void FUN_142ae9c50()
{
    void* parent = FUN_141a97980();
    DAT_145b0c328 = 0x88;
    DAT_145b0c300 = "hkxVertexBuffer";
    DAT_145b0c308 = "!hkxVertexBuffer";
    DAT_145b0c310 = FUN_141a97950;
    DAT_145b0c318 = FUN_141a97970;
    DAT_145b0c320 = parent;
}
}   // namespace f4m_142ae9c50

// @f4 0x142ae9cb0
namespace f4m_142ae9cb0 {
extern unsigned char DAT_142e03df0[];
extern unsigned char DAT_145b0c260[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142ae9cb0()
{
    FUN_1414ff350(DAT_145b0c260, "hkxVertexBufferVertexData", 0, 104, 0, 0, 0, 0, DAT_142e03df0, 11, 0, 0, 0, 2);
}
}   // namespace f4m_142ae9cb0

// @f4 0x142ae9d20
namespace f4m_142ae9d20 {
extern uint64_t DAT_143840190;
extern uint64_t DAT_143840368;
extern uint64_t DAT_143840188;
extern uint64_t DAT_1438403e0;

// src: REASONED; Copies two static values in order.
void FUN_142ae9d20() {
    DAT_143840368 = DAT_143840190;
    DAT_1438403e0 = DAT_143840188;
}
}   // namespace f4m_142ae9d20

// @f4 0x142ae9d40
namespace f4m_142ae9d40 {
extern unsigned char DAT_142e042d0[];
extern unsigned char DAT_142e043d0[];
extern unsigned char DAT_1438401a0[];
extern unsigned char DAT_145b0ba00[];
extern unsigned char DAT_145b0c3d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142ae9d40()
{
    FUN_1414ff350(DAT_145b0c3d0, "hkxMaterial", DAT_145b0ba00, 224, 0, 0, DAT_142e042d0, 4, DAT_1438401a0, 17, DAT_142e043d0, 0, 0, 5);
}
}   // namespace f4m_142ae9d40

// @f4 0x142ae9dc0
namespace f4m_142ae9dc0 {
extern const char DAT_142e04380[];
extern unsigned char DAT_145b0c380[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae9dc0()
{
    FUN_1414ff350(DAT_145b0c380, "hkxMaterialProperty", 0, 8, 0, 0, 0, 0, DAT_142e04380, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae9dc0

// @f4 0x142ae9e20
namespace f4m_142ae9e20 {
struct hkClass
{
    uint8_t classData[0x50];
};
struct hkClassMember;
struct hkClassEnum;
struct hkCustomAttributes;

extern hkClass DAT_145b0c330;
extern hkClassMember DAT_143840450;
extern const uint8_t DAT_142e04370[];

void FUN_1414ff350(hkClass* type, const char* name, const hkClass* parent, int objectSize, const hkClass** interfaces,
                   int interfaceCount, const hkClassEnum* enums, int enumCount, const hkClassMember* members,
                   int memberCount, const void* defaults, const hkCustomAttributes* attributes, uint32_t flags,
                   uint32_t version);

// Static initializer: builds the reflection class of hkxMaterialTextureStage.
void FUN_142ae9e20()
{
    FUN_1414ff350(&DAT_145b0c330, "hkxMaterialTextureStage", 0, 0x10, 0, 0, 0, 0, &DAT_143840450, 3, DAT_142e04370, 0, 0,
                  1);
}
}   // namespace f4m_142ae9e20

// @f4 0x142ae9e90
namespace f4m_142ae9e90 {
extern const void* DAT_145b0c420;
extern const void* DAT_145b0c428;
extern void (*DAT_145b0c430)();
extern void (*DAT_145b0c438)();
extern void* DAT_145b0c440;
extern unsigned __int64 DAT_145b0c448;
extern char DAT_142de0460[];
extern char DAT_142e04938[];
void* FUN_141a97cc0();
void FUN_141a97c80();
void FUN_141a97cb0();

void FUN_142ae9e90()
{
	void* pResult = FUN_141a97cc0();
	DAT_145b0c420 = DAT_142de0460;
	DAT_145b0c428 = DAT_142e04938;
	DAT_145b0c430 = FUN_141a97c80;
	DAT_145b0c438 = FUN_141a97cb0;
	DAT_145b0c440 = pResult;
	DAT_145b0c448 = 0xe0;
}
}   // namespace f4m_142ae9e90

// @f4 0x142ae9ef0
namespace f4m_142ae9ef0 {
extern uint64_t DAT_143840180;
extern uint64_t DAT_143840488;

void FUN_142ae9ef0()
{
    DAT_143840488 = DAT_143840180;
}
}   // namespace f4m_142ae9ef0

// @f4 0x142ae9f00
namespace f4m_142ae9f00 {
extern unsigned char DAT_142e04950[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b0c4a0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae9f00()
{
    FUN_1414ff350(DAT_145b0c4a0, "hkxVertexAnimation", DAT_145b06e30, 192, 0, 0, 0, 0, DAT_142e04950, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142ae9f00

// @f4 0x142ae9f70
namespace f4m_142ae9f70 {
// A Havok class registration entry (hkTypeInfo-style): names, finish/cleanup callbacks, class and size.
struct HavokClassEntry {
    const char* name;                 // 00
    const char* scopedName;           // 08
    void (*finishFunction)(void*);    // 10
    void (*cleanupFunction)(void*);   // 18
    void* classInfo;                  // 20
    uint64_t size;                    // 28
};

extern HavokClassEntry DAT_145b0c4f0;
// Returns the hkClass of hkxVertexAnimation.
void* FUN_141a989b0();
void FUN_141a98970(void* object);
void FUN_141a989a0(void* object);

// src: string "hkxVertexAnimation" - static initializer of its class entry.
void FUN_142ae9f70()
{
    void* classInfo = FUN_141a989b0();
    DAT_145b0c4f0.name = "hkxVertexAnimation";
    DAT_145b0c4f0.scopedName = "!hkxVertexAnimation";
    DAT_145b0c4f0.finishFunction = FUN_141a98970;
    DAT_145b0c4f0.cleanupFunction = FUN_141a989a0;
    DAT_145b0c4f0.classInfo = classInfo;
    DAT_145b0c4f0.size = 0xc0;
}
}   // namespace f4m_142ae9f70

// @f4 0x142ae9fd0
namespace f4m_142ae9fd0 {
extern unsigned char DAT_143840550[];
extern unsigned char DAT_145b0c450[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae9fd0()
{
    FUN_1414ff350(DAT_145b0c450, "hkxVertexAnimationUsageMap", 0, 4, 0, 0, 0, 0, DAT_143840550, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142ae9fd0
