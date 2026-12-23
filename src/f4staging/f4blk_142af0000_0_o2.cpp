// src/f4staging/f4blk_142af0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142af0050
namespace f4m_142af0050 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a540;
extern TypeInfo DAT_145c0a180;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiParticleMeshes type by name.  src: STRING "NiParticleMeshes"
void FUN_142af0050()
{
    FUN_141ba6400(&DAT_145c0a540, "NiParticleMeshes", &DAT_145c0a180);
}
}   // namespace f4m_142af0050

// @f4 0x142af00c0
namespace f4m_142af00c0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a558;
extern TypeInfo DAT_145c09018;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiSpotLight type by name.  src: STRING "NiSpotLight"
void FUN_142af00c0()
{
    FUN_141ba6400(&DAT_145c0a558, "NiSpotLight", &DAT_145c09018);
}
}   // namespace f4m_142af00c0

// @f4 0x142af0130
namespace f4m_142af0130 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a568;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiStringsExtraData type by name.  src: STRING "NiStringsExtraData"
void FUN_142af0130()
{
    FUN_141ba6400(&DAT_145c0a568, "NiStringsExtraData", &DAT_145c08e90);
}
}   // namespace f4m_142af0130

// @f4 0x142af0150
namespace f4m_142af0150 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a578;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiSwitchStringExtraData type by name.  src: STRING "NiSwitchStringExtraData"
void FUN_142af0150()
{
    FUN_141ba6400(&DAT_145c0a578, "NiSwitchStringExtraData", &DAT_145c08e90);
}
}   // namespace f4m_142af0150

// @f4 0x142af0170
namespace f4m_142af0170 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a588;
extern TypeInfo DAT_145c0a680;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTriShapeData type by name.  src: STRING "NiTriShapeData"
void FUN_142af0170()
{
    FUN_141ba6400(&DAT_145c0a588, "NiTriShapeData", &DAT_145c0a680);
}
}   // namespace f4m_142af0170

// @f4 0x142af0190
namespace f4m_142af0190 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a598;
extern TypeInfo DAT_145c0a680;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTriStripsData type by name.  src: STRING "NiTriStripsData"
void FUN_142af0190()
{
    FUN_141ba6400(&DAT_145c0a598, "NiTriStripsData", &DAT_145c0a680);
}
}   // namespace f4m_142af0190

// @f4 0x142af01b0
namespace f4m_142af01b0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a5b0;
extern TypeInfo DAT_145c0a3d0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTriStrips type by name.  src: STRING "NiTriStrips"
void FUN_142af01b0()
{
    FUN_141ba6400(&DAT_145c0a5b0, "NiTriStrips", &DAT_145c0a3d0);
}
}   // namespace f4m_142af01b0

// @f4 0x142af0220
namespace f4m_142af0220 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a5c0;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiVectorExtraData type by name.  src: STRING "NiVectorExtraData"
void FUN_142af0220()
{
    FUN_141ba6400(&DAT_145c0a5c0, "NiVectorExtraData", &DAT_145c08e90);
}
}   // namespace f4m_142af0220

// @f4 0x142af0240
namespace f4m_142af0240 {
// src: a compiler-generated static initializer in src/f4staging/f4blk_142af0000_o2.cpp
extern "C" {
    extern char DAT_145c0a5e0[32];
    extern int  DAT_145c0a5fc;
    extern __m128i DAT_145c0a600;
    extern __m128i DAT_145c0a610;
    void* FUN_141b1b920(void* p);
    void  FUN_142936bcc(void* p);
    void  FUN_142bfe120();
}
void FUN_142af0240()
{
    FUN_141b1b920(DAT_145c0a5e0);
    DAT_145c0a5fc = 0x18;
    DAT_145c0a600 = _mm_setzero_si128();
    DAT_145c0a610 = _mm_set_epi64x(0, 0);
    FUN_142936bcc((void*)&FUN_142bfe120);
}
}   // namespace f4m_142af0240

