// src/f4staging/f4blk_142b00000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b0a050
namespace f4m_142b0a050 {
extern unsigned char DAT_142e821e0[];
extern unsigned char DAT_146570410[];
extern unsigned char DAT_1465703c0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0a050()
{
    FUN_1414ff350(DAT_146570410, "hkpOverwritePivotConstraintAtom", DAT_1465703c0, 16, 0, 0, 0, 0, DAT_142e821e0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0a050

// @f4 0x142b0a0c0
namespace f4m_142b0a0c0 {
class hkClass;
class hkClassMember;

extern hkClass DAT_146570000;                 // hkpPulleyConstraintAtom's class
extern hkClass DAT_1465703c0;                 // its parent class
extern const hkClassMember DAT_142e82280[];   // its declared members
// hkClass constructor
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces, const void* declaredEnums,
                   int numDeclaredEnums, const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const void* attributes, uint32_t flags, uint32_t describedVersion);

// src: STRING "hkpPulleyConstraintAtom" (dynamic initializer of the class's reflection data)
void InitHkpPulleyConstraintAtomClass()
{
    FUN_1414ff350(&DAT_146570000, "hkpPulleyConstraintAtom", &DAT_1465703c0, 0x40, nullptr, 0, nullptr, 0,
                  DAT_142e82280, 4, nullptr, nullptr, 0, 0);
}
}   // namespace f4m_142b0a0c0

// @f4 0x142b0a130
namespace f4m_142b0a130 {
extern unsigned char DAT_142e82320[];
extern unsigned char DAT_146570500[];
extern unsigned char DAT_1465703c0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0a130()
{
    FUN_1414ff350(DAT_146570500, "hkpRackAndPinionConstraintAtom", DAT_1465703c0, 16, 0, 0, 0, 0, DAT_142e82320, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142b0a130

// @f4 0x142b0a1a0
namespace f4m_142b0a1a0 {
struct hkClass;
struct hkClassEnum;
struct hkClassMember;
struct hkClassInterface;
struct hkCustomAttributes;

extern hkClass DAT_146570370;
extern const hkClass DAT_1465703c0;
extern const hkClassMember DAT_142e824c0[];

hkClass* FUN_1414ff350(hkClass* type, const char* name, const hkClass* parent,
                       int32_t objectSize, const hkClassInterface* interfaces, int32_t interfaceCount,
                       const hkClassEnum* enumerations, int32_t enumCount,
                       const hkClassMember* members, int32_t memberCount,
                       const void* defaults, const hkCustomAttributes* attributes,
                       uint32_t flags, int32_t version);

void FUN_142b0a1a0()
{
    FUN_1414ff350(&DAT_146570370, "hkpRagdollMotorConstraintAtom", &DAT_1465703c0,
                  96, 0, 0, 0, 0, DAT_142e824c0, 5, 0, 0, 0, 1);
}
}   // namespace f4m_142b0a1a0

// @f4 0x142b0a210
namespace f4m_142b0a210 {
extern unsigned char DAT_142e82660[];
extern unsigned char DAT_1465703c0[];
extern unsigned char DAT_14656fd80[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0a210()
{
    FUN_1414ff350(DAT_14656fd80, "hkpSetLocalRotationsConstraintAtom", DAT_1465703c0, 112, 0, 0, 0, 0, DAT_142e82660, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0a210

// @f4 0x142b0a280
namespace f4m_142b0a280 {
extern unsigned char DAT_142e82780[];
extern unsigned char DAT_146570140[];
extern unsigned char DAT_1465703c0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0a280()
{
    FUN_1414ff350(DAT_146570140, "hkpSetLocalTransformsConstraintAtom", DAT_1465703c0, 144, 0, 0, 0, 0, DAT_142e82780, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0a280

// @f4 0x142b0a2f0
namespace f4m_142b0a2f0 {
// Havok type-info registration tables filled in by this helper.
extern uint8_t DAT_1465705a0[];
extern uint8_t DAT_1465703c0[];
extern uint8_t DAT_142e827f0[];

void FUN_1414ff350(void* dst, const char* name, void* vtable, uint32_t size,
                   uint64_t a5, uint32_t a6, uint64_t a7, uint32_t a8,
                   const void* info, uint32_t flags, uint64_t a11, uint64_t a12,
                   uint32_t a13, uint32_t a14);

// src: "hkpSetLocalTranslationsConstraintAtom" string in the executable
void hkpSetLocalTranslationsConstraintAtom_Register()
{
    FUN_1414ff350(&DAT_1465705a0, "hkpSetLocalTranslationsConstraintAtom", &DAT_1465703c0, 0x30,
                  0, 0, 0, 0, &DAT_142e827f0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0a2f0

// @f4 0x142b0a360
namespace f4m_142b0a360 {
extern unsigned char DAT_142e82980[];
extern unsigned char DAT_142e82a48[];
extern unsigned char DAT_146570280[];
extern unsigned char DAT_1465703c0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142b0a360()
{
    FUN_1414ff350(DAT_146570280, "hkpSetupStabilizationAtom", DAT_1465703c0, 16, 0, 0, 0, 0, DAT_142e82980, 5, DAT_142e82a48, 0, 0, 3);
}
}   // namespace f4m_142b0a360

// @f4 0x142b0a3d0
namespace f4m_142b0a3d0 {
extern unsigned char DAT_142e82a70[];
extern unsigned char DAT_1465703c0[];
extern unsigned char DAT_1465705f0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0a3d0()
{
    FUN_1414ff350(DAT_1465705f0, "hkpStiffSpringConstraintAtom", DAT_1465703c0, 12, 0, 0, 0, 0, DAT_142e82a70, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0a3d0

// @f4 0x142b0a440
namespace f4m_142b0a440 {
struct hkClass;
struct hkClassMember;
struct hkClassEnum;
struct hkCustomAttributes;

extern hkClass DAT_14656ffb0;
extern hkClass DAT_1465703c0;
extern const hkClassMember DAT_142e81270[];
extern const uint8_t DAT_142e815e0[];

// hkClass constructor: name, parent, object size, interfaces, enums, members, defaults, attributes, flags, version.
hkClass* FUN_1414ff350(hkClass* klass, const char* className, const hkClass* parentClass, int objectSize,
    const hkClass** implementedInterfaces, int numImplementedInterfaces, const hkClassEnum* declaredEnums,
    int numDeclaredEnums, const hkClassMember* declaredMembers, int numDeclaredMembers, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int describedVersion);

// Static initializer: registers the reflection class of hkpTwistLimitConstraintAtom.
void FUN_142b0a440()
{
    FUN_1414ff350(&DAT_14656ffb0, "hkpTwistLimitConstraintAtom", &DAT_1465703c0, 0x20, 0, 0, 0, 0,
        DAT_142e81270, 7, DAT_142e815e0, 0, 0, 0);
}
}   // namespace f4m_142b0a440

// @f4 0x142b0a4b0
namespace f4m_142b0a4b0 {
extern unsigned char DAT_142e81620[];
extern unsigned char DAT_14656ff10[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0a4b0()
{
    FUN_1414ff350(DAT_14656ff10, "hkpWheelFrictionConstraintAtomAxle", 0, 44, 0, 0, 0, 0, DAT_142e81620, 11, 0, 0, 0, 0);
}
}   // namespace f4m_142b0a4b0

// @f4 0x142b0a510
namespace f4m_142b0a510 {
// Havok reflection descriptors.
struct hkClass;
struct hkClassEnum;
struct hkClassMember;
struct hkCustomAttributes;

extern hkClass DAT_14656ff60;
extern hkClass DAT_1465703c0;
extern hkClassMember DAT_142e81810;

hkClass* FUN_1414ff350(hkClass* self, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                       const hkClass** implementedInterfaces, int numImplementedInterfaces,
                       const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                       int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                       uint32_t flags, uint32_t describedVersion);

// Dynamic initializer: builds the reflection class for hkpWheelFrictionConstraintAtom (9 members, 0x30 bytes).
void FUN_142b0a510()
{
    FUN_1414ff350(&DAT_14656ff60, "hkpWheelFrictionConstraintAtom", &DAT_1465703c0, 0x30, 0, 0, 0, 0, &DAT_142e81810, 9, 0, 0, 0, 0);
}
}   // namespace f4m_142b0a510

// @f4 0x142b0a580
namespace f4m_142b0a580 {
extern unsigned char DAT_142e83880[];
extern unsigned char DAT_14656b330[];
extern unsigned char DAT_146570640[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0a580()
{
    FUN_1414ff350(DAT_146570640, "hkbnpRagdollInterface", DAT_14656b330, 96, 0, 0, 0, 0, DAT_142e83880, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b0a580

// @f4 0x142b0a5f0
namespace f4m_142b0a5f0 {
// Registration record for the hkbnpRagdollInterface type. Returns the instance
// obtained from the engine so the caller can use the same pointer.
extern "C" {
    extern const char* DAT_146570690;
    extern const char* DAT_146570698;
    extern void*       DAT_1465706a0;
    extern void*       DAT_1465706a8;
    extern void*       DAT_1465706b0;
    extern uint64_t    DAT_1465706b8;

    void* FUN_141df3e20();
    void  FUN_141df3df0();
    void  FUN_141df3e10();
}

void* FUN_142b0a5f0()
{
    void* instance = FUN_141df3e20();
    DAT_1465706b8 = 0x60;
    DAT_146570690 = "hkbnpRagdollInterface";
    DAT_1465706b0 = instance;
    DAT_146570698 = "!hkbnpRagdollInterface";
    DAT_1465706a0 = (void*)&FUN_141df3df0;
    DAT_1465706a8 = (void*)&FUN_141df3e10;
    return instance;
}
}   // namespace f4m_142b0a5f0

// @f4 0x142b0a650
namespace f4m_142b0a650 {
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_1465706c0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142b0a650()
{
    FUN_1414ff350(DAT_1465706c0, "hclAction", DAT_145b06e30, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b0a650

// @f4 0x142b0a6b0
namespace f4m_142b0a6b0 {
extern unsigned char DAT_142e839a8[];
extern unsigned char DAT_14385f820[];
extern unsigned char DAT_146570710[];
extern unsigned char DAT_1465708a0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0a6b0()
{
    FUN_1414ff350(DAT_146570710, "hclBoneSpaceMeshMeshDeformOperator", DAT_1465708a0, 152, 0, 0, DAT_142e839a8, 1, DAT_14385f820, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b0a6b0

// @f4 0x142b0a720
namespace f4m_142b0a720 {
extern uint64_t DAT_14385f810;
extern uint64_t DAT_14385f880;

// src: REASONED; Copies the static scalar value.
void FUN_142b0a720() {
    DAT_14385f880 = DAT_14385f810;
}
}   // namespace f4m_142b0a720

// @f4 0x142b0a730
namespace f4m_142b0a730 {
extern unsigned char DAT_142e83a70[];
extern unsigned char DAT_146570760[];
extern unsigned char DAT_1465708a0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0a730()
{
    FUN_1414ff350(DAT_146570760, "hclBoneSpaceSkinOperator", DAT_1465708a0, 144, 0, 0, 0, 0, DAT_142e83a70, 4, 0, 0, 0, 1);
}
}   // namespace f4m_142b0a730

// @f4 0x142b0a7a0
namespace f4m_142b0a7a0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_1465707b0;
extern const hkClass DAT_145b06e30;
extern const hkClassMember DAT_142e83b40;
extern const hkClassEnum DAT_142e83ba0;

hkClass* FUN_1414ff350(hkClass* descriptor, const char* name, const hkClass* parent,
                       int32_t objectSize, const hkClass* const* interfaces,
                       int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
                       const hkClassMember* members, int32_t memberCount, const void* defaults,
                       const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void FUN_142b0a7a0()
{
    FUN_1414ff350(&DAT_1465707b0, "hclConstraintSet", &DAT_145b06e30,
                  0x20, 0, 0, &DAT_142e83ba0, 1, &DAT_142e83b40, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0a7a0

// @f4 0x142b0a810
namespace f4m_142b0a810 {
extern unsigned char DAT_142e83c28[];
extern unsigned char DAT_14385f900[];
extern unsigned char DAT_146570800[];
extern unsigned char DAT_1465708a0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0a810()
{
    FUN_1414ff350(DAT_146570800, "hclObjectSpaceMeshMeshDeformOperator", DAT_1465708a0, 168, 0, 0, DAT_142e83c28, 1, DAT_14385f900, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142b0a810

// @f4 0x142b0a880
namespace f4m_142b0a880 {
extern uint64_t DAT_14385f8f0;
extern uint64_t DAT_14385f960;

// src: REASONED; Copies the static scalar value.
void FUN_142b0a880() {
    DAT_14385f960 = DAT_14385f8f0;
}
}   // namespace f4m_142b0a880

// @f4 0x142b0a890
namespace f4m_142b0a890 {
extern unsigned char DAT_142e83cb0[];
extern unsigned char DAT_146570850[];
extern unsigned char DAT_1465708a0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0a890()
{
    FUN_1414ff350(DAT_146570850, "hclObjectSpaceSkinOperator", DAT_1465708a0, 160, 0, 0, 0, 0, DAT_142e83cb0, 5, 0, 0, 0, 1);
}
}   // namespace f4m_142b0a890

// @f4 0x142b0a900
namespace f4m_142b0a900 {
extern unsigned char DAT_142e83da0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_1465708a0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0a900()
{
    FUN_1414ff350(DAT_1465708a0, "hclOperator", DAT_145b06e30, 32, 0, 0, 0, 0, DAT_142e83da0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0a900

// @f4 0x142b0a970
namespace f4m_142b0a970 {
extern unsigned char DAT_142e83ed8[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_1465708f0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0a970()
{
    FUN_1414ff350(DAT_1465708f0, "hclShape", DAT_145b06e30, 24, 0, 0, 0, 0, DAT_142e83ed8, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b0a970

// @f4 0x142b0a9e0
namespace f4m_142b0a9e0 {
extern unsigned char DAT_142e841e0[];
extern unsigned char DAT_1465707b0[];
extern unsigned char DAT_146570990[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0a9e0()
{
    FUN_1414ff350(DAT_146570990, "hclAntiPinchConstraintSet", DAT_1465707b0, 64, 0, 0, 0, 0, DAT_142e841e0, 5, 0, 0, 0, 1);
}
}   // namespace f4m_142b0a9e0

// @f4 0x142b0aa50
namespace f4m_142b0aa50 {
extern unsigned char DAT_142e84190[];
extern unsigned char DAT_146570940[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0aa50()
{
    FUN_1414ff350(DAT_146570940, "hclAntiPinchConstraintSetPerParticle", 0, 4, 0, 0, 0, 0, DAT_142e84190, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0aa50

// @f4 0x142b0aac0
namespace f4m_142b0aac0 {
extern const char* DAT_1465709e0;
extern const char* DAT_1465709e8;
extern void* DAT_1465709f0;
extern void* DAT_1465709f8;
extern void* DAT_146570a00;
extern unsigned __int64 DAT_146570a08;
void* FUN_141df3f50();
void FUN_141df3f00(void* apObject);
void FUN_141df3f40(void* apObject);

void FUN_142b0aac0()
{
	void* pType = FUN_141df3f50();
	DAT_1465709e0 = "hclAntiPinchConstraintSet";
	DAT_1465709e8 = "!hclAntiPinchConstraintSet";
	DAT_1465709f0 = FUN_141df3f00;
	DAT_1465709f8 = FUN_141df3f40;
	DAT_146570a00 = pType;
	DAT_146570a08 = 0x40;
}
}   // namespace f4m_142b0aac0

// @f4 0x142b0ab20
namespace f4m_142b0ab20 {
extern unsigned char DAT_142e84540[];
extern unsigned char DAT_146570a60[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0ab20()
{
    FUN_1414ff350(DAT_146570a60, "hkpBridgeAtoms", 0, 32, 0, 0, 0, 0, DAT_142e84540, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b0ab20

// @f4 0x142b0ab80
namespace f4m_142b0ab80 {
extern unsigned char DAT_142e84570[];
extern unsigned char DAT_1465703c0[];
extern unsigned char DAT_146570a10[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0ab80()
{
    FUN_1414ff350(DAT_146570a10, "hkpBridgeConstraintAtom", DAT_1465703c0, 32, 0, 0, 0, 0, DAT_142e84570, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b0ab80

// @f4 0x142b0abf0
namespace f4m_142b0abf0 {
extern unsigned char DAT_142e84620[];
extern unsigned char DAT_146570b00[];
extern unsigned char DAT_1465707b0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0abf0()
{
    FUN_1414ff350(DAT_146570b00, "hclBendLinkConstraintSet", DAT_1465707b0, 48, 0, 0, 0, 0, DAT_142e84620, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b0abf0

// @f4 0x142b0ac60
namespace f4m_142b0ac60 {
extern unsigned char DAT_142e84650[];
extern unsigned char DAT_146570ab0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0ac60()
{
    FUN_1414ff350(DAT_146570ab0, "hclBendLinkConstraintSetLink", 0, 20, 0, 0, 0, 0, DAT_142e84650, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142b0ac60

// @f4 0x142b0acc0
namespace f4m_142b0acc0 {
void FUN_141df43d0(void* object, int finishing);
void FUN_141df4410(void* object);
const void* FUN_141df4420();

extern const char* DAT_146570b50;
extern const char* DAT_146570b58;
extern void (*DAT_146570b60)(void*, int);
extern void (*DAT_146570b68)(void*);
extern const void* DAT_146570b70;
extern size_t DAT_146570b78;

void FUN_142b0acc0()
{
    const void* vtable = FUN_141df4420();
    DAT_146570b50 = "hclBendLinkConstraintSet";
    DAT_146570b58 = "!hclBendLinkConstraintSet";
    DAT_146570b60 = FUN_141df43d0;
    DAT_146570b68 = FUN_141df4410;
    DAT_146570b70 = vtable;
    DAT_146570b78 = 48;
}
}   // namespace f4m_142b0acc0

// @f4 0x142b0ad20
namespace f4m_142b0ad20 {
extern unsigned char DAT_142e847e0[];
extern unsigned char DAT_146570b80[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0ad20()
{
    FUN_1414ff350(DAT_146570b80, "hclBendLinkConstraintSetMxBatch", 0, 448, 0, 0, 0, 0, DAT_142e847e0, 8, 0, 0, 0, 0);
}
}   // namespace f4m_142b0ad20

// @f4 0x142b0ad80
namespace f4m_142b0ad80 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

void FUN_1414ff350(hkClass* klass, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                   int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                   uint32_t flags, uint32_t version);

extern hkClass DAT_146570c20;                // hclBendLinkConstraintSetMxClass
extern hkClass DAT_1465707b0;                // its parent class
extern const hkClassMember DAT_142e84a60[]; // its member table

// src: STRING "hclBendLinkConstraintSetMx" (static construction of its reflection class)
void InitHclBendLinkConstraintSetMxClass()
{
    FUN_1414ff350(&DAT_146570c20, "hclBendLinkConstraintSetMx", &DAT_1465707b0, 0x40, 0, 0, 0, 0, DAT_142e84a60, 2, 0,
                  0, 0, 0);
}
}   // namespace f4m_142b0ad80

// @f4 0x142b0adf0
namespace f4m_142b0adf0 {
extern unsigned char DAT_142e84920[];
extern unsigned char DAT_146570bd0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0adf0()
{
    FUN_1414ff350(DAT_146570bd0, "hclBendLinkConstraintSetMxSingle", 0, 28, 0, 0, 0, 0, DAT_142e84920, 8, 0, 0, 0, 0);
}
}   // namespace f4m_142b0adf0

// @f4 0x142b0ae50
namespace f4m_142b0ae50 {
// src: modding community (Havok hkTypeInfo)
struct hkTypeInfo_142b0ae50
{
    const char* typeName;       // 0x00
    const char* scopedName;     // 0x08
    void (*finishLoaded)();     // 0x10
    void (*cleanupLoaded)();    // 0x18
    const void* vtable;         // 0x20
    uint64_t    size;           // 0x28
};

extern hkTypeInfo_142b0ae50 DAT_146570c70;

const void* FUN_141df4800(); // the class's vtable
void        FUN_141df47b0(); // finishes a loaded object
void        DAT_141df47f0(); // cleans up a loaded object

// Static initialiser: the type info of hclBendLinkConstraintSetMx.
void FUN_142b0ae50()
{
    const void* vtable = FUN_141df4800();
    DAT_146570c70.typeName = "hclBendLinkConstraintSetMx";
    DAT_146570c70.scopedName = "!hclBendLinkConstraintSetMx";
    DAT_146570c70.finishLoaded = FUN_141df47b0;
    DAT_146570c70.cleanupLoaded = DAT_141df47f0;
    DAT_146570c70.vtable = vtable;
    DAT_146570c70.size = 0x40;
}
}   // namespace f4m_142b0ae50

// @f4 0x142b0aeb0
namespace f4m_142b0aeb0 {
extern unsigned char DAT_142e84d00[];
extern unsigned char DAT_1465707b0[];
extern unsigned char DAT_146570cf0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0aeb0()
{
    FUN_1414ff350(DAT_146570cf0, "hclBendStiffnessConstraintSet", DAT_1465707b0, 56, 0, 0, 0, 0, DAT_142e84d00, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0aeb0

// @f4 0x142b0af20
namespace f4m_142b0af20 {
struct HavokClass;
struct HavokMember;

extern HavokClass DAT_146570ca0;
extern const HavokMember DAT_142e84d50[];

void FUN_1414ff350(HavokClass* type, const char* name, const HavokClass* parent,
    int32_t objectSize, const void* implementedInterfaces, int32_t interfaceCount,
    const void* enums, int32_t enumCount, const HavokMember* members, int32_t memberCount,
    const void* defaults, const void* attributes, uint32_t flags, int32_t version);

void FUN_142b0af20()
{
    FUN_1414ff350(&DAT_146570ca0, "hclBendStiffnessConstraintSetLink",
        0, 32, 0, 0, 0, 0, DAT_142e84d50, 10, 0, 0, 0, 1);
}
}   // namespace f4m_142b0af20

// @f4 0x142b0af90
namespace f4m_142b0af90 {
extern const void* DAT_146570d40;
extern const void* DAT_146570d48;
extern void (*DAT_146570d50)();
extern void (*DAT_146570d58)();
extern void* DAT_146570d60;
extern unsigned __int64 DAT_146570d68;
extern char DAT_142e84fa8[];
extern char DAT_142e84fc8[];
void* FUN_141df4d70();
void FUN_141df4d20();
void FUN_141df4d60();

void FUN_142b0af90()
{
	void* pResult = FUN_141df4d70();
	DAT_146570d40 = DAT_142e84fa8;
	DAT_146570d48 = DAT_142e84fc8;
	DAT_146570d50 = FUN_141df4d20;
	DAT_146570d58 = FUN_141df4d60;
	DAT_146570d60 = pResult;
	DAT_146570d68 = 0x38;
}
}   // namespace f4m_142b0af90

// @f4 0x142b0aff0
namespace f4m_142b0aff0 {
extern unsigned char DAT_142e84ff0[];
extern unsigned char DAT_146570d70[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0aff0()
{
    FUN_1414ff350(DAT_146570d70, "hclBendStiffnessConstraintSetMxBatch", 0, 768, 0, 0, 0, 0, DAT_142e84ff0, 14, 0, 0, 0, 0);
}
}   // namespace f4m_142b0aff0
