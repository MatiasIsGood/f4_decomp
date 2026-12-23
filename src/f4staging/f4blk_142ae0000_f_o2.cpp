// src/f4staging/f4blk_142ae0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142aef040
namespace f4m_142aef040 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a0c8;
extern TypeInfo DAT_145c08f38;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiCamera type by name.  src: STRING "NiCamera"
void FUN_142aef040()
{
    FUN_141ba6400(&DAT_145c0a0c8, "NiCamera", &DAT_145c08f38);
}
}   // namespace f4m_142aef040

// @f4 0x142aef0b0
namespace f4m_142aef0b0 {
struct TypeInfo;

extern TypeInfo DAT_145c08e80;
extern TypeInfo DAT_145c0a0d8;

void FUN_141ba6400(TypeInfo* type, const char* name, const TypeInfo* parent);

void FUN_142aef0b0()
{
    FUN_141ba6400(&DAT_145c0a0d8, "NiGeometryData", &DAT_145c08e80);
}
}   // namespace f4m_142aef0b0

// @f4 0x142aef0d0
namespace f4m_142aef0d0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a0f0;
extern TypeInfo DAT_145c08f38;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSGeometry type by name.  src: STRING "BSGeometry"
void FUN_142aef0d0()
{
    FUN_141ba6400(&DAT_145c0a0f0, "BSGeometry", &DAT_145c08f38);
}
}   // namespace f4m_142aef0d0

// @f4 0x142aef190
namespace f4m_142aef190 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a110;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSSkin::BoneData type by name.  src: STRING "BSSkin::BoneData"
void FUN_142aef190()
{
    FUN_141ba6400(&DAT_145c0a110, "BSSkin::BoneData", &DAT_145c08e80);
}
}   // namespace f4m_142aef190

// @f4 0x142aef1b0
namespace f4m_142aef1b0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a120;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSSkin::Instance type by name.  src: STRING "BSSkin::Instance"
void FUN_142aef1b0()
{
    FUN_141ba6400(&DAT_145c0a120, "BSSkin::Instance", &DAT_145c08e80);
}
}   // namespace f4m_142aef1b0

// @f4 0x142aef220
namespace f4m_142aef220 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a130;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiIntegerExtraData type by name.  src: STRING "NiIntegerExtraData"
void FUN_142aef220()
{
    FUN_141ba6400(&DAT_145c0a130, "NiIntegerExtraData", &DAT_145c08e90);
}
}   // namespace f4m_142aef220

// @f4 0x142aef240
namespace f4m_142aef240 {
void FUN_142bfe080();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aef240()
{
    FUN_142936bcc(FUN_142bfe080);
}
}   // namespace f4m_142aef240

// @f4 0x142aef250
namespace f4m_142aef250 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a148;
extern TypeInfo DAT_145c08f38;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiLight type by name.  src: STRING "NiLight"
void FUN_142aef250()
{
    FUN_141ba6400(&DAT_145c0a148, "NiLight", &DAT_145c08f38);
}
}   // namespace f4m_142aef250

// @f4 0x142aef2c0
namespace f4m_142aef2c0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a160;
extern TypeInfo DAT_145c0a0f0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSTriShape type by name.  src: STRING "BSTriShape"
void FUN_142aef2c0()
{
    FUN_141ba6400(&DAT_145c0a160, "BSTriShape", &DAT_145c0a0f0);
}
}   // namespace f4m_142aef2c0

// @f4 0x142aef330
namespace f4m_142aef330 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a180;
extern TypeInfo DAT_145c0a0f0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiParticles type by name.  src: STRING "NiParticles"
void FUN_142aef330()
{
    FUN_141ba6400(&DAT_145c0a180, "NiParticles", &DAT_145c0a0f0);
}
}   // namespace f4m_142aef330

// @f4 0x142aef3a0
namespace f4m_142aef3a0 {
extern uint32_t DAT_145c0a1ac;

void FUN_142aef3a0()
{
    DAT_145c0a1ac = 0;
}
}   // namespace f4m_142aef3a0

// @f4 0x142aef3b0
namespace f4m_142aef3b0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a1f8;
extern TypeInfo DAT_145c08ec0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBillboardNode type by name.  src: STRING "NiBillboardNode"
void FUN_142aef3b0()
{
    FUN_141ba6400(&DAT_145c0a1f8, "NiBillboardNode", &DAT_145c08ec0);
}
}   // namespace f4m_142aef3b0

