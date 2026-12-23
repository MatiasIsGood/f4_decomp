// src/f4staging/f4blk_1429c0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429cb000
namespace f4m_1429cb000 {
extern void* DAT_1436e8ea0;
extern void* DAT_142c83c58[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b68580();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429cb000()
{
	FUN_140151bd0(5, &DAT_1436e8ea0);
	DAT_1436e8ea0 = DAT_142c83c58;
	FUN_142936bcc(FUN_142b68580);
}
}   // namespace f4m_1429cb000

// @f4 0x1429cb040
namespace f4m_1429cb040 {
extern void* DAT_1436e8f58;
extern void* DAT_142c83f68[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b685c0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429cb040()
{
	FUN_140151bd0(0x3c, &DAT_1436e8f58);
	DAT_1436e8f58 = DAT_142c83f68;
	FUN_142936bcc(FUN_142b685c0);
}
}   // namespace f4m_1429cb040

// @f4 0x1429cb090
namespace f4m_1429cb090 {
extern unsigned char DAT_1459d6690[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429cb090()
{
	FUN_1414a5bf0(DAT_1459d6690, 0);
}
}   // namespace f4m_1429cb090

// @f4 0x1429cb0a0
namespace f4m_1429cb0a0 {
extern void* DAT_1436e9018;
extern void* DAT_142c84278[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b68610();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429cb0a0()
{
	FUN_140151bd0(0x8c, &DAT_1436e9018);
	DAT_1436e9018 = DAT_142c84278;
	FUN_142936bcc(FUN_142b68610);
}
}   // namespace f4m_1429cb0a0

// @f4 0x1429cb0d0
namespace f4m_1429cb0d0 {
extern void* DAT_1436e9100;
extern void* DAT_142c84628[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b68640();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429cb0d0()
{
	FUN_140151bd0(0x3b, &DAT_1436e9100);
	DAT_1436e9100 = DAT_142c84628;
	FUN_142936bcc(FUN_142b68640);
}
}   // namespace f4m_1429cb0d0

// @f4 0x1429cb100
namespace f4m_1429cb100 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_1459d6698;
extern float DAT_1459d669c;
extern float DAT_1459d66a0;

void FUN_1429cb100()
{
    DAT_1459d6698 = DAT_145c08da0;
    DAT_1459d669c = DAT_145c08da4;
    DAT_1459d66a0 = DAT_145c08da8;
}
}   // namespace f4m_1429cb100

// @f4 0x1429cb140
namespace f4m_1429cb140 {
void FUN_142b68670();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cb140()
{
    FUN_142936bcc(FUN_142b68670);
}
}   // namespace f4m_1429cb140

// @f4 0x1429cb150
namespace f4m_1429cb150 {
void FUN_142b68680();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cb150()
{
    FUN_142936bcc(FUN_142b68680);
}
}   // namespace f4m_1429cb150

// @f4 0x1429cb160
namespace f4m_1429cb160 {
void FUN_142b68690();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cb160()
{
    FUN_142936bcc(FUN_142b68690);
}
}   // namespace f4m_1429cb160

// @f4 0x1429cb170
namespace f4m_1429cb170 {
extern unsigned char DAT_1438cd038[];
void FUN_142b686a0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429cb170() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b686a0);
}
}   // namespace f4m_1429cb170

// @f4 0x1429cb1a0
namespace f4m_1429cb1a0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_1429cb1a0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_1429cb1a0

// @f4 0x1429cb1b0
namespace f4m_1429cb1b0 {
void FUN_142b68700();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cb1b0()
{
    FUN_142936bcc(FUN_142b68700);
}
}   // namespace f4m_1429cb1b0

// @f4 0x1429cb1c0
namespace f4m_1429cb1c0 {
void FUN_142b68710();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cb1c0()
{
    FUN_142936bcc(FUN_142b68710);
}
}   // namespace f4m_1429cb1c0

// @f4 0x1429cb1d0
namespace f4m_1429cb1d0 {
void FUN_142b68720();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cb1d0()
{
    FUN_142936bcc(FUN_142b68720);
}
}   // namespace f4m_1429cb1d0

// @f4 0x1429cb1e0
namespace f4m_1429cb1e0 {
void FUN_142b68730();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cb1e0()
{
    FUN_142936bcc(FUN_142b68730);
}
}   // namespace f4m_1429cb1e0

// @f4 0x1429cb1f0
namespace f4m_1429cb1f0 {
void FUN_142b68740();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cb1f0()
{
    FUN_142936bcc(FUN_142b68740);
}
}   // namespace f4m_1429cb1f0

// @f4 0x1429cb200
namespace f4m_1429cb200 {
void FUN_142b68750();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cb200()
{
    FUN_142936bcc(FUN_142b68750);
}
}   // namespace f4m_1429cb200

// @f4 0x1429cb210
namespace f4m_1429cb210 {
void FUN_142b68760();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cb210()
{
    FUN_142936bcc(FUN_142b68760);
}
}   // namespace f4m_1429cb210

// @f4 0x1429cb220
namespace f4m_1429cb220 {
extern unsigned char DAT_1459d66b8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429cb220()
{
	FUN_1414a5bf0(DAT_1459d66b8, 0);
}
}   // namespace f4m_1429cb220

// @f4 0x1429cb2a0
namespace f4m_1429cb2a0 {
extern int DAT_1459d66dc;

void FUN_1429cb2a0()
{
    DAT_1459d66dc = 0;
}
}   // namespace f4m_1429cb2a0

// @f4 0x1429cb2b0
namespace f4m_1429cb2b0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b687c0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429cb2b0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b687c0);
}
}   // namespace f4m_1429cb2b0

