// src/f4staging/f4blk_142af0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142af1040
namespace f4m_142af1040 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0aa20;
extern TypeInfo DAT_145c0aa08;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSBlendTreadTransfInterpolator type by name.  src: STRING "BSBlendTreadTransfInterpolator"
void FUN_142af1040()
{
    FUN_141ba6400(&DAT_145c0aa20, "BSBlendTreadTransfInterpolator", &DAT_145c0aa08);
}
}   // namespace f4m_142af1040

// @f4 0x142af10b0
namespace f4m_142af10b0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern "C" float DAT_142c4b1f4;
extern "C" unsigned char DAT_145c0aa48[];

extern "C" void FUN_141ba8a70(void* object, float first, float second, float third, float fourth);

void FUN_142af10b0()
{
    float value = DAT_142c4b1f4;
    FUN_141ba8a70(DAT_145c0aa48, value, value, value, value);
}
}   // namespace f4m_142af10b0

// @f4 0x142af10e0
namespace f4m_142af10e0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0aa38;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiInterpolator type by name.  src: STRING "NiInterpolator"
void FUN_142af10e0()
{
    FUN_141ba6400(&DAT_145c0aa38, "NiInterpolator", &DAT_145c08e80);
}
}   // namespace f4m_142af10e0

// @f4 0x142af11a0
namespace f4m_142af11a0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0b818;
extern TypeInfo DAT_145c0aa38;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiKeyBasedInterpolator type by name.  src: STRING "NiKeyBasedInterpolator"
void FUN_142af11a0()
{
    FUN_141ba6400(&DAT_145c0b818, "NiKeyBasedInterpolator", &DAT_145c0aa38);
}
}   // namespace f4m_142af11a0

// @f4 0x142af1210
namespace f4m_142af1210 {
extern int DAT_145c0b82c;
int FUN_141c2cf70();

void FUN_142af1210()
{
    DAT_145c0b82c = FUN_141c2cf70();
}
}   // namespace f4m_142af1210

// @f4 0x142af1230
namespace f4m_142af1230 {
extern int DAT_143848cb0;
extern int DAT_143848cb4;
extern int DAT_143848cb8;
extern int DAT_143848cbc;
extern int DAT_145c0b840;
extern int DAT_145c0b844;
extern int DAT_145c0b848;
extern int DAT_145c0b84c;

int FUN_142af1230()
{
    DAT_145c0b840 = DAT_143848cb0;
    DAT_145c0b844 = DAT_143848cb4;
    DAT_145c0b848 = DAT_143848cb8;
    DAT_145c0b84c = DAT_143848cbc;
    return DAT_143848cbc;
}
}   // namespace f4m_142af1230

// @f4 0x142af1270
namespace f4m_142af1270 {
extern uint32_t DAT_145c0b838;
uint32_t FUN_141c2d620();

void FUN_142af1270()
{
    DAT_145c0b838 = FUN_141c2d620();
}
}   // namespace f4m_142af1270

// @f4 0x142af1290
namespace f4m_142af1290 {
extern int DAT_143848c00;
extern int DAT_143848c04;
extern int DAT_143848c08;
extern int DAT_143848c0c;
extern int DAT_145c0b868;
extern int DAT_145c0b86c;
extern int DAT_145c0b870;
extern int DAT_145c0b874;

int FUN_142af1290()
{
    DAT_145c0b868 = DAT_143848c00;
    DAT_145c0b86c = DAT_143848c04;
    DAT_145c0b870 = DAT_143848c08;
    DAT_145c0b874 = DAT_143848c0c;
    return DAT_143848c0c;
}
}   // namespace f4m_142af1290

// @f4 0x142af1320
namespace f4m_142af1320 {
extern uint32_t DAT_145c0b858;

uint32_t FUN_141c2dbf0();

// Startup initializer: caches the value computed once at load.
void FUN_142af1320()
{
    DAT_145c0b858 = FUN_141c2dbf0();
}
}   // namespace f4m_142af1320

// @f4 0x142af1340
namespace f4m_142af1340 {
extern int32_t DAT_14384ab00;
extern float DAT_142c48d60;
extern float DAT_145c0b888;

// Stores the constant at 0x142c48d60 divided by the count at 0x14384ab00.
void FUN_142af1340()
{
    DAT_145c0b888 = DAT_142c48d60 / static_cast<float>(DAT_14384ab00);
}
}   // namespace f4m_142af1340