// @f4 0x142aef420
namespace f4m_142aef420 {
extern unsigned char DAT_145c0a238[];
extern unsigned char DAT_142bfe090[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void FUN_142936bcc(void (*)());

void FUN_142aef420()
{
    InitializeCriticalSection(&DAT_145c0a238);
    FUN_142936bcc((void (*)())&DAT_142bfe090);
}
}   // namespace f4m_142aef420

// @f4 0x142aef470
namespace f4m_142aef470 {
// FUN_142aef470: static initialiser: DAT_145c0a22c = DAT_142c5d278 / (a * sqrt(a)) * DAT_142d055b4,
// where a = DAT_142d055b0.

extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float DAT_142c5d278;
extern float DAT_145c0a22c;

void FUN_142aef470()
{
    __m128 value = _mm_load_ss(&DAT_142d055b0);
    __m128 numerator = _mm_load_ss(&DAT_142c5d278);
    __m128 scale = _mm_mul_ss(_mm_sqrt_ps(value), value);
    DAT_145c0a22c = _mm_cvtss_f32(_mm_div_ss(numerator, scale)) * DAT_142d055b4;
}
}   // namespace f4m_142aef470

// @f4 0x142aef4a0
namespace f4m_142aef4a0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a268;
extern TypeInfo DAT_145c0a3b8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiDefaultAVObjectPalette type by name.  src: STRING "NiDefaultAVObjectPalette"
void FUN_142aef4a0()
{
    FUN_141ba6400(&DAT_145c0a268, "NiDefaultAVObjectPalette", &DAT_145c0a3b8);
}
}   // namespace f4m_142aef4a0

// @f4 0x142aef510
namespace f4m_142aef510 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a280;
extern TypeInfo DAT_145c0a148;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiDirectionalLight type by name.  src: STRING "NiDirectionalLight"
void FUN_142aef510()
{
    FUN_141ba6400(&DAT_145c0a280, "NiDirectionalLight", &DAT_145c0a148);
}
}   // namespace f4m_142aef510

// @f4 0x142aef580
namespace f4m_142aef580 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a298;
extern TypeInfo DAT_145c0a160;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSDynamicTriShape type by name.  src: STRING "BSDynamicTriShape"
void FUN_142aef580()
{
    FUN_141ba6400(&DAT_145c0a298, "BSDynamicTriShape", &DAT_145c0a160);
}
}   // namespace f4m_142aef580

// @f4 0x142aef5f0
namespace f4m_142aef5f0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a2a8;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiIntegersExtraData type by name.  src: STRING "NiIntegersExtraData"
void FUN_142aef5f0()
{
    FUN_141ba6400(&DAT_145c0a2a8, "NiIntegersExtraData", &DAT_145c08e90);
}
}   // namespace f4m_142aef5f0

// @f4 0x142aef610
namespace f4m_142aef610 {
extern unsigned char DAT_145c0a2c0;
extern void FUN_141ba6400(void* type, const char* name, void* parent);

// src: STRING "NiCullingProcess".
void RegisterNiCullingProcessType()
{
    FUN_141ba6400(&DAT_145c0a2c0, "NiCullingProcess", 0);
}
}   // namespace f4m_142aef610

// @f4 0x142aef680
namespace f4m_142aef680 {
struct NiRTTI;

extern NiRTTI DAT_145c0a2e0;
extern const NiRTTI DAT_145c0a3e8;
NiRTTI* FUN_141ba6400(NiRTTI* type, const char* name, const NiRTTI* baseType);

NiRTTI* FUN_142aef680()
{
    return FUN_141ba6400(&DAT_145c0a2e0, "BSSegmentedTriShape", &DAT_145c0a3e8);
}
}   // namespace f4m_142aef680

// @f4 0x142aef6f0
namespace f4m_142aef6f0 {
void DAT_142bfe0a0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142aef6f0()
{
    return FUN_142936bcc(DAT_142bfe0a0);
}
}   // namespace f4m_142aef6f0

// @f4 0x142aef700
namespace f4m_142aef700 {
void DAT_142bfe0b0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142aef700()
{
    return FUN_142936bcc(DAT_142bfe0b0);
}
}   // namespace f4m_142aef700

// @f4 0x142aef710
namespace f4m_142aef710 {
void DAT_142bfe0c0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142aef710()
{
    return FUN_142936bcc(DAT_142bfe0c0);
}
}   // namespace f4m_142aef710

