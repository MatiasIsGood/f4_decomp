// src/f4staging/f4blk_142a60000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a69250
namespace f4m_142a69250 {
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
extern Setting DAT_14374a8b8;   // INISetting "uSurfaceFPS:Water"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bbff40();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uSurfaceFPS:Water": registers it with the INISettingCollection.
// src: STRING "uSurfaceFPS:Water" (the key of the setting at DAT_14374a8b8)
void InitINISetting_uSurfaceFPS_Water()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14374a8b8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bbff40);
}
}   // namespace f4m_142a69250

// @f4 0x142a692b0
namespace f4m_142a692b0 {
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
extern Setting DAT_14374a690;   // INISetting "iWaterBlurAmount:Water"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bbff80();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iWaterBlurAmount:Water": registers it with the INISettingCollection.
// src: STRING "iWaterBlurAmount:Water" (the key of the setting at DAT_14374a690)
void InitINISetting_iWaterBlurAmount_Water()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14374a690);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bbff80);
}
}   // namespace f4m_142a692b0

// @f4 0x142a69310
namespace f4m_142a69310 {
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
extern Setting DAT_14374a810;   // INISetting "uMaxExteriorWaterReflections:Water"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bbffc0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uMaxExteriorWaterReflections:Water": registers it with the INISettingCollection.
// src: STRING "uMaxExteriorWaterReflections:Water" (the key of the setting at DAT_14374a810)
void InitINISetting_uMaxExteriorWaterReflections_Water()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14374a810);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bbffc0);
}
}   // namespace f4m_142a69310

// @f4 0x142a69370
namespace f4m_142a69370 {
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
extern Setting DAT_14374a828;   // INISetting "uMaxInteriorWaterReflections:Water"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bc0000();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uMaxInteriorWaterReflections:Water": registers it with the INISettingCollection.
// src: STRING "uMaxInteriorWaterReflections:Water" (the key of the setting at DAT_14374a828)
void InitINISetting_uMaxInteriorWaterReflections_Water()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14374a828);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bc0000);
}
}   // namespace f4m_142a69370

// @f4 0x142a693d0
namespace f4m_142a693d0 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_145a57ad8;
extern float DAT_145a57adc;
extern float DAT_145a57ae0;

void FUN_142a693d0()
{
    DAT_145a57ad8 = DAT_145c08da0;
    DAT_145a57adc = DAT_145c08da4;
    DAT_145a57ae0 = DAT_145c08da8;
}
}   // namespace f4m_142a693d0

// @f4 0x142a69410
namespace f4m_142a69410 {
extern float DAT_145a57aa0;
extern float DAT_145a57aac;

// Derives one global setting from another at startup.
void FUN_142a69410()
{
    DAT_145a57aac = DAT_145a57aa0 * 15.0f;
}
}   // namespace f4m_142a69410

// @f4 0x142a69430
namespace f4m_142a69430 {
extern float DAT_14374a5b0;
extern float DAT_145a57aa0;

void FUN_142a69430()
{
    DAT_145a57aa0 = DAT_14374a5b0;
}
}   // namespace f4m_142a69430

