// src/f4staging/f4blk_142af0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142af4000
namespace f4m_142af4000 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0c388;
extern TypeInfo DAT_145c0be60;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysVolumeEmitter type by name.  src: STRING "NiPSysVolumeEmitter"
void FUN_142af4000()
{
    FUN_141ba6400(&DAT_145c0c388, "NiPSysVolumeEmitter", &DAT_145c0be60);
}
}   // namespace f4m_142af4000

// @f4 0x142af4070
namespace f4m_142af4070 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0c3a0;
extern TypeInfo DAT_145c0bef8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysModifierFloatCtlr type by name.  src: STRING "NiPSysModifierFloatCtlr"
void FUN_142af4070()
{
    FUN_141ba6400(&DAT_145c0c3a0, "NiPSysModifierFloatCtlr", &DAT_145c0bef8);
}
}   // namespace f4m_142af4070

// @f4 0x142af40e0
namespace f4m_142af40e0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0c3b8;
extern TypeInfo DAT_145c0bf10;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysFieldModifier type by name.  src: STRING "NiPSysFieldModifier"
void FUN_142af40e0()
{
    FUN_141ba6400(&DAT_145c0c3b8, "NiPSysFieldModifier", &DAT_145c0bf10);
}
}   // namespace f4m_142af40e0

// @f4 0x142af4150
namespace f4m_142af4150 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0c3d0;
extern TypeInfo DAT_145c0bef8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysModifierBoolCtlr type by name.  src: STRING "NiPSysModifierBoolCtlr"
void FUN_142af4150()
{
    FUN_141ba6400(&DAT_145c0c3d0, "NiPSysModifierBoolCtlr", &DAT_145c0bef8);
}
}   // namespace f4m_142af4150

// @f4 0x142af41c0
namespace f4m_142af41c0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0c3e8;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysCollider type by name.  src: STRING "NiPSysCollider"
void FUN_142af41c0()
{
    FUN_141ba6400(&DAT_145c0c3e8, "NiPSysCollider", &DAT_145c08e80);
}
}   // namespace f4m_142af41c0

// @f4 0x142af4230
namespace f4m_142af4230 {
void FUN_142bfe2d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142af4230()
{
    FUN_142936bcc(FUN_142bfe2d0);
}
}   // namespace f4m_142af4230

// @f4 0x142af4240
namespace f4m_142af4240 {
extern unsigned char DAT_145c0c408[];
void FUN_141b6f0e0(void*, const char*);

void FUN_142af4240()
{
    FUN_141b6f0e0(DAT_145c0c408, ".csg");
}
}   // namespace f4m_142af4240

// @f4 0x142af4260
namespace f4m_142af4260 {
struct FixedString
{
    const char* text;
};

extern FixedString DAT_145c0c3f8;
void FUN_141b6f0e0(FixedString* destination, const char* text);

void FUN_142af4260()
{
    return FUN_141b6f0e0(&DAT_145c0c3f8, ".psg");
}
}   // namespace f4m_142af4260

// @f4 0x142af4280
namespace f4m_142af4280 {
void FUN_142bfe2e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142af4280()
{
    FUN_142936bcc(FUN_142bfe2e0);
}
}   // namespace f4m_142af4280

// @f4 0x142af4290
namespace f4m_142af4290 {
void FUN_142bfe2f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142af4290()
{
    FUN_142936bcc(FUN_142bfe2f0);
}
}   // namespace f4m_142af4290

// @f4 0x142af42a0
namespace f4m_142af42a0 {
extern unsigned char DAT_145e4fcc8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bfe300();

void FUN_142af42a0()
{
    FUN_141b41d40(DAT_145e4fcc8, "Meshes\\Marker_Error.NIF");
    FUN_142936bcc(FUN_142bfe300);
}
}   // namespace f4m_142af42a0

// @f4 0x142af42d0
namespace f4m_142af42d0 {
extern unsigned char DAT_145e4fcb8[];
void FUN_141b6f0e0(void*, const char*);

void FUN_142af42d0()
{
    FUN_141b6f0e0(DAT_145e4fcb8, ".nif");
}
}   // namespace f4m_142af42d0

