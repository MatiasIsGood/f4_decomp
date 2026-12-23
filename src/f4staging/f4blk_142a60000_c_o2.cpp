// src/f4staging/f4blk_142a60000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142a6c020
namespace f4m_142a6c020 {
extern unsigned char DAT_145a583e0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2570();

void FUN_142a6c020()
{
    FUN_1402d1b70(DAT_145a583e0, "RobotModCameraSwitchDO_SC", 6, "The action that gets called when the player presses a camera switch button in robot mod menu.");
    FUN_142936bcc(FUN_142bc2570);
}
}   // namespace f4m_142a6c020

// @f4 0x142a6c060
namespace f4m_142a6c060 {
struct GlobalObject;
extern GlobalObject DAT_14374b490;
void FUN_141b10d00(GlobalObject* object);
void FUN_142bc2580();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a6c060()
{
    FUN_141b10d00(&DAT_14374b490);
    return FUN_142936bcc(FUN_142bc2580);
}
}   // namespace f4m_142a6c060

// @f4 0x142a6c080
namespace f4m_142a6c080 {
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
extern Setting DAT_14374b438;   // INISetting "bApplyFootSyncVelocityChange:Animation"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bc2650();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bApplyFootSyncVelocityChange:Animation": registers it with the INISettingCollection.
// src: STRING "bApplyFootSyncVelocityChange:Animation" (the key of the setting at DAT_14374b438)
void InitINISetting_bApplyFootSyncVelocityChange_Animation()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14374b438);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bc2650);
}
}   // namespace f4m_142a6c080

// @f4 0x142a6c0e0
namespace f4m_142a6c0e0 {
extern float DAT_14374b400;
extern float DAT_145a580ec;

// Derives one global setting from another at startup.
void FUN_142a6c0e0()
{
    DAT_145a580ec = 1.0f / DAT_14374b400;
}
}   // namespace f4m_142a6c0e0

// @f4 0x142a6c100
namespace f4m_142a6c100 {
extern float DAT_145a580e0;
extern float DAT_145a58100;

void FUN_142a6c100()
{
    DAT_145a58100 = DAT_145a580e0;
}
}   // namespace f4m_142a6c100

// @f4 0x142a6c120
namespace f4m_142a6c120 {
extern float DAT_145a580e0;
extern float DAT_145a580e8;

void FUN_142a6c120()
{
    DAT_145a580e8 = DAT_145a580e0;
}
}   // namespace f4m_142a6c120

// @f4 0x142a6c1b0
namespace f4m_142a6c1b0 {
extern float DAT_145a580e4;
extern float DAT_145a580f8;

void FUN_142a6c1b0()
{
    DAT_145a580f8 = DAT_145a580e4;
}
}   // namespace f4m_142a6c1b0

// @f4 0x142a6c1d0
namespace f4m_142a6c1d0 {
extern float DAT_145a580e4;
extern float DAT_145a580fc;

void FUN_142a6c1d0()
{
    DAT_145a580fc = DAT_145a580e4;
}
}   // namespace f4m_142a6c1d0

// @f4 0x142a6c1f0
namespace f4m_142a6c1f0 {
extern uint8_t DAT_142bc26f0;
void* FUN_142936bcc(void*);

void* FUN_142a6c1f0(void) {
    return FUN_142936bcc(&DAT_142bc26f0);
}
}   // namespace f4m_142a6c1f0

// @f4 0x142a6c2c0
namespace f4m_142a6c2c0 {
extern float DAT_145a580ec;
extern float DAT_145a58590;
extern float DAT_145a58594;
extern float DAT_145a58598;

// Fills three global settings from one at startup.
void FUN_142a6c2c0()
{
    DAT_145a58590 = DAT_145a580ec;
    DAT_145a58594 = DAT_145a580ec;
    DAT_145a58598 = DAT_145a580ec;
}
}   // namespace f4m_142a6c2c0

// @f4 0x142a6c2f0
namespace f4m_142a6c2f0 {
extern float DAT_14374b400;
extern float DAT_145a58580;
extern float DAT_145a58584;
extern float DAT_145a58588;

// Fills three global settings from one at startup.
void FUN_142a6c2f0()
{
    DAT_145a58580 = DAT_14374b400;
    DAT_145a58584 = DAT_14374b400;
    DAT_145a58588 = DAT_14374b400;
}
}   // namespace f4m_142a6c2f0

