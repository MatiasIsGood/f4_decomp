// src/f4staging/f4blk_142ab0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142ab3000
namespace f4m_142ab3000 {
extern float DAT_145ad4994;
extern float DAT_145ad49a0;

void FUN_142ab3000()
{
    DAT_145ad49a0 = DAT_145ad4994;
}
}   // namespace f4m_142ab3000

// @f4 0x142ab3090
namespace f4m_142ab3090 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_14379b620;
void DestroyINISetting_fPlayerFirstSpeedDeltaSmoothedMaxAcceleration_Animation();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPlayerFirstSpeedDeltaSmoothedMaxAcceleration:Animation"
void InitINISetting_fPlayerFirstSpeedDeltaSmoothedMaxAcceleration_Animation()
{
    INISettingCollection::Register(&DAT_14379b620, 10.0f);
    FUN_142936bcc(DestroyINISetting_fPlayerFirstSpeedDeltaSmoothedMaxAcceleration_Animation);
}
}   // namespace f4m_142ab3090

// @f4 0x142ab31e0
namespace f4m_142ab31e0 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_14379b5d8;
void DestroyINISetting_fRotationSpeedDeltaSmoothedMaxAcceleration_Animation();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fRotationSpeedDeltaSmoothedMaxAcceleration:Animation"
void InitINISetting_fRotationSpeedDeltaSmoothedMaxAcceleration_Animation()
{
    INISettingCollection::Register(&DAT_14379b5d8, 5.0f);
    FUN_142936bcc(DestroyINISetting_fRotationSpeedDeltaSmoothedMaxAcceleration_Animation);
}
}   // namespace f4m_142ab31e0

// @f4 0x142ab32c0
namespace f4m_142ab32c0 {
extern float DAT_145ad4988;
extern float DAT_145ad498c;

void FUN_142ab32c0()
{
    DAT_145ad498c = DAT_145ad4988;
}
}   // namespace f4m_142ab32c0

// @f4 0x142ab32e0
namespace f4m_142ab32e0 {
extern float DAT_145ad4988;
extern float DAT_145ad4990;

void FUN_142ab32e0()
{
    DAT_145ad4990 = DAT_145ad4988;
}
}   // namespace f4m_142ab32e0

// @f4 0x142ab3300
namespace f4m_142ab3300 {
extern float DAT_145ad499c;
extern float DAT_145ad49c0;
extern float DAT_145ad49c4;
extern float DAT_145ad49c8;

// Fills three global settings from one at startup.
void FUN_142ab3300()
{
    DAT_145ad49c0 = DAT_145ad499c;
    DAT_145ad49c4 = DAT_145ad499c;
    DAT_145ad49c8 = DAT_145ad499c;
}
}   // namespace f4m_142ab3300

// @f4 0x142ab3330
namespace f4m_142ab3330 {
extern float DAT_14379b5a4;
extern float DAT_145ad49b0;
extern float DAT_145ad49b4;
extern float DAT_145ad49b8;

// Fills three global settings from one at startup.
void FUN_142ab3330()
{
    DAT_145ad49b0 = DAT_14379b5a4;
    DAT_145ad49b4 = DAT_14379b5a4;
    DAT_145ad49b8 = DAT_14379b5a4;
}
}   // namespace f4m_142ab3330

// @f4 0x142ab3360
namespace f4m_142ab3360 {
struct BSFixedString;
extern BSFixedString DAT_145ad49d0;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142be72e0();
int FUN_142936bcc(void (*function)());

// Builds the global "Meshes/Responses/" string and schedules its release.  src: STRING "Meshes/Responses/"
int FUN_142ab3360()
{
    FUN_141b41d40(&DAT_145ad49d0, "Meshes/Responses/");
    return FUN_142936bcc(FUN_142be72e0);
}
}   // namespace f4m_142ab3360

// @f4 0x142ab34a0
namespace f4m_142ab34a0 {
extern "C" uint32_t DAT_145a594e0;
extern "C" uint32_t DAT_145ad6270;

extern "C" uint32_t FUN_142ab34a0()
{
    uint32_t value = DAT_145a594e0;
    DAT_145ad6270 = value;
    value++;
    DAT_145a594e0 = value;

    return value;
}
}   // namespace f4m_142ab34a0

// @f4 0x142ab34c0
namespace f4m_142ab34c0 {
void FUN_142936bcc(void (*)());
void FUN_142be73e0();

void FUN_142ab34c0()
{
    FUN_142936bcc(FUN_142be73e0);
}
}   // namespace f4m_142ab34c0