// @f4 0x142af1360
namespace f4m_142af1360 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_145c0b890;
extern float DAT_145c0b894;
extern float DAT_145c0b898;

void FUN_142af1360()
{
    DAT_145c0b890 = DAT_145c08da0;
    DAT_145c0b894 = DAT_145c08da4;
    DAT_145c0b898 = DAT_145c08da8;
}
}   // namespace f4m_142af1360

// @f4 0x142af13a0
namespace f4m_142af13a0 {
extern uint32_t DAT_145c0b880;
uint32_t FUN_141c2e480();

void FUN_142af13a0()
{
    DAT_145c0b880 = FUN_141c2e480();
}
}   // namespace f4m_142af13a0

// @f4 0x142af13c0
namespace f4m_142af13c0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0b8a8;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTransformData type by name.  src: STRING "NiTransformData"
void FUN_142af13c0()
{
    FUN_141ba6400(&DAT_145c0b8a8, "NiTransformData", &DAT_145c08e80);
}
}   // namespace f4m_142af13c0

// @f4 0x142af1430
namespace f4m_142af1430 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0b8b8;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPosData type by name.  src: STRING "NiPosData"
void FUN_142af1430()
{
    FUN_141ba6400(&DAT_145c0b8b8, "NiPosData", &DAT_145c08e80);
}
}   // namespace f4m_142af1430

// @f4 0x142af14a0
namespace f4m_142af14a0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0b8d0;
extern TypeInfo DAT_145c0aa08;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendBoolInterpolator type by name.  src: STRING "NiBlendBoolInterpolator"
void FUN_142af14a0()
{
    FUN_141ba6400(&DAT_145c0b8d0, "NiBlendBoolInterpolator", &DAT_145c0aa08);
}
}   // namespace f4m_142af14a0

// @f4 0x142af14c0
namespace f4m_142af14c0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0b8e0;
extern TypeInfo DAT_145c0aa08;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendColorInterpolator type by name.  src: STRING "NiBlendColorInterpolator"
void FUN_142af14c0()
{
    FUN_141ba6400(&DAT_145c0b8e0, "NiBlendColorInterpolator", &DAT_145c0aa08);
}
}   // namespace f4m_142af14c0

// @f4 0x142af14e0
namespace f4m_142af14e0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0b8f0;
extern TypeInfo DAT_145c0aa08;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendPoint3Interpolator type by name.  src: STRING "NiBlendPoint3Interpolator"
void FUN_142af14e0()
{
    FUN_141ba6400(&DAT_145c0b8f0, "NiBlendPoint3Interpolator", &DAT_145c0aa08);
}
}   // namespace f4m_142af14e0

// @f4 0x142af1500
namespace f4m_142af1500 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0b908;
extern TypeInfo DAT_145c0aa08;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendQuaternionInterpolator type by name.  src: STRING "NiBlendQuaternionInterpolator"
void FUN_142af1500()
{
    FUN_141ba6400(&DAT_145c0b908, "NiBlendQuaternionInterpolator", &DAT_145c0aa08);
}
}   // namespace f4m_142af1500

// @f4 0x142af1570
namespace f4m_142af1570 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0b918;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBoolData type by name.  src: STRING "NiBoolData"
void FUN_142af1570()
{
    FUN_141ba6400(&DAT_145c0b918, "NiBoolData", &DAT_145c08e80);
}
}   // namespace f4m_142af1570

// @f4 0x142af1590
namespace f4m_142af1590 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0b928;
extern TypeInfo DAT_145c0b818;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBoolInterpolator type by name.  src: STRING "NiBoolInterpolator"
void FUN_142af1590()
{
    FUN_141ba6400(&DAT_145c0b928, "NiBoolInterpolator", &DAT_145c0b818);
}
}   // namespace f4m_142af1590

// @f4 0x142af15b0
namespace f4m_142af15b0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0b938;
extern TypeInfo DAT_145c0b928;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBoolTimelineInterpolator type by name.  src: STRING "NiBoolTimelineInterpolator"
void FUN_142af15b0()
{
    FUN_141ba6400(&DAT_145c0b938, "NiBoolTimelineInterpolator", &DAT_145c0b928);
}
}   // namespace f4m_142af15b0