// @f4 0x142aef740
namespace f4m_142aef740 {
extern float DAT_145c0a35c;
extern float DAT_145c0a324;

// Derives one global setting from another at startup.
void FUN_142aef740()
{
    DAT_145c0a324 = DAT_145c0a35c * 10.0f;
}
}   // namespace f4m_142aef740

// @f4 0x142aef760
namespace f4m_142aef760 {
extern float DAT_145c0a35c;
extern float DAT_145c0a30c;

// Derives one global setting from another at startup.
void FUN_142aef760()
{
    DAT_145c0a30c = DAT_145c0a35c * 120.0f;
}
}   // namespace f4m_142aef760

// @f4 0x142aef780
namespace f4m_142aef780 {
extern float DAT_145c0a35c;
extern float DAT_145c0a338;

// Derives one global setting from another at startup.
void FUN_142aef780()
{
    DAT_145c0a338 = DAT_145c0a35c * 135.0f;
}
}   // namespace f4m_142aef780

// @f4 0x142aef7a0
namespace f4m_142aef7a0 {
extern float DAT_145c0a35c;
extern float DAT_145c0a33c;

// Derives one global setting from another at startup.
void FUN_142aef7a0()
{
    DAT_145c0a33c = DAT_145c0a35c * 150.0f;
}
}   // namespace f4m_142aef7a0

// @f4 0x142aef7c0
namespace f4m_142aef7c0 {
extern float DAT_145c0a35c;
extern float DAT_145c0a318;

// Derives one global setting from another at startup.
void FUN_142aef7c0()
{
    DAT_145c0a318 = DAT_145c0a35c * 15.0f;
}
}   // namespace f4m_142aef7c0

// @f4 0x142aef7e0
namespace f4m_142aef7e0 {
extern float DAT_145c0a35c;
extern float DAT_145c0a31c;

// Derives one global setting from another at startup.
void FUN_142aef7e0()
{
    DAT_145c0a31c = DAT_145c0a35c * 180.0f;
}
}   // namespace f4m_142aef7e0

// @f4 0x142aef800
namespace f4m_142aef800 {
extern float DAT_14384981c;
extern float DAT_145c0a35c;

void FUN_142aef800()
{
    DAT_145c0a35c = DAT_14384981c;
}
}   // namespace f4m_142aef800

// @f4 0x142aef820
namespace f4m_142aef820 {
extern float DAT_145c0a35c;
extern float DAT_145c0a320;

// Derives one global setting from another at startup.
void FUN_142aef820()
{
    DAT_145c0a320 = DAT_145c0a35c * 270.0f;
}
}   // namespace f4m_142aef820

// @f4 0x142aef840
namespace f4m_142aef840 {
extern float DAT_145c0a35c;
extern float DAT_145c0a304;

// Derives one global setting from another at startup.
void FUN_142aef840()
{
    DAT_145c0a304 = DAT_145c0a35c * 30.0f;
}
}   // namespace f4m_142aef840

// @f4 0x142aef860
namespace f4m_142aef860 {
extern float DAT_145c0a35c;
extern float DAT_145c0a330;

// Derives one global setting from another at startup.
void FUN_142aef860()
{
    DAT_145c0a330 = DAT_145c0a35c * 360.0f;
}
}   // namespace f4m_142aef860

// @f4 0x142aef880
namespace f4m_142aef880 {
extern float DAT_145c0a35c;
extern float DAT_145c0a310;

// Derives one global setting from another at startup.
void FUN_142aef880()
{
    DAT_145c0a310 = DAT_145c0a35c * 45.0f;
}
}   // namespace f4m_142aef880

// @f4 0x142aef8a0
namespace f4m_142aef8a0 {
extern float DAT_145c0a35c;
extern float DAT_145c0a308;

// Derives one global setting from another at startup.
void FUN_142aef8a0()
{
    DAT_145c0a308 = DAT_145c0a35c * 5.0f;
}
}   // namespace f4m_142aef8a0

// @f4 0x142aef8c0
namespace f4m_142aef8c0 {
extern float DAT_145c0a35c;
extern float DAT_145c0a314;

// Derives one global setting from another at startup.
void FUN_142aef8c0()
{
    DAT_145c0a314 = DAT_145c0a35c * 60.0f;
}
}   // namespace f4m_142aef8c0