// @f4 0x142af0280
namespace f4m_142af0280 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a628;
extern TypeInfo DAT_145c0a3e8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLODTriShape type by name.  src: STRING "BSLODTriShape"
void FUN_142af0280()
{
    FUN_141ba6400(&DAT_145c0a628, "BSLODTriShape", &DAT_145c0a3e8);
}
}   // namespace f4m_142af0280

// @f4 0x142af02f0
namespace f4m_142af02f0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a638;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiAdditionalGeometryData type by name.  src: STRING "NiAdditionalGeometryData"
void FUN_142af02f0()
{
    FUN_141ba6400(&DAT_145c0a638, "NiAdditionalGeometryData", &DAT_145c08e80);
}
}   // namespace f4m_142af02f0

// @f4 0x142af0360
namespace f4m_142af0360 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a658;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiAccumulator type by name.  src: STRING "NiAccumulator"
void FUN_142af0360()
{
    FUN_141ba6400(&DAT_145c0a658, "NiAccumulator", &DAT_145c08e80);
}
}   // namespace f4m_142af0360

// @f4 0x142af03d0
namespace f4m_142af03d0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a670;
extern TypeInfo DAT_145c0a658;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBackToFrontAccumulator type by name.  src: STRING "NiBackToFrontAccumulator"
void FUN_142af03d0()
{
    FUN_141ba6400(&DAT_145c0a670, "NiBackToFrontAccumulator", &DAT_145c0a658);
}
}   // namespace f4m_142af03d0

// @f4 0x142af0440
namespace f4m_142af0440 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a680;
extern TypeInfo DAT_145c0a0d8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTriBasedGeomData type by name.  src: STRING "NiTriBasedGeomData"
void FUN_142af0440()
{
    FUN_141ba6400(&DAT_145c0a680, "NiTriBasedGeomData", &DAT_145c0a0d8);
}
}   // namespace f4m_142af0440

// @f4 0x142af0460
namespace f4m_142af0460 {
void DAT_142bfe170();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142af0460()
{
    return FUN_142936bcc(DAT_142bfe170);
}
}   // namespace f4m_142af0460

// @f4 0x142af0470
namespace f4m_142af0470 {
void DAT_142bfe180();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142af0470()
{
    return FUN_142936bcc(DAT_142bfe180);
}
}   // namespace f4m_142af0470

// @f4 0x142af0480
namespace f4m_142af0480 {
void DAT_142bfe190();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142af0480()
{
    return FUN_142936bcc(DAT_142bfe190);
}
}   // namespace f4m_142af0480

// @f4 0x142af04b0
namespace f4m_142af04b0 {
extern float DAT_145c0a6fc;
extern float DAT_145c0a6c0;

// Derives one global setting from another at startup.
void FUN_142af04b0()
{
    DAT_145c0a6c0 = DAT_145c0a6fc * 10.0f;
}
}   // namespace f4m_142af04b0

// @f4 0x142af04d0
namespace f4m_142af04d0 {
extern float DAT_145c0a6fc;
extern float DAT_145c0a6a4;

// Derives one global setting from another at startup.
void FUN_142af04d0()
{
    DAT_145c0a6a4 = DAT_145c0a6fc * 120.0f;
}
}   // namespace f4m_142af04d0

// @f4 0x142af04f0
namespace f4m_142af04f0 {
extern float DAT_145c0a6fc;
extern float DAT_145c0a6d8;

// Derives one global setting from another at startup.
void FUN_142af04f0()
{
    DAT_145c0a6d8 = DAT_145c0a6fc * 135.0f;
}
}   // namespace f4m_142af04f0

// @f4 0x142af0510
namespace f4m_142af0510 {
extern float DAT_145c0a6fc;
extern float DAT_145c0a6dc;

// Derives one global setting from another at startup.
void FUN_142af0510()
{
    DAT_145c0a6dc = DAT_145c0a6fc * 150.0f;
}
}   // namespace f4m_142af0510