// @f4 0x142ab34d0
namespace f4m_142ab34d0 {
extern float DAT_145ad6228;
extern float DAT_145ad6224;

// Derives one global setting from another at startup.
void FUN_142ab34d0()
{
    DAT_145ad6224 = DAT_145ad6228 * 15.0f;
}
}   // namespace f4m_142ab34d0

// @f4 0x142ab34f0
namespace f4m_142ab34f0 {
extern float DAT_14379b7f0;
extern float DAT_145ad6228;

void FUN_142ab34f0()
{
    DAT_145ad6228 = DAT_14379b7f0;
}
}   // namespace f4m_142ab34f0

// @f4 0x142ab3510
namespace f4m_142ab3510 {
extern unsigned char DAT_145ad6230[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab3510()
{
	FUN_1414a5bf0(DAT_145ad6230, 0);
}
}   // namespace f4m_142ab3510

// @f4 0x142ab3520
namespace f4m_142ab3520 {
class BSFixedString;

extern BSFixedString DAT_145ad6248;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142be73f0();

// src: The initializer's string literal supplies the name.
void InitializeIFlavorIdleFilterIndexFixedString()
{
    FUN_141b41d40(&DAT_145ad6248, "iFlavorIdleFilterIndex");
    FUN_142936bcc(FUN_142be73f0);
}
}   // namespace f4m_142ab3520

// @f4 0x142ab3550
namespace f4m_142ab3550 {
extern float DAT_14379b7f8;
extern float DAT_145ad6220;

// Derives one global setting from another at startup.
void FUN_142ab3550()
{
    DAT_145ad6220 = 1.0f / DAT_14379b7f8;
}
}   // namespace f4m_142ab3550

// @f4 0x142ab35e0
namespace f4m_142ab35e0 {
extern float DAT_145ad6224;
extern float DAT_145ad6240;

void FUN_142ab35e0()
{
    DAT_145ad6240 = DAT_145ad6224;
}
}   // namespace f4m_142ab35e0

// @f4 0x142ab3600
namespace f4m_142ab3600 {
extern float DAT_145ad6224;
extern float DAT_145ad622c;

void FUN_142ab3600()
{
    DAT_145ad622c = DAT_145ad6224;
}
}   // namespace f4m_142ab3600

// @f4 0x142ab3620
namespace f4m_142ab3620 {
extern float DAT_145ad6228;
extern float DAT_145ad6238;

void FUN_142ab3620()
{
    DAT_145ad6238 = DAT_145ad6228;
}
}   // namespace f4m_142ab3620

// @f4 0x142ab3640
namespace f4m_142ab3640 {
extern float DAT_145ad6228;
extern float DAT_145ad623c;

void FUN_142ab3640()
{
    DAT_145ad623c = DAT_145ad6228;
}
}   // namespace f4m_142ab3640

// @f4 0x142ab36c0
namespace f4m_142ab36c0 {
extern float DAT_145ad6220;
extern float DAT_145ad6260;
extern float DAT_145ad6264;
extern float DAT_145ad6268;

// Fills three global settings from one at startup.
void FUN_142ab36c0()
{
    DAT_145ad6260 = DAT_145ad6220;
    DAT_145ad6264 = DAT_145ad6220;
    DAT_145ad6268 = DAT_145ad6220;
}
}   // namespace f4m_142ab36c0

// @f4 0x142ab36f0
namespace f4m_142ab36f0 {
extern float DAT_14379b7f8;
extern float DAT_145ad6250;
extern float DAT_145ad6254;
extern float DAT_145ad6258;

// Fills three global settings from one at startup.
void FUN_142ab36f0()
{
    DAT_145ad6250 = DAT_14379b7f8;
    DAT_145ad6254 = DAT_14379b7f8;
    DAT_145ad6258 = DAT_14379b7f8;
}
}   // namespace f4m_142ab36f0

// @f4 0x142ab3720
namespace f4m_142ab3720 {
// Global instance whose address is handed to FUN_142936bcc.  src: referenced
// directly by this thunk in the executable at 0x142be7d80.
extern unsigned char DAT_142be7d80;

// Consumes the global instance passed in rcx.  src: call target of this thunk.
void FUN_142936bcc(unsigned char* instance);

// Forwards the global instance to FUN_142936bcc without building a stack frame.
// Name unknown; this is the address-only placeholder.
void FUN_142ab3720()
{
    FUN_142936bcc(&DAT_142be7d80);
}
}   // namespace f4m_142ab3720

// @f4 0x142ab3730
namespace f4m_142ab3730 {
void FUN_142936bcc(void (*)());
void FUN_142be7d90();

void FUN_142ab3730()
{
    FUN_142936bcc(FUN_142be7d90);
}
}   // namespace f4m_142ab3730

// @f4 0x142ab3740
namespace f4m_142ab3740 {
extern unsigned char DAT_145ad6720[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab3740()
{
	FUN_1414a5bf0(DAT_145ad6720, 0);
}
}   // namespace f4m_142ab3740

// @f4 0x142ab3750
namespace f4m_142ab3750 {
extern unsigned char DAT_1438cd038[];
void FUN_142be7da0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab3750() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be7da0);
}
}   // namespace f4m_142ab3750