// @f4 0x142af42f0
namespace f4m_142af42f0 {
extern unsigned char DAT_145e4fcd0[];
void FUN_141b6f0e0(void*, const char*);

void FUN_142af42f0()
{
    FUN_141b6f0e0(DAT_145e4fcd0, ".nif");
}
}   // namespace f4m_142af42f0

// @f4 0x142af4310
namespace f4m_142af4310 {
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
extern Setting DAT_14384d110;   // INISetting "bForbidNifErrorMarkers:General"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bfe310();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bForbidNifErrorMarkers:General": registers it with the INISettingCollection.
// src: STRING "bForbidNifErrorMarkers:General" (the key of the setting at DAT_14384d110)
void InitINISetting_bForbidNifErrorMarkers_General()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14384d110);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bfe310);
}
}   // namespace f4m_142af4310

// @f4 0x142af43a0
namespace f4m_142af43a0 {
extern unsigned char DAT_145efe570[];
void FUN_141b6f0e0(void*, const char*);

void FUN_142af43a0()
{
    FUN_141b6f0e0(DAT_145efe570, ".bgem");
}
}   // namespace f4m_142af43a0

// @f4 0x142af43c0
namespace f4m_142af43c0 {
extern unsigned char DAT_145efe560[];
void FUN_141b6f0e0(void*, const char*);

void FUN_142af43c0()
{
    FUN_141b6f0e0(DAT_145efe560, ".bgsm");
}
}   // namespace f4m_142af43c0

// @f4 0x142af43e0
namespace f4m_142af43e0 {
void FUN_142bfe390();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142af43e0()
{
    FUN_142936bcc(FUN_142bfe390);
}
}   // namespace f4m_142af43e0

// @f4 0x142af45e0
namespace f4m_142af45e0 {
extern unsigned char DAT_145c08e80;
extern unsigned char DAT_145fff0a8;
extern void FUN_141ba6400(void* registration, const char* name, void* type);
// src: executable string BSMultiBound identifies the registered type.
void RegisterBSMultiBoundType()
{
    FUN_141ba6400(&DAT_145fff0a8, "BSMultiBound", &DAT_145c08e80);
}
}   // namespace f4m_142af45e0

// @f4 0x142af4600
namespace f4m_142af4600 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145fff0b8;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiBoundRoom type by name.  src: STRING "BSMultiBoundRoom"
void FUN_142af4600()
{
    FUN_141ba6400(&DAT_145fff0b8, "BSMultiBoundRoom", &DAT_145c08e80);
}
}   // namespace f4m_142af4600

// @f4 0x142af4620
namespace f4m_142af4620 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145fff0c8;
extern TypeInfo DAT_146098d10;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiBoundAABB type by name.  src: STRING "BSMultiBoundAABB"
void FUN_142af4620()
{
    FUN_141ba6400(&DAT_145fff0c8, "BSMultiBoundAABB", &DAT_146098d10);
}
}   // namespace f4m_142af4620

// @f4 0x142af4640
namespace f4m_142af4640 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145fff0d8;
extern TypeInfo DAT_145fff0c8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiBoundOBB type by name.  src: STRING "BSMultiBoundOBB"
void FUN_142af4640()
{
    FUN_141ba6400(&DAT_145fff0d8, "BSMultiBoundOBB", &DAT_145fff0c8);
}
}   // namespace f4m_142af4640

// @f4 0x142af4660
namespace f4m_142af4660 {
class BSFixedString;

extern BSFixedString DAT_145fff0f8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bfe4e0();

// src: The initializer's string literal supplies the name.
void InitializeBSXFixedString()
{
    FUN_141b41d40(&DAT_145fff0f8, "BSX");
    FUN_142936bcc(FUN_142bfe4e0);
}
}   // namespace f4m_142af4660