// @f4 0x142a6c320
namespace f4m_142a6c320 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc2790();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a6c320() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc2790);
}
}   // namespace f4m_142a6c320

// @f4 0x142a6c350
namespace f4m_142a6c350 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_142a6c350(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a6c350

// @f4 0x142a6c360
namespace f4m_142a6c360 {
extern uint8_t DAT_142bc27f0;
void* FUN_142936bcc(void*);

void* FUN_142a6c360(void) {
    return FUN_142936bcc(&DAT_142bc27f0);
}
}   // namespace f4m_142a6c360

// @f4 0x142a6c370
namespace f4m_142a6c370 {
extern uint8_t DAT_142bc2800;
void* FUN_142936bcc(void*);

void* FUN_142a6c370(void) {
    return FUN_142936bcc(&DAT_142bc2800);
}
}   // namespace f4m_142a6c370

// @f4 0x142a6c380
namespace f4m_142a6c380 {
extern uint8_t DAT_142bc2810;
void* FUN_142936bcc(void*);

void* FUN_142a6c380(void) {
    return FUN_142936bcc(&DAT_142bc2810);
}
}   // namespace f4m_142a6c380

// @f4 0x142a6c390
namespace f4m_142a6c390 {
extern uint32_t DAT_145a5880c;

void FUN_142a6c390()
{
    DAT_145a5880c = 0;
}
}   // namespace f4m_142a6c390

// @f4 0x142a6c3a0
namespace f4m_142a6c3a0 {
extern float DAT_145a587dc;
extern float DAT_145a587e8;

// Derives one global setting from another at startup.
void FUN_142a6c3a0()
{
    DAT_145a587e8 = DAT_145a587dc * 15.0f;
}
}   // namespace f4m_142a6c3a0

// @f4 0x142a6c3c0
namespace f4m_142a6c3c0 {
extern float DAT_14374b4c8;
extern float DAT_145a587dc;

void FUN_142a6c3c0()
{
    DAT_145a587dc = DAT_14374b4c8;
}
}   // namespace f4m_142a6c3c0

// @f4 0x142a6c3e0
namespace f4m_142a6c3e0 {
extern unsigned char DAT_145a587d0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a6c3e0()
{
	FUN_1414a5bf0(DAT_145a587d0, 0);
}
}   // namespace f4m_142a6c3e0

// @f4 0x142a6c3f0
namespace f4m_142a6c3f0 {
struct BSFixedString;
extern BSFixedString DAT_145a587f8;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bc2820();
int FUN_142936bcc(void (*function)());

// Builds the global "FootIKEnable" string and schedules its release.  src: STRING "FootIKEnable"
int FUN_142a6c3f0()
{
    FUN_141b41d40(&DAT_145a587f8, "FootIKEnable");
    return FUN_142936bcc(FUN_142bc2820);
}
}   // namespace f4m_142a6c3f0

// @f4 0x142a6c420
namespace f4m_142a6c420 {
struct BSFixedString;
extern BSFixedString DAT_145a587f0;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bc2830();
int FUN_142936bcc(void (*function)());

// Builds the global "bIsSynced" string and schedules its release.  src: STRING "bIsSynced"
int FUN_142a6c420()
{
    FUN_141b41d40(&DAT_145a587f0, "bIsSynced");
    return FUN_142936bcc(FUN_142bc2830);
}
}   // namespace f4m_142a6c420

// @f4 0x142a6c450
namespace f4m_142a6c450 {
struct BSFixedString;
extern BSFixedString DAT_145a58800;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bc2840();
int FUN_142936bcc(void (*function)());

// Builds the global "bLegCastResults" string and schedules its release.  src: STRING "bLegCastResults"
int FUN_142a6c450()
{
    FUN_141b41d40(&DAT_145a58800, "bLegCastResults");
    return FUN_142936bcc(FUN_142bc2840);
}
}   // namespace f4m_142a6c450

// @f4 0x142a6c480
namespace f4m_142a6c480 {
extern float DAT_14374b4d0;
extern float DAT_145a587d8;

// Derives one global setting from another at startup.
void FUN_142a6c480()
{
    DAT_145a587d8 = 1.0f / DAT_14374b4d0;
}
}   // namespace f4m_142a6c480

// @f4 0x142a6c4a0
namespace f4m_142a6c4a0 {
extern float DAT_145a587e8;
extern float DAT_145a587ec;

void FUN_142a6c4a0()
{
    DAT_145a587ec = DAT_145a587e8;
}
}   // namespace f4m_142a6c4a0

// @f4 0x142a6c4c0
namespace f4m_142a6c4c0 {
extern float DAT_145a587dc;
extern float DAT_145a587e0;

void FUN_142a6c4c0()
{
    DAT_145a587e0 = DAT_145a587dc;
}
}   // namespace f4m_142a6c4c0

// @f4 0x142a6c4e0
namespace f4m_142a6c4e0 {
extern float DAT_145a587dc;
extern float DAT_145a587e4;

void FUN_142a6c4e0()
{
    DAT_145a587e4 = DAT_145a587dc;
}
}   // namespace f4m_142a6c4e0

// @f4 0x142a6c500
namespace f4m_142a6c500 {
extern float DAT_145a587d8;
extern float DAT_145a58820;
extern float DAT_145a58824;
extern float DAT_145a58828;

// Fills three global settings from one at startup.
void FUN_142a6c500()
{
    DAT_145a58820 = DAT_145a587d8;
    DAT_145a58824 = DAT_145a587d8;
    DAT_145a58828 = DAT_145a587d8;
}
}   // namespace f4m_142a6c500

// @f4 0x142a6c530
namespace f4m_142a6c530 {
extern float DAT_14374b4d0;
extern float DAT_145a58810;
extern float DAT_145a58814;
extern float DAT_145a58818;

// Fills three global settings from one at startup.
void FUN_142a6c530()
{
    DAT_145a58810 = DAT_14374b4d0;
    DAT_145a58814 = DAT_14374b4d0;
    DAT_145a58818 = DAT_14374b4d0;
}
}   // namespace f4m_142a6c530

// @f4 0x142a6c560
namespace f4m_142a6c560 {
extern uint8_t DAT_142bc2850;
void* FUN_142936bcc(void*);

void* FUN_142a6c560(void) {
    return FUN_142936bcc(&DAT_142bc2850);
}
}   // namespace f4m_142a6c560

// @f4 0x142a6c570
namespace f4m_142a6c570 {
extern unsigned char DAT_145a58888[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a6c570()
{
	FUN_1414a5bf0(DAT_145a58888, 0);
}
}   // namespace f4m_142a6c570

// @f4 0x142a6c580
namespace f4m_142a6c580 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc2860();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a6c580() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc2860);
}
}   // namespace f4m_142a6c580

