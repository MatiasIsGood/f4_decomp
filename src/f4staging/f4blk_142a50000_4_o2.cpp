// src/f4staging/f4blk_142a50000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a540b0
namespace f4m_142a540b0 {
extern unsigned char DAT_145a00eb0[];
extern unsigned char DAT_145c08e90[];
void FUN_141ba6400(void*, const char*, void*);

void FUN_142a540b0()
{
    FUN_141ba6400(DAT_145a00eb0, "BSFaceGenBaseMorphExtraData", DAT_145c08e90);
}
}   // namespace f4m_142a540b0

// @f4 0x142a540d0
namespace f4m_142a540d0 {
extern unsigned char DAT_145a00ec0[];
void FUN_141ba6400(void*, const char*, int);

void FUN_142a540d0()
{
    FUN_141ba6400(DAT_145a00ec0, "BSFaceGenMorphData", 0);
}
}   // namespace f4m_142a540d0

// @f4 0x142a540f0
namespace f4m_142a540f0 {
extern "C" {
void FUN_141ba6400(void* a, const char* name, void* c);
extern uint8_t DAT_145a00ee0;
extern uint8_t DAT_145a00ec0;
}

// src: string BSFaceGenMorphDataHair; registers this Gamebryo type.
void RegisterType_BSFaceGenMorphDataHair()
{
    FUN_141ba6400(&DAT_145a00ee0, "BSFaceGenMorphDataHair", &DAT_145a00ec0);
}
}   // namespace f4m_142a540f0

// @f4 0x142a54110
namespace f4m_142a54110 {
extern unsigned char DAT_145a00ec0[];
extern unsigned char DAT_145a00ed0[];
void FUN_141ba6400(void*, const char*, void*);

void FUN_142a54110()
{
    FUN_141ba6400(DAT_145a00ed0, "BSFaceGenMorphDataHead", DAT_145a00ec0);
}
}   // namespace f4m_142a54110

// @f4 0x142a54130
namespace f4m_142a54130 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb74d0();
extern uint64_t DAT_145a00ef0;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a54130() {
    FUN_141b41ca0(&DAT_145a00ef0);
    FUN_142936bcc(DAT_142bb74d0);
}
}   // namespace f4m_142a54130

// @f4 0x142a541e0
namespace f4m_142a541e0 {
extern "C" {
void FUN_141ba6400(void* a, const char* name, void* c);
extern uint8_t DAT_145a01260;
extern uint8_t DAT_145c08ec0;
}

// src: string BSFaceGenNiNode; registers this Gamebryo type.
void RegisterType_BSFaceGenNiNode()
{
    FUN_141ba6400(&DAT_145a01260, "BSFaceGenNiNode", &DAT_145c08ec0);
}
}   // namespace f4m_142a541e0

// @f4 0x142a54320
namespace f4m_142a54320 {
extern float DAT_145a01274;
extern float DAT_142c494e8;
extern float DAT_145a01280;

void FUN_142a54320()
{
	DAT_145a01280 = DAT_142c494e8 * DAT_145a01274;
}
}   // namespace f4m_142a54320

// @f4 0x142a54340
namespace f4m_142a54340 {
extern float DAT_143734210;
extern float DAT_145a01274;

void FUN_142a54340()
{
    DAT_145a01274 = DAT_143734210;
}
}   // namespace f4m_142a54340

