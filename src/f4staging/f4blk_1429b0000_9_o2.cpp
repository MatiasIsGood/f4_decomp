// src/f4staging/f4blk_1429b0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1429b92a0
namespace f4m_1429b92a0 {
extern uint8_t DAT_142b5e8c0;
void* FUN_142936bcc(void*);

void* FUN_1429b92a0(void) {
    return FUN_142936bcc(&DAT_142b5e8c0);
}
}   // namespace f4m_1429b92a0

// @f4 0x1429b92b0
namespace f4m_1429b92b0 {
extern uint8_t DAT_142b5e8e0;
void* FUN_142936bcc(void*);

void* FUN_1429b92b0(void) {
    return FUN_142936bcc(&DAT_142b5e8e0);
}
}   // namespace f4m_1429b92b0

// @f4 0x1429b92c0
namespace f4m_1429b92c0 {
class BSFixedString;

extern BSFixedString DAT_1458df538;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5e900();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b92c0()
{
    FUN_141b41d40(&DAT_1458df538, "Severed Limbs");
    FUN_142936bcc(FUN_142b5e900);
}
}   // namespace f4m_1429b92c0

// @f4 0x1429b9400
namespace f4m_1429b9400 {
extern unsigned char DAT_1458e09b0[];
extern unsigned char DAT_1458e09c0[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b5e9f0();

void FUN_1429b9400()
{
    FUN_141b10fd0(DAT_1458e09b0);
    FUN_141b10d00(DAT_1458e09c0);
    FUN_142936bcc(FUN_142b5e9f0);
}
}   // namespace f4m_1429b9400

// @f4 0x1429b9430
namespace f4m_1429b9430 {
extern uint8_t DAT_142b5ea50;
void* FUN_142936bcc(void*);

void* FUN_1429b9430(void) {
    return FUN_142936bcc(&DAT_142b5ea50);
}
}   // namespace f4m_1429b9430

// @f4 0x1429b9440
namespace f4m_1429b9440 {
extern unsigned char DAT_1458df7e0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5ea60();

void FUN_1429b9440()
{
    FUN_1402d1b70(DAT_1458df7e0, "CanBePowered", 4, "Keyword to signify an object should receive power on/off events.");
    FUN_142936bcc(FUN_142b5ea60);
}
}   // namespace f4m_1429b9440

// @f4 0x1429b9480
namespace f4m_1429b9480 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_1458df818[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5ea70();

void FUN_1429b9480()
{
    FUN_1402d1b70(DAT_1458df818, "CanBePoweredAV", 0x62, "Actor Value to signify an object should receive power on/off events if nonzero.");
    FUN_142936bcc(FUN_142b5ea70);
}
}   // namespace f4m_1429b9480

// @f4 0x1429b94c0
namespace f4m_1429b94c0 {
extern unsigned char DAT_1458e0428[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5ea80();

void FUN_1429b94c0()
{
    FUN_1402d1b70(DAT_1458e0428, "WorkshopConnectPointArt", 0x81, "Art used to display Connect Points in Workshop.");
    FUN_142936bcc(FUN_142b5ea80);
}
}   // namespace f4m_1429b94c0

// @f4 0x1429b9500
namespace f4m_1429b9500 {
extern unsigned char DAT_1458e0988[];
extern unsigned char DAT_1458e0998[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b5ea90();

void FUN_1429b9500()
{
    FUN_141b10fd0(DAT_1458e0988);
    FUN_141b10d00(DAT_1458e0998);
    FUN_142936bcc(FUN_142b5ea90);
}
}   // namespace f4m_1429b9500

// @f4 0x1429b9530
namespace f4m_1429b9530 {
extern unsigned char DAT_1458dfe60[];
extern unsigned char DAT_1458dfe68[];
extern unsigned char DAT_1458dfe78[];
extern unsigned char DAT_1458dfe80[];
extern unsigned char DAT_1458dfe90[];
extern unsigned char DAT_1458dfe98[];
extern unsigned char DAT_1458dfea8[];
extern unsigned char DAT_1458dfec0[];
extern void* DAT_1458dfeb0;
void FUN_14005dd00(void*);
void FUN_140241160(void*);
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b5eb10();

void FUN_1429b9530()
{
    FUN_141b10fd0(DAT_1458dfe68);
    FUN_141b10d00(DAT_1458dfe78);
    FUN_141b10fd0(DAT_1458dfe80);
    FUN_141b10d00(DAT_1458dfe90);
    FUN_141b10fd0(DAT_1458dfe98);
    FUN_141b10d00(DAT_1458dfea8);
    DAT_1458dfeb0 = 0;
    FUN_14005dd00(DAT_1458dfec0);
    FUN_140241160(DAT_1458dfe60);
    FUN_142936bcc(FUN_142b5eb10);
}
}   // namespace f4m_1429b9530

// @f4 0x1429b95b0
namespace f4m_1429b95b0 {
extern float DAT_1458df640;
extern float DAT_142c494e8;
extern float DAT_1458df63c;

void FUN_1429b95b0()
{
	DAT_1458df63c = DAT_142c494e8 * DAT_1458df640;
}
}   // namespace f4m_1429b95b0

// @f4 0x1429b95d0
namespace f4m_1429b95d0 {
extern float DAT_1458df640;
extern float DAT_142c54434;
extern float DAT_1458df654;

void FUN_1429b95d0()
{
	DAT_1458df654 = DAT_142c54434 * DAT_1458df640;
}
}   // namespace f4m_1429b95d0

// @f4 0x1429b95f0
namespace f4m_1429b95f0 {
extern float DAT_1436dba8c;
extern float DAT_1458df640;

void FUN_1429b95f0()
{
    DAT_1458df640 = DAT_1436dba8c;
}
}   // namespace f4m_1429b95f0

// @f4 0x1429b9610
namespace f4m_1429b9610 {
extern float DAT_1458df640;
extern float DAT_142c66a6c;
extern float DAT_1458e09a8;

void FUN_1429b9610()
{
	DAT_1458e09a8 = DAT_142c66a6c * DAT_1458df640;
}
}   // namespace f4m_1429b9610

// @f4 0x1429b9630
namespace f4m_1429b9630 {
extern unsigned char DAT_1458e0798[];
extern unsigned char DAT_1458e07a8[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b5eb20();

void FUN_1429b9630()
{
    FUN_141b10fd0(DAT_1458e0798);
    FUN_141b10d00(DAT_1458e07a8);
    FUN_142936bcc(FUN_142b5eb20);
}
}   // namespace f4m_1429b9630

// @f4 0x1429b9660
namespace f4m_1429b9660 {
extern uint8_t DAT_1458dfe00;
void* FUN_14005dd00(void*);

void* FUN_1429b9660(void) {
    return FUN_14005dd00(&DAT_1458dfe00);
}
}   // namespace f4m_1429b9660

// @f4 0x1429b9670
namespace f4m_1429b9670 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_1458dfe20;
extern float DAT_1458dfe24;
extern float DAT_1458dfe28;

void FUN_1429b9670()
{
    DAT_1458dfe20 = DAT_145c08da0;
    DAT_1458dfe24 = DAT_145c08da4;
    DAT_1458dfe28 = DAT_145c08da8;
}
}   // namespace f4m_1429b9670

// @f4 0x1429b96b0
namespace f4m_1429b96b0 {
struct Point3
{
    float x;
    float y;
    float z;
};

extern Point3 DAT_1458dfe30;
extern const Point3 DAT_145c08da0;

// Initialises the point from its default value.
void FUN_1429b96b0()
{
    DAT_1458dfe30.x = DAT_145c08da0.x;
    DAT_1458dfe30.y = DAT_145c08da0.y;
    DAT_1458dfe30.z = DAT_145c08da0.z;
}
}   // namespace f4m_1429b96b0

// @f4 0x1429b96f0
namespace f4m_1429b96f0 {
extern unsigned char DAT_1458df630[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429b96f0()
{
	FUN_1414a5bf0(DAT_1458df630, 0);
}
}   // namespace f4m_1429b96f0

// @f4 0x1429b9700
namespace f4m_1429b9700 {
extern unsigned char DAT_1458df8f8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5eb80();

void FUN_1429b9700()
{
    FUN_1402d1b70(DAT_1458df8f8, "GeneratesPower", 4, "Keyword to signify this object generates power.");
    FUN_142936bcc(FUN_142b5eb80);
}
}   // namespace f4m_1429b9700

// @f4 0x1429b9740
namespace f4m_1429b9740 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_1458dfe50;
extern float DAT_1458dfe54;
extern float DAT_1458dfe58;

void FUN_1429b9740()
{
    DAT_1458dfe50 = DAT_145c08da0;
    DAT_1458dfe54 = DAT_145c08da4;
    DAT_1458dfe58 = DAT_145c08da8;
}
}   // namespace f4m_1429b9740

// @f4 0x1429b9780
namespace f4m_1429b9780 {
extern unsigned char DAT_1458e0118[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5eb90();

void FUN_1429b9780()
{
    FUN_1402d1b70(DAT_1458e0118, "MaterialTypeTerrain", 0x5e, "List of material types to indicate terrain.");
    FUN_142936bcc(FUN_142b5eb90);
}
}   // namespace f4m_1429b9780

// @f4 0x1429b97c0
namespace f4m_1429b97c0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern uint32_t DAT_1436dc128;
extern uint32_t DAT_1458dfdc4;

void FUN_1429b97c0()
{
    DAT_1458dfdc4 = DAT_1436dc128;
}
}   // namespace f4m_1429b97c0

// @f4 0x1429b97d0
namespace f4m_1429b97d0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern int DAT_1436dc110;
extern int DAT_1458dfe2c;

void FUN_1429b97d0()
{
    DAT_1458dfe2c = DAT_1436dc110;
}
}   // namespace f4m_1429b97d0

// @f4 0x1429b97e0
namespace f4m_1429b97e0 {
extern unsigned char DAT_1458e07b0[];
extern unsigned char DAT_1458e07c0[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b5eba0();

void FUN_1429b97e0()
{
    FUN_141b10fd0(DAT_1458e07b0);
    FUN_141b10d00(DAT_1458e07c0);
    FUN_142936bcc(FUN_142b5eba0);
}
}   // namespace f4m_1429b97e0

// @f4 0x1429b9810
namespace f4m_1429b9810 {
extern unsigned char DAT_1458e07c8[];
extern unsigned char DAT_1458e07d8[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b5ec00();

void FUN_1429b9810()
{
    FUN_141b10fd0(DAT_1458e07c8);
    FUN_141b10d00(DAT_1458e07d8);
    FUN_142936bcc(FUN_142b5ec00);
}
}   // namespace f4m_1429b9810

// @f4 0x1429b9840
namespace f4m_1429b9840 {
extern unsigned char DAT_1458dfd70[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5ec60();

void FUN_1429b9840()
{
    FUN_1402d1b70(DAT_1458dfd70, "WorkshopItemMustSnapAV_DO", 0x62, "Workshop items with this actor value nonzero cannot be placed in the world unless they are validly snapped.");
    FUN_142936bcc(FUN_142b5ec60);
}
}   // namespace f4m_1429b9840

// @f4 0x1429b9880
namespace f4m_1429b9880 {
extern unsigned char DAT_1458dfd00[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5ec70();

void FUN_1429b9880()
{
    FUN_1402d1b70(DAT_1458dfd00, "WorkshopItemMustSnap_DO", 4, "Workshop items with this keyword cannot be placed in the world unless they are validly snapped.");
    FUN_142936bcc(FUN_142b5ec70);
}
}   // namespace f4m_1429b9880

// @f4 0x1429b98c0
namespace f4m_1429b98c0 {
extern unsigned char DAT_1458e03b8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5ec80();

void FUN_1429b98c0()
{
    FUN_1402d1b70(DAT_1458e03b8, "ObjectTypeWaterKeyword_DO", 4, "Keyword used to designate an object type of Water.");
    FUN_142936bcc(FUN_142b5ec80);
}
}   // namespace f4m_1429b98c0

// @f4 0x1429b9900
namespace f4m_1429b9900 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_1458dfe40;
extern float DAT_1458dfe44;
extern float DAT_1458dfe48;

void FUN_1429b9900()
{
    DAT_1458dfe40 = DAT_145c08da0;
    DAT_1458dfe44 = DAT_145c08da4;
    DAT_1458dfe48 = DAT_145c08da8;
}
}   // namespace f4m_1429b9900

// @f4 0x1429b9940
namespace f4m_1429b9940 {
extern unsigned char DAT_1458df8c0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5ec90();

void FUN_1429b9940()
{
    FUN_1402d1b70(DAT_1458df8c0, "PowerConnection", 4, "Keyword to signify a wire from the workshop can be connect to the item.");
    FUN_142936bcc(FUN_142b5ec90);
}
}   // namespace f4m_1429b9940

// @f4 0x1429b9980
namespace f4m_1429b9980 {
extern unsigned char DAT_1458df9a8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5eca0();

void FUN_1429b9980()
{
    FUN_1402d1b70(DAT_1458df9a8, "PowerLineCableStartSound", 0x84, "Default sound played when a power line is started");
    FUN_142936bcc(FUN_142b5eca0);
}
}   // namespace f4m_1429b9980

// @f4 0x1429b99c0
namespace f4m_1429b99c0 {
extern unsigned char DAT_1458df9e0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5ecb0();

void FUN_1429b99c0()
{
    FUN_1402d1b70(DAT_1458df9e0, "PowerLineCableStopSound", 0x84, "Default sound played when a power line is connected");
    FUN_142936bcc(FUN_142b5ecb0);
}
}   // namespace f4m_1429b99c0

// @f4 0x1429b9a00
namespace f4m_1429b9a00 {
extern unsigned char DAT_1458df970[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5ecc0();

void FUN_1429b9a00()
{
    FUN_1402d1b70(DAT_1458df970, "PowerSparks", 0x26, "Sparks which fire from the wire spline when running cable.");
    FUN_142936bcc(FUN_142b5ecc0);
}
}   // namespace f4m_1429b9a00

// @f4 0x1429b9a40
namespace f4m_1429b9a40 {
extern unsigned char DAT_1458df930[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5ecd0();

void FUN_1429b9a40()
{
    FUN_1402d1b70(DAT_1458df930, "RadiatesPower", 4, "Keyword to signify this object radiates power to objects in the vicinity.");
    FUN_142936bcc(FUN_142b5ecd0);
}
}   // namespace f4m_1429b9a40

// @f4 0x1429b9a80
namespace f4m_1429b9a80 {
extern unsigned char DAT_1458e0778[];
extern unsigned char DAT_1458e0788[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b5ece0();

void FUN_1429b9a80()
{
    FUN_141b10fd0(DAT_1458e0778);
    FUN_141b10d00(DAT_1458e0788);
    FUN_142936bcc(FUN_142b5ece0);
}
}   // namespace f4m_1429b9a80

// @f4 0x1429b9ab0
namespace f4m_1429b9ab0 {
extern uint8_t DAT_1458e0770;
void* FUN_141b10910(void*);

void* FUN_1429b9ab0(void) {
    return FUN_141b10910(&DAT_1458e0770);
}
}   // namespace f4m_1429b9ab0

// @f4 0x1429b9ac0
namespace f4m_1429b9ac0 {
extern int DAT_1438cce04;
extern int DAT_1458dfe4c;

void FUN_1429b9ac0()
{
	DAT_1458dfe4c = DAT_1438cce04;
}
}   // namespace f4m_1429b9ac0

// @f4 0x1429b9ad0
namespace f4m_1429b9ad0 {
extern __m128i DAT_1458e0880;
extern int DAT_1458e0894;
extern unsigned char DAT_1458e0860[];
extern unsigned char DAT_1458e0870[];
extern unsigned char DAT_1458e0898;
extern unsigned int DAT_1458e0890;
extern void* DAT_1458e0878;
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b5ed40();

void FUN_1429b9ad0()
{
    FUN_141b10fd0(DAT_1458e0860);
    FUN_141b10d00(DAT_1458e0870);
    DAT_1458e0878 = 0;
    DAT_1458e0890 = 0xffffffff;
    DAT_1458e0894 = 0;
    DAT_1458e0880 = _mm_setzero_si128();
    DAT_1458e0898 = 0;
    FUN_142936bcc(FUN_142b5ed40);
}
}   // namespace f4m_1429b9ad0

// @f4 0x1429b9b30
namespace f4m_1429b9b30 {
extern uint8_t DAT_142b5edd0;
void* FUN_142936bcc(void*);

void* FUN_1429b9b30(void) {
    return FUN_142936bcc(&DAT_142b5edd0);
}
}   // namespace f4m_1429b9b30

// @f4 0x1429b9b40
namespace f4m_1429b9b40 {
class BSFixedString;

extern BSFixedString DAT_1458dfa90;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5ede0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b9b40()
{
    FUN_141b41d40(&DAT_1458dfa90, "TurnOff");
    FUN_142936bcc(FUN_142b5ede0);
}
}   // namespace f4m_1429b9b40

// @f4 0x1429b9b70
namespace f4m_1429b9b70 {
class BSFixedString;

extern BSFixedString DAT_1458dfa88;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5edf0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b9b70()
{
    FUN_141b41d40(&DAT_1458dfa88, "Powered");
    FUN_142936bcc(FUN_142b5edf0);
}
}   // namespace f4m_1429b9b70

// @f4 0x1429b9ba0
namespace f4m_1429b9ba0 {
void FUN_140d3e560(void* object);
void FUN_142936bcc(void (*callback)());
void FUN_142b5ee00();
extern uint64_t DAT_1436dc2b8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429b9ba0() {
    FUN_140d3e560(&DAT_1436dc2b8);
    FUN_142936bcc(FUN_142b5ee00);
}
}   // namespace f4m_1429b9ba0

// @f4 0x1429b9bc0
namespace f4m_1429b9bc0 {
extern int DAT_1458e0794;

void FUN_1429b9bc0()
{
    DAT_1458e0794 = 0;
}
}   // namespace f4m_1429b9bc0

// @f4 0x1429b9bd0
namespace f4m_1429b9bd0 {
extern unsigned char DAT_1458df758[];
extern unsigned char DAT_1458df768[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b5ee40();

void FUN_1429b9bd0()
{
    FUN_141b10fd0(DAT_1458df758);
    FUN_141b10d00(DAT_1458df768);
    FUN_142936bcc(FUN_142b5ee40);
}
}   // namespace f4m_1429b9bd0

// @f4 0x1429b9c00
namespace f4m_1429b9c00 {
extern unsigned char DAT_1458df740[];
extern unsigned char DAT_1458df750[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b5eea0();

void FUN_1429b9c00()
{
    FUN_141b10fd0(DAT_1458df740);
    FUN_141b10d00(DAT_1458df750);
    FUN_142936bcc(FUN_142b5eea0);
}
}   // namespace f4m_1429b9c00

// @f4 0x1429b9c30
namespace f4m_1429b9c30 {
extern __m128i DAT_1458e08d0;
extern int DAT_1458e08e4;
extern unsigned char DAT_1458e08b0[];
extern unsigned char DAT_1458e08c0[];
extern unsigned char DAT_1458e08e8;
extern unsigned int DAT_1458e08e0;
extern void* DAT_1458e08c8;
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b5ef00();

void FUN_1429b9c30()
{
    FUN_141b10fd0(DAT_1458e08b0);
    FUN_141b10d00(DAT_1458e08c0);
    DAT_1458e08c8 = 0;
    DAT_1458e08e0 = 0xffffffff;
    DAT_1458e08e4 = 0;
    DAT_1458e08d0 = _mm_setzero_si128();
    DAT_1458e08e8 = 0;
    FUN_142936bcc(FUN_142b5ef00);
}
}   // namespace f4m_1429b9c30

// @f4 0x1429b9c90
namespace f4m_1429b9c90 {
extern unsigned char DAT_1458df6c8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5ef90();

void FUN_1429b9c90()
{
    FUN_1402d1b70(DAT_1458df6c8, "WorkshopAcousticSpaceAV_DO", 0x62, "Actor Value used to indicate a workshop piece should create an Acoustic Space ref when placed.");
    FUN_142936bcc(FUN_142b5ef90);
}
}   // namespace f4m_1429b9c90

// @f4 0x1429b9cd0
namespace f4m_1429b9cd0 {
extern unsigned char DAT_1458df690[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5efa0();

void FUN_1429b9cd0()
{
    FUN_1402d1b70(DAT_1458df690, "WorkshopAcousticSpaceKeyword_DO", 4, "Keyword applied to AcousticSpace linked refs.");
    FUN_142936bcc(FUN_142b5efa0);
}
}   // namespace f4m_1429b9cd0

// @f4 0x1429b9d10
namespace f4m_1429b9d10 {
extern unsigned char DAT_1458df700[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5efb0();

void FUN_1429b9d10()
{
    FUN_1402d1b70(DAT_1458df700, "WorkshopAcousticSpace_DO", 0x13, "Acoustic Space to place when workshop pieces indicate they should create one.");
    FUN_142936bcc(FUN_142b5efb0);
}
}   // namespace f4m_1429b9d10

// @f4 0x1429b9d50
namespace f4m_1429b9d50 {
extern unsigned char DAT_1458e0738[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5efc0();

void FUN_1429b9d50()
{
    FUN_1402d1b70(DAT_1458e0738, "WorkshopAllowFreeBuild_DO", 4, "Keyword to indicate that the Workshop where this keyword is found allows for free building.");
    FUN_142936bcc(FUN_142b5efc0);
}
}   // namespace f4m_1429b9d50

// @f4 0x1429b9d90
namespace f4m_1429b9d90 {
extern unsigned char DAT_1458df7a8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5efd0();

void FUN_1429b9d90()
{
    FUN_1402d1b70(DAT_1458df7a8, "WorkshopAlwaysShowIcon", 4, "Icon should be shown even if it doesn't pass conditions, goes on Recipe/Constructable object");
    FUN_142936bcc(FUN_142b5efd0);
}
}   // namespace f4m_1429b9d90

// @f4 0x1429b9dd0
namespace f4m_1429b9dd0 {
extern unsigned char DAT_1458df658[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5efe0();

void FUN_1429b9dd0()
{
    FUN_1402d1b70(DAT_1458df658, "WorkshopArmorRackKeyword_DO", 4, "Workshop actors with this keyword are Armor Racks/Mannequins.");
    FUN_142936bcc(FUN_142b5efe0);
}
}   // namespace f4m_1429b9dd0

// @f4 0x1429b9e10
namespace f4m_1429b9e10 {
extern unsigned char DAT_1458e07e0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5eff0();

void FUN_1429b9e10()
{
    FUN_1402d1b70(DAT_1458e07e0, "WorkshopBlockInteractionKeyword", 4, "Keyword to indicate that player interaction with the item in Workshop is blocked.");
    FUN_142936bcc(FUN_142b5eff0);
}
}   // namespace f4m_1429b9e10

// @f4 0x1429b9e50
namespace f4m_1429b9e50 {
extern unsigned char DAT_1458dffc8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f000();

void FUN_1429b9e50()
{
    FUN_1402d1b70(DAT_1458dffc8, "WorkshopContainerLink", 4, "Keyword to link a workshop to its container of components.");
    FUN_142936bcc(FUN_142b5f000);
}
}   // namespace f4m_1429b9e50

// @f4 0x1429b9e90
namespace f4m_1429b9e90 {
extern unsigned char DAT_1458e09c8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f010();

void FUN_1429b9e90()
{
    FUN_1402d1b70(DAT_1458e09c8, "WorkshopEditorPowerGridLink", 4, "Keyword used to link Workshop Power Connectors together in the editor.");
    FUN_142936bcc(FUN_142b5f010);
}
}   // namespace f4m_1429b9e90

// @f4 0x1429b9ed0
namespace f4m_1429b9ed0 {
extern unsigned char DAT_1458e0540[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f020();

void FUN_1429b9ed0()
{
    FUN_1402d1b70(DAT_1458e0540, "WorkshopHideHappinessBarAVObject", 0x62, "Actor Value used on Workshop references to hide the Happiness bar if nonzero.");
    FUN_142936bcc(FUN_142b5f020);
}
}   // namespace f4m_1429b9ed0

// @f4 0x1429b9f10
namespace f4m_1429b9f10 {
extern unsigned char DAT_1458df850[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f030();

void FUN_1429b9f10()
{
    FUN_1402d1b70(DAT_1458df850, "WorkshopIconWire", 4, "Keyword for wire art object");
    FUN_142936bcc(FUN_142b5f030);
}
}   // namespace f4m_1429b9f10

// @f4 0x1429b9f50
namespace f4m_1429b9f50 {
extern unsigned char DAT_1458dfcc8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f040();

void FUN_1429b9f50()
{
    FUN_1402d1b70(DAT_1458dfcc8, "WorkshopIgnoreNonRefOccupiedSnapPoint", 0x62, "If nonzero, when we check the reference for occupied snap points ignore non-reference collisions.");
    FUN_142936bcc(FUN_142b5f040);
}
}   // namespace f4m_1429b9f50

// @f4 0x1429b9f90
namespace f4m_1429b9f90 {
extern unsigned char DAT_1458dff58[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f050();

void FUN_1429b9f90()
{
    FUN_1402d1b70(DAT_1458dff58, "WorkshopItemDeleteOnlyList", 0x5e, "FormList of items whose refs can only be deleted in workshop edit mode.");
    FUN_142936bcc(FUN_142b5f050);
}
}   // namespace f4m_1429b9f90

// @f4 0x1429b9fd0
namespace f4m_1429b9fd0 {
extern unsigned char DAT_1458dff20[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f060();

void FUN_1429b9fd0()
{
    FUN_1402d1b70(DAT_1458dff20, "WorkshopItem", 4, "Keyword to signify a placed workshop item.");
    FUN_142936bcc(FUN_142b5f060);
}
}   // namespace f4m_1429b9fd0
