// src/f4staging/f4blk_142af0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x142af2040
namespace f4m_142af2040 {
extern uint32_t DAT_145c0bc5c;
uint32_t FUN_141c4d4d0();

void FUN_142af2040()
{
    DAT_145c0bc5c = FUN_141c4d4d0();
}
}   // namespace f4m_142af2040

// @f4 0x142af2060
namespace f4m_142af2060 {
extern uint32_t DAT_145c0bc6c;
uint32_t FUN_141c4e350();

void FUN_142af2060()
{
    DAT_145c0bc6c = FUN_141c4e350();
}
}   // namespace f4m_142af2060

// @f4 0x142af2080
namespace f4m_142af2080 {
extern uint32_t DAT_145c0bc74;
uint32_t FUN_141c4ea20();

void FUN_142af2080()
{
    DAT_145c0bc74 = FUN_141c4ea20();
}
}   // namespace f4m_142af2080

// @f4 0x142af20a0
namespace f4m_142af20a0 {
extern uint32_t DAT_145c0bc7c;
uint32_t FUN_141c4eff0();

void FUN_142af20a0()
{
    DAT_145c0bc7c = FUN_141c4eff0();
}
}   // namespace f4m_142af20a0

// @f4 0x142af2110
namespace f4m_142af2110 {
extern uint32_t DAT_145c0bc84;
uint32_t FUN_141c4f770();

void FUN_142af2110()
{
    DAT_145c0bc84 = FUN_141c4f770();
}
}   // namespace f4m_142af2110

// @f4 0x142af2130
namespace f4m_142af2130 {
extern uint32_t DAT_145c0bc94;
uint32_t FUN_141c4fef0();

void FUN_142af2130()
{
    DAT_145c0bc94 = FUN_141c4fef0();
}
}   // namespace f4m_142af2130

// @f4 0x142af2150
namespace f4m_142af2150 {
extern uint32_t DAT_145c0bc9c;
uint32_t FUN_141c50570();

void FUN_142af2150()
{
    DAT_145c0bc9c = FUN_141c50570();
}
}   // namespace f4m_142af2150

// @f4 0x142af2170
namespace f4m_142af2170 {
extern uint32_t DAT_145c0bca4;
uint32_t FUN_141c50c80();

void FUN_142af2170()
{
    DAT_145c0bca4 = FUN_141c50c80();
}
}   // namespace f4m_142af2170

// @f4 0x142af2190
namespace f4m_142af2190 {
extern uint32_t DAT_145c0bcac;
uint32_t FUN_141c512f0();

void FUN_142af2190()
{
    DAT_145c0bcac = FUN_141c512f0();
}
}   // namespace f4m_142af2190

// @f4 0x142af2200
namespace f4m_142af2200 {
extern uint32_t DAT_145c0bcb4;
uint32_t FUN_141c51a50();

void FUN_142af2200()
{
    DAT_145c0bcb4 = FUN_141c51a50();
}
}   // namespace f4m_142af2200

// @f4 0x142af2220
namespace f4m_142af2220 {
extern uint32_t DAT_145c0bcc4;
uint32_t FUN_141c52200();

void FUN_142af2220()
{
    DAT_145c0bcc4 = FUN_141c52200();
}
}   // namespace f4m_142af2220

// @f4 0x142af2240
namespace f4m_142af2240 {
// Static initializer: caches the result of FUN_141c52d50 in DAT_145c0bccc.

uint32_t FUN_141c52d50();

extern uint32_t DAT_145c0bccc;

void FUN_142af2240()
{
	DAT_145c0bccc = FUN_141c52d50();
}
}   // namespace f4m_142af2240

// @f4 0x142af22b0
namespace f4m_142af22b0 {
extern uint32_t DAT_145c0bcd4;
uint32_t FUN_141c53fc0();

void FUN_142af22b0()
{
    DAT_145c0bcd4 = FUN_141c53fc0();
}
}   // namespace f4m_142af22b0

