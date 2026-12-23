// src/f4staging/f4blk_142ae0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae5000
namespace f4m_142ae5000 {
extern unsigned char DAT_142de55d0[];
extern unsigned char DAT_143839a00[];
extern unsigned char DAT_145b09170[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142ae5000()
{
    FUN_1414ff350(DAT_145b09170, "hkbVariableInfo", 0, 6, 0, 0, DAT_142de55d0, 1, DAT_143839a00, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142ae5000

// @f4 0x142ae5070
namespace f4m_142ae5070 {
extern uint64_t DAT_1438399f0;
extern uint64_t DAT_143839a38;

void FUN_142ae5070()
{
    DAT_143839a38 = DAT_1438399f0;
}
}   // namespace f4m_142ae5070

// @f4 0x142ae5080
namespace f4m_142ae5080 {
extern const unsigned char DAT_142de6090[];
extern const unsigned char DAT_142de62a0[];
extern const char DAT_142de6fa8[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b09210[];

void FUN_1414ff350(
    void *result,
    const char *className,
    const void *parentClass,
    int objectSizeInBytes,
    const void *implementedInterfaces,
    int numImplementedInterfaces,
    const void *declaredEnums,
    int numDeclaredEnums,
    const void *declaredMembers,
    int numDeclaredMembers,
    const void *defaults,
    const void *attributes,
    uint32_t flags,
    uint32_t version);

void FUN_142ae5080(void)
{
    FUN_1414ff350(
        DAT_145b09210,
        DAT_142de6fa8,
        DAT_145b06e30,
        72,
        nullptr,
        0,
        nullptr,
        0,
        DAT_142de6090,
        13,
        DAT_142de62a0,
        nullptr,
        0,
        1u);
}
}   // namespace f4m_142ae5080

// @f4 0x142ae50f0
namespace f4m_142ae50f0 {
extern unsigned char DAT_142de5b30[];
extern const char DAT_142de5d60[];
extern unsigned char DAT_145b091c0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void FUN_142ae50f0()
{
    FUN_1414ff350(DAT_145b091c0, "hkbFootIkDriverInfoLeg", 0, 80, 0, 0, 0, 0, DAT_142de5b30, 14, DAT_142de5d60, 0, 0, 1);
}
}   // namespace f4m_142ae50f0

// @f4 0x142ae5160
namespace f4m_142ae5160 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* FUN_1419b40e0();
void FUN_1419b40b0();
void FUN_1419b40d0();

extern const char* DAT_145b09260;
extern const char* DAT_145b09268;
extern void (*DAT_145b09270)();
extern void (*DAT_145b09278)();
extern void* DAT_145b09280;
extern uint64_t DAT_145b09288;

void FUN_142ae5160()
{
    void* parent = FUN_1419b40e0();
    DAT_145b09288 = 0x48;
    DAT_145b09260 = "hkbFootIkDriverInfo";
    DAT_145b09268 = "!hkbFootIkDriverInfo";
    DAT_145b09270 = FUN_1419b40b0;
    DAT_145b09278 = FUN_1419b40d0;
    DAT_145b09280 = parent;
}
}   // namespace f4m_142ae5160

// @f4 0x142ae51c0
namespace f4m_142ae51c0 {
extern unsigned char DAT_142de6fe0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b09290[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142ae51c0()
{
    FUN_1414ff350(DAT_145b09290, "hkbVariableValueSet", DAT_145b06e30, 64, 0, 0, 0, 0, DAT_142de6fe0, 3, 0, 0, 0, 1);
}
}   // namespace f4m_142ae51c0

// @f4 0x142ae5290
namespace f4m_142ae5290 {
extern unsigned char DAT_142de70c0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b09360[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142ae5290()
{
    FUN_1414ff350(DAT_145b09360, "hkbCharacterStringData", DAT_145b06e30, 224, 0, 0, 0, 0, DAT_142de70c0, 16, 0, 0, 0, 9);
}
}   // namespace f4m_142ae5290

// @f4 0x142ae5300
namespace f4m_142ae5300 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b09310;
extern hkClassMember const DAT_142de7070[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbCharacterStringDataFileNameMeshNamePair"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbCharacterStringDataFileNameMeshNamePair()
{
    FUN_1414ff350(&DAT_145b09310, "hkbCharacterStringDataFileNameMeshNamePair", 0, 0x10, 0, 0,
                  0, 0, DAT_142de7070, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae5300

// @f4 0x142ae5360
namespace f4m_142ae5360 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* FUN_1419b4540();
void FUN_1419b4510();
void FUN_1419b4530();

extern const char* DAT_145b093b0;
extern const char* DAT_145b093b8;
extern void (*DAT_145b093c0)();
extern void (*DAT_145b093c8)();
extern void* DAT_145b093d0;
extern uint64_t DAT_145b093d8;

void FUN_142ae5360()
{
    void* parent = FUN_1419b4540();
    DAT_145b093d8 = 0xe0;
    DAT_145b093b0 = "hkbCharacterStringData";
    DAT_145b093b8 = "!hkbCharacterStringData";
    DAT_145b093c0 = FUN_1419b4510;
    DAT_145b093c8 = FUN_1419b4530;
    DAT_145b093d0 = parent;
}
}   // namespace f4m_142ae5360

// @f4 0x142ae53c0
namespace f4m_142ae53c0 {
extern unsigned char DAT_142de74f0[];
extern unsigned char DAT_145b093e0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae53c0()
{
    FUN_1414ff350(DAT_145b093e0, "hkbCharacterControllerSetup", 0, 40, 0, 0, 0, 0, DAT_142de74f0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae53c0

// @f4 0x142ae5420
namespace f4m_142ae5420 {
extern unsigned char DAT_142de7560[];
extern unsigned char DAT_143839ce0[];
extern unsigned char DAT_145b09430[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae5420()
{
    FUN_1414ff350(DAT_145b09430, "hkbConstraintSetup", 0, 1, 0, 0, DAT_142de7560, 1, DAT_143839ce0, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae5420

// @f4 0x142ae5490
namespace f4m_142ae5490 {
extern uint64_t DAT_143839c90;
extern uint64_t DAT_143839cf0;

void FUN_142ae5490()
{
    DAT_143839cf0 = DAT_143839c90;
}
}   // namespace f4m_142ae5490

// @f4 0x142ae54a0
namespace f4m_142ae54a0 {
extern unsigned char DAT_142de75a8[];
extern unsigned char DAT_143839d38[];
extern unsigned char DAT_145b09480[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae54a0()
{
    FUN_1414ff350(DAT_145b09480, "hkbRagdollControllerSetup", 0, 1, 0, 0, DAT_142de75a8, 1, DAT_143839d38, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae54a0

// @f4 0x142ae5510
namespace f4m_142ae5510 {
extern uint64_t DAT_143839c98;
extern uint64_t DAT_143839d48;

void FUN_142ae5510()
{
    DAT_143839d48 = DAT_143839c98;
}
}   // namespace f4m_142ae5510

// @f4 0x142ae5520
namespace f4m_142ae5520 {
extern unsigned char DAT_142de7610[];
extern unsigned char DAT_142de7668[];
extern unsigned char DAT_143839d90[];
extern unsigned char DAT_145b094d0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void FUN_142ae5520()
{
    FUN_1414ff350(DAT_145b094d0, "hkbRigidBodySetup", 0, 32, 0, 0, DAT_142de7610, 1, DAT_143839d90, 3, DAT_142de7668, 0, 0, 0);
}
}   // namespace f4m_142ae5520

// @f4 0x142ae5590
namespace f4m_142ae5590 {
extern uint64_t DAT_143839ca0;
extern uint64_t DAT_143839dc8;

void FUN_142ae5590()
{
    DAT_143839dc8 = DAT_143839ca0;
}
}   // namespace f4m_142ae5590

// @f4 0x142ae55a0
namespace f4m_142ae55a0 {
extern unsigned char DAT_142de7698[];
extern unsigned char DAT_142de7750[];
extern unsigned char DAT_143839e60[];
extern unsigned char DAT_145b09520[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void FUN_142ae55a0()
{
    FUN_1414ff350(DAT_145b09520, "hkbShapeSetup", 0, 24, 0, 0, DAT_142de7698, 1, DAT_143839e60, 4, DAT_142de7750, 0, 0, 0);
}
}   // namespace f4m_142ae55a0

// @f4 0x142ae5610
namespace f4m_142ae5610 {
extern uint64_t DAT_143839ca8;
extern uint64_t DAT_143839ee8;

void FUN_142ae5610()
{
    DAT_143839ee8 = DAT_143839ca8;
}
}   // namespace f4m_142ae5610

// @f4 0x142ae5620
namespace f4m_142ae5620 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b095c0;
extern const hkClass DAT_145b06e30;
extern hkClassMember const DAT_14383a070[];
extern unsigned char const DAT_142de80d8[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbHandIkDriverInfo"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbHandIkDriverInfo()
{
    FUN_1414ff350(&DAT_145b095c0, "hkbHandIkDriverInfo", &DAT_145b06e30, 0x28, 0, 0,
                  0, 0, DAT_14383a070, 2, DAT_142de80d8, 0, 0, 0);
}
}   // namespace f4m_142ae5620

// @f4 0x142ae5690
namespace f4m_142ae5690 {
extern uint64_t DAT_14383e608;
extern uint64_t DAT_14383a0a8;

void FUN_142ae5690()
{
    DAT_14383a0a8 = DAT_14383e608;
}
}   // namespace f4m_142ae5690

// @f4 0x142ae56a0
namespace f4m_142ae56a0 {
extern unsigned char DAT_142de7df0[];
extern const char DAT_142de8020[];
extern unsigned char DAT_145b09570[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void FUN_142ae56a0()
{
    FUN_1414ff350(DAT_145b09570, "hkbHandIkDriverInfoHand", 0, 96, 0, 0, 0, 0, DAT_142de7df0, 14, DAT_142de8020, 0, 0, 1);
}
}   // namespace f4m_142ae56a0

// @f4 0x142ae5710
namespace f4m_142ae5710 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* FUN_1419b5890();
void FUN_1419b5860();
void FUN_1419b5880();

extern const char* DAT_145b09610;
extern const char* DAT_145b09618;
extern void (*DAT_145b09620)();
extern void (*DAT_145b09628)();
extern void* DAT_145b09630;
extern uint64_t DAT_145b09638;

void FUN_142ae5710()
{
    void* parent = FUN_1419b5890();
    DAT_145b09638 = 0x28;
    DAT_145b09610 = "hkbHandIkDriverInfo";
    DAT_145b09618 = "!hkbHandIkDriverInfo";
    DAT_145b09620 = FUN_1419b5860;
    DAT_145b09628 = FUN_1419b5880;
    DAT_145b09630 = parent;
}
}   // namespace f4m_142ae5710

// @f4 0x142ae5770
namespace f4m_142ae5770 {
// Havok type-info registration for hkbMirroredSkeletonInfo.  src: reasoned name (the
// binary has hkxSparselyAnimatedBool_Register; this fills the same kind of info record).
extern void* DAT_145b09640;
extern void* DAT_145b06e30;
extern void* DAT_142de8630;
extern void* DAT_142de86a8;

extern void* FUN_1414ff350(void* info, const char* name, void* vtable, uint32_t size,
                           uint64_t a5, uint32_t a6, uint64_t a7, uint32_t a8,
                           void* a9, uint32_t a10, void* a11, uint64_t a12,
                           uint32_t a13, uint32_t a14);

void hkbMirroredSkeletonInfo_Register()
{
    FUN_1414ff350(&DAT_145b09640, "hkbMirroredSkeletonInfo", &DAT_145b06e30, 0x40,
                  0, 0, 0, 0, &DAT_142de8630, 3, &DAT_142de86a8, 0, 0, 1);
}
}   // namespace f4m_142ae5770

// @f4 0x142ae57e0
namespace f4m_142ae57e0 {
extern const char* DAT_145b09690;
extern const char* DAT_145b09698;
extern void* DAT_145b096a0;
extern void* DAT_145b096a8;
extern void* DAT_145b096b0;
extern unsigned __int64 DAT_145b096b8;
void* FUN_1419b5dc0();
void FUN_1419b5d90(void* apObject);
void FUN_1419b5db0(void* apObject);

void FUN_142ae57e0()
{
	void* pType = FUN_1419b5dc0();
	DAT_145b09690 = "hkbMirroredSkeletonInfo";
	DAT_145b09698 = "!hkbMirroredSkeletonInfo";
	DAT_145b096a0 = FUN_1419b5d90;
	DAT_145b096a8 = FUN_1419b5db0;
	DAT_145b096b0 = pType;
	DAT_145b096b8 = 0x40;
}
}   // namespace f4m_142ae57e0

// @f4 0x142ae5840
namespace f4m_142ae5840 {
extern unsigned char DAT_142de8870[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b096d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae5840()
{
    FUN_1414ff350(DAT_145b096d0, "hknpPhysicsSystemData", DAT_145b06e30, 120, 0, 0, 0, 0, DAT_142de8870, 7, 0, 0, 0, 0);
}
}   // namespace f4m_142ae5840

// @f4 0x142ae58b0
namespace f4m_142ae58b0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* FUN_1419b5f70();
void FUN_1419b5f40();
void FUN_1419b5f60();

extern const char* DAT_145b09720;
extern const char* DAT_145b09728;
extern void (*DAT_145b09730)();
extern void (*DAT_145b09738)();
extern void* DAT_145b09740;
extern uint64_t DAT_145b09748;

void FUN_142ae58b0()
{
    void* parent = FUN_1419b5f70();
    DAT_145b09748 = 0x78;
    DAT_145b09720 = "hknpPhysicsSystemData";
    DAT_145b09728 = "!hknpPhysicsSystemData";
    DAT_145b09730 = FUN_1419b5f40;
    DAT_145b09738 = FUN_1419b5f60;
    DAT_145b09740 = parent;
}
}   // namespace f4m_142ae58b0

// @f4 0x142ae5910
namespace f4m_142ae5910 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b09750;
extern const hkClass DAT_145b06e30;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbStateListener"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbStateListener()
{
    FUN_1414ff350(&DAT_145b09750, "hkbStateListener", &DAT_145b06e30, 0x10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae5910

// @f4 0x142ae5970
namespace f4m_142ae5970 {
extern const void* DAT_145b097a0;
extern const void* DAT_145b097a8;
extern void (*DAT_145b097b0)();
extern void (*DAT_145b097b8)();
extern void* DAT_145b097c0;
extern unsigned __int64 DAT_145b097c8;
extern char DAT_142ddde68[];
extern char DAT_142de8a50[];
void* FUN_1419b6fa0();
void FUN_1419b6f70();
void FUN_1419b6f90();

void FUN_142ae5970()
{
	void* pResult = FUN_1419b6fa0();
	DAT_145b097a0 = DAT_142ddde68;
	DAT_145b097a8 = DAT_142de8a50;
	DAT_145b097b0 = FUN_1419b6f70;
	DAT_145b097b8 = FUN_1419b6f90;
	DAT_145b097c0 = pResult;
	DAT_145b097c8 = 0x10;
}
}   // namespace f4m_142ae5970

// @f4 0x142ae59d0
namespace f4m_142ae59d0 {
extern unsigned char DAT_142de8f60[];
extern unsigned char DAT_14383a280[];
extern unsigned char DAT_145b097d0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae59d0()
{
    FUN_1414ff350(DAT_145b097d0, "hkbRoleAttribute", 0, 4, 0, 0, DAT_142de8f60, 2, DAT_14383a280, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae59d0

// @f4 0x142ae5a40
namespace f4m_142ae5a40 {
extern uint64_t DAT_14383a270;
extern uint64_t DAT_14383a290;
extern uint64_t DAT_14383a278;
extern uint64_t DAT_14383a2b8;

// src: REASONED; Copies two static values in order.
void FUN_142ae5a40() {
    DAT_14383a290 = DAT_14383a270;
    DAT_14383a2b8 = DAT_14383a278;
}
}   // namespace f4m_142ae5a40

// @f4 0x142ae5a60
namespace f4m_142ae5a60 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b09820;
extern hkClassMember const DAT_142de94f0[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbBlenderGeneratorChildInternalState"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbBlenderGeneratorChildInternalState()
{
    FUN_1414ff350(&DAT_145b09820, "hkbBlenderGeneratorChildInternalState", 0, 2, 0, 0,
                  0, 0, DAT_142de94f0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae5a60

// @f4 0x142ae5ac0
namespace f4m_142ae5ac0 {
extern unsigned char DAT_142de91b0[];
extern unsigned char DAT_142de94b0[];
extern unsigned char DAT_142de9670[];
extern unsigned char DAT_145b077a0[];
extern unsigned char DAT_145b09870[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142ae5ac0()
{
    FUN_1414ff350(DAT_145b09870, "hkbBlenderGenerator", DAT_145b077a0, 224, 0, 0, DAT_142de94b0, 1, DAT_142de91b0, 16, DAT_142de9670, 0, 0, 1);
}
}   // namespace f4m_142ae5ac0

// @f4 0x142ae5b40
namespace f4m_142ae5b40 {
extern const char* DAT_145b098c0;
extern const char* DAT_145b098c8;
extern void* DAT_145b098d0;
extern void* DAT_145b098d8;
extern void* DAT_145b098e0;
extern unsigned __int64 DAT_145b098e8;
void* FUN_1419bdac0();
void FUN_1419bda90(void* apObject);
void FUN_1419bdab0(void* apObject);

void FUN_142ae5b40()
{
	void* pType = FUN_1419bdac0();
	DAT_145b098c0 = "hkbBlenderGenerator";
	DAT_145b098c8 = "!hkbBlenderGenerator";
	DAT_145b098d0 = FUN_1419bda90;
	DAT_145b098d8 = FUN_1419bdab0;
	DAT_145b098e0 = pType;
	DAT_145b098e8 = 0xe0;
}
}   // namespace f4m_142ae5b40

// @f4 0x142ae5ba0
namespace f4m_142ae5ba0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b098f0;
extern const hkClass DAT_145b06e30;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkLocalFrame"); named like the bound hkClassInit_ siblings
void hkClassInit_hkLocalFrame()
{
    FUN_1414ff350(&DAT_145b098f0, "hkLocalFrame", &DAT_145b06e30, 0x10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae5ba0

// @f4 0x142ae5c00
namespace f4m_142ae5c00 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b09940;
extern const hkClass DAT_145b06e30;
extern hkClassMember const DAT_142de9988[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkLocalFrameGroup"); named like the bound hkClassInit_ siblings
void hkClassInit_hkLocalFrameGroup()
{
    FUN_1414ff350(&DAT_145b09940, "hkLocalFrameGroup", &DAT_145b06e30, 0x18, 0, 0,
                  0, 0, DAT_142de9988, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae5c00

// @f4 0x142ae5c70
namespace f4m_142ae5c70 {
void FUN_1419becd0(void* object);
void FUN_1419bed00(void* object);
void* FUN_1419bed10();

struct TypeInfo_142ae5c70
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142ae5c70 DAT_145b09990;

// Registers the Havok type info for hkLocalFrameGroup (src: STRING "hkLocalFrameGroup").
void FUN_142ae5c70()
{
    void* classInfo = FUN_1419bed10();
    DAT_145b09990.name = "hkLocalFrameGroup";
    DAT_145b09990.scopedName = "!hkLocalFrameGroup";
    DAT_145b09990.finishLoaded = FUN_1419becd0;
    DAT_145b09990.cleanupLoaded = FUN_1419bed00;
    DAT_145b09990.classInfo = classInfo;
    DAT_145b09990.size = 0x18;
}
}   // namespace f4m_142ae5c70

// @f4 0x142ae5cd0
namespace f4m_142ae5cd0 {
extern unsigned char DAT_142de98c0[];
extern unsigned char DAT_145b098f0[];
extern unsigned char DAT_145b099c0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142ae5cd0()
{
    FUN_1414ff350(DAT_145b099c0, "hkSimpleLocalFrame", DAT_145b098f0, 128, 0, 0, 0, 0, DAT_142de98c0, 5, 0, 0, 0, 1);
}
}   // namespace f4m_142ae5cd0

// @f4 0x142ae5d40
namespace f4m_142ae5d40 {
uint64_t FUN_1419bed80(uint64_t, uint64_t, uint64_t, uint64_t);

extern unsigned char DAT_142ddcbd8[];
extern uint64_t DAT_145b09a38;
extern uint64_t DAT_145b09a10;
extern unsigned char DAT_142de9a78[];
extern uint64_t DAT_145b09a30;
extern uint64_t DAT_145b09a18;
extern unsigned char DAT_1419bed40[];
extern uint64_t DAT_145b09a20;
extern unsigned char DAT_1419bed70[];
extern uint64_t DAT_145b09a28;

uint64_t FUN_142ae5d40(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = FUN_1419bed80(arg1, arg2, arg3, arg4);
    DAT_145b09a38 = 0x80;
    DAT_145b09a10 = reinterpret_cast<uintptr_t>(DAT_142ddcbd8);
    DAT_145b09a30 = value1;
    DAT_145b09a18 = reinterpret_cast<uintptr_t>(DAT_142de9a78);
    DAT_145b09a20 = reinterpret_cast<uintptr_t>(DAT_1419bed40);
    DAT_145b09a28 = reinterpret_cast<uintptr_t>(DAT_1419bed70);
    return value1;
}
}   // namespace f4m_142ae5d40

// @f4 0x142ae5da0
namespace f4m_142ae5da0 {
extern unsigned char DAT_142dea8e0[];
extern unsigned char DAT_142deac50[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b09a40[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142ae5da0()
{
    FUN_1414ff350(DAT_145b09a40, "hknpCharacterProxyCinfo", DAT_145b06e30, 176, 0, 0, 0, 0, DAT_142dea8e0, 22, DAT_142deac50, 0, 0, 1);
}
}   // namespace f4m_142ae5da0

// @f4 0x142ae5e10
namespace f4m_142ae5e10 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* FUN_1419c81a0();
extern unsigned char DAT_1419c8170[];
extern unsigned char DAT_1419c8190[];

extern const char* DAT_145b09a90;
extern const char* DAT_145b09a98;
extern void* DAT_145b09aa0;
extern void* DAT_145b09aa8;
extern void* DAT_145b09ab0;
extern uint64_t DAT_145b09ab8;

void FUN_142ae5e10()
{
    void* parent = FUN_1419c81a0();
    DAT_145b09ab8 = 0xb0;
    DAT_145b09a90 = "hknpCharacterProxyCinfo";
    DAT_145b09a98 = "!hknpCharacterProxyCinfo";
    DAT_145b09aa0 = DAT_1419c8170;
    DAT_145b09aa8 = DAT_1419c8190;
    DAT_145b09ab0 = parent;
}
}   // namespace f4m_142ae5e10

// @f4 0x142ae5e70
namespace f4m_142ae5e70 {
extern unsigned char DAT_142dec280[];
extern unsigned char DAT_142dec550[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b09ac0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142ae5e70()
{
    FUN_1414ff350(DAT_145b09ac0, "hknpCharacterRigidBodyCinfo", DAT_145b06e30, 160, 0, 0, 0, 0, DAT_142dec280, 18, DAT_142dec550, 0, 0, 2);
}
}   // namespace f4m_142ae5e70

// @f4 0x142ae5ee0
namespace f4m_142ae5ee0 {
extern const char* DAT_145b09b10;
extern const char* DAT_145b09b18;
extern void* DAT_145b09b20;
extern void* DAT_145b09b28;
extern void* DAT_145b09b30;
extern unsigned __int64 DAT_145b09b38;
void* FUN_1419c8230();
void FUN_1419c8200(void* apObject);
void FUN_1419c8220(void* apObject);

void FUN_142ae5ee0()
{
	void* pType = FUN_1419c8230();
	DAT_145b09b10 = "hknpCharacterRigidBodyCinfo";
	DAT_145b09b18 = "!hknpCharacterRigidBodyCinfo";
	DAT_145b09b20 = FUN_1419c8200;
	DAT_145b09b28 = FUN_1419c8220;
	DAT_145b09b30 = pType;
	DAT_145b09b38 = 0xa0;
}
}   // namespace f4m_142ae5ee0

// @f4 0x142ae5f40
namespace f4m_142ae5f40 {
extern unsigned char DAT_142decd90[];
extern unsigned char DAT_145b09b40[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae5f40()
{
    FUN_1414ff350(DAT_145b09b40, "hkbGeneratorPartitionInfo", 0, 40, 0, 0, 0, 0, DAT_142decd90, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142ae5f40

// @f4 0x142ae5fa0
namespace f4m_142ae5fa0 {
extern unsigned char DAT_142ded5e0[];
extern unsigned char DAT_142ded6b0[];
extern unsigned char DAT_145b09b90[];
extern unsigned char DAT_145b0b200[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142ae5fa0()
{
    FUN_1414ff350(DAT_145b09b90, "hkbNode", DAT_145b0b200, 80, 0, 0, DAT_142ded5e0, 3, DAT_142ded6b0, 6, 0, 0, 0, 1);
}
}   // namespace f4m_142ae5fa0