// @f4 0x142a6c5b0
namespace f4m_142a6c5b0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_142a6c5b0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a6c5b0

// @f4 0x142a6c5c0
namespace f4m_142a6c5c0 {
extern uint8_t DAT_142bc28c0;
void* FUN_142936bcc(void*);

void* FUN_142a6c5c0(void) {
    return FUN_142936bcc(&DAT_142bc28c0);
}
}   // namespace f4m_142a6c5c0

// @f4 0x142a6c5d0
namespace f4m_142a6c5d0 {
extern uint8_t DAT_142bc28d0;
void* FUN_142936bcc(void*);

void* FUN_142a6c5d0(void) {
    return FUN_142936bcc(&DAT_142bc28d0);
}
}   // namespace f4m_142a6c5d0

// @f4 0x142a6c5e0
namespace f4m_142a6c5e0 {
extern uint8_t DAT_142bc28e0;
void* FUN_142936bcc(void*);

void* FUN_142a6c5e0(void) {
    return FUN_142936bcc(&DAT_142bc28e0);
}
}   // namespace f4m_142a6c5e0

// @f4 0x142a6c5f0
namespace f4m_142a6c5f0 {
extern uint8_t DAT_142bc28f0;
void* FUN_142936bcc(void*);

void* FUN_142a6c5f0(void) {
    return FUN_142936bcc(&DAT_142bc28f0);
}
}   // namespace f4m_142a6c5f0

// @f4 0x142a6c600
namespace f4m_142a6c600 {
extern uint8_t DAT_142bc2900;
void* FUN_142936bcc(void*);

void* FUN_142a6c600(void) {
    return FUN_142936bcc(&DAT_142bc2900);
}
}   // namespace f4m_142a6c600

// @f4 0x142a6c610
namespace f4m_142a6c610 {
extern uint8_t DAT_142bc2910;
void* FUN_142936bcc(void*);

void* FUN_142a6c610(void) {
    return FUN_142936bcc(&DAT_142bc2910);
}
}   // namespace f4m_142a6c610

