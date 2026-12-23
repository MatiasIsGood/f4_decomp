// src/f4staging/f4blk_142ae0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142aea030
namespace f4m_142aea030 {
extern uint64_t DAT_143840c38;
extern uint64_t DAT_143840560;

void FUN_142aea030()
{
    DAT_143840560 = DAT_143840c38;
}
}   // namespace f4m_142aea030

// @f4 0x142aea040
namespace f4m_142aea040 {
extern unsigned char DAT_142e04ae0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b0c520[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142aea040()
{
    FUN_1414ff350(DAT_145b0c520, "hkIndexedTransformSet", DAT_145b06e30, 104, 0, 0, 0, 0, DAT_142e04ae0, 6, 0, 0, 0, 2);
}
}   // namespace f4m_142aea040

// @f4 0x142aea0b0
namespace f4m_142aea0b0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* FUN_141a99140();
void FUN_141a99110();
void FUN_141a99130();

extern const char* DAT_145b0c570;
extern const char* DAT_145b0c578;
extern void (*DAT_145b0c580)();
extern void (*DAT_145b0c588)();
extern void* DAT_145b0c590;
extern uint64_t DAT_145b0c598;

void FUN_142aea0b0()
{
    void* parent = FUN_141a99140();
    DAT_145b0c598 = 0x68;
    DAT_145b0c570 = "hkIndexedTransformSet";
    DAT_145b0c578 = "!hkIndexedTransformSet";
    DAT_145b0c580 = FUN_141a99110;
    DAT_145b0c588 = FUN_141a99130;
    DAT_145b0c590 = parent;
}
}   // namespace f4m_142aea0b0

