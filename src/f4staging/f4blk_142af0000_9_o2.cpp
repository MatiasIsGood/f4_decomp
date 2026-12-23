// src/f4staging/f4blk_142af0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x142af9000
namespace f4m_142af9000 {
extern float DAT_14656551c;
extern float DAT_146565514;

// Derives one global setting from another at startup.
void FUN_142af9000()
{
    DAT_146565514 = DAT_14656551c * 135.0f;
}
}   // namespace f4m_142af9000

// @f4 0x142af9020
namespace f4m_142af9020 {
extern float DAT_14656551c;
extern float DAT_146565518;

// Derives one global setting from another at startup.
void FUN_142af9020()
{
    DAT_146565518 = DAT_14656551c * 150.0f;
}
}   // namespace f4m_142af9020

// @f4 0x142af9040
namespace f4m_142af9040 {
extern float DAT_14656551c;
extern float DAT_1465654f0;

// Derives one global setting from another at startup.
void FUN_142af9040()
{
    DAT_1465654f0 = DAT_14656551c * 15.0f;
}
}   // namespace f4m_142af9040

// @f4 0x142af9060
namespace f4m_142af9060 {
extern float DAT_14656551c;
extern float DAT_1465654f4;

// Derives one global setting from another at startup.
void FUN_142af9060()
{
    DAT_1465654f4 = DAT_14656551c * 180.0f;
}
}   // namespace f4m_142af9060

// @f4 0x142af9080
namespace f4m_142af9080 {
extern float DAT_143855584;
extern float DAT_14656551c;

void FUN_142af9080()
{
    DAT_14656551c = DAT_143855584;
}
}   // namespace f4m_142af9080

// @f4 0x142af90a0
namespace f4m_142af90a0 {
extern float DAT_14656551c;
extern float DAT_1465654f8;

// Derives one global setting from another at startup.
void FUN_142af90a0()
{
    DAT_1465654f8 = DAT_14656551c * 270.0f;
}
}   // namespace f4m_142af90a0

// @f4 0x142af90c0
namespace f4m_142af90c0 {
extern float DAT_14656551c;
extern float DAT_1465654d4;

// Derives one global setting from another at startup.
void FUN_142af90c0()
{
    DAT_1465654d4 = DAT_14656551c * 30.0f;
}
}   // namespace f4m_142af90c0

// @f4 0x142af90e0
namespace f4m_142af90e0 {
extern float DAT_14656551c;
extern float DAT_14656550c;

// Derives one global setting from another at startup.
void FUN_142af90e0()
{
    DAT_14656550c = DAT_14656551c * 360.0f;
}
}   // namespace f4m_142af90e0

// @f4 0x142af9100
namespace f4m_142af9100 {
extern float DAT_14656551c;
extern float DAT_1465654e0;

// Derives one global setting from another at startup.
void FUN_142af9100()
{
    DAT_1465654e0 = DAT_14656551c * 45.0f;
}
}   // namespace f4m_142af9100

// @f4 0x142af9120
namespace f4m_142af9120 {
extern float DAT_14656551c;
extern float DAT_1465654d8;

// Derives one global setting from another at startup.
void FUN_142af9120()
{
    DAT_1465654d8 = DAT_14656551c * 5.0f;
}
}   // namespace f4m_142af9120

// @f4 0x142af9140
namespace f4m_142af9140 {
extern float DAT_14656551c;
extern float DAT_1465654ec;

// Derives one global setting from another at startup.
void FUN_142af9140()
{
    DAT_1465654ec = DAT_14656551c * 60.0f;
}
}   // namespace f4m_142af9140

// @f4 0x142af9160
namespace f4m_142af9160 {
extern float DAT_14656551c;
extern float DAT_146565510;

// Derives one global setting from another at startup.
void FUN_142af9160()
{
    DAT_146565510 = DAT_14656551c * 75.0f;
}
}   // namespace f4m_142af9160

// @f4 0x142af9180
namespace f4m_142af9180 {
extern float DAT_14656551c;
extern const float DAT_142c4cd98;
extern float DAT_146565500;

// src: reasoned name; dynamic initializer computing a scaled global from another global.
void InitScaledGlobal()
{
    DAT_146565500 = DAT_142c4cd98 * DAT_14656551c;
}
}   // namespace f4m_142af9180