// @f4 0x142af4690
namespace f4m_142af4690 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145fff0e8;
extern TypeInfo DAT_145c0a130;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSXFlags type by name.  src: STRING "BSXFlags"
void FUN_142af4690()
{
    FUN_141ba6400(&DAT_145fff0e8, "BSXFlags", &DAT_145c0a130);
}
}   // namespace f4m_142af4690

// @f4 0x142af46b0
namespace f4m_142af46b0 {
void FUN_142bfe4f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142af46b0()
{
    FUN_142936bcc(FUN_142bfe4f0);
}
}   // namespace f4m_142af46b0

// @f4 0x142af46c0
namespace f4m_142af46c0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145fff100;
extern TypeInfo DAT_146099ff8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSValueNode type by name.  src: STRING "BSValueNode"
void FUN_142af46c0()
{
    FUN_141ba6400(&DAT_145fff100, "BSValueNode", &DAT_146099ff8);
}
}   // namespace f4m_142af46c0

// @f4 0x142af46e0
namespace f4m_142af46e0 {
void FUN_142bfe500();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142af46e0()
{
    FUN_142936bcc(FUN_142bfe500);
}
}   // namespace f4m_142af46e0

// @f4 0x142af46f0
namespace f4m_142af46f0 {
extern unsigned char DAT_145fff128[];
void FUN_141b6f0e0(void*, const char*);

void FUN_142af46f0()
{
    FUN_141b6f0e0(DAT_145fff128, ".dds");
}
}   // namespace f4m_142af46f0

// @f4 0x142af4710
namespace f4m_142af4710 {
struct ResourceId
{
    uint32_t fileHash;
    uint32_t extension;
    uint32_t directoryHash;
};

extern ResourceId DAT_145fff138;
ResourceId* FUN_141b6f0e0(ResourceId* id, const char* path);

ResourceId* FUN_142af4710()
{
    return FUN_141b6f0e0(&DAT_145fff138, ".ddx");
}
}   // namespace f4m_142af4710

// @f4 0x142af4730
namespace f4m_142af4730 {
extern unsigned char DAT_145fff148[];
void FUN_141b6f0e0(void*, const char*);

void FUN_142af4730()
{
    FUN_141b6f0e0(DAT_145fff148, ".gnf");
}
}   // namespace f4m_142af4730

// @f4 0x142af4750
namespace f4m_142af4750 {
extern unsigned char DAT_145fff118[];
void FUN_141b6f0e0(void*, const char*);

void FUN_142af4750()
{
    FUN_141b6f0e0(DAT_145fff118, ".tdx");
}
}   // namespace f4m_142af4750

// @f4 0x142af4770
namespace f4m_142af4770 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_146098bf0;
extern float DAT_146098bf4;
extern float DAT_146098bf8;

void FUN_142af4770()
{
    DAT_146098bf0 = DAT_145c08da0;
    DAT_146098bf4 = DAT_145c08da4;
    DAT_146098bf8 = DAT_145c08da8;
}
}   // namespace f4m_142af4770

// @f4 0x142af47b0
namespace f4m_142af47b0 {
extern uint8_t DAT_146098be0;
extern uint8_t DAT_145c0bf10;

void FUN_141ba6400(void* owner, const char* name, void* info);

// Tail-calls FUN_141ba6400 with two static records and the class name "BSWindModifier".
void FUN_142af47b0() {
    return FUN_141ba6400(&DAT_146098be0, "BSWindModifier", &DAT_145c0bf10);
}
}   // namespace f4m_142af47b0

// @f4 0x142af47d0
namespace f4m_142af47d0 {
extern unsigned char DAT_146098c08[];
void FUN_141b10910(void*);

void FUN_142af47d0()
{
    FUN_141b10910(DAT_146098c08);
}
}   // namespace f4m_142af47d0

// @f4 0x142af47e0
namespace f4m_142af47e0 {
void FUN_142bfe510();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142af47e0()
{
    FUN_142936bcc(FUN_142bfe510);
}
}   // namespace f4m_142af47e0