// @f4 0x142a69450
namespace f4m_142a69450 {
extern unsigned char DAT_145a57a98[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a69450()
{
	FUN_1414a5bf0(DAT_145a57a98, 0);
}
}   // namespace f4m_142a69450

// @f4 0x142a69460
namespace f4m_142a69460 {
extern uint8_t DAT_145a57ab8;
void* FUN_141c23d00(void*);

void* FUN_142a69460(void) {
    return FUN_141c23d00(&DAT_145a57ab8);
}
}   // namespace f4m_142a69460

// @f4 0x142a69470
namespace f4m_142a69470 {
extern float DAT_14374a908;
extern float DAT_145a57ab4;

// Derives one global setting from another at startup.
void FUN_142a69470()
{
    DAT_145a57ab4 = 1.0f / DAT_14374a908;
}
}   // namespace f4m_142a69470

// @f4 0x142a69490
namespace f4m_142a69490 {
extern float DAT_145a57aac;
extern float DAT_145a57ab0;

void FUN_142a69490()
{
    DAT_145a57ab0 = DAT_145a57aac;
}
}   // namespace f4m_142a69490

// @f4 0x142a69520
namespace f4m_142a69520 {
extern float DAT_145a57aa0;
extern float DAT_145a57aa4;

void FUN_142a69520()
{
    DAT_145a57aa4 = DAT_145a57aa0;
}
}   // namespace f4m_142a69520

// @f4 0x142a69540
namespace f4m_142a69540 {
extern float DAT_145a57aa0;
extern float DAT_145a57aa8;

void FUN_142a69540()
{
    DAT_145a57aa8 = DAT_145a57aa0;
}
}   // namespace f4m_142a69540

// @f4 0x142a695c0
namespace f4m_142a695c0 {
extern float DAT_145a57ab4;
extern float DAT_145a57b00;
extern float DAT_145a57b04;
extern float DAT_145a57b08;

// Fills three global settings from one at startup.
void FUN_142a695c0()
{
    DAT_145a57b00 = DAT_145a57ab4;
    DAT_145a57b04 = DAT_145a57ab4;
    DAT_145a57b08 = DAT_145a57ab4;
}
}   // namespace f4m_142a695c0

// @f4 0x142a695f0
namespace f4m_142a695f0 {
extern float DAT_14374a908;
extern float DAT_145a57af0;
extern float DAT_145a57af4;
extern float DAT_145a57af8;

// Fills three global settings from one at startup.
void FUN_142a695f0()
{
    DAT_145a57af0 = DAT_14374a908;
    DAT_145a57af4 = DAT_14374a908;
    DAT_145a57af8 = DAT_14374a908;
}
}   // namespace f4m_142a695f0

// @f4 0x142a69620
namespace f4m_142a69620 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc00c0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a69620() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc00c0);
}
}   // namespace f4m_142a69620

