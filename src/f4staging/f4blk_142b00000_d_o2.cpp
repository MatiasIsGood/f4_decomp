// src/f4staging/f4blk_142b00000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b0d010
namespace f4m_142b0d010 {
extern const void* DAT_146572220;
extern const void* DAT_146572228;
extern void (*DAT_146572230)();
extern void (*DAT_146572238)();
extern void* DAT_146572240;
extern unsigned __int64 DAT_146572248;
extern char DAT_142e895a0[];
extern char DAT_142e895c8[];
void* FUN_141dfe090();
void FUN_141dfe040();
void FUN_141dfe080();

void FUN_142b0d010()
{
	void* pResult = FUN_141dfe090();
	DAT_146572220 = DAT_142e895a0;
	DAT_146572228 = DAT_142e895c8;
	DAT_146572230 = FUN_141dfe040;
	DAT_146572238 = FUN_141dfe080;
	DAT_146572240 = pResult;
	DAT_146572248 = 0xc8;
}
}   // namespace f4m_142b0d010

// @f4 0x142b0d070
namespace f4m_142b0d070 {
extern const char DAT_142e89600[];
extern unsigned char DAT_146570800[];
extern unsigned char DAT_146572250[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0d070()
{
    FUN_1414ff350(DAT_146572250, "hclObjectSpaceMeshMeshDeformPOperator", DAT_146570800, 200, 0, 0, 0, 0, DAT_142e89600, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0d070

// @f4 0x142b0d0e0
namespace f4m_142b0d0e0 {
extern const void* DAT_1465722a0;
extern const void* DAT_1465722a8;
extern void (*DAT_1465722b0)();
extern void (*DAT_1465722b8)();
extern void* DAT_1465722c0;
extern unsigned __int64 DAT_1465722c8;
extern char DAT_142e896c0[];
extern char DAT_142e896e8[];
void* FUN_141dfe500();
void FUN_141dfe4b0();
void FUN_141dfe4f0();

void FUN_142b0d0e0()
{
	void* pResult = FUN_141dfe500();
	DAT_1465722a0 = DAT_142e896c0;
	DAT_1465722a8 = DAT_142e896e8;
	DAT_1465722b0 = FUN_141dfe4b0;
	DAT_1465722b8 = FUN_141dfe4f0;
	DAT_1465722c0 = pResult;
	DAT_1465722c8 = 0xc8;
}
}   // namespace f4m_142b0d0e0

// @f4 0x142b0d140
namespace f4m_142b0d140 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass DAT_1465722d0;
extern const hkClass DAT_146570850;
extern const hkClassMember DAT_142e89710[];

hkClass* FUN_1414ff350(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
    const hkClassInterface* interfaces, int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
    const hkClassMember* members, int32_t memberCount, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void FUN_142b0d140()
{
    FUN_1414ff350(&DAT_1465722d0, "hclObjectSpaceSkinPNOperator", &DAT_146570850, 0xc0,
        0, 0, 0, 0, DAT_142e89710, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0d140

// @f4 0x142b0d1b0
namespace f4m_142b0d1b0 {
extern const void* DAT_146572320;
extern const void* DAT_146572328;
extern void (*DAT_146572330)();
extern void (*DAT_146572338)();
extern void* DAT_146572340;
extern unsigned __int64 DAT_146572348;
extern char DAT_142e89840[];
extern char DAT_142e89860[];
void* FUN_141dfe990();
void FUN_141dfe940();
void FUN_141dfe980();

void FUN_142b0d1b0()
{
	void* pResult = FUN_141dfe990();
	DAT_146572320 = DAT_142e89840;
	DAT_146572328 = DAT_142e89860;
	DAT_146572330 = FUN_141dfe940;
	DAT_146572338 = FUN_141dfe980;
	DAT_146572340 = pResult;
	DAT_146572348 = 0xc0;
}
}   // namespace f4m_142b0d1b0

// @f4 0x142b0d210
namespace f4m_142b0d210 {
extern unsigned char DAT_142e899c0[];
extern unsigned char DAT_146572380[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0d210()
{
    FUN_1414ff350(DAT_146572380, "hkpVehicleFrictionDescriptionAxisDescription", 0, 100, 0, 0, 0, 0, DAT_142e899c0, 10, 0, 0, 0, 0);
}
}   // namespace f4m_142b0d210

// @f4 0x142b0d270
namespace f4m_142b0d270 {
class hkClass;
class hkClassMember;

extern hkClass DAT_1465723d0;                 // hkpVehicleFrictionDescription's class
extern hkClass DAT_145b06e30;                 // its parent class
extern const hkClassMember DAT_142e89b50[];   // its declared members
// hkClass constructor
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces, const void* declaredEnums,
                   int numDeclaredEnums, const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const void* attributes, uint32_t flags, uint32_t describedVersion);

// src: STRING "hkpVehicleFrictionDescription" (dynamic initializer of the class's reflection data)
void InitHkpVehicleFrictionDescriptionClass()
{
    FUN_1414ff350(&DAT_1465723d0, "hkpVehicleFrictionDescription", &DAT_145b06e30, 0xe0, nullptr, 0, nullptr, 0,
                  DAT_142e89b50, 3, nullptr, nullptr, 0, 1);
}
}   // namespace f4m_142b0d270

// @f4 0x142b0d2e0
namespace f4m_142b0d2e0 {
extern const void* DAT_146572350;
extern const void* DAT_146572358;
extern void (*DAT_146572360)();
extern void (*DAT_146572368)();
extern void* DAT_146572370;
extern unsigned __int64 DAT_146572378;
extern char DAT_142e89f88[];
extern char DAT_142e89fa8[];
void* FUN_141dfec30();
void FUN_141dfec00();
void FUN_141dfec20();

void FUN_142b0d2e0()
{
	void* pResult = FUN_141dfec30();
	DAT_146572350 = DAT_142e89f88;
	DAT_146572358 = DAT_142e89fa8;
	DAT_146572360 = FUN_141dfec00;
	DAT_146572368 = FUN_141dfec20;
	DAT_146572370 = pResult;
	DAT_146572378 = 0xe0;
}
}   // namespace f4m_142b0d2e0

// @f4 0x142b0d340
namespace f4m_142b0d340 {
extern unsigned char DAT_142e89bf0[];
extern unsigned char DAT_146572420[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0d340()
{
    FUN_1414ff350(DAT_146572420, "hkpVehicleFrictionStatusAxisStatus", 0, 36, 0, 0, 0, 0, DAT_142e89bf0, 9, 0, 0, 0, 0);
}
}   // namespace f4m_142b0d340

// @f4 0x142b0d3a0
namespace f4m_142b0d3a0 {
extern unsigned char DAT_142e89bc8[];
extern unsigned char DAT_146572470[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0d3a0()
{
    FUN_1414ff350(DAT_146572470, "hkpVehicleFrictionStatus", 0, 72, 0, 0, 0, 0, DAT_142e89bc8, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b0d3a0

// @f4 0x142b0d400
namespace f4m_142b0d400 {
extern unsigned char DAT_142e8a060[];
extern unsigned char DAT_146570850[];
extern unsigned char DAT_1465724c0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0d400()
{
    FUN_1414ff350(DAT_1465724c0, "hclObjectSpaceSkinPNTBOperator", DAT_146570850, 192, 0, 0, 0, 0, DAT_142e8a060, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0d400

// @f4 0x142b0d470
namespace f4m_142b0d470 {
extern const void* DAT_146572510;
extern const void* DAT_146572518;
extern void (*DAT_146572520)();
extern void (*DAT_146572528)();
extern void* DAT_146572530;
extern unsigned __int64 DAT_146572538;
extern char DAT_142e8a120[];
extern char DAT_142e8a140[];
void* FUN_141dfee10();
void FUN_141dfedc0();
void FUN_141dfee00();

void FUN_142b0d470()
{
	void* pResult = FUN_141dfee10();
	DAT_146572510 = DAT_142e8a120;
	DAT_146572518 = DAT_142e8a140;
	DAT_146572520 = FUN_141dfedc0;
	DAT_146572528 = FUN_141dfee00;
	DAT_146572530 = pResult;
	DAT_146572538 = 0xc0;
}
}   // namespace f4m_142b0d470

// @f4 0x142b0d4d0
namespace f4m_142b0d4d0 {
extern unsigned char DAT_142e8a160[];
extern unsigned char DAT_146570850[];
extern unsigned char DAT_146572540[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0d4d0()
{
    FUN_1414ff350(DAT_146572540, "hclObjectSpaceSkinPNTOperator", DAT_146570850, 192, 0, 0, 0, 0, DAT_142e8a160, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0d4d0

// @f4 0x142b0d540
namespace f4m_142b0d540 {
extern const void* DAT_146572590;
extern const void* DAT_146572598;
extern void (*DAT_1465725a0)();
extern void (*DAT_1465725a8)();
extern void* DAT_1465725b0;
extern unsigned __int64 DAT_1465725b8;
extern char DAT_142e8a220[];
extern char DAT_142e8a240[];
void* FUN_141dfefa0();
void FUN_141dfef50();
void FUN_141dfef90();

void FUN_142b0d540()
{
	void* pResult = FUN_141dfefa0();
	DAT_146572590 = DAT_142e8a220;
	DAT_146572598 = DAT_142e8a240;
	DAT_1465725a0 = FUN_141dfef50;
	DAT_1465725a8 = FUN_141dfef90;
	DAT_1465725b0 = pResult;
	DAT_1465725b8 = 0xc0;
}
}   // namespace f4m_142b0d540

// @f4 0x142b0d5a0
namespace f4m_142b0d5a0 {
extern unsigned char DAT_142e8a260[];
extern unsigned char DAT_146570850[];
extern unsigned char DAT_1465725c0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0d5a0()
{
    FUN_1414ff350(DAT_1465725c0, "hclObjectSpaceSkinPOperator", DAT_146570850, 192, 0, 0, 0, 0, DAT_142e8a260, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0d5a0

// @f4 0x142b0d610
namespace f4m_142b0d610 {
extern const void* DAT_146572610;
extern const void* DAT_146572618;
extern void (*DAT_146572620)();
extern void (*DAT_146572628)();
extern void* DAT_146572630;
extern unsigned __int64 DAT_146572638;
extern char DAT_142e8a320[];
extern char DAT_142e8a340[];
void* FUN_141dff130();
void FUN_141dff0e0();
void FUN_141dff120();

void FUN_142b0d610()
{
	void* pResult = FUN_141dff130();
	DAT_146572610 = DAT_142e8a320;
	DAT_146572618 = DAT_142e8a340;
	DAT_146572620 = FUN_141dff0e0;
	DAT_146572628 = FUN_141dff120;
	DAT_146572630 = pResult;
	DAT_146572638 = 0xc0;
}
}   // namespace f4m_142b0d610

// @f4 0x142b0d670
namespace f4m_142b0d670 {
extern unsigned char DAT_142e8a360[];
extern unsigned char DAT_1465708a0[];
extern unsigned char DAT_146572640[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0d670()
{
    FUN_1414ff350(DAT_146572640, "hclOutputConvertOperator", DAT_1465708a0, 88, 0, 0, 0, 0, DAT_142e8a360, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b0d670

// @f4 0x142b0d6e0
namespace f4m_142b0d6e0 {
extern const void* DAT_146572690;
extern const void* DAT_146572698;
extern void (*DAT_1465726a0)();
extern void (*DAT_1465726a8)();
extern void* DAT_1465726b0;
extern unsigned __int64 DAT_1465726b8;
extern char DAT_142e8a450[];
extern char DAT_142e8a470[];
void* FUN_141dff2c0();
void FUN_141dff270();
void FUN_141dff2b0();

void FUN_142b0d6e0()
{
	void* pResult = FUN_141dff2c0();
	DAT_146572690 = DAT_142e8a450;
	DAT_146572698 = DAT_142e8a470;
	DAT_1465726a0 = FUN_141dff270;
	DAT_1465726a8 = FUN_141dff2b0;
	DAT_1465726b0 = pResult;
	DAT_1465726b8 = 0x58;
}
}   // namespace f4m_142b0d6e0

// @f4 0x142b0d740
namespace f4m_142b0d740 {
extern unsigned char DAT_142e8a490[];
extern unsigned char DAT_1465726c0[];
extern unsigned char DAT_1465708f0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0d740()
{
    FUN_1414ff350(DAT_1465726c0, "hclPlaneShape", DAT_1465708f0, 48, 0, 0, 0, 0, DAT_142e8a490, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b0d740

// @f4 0x142b0d7b0
namespace f4m_142b0d7b0 {
extern const char* DAT_146572710;
extern const char* DAT_146572718;
extern void* DAT_146572720;
extern void* DAT_146572728;
extern void* DAT_146572730;
extern unsigned __int64 DAT_146572738;
void* FUN_141dff430();
void FUN_141dff400(void* apObject);
void FUN_141dff420(void* apObject);

void FUN_142b0d7b0()
{
	void* pType = FUN_141dff430();
	DAT_146572710 = "hclPlaneShape";
	DAT_146572718 = "!hclPlaneShape";
	DAT_146572720 = FUN_141dff400;
	DAT_146572728 = FUN_141dff420;
	DAT_146572730 = pType;
	DAT_146572738 = 0x30;
}
}   // namespace f4m_142b0d7b0

// @f4 0x142b0d810
namespace f4m_142b0d810 {
extern unsigned char DAT_142e8a6d0[];
extern unsigned char DAT_142e8a6f8[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146572740[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0d810()
{
    FUN_1414ff350(DAT_146572740, "hknpAction", DAT_145b06e30, 24, 0, 0, DAT_142e8a6d0, 1, DAT_142e8a6f8, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b0d810

// @f4 0x142b0d880
namespace f4m_142b0d880 {
// Havok reflection descriptors.
struct hkClass;
struct hkClassEnum;
struct hkClassMember;
struct hkCustomAttributes;

extern hkClass DAT_146572790;
extern hkClass DAT_146572740;
extern hkClassMember DAT_142e8a688;

hkClass* FUN_1414ff350(hkClass* self, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                       const hkClass** implementedInterfaces, int numImplementedInterfaces,
                       const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                       int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                       uint32_t flags, uint32_t describedVersion);

// Dynamic initializer: builds the reflection class for hknpArrayAction (one member, 0x28 bytes).
void FUN_142b0d880()
{
    FUN_1414ff350(&DAT_146572790, "hknpArrayAction", &DAT_146572740, 0x28, 0, 0, 0, 0, &DAT_142e8a688, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b0d880

// @f4 0x142b0d8f0
namespace f4m_142b0d8f0 {
extern const char DAT_142e8a610[];
extern unsigned char DAT_1465727e0[];
extern unsigned char DAT_146572740[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0d8f0()
{
    FUN_1414ff350(DAT_1465727e0, "hknpBinaryAction", DAT_146572740, 32, 0, 0, 0, 0, DAT_142e8a610, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0d8f0

// @f4 0x142b0d960
namespace f4m_142b0d960 {
extern unsigned char DAT_142e8a660[];
extern unsigned char DAT_146572740[];
extern unsigned char DAT_146572830[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0d960()
{
    FUN_1414ff350(DAT_146572830, "hknpUnaryAction", DAT_146572740, 32, 0, 0, 0, 0, DAT_142e8a660, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142b0d960

// @f4 0x142b0d9d0
namespace f4m_142b0d9d0 {
extern unsigned char DAT_142e8a7a0[];
extern unsigned char DAT_142e8a818[];
extern unsigned char DAT_146571430[];
extern unsigned char DAT_146572880[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142b0d9d0()
{
    FUN_1414ff350(DAT_146572880, "hclScratchBufferDefinition", DAT_146571430, 96, 0, 0, 0, 0, DAT_142e8a7a0, 3, DAT_142e8a818, 0, 0, 0);
}
}   // namespace f4m_142b0d9d0

// @f4 0x142b0da40
namespace f4m_142b0da40 {
extern const char* DAT_1465728d0;
extern const char* DAT_1465728d8;
extern void* DAT_1465728e0;
extern void* DAT_1465728e8;
extern void* DAT_1465728f0;
extern unsigned __int64 DAT_1465728f8;
void* FUN_141dffb90();
void FUN_141dffb40(void* apObject);
void FUN_141dffb80(void* apObject);

void FUN_142b0da40()
{
	void* pType = FUN_141dffb90();
	DAT_1465728d0 = "hclScratchBufferDefinition";
	DAT_1465728d8 = "!hclScratchBufferDefinition";
	DAT_1465728e0 = FUN_141dffb40;
	DAT_1465728e8 = FUN_141dffb80;
	DAT_1465728f0 = pType;
	DAT_1465728f8 = 0x60;
}
}   // namespace f4m_142b0da40

// @f4 0x142b0daa0
namespace f4m_142b0daa0 {
extern unsigned char DAT_142e8a880[];
extern unsigned char DAT_146571430[];
extern unsigned char DAT_146572900[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0daa0()
{
    FUN_1414ff350(DAT_146572900, "hclShadowBufferDefinition", DAT_146571430, 96, 0, 0, 0, 0, DAT_142e8a880, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b0daa0

// @f4 0x142b0db10
namespace f4m_142b0db10 {
typedef void (*Callback)();

extern const char* DAT_146572950;
extern const char* DAT_146572958;
extern Callback DAT_146572960;
extern char* DAT_146572968;
extern void* DAT_146572970;
extern uint64_t DAT_146572978;

extern char DAT_141dffdb0;
void* FUN_141dffdc0();
void FUN_141dffd70();

// Registers a type descriptor: names, callback, data pointer, parent and size.
void FUN_142b0db10() {
    void* parent = FUN_141dffdc0();
    DAT_146572950 = "hclShadowBufferDefinition";
    DAT_146572958 = "!hclShadowBufferDefinition";
    DAT_146572960 = FUN_141dffd70;
    DAT_146572968 = &DAT_141dffdb0;
    DAT_146572970 = parent;
    DAT_146572978 = 0x60;
}
}   // namespace f4m_142b0db10

// @f4 0x142b0db70
namespace f4m_142b0db70 {
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_1465729d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142b0db70()
{
    FUN_1414ff350(DAT_1465729d0, "hknpBroadPhaseConfig", DAT_145b06e30, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b0db70

// @f4 0x142b0dbd0
namespace f4m_142b0dbd0 {
extern const char DAT_142e8aa40[];
extern unsigned char DAT_146572980[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0dbd0()
{
    FUN_1414ff350(DAT_146572980, "hknpBroadPhaseConfigLayer", 0, 8, 0, 0, 0, 0, DAT_142e8aa40, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0dbd0

// @f4 0x142b0dc30
namespace f4m_142b0dc30 {
extern unsigned char DAT_142e8aa10[];
extern unsigned char DAT_146572a20[];
extern unsigned char DAT_1465729d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0dc30()
{
    FUN_1414ff350(DAT_146572a20, "hknpDefaultBroadPhaseConfig", DAT_1465729d0, 48, 0, 0, 0, 0, DAT_142e8aa10, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b0dc30

// @f4 0x142b0dca0
namespace f4m_142b0dca0 {
extern const char* DAT_146572a70;
extern const char* DAT_146572a78;
extern void* DAT_146572a80;
extern void* DAT_146572a88;
extern void* DAT_146572a90;
extern unsigned __int64 DAT_146572a98;
void* FUN_141e00000();
void FUN_141dfffd0(void* apObject);
void FUN_141dffff0(void* apObject);

void FUN_142b0dca0()
{
	void* pType = FUN_141e00000();
	DAT_146572a70 = "hknpDefaultBroadPhaseConfig";
	DAT_146572a78 = "!hknpDefaultBroadPhaseConfig";
	DAT_146572a80 = FUN_141dfffd0;
	DAT_146572a88 = FUN_141dffff0;
	DAT_146572a90 = pType;
	DAT_146572a98 = 0x30;
}
}   // namespace f4m_142b0dca0

// @f4 0x142b0dd00
namespace f4m_142b0dd00 {
extern unsigned char DAT_142e8aba0[];
extern unsigned char DAT_143860d68[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146572aa0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0dd00()
{
    FUN_1414ff350(DAT_146572aa0, "hknpCollisionFilter", DAT_145b06e30, 24, 0, 0, DAT_142e8aba0, 1, DAT_143860d68, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b0dd00

// @f4 0x142b0dd70
namespace f4m_142b0dd70 {
extern uint64_t DAT_143860d60;
extern uint64_t DAT_143860d78;

// src: REASONED; Copies the static scalar value.
void FUN_142b0dd70() {
    DAT_143860d78 = DAT_143860d60;
}
}   // namespace f4m_142b0dd70

// @f4 0x142b0dd80
namespace f4m_142b0dd80 {
extern unsigned char DAT_142e8b2e0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146572cd0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0dd80()
{
    FUN_1414ff350(DAT_146572cd0, "hclSimClothData", DAT_145b06e30, 384, 0, 0, 0, 0, DAT_142e8b2e0, 24, 0, 0, 0, 11);
}
}   // namespace f4m_142b0dd80

// @f4 0x142b0ddf0
namespace f4m_142b0ddf0 {
extern unsigned char DAT_142e8b080[];
extern unsigned char DAT_146572c30[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0ddf0()
{
    FUN_1414ff350(DAT_146572c30, "hclSimClothDataCollidablePinchingData", 0, 8, 0, 0, 0, 0, DAT_142e8b080, 3, 0, 0, 0, 1);
}
}   // namespace f4m_142b0ddf0

// @f4 0x142b0de60
namespace f4m_142b0de60 {
extern unsigned char DAT_142e8aff0[];
extern unsigned char DAT_142e8b068[];
extern unsigned char DAT_146572be0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142b0de60()
{
    FUN_1414ff350(DAT_146572be0, "hclSimClothDataCollidableTransformMap", 0, 40, 0, 0, 0, 0, DAT_142e8aff0, 3, DAT_142e8b068, 0, 0, 0);
}
}   // namespace f4m_142b0de60

// @f4 0x142b0ded0
namespace f4m_142b0ded0 {
extern unsigned char DAT_142e8ad40[];
extern unsigned char DAT_146572af0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b0ded0()
{
    FUN_1414ff350(DAT_146572af0, "hclSimClothDataLandscapeCollisionData", 0, 20, 0, 0, 0, 0, DAT_142e8ad40, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142b0ded0

// @f4 0x142b0df30
namespace f4m_142b0df30 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

hkClass* FUN_1414ff350(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
    const hkClassInterface* interfaces, int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
    const hkClassMember* members, int32_t memberCount, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

extern hkClass DAT_146572b40;
extern const hkClassMember DAT_142e8ae30[];

void FUN_142b0df30()
{
    FUN_1414ff350(&DAT_146572b40, "hclSimClothDataOverridableSimulationInfo", 0, 0x20,
        0, 0, 0, 0, DAT_142e8ae30, 7, 0, 0, 0, 1);
}
}   // namespace f4m_142b0df30

// @f4 0x142b0dfa0
namespace f4m_142b0dfa0 {
extern unsigned char DAT_142e8af50[];
extern unsigned char DAT_146572b90[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b0dfa0()
{
    FUN_1414ff350(DAT_146572b90, "hclSimClothDataParticleData", 0, 16, 0, 0, 0, 0, DAT_142e8af50, 4, 0, 0, 0, 2);
}
}   // namespace f4m_142b0dfa0