// @f4 0x142af47f0
namespace f4m_142af47f0 {
struct Plane
{
    float normalX;
    float normalY;
    float normalZ;
    float distance;
};

enum { FrustumPlaneCount = 6 };

extern Plane DAT_146098c20[FrustumPlaneCount];
extern uint32_t DAT_146098c80;
extern uint32_t DAT_146098c84;
Plane* FUN_141baac60(Plane* plane);

void FUN_142af47f0()
{
    Plane* plane = DAT_146098c20;
    for (int32_t remaining = FrustumPlaneCount - 1; remaining >= 0; --remaining)
    {
        FUN_141baac60(plane);
        ++plane;
    }

    const uint32_t allPlanes = (1u << FrustumPlaneCount) - 1;
    DAT_146098c80 = allPlanes;
    DAT_146098c84 = allPlanes;
}
}   // namespace f4m_142af47f0

// @f4 0x142af4840
namespace f4m_142af4840 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146098c10;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSOcclusionShape type by name.  src: STRING "BSOcclusionShape"
void FUN_142af4840()
{
    FUN_141ba6400(&DAT_146098c10, "BSOcclusionShape", &DAT_145c08e80);
}
}   // namespace f4m_142af4840

// @f4 0x142af4860
namespace f4m_142af4860 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146098c98;
extern TypeInfo DAT_146099ff8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSRangeNode type by name.  src: STRING "BSRangeNode"
void FUN_142af4860()
{
    FUN_141ba6400(&DAT_146098c98, "BSRangeNode", &DAT_146099ff8);
}
}   // namespace f4m_142af4860

// @f4 0x142af4880
namespace f4m_142af4880 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146098ca8;
extern TypeInfo DAT_146098c98;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSBlastNode type by name.  src: STRING "BSBlastNode"
void FUN_142af4880()
{
    FUN_141ba6400(&DAT_146098ca8, "BSBlastNode", &DAT_146098c98);
}
}   // namespace f4m_142af4880

// @f4 0x142af48a0
namespace f4m_142af48a0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146098cb8;
extern TypeInfo DAT_146098c98;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSDebrisNode type by name.  src: STRING "BSDebrisNode"
void FUN_142af48a0()
{
    FUN_141ba6400(&DAT_146098cb8, "BSDebrisNode", &DAT_146098c98);
}
}   // namespace f4m_142af48a0

// @f4 0x142af48c0
namespace f4m_142af48c0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146098cc8;
extern TypeInfo DAT_146098c98;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSDamageStage type by name.  src: STRING "BSDamageStage"
void FUN_142af48c0()
{
    FUN_141ba6400(&DAT_146098cc8, "BSDamageStage", &DAT_146098c98);
}
}   // namespace f4m_142af48c0

// @f4 0x142af48e0
namespace f4m_142af48e0 {
void FUN_142bfe520();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142af48e0()
{
    FUN_142936bcc(FUN_142bfe520);
}
}   // namespace f4m_142af48e0

// @f4 0x142af48f0
namespace f4m_142af48f0 {
class BSFixedString;

extern BSFixedString DAT_146098cf8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bfe530();

// src: The initializer's string literal supplies the name.
void InitializePAPFixedString()
{
    FUN_141b41d40(&DAT_146098cf8, "PAP");
    FUN_142936bcc(FUN_142bfe530);
}
}   // namespace f4m_142af48f0

// @f4 0x142af4920
namespace f4m_142af4920 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146098cd8;
extern TypeInfo DAT_145c0c388;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysArrayEmitter type by name.  src: STRING "BSPSysArrayEmitter"
void FUN_142af4920()
{
    FUN_141ba6400(&DAT_146098cd8, "BSPSysArrayEmitter", &DAT_145c0c388);
}
}   // namespace f4m_142af4920

// @f4 0x142af4940
namespace f4m_142af4940 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146098ce8;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the PArrayPoint type by name.  src: STRING "PArrayPoint"
void FUN_142af4940()
{
    FUN_141ba6400(&DAT_146098ce8, "PArrayPoint", &DAT_145c08e90);
}
}   // namespace f4m_142af4940

