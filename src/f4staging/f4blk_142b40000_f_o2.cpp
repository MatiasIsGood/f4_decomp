// src/f4staging/f4blk_142b40000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b4f4e0
namespace f4m_142b4f4e0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146733080;
extern TypeInfo DAT_145c08ec0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSClearZNode type by name.  src: STRING "BSClearZNode"
void FUN_142b4f4e0()
{
    FUN_141ba6400(&DAT_146733080, "BSClearZNode", &DAT_145c08ec0);
}
}   // namespace f4m_142b4f4e0

// @f4 0x142b4f500
namespace f4m_142b4f500 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146733090;
extern TypeInfo DAT_145c0a4f0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSFogProperty type by name.  src: STRING "BSFogProperty"
void FUN_142b4f500()
{
    FUN_141ba6400(&DAT_146733090, "BSFogProperty", &DAT_145c0a4f0);
}
}   // namespace f4m_142b4f500

// @f4 0x142b4f520
namespace f4m_142b4f520 {
// src: reasoned name (thin registration thunk: forwards the address of a
// callback object/function to a registrar)
void FUN_142936bcc(void (*callback)());
void FUN_142c0b5f0();

void FUN_142b4f520()
{
    FUN_142936bcc(FUN_142c0b5f0);
}
}   // namespace f4m_142b4f520

// @f4 0x142b4f530
namespace f4m_142b4f530 {
void FUN_142936bcc(void* object);
extern char DAT_142c0b600;

void FUN_142b4f530()
{
    FUN_142936bcc(&DAT_142c0b600);
}
}   // namespace f4m_142b4f530

// @f4 0x142b4f5c0
namespace f4m_142b4f5c0 {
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
extern Setting DAT_1438cad88;   // INISetting "iMaxNumberOfCubemapsPerFrame:Display"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c0b670();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iMaxNumberOfCubemapsPerFrame:Display": registers it with the INISettingCollection.
// src: STRING "iMaxNumberOfCubemapsPerFrame:Display" (the key of the setting at DAT_1438cad88)
void InitINISetting_iMaxNumberOfCubemapsPerFrame_Display()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438cad88);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c0b670);
}
}   // namespace f4m_142b4f5c0

// @f4 0x142b4f640
namespace f4m_142b4f640 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146733118;
extern TypeInfo DAT_145c0a0f0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSInstanceGroup type by name.  src: STRING "BSInstanceGroup"
void FUN_142b4f640()
{
    FUN_141ba6400(&DAT_146733118, "BSInstanceGroup", &DAT_145c0a0f0);
}
}   // namespace f4m_142b4f640

// @f4 0x142b4f660
namespace f4m_142b4f660 {
class BSFixedString;

extern BSFixedString DAT_146733138;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c0b6d0();

// src: The initializer's string literal supplies the name.
void InitializeECEDFixedString()
{
    FUN_141b41d40(&DAT_146733138, "ECED");
    FUN_142936bcc(FUN_142c0b6d0);
}
}   // namespace f4m_142b4f660

// @f4 0x142b4f690
namespace f4m_142b4f690 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146733128;
extern TypeInfo DAT_145c0a4e0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSEyeCenterExtraData type by name.  src: STRING "BSEyeCenterExtraData"
void FUN_142b4f690()
{
    FUN_141ba6400(&DAT_146733128, "BSEyeCenterExtraData", &DAT_145c0a4e0);
}
}   // namespace f4m_142b4f690

// @f4 0x142b4f6b0
namespace f4m_142b4f6b0 {
void FUN_142936bcc(void (*)());
void FUN_142c0b6e0();

void FUN_142b4f6b0()
{
    FUN_142936bcc(FUN_142c0b6e0);
}
}   // namespace f4m_142b4f6b0

// @f4 0x142b4f6c0
namespace f4m_142b4f6c0 {
void FUN_142936bcc(void* object);
extern char DAT_142c0b6f0;

void FUN_142b4f6c0()
{
    FUN_142936bcc(&DAT_142c0b6f0);
}
}   // namespace f4m_142b4f6c0

// @f4 0x142b4f6d0
namespace f4m_142b4f6d0 {
void FUN_142936bcc(void (*)());
void FUN_142c0b700();

void FUN_142b4f6d0()
{
    FUN_142936bcc(FUN_142c0b700);
}
}   // namespace f4m_142b4f6d0

