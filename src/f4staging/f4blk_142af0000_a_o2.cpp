// src/f4staging/f4blk_142af0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142afa050
namespace f4m_142afa050 {
extern unsigned char DAT_142e49700[];
extern unsigned char DAT_145b0b200[];
extern unsigned char DAT_146565de0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afa050()
{
    FUN_1414ff350(DAT_146565de0, "hkbBoneIndexArray", DAT_145b0b200, 64, 0, 0, 0, 0, DAT_142e49700, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afa050

// @f4 0x142afa0c0
namespace f4m_142afa0c0 {
extern const char* DAT_146565e30;
extern const char* DAT_146565e38;
extern void* DAT_146565e40;
extern void* DAT_146565e48;
extern void* DAT_146565e50;
extern unsigned __int64 DAT_146565e58;
void* FUN_141de07d0();
void FUN_141de0790(void* apObject);
void FUN_141de07c0(void* apObject);

void FUN_142afa0c0()
{
	void* pType = FUN_141de07d0();
	DAT_146565e30 = "hkbBoneIndexArray";
	DAT_146565e38 = "!hkbBoneIndexArray";
	DAT_146565e40 = FUN_141de0790;
	DAT_146565e48 = FUN_141de07c0;
	DAT_146565e50 = pType;
	DAT_146565e58 = 0x40;
}
}   // namespace f4m_142afa0c0

// @f4 0x142afa120
namespace f4m_142afa120 {
extern unsigned char DAT_142e497a0[];
extern unsigned char DAT_142e49b88[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146565e60[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142afa120()
{
    FUN_1414ff350(DAT_146565e60, "hkbCharacter", DAT_145b06e30, 216, 0, 0, DAT_142e49b88, 1, DAT_142e497a0, 25, 0, 0, 0, 4);
}
}   // namespace f4m_142afa120

// @f4 0x142afa1a0
namespace f4m_142afa1a0 {
// Havok type registration record.  src: Havok SDK naming (hkTypeInfo)
struct hkTypeInfo
{
    const char* typeName;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int32_t finishing);
    void (*cleanupLoadedObject)(void* object);
    const void* vtable;
    size_t      size;
};

extern hkTypeInfo DAT_146565eb0; // hkbCharacterTypeInfo

void        DAT_141de0970(void* object, int32_t finishing);
void        DAT_141de0990(void* object);
const void* FUN_141de09a0(); // returns the hkbCharacter vtable

// Start-up initialiser of the type registration record for hkbCharacter.
void FUN_142afa1a0()
{
    const void* vtable = FUN_141de09a0();
    DAT_146565eb0.typeName = "hkbCharacter";
    DAT_146565eb0.scopedName = "!hkbCharacter";
    DAT_146565eb0.finishLoadedObject = DAT_141de0970;
    DAT_146565eb0.cleanupLoadedObject = DAT_141de0990;
    DAT_146565eb0.vtable = vtable;
    DAT_146565eb0.size = 0xD8;
}
}   // namespace f4m_142afa1a0

// @f4 0x142afa200
namespace f4m_142afa200 {
extern uint64_t DAT_143856830;
extern uint64_t DAT_1438568a0;
extern uint64_t DAT_143856838;
extern uint64_t DAT_1438568c8;

// src: REASONED; Copies two static values in order.
void FUN_142afa200() {
    DAT_1438568a0 = DAT_143856830;
    DAT_1438568c8 = DAT_143856838;
}
}   // namespace f4m_142afa200

// @f4 0x142afa220
namespace f4m_142afa220 {
extern unsigned char DAT_142e49f20[];
extern unsigned char DAT_142e4a100[];
extern unsigned char DAT_143856840[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_146565ee0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142afa220()
{
    FUN_1414ff350(DAT_146565ee0, "hkbCharacterControllerModifier", DAT_145b0a110, 176, 0, 0, DAT_142e49f20, 2, DAT_143856840, 10, DAT_142e4a100, 0, 0, 1);
}
}   // namespace f4m_142afa220

// @f4 0x142afa2a0
namespace f4m_142afa2a0 {
extern unsigned char DAT_142e49ec0[];
extern unsigned char DAT_142e4a260[];
extern unsigned char DAT_146565f60[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142afa2a0()
{
    FUN_1414ff350(DAT_146565f60, "hkbCharacterControllerModifierControlData", 0, 16, 0, 0, 0, 0, DAT_142e4a260, 4, DAT_142e49ec0, 0, 0, 0);
}
}   // namespace f4m_142afa2a0

// @f4 0x142afa310
namespace f4m_142afa310 {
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

extern hkTypeInfo DAT_146565f30;
const void* FUN_141de0a20();
void DAT_141de09f0(void* object, int finishing);
void DAT_141de0a10(void* object);

// src: string ("hkbCharacterControllerModifier" type info registration)
void InitTypeInfo_hkbCharacterControllerModifier()
{
    const void* vtable = FUN_141de0a20();
    DAT_146565f30.typeName = "hkbCharacterControllerModifier";
    DAT_146565f30.scopedName = "!hkbCharacterControllerModifier";
    DAT_146565f30.finishLoadedObject = DAT_141de09f0;
    DAT_146565f30.cleanupLoadedObject = DAT_141de0a10;
    DAT_146565f30.vtable = vtable;
    DAT_146565f30.size = 0xb0;
}
}   // namespace f4m_142afa310

// @f4 0x142afa370
namespace f4m_142afa370 {
struct hkClassMember_142afa370;

// src: modding community (Havok hkClass)
struct hkClass_142afa370
{
    void FUN_1414ff350(const char* className, const hkClass_142afa370* parent, int32_t objectSize, const void* interfaces,
                       int32_t numInterfaces, const void* enums, int32_t numEnums, const hkClassMember_142afa370* members,
                       int32_t numMembers, const void* defaults, const void* attributes, uint32_t flags, int32_t version); // constructor

    uint8_t unk00[0x50];
};

extern hkClass_142afa370             DAT_146565fb0;
extern const hkClass_142afa370       DAT_145b06e30; // the parent class
extern const hkClassMember_142afa370 DAT_142e4ada0[3];

// Static initialiser: the class description of hkbCharacterControllerModifierInternalState.
void FUN_142afa370()
{
    DAT_146565fb0.FUN_1414ff350("hkbCharacterControllerModifierInternalState", &DAT_145b06e30, 0x30, NULL, 0, NULL, 0, DAT_142e4ada0, 3, NULL, NULL, 0, 0);
}
}   // namespace f4m_142afa370

// @f4 0x142afa3e0
namespace f4m_142afa3e0 {
extern const char* DAT_146566000;
extern const char* DAT_146566008;
extern void* DAT_146566010;
extern void* DAT_146566018;
extern void* DAT_146566020;
extern unsigned __int64 DAT_146566028;
void* FUN_141de0ae0();
void FUN_141de0ab0(void* apObject);
void FUN_141de0ad0(void* apObject);

void FUN_142afa3e0()
{
	void* pType = FUN_141de0ae0();
	DAT_146566000 = "hkbCharacterControllerModifierInternalState";
	DAT_146566008 = "!hkbCharacterControllerModifierInternalState";
	DAT_146566010 = FUN_141de0ab0;
	DAT_146566018 = FUN_141de0ad0;
	DAT_146566020 = pType;
	DAT_146566028 = 0x30;
}
}   // namespace f4m_142afa3e0

// @f4 0x142afa440
namespace f4m_142afa440 {
extern unsigned char DAT_142e4af70[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146566030[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142afa440()
{
    FUN_1414ff350(DAT_146566030, "hkbCharacterSetup", DAT_145b06e30, 104, 0, 0, 0, 0, DAT_142e4af70, 10, 0, 0, 0, 2);
}
}   // namespace f4m_142afa440

// @f4 0x142afa4b0
namespace f4m_142afa4b0 {
extern const void* DAT_146566080;
extern const void* DAT_146566088;
extern void (*DAT_146566090)();
extern void (*DAT_146566098)();
extern void* DAT_1465660a0;
extern unsigned __int64 DAT_1465660a8;
extern char DAT_142e4b100[];
extern char DAT_142e4b118[];
void* FUN_141de0c10();
void FUN_141de0be0();
void FUN_141de0c00();

void FUN_142afa4b0()
{
	void* pResult = FUN_141de0c10();
	DAT_146566080 = DAT_142e4b100;
	DAT_146566088 = DAT_142e4b118;
	DAT_146566090 = FUN_141de0be0;
	DAT_146566098 = FUN_141de0c00;
	DAT_1465660a0 = pResult;
	DAT_1465660a8 = 0x68;
}
}   // namespace f4m_142afa4b0

// @f4 0x142afa510
namespace f4m_142afa510 {
extern unsigned char DAT_142e4b130[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_1465660b0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afa510()
{
    FUN_1414ff350(DAT_1465660b0, "hkbClipGeneratorInternalState", DAT_145b06e30, 112, 0, 0, 0, 0, DAT_142e4b130, 9, 0, 0, 0, 0);
}
}   // namespace f4m_142afa510

// @f4 0x142afa580
namespace f4m_142afa580 {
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

extern hkTypeInfo DAT_146566100;
const void* FUN_141de0c80();
void DAT_141de0c50(void* object, int finishing);
void DAT_141de0c70(void* object);

// src: string ("hkbClipGeneratorInternalState" type info registration)
void InitTypeInfo_hkbClipGeneratorInternalState()
{
    const void* vtable = FUN_141de0c80();
    DAT_146566100.typeName = "hkbClipGeneratorInternalState";
    DAT_146566100.scopedName = "!hkbClipGeneratorInternalState";
    DAT_146566100.finishLoadedObject = DAT_141de0c50;
    DAT_146566100.cleanupLoadedObject = DAT_141de0c70;
    DAT_146566100.vtable = vtable;
    DAT_146566100.size = 0x70;
}
}   // namespace f4m_142afa580

// @f4 0x142afa5e0
namespace f4m_142afa5e0 {
extern unsigned char DAT_142e4b4c0[];
extern const char DAT_142e4b630[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_146566130[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, int);

void FUN_142afa5e0()
{
    FUN_1414ff350(DAT_146566130, "hkbCombineTransformsModifier", DAT_145b0a110, 208, 0, 0, 0, 0, DAT_142e4b4c0, 9, DAT_142e4b630, 0, 0, 0);
}
}   // namespace f4m_142afa5e0

// @f4 0x142afa650
namespace f4m_142afa650 {
extern const void* DAT_146566180;
extern const void* DAT_146566188;
extern void (*DAT_146566190)();
extern void (*DAT_146566198)();
extern void* DAT_1465661a0;
extern unsigned __int64 DAT_1465661a8;
extern char DAT_142e4b980[];
extern char DAT_142e4b9a0[];
void* FUN_141de0d10();
void FUN_141de0ce0();
void FUN_141de0d00();

void FUN_142afa650()
{
	void* pResult = FUN_141de0d10();
	DAT_146566180 = DAT_142e4b980;
	DAT_146566188 = DAT_142e4b9a0;
	DAT_146566190 = FUN_141de0ce0;
	DAT_146566198 = FUN_141de0d00;
	DAT_1465661a0 = pResult;
	DAT_1465661a8 = 0xd0;
}
}   // namespace f4m_142afa650

// @f4 0x142afa6b0
namespace f4m_142afa6b0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass DAT_1465661b0;
extern const hkClass DAT_145b06e30;
extern const hkClassMember DAT_142e4b9c0;

hkClass* FUN_1414ff350(hkClass* type, const char* name, const hkClass* parent,
    int objectSize, const hkClassInterface* interfaces, int interfaceCount,
    const hkClassEnum* enums, int enumCount, const hkClassMember* members,
    int memberCount, const void* defaults, const hkCustomAttributes* attributes,
    uint32_t flags, int version);

void FUN_142afa6b0() {
    FUN_1414ff350(&DAT_1465661b0, "hkbCombineTransformsModifierInternalState",
        &DAT_145b06e30, 0x30, 0, 0, 0, 0, &DAT_142e4b9c0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142afa6b0

// @f4 0x142afa720
namespace f4m_142afa720 {
extern const char* DAT_146566200;
extern const char* DAT_146566208;
extern void* DAT_146566210;
extern void* DAT_146566218;
extern void* DAT_146566220;
extern unsigned __int64 DAT_146566228;
void* FUN_141de0d80();
void FUN_141de0d50(void* apObject);
void FUN_141de0d70(void* apObject);

void FUN_142afa720()
{
	void* pType = FUN_141de0d80();
	DAT_146566200 = "hkbCombineTransformsModifierInternalState";
	DAT_146566208 = "!hkbCombineTransformsModifierInternalState";
	DAT_146566210 = FUN_141de0d50;
	DAT_146566218 = FUN_141de0d70;
	DAT_146566220 = pType;
	DAT_146566228 = 0x30;
}
}   // namespace f4m_142afa720

// @f4 0x142afa780
namespace f4m_142afa780 {
extern uint64_t DAT_143856ae0;
extern uint64_t DAT_143856b78;

void FUN_142afa780()
{
    DAT_143856b78 = DAT_143856ae0;
}
}   // namespace f4m_142afa780

// @f4 0x142afa790
namespace f4m_142afa790 {
extern const char DAT_142e4bc30[];
extern unsigned char DAT_143856af0[];
extern unsigned char DAT_145b0bad0[];
extern unsigned char DAT_146566260[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, const char*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afa790()
{
    FUN_1414ff350(DAT_146566260, "hkpPointToPathConstraintData", DAT_145b0bad0, 208, 0, 0, DAT_142e4bc30, 1, DAT_143856af0, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142afa790

// @f4 0x142afa800
namespace f4m_142afa800 {
extern const void* DAT_146566230;
extern const void* DAT_146566238;
extern void (*DAT_146566240)();
extern void (*DAT_146566248)();
extern void* DAT_146566250;
extern unsigned __int64 DAT_146566258;
extern char DAT_142e4bd60[];
extern char DAT_142e4bd80[];
void* FUN_141de0ee0();
void FUN_141de0e80();
void FUN_141de0ed0();

void FUN_142afa800()
{
	void* pResult = FUN_141de0ee0();
	DAT_146566230 = DAT_142e4bd60;
	DAT_146566238 = DAT_142e4bd80;
	DAT_146566240 = FUN_141de0e80;
	DAT_146566248 = FUN_141de0ed0;
	DAT_146566250 = pResult;
	DAT_146566258 = 0xd0;
}
}   // namespace f4m_142afa800

// @f4 0x142afa860
namespace f4m_142afa860 {
extern unsigned char DAT_142e4bda0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146566300[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142afa860()
{
    FUN_1414ff350(DAT_146566300, "hkbCompiledExpressionSet", DAT_145b06e30, 56, 0, 0, 0, 0, DAT_142e4bda0, 3, 0, 0, 0, 1);
}
}   // namespace f4m_142afa860

// @f4 0x142afa8d0
namespace f4m_142afa8d0 {
extern unsigned char DAT_142e4c160[];
extern unsigned char DAT_143856bd0[];
extern unsigned char DAT_1465662b0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afa8d0()
{
    FUN_1414ff350(DAT_1465662b0, "hkbCompiledExpressionSetToken", 0, 8, 0, 0, DAT_142e4c160, 2, DAT_143856bd0, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142afa8d0

// @f4 0x142afa940
namespace f4m_142afa940 {
extern const void* DAT_146566350;
extern const void* DAT_146566358;
extern void (*DAT_146566360)();
extern void (*DAT_146566368)();
extern void* DAT_146566370;
extern unsigned __int64 DAT_146566378;
extern char DAT_142dddab0[];
extern char DAT_142e4c4c0[];
void* FUN_141de1020();
void FUN_141de0ff0();
void FUN_141de1010();

void FUN_142afa940()
{
	void* pResult = FUN_141de1020();
	DAT_146566350 = DAT_142dddab0;
	DAT_146566358 = DAT_142e4c4c0;
	DAT_146566360 = FUN_141de0ff0;
	DAT_146566368 = FUN_141de1010;
	DAT_146566370 = pResult;
	DAT_146566378 = 0x38;
}
}   // namespace f4m_142afa940

// @f4 0x142afa9a0
namespace f4m_142afa9a0 {
extern uint64_t DAT_143856bc8;
extern uint64_t DAT_143856c08;
extern uint64_t DAT_143856bc0;
extern uint64_t DAT_143856c30;

// src: REASONED; Copies two static values in order.
void FUN_142afa9a0() {
    DAT_143856c08 = DAT_143856bc8;
    DAT_143856c30 = DAT_143856bc0;
}
}   // namespace f4m_142afa9a0

// @f4 0x142afa9c0
namespace f4m_142afa9c0 {
extern unsigned char DAT_142e4c4e0[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_146566380[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afa9c0()
{
    FUN_1414ff350(DAT_146566380, "hkbComputeDirectionModifier", DAT_145b0a110, 160, 0, 0, 0, 0, DAT_142e4c4e0, 11, 0, 0, 0, 0);
}
}   // namespace f4m_142afa9c0

// @f4 0x142afaa30
namespace f4m_142afaa30 {
extern const void* DAT_1465663d0;
extern const void* DAT_1465663d8;
extern void (*DAT_1465663e0)();
extern void (*DAT_1465663e8)();
extern void* DAT_1465663f0;
extern unsigned __int64 DAT_1465663f8;
extern char DAT_142e4cc80[];
extern char DAT_142e4cca0[];
void* FUN_141de10f0();
void FUN_141de10c0();
void FUN_141de10e0();

void FUN_142afaa30()
{
	void* pResult = FUN_141de10f0();
	DAT_1465663d0 = DAT_142e4cc80;
	DAT_1465663d8 = DAT_142e4cca0;
	DAT_1465663e0 = FUN_141de10c0;
	DAT_1465663e8 = FUN_141de10e0;
	DAT_1465663f0 = pResult;
	DAT_1465663f8 = 0xa0;
}
}   // namespace f4m_142afaa30

// @f4 0x142afaa90
namespace f4m_142afaa90 {
extern unsigned char DAT_142e4ce10[];
extern unsigned char DAT_142e4ce60[];
extern unsigned char DAT_146566430[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142afaa90()
{
    FUN_1414ff350(DAT_146566430, "hkpHingeConstraintDataAtoms", 0, 192, 0, 0, DAT_142e4ce10, 1, DAT_142e4ce60, 4, 0, 0, 0, 1);
}
}   // namespace f4m_142afaa90

// @f4 0x142afab00
namespace f4m_142afab00 {
extern unsigned char DAT_142e4ce38[];
extern unsigned char DAT_145b0bad0[];
extern unsigned char DAT_146566480[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afab00()
{
    FUN_1414ff350(DAT_146566480, "hkpHingeConstraintData", DAT_145b0bad0, 224, 0, 0, 0, 0, DAT_142e4ce38, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afab00

// @f4 0x142afab70
namespace f4m_142afab70 {
typedef void (*FinishLoadedObject)(void* object, int finishing);
typedef void (*CleanupLoadedObject)(void* object);

struct TypeInfo
{
    const char* name;
    const char* scopedName;
    FinishLoadedObject finish;
    CleanupLoadedObject cleanup;
    const void* vtable;
    size_t objectSize;

    TypeInfo(const char* typeName, const char* typeScopedName,
             FinishLoadedObject finishObject, CleanupLoadedObject cleanupObject,
             const void* typeVtable, size_t size)
        : name(typeName), scopedName(typeScopedName), finish(finishObject),
          cleanup(cleanupObject), vtable(typeVtable), objectSize(size)
    {
    }
};

extern TypeInfo DAT_146566400;
void FUN_141de1160(void* object, int finishing);
void DAT_141de1190(void* object);
const void* FUN_141de11a0();

void FUN_142afab70()
{
    DAT_146566400.TypeInfo::TypeInfo("hkpHingeConstraintData", "!hkpHingeConstraintData",
                                    FUN_141de1160, DAT_141de1190, FUN_141de11a0(), 0xe0);
}
}   // namespace f4m_142afab70

// @f4 0x142afabd0
namespace f4m_142afabd0 {
extern unsigned char DAT_142e4cf60[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_1465664d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afabd0()
{
    FUN_1414ff350(DAT_1465664d0, "hkbComputeDirectionModifierInternalState", DAT_145b06e30, 48, 0, 0, 0, 0, DAT_142e4cf60, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142afabd0

// @f4 0x142afac40
namespace f4m_142afac40 {
extern const char* DAT_146566520;
extern const char* DAT_146566528;
extern void* DAT_146566530;
extern void* DAT_146566538;
extern void* DAT_146566540;
extern unsigned __int64 DAT_146566548;
void* FUN_141de1270();
void FUN_141de1240(void* apObject);
void FUN_141de1260(void* apObject);

void FUN_142afac40()
{
	void* pType = FUN_141de1270();
	DAT_146566520 = "hkbComputeDirectionModifierInternalState";
	DAT_146566528 = "!hkbComputeDirectionModifierInternalState";
	DAT_146566530 = FUN_141de1240;
	DAT_146566538 = FUN_141de1260;
	DAT_146566540 = pType;
	DAT_146566548 = 0x30;
}
}   // namespace f4m_142afac40

// @f4 0x142afaca0
namespace f4m_142afaca0 {
extern unsigned char DAT_142e4d170[];
extern unsigned char DAT_142e4d1e8[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_146566550[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142afaca0()
{
    FUN_1414ff350(DAT_146566550, "hkbComputeRotationFromAxisAngleModifier", DAT_145b0a110, 144, 0, 0, 0, 0, DAT_142e4d170, 3, DAT_142e4d1e8, 0, 0, 0);
}
}   // namespace f4m_142afaca0

// @f4 0x142afad10
namespace f4m_142afad10 {
extern const void* DAT_1465665a0;
extern const void* DAT_1465665a8;
extern void (*DAT_1465665b0)();
extern void (*DAT_1465665b8)();
extern void* DAT_1465665c0;
extern unsigned __int64 DAT_1465665c8;
extern char DAT_142e4d280[];
extern char DAT_142e4d2a8[];
void* FUN_141de13a0();
void FUN_141de1370();
void FUN_141de1390();

void FUN_142afad10()
{
	void* pResult = FUN_141de13a0();
	DAT_1465665a0 = DAT_142e4d280;
	DAT_1465665a8 = DAT_142e4d2a8;
	DAT_1465665b0 = FUN_141de1370;
	DAT_1465665b8 = FUN_141de1390;
	DAT_1465665c0 = pResult;
	DAT_1465665c8 = 0x90;
}
}   // namespace f4m_142afad10

// @f4 0x142afad70
namespace f4m_142afad70 {
extern unsigned char DAT_142e4d2d8[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_1465665d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afad70()
{
    FUN_1414ff350(DAT_1465665d0, "hkbComputeRotationFromAxisAngleModifierInternalState", DAT_145b06e30, 32, 0, 0, 0, 0, DAT_142e4d2d8, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afad70

// @f4 0x142afade0
namespace f4m_142afade0 {
extern const char* DAT_146566620;
extern const char* DAT_146566628;
extern void* DAT_146566630;
extern void* DAT_146566638;
extern void* DAT_146566640;
extern unsigned __int64 DAT_146566648;
void* FUN_141de1410();
void FUN_141de13e0(void* apObject);
void FUN_141de1400(void* apObject);

void FUN_142afade0()
{
	void* pType = FUN_141de1410();
	DAT_146566620 = "hkbComputeRotationFromAxisAngleModifierInternalState";
	DAT_146566628 = "!hkbComputeRotationFromAxisAngleModifierInternalState";
	DAT_146566630 = FUN_141de13e0;
	DAT_146566638 = FUN_141de1400;
	DAT_146566640 = pType;
	DAT_146566648 = 0x20;
}
}   // namespace f4m_142afade0

// @f4 0x142afae40
namespace f4m_142afae40 {
extern unsigned char DAT_142e4d520[];
extern unsigned char DAT_142e4d640[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_146566650[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142afae40()
{
    FUN_1414ff350(DAT_146566650, "hkbComputeRotationToTargetModifier", DAT_145b0a110, 208, 0, 0, 0, 0, DAT_142e4d520, 7, DAT_142e4d640, 0, 0, 0);
}
}   // namespace f4m_142afae40

// @f4 0x142afaeb0
namespace f4m_142afaeb0 {
extern const void* DAT_1465666a0;
extern const void* DAT_1465666a8;
extern void (*DAT_1465666b0)();
extern void (*DAT_1465666b8)();
extern void* DAT_1465666c0;
extern unsigned __int64 DAT_1465666c8;
extern char DAT_142e4d868[];
extern char DAT_142e4d890[];
void* FUN_141de1540();
void FUN_141de1510();
void FUN_141de1530();

void FUN_142afaeb0()
{
	void* pResult = FUN_141de1540();
	DAT_1465666a0 = DAT_142e4d868;
	DAT_1465666a8 = DAT_142e4d890;
	DAT_1465666b0 = FUN_141de1510;
	DAT_1465666b8 = FUN_141de1530;
	DAT_1465666c0 = pResult;
	DAT_1465666c8 = 0xd0;
}
}   // namespace f4m_142afaeb0

// @f4 0x142afaf10
namespace f4m_142afaf10 {
extern unsigned char DAT_142e4d8b8[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_1465666d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afaf10()
{
    FUN_1414ff350(DAT_1465666d0, "hkbComputeRotationToTargetModifierInternalState", DAT_145b06e30, 32, 0, 0, 0, 0, DAT_142e4d8b8, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afaf10

// @f4 0x142afaf80
namespace f4m_142afaf80 {
struct ReflectionType
{
    const char* name;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int32_t finishing);
    void (*cleanupObject)(void* object);
    const void* vtable;
    size_t size;
};

extern ReflectionType DAT_146566720;

void FUN_141de1580(void* object, int32_t finishing);
void FUN_141de15a0(void* object);
const void* FUN_141de15b0();

void FUN_142afaf80()
{
    const void* vtable = FUN_141de15b0();
    DAT_146566720.name = "hkbComputeRotationToTargetModifierInternalState";
    DAT_146566720.scopedName = "!hkbComputeRotationToTargetModifierInternalState";
    DAT_146566720.finishLoadedObject = FUN_141de1580;
    DAT_146566720.cleanupObject = FUN_141de15a0;
    DAT_146566720.vtable = vtable;
    DAT_146566720.size = 32;
}
}   // namespace f4m_142afaf80

// @f4 0x142afafe0
namespace f4m_142afafe0 {
extern unsigned char DAT_142e4d970[];
extern const char DAT_142e4df10[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_146566750[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void FUN_142afafe0()
{
    FUN_1414ff350(DAT_146566750, "hkbDampingModifier", DAT_145b0a110, 192, 0, 0, 0, 0, DAT_142e4d970, 13, DAT_142e4df10, 0, 0, 1);
}
}   // namespace f4m_142afafe0