// @f4 0x142af4960
namespace f4m_142af4960 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146098d10;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiBoundShape type by name.  src: STRING "BSMultiBoundShape"
void FUN_142af4960()
{
    FUN_141ba6400(&DAT_146098d10, "BSMultiBoundShape", &DAT_145c08e80);
}
}   // namespace f4m_142af4960

// @f4 0x142af4980
namespace f4m_142af4980 {
void FUN_142bfe560();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142af4980()
{
    FUN_142936bcc(FUN_142bfe560);
}
}   // namespace f4m_142af4980

// @f4 0x142af4990
namespace f4m_142af4990 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_146098d30[];
extern unsigned char DAT_146098d40[];
void FUN_141b10d00(void*);
void FUN_141b10d50(void*, void*, int, int);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bfe570();

void FUN_142af4990()
{
    FUN_141b10fd0(DAT_146098d30);
    FUN_141b10d00(DAT_146098d40);
    {
        StackObj20 tmp;
        tmp.m0 = DAT_142c4a948;
        tmp.m8 = DAT_146098d30;
        FUN_141b10d50(DAT_146098d40, &tmp, 0x200, 0x18);
    }
    FUN_142936bcc(FUN_142bfe570);
}
}   // namespace f4m_142af4990

// @f4 0x142af49f0
namespace f4m_142af49f0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146098d20;
extern TypeInfo DAT_14609be50;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiStreamInstanceTriShape type by name.  src: STRING "BSMultiStreamInstanceTriShape"
void FUN_142af49f0()
{
    FUN_141ba6400(&DAT_146098d20, "BSMultiStreamInstanceTriShape", &DAT_14609be50);
}
}   // namespace f4m_142af49f0

// @f4 0x142af4a10
namespace f4m_142af4a10 {
class BSFixedString;

extern BSFixedString DAT_146098d88;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bfe5d0();

// src: The initializer's string literal supplies the name.
void InitializeFRNFixedString()
{
    FUN_141b41d40(&DAT_146098d88, "FRN");
    FUN_142936bcc(FUN_142bfe5d0);
}
}   // namespace f4m_142af4a10

// @f4 0x142af4a40
namespace f4m_142af4a40 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146098d78;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSFurnitureMarkerNode type by name.  src: STRING "BSFurnitureMarkerNode"
void FUN_142af4a40()
{
    FUN_141ba6400(&DAT_146098d78, "BSFurnitureMarkerNode", &DAT_145c08e90);
}
}   // namespace f4m_142af4a40

// @f4 0x142af4a60
namespace f4m_142af4a60 {
extern "C" void FUN_141b41ca0(void* self);
extern "C" void FUN_142bfe5e0();
extern "C" void FUN_142936bcc(void* fn);
extern "C" uint8_t DAT_146098d50[];

extern "C" void FUN_142af4a60()
{
    uint8_t* p = DAT_146098d50;
    int32_t count = 4;
    do {
        FUN_141b41ca0(p);
        p += 8;
        --count;
    } while (count >= 0);
    FUN_142936bcc(reinterpret_cast<void*>(&FUN_142bfe5e0));
}
}   // namespace f4m_142af4a60

// @f4 0x142af4aa0
namespace f4m_142af4aa0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146098d90;
extern TypeInfo DAT_146098d10;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiBoundSphere type by name.  src: STRING "BSMultiBoundSphere"
void FUN_142af4aa0()
{
    FUN_141ba6400(&DAT_146098d90, "BSMultiBoundSphere", &DAT_146098d10);
}
}   // namespace f4m_142af4aa0

// @f4 0x142af4ac0
namespace f4m_142af4ac0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146098da0;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSOcclusionBox type by name.  src: STRING "BSOcclusionBox"
void FUN_142af4ac0()
{
    FUN_141ba6400(&DAT_146098da0, "BSOcclusionBox", &DAT_145c08e80);
}
}   // namespace f4m_142af4ac0