// @f4 0x142af0530
namespace f4m_142af0530 {
extern float DAT_145c0a6fc;
extern float DAT_145c0a6b4;

// Derives one global setting from another at startup.
void FUN_142af0530()
{
    DAT_145c0a6b4 = DAT_145c0a6fc * 15.0f;
}
}   // namespace f4m_142af0530

// @f4 0x142af0550
namespace f4m_142af0550 {
extern float DAT_145c0a6fc;
extern float DAT_145c0a6b8;

// Derives one global setting from another at startup.
void FUN_142af0550()
{
    DAT_145c0a6b8 = DAT_145c0a6fc * 180.0f;
}
}   // namespace f4m_142af0550

// @f4 0x142af0570
namespace f4m_142af0570 {
extern float DAT_143849e9c;
extern float DAT_145c0a6fc;

void FUN_142af0570()
{
    DAT_145c0a6fc = DAT_143849e9c;
}
}   // namespace f4m_142af0570

// @f4 0x142af0590
namespace f4m_142af0590 {
extern float DAT_145c0a6fc;
extern float DAT_145c0a6bc;

// Derives one global setting from another at startup.
void FUN_142af0590()
{
    DAT_145c0a6bc = DAT_145c0a6fc * 270.0f;
}
}   // namespace f4m_142af0590

// @f4 0x142af05b0
namespace f4m_142af05b0 {
extern float DAT_145c0a6fc;
extern float DAT_145c0a69c;

// Derives one global setting from another at startup.
void FUN_142af05b0()
{
    DAT_145c0a69c = DAT_145c0a6fc * 30.0f;
}
}   // namespace f4m_142af05b0

// @f4 0x142af05d0
namespace f4m_142af05d0 {
extern float DAT_145c0a6fc;
extern float DAT_145c0a6d0;

// Derives one global setting from another at startup.
void FUN_142af05d0()
{
    DAT_145c0a6d0 = DAT_145c0a6fc * 360.0f;
}
}   // namespace f4m_142af05d0

// @f4 0x142af05f0
namespace f4m_142af05f0 {
extern float DAT_145c0a6fc;
extern float DAT_145c0a6a8;

// Derives one global setting from another at startup.
void FUN_142af05f0()
{
    DAT_145c0a6a8 = DAT_145c0a6fc * 45.0f;
}
}   // namespace f4m_142af05f0

// @f4 0x142af0610
namespace f4m_142af0610 {
extern float DAT_145c0a6fc;
extern float DAT_145c0a6a0;

// Derives one global setting from another at startup.
void FUN_142af0610()
{
    DAT_145c0a6a0 = DAT_145c0a6fc * 5.0f;
}
}   // namespace f4m_142af0610

// @f4 0x142af0630
namespace f4m_142af0630 {
extern float DAT_145c0a6fc;
extern float DAT_145c0a6b0;

// Derives one global setting from another at startup.
void FUN_142af0630()
{
    DAT_145c0a6b0 = DAT_145c0a6fc * 60.0f;
}
}   // namespace f4m_142af0630

// @f4 0x142af0650
namespace f4m_142af0650 {
extern float DAT_145c0a6fc;
extern float DAT_145c0a6d4;

// Derives one global setting from another at startup.
void FUN_142af0650()
{
    DAT_145c0a6d4 = DAT_145c0a6fc * 75.0f;
}
}   // namespace f4m_142af0650

// @f4 0x142af0670
namespace f4m_142af0670 {
extern float DAT_145c0a6fc;
extern float DAT_145c0a6c4;

// Derives one global setting from another at startup.
void FUN_142af0670()
{
    DAT_145c0a6c4 = DAT_145c0a6fc * 90.0f;
}
}   // namespace f4m_142af0670