// @f4 0x142ab3780
namespace f4m_142ab3780 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab3780()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab3780

// @f4 0x142ab3790
namespace f4m_142ab3790 {
void FUN_142936bcc(void (*)());
void FUN_142be7e00();

void FUN_142ab3790()
{
    FUN_142936bcc(FUN_142be7e00);
}
}   // namespace f4m_142ab3790

// @f4 0x142ab37a0
namespace f4m_142ab37a0 {
void FUN_142936bcc(void (*)());
void FUN_142be7e10();

void FUN_142ab37a0()
{
    FUN_142936bcc(FUN_142be7e10);
}
}   // namespace f4m_142ab37a0

// @f4 0x142ab37b0
namespace f4m_142ab37b0 {
void FUN_142936bcc(void (*)());
void FUN_142be7e20();

void FUN_142ab37b0()
{
    FUN_142936bcc(FUN_142be7e20);
}
}   // namespace f4m_142ab37b0

// @f4 0x142ab37c0
namespace f4m_142ab37c0 {
extern float DAT_145ad6738;
extern float DAT_145ad6744;

// Derives one global setting from another at startup.
void FUN_142ab37c0()
{
    DAT_145ad6744 = DAT_145ad6738 * 15.0f;
}
}   // namespace f4m_142ab37c0

// @f4 0x142ab37e0
namespace f4m_142ab37e0 {
extern float DAT_1437b01b0;
extern float DAT_145ad6738;

void FUN_142ab37e0()
{
    DAT_145ad6738 = DAT_1437b01b0;
}
}   // namespace f4m_142ab37e0

// @f4 0x142ab3800
namespace f4m_142ab3800 {
extern unsigned char DAT_145ad6730[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab3800()
{
	FUN_1414a5bf0(DAT_145ad6730, 0);
}
}   // namespace f4m_142ab3800

// @f4 0x142ab3810
namespace f4m_142ab3810 {
extern float DAT_1437b01e4;
extern float DAT_145ad674c;

// Derives one global setting from another at startup.
void FUN_142ab3810()
{
    DAT_145ad674c = 1.0f / DAT_1437b01e4;
}
}   // namespace f4m_142ab3810

// @f4 0x142ab3830
namespace f4m_142ab3830 {
extern float DAT_145ad6744;
extern float DAT_145ad6748;

void FUN_142ab3830()
{
    DAT_145ad6748 = DAT_145ad6744;
}
}   // namespace f4m_142ab3830

// @f4 0x142ab3850
namespace f4m_142ab3850 {
extern float DAT_145ad6738;
extern float DAT_145ad673c;

void FUN_142ab3850()
{
    DAT_145ad673c = DAT_145ad6738;
}
}   // namespace f4m_142ab3850

// @f4 0x142ab3870
namespace f4m_142ab3870 {
extern float DAT_145ad6738;
extern float DAT_145ad6740;

void FUN_142ab3870()
{
    DAT_145ad6740 = DAT_145ad6738;
}
}   // namespace f4m_142ab3870

// @f4 0x142ab3890
namespace f4m_142ab3890 {
extern float DAT_145ad674c;
extern float DAT_145ad6760;
extern float DAT_145ad6764;
extern float DAT_145ad6768;

// Fills three global settings from one at startup.
void FUN_142ab3890()
{
    DAT_145ad6760 = DAT_145ad674c;
    DAT_145ad6764 = DAT_145ad674c;
    DAT_145ad6768 = DAT_145ad674c;
}
}   // namespace f4m_142ab3890

// @f4 0x142ab38c0
namespace f4m_142ab38c0 {
extern float DAT_1437b01e4;
extern float DAT_145ad6750;
extern float DAT_145ad6754;
extern float DAT_145ad6758;

// Fills three global settings from one at startup.
void FUN_142ab38c0()
{
    DAT_145ad6750 = DAT_1437b01e4;
    DAT_145ad6754 = DAT_1437b01e4;
    DAT_145ad6758 = DAT_1437b01e4;
}
}   // namespace f4m_142ab38c0

// @f4 0x142ab38f0
namespace f4m_142ab38f0 {
extern unsigned char DAT_145ad6770[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab38f0()
{
	FUN_1414a5bf0(DAT_145ad6770, 0);
}
}   // namespace f4m_142ab38f0

// @f4 0x142ab3900
namespace f4m_142ab3900 {
extern unsigned char DAT_1438cd038[];
void FUN_142be7e30();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab3900() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be7e30);
}
}   // namespace f4m_142ab3900