// @f4 0x142b4f6e0
namespace f4m_142b4f6e0 {
extern void *DAT_145a73890;
extern void (*DAT_142c17798)(void *object, uint64_t index);

void FUN_142b4f6e0() { DAT_142c17798(&DAT_145a73890, 0); }
}   // namespace f4m_142b4f6e0

// @f4 0x142b4f700
namespace f4m_142b4f700 {
extern float DAT_1467331ac;
extern float DAT_142c52e94;
extern float DAT_146733170;

void FUN_142b4f700()
{
	DAT_146733170 = DAT_142c52e94 * DAT_1467331ac;
}
}   // namespace f4m_142b4f700

// @f4 0x142b4f720
namespace f4m_142b4f720 {
extern float DAT_1467331ac;
extern float DAT_142c5617c;
extern float DAT_146733154;

void FUN_142b4f720()
{
	DAT_146733154 = DAT_142c5617c * DAT_1467331ac;
}
}   // namespace f4m_142b4f720

// @f4 0x142b4f740
namespace f4m_142b4f740 {
extern float DAT_1467331ac;
extern float DAT_142d39f80;
extern float DAT_146733188;

void FUN_142b4f740()
{
	DAT_146733188 = DAT_142d39f80 * DAT_1467331ac;
}
}   // namespace f4m_142b4f740

// @f4 0x142b4f760
namespace f4m_142b4f760 {
extern float DAT_1467331ac;
extern float DAT_142d2bb88;
extern float DAT_14673318c;

void FUN_142b4f760()
{
	DAT_14673318c = DAT_142d2bb88 * DAT_1467331ac;
}
}   // namespace f4m_142b4f760

// @f4 0x142b4f780
namespace f4m_142b4f780 {
extern float DAT_1467331ac;
extern float DAT_142c494e8;
extern float DAT_146733164;

void FUN_142b4f780()
{
	DAT_146733164 = DAT_142c494e8 * DAT_1467331ac;
}
}   // namespace f4m_142b4f780

// @f4 0x142b4f7a0
namespace f4m_142b4f7a0 {
extern float DAT_1467331ac;
extern float DAT_142c54434;
extern float DAT_146733168;

void FUN_142b4f7a0()
{
	DAT_146733168 = DAT_142c54434 * DAT_1467331ac;
}
}   // namespace f4m_142b4f7a0

// @f4 0x142b4f7c0
namespace f4m_142b4f7c0 {
extern float DAT_1438cae8c;
extern float DAT_1467331ac;

void FUN_142b4f7c0()
{
    DAT_1467331ac = DAT_1438cae8c;
}
}   // namespace f4m_142b4f7c0

// @f4 0x142b4f7e0
namespace f4m_142b4f7e0 {
extern float DAT_1467331ac;
extern float DAT_142c97380;
extern float DAT_14673316c;

void FUN_142b4f7e0()
{
	DAT_14673316c = DAT_142c97380 * DAT_1467331ac;
}
}   // namespace f4m_142b4f7e0

// @f4 0x142b4f800
namespace f4m_142b4f800 {
extern float DAT_1467331ac;
extern float DAT_142c6756c;
extern float DAT_14673314c;

void FUN_142b4f800()
{
	DAT_14673314c = DAT_142c6756c * DAT_1467331ac;
}
}   // namespace f4m_142b4f800

// @f4 0x142b4f820
namespace f4m_142b4f820 {
extern float DAT_1467331ac;
extern float DAT_142c66a6c;
extern float DAT_146733180;

void FUN_142b4f820()
{
	DAT_146733180 = DAT_142c66a6c * DAT_1467331ac;
}
}   // namespace f4m_142b4f820

// @f4 0x142b4f840
namespace f4m_142b4f840 {
extern float DAT_1467331ac;
extern float DAT_142c9737c;
extern float DAT_146733158;

void FUN_142b4f840()
{
	DAT_146733158 = DAT_142c9737c * DAT_1467331ac;
}
}   // namespace f4m_142b4f840

// @f4 0x142b4f860
namespace f4m_142b4f860 {
extern float DAT_1467331ac;
extern float DAT_142c4b1b8;
extern float DAT_146733150;

void FUN_142b4f860()
{
	DAT_146733150 = DAT_142c4b1b8 * DAT_1467331ac;
}
}   // namespace f4m_142b4f860

