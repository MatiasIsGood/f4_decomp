// src/f4staging/f4blk_1429b0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x1429b0000
namespace f4m_1429b0000 {
class BSFixedString;

extern BSFixedString DAT_1458d51c0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b59e00();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0000()
{
    FUN_141b41d40(&DAT_1458d51c0, "AttackWinEnd");
    FUN_142936bcc(FUN_142b59e00);
}
}   // namespace f4m_1429b0000

// @f4 0x1429b0030
namespace f4m_1429b0030 {
class BSFixedString;

extern BSFixedString DAT_1458d51b8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b59e10();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0030()
{
    FUN_141b41d40(&DAT_1458d51b8, "AttackWinStart");
    FUN_142936bcc(FUN_142b59e10);
}
}   // namespace f4m_1429b0030

// @f4 0x1429b0060
namespace f4m_1429b0060 {
class BSFixedString;

extern BSFixedString DAT_1458d4ed8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b59e20();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0060()
{
    FUN_141b41d40(&DAT_1458d4ed8, "WeaponAxe");
    FUN_142936bcc(FUN_142b59e20);
}
}   // namespace f4m_1429b0060

// @f4 0x1429b0090
namespace f4m_1429b0090 {
class BSFixedString;

extern BSFixedString DAT_1458d4f80;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b59e30();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0090()
{
    FUN_141b41d40(&DAT_1458d4f80, "Backpack");
    FUN_142936bcc(FUN_142b59e30);
}
}   // namespace f4m_1429b0090