// @f4 0x142a6c620
namespace f4m_142a6c620 {
extern float DAT_145a58898;
extern float DAT_145a588a4;

// Derives one global setting from another at startup.
void FUN_142a6c620()
{
    DAT_145a588a4 = DAT_145a58898 * 15.0f;
}
}   // namespace f4m_142a6c620

// @f4 0x142a6c640
namespace f4m_142a6c640 {
extern float DAT_14374bb30;
extern float DAT_145a58898;

void FUN_142a6c640()
{
    DAT_145a58898 = DAT_14374bb30;
}
}   // namespace f4m_142a6c640

// @f4 0x142a6c660
namespace f4m_142a6c660 {
// dynamic initializer for 'DeferredSceneRemovalA'  // src: PDB 1.10.155

extern unsigned char DAT_145a588b8[];
extern unsigned char DAT_145a588c8[];

void FUN_141b10d00(__int64);    // BSTArrayBase::BSTArrayBase
void FUN_141b10fd0(__int64);    // BSTArrayHeapAllocator::BSTArrayHeapAllocator
__int64 FUN_142936bcc(__int64); // register an atexit callback
void FUN_142bc2920();           // dynamic atexit destructor for 'DeferredSceneRemovalA'

__int64 FUN_142a6c660()
{
    FUN_141b10fd0((__int64)DAT_145a588b8);
    FUN_141b10d00((__int64)DAT_145a588c8);
    return FUN_142936bcc((__int64)FUN_142bc2920);
}
}   // namespace f4m_142a6c660

// @f4 0x142a6c690
namespace f4m_142a6c690 {
extern unsigned char DAT_145a58890[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a6c690()
{
	FUN_1414a5bf0(DAT_145a58890, 0);
}
}   // namespace f4m_142a6c690

// @f4 0x142a6c6a0
namespace f4m_142a6c6a0 {
extern uint8_t DAT_142bc29a0;
void* FUN_142936bcc(void*);

void* FUN_142a6c6a0(void) {
    return FUN_142936bcc(&DAT_142bc29a0);
}
}   // namespace f4m_142a6c6a0

// @f4 0x142a6c6b0
namespace f4m_142a6c6b0 {
extern uint8_t DAT_142bc29b0;
void* FUN_142936bcc(void*);

void* FUN_142a6c6b0(void) {
    return FUN_142936bcc(&DAT_142bc29b0);
}
}   // namespace f4m_142a6c6b0

// @f4 0x142a6c720
namespace f4m_142a6c720 {
extern float DAT_14374bb64;
extern float DAT_145a588ac;

// Derives one global setting from another at startup.
void FUN_142a6c720()
{
    DAT_145a588ac = 1.0f / DAT_14374bb64;
}
}   // namespace f4m_142a6c720

// @f4 0x142a6c740
namespace f4m_142a6c740 {
extern float DAT_145a588a4;
extern float DAT_145a588a8;

void FUN_142a6c740()
{
    DAT_145a588a8 = DAT_145a588a4;
}
}   // namespace f4m_142a6c740

// @f4 0x142a6c760
namespace f4m_142a6c760 {
extern float DAT_145a588a4;
extern float DAT_145a588b0;

void FUN_142a6c760()
{
    DAT_145a588b0 = DAT_145a588a4;
}
}   // namespace f4m_142a6c760

// @f4 0x142a6c7f0
namespace f4m_142a6c7f0 {
extern float DAT_145a58898;
extern float DAT_145a5889c;

void FUN_142a6c7f0()
{
    DAT_145a5889c = DAT_145a58898;
}
}   // namespace f4m_142a6c7f0

// @f4 0x142a6c810
namespace f4m_142a6c810 {
extern float DAT_145a58898;
extern float DAT_145a588a0;

void FUN_142a6c810()
{
    DAT_145a588a0 = DAT_145a58898;
}
}   // namespace f4m_142a6c810

// @f4 0x142a6c830
namespace f4m_142a6c830 {
extern float DAT_145a588ac;
extern float DAT_145a588e0;
extern float DAT_145a588e4;
extern float DAT_145a588e8;

// Fills three global settings from one at startup.
void FUN_142a6c830()
{
    DAT_145a588e0 = DAT_145a588ac;
    DAT_145a588e4 = DAT_145a588ac;
    DAT_145a588e8 = DAT_145a588ac;
}
}   // namespace f4m_142a6c830

// @f4 0x142a6c860
namespace f4m_142a6c860 {
extern float DAT_14374bb64;
extern float DAT_145a588d0;
extern float DAT_145a588d4;
extern float DAT_145a588d8;

// Fills three global settings from one at startup.
void FUN_142a6c860()
{
    DAT_145a588d0 = DAT_14374bb64;
    DAT_145a588d4 = DAT_14374bb64;
    DAT_145a588d8 = DAT_14374bb64;
}
}   // namespace f4m_142a6c860

// @f4 0x142a6c890
namespace f4m_142a6c890 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc2a40();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a6c890() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc2a40);
}
}   // namespace f4m_142a6c890