// @f4 0x142b4f880
namespace f4m_142b4f880 {
extern float DAT_1467331ac;
extern float DAT_142c4b1c0;
extern float DAT_146733160;

void FUN_142b4f880()
{
	DAT_146733160 = DAT_142c4b1c0 * DAT_1467331ac;
}
}   // namespace f4m_142b4f880

// @f4 0x142b4f8a0
namespace f4m_142b4f8a0 {
extern float DAT_1467331ac;
extern float DAT_142d2bb84;
extern float DAT_146733184;

void FUN_142b4f8a0()
{
	DAT_146733184 = DAT_142d2bb84 * DAT_1467331ac;
}
}   // namespace f4m_142b4f8a0

// @f4 0x142b4f8c0
namespace f4m_142b4f8c0 {
extern float DAT_1467331ac;
extern float DAT_142c4cd98;
extern float DAT_146733174;

void FUN_142b4f8c0()
{
	DAT_146733174 = DAT_142c4cd98 * DAT_1467331ac;
}
}   // namespace f4m_142b4f8c0

// @f4 0x142b4f930
namespace f4m_142b4f930 {
void FUN_142936bcc(void* object);
extern char DAT_142c0b710;

void FUN_142b4f930()
{
    FUN_142936bcc(&DAT_142c0b710);
}
}   // namespace f4m_142b4f930

// @f4 0x142b4f940
namespace f4m_142b4f940 {
void FUN_142936bcc(void* object);
extern char DAT_142c0b720;

void FUN_142b4f940()
{
    FUN_142936bcc(&DAT_142c0b720);
}
}   // namespace f4m_142b4f940

// @f4 0x142b4f950
namespace f4m_142b4f950 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_1467331c0;
extern TypeInfo DAT_145c0a160;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMeshLODTriShape type by name.  src: STRING "BSMeshLODTriShape"
void FUN_142b4f950()
{
    FUN_141ba6400(&DAT_1467331c0, "BSMeshLODTriShape", &DAT_145c0a160);
}
}   // namespace f4m_142b4f950

// @f4 0x142b4fa40
namespace f4m_142b4fa40 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_1467331d0;
extern TypeInfo DAT_145c0a160;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiIndexTriShape type by name.  src: STRING "BSMultiIndexTriShape"
void FUN_142b4fa40()
{
    FUN_141ba6400(&DAT_1467331d0, "BSMultiIndexTriShape", &DAT_145c0a160);
}
}   // namespace f4m_142b4fa40

// @f4 0x142b4fa60
namespace f4m_142b4fa60 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_1467331e0;
extern TypeInfo DAT_146099ff8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSOrderedNode type by name.  src: STRING "BSOrderedNode"
void FUN_142b4fa60()
{
    FUN_141ba6400(&DAT_1467331e0, "BSOrderedNode", &DAT_146099ff8);
}
}   // namespace f4m_142b4fa60

// @f4 0x142b4fa80
namespace f4m_142b4fa80 {
void FUN_142936bcc(void* object);
extern char DAT_142c0b7c0;

void FUN_142b4fa80()
{
    FUN_142936bcc(&DAT_142c0b7c0);
}
}   // namespace f4m_142b4fa80

// @f4 0x142b4fb60
namespace f4m_142b4fb60 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146733260;
extern TypeInfo DAT_145c0bd28;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLightingShaderPropertyFloatController type by name.  src: STRING "BSLightingShaderPropertyFloatController"
void FUN_142b4fb60()
{
    FUN_141ba6400(&DAT_146733260, "BSLightingShaderPropertyFloatController", &DAT_145c0bd28);
}
}   // namespace f4m_142b4fb60

// @f4 0x142b4fb80
namespace f4m_142b4fb80 {
void FUN_142936bcc(void* object);
extern char DAT_142c0b860;

void FUN_142b4fb80()
{
    FUN_142936bcc(&DAT_142c0b860);
}
}   // namespace f4m_142b4fb80

// @f4 0x142b4fb90
namespace f4m_142b4fb90 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146733278;
extern TypeInfo DAT_145c0bd28;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLightingShaderPropertyUShortController type by name.  src: STRING "BSLightingShaderPropertyUShortController"
void FUN_142b4fb90()
{
    FUN_141ba6400(&DAT_146733278, "BSLightingShaderPropertyUShortController", &DAT_145c0bd28);
}
}   // namespace f4m_142b4fb90