// @f4 0x142af22d0
namespace f4m_142af22d0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bce8;
extern TypeInfo DAT_145c0a8b0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiExtraDataController type by name.  src: STRING "NiExtraDataController"
void FUN_142af22d0()
{
    FUN_141ba6400(&DAT_145c0bce8, "NiExtraDataController", &DAT_145c0a8b0);
}
}   // namespace f4m_142af22d0

// @f4 0x142af22f0
namespace f4m_142af22f0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bcf8;
extern TypeInfo DAT_145c0a8b0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBoolInterpController type by name.  src: STRING "NiBoolInterpController"
void FUN_142af22f0()
{
    FUN_141ba6400(&DAT_145c0bcf8, "NiBoolInterpController", &DAT_145c0a8b0);
}
}   // namespace f4m_142af22f0

// @f4 0x142af2310
namespace f4m_142af2310 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bd08;
extern TypeInfo DAT_145c0aa38;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineInterpolator type by name.  src: STRING "NiBSplineInterpolator"
void FUN_142af2310()
{
    FUN_141ba6400(&DAT_145c0bd08, "NiBSplineInterpolator", &DAT_145c0aa38);
}
}   // namespace f4m_142af2310

// @f4 0x142af2330
namespace f4m_142af2330 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bd18;
extern TypeInfo DAT_145c0a8b0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPoint3InterpController type by name.  src: STRING "NiPoint3InterpController"
void FUN_142af2330()
{
    FUN_141ba6400(&DAT_145c0bd18, "NiPoint3InterpController", &DAT_145c0a8b0);
}
}   // namespace f4m_142af2330

// @f4 0x142af2350
namespace f4m_142af2350 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bd28;
extern TypeInfo DAT_145c0a8b0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatInterpController type by name.  src: STRING "NiFloatInterpController"
void FUN_142af2350()
{
    FUN_141ba6400(&DAT_145c0bd28, "NiFloatInterpController", &DAT_145c0a8b0);
}
}   // namespace f4m_142af2350

// @f4 0x142af2370
namespace f4m_142af2370 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bd38;
extern TypeInfo DAT_145c08fe8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatController type by name.  src: STRING "NiFloatController"
void FUN_142af2370()
{
    FUN_141ba6400(&DAT_145c0bd38, "NiFloatController", &DAT_145c08fe8);
}
}   // namespace f4m_142af2370

// @f4 0x142af2390
namespace f4m_142af2390 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bd50;
extern TypeInfo DAT_145c0a180;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiParticleSystem type by name.  src: STRING "NiParticleSystem"
void FUN_142af2390()
{
    FUN_141ba6400(&DAT_145c0bd50, "NiParticleSystem", &DAT_145c0a180);
}
}   // namespace f4m_142af2390

// @f4 0x142af2400
namespace f4m_142af2400 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bd68;
extern TypeInfo DAT_145c0be60;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysMeshEmitter type by name.  src: STRING "NiPSysMeshEmitter"
void FUN_142af2400()
{
    FUN_141ba6400(&DAT_145c0bd68, "NiPSysMeshEmitter", &DAT_145c0be60);
}
}   // namespace f4m_142af2400

// @f4 0x142af2470
namespace f4m_142af2470 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bda0;
extern TypeInfo DAT_145c0bf10;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysInheritVelocityModifier type by name.  src: STRING "BSPSysInheritVelocityModifier"
void FUN_142af2470()
{
    FUN_141ba6400(&DAT_145c0bda0, "BSPSysInheritVelocityModifier", &DAT_145c0bf10);
}
}   // namespace f4m_142af2470

// @f4 0x142af24e0
namespace f4m_142af24e0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bdb8;
extern TypeInfo DAT_145c0bef8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysEmitterCtlr type by name.  src: STRING "NiPSysEmitterCtlr"
void FUN_142af24e0()
{
    FUN_141ba6400(&DAT_145c0bdb8, "NiPSysEmitterCtlr", &DAT_145c0bef8);
}
}   // namespace f4m_142af24e0