// @f4 0x1429cb2e0
namespace f4m_1429cb2e0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_1429cb2e0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_1429cb2e0

// @f4 0x1429cb2f0
namespace f4m_1429cb2f0 {
void FUN_142b68820();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cb2f0()
{
    FUN_142936bcc(FUN_142b68820);
}
}   // namespace f4m_1429cb2f0

// @f4 0x1429cb300
namespace f4m_1429cb300 {
void FUN_142b68830();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cb300()
{
    FUN_142936bcc(FUN_142b68830);
}
}   // namespace f4m_1429cb300

// @f4 0x1429cb310
namespace f4m_1429cb310 {
extern unsigned char DAT_1459d66e0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429cb310()
{
	FUN_1414a5bf0(DAT_1459d66e0, 0);
}
}   // namespace f4m_1429cb310

// @f4 0x1429cb320
namespace f4m_1429cb320 {
extern void* DAT_1436e9438;
extern void* DAT_142c852b8[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b68840();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429cb320()
{
	FUN_140151bd0(0x3a, &DAT_1436e9438);
	DAT_1436e9438 = DAT_142c852b8;
	FUN_142936bcc(FUN_142b68840);
}
}   // namespace f4m_1429cb320

// @f4 0x1429cb350
namespace f4m_1429cb350 {
extern void *DAT_1436e9530;
extern const unsigned __int64 DAT_142c855f8;

void __fastcall FUN_140151bd0(unsigned __int8 type, void *factory);
void __fastcall FUN_142936bcc(void (*destructor)(void));
void __fastcall FUN_142b68870(void);

void __fastcall FUN_1429cb350(void)
{
	FUN_140151bd0(0x5Cu, &DAT_1436e9530);
	DAT_1436e9530 = (void *)&DAT_142c855f8;
	FUN_142936bcc(FUN_142b68870);
}
}   // namespace f4m_1429cb350

// @f4 0x1429cb380
namespace f4m_1429cb380 {
void FUN_14039a090(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b688a0();
extern uint64_t DAT_1459d67c0;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429cb380() {
    FUN_14039a090(&DAT_1459d67c0);
    FUN_142936bcc(DAT_142b688a0);
}
}   // namespace f4m_1429cb380

// @f4 0x1429cb3a0
namespace f4m_1429cb3a0 {
extern unsigned char DAT_1459d6718[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b688b0();

void FUN_1429cb3a0()
{
    FUN_1402d1b70(DAT_1459d6718, "ImagespaceConcussion_DO", 0x5d, "The concussion effect used for crippled perception condition.");
    FUN_142936bcc(FUN_142b688b0);
}
}   // namespace f4m_1429cb3a0

// @f4 0x1429cb3e0
namespace f4m_1429cb3e0 {
extern unsigned char DAT_1459d6ab8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b688c0();

void FUN_1429cb3e0()
{
    FUN_1402d1b70(DAT_1459d6ab8, "InspectImageSpacePowerArmor_DO", 0x5d, "Imagespace to use for the inspect menu in power armor mode.");
    FUN_142936bcc(FUN_142b688c0);
}
}   // namespace f4m_1429cb3e0

// @f4 0x1429cb420
namespace f4m_1429cb420 {
extern unsigned char DAT_1459d6788[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b688d0();

void FUN_1429cb420()
{
    FUN_1402d1b70(DAT_1459d6788, "InspectImageSpace_DO", 0x5d, "Imagespace to use for the inspect menu.");
    FUN_142936bcc(FUN_142b688d0);
}
}   // namespace f4m_1429cb420

// @f4 0x1429cb460
namespace f4m_1429cb460 {
extern unsigned char DAT_1459d6750[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b688e0();

void FUN_1429cb460()
{
    FUN_1402d1b70(DAT_1459d6750, "IMod_PowerArmorHudRain_DO", 0x5d, "Holds vignette blur data for the power armor HUD when in rain.");
    FUN_142936bcc(FUN_142b688e0);
}
}   // namespace f4m_1429cb460

// @f4 0x1429cb500
namespace f4m_1429cb500 {
extern void* DAT_1436e9608;
extern void* DAT_142c85bc8[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b68930();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429cb500()
{
	FUN_140151bd0(0x5d, &DAT_1436e9608);
	DAT_1436e9608 = DAT_142c85bc8;
	FUN_142936bcc(FUN_142b68930);
}
}   // namespace f4m_1429cb500

// @f4 0x1429cb5b0
namespace f4m_1429cb5b0 {
// dynamic initializer for 'TESObjectLAND::sDefaultLandDiffuseTexture'  // src: PDB 1.10.155

extern unsigned DAT_1467347b4;                        // _tls_index
extern unsigned __int64 DAT_145edb528;                // INISettingCollection instance
extern unsigned char DAT_1436e9730[];                 // sDefaultLandDiffuseTexture setting
extern "C" __declspec(thread) int DAT_146a8c9c0;      // dynamic-initialization guard

void FUN_140024120();                    // initialize the INI settings collection
__int64 FUN_142936bcc(__int64);          // register an atexit callback
void FUN_142b689e0();                    // atexit destructor for the setting

typedef void (*AddSettingFn)(void* collection, void* setting);

__int64 FUN_1429cb5b0()
{
    int savedGuard = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;

    FUN_140024120();

    void* collection = (void*)DAT_145edb528;
    AddSettingFn* vtable = *(AddSettingFn**)collection;
    vtable[1](collection, DAT_1436e9730);

    DAT_146a8c9c0 = savedGuard;

    return FUN_142936bcc((__int64)FUN_142b689e0);
}
}   // namespace f4m_1429cb5b0

// @f4 0x1429cb610
namespace f4m_1429cb610 {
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
extern Setting DAT_1436e9748;   // INISetting "sDefaultLandNormalTexture:Landscape"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b68a20();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sDefaultLandNormalTexture:Landscape": registers it with the INISettingCollection.
// src: STRING "sDefaultLandNormalTexture:Landscape" (the key of the setting at DAT_1436e9748)
void InitINISetting_sDefaultLandNormalTexture_Landscape()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436e9748);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b68a20);
}
}   // namespace f4m_1429cb610

// @f4 0x1429cb670
namespace f4m_1429cb670 {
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
extern Setting DAT_1436e9760;   // INISetting "sDefaultLandSpecularTexture:Landscape"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b68a60();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sDefaultLandSpecularTexture:Landscape": registers it with the INISettingCollection.
// src: STRING "sDefaultLandSpecularTexture:Landscape" (the key of the setting at DAT_1436e9760)
void InitINISetting_sDefaultLandSpecularTexture_Landscape()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436e9760);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b68a60);
}
}   // namespace f4m_1429cb670

