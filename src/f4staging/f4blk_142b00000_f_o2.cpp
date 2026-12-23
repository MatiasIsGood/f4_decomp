// src/f4staging/f4blk_142b00000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b0f010
namespace f4m_142b0f010 {
void FUN_141e02ab0(void* object);
void FUN_141e02ad0(void* object);
void* FUN_141e02ae0();

struct TypeInfo_142b0f010
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142b0f010 DAT_146573810;

// Registers the Havok type info for hknpBallGun (src: STRING "hknpBallGun").
void FUN_142b0f010()
{
    void* classInfo = FUN_141e02ae0();
    DAT_146573810.name = "hknpBallGun";
    DAT_146573810.scopedName = "!hknpBallGun";
    DAT_146573810.finishLoaded = FUN_141e02ab0;
    DAT_146573810.cleanupLoaded = FUN_141e02ad0;
    DAT_146573810.classInfo = classInfo;
    DAT_146573810.size = 0x90;
}
}   // namespace f4m_142b0f010

// @f4 0x142b0f070
namespace f4m_142b0f070 {
extern unsigned char DAT_142e8d900[];
extern unsigned char DAT_146571430[];
extern unsigned char DAT_146573840[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0f070()
{
    FUN_1414ff350(DAT_146573840, "hclStaticShadowBufferDefinition", DAT_146571430, 152, 0, 0, 0, 0, DAT_142e8d900, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b0f070

// @f4 0x142b0f0e0
namespace f4m_142b0f0e0 {
extern const void* DAT_146573890;
extern const void* DAT_146573898;
extern void (*DAT_1465738a0)();
extern void (*DAT_1465738a8)();
extern void* DAT_1465738b0;
extern unsigned __int64 DAT_1465738b8;
extern char DAT_142e8da48[];
extern char DAT_142e8da68[];
void* FUN_141e02b80();
void FUN_141e02b30();
void FUN_141e02b70();

void FUN_142b0f0e0()
{
	void* pResult = FUN_141e02b80();
	DAT_146573890 = DAT_142e8da48;
	DAT_146573898 = DAT_142e8da68;
	DAT_1465738a0 = FUN_141e02b30;
	DAT_1465738a8 = FUN_141e02b70;
	DAT_1465738b0 = pResult;
	DAT_1465738b8 = 0x98;
}
}   // namespace f4m_142b0f0e0

// @f4 0x142b0f140
namespace f4m_142b0f140 {
extern unsigned char DAT_142e8dc00[];
extern unsigned char DAT_142e8dca8[];
extern unsigned char DAT_143861360[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_1465738c0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void FUN_142b0f140()
{
    FUN_1414ff350(DAT_1465738c0, "hknpFirstPersonGun", DAT_145b06e30, 64, 0, 0, DAT_142e8dc00, 2, DAT_143861360, 5, DAT_142e8dca8, 0, 0, 0);
}
}   // namespace f4m_142b0f140

// @f4 0x142b0f1c0
namespace f4m_142b0f1c0 {
extern uint64_t DAT_143861300;
extern uint64_t DAT_1438613c0;

// src: REASONED; Copies the static scalar value.
void FUN_142b0f1c0() {
    DAT_1438613c0 = DAT_143861300;
}
}   // namespace f4m_142b0f1c0

// @f4 0x142b0f1d0
namespace f4m_142b0f1d0 {
extern const char* DAT_146573910;
extern const char* DAT_146573918;
extern void* DAT_146573920;
extern void* DAT_146573928;
extern void* DAT_146573930;
extern unsigned __int64 DAT_146573938;
void* FUN_141e02e40();
void FUN_141e02e10(void* apObject);
void FUN_141e02e30(void* apObject);

void FUN_142b0f1d0()
{
	void* pType = FUN_141e02e40();
	DAT_146573910 = "hknpFirstPersonGun";
	DAT_146573918 = "!hknpFirstPersonGun";
	DAT_146573920 = FUN_141e02e10;
	DAT_146573928 = FUN_141e02e30;
	DAT_146573930 = pType;
	DAT_146573938 = 0x40;
}
}   // namespace f4m_142b0f1d0

// @f4 0x142b0f230
namespace f4m_142b0f230 {
extern unsigned char DAT_142e8de80[];
extern unsigned char DAT_146573990[];
extern unsigned char DAT_1465707b0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0f230()
{
    FUN_1414ff350(DAT_146573990, "hclStretchLinkConstraintSet", DAT_1465707b0, 48, 0, 0, 0, 0, DAT_142e8de80, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b0f230

// @f4 0x142b0f2a0
namespace f4m_142b0f2a0 {
extern unsigned char DAT_142e8deb0[];
extern unsigned char DAT_146573940[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0f2a0()
{
    FUN_1414ff350(DAT_146573940, "hclStretchLinkConstraintSetLink", 0, 12, 0, 0, 0, 0, DAT_142e8deb0, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b0f2a0

// @f4 0x142b0f300
namespace f4m_142b0f300 {
extern const char* DAT_1465739e0;
extern const char* DAT_1465739e8;
extern void* DAT_1465739f0;
extern void* DAT_1465739f8;
extern void* DAT_146573a00;
extern unsigned __int64 DAT_146573a08;
void* FUN_141e02ef0();
void FUN_141e02ea0(void* apObject);
void FUN_141e02ee0(void* apObject);

void FUN_142b0f300()
{
	void* pType = FUN_141e02ef0();
	DAT_1465739e0 = "hclStretchLinkConstraintSet";
	DAT_1465739e8 = "!hclStretchLinkConstraintSet";
	DAT_1465739f0 = FUN_141e02ea0;
	DAT_1465739f8 = FUN_141e02ee0;
	DAT_146573a00 = pType;
	DAT_146573a08 = 0x30;
}
}   // namespace f4m_142b0f300

// @f4 0x142b0f360
namespace f4m_142b0f360 {
extern unsigned char DAT_142e8e070[];
extern unsigned char DAT_142e8e138[];
extern unsigned char DAT_1465738c0[];
extern unsigned char DAT_146573a10[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142b0f360()
{
    FUN_1414ff350(DAT_146573a10, "hknpProjectileGun", DAT_1465738c0, 104, 0, 0, 0, 0, DAT_142e8e070, 5, DAT_142e8e138, 0, 0, 0);
}
}   // namespace f4m_142b0f360

// @f4 0x142b0f3d0
namespace f4m_142b0f3d0 {
extern "C" void* FUN_141e03270();
extern "C" unsigned char DAT_141e03240[];
extern "C" unsigned char DAT_141e03260[];
extern "C" void* DAT_146573a60;
extern "C" void* DAT_146573a68;
extern "C" void* DAT_146573a70;
extern "C" void* DAT_146573a78;
extern "C" void* DAT_146573a80;
extern "C" size_t DAT_146573a88;

// Registers the hknpProjectileGun Havok class.  src: string "hknpProjectileGun"
void* RegisterProjectileGun()
{
    void* pClass = FUN_141e03270();
    DAT_146573a88 = 0x68;
    DAT_146573a60 = (void*)"hknpProjectileGun";
    DAT_146573a80 = pClass;
    DAT_146573a68 = (void*)"!hknpProjectileGun";
    DAT_146573a70 = DAT_141e03240;
    DAT_146573a78 = DAT_141e03260;
    return pClass;
}
}   // namespace f4m_142b0f3d0

// @f4 0x142b0f430
namespace f4m_142b0f430 {
extern unsigned char DAT_142e8e200[];
extern unsigned char DAT_146573a90[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0f430()
{
    FUN_1414ff350(DAT_146573a90, "hclStretchLinkConstraintSetMxBatch", 0, 192, 0, 0, 0, 0, DAT_142e8e200, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b0f430

// @f4 0x142b0f490
namespace f4m_142b0f490 {
extern unsigned char DAT_142e8e340[];
extern unsigned char DAT_1465707b0[];
extern unsigned char DAT_146573b30[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0f490()
{
    FUN_1414ff350(DAT_146573b30, "hclStretchLinkConstraintSetMx", DAT_1465707b0, 64, 0, 0, 0, 0, DAT_142e8e340, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0f490

// @f4 0x142b0f500
namespace f4m_142b0f500 {
struct hkClass;
struct hkClassMember;
struct hkClassEnum;

extern hkClass DAT_146573ae0;
extern const hkClassMember DAT_142e8e2a0[];

void FUN_1414ff350(hkClass* klass, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces, const hkClassEnum* declaredEnums,
                   int numDeclaredEnums, const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const void* attributes, uint32_t flags, int describedVersion);

// Constructs the reflection class of hclStretchLinkConstraintSetMxSingle at startup.
void FUN_142b0f500()
{
    FUN_1414ff350(&DAT_146573ae0, "hclStretchLinkConstraintSetMxSingle", 0, 0x10, 0, 0, 0, 0, DAT_142e8e2a0, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b0f500

// @f4 0x142b0f560
namespace f4m_142b0f560 {
extern const char* DAT_146573b80;
extern const char* DAT_146573b88;
extern void* DAT_146573b90;
extern void* DAT_146573b98;
extern void* DAT_146573ba0;
extern unsigned __int64 DAT_146573ba8;
void* FUN_141e03340();
void FUN_141e032f0(void* apObject);
void FUN_141e03330(void* apObject);

void FUN_142b0f560()
{
	void* pType = FUN_141e03340();
	DAT_146573b80 = "hclStretchLinkConstraintSetMx";
	DAT_146573b88 = "!hclStretchLinkConstraintSetMx";
	DAT_146573b90 = FUN_141e032f0;
	DAT_146573b98 = FUN_141e03330;
	DAT_146573ba0 = pType;
	DAT_146573ba8 = 0x40;
}
}   // namespace f4m_142b0f560

// @f4 0x142b0f5c0
namespace f4m_142b0f5c0 {
extern unsigned char DAT_142e8e4e0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146573bb0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0f5c0()
{
    FUN_1414ff350(DAT_146573bb0, "hknpBodyQualityLibrary", DAT_145b06e30, 544, 0, 0, 0, 0, DAT_142e8e4e0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0f5c0

// @f4 0x142b0f630
namespace f4m_142b0f630 {
extern "C" {
void* FUN_141e03830();
extern const char* DAT_146573c00;
extern const char* DAT_146573c08;
extern void* DAT_146573c10;
extern void* DAT_146573c18;
extern void* DAT_146573c20;
extern unsigned __int64 DAT_146573c28;
extern char DAT_141e03800;
extern char DAT_141e03820;
}

// Registers the hknpBodyQualityLibrary singleton descriptor.
// src: STRING "hknpBodyQualityLibrary"
void RegisterHknpBodyQualityLibrary()
{
    void* quality = FUN_141e03830();
    DAT_146573c00 = "hknpBodyQualityLibrary";
    DAT_146573c28 = 0x220;
    DAT_146573c08 = "!hknpBodyQualityLibrary";
    DAT_146573c10 = &DAT_141e03800;
    DAT_146573c18 = &DAT_141e03820;
    DAT_146573c20 = quality;
}
}   // namespace f4m_142b0f630

// @f4 0x142b0f690
namespace f4m_142b0f690 {
extern unsigned char DAT_142e8e630[];
extern unsigned char DAT_1465708f0[];
extern unsigned char DAT_146573c30[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0f690()
{
    FUN_1414ff350(DAT_146573c30, "hclTaperedCapsuleShape", DAT_1465708f0, 176, 0, 0, 0, 0, DAT_142e8e630, 15, 0, 0, 0, 2);
}
}   // namespace f4m_142b0f690

// @f4 0x142b0f700
namespace f4m_142b0f700 {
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

extern ClothTypeInfo DAT_146573c80;
void DAT_141e03870(void* object, int finishing);
void DAT_141e03890(void* object);
const void* FUN_141e038a0();

void FUN_142b0f700()
{
    DAT_146573c80.Initialize("hclTaperedCapsuleShape", "!hclTaperedCapsuleShape",
                             DAT_141e03870, DAT_141e03890, FUN_141e038a0(), 0xb0);
}
}   // namespace f4m_142b0f700

// @f4 0x142b0f760
namespace f4m_142b0f760 {
struct hkClassMember;

class hkClass
{
public:
    void FUN_1414ff350(const char* name, const hkClass* parent, int objectSize, const hkClass** interfaces,
                       int interfaceCount, const void* enums, int enumCount, const hkClassMember* members,
                       int memberCount, const void* defaults, const void* attributes, uint32_t flags,
                       uint32_t version);
};

extern hkClass DAT_146573cb0;
extern hkClass DAT_145b06e30;
extern hkClassMember DAT_142e8ea00;

// Static initializer of the hknpBodyReference reflection class (one declared member, 0x18 bytes).
void FUN_142b0f760()
{
    DAT_146573cb0.FUN_1414ff350("hknpBodyReference", &DAT_145b06e30, 0x18, 0, 0, 0, 0, &DAT_142e8ea00, 1, 0, 0, 0,
                                0);
}
}   // namespace f4m_142b0f760

// @f4 0x142b0f7d0
namespace f4m_142b0f7d0 {
extern const char* DAT_146573d00;
extern const char* DAT_146573d08;
extern void* DAT_146573d10;
extern void* DAT_146573d18;
extern void* DAT_146573d20;
extern unsigned __int64 DAT_146573d28;
void* FUN_141e03a10();
void FUN_141e039e0(void* apObject);
void FUN_141e03a00(void* apObject);

void FUN_142b0f7d0()
{
	void* pType = FUN_141e03a10();
	DAT_146573d00 = "hknpBodyReference";
	DAT_146573d08 = "!hknpBodyReference";
	DAT_146573d10 = FUN_141e039e0;
	DAT_146573d18 = FUN_141e03a00;
	DAT_146573d20 = pType;
	DAT_146573d28 = 0x18;
}
}   // namespace f4m_142b0f7d0

// @f4 0x142b0f830
namespace f4m_142b0f830 {
extern unsigned char DAT_142e8eaf0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146573d30[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0f830()
{
    FUN_1414ff350(DAT_146573d30, "hclTransformSetDefinition", DAT_145b06e30, 32, 0, 0, 0, 0, DAT_142e8eaf0, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b0f830

// @f4 0x142b0f8a0
namespace f4m_142b0f8a0 {
// Havok runtime type information for a reflected class (hkTypeInfo layout).
struct hkTypeInfo
{
    const char* m_typeName;
    const char* m_scopedName;      // 0x08
    void (*m_finishLoadedObjectFunction)();   // 0x10
    void (*m_cleanupLoadedObjectFunction)();  // 0x18
    const void* m_vtable;          // 0x20
    size_t m_size;                 // 0x28
};

extern hkTypeInfo DAT_146573d80;

const void* FUN_141e03b60();
void DAT_141e03b20();
void DAT_141e03b50();

// Static initializer: fills in the type information of hclTransformSetDefinition.
void FUN_142b0f8a0()
{
    const void* vtable = FUN_141e03b60();
    DAT_146573d80.m_typeName = "hclTransformSetDefinition";
    DAT_146573d80.m_scopedName = "!hclTransformSetDefinition";
    DAT_146573d80.m_finishLoadedObjectFunction = DAT_141e03b20;
    DAT_146573d80.m_cleanupLoadedObjectFunction = DAT_141e03b50;
    DAT_146573d80.m_vtable = vtable;
    DAT_146573d80.m_size = 0x20;
}
}   // namespace f4m_142b0f8a0

// @f4 0x142b0f900
namespace f4m_142b0f900 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_142e8ec50[];
extern unsigned char DAT_14656e9c0[];
extern unsigned char DAT_146573db0[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142b0f900()
{
    FUN_1414ff350(DAT_146573db0, "hknpBreakableConstraintData", DAT_14656e9c0, 40,
                  0, 0, 0, 0, DAT_142e8ec50, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b0f900

// @f4 0x142b0f970
namespace f4m_142b0f970 {
extern uint64_t DAT_146573e28;
extern const char* DAT_146573e00;
extern void* DAT_146573e20;
extern const char* DAT_146573e08;
extern void (*DAT_146573e10)();
extern void (*DAT_146573e18)();

void* FUN_141e03d00();
void DAT_141e03cd0();
void DAT_141e03cf0();

// Fills a global class descriptor record.
void FUN_142b0f970()
{
    void* parent = FUN_141e03d00();
    DAT_146573e28 = 0x28;
    DAT_146573e00 = "hknpBreakableConstraintData";
    DAT_146573e08 = "!hknpBreakableConstraintData";
    DAT_146573e10 = DAT_141e03cd0;
    DAT_146573e18 = DAT_141e03cf0;
    DAT_146573e20 = parent;
}
}   // namespace f4m_142b0f970

// @f4 0x142b0f9d0
namespace f4m_142b0f9d0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_142e8eda0[];
extern unsigned char DAT_1465707b0[];
extern unsigned char DAT_146573e80[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142b0f9d0()
{
    FUN_1414ff350(DAT_146573e80, "hclTransitionConstraintSet", DAT_1465707b0, 0x48,
                  0, 0, 0, 0, DAT_142e8eda0, 6, 0, 0, 0, 1);
}
}   // namespace f4m_142b0f9d0

// @f4 0x142b0fa40
namespace f4m_142b0fa40 {
extern unsigned char DAT_142e8ecd0[];
extern unsigned char DAT_146573e30[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0fa40()
{
    FUN_1414ff350(DAT_146573e30, "hclTransitionConstraintSetPerParticle", 0, 16, 0, 0, 0, 0, DAT_142e8ecd0, 5, 0, 0, 0, 1);
}
}   // namespace f4m_142b0fa40

// @f4 0x142b0fab0
namespace f4m_142b0fab0 {
extern const void* DAT_146573ed0;
extern const void* DAT_146573ed8;
extern void (*DAT_146573ee0)();
extern void (*DAT_146573ee8)();
extern void* DAT_146573ef0;
extern unsigned __int64 DAT_146573ef8;
extern char DAT_142ddf4f0[];
extern char DAT_142e8ef18[];
void* FUN_141e03db0();
void FUN_141e03d60();
void FUN_141e03da0();

void FUN_142b0fab0()
{
	void* pResult = FUN_141e03db0();
	DAT_146573ed0 = DAT_142ddf4f0;
	DAT_146573ed8 = DAT_142e8ef18;
	DAT_146573ee0 = FUN_141e03d60;
	DAT_146573ee8 = FUN_141e03da0;
	DAT_146573ef0 = pResult;
	DAT_146573ef8 = 0x48;
}
}   // namespace f4m_142b0fab0

// @f4 0x142b0fb10
namespace f4m_142b0fb10 {
extern unsigned char DAT_142e8ef40[];
extern unsigned char DAT_145b06ff0[];
extern unsigned char DAT_146573f00[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0fb10()
{
    FUN_1414ff350(DAT_146573f00, "hknpCompressedMeshShape", DAT_145b06ff0, 160, 0, 0, 0, 0, DAT_142e8ef40, 5, 0, 0, 0, 5);
}
}   // namespace f4m_142b0fb10

// @f4 0x142b0fb80
namespace f4m_142b0fb80 {
void FUN_141e04070(void* object);
void FUN_141e04090(void* object);
void* FUN_141e040a0();

struct TypeInfo_142b0fb80
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142b0fb80 DAT_146573f50;

// Registers the Havok type info for hknpCompressedMeshShape (src: STRING "hknpCompressedMeshShape").
void FUN_142b0fb80()
{
    void* classInfo = FUN_141e040a0();
    DAT_146573f50.name = "hknpCompressedMeshShape";
    DAT_146573f50.scopedName = "!hknpCompressedMeshShape";
    DAT_146573f50.finishLoaded = FUN_141e04070;
    DAT_146573f50.cleanupLoaded = FUN_141e04090;
    DAT_146573f50.classInfo = classInfo;
    DAT_146573f50.size = 0xa0;
}
}   // namespace f4m_142b0fb80

// @f4 0x142b0fbe0
namespace f4m_142b0fbe0 {
extern const char DAT_142ddf4c8[];  // "hclUpdateAllVertexFramesOperator"
extern const unsigned char DAT_142e8f080[];
extern unsigned char DAT_1465708a0[];
extern unsigned char DAT_146573f80[];

extern "C" void FUN_1414ff350(void*, const char*, void*, int,
    void*, int, void*, int, const void*, int, void*, void*, int, int);  // hkClass::hkClass

// src: PDB 1.10.155 - dynamic initializer for hclUpdateAllVertexFramesOperatorClass
void FUN_142b0fbe0()
{
    FUN_1414ff350(DAT_146573f80, DAT_142ddf4c8, DAT_1465708a0, 0x90,
        nullptr, 0, nullptr, 0, DAT_142e8f080, 0xb,
        nullptr, nullptr, 0, 3);
}
}   // namespace f4m_142b0fbe0

// @f4 0x142b0fc50
namespace f4m_142b0fc50 {
extern const void* DAT_146573fd0;
extern const void* DAT_146573fd8;
extern void (*DAT_146573fe0)();
extern void (*DAT_146573fe8)();
extern void* DAT_146573ff0;
extern unsigned __int64 DAT_146573ff8;
extern char DAT_142ddf4c8[];
extern char DAT_142e8f2b0[];
void* FUN_141e04130();
void FUN_141e040e0();
void FUN_141e04120();

void FUN_142b0fc50()
{
	void* pResult = FUN_141e04130();
	DAT_146573fd0 = DAT_142ddf4c8;
	DAT_146573fd8 = DAT_142e8f2b0;
	DAT_146573fe0 = FUN_141e040e0;
	DAT_146573fe8 = FUN_141e04120;
	DAT_146573ff0 = pResult;
	DAT_146573ff8 = 0x90;
}
}   // namespace f4m_142b0fc50

// @f4 0x142b0fcb0
namespace f4m_142b0fcb0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_142e8f2e0[];
extern unsigned char DAT_145b0b2e0[];
extern unsigned char DAT_146574000[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142b0fcb0()
{
    FUN_1414ff350(DAT_146574000, "hknpCircularSurfaceVelocity", DAT_145b0b2e0, 0x40,
                  0, 0, 0, 0, DAT_142e8f2e0, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b0fcb0

// @f4 0x142b0fd20
namespace f4m_142b0fd20 {
extern const char* DAT_146574050;
extern const char* DAT_146574058;
extern void* DAT_146574060;
extern void* DAT_146574068;
extern void* DAT_146574070;
extern unsigned __int64 DAT_146574078;
void* FUN_141e04430();
void FUN_141e04400(void* apObject);
void FUN_141e04420(void* apObject);

void FUN_142b0fd20()
{
	void* pType = FUN_141e04430();
	DAT_146574050 = "hknpCircularSurfaceVelocity";
	DAT_146574058 = "!hknpCircularSurfaceVelocity";
	DAT_146574060 = FUN_141e04400;
	DAT_146574068 = FUN_141e04420;
	DAT_146574070 = pType;
	DAT_146574078 = 0x40;
}
}   // namespace f4m_142b0fd20

// @f4 0x142b0fd80
namespace f4m_142b0fd80 {
extern unsigned char DAT_142e8f420[];
extern unsigned char DAT_1465708a0[];
extern unsigned char DAT_1465740d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0fd80()
{
    FUN_1414ff350(DAT_1465740d0, "hclUpdateSomeVertexFramesOperator", DAT_1465708a0, 192, 0, 0, 0, 0, DAT_142e8f420, 14, 0, 0, 0, 3);
}
}   // namespace f4m_142b0fd80

// @f4 0x142b0fdf0
namespace f4m_142b0fdf0 {
extern unsigned char DAT_142e8f3f0[];
extern unsigned char DAT_146574080[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0fdf0()
{
    FUN_1414ff350(DAT_146574080, "hclUpdateSomeVertexFramesOperatorTriangle", 0, 6, 0, 0, 0, 0, DAT_142e8f3f0, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b0fdf0

// @f4 0x142b0fe50
namespace f4m_142b0fe50 {
extern const void* DAT_146574120;
extern const void* DAT_146574128;
extern void (*DAT_146574130)();
extern void (*DAT_146574138)();
extern void* DAT_146574140;
extern unsigned __int64 DAT_146574148;
extern char DAT_142e8f790[];
extern char DAT_142e8f7b8[];
void* FUN_141e045b0();
void FUN_141e04560();
void FUN_141e045a0();

void FUN_142b0fe50()
{
	void* pResult = FUN_141e045b0();
	DAT_146574120 = DAT_142e8f790;
	DAT_146574128 = DAT_142e8f7b8;
	DAT_146574130 = FUN_141e04560;
	DAT_146574138 = FUN_141e045a0;
	DAT_146574140 = pResult;
	DAT_146574148 = 0xc0;
}
}   // namespace f4m_142b0fe50

// @f4 0x142b0feb0
namespace f4m_142b0feb0 {
extern unsigned char DAT_142e8f7e0[];
extern unsigned char DAT_1465741a0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0feb0()
{
    FUN_1414ff350(DAT_1465741a0, "hclVolumeConstraintApplyData", 0, 32, 0, 0, 0, 0, DAT_142e8f7e0, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b0feb0

// @f4 0x142b0ff10
namespace f4m_142b0ff10 {
extern unsigned char DAT_142e8f860[];
extern unsigned char DAT_1465707b0[];
extern unsigned char DAT_1465741f0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0ff10()
{
    FUN_1414ff350(DAT_1465741f0, "hclVolumeConstraint", DAT_1465707b0, 64, 0, 0, 0, 0, DAT_142e8f860, 2, 0, 0, 0, 2);
}
}   // namespace f4m_142b0ff10

// @f4 0x142b0ff80
namespace f4m_142b0ff80 {
extern unsigned char DAT_142e8f8b0[];
extern unsigned char DAT_146574150[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0ff80()
{
    FUN_1414ff350(DAT_146574150, "hclVolumeConstraintFrameData", 0, 32, 0, 0, 0, 0, DAT_142e8f8b0, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b0ff80

// @f4 0x142b0ffe0
namespace f4m_142b0ffe0 {
extern const char* DAT_146574240;
extern const char* DAT_146574248;
extern void* DAT_146574250;
extern void* DAT_146574258;
extern void* DAT_146574260;
extern unsigned __int64 DAT_146574268;
void* FUN_141e04b50();
void FUN_141e04b00(void* apObject);
void FUN_141e04b40(void* apObject);

void FUN_142b0ffe0()
{
	void* pType = FUN_141e04b50();
	DAT_146574240 = "hclVolumeConstraint";
	DAT_146574248 = "!hclVolumeConstraint";
	DAT_146574250 = FUN_141e04b00;
	DAT_146574258 = FUN_141e04b40;
	DAT_146574260 = pType;
	DAT_146574268 = 0x40;
}
}   // namespace f4m_142b0ffe0