// @f4 0x142af2550
namespace f4m_142af2550 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bdd0;
extern TypeInfo DAT_145c0bf10;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysGravityModifier type by name.  src: STRING "NiPSysGravityModifier"
void FUN_142af2550()
{
    FUN_141ba6400(&DAT_145c0bdd0, "NiPSysGravityModifier", &DAT_145c0bf10);
}
}   // namespace f4m_142af2550

// @f4 0x142af25c0
namespace f4m_142af25c0 {
class BSFixedString;

extern BSFixedString DAT_145c0bdf8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bfe280();

// src: The initializer's string literal supplies the name.
void InitializeBSPSysHavokUpdateModifierFixedString()
{
    FUN_141b41d40(&DAT_145c0bdf8, "BSPSysHavokUpdateModifier");
    FUN_142936bcc(FUN_142bfe280);
}
}   // namespace f4m_142af25c0

// @f4 0x142af25f0
namespace f4m_142af25f0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bde8;
extern TypeInfo DAT_145c0bf28;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysHavokUpdateModifier type by name.  src: STRING "BSPSysHavokUpdateModifier"
void FUN_142af25f0()
{
    FUN_141ba6400(&DAT_145c0bde8, "BSPSysHavokUpdateModifier", &DAT_145c0bf28);
}
}   // namespace f4m_142af25f0

// @f4 0x142af2660
namespace f4m_142af2660 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0be08;
extern TypeInfo DAT_145c0bd50;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiMeshParticleSystem type by name.  src: STRING "NiMeshParticleSystem"
void FUN_142af2660()
{
    FUN_141ba6400(&DAT_145c0be08, "NiMeshParticleSystem", &DAT_145c0bd50);
}
}   // namespace f4m_142af2660

// @f4 0x142af2720
namespace f4m_142af2720 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0be30;
extern TypeInfo DAT_145c0c388;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysCylinderEmitter type by name.  src: STRING "NiPSysCylinderEmitter"
void FUN_142af2720()
{
    FUN_141ba6400(&DAT_145c0be30, "NiPSysCylinderEmitter", &DAT_145c0c388);
}
}   // namespace f4m_142af2720

// @f4 0x142af2790
namespace f4m_142af2790 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0be48;
extern TypeInfo DAT_145c0bd50;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSStripParticleSystem type by name.  src: STRING "BSStripParticleSystem"
void FUN_142af2790()
{
    FUN_141ba6400(&DAT_145c0be48, "BSStripParticleSystem", &DAT_145c0bd50);
}
}   // namespace f4m_142af2790

// @f4 0x142af2800
namespace f4m_142af2800 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0be60;
extern TypeInfo DAT_145c0bf10;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysEmitter type by name.  src: STRING "NiPSysEmitter"
void FUN_142af2800()
{
    FUN_141ba6400(&DAT_145c0be60, "NiPSysEmitter", &DAT_145c0bf10);
}
}   // namespace f4m_142af2800

// @f4 0x142af2870
namespace f4m_142af2870 {
void DAT_142bfe290();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142af2870()
{
    return FUN_142936bcc(DAT_142bfe290);
}
}   // namespace f4m_142af2870

// @f4 0x142af2880
namespace f4m_142af2880 {
void DAT_142bfe2a0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142af2880()
{
    return FUN_142936bcc(DAT_142bfe2a0);
}
}   // namespace f4m_142af2880

// @f4 0x142af2890
namespace f4m_142af2890 {
void DAT_142bfe2b0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142af2890()
{
    return FUN_142936bcc(DAT_142bfe2b0);
}
}   // namespace f4m_142af2890

