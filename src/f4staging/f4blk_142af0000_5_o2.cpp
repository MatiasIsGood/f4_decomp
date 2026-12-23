// src/f4staging/f4blk_142af0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x142af5260
namespace f4m_142af5260 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_14609a0a0;
extern TypeInfo DAT_145c08ec0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSSceneGraph type by name.  src: STRING "BSSceneGraph"
void FUN_142af5260()
{
    FUN_141ba6400(&DAT_14609a0a0, "BSSceneGraph", &DAT_145c08ec0);
}
}   // namespace f4m_142af5260

// @f4 0x142af5410
namespace f4m_142af5410 {
extern float DAT_14384ec48;
extern float DAT_14609a128;

void FUN_142af5410()
{
    DAT_14609a128 = DAT_14384ec48;
}
}   // namespace f4m_142af5410

// @f4 0x142af5430
namespace f4m_142af5430 {
extern float DAT_14609a124;
extern float DAT_14609a128;

void FUN_142af5430()
{
    DAT_14609a124 = DAT_14609a128 * 3.6e+02f;
}
}   // namespace f4m_142af5430

// @f4 0x142af5450
namespace f4m_142af5450 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_14609a138;
extern TypeInfo DAT_145c0bdb8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysMultiTargetEmitterCtlr type by name.  src: STRING "BSPSysMultiTargetEmitterCtlr"
void FUN_142af5450()
{
    FUN_141ba6400(&DAT_14609a138, "BSPSysMultiTargetEmitterCtlr", &DAT_145c0bdb8);
}
}   // namespace f4m_142af5450

// @f4 0x142af5470
namespace f4m_142af5470 {
void FUN_142bfeab0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142af5470()
{
    FUN_142936bcc(FUN_142bfeab0);
}
}   // namespace f4m_142af5470

// @f4 0x142af5480
namespace f4m_142af5480 {
extern "C" void FUN_141cf06f0(void* self);
extern "C" void FUN_142936bcc(void* fn);
extern "C" void FUN_142bfeac0();
extern "C" uint8_t DAT_14609a2a0;

extern "C" void FUN_142af5480()
{
    uint8_t* p = &DAT_14609a2a0;
    int32_t count = 0x1F;
    do {
        FUN_141cf06f0(p);
        p += 0xD0;
        --count;
    } while (count >= 0);
    FUN_142936bcc(reinterpret_cast<void*>(&FUN_142bfeac0));
}
}   // namespace f4m_142af5480

// @f4 0x142af54c0
namespace f4m_142af54c0 {
void FUN_142bfebb0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142af54c0()
{
    FUN_142936bcc(FUN_142bfebb0);
}
}   // namespace f4m_142af54c0

// @f4 0x142af54d0
namespace f4m_142af54d0 {
void FUN_142bfebd0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142af54d0()
{
    FUN_142936bcc(FUN_142bfebd0);
}
}   // namespace f4m_142af54d0

// @f4 0x142af54e0
namespace f4m_142af54e0 {
struct Obj { uint8_t unknown0[8]; };
extern Obj DAT_14609bd48;
extern void* DAT_145c0a830;
void FUN_141ba6400(Obj* obj, const char* name, void* reg);
// Registers the procedural lightning controller singleton.
void FUN_142af54e0()
{
    FUN_141ba6400(&DAT_14609bd48, "BSProceduralLightningController", &DAT_145c0a830);
}
}   // namespace f4m_142af54e0

// @f4 0x142af5500
namespace f4m_142af5500 {
class BSFixedString;

extern BSFixedString DAT_14609bdd8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bfebe0();

// src: The initializer's string literal supplies the name.
void InitializeBSBoneLODFixedString()
{
    FUN_141b41d40(&DAT_14609bdd8, "BSBoneLOD");
    FUN_142936bcc(FUN_142bfebe0);
}
}   // namespace f4m_142af5500

// @f4 0x142af5530
namespace f4m_142af5530 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_14609bdc8;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSBoneLODExtraData type by name.  src: STRING "BSBoneLODExtraData"
void FUN_142af5530()
{
    FUN_141ba6400(&DAT_14609bdc8, "BSBoneLODExtraData", &DAT_145c08e90);
}
}   // namespace f4m_142af5530

// @f4 0x142af5550
namespace f4m_142af5550 {
void DAT_142bfebf0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142af5550()
{
    return FUN_142936bcc(DAT_142bfebf0);
}
}   // namespace f4m_142af5550

