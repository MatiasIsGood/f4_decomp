// src/f4staging/f4blk_142b00000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b06030
namespace f4m_142b06030 {
extern uint64_t DAT_1438414a8;
extern uint64_t DAT_14385cc58;
extern uint64_t DAT_1438414a0;
extern uint64_t DAT_14385cca8;

// src: REASONED; Copies two static values in order.
void FUN_142b06030() {
    DAT_14385cc58 = DAT_1438414a8;
    DAT_14385cca8 = DAT_1438414a0;
}
}   // namespace f4m_142b06030

// @f4 0x142b06050
namespace f4m_142b06050 {
extern unsigned char DAT_142e721e0[];
extern unsigned char DAT_142e72960[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_14656d980[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142b06050()
{
    FUN_1414ff350(DAT_14656d980, "BSAssignVariablesModifier", DAT_145b0a110, 280, 0, 0, 0, 0, DAT_142e721e0, 48, DAT_142e72960, 0, 0, 1);
}
}   // namespace f4m_142b06050

// @f4 0x142b060c0
namespace f4m_142b060c0 {
extern const char* DAT_14656d9d0;
extern const char* DAT_14656d9d8;
extern void* DAT_14656d9e0;
extern void* DAT_14656d9e8;
extern void* DAT_14656d9f0;
extern unsigned __int64 DAT_14656d9f8;
void* FUN_141df0650();
void FUN_141df0620(void* apObject);
void FUN_141df0640(void* apObject);

void FUN_142b060c0()
{
	void* pType = FUN_141df0650();
	DAT_14656d9d0 = "BSAssignVariablesModifier";
	DAT_14656d9d8 = "!BSAssignVariablesModifier";
	DAT_14656d9e0 = FUN_141df0620;
	DAT_14656d9e8 = FUN_141df0640;
	DAT_14656d9f0 = pType;
	DAT_14656d9f8 = 0x118;
}
}   // namespace f4m_142b060c0

// @f4 0x142b06120
namespace f4m_142b06120 {
extern void* DAT_14385c6c0;
extern void* DAT_14385c6c8;
extern void* DAT_14385c6d0;
extern void* DAT_14385ce30;
extern void* DAT_14385ce80;
extern void* DAT_14385cea8;

void* FUN_142b06120()
{
    DAT_14385ce30 = DAT_14385c6c0;
    DAT_14385ce80 = DAT_14385c6c8;
    DAT_14385cea8 = DAT_14385c6d0;
    return DAT_14385c6d0;
}
}   // namespace f4m_142b06120

// @f4 0x142b06150
namespace f4m_142b06150 {
extern unsigned char DAT_14385cdd0[];
extern unsigned char DAT_14656d3f0[];
extern unsigned char DAT_14656da00[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b06150()
{
    FUN_1414ff350(DAT_14656da00, "hkMemoryMeshTexture", DAT_14656d3f0, 48, 0, 0, 0, 0, DAT_14385cdd0, 7, 0, 0, 0, 2);
}
}   // namespace f4m_142b06150

// @f4 0x142b061c0
namespace f4m_142b061c0 {
void FUN_141df0690(void* object);
void FUN_141df06c0(void* object);
void* FUN_141df06d0();

struct TypeInfo_142b061c0
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142b061c0 DAT_14656da50;

void FUN_142b061c0()
{
    void* classInfo = FUN_141df06d0();
    DAT_14656da50.name = "hkMemoryMeshTexture";
    DAT_14656da50.scopedName = "!hkMemoryMeshTexture";
    DAT_14656da50.finishLoaded = FUN_141df0690;
    DAT_14656da50.cleanupLoaded = FUN_141df06c0;
    DAT_14656da50.classInfo = classInfo;
    DAT_14656da50.size = 0x30;
}
}   // namespace f4m_142b061c0

// @f4 0x142b06220
namespace f4m_142b06220 {
struct HavokClass142b06220;

extern HavokClass142b06220 DAT_14656da80;
extern HavokClass142b06220 DAT_145b077a0;
extern uint8_t DAT_142e73bc0;
extern uint8_t DAT_142e73be8;

void FUN_1414ff350(HavokClass142b06220* klass, const char* name, const HavokClass142b06220* parent, uint32_t size,
                   const void* interfaces, uint32_t interfaceCount, const void* enums, uint32_t enumCount,
                   const void* members, uint32_t memberCount, const void* defaults, const void* attributes,
                   uint32_t flags, uint32_t version);

// Sets up the reflection class of BSBehaviorGraphSwapGenerator.
void FUN_142b06220()
{
    FUN_1414ff350(&DAT_14656da80, "BSBehaviorGraphSwapGenerator", &DAT_145b077a0, 0xa0, nullptr, 0, nullptr, 0,
                  &DAT_142e73bc0, 1, &DAT_142e73be8, nullptr, 0, 1);
}
}   // namespace f4m_142b06220

// @f4 0x142b06290
namespace f4m_142b06290 {
extern const void* DAT_14656dad0;
extern const void* DAT_14656dad8;
extern void (*DAT_14656dae0)();
extern void (*DAT_14656dae8)();
extern void* DAT_14656daf0;
extern unsigned __int64 DAT_14656daf8;
extern char DAT_142e73c60[];
extern char DAT_142e73c80[];
void* FUN_141df09f0();
void FUN_141df09c0();
void FUN_141df09e0();

void FUN_142b06290()
{
	void* pResult = FUN_141df09f0();
	DAT_14656dad0 = DAT_142e73c60;
	DAT_14656dad8 = DAT_142e73c80;
	DAT_14656dae0 = FUN_141df09c0;
	DAT_14656dae8 = FUN_141df09e0;
	DAT_14656daf0 = pResult;
	DAT_14656daf8 = 0xa0;
}
}   // namespace f4m_142b06290

// @f4 0x142b062f0
namespace f4m_142b062f0 {
extern unsigned char DAT_142e73ca0[];
extern unsigned char DAT_145b0d020[];
extern unsigned char DAT_14656db00[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b062f0()
{
    FUN_1414ff350(DAT_14656db00, "hkMemoryMeshVertexBuffer", DAT_145b0d020, 440, 0, 0, 0, 0, DAT_142e73ca0, 8, 0, 0, 0, 1);
}
}   // namespace f4m_142b062f0

// @f4 0x142b06360
namespace f4m_142b06360 {
extern const char* DAT_14656db50;
extern const char* DAT_14656db58;
extern void* DAT_14656db60;
extern void* DAT_14656db68;
extern void* DAT_14656db70;
extern unsigned __int64 DAT_14656db78;
void* FUN_141df0a60();
void FUN_141df0a30(void* apObject);
void FUN_141df0a50(void* apObject);

void FUN_142b06360()
{
	void* pType = FUN_141df0a60();
	DAT_14656db50 = "hkMemoryMeshVertexBuffer";
	DAT_14656db58 = "!hkMemoryMeshVertexBuffer";
	DAT_14656db60 = FUN_141df0a30;
	DAT_14656db68 = FUN_141df0a50;
	DAT_14656db70 = pType;
	DAT_14656db78 = 0x1b8;
}
}   // namespace f4m_142b06360

// @f4 0x142b063c0
namespace f4m_142b063c0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_142e73ee0[];
extern unsigned char DAT_145b077a0[];
extern unsigned char DAT_14656db90[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142b063c0()
{
    FUN_1414ff350(DAT_14656db90, "BSBoneSwitchGenerator", DAT_145b077a0, 0xb0,
                  0, 0, 0, 0, DAT_142e73ee0, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b063c0

// @f4 0x142b06430
namespace f4m_142b06430 {
extern const void* DAT_14656dbe0;
extern const void* DAT_14656dbe8;
extern void (*DAT_14656dbf0)();
extern void (*DAT_14656dbf8)();
extern void* DAT_14656dc00;
extern unsigned __int64 DAT_14656dc08;
extern char DAT_142e73f88[];
extern char DAT_142e73fa0[];
void* FUN_141df0ad0();
void FUN_141df0aa0();
void FUN_141df0ac0();

void FUN_142b06430()
{
	void* pResult = FUN_141df0ad0();
	DAT_14656dbe0 = DAT_142e73f88;
	DAT_14656dbe8 = DAT_142e73fa0;
	DAT_14656dbf0 = FUN_141df0aa0;
	DAT_14656dbf8 = FUN_141df0ac0;
	DAT_14656dc00 = pResult;
	DAT_14656dc08 = 0xb0;
}
}   // namespace f4m_142b06430

// @f4 0x142b06490
namespace f4m_142b06490 {
extern const char DAT_142e73fc0[];
extern unsigned char DAT_145b0d020[];
extern unsigned char DAT_14656dd00[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b06490()
{
    FUN_1414ff350(DAT_14656dd00, "hkMultipleVertexBuffer", DAT_145b0d020, 352, 0, 0, 0, 0, DAT_142e73fc0, 11, 0, 0, 0, 0);
}
}   // namespace f4m_142b06490

// @f4 0x142b06500
namespace f4m_142b06500 {
extern unsigned char DAT_142e74200[];
extern unsigned char DAT_14656dc60[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b06500()
{
    FUN_1414ff350(DAT_14656dc60, "hkMultipleVertexBufferElementInfo", 0, 2, 0, 0, 0, 0, DAT_142e74200, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b06500

// @f4 0x142b06560
namespace f4m_142b06560 {
extern unsigned char DAT_142e74250[];
extern unsigned char DAT_14656dcb0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b06560()
{
    FUN_1414ff350(DAT_14656dcb0, "hkMultipleVertexBufferLockedElement", 0, 7, 0, 0, 0, 0, DAT_142e74250, 7, 0, 0, 0, 0);
}
}   // namespace f4m_142b06560

// @f4 0x142b065c0
namespace f4m_142b065c0 {
extern const void* DAT_14656dd50;
extern const void* DAT_14656dd58;
extern void (*DAT_14656dd60)();
extern void (*DAT_14656dd68)();
extern void* DAT_14656dd70;
extern unsigned __int64 DAT_14656dd78;
extern char DAT_142e74588[];
extern char DAT_142e745a0[];
void* FUN_141df0c10();
void FUN_141df0be0();
void FUN_141df0c00();

void FUN_142b065c0()
{
	void* pResult = FUN_141df0c10();
	DAT_14656dd50 = DAT_142e74588;
	DAT_14656dd58 = DAT_142e745a0;
	DAT_14656dd60 = FUN_141df0be0;
	DAT_14656dd68 = FUN_141df0c00;
	DAT_14656dd70 = pResult;
	DAT_14656dd78 = 0x160;
}
}   // namespace f4m_142b065c0

// @f4 0x142b06620
namespace f4m_142b06620 {
extern unsigned char DAT_142e74180[];
extern unsigned char DAT_14656dc10[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b06620()
{
    FUN_1414ff350(DAT_14656dc10, "hkMultipleVertexBufferVertexBufferInfo", 0, 24, 0, 0, 0, 0, DAT_142e74180, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b06620

// @f4 0x142b06680
namespace f4m_142b06680 {
extern unsigned char DAT_142e745f0[];
extern unsigned char DAT_145b0b200[];
extern unsigned char DAT_14656dd80[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b06680()
{
    FUN_1414ff350(DAT_14656dd80, "BSBoneSwitchGeneratorBoneData", DAT_145b0b200, 64, 0, 0, 0, 0, DAT_142e745f0, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b06680

// @f4 0x142b066f0
namespace f4m_142b066f0 {
extern const char* DAT_14656ddd0;
extern const char* DAT_14656ddd8;
extern void* DAT_14656dde0;
extern void* DAT_14656dde8;
extern void* DAT_14656ddf0;
extern unsigned __int64 DAT_14656ddf8;
void* FUN_141df0dd0();
void FUN_141df0da0(void* apObject);
void FUN_141df0dc0(void* apObject);

void FUN_142b066f0()
{
	void* pType = FUN_141df0dd0();
	DAT_14656ddd0 = "BSBoneSwitchGeneratorBoneData";
	DAT_14656ddd8 = "!BSBoneSwitchGeneratorBoneData";
	DAT_14656dde0 = FUN_141df0da0;
	DAT_14656dde8 = FUN_141df0dc0;
	DAT_14656ddf0 = pType;
	DAT_14656ddf8 = 0x40;
}
}   // namespace f4m_142b066f0

// @f4 0x142b06750
namespace f4m_142b06750 {
extern unsigned char DAT_142e746a0[];
extern unsigned char DAT_145b0cfd0[];
extern unsigned char DAT_14656de00[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b06750()
{
    FUN_1414ff350(DAT_14656de00, "hkSkinBinding", DAT_145b0cfd0, 56, 0, 0, 0, 0, DAT_142e746a0, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b06750

// @f4 0x142b067c0
namespace f4m_142b067c0 {
extern const void* DAT_14656de50;
extern const void* DAT_14656de58;
extern void (*DAT_14656de60)();
extern void (*DAT_14656de68)();
extern void* DAT_14656de70;
extern unsigned __int64 DAT_14656de78;
extern char DAT_142e74748[];
extern char DAT_142e74758[];
void* FUN_141df0e40();
void FUN_141df0e10();
void FUN_141df0e30();

void FUN_142b067c0()
{
	void* pResult = FUN_141df0e40();
	DAT_14656de50 = DAT_142e74748;
	DAT_14656de58 = DAT_142e74758;
	DAT_14656de60 = FUN_141df0e10;
	DAT_14656de68 = FUN_141df0e30;
	DAT_14656de70 = pResult;
	DAT_14656de78 = 0x38;
}
}   // namespace f4m_142b067c0

// @f4 0x142b06820
namespace f4m_142b06820 {
extern unsigned char DAT_142e74770[];
extern unsigned char DAT_142e74960[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_14656de80[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142b06820()
{
    FUN_1414ff350(DAT_14656de80, "BSComputeAddBoneAnimModifier", DAT_145b0a110, 160, 0, 0, 0, 0, DAT_142e74770, 5, DAT_142e74960, 0, 0, 1);
}
}   // namespace f4m_142b06820

// @f4 0x142b06890
namespace f4m_142b06890 {
extern const void* DAT_14656ded0;
extern const void* DAT_14656ded8;
extern void (*DAT_14656dee0)();
extern void (*DAT_14656dee8)();
extern void* DAT_14656def0;
extern unsigned __int64 DAT_14656def8;
extern char DAT_142e74a38[];
extern char DAT_142e74a58[];
void* FUN_141df0eb0();
void FUN_141df0e80();
void FUN_141df0ea0();

void FUN_142b06890()
{
	void* pResult = FUN_141df0eb0();
	DAT_14656ded0 = DAT_142e74a38;
	DAT_14656ded8 = DAT_142e74a58;
	DAT_14656dee0 = FUN_141df0e80;
	DAT_14656dee8 = FUN_141df0ea0;
	DAT_14656def0 = pResult;
	DAT_14656def8 = 0xa0;
}
}   // namespace f4m_142b06890

// @f4 0x142b068f0
namespace f4m_142b068f0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_142e74a80[];
extern unsigned char DAT_145b0cfd0[];
extern unsigned char DAT_14656df00[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142b068f0()
{
    FUN_1414ff350(DAT_14656df00, "hkSkinnedRefMeshShape", DAT_145b0cfd0, 64,
                  0, 0, 0, 0, DAT_142e74a80, 4, 0, 0, 0, 1);
}
}   // namespace f4m_142b068f0

// @f4 0x142b06960
namespace f4m_142b06960 {
extern const char* DAT_14656df50;
extern const char* DAT_14656df58;
extern void* DAT_14656df60;
extern void* DAT_14656df68;
extern void* DAT_14656df70;
extern unsigned __int64 DAT_14656df78;
void* FUN_141df0f20();
void FUN_141df0ef0(void* apObject);
void FUN_141df0f10(void* apObject);

void FUN_142b06960()
{
	void* pType = FUN_141df0f20();
	DAT_14656df50 = "hkSkinnedRefMeshShape";
	DAT_14656df58 = "!hkSkinnedRefMeshShape";
	DAT_14656df60 = FUN_141df0ef0;
	DAT_14656df68 = FUN_141df0f10;
	DAT_14656df70 = pType;
	DAT_14656df78 = 0x40;
}
}   // namespace f4m_142b06960

// @f4 0x142b069c0
namespace f4m_142b069c0 {
extern void* DAT_14383e608;
extern void* DAT_14385d128;

void* FUN_142b069c0()
{
    DAT_14385d128 = DAT_14383e608;
    return DAT_14383e608;
}
}   // namespace f4m_142b069c0

// @f4 0x142b069d0
namespace f4m_142b069d0 {
extern unsigned char DAT_142e74bf0[];
extern unsigned char DAT_142e74dc8[];
extern unsigned char DAT_14385d000[];
extern unsigned char DAT_145b077a0[];
extern unsigned char DAT_14656df80[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142b069d0()
{
    FUN_1414ff350(DAT_14656df80, "BSCyclicBlendTransitionGenerator", DAT_145b077a0, 288, 0, 0, DAT_142e74bf0, 1, DAT_14385d000, 12, DAT_142e74dc8, 0, 0, 1);
}
}   // namespace f4m_142b069d0

// @f4 0x142b06a50
namespace f4m_142b06a50 {
extern const void* DAT_14656dfd0;
extern const void* DAT_14656dfd8;
extern void (*DAT_14656dfe0)();
extern void (*DAT_14656dfe8)();
extern void* DAT_14656dff0;
extern unsigned __int64 DAT_14656dff8;
extern char DAT_142e75298[];
extern char DAT_142e752c0[];
void* FUN_141df0f90();
void FUN_141df0f60();
void FUN_141df0f80();

void FUN_142b06a50()
{
	void* pResult = FUN_141df0f90();
	DAT_14656dfd0 = DAT_142e75298;
	DAT_14656dfd8 = DAT_142e752c0;
	DAT_14656dfe0 = FUN_141df0f60;
	DAT_14656dfe8 = FUN_141df0f80;
	DAT_14656dff0 = pResult;
	DAT_14656dff8 = 0x120;
}
}   // namespace f4m_142b06a50

// @f4 0x142b06ab0
namespace f4m_142b06ab0 {
extern unsigned char DAT_142e75440[];
extern unsigned char DAT_142e75508[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_14656e000[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142b06ab0()
{
    FUN_1414ff350(DAT_14656e000, "BSDecomposeVectorModifier", DAT_145b0a110, 128, 0, 0, 0, 0, DAT_142e75440, 5, DAT_142e75508, 0, 0, 0);
}
}   // namespace f4m_142b06ab0

// @f4 0x142b06b20
namespace f4m_142b06b20 {
extern const void* DAT_14656e050;
extern const void* DAT_14656e058;
extern void (*DAT_14656e060)();
extern void (*DAT_14656e068)();
extern void* DAT_14656e070;
extern unsigned __int64 DAT_14656e078;
extern char DAT_142e75618[];
extern char DAT_142e75638[];
void* FUN_141df1000();
void FUN_141df0fd0();
void FUN_141df0ff0();

void FUN_142b06b20()
{
	void* pResult = FUN_141df1000();
	DAT_14656e050 = DAT_142e75618;
	DAT_14656e058 = DAT_142e75638;
	DAT_14656e060 = FUN_141df0fd0;
	DAT_14656e068 = FUN_141df0ff0;
	DAT_14656e070 = pResult;
	DAT_14656e078 = 0x80;
}
}   // namespace f4m_142b06b20

// @f4 0x142b06b80
namespace f4m_142b06b80 {
extern unsigned char DAT_142e75660[];
extern unsigned char DAT_14656e080[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b06b80()
{
    FUN_1414ff350(DAT_14656e080, "hkMassProperties", 0, 80, 0, 0, 0, 0, DAT_142e75660, 4, 0, 0, 0, 1);
}
}   // namespace f4m_142b06b80

// @f4 0x142b06bf0
namespace f4m_142b06bf0 {
// Registers the BSDirectAtCapturePoseModifier type with the pose-modifier registry.
extern "C" {
extern char DAT_14656e0d0[];
extern char DAT_145b0a110[];
extern char DAT_142e75720[];
extern char DAT_142e75810[];
void FUN_1414ff350(void*, const char*, void*, int,
                   void*, int, void*, int, void*, int, void*, void*, int, int);
}

void FUN_142b06bf0()
{
    FUN_1414ff350(DAT_14656e0d0, "BSDirectAtCapturePoseModifier", DAT_145b0a110, 0x60,
                  nullptr, 0, nullptr, 0, DAT_142e75720, 3, DAT_142e75810, nullptr, 0, 0);
}
}   // namespace f4m_142b06bf0

// @f4 0x142b06c60
namespace f4m_142b06c60 {
// FUN_142b06c60: static initialiser of the BSDirectAtCapturePoseModifier type info: records the
// type name, the scoped name, the finish/clean-up callbacks, the vtable and the object size.

struct hkTypeInfo
{
    const char* typeName;
    const char* scopedName;
    void (*finishLoadedObject)(void*, int);
    void (*cleanupLoadedObject)(void*);
    const void* vtable;
    unsigned long long size;
};

const void* FUN_141df10c0();
void FUN_141df1090(void* a_object, int a_finishing);
void FUN_141df10b0(void* a_object);

extern hkTypeInfo DAT_14656e120;

void FUN_142b06c60()
{
    const void* vtable = FUN_141df10c0();
    DAT_14656e120.typeName = "BSDirectAtCapturePoseModifier";
    DAT_14656e120.scopedName = "!BSDirectAtCapturePoseModifier";
    DAT_14656e120.finishLoadedObject = FUN_141df1090;
    DAT_14656e120.cleanupLoadedObject = FUN_141df10b0;
    DAT_14656e120.vtable = vtable;
    DAT_14656e120.size = 0x60;
}
}   // namespace f4m_142b06c60

// @f4 0x142b06cc0
namespace f4m_142b06cc0 {
extern uint64_t DAT_14385d248;
extern uint64_t DAT_14385d288;
extern uint64_t DAT_14385d240;
extern uint64_t DAT_14385d2b0;

// src: REASONED; Copies two static values in order.
void FUN_142b06cc0() {
    DAT_14385d288 = DAT_14385d248;
    DAT_14385d2b0 = DAT_14385d240;
}
}   // namespace f4m_142b06cc0

// @f4 0x142b06ce0
namespace f4m_142b06ce0 {
extern unsigned char DAT_142e759a0[];
extern unsigned char DAT_142e76200[];
extern unsigned char DAT_14385d250[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_14656e150[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142b06ce0()
{
    FUN_1414ff350(DAT_14656e150, "BSDirectAtModifier", DAT_145b0a110, 432, 0, 0, DAT_142e759a0, 2, DAT_14385d250, 45, DAT_142e76200, 0, 0, 3);
}
}   // namespace f4m_142b06ce0

// @f4 0x142b06d60
namespace f4m_142b06d60 {
extern const char* DAT_14656e1a0;
extern const char* DAT_14656e1a8;
extern void* DAT_14656e1b0;
extern void* DAT_14656e1b8;
extern void* DAT_14656e1c0;
extern unsigned __int64 DAT_14656e1c8;
void* FUN_141df1130();
void FUN_141df1100(void* apObject);
void FUN_141df1120(void* apObject);

void FUN_142b06d60()
{
	void* pType = FUN_141df1130();
	DAT_14656e1a0 = "BSDirectAtModifier";
	DAT_14656e1a8 = "!BSDirectAtModifier";
	DAT_14656e1b0 = FUN_141df1100;
	DAT_14656e1b8 = FUN_141df1120;
	DAT_14656e1c0 = pType;
	DAT_14656e1c8 = 0x1b0;
}
}   // namespace f4m_142b06d60

// @f4 0x142b06dc0
namespace f4m_142b06dc0 {
extern unsigned char DAT_142e76ec0[];
extern unsigned char DAT_142e76f60[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_14656e1d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142b06dc0()
{
    FUN_1414ff350(DAT_14656e1d0, "BSDistTriggerModifier", DAT_145b0a110, 144, 0, 0, 0, 0, DAT_142e76ec0, 4, DAT_142e76f60, 0, 0, 1);
}
}   // namespace f4m_142b06dc0

// @f4 0x142b06e30
namespace f4m_142b06e30 {
extern const void* DAT_14656e220;
extern const void* DAT_14656e228;
extern void (*DAT_14656e230)();
extern void (*DAT_14656e238)();
extern void* DAT_14656e240;
extern unsigned __int64 DAT_14656e248;
extern char DAT_142e77058[];
extern char DAT_142e77070[];
void* FUN_141df11a0();
void FUN_141df1170();
void FUN_141df1190();

void FUN_142b06e30()
{
	void* pResult = FUN_141df11a0();
	DAT_14656e220 = DAT_142e77058;
	DAT_14656e228 = DAT_142e77070;
	DAT_14656e230 = FUN_141df1170;
	DAT_14656e238 = FUN_141df1190;
	DAT_14656e240 = pResult;
	DAT_14656e248 = 0x90;
}
}   // namespace f4m_142b06e30

// @f4 0x142b06e90
namespace f4m_142b06e90 {
extern unsigned char DAT_142e77090[];
extern unsigned char DAT_142e77298[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_14656e250[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142b06e90()
{
    FUN_1414ff350(DAT_14656e250, "BSEventEveryNEventsModifier", DAT_145b0a110, 136, 0, 0, 0, 0, DAT_142e77090, 7, DAT_142e77298, 0, 0, 1);
}
}   // namespace f4m_142b06e90

// @f4 0x142b06f00
namespace f4m_142b06f00 {
extern const void* DAT_14656e2a0;
extern const void* DAT_14656e2a8;
extern void (*DAT_14656e2b0)();
extern void (*DAT_14656e2b8)();
extern void* DAT_14656e2c0;
extern unsigned __int64 DAT_14656e2c8;
extern char DAT_142e77540[];
extern char DAT_142e77560[];
void* FUN_141df1210();
void FUN_141df11e0();
void FUN_141df1200();

void FUN_142b06f00()
{
	void* pResult = FUN_141df1210();
	DAT_14656e2a0 = DAT_142e77540;
	DAT_14656e2a8 = DAT_142e77560;
	DAT_14656e2b0 = FUN_141df11e0;
	DAT_14656e2b8 = FUN_141df1200;
	DAT_14656e2c0 = pResult;
	DAT_14656e2c8 = 0x88;
}
}   // namespace f4m_142b06f00

// @f4 0x142b06f60
namespace f4m_142b06f60 {
extern unsigned char DAT_142e775b0[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_14656e2d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b06f60()
{
    FUN_1414ff350(DAT_14656e2d0, "BSEventOnDeactivateModifier", DAT_145b0a110, 104, 0, 0, 0, 0, DAT_142e775b0, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142b06f60

// @f4 0x142b06fd0
namespace f4m_142b06fd0 {
extern const void* DAT_14656e320;
extern const void* DAT_14656e328;
extern void (*DAT_14656e330)();
extern void (*DAT_14656e338)();
extern void* DAT_14656e340;
extern unsigned __int64 DAT_14656e348;
extern char DAT_142e77610[];
extern char DAT_142e77630[];
void* FUN_141df1280();
void FUN_141df1250();
void FUN_141df1270();

void FUN_142b06fd0()
{
	void* pResult = FUN_141df1280();
	DAT_14656e320 = DAT_142e77610;
	DAT_14656e328 = DAT_142e77630;
	DAT_14656e330 = FUN_141df1250;
	DAT_14656e338 = FUN_141df1270;
	DAT_14656e340 = pResult;
	DAT_14656e348 = 0x68;
}
}   // namespace f4m_142b06fd0