// @f4 0x142af06e0
namespace f4m_142af06e0 {
extern unsigned char DAT_145c0a6cd[];
void FUN_141bdfa50(void*);

void FUN_142af06e0()
{
    FUN_141bdfa50(DAT_145c0a6cd);
}
}   // namespace f4m_142af06e0

// @f4 0x142af06f0
namespace f4m_142af06f0 {
extern unsigned char DAT_145c0a708[];
extern unsigned char DAT_145c0a718[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bfe1a0();

void FUN_142af06f0()
{
    FUN_141b10fd0(DAT_145c0a708);
    FUN_141b10d00(DAT_145c0a718);
    FUN_142936bcc(FUN_142bfe1a0);
}
}   // namespace f4m_142af06f0

// @f4 0x142af0720
namespace f4m_142af0720 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a730;
extern TypeInfo DAT_146736290;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiCollisionData type by name.  src: STRING "NiCollisionData"
void FUN_142af0720()
{
    FUN_141ba6400(&DAT_145c0a730, "NiCollisionData", &DAT_146736290);
}
}   // namespace f4m_142af0720

// @f4 0x142af0740
namespace f4m_142af0740 {
extern unsigned char DAT_145c08da0[];
extern unsigned char DAT_145c0a740[];
void FUN_141bf08d0(void*, float, void*);
void FUN_142936bcc(void (*)());
void FUN_142bfe1b0();

void FUN_142af0740()
{
    FUN_141bf08d0(DAT_145c0a740, 1.0f, DAT_145c08da0);
    FUN_142936bcc(FUN_142bfe1b0);
}
}   // namespace f4m_142af0740

// @f4 0x142af0770
namespace f4m_142af0770 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a7c8;
extern TypeInfo DAT_145c08fe8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiControllerManager type by name.  src: STRING "NiControllerManager"
void FUN_142af0770()
{
    FUN_141ba6400(&DAT_145c0a7c8, "NiControllerManager", &DAT_145c08fe8);
}
}   // namespace f4m_142af0770

// @f4 0x142af07e0
namespace f4m_142af07e0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a7f0;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiControllerSequence type by name.  src: STRING "NiControllerSequence"
void FUN_142af07e0()
{
    FUN_141ba6400(&DAT_145c0a7f0, "NiControllerSequence", &DAT_145c08e80);
}
}   // namespace f4m_142af07e0

// @f4 0x142af0850
namespace f4m_142af0850 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a818;
extern TypeInfo DAT_145c0a830;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiTargetTreadTransfController type by name.  src: STRING "BSMultiTargetTreadTransfController"
void FUN_142af0850()
{
    FUN_141ba6400(&DAT_145c0a818, "BSMultiTargetTreadTransfController", &DAT_145c0a830);
}
}   // namespace f4m_142af0850

// @f4 0x142af08c0
namespace f4m_142af08c0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a830;
extern TypeInfo DAT_145c08fe8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiInterpController type by name.  src: STRING "NiInterpController"
void FUN_142af08c0()
{
    FUN_141ba6400(&DAT_145c0a830, "NiInterpController", &DAT_145c08fe8);
}
}   // namespace f4m_142af08c0

// @f4 0x142af0930
namespace f4m_142af0930 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern "C" float DAT_142c4b1f4;
extern "C" unsigned char DAT_145c0a848[];

extern "C" void FUN_141ba8a70(void* object, float first, float second, float third, float fourth);

void FUN_142af0930()
{
    float value = DAT_142c4b1f4;
    FUN_141ba8a70(DAT_145c0a848, value, value, value, value);
}
}   // namespace f4m_142af0930

// @f4 0x142af09b0
namespace f4m_142af09b0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a860;
extern TypeInfo DAT_145c0a830;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiMultiTargetTransformController type by name.  src: STRING "NiMultiTargetTransformController"
void FUN_142af09b0()
{
    FUN_141ba6400(&DAT_145c0a860, "NiMultiTargetTransformController", &DAT_145c0a830);
}
}   // namespace f4m_142af09b0