// @f4 0x142af4ae0
namespace f4m_142af4ae0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146098db0;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSOcclusionPlane type by name.  src: STRING "BSOcclusionPlane"
void FUN_142af4ae0()
{
    FUN_141ba6400(&DAT_146098db0, "BSOcclusionPlane", &DAT_145c08e80);
}
}   // namespace f4m_142af4ae0

// @f4 0x142af4b00
namespace f4m_142af4b00 {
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
extern Setting DAT_14384e6f8;   // INISetting "bFadePortals:LOD"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bfe620();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bFadePortals:LOD": registers it with the INISettingCollection.
// src: STRING "bFadePortals:LOD" (the key of the setting at DAT_14384e6f8)
void InitINISetting_bFadePortals_LOD()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14384e6f8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bfe620);
}
}   // namespace f4m_142af4b00

// @f4 0x142af4bd0
namespace f4m_142af4bd0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146098dc0;
extern TypeInfo DAT_146098db0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPortal type by name.  src: STRING "BSPortal"
void FUN_142af4bd0()
{
    FUN_141ba6400(&DAT_146098dc0, "BSPortal", &DAT_146098db0);
}
}   // namespace f4m_142af4bd0

// @f4 0x142af4bf0
namespace f4m_142af4bf0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146098dd0;
extern TypeInfo DAT_145c08ec0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPortalSharedNode type by name.  src: STRING "BSPortalSharedNode"
void FUN_142af4bf0()
{
    FUN_141ba6400(&DAT_146098dd0, "BSPortalSharedNode", &DAT_145c08ec0);
}
}   // namespace f4m_142af4bf0

// @f4 0x142af4c10
namespace f4m_142af4c10 {
class BSFixedString;

extern BSFixedString DAT_146098df0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bfe6a0();

// src: The initializer's string literal supplies the name.
void InitializeBGEDFixedString()
{
    FUN_141b41d40(&DAT_146098df0, "BGED");
    FUN_142936bcc(FUN_142bfe6a0);
}
}   // namespace f4m_142af4c10

// @f4 0x142af4c40
namespace f4m_142af4c40 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146098de0;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSBehaviorGraphExtraData type by name.  src: STRING "BSBehaviorGraphExtraData"
void FUN_142af4c40()
{
    FUN_141ba6400(&DAT_146098de0, "BSBehaviorGraphExtraData", &DAT_145c08e90);
}
}   // namespace f4m_142af4c40

// @f4 0x142af4c60
namespace f4m_142af4c60 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146098e18;
extern TypeInfo DAT_145c0a2c0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSCullingProcess type by name.  src: STRING "BSCullingProcess"
void FUN_142af4c60()
{
    FUN_141ba6400(&DAT_146098e18, "BSCullingProcess", &DAT_145c0a2c0);
}
}   // namespace f4m_142af4c60

// @f4 0x142af4c80
namespace f4m_142af4c80 {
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
extern Setting DAT_14384e770;   // INISetting "bCullingBatch:General"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bfe6b0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bCullingBatch:General": registers it with the INISettingCollection.
// src: STRING "bCullingBatch:General" (the key of the setting at DAT_14384e770)
void InitINISetting_bCullingBatch_General()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14384e770);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bfe6b0);
}
}   // namespace f4m_142af4c80

// @f4 0x142af4ce0
namespace f4m_142af4ce0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146099ff8;
extern TypeInfo DAT_145c08ec0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSNiNode type by name.  src: STRING "BSNiNode"
void FUN_142af4ce0()
{
    FUN_141ba6400(&DAT_146099ff8, "BSNiNode", &DAT_145c08ec0);
}
}   // namespace f4m_142af4ce0

// @f4 0x142af4d00
namespace f4m_142af4d00 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_14609a010;
extern TypeInfo DAT_145c0a160;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSSubIndexTriShape type by name.  src: STRING "BSSubIndexTriShape"
void FUN_142af4d00()
{
    FUN_141ba6400(&DAT_14609a010, "BSSubIndexTriShape", &DAT_145c0a160);
}
}   // namespace f4m_142af4d00