// @f4 0x142ab3930
namespace f4m_142ab3930 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab3930()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab3930

// @f4 0x142ab3940
namespace f4m_142ab3940 {
void FUN_142936bcc(void (*)());
void FUN_142be7e90();

void FUN_142ab3940()
{
    FUN_142936bcc(FUN_142be7e90);
}
}   // namespace f4m_142ab3940

// @f4 0x142ab3950
namespace f4m_142ab3950 {
void FUN_142936bcc(void (*)());
void FUN_142be7ea0();

void FUN_142ab3950()
{
    FUN_142936bcc(FUN_142be7ea0);
}
}   // namespace f4m_142ab3950

// @f4 0x142ab3960
namespace f4m_142ab3960 {
void FUN_142936bcc(void (*)());
void FUN_142be7eb0();

void FUN_142ab3960()
{
    FUN_142936bcc(FUN_142be7eb0);
}
}   // namespace f4m_142ab3960

// @f4 0x142ab3970
namespace f4m_142ab3970 {
void FUN_142936bcc(void (*)());
void FUN_142be7ec0();

void FUN_142ab3970()
{
    FUN_142936bcc(FUN_142be7ec0);
}
}   // namespace f4m_142ab3970

// @f4 0x142ab3980
namespace f4m_142ab3980 {
struct FixedString { const char* value; };

extern FixedString DAT_145ad67b0[36];
extern FixedString* FUN_141b41d40(FixedString* result, const char* name);
extern void FUN_142be7ed0();
extern int FUN_142936bcc(void (*callback)());

void FUN_142ab3980()
{
    FUN_141b41d40(&DAT_145ad67b0[0], "bAllowRotation");
    FUN_141b41d40(&DAT_145ad67b0[1], "bAnimationDriven");
    FUN_141b41d40(&DAT_145ad67b0[2], "bFreezeDirectionUpdate");
    FUN_141b41d40(&DAT_145ad67b0[3], "bFreezeRotationUpdate");
    FUN_141b41d40(&DAT_145ad67b0[4], "bFreezeSpeedUpdate");
    FUN_141b41d40(&DAT_145ad67b0[5], "bGraphDriven");
    FUN_141b41d40(&DAT_145ad67b0[6], "bGraphDrivenRotation");
    FUN_141b41d40(&DAT_145ad67b0[7], "bIsSynced");
    FUN_141b41d40(&DAT_145ad67b0[8], "bPathingInterruptibleIdle");
    FUN_141b41d40(&DAT_145ad67b0[9], "bSpeedSynced");
    FUN_141b41d40(&DAT_145ad67b0[10], "bWantFullRagdoll");
    FUN_141b41d40(&DAT_145ad67b0[11], "IsSprinting");
    FUN_141b41d40(&DAT_145ad67b0[12], "IsBlocking");
    FUN_141b41d40(&DAT_145ad67b0[13], "iSyncForwardState");
    FUN_141b41d40(&DAT_145ad67b0[14], "iSyncSprintState");
    FUN_141b41d40(&DAT_145ad67b0[15], "pipboyUp");
    FUN_141b41d40(&DAT_145ad67b0[16], "bAdjust1stPersonFOV");
    FUN_141b41d40(&DAT_145ad67b0[17], "bRenderFirstPersonInWorld");
    FUN_141b41d40(&DAT_145ad67b0[18], "bBlockPOVSwitch");
    FUN_141b41d40(&DAT_145ad67b0[19], "bForceIdleStop");
    FUN_141b41d40(&DAT_145ad67b0[20], "bEquipOk");
    FUN_141b41d40(&DAT_145ad67b0[21], "IsBusy");
    FUN_141b41d40(&DAT_145ad67b0[22], "AimHeadingCurrent");
    FUN_141b41d40(&DAT_145ad67b0[23], "AimPitchCurrent");
    FUN_141b41d40(&DAT_145ad67b0[24], "iSyncGunDown");
    FUN_141b41d40(&DAT_145ad67b0[25], "iSyncReadyAlertRelaxed");
    FUN_141b41d40(&DAT_145ad67b0[26], "IsAttackReady");
    FUN_141b41d40(&DAT_145ad67b0[27], "bDisableAttackReady");
    FUN_141b41d40(&DAT_145ad67b0[28], "bIsInFlavor");
    FUN_141b41d40(&DAT_145ad67b0[29], "AimHeadingMaxCCW");
    FUN_141b41d40(&DAT_145ad67b0[30], "AimHeadingMaxCW");
    FUN_141b41d40(&DAT_145ad67b0[31], "bAimActive");
    FUN_141b41d40(&DAT_145ad67b0[32], "bAimEnabled");
    FUN_141b41d40(&DAT_145ad67b0[33], "bSupportedDeathAnim");
    FUN_141b41d40(&DAT_145ad67b0[34], "isMirrored");
    FUN_141b41d40(&DAT_145ad67b0[35], "bDisableInterp");
    FUN_142936bcc(FUN_142be7ed0);
}
}   // namespace f4m_142ab3980

