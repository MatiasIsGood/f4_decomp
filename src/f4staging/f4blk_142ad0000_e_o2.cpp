// src/f4staging/f4blk_142ad0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142ade000
namespace f4m_142ade000 {
class BSFixedString;
extern BSFixedString DAT_145adf3f0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb700();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnLocationChange" event literal.
void InitializeOnLocationChangeFixedString()
{
    FUN_141b41d40(&DAT_145adf3f0, "OnLocationChange");
    FUN_142936bcc(FUN_142bfb700);
}
}   // namespace f4m_142ade000

// @f4 0x142ade030
namespace f4m_142ade030 {
class BSFixedString;
extern BSFixedString DAT_145adf3f8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb710();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnLocationCleared" event literal.
void InitializeOnLocationClearedFixedString()
{
    FUN_141b41d40(&DAT_145adf3f8, "OnLocationCleared");
    FUN_142936bcc(FUN_142bfb710);
}
}   // namespace f4m_142ade030

// @f4 0x142ade060
namespace f4m_142ade060 {
class BSFixedString;
extern BSFixedString DAT_145adf400;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb720();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnLocationLoaded" event literal.
void InitializeOnLocationLoadedFixedString()
{
    FUN_141b41d40(&DAT_145adf400, "OnLocationLoaded");
    FUN_142936bcc(FUN_142bfb720);
}
}   // namespace f4m_142ade060

// @f4 0x142ade090
namespace f4m_142ade090 {
class BSFixedString;
extern BSFixedString DAT_145adf408;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb730();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnLockStateChanged" event literal.
void InitializeOnLockStateChangedFixedString()
{
    FUN_141b41d40(&DAT_145adf408, "OnLockStateChanged");
    FUN_142936bcc(FUN_142bfb730);
}
}   // namespace f4m_142ade090

// @f4 0x142ade0c0
namespace f4m_142ade0c0 {
class BSFixedString;
extern BSFixedString DAT_145adf410;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb740();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnOpen" event literal.
void InitializeOnOpenFixedString()
{
    FUN_141b41d40(&DAT_145adf410, "OnOpen");
    FUN_142936bcc(FUN_142bfb740);
}
}   // namespace f4m_142ade0c0

// @f4 0x142ade0f0
namespace f4m_142ade0f0 {
class BSFixedString;
extern BSFixedString DAT_145adf418;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb750();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnPartialCripple" event literal.
void InitializeOnPartialCrippleFixedString()
{
    FUN_141b41d40(&DAT_145adf418, "OnPartialCripple");
    FUN_142936bcc(FUN_142bfb750);
}
}   // namespace f4m_142ade0f0

// @f4 0x142ade120
namespace f4m_142ade120 {
class BSFixedString;
extern BSFixedString DAT_145adf428;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb760();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnPipboyRadioDetection" event literal.
void InitializeOnPipboyRadioDetectionFixedString()
{
    FUN_141b41d40(&DAT_145adf428, "OnPipboyRadioDetection");
    FUN_142936bcc(FUN_142bfb760);
}
}   // namespace f4m_142ade120

// @f4 0x142ade150
namespace f4m_142ade150 {
class BSFixedString;
extern BSFixedString DAT_145adf430;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb770();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnPlayerCreateRobot" event literal.
void InitializeOnPlayerCreateRobotFixedString()
{
    FUN_141b41d40(&DAT_145adf430, "OnPlayerCreateRobot");
    FUN_142936bcc(FUN_142bfb770);
}
}   // namespace f4m_142ade150

// @f4 0x142ade180
namespace f4m_142ade180 {
class BSFixedString;
extern BSFixedString DAT_145adf438;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb780();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnPlayerDialogueTarget" event literal.
void InitializeOnPlayerDialogueTargetFixedString()
{
    FUN_141b41d40(&DAT_145adf438, "OnPlayerDialogueTarget");
    FUN_142936bcc(FUN_142bfb780);
}
}   // namespace f4m_142ade180

// @f4 0x142ade1b0
namespace f4m_142ade1b0 {
extern void* DAT_145adf448;
extern void DAT_142bfb790();
void FUN_141b41d40(void** str, const char* text);
int FUN_142936bcc(void (*func)());

// src: STRING "OnPlayerEnterVertibird": static initializer for the cached event name string.
int InitOnPlayerEnterVertibirdString()
{
    FUN_141b41d40(&DAT_145adf448, "OnPlayerEnterVertibird");
    return FUN_142936bcc(DAT_142bfb790);
}
}   // namespace f4m_142ade1b0