// @f4 0x142af5560
namespace f4m_142af5560 {
void DAT_142bfec00();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142af5560()
{
    return FUN_142936bcc(DAT_142bfec00);
}
}   // namespace f4m_142af5560

// @f4 0x142af5570
namespace f4m_142af5570 {
void DAT_142bfec10();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142af5570()
{
    return FUN_142936bcc(DAT_142bfec10);
}
}   // namespace f4m_142af5570

// @f4 0x142af55a0
namespace f4m_142af55a0 {
extern float DAT_14609be10;
extern float DAT_14609be4c;

void FUN_142af55a0()
{
    DAT_14609be10 = DAT_14609be4c * 1e+01f;
}
}   // namespace f4m_142af55a0

// @f4 0x142af55c0
namespace f4m_142af55c0 {
extern float DAT_14609bdf4;
extern float DAT_14609be4c;

void FUN_142af55c0()
{
    DAT_14609bdf4 = DAT_14609be4c * 1.2e+02f;
}
}   // namespace f4m_142af55c0

// @f4 0x142af55e0
namespace f4m_142af55e0 {
extern float DAT_14609be28;
extern float DAT_14609be4c;

void FUN_142af55e0()
{
    DAT_14609be28 = DAT_14609be4c * 135.0f;
}
}   // namespace f4m_142af55e0

// @f4 0x142af5600
namespace f4m_142af5600 {
extern float DAT_14609be2c;
extern float DAT_14609be4c;

void FUN_142af5600()
{
    DAT_14609be2c = DAT_14609be4c * 1.5e+02f;
}
}   // namespace f4m_142af5600

// @f4 0x142af5620
namespace f4m_142af5620 {
extern float DAT_14609be04;
extern float DAT_14609be4c;

void FUN_142af5620()
{
    DAT_14609be04 = DAT_14609be4c * 15.0f;
}
}   // namespace f4m_142af5620

// @f4 0x142af5640
namespace f4m_142af5640 {
extern float DAT_14609be08;
extern float DAT_14609be4c;

void FUN_142af5640()
{
    DAT_14609be08 = DAT_14609be4c * 1.8e+02f;
}
}   // namespace f4m_142af5640

// @f4 0x142af5660
namespace f4m_142af5660 {
extern float DAT_14384f3b4;
extern float DAT_14609be4c;

void FUN_142af5660()
{
    DAT_14609be4c = DAT_14384f3b4;
}
}   // namespace f4m_142af5660

// @f4 0x142af5680
namespace f4m_142af5680 {
extern float DAT_14609be0c;
extern float DAT_14609be4c;

void FUN_142af5680()
{
    DAT_14609be0c = DAT_14609be4c * 2.7e+02f;
}
}   // namespace f4m_142af5680

// @f4 0x142af56a0
namespace f4m_142af56a0 {
extern float DAT_14609bdec;
extern float DAT_14609be4c;

void FUN_142af56a0()
{
    DAT_14609bdec = DAT_14609be4c * 3e+01f;
}
}   // namespace f4m_142af56a0

// @f4 0x142af56c0
namespace f4m_142af56c0 {
extern float DAT_14609be20;
extern float DAT_14609be4c;

void FUN_142af56c0()
{
    DAT_14609be20 = DAT_14609be4c * 3.6e+02f;
}
}   // namespace f4m_142af56c0

// @f4 0x142af56e0
namespace f4m_142af56e0 {
extern float DAT_14609bdf8;
extern float DAT_14609be4c;

void FUN_142af56e0()
{
    DAT_14609bdf8 = DAT_14609be4c * 45.0f;
}
}   // namespace f4m_142af56e0

// @f4 0x142af5700
namespace f4m_142af5700 {
extern float DAT_14609bdf0;
extern float DAT_14609be4c;

void FUN_142af5700()
{
    DAT_14609bdf0 = DAT_14609be4c * 5.0f;
}
}   // namespace f4m_142af5700

// @f4 0x142af5720
namespace f4m_142af5720 {
extern float DAT_14609be00;
extern float DAT_14609be4c;

void FUN_142af5720()
{
    DAT_14609be00 = DAT_14609be4c * 6e+01f;
}
}   // namespace f4m_142af5720

// @f4 0x142af5740
namespace f4m_142af5740 {
extern float DAT_14609be24;
extern float DAT_14609be4c;

void FUN_142af5740()
{
    DAT_14609be24 = DAT_14609be4c * 75.0f;
}
}   // namespace f4m_142af5740

