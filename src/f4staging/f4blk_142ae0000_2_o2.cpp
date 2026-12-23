// src/f4staging/f4blk_142ae0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae2060
namespace f4m_142ae2060 {
extern unsigned char DAT_145b07190[];
extern unsigned char DAT_145b08510[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142ae2060()
{
    FUN_1414ff350(DAT_145b07190, "hknpCompoundShapeKeyMask", DAT_145b08510, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae2060

// @f4 0x142ae20c0
namespace f4m_142ae20c0 {
struct HkClass;
struct HkClassInterface;
struct HkClassEnum;
struct HkClassMember;
struct HkCustomAttributes;

extern HkClass DAT_145b071e0;
extern HkClass DAT_145b07140;
extern const HkClassMember DAT_142dcd0e0;
extern const HkCustomAttributes DAT_142dcd128;

HkClass* FUN_1414ff350(HkClass* descriptor, const char* name, const HkClass* parent, int32_t objectSize,
                      const HkClassInterface* interfaces, int32_t interfaceCount,
                      const HkClassEnum* enums, int32_t enumCount,
                      const HkClassMember* members, int32_t memberCount,
                      const void* defaults, const HkCustomAttributes* attributes,
                      uint32_t flags, int32_t version);

void FUN_142ae20c0()
{
    FUN_1414ff350(&DAT_145b071e0, "hknpDynamicCompoundShape", &DAT_145b07140, 0xd0,
                  0, 0, 0, 0, &DAT_142dcd0e0, 1, 0, &DAT_142dcd128, 0, 1);
}
}   // namespace f4m_142ae20c0

// @f4 0x142ae2130
namespace f4m_142ae2130 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* FUN_1418916e0();
void FUN_1418916b0();
void FUN_1418916d0();

extern const char* DAT_145b07230;
extern const char* DAT_145b07238;
extern void (*DAT_145b07240)();
extern void (*DAT_145b07248)();
extern void* DAT_145b07250;
extern uint64_t DAT_145b07258;

void FUN_142ae2130()
{
    void* parent = FUN_1418916e0();
    DAT_145b07258 = 0xd0;
    DAT_145b07230 = "hknpDynamicCompoundShape";
    DAT_145b07238 = "!hknpDynamicCompoundShape";
    DAT_145b07240 = FUN_1418916b0;
    DAT_145b07248 = FUN_1418916d0;
    DAT_145b07250 = parent;
}
}   // namespace f4m_142ae2130

// @f4 0x142ae2190
namespace f4m_142ae2190 {
extern "C" {
    extern void* DAT_145b06c80;
    extern void* DAT_143831bc0;
    extern float DAT_143831bb0;
}

void FUN_142ae2190() {
    void* temp = DAT_145b06c80;
    DAT_143831bc0 = temp;
    DAT_145b06c80 = (void*)&DAT_143831bb0;
}
}   // namespace f4m_142ae2190

// @f4 0x142ae21b0
namespace f4m_142ae21b0 {
extern "C" {
    extern void* DAT_145b06c80;
    extern void* DAT_143831c40;
    extern float DAT_143831c30;
}

void FUN_142ae21b0() {
    void* temp = DAT_145b06c80;
    DAT_143831c40 = temp;
    DAT_145b06c80 = (void*)&DAT_143831c30;
}
}   // namespace f4m_142ae21b0

// @f4 0x142ae21d0
namespace f4m_142ae21d0 {
extern unsigned char DAT_145b07280[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142ae21d0()
{
    FUN_1414ff350(DAT_145b07280, "hkBufferedStreamWriter", 0, 48, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae21d0

// @f4 0x142ae2240
namespace f4m_142ae2240 {
extern unsigned char DAT_145b072e8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ae2240()
{
	FUN_1414a5bf0(DAT_145b072e8, 0);
}
}   // namespace f4m_142ae2240

// @f4 0x142ae2250
namespace f4m_142ae2250 {
extern unsigned char DAT_142dce910[];
extern unsigned char DAT_142dce938[];
extern unsigned char DAT_143831fe0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b072f0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142ae2250()
{
    FUN_1414ff350(DAT_145b072f0, "hkaAnimationBinding", DAT_145b06e30, 88, 0, 0, DAT_142dce910, 1, DAT_143831fe0, 6, DAT_142dce938, 0, 0, 3);
}
}   // namespace f4m_142ae2250

// @f4 0x142ae22d0
namespace f4m_142ae22d0 {
extern uint64_t DAT_143831fd0;
extern uint64_t DAT_1438320b8;

void FUN_142ae22d0()
{
    DAT_1438320b8 = DAT_143831fd0;
}
}   // namespace f4m_142ae22d0

// @f4 0x142ae22e0
namespace f4m_142ae22e0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* FUN_1418b8c60();
void FUN_1418b8c20();
void FUN_1418b8c50();

extern const char* DAT_145b07340;
extern const char* DAT_145b07348;
extern void (*DAT_145b07350)();
extern void (*DAT_145b07358)();
extern void* DAT_145b07360;
extern uint64_t DAT_145b07368;

void FUN_142ae22e0()
{
    void* parent = FUN_1418b8c60();
    DAT_145b07368 = 0x58;
    DAT_145b07340 = "hkaAnimationBinding";
    DAT_145b07348 = "!hkaAnimationBinding";
    DAT_145b07350 = FUN_1418b8c20;
    DAT_145b07358 = FUN_1418b8c50;
    DAT_145b07360 = parent;
}
}   // namespace f4m_142ae22e0

// @f4 0x142ae2340
namespace f4m_142ae2340 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b07370;
extern const hkClass DAT_145b06e30;
extern hkClassMember const DAT_142dcea60[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkaAnimationContainer"); named like the bound hkClassInit_ siblings
void hkClassInit_hkaAnimationContainer()
{
    FUN_1414ff350(&DAT_145b07370, "hkaAnimationContainer", &DAT_145b06e30, 0x60, 0, 0,
                  0, 0, DAT_142dcea60, 5, 0, 0, 0, 1);
}
}   // namespace f4m_142ae2340

// @f4 0x142ae23b0
namespace f4m_142ae23b0 {
extern const char* DAT_145b073c0;
extern const char* DAT_145b073c8;
extern void* DAT_145b073d0;
extern void* DAT_145b073d8;
extern void* DAT_145b073e0;
extern unsigned __int64 DAT_145b073e8;
void* FUN_1418b8d50();
void FUN_1418b8d20(void* apObject);
void FUN_1418b8d40(void* apObject);

void FUN_142ae23b0()
{
	void* pType = FUN_1418b8d50();
	DAT_145b073c0 = "hkaAnimationContainer";
	DAT_145b073c8 = "!hkaAnimationContainer";
	DAT_145b073d0 = FUN_1418b8d20;
	DAT_145b073d8 = FUN_1418b8d40;
	DAT_145b073e0 = pType;
	DAT_145b073e8 = 0x60;
}
}   // namespace f4m_142ae23b0

// @f4 0x142ae2410
namespace f4m_142ae2410 {
struct HkClass;
struct HkClassInterface;
struct HkClassEnum;
struct HkClassMember;
struct HkCustomAttributes;

extern HkClass DAT_145b073f0;
extern const HkClass DAT_145b06e30;
extern const HkClassEnum DAT_142dcebf8;
extern const HkClassMember DAT_142dcec20;

HkClass* FUN_1414ff350(HkClass* descriptor, const char* name, const HkClass* parent,
                      int32_t objectSize, const HkClassInterface* interfaces, int32_t interfaceCount,
                      const HkClassEnum* enums, int32_t enumCount,
                      const HkClassMember* members, int32_t memberCount,
                      const void* defaults, const HkCustomAttributes* attributes,
                      uint32_t flags, int32_t version);

void FUN_142ae2410()
{
    FUN_1414ff350(&DAT_145b073f0, "hkaSkeletonMapper", &DAT_145b06e30, 0xc0,
                  0, 0, &DAT_142dcebf8, 1, &DAT_142dcec20, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae2410

// @f4 0x142ae2480
namespace f4m_142ae2480 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* FUN_1418ba8e0();

extern unsigned char DAT_1418ba8a0[];
extern unsigned char DAT_1418ba8d0[];
extern const char* DAT_145b07440;
extern const char* DAT_145b07448;
extern void* DAT_145b07450;
extern void* DAT_145b07458;
extern void* DAT_145b07460;
extern uint64_t DAT_145b07468;

void FUN_142ae2480()
{
    void* parent = FUN_1418ba8e0();
    DAT_145b07468 = 0xc0;
    DAT_145b07440 = "hkaSkeletonMapper";
    DAT_145b07448 = "!hkaSkeletonMapper";
    DAT_145b07450 = DAT_1418ba8a0;
    DAT_145b07458 = DAT_1418ba8d0;
    DAT_145b07460 = parent;
}
}   // namespace f4m_142ae2480

// @f4 0x142ae24e0
namespace f4m_142ae24e0 {
extern uint64_t DAT_143832110;
extern uint64_t DAT_143832130;

void FUN_142ae24e0()
{
    DAT_143832130 = DAT_143832110;
}
}   // namespace f4m_142ae24e0

// @f4 0x142ae24f0
namespace f4m_142ae24f0 {
// FUN_142ae24f0: static initialiser for the reflection class record of hkbBehaviorGraph
// (object size 0x1b0, one enum, 0x22 members, version 1).

struct hkClassRecord
{
    unsigned char pad00[0x50];
};

extern hkClassRecord DAT_145b07470;
extern hkClassRecord DAT_145b077a0;
extern unsigned char DAT_142dcece8[];
extern unsigned char DAT_143832120[];

void FUN_1414ff350(hkClassRecord* a_class, const char* a_name, const hkClassRecord* a_parent, int a_objectSize,
                   const void* a_interfaces, int a_numInterfaces, const void* a_enums, int a_numEnums,
                   const void* a_members, int a_numMembers, const void* a_defaults, const void* a_attributes,
                   uint32_t a_flags, int a_version);

void FUN_142ae24f0()
{
    FUN_1414ff350(&DAT_145b07470, "hkbBehaviorGraph", &DAT_145b077a0, 0x1b0, 0, 0, DAT_142dcece8, 1,
                  DAT_143832120, 0x22, 0, 0, 0, 1);
}
}   // namespace f4m_142ae24f0

// @f4 0x142ae2570
namespace f4m_142ae2570 {
void FUN_1418ba960(void* object);
void FUN_1418ba980(void* object);
void* FUN_1418ba990();

struct TypeInfo_142ae2570
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142ae2570 DAT_145b074c0;

// Registers the Havok type info for hkbBehaviorGraph.
void FUN_142ae2570()
{
    void* classInfo = FUN_1418ba990();
    DAT_145b074c0.name = "hkbBehaviorGraph";
    DAT_145b074c0.scopedName = "!hkbBehaviorGraph";
    DAT_145b074c0.finishLoaded = FUN_1418ba960;
    DAT_145b074c0.cleanupLoaded = FUN_1418ba980;
    DAT_145b074c0.classInfo = classInfo;
    DAT_145b074c0.size = 0x1b0;
}
}   // namespace f4m_142ae2570

// @f4 0x142ae25d0
namespace f4m_142ae25d0 {
extern unsigned char DAT_142dcf0f0[];
extern unsigned char DAT_142dcf140[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b074f0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142ae25d0()
{
    FUN_1414ff350(DAT_145b074f0, "hkbCharacterData", DAT_145b06e30, 240, 0, 0, 0, 0, DAT_142dcf140, 17, DAT_142dcf0f0, 0, 0, 10);
}
}   // namespace f4m_142ae25d0

// @f4 0x142ae2640
namespace f4m_142ae2640 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* FUN_1418baa00();

extern unsigned char DAT_1418ba9d0[];
extern unsigned char DAT_1418ba9f0[];
extern const char* DAT_145b07540;
extern const char* DAT_145b07548;
extern void* DAT_145b07550;
extern void* DAT_145b07558;
extern void* DAT_145b07560;
extern uint64_t DAT_145b07568;

void FUN_142ae2640()
{
    void* parent = FUN_1418baa00();
    DAT_145b07568 = 0xf0;
    DAT_145b07540 = "hkbCharacterData";
    DAT_145b07548 = "!hkbCharacterData";
    DAT_145b07550 = DAT_1418ba9d0;
    DAT_145b07558 = DAT_1418ba9f0;
    DAT_145b07560 = parent;
}
}   // namespace f4m_142ae2640

// @f4 0x142ae26a0
namespace f4m_142ae26a0 {
extern unsigned char DAT_142dcf530[];
extern unsigned char DAT_145b07570[];
extern unsigned char DAT_145b096d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae26a0()
{
    FUN_1414ff350(DAT_145b07570, "hknpRagdollData", DAT_145b096d0, 144, 0, 0, 0, 0, DAT_142dcf530, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae26a0

// @f4 0x142ae2710
namespace f4m_142ae2710 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* FUN_1418baa70();
void FUN_1418baa40();
void FUN_1418baa60();

extern const char* DAT_145b075c0;
extern const char* DAT_145b075c8;
extern void (*DAT_145b075d0)();
extern void (*DAT_145b075d8)();
extern void* DAT_145b075e0;
extern uint64_t DAT_145b075e8;

void FUN_142ae2710()
{
    void* parent = FUN_1418baa70();
    DAT_145b075e8 = 0x90;
    DAT_145b075c0 = "hknpRagdollData";
    DAT_145b075c8 = "!hknpRagdollData";
    DAT_145b075d0 = FUN_1418baa40;
    DAT_145b075d8 = FUN_1418baa60;
    DAT_145b075e0 = parent;
}
}   // namespace f4m_142ae2710

// @f4 0x142ae2770
namespace f4m_142ae2770 {
extern unsigned char DAT_142dcf870[];
extern unsigned char DAT_142dcf8e8[];
extern unsigned char DAT_145b07600[];
extern unsigned char DAT_145b077a0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142ae2770()
{
    FUN_1414ff350(DAT_145b07600, "BSiStateTaggingGenerator", DAT_145b077a0, 160, 0, 0, 0, 0, DAT_142dcf870, 3, DAT_142dcf8e8, 0, 0, 1);
}
}   // namespace f4m_142ae2770

// @f4 0x142ae27e0
namespace f4m_142ae27e0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* FUN_1418bc750();
void FUN_1418bc720();
void FUN_1418bc740();

extern uint64_t DAT_145b07678;
extern const char* DAT_145b07650;
extern const char* DAT_145b07658;
extern void (*DAT_145b07660)();
extern void (*DAT_145b07668)();
extern void* DAT_145b07670;

void FUN_142ae27e0()
{
    void* parent = FUN_1418bc750();
    DAT_145b07678 = 0xa0;
    DAT_145b07650 = "BSiStateTaggingGenerator";
    DAT_145b07658 = "!BSiStateTaggingGenerator";
    DAT_145b07660 = FUN_1418bc720;
    DAT_145b07668 = FUN_1418bc740;
    DAT_145b07670 = parent;
}
}   // namespace f4m_142ae27e0

// @f4 0x142ae2840
namespace f4m_142ae2840 {
extern unsigned char DAT_142dcf790[];
extern unsigned char DAT_145b07680[];
extern unsigned char DAT_145b09750[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142ae2840()
{
    FUN_1414ff350(DAT_145b07680, "BSiStateTaggingStateListener", DAT_145b09750, 24, 0, 0, 0, 0, DAT_142dcf790, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142ae2840

// @f4 0x142ae28b0
namespace f4m_142ae28b0 {
extern const char* DAT_145b076d0;
extern const char* DAT_145b076d8;
extern void* DAT_145b076e0;
extern void* DAT_145b076e8;
extern void* DAT_145b076f0;
extern unsigned __int64 DAT_145b076f8;
void* FUN_1418bc7b0();
void FUN_1418bc780(void* apObject);
void FUN_1418bc7a0(void* apObject);

void FUN_142ae28b0()
{
	void* pType = FUN_1418bc7b0();
	DAT_145b076d0 = "BSiStateTaggingStateListener";
	DAT_145b076d8 = "!BSiStateTaggingStateListener";
	DAT_145b076e0 = FUN_1418bc780;
	DAT_145b076e8 = FUN_1418bc7a0;
	DAT_145b076f0 = pType;
	DAT_145b076f8 = 0x18;
}
}   // namespace f4m_142ae28b0

// @f4 0x142ae2910
namespace f4m_142ae2910 {
extern uint64_t DAT_143832910;
extern uint64_t DAT_143832ae8;

void FUN_142ae2910()
{
    DAT_143832ae8 = DAT_143832910;
}
}   // namespace f4m_142ae2910

// @f4 0x142ae2920
namespace f4m_142ae2920 {
extern unsigned char DAT_142dd09e8[];
extern const char DAT_142dd0a10[];
extern unsigned char DAT_143832920[];
extern unsigned char DAT_145b07710[];
extern unsigned char DAT_145b09870[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, const char*, int64_t, int, uint32_t);

void FUN_142ae2920()
{
    FUN_1414ff350(DAT_145b07710, "hkbPoseMatchingGenerator", DAT_145b09870, 304, 0, 0, DAT_142dd09e8, 1, DAT_143832920, 18, DAT_142dd0a10, 0, 0, 2);
}
}   // namespace f4m_142ae2920

// @f4 0x142ae29a0
namespace f4m_142ae29a0 {
void* FUN_1418d14f0();
void FUN_1418d14b0();
void DAT_1418d14e0();

extern const char* DAT_145b07760;
extern const char* DAT_145b07768;
extern void (*DAT_145b07770)();
extern void (*DAT_145b07778)();
extern void* DAT_145b07780;
extern uint64_t DAT_145b07788;

// Static initializer: fills the class description record for hkbPoseMatchingGenerator.
void FUN_142ae29a0()
{
    void* parent = FUN_1418d14f0();
    DAT_145b07788 = 0x130;
    DAT_145b07760 = "hkbPoseMatchingGenerator";
    DAT_145b07768 = "!hkbPoseMatchingGenerator";
    DAT_145b07770 = FUN_1418d14b0;
    DAT_145b07778 = DAT_1418d14e0;
    DAT_145b07780 = parent;
}
}   // namespace f4m_142ae29a0

// @f4 0x142ae2a00
namespace f4m_142ae2a00 {
extern unsigned char DAT_142dd1f90[];
extern unsigned char DAT_145b077a0[];
extern unsigned char DAT_145b09b90[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae2a00()
{
    FUN_1414ff350(DAT_145b077a0, "hkbGenerator", DAT_145b09b90, 136, 0, 0, 0, 0, DAT_142dd1f90, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142ae2a00

// @f4 0x142ae2a70
namespace f4m_142ae2a70 {
extern unsigned char DAT_142dd2040[];
extern unsigned char DAT_145b077a0[];
extern unsigned char DAT_145b077f0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae2a70()
{
    FUN_1414ff350(DAT_145b077f0, "hkbBehaviorReferenceGenerator", DAT_145b077a0, 152, 0, 0, 0, 0, DAT_142dd2040, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae2a70

// @f4 0x142ae2ae0
namespace f4m_142ae2ae0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* FUN_1418e1bf0();
extern unsigned char DAT_1418e1bc0[];
extern unsigned char DAT_1418e1be0[];
extern const char* DAT_145b07840;
extern const char* DAT_145b07848;
extern void* DAT_145b07850;
extern void* DAT_145b07858;
extern void* DAT_145b07860;
extern uint64_t DAT_145b07868;

void FUN_142ae2ae0()
{
    void* parent = FUN_1418e1bf0();
    DAT_145b07868 = 0x98;
    DAT_145b07840 = "hkbBehaviorReferenceGenerator";
    DAT_145b07848 = "!hkbBehaviorReferenceGenerator";
    DAT_145b07850 = DAT_1418e1bc0;
    DAT_145b07858 = DAT_1418e1be0;
    DAT_145b07860 = parent;
}
}   // namespace f4m_142ae2ae0

// @f4 0x142ae2b40
namespace f4m_142ae2b40 {
extern uint64_t DAT_1438333d0;
extern uint64_t DAT_1438335a8;

void FUN_142ae2b40()
{
    DAT_1438335a8 = DAT_1438333d0;
}
}   // namespace f4m_142ae2b40

// @f4 0x142ae2b50
namespace f4m_142ae2b50 {
// FUN_142ae2b50: static initialiser for the reflection class record of "hkbClipGenerator".

struct hkClassRecord
{
    unsigned char pad00[0x50];
};

extern unsigned char DAT_142dd21d0[];
extern unsigned char DAT_142dd2300[];
extern unsigned char DAT_1438333e0[];
extern hkClassRecord DAT_145b077a0;
extern hkClassRecord DAT_145b078c0;

void FUN_1414ff350(hkClassRecord* a_class, const char* a_name, const hkClassRecord* a_parent, int a_objectSize,
                   const void* a_interfaces, int a_numInterfaces, const void* a_enums, int a_numEnums,
                   const void* a_members, int a_numMembers, const void* a_defaults, const void* a_attributes,
                   uint32_t a_flags, int a_version);

void FUN_142ae2b50()
{
    FUN_1414ff350(&DAT_145b078c0, "hkbClipGenerator", &DAT_145b077a0, 0x160, 0, 0, DAT_142dd21d0, 2, DAT_1438333e0, 0x1c, DAT_142dd2300, 0, 0, 4);
}
}   // namespace f4m_142ae2b50

// @f4 0x142ae2bd0
namespace f4m_142ae2bd0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_142dd2220[];
extern unsigned char DAT_145b07870[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142ae2bd0()
{
    FUN_1414ff350(DAT_145b07870, "hkbClipGeneratorEcho", 0, 16,
                  0, 0, 0, 0, DAT_142dd2220, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142ae2bd0

// @f4 0x142ae2c30
namespace f4m_142ae2c30 {
extern const char* DAT_145b07910;
extern const char* DAT_145b07918;
extern void* DAT_145b07920;
extern void* DAT_145b07928;
extern void* DAT_145b07930;
extern unsigned __int64 DAT_145b07938;
void* FUN_1418e1cb0();
void FUN_1418e1c80(void* apObject);
void FUN_1418e1ca0(void* apObject);

void FUN_142ae2c30()
{
	void* pType = FUN_1418e1cb0();
	DAT_145b07910 = "hkbClipGenerator";
	DAT_145b07918 = "!hkbClipGenerator";
	DAT_145b07920 = FUN_1418e1c80;
	DAT_145b07928 = FUN_1418e1ca0;
	DAT_145b07930 = pType;
	DAT_145b07938 = 0x160;
}
}   // namespace f4m_142ae2c30

// @f4 0x142ae2c90
namespace f4m_142ae2c90 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_142dd2448[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b07990[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142ae2c90()
{
    FUN_1414ff350(DAT_145b07990, "hkbClipTriggerArray", DAT_145b06e30, 32,
                  0, 0, 0, 0, DAT_142dd2448, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae2c90

// @f4 0x142ae2d00
namespace f4m_142ae2d00 {
extern const char* DAT_145b079e0;
extern const char* DAT_145b079e8;
extern void* DAT_145b079f0;
extern void* DAT_145b079f8;
extern void* DAT_145b07a00;
extern unsigned __int64 DAT_145b07a08;
void* FUN_1418e1da0();
void FUN_1418e1d70(void* apObject);
void FUN_1418e1d90(void* apObject);

void FUN_142ae2d00()
{
	void* pType = FUN_1418e1da0();
	DAT_145b079e0 = "hkbClipTriggerArray";
	DAT_145b079e8 = "!hkbClipTriggerArray";
	DAT_145b079f0 = FUN_1418e1d70;
	DAT_145b079f8 = FUN_1418e1d90;
	DAT_145b07a00 = pType;
	DAT_145b07a08 = 0x20;
}
}   // namespace f4m_142ae2d00

// @f4 0x142ae2d60
namespace f4m_142ae2d60 {
extern unsigned char DAT_142dd22e8[];
extern unsigned char DAT_142dd2380[];
extern unsigned char DAT_145b07940[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142ae2d60()
{
    FUN_1414ff350(DAT_145b07940, "hkbClipTrigger", 0, 32, 0, 0, 0, 0, DAT_142dd2380, 5, DAT_142dd22e8, 0, 0, 1);
}
}   // namespace f4m_142ae2d60

// @f4 0x142ae2dd0
namespace f4m_142ae2dd0 {
extern unsigned char DAT_142dd28c0[];
extern unsigned char DAT_142dd2cd0[];
extern unsigned char DAT_145b07a10[];
extern unsigned char DAT_145b0a110[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142ae2dd0()
{
    FUN_1414ff350(DAT_145b07a10, "hkbSequence", DAT_145b0a110, 256, 0, 0, 0, 0, DAT_142dd28c0, 15, DAT_142dd2cd0, 0, 0, 0);
}
}   // namespace f4m_142ae2dd0

// @f4 0x142ae2e40
namespace f4m_142ae2e40 {
extern const char* DAT_145b07a60;
extern const char* DAT_145b07a68;
extern void* DAT_145b07a70;
extern void* DAT_145b07a78;
extern void* DAT_145b07a80;
extern unsigned __int64 DAT_145b07a88;
void* FUN_1418e1e70();
void FUN_1418e1e40(void* apObject);
void FUN_1418e1e60(void* apObject);

void FUN_142ae2e40()
{
	void* pType = FUN_1418e1e70();
	DAT_145b07a60 = "hkbSequence";
	DAT_145b07a68 = "!hkbSequence";
	DAT_145b07a70 = FUN_1418e1e40;
	DAT_145b07a78 = FUN_1418e1e60;
	DAT_145b07a80 = pType;
	DAT_145b07a88 = 0x100;
}
}   // namespace f4m_142ae2e40

// @f4 0x142ae2ea0
namespace f4m_142ae2ea0 {
extern unsigned char DAT_142dd2f50[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b07a90[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142ae2ea0()
{
    FUN_1414ff350(DAT_145b07a90, "hkbProjectStringData", DAT_145b06e30, 128, 0, 0, 0, 0, DAT_142dd2f50, 10, 0, 0, 0, 2);
}
}   // namespace f4m_142ae2ea0

// @f4 0x142ae2f10
namespace f4m_142ae2f10 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* FUN_1418e23c0();
void FUN_1418e2390();
void FUN_1418e23b0();

extern const char* DAT_145b07ae0;
extern const char* DAT_145b07ae8;
extern void (*DAT_145b07af0)();
extern void (*DAT_145b07af8)();
extern void* DAT_145b07b00;
extern uint64_t DAT_145b07b08;

void FUN_142ae2f10()
{
    void* parent = FUN_1418e23c0();
    DAT_145b07b08 = 0x80;
    DAT_145b07ae0 = "hkbProjectStringData";
    DAT_145b07ae8 = "!hkbProjectStringData";
    DAT_145b07af0 = FUN_1418e2390;
    DAT_145b07af8 = FUN_1418e23b0;
    DAT_145b07b00 = parent;
}
}   // namespace f4m_142ae2f10

// @f4 0x142ae2f70
namespace f4m_142ae2f70 {
extern uint64_t DAT_143833928;
extern uint64_t DAT_143833940;
extern uint64_t DAT_143833920;
extern uint64_t DAT_143833968;

// src: REASONED; Copies two static values in order.
void FUN_142ae2f70() {
    DAT_143833940 = DAT_143833928;
    DAT_143833968 = DAT_143833920;
}
}   // namespace f4m_142ae2f70

// @f4 0x142ae2f90
namespace f4m_142ae2f90 {
extern unsigned char DAT_142dd32c0[];
extern unsigned char DAT_142dd3370[];
extern unsigned char DAT_143833930[];
extern unsigned char DAT_145b077a0[];
extern unsigned char DAT_145b07b10[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void FUN_142ae2f90()
{
    FUN_1414ff350(DAT_145b07b10, "hkbTransitionEffect", DAT_145b077a0, 168, 0, 0, DAT_142dd32c0, 2, DAT_143833930, 6, DAT_142dd3370, 0, 0, 0);
}
}   // namespace f4m_142ae2f90
