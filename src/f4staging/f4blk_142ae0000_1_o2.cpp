// src/f4staging/f4blk_142ae0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae1000
namespace f4m_142ae1000 {
extern unsigned char DAT_145b04730[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ae1000()
{
	FUN_1414a5bf0(DAT_145b04730, 0);
}
}   // namespace f4m_142ae1000

// @f4 0x142ae1010
namespace f4m_142ae1010 {
extern float DAT_14382e03c;
extern float DAT_145b04740;

// Derives one global setting from another at startup.
void FUN_142ae1010()
{
    DAT_145b04740 = 1.0f / DAT_14382e03c;
}
}   // namespace f4m_142ae1010

// @f4 0x142ae1030
namespace f4m_142ae1030 {
class BSFixedString;

extern BSFixedString DAT_145b04750;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bfc8a0();

// src: The initializer's string literal supplies the name.
void InitializeX_FixedString()
{
    FUN_141b41d40(&DAT_145b04750, "x_");
    FUN_142936bcc(FUN_142bfc8a0);
}
}   // namespace f4m_142ae1030

// @f4 0x142ae1070
namespace f4m_142ae1070 {
extern unsigned char DAT_145b04748[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ae1070()
{
	FUN_1414a5bf0(DAT_145b04748, 0);
}
}   // namespace f4m_142ae1070

// @f4 0x142ae1080
namespace f4m_142ae1080 {
class BSFixedString;

extern BSFixedString DAT_145b04758;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bfc8c0();

// src: The initializer's string literal supplies the name.
void InitializeIState_FixedString()
{
    FUN_141b41d40(&DAT_145b04758, "iState_");
    FUN_142936bcc(FUN_142bfc8c0);
}
}   // namespace f4m_142ae1080

// @f4 0x142ae10b0
namespace f4m_142ae10b0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14382e098;   // INISetting "bIgnoreNIFFlags:Animation"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bfc8d0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bIgnoreNIFFlags:Animation": registers it with the INISettingCollection.
// src: STRING "bIgnoreNIFFlags:Animation" (the key of the setting at DAT_14382e098)
void InitINISetting_bIgnoreNIFFlags_Animation()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14382e098);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bfc8d0);
}
}   // namespace f4m_142ae10b0

// @f4 0x142ae1110
namespace f4m_142ae1110 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14382e068;   // INISetting "bRandomizeGraphSeed:Animation"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bfc910();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bRandomizeGraphSeed:Animation": registers it with the INISettingCollection.
// src: STRING "bRandomizeGraphSeed:Animation" (the key of the setting at DAT_14382e068)
void InitINISetting_bRandomizeGraphSeed_Animation()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14382e068);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bfc910);
}
}   // namespace f4m_142ae1110

// @f4 0x142ae1170
namespace f4m_142ae1170 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14382e080;   // INISetting "bShowPoseTransformWarnings:Animation"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bfc950();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bShowPoseTransformWarnings:Animation": registers it with the INISettingCollection.
// src: STRING "bShowPoseTransformWarnings:Animation" (the key of the setting at DAT_14382e080)
void InitINISetting_bShowPoseTransformWarnings_Animation()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14382e080);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bfc950);
}
}   // namespace f4m_142ae1170