// @f4 0x142a69650
namespace f4m_142a69650 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_142a69650(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a69650

// @f4 0x142a69660
namespace f4m_142a69660 {
extern uint8_t DAT_142bc0120;
void* FUN_142936bcc(void*);

void* FUN_142a69660(void) {
    return FUN_142936bcc(&DAT_142bc0120);
}
}   // namespace f4m_142a69660

// @f4 0x142a69670
namespace f4m_142a69670 {
extern uint8_t DAT_142bc0130;
void* FUN_142936bcc(void*);

void* FUN_142a69670(void) {
    return FUN_142936bcc(&DAT_142bc0130);
}
}   // namespace f4m_142a69670

// @f4 0x142a69680
namespace f4m_142a69680 {
extern unsigned char DAT_145a57b70[];
extern unsigned char DAT_145a57b80[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc0140();

void FUN_142a69680()
{
    FUN_141b10fd0(DAT_145a57b70);
    FUN_141b10d00(DAT_145a57b80);
    FUN_142936bcc(FUN_142bc0140);
}
}   // namespace f4m_142a69680

// @f4 0x142a696b0
namespace f4m_142a696b0 {
extern unsigned char DAT_145a57b50[];
extern unsigned char DAT_145a57b60[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc0200();

void FUN_142a696b0()
{
    FUN_141b10fd0(DAT_145a57b50);
    FUN_141b10d00(DAT_145a57b60);
    FUN_142936bcc(FUN_142bc0200);
}
}   // namespace f4m_142a696b0

// @f4 0x142a696e0
namespace f4m_142a696e0 {
extern unsigned char DAT_145a57b88[];
extern unsigned char DAT_145a57b98[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc02c0();

void FUN_142a696e0()
{
    FUN_141b10fd0(DAT_145a57b88);
    FUN_141b10d00(DAT_145a57b98);
    FUN_142936bcc(FUN_142bc02c0);
}
}   // namespace f4m_142a696e0

// @f4 0x142a69710
namespace f4m_142a69710 {
extern unsigned char DAT_145a57b48[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a69710()
{
	FUN_1414a5bf0(DAT_145a57b48, 0);
}
}   // namespace f4m_142a69710

// @f4 0x142a69720
namespace f4m_142a69720 {
extern const char DAT_142d03064[];  // "ASSU"
extern const char DAT_142d03070[];  // "Assualt Actor Event"
extern unsigned int DAT_14374ab0c;
extern unsigned char DAT_145a57b70[];
extern "C" __declspec(thread) int DAT_146a8c9c0;

void FUN_1407e6c30(); // BGSAssualtActorEvent::CreateMembers  // src: PDB 1.10.155
void* FUN_14038ad70(); // BSTSingletonImplicit<BGSStoryEventManager>::QInstance  // src: PDB 1.10.155
unsigned int FUN_1407ed0b0(void* manager, const char* eventName, const char* eventCode, void* memberArray, bool flag); // BGSStoryEventManager::RegisterEvent  // src: PDB 1.10.155

// dynamic initializer for 'RegisterBGSAssualtActorEvent'  // src: PDB 1.10.155
unsigned int FUN_142a69720()
{
    int savedGuard = DAT_146a8c9c0;
    DAT_146a8c9c0 = 108;

    FUN_1407e6c30();
    void* manager = FUN_14038ad70();
    unsigned int result = FUN_1407ed0b0(manager, DAT_142d03070, DAT_142d03064, DAT_145a57b70, false);

    DAT_146a8c9c0 = savedGuard;
    DAT_14374ab0c = result;
    return result;
}
}   // namespace f4m_142a69720

// @f4 0x142a69790
namespace f4m_142a69790 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57b50[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab08;

void FUN_1407e6de0() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Kill Actor Event", id "KILL"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterKillActorEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407e6de0();
    DAT_14374ab08 = FUN_1407ed0b0(FUN_14038ad70(), "Kill Actor Event", "KILL", DAT_145a57b50, false);
}
}   // namespace f4m_142a69790

// @f4 0x142a69800
namespace f4m_142a69800 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57b88[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab10;

void FUN_1407e6ff0() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Trigger Mine Explosion Event", id "TMEE"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterTriggerMineExplosionEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407e6ff0();
    DAT_14374ab10 = FUN_1407ed0b0(FUN_14038ad70(), "Trigger Mine Explosion Event", "TMEE", DAT_145a57b88, false);
}
}   // namespace f4m_142a69800

// @f4 0x142a698d0
namespace f4m_142a698d0 {
extern unsigned char DAT_145a57c40[];
extern unsigned char DAT_145a57c50[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc0400();

void FUN_142a698d0()
{
    FUN_141b10fd0(DAT_145a57c40);
    FUN_141b10d00(DAT_145a57c50);
    FUN_142936bcc(FUN_142bc0400);
}
}   // namespace f4m_142a698d0

// @f4 0x142a69900
namespace f4m_142a69900 {
extern unsigned char DAT_145a57e38[];
extern unsigned char DAT_145a57e48[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc04c0();

void FUN_142a69900()
{
    FUN_141b10fd0(DAT_145a57e38);
    FUN_141b10d00(DAT_145a57e48);
    FUN_142936bcc(FUN_142bc04c0);
}
}   // namespace f4m_142a69900

// @f4 0x142a69930
namespace f4m_142a69930 {
extern unsigned char DAT_145a57eb0[];
extern unsigned char DAT_145a57ec0[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc0580();

void FUN_142a69930()
{
    FUN_141b10fd0(DAT_145a57eb0);
    FUN_141b10d00(DAT_145a57ec0);
    FUN_142936bcc(FUN_142bc0580);
}
}   // namespace f4m_142a69930

// @f4 0x142a69960
namespace f4m_142a69960 {
extern unsigned char DAT_145a57d58[];
extern unsigned char DAT_145a57d68[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc0640();

void FUN_142a69960()
{
    FUN_141b10fd0(DAT_145a57d58);
    FUN_141b10d00(DAT_145a57d68);
    FUN_142936bcc(FUN_142bc0640);
}
}   // namespace f4m_142a69960

// @f4 0x142a69990
namespace f4m_142a69990 {
extern unsigned char DAT_145a57e50[];
extern unsigned char DAT_145a57e60[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc0700();

void FUN_142a69990()
{
    FUN_141b10fd0(DAT_145a57e50);
    FUN_141b10d00(DAT_145a57e60);
    FUN_142936bcc(FUN_142bc0700);
}
}   // namespace f4m_142a69990

// @f4 0x142a699c0
namespace f4m_142a699c0 {
extern unsigned char DAT_145a57ba8[];
extern unsigned char DAT_145a57bb8[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc07c0();

void FUN_142a699c0()
{
    FUN_141b10fd0(DAT_145a57ba8);
    FUN_141b10d00(DAT_145a57bb8);
    FUN_142936bcc(FUN_142bc07c0);
}
}   // namespace f4m_142a699c0

// @f4 0x142a699f0
namespace f4m_142a699f0 {
extern unsigned char DAT_145a57bc8[];
extern unsigned char DAT_145a57bd8[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc0880();

void FUN_142a699f0()
{
    FUN_141b10fd0(DAT_145a57bc8);
    FUN_141b10d00(DAT_145a57bd8);
    FUN_142936bcc(FUN_142bc0880);
}
}   // namespace f4m_142a699f0

// @f4 0x142a69a20
namespace f4m_142a69a20 {
extern unsigned char DAT_145a57c70[];
extern unsigned char DAT_145a57c80[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc0940();

void FUN_142a69a20()
{
    FUN_141b10fd0(DAT_145a57c70);
    FUN_141b10d00(DAT_145a57c80);
    FUN_142936bcc(FUN_142bc0940);
}
}   // namespace f4m_142a69a20

// @f4 0x142a69a50
namespace f4m_142a69a50 {
extern unsigned char DAT_145a57e20[];
extern unsigned char DAT_145a57e30[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc0a00();

void FUN_142a69a50()
{
    FUN_141b10fd0(DAT_145a57e20);
    FUN_141b10d00(DAT_145a57e30);
    FUN_142936bcc(FUN_142bc0a00);
}
}   // namespace f4m_142a69a50

// @f4 0x142a69a80
namespace f4m_142a69a80 {
extern unsigned char DAT_145a57cc0[];
extern unsigned char DAT_145a57cd0[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc0ac0();

void FUN_142a69a80()
{
    FUN_141b10fd0(DAT_145a57cc0);
    FUN_141b10d00(DAT_145a57cd0);
    FUN_142936bcc(FUN_142bc0ac0);
}
}   // namespace f4m_142a69a80

// @f4 0x142a69ab0
namespace f4m_142a69ab0 {
extern unsigned char DAT_145a57bf8[];
extern unsigned char DAT_145a57c08[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc0b80();

void FUN_142a69ab0()
{
    FUN_141b10fd0(DAT_145a57bf8);
    FUN_141b10d00(DAT_145a57c08);
    FUN_142936bcc(FUN_142bc0b80);
}
}   // namespace f4m_142a69ab0

// @f4 0x142a69ae0
namespace f4m_142a69ae0 {
extern unsigned char DAT_145a57cf0[];
extern unsigned char DAT_145a57d00[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc0c40();

void FUN_142a69ae0()
{
    FUN_141b10fd0(DAT_145a57cf0);
    FUN_141b10d00(DAT_145a57d00);
    FUN_142936bcc(FUN_142bc0c40);
}
}   // namespace f4m_142a69ae0

// @f4 0x142a69b10
namespace f4m_142a69b10 {
extern unsigned char DAT_145a57de8[];
extern unsigned char DAT_145a57df8[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc0d00();

void FUN_142a69b10()
{
    FUN_141b10fd0(DAT_145a57de8);
    FUN_141b10d00(DAT_145a57df8);
    FUN_142936bcc(FUN_142bc0d00);
}
}   // namespace f4m_142a69b10

// @f4 0x142a69b40
namespace f4m_142a69b40 {
extern unsigned char DAT_145a57c28[];
extern unsigned char DAT_145a57c38[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc0dc0();

void FUN_142a69b40()
{
    FUN_141b10fd0(DAT_145a57c28);
    FUN_141b10d00(DAT_145a57c38);
    FUN_142936bcc(FUN_142bc0dc0);
}
}   // namespace f4m_142a69b40

// @f4 0x142a69b70
namespace f4m_142a69b70 {
extern unsigned char DAT_145a57d70[];
extern unsigned char DAT_145a57d80[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc0e80();

void FUN_142a69b70()
{
    FUN_141b10fd0(DAT_145a57d70);
    FUN_141b10d00(DAT_145a57d80);
    FUN_142936bcc(FUN_142bc0e80);
}
}   // namespace f4m_142a69b70

// @f4 0x142a69ba0
namespace f4m_142a69ba0 {
extern unsigned char DAT_145a57ee8[];
extern unsigned char DAT_145a57ef8[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc0f40();

void FUN_142a69ba0()
{
    FUN_141b10fd0(DAT_145a57ee8);
    FUN_141b10d00(DAT_145a57ef8);
    FUN_142936bcc(FUN_142bc0f40);
}
}   // namespace f4m_142a69ba0

// @f4 0x142a69bd0
namespace f4m_142a69bd0 {
extern unsigned char DAT_145a57c10[];
extern unsigned char DAT_145a57c20[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc1000();

void FUN_142a69bd0()
{
    FUN_141b10fd0(DAT_145a57c10);
    FUN_141b10d00(DAT_145a57c20);
    FUN_142936bcc(FUN_142bc1000);
}
}   // namespace f4m_142a69bd0

// @f4 0x142a69c00
namespace f4m_142a69c00 {
extern unsigned char DAT_145a57d08[];
extern unsigned char DAT_145a57d18[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc10c0();

void FUN_142a69c00()
{
    FUN_141b10fd0(DAT_145a57d08);
    FUN_141b10d00(DAT_145a57d18);
    FUN_142936bcc(FUN_142bc10c0);
}
}   // namespace f4m_142a69c00

// @f4 0x142a69c30
namespace f4m_142a69c30 {
extern unsigned char DAT_145a57ca8[];
extern unsigned char DAT_145a57cb8[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc1180();

void FUN_142a69c30()
{
    FUN_141b10fd0(DAT_145a57ca8);
    FUN_141b10d00(DAT_145a57cb8);
    FUN_142936bcc(FUN_142bc1180);
}
}   // namespace f4m_142a69c30

// @f4 0x142a69c60
namespace f4m_142a69c60 {
extern unsigned char DAT_145a57d38[];
extern unsigned char DAT_145a57d48[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc1240();

void FUN_142a69c60()
{
    FUN_141b10fd0(DAT_145a57d38);
    FUN_141b10d00(DAT_145a57d48);
    FUN_142936bcc(FUN_142bc1240);
}
}   // namespace f4m_142a69c60

// @f4 0x142a69c90
namespace f4m_142a69c90 {
extern unsigned char DAT_145a57ec8[];
extern unsigned char DAT_145a57ed8[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc1300();

void FUN_142a69c90()
{
    FUN_141b10fd0(DAT_145a57ec8);
    FUN_141b10d00(DAT_145a57ed8);
    FUN_142936bcc(FUN_142bc1300);
}
}   // namespace f4m_142a69c90

// @f4 0x142a69cc0
namespace f4m_142a69cc0 {
extern unsigned char DAT_145a57db8[];
extern unsigned char DAT_145a57dc8[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc13c0();

void FUN_142a69cc0()
{
    FUN_141b10fd0(DAT_145a57db8);
    FUN_141b10d00(DAT_145a57dc8);
    FUN_142936bcc(FUN_142bc13c0);
}
}   // namespace f4m_142a69cc0

// @f4 0x142a69cf0
namespace f4m_142a69cf0 {
extern unsigned char DAT_145a57e80[];
extern unsigned char DAT_145a57e90[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc1480();

void FUN_142a69cf0()
{
    FUN_141b10fd0(DAT_145a57e80);
    FUN_141b10d00(DAT_145a57e90);
    FUN_142936bcc(FUN_142bc1480);
}
}   // namespace f4m_142a69cf0

// @f4 0x142a69d20
namespace f4m_142a69d20 {
extern unsigned char DAT_145a57cd8[];
extern unsigned char DAT_145a57ce8[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc1540();

void FUN_142a69d20()
{
    FUN_141b10fd0(DAT_145a57cd8);
    FUN_141b10d00(DAT_145a57ce8);
    FUN_142936bcc(FUN_142bc1540);
}
}   // namespace f4m_142a69d20

// @f4 0x142a69d50
namespace f4m_142a69d50 {
extern unsigned char DAT_145a57e68[];
extern unsigned char DAT_145a57e78[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc1600();

void FUN_142a69d50()
{
    FUN_141b10fd0(DAT_145a57e68);
    FUN_141b10d00(DAT_145a57e78);
    FUN_142936bcc(FUN_142bc1600);
}
}   // namespace f4m_142a69d50

// @f4 0x142a69d80
namespace f4m_142a69d80 {
extern unsigned char DAT_145a57da0[];
extern unsigned char DAT_145a57db0[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc16c0();

void FUN_142a69d80()
{
    FUN_141b10fd0(DAT_145a57da0);
    FUN_141b10d00(DAT_145a57db0);
    FUN_142936bcc(FUN_142bc16c0);
}
}   // namespace f4m_142a69d80

// @f4 0x142a69db0
namespace f4m_142a69db0 {
extern unsigned char DAT_145a57c90[];
extern unsigned char DAT_145a57ca0[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc1780();

void FUN_142a69db0()
{
    FUN_141b10fd0(DAT_145a57c90);
    FUN_141b10d00(DAT_145a57ca0);
    FUN_142936bcc(FUN_142bc1780);
}
}   // namespace f4m_142a69db0

// @f4 0x142a69de0
namespace f4m_142a69de0 {
extern unsigned char DAT_145a57f00[];
extern unsigned char DAT_145a57f10[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc1840();

void FUN_142a69de0()
{
    FUN_141b10fd0(DAT_145a57f00);
    FUN_141b10d00(DAT_145a57f10);
    FUN_142936bcc(FUN_142bc1840);
}
}   // namespace f4m_142a69de0

// @f4 0x142a69e10
namespace f4m_142a69e10 {
extern unsigned char DAT_145a57d88[];
extern unsigned char DAT_145a57d98[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc1900();

void FUN_142a69e10()
{
    FUN_141b10fd0(DAT_145a57d88);
    FUN_141b10d00(DAT_145a57d98);
    FUN_142936bcc(FUN_142bc1900);
}
}   // namespace f4m_142a69e10

// @f4 0x142a69e40
namespace f4m_142a69e40 {
extern unsigned char DAT_145a57d20[];
extern unsigned char DAT_145a57d30[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc19c0();

void FUN_142a69e40()
{
    FUN_141b10fd0(DAT_145a57d20);
    FUN_141b10d00(DAT_145a57d30);
    FUN_142936bcc(FUN_142bc19c0);
}
}   // namespace f4m_142a69e40

// @f4 0x142a69e70
namespace f4m_142a69e70 {
extern unsigned char DAT_145a57c58[];
extern unsigned char DAT_145a57c68[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc1a80();

void FUN_142a69e70()
{
    FUN_141b10fd0(DAT_145a57c58);
    FUN_141b10d00(DAT_145a57c68);
    FUN_142936bcc(FUN_142bc1a80);
}
}   // namespace f4m_142a69e70

// @f4 0x142a69ea0
namespace f4m_142a69ea0 {
extern unsigned char DAT_145a57be0[];
extern unsigned char DAT_145a57bf0[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc1b40();

void FUN_142a69ea0()
{
    FUN_141b10fd0(DAT_145a57be0);
    FUN_141b10d00(DAT_145a57bf0);
    FUN_142936bcc(FUN_142bc1b40);
}
}   // namespace f4m_142a69ea0

// @f4 0x142a69ed0
namespace f4m_142a69ed0 {
extern unsigned char DAT_145a57dd0[];
extern unsigned char DAT_145a57de0[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc1c00();

void FUN_142a69ed0()
{
    FUN_141b10fd0(DAT_145a57dd0);
    FUN_141b10d00(DAT_145a57de0);
    FUN_142936bcc(FUN_142bc1c00);
}
}   // namespace f4m_142a69ed0

// @f4 0x142a69f00
namespace f4m_142a69f00 {
extern unsigned char DAT_145a57e98[];
extern unsigned char DAT_145a57ea8[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc1cc0();

void FUN_142a69f00()
{
    FUN_141b10fd0(DAT_145a57e98);
    FUN_141b10d00(DAT_145a57ea8);
    FUN_142936bcc(FUN_142bc1cc0);
}
}   // namespace f4m_142a69f00

// @f4 0x142a69f30
namespace f4m_142a69f30 {
extern unsigned char DAT_145a57e00[];
extern unsigned char DAT_145a57e10[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc1d80();

void FUN_142a69f30()
{
    FUN_141b10fd0(DAT_145a57e00);
    FUN_141b10d00(DAT_145a57e10);
    FUN_142936bcc(FUN_142bc1d80);
}
}   // namespace f4m_142a69f30

// @f4 0x142a69f60
namespace f4m_142a69f60 {
extern unsigned char DAT_145a57ba0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a69f60()
{
	FUN_1414a5bf0(DAT_145a57ba0, 0);
}
}   // namespace f4m_142a69f60

// @f4 0x142a69f70
namespace f4m_142a69f70 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57c40[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab80;

void FUN_1407e9880() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Player Add Item", id "AIPL"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterPlayerAddItemEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407e9880();
    DAT_14374ab80 = FUN_1407ed0b0(FUN_14038ad70(), "Player Add Item", "AIPL", DAT_145a57c40, false);
}
}   // namespace f4m_142a69f70

// @f4 0x142a69fe0
namespace f4m_142a69fe0 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57e38[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab44;

void FUN_1407e9af0() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Arrest Event", id "ARRT"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterArrestEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407e9af0();
    DAT_14374ab44 = FUN_1407ed0b0(FUN_14038ad70(), "Arrest Event", "ARRT", DAT_145a57e38, false);
}
}   // namespace f4m_142a69fe0
