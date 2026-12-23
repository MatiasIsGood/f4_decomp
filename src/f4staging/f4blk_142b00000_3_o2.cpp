// src/f4staging/f4blk_142b00000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142b03060
namespace f4m_142b03060 {
extern const char* DAT_14656baa0;
extern const char* DAT_14656baa8;
extern void* DAT_14656bab0;
extern void* DAT_14656bab8;
extern void* DAT_14656bac0;
extern unsigned __int64 DAT_14656bac8;
void* FUN_141deaae0();
void FUN_141deaaa0(void* apObject);
void FUN_141deaad0(void* apObject);

void FUN_142b03060()
{
	void* pType = FUN_141deaae0();
	DAT_14656baa0 = "hkbEventRaisedInfo";
	DAT_14656baa8 = "!hkbEventRaisedInfo";
	DAT_14656bab0 = FUN_141deaaa0;
	DAT_14656bab8 = FUN_141deaad0;
	DAT_14656bac0 = pType;
	DAT_14656bac8 = 0x30;
}
}   // namespace f4m_142b03060

// @f4 0x142b030c0
namespace f4m_142b030c0 {
extern unsigned char DAT_142e66250[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656bad0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b030c0()
{
    FUN_1414ff350(DAT_14656bad0, "hkbLinkedSymbolInfo", DAT_145b06e30, 48, 0, 0, 0, 0, DAT_142e66250, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b030c0

// @f4 0x142b03130
namespace f4m_142b03130 {
extern const char* DAT_14656bb20;
extern const char* DAT_14656bb28;
extern void* DAT_14656bb30;
extern void* DAT_14656bb38;
extern void* DAT_14656bb40;
extern unsigned __int64 DAT_14656bb48;
void* FUN_141deab40();
void FUN_141deab10(void* apObject);
void FUN_141deab30(void* apObject);

void FUN_142b03130()
{
	void* pType = FUN_141deab40();
	DAT_14656bb20 = "hkbLinkedSymbolInfo";
	DAT_14656bb28 = "!hkbLinkedSymbolInfo";
	DAT_14656bb30 = FUN_141deab10;
	DAT_14656bb38 = FUN_141deab30;
	DAT_14656bb40 = pType;
	DAT_14656bb48 = 0x30;
}
}   // namespace f4m_142b03130

// @f4 0x142b03190
namespace f4m_142b03190 {
struct hkClass_142b03190
{
    void FUN_1414ff350(const char* name, const hkClass_142b03190* parent, int objectSize,
                       const void* interfaces, int numInterfaces, const void* enums, int numEnums,
                       const void* members, int numMembers, const void* defaults,
                       const void* attributes, uint32_t flags, int version);
};

extern hkClass_142b03190 DAT_14656bb50;
extern hkClass_142b03190 DAT_145b06e30;
extern char DAT_142e662a0;

void FUN_142b03190()
{
    DAT_14656bb50.FUN_1414ff350("hkbRaiseEventCommand", &DAT_145b06e30, 0x20,
                                0, 0, 0, 0, &DAT_142e662a0, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b03190

// @f4 0x142b03200
namespace f4m_142b03200 {
extern const char* DAT_14656bba0;
extern const char* DAT_14656bba8;
extern void* DAT_14656bbb0;
extern void* DAT_14656bbb8;
extern void* DAT_14656bbc0;
extern unsigned __int64 DAT_14656bbc8;
void* FUN_141deab80();
void FUN_141deab50(void* apObject);
void FUN_141deab70(void* apObject);

void FUN_142b03200()
{
	void* pType = FUN_141deab80();
	DAT_14656bba0 = "hkbRaiseEventCommand";
	DAT_14656bba8 = "!hkbRaiseEventCommand";
	DAT_14656bbb0 = FUN_141deab50;
	DAT_14656bbb8 = FUN_141deab70;
	DAT_14656bbc0 = pType;
	DAT_14656bbc8 = 0x20;
}
}   // namespace f4m_142b03200

// @f4 0x142b03260
namespace f4m_142b03260 {
extern unsigned char DAT_142e65e88[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656bbd0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b03260()
{
    FUN_1414ff350(DAT_14656bbd0, "hkbRebuildScriptsCommand", DAT_145b06e30, 24, 0, 0, 0, 0, DAT_142e65e88, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b03260

// @f4 0x142b032d0
namespace f4m_142b032d0 {
extern const char* DAT_14656bc20;
extern const char* DAT_14656bc28;
extern void* DAT_14656bc30;
extern void* DAT_14656bc38;
extern void* DAT_14656bc40;
extern unsigned __int64 DAT_14656bc48;
void* FUN_141deabc0();
void FUN_141deab90(void* apObject);
void FUN_141deabb0(void* apObject);

void FUN_142b032d0()
{
	void* pType = FUN_141deabc0();
	DAT_14656bc20 = "hkbRebuildScriptsCommand";
	DAT_14656bc28 = "!hkbRebuildScriptsCommand";
	DAT_14656bc30 = FUN_141deab90;
	DAT_14656bc38 = FUN_141deabb0;
	DAT_14656bc40 = pType;
	DAT_14656bc48 = 0x18;
}
}   // namespace f4m_142b032d0

// @f4 0x142b03330
namespace f4m_142b03330 {
extern unsigned char DAT_142e65720[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656bc50[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b03330()
{
    FUN_1414ff350(DAT_14656bc50, "hkbSetBehaviorCommand", DAT_145b06e30, 72, 0, 0, 0, 0, DAT_142e65720, 7, 0, 0, 0, 1);
}
}   // namespace f4m_142b03330

// @f4 0x142b033a0
namespace f4m_142b033a0 {
extern const char* DAT_14656bca0;
extern const char* DAT_14656bca8;
extern void* DAT_14656bcb0;
extern void* DAT_14656bcb8;
extern void* DAT_14656bcc0;
extern unsigned __int64 DAT_14656bcc8;
void* FUN_141deac00();
void FUN_141deabd0(void* apObject);
void FUN_141deabf0(void* apObject);

void FUN_142b033a0()
{
	void* pType = FUN_141deac00();
	DAT_14656bca0 = "hkbSetBehaviorCommand";
	DAT_14656bca8 = "!hkbSetBehaviorCommand";
	DAT_14656bcb0 = FUN_141deabd0;
	DAT_14656bcb8 = FUN_141deabf0;
	DAT_14656bcc0 = pType;
	DAT_14656bcc8 = 0x48;
}
}   // namespace f4m_142b033a0

// @f4 0x142b03400
namespace f4m_142b03400 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass DAT_14656bcd0;
extern const hkClass DAT_145b06e30;
extern const hkClassMember DAT_142e65860[];

hkClass* FUN_1414ff350(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
                      const hkClassInterface* interfaces, int32_t interfaceCount,
                      const hkClassEnum* enums, int32_t enumCount,
                      const hkClassMember* members, int32_t memberCount,
                      const void* defaults, const hkCustomAttributes* attributes,
                      uint32_t flags, int32_t version);

void FUN_142b03400()
{
    FUN_1414ff350(&DAT_14656bcd0, "hkbSetLocalTimeOfClipGeneratorCommand", &DAT_145b06e30, 0x20,
                  0, 0, 0, 0, DAT_142e65860, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b03400

// @f4 0x142b03470
namespace f4m_142b03470 {
extern const char* DAT_14656bd20;
extern const char* DAT_14656bd28;
extern void* DAT_14656bd30;
extern void* DAT_14656bd38;
extern void* DAT_14656bd40;
extern unsigned __int64 DAT_14656bd48;
void* FUN_141deac40();
void FUN_141deac10(void* apObject);
void FUN_141deac30(void* apObject);

void FUN_142b03470()
{
	void* pType = FUN_141deac40();
	DAT_14656bd20 = "hkbSetLocalTimeOfClipGeneratorCommand";
	DAT_14656bd28 = "!hkbSetLocalTimeOfClipGeneratorCommand";
	DAT_14656bd30 = FUN_141deac10;
	DAT_14656bd38 = FUN_141deac30;
	DAT_14656bd40 = pType;
	DAT_14656bd48 = 0x20;
}
}   // namespace f4m_142b03470

// @f4 0x142b034d0
namespace f4m_142b034d0 {
extern unsigned char DAT_142e659a0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656bd50[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b034d0()
{
    FUN_1414ff350(DAT_14656bd50, "hkbSetNodePropertyCommand", DAT_145b06e30, 48, 0, 0, 0, 0, DAT_142e659a0, 5, 0, 0, 0, 1);
}
}   // namespace f4m_142b034d0

// @f4 0x142b03540
namespace f4m_142b03540 {
extern const char* DAT_14656bda0;
extern const char* DAT_14656bda8;
extern void* DAT_14656bdb0;
extern void* DAT_14656bdb8;
extern void* DAT_14656bdc0;
extern unsigned __int64 DAT_14656bdc8;
void* FUN_141deacb0();
void FUN_141deac50(void* apObject);
void FUN_141deaca0(void* apObject);

void FUN_142b03540()
{
	void* pType = FUN_141deacb0();
	DAT_14656bda0 = "hkbSetNodePropertyCommand";
	DAT_14656bda8 = "!hkbSetNodePropertyCommand";
	DAT_14656bdb0 = FUN_141deac50;
	DAT_14656bdb8 = FUN_141deaca0;
	DAT_14656bdc0 = pType;
	DAT_14656bdc8 = 0x30;
}
}   // namespace f4m_142b03540

// @f4 0x142b035a0
namespace f4m_142b035a0 {
class hkClass;
class hkClassMember;

extern hkClass DAT_14656bdd0;                 // hkbSetSelectedCharacterCommand's class
extern hkClass DAT_145b06e30;                 // its parent class
extern const hkClassMember DAT_142e65838[];   // its declared members
// hkClass constructor
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces, const void* declaredEnums,
                   int numDeclaredEnums, const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const void* attributes, uint32_t flags, uint32_t describedVersion);

// src: STRING "hkbSetSelectedCharacterCommand" (dynamic initializer of the class's reflection data)
void InitHkbSetSelectedCharacterCommandClass()
{
    FUN_1414ff350(&DAT_14656bdd0, "hkbSetSelectedCharacterCommand", &DAT_145b06e30, 0x18, nullptr, 0, nullptr, 0,
                  DAT_142e65838, 1, nullptr, nullptr, 0, 0);
}
}   // namespace f4m_142b035a0

// @f4 0x142b03610
namespace f4m_142b03610 {
extern const char* DAT_14656be20;
extern const char* DAT_14656be28;
extern void* DAT_14656be30;
extern void* DAT_14656be38;
extern void* DAT_14656be40;
extern unsigned __int64 DAT_14656be48;
void* FUN_141dead20();
void FUN_141deacf0(void* apObject);
void FUN_141dead10(void* apObject);

void FUN_142b03610()
{
	void* pType = FUN_141dead20();
	DAT_14656be20 = "hkbSetSelectedCharacterCommand";
	DAT_14656be28 = "!hkbSetSelectedCharacterCommand";
	DAT_14656be30 = FUN_141deacf0;
	DAT_14656be38 = FUN_141dead10;
	DAT_14656be40 = pType;
	DAT_14656be48 = 0x18;
}
}   // namespace f4m_142b03610

// @f4 0x142b03670
namespace f4m_142b03670 {
extern unsigned char DAT_14385b0a0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656be50[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b03670()
{
    FUN_1414ff350(DAT_14656be50, "hkbSetWordVariableCommand", DAT_145b06e30, 80, 0, 0, 0, 0, DAT_14385b0a0, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142b03670

// @f4 0x142b036e0
namespace f4m_142b036e0 {
extern void* DAT_1438399f0;
extern void* DAT_14385b150;

void* FUN_142b036e0()
{
    DAT_14385b150 = DAT_1438399f0;
    return DAT_1438399f0;
}
}   // namespace f4m_142b036e0

// @f4 0x142b036f0
namespace f4m_142b036f0 {
extern const void* DAT_14656bea0;
extern const void* DAT_14656bea8;
extern void (*DAT_14656beb0)();
extern void (*DAT_14656beb8)();
extern void* DAT_14656bec0;
extern unsigned __int64 DAT_14656bec8;
extern char DAT_142e67130[];
extern char DAT_142e67150[];
void* FUN_141dead70();
void FUN_141dead30();
void FUN_141dead60();

void FUN_142b036f0()
{
	void* pResult = FUN_141dead70();
	DAT_14656bea0 = DAT_142e67130;
	DAT_14656bea8 = DAT_142e67150;
	DAT_14656beb0 = FUN_141dead30;
	DAT_14656beb8 = FUN_141dead60;
	DAT_14656bec0 = pResult;
	DAT_14656bec8 = 0x50;
}
}   // namespace f4m_142b036f0

// @f4 0x142b03750
namespace f4m_142b03750 {
extern unsigned char DAT_142e658d8[];
extern unsigned char DAT_14385afd8[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656bed0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b03750()
{
    FUN_1414ff350(DAT_14656bed0, "hkbSimulationControlCommand", DAT_145b06e30, 24, 0, 0, DAT_142e658d8, 1, DAT_14385afd8, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b03750

// @f4 0x142b037c0
namespace f4m_142b037c0 {
extern void* DAT_14385ade0;
extern void* DAT_14385afe8;

void* FUN_142b037c0()
{
    DAT_14385afe8 = DAT_14385ade0;
    return DAT_14385ade0;
}
}   // namespace f4m_142b037c0

// @f4 0x142b037d0
namespace f4m_142b037d0 {
void FUN_141deada0(void* object);
void FUN_141deadc0(void* object);
void* FUN_141deadd0();

struct TypeInfo_142b037d0
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142b037d0 DAT_14656bf20;

// Registers the Havok type info for hkbSimulationControlCommand (src: STRING "hkbSimulationControlCommand").
void FUN_142b037d0()
{
    void* classInfo = FUN_141deadd0();
    DAT_14656bf20.name = "hkbSimulationControlCommand";
    DAT_14656bf20.scopedName = "!hkbSimulationControlCommand";
    DAT_14656bf20.finishLoaded = FUN_141deada0;
    DAT_14656bf20.cleanupLoaded = FUN_141deadc0;
    DAT_14656bf20.classInfo = classInfo;
    DAT_14656bf20.size = 0x18;
}
}   // namespace f4m_142b037d0

// @f4 0x142b03830
namespace f4m_142b03830 {
extern unsigned char DAT_14385b078[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656bf50[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b03830()
{
    FUN_1414ff350(DAT_14656bf50, "hkbSimulationStateInfo", DAT_145b06e30, 24, 0, 0, 0, 0, DAT_14385b078, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b03830

// @f4 0x142b038a0
namespace f4m_142b038a0 {
extern void* DAT_14385ac38;
extern void* DAT_14385b088;

void* FUN_142b038a0()
{
    DAT_14385b088 = DAT_14385ac38;
    return DAT_14385ac38;
}
}   // namespace f4m_142b038a0

// @f4 0x142b038b0
namespace f4m_142b038b0 {
// src: Havok 2014.1.0 SDK (hkTypeInfo)
struct hkTypeInfo {
    const char* m_typeName;
    const char* m_scopedName;
    void (*m_finishLoadedObjectFunction)(void*, int);
    void (*m_cleanupLoadedObjectFunction)(void*);
    const void* m_vtable;
    uint64_t m_size;
};

extern hkTypeInfo DAT_14656bfa0;

void FUN_141deade0(void* object, int finishing);
void FUN_141deae00(void* object);
const void* FUN_141deae10();

// Fills in the type information record for hkbSimulationStateInfo at start-up.
void FUN_142b038b0()
{
    const void* vtable = FUN_141deae10();
    DAT_14656bfa0.m_typeName = "hkbSimulationStateInfo";
    DAT_14656bfa0.m_scopedName = "!hkbSimulationStateInfo";
    DAT_14656bfa0.m_finishLoadedObjectFunction = FUN_141deade0;
    DAT_14656bfa0.m_cleanupLoadedObjectFunction = FUN_141deae00;
    DAT_14656bfa0.m_vtable = vtable;
    DAT_14656bfa0.m_size = 0x18;
}
}   // namespace f4m_142b038b0

// @f4 0x142b03910
namespace f4m_142b03910 {
extern char DAT_142e65978[];
extern char DAT_14656bfd0[];
void FUN_1414ff350(void* klass, const char* name, void* parent, int size, void* interfaces, int numInterfaces, void* enums, int numEnums, void* members, int numMembers, void* defaults, void* attributes, uint32_t flags, uint32_t version);

// Registers the reflection class hkbToolNodeType (FUN_1414ff350).
void FUN_142b03910()
{
    FUN_1414ff350(DAT_14656bfd0, "hkbToolNodeType", 0, 1, 0, 0, DAT_142e65978, 1, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b03910

// @f4 0x142b03970
namespace f4m_142b03970 {
extern unsigned char DAT_142e67390[];
extern unsigned char DAT_142e673c0[];
extern unsigned char DAT_14656c020[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b03970()
{
    FUN_1414ff350(DAT_14656c020, "hkpWheelConstraintDataAtoms", 0, 336, 0, 0, DAT_142e67390, 1, DAT_142e673c0, 7, 0, 0, 0, 0);
}
}   // namespace f4m_142b03970

// @f4 0x142b039e0
namespace f4m_142b039e0 {
extern "C" char DAT_142e674e0[];
extern "C" char DAT_145b0bad0[];
extern "C" char DAT_14656c070[];
// src: the "hkpWheelConstraintData" type-name string in the executable.
extern "C" void FUN_1414ff350(void* registry, const char* typeName, const void* typeData, uint32_t typeSize,
    void* a, uint32_t b, void* c, uint32_t d, void* e, uint32_t f, void* g, void* h, uint32_t i, uint32_t j);
void RegisterWheelConstraintDataType()
{
    FUN_1414ff350(&DAT_14656c070, "hkpWheelConstraintData", &DAT_145b0bad0, 0x190,
        nullptr, 0, nullptr, 0, &DAT_142e674e0, 3, nullptr, nullptr, 0, 0);
}
}   // namespace f4m_142b039e0

// @f4 0x142b03a50
namespace f4m_142b03a50 {
extern const char* DAT_14656c0c0;
extern const char* DAT_14656c0c8;
extern void* DAT_14656c0d0;
extern void* DAT_14656c0d8;
extern void* DAT_14656c0e0;
extern unsigned __int64 DAT_14656c0e8;
void* FUN_141dedb10();
void FUN_141dedad0(void* apObject);
void FUN_141dedb00(void* apObject);

void FUN_142b03a50()
{
	void* pType = FUN_141dedb10();
	DAT_14656c0c0 = "hkpWheelConstraintData";
	DAT_14656c0c8 = "!hkpWheelConstraintData";
	DAT_14656c0d0 = FUN_141dedad0;
	DAT_14656c0d8 = FUN_141dedb00;
	DAT_14656c0e0 = pType;
	DAT_14656c0e8 = 0x190;
}
}   // namespace f4m_142b03a50

// @f4 0x142b03ab0
namespace f4m_142b03ab0 {
extern uint64_t DAT_14385b6b0;
extern uint64_t DAT_14385b6d0;
extern uint64_t DAT_14385b6b8;
extern uint64_t DAT_14385b6f8;

// src: REASONED; Copies two static values in order.
void FUN_142b03ab0() {
    DAT_14385b6d0 = DAT_14385b6b0;
    DAT_14385b6f8 = DAT_14385b6b8;
}
}   // namespace f4m_142b03ab0

// @f4 0x142b03ad0
namespace f4m_142b03ad0 {
extern unsigned char DAT_142e67630[];
extern unsigned char DAT_14385b6c0[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_14656c0f0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b03ad0()
{
    FUN_1414ff350(DAT_14656c0f0, "hkbAlignBoneModifier", DAT_145b0a110, 176, 0, 0, DAT_142e67630, 2, DAT_14385b6c0, 11, 0, 0, 0, 0);
}
}   // namespace f4m_142b03ad0

// @f4 0x142b03b40
namespace f4m_142b03b40 {
extern const void* DAT_14656c140;
extern const void* DAT_14656c148;
extern void (*DAT_14656c150)();
extern void (*DAT_14656c158)();
extern void* DAT_14656c160;
extern unsigned __int64 DAT_14656c168;
extern char DAT_142e67858[];
extern char DAT_142e67870[];
void* FUN_141dedc00();
void FUN_141dedbd0();
void FUN_141dedbf0();

void FUN_142b03b40()
{
	void* pResult = FUN_141dedc00();
	DAT_14656c140 = DAT_142e67858;
	DAT_14656c148 = DAT_142e67870;
	DAT_14656c150 = FUN_141dedbd0;
	DAT_14656c158 = FUN_141dedbf0;
	DAT_14656c160 = pResult;
	DAT_14656c168 = 0xb0;
}
}   // namespace f4m_142b03b40

// @f4 0x142b03ba0
namespace f4m_142b03ba0 {
extern unsigned char DAT_142e67888[];
extern unsigned char DAT_145b077a0[];
extern unsigned char DAT_14656c170[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b03ba0()
{
    FUN_1414ff350(DAT_14656c170, "hkbAnimatedSkeletonGenerator", DAT_145b077a0, 144, 0, 0, 0, 0, DAT_142e67888, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b03ba0

// @f4 0x142b03c10
namespace f4m_142b03c10 {
extern const void* DAT_14656c1c0;
extern const void* DAT_14656c1c8;
extern void (*DAT_14656c1d0)();
extern void (*DAT_14656c1d8)();
extern void* DAT_14656c1e0;
extern unsigned __int64 DAT_14656c1e8;
extern char DAT_142e678c8[];
extern char DAT_142e678e8[];
void* FUN_141dedc70();
void FUN_141dedc40();
void FUN_141dedc60();

void FUN_142b03c10()
{
	void* pResult = FUN_141dedc70();
	DAT_14656c1c0 = DAT_142e678c8;
	DAT_14656c1c8 = DAT_142e678e8;
	DAT_14656c1d0 = FUN_141dedc40;
	DAT_14656c1d8 = FUN_141dedc60;
	DAT_14656c1e0 = pResult;
	DAT_14656c1e8 = 0x90;
}
}   // namespace f4m_142b03c10

// @f4 0x142b03c70
namespace f4m_142b03c70 {
extern char DAT_14656c1f0;
extern char DAT_145b07eb0;
extern char DAT_142e67970;
extern char DAT_142e679c0;

extern void FUN_1414ff350(char*, const char*, char*, int,
                           void*, int, void*, int, void*, int,
                           void*, void*, int, int);

void FUN_142b03c70()
{
    FUN_1414ff350(&DAT_14656c1f0, "hkbCameraShakeEventPayload", &DAT_145b07eb0, 0x18,
                  0, 0, 0, 0,
                  &DAT_142e67970, 2,
                  &DAT_142e679c0, 0, 0, 0);
}
}   // namespace f4m_142b03c70

// @f4 0x142b03ce0
namespace f4m_142b03ce0 {
struct HavokTypeInfo
{
    const char* name;
    const char* scopedName;
    void (*finish)(void* object, int finishing);
    void (*cleanup)(void* object);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo DAT_14656c240;
void DAT_141dedcb0(void* object, int finishing);
void DAT_141dedcd0(void* object);
const void* FUN_141dedce0();

void FUN_142b03ce0()
{
    const void* payloadVtable = FUN_141dedce0();
    DAT_14656c240.name = "hkbCameraShakeEventPayload";
    DAT_14656c240.scopedName = "!hkbCameraShakeEventPayload";
    DAT_14656c240.finish = DAT_141dedcb0;
    DAT_14656c240.cleanup = DAT_141dedcd0;
    DAT_14656c240.vtable = payloadVtable;
    DAT_14656c240.objectSize = 0x18;
}
}   // namespace f4m_142b03ce0

// @f4 0x142b03d40
namespace f4m_142b03d40 {
extern unsigned char DAT_142e67ab0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656c270[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b03d40()
{
    FUN_1414ff350(DAT_14656c270, "hkbClientCharacterState", DAT_145b06e30, 288, 0, 0, 0, 0, DAT_142e67ab0, 21, 0, 0, 0, 2);
}
}   // namespace f4m_142b03d40

// @f4 0x142b03db0
namespace f4m_142b03db0 {
extern const char* DAT_14656c2c0;
extern const char* DAT_14656c2c8;
extern void* DAT_14656c2d0;
extern void* DAT_14656c2d8;
extern void* DAT_14656c2e0;
extern unsigned __int64 DAT_14656c2e8;
void* FUN_141dede10();
void FUN_141dedde0(void* apObject);
void FUN_141dede00(void* apObject);

void FUN_142b03db0()
{
	void* pType = FUN_141dede10();
	DAT_14656c2c0 = "hkbClientCharacterState";
	DAT_14656c2c8 = "!hkbClientCharacterState";
	DAT_14656c2d0 = FUN_141dedde0;
	DAT_14656c2d8 = FUN_141dede00;
	DAT_14656c2e0 = pType;
	DAT_14656c2e8 = 0x120;
}
}   // namespace f4m_142b03db0

// @f4 0x142b03e10
namespace f4m_142b03e10 {
extern unsigned char DAT_142e67ed0[];
extern unsigned char DAT_142e67f48[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_14656c2f0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142b03e10()
{
    FUN_1414ff350(DAT_14656c2f0, "hkbComputeWorldFromModelModifier", DAT_145b0a110, 96, 0, 0, 0, 0, DAT_142e67ed0, 3, DAT_142e67f48, 0, 0, 0);
}
}   // namespace f4m_142b03e10

// @f4 0x142b03e80
namespace f4m_142b03e80 {
extern const char* DAT_14656c340;
extern const char* DAT_14656c348;
extern void* DAT_14656c350;
extern void* DAT_14656c358;
extern void* DAT_14656c360;
extern unsigned __int64 DAT_14656c368;
void* FUN_141dede80();
void FUN_141dede50(void* apObject);
void FUN_141dede70(void* apObject);

void FUN_142b03e80()
{
	void* pType = FUN_141dede80();
	DAT_14656c340 = "hkbComputeWorldFromModelModifier";
	DAT_14656c348 = "!hkbComputeWorldFromModelModifier";
	DAT_14656c350 = FUN_141dede50;
	DAT_14656c358 = FUN_141dede70;
	DAT_14656c360 = pType;
	DAT_14656c368 = 0x60;
}
}   // namespace f4m_142b03e80

// @f4 0x142b03ee0
namespace f4m_142b03ee0 {
extern unsigned char DAT_142e69a80[];
extern unsigned char DAT_14656c3f0[];
extern unsigned char DAT_14656c470[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b03ee0()
{
    FUN_1414ff350(DAT_14656c3f0, "hkbCustomTestGeneratorAnnotatedTypes", DAT_14656c470, 1664, 0, 0, 0, 0, DAT_142e69a80, 44, 0, 0, 0, 0);
}
}   // namespace f4m_142b03ee0

// @f4 0x142b03f50
namespace f4m_142b03f50 {
extern const char* DAT_14656c440;
extern const char* DAT_14656c448;
extern void* DAT_14656c450;
extern void* DAT_14656c458;
extern void* DAT_14656c460;
extern unsigned __int64 DAT_14656c468;
void* FUN_141dedfc0();
void FUN_141dedf90(void* apObject);
void FUN_141dedfb0(void* apObject);

void FUN_142b03f50()
{
	void* pType = FUN_141dedfc0();
	DAT_14656c440 = "hkbCustomTestGeneratorAnnotatedTypes";
	DAT_14656c448 = "!hkbCustomTestGeneratorAnnotatedTypes";
	DAT_14656c450 = FUN_141dedf90;
	DAT_14656c458 = FUN_141dedfb0;
	DAT_14656c460 = pType;
	DAT_14656c468 = 0x680;
}
}   // namespace f4m_142b03f50

// @f4 0x142b03fb0
namespace f4m_142b03fb0 {
extern unsigned char DAT_142e6b010[];
extern unsigned char DAT_14656c470[];
extern unsigned char DAT_14656c5f0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b03fb0()
{
    FUN_1414ff350(DAT_14656c470, "hkbCustomTestGeneratorBoneTypes", DAT_14656c5f0, 1472, 0, 0, 0, 0, DAT_142e6b010, 14, 0, 0, 0, 0);
}
}   // namespace f4m_142b03fb0