// @f4 0x142af0a20
namespace f4m_142af0a20 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a870;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatData type by name.  src: STRING "NiFloatData"
void FUN_142af0a20()
{
    FUN_141ba6400(&DAT_145c0a870, "NiFloatData", &DAT_145c08e80);
}
}   // namespace f4m_142af0a20

// @f4 0x142af0a40
namespace f4m_142af0a40 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a880;
extern TypeInfo DAT_145c0b818;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatInterpolator type by name.  src: STRING "NiFloatInterpolator"
void FUN_142af0a40()
{
    FUN_141ba6400(&DAT_145c0a880, "NiFloatInterpolator", &DAT_145c0b818);
}
}   // namespace f4m_142af0a40

// @f4 0x142af0a60
namespace f4m_142af0a60 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a890;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiColorData type by name.  src: STRING "NiColorData"
void FUN_142af0a60()
{
    FUN_141ba6400(&DAT_145c0a890, "NiColorData", &DAT_145c08e80);
}
}   // namespace f4m_142af0a60

// @f4 0x142af0a80
namespace f4m_142af0a80 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a8a0;
extern TypeInfo DAT_145c0b818;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiColorInterpolator type by name.  src: STRING "NiColorInterpolator"
void FUN_142af0a80()
{
    FUN_141ba6400(&DAT_145c0a8a0, "NiColorInterpolator", &DAT_145c0b818);
}
}   // namespace f4m_142af0a80

// @f4 0x142af0aa0
namespace f4m_142af0aa0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a8b0;
extern TypeInfo DAT_145c0a830;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiSingleInterpController type by name.  src: STRING "NiSingleInterpController"
void FUN_142af0aa0()
{
    FUN_141ba6400(&DAT_145c0a8b0, "NiSingleInterpController", &DAT_145c0a830);
}
}   // namespace f4m_142af0aa0

// @f4 0x142af0ac0
namespace f4m_142af0ac0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a8c8;
extern TypeInfo DAT_145c0b818;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTransformInterpolator type by name.  src: STRING "NiTransformInterpolator"
void FUN_142af0ac0()
{
    FUN_141ba6400(&DAT_145c0a8c8, "NiTransformInterpolator", &DAT_145c0b818);
}
}   // namespace f4m_142af0ac0

// @f4 0x142af0b30
namespace f4m_142af0b30 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a8e0;
extern TypeInfo DAT_145c0b818;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPathInterpolator type by name.  src: STRING "NiPathInterpolator"
void FUN_142af0b30()
{
    FUN_141ba6400(&DAT_145c0a8e0, "NiPathInterpolator", &DAT_145c0b818);
}
}   // namespace f4m_142af0b30

// @f4 0x142af0ba0
namespace f4m_142af0ba0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a910;
extern TypeInfo DAT_145c0aa08;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendTransformInterpolator type by name.  src: STRING "NiBlendTransformInterpolator"
void FUN_142af0ba0()
{
    FUN_141ba6400(&DAT_145c0a910, "NiBlendTransformInterpolator", &DAT_145c0aa08);
}
}   // namespace f4m_142af0ba0

// @f4 0x142af0c10
namespace f4m_142af0c10 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a920;
extern TypeInfo DAT_145c0aa08;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendFloatInterpolator type by name.  src: STRING "NiBlendFloatInterpolator"
void FUN_142af0c10()
{
    FUN_141ba6400(&DAT_145c0a920, "NiBlendFloatInterpolator", &DAT_145c0aa08);
}
}   // namespace f4m_142af0c10

// @f4 0x142af0c30
namespace f4m_142af0c30 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a930;
extern TypeInfo DAT_145c0bce8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatExtraDataController type by name.  src: STRING "NiFloatExtraDataController"
void FUN_142af0c30()
{
    FUN_141ba6400(&DAT_145c0a930, "NiFloatExtraDataController", &DAT_145c0bce8);
}
}   // namespace f4m_142af0c30