// @f4 0x1429b00c0
namespace f4m_1429b00c0 {
extern unsigned char DAT_1458d4e58[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b59e40();

void FUN_1429b00c0()
{
    FUN_141b41d40(DAT_1458d4e58, "NPC Spine2 [Spn2]");
    FUN_142936bcc(FUN_142b59e40);
}
}   // namespace f4m_1429b00c0

// @f4 0x1429b00f0
namespace f4m_1429b00f0 {
// FUN_1429b00f0: static initialiser for the "NPC Spine [Spn0]" node name string; schedules its
// release at exit.

extern BSFixedString DAT_1458d4e50;

BSFixedString* FUN_141b41d40(BSFixedString* a_string, const char* a_text);
void FUN_142b59e50();
int FUN_142936bcc(void (*a_function)());

int FUN_1429b00f0()
{
    FUN_141b41d40(&DAT_1458d4e50, "NPC Spine [Spn0]");
    return FUN_142936bcc(FUN_142b59e50);
}
}   // namespace f4m_1429b00f0

// @f4 0x1429b0120
namespace f4m_1429b0120 {
class BSFixedString;

extern BSFixedString DAT_1458d4f90;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b59e60();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0120()
{
    FUN_141b41d40(&DAT_1458d4f90, "BlastRadiusNode");
    FUN_142936bcc(FUN_142b59e60);
}
}   // namespace f4m_1429b0120

// @f4 0x1429b0150
namespace f4m_1429b0150 {
class BSFixedString;

extern BSFixedString DAT_1458d5028;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b59e70();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0150()
{
    FUN_141b41d40(&DAT_1458d5028, "fBodyMorphOffset");
    FUN_142936bcc(FUN_142b59e70);
}
}   // namespace f4m_1429b0150

// @f4 0x1429b0180
namespace f4m_1429b0180 {
class BSFixedString;

extern BSFixedString DAT_1458d4ef8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b59e80();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0180()
{
    FUN_141b41d40(&DAT_1458d4ef8, "WeaponBow");
    FUN_142936bcc(FUN_142b59e80);
}
}   // namespace f4m_1429b0180

// @f4 0x1429b01b0
namespace f4m_1429b01b0 {
class BSFixedString;

extern BSFixedString DAT_1458d50d0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b59e90();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b01b0()
{
    FUN_141b41d40(&DAT_1458d50d0, "BowZoom");
    FUN_142936bcc(FUN_142b59e90);
}
}   // namespace f4m_1429b01b0

// @f4 0x1429b01e0
namespace f4m_1429b01e0 {
class BSFixedString;

extern BSFixedString DAT_1458d4ff8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b59ea0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b01e0()
{
    FUN_141b41d40(&DAT_1458d4ff8, "Camera Control");
    FUN_142936bcc(FUN_142b59ea0);
}
}   // namespace f4m_1429b01e0

// @f4 0x1429b0210
namespace f4m_1429b0210 {
class BSFixedString;

extern BSFixedString DAT_1458d4ea0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b59eb0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0210()
{
    FUN_141b41d40(&DAT_1458d4ea0, "Close");
    FUN_142936bcc(FUN_142b59eb0);
}
}   // namespace f4m_1429b0210

// @f4 0x1429b0240
namespace f4m_1429b0240 {
class BSFixedString;

extern BSFixedString DAT_1458d52a8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b59ec0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0240()
{
    FUN_141b41d40(&DAT_1458d52a8, "ConstraintOffset");
    FUN_142936bcc(FUN_142b59ec0);
}
}   // namespace f4m_1429b0240

// @f4 0x1429b0270
namespace f4m_1429b0270 {
class BSFixedString;

extern BSFixedString DAT_1458d5100;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b59ed0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0270()
{
    FUN_141b41d40(&DAT_1458d5100, "bCrashLand");
    FUN_142936bcc(FUN_142b59ed0);
}
}   // namespace f4m_1429b0270

// @f4 0x1429b02a0
namespace f4m_1429b02a0 {
class BSFixedString;

extern BSFixedString DAT_1458d53d8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b59ee0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b02a0()
{
    FUN_141b41d40(&DAT_1458d53d8, "CullBone");
    FUN_142936bcc(FUN_142b59ee0);
}
}   // namespace f4m_1429b02a0

// @f4 0x1429b02d0
namespace f4m_1429b02d0 {
class BSFixedString;

extern BSFixedString DAT_1458d4ea8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b59ef0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b02d0()
{
    FUN_141b41d40(&DAT_1458d4ea8, "DVPG");
    FUN_142936bcc(FUN_142b59ef0);
}
}   // namespace f4m_1429b02d0

// @f4 0x1429b0300
namespace f4m_1429b0300 {
class BSFixedString;

extern BSFixedString DAT_1458d4ed0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b59f00();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0300()
{
    FUN_141b41d40(&DAT_1458d4ed0, "WeaponDagger");
    FUN_142936bcc(FUN_142b59f00);
}
}   // namespace f4m_1429b0300

// @f4 0x1429b0330
namespace f4m_1429b0330 {
class BSFixedString;

extern BSFixedString DAT_1458d4f58;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b59f10();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0330()
{
    FUN_141b41d40(&DAT_1458d4f58, "Decal");
    FUN_142936bcc(FUN_142b59f10);
}
}   // namespace f4m_1429b0330

// @f4 0x1429b0360
namespace f4m_1429b0360 {
class BSFixedString;

extern BSFixedString DAT_1458d4e80;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b59f20();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0360()
{
    FUN_141b41d40(&DAT_1458d4e80, "Decal Node");
    FUN_142936bcc(FUN_142b59f20);
}
}   // namespace f4m_1429b0360

// @f4 0x1429b0390
namespace f4m_1429b0390 {
class BSFixedString;

extern BSFixedString DAT_1458d5408;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b59f30();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0390()
{
    FUN_141b41d40(&DAT_1458d5408, "DialogueCameraEventRefNode");
    FUN_142936bcc(FUN_142b59f30);
}
}   // namespace f4m_1429b0390

// @f4 0x1429b03c0
namespace f4m_1429b03c0 {
class BSFixedString;

extern BSFixedString DAT_1458d5400;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b59f40();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b03c0()
{
    FUN_141b41d40(&DAT_1458d5400, "DialogueCameraMidGroundNode");
    FUN_142936bcc(FUN_142b59f40);
}
}   // namespace f4m_1429b03c0

// @f4 0x1429b03f0
namespace f4m_1429b03f0 {
class BSFixedString;

extern BSFixedString DAT_1458d53f8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b59f50();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b03f0()
{
    FUN_141b41d40(&DAT_1458d53f8, "DialogueCameraMidLookAtNode");
    FUN_142936bcc(FUN_142b59f50);
}
}   // namespace f4m_1429b03f0

// @f4 0x1429b0420
namespace f4m_1429b0420 {
class BSFixedString;

extern BSFixedString DAT_1458d51f8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b59f60();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0420()
{
    FUN_141b41d40(&DAT_1458d51f8, "Direction");
    FUN_142936bcc(FUN_142b59f60);
}
}   // namespace f4m_1429b0420

// @f4 0x1429b0450
namespace f4m_1429b0450 {
class BSFixedString;

extern BSFixedString DAT_1458d5370;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b59f70();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0450()
{
    FUN_141b41d40(&DAT_1458d5370, "DirectionDegrees");
    FUN_142936bcc(FUN_142b59f70);
}
}   // namespace f4m_1429b0450

// @f4 0x1429b0480
namespace f4m_1429b0480 {
class BSFixedString;

extern BSFixedString DAT_1458d53a8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b59f80();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0480()
{
    FUN_141b41d40(&DAT_1458d53a8, "DismemberedLimb");
    FUN_142936bcc(FUN_142b59f80);
}
}   // namespace f4m_1429b0480

// @f4 0x1429b04b0
namespace f4m_1429b04b0 {
class BSFixedString;

extern BSFixedString DAT_1458d54a0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b59f90();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b04b0()
{
    FUN_141b41d40(&DAT_1458d54a0, "Dogmeat_Nose");
    FUN_142936bcc(FUN_142b59f90);
}
}   // namespace f4m_1429b04b0

// @f4 0x1429b04e0
namespace f4m_1429b04e0 {
class BSFixedString;

extern BSFixedString DAT_1458d4f08;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b59fa0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b04e0()
{
    FUN_141b41d40(&DAT_1458d4f08, "EditorMarker");
    FUN_142936bcc(FUN_142b59fa0);
}
}   // namespace f4m_1429b04e0

// @f4 0x1429b0510
namespace f4m_1429b0510 {
class BSFixedString;

extern BSFixedString DAT_1458d5150;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b59fb0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0510()
{
    FUN_141b41d40(&DAT_1458d5150, "EndAnim");
    FUN_142936bcc(FUN_142b59fb0);
}
}   // namespace f4m_1429b0510

// @f4 0x1429b0540
namespace f4m_1429b0540 {
extern unsigned char DAT_1458d5128[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b59fc0();

void FUN_1429b0540()
{
    FUN_141b41d40(DAT_1458d5128, "en");
    FUN_142936bcc(FUN_142b59fc0);
}
}   // namespace f4m_1429b0540

// @f4 0x1429b0570
namespace f4m_1429b0570 {
class BSFixedString;

extern BSFixedString DAT_1458d5060;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b59fd0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0570()
{
    FUN_141b41d40(&DAT_1458d5060, "FemaleOffset");
    FUN_142936bcc(FUN_142b59fd0);
}
}   // namespace f4m_1429b0570

// @f4 0x1429b05a0
namespace f4m_1429b05a0 {
class BSFixedString;

extern BSFixedString DAT_1458d5258;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b59fe0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b05a0()
{
    FUN_141b41d40(&DAT_1458d5258, "fFlameProjectileLength");
    FUN_142936bcc(FUN_142b59fe0);
}
}   // namespace f4m_1429b05a0

// @f4 0x1429b05d0
namespace f4m_1429b05d0 {
class BSFixedString;

extern BSFixedString DAT_1458d5468;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b59ff0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b05d0()
{
    FUN_141b41d40(&DAT_1458d5468, "P-WS-AutoPlace");
    FUN_142936bcc(FUN_142b59ff0);
}
}   // namespace f4m_1429b05d0

// @f4 0x1429b0600
namespace f4m_1429b0600 {
class BSFixedString;

extern BSFixedString DAT_1458d5248;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a000();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0600()
{
    FUN_141b41d40(&DAT_1458d5248, "iGetUpType");
    FUN_142936bcc(FUN_142b5a000);
}
}   // namespace f4m_1429b0600

// @f4 0x1429b0630
namespace f4m_1429b0630 {
class BSFixedString;

extern BSFixedString DAT_1458d5030;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a010();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0630()
{
    FUN_141b41d40(&DAT_1458d5030, "GraphDeleting");
    FUN_142936bcc(FUN_142b5a010);
}
}   // namespace f4m_1429b0630

// @f4 0x1429b0660
namespace f4m_1429b0660 {
class BSFixedString;

extern BSFixedString DAT_1458d52a0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a020();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0660()
{
    FUN_141b41d40(&DAT_1458d52a0, "TurnDynamic");
    FUN_142936bcc(FUN_142b5a020);
}
}   // namespace f4m_1429b0660

// @f4 0x1429b0690
namespace f4m_1429b0690 {
class BSFixedString;

extern BSFixedString DAT_1458d4fc8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a030();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0690()
{
    FUN_141b41d40(&DAT_1458d4fc8, "Head");
    FUN_142936bcc(FUN_142b5a030);
}
}   // namespace f4m_1429b0690

// @f4 0x1429b06c0
namespace f4m_1429b06c0 {
class BSFixedString;

extern BSFixedString DAT_1458d50a8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a040();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b06c0()
{
    FUN_141b41d40(&DAT_1458d50a8, "HitFrame");
    FUN_142936bcc(FUN_142b5a040);
}
}   // namespace f4m_1429b06c0

// @f4 0x1429b06f0
namespace f4m_1429b06f0 {
class BSFixedString;

extern BSFixedString DAT_1458d5300;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a050();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b06f0()
{
    FUN_141b41d40(&DAT_1458d5300, "cHitReactionBodyPart");
    FUN_142936bcc(FUN_142b5a050);
}
}   // namespace f4m_1429b06f0

// @f4 0x1429b0720
namespace f4m_1429b0720 {
class BSFixedString;

extern BSFixedString DAT_1458d5308;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a060();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0720()
{
    FUN_141b41d40(&DAT_1458d5308, "cHitReactionDir");
    FUN_142936bcc(FUN_142b5a060);
}
}   // namespace f4m_1429b0720

// @f4 0x1429b0750
namespace f4m_1429b0750 {
class BSFixedString;

extern BSFixedString DAT_1458d52e0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a070();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0750()
{
    FUN_141b41d40(&DAT_1458d52e0, "XTwist");
    FUN_142936bcc(FUN_142b5a070);
}
}   // namespace f4m_1429b0750

// @f4 0x1429b0780
namespace f4m_1429b0780 {
class BSFixedString;

extern BSFixedString DAT_1458d52e8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a080();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0780()
{
    FUN_141b41d40(&DAT_1458d52e8, "YTwist");
    FUN_142936bcc(FUN_142b5a080);
}
}   // namespace f4m_1429b0780

// @f4 0x1429b07b0
namespace f4m_1429b07b0 {
class BSFixedString;

extern BSFixedString DAT_1458d52f0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a090();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b07b0()
{
    FUN_141b41d40(&DAT_1458d52f0, "ZTwist");
    FUN_142936bcc(FUN_142b5a090);
}
}   // namespace f4m_1429b07b0

// @f4 0x1429b07e0
namespace f4m_1429b07e0 {
class BSFixedString;

extern BSFixedString DAT_1458d5000;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a0a0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b07e0()
{
    FUN_141b41d40(&DAT_1458d5000, "SaddleBone");
    FUN_142936bcc(FUN_142b5a0a0);
}
}   // namespace f4m_1429b07e0

// @f4 0x1429b0810
namespace f4m_1429b0810 {
class BSFixedString;

extern BSFixedString DAT_1458d5210;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a0b0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0810()
{
    FUN_141b41d40(&DAT_1458d5210, "HorseSpeedSampled");
    FUN_142936bcc(FUN_142b5a0b0);
}
}   // namespace f4m_1429b0810

// @f4 0x1429b0840
namespace f4m_1429b0840 {
class BSFixedString;

extern BSFixedString DAT_1458d5070;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a0c0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0840()
{
    FUN_141b41d40(&DAT_1458d5070, "bHumanoidFootIKEnable");
    FUN_142936bcc(FUN_142b5a0c0);
}
}   // namespace f4m_1429b0840

// @f4 0x1429b0870
namespace f4m_1429b0870 {
class BSFixedString;

extern BSFixedString DAT_1458d5330;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a0d0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0870()
{
    FUN_141b41d40(&DAT_1458d5330, "IdleStop");
    FUN_142936bcc(FUN_142b5a0d0);
}
}   // namespace f4m_1429b0870

// @f4 0x1429b08a0
namespace f4m_1429b08a0 {
class BSFixedString;

extern BSFixedString DAT_1458d5418;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a0e0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b08a0()
{
    FUN_141b41d40(&DAT_1458d5418, "fIdleStopTime");
    FUN_142936bcc(FUN_142b5a0e0);
}
}   // namespace f4m_1429b08a0

// @f4 0x1429b08d0
namespace f4m_1429b08d0 {
class BSFixedString;

extern BSFixedString DAT_1458d5190;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a0f0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b08d0()
{
    FUN_141b41d40(&DAT_1458d5190, "Imod");
    FUN_142936bcc(FUN_142b5a0f0);
}
}   // namespace f4m_1429b08d0

// @f4 0x1429b0900
namespace f4m_1429b0900 {
// FixedStrings::`dynamic initializer for 'strInitialStumbleDirection''
// src: PDB 1.10.155

extern const char DAT_142c5ebf0[];     // "fStumbleDir"
extern unsigned char DAT_1458d52f8[];  // FixedStrings::strInitialStumbleDirection

void FUN_141b41d40(void* fixedString, const char* text);  // BSFixedString::BSFixedString
void FUN_142b5a100();                                     // dynamic atexit destructor
int FUN_142936bcc(void (*func)());                        // atexit

void FUN_1429b0900()
{
    FUN_141b41d40(DAT_1458d52f8, DAT_142c5ebf0);
    FUN_142936bcc(FUN_142b5a100);
}
}   // namespace f4m_1429b0900

// @f4 0x1429b0930
namespace f4m_1429b0930 {
class BSFixedString;

extern BSFixedString DAT_1458d50f0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a110();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0930()
{
    FUN_141b41d40(&DAT_1458d50f0, "Injured");
    FUN_142936bcc(FUN_142b5a110);
}
}   // namespace f4m_1429b0930

// @f4 0x1429b0960
namespace f4m_1429b0960 {
class BSFixedString;

extern BSFixedString DAT_1458d5268;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a120();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0960()
{
    FUN_141b41d40(&DAT_1458d5268, "bAimActive");
    FUN_142936bcc(FUN_142b5a120);
}
}   // namespace f4m_1429b0960

// @f4 0x1429b0990
namespace f4m_1429b0990 {
class BSFixedString;

extern BSFixedString DAT_1458d50d8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a130();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0990()
{
    FUN_141b41d40(&DAT_1458d50d8, "bBowZoomed");
    FUN_142936bcc(FUN_142b5a130);
}
}   // namespace f4m_1429b0990

// @f4 0x1429b09c0
namespace f4m_1429b09c0 {
class BSFixedString;

extern BSFixedString DAT_1458d5090;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a140();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b09c0()
{
    FUN_141b41d40(&DAT_1458d5090, "bIsFemale");
    FUN_142936bcc(FUN_142b5a140);
}
}   // namespace f4m_1429b09c0

// @f4 0x1429b09f0
namespace f4m_1429b09f0 {
class BSFixedString;

extern BSFixedString DAT_1458d5068;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a150();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b09f0()
{
    FUN_141b41d40(&DAT_1458d5068, "IsFirstPerson");
    FUN_142936bcc(FUN_142b5a150);
}
}   // namespace f4m_1429b09f0

// @f4 0x1429b0a20
namespace f4m_1429b0a20 {
class BSFixedString;

extern BSFixedString DAT_1458d5398;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a160();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0a20()
{
    FUN_141b41d40(&DAT_1458d5398, "bGraphDriven");
    FUN_142936bcc(FUN_142b5a160);
}
}   // namespace f4m_1429b0a20

// @f4 0x1429b0a50
namespace f4m_1429b0a50 {
class BSFixedString;

extern BSFixedString DAT_1458d53e8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a170();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0a50()
{
    FUN_141b41d40(&DAT_1458d53e8, "bIsInMT");
    FUN_142936bcc(FUN_142b5a170);
}
}   // namespace f4m_1429b0a50

// @f4 0x1429b0a80
namespace f4m_1429b0a80 {
class BSFixedString;

extern BSFixedString DAT_1458d53e0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a180();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0a80()
{
    FUN_141b41d40(&DAT_1458d53e0, "iIsInSneak");
    FUN_142936bcc(FUN_142b5a180);
}
}   // namespace f4m_1429b0a80

// @f4 0x1429b0ab0
namespace f4m_1429b0ab0 {
class BSFixedString;

extern BSFixedString DAT_1458d5098;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a190();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0ab0()
{
    FUN_141b41d40(&DAT_1458d5098, "bMLh_Ready");
    FUN_142936bcc(FUN_142b5a190);
}
}   // namespace f4m_1429b0ab0

// @f4 0x1429b0ae0
namespace f4m_1429b0ae0 {
class BSFixedString;

extern BSFixedString DAT_1458d5048;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a1a0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0ae0()
{
    FUN_141b41d40(&DAT_1458d5048, "IsNPC");
    FUN_142936bcc(FUN_142b5a1a0);
}
}   // namespace f4m_1429b0ae0

// @f4 0x1429b0b10
namespace f4m_1429b0b10 {
class BSFixedString;

extern BSFixedString DAT_1458d5040;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a1b0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0b10()
{
    FUN_141b41d40(&DAT_1458d5040, "IsPlayer");
    FUN_142936bcc(FUN_142b5a1b0);
}
}   // namespace f4m_1429b0b10

// @f4 0x1429b0b40
namespace f4m_1429b0b40 {
class BSFixedString;

extern BSFixedString DAT_1458d50a0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a1c0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0b40()
{
    FUN_141b41d40(&DAT_1458d50a0, "bMRh_Ready");
    FUN_142936bcc(FUN_142b5a1c0);
}
}   // namespace f4m_1429b0b40

// @f4 0x1429b0b70
namespace f4m_1429b0b70 {
class BSFixedString;

extern BSFixedString DAT_1458d5038;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a1d0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0b70()
{
    FUN_141b41d40(&DAT_1458d5038, "IsShouting");
    FUN_142936bcc(FUN_142b5a1d0);
}
}   // namespace f4m_1429b0b70

// @f4 0x1429b0ba0
namespace f4m_1429b0ba0 {
class BSFixedString;

extern BSFixedString DAT_1458d5088;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a1e0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0ba0()
{
    FUN_141b41d40(&DAT_1458d5088, "bVoiceReady");
    FUN_142936bcc(FUN_142b5a1e0);
}
}   // namespace f4m_1429b0ba0

// @f4 0x1429b0bd0
namespace f4m_1429b0bd0 {
class BSFixedString;

extern BSFixedString DAT_1458d50f8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a1f0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0bd0()
{
    FUN_141b41d40(&DAT_1458d50f8, "Land");
    FUN_142936bcc(FUN_142b5a1f0);
}
}   // namespace f4m_1429b0bd0

// @f4 0x1429b0c00
namespace f4m_1429b0c00 {
class BSFixedString;

extern BSFixedString DAT_1458d5108;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a200();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0c00()
{
    FUN_141b41d40(&DAT_1458d5108, "LandTypeIndex");
    FUN_142936bcc(FUN_142b5a200);
}
}   // namespace f4m_1429b0c00

// @f4 0x1429b0c30
namespace f4m_1429b0c30 {
class BSFixedString;

extern BSFixedString DAT_1458d4f48;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a210();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0c30()
{
    FUN_141b41d40(&DAT_1458d4f48, "LaserSight");
    FUN_142936bcc(FUN_142b5a210);
}
}   // namespace f4m_1429b0c30

// @f4 0x1429b0c60
namespace f4m_1429b0c60 {
class BSFixedString;

extern BSFixedString DAT_1458d52b0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a220();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0c60()
{
    FUN_141b41d40(&DAT_1458d52b0, "Left");
    FUN_142936bcc(FUN_142b5a220);
}
}   // namespace f4m_1429b0c60

// @f4 0x1429b0c90
namespace f4m_1429b0c90 {
class BSFixedString;

extern BSFixedString DAT_1458d50e0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a230();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0c90()
{
    FUN_141b41d40(&DAT_1458d50e0, "bLeftHand");
    FUN_142936bcc(FUN_142b5a230);
}
}   // namespace f4m_1429b0c90

// @f4 0x1429b0cc0
namespace f4m_1429b0cc0 {
extern unsigned char DAT_1458d4fd0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5a240();

void FUN_1429b0cc0()
{
    FUN_141b41d40(DAT_1458d4fd0, "NPC L MagicNode [LMag]");
    FUN_142936bcc(FUN_142b5a240);
}
}   // namespace f4m_1429b0cc0

// @f4 0x1429b0cf0
namespace f4m_1429b0cf0 {
class BSFixedString;

extern BSFixedString DAT_1458d5130;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a250();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0cf0()
{
    FUN_141b41d40(&DAT_1458d5130, "MLh_SpellFire_Event");
    FUN_142936bcc(FUN_142b5a250);
}
}   // namespace f4m_1429b0cf0

// @f4 0x1429b0d20
namespace f4m_1429b0d20 {
class BSFixedString;

extern BSFixedString DAT_1458d50c8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a260();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0d20()
{
    FUN_141b41d40(&DAT_1458d50c8, "leftWeaponSpeedMult");
    FUN_142936bcc(FUN_142b5a260);
}
}   // namespace f4m_1429b0d20

// @f4 0x1429b0d50
namespace f4m_1429b0d50 {
class BSFixedString;

extern BSFixedString DAT_1458d4fc0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a270();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0d50()
{
    FUN_141b41d40(&DAT_1458d4fc0, "##LightOff");
    FUN_142936bcc(FUN_142b5a270);
}
}   // namespace f4m_1429b0d50

// @f4 0x1429b0d80
namespace f4m_1429b0d80 {
class BSFixedString;

extern BSFixedString DAT_1458d4fa0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a280();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0d80()
{
    FUN_141b41d40(&DAT_1458d4fa0, "##LightOn");
    FUN_142936bcc(FUN_142b5a280);
}
}   // namespace f4m_1429b0d80

// @f4 0x1429b0db0
namespace f4m_1429b0db0 {
class BSFixedString;

extern BSFixedString DAT_1458d5010;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a290();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0db0()
{
    FUN_141b41d40(&DAT_1458d5010, "Severed Limbs");
    FUN_142936bcc(FUN_142b5a290);
}
}   // namespace f4m_1429b0db0

// @f4 0x1429b0de0
namespace f4m_1429b0de0 {
class BSFixedString;

extern BSFixedString DAT_1458d53f0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a2a0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0de0()
{
    FUN_141b41d40(&DAT_1458d53f0, "LookAtNode");
    FUN_142936bcc(FUN_142b5a2a0);
}
}   // namespace f4m_1429b0de0

// @f4 0x1429b0e10
namespace f4m_1429b0e10 {
class BSFixedString;

extern BSFixedString DAT_1458d51e8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a2b0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0e10()
{
    FUN_141b41d40(&DAT_1458d51e8, "LookAtOnGain");
    FUN_142936bcc(FUN_142b5a2b0);
}
}   // namespace f4m_1429b0e10

// @f4 0x1429b0e40
namespace f4m_1429b0e40 {
class BSFixedString;

extern BSFixedString DAT_1458d51f0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a2c0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0e40()
{
    FUN_141b41d40(&DAT_1458d51f0, "LookAtOnLeadIn");
    FUN_142936bcc(FUN_142b5a2c0);
}
}   // namespace f4m_1429b0e40

// @f4 0x1429b0e70
namespace f4m_1429b0e70 {
class BSFixedString;

extern BSFixedString DAT_1458d5218;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a2d0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0e70()
{
    FUN_141b41d40(&DAT_1458d5218, "LookAtOutOfRange");
    FUN_142936bcc(FUN_142b5a2d0);
}
}   // namespace f4m_1429b0e70

// @f4 0x1429b0ea0
namespace f4m_1429b0ea0 {
class BSFixedString;

extern BSFixedString DAT_1458d4ee0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a2e0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0ea0()
{
    FUN_141b41d40(&DAT_1458d4ee0, "WeaponMace");
    FUN_142936bcc(FUN_142b5a2e0);
}
}   // namespace f4m_1429b0ea0

// @f4 0x1429b0ed0
namespace f4m_1429b0ed0 {
class BSFixedString;

extern BSFixedString DAT_1458d4fe0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a2f0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0ed0()
{
    FUN_141b41d40(&DAT_1458d4fe0, "MagicLeft");
    FUN_142936bcc(FUN_142b5a2f0);
}
}   // namespace f4m_1429b0ed0

// @f4 0x1429b0f00
namespace f4m_1429b0f00 {
class BSFixedString;

extern BSFixedString DAT_1458d4ff0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a300();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0f00()
{
    FUN_141b41d40(&DAT_1458d4ff0, "MagicOther");
    FUN_142936bcc(FUN_142b5a300);
}
}   // namespace f4m_1429b0f00

// @f4 0x1429b0f30
namespace f4m_1429b0f30 {
class BSFixedString;

extern BSFixedString DAT_1458d4fe8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a310();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0f30()
{
    FUN_141b41d40(&DAT_1458d4fe8, "MagicRight");
    FUN_142936bcc(FUN_142b5a310);
}
}   // namespace f4m_1429b0f30

// @f4 0x1429b0f60
namespace f4m_1429b0f60 {
class BSFixedString;

extern BSFixedString DAT_1458d5490;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a320();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0f60()
{
    FUN_141b41d40(&DAT_1458d5490, "fVaultDistance");
    FUN_142936bcc(FUN_142b5a320);
}
}   // namespace f4m_1429b0f60

// @f4 0x1429b0f90
namespace f4m_1429b0f90 {
class BSFixedString;

extern BSFixedString DAT_1458d5488;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a330();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0f90()
{
    FUN_141b41d40(&DAT_1458d5488, "fVaultHeight");
    FUN_142936bcc(FUN_142b5a330);
}
}   // namespace f4m_1429b0f90

// @f4 0x1429b0fc0
namespace f4m_1429b0fc0 {
class BSFixedString;

extern BSFixedString DAT_1458d4f20;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a340();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0fc0()
{
    FUN_141b41d40(&DAT_1458d4f20, "MarkerSource");
    FUN_142936bcc(FUN_142b5a340);
}
}   // namespace f4m_1429b0fc0

// @f4 0x1429b0ff0
namespace f4m_1429b0ff0 {
class BSFixedString;

extern BSFixedString DAT_1458d4f28;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5a350();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b0ff0()
{
    FUN_141b41d40(&DAT_1458d4f28, "MarkerTarget");
    FUN_142936bcc(FUN_142b5a350);
}
}   // namespace f4m_1429b0ff0