// @f4 0x142aef8e0
namespace f4m_142aef8e0 {
extern float DAT_145c0a35c;
extern float DAT_145c0a334;

// Derives one global setting from another at startup.
void FUN_142aef8e0()
{
    DAT_145c0a334 = DAT_145c0a35c * 75.0f;
}
}   // namespace f4m_142aef8e0

// @f4 0x142aef900
namespace f4m_142aef900 {
extern float DAT_145c0a35c;
extern float DAT_145c0a328;

// Derives one global setting from another at startup.
void FUN_142aef900()
{
    DAT_145c0a328 = DAT_145c0a35c * 90.0f;
}
}   // namespace f4m_142aef900

// @f4 0x142aefa10
namespace f4m_142aefa10 {
class BSFixedString;

extern BSFixedString DAT_145c0a390;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bfe0d0();

// src: The initializer's string literal supplies the name.
void InitializeDynPosDataFixedString()
{
    FUN_141b41d40(&DAT_145c0a390, "DynPosData");
    FUN_142936bcc(FUN_142bfe0d0);
}
}   // namespace f4m_142aefa10

// @f4 0x142aefa40
namespace f4m_142aefa40 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a380;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSDynPosData type by name.  src: STRING "BSDynPosData"
void FUN_142aefa40()
{
    FUN_141ba6400(&DAT_145c0a380, "BSDynPosData", &DAT_145c08e90);
}
}   // namespace f4m_142aefa40

// @f4 0x142aefa60
namespace f4m_142aefa60 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a3a0;
extern TypeInfo DAT_145c08f38;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiGeometry type by name.  src: STRING "NiGeometry"
void FUN_142aefa60()
{
    FUN_141ba6400(&DAT_145c0a3a0, "NiGeometry", &DAT_145c08f38);
}
}   // namespace f4m_142aefa60

// @f4 0x142aefad0
namespace f4m_142aefad0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a3b8;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiAVObjectPalette type by name.  src: STRING "NiAVObjectPalette"
void FUN_142aefad0()
{
    FUN_141ba6400(&DAT_145c0a3b8, "NiAVObjectPalette", &DAT_145c08e80);
}
}   // namespace f4m_142aefad0

// @f4 0x142aefaf0
namespace f4m_142aefaf0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a3d0;
extern TypeInfo DAT_145c0a3a0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTriBasedGeom type by name.  src: STRING "NiTriBasedGeom"
void FUN_142aefaf0()
{
    FUN_141ba6400(&DAT_145c0a3d0, "NiTriBasedGeom", &DAT_145c0a3a0);
}
}   // namespace f4m_142aefaf0

// @f4 0x142aefb60
namespace f4m_142aefb60 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a3e8;
extern TypeInfo DAT_145c0a3d0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTriShape type by name.  src: STRING "NiTriShape"
void FUN_142aefb60()
{
    FUN_141ba6400(&DAT_145c0a3e8, "NiTriShape", &DAT_145c0a3d0);
}
}   // namespace f4m_142aefb60

// @f4 0x142aefbd0
namespace f4m_142aefbd0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a400;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiSkinPartition type by name.  src: STRING "NiSkinPartition"
void FUN_142aefbd0()
{
    FUN_141ba6400(&DAT_145c0a400, "NiSkinPartition", &DAT_145c08e80);
}
}   // namespace f4m_142aefbd0

// @f4 0x142aefc40
namespace f4m_142aefc40 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a418;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiSkinData type by name.  src: STRING "NiSkinData"
void FUN_142aefc40()
{
    FUN_141ba6400(&DAT_145c0a418, "NiSkinData", &DAT_145c08e80);
}
}   // namespace f4m_142aefc40

// @f4 0x142aefcb0
namespace f4m_142aefcb0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a430;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiSkinInstance type by name.  src: STRING "NiSkinInstance"
void FUN_142aefcb0()
{
    FUN_141ba6400(&DAT_145c0a430, "NiSkinInstance", &DAT_145c08e80);
}
}   // namespace f4m_142aefcb0

// @f4 0x142aefd20
namespace f4m_142aefd20 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a440;
extern TypeInfo DAT_145c0a088;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiShadeProperty type by name.  src: STRING "NiShadeProperty"
void FUN_142aefd20()
{
    FUN_141ba6400(&DAT_145c0a440, "NiShadeProperty", &DAT_145c0a088);
}
}   // namespace f4m_142aefd20