// @f4 0x142af5760
namespace f4m_142af5760 {
extern float DAT_14609be14;
extern float DAT_14609be4c;

void FUN_142af5760()
{
    DAT_14609be14 = DAT_14609be4c * 9e+01f;
}
}   // namespace f4m_142af5760

// @f4 0x142af57d0
namespace f4m_142af57d0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_14609be50;
extern TypeInfo DAT_145c0a160;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSInstanceTriShape type by name.  src: STRING "BSInstanceTriShape"
void FUN_142af57d0()
{
    FUN_141ba6400(&DAT_14609be50, "BSInstanceTriShape", &DAT_145c0a160);
}
}   // namespace f4m_142af57d0

// @f4 0x142af57f0
namespace f4m_142af57f0 {
class BSFixedString;

extern BSFixedString DAT_14609be70;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bfec20();

// src: The initializer's string literal supplies the name.
void InitializeSEGDATAFixedString()
{
    FUN_141b41d40(&DAT_14609be70, "SEGDATA");
    FUN_142936bcc(FUN_142bfec20);
}
}   // namespace f4m_142af57f0

// @f4 0x142af5820
namespace f4m_142af5820 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_14609be60;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSSegmentDataStorage type by name.  src: STRING "BSSegmentDataStorage"
void FUN_142af5820()
{
    FUN_141ba6400(&DAT_14609be60, "BSSegmentDataStorage", &DAT_145c08e90);
}
}   // namespace f4m_142af5820

// @f4 0x142af5840
namespace f4m_142af5840 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_14609be78;
extern TypeInfo DAT_145c08ec0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMasterParticleSystem type by name.  src: STRING "BSMasterParticleSystem"
void FUN_142af5840()
{
    FUN_141ba6400(&DAT_14609be78, "BSMasterParticleSystem", &DAT_145c08ec0);
}
}   // namespace f4m_142af5840

// @f4 0x142af5860
namespace f4m_142af5860 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_14609be98;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSNodeReferences type by name.  src: STRING "BSNodeReferences"
void FUN_142af5860()
{
    FUN_141ba6400(&DAT_14609be98, "BSNodeReferences", &DAT_145c08e80);
}
}   // namespace f4m_142af5860

// @f4 0x142af5880
namespace f4m_142af5880 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_14609be88;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSReference type by name.  src: STRING "BSReference"
void FUN_142af5880()
{
    FUN_141ba6400(&DAT_14609be88, "BSReference", &DAT_145c08e80);
}
}   // namespace f4m_142af5880

// @f4 0x142af58a0
namespace f4m_142af58a0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_14609bea8;
extern TypeInfo DAT_145c0bf10;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSParentVelocityModifier type by name.  src: STRING "BSParentVelocityModifier"
void FUN_142af58a0()
{
    FUN_141ba6400(&DAT_14609bea8, "BSParentVelocityModifier", &DAT_145c0bf10);
}
}   // namespace f4m_142af58a0

// @f4 0x142af58c0
namespace f4m_142af58c0 {
class BSFixedString;

extern BSFixedString DAT_14609bec8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bfec30();

// src: The initializer's string literal supplies the name.
void InitializeINVFixedString()
{
    FUN_141b41d40(&DAT_14609bec8, "INV");
    FUN_142936bcc(FUN_142bfec30);
}
}   // namespace f4m_142af58c0

// @f4 0x142af58f0
namespace f4m_142af58f0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_14609beb8;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSInvMarker type by name.  src: STRING "BSInvMarker"
void FUN_142af58f0()
{
    FUN_141ba6400(&DAT_14609beb8, "BSInvMarker", &DAT_145c08e90);
}
}   // namespace f4m_142af58f0

// @f4 0x142af5910
namespace f4m_142af5910 {
class BSFixedString;

extern BSFixedString DAT_14609bee0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bfec40();

// src: The initializer's string literal supplies the name.
void InitializeBSWFixedString()
{
    FUN_141b41d40(&DAT_14609bee0, "BSW");
    FUN_142936bcc(FUN_142bfec40);
}
}   // namespace f4m_142af5910

// @f4 0x142af5940
namespace f4m_142af5940 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_14609bed0;
extern TypeInfo DAT_145c0a2a8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSWArray type by name.  src: STRING "BSWArray"
void FUN_142af5940()
{
    FUN_141ba6400(&DAT_14609bed0, "BSWArray", &DAT_145c0a2a8);
}
}   // namespace f4m_142af5940