// @f4 0x142a6c8c0
namespace f4m_142a6c8c0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_142a6c8c0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a6c8c0

// @f4 0x142a6c8d0
namespace f4m_142a6c8d0 {
extern uint8_t DAT_142bc2aa0;
void* FUN_142936bcc(void*);

void* FUN_142a6c8d0(void) {
    return FUN_142936bcc(&DAT_142bc2aa0);
}
}   // namespace f4m_142a6c8d0

// @f4 0x142a6c8e0
namespace f4m_142a6c8e0 {
extern uint8_t DAT_142bc2ab0;
void* FUN_142936bcc(void*);

void* FUN_142a6c8e0(void) {
    return FUN_142936bcc(&DAT_142bc2ab0);
}
}   // namespace f4m_142a6c8e0

// @f4 0x142a6c8f0
namespace f4m_142a6c8f0 {
extern uint8_t DAT_142bc2ac0;
void* FUN_142936bcc(void*);

void* FUN_142a6c8f0(void) {
    return FUN_142936bcc(&DAT_142bc2ac0);
}
}   // namespace f4m_142a6c8f0

// @f4 0x142a6c900
namespace f4m_142a6c900 {
extern uint8_t DAT_142bc2ad0;
void* FUN_142936bcc(void*);

void* FUN_142a6c900(void) {
    return FUN_142936bcc(&DAT_142bc2ad0);
}
}   // namespace f4m_142a6c900

// @f4 0x142a6c910
namespace f4m_142a6c910 {
extern uint8_t DAT_142bc2ae0;
void* FUN_142936bcc(void*);

void* FUN_142a6c910(void) {
    return FUN_142936bcc(&DAT_142bc2ae0);
}
}   // namespace f4m_142a6c910

// @f4 0x142a6c920
namespace f4m_142a6c920 {
extern float DAT_145a5890c;
extern float DAT_145a58918;

// Derives one global setting from another at startup.
void FUN_142a6c920()
{
    DAT_145a58918 = DAT_145a5890c * 15.0f;
}
}   // namespace f4m_142a6c920

// @f4 0x142a6c940
namespace f4m_142a6c940 {
extern float DAT_14374c190;
extern float DAT_145a5890c;

void FUN_142a6c940()
{
    DAT_145a5890c = DAT_14374c190;
}
}   // namespace f4m_142a6c940

