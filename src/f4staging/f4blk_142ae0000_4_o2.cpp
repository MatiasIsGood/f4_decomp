// src/f4staging/f4blk_142ae0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae4020
namespace f4m_142ae4020 {
extern unsigned char DAT_142de2cf0[];
extern unsigned char DAT_143838e10[];
extern unsigned char DAT_145b086a0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae4020()
{
    FUN_1414ff350(DAT_145b086a0, "hkGizmoAttribute", 0, 24, 0, 0, DAT_142de2cf0, 1, DAT_143838e10, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142ae4020

// @f4 0x142ae4090
namespace f4m_142ae4090 {
extern uint64_t DAT_143838cd8;
extern uint64_t DAT_143838e70;

void FUN_142ae4090()
{
    DAT_143838e70 = DAT_143838cd8;
}
}   // namespace f4m_142ae4090

// @f4 0x142ae40a0
namespace f4m_142ae40a0 {
extern unsigned char DAT_142de2d18[];
extern unsigned char DAT_143838de8[];
extern unsigned char DAT_145b086f0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae40a0()
{
    FUN_1414ff350(DAT_145b086f0, "hkLinkAttribute", 0, 1, 0, 0, DAT_142de2d18, 1, DAT_143838de8, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae40a0

// @f4 0x142ae4110
namespace f4m_142ae4110 {
extern uint64_t DAT_143838ce0;
extern uint64_t DAT_143838df8;

void FUN_142ae4110()
{
    DAT_143838df8 = DAT_143838ce0;
}
}   // namespace f4m_142ae4110

// @f4 0x142ae4120
namespace f4m_142ae4120 {
extern unsigned char DAT_142de2dc0[];
extern unsigned char DAT_143838ee8[];
extern unsigned char DAT_145b08740[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae4120()
{
    FUN_1414ff350(DAT_145b08740, "hkModelerNodeTypeAttribute", 0, 1, 0, 0, DAT_142de2dc0, 1, DAT_143838ee8, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae4120

// @f4 0x142ae4190
namespace f4m_142ae4190 {
extern uint64_t DAT_143838ce8;
extern uint64_t DAT_143838ef8;

void FUN_142ae4190()
{
    DAT_143838ef8 = DAT_143838ce8;
}
}   // namespace f4m_142ae4190

// @f4 0x142ae41a0
namespace f4m_142ae41a0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b08790;
extern hkClassMember const DAT_142de2de8[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkPostFinishAttribute"); named like the bound hkClassInit_ siblings
void hkClassInit_hkPostFinishAttribute()
{
    FUN_1414ff350(&DAT_145b08790, "hkPostFinishAttribute", 0, 8, 0, 0, 0, 0, DAT_142de2de8, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae41a0

// @f4 0x142ae4200
namespace f4m_142ae4200 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_142de2e10[];
extern unsigned char DAT_145b087e0[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142ae4200()
{
    FUN_1414ff350(DAT_145b087e0, "hkRangeInt32Attribute", 0, 16,
                  0, 0, 0, 0, DAT_142de2e10, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142ae4200

// @f4 0x142ae4260
namespace f4m_142ae4260 {
extern "C" {
extern unsigned char DAT_145b08830[];
extern unsigned char DAT_142de2eb0[];
void *FUN_1414ff350(void *dst, const char *name, void *p3, int n4,
                    void *p5, int n6, void *p7, int n8, void *p9, int n10,
                    void *p11, void *p12, int n13, int n14);
}

void *FUN_142ae4260()
{
    return FUN_1414ff350(DAT_145b08830, "hkRangeRealAttribute", 0, 16,
                         0, 0, 0, 0, DAT_142de2eb0, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142ae4260

// @f4 0x142ae42c0
namespace f4m_142ae42c0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_145b08880[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142ae42c0()
{
    FUN_1414ff350(DAT_145b08880, "hkScriptableAttribute", 0, 1,
                  0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae42c0

// @f4 0x142ae4320
namespace f4m_142ae4320 {
extern unsigned char DAT_142de2fb0[];
extern unsigned char DAT_143839000[];
extern unsigned char DAT_145b088d0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae4320()
{
    FUN_1414ff350(DAT_145b088d0, "hkSemanticsAttribute", 0, 1, 0, 0, DAT_142de2fb0, 1, DAT_143839000, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae4320

// @f4 0x142ae4390
namespace f4m_142ae4390 {
extern uint64_t DAT_143838cf0;
extern uint64_t DAT_143839010;

void FUN_142ae4390()
{
    DAT_143839010 = DAT_143838cf0;
}
}   // namespace f4m_142ae4390

// @f4 0x142ae43a0
namespace f4m_142ae43a0 {
extern const char DAT_142de2fd8[];
extern unsigned char DAT_143839060[];
extern unsigned char DAT_145b08920[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, const char*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142ae43a0()
{
    FUN_1414ff350(DAT_145b08920, "hkUiAttribute", 0, 40, 0, 0, DAT_142de2fd8, 1, DAT_143839060, 9, 0, 0, 0, 4);
}
}   // namespace f4m_142ae43a0

// @f4 0x142ae4410
namespace f4m_142ae4410 {
extern uint64_t DAT_143838cf8;
extern uint64_t DAT_1438390c0;

void FUN_142ae4410()
{
    DAT_1438390c0 = DAT_143838cf8;
}
}   // namespace f4m_142ae4410

// @f4 0x142ae4420
namespace f4m_142ae4420 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_142de3650[];
extern unsigned char DAT_145b07190[];
extern unsigned char DAT_145b08970[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142ae4420()
{
    FUN_1414ff350(DAT_145b08970, "hknpCompoundShapeInternalsKeyMask", DAT_145b07190, 48,
                  0, 0, 0, 0, DAT_142de3650, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142ae4420

// @f4 0x142ae4490
namespace f4m_142ae4490 {
extern const char* DAT_145b089c0;
extern const char* DAT_145b089c8;
extern void* DAT_145b089d0;
extern void* DAT_145b089d8;
extern void* DAT_145b089e0;
extern unsigned __int64 DAT_145b089e8;
void* FUN_141996b90();
void FUN_141996b60(void* apObject);
void FUN_141996b80(void* apObject);

void FUN_142ae4490()
{
	void* pType = FUN_141996b90();
	DAT_145b089c0 = "hknpCompoundShapeInternalsKeyMask";
	DAT_145b089c8 = "!hknpCompoundShapeInternalsKeyMask";
	DAT_145b089d0 = FUN_141996b60;
	DAT_145b089d8 = FUN_141996b80;
	DAT_145b089e0 = pType;
	DAT_145b089e8 = 0x30;
}
}   // namespace f4m_142ae4490

// @f4 0x142ae44f0
namespace f4m_142ae44f0 {
extern unsigned char DAT_142de3500[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b089f0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae44f0()
{
    FUN_1414ff350(DAT_145b089f0, "hknpDynamicCompoundShapeData", DAT_145b06e30, 56, 0, 0, 0, 0, DAT_142de3500, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae44f0

// @f4 0x142ae4560
namespace f4m_142ae4560 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* FUN_141996bd0();
void FUN_141996ba0();
void FUN_141996bc0();

extern const char* DAT_145b08a40;
extern const char* DAT_145b08a48;
extern void (*DAT_145b08a50)();
extern void (*DAT_145b08a58)();
extern void* DAT_145b08a60;
extern uint64_t DAT_145b08a68;

void FUN_142ae4560()
{
    void* parent = FUN_141996bd0();
    DAT_145b08a68 = 0x38;
    DAT_145b08a40 = "hknpDynamicCompoundShapeData";
    DAT_145b08a48 = "!hknpDynamicCompoundShapeData";
    DAT_145b08a50 = FUN_141996ba0;
    DAT_145b08a58 = FUN_141996bc0;
    DAT_145b08a60 = parent;
}
}   // namespace f4m_142ae4560

// @f4 0x142ae45c0
namespace f4m_142ae45c0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_145b08a70[];
extern unsigned char DAT_145b0a6d0[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142ae45c0()
{
    FUN_1414ff350(DAT_145b08a70, "hknpDynamicCompoundShapeTree", DAT_145b0a6d0, 0x28,
                  0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae45c0

// @f4 0x142ae4620
namespace f4m_142ae4620 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_142de3528[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b08ac0[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142ae4620()
{
    FUN_1414ff350(DAT_145b08ac0, "hknpStaticCompoundShapeData", DAT_145b06e30, 64,
                  0, 0, 0, 0, DAT_142de3528, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae4620

// @f4 0x142ae4690
namespace f4m_142ae4690 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* FUN_141996c90();
extern unsigned char DAT_141996c60[];
extern unsigned char DAT_141996c80[];
extern const char* DAT_145b08b10;
extern const char* DAT_145b08b18;
extern void* DAT_145b08b20;
extern void* DAT_145b08b28;
extern void* DAT_145b08b30;
extern uint64_t DAT_145b08b38;

void FUN_142ae4690()
{
    void* parent = FUN_141996c90();
    DAT_145b08b38 = 0x40;
    DAT_145b08b10 = "hknpStaticCompoundShapeData";
    DAT_145b08b18 = "!hknpStaticCompoundShapeData";
    DAT_145b08b20 = DAT_141996c60;
    DAT_145b08b28 = DAT_141996c80;
    DAT_145b08b30 = parent;
}
}   // namespace f4m_142ae4690

// @f4 0x142ae46f0
namespace f4m_142ae46f0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_145b0aa40[];
extern unsigned char DAT_145b08b40[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142ae46f0()
{
    FUN_1414ff350(DAT_145b08b40, "hknpStaticCompoundShapeTree", DAT_145b0aa40, 0x30,
                  0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae46f0

// @f4 0x142ae4750
namespace f4m_142ae4750 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b08ba0;
extern const hkClass DAT_145b0abe0;
extern hkClassMember const DAT_142de47c0[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbExpressionCondition"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbExpressionCondition()
{
    FUN_1414ff350(&DAT_145b08ba0, "hkbExpressionCondition", &DAT_145b0abe0, 0x20, 0, 0,
                  0, 0, DAT_142de47c0, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142ae4750

// @f4 0x142ae47c0
namespace f4m_142ae47c0 {
struct TypeInfo_142ae47c0
{
    const char* name;           // 0xbf0
    const char* nameInverted;   // 0xbf8
    void* construct;            // 0xc00
    void* destruct;             // 0xc08
    void* parent;               // 0xc10
    size_t size;                // 0xc18
};

extern TypeInfo_142ae47c0 DAT_145b08bf0;

void* FUN_1419b33c0();
void DAT_1419b3380();
void DAT_1419b33b0();

void FUN_142ae47c0()
{
    void* parent = FUN_1419b33c0();
    DAT_145b08bf0.name = "hkbExpressionCondition";
    DAT_145b08bf0.nameInverted = "!hkbExpressionCondition";
    DAT_145b08bf0.construct = (void*)DAT_1419b3380;
    DAT_145b08bf0.destruct = (void*)DAT_1419b33b0;
    DAT_145b08bf0.parent = parent;
    DAT_145b08bf0.size = 0x20;
}
}   // namespace f4m_142ae47c0

// @f4 0x142ae4820
namespace f4m_142ae4820 {
extern unsigned char DAT_142de4860[];
extern unsigned char DAT_143839500[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b08c20[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae4820()
{
    FUN_1414ff350(DAT_145b08c20, "hkbAssetBundle", DAT_145b06e30, 48, 0, 0, DAT_142de4860, 1, DAT_143839500, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142ae4820

// @f4 0x142ae4890
namespace f4m_142ae4890 {
extern uint64_t DAT_1438394f0;
extern uint64_t DAT_143839560;

void FUN_142ae4890()
{
    DAT_143839560 = DAT_1438394f0;
}
}   // namespace f4m_142ae4890

// @f4 0x142ae48a0
namespace f4m_142ae48a0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b08ca0;
extern hkClassMember const DAT_142de4890[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbAssetBundleStringData"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbAssetBundleStringData()
{
    FUN_1414ff350(&DAT_145b08ca0, "hkbAssetBundleStringData", 0, 0x18, 0, 0, 0, 0, DAT_142de4890, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae48a0

// @f4 0x142ae4900
namespace f4m_142ae4900 {
extern const char* DAT_145b08c70;
extern const char* DAT_145b08c78;
extern void* DAT_145b08c80;
extern void* DAT_145b08c88;
extern void* DAT_145b08c90;
extern unsigned __int64 DAT_145b08c98;
void* FUN_1419b34b0();
void FUN_1419b3470(void* apObject);
void FUN_1419b34a0(void* apObject);

void FUN_142ae4900()
{
	void* pType = FUN_1419b34b0();
	DAT_145b08c70 = "hkbAssetBundle";
	DAT_145b08c78 = "!hkbAssetBundle";
	DAT_145b08c80 = FUN_1419b3470;
	DAT_145b08c88 = FUN_1419b34a0;
	DAT_145b08c90 = pType;
	DAT_145b08c98 = 0x30;
}
}   // namespace f4m_142ae4900

// @f4 0x142ae4960
namespace f4m_142ae4960 {
extern uint64_t DAT_1438395d0;
extern uint64_t DAT_1438395f0;

void FUN_142ae4960()
{
    DAT_1438395f0 = DAT_1438395d0;
}
}   // namespace f4m_142ae4960

// @f4 0x142ae4970
namespace f4m_142ae4970 {
extern unsigned char DAT_142de4a30[];
extern unsigned char DAT_1438395e0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b08cf0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142ae4970()
{
    FUN_1414ff350(DAT_145b08cf0, "hkaAnimation", DAT_145b06e30, 56, 0, 0, DAT_142de4a30, 1, DAT_1438395e0, 6, 0, 0, 0, 3);
}
}   // namespace f4m_142ae4970

// @f4 0x142ae49e0
namespace f4m_142ae49e0 {
extern unsigned char DAT_142de4b50[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b08d40[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142ae49e0()
{
    FUN_1414ff350(DAT_145b08d40, "hkaBoneAttachment", DAT_145b06e30, 128, 0, 0, 0, 0, DAT_142de4b50, 5, 0, 0, 0, 2);
}
}   // namespace f4m_142ae49e0

// @f4 0x142ae4a50
namespace f4m_142ae4a50 {
struct HavokTypeInfo
{
    const char* name;
    const char* scopedName;
    void (*finish)(void* object, int finishing);
    void (*cleanup)(void* object);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo DAT_145b08d90;
void FUN_1419b3890(void* object, int finishing);
void DAT_1419b38e0(void* object);
const void* FUN_1419b38f0();

void FUN_142ae4a50()
{
    const void* vtable = FUN_1419b38f0();
    DAT_145b08d90.name = "hkaBoneAttachment";
    DAT_145b08d90.scopedName = "!hkaBoneAttachment";
    DAT_145b08d90.finish = FUN_1419b3890;
    DAT_145b08d90.cleanup = DAT_1419b38e0;
    DAT_145b08d90.vtable = vtable;
    DAT_145b08d90.objectSize = 0x80;
}
}   // namespace f4m_142ae4a50

// @f4 0x142ae4ab0
namespace f4m_142ae4ab0 {
extern unsigned char DAT_142de4c60[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b08e10[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142ae4ab0()
{
    FUN_1414ff350(DAT_145b08e10, "hkaMeshBinding", DAT_145b06e30, 80, 0, 0, 0, 0, DAT_142de4c60, 6, 0, 0, 0, 3);
}
}   // namespace f4m_142ae4ab0

// @f4 0x142ae4b20
namespace f4m_142ae4b20 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b08dc0;
extern hkClassMember const DAT_142de4c30[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkaMeshBindingMapping"); named like the bound hkClassInit_ siblings
void hkClassInit_hkaMeshBindingMapping()
{
    FUN_1414ff350(&DAT_145b08dc0, "hkaMeshBindingMapping", 0, 0x10, 0, 0, 0, 0, DAT_142de4c30, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae4b20

// @f4 0x142ae4b80
namespace f4m_142ae4b80 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* FUN_1419b3a50();
void FUN_1419b3a20();
void FUN_1419b3a40();

extern const char* DAT_145b08e60;
extern const char* DAT_145b08e68;
extern void (*DAT_145b08e70)();
extern void (*DAT_145b08e78)();
extern void* DAT_145b08e80;
extern uint64_t DAT_145b08e88;

void FUN_142ae4b80()
{
    void* parent = FUN_1419b3a50();
    DAT_145b08e88 = 0x50;
    DAT_145b08e60 = "hkaMeshBinding";
    DAT_145b08e68 = "!hkaMeshBinding";
    DAT_145b08e70 = FUN_1419b3a20;
    DAT_145b08e78 = FUN_1419b3a40;
    DAT_145b08e80 = parent;
}
}   // namespace f4m_142ae4b80

// @f4 0x142ae4be0
namespace f4m_142ae4be0 {
extern unsigned char DAT_142de4e50[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b08f30[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142ae4be0()
{
    FUN_1414ff350(DAT_145b08f30, "hkaSkeleton", DAT_145b06e30, 136, 0, 0, 0, 0, DAT_142de4e50, 8, 0, 0, 0, 5);
}
}   // namespace f4m_142ae4be0

// @f4 0x142ae4c50
namespace f4m_142ae4c50 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b08e90;
extern hkClassMember const DAT_142de4d80[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkaSkeletonLocalFrameOnBone"); named like the bound hkClassInit_ siblings
void hkClassInit_hkaSkeletonLocalFrameOnBone()
{
    FUN_1414ff350(&DAT_145b08e90, "hkaSkeletonLocalFrameOnBone", 0, 0x10, 0, 0, 0, 0, DAT_142de4d80, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae4c50

// @f4 0x142ae4cb0
namespace f4m_142ae4cb0 {
extern unsigned char DAT_142de4dd0[];
extern unsigned char DAT_145b08ee0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142ae4cb0()
{
    FUN_1414ff350(DAT_145b08ee0, "hkaSkeletonPartition", 0, 16, 0, 0, 0, 0, DAT_142de4dd0, 3, 0, 0, 0, 1);
}
}   // namespace f4m_142ae4cb0

// @f4 0x142ae4d20
namespace f4m_142ae4d20 {
extern const char* DAT_145b08f80;
extern const char* DAT_145b08f88;
extern void* DAT_145b08f90;
extern void* DAT_145b08f98;
extern void* DAT_145b08fa0;
extern unsigned __int64 DAT_145b08fa8;
void* FUN_1419b3ce0();
void FUN_1419b3ca0(void* apObject);
void FUN_1419b3cd0(void* apObject);

void FUN_142ae4d20()
{
	void* pType = FUN_1419b3ce0();
	DAT_145b08f80 = "hkaSkeleton";
	DAT_145b08f88 = "!hkaSkeleton";
	DAT_145b08f90 = FUN_1419b3ca0;
	DAT_145b08f98 = FUN_1419b3cd0;
	DAT_145b08fa0 = pType;
	DAT_145b08fa8 = 0x88;
}
}   // namespace f4m_142ae4d20

// @f4 0x142ae4d80
namespace f4m_142ae4d80 {
extern unsigned char DAT_142de5180[];
extern unsigned char DAT_145b09000[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae4d80()
{
    FUN_1414ff350(DAT_145b09000, "hkaSkeletonMapperDataChainMapping", 0, 112, 0, 0, 0, 0, DAT_142de5180, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142ae4d80

// @f4 0x142ae4de0
namespace f4m_142ae4de0 {
extern unsigned char DAT_142de5080[];
extern unsigned char DAT_142de50d0[];
extern unsigned char DAT_143839800[];
extern unsigned char DAT_145b090a0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142ae4de0()
{
    FUN_1414ff350(DAT_145b090a0, "hkaSkeletonMapperData", 0, 176, 0, 0, DAT_142de50d0, 1, DAT_143839800, 11, DAT_142de5080, 0, 0, 2);
}
}   // namespace f4m_142ae4de0

// @f4 0x142ae4e60
namespace f4m_142ae4e60 {
extern uint64_t DAT_143839760;
extern uint64_t DAT_1438399a0;

void FUN_142ae4e60()
{
    DAT_1438399a0 = DAT_143839760;
}
}   // namespace f4m_142ae4e60

// @f4 0x142ae4e70
namespace f4m_142ae4e70 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_142de5270[];
extern unsigned char DAT_145b09050[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142ae4e70()
{
    FUN_1414ff350(DAT_145b09050, "hkaSkeletonMapperDataPartitionMappingRange", 0, 8,
                  0, 0, 0, 0, DAT_142de5270, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae4e70

// @f4 0x142ae4ed0
namespace f4m_142ae4ed0 {
extern unsigned char DAT_142de5100[];
extern unsigned char DAT_145b08fb0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae4ed0()
{
    FUN_1414ff350(DAT_145b08fb0, "hkaSkeletonMapperDataSimpleMapping", 0, 64, 0, 0, 0, 0, DAT_142de5100, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142ae4ed0

// @f4 0x142ae4f30
namespace f4m_142ae4f30 {
extern unsigned char DAT_142de53f0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b090f0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142ae4f30()
{
    FUN_1414ff350(DAT_145b090f0, "hkbBehaviorGraphData", DAT_145b06e30, 112, 0, 0, 0, 0, DAT_142de53f0, 7, 0, 0, 0, 3);
}
}   // namespace f4m_142ae4f30

// @f4 0x142ae4fa0
namespace f4m_142ae4fa0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* FUN_1419b3fd0();
extern unsigned char DAT_1419b3fa0[];
extern unsigned char DAT_1419b3fc0[];
extern const char* DAT_145b09140;
extern const char* DAT_145b09148;
extern void* DAT_145b09150;
extern void* DAT_145b09158;
extern void* DAT_145b09160;
extern uint64_t DAT_145b09168;

void FUN_142ae4fa0()
{
    void* parent = FUN_1419b3fd0();
    DAT_145b09168 = 0x70;
    DAT_145b09140 = "hkbBehaviorGraphData";
    DAT_145b09148 = "!hkbBehaviorGraphData";
    DAT_145b09150 = DAT_1419b3fa0;
    DAT_145b09158 = DAT_1419b3fc0;
    DAT_145b09160 = parent;
}
}   // namespace f4m_142ae4fa0