// @f4 0x142af91f0
namespace f4m_142af91f0 {
extern float DAT_143855594;
extern float DAT_1465654e8;

// Derives one global setting from another at startup.
void FUN_142af91f0()
{
    DAT_1465654e8 = 1.0f / DAT_143855594;
}
}   // namespace f4m_142af91f0

// @f4 0x142af9210
namespace f4m_142af9210 {
extern float DAT_1465654e8;
extern float DAT_146565550;
extern float DAT_146565554;
extern float DAT_146565558;

void FUN_142af9210()
{
	DAT_146565550 = DAT_1465654e8;
	DAT_146565554 = DAT_1465654e8;
	DAT_146565558 = DAT_1465654e8;
}
}   // namespace f4m_142af9210

// @f4 0x142af9240
namespace f4m_142af9240 {
extern float DAT_143855594;
extern float DAT_146565540;
extern float DAT_146565544;
extern float DAT_146565548;

void FUN_142af9240()
{
	DAT_146565540 = DAT_143855594;
	DAT_146565544 = DAT_143855594;
	DAT_146565548 = DAT_143855594;
}
}   // namespace f4m_142af9240

// @f4 0x142af9270
namespace f4m_142af9270 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146565560;
extern TypeInfo DAT_146736290;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPistonController type by name.  src: STRING "BSPistonController"
void FUN_142af9270()
{
    FUN_141ba6400(&DAT_146565560, "BSPistonController", &DAT_146736290);
}
}   // namespace f4m_142af9270

// @f4 0x142af9290
namespace f4m_142af9290 {
extern float DAT_1438555f0;
extern float DAT_146565580;

// Derives one global setting from another at startup.
void FUN_142af9290()
{
    DAT_146565580 = 1.0f / DAT_1438555f0;
}
}   // namespace f4m_142af9290

// @f4 0x142af92b0
namespace f4m_142af92b0 {
extern float DAT_146565580;
extern float DAT_146565590;
extern float DAT_146565594;
extern float DAT_146565598;

void FUN_142af92b0()
{
	DAT_146565590 = DAT_146565580;
	DAT_146565594 = DAT_146565580;
	DAT_146565598 = DAT_146565580;
}
}   // namespace f4m_142af92b0

// @f4 0x142af92e0
namespace f4m_142af92e0 {
extern float DAT_1438556a4;
extern float DAT_1465655a0;

// Derives one global setting from another at startup.
void FUN_142af92e0()
{
    DAT_1465655a0 = 1.0f / DAT_1438556a4;
}
}   // namespace f4m_142af92e0

// @f4 0x142af9300
namespace f4m_142af9300 {
extern float DAT_1465655a0;
extern float DAT_1465655b0;
extern float DAT_1465655b4;
extern float DAT_1465655b8;

void FUN_142af9300()
{
	DAT_1465655b0 = DAT_1465655a0;
	DAT_1465655b4 = DAT_1465655a0;
	DAT_1465655b8 = DAT_1465655a0;
}
}   // namespace f4m_142af9300

// @f4 0x142af9330
namespace f4m_142af9330 {
extern uint32_t DAT_1465655cc;

// Static initialiser: clears the value.
void FUN_142af9330()
{
    DAT_1465655cc = 0;
}
}   // namespace f4m_142af9330

// @f4 0x142af9340
namespace f4m_142af9340 {
class BSFixedString;

extern BSFixedString DAT_1465655d0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c008f0();

// src: The initializer's string literal supplies the name.
void InitializeBhkMemorySystemFixedString()
{
    FUN_141b41d40(&DAT_1465655d0, "bhkMemorySystem");
    FUN_142936bcc(FUN_142c008f0);
}
}   // namespace f4m_142af9340

// @f4 0x142af9370
namespace f4m_142af9370 {
void FUN_142c00900();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142af9370()
{
    FUN_142936bcc(FUN_142c00900);
}
}   // namespace f4m_142af9370