// @f4 0x142af28a0
namespace f4m_142af28a0 {
namespace std
{
    class locale
    {
    public:
        class id
        {
        public:
            __declspec(dllimport) id(unsigned long long) throw();
            unsigned long long _Id;
        };
    };
}

extern std::locale::id DAT_145a73890;
extern std::locale::id DAT_145a73898;

// src: unknown
void FUN_142af28a0()
{
    new (&DAT_145a73890) std::locale::id(0);
}

void FUN_142af28b0()
{
    new (&DAT_145a73898) std::locale::id(0);
}
}   // namespace f4m_142af28a0

// @f4 0x142af28c0
namespace f4m_142af28c0 {
extern float DAT_145c0bed4;
extern float DAT_145c0bea0;

// Derives one global setting from another at startup.
void FUN_142af28c0()
{
    DAT_145c0bea0 = DAT_145c0bed4 * 10.0f;
}
}   // namespace f4m_142af28c0

// @f4 0x142af28e0
namespace f4m_142af28e0 {
extern float DAT_145c0bed4;
extern float DAT_145c0be84;

// Derives one global setting from another at startup.
void FUN_142af28e0()
{
    DAT_145c0be84 = DAT_145c0bed4 * 120.0f;
}
}   // namespace f4m_142af28e0

// @f4 0x142af2900
namespace f4m_142af2900 {
extern float DAT_145c0bed4;
extern float DAT_145c0beb0;

// Derives one global setting from another at startup.
void FUN_142af2900()
{
    DAT_145c0beb0 = DAT_145c0bed4 * 135.0f;
}
}   // namespace f4m_142af2900

// @f4 0x142af2920
namespace f4m_142af2920 {
extern float DAT_145c0bed4;
extern float DAT_145c0beb4;

// Derives one global setting from another at startup.
void FUN_142af2920()
{
    DAT_145c0beb4 = DAT_145c0bed4 * 150.0f;
}
}   // namespace f4m_142af2920

// @f4 0x142af2940
namespace f4m_142af2940 {
extern float DAT_145c0bed4;
extern float DAT_145c0be90;

// Derives one global setting from another at startup.
void FUN_142af2940()
{
    DAT_145c0be90 = DAT_145c0bed4 * 15.0f;
}
}   // namespace f4m_142af2940

// @f4 0x142af2960
namespace f4m_142af2960 {
extern float DAT_145c0bed4;
extern float DAT_145c0be94;

// Derives one global setting from another at startup.
void FUN_142af2960()
{
    DAT_145c0be94 = DAT_145c0bed4 * 180.0f;
}
}   // namespace f4m_142af2960

// @f4 0x142af2980
namespace f4m_142af2980 {
extern float DAT_14384bdb4;
extern float DAT_145c0bed4;

void FUN_142af2980()
{
    DAT_145c0bed4 = DAT_14384bdb4;
}
}   // namespace f4m_142af2980

// @f4 0x142af29a0
namespace f4m_142af29a0 {
extern float DAT_145c0bed4;
extern float DAT_145c0be98;

// Derives one global setting from another at startup.
void FUN_142af29a0()
{
    DAT_145c0be98 = DAT_145c0bed4 * 270.0f;
}
}   // namespace f4m_142af29a0

// @f4 0x142af29c0
namespace f4m_142af29c0 {
extern float DAT_145c0bed4;
extern float DAT_145c0be7c;

// Derives one global setting from another at startup.
void FUN_142af29c0()
{
    DAT_145c0be7c = DAT_145c0bed4 * 30.0f;
}
}   // namespace f4m_142af29c0

// @f4 0x142af29e0
namespace f4m_142af29e0 {
extern float DAT_145c0bed4;
extern float DAT_145c0bea8;

// Derives one global setting from another at startup.
void FUN_142af29e0()
{
    DAT_145c0bea8 = DAT_145c0bed4 * 360.0f;
}
}   // namespace f4m_142af29e0