// @f4 0x142af15d0
namespace f4m_142af15d0 {
struct NiRTTI {
    const char* name;
    const NiRTTI* base;
};

extern NiRTTI DAT_145c0b948;
extern const NiRTTI DAT_145c08e80;
extern void FUN_141ba6400(NiRTTI* type, const char* name, const NiRTTI* base);

void FUN_142af15d0() {
    FUN_141ba6400(&DAT_145c0b948, "NiBSplineBasisData", &DAT_145c08e80);
}
}   // namespace f4m_142af15d0

// @f4 0x142af15f0
namespace f4m_142af15f0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0b958;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineData type by name.  src: STRING "NiBSplineData"
void FUN_142af15f0()
{
    FUN_141ba6400(&DAT_145c0b958, "NiBSplineData", &DAT_145c08e80);
}
}   // namespace f4m_142af15f0

// @f4 0x142af1610
namespace f4m_142af1610 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0b968;
extern TypeInfo DAT_145c0bd08;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineColorInterpolator type by name.  src: STRING "NiBSplineColorInterpolator"
void FUN_142af1610()
{
    FUN_141ba6400(&DAT_145c0b968, "NiBSplineColorInterpolator", &DAT_145c0bd08);
}
}   // namespace f4m_142af1610

// @f4 0x142af1630
namespace f4m_142af1630 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0b978;
extern TypeInfo DAT_145c0b968;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineCompColorInterpolator type by name.  src: STRING "NiBSplineCompColorInterpolator"
void FUN_142af1630()
{
    FUN_141ba6400(&DAT_145c0b978, "NiBSplineCompColorInterpolator", &DAT_145c0b968);
}
}   // namespace f4m_142af1630

// @f4 0x142af1650
namespace f4m_142af1650 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0b988;
extern TypeInfo DAT_145c0b9c0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineCompFloatInterpolator type by name.  src: STRING "NiBSplineCompFloatInterpolator"
void FUN_142af1650()
{
    FUN_141ba6400(&DAT_145c0b988, "NiBSplineCompFloatInterpolator", &DAT_145c0b9c0);
}
}   // namespace f4m_142af1650

// @f4 0x142af1670
namespace f4m_142af1670 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0b998;
extern TypeInfo DAT_145c0b9d0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineCompPoint3Interpolator type by name.  src: STRING "NiBSplineCompPoint3Interpolator"
void FUN_142af1670()
{
    FUN_141ba6400(&DAT_145c0b998, "NiBSplineCompPoint3Interpolator", &DAT_145c0b9d0);
}
}   // namespace f4m_142af1670

// @f4 0x142af1690
namespace f4m_142af1690 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0b9b0;
extern TypeInfo DAT_145c0b9e8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineCompTransformInterpolator type by name.  src: STRING "NiBSplineCompTransformInterpolator"
void FUN_142af1690()
{
    FUN_141ba6400(&DAT_145c0b9b0, "NiBSplineCompTransformInterpolator", &DAT_145c0b9e8);
}
}   // namespace f4m_142af1690

// @f4 0x142af1700
namespace f4m_142af1700 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0b9c0;
extern TypeInfo DAT_145c0bd08;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineFloatInterpolator type by name.  src: STRING "NiBSplineFloatInterpolator"
void FUN_142af1700()
{
    FUN_141ba6400(&DAT_145c0b9c0, "NiBSplineFloatInterpolator", &DAT_145c0bd08);
}
}   // namespace f4m_142af1700

// @f4 0x142af1720
namespace f4m_142af1720 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0b9d0;
extern TypeInfo DAT_145c0bd08;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplinePoint3Interpolator type by name.  src: STRING "NiBSplinePoint3Interpolator"
void FUN_142af1720()
{
    FUN_141ba6400(&DAT_145c0b9d0, "NiBSplinePoint3Interpolator", &DAT_145c0bd08);
}
}   // namespace f4m_142af1720

// @f4 0x142af1740
namespace f4m_142af1740 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0b9e8;
extern TypeInfo DAT_145c0bd08;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineTransformInterpolator type by name.  src: STRING "NiBSplineTransformInterpolator"
void FUN_142af1740()
{
    FUN_141ba6400(&DAT_145c0b9e8, "NiBSplineTransformInterpolator", &DAT_145c0bd08);
}
}   // namespace f4m_142af1740

