// src/f4staging/f4blk_142af0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142afd040
namespace f4m_142afd040 {
extern const void* DAT_146567b40;
extern const void* DAT_146567b48;
extern void (*DAT_146567b50)();
extern void (*DAT_146567b58)();
extern void* DAT_146567b60;
extern unsigned __int64 DAT_146567b68;
extern char DAT_142ddb690[];
extern char DAT_142e55728[];
void* FUN_141de46b0();
void FUN_141de4680();
void FUN_141de46a0();

void FUN_142afd040()
{
	void* pResult = FUN_141de46b0();
	DAT_146567b40 = DAT_142ddb690;
	DAT_146567b48 = DAT_142e55728;
	DAT_146567b50 = FUN_141de4680;
	DAT_146567b58 = FUN_141de46a0;
	DAT_146567b60 = pResult;
	DAT_146567b68 = 0x80;
}
}   // namespace f4m_142afd040

// @f4 0x142afd0a0
namespace f4m_142afd0a0 {
extern unsigned char DAT_142e55800[];
extern unsigned char DAT_142e558a0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146567b70[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142afd0a0()
{
    FUN_1414ff350(DAT_146567b70, "hkbHandle", DAT_145b06e30, 48, 0, 0, 0, 0, DAT_142e55800, 4, DAT_142e558a0, 0, 0, 2);
}
}   // namespace f4m_142afd0a0

// @f4 0x142afd110
namespace f4m_142afd110 {
extern const char* DAT_146567bc0;
extern const char* DAT_146567bc8;
extern void* DAT_146567bd0;
extern void* DAT_146567bd8;
extern void* DAT_146567be0;
extern unsigned __int64 DAT_146567be8;
void* FUN_141de47f0();
void FUN_141de47c0(void* apObject);
void FUN_141de47e0(void* apObject);

void FUN_142afd110()
{
	void* pType = FUN_141de47f0();
	DAT_146567bc0 = "hkbHandle";
	DAT_146567bc8 = "!hkbHandle";
	DAT_146567bd0 = FUN_141de47c0;
	DAT_146567bd8 = FUN_141de47e0;
	DAT_146567be0 = pType;
	DAT_146567be8 = 0x30;
}
}   // namespace f4m_142afd110

// @f4 0x142afd170
namespace f4m_142afd170 {
extern unsigned char DAT_142e55ce0[];
extern unsigned char DAT_142e55e70[];
extern unsigned char DAT_145b0b200[];
extern unsigned char DAT_146567bf0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142afd170()
{
    FUN_1414ff350(DAT_146567bf0, "hkbJigglerGroup", DAT_145b0b200, 88, 0, 0, 0, 0, DAT_142e55ce0, 10, DAT_142e55e70, 0, 0, 1);
}
}   // namespace f4m_142afd170

// @f4 0x142afd1e0
namespace f4m_142afd1e0 {
extern const void* DAT_146567c40;
extern const void* DAT_146567c48;
extern void (*DAT_146567c50)();
extern void (*DAT_146567c58)();
extern void* DAT_146567c60;
extern unsigned __int64 DAT_146567c68;
extern char DAT_142e563c0[];
extern char DAT_142e563d0[];
void* FUN_141de4870();
void FUN_141de4830();
void FUN_141de4860();

void FUN_142afd1e0()
{
	void* pResult = FUN_141de4870();
	DAT_146567c40 = DAT_142e563c0;
	DAT_146567c48 = DAT_142e563d0;
	DAT_146567c50 = FUN_141de4830;
	DAT_146567c58 = FUN_141de4860;
	DAT_146567c60 = pResult;
	DAT_146567c68 = 0x58;
}
}   // namespace f4m_142afd1e0

// @f4 0x142afd240
namespace f4m_142afd240 {
extern uint64_t DAT_143858420;
extern uint64_t DAT_143858468;

void FUN_142afd240()
{
    DAT_143858468 = DAT_143858420;
}
}   // namespace f4m_142afd240

// @f4 0x142afd250
namespace f4m_142afd250 {
extern unsigned char DAT_142e56460[];
extern unsigned char DAT_142e564a0[];
extern unsigned char DAT_143858430[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_146567c70[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142afd250()
{
    FUN_1414ff350(DAT_146567c70, "hkbJigglerModifier", DAT_145b0a110, 152, 0, 0, DAT_142e564a0, 1, DAT_143858430, 6, DAT_142e56460, 0, 0, 1);
}
}   // namespace f4m_142afd250

// @f4 0x142afd2d0
namespace f4m_142afd2d0 {
extern const char* DAT_146567cc0;
extern const char* DAT_146567cc8;
extern void* DAT_146567cd0;
extern void* DAT_146567cd8;
extern void* DAT_146567ce0;
extern unsigned __int64 DAT_146567ce8;
void* FUN_141de4a10();
void FUN_141de49e0(void* apObject);
void FUN_141de4a00(void* apObject);

void FUN_142afd2d0()
{
	void* pType = FUN_141de4a10();
	DAT_146567cc0 = "hkbJigglerModifier";
	DAT_146567cc8 = "!hkbJigglerModifier";
	DAT_146567cd0 = FUN_141de49e0;
	DAT_146567cd8 = FUN_141de4a00;
	DAT_146567ce0 = pType;
	DAT_146567ce8 = 0x98;
}
}   // namespace f4m_142afd2d0

// @f4 0x142afd330
namespace f4m_142afd330 {
extern unsigned char DAT_142e56640[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146567cf0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afd330()
{
    FUN_1414ff350(DAT_146567cf0, "hkbJigglerModifierInternalState", DAT_145b06e30, 56, 0, 0, 0, 0, DAT_142e56640, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142afd330

// @f4 0x142afd3a0
namespace f4m_142afd3a0 {
extern const void* DAT_146567d40;
extern const void* DAT_146567d48;
extern void (*DAT_146567d50)();
extern void (*DAT_146567d58)();
extern void* DAT_146567d60;
extern unsigned __int64 DAT_146567d68;
extern char DAT_142e56708[];
extern char DAT_142e56728[];
void* FUN_141de4a80();
void FUN_141de4a50();
void FUN_141de4a70();

void FUN_142afd3a0()
{
	void* pResult = FUN_141de4a80();
	DAT_146567d40 = DAT_142e56708;
	DAT_146567d48 = DAT_142e56728;
	DAT_146567d50 = FUN_141de4a50;
	DAT_146567d58 = FUN_141de4a70;
	DAT_146567d60 = pResult;
	DAT_146567d68 = 0x38;
}
}   // namespace f4m_142afd3a0

// @f4 0x142afd400
namespace f4m_142afd400 {
extern unsigned char DAT_142e569b0[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_146567dc0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142afd400()
{
    FUN_1414ff350(DAT_146567dc0, "hkbKeyframeBonesModifier", DAT_145b0a110, 112, 0, 0, 0, 0, DAT_142e569b0, 2, 0, 0, 0, 3);
}
}   // namespace f4m_142afd400

// @f4 0x142afd470
namespace f4m_142afd470 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_146567d70;
extern hkClassMember const DAT_142e56840[];
extern unsigned char const DAT_142e568e0[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbKeyframeBonesModifierKeyframeInfo"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbKeyframeBonesModifierKeyframeInfo()
{
    FUN_1414ff350(&DAT_146567d70, "hkbKeyframeBonesModifierKeyframeInfo", 0, 0x30, 0, 0,
                  0, 0, DAT_142e56840, 4, DAT_142e568e0, 0, 0, 0);
}
}   // namespace f4m_142afd470

// @f4 0x142afd4e0
namespace f4m_142afd4e0 {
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

extern hkTypeInfo DAT_146567e10;
const void* FUN_141de4c70();
void FUN_141de4c40(void* object, int finishing);
void FUN_141de4c60(void* object);

// src: string ("hkbKeyframeBonesModifier" type info registration)
void InitTypeInfo_hkbKeyframeBonesModifier()
{
    const void* vtable = FUN_141de4c70();
    DAT_146567e10.typeName = "hkbKeyframeBonesModifier";
    DAT_146567e10.scopedName = "!hkbKeyframeBonesModifier";
    DAT_146567e10.finishLoadedObject = FUN_141de4c40;
    DAT_146567e10.cleanupLoadedObject = FUN_141de4c60;
    DAT_146567e10.vtable = vtable;
    DAT_146567e10.size = 0x70;
}
}   // namespace f4m_142afd4e0

// @f4 0x142afd540
namespace f4m_142afd540 {
extern unsigned char DAT_142e56e38[];
extern unsigned char DAT_142e56e70[];
extern unsigned char DAT_145b0b200[];
extern unsigned char DAT_146567e50[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142afd540()
{
    FUN_1414ff350(DAT_146567e50, "hkbLayer", DAT_145b0b200, 96, 0, 0, 0, 0, DAT_142e56e70, 10, DAT_142e56e38, 0, 0, 1);
}
}   // namespace f4m_142afd540

// @f4 0x142afd5b0
namespace f4m_142afd5b0 {
extern const char* DAT_146567ea0;
extern const char* DAT_146567ea8;
extern void* DAT_146567eb0;
extern void* DAT_146567eb8;
extern void* DAT_146567ec0;
extern unsigned __int64 DAT_146567ec8;
void* FUN_141de4d00();
void FUN_141de4cd0(void* apObject);
void FUN_141de4cf0(void* apObject);

void FUN_142afd5b0()
{
	void* pType = FUN_141de4d00();
	DAT_146567ea0 = "hkbLayer";
	DAT_146567ea8 = "!hkbLayer";
	DAT_146567eb0 = FUN_141de4cd0;
	DAT_146567eb8 = FUN_141de4cf0;
	DAT_146567ec0 = pType;
	DAT_146567ec8 = 0x60;
}
}   // namespace f4m_142afd5b0

// @f4 0x142afd610
namespace f4m_142afd610 {
extern uint64_t DAT_143858630;
extern uint64_t DAT_1438586a0;

void FUN_142afd610()
{
    DAT_1438586a0 = DAT_143858630;
}
}   // namespace f4m_142afd610

// @f4 0x142afd620
namespace f4m_142afd620 {
extern unsigned char DAT_142e57388[];
extern unsigned char DAT_142e57480[];
extern unsigned char DAT_143858640[];
extern unsigned char DAT_145b077a0[];
extern unsigned char DAT_146567f20[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void FUN_142afd620()
{
    FUN_1414ff350(DAT_146567f20, "hkbLayerGenerator", DAT_145b077a0, 184, 0, 0, DAT_142e57388, 1, DAT_143858640, 6, DAT_142e57480, 0, 0, 0);
}
}   // namespace f4m_142afd620

// @f4 0x142afd6a0
namespace f4m_142afd6a0 {
extern unsigned char DAT_142e573e0[];
extern unsigned char DAT_143858730[];
extern unsigned char DAT_146567ed0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afd6a0()
{
    FUN_1414ff350(DAT_146567ed0, "hkbLayerGeneratorLayerInternalState", 0, 16, 0, 0, DAT_142e573e0, 1, DAT_143858730, 7, 0, 0, 0, 0);
}
}   // namespace f4m_142afd6a0

// @f4 0x142afd710
namespace f4m_142afd710 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* FUN_141de4da0();
void FUN_141de4d70();
void FUN_141de4d90();

extern uint64_t DAT_146567f98;
extern const char* DAT_146567f70;
extern const char* DAT_146567f78;
extern void (*DAT_146567f80)();
extern void (*DAT_146567f88)();
extern void* DAT_146567f90;

void FUN_142afd710()
{
    void* parent = FUN_141de4da0();
    DAT_146567f98 = 0xb8;
    DAT_146567f70 = "hkbLayerGenerator";
    DAT_146567f78 = "!hkbLayerGenerator";
    DAT_146567f80 = FUN_141de4d70;
    DAT_146567f88 = FUN_141de4d90;
    DAT_146567f90 = parent;
}
}   // namespace f4m_142afd710

// @f4 0x142afd770
namespace f4m_142afd770 {
extern uint64_t DAT_143858638;
extern uint64_t DAT_1438587b8;

void FUN_142afd770()
{
    DAT_1438587b8 = DAT_143858638;
}
}   // namespace f4m_142afd770

// @f4 0x142afd780
namespace f4m_142afd780 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass DAT_146567fa0;
extern const hkClass DAT_145b06e30;
extern const hkClassMember DAT_142e575e0[];

hkClass* FUN_1414ff350(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
    const hkClassInterface* interfaces, int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
    const hkClassMember* members, int32_t memberCount, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void FUN_142afd780()
{
    FUN_1414ff350(&DAT_146567fa0, "hkbLayerGeneratorInternalState", &DAT_145b06e30, 0x30,
        0, 0, 0, 0, DAT_142e575e0, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142afd780

// @f4 0x142afd7f0
namespace f4m_142afd7f0 {
extern const char* DAT_146567ff0;
extern const char* DAT_146567ff8;
extern void* DAT_146568000;
extern void* DAT_146568008;
extern void* DAT_146568010;
extern unsigned __int64 DAT_146568018;
void* FUN_141de4e40();
void FUN_141de4e10(void* apObject);
void FUN_141de4e30(void* apObject);

void FUN_142afd7f0()
{
	void* pType = FUN_141de4e40();
	DAT_146567ff0 = "hkbLayerGeneratorInternalState";
	DAT_146567ff8 = "!hkbLayerGeneratorInternalState";
	DAT_146568000 = FUN_141de4e10;
	DAT_146568008 = FUN_141de4e30;
	DAT_146568010 = pType;
	DAT_146568018 = 0x30;
}
}   // namespace f4m_142afd7f0

// @f4 0x142afd850
namespace f4m_142afd850 {
extern unsigned char DAT_142e576c0[];
extern const char DAT_142e57e60[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_146568020[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void FUN_142afd850()
{
    FUN_1414ff350(DAT_146568020, "hkbLookAtModifier", DAT_145b0a110, 256, 0, 0, 0, 0, DAT_142e576c0, 20, DAT_142e57e60, 0, 0, 3);
}
}   // namespace f4m_142afd850

// @f4 0x142afd8c0
namespace f4m_142afd8c0 {
extern const void* DAT_146568070;
extern const void* DAT_146568078;
extern void (*DAT_146568080)();
extern void (*DAT_146568088)();
extern void* DAT_146568090;
extern unsigned __int64 DAT_146568098;
extern char DAT_142ddc1c0[];
extern char DAT_142e58460[];
void* FUN_141de5180();
void FUN_141de5150();
void FUN_141de5170();

void FUN_142afd8c0()
{
	void* pResult = FUN_141de5180();
	DAT_146568070 = DAT_142ddc1c0;
	DAT_146568078 = DAT_142e58460;
	DAT_146568080 = FUN_141de5150;
	DAT_146568088 = FUN_141de5170;
	DAT_146568090 = pResult;
	DAT_146568098 = 0x100;
}
}   // namespace f4m_142afd8c0

// @f4 0x142afd920
namespace f4m_142afd920 {
extern unsigned char DAT_142e58480[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_1465680a0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afd920()
{
    FUN_1414ff350(DAT_1465680a0, "hkbLookAtModifierInternalState", DAT_145b06e30, 48, 0, 0, 0, 0, DAT_142e58480, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142afd920

// @f4 0x142afd990
namespace f4m_142afd990 {
// src: modding community (Havok hkTypeInfo)
struct hkTypeInfo_142afd990
{
    const char* typeName;       // 0x00
    const char* scopedName;     // 0x08
    void (*finishLoaded)();     // 0x10
    void (*cleanupLoaded)();    // 0x18
    const void* vtable;         // 0x20
    uint64_t    size;           // 0x28
};

extern hkTypeInfo_142afd990 DAT_1465680f0;

const void* FUN_141de51f0(); // the class's vtable
void        FUN_141de51c0(); // finishes a loaded object
void        FUN_141de51e0(); // cleans up a loaded object

// Static initialiser: the type info of hkbLookAtModifierInternalState.
void FUN_142afd990()
{
    const void* vtable = FUN_141de51f0();
    DAT_1465680f0.typeName = "hkbLookAtModifierInternalState";
    DAT_1465680f0.scopedName = "!hkbLookAtModifierInternalState";
    DAT_1465680f0.finishLoaded = FUN_141de51c0;
    DAT_1465680f0.cleanupLoaded = FUN_141de51e0;
    DAT_1465680f0.vtable = vtable;
    DAT_1465680f0.size = 0x30;
}
}   // namespace f4m_142afd990

// @f4 0x142afd9f0
namespace f4m_142afd9f0 {
extern unsigned char DAT_142e58560[];
extern unsigned char DAT_142e58790[];
extern unsigned char DAT_145b077a0[];
extern unsigned char DAT_146568120[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142afd9f0()
{
    FUN_1414ff350(DAT_146568120, "hkbManualSelectorGenerator", DAT_145b077a0, 208, 0, 0, 0, 0, DAT_142e58560, 8, DAT_142e58790, 0, 0, 3);
}
}   // namespace f4m_142afd9f0

// @f4 0x142afda60
namespace f4m_142afda60 {
extern const void* DAT_146568170;
extern const void* DAT_146568178;
extern void (*DAT_146568180)();
extern void (*DAT_146568188)();
extern void* DAT_146568190;
extern unsigned __int64 DAT_146568198;
extern char DAT_142e58a08[];
extern char DAT_142e58a28[];
void* FUN_141de5320();
void FUN_141de52f0();
void FUN_141de5310();

void FUN_142afda60()
{
	void* pResult = FUN_141de5320();
	DAT_146568170 = DAT_142e58a08;
	DAT_146568178 = DAT_142e58a28;
	DAT_146568180 = FUN_141de52f0;
	DAT_146568188 = FUN_141de5310;
	DAT_146568190 = pResult;
	DAT_146568198 = 0xd0;
}
}   // namespace f4m_142afda60

// @f4 0x142afdac0
namespace f4m_142afdac0 {
extern unsigned char DAT_142e58a50[];
extern unsigned char DAT_1465681a0[];
extern unsigned char DAT_145b06e30[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afdac0()
{
    FUN_1414ff350(DAT_1465681a0, "hkbManualSelectorGeneratorInternalState", DAT_145b06e30, 40, 0, 0, 0, 0, DAT_142e58a50, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142afdac0

// @f4 0x142afdb30
namespace f4m_142afdb30 {
extern uint64_t DAT_146568218;
extern const char* DAT_1465681f0;
extern void* DAT_146568210;
extern const char* DAT_1465681f8;
extern void (*DAT_146568200)();
extern void (*DAT_146568208)();

void* FUN_141de5390();
void DAT_141de5360();
void DAT_141de5380();

// Fills a global class descriptor record.
void FUN_142afdb30()
{
    void* parent = FUN_141de5390();
    DAT_146568218 = 0x28;
    DAT_1465681f0 = "hkbManualSelectorGeneratorInternalState";
    DAT_1465681f8 = "!hkbManualSelectorGeneratorInternalState";
    DAT_146568200 = DAT_141de5360;
    DAT_146568208 = DAT_141de5380;
    DAT_146568210 = parent;
}
}   // namespace f4m_142afdb30

// @f4 0x142afdb90
namespace f4m_142afdb90 {
extern unsigned char DAT_142e58b50[];
extern unsigned char DAT_142e58d10[];
extern unsigned char DAT_142e58d20[];
extern unsigned char DAT_145b07b10[];
extern unsigned char DAT_146568220[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, void*, int, int);

void FUN_142afdb90()
{
    FUN_1414ff350(DAT_146568220, "hkbManualSelectorTransitionEffect", DAT_145b07b10, 232, 0, 0, 0, 0, DAT_142e58b50, 7, DAT_142e58d20, DAT_142e58d10, 0, 0);
}
}   // namespace f4m_142afdb90

// @f4 0x142afdc10
namespace f4m_142afdc10 {
void FUN_141de5530(void* object);
void FUN_141de5550(void* object);
void* FUN_141de5560();

struct TypeInfo_142afdc10
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142afdc10 DAT_146568270;

// Registers the Havok type info for hkbManualSelectorTransitionEffect (src: STRING "hkbManualSelectorTransitionEffect").
void FUN_142afdc10()
{
    void* classInfo = FUN_141de5560();
    DAT_146568270.name = "hkbManualSelectorTransitionEffect";
    DAT_146568270.scopedName = "!hkbManualSelectorTransitionEffect";
    DAT_146568270.finishLoaded = FUN_141de5530;
    DAT_146568270.cleanupLoaded = FUN_141de5550;
    DAT_146568270.classInfo = classInfo;
    DAT_146568270.size = 0xe8;
}
}   // namespace f4m_142afdc10

// @f4 0x142afdc70
namespace f4m_142afdc70 {
void FUN_1414ff350(void* record, const char* name, void* parent, uint32_t size, void* first, int firstCount, void* second, int secondCount, void* third, int thirdCount, void* fourth, void* fifth, int sixthCount, int flags);

extern char DAT_1465682a0;
extern char DAT_145b06e30;
extern char DAT_142e58ee0;

// Static initializer: registers the hkbManualSelectorTransitionEffectInternalState class description.
void FUN_142afdc70()
{
    FUN_1414ff350(&DAT_1465682a0, "hkbManualSelectorTransitionEffectInternalState", &DAT_145b06e30, 0x18, 0, 0, 0, 0, &DAT_142e58ee0, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afdc70

// @f4 0x142afdce0
namespace f4m_142afdce0 {
extern const char* DAT_1465682f0;
extern const char* DAT_1465682f8;
extern void* DAT_146568300;
extern void* DAT_146568308;
extern void* DAT_146568310;
extern unsigned __int64 DAT_146568318;
void* FUN_141de55d0();
void FUN_141de55a0(void* apObject);
void FUN_141de55c0(void* apObject);

void FUN_142afdce0()
{
	void* pType = FUN_141de55d0();
	DAT_1465682f0 = "hkbManualSelectorTransitionEffectInternalState";
	DAT_1465682f8 = "!hkbManualSelectorTransitionEffectInternalState";
	DAT_146568300 = FUN_141de55a0;
	DAT_146568308 = FUN_141de55c0;
	DAT_146568310 = pType;
	DAT_146568318 = 0x18;
}
}   // namespace f4m_142afdce0

// @f4 0x142afdd40
namespace f4m_142afdd40 {
extern unsigned char DAT_142e58fc0[];
extern unsigned char DAT_142e58fe8[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_146568320[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142afdd40()
{
    FUN_1414ff350(DAT_146568320, "hkbMirrorModifier", DAT_145b0a110, 96, 0, 0, 0, 0, DAT_142e58fc0, 1, DAT_142e58fe8, 0, 0, 0);
}
}   // namespace f4m_142afdd40

// @f4 0x142afddb0
namespace f4m_142afddb0 {
extern const char* DAT_146568370;
extern const char* DAT_146568378;
extern void* DAT_146568380;
extern void* DAT_146568388;
extern void* DAT_146568390;
extern unsigned __int64 DAT_146568398;
void* FUN_141de5700();
void FUN_141de56d0(void* apObject);
void FUN_141de56f0(void* apObject);

void FUN_142afddb0()
{
	void* pType = FUN_141de5700();
	DAT_146568370 = "hkbMirrorModifier";
	DAT_146568378 = "!hkbMirrorModifier";
	DAT_146568380 = FUN_141de56d0;
	DAT_146568388 = FUN_141de56f0;
	DAT_146568390 = pType;
	DAT_146568398 = 0x60;
}
}   // namespace f4m_142afddb0

// @f4 0x142afde10
namespace f4m_142afde10 {
extern unsigned char DAT_142e59060[];
extern unsigned char DAT_145b077a0[];
extern unsigned char DAT_1465683a0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afde10()
{
    FUN_1414ff350(DAT_1465683a0, "hkbModifierGenerator", DAT_145b077a0, 152, 0, 0, 0, 0, DAT_142e59060, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142afde10

// @f4 0x142afde80
namespace f4m_142afde80 {
extern const void* DAT_1465683f0;
extern const void* DAT_1465683f8;
extern void (*DAT_146568400)();
extern void (*DAT_146568408)();
extern void* DAT_146568410;
extern unsigned __int64 DAT_146568418;
extern char DAT_142ddddc0[];
extern char DAT_142e590b0[];
void* FUN_141de5770();
void FUN_141de5740();
void FUN_141de5760();

void FUN_142afde80()
{
	void* pResult = FUN_141de5770();
	DAT_1465683f0 = DAT_142ddddc0;
	DAT_1465683f8 = DAT_142e590b0;
	DAT_146568400 = FUN_141de5740;
	DAT_146568408 = FUN_141de5760;
	DAT_146568410 = pResult;
	DAT_146568418 = 0x98;
}
}   // namespace f4m_142afde80

// @f4 0x142afdee0
namespace f4m_142afdee0 {
extern unsigned char DAT_142e590f8[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_146568420[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afdee0()
{
    FUN_1414ff350(DAT_146568420, "hkbModifierList", DAT_145b0a110, 104, 0, 0, 0, 0, DAT_142e590f8, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afdee0

// @f4 0x142afdf50
namespace f4m_142afdf50 {
extern const void* DAT_146568470;
extern const void* DAT_146568478;
extern void (*DAT_146568480)();
extern void (*DAT_146568488)();
extern void* DAT_146568490;
extern unsigned __int64 DAT_146568498;
extern char DAT_142ddd0f8[];
extern char DAT_142e59140[];
void* FUN_141de57e0();
void FUN_141de57b0();
void FUN_141de57d0();

void FUN_142afdf50()
{
	void* pResult = FUN_141de57e0();
	DAT_146568470 = DAT_142ddd0f8;
	DAT_146568478 = DAT_142e59140;
	DAT_146568480 = FUN_141de57b0;
	DAT_146568488 = FUN_141de57d0;
	DAT_146568490 = pResult;
	DAT_146568498 = 0x68;
}
}   // namespace f4m_142afdf50

// @f4 0x142afdfb0
namespace f4m_142afdfb0 {
extern unsigned char DAT_142e59188[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_1465684a0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afdfb0()
{
    FUN_1414ff350(DAT_1465684a0, "hkbModifierWrapper", DAT_145b0a110, 96, 0, 0, 0, 0, DAT_142e59188, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afdfb0