// @f4 0x142b4fbb0
namespace f4m_142b4fbb0 {
void FUN_142936bcc(void* object);
extern char DAT_142c0b870;

void FUN_142b4fbb0()
{
    FUN_142936bcc(&DAT_142c0b870);
}
}   // namespace f4m_142b4fbb0

// @f4 0x142b4fbc0
namespace f4m_142b4fbc0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146733290;
extern TypeInfo DAT_145c0bd18;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLightingShaderPropertyColorController type by name.  src: STRING "BSLightingShaderPropertyColorController"
void FUN_142b4fbc0()
{
    FUN_141ba6400(&DAT_146733290, "BSLightingShaderPropertyColorController", &DAT_145c0bd18);
}
}   // namespace f4m_142b4fbc0

// @f4 0x142b4fbe0
namespace f4m_142b4fbe0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_1467332c8;
extern TypeInfo DAT_145c0bd28;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSEffectShaderPropertyFloatController type by name.  src: STRING "BSEffectShaderPropertyFloatController"
void FUN_142b4fbe0()
{
    FUN_141ba6400(&DAT_1467332c8, "BSEffectShaderPropertyFloatController", &DAT_145c0bd28);
}
}   // namespace f4m_142b4fbe0

// @f4 0x142b4fc00
namespace f4m_142b4fc00 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_1467332e0;
extern TypeInfo DAT_145c0bd18;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSEffectShaderPropertyColorController type by name.  src: STRING "BSEffectShaderPropertyColorController"
void FUN_142b4fc00()
{
    FUN_141ba6400(&DAT_1467332e0, "BSEffectShaderPropertyColorController", &DAT_145c0bd18);
}
}   // namespace f4m_142b4fc00

// @f4 0x142b4fc20
namespace f4m_142b4fc20 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_1467332f0;
extern TypeInfo DAT_145c0bd28;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSNiAlphaPropertyTestRefController type by name.  src: STRING "BSNiAlphaPropertyTestRefController"
void FUN_142b4fc20()
{
    FUN_141ba6400(&DAT_1467332f0, "BSNiAlphaPropertyTestRefController", &DAT_145c0bd28);
}
}   // namespace f4m_142b4fc20

// @f4 0x142b4fc40
namespace f4m_142b4fc40 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146733300;
extern TypeInfo DAT_145c0bf10;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysSimpleColorModifier type by name.  src: STRING "BSPSysSimpleColorModifier"
void FUN_142b4fc40()
{
    FUN_141ba6400(&DAT_146733300, "BSPSysSimpleColorModifier", &DAT_145c0bf10);
}
}   // namespace f4m_142b4fc40

// @f4 0x142b4fc60
namespace f4m_142b4fc60 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146733310;
extern TypeInfo DAT_145c0bf10;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysLODModifier type by name.  src: STRING "BSPSysLODModifier"
void FUN_142b4fc60()
{
    FUN_141ba6400(&DAT_146733310, "BSPSysLODModifier", &DAT_145c0bf10);
}
}   // namespace f4m_142b4fc60

// @f4 0x142b4fc80
namespace f4m_142b4fc80 {
struct GlobalObject;
extern GlobalObject DAT_146733340;
void FUN_14282c200(GlobalObject* object);
void FUN_142c0b880();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142b4fc80()
{
    FUN_14282c200(&DAT_146733340);
    return FUN_142936bcc(FUN_142c0b880);
}
}   // namespace f4m_142b4fc80

// @f4 0x142b4fef0
namespace f4m_142b4fef0 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_146733420;
extern float DAT_146733424;
extern float DAT_146733428;

void FUN_142b4fef0()
{
    DAT_146733420 = DAT_145c08da0;
    DAT_146733424 = DAT_145c08da4;
    DAT_146733428 = DAT_145c08da8;
}
}   // namespace f4m_142b4fef0

// @f4 0x142b4ff30
namespace f4m_142b4ff30 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_146733410;
extern float DAT_146733414;
extern float DAT_146733418;

void FUN_142b4ff30()
{
    DAT_146733410 = DAT_145c08da0;
    DAT_146733414 = DAT_145c08da4;
    DAT_146733418 = DAT_145c08da8;
}
}   // namespace f4m_142b4ff30