// @f4 0x142a6c960
namespace f4m_142a6c960 {
extern unsigned char DAT_145a58900[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a6c960()
{
	FUN_1414a5bf0(DAT_145a58900, 0);
}
}   // namespace f4m_142a6c960

// @f4 0x142a6c970
namespace f4m_142a6c970 {
extern float DAT_14374c198;
extern float DAT_145a58908;

// Derives one global setting from another at startup.
void FUN_142a6c970()
{
    DAT_145a58908 = 1.0f / DAT_14374c198;
}
}   // namespace f4m_142a6c970

// @f4 0x142a6c990
namespace f4m_142a6c990 {
extern float DAT_145a58918;
extern float DAT_145a5891c;

void FUN_142a6c990()
{
    DAT_145a5891c = DAT_145a58918;
}
}   // namespace f4m_142a6c990

// @f4 0x142a6c9b0
namespace f4m_142a6c9b0 {
extern float DAT_145a5890c;
extern float DAT_145a58910;

void FUN_142a6c9b0()
{
    DAT_145a58910 = DAT_145a5890c;
}
}   // namespace f4m_142a6c9b0

// @f4 0x142a6c9d0
namespace f4m_142a6c9d0 {
extern float DAT_145a5890c;
extern float DAT_145a58914;

void FUN_142a6c9d0()
{
    DAT_145a58914 = DAT_145a5890c;
}
}   // namespace f4m_142a6c9d0

// @f4 0x142a6c9f0
namespace f4m_142a6c9f0 {
extern float DAT_145a58908;
extern float DAT_145a58930;
extern float DAT_145a58934;
extern float DAT_145a58938;

// Fills three global settings from one at startup.
void FUN_142a6c9f0()
{
    DAT_145a58930 = DAT_145a58908;
    DAT_145a58934 = DAT_145a58908;
    DAT_145a58938 = DAT_145a58908;
}
}   // namespace f4m_142a6c9f0

// @f4 0x142a6ca20
namespace f4m_142a6ca20 {
extern float DAT_14374c198;
extern float DAT_145a58920;
extern float DAT_145a58924;
extern float DAT_145a58928;

// Fills three global settings from one at startup.
void FUN_142a6ca20()
{
    DAT_145a58920 = DAT_14374c198;
    DAT_145a58924 = DAT_14374c198;
    DAT_145a58928 = DAT_14374c198;
}
}   // namespace f4m_142a6ca20

// @f4 0x142a6ca50
namespace f4m_142a6ca50 {
extern uint8_t DAT_142bc2af0;
void* FUN_142936bcc(void*);

void* FUN_142a6ca50(void) {
    return FUN_142936bcc(&DAT_142bc2af0);
}
}   // namespace f4m_142a6ca50

// @f4 0x142a6ca60
namespace f4m_142a6ca60 {
extern uint8_t DAT_142bc2b00;
void* FUN_142936bcc(void*);

void* FUN_142a6ca60(void) {
    return FUN_142936bcc(&DAT_142bc2b00);
}
}   // namespace f4m_142a6ca60

// @f4 0x142a6ca70
namespace f4m_142a6ca70 {
extern unsigned char DAT_145a58940[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a6ca70()
{
	FUN_1414a5bf0(DAT_145a58940, 0);
}
}   // namespace f4m_142a6ca70

// @f4 0x142a6ca80
namespace f4m_142a6ca80 {
extern uint8_t DAT_142bc2b10;
void* FUN_142936bcc(void*);

void* FUN_142a6ca80(void) {
    return FUN_142936bcc(&DAT_142bc2b10);
}
}   // namespace f4m_142a6ca80

// @f4 0x142a6ca90
namespace f4m_142a6ca90 {
extern unsigned char DAT_145a58948[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a6ca90()
{
	FUN_1414a5bf0(DAT_145a58948, 0);
}
}   // namespace f4m_142a6ca90

// @f4 0x142a6caa0
namespace f4m_142a6caa0 {
extern uint8_t DAT_142bc2b20;
void* FUN_142936bcc(void*);

void* FUN_142a6caa0(void) {
    return FUN_142936bcc(&DAT_142bc2b20);
}
}   // namespace f4m_142a6caa0

// @f4 0x142a6cab0
namespace f4m_142a6cab0 {
extern unsigned char DAT_145a58950[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a6cab0()
{
	FUN_1414a5bf0(DAT_145a58950, 0);
}
}   // namespace f4m_142a6cab0

// @f4 0x142a6cac0
namespace f4m_142a6cac0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc2b30();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a6cac0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc2b30);
}
}   // namespace f4m_142a6cac0

// @f4 0x142a6caf0
namespace f4m_142a6caf0 {
extern uint8_t DAT_142bc2b90;
void* FUN_142936bcc(void*);

void* FUN_142a6caf0(void) {
    return FUN_142936bcc(&DAT_142bc2b90);
}
}   // namespace f4m_142a6caf0

// @f4 0x142a6cb00
namespace f4m_142a6cb00 {
extern uint8_t DAT_142bc2ba0;
void* FUN_142936bcc(void*);

void* FUN_142a6cb00(void) {
    return FUN_142936bcc(&DAT_142bc2ba0);
}
}   // namespace f4m_142a6cb00

// @f4 0x142a6cb10
namespace f4m_142a6cb10 {
extern unsigned char DAT_145a58958[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a6cb10()
{
	FUN_1414a5bf0(DAT_145a58958, 0);
}
}   // namespace f4m_142a6cb10

// @f4 0x142a6cb20
namespace f4m_142a6cb20 {
struct BSFixedString;
extern BSFixedString DAT_145a58960;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bc2bb0();
int FUN_142936bcc(void (*function)());

// Builds the global "UncullBone" string and schedules its release.  src: STRING "UncullBone"
int FUN_142a6cb20()
{
    FUN_141b41d40(&DAT_145a58960, "UncullBone");
    return FUN_142936bcc(FUN_142bc2bb0);
}
}   // namespace f4m_142a6cb20

// @f4 0x142a6cbd0
namespace f4m_142a6cbd0 {
extern float DAT_145a58974;
extern float DAT_145a58998;

// Derives one global setting from another at startup.
void FUN_142a6cbd0()
{
    DAT_145a58998 = DAT_145a58974 * 24.0f;
}
}   // namespace f4m_142a6cbd0

// @f4 0x142a6cbf0
namespace f4m_142a6cbf0 {
extern float DAT_145a58974;
extern float DAT_145a58994;

// Derives one global setting from another at startup.
void FUN_142a6cbf0()
{
    DAT_145a58994 = DAT_145a58974 * 15.0f;
}
}   // namespace f4m_142a6cbf0

// @f4 0x142a6cc10
namespace f4m_142a6cc10 {
extern float DAT_145a58998;
extern float DAT_145a589a0;

float FUN_142a6cc10()
{
    DAT_145a589a0 = DAT_145a58998 * 4.0f * -0.5f;
    return DAT_145a58998 * 4.0f * -0.5f;
}
}   // namespace f4m_142a6cc10

// @f4 0x142a6cc40
namespace f4m_142a6cc40 {
extern float DAT_145a58994;
extern float DAT_145a5899c;

float FUN_142a6cc40()
{
    DAT_145a5899c = DAT_145a58994 * 3.0f * -0.5f;
    return DAT_145a58994 * 3.0f * -0.5f;
}
}   // namespace f4m_142a6cc40

// @f4 0x142a6cc70
namespace f4m_142a6cc70 {
extern float DAT_145a58974;
extern float DAT_145a58988;

// Derives one global setting from another at startup.
void FUN_142a6cc70()
{
    DAT_145a58988 = DAT_145a58974 * 15.0f;
}
}   // namespace f4m_142a6cc70

// @f4 0x142a6cc90
namespace f4m_142a6cc90 {
extern float DAT_14374c500;
extern float DAT_145a58974;

void FUN_142a6cc90()
{
    DAT_145a58974 = DAT_14374c500;
}
}   // namespace f4m_142a6cc90

// @f4 0x142a6ccb0
namespace f4m_142a6ccb0 {
extern unsigned char DAT_145a58978[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a6ccb0()
{
	FUN_1414a5bf0(DAT_145a58978, 0);
}
}   // namespace f4m_142a6ccb0

// @f4 0x142a6cda0
namespace f4m_142a6cda0 {
extern float DAT_14374c508; // game units per metre (69.99125)
extern float DAT_145a58970; // metres per game unit

// Start-up initialiser: stores the inverse of the units-per-metre scale.
void FUN_142a6cda0()
{
    DAT_145a58970 = 1.0f / DAT_14374c508;
}
}   // namespace f4m_142a6cda0

// @f4 0x142a6cf80
namespace f4m_142a6cf80 {
extern float DAT_145a58988;
extern float DAT_145a5898c;

void FUN_142a6cf80()
{
    DAT_145a5898c = DAT_145a58988;
}
}   // namespace f4m_142a6cf80

// @f4 0x142a6cfa0
namespace f4m_142a6cfa0 {
extern float DAT_145a58988;
extern float DAT_145a58990;

void FUN_142a6cfa0()
{
    DAT_145a58990 = DAT_145a58988;
}
}   // namespace f4m_142a6cfa0

// @f4 0x142a6cfc0
namespace f4m_142a6cfc0 {
extern float DAT_145a58974;
extern float DAT_145a58980;

void FUN_142a6cfc0()
{
    DAT_145a58980 = DAT_145a58974;
}
}   // namespace f4m_142a6cfc0

// @f4 0x142a6cfe0
namespace f4m_142a6cfe0 {
extern float DAT_145a58974;
extern float DAT_145a58984;

void FUN_142a6cfe0()
{
    DAT_145a58984 = DAT_145a58974;
}
}   // namespace f4m_142a6cfe0