// @f4 0x142ade1e0
namespace f4m_142ade1e0 {
class BSFixedString;
extern BSFixedString DAT_145adf450;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb7a0();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnPlayerFallLongDistance" event literal.
void InitializeOnPlayerFallLongDistanceFixedString()
{
    FUN_141b41d40(&DAT_145adf450, "OnPlayerFallLongDistance");
    FUN_142936bcc(FUN_142bfb7a0);
}
}   // namespace f4m_142ade1e0

// @f4 0x142ade210
namespace f4m_142ade210 {
class BSFixedString;
extern BSFixedString DAT_145adf458;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb7b0();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnPlayerFireWeapon" event literal.
void InitializeOnPlayerFireWeaponFixedString()
{
    FUN_141b41d40(&DAT_145adf458, "OnPlayerFireWeapon");
    FUN_142936bcc(FUN_142bfb7b0);
}
}   // namespace f4m_142ade210

// @f4 0x142ade240
namespace f4m_142ade240 {
class BSFixedString;
extern BSFixedString DAT_145adf460;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb7c0();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnPlayerHealTeammate" event literal.
void InitializeOnPlayerHealTeammateFixedString()
{
    FUN_141b41d40(&DAT_145adf460, "OnPlayerHealTeammate");
    FUN_142936bcc(FUN_142bfb7c0);
}
}   // namespace f4m_142ade240

// @f4 0x142ade270
namespace f4m_142ade270 {
struct FixedString;
extern FixedString DAT_145adf468;
void FUN_141b41d40(FixedString* eventName, const char* text);
void FUN_142bfb7d0();
int FUN_142936bcc(void (*cleanup)());

int FUN_142ade270()
{
    FUN_141b41d40(&DAT_145adf468, "OnPlayerLoadGame");
    return FUN_142936bcc(FUN_142bfb7d0);
}
}   // namespace f4m_142ade270

// @f4 0x142ade2a0
namespace f4m_142ade2a0 {
class BSFixedString;
extern BSFixedString DAT_145adf470;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb7e0();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnPlayerModArmorWeapon" event literal.
void InitializeOnPlayerModArmorWeaponFixedString()
{
    FUN_141b41d40(&DAT_145adf470, "OnPlayerModArmorWeapon");
    FUN_142936bcc(FUN_142bfb7e0);
}
}   // namespace f4m_142ade2a0

// @f4 0x142ade2d0
namespace f4m_142ade2d0 {
class BSFixedString;
extern BSFixedString DAT_145adf478;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb7f0();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnPlayerModRobot" event literal.
void InitializeOnPlayerModRobotFixedString()
{
    FUN_141b41d40(&DAT_145adf478, "OnPlayerModRobot");
    FUN_142936bcc(FUN_142bfb7f0);
}
}   // namespace f4m_142ade2d0

// @f4 0x142ade300
namespace f4m_142ade300 {
class BSFixedString;
extern BSFixedString DAT_145adf480;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb800();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnPlayerSwimming" event literal.
void InitializeOnPlayerSwimmingFixedString()
{
    FUN_141b41d40(&DAT_145adf480, "OnPlayerSwimming");
    FUN_142936bcc(FUN_142bfb800);
}
}   // namespace f4m_142ade300

// @f4 0x142ade330
namespace f4m_142ade330 {
class BSFixedString;
extern BSFixedString DAT_145adf488;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb810();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnPlayerUseWorkBench" event literal.
void InitializeOnPlayerUseWorkBenchFixedString()
{
    FUN_141b41d40(&DAT_145adf488, "OnPlayerUseWorkBench");
    FUN_142936bcc(FUN_142bfb810);
}
}   // namespace f4m_142ade330

// @f4 0x142ade360
namespace f4m_142ade360 {
class BSFixedString;
extern BSFixedString DAT_145adf490;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb820();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnPowerOff" event literal.
void InitializeOnPowerOffFixedString()
{
    FUN_141b41d40(&DAT_145adf490, "OnPowerOff");
    FUN_142936bcc(FUN_142bfb820);
}
}   // namespace f4m_142ade360