// @f4 0x142ae11e0
namespace f4m_142ae11e0 {
extern unsigned char DAT_145b04760[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ae11e0()
{
	FUN_1414a5bf0(DAT_145b04760, 0);
}
}   // namespace f4m_142ae11e0

// @f4 0x142ae11f0
namespace f4m_142ae11f0 {
void FUN_142bfc9a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ae11f0()
{
    FUN_142936bcc(FUN_142bfc9a0);
}
}   // namespace f4m_142ae11f0

// @f4 0x142ae1200
namespace f4m_142ae1200 {
extern float DAT_145b0476c;
extern float DAT_145b04768;

// Derives one global setting from another at startup.
void FUN_142ae1200()
{
    DAT_145b04768 = DAT_145b0476c * 15.0f;
}
}   // namespace f4m_142ae1200

// @f4 0x142ae1220
namespace f4m_142ae1220 {
extern float DAT_14382e41c;
extern float DAT_145b0476c;

void FUN_142ae1220()
{
    DAT_145b0476c = DAT_14382e41c;
}
}   // namespace f4m_142ae1220

// @f4 0x142ae1240
namespace f4m_142ae1240 {
extern unsigned char DAT_145b04778[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ae1240()
{
	FUN_1414a5bf0(DAT_145b04778, 0);
}
}   // namespace f4m_142ae1240

// @f4 0x142ae1250
namespace f4m_142ae1250 {
extern float DAT_145b04768;
extern float DAT_145b04770;

void FUN_142ae1250()
{
    DAT_145b04770 = DAT_145b04768;
}
}   // namespace f4m_142ae1250

// @f4 0x142ae1270
namespace f4m_142ae1270 {
void FUN_142bfc9b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ae1270()
{
    FUN_142936bcc(FUN_142bfc9b0);
}
}   // namespace f4m_142ae1270

// @f4 0x142ae1280
namespace f4m_142ae1280 {
extern unsigned char DAT_145b05770[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ae1280()
{
	FUN_1414a5bf0(DAT_145b05770, 0);
}
}   // namespace f4m_142ae1280

// @f4 0x142ae1290
namespace f4m_142ae1290 {
struct Object_142ae1290;

struct Object_142ae1290
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern unsigned char DAT_142dc2110[];
extern unsigned char DAT_142dc2130[];
extern void* DAT_145b06780;
Object_142ae1290* FUN_140667840();
void* FUN_140667bb0(void*, void*, void*);
void* FUN_141b41d40(void*, const char*);
void* FUN_141b41e60(void*);
void FUN_142936bcc(uint32_t* key);
void FUN_142bfc9c0();

void FUN_142ae1290()
{
    {
        __int64 tmp;
        void* tmp2;
        void* result = FUN_141b41d40(&tmp, "hkVis");
        DAT_145b06780 = DAT_142dc2110;
        tmp2 = &DAT_145b06780;
        Object_142ae1290* result2 = (Object_142ae1290*)FUN_140667840();
        FUN_140667bb0(&result2->m8, result, &tmp2);
        DAT_145b06780 = DAT_142dc2130;
        FUN_141b41e60(&tmp);
    }
    FUN_142936bcc(reinterpret_cast<uint32_t*>(&FUN_142bfc9c0));
}
}   // namespace f4m_142ae1290

// @f4 0x142ae1320
namespace f4m_142ae1320 {
extern unsigned char DAT_145b067f8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ae1320()
{
	FUN_1414a5bf0(DAT_145b067f8, 0);
}
}   // namespace f4m_142ae1320

// @f4 0x142ae1330
namespace f4m_142ae1330 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14382f3c0;   // INISetting "bUseVariableCache:Animation"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bfc9e0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseVariableCache:Animation": registers it with the INISettingCollection.
// src: STRING "bUseVariableCache:Animation" (the key of the setting at DAT_14382f3c0)
void InitINISetting_bUseVariableCache_Animation()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14382f3c0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bfc9e0);
}
}   // namespace f4m_142ae1330