// @f4 0x142af0c50
namespace f4m_142af0c50 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a948;
extern TypeInfo DAT_145c0bcf8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiVisController type by name.  src: STRING "NiVisController"
void FUN_142af0c50()
{
    FUN_141ba6400(&DAT_145c0a948, "NiVisController", &DAT_145c0bcf8);
}
}   // namespace f4m_142af0c50

// @f4 0x142af0cc0
namespace f4m_142af0cc0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a960;
extern TypeInfo DAT_145c0a8b0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTransformController type by name.  src: STRING "NiTransformController"
void FUN_142af0cc0()
{
    FUN_141ba6400(&DAT_145c0a960, "NiTransformController", &DAT_145c0a8b0);
}
}   // namespace f4m_142af0cc0

// @f4 0x142af0d30
namespace f4m_142af0d30 {
void DAT_142bfe1f0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142af0d30()
{
    return FUN_142936bcc(DAT_142bfe1f0);
}
}   // namespace f4m_142af0d30

// @f4 0x142af0d40
namespace f4m_142af0d40 {
void DAT_142bfe200();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142af0d40()
{
    return FUN_142936bcc(DAT_142bfe200);
}
}   // namespace f4m_142af0d40

// @f4 0x142af0d50
namespace f4m_142af0d50 {
void DAT_142bfe210();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142af0d50()
{
    return FUN_142936bcc(DAT_142bfe210);
}
}   // namespace f4m_142af0d50

// @f4 0x142af0d80
namespace f4m_142af0d80 {
extern float DAT_145c0a9d4;
extern float DAT_145c0a99c;

// Derives one global setting from another at startup.
void FUN_142af0d80()
{
    DAT_145c0a99c = DAT_145c0a9d4 * 10.0f;
}
}   // namespace f4m_142af0d80

// @f4 0x142af0da0
namespace f4m_142af0da0 {
extern float DAT_145c0a9d4;
extern float DAT_145c0a984;

// Derives one global setting from another at startup.
void FUN_142af0da0()
{
    DAT_145c0a984 = DAT_145c0a9d4 * 120.0f;
}
}   // namespace f4m_142af0da0

// @f4 0x142af0dc0
namespace f4m_142af0dc0 {
extern float DAT_145c0a9d4;
extern float DAT_145c0a9b0;

// Derives one global setting from another at startup.
void FUN_142af0dc0()
{
    DAT_145c0a9b0 = DAT_145c0a9d4 * 135.0f;
}
}   // namespace f4m_142af0dc0

// @f4 0x142af0de0
namespace f4m_142af0de0 {
extern float DAT_145c0a9d4;
extern float DAT_145c0a9b4;

// Derives one global setting from another at startup.
void FUN_142af0de0()
{
    DAT_145c0a9b4 = DAT_145c0a9d4 * 150.0f;
}
}   // namespace f4m_142af0de0

// @f4 0x142af0e00
namespace f4m_142af0e00 {
extern float DAT_145c0a9d4;
extern float DAT_145c0a990;

// Derives one global setting from another at startup.
void FUN_142af0e00()
{
    DAT_145c0a990 = DAT_145c0a9d4 * 15.0f;
}
}   // namespace f4m_142af0e00

// @f4 0x142af0e20
namespace f4m_142af0e20 {
extern float DAT_145c0a9d4;
extern float DAT_142c54434;
extern float DAT_145c0a994;
// Scales the global value by the factor and stores the result.
void FUN_142af0e20()
{
    DAT_145c0a994 = DAT_142c54434 * DAT_145c0a9d4;
}
}   // namespace f4m_142af0e20