// @f4 0x142ab3c40
namespace f4m_142ab3c40 {
extern float DAT_145ad6788;
extern float DAT_145ad6794;

// Derives one global setting from another at startup.
void FUN_142ab3c40()
{
    DAT_145ad6794 = DAT_145ad6788 * 15.0f;
}
}   // namespace f4m_142ab3c40

// @f4 0x142ab3c60
namespace f4m_142ab3c60 {
extern float DAT_1437b0210;
extern float DAT_145ad6788;

void FUN_142ab3c60()
{
    DAT_145ad6788 = DAT_1437b0210;
}
}   // namespace f4m_142ab3c60

// @f4 0x142ab3c80
namespace f4m_142ab3c80 {
extern unsigned char DAT_145ad6780[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab3c80()
{
	FUN_1414a5bf0(DAT_145ad6780, 0);
}
}   // namespace f4m_142ab3c80

// @f4 0x142ab3c90
namespace f4m_142ab3c90 {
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
extern Setting DAT_1437b0248;   // INISetting "bUseContoursToControlSpeeds:Animation"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142be7f10();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseContoursToControlSpeeds:Animation": registers it with the INISettingCollection.
// src: STRING "bUseContoursToControlSpeeds:Animation" (the key of the setting at DAT_1437b0248)
void InitINISetting_bUseContoursToControlSpeeds_Animation()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1437b0248);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142be7f10);
}
}   // namespace f4m_142ab3c90

// @f4 0x142ab3cf0
namespace f4m_142ab3cf0 {
extern float DAT_1437b0244;
extern float DAT_145ad679c;

// Derives one global setting from another at startup.
void FUN_142ab3cf0()
{
    DAT_145ad679c = 1.0f / DAT_1437b0244;
}
}   // namespace f4m_142ab3cf0

// @f4 0x142ab3d10
namespace f4m_142ab3d10 {
extern float DAT_145ad6794;
extern float DAT_145ad6798;

void FUN_142ab3d10()
{
    DAT_145ad6798 = DAT_145ad6794;
}
}   // namespace f4m_142ab3d10

// @f4 0x142ab3d30
namespace f4m_142ab3d30 {
extern float DAT_145ad6794;
extern float DAT_145ad67a0;

void FUN_142ab3d30()
{
    DAT_145ad67a0 = DAT_145ad6794;
}
}   // namespace f4m_142ab3d30

// @f4 0x142ab3d50
namespace f4m_142ab3d50 {
extern float DAT_145ad6788;
extern float DAT_145ad678c;

void FUN_142ab3d50()
{
    DAT_145ad678c = DAT_145ad6788;
}
}   // namespace f4m_142ab3d50