// @f4 0x142ade390
namespace f4m_142ade390 {
class BSFixedString;
extern BSFixedString DAT_145adf498;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb830();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnPowerOn" event literal.
void InitializeOnPowerOnFixedString()
{
    FUN_141b41d40(&DAT_145adf498, "OnPowerOn");
    FUN_142936bcc(FUN_142bfb830);
}
}   // namespace f4m_142ade390

// @f4 0x142ade3c0
namespace f4m_142ade3c0 {
class BSFixedString;
extern BSFixedString DAT_145adf4a0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb840();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnQuestInit" event literal.
void InitializeOnQuestInitFixedString()
{
    FUN_141b41d40(&DAT_145adf4a0, "OnQuestInit");
    FUN_142936bcc(FUN_142bfb840);
}
}   // namespace f4m_142ade3c0

// @f4 0x142ade3f0
namespace f4m_142ade3f0 {
class BSFixedString;
extern BSFixedString DAT_145adf4a8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb850();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnRaceSwitchComplete" event literal.
void InitializeOnRaceSwitchCompleteFixedString()
{
    FUN_141b41d40(&DAT_145adf4a8, "OnRaceSwitchComplete");
    FUN_142936bcc(FUN_142bfb850);
}
}   // namespace f4m_142ade3f0

// @f4 0x142ade420
namespace f4m_142ade420 {
class BSFixedString;
extern BSFixedString DAT_145adf4b0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb860();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnRead" event literal.
void InitializeOnReadFixedString()
{
    FUN_141b41d40(&DAT_145adf4b0, "OnRead");
    FUN_142936bcc(FUN_142bfb860);
}
}   // namespace f4m_142ade420

// @f4 0x142ade450
namespace f4m_142ade450 {
class BSFixedString;
extern BSFixedString DAT_145adf4b8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb870();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnRelease" event literal.
void InitializeOnReleaseFixedString()
{
    FUN_141b41d40(&DAT_145adf4b8, "OnRelease");
    FUN_142936bcc(FUN_142bfb870);
}
}   // namespace f4m_142ade450

// @f4 0x142ade480
namespace f4m_142ade480 {
class BSFixedString;
extern BSFixedString DAT_145adf4c0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb880();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnReset" event literal.
void InitializeOnResetFixedString()
{
    FUN_141b41d40(&DAT_145adf4c0, "OnReset");
    FUN_142936bcc(FUN_142bfb880);
}
}   // namespace f4m_142ade480

// @f4 0x142ade4b0
namespace f4m_142ade4b0 {
class BSFixedString;
extern BSFixedString DAT_145adf4c8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb890();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnSell" event literal.
void InitializeOnSellFixedString()
{
    FUN_141b41d40(&DAT_145adf4c8, "OnSell");
    FUN_142936bcc(FUN_142bfb890);
}
}   // namespace f4m_142ade4b0

// @f4 0x142ade4e0
namespace f4m_142ade4e0 {
class BSFixedString;
extern BSFixedString DAT_145adf4d0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb8a0();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnSit" event literal.
void InitializeOnSitFixedString()
{
    FUN_141b41d40(&DAT_145adf4d0, "OnSit");
    FUN_142936bcc(FUN_142bfb8a0);
}
}   // namespace f4m_142ade4e0

// @f4 0x142ade510
namespace f4m_142ade510 {
class BSFixedString;
extern BSFixedString DAT_145adf4d8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb8b0();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnSpeechChallengeAvailable" event literal.
void InitializeOnSpeechChallengeAvailableFixedString()
{
    FUN_141b41d40(&DAT_145adf4d8, "OnSpeechChallengeAvailable");
    FUN_142936bcc(FUN_142bfb8b0);
}
}   // namespace f4m_142ade510

// @f4 0x142ade540
namespace f4m_142ade540 {
class BSFixedString;
extern BSFixedString DAT_145adf4e0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb8c0();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnSpellCast" event literal.
void InitializeOnSpellCastFixedString()
{
    FUN_141b41d40(&DAT_145adf4e0, "OnSpellCast");
    FUN_142936bcc(FUN_142bfb8c0);
}
}   // namespace f4m_142ade540

// @f4 0x142ade570
namespace f4m_142ade570 {
class BSFixedString;
extern BSFixedString DAT_145adf4e8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb8d0();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnTranslationAlmostComplete" event literal.
void InitializeOnTranslationAlmostCompleteFixedString()
{
    FUN_141b41d40(&DAT_145adf4e8, "OnTranslationAlmostComplete");
    FUN_142936bcc(FUN_142bfb8d0);
}
}   // namespace f4m_142ade570