// @f4 0x142af0e40
namespace f4m_142af0e40 {
extern float DAT_14384a900;
extern float DAT_145c0a9d4;

void FUN_142af0e40()
{
    DAT_145c0a9d4 = DAT_14384a900;
}
}   // namespace f4m_142af0e40

// @f4 0x142af0e60
namespace f4m_142af0e60 {
extern float DAT_145c0a9d4;
extern float DAT_145c0a998;

// Derives one global setting from another at startup.
void FUN_142af0e60()
{
    DAT_145c0a998 = DAT_145c0a9d4 * 270.0f;
}
}   // namespace f4m_142af0e60

// @f4 0x142af0e80
namespace f4m_142af0e80 {
extern float DAT_145c0a9d4;
extern float DAT_145c0a97c;

// Derives one global setting from another at startup.
void FUN_142af0e80()
{
    DAT_145c0a97c = DAT_145c0a9d4 * 30.0f;
}
}   // namespace f4m_142af0e80

// @f4 0x142af0ea0
namespace f4m_142af0ea0 {
extern float DAT_145c0a9d4;
extern float DAT_145c0a9a8;

// Derives one global setting from another at startup.
void FUN_142af0ea0()
{
    DAT_145c0a9a8 = DAT_145c0a9d4 * 360.0f;
}
}   // namespace f4m_142af0ea0

// @f4 0x142af0ec0
namespace f4m_142af0ec0 {
extern float DAT_145c0a9d4;
extern float DAT_145c0a988;

// Derives one global setting from another at startup.
void FUN_142af0ec0()
{
    DAT_145c0a988 = DAT_145c0a9d4 * 45.0f;
}
}   // namespace f4m_142af0ec0

// @f4 0x142af0ee0
namespace f4m_142af0ee0 {
extern float DAT_145c0a9d4;
extern float DAT_145c0a980;

// Derives one global setting from another at startup.
void FUN_142af0ee0()
{
    DAT_145c0a980 = DAT_145c0a9d4 * 5.0f;
}
}   // namespace f4m_142af0ee0

// @f4 0x142af0f00
namespace f4m_142af0f00 {
extern float DAT_145c0a9d4;
extern float DAT_145c0a98c;

// Derives one global setting from another at startup.
void FUN_142af0f00()
{
    DAT_145c0a98c = DAT_145c0a9d4 * 60.0f;
}
}   // namespace f4m_142af0f00

// @f4 0x142af0f20
namespace f4m_142af0f20 {
extern float DAT_145c0a9d4;
extern float DAT_145c0a9ac;

// Derives one global setting from another at startup.
void FUN_142af0f20()
{
    DAT_145c0a9ac = DAT_145c0a9d4 * 75.0f;
}
}   // namespace f4m_142af0f20

// @f4 0x142af0f40
namespace f4m_142af0f40 {
extern float DAT_145c0a9d4;
extern float DAT_145c0a9a0;

// Derives one global setting from another at startup.
void FUN_142af0f40()
{
    DAT_145c0a9a0 = DAT_145c0a9d4 * 90.0f;
}
}   // namespace f4m_142af0f40

// @f4 0x142af0f60
namespace f4m_142af0f60 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a9e0;
extern TypeInfo DAT_145c0aa08;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendAccumTransformInterpolator type by name.  src: STRING "NiBlendAccumTransformInterpolator"
void FUN_142af0f60()
{
    FUN_141ba6400(&DAT_145c0a9e0, "NiBlendAccumTransformInterpolator", &DAT_145c0aa08);
}
}   // namespace f4m_142af0f60

// @f4 0x142af0fd0
namespace f4m_142af0fd0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0aa08;
extern TypeInfo DAT_145c0aa38;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendInterpolator type by name.  src: STRING "NiBlendInterpolator"
void FUN_142af0fd0()
{
    FUN_141ba6400(&DAT_145c0aa08, "NiBlendInterpolator", &DAT_145c0aa38);
}
}   // namespace f4m_142af0fd0