// @f4 0x142af17b0
namespace f4m_142af17b0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0b9f8;
extern TypeInfo DAT_145c0bce8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiColorExtraDataController type by name.  src: STRING "NiColorExtraDataController"
void FUN_142af17b0()
{
    FUN_141ba6400(&DAT_145c0b9f8, "NiColorExtraDataController", &DAT_145c0bce8);
}
}   // namespace f4m_142af17b0

// @f4 0x142af17d0
namespace f4m_142af17d0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0ba08;
extern TypeInfo DAT_145c0bce8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatsExtraDataController type by name.  src: STRING "NiFloatsExtraDataController"
void FUN_142af17d0()
{
    FUN_141ba6400(&DAT_145c0ba08, "NiFloatsExtraDataController", &DAT_145c0bce8);
}
}   // namespace f4m_142af17d0

// @f4 0x142af17f0
namespace f4m_142af17f0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0ba18;
extern TypeInfo DAT_145c0bce8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatsExtraDataPoint3Controller type by name.  src: STRING "NiFloatsExtraDataPoint3Controller"
void FUN_142af17f0()
{
    FUN_141ba6400(&DAT_145c0ba18, "NiFloatsExtraDataPoint3Controller", &DAT_145c0bce8);
}
}   // namespace f4m_142af17f0

// @f4 0x142af1810
namespace f4m_142af1810 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0ba38;
extern TypeInfo DAT_145c08fe8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiKeyframeManager type by name.  src: STRING "NiKeyframeManager"
void FUN_142af1810()
{
    FUN_141ba6400(&DAT_145c0ba38, "NiKeyframeManager", &DAT_145c08fe8);
}
}   // namespace f4m_142af1810

// @f4 0x142af1880
namespace f4m_142af1880 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0ba50;
extern TypeInfo DAT_145c0bd18;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiLightColorController type by name.  src: STRING "NiLightColorController"
void FUN_142af1880()
{
    FUN_141ba6400(&DAT_145c0ba50, "NiLightColorController", &DAT_145c0bd18);
}
}   // namespace f4m_142af1880

// @f4 0x142af18f0
namespace f4m_142af18f0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0ba68;
extern TypeInfo DAT_145c0bd28;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiLightDimmerController type by name.  src: STRING "NiLightDimmerController"
void FUN_142af18f0()
{
    FUN_141ba6400(&DAT_145c0ba68, "NiLightDimmerController", &DAT_145c0bd28);
}
}   // namespace f4m_142af18f0

// @f4 0x142af1960
namespace f4m_142af1960 {
// The engine's type description; only its address is used here.
struct NiRTTI;

// Description of a light-radius controller type.
extern NiRTTI DAT_145c0ba80;
// Description of the float-controller base type.
extern NiRTTI DAT_145c0bd28;

NiRTTI* FUN_141ba6400(NiRTTI* typeInfo, const char* name, const NiRTTI* baseTypeInfo);

// Initialise the type description of the light-radius controller.
void FUN_142af1960()
{
    FUN_141ba6400(&DAT_145c0ba80, "NiLightRadiusController", &DAT_145c0bd28);
}
}   // namespace f4m_142af1960

// @f4 0x142af19d0
namespace f4m_142af19d0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0ba98;
extern TypeInfo DAT_145c08fe8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiLookAtController type by name.  src: STRING "NiLookAtController"
void FUN_142af19d0()
{
    FUN_141ba6400(&DAT_145c0ba98, "NiLookAtController", &DAT_145c08fe8);
}
}   // namespace f4m_142af19d0

// @f4 0x142af1a40
namespace f4m_142af1a40 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bab0;
extern TypeInfo DAT_145c0aa38;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiLookAtInterpolator type by name.  src: STRING "NiLookAtInterpolator"
void FUN_142af1a40()
{
    FUN_141ba6400(&DAT_145c0bab0, "NiLookAtInterpolator", &DAT_145c0aa38);
}
}   // namespace f4m_142af1a40

// @f4 0x142af1ab0
namespace f4m_142af1ab0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bac0;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiMorphData type by name.  src: STRING "NiMorphData"
void FUN_142af1ab0()
{
    FUN_141ba6400(&DAT_145c0bac0, "NiMorphData", &DAT_145c08e80);
}
}   // namespace f4m_142af1ab0