// @f4 0x142ade5a0
namespace f4m_142ade5a0 {
class BSFixedString;
extern BSFixedString DAT_145adf4f0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb8e0();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnTranslationComplete" event literal.
void InitializeOnTranslationCompleteFixedString()
{
    FUN_141b41d40(&DAT_145adf4f0, "OnTranslationComplete");
    FUN_142936bcc(FUN_142bfb8e0);
}
}   // namespace f4m_142ade5a0

// @f4 0x142ade5d0
namespace f4m_142ade5d0 {
class BSFixedString;
extern BSFixedString DAT_145adf4f8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb8f0();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnTranslationFailed" event literal.
void InitializeOnTranslationFailedFixedString()
{
    FUN_141b41d40(&DAT_145adf4f8, "OnTranslationFailed");
    FUN_142936bcc(FUN_142bfb8f0);
}
}   // namespace f4m_142ade5d0

// @f4 0x142ade600
namespace f4m_142ade600 {
class BSFixedString;
extern BSFixedString DAT_145adf500;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb900();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnTrapHitStart" event literal.
void InitializeOnTrapHitStartFixedString()
{
    FUN_141b41d40(&DAT_145adf500, "OnTrapHitStart");
    FUN_142936bcc(FUN_142bfb900);
}
}   // namespace f4m_142ade600

// @f4 0x142ade630
namespace f4m_142ade630 {
class BSFixedString;
extern BSFixedString DAT_145adf508;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb910();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnTrapHitStop" event literal.
void InitializeOnTrapHitStopFixedString()
{
    FUN_141b41d40(&DAT_145adf508, "OnTrapHitStop");
    FUN_142936bcc(FUN_142bfb910);
}
}   // namespace f4m_142ade630

// @f4 0x142ade660
namespace f4m_142ade660 {
class BSFixedString;
extern BSFixedString DAT_145adf510;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb920();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnTriggerEnter" event literal.
void InitializeOnTriggerEnterFixedString()
{
    FUN_141b41d40(&DAT_145adf510, "OnTriggerEnter");
    FUN_142936bcc(FUN_142bfb920);
}
}   // namespace f4m_142ade660

// @f4 0x142ade690
namespace f4m_142ade690 {
class BSFixedString;
extern BSFixedString DAT_145adf518;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb930();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnTriggerLeave" event literal.
void InitializeOnTriggerLeaveFixedString()
{
    FUN_141b41d40(&DAT_145adf518, "OnTriggerLeave");
    FUN_142936bcc(FUN_142bfb930);
}
}   // namespace f4m_142ade690

// @f4 0x142ade6c0
namespace f4m_142ade6c0 {
class BSFixedString;
extern BSFixedString DAT_145adf520;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb940();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnUnload" event literal.
void InitializeOnUnloadFixedString()
{
    FUN_141b41d40(&DAT_145adf520, "OnUnload");
    FUN_142936bcc(FUN_142bfb940);
}
}   // namespace f4m_142ade6c0

// @f4 0x142ade6f0
namespace f4m_142ade6f0 {
class BSFixedString;
extern BSFixedString DAT_145adf558;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb950();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnWorkshopMode" event literal.
void InitializeOnWorkshopModeFixedString()
{
    FUN_141b41d40(&DAT_145adf558, "OnWorkshopMode");
    FUN_142936bcc(FUN_142bfb950);
}
}   // namespace f4m_142ade6f0

// @f4 0x142ade720
namespace f4m_142ade720 {
class BSFixedString;
extern BSFixedString DAT_145adf550;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb960();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnWorkshopNPCTransfer" event literal.
void InitializeOnWorkshopNPCTransferFixedString()
{
    FUN_141b41d40(&DAT_145adf550, "OnWorkshopNPCTransfer");
    FUN_142936bcc(FUN_142bfb960);
}
}   // namespace f4m_142ade720

// @f4 0x142ade750
namespace f4m_142ade750 {
class BSFixedString;
extern BSFixedString DAT_145adf528;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb970();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnWorkshopObjectDestroyed" event literal.
void InitializeOnWorkshopObjectDestroyedFixedString()
{
    FUN_141b41d40(&DAT_145adf528, "OnWorkshopObjectDestroyed");
    FUN_142936bcc(FUN_142bfb970);
}
}   // namespace f4m_142ade750