// @f4 0x142af9380
namespace f4m_142af9380 {
extern unsigned char DAT_142e46350[];
extern unsigned char DAT_146565630[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142af9380()
{
    FUN_1414ff350(DAT_146565630, "hkaSplineCompressedAnimationAnimationCompressionParams", 0, 4, 0, 0, 0, 0, DAT_142e46350, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142af9380

// @f4 0x142af93e0
namespace f4m_142af93e0 {
extern char DAT_146565680;
extern char DAT_142e46140;
extern char DAT_145b08cf0;

extern void FUN_1414ff350(
    void*, const char*, void*, int,
    uint64_t, uint32_t, uint64_t, uint32_t,
    void*, uint32_t, uint64_t, uint64_t,
    uint32_t, uint32_t);

void FUN_142af93e0()
{
    FUN_1414ff350(
        &DAT_146565680,
        "hkaSplineCompressedAnimation",
        &DAT_145b08cf0,
        0xb0,
        0,
        0,
        0,
        0,
        &DAT_142e46140,
        0xd,
        0,
        0,
        0,
        0);
}
}   // namespace f4m_142af93e0

// @f4 0x142af9450
namespace f4m_142af9450 {
struct HkClass;
struct HkClassInterface;
struct HkClassEnum;
struct HkClassMember;
struct HkCustomAttributes;

extern HkClass DAT_1465655e0;
extern const HkClassEnum DAT_142e460f0[];
extern const HkClassMember DAT_143855b90[];

HkClass* FUN_1414ff350(HkClass* descriptor, const char* name, const HkClass* parent,
                      int32_t objectSize, const HkClassInterface* interfaces, int32_t interfaceCount,
                      const HkClassEnum* enums, int32_t enumCount,
                      const HkClassMember* members, int32_t memberCount,
                      const void* defaults, const HkCustomAttributes* attributes,
                      uint32_t flags, int32_t version);

void FUN_142af9450()
{
    FUN_1414ff350(&DAT_1465655e0, "hkaSplineCompressedAnimationTrackCompressionParams", 0, 0x1c,
                  0, 0, DAT_142e460f0, 2, DAT_143855b90, 12, 0, 0, 0, 0);
}
}   // namespace f4m_142af9450

// @f4 0x142af94c0
namespace f4m_142af94c0 {
extern const char* DAT_1465656d0;
extern const char* DAT_1465656d8;
extern void* DAT_1465656e0;
extern void* DAT_1465656e8;
extern void* DAT_1465656f0;
extern unsigned __int64 DAT_1465656f8;
void* FUN_141ddf3f0();
void FUN_141ddf3c0(void* apObject);
void FUN_141ddf3e0(void* apObject);

void FUN_142af94c0()
{
	void* pType = FUN_141ddf3f0();
	DAT_1465656d0 = "hkaSplineCompressedAnimation";
	DAT_1465656d8 = "!hkaSplineCompressedAnimation";
	DAT_1465656e0 = FUN_141ddf3c0;
	DAT_1465656e8 = FUN_141ddf3e0;
	DAT_1465656f0 = pType;
	DAT_1465656f8 = 0xb0;
}
}   // namespace f4m_142af94c0

// @f4 0x142af9520
namespace f4m_142af9520 {
extern void* DAT_143855b80;
extern void* DAT_143855b88;
extern void* DAT_143855ce0;
extern void* DAT_143855d08;
extern void* DAT_143855d30;
extern void* DAT_143855d58;

void* FUN_142af9520()
{
    DAT_143855ce0 = DAT_143855b80;
    DAT_143855d08 = DAT_143855b88;
    DAT_143855d30 = DAT_143855b88;
    DAT_143855d58 = DAT_143855b88;
    return DAT_143855b88;
}
}   // namespace f4m_142af9520

// @f4 0x142af9550
namespace f4m_142af9550 {
extern unsigned char DAT_142e46a90[];
extern const char DAT_142e46c70[];
extern unsigned char DAT_146565700[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, int);

void FUN_142af9550()
{
    FUN_1414ff350(DAT_146565700, "hknpRagdollKeyFrameHierarchyUtilityControlData", 0, 48, 0, 0, 0, 0, DAT_142e46a90, 12, DAT_142e46c70, 0, 0, 0);
}
}   // namespace f4m_142af9550

// @f4 0x142af95c0
namespace f4m_142af95c0 {
extern unsigned char DAT_142e477c0[];
extern unsigned char DAT_146576ae0[];
extern unsigned char DAT_146565780[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142af95c0()
{
    FUN_1414ff350(DAT_146565780, "hkpPositionConstraintMotor", DAT_146576ae0, 48, 0, 0, 0, 0, DAT_142e477c0, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142af95c0

// @f4 0x142af9630
namespace f4m_142af9630 {
extern const char* DAT_146565750;
extern const char* DAT_146565758;
extern void* DAT_146565760;
extern void* DAT_146565768;
extern void* DAT_146565770;
extern unsigned __int64 DAT_146565778;
void* FUN_141ddf5c0();
void FUN_141ddf590(void* apObject);
void FUN_141ddf5b0(void* apObject);

void FUN_142af9630()
{
	void* pType = FUN_141ddf5c0();
	DAT_146565750 = "hkpPositionConstraintMotor";
	DAT_146565758 = "!hkpPositionConstraintMotor";
	DAT_146565760 = FUN_141ddf590;
	DAT_146565768 = FUN_141ddf5b0;
	DAT_146565770 = pType;
	DAT_146565778 = 0x30;
}
}   // namespace f4m_142af9630

// @f4 0x142af9690
namespace f4m_142af9690 {
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_1465657d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142af9690()
{
    FUN_1414ff350(DAT_1465657d0, "hkbCustomIdSelector", DAT_145b06e30, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142af9690

// @f4 0x142af96f0
namespace f4m_142af96f0 {
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146565820[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142af96f0()
{
    FUN_1414ff350(DAT_146565820, "hkbGeneratorOutputListener", DAT_145b06e30, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142af96f0

// @f4 0x142af9750
namespace f4m_142af9750 {
extern unsigned char DAT_142e47948[];
extern unsigned char DAT_145b077a0[];
extern unsigned char DAT_146565870[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142af9750()
{
    FUN_1414ff350(DAT_146565870, "hkbProceduralBlenderGenerator", DAT_145b077a0, 144, 0, 0, 0, 0, DAT_142e47948, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142af9750

// @f4 0x142af97c0
namespace f4m_142af97c0 {
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_1465658c0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142af97c0()
{
    FUN_1414ff350(DAT_1465658c0, "hkbStateChooser", DAT_145b06e30, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142af97c0

// @f4 0x142af9820
namespace f4m_142af9820 {
extern unsigned char DAT_142e47998[];
extern unsigned char DAT_1465657d0[];
extern unsigned char DAT_146565910[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142af9820()
{
    FUN_1414ff350(DAT_146565910, "hkbStateChooserWrapper", DAT_1465657d0, 24, 0, 0, 0, 0, DAT_142e47998, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142af9820

// @f4 0x142af9890
namespace f4m_142af9890 {
extern const char* DAT_146565960;
extern const char* DAT_146565968;
extern void* DAT_146565970;
extern void* DAT_146565978;
extern void* DAT_146565980;
extern unsigned __int64 DAT_146565988;
void* FUN_141ddf8e0();
void FUN_141ddf8b0(void* apObject);
void FUN_141ddf8d0(void* apObject);

void FUN_142af9890()
{
	void* pType = FUN_141ddf8e0();
	DAT_146565960 = "hkbStateChooserWrapper";
	DAT_146565968 = "!hkbStateChooserWrapper";
	DAT_146565970 = FUN_141ddf8b0;
	DAT_146565978 = FUN_141ddf8d0;
	DAT_146565980 = pType;
	DAT_146565988 = 0x18;
}
}   // namespace f4m_142af9890

// @f4 0x142af98f0
namespace f4m_142af98f0 {
// dynamic initializer for 'hkbAttachmentModifierClass'  // src: PDB 1.10.155

extern const char DAT_142ddbb08[];        // "hkbAttachmentModifier"
extern const unsigned char DAT_142e47a80[];
extern const unsigned char DAT_142e47e40[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_146565990[];

// hkClass constructor, 14-argument form.
extern void* FUN_1414ff350(void* object, const char* className,
                           const void* parentClass, int objectSize,
                           const void* implementedInterfaces,
                           int numImplementedInterfaces, const void* declaredEnums,
                           int numDeclaredEnums, const void* members,
                           int numMembers, const void* defaults,
                           const void* attributes, unsigned int flags,
                           unsigned int version);

void* FUN_142af98f0()
{
    return FUN_1414ff350(
        DAT_146565990,   // object being constructed
        DAT_142ddbb08,   // class name
        DAT_145b0a110,   // parent class (hkbModifierClass)
        208,             // object size in bytes
        nullptr,         // implemented interfaces
        0,               // number of implemented interfaces
        nullptr,         // declared enums
        0,               // number of declared enums
        DAT_142e47a80,   // member descriptors
        12,              // member count
        DAT_142e47e40,   // default object data
        nullptr,         // custom attributes
        0,               // flags
        1);              // version
}
}   // namespace f4m_142af98f0

// @f4 0x142af9960
namespace f4m_142af9960 {
extern const char* DAT_1465659e0;
extern const char* DAT_1465659e8;
extern void* DAT_1465659f0;
extern void* DAT_1465659f8;
extern void* DAT_146565a00;
extern unsigned __int64 DAT_146565a08;
void* FUN_141ddfb60();
void FUN_141ddfb30(void* apObject);
void FUN_141ddfb50(void* apObject);

void FUN_142af9960()
{
	void* pType = FUN_141ddfb60();
	DAT_1465659e0 = "hkbAttachmentModifier";
	DAT_1465659e8 = "!hkbAttachmentModifier";
	DAT_1465659f0 = FUN_141ddfb30;
	DAT_1465659f8 = FUN_141ddfb50;
	DAT_146565a00 = pType;
	DAT_146565a08 = 0xd0;
}
}   // namespace f4m_142af9960

// @f4 0x142af99c0
namespace f4m_142af99c0 {
extern unsigned char DAT_142e48190[];
extern unsigned char DAT_142e48210[];
extern unsigned char DAT_143856070[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146565a10[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142af99c0()
{
    FUN_1414ff350(DAT_146565a10, "hkbAttachmentSetup", DAT_145b06e30, 48, 0, 0, DAT_142e48210, 1, DAT_143856070, 8, DAT_142e48190, 0, 0, 2);
}
}   // namespace f4m_142af99c0

// @f4 0x142af9a40
namespace f4m_142af9a40 {
extern uint64_t DAT_143856020;
extern uint64_t DAT_143856198;

void FUN_142af9a40()
{
    DAT_143856198 = DAT_143856020;
}
}   // namespace f4m_142af9a40

// @f4 0x142af9a50
namespace f4m_142af9a50 {
extern const char* DAT_146565a60;
extern const char* DAT_146565a68;
extern void* DAT_146565a70;
extern void* DAT_146565a78;
extern void* DAT_146565a80;
extern unsigned __int64 DAT_146565a88;
void* FUN_141ddfbd0();
void FUN_141ddfba0(void* apObject);
void FUN_141ddfbc0(void* apObject);

void FUN_142af9a50()
{
	void* pType = FUN_141ddfbd0();
	DAT_146565a60 = "hkbAttachmentSetup";
	DAT_146565a68 = "!hkbAttachmentSetup";
	DAT_146565a70 = FUN_141ddfba0;
	DAT_146565a78 = FUN_141ddfbc0;
	DAT_146565a80 = pType;
	DAT_146565a88 = 0x30;
}
}   // namespace f4m_142af9a50

// @f4 0x142af9ab0
namespace f4m_142af9ab0 {
extern unsigned char DAT_142e48b60[];
extern unsigned char DAT_142e48bc0[];
extern unsigned char DAT_146565a90[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142af9ab0()
{
    FUN_1414ff350(DAT_146565a90, "hkbAttributeModifierAssignment", 0, 8, 0, 0, 0, 0, DAT_142e48bc0, 2, DAT_142e48b60, 0, 0, 0);
}
}   // namespace f4m_142af9ab0

// @f4 0x142af9b20
namespace f4m_142af9b20 {
extern unsigned char DAT_142e48b70[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_146565ae0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142af9b20()
{
    FUN_1414ff350(DAT_146565ae0, "hkbAttributeModifier", DAT_145b0a110, 104, 0, 0, 0, 0, DAT_142e48b70, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142af9b20

// @f4 0x142af9b90
namespace f4m_142af9b90 {
extern const char* DAT_146565b30;
extern const char* DAT_146565b38;
extern void* DAT_146565b40;
extern void* DAT_146565b48;
extern void* DAT_146565b50;
extern unsigned __int64 DAT_146565b58;
void* FUN_141ddfd30();
void FUN_141ddfd00(void* apObject);
void FUN_141ddfd20(void* apObject);

void FUN_142af9b90()
{
	void* pType = FUN_141ddfd30();
	DAT_146565b30 = "hkbAttributeModifier";
	DAT_146565b38 = "!hkbAttributeModifier";
	DAT_146565b40 = FUN_141ddfd00;
	DAT_146565b48 = FUN_141ddfd20;
	DAT_146565b50 = pType;
	DAT_146565b58 = 0x68;
}
}   // namespace f4m_142af9b90

// @f4 0x142af9bf0
namespace f4m_142af9bf0 {
extern unsigned char DAT_142e48c50[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146565b60[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142af9bf0()
{
    FUN_1414ff350(DAT_146565b60, "hkbBehaviorGraphInternalState", DAT_145b06e30, 40, 0, 0, 0, 0, DAT_142e48c50, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142af9bf0

// @f4 0x142af9c60
namespace f4m_142af9c60 {
// Static initializer of the Havok type info for hkbBehaviorGraphInternalState: name, scoped name, the load/cleanup
// hooks, the class vtable and the object size.

struct hkTypeInfo
{
	const char* typeName;              // 00
	const char* scopedName;            // 08
	void (*finishLoadedObject)();      // 10
	void (*cleanupLoadedObject)();     // 18
	const void* vtable;                // 20
	uint64_t size;                     // 28
};

extern hkTypeInfo DAT_146565bb0;

const void* FUN_141ddfdb0();  // returns the class vtable
void FUN_141ddfd80();         // finish loaded object
void FUN_141ddfda0();         // cleanup loaded object

void FUN_142af9c60()
{
	const void* vtable = FUN_141ddfdb0();
	DAT_146565bb0.typeName = "hkbBehaviorGraphInternalState";
	DAT_146565bb0.scopedName = "!hkbBehaviorGraphInternalState";
	DAT_146565bb0.finishLoadedObject = FUN_141ddfd80;
	DAT_146565bb0.cleanupLoadedObject = FUN_141ddfda0;
	DAT_146565bb0.vtable = vtable;
	DAT_146565bb0.size = 0x28;
}
}   // namespace f4m_142af9c60

// @f4 0x142af9cc0
namespace f4m_142af9cc0 {
extern unsigned char DAT_142e48ca0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146565be0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142af9cc0()
{
    FUN_1414ff350(DAT_146565be0, "hkbNodeInternalStateInfo", DAT_145b06e30, 48, 0, 0, 0, 0, DAT_142e48ca0, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142af9cc0

// @f4 0x142af9d30
namespace f4m_142af9d30 {
extern const char* DAT_146565c30;
extern const char* DAT_146565c38;
extern void* DAT_146565c40;
extern void* DAT_146565c48;
extern void* DAT_146565c50;
extern unsigned __int64 DAT_146565c58;
void* FUN_141ddfe00();
void FUN_141ddfdc0(void* apObject);
void FUN_141ddfdf0(void* apObject);

void FUN_142af9d30()
{
	void* pType = FUN_141ddfe00();
	DAT_146565c30 = "hkbNodeInternalStateInfo";
	DAT_146565c38 = "!hkbNodeInternalStateInfo";
	DAT_146565c40 = FUN_141ddfdc0;
	DAT_146565c48 = FUN_141ddfdf0;
	DAT_146565c50 = pType;
	DAT_146565c58 = 0x30;
}
}   // namespace f4m_142af9d30

// @f4 0x142af9d90
namespace f4m_142af9d90 {
extern unsigned char DAT_142e48ea0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146565c60[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142af9d90()
{
    FUN_1414ff350(DAT_146565c60, "hkbBlenderGeneratorInternalState", DAT_145b06e30, 64, 0, 0, 0, 0, DAT_142e48ea0, 8, 0, 0, 0, 0);
}
}   // namespace f4m_142af9d90

// @f4 0x142af9e00
namespace f4m_142af9e00 {
extern const char* DAT_146565cb0;
extern const char* DAT_146565cb8;
extern void* DAT_146565cc0;
extern void* DAT_146565cc8;
extern void* DAT_146565cd0;
extern unsigned __int64 DAT_146565cd8;
void* FUN_141de0500();
void FUN_141de04d0(void* apObject);
void FUN_141de04f0(void* apObject);

void FUN_142af9e00()
{
	void* pType = FUN_141de0500();
	DAT_146565cb0 = "hkbBlenderGeneratorInternalState";
	DAT_146565cb8 = "!hkbBlenderGeneratorInternalState";
	DAT_146565cc0 = FUN_141de04d0;
	DAT_146565cc8 = FUN_141de04f0;
	DAT_146565cd0 = pType;
	DAT_146565cd8 = 0x40;
}
}   // namespace f4m_142af9e00

// @f4 0x142af9e60
namespace f4m_142af9e60 {
extern void* DAT_14383e608;
extern void* DAT_143856250;
extern void* DAT_143856258;
extern void* DAT_1438562c0;
extern void* DAT_1438562e8;
extern void* DAT_143856310;

void* FUN_142af9e60()
{
    DAT_1438562c0 = DAT_143856258;
    DAT_1438562e8 = DAT_143856250;
    DAT_143856310 = DAT_14383e608;
    return DAT_14383e608;
}
}   // namespace f4m_142af9e60

// @f4 0x142af9e90
namespace f4m_142af9e90 {
extern unsigned char DAT_142e490b0[];
extern unsigned char DAT_142e492a0[];
extern unsigned char DAT_143856260[];
extern unsigned char DAT_145b07b10[];
extern unsigned char DAT_146565ce0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142af9e90()
{
    FUN_1414ff350(DAT_146565ce0, "hkbBlendingTransitionEffect", DAT_145b07b10, 320, 0, 0, DAT_142e490b0, 2, DAT_143856260, 19, DAT_142e492a0, 0, 0, 2);
}
}   // namespace f4m_142af9e90

// @f4 0x142af9f10
namespace f4m_142af9f10 {
extern const char* DAT_146565d30;
extern const char* DAT_146565d38;
extern void* DAT_146565d40;
extern void* DAT_146565d48;
extern void* DAT_146565d50;
extern unsigned __int64 DAT_146565d58;
void* FUN_141de0590();
void FUN_141de0560(void* apObject);
void FUN_141de0580(void* apObject);

void FUN_142af9f10()
{
	void* pType = FUN_141de0590();
	DAT_146565d30 = "hkbBlendingTransitionEffect";
	DAT_146565d38 = "!hkbBlendingTransitionEffect";
	DAT_146565d40 = FUN_141de0560;
	DAT_146565d48 = FUN_141de0580;
	DAT_146565d50 = pType;
	DAT_146565d58 = 0x140;
}
}   // namespace f4m_142af9f10

// @f4 0x142af9f70
namespace f4m_142af9f70 {
extern unsigned char DAT_1438565b0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146565d60[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142af9f70()
{
    FUN_1414ff350(DAT_146565d60, "hkbBlendingTransitionEffectInternalState", DAT_145b06e30, 144, 0, 0, 0, 0, DAT_1438565b0, 13, 0, 0, 0, 2);
}
}   // namespace f4m_142af9f70

// @f4 0x142af9fe0
namespace f4m_142af9fe0 {
extern uint64_t DAT_143833928;
extern uint64_t DAT_143856728;

void FUN_142af9fe0()
{
    DAT_143856728 = DAT_143833928;
}
}   // namespace f4m_142af9fe0

// @f4 0x142af9ff0
namespace f4m_142af9ff0 {
extern const char* DAT_146565db0;
extern const char* DAT_146565db8;
extern void* DAT_146565dc0;
extern void* DAT_146565dc8;
extern void* DAT_146565dd0;
extern unsigned __int64 DAT_146565dd8;
void* FUN_141de0600();
void FUN_141de05d0(void* apObject);
void FUN_141de05f0(void* apObject);

void FUN_142af9ff0()
{
	void* pType = FUN_141de0600();
	DAT_146565db0 = "hkbBlendingTransitionEffectInternalState";
	DAT_146565db8 = "!hkbBlendingTransitionEffectInternalState";
	DAT_146565dc0 = FUN_141de05d0;
	DAT_146565dc8 = FUN_141de05f0;
	DAT_146565dd0 = pType;
	DAT_146565dd8 = 0x90;
}
}   // namespace f4m_142af9ff0