// @f4 0x142ab3d70
namespace f4m_142ab3d70 {
extern float DAT_145ad6788;
extern float DAT_145ad6790;

void FUN_142ab3d70()
{
    DAT_145ad6790 = DAT_145ad6788;
}
}   // namespace f4m_142ab3d70

// @f4 0x142ab3d90
namespace f4m_142ab3d90 {
extern float DAT_145ad679c;
extern float DAT_145ad68e0;
extern float DAT_145ad68e4;
extern float DAT_145ad68e8;

// Fills three global settings from one at startup.
void FUN_142ab3d90()
{
    DAT_145ad68e0 = DAT_145ad679c;
    DAT_145ad68e4 = DAT_145ad679c;
    DAT_145ad68e8 = DAT_145ad679c;
}
}   // namespace f4m_142ab3d90

// @f4 0x142ab3dc0
namespace f4m_142ab3dc0 {
extern float DAT_1437b0244;
extern float DAT_145ad68d0;
extern float DAT_145ad68d4;
extern float DAT_145ad68d8;

// Fills three global settings from one at startup.
void FUN_142ab3dc0()
{
    DAT_145ad68d0 = DAT_1437b0244;
    DAT_145ad68d4 = DAT_1437b0244;
    DAT_145ad68d8 = DAT_1437b0244;
}
}   // namespace f4m_142ab3dc0

// @f4 0x142ab3ef0
namespace f4m_142ab3ef0 {
extern float DAT_145ad6a58;
extern float DAT_145ad6a64;

// Derives one global setting from another at startup.
void FUN_142ab3ef0()
{
    DAT_145ad6a64 = DAT_145ad6a58 * 15.0f;
}
}   // namespace f4m_142ab3ef0

// @f4 0x142ab3f10
namespace f4m_142ab3f10 {
extern float DAT_1437b18c8;
extern float DAT_145ad6a58;

void FUN_142ab3f10()
{
    DAT_145ad6a58 = DAT_1437b18c8;
}
}   // namespace f4m_142ab3f10

// @f4 0x142ab3f30
namespace f4m_142ab3f30 {
extern unsigned char DAT_145ad6a50[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab3f30()
{
	FUN_1414a5bf0(DAT_145ad6a50, 0);
}
}   // namespace f4m_142ab3f30

// @f4 0x142ab3f40
namespace f4m_142ab3f40 {
extern float DAT_1437b18fc;
extern float DAT_145ad6a6c;

// Derives one global setting from another at startup.
void FUN_142ab3f40()
{
    DAT_145ad6a6c = 1.0f / DAT_1437b18fc;
}
}   // namespace f4m_142ab3f40

// @f4 0x142ab3f60
namespace f4m_142ab3f60 {
extern float DAT_145ad6a64;
extern float DAT_145ad6a68;

void FUN_142ab3f60()
{
    DAT_145ad6a68 = DAT_145ad6a64;
}
}   // namespace f4m_142ab3f60

// @f4 0x142ab3f80
namespace f4m_142ab3f80 {
extern float DAT_145ad6a64;
extern float DAT_145ad6a70;

void FUN_142ab3f80()
{
    DAT_145ad6a70 = DAT_145ad6a64;
}
}   // namespace f4m_142ab3f80

// @f4 0x142ab3fa0
namespace f4m_142ab3fa0 {
extern float DAT_145ad6a58;
extern float DAT_145ad6a5c;

void FUN_142ab3fa0()
{
    DAT_145ad6a5c = DAT_145ad6a58;
}
}   // namespace f4m_142ab3fa0

// @f4 0x142ab3fc0
namespace f4m_142ab3fc0 {
extern float DAT_145ad6a58;
extern float DAT_145ad6a60;

void FUN_142ab3fc0()
{
    DAT_145ad6a60 = DAT_145ad6a58;
}
}   // namespace f4m_142ab3fc0

// @f4 0x142ab3fe0
namespace f4m_142ab3fe0 {
extern float DAT_145ad6a6c;
extern float DAT_145ad6a90;
extern float DAT_145ad6a94;
extern float DAT_145ad6a98;

// Fills three global settings from one at startup.
void FUN_142ab3fe0()
{
    DAT_145ad6a90 = DAT_145ad6a6c;
    DAT_145ad6a94 = DAT_145ad6a6c;
    DAT_145ad6a98 = DAT_145ad6a6c;
}
}   // namespace f4m_142ab3fe0