// @f4 0x142ade780
namespace f4m_142ade780 {
class BSFixedString;
extern BSFixedString DAT_145adf548;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb980();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnWorkshopObjectGrabbed" event literal.
void InitializeOnWorkshopObjectGrabbedFixedString()
{
    FUN_141b41d40(&DAT_145adf548, "OnWorkshopObjectGrabbed");
    FUN_142936bcc(FUN_142bfb980);
}
}   // namespace f4m_142ade780

// @f4 0x142ade7b0
namespace f4m_142ade7b0 {
class BSFixedString;
extern BSFixedString DAT_145adf530;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb990();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnWorkshopObjectMoved" event literal.
void InitializeOnWorkshopObjectMovedFixedString()
{
    FUN_141b41d40(&DAT_145adf530, "OnWorkshopObjectMoved");
    FUN_142936bcc(FUN_142bfb990);
}
}   // namespace f4m_142ade7b0

// @f4 0x142ade7e0
namespace f4m_142ade7e0 {
class BSFixedString;
extern BSFixedString DAT_145adf538;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb9a0();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnWorkshopObjectPlaced" event literal.
void InitializeOnWorkshopObjectPlacedFixedString()
{
    FUN_141b41d40(&DAT_145adf538, "OnWorkshopObjectPlaced");
    FUN_142936bcc(FUN_142bfb9a0);
}
}   // namespace f4m_142ade7e0

// @f4 0x142ade810
namespace f4m_142ade810 {
class BSFixedString;
extern BSFixedString DAT_145adf540;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfb9b0();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnWorkshopObjectRepaired" event literal.
void InitializeOnWorkshopObjectRepairedFixedString()
{
    FUN_141b41d40(&DAT_145adf540, "OnWorkshopObjectRepaired");
    FUN_142936bcc(FUN_142bfb9b0);
}
}   // namespace f4m_142ade810

// @f4 0x142ade840
namespace f4m_142ade840 {
class BSFixedString;

extern BSFixedString DAT_145adf2c8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bfb9c0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142ade840()
{
    FUN_141b41d40(&DAT_145adf2c8, "self");
    FUN_142936bcc(FUN_142bfb9c0);
}
}   // namespace f4m_142ade840

// @f4 0x142ade870
namespace f4m_142ade870 {
class BSFixedString;

extern BSFixedString DAT_145adf2c0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bfb9d0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142ade870()
{
    FUN_141b41d40(&DAT_145adf2c0, "::State");
    FUN_142936bcc(FUN_142bfb9d0);
}
}   // namespace f4m_142ade870

// @f4 0x142ade8a0
namespace f4m_142ade8a0 {
// A string handle held by a global: one pointer into the string pool.
struct PooledString
{
    const char* data;
};

extern PooledString DAT_145adf2b8;

PooledString* FUN_141b41d40(PooledString* string, const char* text);
void FUN_142bfb9e0();
int FUN_142936bcc(void (*function)());

// Sets the global string to the empty string and registers its release at exit.
void FUN_142ade8a0()
{
    FUN_141b41d40(&DAT_145adf2b8, "");
    FUN_142936bcc(FUN_142bfb9e0);
}
}   // namespace f4m_142ade8a0

// @f4 0x142ade8d0
namespace f4m_142ade8d0 {
class BSFixedString;

extern BSFixedString DAT_145adf2f8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bfb9f0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142ade8d0()
{
    FUN_141b41d40(&DAT_145adf2f8, "conditional");
    FUN_142936bcc(FUN_142bfb9f0);
}
}   // namespace f4m_142ade8d0

// @f4 0x142ade900
namespace f4m_142ade900 {
extern float DAT_145adf2e0;
extern float DAT_145adf580;
extern float DAT_145adf584;
extern float DAT_145adf588;

void FUN_142ade900()
{
	DAT_145adf580 = DAT_145adf2e0;
	DAT_145adf584 = DAT_145adf2e0;
	DAT_145adf588 = DAT_145adf2e0;
}
}   // namespace f4m_142ade900

// @f4 0x142ade930
namespace f4m_142ade930 {
extern float DAT_143823720;
extern float DAT_145adf570;
extern float DAT_145adf574;
extern float DAT_145adf578;

void FUN_142ade930()
{
	DAT_145adf570 = DAT_143823720;
	DAT_145adf574 = DAT_143823720;
	DAT_145adf578 = DAT_143823720;
}
}   // namespace f4m_142ade930