// @f4 0x1429cb6d0
namespace f4m_1429cb6d0 {
extern unsigned char DAT_1459d6b88[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429cb6d0()
{
	FUN_1414a5bf0(DAT_1459d6b88, 0);
}
}   // namespace f4m_1429cb6d0

// @f4 0x1429cb6e0
namespace f4m_1429cb6e0 {
extern int DAT_1459d6b9c;

void FUN_1429cb6e0()
{
    DAT_1459d6b9c = 0;
}
}   // namespace f4m_1429cb6e0

// @f4 0x1429cb810
namespace f4m_1429cb810 {
extern float DAT_1436e9778;
extern float DAT_1459d6b90;

float FUN_1429cb810()
{
    DAT_1459d6b90 = 1.0f / DAT_1436e9778;
    return 1.0f / DAT_1436e9778;
}
}   // namespace f4m_1429cb810

// @f4 0x1429cbe20
namespace f4m_1429cbe20 {
extern unsigned char DAT_1436e9798[];
void FUN_140151bd0(unsigned char, void*);
void FUN_142936bcc(void (*)());
void FUN_142b68f20();

void FUN_1429cbe20()
{
    FUN_140151bd0(0x4b, DAT_1436e9798);
    FUN_142936bcc(FUN_142b68f20);
}
}   // namespace f4m_1429cbe20

// @f4 0x1429cbe50
namespace f4m_1429cbe50 {
extern "C" float DAT_1459d6b90;
extern "C" float DAT_1459d6bb0;
extern "C" float DAT_1459d6bb4;
extern "C" float DAT_1459d6bb8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429cbe50()
{
    float v = DAT_1459d6b90;
    DAT_1459d6bb0 = v;
    DAT_1459d6bb4 = v;
    DAT_1459d6bb8 = v;
}
}   // namespace f4m_1429cbe50

// @f4 0x1429cbe80
namespace f4m_1429cbe80 {
extern "C" float DAT_1436e9778;
extern "C" float DAT_1459d6ba0;
extern "C" float DAT_1459d6ba4;
extern "C" float DAT_1459d6ba8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429cbe80()
{
    float v = DAT_1436e9778;
    DAT_1459d6ba0 = v;
    DAT_1459d6ba4 = v;
    DAT_1459d6ba8 = v;
}
}   // namespace f4m_1429cbe80

// @f4 0x1429cbeb0
namespace f4m_1429cbeb0 {
void FUN_142b68f50();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cbeb0()
{
    FUN_142936bcc(FUN_142b68f50);
}
}   // namespace f4m_1429cbeb0

// @f4 0x1429cbec0
namespace f4m_1429cbec0 {
void FUN_142b68f60();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cbec0()
{
    FUN_142936bcc(FUN_142b68f60);
}
}   // namespace f4m_1429cbec0

// @f4 0x1429cbed0
namespace f4m_1429cbed0 {
extern unsigned char DAT_1459d6bd0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429cbed0()
{
	FUN_1414a5bf0(DAT_1459d6bd0, 0);
}
}   // namespace f4m_1429cbed0

// @f4 0x1429cbee0
namespace f4m_1429cbee0 {
extern void* DAT_1436e9a10;
extern void* DAT_142c86898[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b68f70();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429cbee0()
{
	FUN_140151bd0(0x17, &DAT_1436e9a10);
	DAT_1436e9a10 = DAT_142c86898;
	FUN_142936bcc(FUN_142b68f70);
}
}   // namespace f4m_1429cbee0

// @f4 0x1429cbf10
namespace f4m_1429cbf10 {
void FUN_142b68fa0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cbf10()
{
    FUN_142936bcc(FUN_142b68fa0);
}
}   // namespace f4m_1429cbf10

// @f4 0x1429cbf20
namespace f4m_1429cbf20 {
void FUN_142b68fb0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cbf20()
{
    FUN_142936bcc(FUN_142b68fb0);
}
}   // namespace f4m_1429cbf20

// @f4 0x1429cbf30
namespace f4m_1429cbf30 {
extern unsigned char DAT_1438cd038[];
void FUN_142b68fc0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429cbf30() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b68fc0);
}
}   // namespace f4m_1429cbf30