// @f4 0x142af2a00
namespace f4m_142af2a00 {
extern float DAT_145c0bed4;  // src: PDB 1.10.155 (DEG_1)
extern float DAT_145c0be88;  // src: PDB 1.10.155 (DEG_45)

// dynamic initializer for 'DEG_45'  // src: PDB 1.10.155
void FUN_142af2a00() {
    DAT_145c0be88 = DAT_145c0bed4 * 45.0f;
}
}   // namespace f4m_142af2a00

// @f4 0x142af2a20
namespace f4m_142af2a20 {
extern float DAT_145c0bed4;
extern float DAT_145c0be80;

// Derives one global setting from another at startup.
void FUN_142af2a20()
{
    DAT_145c0be80 = DAT_145c0bed4 * 5.0f;
}
}   // namespace f4m_142af2a20

// @f4 0x142af2a40
namespace f4m_142af2a40 {
extern float DAT_145c0be8c;
extern float DAT_145c0bed4;

void FUN_142af2a40()
{
    DAT_145c0be8c = DAT_145c0bed4 * 6e+01f;
}
}   // namespace f4m_142af2a40

// @f4 0x142af2a60
namespace f4m_142af2a60 {
extern float DAT_145c0beac;
extern float DAT_145c0bed4;

void FUN_142af2a60()
{
    DAT_145c0beac = DAT_145c0bed4 * 75.0f;
}
}   // namespace f4m_142af2a60

// @f4 0x142af2a80
namespace f4m_142af2a80 {
extern float DAT_145c0bea4;
extern float DAT_145c0bed4;

void FUN_142af2a80()
{
    DAT_145c0bea4 = DAT_145c0bed4 * 9e+01f;
}
}   // namespace f4m_142af2a80

// @f4 0x142af2aa0
namespace f4m_142af2aa0 {
extern unsigned char DAT_145c0be9c[];
void FUN_141c61a50(void*);

void FUN_142af2aa0()
{
    FUN_141c61a50(DAT_145c0be9c);
}
}   // namespace f4m_142af2aa0

// @f4 0x142af2ab0
namespace f4m_142af2ab0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bee0;
extern TypeInfo DAT_145c0a510;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysData type by name.  src: STRING "NiPSysData"
void FUN_142af2ab0()
{
    FUN_141ba6400(&DAT_145c0bee0, "NiPSysData", &DAT_145c0a510);
}
}   // namespace f4m_142af2ab0

// @f4 0x142af2b20
namespace f4m_142af2b20 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bef8;
extern TypeInfo DAT_145c0a8b0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysModifierCtlr type by name.  src: STRING "NiPSysModifierCtlr"
void FUN_142af2b20()
{
    FUN_141ba6400(&DAT_145c0bef8, "NiPSysModifierCtlr", &DAT_145c0a8b0);
}
}   // namespace f4m_142af2b20

// @f4 0x142af2b90
namespace f4m_142af2b90 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bf10;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysModifier type by name.  src: STRING "NiPSysModifier"
void FUN_142af2b90()
{
    FUN_141ba6400(&DAT_145c0bf10, "NiPSysModifier", &DAT_145c08e80);
}
}   // namespace f4m_142af2b90

// @f4 0x142af2c00
namespace f4m_142af2c00 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bf28;
extern TypeInfo DAT_145c0bf10;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysMeshUpdateModifier type by name.  src: STRING "NiPSysMeshUpdateModifier"
void FUN_142af2c00()
{
    FUN_141ba6400(&DAT_145c0bf28, "NiPSysMeshUpdateModifier", &DAT_145c0bf10);
}
}   // namespace f4m_142af2c00

// @f4 0x142af2c70
namespace f4m_142af2c70 {
extern "C" {
void FUN_141ba6400(void* a, const char* name, void* c);
extern uint8_t DAT_145c0bf40;
extern uint8_t DAT_145c0bee0;
}

// FUN_142af2c70: register the NiMeshPSysData type.
void FUN_142af2c70()
{
    FUN_141ba6400(&DAT_145c0bf40, "NiMeshPSysData", &DAT_145c0bee0);
}
}   // namespace f4m_142af2c70