// @f4 0x142ade960
namespace f4m_142ade960 {
class BSFixedString;

extern BSFixedString DAT_145adf5b0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bfba00();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142ade960()
{
    FUN_141b41d40(&DAT_145adf5b0, "ScriptObject");
    FUN_142936bcc(FUN_142bfba00);
}
}   // namespace f4m_142ade960

// @f4 0x142ade990
namespace f4m_142ade990 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145adf590[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bfba10();

void FUN_142ade990()
{
    FUN_141b41d40(DAT_145adf590, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bfba10);
}
}   // namespace f4m_142ade990

// @f4 0x142ade9c0
namespace f4m_142ade9c0 {
class BSFixedString;
extern BSFixedString DAT_145adf5b8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfba20();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnPlayerTeleport" event literal.
void InitializeOnPlayerTeleportFixedString()
{
    FUN_141b41d40(&DAT_145adf5b8, "OnPlayerTeleport");
    FUN_142936bcc(FUN_142bfba20);
}
}   // namespace f4m_142ade9c0

// @f4 0x142ade9f0
namespace f4m_142ade9f0 {
class BSFixedString;

extern BSFixedString DAT_145adf5a8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bfba30();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142ade9f0()
{
    FUN_141b41d40(&DAT_145adf5a8, "self");
    FUN_142936bcc(FUN_142bfba30);
}
}   // namespace f4m_142ade9f0

// @f4 0x142adea20
namespace f4m_142adea20 {
class BSFixedString;

extern BSFixedString DAT_145adf5a0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bfba40();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142adea20()
{
    FUN_141b41d40(&DAT_145adf5a0, "::State");
    FUN_142936bcc(FUN_142bfba40);
}
}   // namespace f4m_142adea20

// @f4 0x142adea50
namespace f4m_142adea50 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145adf598[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bfba50();

void FUN_142adea50()
{
    FUN_141b41d40(DAT_145adf598, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bfba50);
}
}   // namespace f4m_142adea50

// @f4 0x142adeaf0
namespace f4m_142adeaf0 {
extern float DAT_145adf5d8;
extern float DAT_145adf5e4;

// Derives one global setting from another at startup.
void FUN_142adeaf0()
{
    DAT_145adf5e4 = DAT_145adf5d8 * 15.0f;
}
}   // namespace f4m_142adeaf0

// @f4 0x142adeb10
namespace f4m_142adeb10 {
extern float DAT_143825db0;
extern float DAT_145adf5d8;

void FUN_142adeb10()
{
    DAT_145adf5d8 = DAT_143825db0;
}
}   // namespace f4m_142adeb10

// @f4 0x142adeb30
namespace f4m_142adeb30 {
extern unsigned char DAT_145adf5d0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142adeb30()
{
	FUN_1414a5bf0(DAT_145adf5d0, 0);
}
}   // namespace f4m_142adeb30

// @f4 0x142adeb40
namespace f4m_142adeb40 {
extern float DAT_143825de4;
extern float DAT_145adf5ec;

// Derives one global setting from another at startup.
void FUN_142adeb40()
{
    DAT_145adf5ec = 1.0f / DAT_143825de4;
}
}   // namespace f4m_142adeb40

// @f4 0x142adeb60
namespace f4m_142adeb60 {
extern float DAT_145adf5e4;
extern float DAT_145adf5e8;

void FUN_142adeb60()
{
    DAT_145adf5e8 = DAT_145adf5e4;
}
}   // namespace f4m_142adeb60

// @f4 0x142adeb80
namespace f4m_142adeb80 {
extern float DAT_145adf5d8;
extern float DAT_145adf5dc;

void FUN_142adeb80()
{
    DAT_145adf5dc = DAT_145adf5d8;
}
}   // namespace f4m_142adeb80

// @f4 0x142adeba0
namespace f4m_142adeba0 {
extern float DAT_145adf5d8;
extern float DAT_145adf5e0;

void FUN_142adeba0()
{
    DAT_145adf5e0 = DAT_145adf5d8;
}
}   // namespace f4m_142adeba0

// @f4 0x142adebc0
namespace f4m_142adebc0 {
class BSFixedString;

extern BSFixedString DAT_145adf610;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bfbaf0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142adebc0()
{
    FUN_141b41d40(&DAT_145adf610, "ScriptObject");
    FUN_142936bcc(FUN_142bfbaf0);
}
}   // namespace f4m_142adebc0