// @f4 0x142af1ad0
namespace f4m_142af1ad0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bad8;
extern TypeInfo DAT_145c08fe8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPathController type by name.  src: STRING "NiPathController"
void FUN_142af1ad0()
{
    FUN_141ba6400(&DAT_145c0bad8, "NiPathController", &DAT_145c08fe8);
}
}   // namespace f4m_142af1ad0

// @f4 0x142af1b40
namespace f4m_142af1b40 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0baf0;
extern TypeInfo DAT_145c0b818;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPoint3Interpolator type by name.  src: STRING "NiPoint3Interpolator"
void FUN_142af1b40()
{
    FUN_141ba6400(&DAT_145c0baf0, "NiPoint3Interpolator", &DAT_145c0b818);
}
}   // namespace f4m_142af1b40

// @f4 0x142af1b60
namespace f4m_142af1b60 {
extern unsigned char DAT_145c0bb08[];  // NiKeyBasedInterpolator::ms_RTTI
extern const char DAT_142e1df80[];     // "NiQuaternionInterpolator"
extern unsigned char DAT_145c0b818[];  // NiQuaternionInterpolator::ms_RTTI

void *FUN_141ba6400(void *thisPtr, const char *name, void *parentRTTI);

void *FUN_142af1b60(void)
{
    return FUN_141ba6400(DAT_145c0bb08, DAT_142e1df80, DAT_145c0b818);
}
}   // namespace f4m_142af1b60

// @f4 0x142af1bd0
namespace f4m_142af1bd0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bb20;
extern TypeInfo DAT_145c0bd38;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiRollController type by name.  src: STRING "NiRollController"
void FUN_142af1bd0()
{
    FUN_141ba6400(&DAT_145c0bb20, "NiRollController", &DAT_145c0bd38);
}
}   // namespace f4m_142af1bd0

// @f4 0x142af1c40
namespace f4m_142af1c40 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bb38;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiRotData type by name.  src: STRING "NiRotData"
void FUN_142af1c40()
{
    FUN_141ba6400(&DAT_145c0bb38, "NiRotData", &DAT_145c08e80);
}
}   // namespace f4m_142af1c40

// @f4 0x142af1cb0
namespace f4m_142af1cb0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bb48;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiSequence type by name.  src: STRING "NiSequence"
void FUN_142af1cb0()
{
    FUN_141ba6400(&DAT_145c0bb48, "NiSequence", &DAT_145c08e80);
}
}   // namespace f4m_142af1cb0

// @f4 0x142af1cd0
namespace f4m_142af1cd0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bb68;
extern TypeInfo DAT_145c08ea8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiSequenceStreamHelper type by name.  src: STRING "NiSequenceStreamHelper"
void FUN_142af1cd0()
{
    FUN_141ba6400(&DAT_145c0bb68, "NiSequenceStreamHelper", &DAT_145c08ea8);
}
}   // namespace f4m_142af1cd0

// @f4 0x142af1cf0
namespace f4m_142af1cf0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bb78;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiStringPalette type by name.  src: STRING "NiStringPalette"
void FUN_142af1cf0()
{
    FUN_141ba6400(&DAT_145c0bb78, "NiStringPalette", &DAT_145c08e80);
}
}   // namespace f4m_142af1cf0

// @f4 0x142af1d10
namespace f4m_142af1d10 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bb88;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTextKeyExtraData type by name.  src: STRING "NiTextKeyExtraData"
void FUN_142af1d10()
{
    FUN_141ba6400(&DAT_145c0bb88, "NiTextKeyExtraData", &DAT_145c08e90);
}
}   // namespace f4m_142af1d10

// @f4 0x142af1d30
namespace f4m_142af1d30 {
extern unsigned char DAT_145c08e80[];  // NiObject::ms_RTTI  // src: PDB 1.10.155
extern const char DAT_142e1e040[];     // "NiUVData"
extern unsigned char DAT_145c0bb98[];  // NiUVData::ms_RTTI  // src: PDB 1.10.155

// NiRTTI::NiRTTI: builds a class RTTI record in rtti from its name and base class RTTI.
extern void FUN_141ba6400(unsigned char* rtti, const char* name, const unsigned char* baseRTTI);

// Dynamic initializer for 'NiUVData::ms_RTTI': constructs the class's RTTI record.
// src: PDB 1.10.155
void FUN_142af1d30()
{
    FUN_141ba6400(DAT_145c0bb98, DAT_142e1e040, DAT_145c08e80);
}
}   // namespace f4m_142af1d30