// @f4 0x142af5960
namespace f4m_142af5960 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_14609bee8;
extern TypeInfo DAT_146098d10;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiBoundCapsule type by name.  src: STRING "BSMultiBoundCapsule"
void FUN_142af5960()
{
    FUN_141ba6400(&DAT_14609bee8, "BSMultiBoundCapsule", &DAT_146098d10);
}
}   // namespace f4m_142af5960

// @f4 0x142af5980
namespace f4m_142af5980 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_14609bef8;
extern TypeInfo DAT_145c0bf10;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysStripUpdateModifier type by name.  src: STRING "BSPSysStripUpdateModifier"
void FUN_142af5980()
{
    FUN_141ba6400(&DAT_14609bef8, "BSPSysStripUpdateModifier", &DAT_145c0bf10);
}
}   // namespace f4m_142af5980

// @f4 0x142af59a0
namespace f4m_142af59a0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_14609bf08;
extern TypeInfo DAT_145c0bf10;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysSubTexModifier type by name.  src: STRING "BSPSysSubTexModifier"
void FUN_142af59a0()
{
    FUN_141ba6400(&DAT_14609bf08, "BSPSysSubTexModifier", &DAT_145c0bf10);
}
}   // namespace f4m_142af59a0

// @f4 0x142af59c0
namespace f4m_142af59c0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_14609bf18;
extern TypeInfo DAT_145c0bf10;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysScaleModifier type by name.  src: STRING "BSPSysScaleModifier"
void FUN_142af59c0()
{
    FUN_141ba6400(&DAT_14609bf18, "BSPSysScaleModifier", &DAT_145c0bf10);
}
}   // namespace f4m_142af59c0

// @f4 0x142af59e0
namespace f4m_142af59e0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_14609bf28;
extern TypeInfo DAT_145c08fe8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLagBoneController type by name.  src: STRING "BSLagBoneController"
void FUN_142af59e0()
{
    FUN_141ba6400(&DAT_14609bf28, "BSLagBoneController", &DAT_145c08fe8);
}
}   // namespace f4m_142af59e0

// @f4 0x142af5a00
namespace f4m_142af5a00 {
class BSFixedString;

extern BSFixedString DAT_14609bf48;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bfec50();

// src: The initializer's string literal supplies the name.
void InitializeBSNUScaleFixedString()
{
    FUN_141b41d40(&DAT_14609bf48, "BSNUScale");
    FUN_142936bcc(FUN_142bfec50);
}
}   // namespace f4m_142af5a00

// @f4 0x142af5a30
namespace f4m_142af5a30 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_14609bf38;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSNonUniformScaleExtraData type by name.  src: STRING "BSNonUniformScaleExtraData"
void FUN_142af5a30()
{
    FUN_141ba6400(&DAT_14609bf38, "BSNonUniformScaleExtraData", &DAT_145c08e90);
}
}   // namespace f4m_142af5a30

// @f4 0x142af5a50
namespace f4m_142af5a50 {
void FUN_142bfec60();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142af5a50()
{
    FUN_142936bcc(FUN_142bfec60);
}
}   // namespace f4m_142af5a50

// @f4 0x142af5a60
namespace f4m_142af5a60 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_14609bf50;
extern TypeInfo DAT_145c0a160;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSCombinedTriShape type by name.  src: STRING "BSCombinedTriShape"
void FUN_142af5a60()
{
    FUN_141ba6400(&DAT_14609bf50, "BSCombinedTriShape", &DAT_145c0a160);
}
}   // namespace f4m_142af5a60

// @f4 0x142af5a80
namespace f4m_142af5a80 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_14609bf60;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSDistantObjectInstanceDataBlock type by name.  src: STRING "BSDistantObjectInstanceDataBlock"
void FUN_142af5a80()
{
    FUN_141ba6400(&DAT_14609bf60, "BSDistantObjectInstanceDataBlock", &DAT_145c08e80);
}
}   // namespace f4m_142af5a80

// @f4 0x142af5aa0
namespace f4m_142af5aa0 {
extern float DAT_14384f60c;
extern float DAT_14609bf74;

void FUN_142af5aa0()
{
    DAT_14609bf74 = DAT_14384f60c;
}
}   // namespace f4m_142af5aa0

// @f4 0x142af5ac0
namespace f4m_142af5ac0 {
extern float DAT_14609bf70;
extern float DAT_14609bf74;

void FUN_142af5ac0()
{
    DAT_14609bf70 = DAT_14609bf74 * 3.6e+02f;
}
}   // namespace f4m_142af5ac0