// @f4 0x142af4d20
namespace f4m_142af4d20 {
void FUN_142bfe6f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142af4d20()
{
    FUN_142936bcc(FUN_142bfe6f0);
}
}   // namespace f4m_142af4d20

// @f4 0x142af4d30
namespace f4m_142af4d30 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_14609a020;
extern TypeInfo DAT_145c08ec0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSParticleSystemManager type by name.  src: STRING "BSParticleSystemManager"
void FUN_142af4d30()
{
    FUN_141ba6400(&DAT_14609a020, "BSParticleSystemManager", &DAT_145c08ec0);
}
}   // namespace f4m_142af4d30

// @f4 0x142af4d50
namespace f4m_142af4d50 {
void FUN_142bfe700();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142af4d50()
{
    FUN_142936bcc(FUN_142bfe700);
}
}   // namespace f4m_142af4d50

// @f4 0x142af4d60
namespace f4m_142af4d60 {
void FUN_142bfe720();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142af4d60()
{
    FUN_142936bcc(FUN_142bfe720);
}
}   // namespace f4m_142af4d60

// @f4 0x142af4d70
namespace f4m_142af4d70 {
extern char DAT_14609a038;
void FUN_141b10910(void *object);

void FUN_142af4d70() { FUN_141b10910(&DAT_14609a038); }
}   // namespace f4m_142af4d70

// @f4 0x142af4d80
namespace f4m_142af4d80 {
class BSFixedString;

extern BSFixedString DAT_14609a058;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bfe730();

// src: The initializer's string literal supplies the name.
void InitializeBBXFixedString()
{
    FUN_141b41d40(&DAT_14609a058, "BBX");
    FUN_142936bcc(FUN_142bfe730);
}
}   // namespace f4m_142af4d80

// @f4 0x142af4db0
namespace f4m_142af4db0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_14609a048;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSBound type by name.  src: STRING "BSBound"
void FUN_142af4db0()
{
    FUN_141ba6400(&DAT_14609a048, "BSBound", &DAT_145c08e90);
}
}   // namespace f4m_142af4db0

// @f4 0x142af4dd0
namespace f4m_142af4dd0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_14609a060;
extern TypeInfo DAT_145c0a160;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMergeInstancedTriShape type by name.  src: STRING "BSMergeInstancedTriShape"
void FUN_142af4dd0()
{
    FUN_141ba6400(&DAT_14609a060, "BSMergeInstancedTriShape", &DAT_145c0a160);
}
}   // namespace f4m_142af4dd0

// @f4 0x142af4df0
namespace f4m_142af4df0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_14609a070;
extern TypeInfo DAT_146099ff8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiBoundNode type by name.  src: STRING "BSMultiBoundNode"
void FUN_142af4df0()
{
    FUN_141ba6400(&DAT_14609a070, "BSMultiBoundNode", &DAT_146099ff8);
}
}   // namespace f4m_142af4df0

// @f4 0x142af4e10
namespace f4m_142af4e10 {
void FUN_142bfe740();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142af4e10()
{
    FUN_142936bcc(FUN_142bfe740);
}
}   // namespace f4m_142af4e10

// @f4 0x142af4f00
namespace f4m_142af4f00 {
class BSFixedString;

extern BSFixedString DAT_14609a098;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bfe7d0();

// src: The initializer's string literal supplies the name.
void InitializeBOMFixedString()
{
    FUN_141b41d40(&DAT_14609a098, "BOM");
    FUN_142936bcc(FUN_142bfe7d0);
}
}   // namespace f4m_142af4f00

// @f4 0x142af4f30
namespace f4m_142af4f30 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_14609a088;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSBoneMap type by name.  src: STRING "BSBoneMap"
void FUN_142af4f30()
{
    FUN_141ba6400(&DAT_14609a088, "BSBoneMap", &DAT_145c08e90);
}
}   // namespace f4m_142af4f30