// @f4 0x142af2ce0
namespace f4m_142af2ce0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bf58;
extern TypeInfo DAT_145c08fe8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysUpdateCtlr type by name.  src: STRING "NiPSysUpdateCtlr"
void FUN_142af2ce0()
{
    FUN_141ba6400(&DAT_145c0bf58, "NiPSysUpdateCtlr", &DAT_145c08fe8);
}
}   // namespace f4m_142af2ce0

// @f4 0x142af2d50
namespace f4m_142af2d50 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bf70;
extern TypeInfo DAT_145c0c3a0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysAirFieldAirFrictionCtlr type by name.  src: STRING "NiPSysAirFieldAirFrictionCtlr"
void FUN_142af2d50()
{
    FUN_141ba6400(&DAT_145c0bf70, "NiPSysAirFieldAirFrictionCtlr", &DAT_145c0c3a0);
}
}   // namespace f4m_142af2d50

// @f4 0x142af2dc0
namespace f4m_142af2dc0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bf88;
extern TypeInfo DAT_145c0c3a0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysAirFieldInheritVelocityCtlr type by name.  src: STRING "NiPSysAirFieldInheritVelocityCtlr"
void FUN_142af2dc0()
{
    FUN_141ba6400(&DAT_145c0bf88, "NiPSysAirFieldInheritVelocityCtlr", &DAT_145c0c3a0);
}
}   // namespace f4m_142af2dc0

// @f4 0x142af2e30
namespace f4m_142af2e30 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bfa0;
extern TypeInfo DAT_145c0c3b8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysAirFieldModifier type by name.  src: STRING "NiPSysAirFieldModifier"
void FUN_142af2e30()
{
    FUN_141ba6400(&DAT_145c0bfa0, "NiPSysAirFieldModifier", &DAT_145c0c3b8);
}
}   // namespace f4m_142af2e30

// @f4 0x142af2ea0
namespace f4m_142af2ea0 {
// Runtime class information of the Ni object system (NiRTTI): name and parent.
struct NiRTTI
{
    const char* name;
    const NiRTTI* baseRTTI;
};

extern NiRTTI DAT_145c0bfb8;
extern NiRTTI DAT_145c0c3a0;

void FUN_141ba6400(NiRTTI* rtti, const char* name, const NiRTTI* baseRTTI);

// Dynamic initializer: the class information of NiPSysAirFieldSpreadCtlr.
void FUN_142af2ea0()
{
    FUN_141ba6400(&DAT_145c0bfb8, "NiPSysAirFieldSpreadCtlr", &DAT_145c0c3a0);
}
}   // namespace f4m_142af2ea0

// @f4 0x142af2f10
namespace f4m_142af2f10 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bfd0;
extern TypeInfo DAT_145c0bf10;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysAgeDeathModifier type by name.  src: STRING "NiPSysAgeDeathModifier"
void FUN_142af2f10()
{
    FUN_141ba6400(&DAT_145c0bfd0, "NiPSysAgeDeathModifier", &DAT_145c0bf10);
}
}   // namespace f4m_142af2f10

// @f4 0x142af2f80
namespace f4m_142af2f80 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bfe8;
extern TypeInfo DAT_145c0bf10;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysBombModifier type by name.  src: STRING "NiPSysBombModifier"
void FUN_142af2f80()
{
    FUN_141ba6400(&DAT_145c0bfe8, "NiPSysBombModifier", &DAT_145c0bf10);
}
}   // namespace f4m_142af2f80

// @f4 0x142af2ff0
namespace f4m_142af2ff0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0c000;
extern TypeInfo DAT_145c0bf10;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysBoundUpdateModifier type by name.  src: STRING "NiPSysBoundUpdateModifier"
void FUN_142af2ff0()
{
    FUN_141ba6400(&DAT_145c0c000, "NiPSysBoundUpdateModifier", &DAT_145c0bf10);
}
}   // namespace f4m_142af2ff0