// @f4 0x142af5ae0
namespace f4m_142af5ae0 {
extern float DAT_14609bf74;
extern float DAT_14609bf78;

void FUN_142af5ae0()
{
    DAT_14609bf78 = DAT_14609bf74 * 9e+01f;
}
}   // namespace f4m_142af5ae0

// @f4 0x142af5b00
namespace f4m_142af5b00 {
void FUN_142bfec70();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142af5b00()
{
    FUN_142936bcc(FUN_142bfec70);
}
}   // namespace f4m_142af5b00

// @f4 0x142af5b10
namespace f4m_142af5b10 {
extern "C" void* FUN_142936d38(void* dest, int value, size_t count);
extern "C" uint8_t DAT_1461dff00;
extern "C" uint32_t DAT_1461e0700;
extern "C" uint32_t DAT_1461e0800;
extern "C" uint32_t DAT_1461e0780;
extern "C" uint32_t DAT_1461e0880;

extern "C" void FUN_142af5b10()
{
    FUN_142936d38(&DAT_1461dff00, 0, 0x800);
    DAT_1461e0700 = 0;
    DAT_1461e0800 = 0;
    DAT_1461e0780 = 0;
    DAT_1461e0880 = 0;
}
}   // namespace f4m_142af5b10

// @f4 0x142af5b50
namespace f4m_142af5b50 {
extern unsigned char DAT_1461df980[];
void FUN_141d1c9d0(void*);

void FUN_142af5b50()
{
    FUN_141d1c9d0(DAT_1461df980);
}
}   // namespace f4m_142af5b50

// @f4 0x142af5b60
namespace f4m_142af5b60 {
extern unsigned char DAT_1461df300[];
void FUN_141d1cd70(void*);

void FUN_142af5b60()
{
    FUN_141d1cd70(DAT_1461df300);
}
}   // namespace f4m_142af5b60

// @f4 0x142af5b70
namespace f4m_142af5b70 {
extern unsigned char DAT_1461ddd00[];
void FUN_141d1cba0(void*);

void FUN_142af5b70()
{
    FUN_141d1cba0(DAT_1461ddd00);
}
}   // namespace f4m_142af5b70

// @f4 0x142af5bd0
namespace f4m_142af5bd0 {
extern unsigned char DAT_1461e2ed0[];
extern unsigned char DAT_142bfec80[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void FUN_142936bcc(void (*)());

void FUN_142af5bd0()
{
    InitializeCriticalSection(&DAT_1461e2ed0);
    FUN_142936bcc((void (*)())&DAT_142bfec80);
}
}   // namespace f4m_142af5bd0

// @f4 0x142af5c00
namespace f4m_142af5c00 {
struct FUN_142af5c00_Entry
{
    void*    value; // 0x00
    uint32_t count; // 0x08
    uint32_t unk0c;
};

extern FUN_142af5c00_Entry DAT_1461e3090[256];

// Static initialiser: empty entries with count 1.
void FUN_142af5c00()
{
    FUN_142af5c00_Entry* entry = DAT_1461e3090;
    for (int32_t i = 0xff; i >= 0; --i)
    {
        entry->value = NULL;
        entry->count = 1;
        ++entry;
    }
}
}   // namespace f4m_142af5c00

// @f4 0x142af5c30
namespace f4m_142af5c30 {
extern char DAT_1461e4100[0x1000];
extern uint32_t DAT_1461e5100;
extern uint32_t DAT_1461e5180;
extern uint32_t DAT_1461e5200;
extern uint32_t DAT_1461e5280;

// Clears the 4 KB block at 0x1461e4100 and the four counters after it.
void FUN_142af5c30()
{
    memset(DAT_1461e4100, 0, sizeof(DAT_1461e4100));
    DAT_1461e5100 = 0;
    DAT_1461e5200 = 0;
    DAT_1461e5180 = 0;
    DAT_1461e5280 = 0;
}
}   // namespace f4m_142af5c30

// @f4 0x142af5c70
namespace f4m_142af5c70 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// Dynamic initializer of NVHBAO::bBackgroundAOEnable: files the allocation under context 99 and adds the
// setting to its INI preference collection.
// src: PDB 1.10.155 (0x142af5c70; object at 0x14384f850)

extern SettingT<INIPrefSettingCollection> DAT_14384f850;   // NVHBAO::bBackgroundAOEnable

void FUN_142bfec90();   // the setting's dynamic atexit destructor

// The constructor body the game wrote for every setting.
class SettingInitializer : public SettingT<INIPrefSettingCollection>
{
public:
    static void AddToCollection(SettingT<INIPrefSettingCollection>* setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

// The engine files a setting's allocation under memory context 99 for the duration of the call.
struct MemoryContextScope
{
    uint32_t previousContext;
    MemoryContextScope() : previousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = 99; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previousContext; }
};

void FUN_142af5c70()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            MemoryContextScope scope;
            SettingInitializer::AddToCollection(&DAT_14384f850);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_14384f850).SettingInit::SettingInit();
    atexit(FUN_142bfec90);
}
}   // namespace f4m_142af5c70