// @f4 0x142af1d50
namespace f4m_142af1d50 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bba8;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSAnimNote type by name.  src: STRING "BSAnimNote"
void FUN_142af1d50()
{
    FUN_141ba6400(&DAT_145c0bba8, "BSAnimNote", &DAT_145c08e80);
}
}   // namespace f4m_142af1d50

// @f4 0x142af1d70
namespace f4m_142af1d70 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bbb8;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSAnimNotes type by name.  src: STRING "BSAnimNotes"
void FUN_142af1d70()
{
    FUN_141ba6400(&DAT_145c0bbb8, "BSAnimNotes", &DAT_145c08e80);
}
}   // namespace f4m_142af1d70

// @f4 0x142af1d90
namespace f4m_142af1d90 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bbc8;
extern TypeInfo DAT_145c0bba8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSGrabIKNote type by name.  src: STRING "BSGrabIKNote"
void FUN_142af1d90()
{
    FUN_141ba6400(&DAT_145c0bbc8, "BSGrabIKNote", &DAT_145c0bba8);
}
}   // namespace f4m_142af1d90

// @f4 0x142af1db0
namespace f4m_142af1db0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bbd8;
extern TypeInfo DAT_145c0bba8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLookIKNote type by name.  src: STRING "BSLookIKNote"
void FUN_142af1db0()
{
    FUN_141ba6400(&DAT_145c0bbd8, "BSLookIKNote", &DAT_145c0bba8);
}
}   // namespace f4m_142af1db0

// @f4 0x142af1dd0
namespace f4m_142af1dd0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bbf0;
extern TypeInfo DAT_145c0a8c8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSRotAccumTransfInterpolator type by name.  src: STRING "BSRotAccumTransfInterpolator"
void FUN_142af1dd0()
{
    FUN_141ba6400(&DAT_145c0bbf0, "BSRotAccumTransfInterpolator", &DAT_145c0a8c8);
}
}   // namespace f4m_142af1dd0

// @f4 0x142af1e40
namespace f4m_142af1e40 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bc08;
extern TypeInfo DAT_145c0b818;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSTreadTransfInterpolator type by name.  src: STRING "BSTreadTransfInterpolator"
void FUN_142af1e40()
{
    FUN_141ba6400(&DAT_145c0bc08, "BSTreadTransfInterpolator", &DAT_145c0b818);
}
}   // namespace f4m_142af1e40

// @f4 0x142af1eb0
namespace f4m_142af1eb0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0bc20;
extern TypeInfo DAT_145c0bd28;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSFrustumFOVController type by name.  src: STRING "BSFrustumFOVController"
void FUN_142af1eb0()
{
    FUN_141ba6400(&DAT_145c0bc20, "BSFrustumFOVController", &DAT_145c0bd28);
}
}   // namespace f4m_142af1eb0

// @f4 0x142af1f20
namespace f4m_142af1f20 {
extern uint32_t DAT_145c0bc30;
uint32_t FUN_141c4abc0();

void FUN_142af1f20()
{
    DAT_145c0bc30 = FUN_141c4abc0();
}
}   // namespace f4m_142af1f20

// @f4 0x142af1f40
namespace f4m_142af1f40 {
extern uint32_t DAT_145c0bc38;
uint32_t FUN_141c4b570();

void FUN_142af1f40()
{
    DAT_145c0bc38 = FUN_141c4b570();
}
}   // namespace f4m_142af1f40

// @f4 0x142af1fb0
namespace f4m_142af1fb0 {
extern uint32_t DAT_145c0bc40;
uint32_t FUN_141c4c5f0();

void FUN_142af1fb0()
{
    DAT_145c0bc40 = FUN_141c4c5f0();
}
}   // namespace f4m_142af1fb0

// @f4 0x142af1fd0
namespace f4m_142af1fd0 {
extern uint32_t DAT_145c0bc54;
uint32_t FUN_141c4cf30();

void FUN_142af1fd0()
{
    DAT_145c0bc54 = FUN_141c4cf30();
}
}   // namespace f4m_142af1fd0