// @f4 0x142aefd40
namespace f4m_142aefd40 {
void FUN_142bfe0e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aefd40()
{
    FUN_142936bcc(FUN_142bfe0e0);
}
}   // namespace f4m_142aefd40

// @f4 0x142aefd50
namespace f4m_142aefd50 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a460;
extern TypeInfo DAT_145c0a670;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiAlphaAccumulator type by name.  src: STRING "NiAlphaAccumulator"
void FUN_142aefd50()
{
    FUN_141ba6400(&DAT_145c0a460, "NiAlphaAccumulator", &DAT_145c0a670);
}
}   // namespace f4m_142aefd50

// @f4 0x142aefdc0
namespace f4m_142aefdc0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a478;
extern TypeInfo DAT_145c0a148;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiAmbientLight type by name.  src: STRING "NiAmbientLight"
void FUN_142aefdc0()
{
    FUN_141ba6400(&DAT_145c0a478, "NiAmbientLight", &DAT_145c0a148);
}
}   // namespace f4m_142aefdc0

// @f4 0x142aefe30
namespace f4m_142aefe30 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a488;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBinaryExtraData type by name.  src: STRING "NiBinaryExtraData"
void FUN_142aefe30()
{
    FUN_141ba6400(&DAT_145c0a488, "NiBinaryExtraData", &DAT_145c08e90);
}
}   // namespace f4m_142aefe30

// @f4 0x142aefe50
namespace f4m_142aefe50 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a498;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBooleanExtraData type by name.  src: STRING "NiBooleanExtraData"
void FUN_142aefe50()
{
    FUN_141ba6400(&DAT_145c0a498, "NiBooleanExtraData", &DAT_145c08e90);
}
}   // namespace f4m_142aefe50

// @f4 0x142aefe70
namespace f4m_142aefe70 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a4b0;
extern TypeInfo DAT_145c08ec0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSPNode type by name.  src: STRING "NiBSPNode"
void FUN_142aefe70()
{
    FUN_141ba6400(&DAT_145c0a4b0, "NiBSPNode", &DAT_145c08ec0);
}
}   // namespace f4m_142aefe70

// @f4 0x142aefee0
namespace f4m_142aefee0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a4c0;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiColorExtraData type by name.  src: STRING "NiColorExtraData"
void FUN_142aefee0()
{
    FUN_141ba6400(&DAT_145c0a4c0, "NiColorExtraData", &DAT_145c08e90);
}
}   // namespace f4m_142aefee0

// @f4 0x142aeff00
namespace f4m_142aeff00 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a4d0;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatExtraData type by name.  src: STRING "NiFloatExtraData"
void FUN_142aeff00()
{
    FUN_141ba6400(&DAT_145c0a4d0, "NiFloatExtraData", &DAT_145c08e90);
}
}   // namespace f4m_142aeff00

// @f4 0x142aeff20
namespace f4m_142aeff20 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a4e0;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatsExtraData type by name.  src: STRING "NiFloatsExtraData"
void FUN_142aeff20()
{
    FUN_141ba6400(&DAT_145c0a4e0, "NiFloatsExtraData", &DAT_145c08e90);
}
}   // namespace f4m_142aeff20

// @f4 0x142aeff40
namespace f4m_142aeff40 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a4f0;
extern TypeInfo DAT_145c0a088;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFogProperty type by name.  src: STRING "NiFogProperty"
void FUN_142aeff40()
{
    FUN_141ba6400(&DAT_145c0a4f0, "NiFogProperty", &DAT_145c0a088);
}
}   // namespace f4m_142aeff40

// @f4 0x142aeff60
namespace f4m_142aeff60 {
void FUN_142bfe100();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aeff60()
{
    FUN_142936bcc(FUN_142bfe100);
}
}   // namespace f4m_142aeff60

// @f4 0x142aeff70
namespace f4m_142aeff70 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a510;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiParticlesData type by name.  src: STRING "NiParticlesData"
void FUN_142aeff70()
{
    FUN_141ba6400(&DAT_145c0a510, "NiParticlesData", &DAT_145c08e80);
}
}   // namespace f4m_142aeff70

// @f4 0x142aeffe0
namespace f4m_142aeffe0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a528;
extern TypeInfo DAT_145c0a510;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiParticleMeshesData type by name.  src: STRING "NiParticleMeshesData"
void FUN_142aeffe0()
{
    FUN_141ba6400(&DAT_145c0a528, "NiParticleMeshesData", &DAT_145c0a510);
}
}   // namespace f4m_142aeffe0