// @f4 0x142af5ce0
namespace f4m_142af5ce0 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name FUN_142af5ce0 (dynamic initializer for 'bBlurEnable', PC_PDB_2019 0x142af5ce0)

extern SettingT<INIPrefSettingCollection> DAT_14384f718;
extern void FUN_142bfece0();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope() { DAT_146a8c9c0 = previous; }
};

int FUN_142af5ce0()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&DAT_14384f718);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_14384f718).SettingInit::SettingInit();
    return atexit(FUN_142bfece0);
}
}   // namespace f4m_142af5ce0

// @f4 0x142af5d50
namespace f4m_142af5d50 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name FUN_142af5d50 (dynamic initializer for 'bBlurSharpnessProfileEnable', PC_PDB_2019 0x142af5d50)

extern SettingT<INIPrefSettingCollection> DAT_14384f760;
extern void FUN_142bfed30();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope() { DAT_146a8c9c0 = previous; }
};

int FUN_142af5d50()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&DAT_14384f760);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_14384f760).SettingInit::SettingInit();
    return atexit(FUN_142bfed30);
}
}   // namespace f4m_142af5d50

// @f4 0x142af5dc0
namespace f4m_142af5dc0 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name FUN_142af5dc0 (dynamic initializer for 'bDepthThresholdEnable', PC_PDB_2019 0x142af5dc0)

extern SettingT<INIPrefSettingCollection> DAT_14384f808;
extern void FUN_142bfed80();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope() { DAT_146a8c9c0 = previous; }
};

int FUN_142af5dc0()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&DAT_14384f808);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_14384f808).SettingInit::SettingInit();
    return atexit(FUN_142bfed80);
}
}   // namespace f4m_142af5dc0

// @f4 0x142af5e30
namespace f4m_142af5e30 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name FUN_142af5e30 (dynamic initializer for 'bEnable', PC_PDB_2019 0x142af5e30)

extern SettingT<INIPrefSettingCollection> DAT_14384f648;
extern void FUN_142bfedd0();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope() { DAT_146a8c9c0 = previous; }
};

int FUN_142af5e30()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&DAT_14384f648);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_14384f648).SettingInit::SettingInit();
    return atexit(FUN_142bfedd0);
}
}   // namespace f4m_142af5e30

// @f4 0x142af5ea0
namespace f4m_142af5ea0 {
// src: placeholder name FUN_142af5ea0 (dynamic initializer for 'bShaderCache', PC_PDB_2019 0x142af5ea0)

extern SettingT<INISettingCollection> DAT_14384f888;
extern void FUN_142bfee20();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope() { DAT_146a8c9c0 = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&DAT_14384f888);
    }
};

int FUN_142af5ea0()
{
    reinterpret_cast<SettingInit &>(DAT_14384f888).SettingInit::SettingInit();
    return atexit(FUN_142bfee20);
}
}   // namespace f4m_142af5ea0

// @f4 0x142af5f10
namespace f4m_142af5f10 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name FUN_142af5f10 (dynamic initializer for 'eBlurRadius', PC_PDB_2019 0x142af5f10)

extern SettingT<INIPrefSettingCollection> DAT_14384f730;
extern void FUN_142bfee70();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope() { DAT_146a8c9c0 = previous; }
};

int FUN_142af5f10()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&DAT_14384f730);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_14384f730).SettingInit::SettingInit();
    return atexit(FUN_142bfee70);
}
}   // namespace f4m_142af5f10

// @f4 0x142af5f80
namespace f4m_142af5f80 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name FUN_142af5f80 (dynamic initializer for 'eDepthClampMode', PC_PDB_2019 0x142af5f80)

extern SettingT<INIPrefSettingCollection> DAT_14384f7f0;
extern void FUN_142bfeec0();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope() { DAT_146a8c9c0 = previous; }
};

int FUN_142af5f80()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&DAT_14384f7f0);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_14384f7f0).SettingInit::SettingInit();
    return atexit(FUN_142bfeec0);
}
}   // namespace f4m_142af5f80