// @f4 0x142a54360
namespace f4m_142a54360 {
extern unsigned char DAT_145a01288[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a54360()
{
	FUN_1414a5bf0(DAT_145a01288, 0);
}
}   // namespace f4m_142a54360

// @f4 0x142a54370
namespace f4m_142a54370 {
extern void* DAT_142cea780;
extern unsigned char DAT_145a012a0[];

void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bb7640();

void FUN_142a54370()
{
    FUN_141b41d40(DAT_145a012a0, DAT_142cea780);
    FUN_142936bcc(FUN_142bb7640);
}
}   // namespace f4m_142a54370

// @f4 0x142a543a0
namespace f4m_142a543a0 {
class BSFixedString;

extern BSFixedString DAT_145a01298;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bb7650();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a543a0()
{
    FUN_141b41d40(&DAT_145a01298, "BTED");
    FUN_142936bcc(FUN_142bb7650);
}
}   // namespace f4m_142a543a0

// @f4 0x142a543d0
namespace f4m_142a543d0 {
extern float DAT_143734218;
extern float DAT_145a01270;

float FUN_142a543d0()
{
    DAT_145a01270 = 1.0f / DAT_143734218;
    return 1.0f / DAT_143734218;
}
}   // namespace f4m_142a543d0

// @f4 0x142a54620
namespace f4m_142a54620 {
extern float DAT_145a01280;
extern float DAT_145a01284;

void FUN_142a54620()
{
    DAT_145a01284 = DAT_145a01280;
}
}   // namespace f4m_142a54620

// @f4 0x142a54640
namespace f4m_142a54640 {
extern float DAT_145a01280;
extern float DAT_145a01290;

void FUN_142a54640()
{
    DAT_145a01290 = DAT_145a01280;
}
}   // namespace f4m_142a54640

// @f4 0x142a54660
namespace f4m_142a54660 {
extern float DAT_145a01274;
extern float DAT_145a01278;

void FUN_142a54660()
{
    DAT_145a01278 = DAT_145a01274;
}
}   // namespace f4m_142a54660

// @f4 0x142a54680
namespace f4m_142a54680 {
extern float DAT_145a01274;
extern float DAT_145a0127c;

void FUN_142a54680()
{
    DAT_145a0127c = DAT_145a01274;
}
}   // namespace f4m_142a54680

// @f4 0x142a546a0
namespace f4m_142a546a0 {
extern float DAT_145a01270;
extern float DAT_145a012c0;
extern float DAT_145a012c4;
extern float DAT_145a012c8;

void FUN_142a546a0()
{
	DAT_145a012c0 = DAT_145a01270;
	DAT_145a012c4 = DAT_145a01270;
	DAT_145a012c8 = DAT_145a01270;
}
}   // namespace f4m_142a546a0

// @f4 0x142a546d0
namespace f4m_142a546d0 {
extern float DAT_143734218;
extern float DAT_145a012b0;
extern float DAT_145a012b4;
extern float DAT_145a012b8;

void FUN_142a546d0()
{
	DAT_145a012b0 = DAT_143734218;
	DAT_145a012b4 = DAT_143734218;
	DAT_145a012b8 = DAT_143734218;
}
}   // namespace f4m_142a546d0

// @f4 0x142a54700
namespace f4m_142a54700 {
extern uint8_t DAT_142bb77b0;
void* FUN_142936bcc(void*);

void* FUN_142a54700(void) {
    return FUN_142936bcc(&DAT_142bb77b0);
}
}   // namespace f4m_142a54700

// @f4 0x142a54710
namespace f4m_142a54710 {
extern uint8_t DAT_142bb77c0;
void* FUN_142936bcc(void*);

void* FUN_142a54710(void) {
    return FUN_142936bcc(&DAT_142bb77c0);
}
}   // namespace f4m_142a54710

// @f4 0x142a54720
namespace f4m_142a54720 {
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
extern Setting DAT_143734330;   // INISetting "bEnableTreeAnimations:Trees"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bb77d0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bEnableTreeAnimations:Trees": registers it with the INISettingCollection.
// src: STRING "bEnableTreeAnimations:Trees" (the key of the setting at DAT_143734330)
void InitINISetting_bEnableTreeAnimations_Trees()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143734330);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bb77d0);
}
}   // namespace f4m_142a54720

// @f4 0x142a54780
namespace f4m_142a54780 {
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
extern Setting DAT_143734318;   // INISetting "bEnableTrees:Trees"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bb7810();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bEnableTrees:Trees": registers it with the INISettingCollection.
// src: STRING "bEnableTrees:Trees" (the key of the setting at DAT_143734318)
void InitINISetting_bEnableTrees_Trees()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143734318);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bb7810);
}
}   // namespace f4m_142a54780

// @f4 0x142a547e0
namespace f4m_142a547e0 {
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
extern Setting DAT_143734348;   // INISetting "bForceFullDetail:Trees"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bb7850();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bForceFullDetail:Trees": registers it with the INISettingCollection.
// src: STRING "bForceFullDetail:Trees" (the key of the setting at DAT_143734348)
void InitINISetting_bForceFullDetail_Trees()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143734348);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bb7850);
}
}   // namespace f4m_142a547e0

// @f4 0x142a54840
namespace f4m_142a54840 {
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
extern Setting DAT_143734360;   // INISetting "bPickSkinnedTrees:Trees"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bb7890();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bPickSkinnedTrees:Trees": registers it with the INISettingCollection.
// src: STRING "bPickSkinnedTrees:Trees" (the key of the setting at DAT_143734360)
void InitINISetting_bPickSkinnedTrees_Trees()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143734360);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bb7890);
}
}   // namespace f4m_142a54840

// @f4 0x142a548a0
namespace f4m_142a548a0 {
extern unsigned char DAT_145a012e0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a548a0()
{
	FUN_1414a5bf0(DAT_145a012e0, 0);
}
}   // namespace f4m_142a548a0

// @f4 0x142a54d10
namespace f4m_142a54d10 {
extern float DAT_145a01328;
extern float DAT_142c494e8;
extern float DAT_145a01334;

void FUN_142a54d10()
{
	DAT_145a01334 = DAT_142c494e8 * DAT_145a01328;
}
}   // namespace f4m_142a54d10

// @f4 0x142a54d30
namespace f4m_142a54d30 {
extern float DAT_143734520;
extern float DAT_145a01328;

void FUN_142a54d30()
{
    DAT_145a01328 = DAT_143734520;
}
}   // namespace f4m_142a54d30

// @f4 0x142a54d50
namespace f4m_142a54d50 {
extern unsigned char DAT_145a01320[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a54d50()
{
	FUN_1414a5bf0(DAT_145a01320, 0);
}
}   // namespace f4m_142a54d50