// @f4 0x142adebf0
namespace f4m_142adebf0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145adf5f0[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bfbb00();

void FUN_142adebf0()
{
    FUN_141b41d40(DAT_145adf5f0, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bfbb00);
}
}   // namespace f4m_142adebf0

// @f4 0x142adec20
namespace f4m_142adec20 {
class BSFixedString;
extern BSFixedString DAT_145adf618;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfbb10();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnTimer" event literal.
void InitializeOnTimerFixedString()
{
    FUN_141b41d40(&DAT_145adf618, "OnTimer");
    FUN_142936bcc(FUN_142bfbb10);
}
}   // namespace f4m_142adec20

// @f4 0x142adec50
namespace f4m_142adec50 {
class BSFixedString;
extern BSFixedString DAT_145adf620;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfbb20();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnTimerGameTime" event literal.
void InitializeOnTimerGameTimeFixedString()
{
    FUN_141b41d40(&DAT_145adf620, "OnTimerGameTime");
    FUN_142936bcc(FUN_142bfbb20);
}
}   // namespace f4m_142adec50

// @f4 0x142adec80
namespace f4m_142adec80 {
class BSFixedString;

extern BSFixedString DAT_145adf608;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bfbb30();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142adec80()
{
    FUN_141b41d40(&DAT_145adf608, "self");
    FUN_142936bcc(FUN_142bfbb30);
}
}   // namespace f4m_142adec80

// @f4 0x142adecb0
namespace f4m_142adecb0 {
class BSFixedString;

extern BSFixedString DAT_145adf600;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bfbb40();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142adecb0()
{
    FUN_141b41d40(&DAT_145adf600, "::State");
    FUN_142936bcc(FUN_142bfbb40);
}
}   // namespace f4m_142adecb0

// @f4 0x142adece0
namespace f4m_142adece0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145adf5f8[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bfbb50();

void FUN_142adece0()
{
    FUN_141b41d40(DAT_145adf5f8, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bfbb50);
}
}   // namespace f4m_142adece0

// @f4 0x142aded10
namespace f4m_142aded10 {
extern float DAT_145adf5ec;
extern float DAT_145adf640;
extern float DAT_145adf644;
extern float DAT_145adf648;

void FUN_142aded10()
{
	DAT_145adf640 = DAT_145adf5ec;
	DAT_145adf644 = DAT_145adf5ec;
	DAT_145adf648 = DAT_145adf5ec;
}
}   // namespace f4m_142aded10

// @f4 0x142aded40
namespace f4m_142aded40 {
extern float DAT_143825de4;
extern float DAT_145adf630;
extern float DAT_145adf634;
extern float DAT_145adf638;

void FUN_142aded40()
{
	DAT_145adf630 = DAT_143825de4;
	DAT_145adf634 = DAT_143825de4;
	DAT_145adf638 = DAT_143825de4;
}
}   // namespace f4m_142aded40

// @f4 0x142aded70
namespace f4m_142aded70 {
void FUN_142936bcc(void (*)());
void FUN_142bfbb60();

void FUN_142aded70()
{
    FUN_142936bcc(FUN_142bfbb60);
}
}   // namespace f4m_142aded70

// @f4 0x142aded80
namespace f4m_142aded80 {
void FUN_142936bcc(void (*)());
void FUN_142bfbb70();

void FUN_142aded80()
{
    FUN_142936bcc(FUN_142bfbb70);
}
}   // namespace f4m_142aded80

