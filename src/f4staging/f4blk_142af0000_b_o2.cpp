// src/f4staging/f4blk_142af0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142afb050
namespace f4m_142afb050 {
extern const char* DAT_1465667a0;
extern const char* DAT_1465667a8;
extern void* DAT_1465667b0;
extern void* DAT_1465667b8;
extern void* DAT_1465667c0;
extern unsigned __int64 DAT_1465667c8;
void* FUN_141de16e0();
void FUN_141de16b0(void* apObject);
void FUN_141de16d0(void* apObject);

void FUN_142afb050()
{
	void* pType = FUN_141de16e0();
	DAT_1465667a0 = "hkbDampingModifier";
	DAT_1465667a8 = "!hkbDampingModifier";
	DAT_1465667b0 = FUN_141de16b0;
	DAT_1465667b8 = FUN_141de16d0;
	DAT_1465667c0 = pType;
	DAT_1465667c8 = 0xc0;
}
}   // namespace f4m_142afb050

// @f4 0x142afb0b0
namespace f4m_142afb0b0 {
extern unsigned char DAT_142e4e380[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_1465667d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afb0b0()
{
    FUN_1414ff350(DAT_1465667d0, "hkbDampingModifierInternalState", DAT_145b06e30, 80, 0, 0, 0, 0, DAT_142e4e380, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142afb0b0

// @f4 0x142afb120
namespace f4m_142afb120 {
extern const void* DAT_146566820;
extern const void* DAT_146566828;
extern void (*DAT_146566830)();
extern void (*DAT_146566838)();
extern void* DAT_146566840;
extern unsigned __int64 DAT_146566848;
extern char DAT_142e4e498[];
extern char DAT_142e4e4b8[];
void* FUN_141de1750();
void FUN_141de1720();
void FUN_141de1740();

void FUN_142afb120()
{
	void* pResult = FUN_141de1750();
	DAT_146566820 = DAT_142e4e498;
	DAT_146566828 = DAT_142e4e4b8;
	DAT_146566830 = FUN_141de1720;
	DAT_146566838 = FUN_141de1740;
	DAT_146566840 = pResult;
	DAT_146566848 = 0x50;
}
}   // namespace f4m_142afb120

// @f4 0x142afb180
namespace f4m_142afb180 {
extern unsigned char DAT_142e4e4e0[];
extern unsigned char DAT_142e4e648[];
extern unsigned char DAT_146566850[];
extern unsigned char DAT_1465684a0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142afb180()
{
    FUN_1414ff350(DAT_146566850, "hkbDelayedModifier", DAT_1465684a0, 112, 0, 0, 0, 0, DAT_142e4e4e0, 4, DAT_142e4e648, 0, 0, 0);
}
}   // namespace f4m_142afb180

// @f4 0x142afb1f0
namespace f4m_142afb1f0 {
struct HavokTypeInfo
{
    const char* name;
    const char* scopedName;
    void (*finishLoadedObject)(void*, int);
    void (*cleanupLoadedObject)(void*);
    const void* vtable;
    size_t size;
};

extern HavokTypeInfo DAT_1465668a0;
const void* FUN_141de1880();
void FUN_141de1850(void* object, int finishing);
void FUN_141de1870(void* object);

void FUN_142afb1f0()
{
    const void* vtable = FUN_141de1880();
    DAT_1465668a0.name = "hkbDelayedModifier";
    DAT_1465668a0.scopedName = "!hkbDelayedModifier";
    DAT_1465668a0.finishLoadedObject = FUN_141de1850;
    DAT_1465668a0.cleanupLoadedObject = FUN_141de1870;
    DAT_1465668a0.vtable = vtable;
    DAT_1465668a0.size = 0x70;
}
}   // namespace f4m_142afb1f0

// @f4 0x142afb250
namespace f4m_142afb250 {
extern unsigned char DAT_142e4e730[];
extern unsigned char DAT_1465668d0[];
extern unsigned char DAT_145b06e30[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afb250()
{
    FUN_1414ff350(DAT_1465668d0, "hkbDelayedModifierInternalState", DAT_145b06e30, 24, 0, 0, 0, 0, DAT_142e4e730, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142afb250

// @f4 0x142afb2c0
namespace f4m_142afb2c0 {
extern const char* DAT_146566920;
extern const char* DAT_146566928;
extern void* DAT_146566930;
extern void* DAT_146566938;
extern void* DAT_146566940;
extern unsigned __int64 DAT_146566948;
void* FUN_141de18f0();
void FUN_141de18c0(void* apObject);
void FUN_141de18e0(void* apObject);

void FUN_142afb2c0()
{
	void* pType = FUN_141de18f0();
	DAT_146566920 = "hkbDelayedModifierInternalState";
	DAT_146566928 = "!hkbDelayedModifierInternalState";
	DAT_146566930 = FUN_141de18c0;
	DAT_146566938 = FUN_141de18e0;
	DAT_146566940 = pType;
	DAT_146566948 = 0x18;
}
}   // namespace f4m_142afb2c0

// @f4 0x142afb320
namespace f4m_142afb320 {
extern unsigned char DAT_142e4e7f0[];
extern unsigned char DAT_142e4eab8[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_146566950[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142afb320()
{
    FUN_1414ff350(DAT_146566950, "hkbDetectCloseToGroundModifier", DAT_145b0a110, 128, 0, 0, 0, 0, DAT_142e4e7f0, 7, DAT_142e4eab8, 0, 0, 2);
}
}   // namespace f4m_142afb320

// @f4 0x142afb390
namespace f4m_142afb390 {
extern const void* DAT_1465669a0;
extern const void* DAT_1465669a8;
extern void (*DAT_1465669b0)();
extern void (*DAT_1465669b8)();
extern void* DAT_1465669c0;
extern unsigned __int64 DAT_1465669c8;
extern char DAT_142e4ecd0[];
extern char DAT_142e4ecf0[];
void* FUN_141de1a20();
void FUN_141de19f0();
void FUN_141de1a10();

void FUN_142afb390()
{
	void* pResult = FUN_141de1a20();
	DAT_1465669a0 = DAT_142e4ecd0;
	DAT_1465669a8 = DAT_142e4ecf0;
	DAT_1465669b0 = FUN_141de19f0;
	DAT_1465669b8 = FUN_141de1a10;
	DAT_1465669c0 = pResult;
	DAT_1465669c8 = 0x80;
}
}   // namespace f4m_142afb390

// @f4 0x142afb3f0
namespace f4m_142afb3f0 {
extern unsigned char DAT_142e4ed10[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_1465669d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afb3f0()
{
    FUN_1414ff350(DAT_1465669d0, "hkbDetectCloseToGroundModifierInternalState", DAT_145b06e30, 24, 0, 0, 0, 0, DAT_142e4ed10, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afb3f0

// @f4 0x142afb460
namespace f4m_142afb460 {
extern const char* DAT_146566a20;
extern const char* DAT_146566a28;
extern void* DAT_146566a30;
extern void* DAT_146566a38;
extern void* DAT_146566a40;
extern unsigned __int64 DAT_146566a48;
void* FUN_141de1a90();
void FUN_141de1a60(void* apObject);
void FUN_141de1a80(void* apObject);

void FUN_142afb460()
{
	void* pType = FUN_141de1a90();
	DAT_146566a20 = "hkbDetectCloseToGroundModifierInternalState";
	DAT_146566a28 = "!hkbDetectCloseToGroundModifierInternalState";
	DAT_146566a30 = FUN_141de1a60;
	DAT_146566a38 = FUN_141de1a80;
	DAT_146566a40 = pType;
	DAT_146566a48 = 0x18;
}
}   // namespace f4m_142afb460

// @f4 0x142afb4c0
namespace f4m_142afb4c0 {
extern uint64_t DAT_143856fb0;
extern uint64_t DAT_143857048;
extern uint64_t DAT_143856fb8;
extern uint64_t DAT_143857070;

// src: REASONED; Copies two static values in order.
void FUN_142afb4c0() {
    DAT_143857048 = DAT_143856fb0;
    DAT_143857070 = DAT_143856fb8;
}
}   // namespace f4m_142afb4c0

// @f4 0x142afb4e0
namespace f4m_142afb4e0 {
extern unsigned char DAT_142e4ee10[];
extern const char DAT_142e4f040[];
extern unsigned char DAT_143856fc0[];
extern unsigned char DAT_145b077a0[];
extern unsigned char DAT_146566a50[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, const char*, int64_t, int, uint32_t);

void FUN_142afb4e0()
{
    FUN_1414ff350(DAT_146566a50, "hkbDockingGenerator", DAT_145b077a0, 224, 0, 0, DAT_142e4ee10, 2, DAT_143856fc0, 12, DAT_142e4f040, 0, 0, 1);
}
}   // namespace f4m_142afb4e0

// @f4 0x142afb560
namespace f4m_142afb560 {
extern const void* DAT_146566aa0;
extern const void* DAT_146566aa8;
extern void (*DAT_146566ab0)();
extern void (*DAT_146566ab8)();
extern void* DAT_146566ac0;
extern unsigned __int64 DAT_146566ac8;
extern char DAT_142e4f440[];
extern char DAT_142e4f458[];
void* FUN_141de1bc0();
void FUN_141de1b90();
void FUN_141de1bb0();

void FUN_142afb560()
{
	void* pResult = FUN_141de1bc0();
	DAT_146566aa0 = DAT_142e4f440;
	DAT_146566aa8 = DAT_142e4f458;
	DAT_146566ab0 = FUN_141de1b90;
	DAT_146566ab8 = FUN_141de1bb0;
	DAT_146566ac0 = pResult;
	DAT_146566ac8 = 0xe0;
}
}   // namespace f4m_142afb560

// @f4 0x142afb5c0
namespace f4m_142afb5c0 {
extern "C" {
extern char DAT_142e4f470;
extern char DAT_145b06e30;
extern char DAT_146566ad0;

// Registers a Havok behavior type descriptor in the behavior type table.
void* FUN_1414ff350(void* table, const char* name, const void* typeInfo, int size,
                    const void* reserved, int flags, const void* unused1, int unused2,
                    const void* extra, int category, const void* unused3, const void* unused4,
                    int unused5, int unused6);
}

// Registers the hkbDockingGeneratorInternalState type descriptor.
// src: STRING "hkbDockingGeneratorInternalState"
void registerHkbDockingGeneratorInternalState()
{
    FUN_1414ff350(&DAT_146566ad0, "hkbDockingGeneratorInternalState", &DAT_145b06e30, 0x20,
                  nullptr, 0, nullptr, 0, &DAT_142e4f470, 4, nullptr, nullptr, 0, 0);
}
}   // namespace f4m_142afb5c0

// @f4 0x142afb630
namespace f4m_142afb630 {
extern const char* DAT_146566b20;
extern const char* DAT_146566b28;
extern void* DAT_146566b30;
extern void* DAT_146566b38;
extern void* DAT_146566b40;
extern unsigned __int64 DAT_146566b48;
void* FUN_141de1c30();
void FUN_141de1c00(void* apObject);
void FUN_141de1c20(void* apObject);

void FUN_142afb630()
{
	void* pType = FUN_141de1c30();
	DAT_146566b20 = "hkbDockingGeneratorInternalState";
	DAT_146566b28 = "!hkbDockingGeneratorInternalState";
	DAT_146566b30 = FUN_141de1c00;
	DAT_146566b38 = FUN_141de1c20;
	DAT_146566b40 = pType;
	DAT_146566b48 = 0x20;
}
}   // namespace f4m_142afb630

// @f4 0x142afb690
namespace f4m_142afb690 {
extern unsigned char DAT_142e4f590[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_146566ba0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142afb690()
{
    FUN_1414ff350(DAT_146566ba0, "hkbEvaluateExpressionModifier", DAT_145b0a110, 120, 0, 0, 0, 0, DAT_142e4f590, 3, 0, 0, 0, 1);
}
}   // namespace f4m_142afb690

// @f4 0x142afb700
namespace f4m_142afb700 {
extern unsigned char DAT_142e4f610[];
extern unsigned char DAT_146566b50[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afb700()
{
    FUN_1414ff350(DAT_146566b50, "hkbEvaluateExpressionModifierInternalExpressionData", 0, 2, 0, 0, 0, 0, DAT_142e4f610, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142afb700

// @f4 0x142afb760
namespace f4m_142afb760 {
struct HavokTypeInfo
{
    const char* name;
    const char* scopedName;
    void (*finish)(void* object, int finishing);
    void (*cleanup)(void* object);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo DAT_146566bf0;
void FUN_141de1d80(void* object, int finishing);
void FUN_141de1da0(void* object);
const void* FUN_141de1db0();

void FUN_142afb760()
{
    const void* modifierVtable = FUN_141de1db0();
    DAT_146566bf0.name = "hkbEvaluateExpressionModifier";
    DAT_146566bf0.scopedName = "!hkbEvaluateExpressionModifier";
    DAT_146566bf0.finish = FUN_141de1d80;
    DAT_146566bf0.cleanup = FUN_141de1da0;
    DAT_146566bf0.vtable = modifierVtable;
    DAT_146566bf0.objectSize = 0x78;
}
}   // namespace f4m_142afb760

// @f4 0x142afb7c0
namespace f4m_142afb7c0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass DAT_146566c70;
extern const hkClass DAT_145b06e30;
extern const hkClassMember DAT_142e4f808;

hkClass* FUN_1414ff350(hkClass* type, const char* name, const hkClass* parent,
    int objectSize, const hkClassInterface* interfaces, int interfaceCount,
    const hkClassEnum* enums, int enumCount, const hkClassMember* members,
    int memberCount, const void* defaults, const hkCustomAttributes* attributes,
    uint32_t flags, int version);

void FUN_142afb7c0()
{
    FUN_1414ff350(&DAT_146566c70, "hkbExpressionDataArray",
        &DAT_145b06e30, 0x20, 0, 0, 0, 0, &DAT_142e4f808, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afb7c0

// @f4 0x142afb830
namespace f4m_142afb830 {
extern const char* DAT_146566cc0;
extern const char* DAT_146566cc8;
extern void* DAT_146566cd0;
extern void* DAT_146566cd8;
extern void* DAT_146566ce0;
extern unsigned __int64 DAT_146566ce8;
void* FUN_141de1e40();
void FUN_141de1e10(void* apObject);
void FUN_141de1e30(void* apObject);

void FUN_142afb830()
{
	void* pType = FUN_141de1e40();
	DAT_146566cc0 = "hkbExpressionDataArray";
	DAT_146566cc8 = "!hkbExpressionDataArray";
	DAT_146566cd0 = FUN_141de1e10;
	DAT_146566cd8 = FUN_141de1e30;
	DAT_146566ce0 = pType;
	DAT_146566ce8 = 0x20;
}
}   // namespace f4m_142afb830

// @f4 0x142afb890
namespace f4m_142afb890 {
extern const char DAT_142e4f6e0[];
extern unsigned char DAT_142e4f7b8[];
extern unsigned char DAT_143857260[];
extern unsigned char DAT_146566c20[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, const char*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void FUN_142afb890()
{
    FUN_1414ff350(DAT_146566c20, "hkbExpressionData", 0, 24, 0, 0, DAT_142e4f6e0, 1, DAT_143857260, 6, DAT_142e4f7b8, 0, 0, 0);
}
}   // namespace f4m_142afb890

// @f4 0x142afb900
namespace f4m_142afb900 {
extern uint64_t DAT_143857210;
extern uint64_t DAT_1438572e8;

void FUN_142afb900()
{
    DAT_1438572e8 = DAT_143857210;
}
}   // namespace f4m_142afb900

// @f4 0x142afb910
namespace f4m_142afb910 {
extern unsigned char DAT_142e4fac0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146566cf0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afb910()
{
    FUN_1414ff350(DAT_146566cf0, "hkbEvaluateExpressionModifierInternalState", DAT_145b06e30, 32, 0, 0, 0, 0, DAT_142e4fac0, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afb910

// @f4 0x142afb980
namespace f4m_142afb980 {
extern const char* DAT_146566d40;
extern const char* DAT_146566d48;
extern void* DAT_146566d50;
extern void* DAT_146566d58;
extern void* DAT_146566d60;
extern unsigned __int64 DAT_146566d68;
void* FUN_141de2360();
void FUN_141de2330(void* apObject);
void FUN_141de2350(void* apObject);

void FUN_142afb980()
{
	void* pType = FUN_141de2360();
	DAT_146566d40 = "hkbEvaluateExpressionModifierInternalState";
	DAT_146566d48 = "!hkbEvaluateExpressionModifierInternalState";
	DAT_146566d50 = FUN_141de2330;
	DAT_146566d58 = FUN_141de2350;
	DAT_146566d60 = pType;
	DAT_146566d68 = 0x20;
}
}   // namespace f4m_142afb980

// @f4 0x142afb9e0
namespace f4m_142afb9e0 {
extern uint64_t DAT_143857400;
extern uint64_t DAT_143857510;

void FUN_142afb9e0()
{
    DAT_143857510 = DAT_143857400;
}
}   // namespace f4m_142afb9e0

// @f4 0x142afb9f0
namespace f4m_142afb9f0 {
extern unsigned char DAT_142e4fb90[];
extern unsigned char DAT_142e4fd70[];
extern unsigned char DAT_143857410[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_146566d70[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142afb9f0()
{
    FUN_1414ff350(DAT_146566d70, "hkbEvaluateHandleModifier", DAT_145b0a110, 240, 0, 0, DAT_142e4fb90, 1, DAT_143857410, 12, DAT_142e4fd70, 0, 0, 2);
}
}   // namespace f4m_142afb9f0

// @f4 0x142afba70
namespace f4m_142afba70 {
extern const char* DAT_146566dc0;
extern const char* DAT_146566dc8;
extern void* DAT_146566dd0;
extern void* DAT_146566dd8;
extern void* DAT_146566de0;
extern unsigned __int64 DAT_146566de8;
void* FUN_141de26a0();
void FUN_141de2670(void* apObject);
void FUN_141de2690(void* apObject);

void FUN_142afba70()
{
	void* pType = FUN_141de26a0();
	DAT_146566dc0 = "hkbEvaluateHandleModifier";
	DAT_146566dc8 = "!hkbEvaluateHandleModifier";
	DAT_146566dd0 = FUN_141de2670;
	DAT_146566dd8 = FUN_141de2690;
	DAT_146566de0 = pType;
	DAT_146566de8 = 0xf0;
}
}   // namespace f4m_142afba70

// @f4 0x142afbad0
namespace f4m_142afbad0 {
extern unsigned char DAT_142e50070[];
extern unsigned char DAT_142e501d0[];
extern unsigned char DAT_146566df0[];
extern unsigned char DAT_1465684a0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142afbad0()
{
    FUN_1414ff350(DAT_146566df0, "hkbEventDrivenModifier", DAT_1465684a0, 112, 0, 0, 0, 0, DAT_142e50070, 4, DAT_142e501d0, 0, 0, 0);
}
}   // namespace f4m_142afbad0

// @f4 0x142afbb40
namespace f4m_142afbb40 {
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

extern hkTypeInfo DAT_146566e40;
const void* FUN_141de2710();
void DAT_141de26e0(void* object, int finishing);
void DAT_141de2700(void* object);

// src: string ("hkbEventDrivenModifier" type info registration)
void InitTypeInfo_hkbEventDrivenModifier()
{
    const void* vtable = FUN_141de2710();
    DAT_146566e40.typeName = "hkbEventDrivenModifier";
    DAT_146566e40.scopedName = "!hkbEventDrivenModifier";
    DAT_146566e40.finishLoadedObject = DAT_141de26e0;
    DAT_146566e40.cleanupLoadedObject = DAT_141de2700;
    DAT_146566e40.vtable = vtable;
    DAT_146566e40.size = 0x70;
}
}   // namespace f4m_142afbb40

// @f4 0x142afbba0
namespace f4m_142afbba0 {
extern unsigned char DAT_142e502c0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146566e70[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afbba0()
{
    FUN_1414ff350(DAT_146566e70, "hkbEventDrivenModifierInternalState", DAT_145b06e30, 24, 0, 0, 0, 0, DAT_142e502c0, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afbba0

// @f4 0x142afbc10
namespace f4m_142afbc10 {
extern const char* DAT_146566ec0;
extern const char* DAT_146566ec8;
extern void* DAT_146566ed0;
extern void* DAT_146566ed8;
extern void* DAT_146566ee0;
extern unsigned __int64 DAT_146566ee8;
void* FUN_141de2780();
void FUN_141de2750(void* apObject);
void FUN_141de2770(void* apObject);

void FUN_142afbc10()
{
	void* pType = FUN_141de2780();
	DAT_146566ec0 = "hkbEventDrivenModifierInternalState";
	DAT_146566ec8 = "!hkbEventDrivenModifierInternalState";
	DAT_146566ed0 = FUN_141de2750;
	DAT_146566ed8 = FUN_141de2770;
	DAT_146566ee0 = pType;
	DAT_146566ee8 = 0x18;
}
}   // namespace f4m_142afbc10

// @f4 0x142afbc70
namespace f4m_142afbc70 {
extern unsigned char DAT_142e504a0[];
extern unsigned char DAT_146576ae0[];
extern unsigned char DAT_146566f20[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afbc70()
{
    FUN_1414ff350(DAT_146566f20, "hkpSpringDamperConstraintMotor", DAT_146576ae0, 40, 0, 0, 0, 0, DAT_142e504a0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142afbc70

// @f4 0x142afbce0
namespace f4m_142afbce0 {
extern uint64_t DAT_146566f18;
extern const char* DAT_146566ef0;
extern void* DAT_146566f10;
extern const char* DAT_146566ef8;
extern void (*DAT_146566f00)();
extern void (*DAT_146566f08)();

void* FUN_141de28b0();
void DAT_141de2880();
void DAT_141de28a0();

// Fills a global class descriptor record.
void FUN_142afbce0()
{
    void* parent = FUN_141de28b0();
    DAT_146566f18 = 0x28;
    DAT_146566ef0 = "hkpSpringDamperConstraintMotor";
    DAT_146566ef8 = "!hkpSpringDamperConstraintMotor";
    DAT_146566f00 = DAT_141de2880;
    DAT_146566f08 = DAT_141de28a0;
    DAT_146566f10 = parent;
}
}   // namespace f4m_142afbce0

// @f4 0x142afbd40
namespace f4m_142afbd40 {
extern unsigned char DAT_142e506b0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146566fc0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afbd40()
{
    FUN_1414ff350(DAT_146566fc0, "hkbEventRangeDataArray", DAT_145b06e30, 32, 0, 0, 0, 0, DAT_142e506b0, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afbd40

// @f4 0x142afbdb0
namespace f4m_142afbdb0 {
void FUN_141de2a50(void* object);
void FUN_141de2a70(void* object);
void* FUN_141de2a80();

struct TypeInfo_142afbdb0
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142afbdb0 DAT_146567010;

// Registers the Havok type info for hkbEventRangeDataArray (src: STRING "hkbEventRangeDataArray").
void FUN_142afbdb0()
{
    void* classInfo = FUN_141de2a80();
    DAT_146567010.name = "hkbEventRangeDataArray";
    DAT_146567010.scopedName = "!hkbEventRangeDataArray";
    DAT_146567010.finishLoaded = FUN_141de2a50;
    DAT_146567010.cleanupLoaded = FUN_141de2a70;
    DAT_146567010.classInfo = classInfo;
    DAT_146567010.size = 0x20;
}
}   // namespace f4m_142afbdb0

// @f4 0x142afbe10
namespace f4m_142afbe10 {
extern unsigned char DAT_142e505a0[];
extern unsigned char DAT_142e50670[];
extern unsigned char DAT_143857690[];
extern unsigned char DAT_146566f70[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void FUN_142afbe10()
{
    FUN_1414ff350(DAT_146566f70, "hkbEventRangeData", 0, 32, 0, 0, DAT_142e505a0, 1, DAT_143857690, 3, DAT_142e50670, 0, 0, 0);
}
}   // namespace f4m_142afbe10

// @f4 0x142afbe80
namespace f4m_142afbe80 {
extern uint64_t DAT_143857680;
extern uint64_t DAT_1438576f0;

void FUN_142afbe80()
{
    DAT_1438576f0 = DAT_143857680;
}
}   // namespace f4m_142afbe80

// @f4 0x142afbe90
namespace f4m_142afbe90 {
extern unsigned char DAT_142e507a0[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_146567040[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afbe90()
{
    FUN_1414ff350(DAT_146567040, "hkbEventsFromRangeModifier", DAT_145b0a110, 120, 0, 0, 0, 0, DAT_142e507a0, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142afbe90

// @f4 0x142afbf00
namespace f4m_142afbf00 {
extern const char* DAT_146567090;
extern const char* DAT_146567098;
extern void* DAT_1465670a0;
extern void* DAT_1465670a8;
extern void* DAT_1465670b0;
extern unsigned __int64 DAT_1465670b8;
void* FUN_141de2ac0();
void FUN_141de2a90(void* apObject);
void FUN_141de2ab0(void* apObject);

void FUN_142afbf00()
{
	void* pType = FUN_141de2ac0();
	DAT_146567090 = "hkbEventsFromRangeModifier";
	DAT_146567098 = "!hkbEventsFromRangeModifier";
	DAT_1465670a0 = FUN_141de2a90;
	DAT_1465670a8 = FUN_141de2ab0;
	DAT_1465670b0 = pType;
	DAT_1465670b8 = 0x78;
}
}   // namespace f4m_142afbf00

// @f4 0x142afbf60
namespace f4m_142afbf60 {
extern unsigned char DAT_142e50b70[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_1465670c0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afbf60()
{
    FUN_1414ff350(DAT_1465670c0, "hkbEventsFromRangeModifierInternalState", DAT_145b06e30, 32, 0, 0, 0, 0, DAT_142e50b70, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afbf60

// @f4 0x142afbfd0
namespace f4m_142afbfd0 {
extern const char* DAT_146567110;
extern const char* DAT_146567118;
extern void* DAT_146567120;
extern void* DAT_146567128;
extern void* DAT_146567130;
extern unsigned __int64 DAT_146567138;
void* FUN_141de3260();
void FUN_141de3230(void* apObject);
void FUN_141de3250(void* apObject);

void FUN_142afbfd0()
{
	void* pType = FUN_141de3260();
	DAT_146567110 = "hkbEventsFromRangeModifierInternalState";
	DAT_146567118 = "!hkbEventsFromRangeModifierInternalState";
	DAT_146567120 = FUN_141de3230;
	DAT_146567128 = FUN_141de3250;
	DAT_146567130 = pType;
	DAT_146567138 = 0x20;
}
}   // namespace f4m_142afbfd0
