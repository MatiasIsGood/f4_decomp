// src/f4staging/f4blk_142b00000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b00010
namespace f4m_142b00010 {
extern const char DAT_142e5e800[];
extern unsigned char DAT_146569a00[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b00010()
{
    FUN_1414ff350(DAT_146569a00, "hkIntRealPair", 0, 8, 0, 0, 0, 0, DAT_142e5e800, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b00010

// @f4 0x142b00070
namespace f4m_142b00070 {
// Havok 2014.1.0 SDK: hkClass::hkClass, Common/Base/Reflection/hkClass.h (constructor parameter list).
void FUN_1414ff350(void* classObject, const char* className, const void* parentClass, int objectSizeInBytes,
                   const void* implementedInterfaces, int numImplementedInterfaces, const void* declaredEnums,
                   int numDeclaredEnums, const void* declaredMembers, int numDeclaredMembers, const void* defaults,
                   const void* attributes, uint32_t flags, uint32_t version);

extern char DAT_146569a50;
extern char DAT_146569b40;

void FUN_142b00070() {
    FUN_1414ff350(&DAT_146569a50, "hkSetIntFloatPair", &DAT_146569b40, 0x18, nullptr, 0, nullptr, 0, nullptr, 0,
                  nullptr, nullptr, 0, 0);
}
}   // namespace f4m_142b00070

// @f4 0x142b000d0
namespace f4m_142b000d0 {
extern unsigned char DAT_146569aa0[];
extern unsigned char DAT_146569b90[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142b000d0()
{
    FUN_1414ff350(DAT_146569aa0, "hkSetUint32", DAT_146569b90, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b000d0

// @f4 0x142b00130
namespace f4m_142b00130 {
extern unsigned char DAT_146569af0[];
extern unsigned char DAT_146569be0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142b00130()
{
    FUN_1414ff350(DAT_146569af0, "hkSetUint64", DAT_146569be0, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b00130

// @f4 0x142b00190
namespace f4m_142b00190 {
extern unsigned char DAT_142e5e870[];
extern unsigned char DAT_146569b40[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b00190()
{
    FUN_1414ff350(DAT_146569b40, "hkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPair", 0, 24, 0, 0, 0, 0, DAT_142e5e870, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b00190

// @f4 0x142b001f0
namespace f4m_142b001f0 {
extern unsigned char DAT_142e5e8c0[];
extern unsigned char DAT_146569b90[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b001f0()
{
    FUN_1414ff350(DAT_146569b90, "hkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedint", 0, 24, 0, 0, 0, 0, DAT_142e5e8c0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b001f0

// @f4 0x142b00250
namespace f4m_142b00250 {
extern unsigned char DAT_142e5e7b0[];
extern unsigned char DAT_146569be0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b00250()
{
    FUN_1414ff350(DAT_146569be0, "hkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglong", 0, 24, 0, 0, 0, 0, DAT_142e5e7b0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b00250

// @f4 0x142b002b0
namespace f4m_142b002b0 {
extern const char DAT_142e5ed38[];
extern unsigned char DAT_142e5ed70[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_146569c30[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, int);

void FUN_142b002b0()
{
    FUN_1414ff350(DAT_146569c30, "hkbTransformVectorModifier", DAT_145b0a110, 176, 0, 0, 0, 0, DAT_142e5ed70, 8, DAT_142e5ed38, 0, 0, 0);
}
}   // namespace f4m_142b002b0

// @f4 0x142b00320
namespace f4m_142b00320 {
extern const void* DAT_146569c80;
extern const void* DAT_146569c88;
extern void (*DAT_146569c90)();
extern void (*DAT_146569c98)();
extern void* DAT_146569ca0;
extern unsigned __int64 DAT_146569ca8;
extern char DAT_142e5f088[];
extern char DAT_142e5f0a8[];
void* FUN_141de8710();
void FUN_141de86e0();
void FUN_141de8700();

void FUN_142b00320()
{
	void* pResult = FUN_141de8710();
	DAT_146569c80 = DAT_142e5f088;
	DAT_146569c88 = DAT_142e5f0a8;
	DAT_146569c90 = FUN_141de86e0;
	DAT_146569c98 = FUN_141de8700;
	DAT_146569ca0 = pResult;
	DAT_146569ca8 = 0xb0;
}
}   // namespace f4m_142b00320

// @f4 0x142b00380
namespace f4m_142b00380 {
extern unsigned char DAT_142e5f230[];
extern unsigned char DAT_142e5f280[];
extern unsigned char DAT_146569d30[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b00380()
{
    FUN_1414ff350(DAT_146569d30, "hkpPrismaticConstraintDataAtoms", 0, 256, 0, 0, DAT_142e5f230, 1, DAT_142e5f280, 7, 0, 0, 0, 0);
}
}   // namespace f4m_142b00380

// @f4 0x142b003f0
namespace f4m_142b003f0 {
extern unsigned char DAT_142e5f258[];
extern unsigned char DAT_145b0bad0[];
extern unsigned char DAT_146569ce0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b003f0()
{
    FUN_1414ff350(DAT_146569ce0, "hkpPrismaticConstraintData", DAT_145b0bad0, 288, 0, 0, 0, 0, DAT_142e5f258, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b003f0

// @f4 0x142b00460
namespace f4m_142b00460 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* FUN_141de87e0();
void FUN_141de8790();

extern const char* DAT_146569cb0;
extern const char* DAT_146569cb8;
extern void (*DAT_146569cc0)();
extern void* DAT_146569cc8;
extern void* DAT_146569cd0;
extern uint64_t DAT_146569cd8;
extern unsigned char DAT_141de87d0[];

void FUN_142b00460()
{
    void* parent = FUN_141de87e0();
    DAT_146569cd8 = 0x120;
    DAT_146569cb0 = "hkpPrismaticConstraintData";
    DAT_146569cb8 = "!hkpPrismaticConstraintData";
    DAT_146569cc0 = FUN_141de8790;
    DAT_146569cc8 = DAT_141de87d0;
    DAT_146569cd0 = parent;
}
}   // namespace f4m_142b00460

// @f4 0x142b004c0
namespace f4m_142b004c0 {
extern unsigned char DAT_142e5f460[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146569d80[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b004c0()
{
    FUN_1414ff350(DAT_146569d80, "hkbTransformVectorModifierInternalState", DAT_145b06e30, 32, 0, 0, 0, 0, DAT_142e5f460, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b004c0

// @f4 0x142b00530
namespace f4m_142b00530 {
// Havok type registration record.  src: modding community (Havok hkTypeInfo)
struct hkTypeInfo {
    const char* typeName;      // 00
    const char* scopedName;    // 08
    void (*finishLoadedObjectFunction)(void* object, int finishing);  // 10
    void (*cleanupLoadedObjectFunction)(void* object);                // 18
    const void* vtable;        // 20
    uint64_t size;             // 28
};

extern hkTypeInfo DAT_146569dd0;  // hkbTransformVectorModifierInternalState's type info

const void* FUN_141de88c0();
void DAT_141de8890(void* object, int finishing);
void DAT_141de88b0(void* object);

// src: STRING "hkbTransformVectorModifierInternalState" (dynamic initializer of the type's registration record)
void InitHkbTransformVectorModifierInternalStateTypeInfo()
{
    const void* vtable = FUN_141de88c0();
    DAT_146569dd0.typeName = "hkbTransformVectorModifierInternalState";
    DAT_146569dd0.scopedName = "!hkbTransformVectorModifierInternalState";
    DAT_146569dd0.finishLoadedObjectFunction = DAT_141de8890;
    DAT_146569dd0.cleanupLoadedObjectFunction = DAT_141de88b0;
    DAT_146569dd0.vtable = vtable;
    DAT_146569dd0.size = 0x20;
}
}   // namespace f4m_142b00530

// @f4 0x142b00590
namespace f4m_142b00590 {
extern uint64_t DAT_143859e18;
extern uint64_t DAT_143859ed0;
extern uint64_t DAT_143859e10;
extern uint64_t DAT_143859ef8;

// src: REASONED; Copies two static values in order.
void FUN_142b00590() {
    DAT_143859ed0 = DAT_143859e18;
    DAT_143859ef8 = DAT_143859e10;
}
}   // namespace f4m_142b00590

// @f4 0x142b005b0
namespace f4m_142b005b0 {
extern const char DAT_142e5f6f0[];
extern unsigned char DAT_142e5f780[];
extern unsigned char DAT_143859e20[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_146569e00[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, const char*, int64_t, int, uint32_t);

void FUN_142b005b0()
{
    FUN_1414ff350(DAT_146569e00, "hkbTwistModifier", DAT_145b0a110, 160, 0, 0, DAT_142e5f780, 2, DAT_143859e20, 9, DAT_142e5f6f0, 0, 0, 1);
}
}   // namespace f4m_142b005b0

// @f4 0x142b00630
namespace f4m_142b00630 {
extern const void* DAT_146569e50;
extern const void* DAT_146569e58;
extern void (*DAT_146569e60)();
extern void (*DAT_146569e68)();
extern void* DAT_146569e70;
extern unsigned __int64 DAT_146569e78;
extern char DAT_142e5fb78[];
extern char DAT_142e5fb90[];
void* FUN_141de89f0();
void FUN_141de89c0();
void FUN_141de89e0();

void FUN_142b00630()
{
	void* pResult = FUN_141de89f0();
	DAT_146569e50 = DAT_142e5fb78;
	DAT_146569e58 = DAT_142e5fb90;
	DAT_146569e60 = FUN_141de89c0;
	DAT_146569e68 = FUN_141de89e0;
	DAT_146569e70 = pResult;
	DAT_146569e78 = 0xa0;
}
}   // namespace f4m_142b00630

// @f4 0x142b00690
namespace f4m_142b00690 {
extern unsigned char DAT_142e5fbb0[];
extern unsigned char DAT_146569e80[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b00690()
{
    FUN_1414ff350(DAT_146569e80, "hkMotionState", 0, 176, 0, 0, 0, 0, DAT_142e5fbb0, 10, 0, 0, 0, 3);
}
}   // namespace f4m_142b00690

// @f4 0x142b00700
namespace f4m_142b00700 {
extern unsigned char DAT_142e5fd80[];
extern unsigned char DAT_142e5fdd0[];
extern unsigned char DAT_146569ed0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b00700()
{
    FUN_1414ff350(DAT_146569ed0, "hkMultiThreadCheck", 0, 12, 0, 0, DAT_142e5fd80, 2, DAT_142e5fdd0, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b00700

// @f4 0x142b00770
namespace f4m_142b00770 {
extern unsigned char DAT_142e5ff90[];
extern unsigned char DAT_142e5ff40[];
extern unsigned char DAT_146569f70[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142b00770()
{
    FUN_1414ff350(DAT_146569f70, "hkbAiControlControlDataBlendable", 0, 8, 0, 0, 0, 0, DAT_142e5ff40, 2, DAT_142e5ff90, 0, 0, 0);
}
}   // namespace f4m_142b00770

// @f4 0x142b007e0
namespace f4m_142b007e0 {
extern "C" char DAT_142e60000[];
extern "C" char DAT_146569f20[];

extern "C" void* FUN_1414ff350(void* dest, const char* name, void* ptr, int flags,
                               int64_t a5, int a6, int64_t a7, int a8, void* a9,
                               int a10, int64_t a11, int64_t a12, int a13, int a14);

// src: STRING "hkbAiControlControlData" -- registers the AI control behavior data type.
void registerHkbAiControlControlData() {
    FUN_1414ff350(DAT_146569f20, "hkbAiControlControlData", nullptr, 12,
                  0, 0, 0, 0, DAT_142e60000, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b007e0

// @f4 0x142b00840
namespace f4m_142b00840 {
extern const char DAT_142e5ffa0[];
extern unsigned char DAT_142e5fff0[];
extern unsigned char DAT_146569fc0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, void*, int64_t, int, int);

void FUN_142b00840()
{
    FUN_1414ff350(DAT_146569fc0, "hkbAiControlControlDataNonBlendable", 0, 4, 0, 0, 0, 0, DAT_142e5ffa0, 2, DAT_142e5fff0, 0, 0, 0);
}
}   // namespace f4m_142b00840

// @f4 0x142b008b0
namespace f4m_142b008b0 {
extern unsigned char DAT_142e60178[];
extern unsigned char DAT_14656a010[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b008b0()
{
    FUN_1414ff350(DAT_14656a010, "hkPackedVector3", 0, 8, 0, 0, 0, 0, DAT_142e60178, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b008b0

// @f4 0x142b00910
namespace f4m_142b00910 {
// Type descriptions filled in by the registration helper below.
extern uint8_t DAT_14656a060[];
extern uint8_t DAT_142e601a0[];

void FUN_1414ff350(void* dst, const char* name, void* p2, uint32_t size,
                   uint64_t a5, uint32_t a6, uint64_t a7, uint32_t a8,
                   const void* info, uint32_t flags, uint64_t a11, uint64_t a12,
                   uint32_t a13, uint32_t a14);

// src: "hkPackedVector8_3" string in the executable
void RegisterHavokPackedVector8_3()
{
    FUN_1414ff350(&DAT_14656a060, "hkPackedVector8_3", 0, 4,
                  0, 0, 0, 0, &DAT_142e601a0, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b00910

// @f4 0x142b00970
namespace f4m_142b00970 {
void FUN_1414ff350(void* record, const char* name, void* parent, uint32_t size, void* first, int firstCount, void* second, int secondCount, void* third, int thirdCount, void* fourth, void* fifth, int sixthCount, int flags);

extern char DAT_14656a0b0;
extern char DAT_14656a100;

// Static initializer: registers the hkQTransform class description.
void FUN_142b00970()
{
    FUN_1414ff350(&DAT_14656a0b0, "hkQTransform", &DAT_14656a100, 0x20, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2);
}
}   // namespace f4m_142b00970

// @f4 0x142b009d0
namespace f4m_142b009d0 {
extern unsigned char DAT_142e60250[];
extern unsigned char DAT_14656a100[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b009d0()
{
    FUN_1414ff350(DAT_14656a100, "hkQTransformf", 0, 32, 0, 0, 0, 0, DAT_142e60250, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b009d0

// @f4 0x142b00a30
namespace f4m_142b00a30 {
extern const char DAT_142e602c0[];
extern unsigned char DAT_14656a150[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b00a30()
{
    FUN_1414ff350(DAT_14656a150, "hkbContext", 0, 96, 0, 0, 0, 0, DAT_142e602c0, 12, 0, 0, 0, 2);
}
}   // namespace f4m_142b00a30

// @f4 0x142b00aa0
namespace f4m_142b00aa0 {
struct hkClass;
struct hkClassEnum;
struct hkClassMember;
struct hkCustomAttributes;

extern const char DAT_142e60590[]; // "hkbDefaultMessageLog"
extern hkClass DAT_14656a1a0;

void FUN_1414ff350(
    hkClass* thisPtr,
    const char* className,
    const hkClass* parentClass,
    int objectSizeInBytes,
    const hkClass** implementedInterfaces,
    int numImplementedInterfaces,
    const hkClassEnum* declaredEnums,
    int numDeclaredEnums,
    const hkClassMember* declaredMembers,
    int numDeclaredMembers,
    const void* defaults,
    const hkCustomAttributes* attributes,
    uint32_t flags,
    uint32_t version);

// Dynamic initializer for hkbDefaultMessageLogClass // src: PDB 1.10.155
void FUN_142b00aa0(void)
{
    FUN_1414ff350(
        &DAT_14656a1a0,
        DAT_142e60590,
        nullptr,
        1,
        nullptr,
        0,
        nullptr,
        0,
        nullptr,
        0,
        nullptr,
        nullptr,
        0,
        0);
}
}   // namespace f4m_142b00aa0

// @f4 0x142b00b00
namespace f4m_142b00b00 {
extern unsigned char DAT_142e605c0[];
extern unsigned char DAT_14656a1f0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b00b00()
{
    FUN_1414ff350(DAT_14656a1f0, "hkSimpleProperty", 0, 16, 0, 0, 0, 0, DAT_142e605c0, 3, 0, 0, 0, 2);
}
}   // namespace f4m_142b00b00

// @f4 0x142b00b70
namespace f4m_142b00b70 {
extern unsigned char DAT_142e60638[];
extern unsigned char DAT_14656a240[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b00b70()
{
    FUN_1414ff350(DAT_14656a240, "hkSimplePropertyValue", 0, 8, 0, 0, 0, 0, DAT_142e60638, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142b00b70

// @f4 0x142b00be0
namespace f4m_142b00be0 {
extern unsigned char DAT_142e606c0[];
extern unsigned char DAT_14656a290[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b00be0()
{
    FUN_1414ff350(DAT_14656a290, "hkSphere", 0, 16, 0, 0, 0, 0, DAT_142e606c0, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b00be0

// @f4 0x142b00c40
namespace f4m_142b00c40 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass DAT_14656a2e0;
extern const hkClassMember DAT_142e60700[];

hkClass* FUN_1414ff350(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
                      const hkClassInterface* interfaces, int32_t interfaceCount,
                      const hkClassEnum* enums, int32_t enumCount,
                      const hkClassMember* members, int32_t memberCount,
                      const void* defaults, const hkCustomAttributes* attributes,
                      uint32_t flags, int32_t version);

void FUN_142b00c40()
{
    FUN_1414ff350(&DAT_14656a2e0, "hkSweptTransformf", nullptr, 0x50,
                  nullptr, 0, nullptr, 0, DAT_142e60700, 5, nullptr, nullptr, 0, 0);
}
}   // namespace f4m_142b00c40

// @f4 0x142b00ca0
namespace f4m_142b00ca0 {
extern unsigned char DAT_142e607f8[];
extern unsigned char DAT_14656a330[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, uint32_t, int);

void FUN_142b00ca0()
{
    FUN_1414ff350(DAT_14656a330, "hkTraceStreamTitle", 0, 32, 0, 0, 0, 0, DAT_142e607f8, 1, 0, 0, 1, 0);
}
}   // namespace f4m_142b00ca0

// @f4 0x142b00d10
namespace f4m_142b00d10 {
extern unsigned char DAT_142e60850[];
extern unsigned char DAT_14656a380[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b00d10()
{
    FUN_1414ff350(DAT_14656a380, "hkbFootIkControlData", 0, 80, 0, 0, 0, 0, DAT_142e60850, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b00d10

// @f4 0x142b00d80
namespace f4m_142b00d80 {
extern unsigned char DAT_142e60ac0[];
extern unsigned char DAT_146576ae0[];
extern unsigned char DAT_14656a3d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b00d80()
{
    FUN_1414ff350(DAT_14656a3d0, "hkpVelocityConstraintMotor", DAT_146576ae0, 48, 0, 0, 0, 0, DAT_142e60ac0, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b00d80

// @f4 0x142b00df0
namespace f4m_142b00df0 {
extern const char* DAT_14656a420;
extern const char* DAT_14656a428;
extern void* DAT_14656a430;
extern void* DAT_14656a438;
extern void* DAT_14656a440;
extern unsigned __int64 DAT_14656a448;
void* FUN_141de8e20();
void FUN_141de8df0(void* apObject);
void FUN_141de8e10(void* apObject);

void FUN_142b00df0()
{
	void* pType = FUN_141de8e20();
	DAT_14656a420 = "hkpVelocityConstraintMotor";
	DAT_14656a428 = "!hkpVelocityConstraintMotor";
	DAT_14656a430 = FUN_141de8df0;
	DAT_14656a438 = FUN_141de8e10;
	DAT_14656a440 = pType;
	DAT_14656a448 = 0x30;
}
}   // namespace f4m_142b00df0

// @f4 0x142b00e50
namespace f4m_142b00e50 {
extern unsigned char DAT_142e60b88[];
extern unsigned char DAT_14656a450[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b00e50()
{
    FUN_1414ff350(DAT_14656a450, "hkUuid", 0, 16, 0, 0, 0, 0, DAT_142e60b88, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142b00e50

// @f4 0x142b00ec0
namespace f4m_142b00ec0 {
extern unsigned char DAT_142e60ca0[];
extern const char DAT_142e60e80[];
extern unsigned char DAT_14656a4a0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void FUN_142b00ec0()
{
    FUN_1414ff350(DAT_14656a4a0, "hkbFootIkGains", 0, 48, 0, 0, 0, 0, DAT_142e60ca0, 12, DAT_142e60e80, 0, 0, 1);
}
}   // namespace f4m_142b00ec0

// @f4 0x142b00f30
namespace f4m_142b00f30 {
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

// Havok reflection class description.  src: STRING "hkMemoryResourceContainer" (Havok SDK naming)
class hkClass
{
};

extern hkClass             DAT_14656a4f0; // hkMemoryResourceContainerClass
extern hkClass             DAT_14656a690; // its parent class
extern const hkClassMember DAT_142e61a10; // its member table

// hkClass constructor.
void FUN_1414ff350(hkClass* self, const char* className, const hkClass* parentClass, int32_t objectSize,
                   const hkClass** implementedInterfaces, int32_t numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int32_t numDeclaredEnums, const hkClassMember* declaredMembers,
                   int32_t numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                   uint32_t flags, uint32_t version);

// Start-up initialiser of the reflection data for hkMemoryResourceContainer.
void FUN_142b00f30()
{
    FUN_1414ff350(&DAT_14656a4f0, "hkMemoryResourceContainer", &DAT_14656a690, 0x40, NULL, 0, NULL, 0, &DAT_142e61a10,
                  4, NULL, NULL, 0, 1);
}
}   // namespace f4m_142b00f30

// @f4 0x142b00fa0
namespace f4m_142b00fa0 {
extern const char* DAT_14656a540;
extern const char* DAT_14656a548;
extern void* DAT_14656a550;
extern void* DAT_14656a558;
extern void* DAT_14656a560;
extern unsigned __int64 DAT_14656a568;
void* FUN_141de9030();
void FUN_141de9000(void* apObject);
void FUN_141de9020(void* apObject);

void FUN_142b00fa0()
{
	void* pType = FUN_141de9030();
	DAT_14656a540 = "hkMemoryResourceContainer";
	DAT_14656a548 = "!hkMemoryResourceContainer";
	DAT_14656a550 = FUN_141de9000;
	DAT_14656a558 = FUN_141de9020;
	DAT_14656a560 = pType;
	DAT_14656a568 = 0x40;
}
}   // namespace f4m_142b00fa0