// @f4 0x142aea110
namespace f4m_142aea110 {
extern unsigned char DAT_142e04bd0[];
extern unsigned char DAT_145b0c5a0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142aea110()
{
    FUN_1414ff350(DAT_145b0c5a0, "hkMeshBoneIndexMapping", 0, 16, 0, 0, 0, 0, DAT_142e04bd0, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142aea110

// @f4 0x142aea170
namespace f4m_142aea170 {
extern unsigned char DAT_142e04de0[];
extern unsigned char DAT_145b0c5f0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142aea170()
{
    FUN_1414ff350(DAT_145b0c5f0, "hkxAttributeGroup", 0, 24, 0, 0, 0, 0, DAT_142e04de0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142aea170

// @f4 0x142aea1d0
namespace f4m_142aea1d0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_142e06210[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b0c690[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142aea1d0()
{
    FUN_1414ff350(DAT_145b0c690, "hkMonitorStreamColorTable", DAT_145b06e30, 40,
                  0, 0, 0, 0, DAT_142e06210, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142aea1d0

// @f4 0x142aea240
namespace f4m_142aea240 {
extern unsigned char DAT_142e061c0[];
extern unsigned char DAT_145b0c640[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142aea240()
{
    FUN_1414ff350(DAT_145b0c640, "hkMonitorStreamColorTableColorPair", 0, 16, 0, 0, 0, 0, DAT_142e061c0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142aea240

// @f4 0x142aea2a0
namespace f4m_142aea2a0 {
// Havok's description of a serializable class.  src: Havok SDK naming (reasoned from the fields this code fills)
struct hkTypeInfo {
    const char* m_typeName;
    const char* m_scopedName;
    void (*m_finishLoadedObjectFunction)(void* object, int finishing);
    void (*m_cleanupLoadedObjectFunction)(void* object);
    const void* m_vtable;
    size_t m_size;
};

extern hkTypeInfo DAT_145b0c6e0;

void FUN_141aa91c0(void* object, int finishing);
void FUN_141aa91e0(void* object);
const void* FUN_141aa91f0();

// Start-up construction of the type description of hkMonitorStreamColorTable.
// src: STRING "hkMonitorStreamColorTable"
void FUN_142aea2a0()
{
    const void* vtable = FUN_141aa91f0();
    DAT_145b0c6e0.m_typeName = "hkMonitorStreamColorTable";
    DAT_145b0c6e0.m_scopedName = "!hkMonitorStreamColorTable";
    DAT_145b0c6e0.m_finishLoadedObjectFunction = FUN_141aa91c0;
    DAT_145b0c6e0.m_cleanupLoadedObjectFunction = FUN_141aa91e0;
    DAT_145b0c6e0.m_vtable = vtable;
    DAT_145b0c6e0.m_size = 0x28;
}
}   // namespace f4m_142aea2a0

// @f4 0x142aea300
namespace f4m_142aea300 {
extern unsigned char DAT_142e06290[];
extern unsigned char DAT_1438408b0[];
extern unsigned char DAT_145b0c710[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142aea300()
{
    FUN_1414ff350(DAT_145b0c710, "hkMonitorStreamFrameInfo", 0, 40, 0, 0, DAT_142e06290, 1, DAT_1438408b0, 9, 0, 0, 0, 0);
}
}   // namespace f4m_142aea300

// @f4 0x142aea370
namespace f4m_142aea370 {
extern uint64_t DAT_143840870;
extern uint64_t DAT_143840938;

void FUN_142aea370()
{
    DAT_143840938 = DAT_143840870;
}
}   // namespace f4m_142aea370

// @f4 0x142aea380
namespace f4m_142aea380 {
extern unsigned char DAT_142e062b8[];
extern unsigned char DAT_145b0c7b0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142aea380()
{
    FUN_1414ff350(DAT_145b0c7b0, "hkMonitorStreamStringMap", 0, 16, 0, 0, 0, 0, DAT_142e062b8, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142aea380

// @f4 0x142aea3e0
namespace f4m_142aea3e0 {
extern unsigned char DAT_142e062e0[];
extern unsigned char DAT_145b0c760[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142aea3e0()
{
    FUN_1414ff350(DAT_145b0c760, "hkMonitorStreamStringMapStringMap", 0, 16, 0, 0, 0, 0, DAT_142e062e0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142aea3e0

// @f4 0x142aea440
namespace f4m_142aea440 {
extern unsigned char DAT_142e067d0[];
extern unsigned char DAT_145b0c800[];
extern unsigned char DAT_145b0ce90[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142aea440()
{
    FUN_1414ff350(DAT_145b0c800, "hkMemoryMeshBody", DAT_145b0ce90, 128, 0, 0, 0, 0, DAT_142e067d0, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142aea440

// @f4 0x142aea4b0
namespace f4m_142aea4b0 {
extern const char* DAT_145b0c850;
extern const char* DAT_145b0c858;
extern void* DAT_145b0c860;
extern void* DAT_145b0c868;
extern void* DAT_145b0c870;
extern unsigned __int64 DAT_145b0c878;
void* FUN_141aab220();
void FUN_141aab1f0(void* apObject);
void FUN_141aab210(void* apObject);

void FUN_142aea4b0()
{
	void* pType = FUN_141aab220();
	DAT_145b0c850 = "hkMemoryMeshBody";
	DAT_145b0c858 = "!hkMemoryMeshBody";
	DAT_145b0c860 = FUN_141aab1f0;
	DAT_145b0c868 = FUN_141aab210;
	DAT_145b0c870 = pType;
	DAT_145b0c878 = 0x80;
}
}   // namespace f4m_142aea4b0

// @f4 0x142aea510
namespace f4m_142aea510 {
extern unsigned char DAT_142e06e80[];
extern unsigned char DAT_145b0c880[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142aea510()
{
    FUN_1414ff350(DAT_145b0c880, "hkAabbHalf", 0, 16, 0, 0, 0, 0, DAT_142e06e80, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142aea510

// @f4 0x142aea580
namespace f4m_142aea580 {
extern unsigned char DAT_142e06ed0[];
extern unsigned char DAT_142e06ff0[];
extern unsigned char DAT_145b0c920[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142aea580()
{
    FUN_1414ff350(DAT_145b0c920, "hkxVertexDescription", 0, 16, 0, 0, DAT_142e06ff0, 2, DAT_142e06ed0, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142aea580

// @f4 0x142aea5f0
namespace f4m_142aea5f0 {
extern unsigned char DAT_143840c40[];
extern unsigned char DAT_145b0c8d0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142aea5f0()
{
    FUN_1414ff350(DAT_145b0c8d0, "hkxVertexDescriptionElementDecl", 0, 24, 0, 0, 0, 0, DAT_143840c40, 6, 0, 0, 0, 4);
}
}   // namespace f4m_142aea5f0

// @f4 0x142aea660
namespace f4m_142aea660 {
extern uint64_t DAT_143840c30;
extern uint64_t DAT_143840c78;
extern uint64_t DAT_143840c38;
extern uint64_t DAT_143840ca0;

// src: REASONED; Copies two static values in order.
void FUN_142aea660() {
    DAT_143840c78 = DAT_143840c30;
    DAT_143840ca0 = DAT_143840c38;
}
}   // namespace f4m_142aea660

// @f4 0x142aea680
namespace f4m_142aea680 {
extern unsigned char DAT_142e07210[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b0c970[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142aea680()
{
    FUN_1414ff350(DAT_145b0c970, "hkxSparselyAnimatedBool", DAT_145b06e30, 48, 0, 0, 0, 0, DAT_142e07210, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142aea680

// @f4 0x142aea6f0
namespace f4m_142aea6f0 {
// The class description a Havok serializer registers at start-up.
// src: STRING "hkxSparselyAnimatedBool" (class name in the executable)
struct hkClassDescription {
    const char* name;        // 0x00
    const char* typeName;    // 0x08
    void* first;             // 0x10
    void* second;            // 0x18
    void* registered;        // 0x20
    uint64_t objectSize;     // 0x28
};

extern hkClassDescription DAT_145b0c9c0;
extern "C" void* FUN_141ab8650();
extern "C" unsigned char DAT_141ab8620[];
extern "C" unsigned char DAT_141ab8640[];

// src: STRING "hkxSparselyAnimatedBool"
void hkxSparselyAnimatedBool_Register()
{
    void* registered = FUN_141ab8650();
    DAT_145b0c9c0.name = "hkxSparselyAnimatedBool";
    DAT_145b0c9c0.typeName = "!hkxSparselyAnimatedBool";
    DAT_145b0c9c0.first = DAT_141ab8620;
    DAT_145b0c9c0.second = DAT_141ab8640;
    DAT_145b0c9c0.registered = registered;
    DAT_145b0c9c0.objectSize = 0x30;
}
}   // namespace f4m_142aea6f0

// @f4 0x142aea750
namespace f4m_142aea750 {
// Registers the Havok "hkxSparselyAnimatedInt" type descriptor (src: the type-name
// string in the executable) by building the descriptor through the shared ctor.
extern "C" void FUN_1414ff350(void* dest, const char* name, const void* data,
                              uint32_t size, uint64_t a5, uint32_t a6,
                              uint64_t a7, uint32_t a8, uint64_t a9,
                              uint32_t a10, uint64_t a11, uint64_t a12,
                              uint32_t a13, uint32_t a14);

extern char DAT_145b0c9f0;
extern char DAT_145b06e30;
extern char DAT_142e072b0;

void RegisterHKXSparselyAnimatedInt()
{
    FUN_1414ff350(&DAT_145b0c9f0, "hkxSparselyAnimatedInt", &DAT_145b06e30,
                  0x30, 0, 0, 0, 0, (uint64_t)&DAT_142e072b0, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142aea750

// @f4 0x142aea7c0
namespace f4m_142aea7c0 {
struct hkClass;

// Registration record of a Havok type.
struct hkTypeInfo
{
    const char* typeName;          // 0x00
    const char* scopedName;        // 0x08
    void (*finishLoadedObject)();  // 0x10
    void (*cleanupLoadedObject)(); // 0x18
    const hkClass* vtableClass;    // 0x20
    uint64_t size;                 // 0x28

    void Set(const char* name, const char* scoped, void (*finish)(), void (*cleanup)(), const hkClass* klass,
             uint64_t objectSize)
    {
        typeName = name;
        scopedName = scoped;
        finishLoadedObject = finish;
        cleanupLoadedObject = cleanup;
        vtableClass = klass;
        size = objectSize;
    }
};

extern hkTypeInfo DAT_145b0ca40;

const hkClass* FUN_141ab8820();
void DAT_141ab87f0();
void DAT_141ab8810();

// Registers hkxSparselyAnimatedInt at startup.
void FUN_142aea7c0()
{
    DAT_145b0ca40.Set("hkxSparselyAnimatedInt", "!hkxSparselyAnimatedInt", DAT_141ab87f0, DAT_141ab8810, FUN_141ab8820(),
                      0x30);
}
}   // namespace f4m_142aea7c0

// @f4 0x142aea820
namespace f4m_142aea820 {
extern unsigned char DAT_142e07390[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b0cac0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142aea820()
{
    FUN_1414ff350(DAT_145b0cac0, "hkxEnum", DAT_145b06e30, 32, 0, 0, 0, 0, DAT_142e07390, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142aea820

// @f4 0x142aea890
namespace f4m_142aea890 {
extern unsigned char DAT_142e07340[];
extern unsigned char DAT_145b0ca70[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142aea890()
{
    FUN_1414ff350(DAT_145b0ca70, "hkxEnumItem", 0, 16, 0, 0, 0, 0, DAT_142e07340, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142aea890

// @f4 0x142aea8f0
namespace f4m_142aea8f0 {
extern const char* DAT_145b0cb10;
extern const char* DAT_145b0cb18;
extern void* DAT_145b0cb20;
extern void* DAT_145b0cb28;
extern void* DAT_145b0cb30;
extern unsigned __int64 DAT_145b0cb38;
void* FUN_141ab8a30();
void FUN_141ab8a00(void* apObject);
void FUN_141ab8a20(void* apObject);

void FUN_142aea8f0()
{
	void* pType = FUN_141ab8a30();
	DAT_145b0cb10 = "hkxEnum";
	DAT_145b0cb18 = "!hkxEnum";
	DAT_145b0cb20 = FUN_141ab8a00;
	DAT_145b0cb28 = FUN_141ab8a20;
	DAT_145b0cb30 = pType;
	DAT_145b0cb38 = 0x20;
}
}   // namespace f4m_142aea8f0

// @f4 0x142aea950
namespace f4m_142aea950 {
extern unsigned char DAT_142e073b8[];
extern unsigned char DAT_145b0c9f0[];
extern unsigned char DAT_145b0cb40[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142aea950()
{
    FUN_1414ff350(DAT_145b0cb40, "hkxSparselyAnimatedEnum", DAT_145b0c9f0, 56, 0, 0, 0, 0, DAT_142e073b8, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142aea950

// @f4 0x142aea9c0
namespace f4m_142aea9c0 {
extern const char* DAT_145b0cb90;
extern const char* DAT_145b0cb98;
extern void* DAT_145b0cba0;
extern void* DAT_145b0cba8;
extern void* DAT_145b0cbb0;
extern unsigned __int64 DAT_145b0cbb8;
void* FUN_141ab8a70();
void FUN_141ab8a40(void* apObject);
void FUN_141ab8a60(void* apObject);

void FUN_142aea9c0()
{
	void* pType = FUN_141ab8a70();
	DAT_145b0cb90 = "hkxSparselyAnimatedEnum";
	DAT_145b0cb98 = "!hkxSparselyAnimatedEnum";
	DAT_145b0cba0 = FUN_141ab8a40;
	DAT_145b0cba8 = FUN_141ab8a60;
	DAT_145b0cbb0 = pType;
	DAT_145b0cbb8 = 0x38;
}
}   // namespace f4m_142aea9c0

// @f4 0x142aeaa20
namespace f4m_142aeaa20 {
extern unsigned char DAT_142e07470[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b0cbc0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142aeaa20()
{
    FUN_1414ff350(DAT_145b0cbc0, "hkxSparselyAnimatedString", DAT_145b06e30, 48, 0, 0, 0, 0, DAT_142e07470, 2, 0, 0, 0, 2);
}
}   // namespace f4m_142aeaa20

// @f4 0x142aeaa90
namespace f4m_142aeaa90 {
extern const char* DAT_145b0cc10;
extern const char* DAT_145b0cc18;
extern void* DAT_145b0cc20;
extern void* DAT_145b0cc28;
extern void* DAT_145b0cc30;
extern unsigned __int64 DAT_145b0cc38;
void* FUN_141ab9180();
void FUN_141ab9150(void* apObject);
void FUN_141ab9170(void* apObject);

void FUN_142aeaa90()
{
	void* pType = FUN_141ab9180();
	DAT_145b0cc10 = "hkxSparselyAnimatedString";
	DAT_145b0cc18 = "!hkxSparselyAnimatedString";
	DAT_145b0cc20 = FUN_141ab9150;
	DAT_145b0cc28 = FUN_141ab9170;
	DAT_145b0cc30 = pType;
	DAT_145b0cc38 = 0x30;
}
}   // namespace f4m_142aeaa90

// @f4 0x142aeaaf0
namespace f4m_142aeaaf0 {
extern unsigned char DAT_143840f00[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b0cc40[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142aeaaf0()
{
    FUN_1414ff350(DAT_145b0cc40, "hkxAnimatedFloat", DAT_145b06e30, 40, 0, 0, 0, 0, DAT_143840f00, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142aeaaf0

// @f4 0x142aeab60
namespace f4m_142aeab60 {
extern uint64_t DAT_1438410a8;
extern uint64_t DAT_143840f38;

void FUN_142aeab60()
{
    DAT_143840f38 = DAT_1438410a8;
}
}   // namespace f4m_142aeab60

// @f4 0x142aeab70
namespace f4m_142aeab70 {

extern uint64_t DAT_145b0ccb8;
extern const char* DAT_145b0cc90;
extern void* DAT_145b0ccb0;
extern const char* DAT_145b0cc98;
extern void (*DAT_145b0cca0)();
extern void (*DAT_145b0cca8)();

void* FUN_141ab9370();
void DAT_141ab9340();
void DAT_141ab9360();

// Fills a global class descriptor record.
void FUN_142aeab70()
{
    void* parent = FUN_141ab9370();
    DAT_145b0ccb8 = 0x28;
    DAT_145b0cc90 = "hkxAnimatedFloat";
    DAT_145b0cc98 = "!hkxAnimatedFloat";
    DAT_145b0cca0 = DAT_141ab9340;
    DAT_145b0cca8 = DAT_141ab9360;
    DAT_145b0ccb0 = parent;
}

}   // namespace f4m_142aeab70

// @f4 0x142aeabd0
namespace f4m_142aeabd0 {
extern unsigned char DAT_143840f80[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b0ccc0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142aeabd0()
{
    FUN_1414ff350(DAT_145b0ccc0, "hkxAnimatedVector", DAT_145b06e30, 40, 0, 0, 0, 0, DAT_143840f80, 2, 0, 0, 0, 2);
}
}   // namespace f4m_142aeabd0

// @f4 0x142aeac40
namespace f4m_142aeac40 {
extern uint64_t DAT_1438410a8;
extern uint64_t DAT_143840fb8;

void FUN_142aeac40()
{
    DAT_143840fb8 = DAT_1438410a8;
}
}   // namespace f4m_142aeac40

// @f4 0x142aeac50
namespace f4m_142aeac50 {

extern uint64_t DAT_145b0cd38;
extern const char* DAT_145b0cd10;
extern void* DAT_145b0cd30;
extern const char* DAT_145b0cd18;
extern void (*DAT_145b0cd20)();
extern void (*DAT_145b0cd28)();

void* FUN_141ab9550();
void FUN_141ab9520();
void FUN_141ab9540();

// Fills a global class descriptor record.
void FUN_142aeac50()
{
    void* parent = FUN_141ab9550();
    DAT_145b0cd38 = 0x28;
    DAT_145b0cd10 = "hkxAnimatedVector";
    DAT_145b0cd18 = "!hkxAnimatedVector";
    DAT_145b0cd20 = FUN_141ab9520;
    DAT_145b0cd28 = FUN_141ab9540;
    DAT_145b0cd30 = parent;
}

}   // namespace f4m_142aeac50

// @f4 0x142aeacb0
namespace f4m_142aeacb0 {
extern unsigned char DAT_142e07588[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b0cd40[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142aeacb0()
{
    FUN_1414ff350(DAT_145b0cd40, "hkxAnimatedQuaternion", DAT_145b06e30, 32, 0, 0, 0, 0, DAT_142e07588, 1, 0, 0, 0, 2);
}
}   // namespace f4m_142aeacb0

// @f4 0x142aead20
namespace f4m_142aead20 {
// src: Havok 2014 SDK (class name hkxAnimatedQuaternion)
// Static records of the hkxAnimatedQuaternion class: name, memory-tracker name, value, and object size.
extern const char* DAT_145b0cd90;
extern const char* DAT_145b0cd98;
extern void* DAT_145b0cda0;
extern void* DAT_145b0cda8;
extern void* DAT_145b0cdb0;
extern int64_t DAT_145b0cdb8;
extern char DAT_141ab96e0;
extern char DAT_141ab9700;
void* FUN_141ab9710(void);

// Fills the static class record for hkxAnimatedQuaternion (32-byte object).
void FUN_142aead20(void) {
  void* parent = FUN_141ab9710();
  DAT_145b0cdb8 = 0x20;
  DAT_145b0cd90 = "hkxAnimatedQuaternion";
  DAT_145b0cd98 = "!hkxAnimatedQuaternion";
  DAT_145b0cda0 = &DAT_141ab96e0;
  DAT_145b0cda8 = &DAT_141ab9700;
  DAT_145b0cdb0 = parent;
}
}   // namespace f4m_142aead20

// @f4 0x142aead80
namespace f4m_142aead80 {
extern unsigned char DAT_143841030[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b0cdc0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142aead80()
{
    FUN_1414ff350(DAT_145b0cdc0, "hkxAnimatedMatrix", DAT_145b06e30, 40, 0, 0, 0, 0, DAT_143841030, 2, 0, 0, 0, 2);
}
}   // namespace f4m_142aead80

// @f4 0x142aeadf0
namespace f4m_142aeadf0 {
extern uint64_t DAT_1438410a8;
extern uint64_t DAT_143841068;

void FUN_142aeadf0()
{
    DAT_143841068 = DAT_1438410a8;
}
}   // namespace f4m_142aeadf0

// @f4 0x142aeae00
namespace f4m_142aeae00 {

extern uint64_t DAT_145b0ce38;
extern const char* DAT_145b0ce10;
extern void* DAT_145b0ce30;
extern const char* DAT_145b0ce18;
extern void (*DAT_145b0ce20)();
extern void (*DAT_145b0ce28)();

void* FUN_141ab98d0();
void DAT_141ab98a0();
void DAT_141ab98c0();

// Fills a global class descriptor record.
void FUN_142aeae00()
{
    void* parent = FUN_141ab98d0();
    DAT_145b0ce38 = 0x28;
    DAT_145b0ce10 = "hkxAnimatedMatrix";
    DAT_145b0ce18 = "!hkxAnimatedMatrix";
    DAT_145b0ce20 = DAT_141ab98a0;
    DAT_145b0ce28 = DAT_141ab98c0;
    DAT_145b0ce30 = parent;
}

}   // namespace f4m_142aeae00

// @f4 0x142aeae60
namespace f4m_142aeae60 {
extern unsigned char DAT_142e076b0[];
extern unsigned char DAT_142e076e0[];
extern unsigned char DAT_145b0ce40[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142aeae60()
{
    FUN_1414ff350(DAT_145b0ce40, "hkxAttribute", 0, 16, 0, 0, DAT_142e076b0, 1, DAT_142e076e0, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142aeae60

// @f4 0x142aeaed0
namespace f4m_142aeaed0 {
void FUN_142bfcb30();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aeaed0()
{
    FUN_142936bcc(FUN_142bfcb30);
}
}   // namespace f4m_142aeaed0

// @f4 0x142aeaee0
namespace f4m_142aeaee0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0ce90;
extern const hkClass DAT_145b06e30;
extern hkClassEnum const DAT_142e07c90[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkMeshBody"); named like the bound hkClassInit_ siblings
void hkClassInit_hkMeshBody()
{
    FUN_1414ff350(&DAT_145b0ce90, "hkMeshBody", &DAT_145b06e30, 0x10, 0, 0, DAT_142e07c90, 1, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142aeaee0

// @f4 0x142aeaf40
namespace f4m_142aeaf40 {
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b0cee0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142aeaf40()
{
    FUN_1414ff350(DAT_145b0cee0, "hkMeshMaterial", DAT_145b06e30, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142aeaf40

// @f4 0x142aeafa0
namespace f4m_142aeafa0 {
extern unsigned char DAT_1438416b0[];
extern unsigned char DAT_145b0cf80[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142aeafa0()
{
    FUN_1414ff350(DAT_145b0cf80, "hkMeshSectionCinfo", 0, 64, 0, 0, 0, 0, DAT_1438416b0, 9, 0, 0, 0, 2);
}
}   // namespace f4m_142aeafa0