// @f4 0x142ae13a0
namespace f4m_142ae13a0 {
extern unsigned char DAT_145b06800[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ae13a0()
{
	FUN_1414a5bf0(DAT_145b06800, 0);
}
}   // namespace f4m_142ae13a0

// @f4 0x142ae13b0
namespace f4m_142ae13b0 {
void FUN_142bfca30();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ae13b0()
{
    FUN_142936bcc(FUN_142bfca30);
}
}   // namespace f4m_142ae13b0

// @f4 0x142ae13c0
namespace f4m_142ae13c0 {
extern unsigned char DAT_145b06808[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ae13c0()
{
	FUN_1414a5bf0(DAT_145b06808, 0);
}
}   // namespace f4m_142ae13c0

// @f4 0x142ae13d0
namespace f4m_142ae13d0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b06810;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbnpRagdollScaledSkeletonClass"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbnpRagdollScaledSkeletonClass()
{
    FUN_1414ff350(&DAT_145b06810, "hkbnpRagdollScaledSkeletonClass", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae13d0

// @f4 0x142ae1430
namespace f4m_142ae1430 {
struct HKClass;
struct HKClassEnum;
struct HKClassMember;

// Fills in a class description in place.
// src: reasoned name (twin of 0x142b01ea0 RegisterHkClass_hkcdPlanarGeometryPrimitivesPlane)
extern void FUN_1414ff350(HKClass* self, const char* name, const HKClass* parent, int objectSize,
                          const HKClass** interfaces, int numInterfaces,
                          const HKClassEnum* enums, int numEnums,
                          const HKClassMember* members, int numMembers,
                          const void* defaults, const HKClass* attributes,
                          int flags, int version);

// src: STRING "hkbnpRagdollSkeletonRemapDataClass"
extern HKClass DAT_145b06860;

// Registers the ragdoll skeleton remap class description with the class registry.
// src: STRING "hkbnpRagdollSkeletonRemapDataClass"
void RegisterHkClass_hkbnpRagdollSkeletonRemapDataClass()
{
    FUN_1414ff350(&DAT_145b06860, "hkbnpRagdollSkeletonRemapDataClass", 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae1430

// @f4 0x142ae1490
namespace f4m_142ae1490 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b068b0;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbnpSerializedRagdollInterfaceClass"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbnpSerializedRagdollInterfaceClass()
{
    FUN_1414ff350(&DAT_145b068b0, "hkbnpSerializedRagdollInterfaceClass", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae1490

// @f4 0x142ae1540
namespace f4m_142ae1540 {
extern float DAT_145b0697c;
extern float DAT_145b0695c;

// Derives one global setting from another at startup.
void FUN_142ae1540()
{
    DAT_145b0695c = DAT_145b0697c * 10.0f;
}
}   // namespace f4m_142ae1540

// @f4 0x142ae1560
namespace f4m_142ae1560 {
extern float DAT_145b0697c;
extern float DAT_145b0693c;

// Derives one global setting from another at startup.
void FUN_142ae1560()
{
    DAT_145b0693c = DAT_145b0697c * 120.0f;
}
}   // namespace f4m_142ae1560

// @f4 0x142ae1580
namespace f4m_142ae1580 {
extern float DAT_145b0697c;
extern float DAT_145b06974;

// Derives one global setting from another at startup.
void FUN_142ae1580()
{
    DAT_145b06974 = DAT_145b0697c * 135.0f;
}
}   // namespace f4m_142ae1580

// @f4 0x142ae15a0
namespace f4m_142ae15a0 {
extern float DAT_145b0697c;
extern float DAT_145b06978;

// Derives one global setting from another at startup.
void FUN_142ae15a0()
{
    DAT_145b06978 = DAT_145b0697c * 150.0f;
}
}   // namespace f4m_142ae15a0

// @f4 0x142ae15c0
namespace f4m_142ae15c0 {
extern float DAT_145b0697c;
extern float DAT_145b06950;

// Derives one global setting from another at startup.
void FUN_142ae15c0()
{
    DAT_145b06950 = DAT_145b0697c * 15.0f;
}
}   // namespace f4m_142ae15c0

// @f4 0x142ae15e0
namespace f4m_142ae15e0 {
extern float DAT_145b0697c;
extern float DAT_145b06954;

// Derives one global setting from another at startup.
void FUN_142ae15e0()
{
    DAT_145b06954 = DAT_145b0697c * 180.0f;
}
}   // namespace f4m_142ae15e0

// @f4 0x142ae1600
namespace f4m_142ae1600 {
extern float DAT_14382f5b0;
extern float DAT_145b0697c;

void FUN_142ae1600()
{
    DAT_145b0697c = DAT_14382f5b0;
}
}   // namespace f4m_142ae1600

// @f4 0x142ae1620
namespace f4m_142ae1620 {
extern float DAT_145b0697c;
extern float DAT_145b06958;

// Derives one global setting from another at startup.
void FUN_142ae1620()
{
    DAT_145b06958 = DAT_145b0697c * 270.0f;
}
}   // namespace f4m_142ae1620

// @f4 0x142ae1640
namespace f4m_142ae1640 {
extern float DAT_145b0697c;
extern float DAT_145b06934;

// Derives one global setting from another at startup.
void FUN_142ae1640()
{
    DAT_145b06934 = DAT_145b0697c * 30.0f;
}
}   // namespace f4m_142ae1640

// @f4 0x142ae1660
namespace f4m_142ae1660 {
extern float DAT_145b0697c;
extern float DAT_145b0696c;

// Derives one global setting from another at startup.
void FUN_142ae1660()
{
    DAT_145b0696c = DAT_145b0697c * 360.0f;
}
}   // namespace f4m_142ae1660

// @f4 0x142ae1680
namespace f4m_142ae1680 {
extern float DAT_145b0697c;
extern float DAT_145b06940;

// Derives one global setting from another at startup.
void FUN_142ae1680()
{
    DAT_145b06940 = DAT_145b0697c * 45.0f;
}
}   // namespace f4m_142ae1680

// @f4 0x142ae16a0
namespace f4m_142ae16a0 {
extern float DAT_145b0697c;
extern float DAT_145b06938;

// Derives one global setting from another at startup.
void FUN_142ae16a0()
{
    DAT_145b06938 = DAT_145b0697c * 5.0f;
}
}   // namespace f4m_142ae16a0

// @f4 0x142ae16c0
namespace f4m_142ae16c0 {
extern float DAT_145b0697c;
extern float DAT_145b0694c;

// Derives one global setting from another at startup.
void FUN_142ae16c0()
{
    DAT_145b0694c = DAT_145b0697c * 60.0f;
}
}   // namespace f4m_142ae16c0

// @f4 0x142ae16e0
namespace f4m_142ae16e0 {
extern float DAT_145b0697c;
extern float DAT_145b06970;

// Derives one global setting from another at startup.
void FUN_142ae16e0()
{
    DAT_145b06970 = DAT_145b0697c * 75.0f;
}
}   // namespace f4m_142ae16e0

// @f4 0x142ae1700
namespace f4m_142ae1700 {
extern float DAT_145b0697c;
extern float DAT_145b06960;

// Derives one global setting from another at startup.
void FUN_142ae1700()
{
    DAT_145b06960 = DAT_145b0697c * 90.0f;
}
}   // namespace f4m_142ae1700

// @f4 0x142ae1770
namespace f4m_142ae1770 {
extern float DAT_14382f5c0;
extern float DAT_145b06948;

// Derives one global setting from another at startup.
void FUN_142ae1770()
{
    DAT_145b06948 = 1.0f / DAT_14382f5c0;
}
}   // namespace f4m_142ae1770

// @f4 0x142ae1790
namespace f4m_142ae1790 {
extern float DAT_145b06948;
extern float DAT_145b069b0;
extern float DAT_145b069b4;
extern float DAT_145b069b8;

void FUN_142ae1790()
{
	DAT_145b069b0 = DAT_145b06948;
	DAT_145b069b4 = DAT_145b06948;
	DAT_145b069b8 = DAT_145b06948;
}
}   // namespace f4m_142ae1790

// @f4 0x142ae17c0
namespace f4m_142ae17c0 {
extern float DAT_14382f5c0;
extern float DAT_145b069a0;
extern float DAT_145b069a4;
extern float DAT_145b069a8;

void FUN_142ae17c0()
{
	DAT_145b069a0 = DAT_14382f5c0;
	DAT_145b069a4 = DAT_14382f5c0;
	DAT_145b069a8 = DAT_14382f5c0;
}
}   // namespace f4m_142ae17c0

// @f4 0x142ae17f0
namespace f4m_142ae17f0 {
extern unsigned char DAT_145b069c0[];
void FUN_141749080();
void FUN_1417fac80(void*, int, const char*, void (*)());

void FUN_142ae17f0()
{
    FUN_1417fac80(DAT_145b069c0, 0x14, "hasRootLevelContainer", FUN_141749080);
}
}   // namespace f4m_142ae17f0

// @f4 0x142ae1810
namespace f4m_142ae1810 {
extern unsigned char DAT_14382f720[];
extern unsigned char DAT_145b069e0[];
extern unsigned char DAT_145b06e30[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142ae1810()
{
    FUN_1414ff350(DAT_145b069e0, "hkbProjectData", DAT_145b06e30, 48, 0, 0, 0, 0, DAT_14382f720, 3, 0, 0, 0, 2);
}
}   // namespace f4m_142ae1810

// @f4 0x142ae1880
namespace f4m_142ae1880 {
extern uint64_t DAT_143833920;
extern uint64_t DAT_14382f780;

void FUN_142ae1880()
{
    DAT_14382f780 = DAT_143833920;
}
}   // namespace f4m_142ae1880

// @f4 0x142ae1890
namespace f4m_142ae1890 {
extern const char* DAT_145b06a30;
extern const char* DAT_145b06a38;
extern void* DAT_145b06a40;
extern void* DAT_145b06a48;
extern void* DAT_145b06a50;
extern unsigned __int64 DAT_145b06a58;
void* FUN_14174c610();
void FUN_14174c5e0(void* apObject);
void FUN_14174c600(void* apObject);

void FUN_142ae1890()
{
	void* pType = FUN_14174c610();
	DAT_145b06a30 = "hkbProjectData";
	DAT_145b06a38 = "!hkbProjectData";
	DAT_145b06a40 = FUN_14174c5e0;
	DAT_145b06a48 = FUN_14174c600;
	DAT_145b06a50 = pType;
	DAT_145b06a58 = 0x30;
}
}   // namespace f4m_142ae1890

// @f4 0x142ae18f0
namespace f4m_142ae18f0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_142dc3760[];
extern unsigned char DAT_145b06ab0[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142ae18f0()
{
    FUN_1414ff350(DAT_145b06ab0, "hkRootLevelContainer", 0, 16,
                  0, 0, 0, 0, DAT_142dc3760, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae18f0

// @f4 0x142ae1950
namespace f4m_142ae1950 {
extern unsigned char DAT_142dc3790[];
extern unsigned char DAT_145b06a60[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142ae1950()
{
    FUN_1414ff350(DAT_145b06a60, "hkRootLevelContainerNamedVariant", 0, 24, 0, 0, 0, 0, DAT_142dc3790, 3, 0, 0, 0, 1);
}
}   // namespace f4m_142ae1950

// @f4 0x142ae19c0
namespace f4m_142ae19c0 {
extern unsigned char DAT_145b06b10[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142ae19c0()
{
    FUN_1414ff350(DAT_145b06b10, "hkOstream", 0, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae19c0

// @f4 0x142ae1a20
namespace f4m_142ae1a20 {
struct GlobalObject;
extern GlobalObject DAT_145b06b70;
void FUN_1418e4b20(GlobalObject* object);
void FUN_142bfca70();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142ae1a20()
{
    FUN_1418e4b20(&DAT_145b06b70);
    return FUN_142936bcc(FUN_142bfca70);
}
}   // namespace f4m_142ae1a20

// @f4 0x142ae1a40
namespace f4m_142ae1a40 {
void DAT_142bfca80();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14382f9d8 is statically initialised with the ErrorCommandDispatcher vtable)
// Registers the exit-time destructor of that ErrorCommandDispatcher object.
int RegisterExitDestructor_ErrorCommandDispatcher()
{
    return FUN_142936bcc(DAT_142bfca80);
}
}   // namespace f4m_142ae1a40

// @f4 0x142ae1a50
namespace f4m_142ae1a50 {
extern __m128 DAT_145b06dc0;

// Static initializer: all four lanes of the vector constant hold 0.0002f.
void FUN_142ae1a50()
{
    float value = 0.0002f;
    __m128 v = _mm_load_ss(&value);
    DAT_145b06dc0 = _mm_shuffle_ps(v, v, 0);
}
}   // namespace f4m_142ae1a50

// @f4 0x142ae1a70
namespace f4m_142ae1a70 {
// src: Havok hkVector4 / hkIntVector
struct hkVector4_142ae1a70
{
    __m128 quad;
};

struct hkIntVector_142ae1a70
{
    __m128i quad;
};

extern const hkVector4_142ae1a70 DAT_145b06dc0;
extern hkIntVector_142ae1a70     DAT_145b06dd0;

// Static initialiser: copies a constant vector into its integer twin.
void FUN_142ae1a70()
{
    *reinterpret_cast<hkVector4_142ae1a70*>(&DAT_145b06dd0) = DAT_145b06dc0;
}
}   // namespace f4m_142ae1a70

// @f4 0x142ae1a80
namespace f4m_142ae1a80 {
extern unsigned char DAT_142dc6370[];
extern unsigned char DAT_145b06de0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae1a80()
{
    FUN_1414ff350(DAT_145b06de0, "hkCompressedMassProperties", 0, 32, 0, 0, 0, 0, DAT_142dc6370, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142ae1a80

// @f4 0x142ae1ae0
namespace f4m_142ae1ae0 {
extern unsigned char DAT_142dc64b0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b07be0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae1ae0()
{
    FUN_1414ff350(DAT_145b06e30, "hkReferencedObject", DAT_145b07be0, 16, 0, 0, 0, 0, DAT_142dc64b0, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae1ae0

// @f4 0x142ae1b50
namespace f4m_142ae1b50 {
extern const char* DAT_145b06e80;
extern const char* DAT_145b06e88;
extern void* DAT_145b06e90;
extern void* DAT_145b06e98;
extern void* DAT_145b06ea0;
extern unsigned __int64 DAT_145b06ea8;
void* FUN_1417b9d70();
void FUN_1417b9d40(void* apObject);
void FUN_1417b9d60(void* apObject);

void FUN_142ae1b50()
{
	void* pType = FUN_1417b9d70();
	DAT_145b06e80 = "hkReferencedObject";
	DAT_145b06e88 = "!hkReferencedObject";
	DAT_145b06e90 = FUN_1417b9d40;
	DAT_145b06e98 = FUN_1417b9d60;
	DAT_145b06ea0 = pType;
	DAT_145b06ea8 = 0x10;
}
}   // namespace f4m_142ae1b50

// @f4 0x142ae1bb0
namespace f4m_142ae1bb0 {
extern unsigned char DAT_142dc6520[];
extern unsigned char DAT_142dc6568[];
extern unsigned char DAT_145b06f00[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142ae1bb0()
{
    FUN_1414ff350(DAT_145b06f00, "hkRefCountedProperties", 0, 16, 0, 0, DAT_142dc6568, 1, DAT_142dc6520, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142ae1bb0

// @f4 0x142ae1c20
namespace f4m_142ae1c20 {
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

class hkClass
{
public:
    hkClass* FUN_1414ff350(const char* name, const hkClass* parent, int size, const hkClass** interfaces,
                           int interfaceCount, const hkClassEnum* enums, int enumCount,
                           const hkClassMember* members, int memberCount, const void* defaults,
                           const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);
};

extern hkClass DAT_145b06eb0;
extern const hkClassMember DAT_142dc6590[];

// Builds the reflection class for hkRefCountedPropertiesEntry: 16 bytes, three members, no parent.
void FUN_142ae1c20()
{
    DAT_145b06eb0.FUN_1414ff350("hkRefCountedPropertiesEntry", 0, 16, 0, 0, 0, 0, DAT_142dc6590, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142ae1c20

// @f4 0x142ae1c80
namespace f4m_142ae1c80 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_142dc6740[];
extern unsigned char DAT_145b06f50[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142ae1c80()
{
    FUN_1414ff350(DAT_145b06f50, "hknpCollisionDispatchType", 0, 1,
                  0, 0, DAT_142dc6740, 1, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae1c80

// @f4 0x142ae1ce0
namespace f4m_142ae1ce0 {
extern char DAT_145b06fa0;
extern char DAT_142dc6768;
void FUN_1414ff350(void *registry, const char *name, void *parent, int count, void *data,
                   int flags, void *items, int itemCount, void *attributes, int attributeCount,
                   void *defaults, void *interfaces, int version, int reserved);

void FUN_142ae1ce0()
{
    FUN_1414ff350(&DAT_145b06fa0, "hknpShapeType", 0, 1, 0, 0, &DAT_142dc6768,
                  1, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae1ce0

// @f4 0x142ae1d40
namespace f4m_142ae1d40 {
extern unsigned char DAT_142dc6de0[];
extern unsigned char DAT_145b02a90[];
extern unsigned char DAT_145b06ff0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae1d40()
{
    FUN_1414ff350(DAT_145b06ff0, "hknpCompositeShape", DAT_145b02a90, 96, 0, 0, 0, 0, DAT_142dc6de0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae1d40

// @f4 0x142ae1db0
namespace f4m_142ae1db0 {
typedef void (*Callback)();

extern const char* DAT_145b07040;
extern const char* DAT_145b07048;
extern Callback DAT_145b07050;
extern char* DAT_145b07058;
extern void* DAT_145b07060;
extern uint64_t DAT_145b07068;

extern char DAT_1417c2670;
void* FUN_1417c2680();
void FUN_1417c2630();

// Registers a type descriptor: names, callback, data pointer, parent and size.
void FUN_142ae1db0() {
    void* parent = FUN_1417c2680();
    DAT_145b07040 = "hknpCompositeShape";
    DAT_145b07048 = "!hknpCompositeShape";
    DAT_145b07050 = FUN_1417c2630;
    DAT_145b07058 = &DAT_1417c2670;
    DAT_145b07060 = parent;
    DAT_145b07068 = 0x60;
}
}   // namespace f4m_142ae1db0

// @f4 0x142ae1e10
namespace f4m_142ae1e10 {
extern uint32_t DAT_143830480;
extern uint8_t DAT_142bfca90;
void FUN_142936bcc(uint32_t*);

void FUN_142ae1e10()
{
    uint32_t oldValue;
    do {
        oldValue = DAT_143830480;
    } while (_InterlockedCompareExchange((long*)&DAT_143830480, (oldValue & 0xFFFF) | 0x180000, oldValue) != oldValue);

    FUN_142936bcc((uint32_t*)&DAT_142bfca90);
}
}   // namespace f4m_142ae1e10

// @f4 0x142ae1e50
namespace f4m_142ae1e50 {
extern "C" {
    extern void* DAT_145b06c80;
    extern void* DAT_143830b10;
    extern float DAT_143830b00;
}

void FUN_142ae1e50() {
    void* temp = DAT_145b06c80;
    DAT_143830b10 = temp;
    DAT_145b06c80 = (void*)&DAT_143830b00;
}
}   // namespace f4m_142ae1e50

// @f4 0x142ae1e70
namespace f4m_142ae1e70 {
extern int32_t DAT_142dca318;
extern bool    DAT_143830bfd;

// Static initialiser: whether the configured mode is 1.
void FUN_142ae1e70()
{
    DAT_143830bfd = DAT_142dca318 == 1;
}
}   // namespace f4m_142ae1e70

// @f4 0x142ae1e80
namespace f4m_142ae1e80 {
extern "C" {
    extern void* DAT_145b06c80;
    extern void* DAT_143830c10;
    extern float DAT_143830c00;
}

void FUN_142ae1e80() {
    void* temp = DAT_145b06c80;
    DAT_143830c10 = temp;
    DAT_145b06c80 = (void*)&DAT_143830c00;
}
}   // namespace f4m_142ae1e80

// @f4 0x142ae1ea0
namespace f4m_142ae1ea0 {
void FUN_142bfcab0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ae1ea0()
{
    FUN_142936bcc(FUN_142bfcab0);
}
}   // namespace f4m_142ae1ea0

// @f4 0x142ae1eb0
namespace f4m_142ae1eb0 {
extern "C" {
    extern void* DAT_145b06c80;
    extern void* DAT_143830ce8;
    extern float DAT_143830cd8;
}

void FUN_142ae1eb0() {
    void* temp = DAT_145b06c80;
    DAT_143830ce8 = temp;
    DAT_145b06c80 = (void*)&DAT_143830cd8;
}
}   // namespace f4m_142ae1eb0

// @f4 0x142ae1ed0
namespace f4m_142ae1ed0 {
extern "C" {
    extern void* DAT_145b06c80;
    extern void* DAT_143830d38;
    extern float DAT_143830d28;
}

void FUN_142ae1ed0() {
    void* temp = DAT_145b06c80;
    DAT_143830d38 = temp;
    DAT_145b06c80 = (void*)&DAT_143830d28;
}
}   // namespace f4m_142ae1ed0

// @f4 0x142ae1ef0
namespace f4m_142ae1ef0 {
extern "C" {
    extern void* DAT_145b06c80;
    extern void* DAT_143830d58;
    extern float DAT_143830d48;
}

void FUN_142ae1ef0() {
    void* temp = DAT_145b06c80;
    DAT_143830d58 = temp;
    DAT_145b06c80 = (void*)&DAT_143830d48;
}
}   // namespace f4m_142ae1ef0

// @f4 0x142ae1f10
namespace f4m_142ae1f10 {
extern "C" {
    extern void* DAT_145b06c80;
    extern void* DAT_143830d78;
    extern float DAT_143830d68;
}

void FUN_142ae1f10() {
    void* temp = DAT_145b06c80;
    DAT_143830d78 = temp;
    DAT_145b06c80 = (void*)&DAT_143830d68;
}
}   // namespace f4m_142ae1f10

// @f4 0x142ae1f30
namespace f4m_142ae1f30 {
extern __m128 DAT_145b07100;

// Static initializer: all four lanes of the vector constant hold 0.0001f.
void FUN_142ae1f30()
{
    float value = 0.0001f;
    __m128 v = _mm_load_ss(&value);
    DAT_145b07100 = _mm_shuffle_ps(v, v, 0);
}
}   // namespace f4m_142ae1f30

// @f4 0x142ae1f50
namespace f4m_142ae1f50 {
void FUN_142bfcad0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ae1f50()
{
    FUN_142936bcc(FUN_142bfcad0);
}
}   // namespace f4m_142ae1f50

// @f4 0x142ae1f60
namespace f4m_142ae1f60 {
extern float DAT_145b0711c;
extern float DAT_145b07118;

// Derives one global setting from another at startup.
void FUN_142ae1f60()
{
    DAT_145b07118 = DAT_145b0711c * 15.0f;
}
}   // namespace f4m_142ae1f60

// @f4 0x142ae1f80
namespace f4m_142ae1f80 {
extern float DAT_14383166c;
extern float DAT_145b0711c;

void FUN_142ae1f80()
{
    DAT_145b0711c = DAT_14383166c;
}
}   // namespace f4m_142ae1f80

// @f4 0x142ae1fa0
namespace f4m_142ae1fa0 {
extern unsigned char DAT_145b07128[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ae1fa0()
{
	FUN_1414a5bf0(DAT_145b07128, 0);
}
}   // namespace f4m_142ae1fa0

// @f4 0x142ae1fb0
namespace f4m_142ae1fb0 {
extern float DAT_145b07118;
extern float DAT_145b07120;

void FUN_142ae1fb0()
{
    DAT_145b07120 = DAT_145b07118;
}
}   // namespace f4m_142ae1fb0

// @f4 0x142ae1fd0
namespace f4m_142ae1fd0 {
extern __m128 DAT_145b07130;

// Static initializer: all four lanes of the vector constant hold 0.0001f.
void FUN_142ae1fd0()
{
    float value = 0.0001f;
    __m128 v = _mm_load_ss(&value);
    DAT_145b07130 = _mm_shuffle_ps(v, v, 0);
}
}   // namespace f4m_142ae1fd0

// @f4 0x142ae1ff0
namespace f4m_142ae1ff0 {
extern unsigned char DAT_142dccfd0[];
extern unsigned char DAT_145b06ff0[];
extern unsigned char DAT_145b07140[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142ae1ff0()
{
    FUN_1414ff350(DAT_145b07140, "hknpCompoundShape", DAT_145b06ff0, 192, 0, 0, 0, 0, DAT_142dccfd0, 4, 0, 0, 0, 2);
}
}   // namespace f4m_142ae1ff0