// @f4 0x142aded90
namespace f4m_142aded90 {
extern unsigned char DAT_145adf678[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aded90()
{
	FUN_1414a5bf0(DAT_145adf678, 0);
}
}   // namespace f4m_142aded90

// @f4 0x142adeda0
namespace f4m_142adeda0 {
class BSFixedString;
extern BSFixedString DAT_145adf690;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfbb80();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnTrackedStatsEvent" event literal.
void InitializeOnTrackedStatsEventFixedString()
{
    FUN_141b41d40(&DAT_145adf690, "OnTrackedStatsEvent");
    FUN_142936bcc(FUN_142bfbb80);
}
}   // namespace f4m_142adeda0

// @f4 0x142adedd0
namespace f4m_142adedd0 {
extern float DAT_143826564;
extern float DAT_145adf680;

// Derives one global setting from another at startup.
void FUN_142adedd0()
{
    DAT_145adf680 = 1.0f / DAT_143826564;
}
}   // namespace f4m_142adedd0

// @f4 0x142adedf0
namespace f4m_142adedf0 {
class BSFixedString;

extern BSFixedString DAT_145adf670;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bfbb90();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142adedf0()
{
    FUN_141b41d40(&DAT_145adf670, "ScriptObject");
    FUN_142936bcc(FUN_142bfbb90);
}
}   // namespace f4m_142adedf0

// @f4 0x142adee20
namespace f4m_142adee20 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145adf650[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bfbba0();

void FUN_142adee20()
{
    FUN_141b41d40(DAT_145adf650, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bfbba0);
}
}   // namespace f4m_142adee20

// @f4 0x142adee50
namespace f4m_142adee50 {
class BSFixedString;

extern BSFixedString DAT_145adf668;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bfbbb0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142adee50()
{
    FUN_141b41d40(&DAT_145adf668, "self");
    FUN_142936bcc(FUN_142bfbbb0);
}
}   // namespace f4m_142adee50

// @f4 0x142adee80
namespace f4m_142adee80 {
class BSFixedString;

extern BSFixedString DAT_145adf660;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bfbbc0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142adee80()
{
    FUN_141b41d40(&DAT_145adf660, "::State");
    FUN_142936bcc(FUN_142bfbbc0);
}
}   // namespace f4m_142adee80

// @f4 0x142adeeb0
namespace f4m_142adeeb0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145adf658[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bfbbd0();

void FUN_142adeeb0()
{
    FUN_141b41d40(DAT_145adf658, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bfbbd0);
}
}   // namespace f4m_142adeeb0

// @f4 0x142adeee0
namespace f4m_142adeee0 {
class BSFixedString;

extern BSFixedString DAT_145adf688;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bfbbe0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142adeee0()
{
    FUN_141b41d40(&DAT_145adf688, "conditional");
    FUN_142936bcc(FUN_142bfbbe0);
}
}   // namespace f4m_142adeee0

// @f4 0x142adef10
namespace f4m_142adef10 {
extern float DAT_145adf680;
extern float DAT_145adf6b0;
extern float DAT_145adf6b4;
extern float DAT_145adf6b8;

// src: reasoned name (static initializer: fills a three-component global from a scalar constant)
void FUN_142adef10()
{
    DAT_145adf6b0 = DAT_145adf680;
    DAT_145adf6b4 = DAT_145adf680;
    DAT_145adf6b8 = DAT_145adf680;
}
}   // namespace f4m_142adef10

// @f4 0x142adef40
namespace f4m_142adef40 {
extern float DAT_143826564;
extern float DAT_145adf6a0;
extern float DAT_145adf6a4;
extern float DAT_145adf6a8;

void FUN_142adef40()
{
	DAT_145adf6a0 = DAT_143826564;
	DAT_145adf6a4 = DAT_143826564;
	DAT_145adf6a8 = DAT_143826564;
}
}   // namespace f4m_142adef40

// @f4 0x142adef70
namespace f4m_142adef70 {
extern unsigned char DAT_1438cd038[];
void FUN_142bfbbf0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142adef70() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bfbbf0);
}
}   // namespace f4m_142adef70

// @f4 0x142adefa0
namespace f4m_142adefa0 {
void FUN_142936bcc(void (*)());
void FUN_142bfbc50();

void FUN_142adefa0()
{
    FUN_142936bcc(FUN_142bfbc50);
}
}   // namespace f4m_142adefa0

// @f4 0x142adefb0
namespace f4m_142adefb0 {
void FUN_142936bcc(void (*)());
void FUN_142bfbc60();

void FUN_142adefb0()
{
    FUN_142936bcc(FUN_142bfbc60);
}
}   // namespace f4m_142adefb0

// @f4 0x142adefc0
namespace f4m_142adefc0 {
extern unsigned char DAT_145adf6e8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142adefc0()
{
	FUN_1414a5bf0(DAT_145adf6e8, 0);
}
}   // namespace f4m_142adefc0

// @f4 0x142adefd0
namespace f4m_142adefd0 {
class BSFixedString;

extern BSFixedString DAT_145adf6e0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bfbc70();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142adefd0()
{
    FUN_141b41d40(&DAT_145adf6e0, "ScriptObject");
    FUN_142936bcc(FUN_142bfbc70);
}
}   // namespace f4m_142adefd0