// @f4 0x1429cbf60
namespace f4m_1429cbf60 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_1429cbf60()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_1429cbf60

// @f4 0x1429cbf70
namespace f4m_1429cbf70 {
// Padded rows of the global orientation matrix, four floats per row.
extern float DAT_1458d0810[12];

// Clears each padded row of the matrix and sets its diagonal element to one.
void FUN_1429cbf70()
{
    memset(&DAT_1458d0810[0], 0, 4 * sizeof(float));
    DAT_1458d0810[0] = 1.0f;
    memset(&DAT_1458d0810[4], 0, 4 * sizeof(float));
    DAT_1458d0810[5] = 1.0f;
    memset(&DAT_1458d0810[8], 0, 4 * sizeof(float));
    DAT_1458d0810[10] = 1.0f;
}
}   // namespace f4m_1429cbf70

// @f4 0x1429cbfc0
namespace f4m_1429cbfc0 {
void FUN_142b69020();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cbfc0()
{
    FUN_142936bcc(FUN_142b69020);
}
}   // namespace f4m_1429cbfc0

// @f4 0x1429cbfd0
namespace f4m_1429cbfd0 {
void FUN_142b69030();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cbfd0()
{
    FUN_142936bcc(FUN_142b69030);
}
}   // namespace f4m_1429cbfd0

// @f4 0x1429cbfe0
namespace f4m_1429cbfe0 {
void FUN_142b69040();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cbfe0()
{
    FUN_142936bcc(FUN_142b69040);
}
}   // namespace f4m_1429cbfe0

// @f4 0x1429cbff0
namespace f4m_1429cbff0 {
void FUN_142b69050();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cbff0()
{
    FUN_142936bcc(FUN_142b69050);
}
}   // namespace f4m_1429cbff0
