// src/f4staging/f4blk_1429a0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1429ad010
namespace f4m_1429ad010 {
extern float DAT_1458d43b8;
extern float DAT_1458d43c0;

void FUN_1429ad010()
{
    DAT_1458d43c0 = DAT_1458d43b8;
}
}   // namespace f4m_1429ad010

// @f4 0x1429ad030
namespace f4m_1429ad030 {
extern "C" float DAT_1458d43cc;
extern "C" float DAT_1458d43e0;
extern "C" float DAT_1458d43e4;
extern "C" float DAT_1458d43e8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ad030()
{
    float v = DAT_1458d43cc;
    DAT_1458d43e0 = v;
    DAT_1458d43e4 = v;
    DAT_1458d43e8 = v;
}
}   // namespace f4m_1429ad030

// @f4 0x1429ad060
namespace f4m_1429ad060 {
extern "C" float DAT_1436d7f54;
extern "C" float DAT_1458d43d0;
extern "C" float DAT_1458d43d4;
extern "C" float DAT_1458d43d8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ad060()
{
    float v = DAT_1436d7f54;
    DAT_1458d43d0 = v;
    DAT_1458d43d4 = v;
    DAT_1458d43d8 = v;
}
}   // namespace f4m_1429ad060

// @f4 0x1429ad090
namespace f4m_1429ad090 {
extern uint8_t DAT_142b58580;
void* FUN_142936bcc(void*);

void* FUN_1429ad090(void) {
    return FUN_142936bcc(&DAT_142b58580);
}
}   // namespace f4m_1429ad090

// @f4 0x1429ad0a0
namespace f4m_1429ad0a0 {
extern uint8_t DAT_142b58590;
void* FUN_142936bcc(void*);

void* FUN_1429ad0a0(void) {
    return FUN_142936bcc(&DAT_142b58590);
}
}   // namespace f4m_1429ad0a0

// @f4 0x1429ad0b0
namespace f4m_1429ad0b0 {
extern unsigned char DAT_1458d43f0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429ad0b0()
{
	FUN_1414a5bf0(DAT_1458d43f0, 0);
}
}   // namespace f4m_1429ad0b0

// @f4 0x1429ad0c0
namespace f4m_1429ad0c0 {
extern uint8_t DAT_142b585a0;
void* FUN_142936bcc(void*);

void* FUN_1429ad0c0(void) {
    return FUN_142936bcc(&DAT_142b585a0);
}
}   // namespace f4m_1429ad0c0

// @f4 0x1429ad0d0
namespace f4m_1429ad0d0 {
extern uint8_t DAT_142b585b0;
void* FUN_142936bcc(void*);

void* FUN_1429ad0d0(void) {
    return FUN_142936bcc(&DAT_142b585b0);
}
}   // namespace f4m_1429ad0d0

// @f4 0x1429ad0e0
namespace f4m_1429ad0e0 {
extern unsigned char DAT_1458d43f8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429ad0e0()
{
	FUN_1414a5bf0(DAT_1458d43f8, 0);
}
}   // namespace f4m_1429ad0e0

// @f4 0x1429ad0f0
namespace f4m_1429ad0f0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b585c0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429ad0f0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b585c0);
}
}   // namespace f4m_1429ad0f0

// @f4 0x1429ad120
namespace f4m_1429ad120 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429ad120(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429ad120

// @f4 0x1429ad130
namespace f4m_1429ad130 {
extern uint8_t DAT_142b58620;
void* FUN_142936bcc(void*);

void* FUN_1429ad130(void) {
    return FUN_142936bcc(&DAT_142b58620);
}
}   // namespace f4m_1429ad130

// @f4 0x1429ad140
namespace f4m_1429ad140 {
extern uint8_t DAT_142b58630;
void* FUN_142936bcc(void*);

void* FUN_1429ad140(void) {
    return FUN_142936bcc(&DAT_142b58630);
}
}   // namespace f4m_1429ad140

// @f4 0x1429ad150
namespace f4m_1429ad150 {
extern uint8_t DAT_142b58640;
void* FUN_142936bcc(void*);

void* FUN_1429ad150(void) {
    return FUN_142936bcc(&DAT_142b58640);
}
}   // namespace f4m_1429ad150

// @f4 0x1429ad160
namespace f4m_1429ad160 {
extern uint8_t DAT_142b58650;
void* FUN_142936bcc(void*);

void* FUN_1429ad160(void) {
    return FUN_142936bcc(&DAT_142b58650);
}
}   // namespace f4m_1429ad160

// @f4 0x1429ad170
namespace f4m_1429ad170 {
extern uint32_t DAT_1458d442c;

void FUN_1429ad170()
{
    DAT_1458d442c = 0;
}
}   // namespace f4m_1429ad170

// @f4 0x1429ad180
namespace f4m_1429ad180 {
void FUN_142b58660();
void FUN_142936bcc(void (*callback)());

void FUN_1429ad180() { FUN_142936bcc(FUN_142b58660); }
}   // namespace f4m_1429ad180

// @f4 0x1429ad190
namespace f4m_1429ad190 {
extern float DAT_1458d4408;
extern float DAT_1458d4414;

// Derives one global setting from another at startup.
void FUN_1429ad190()
{
    DAT_1458d4414 = DAT_1458d4408 * 15.0f;
}
}   // namespace f4m_1429ad190

// @f4 0x1429ad1b0
namespace f4m_1429ad1b0 {
extern float DAT_1436d7f58;
extern float DAT_1458d4408;

void FUN_1429ad1b0()
{
    DAT_1458d4408 = DAT_1436d7f58;
}
}   // namespace f4m_1429ad1b0

// @f4 0x1429ad1d0
namespace f4m_1429ad1d0 {
extern unsigned char DAT_1458d4400[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429ad1d0()
{
	FUN_1414a5bf0(DAT_1458d4400, 0);
}
}   // namespace f4m_1429ad1d0

// @f4 0x1429ad1e0
namespace f4m_1429ad1e0 {
struct BSFixedString;
extern BSFixedString DAT_1458d4438;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b58690();
int FUN_142936bcc(void (*function)());

// Builds the global "SoundPlayAt" string and schedules its release.  src: STRING "SoundPlayAt"
int FUN_1429ad1e0()
{
    FUN_141b41d40(&DAT_1458d4438, "SoundPlayAt");
    return FUN_142936bcc(FUN_142b58690);
}
}   // namespace f4m_1429ad1e0

// @f4 0x1429ad210
namespace f4m_1429ad210 {
struct BSFixedString;
extern BSFixedString DAT_1458d4430;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b586a0();
int FUN_142936bcc(void (*function)());

// Builds the global "SoundPlay" string and schedules its release.  src: STRING "SoundPlay"
int FUN_1429ad210()
{
    FUN_141b41d40(&DAT_1458d4430, "SoundPlay");
    return FUN_142936bcc(FUN_142b586a0);
}
}   // namespace f4m_1429ad210

// @f4 0x1429ad240
namespace f4m_1429ad240 {
struct BSFixedString;
extern BSFixedString DAT_1458d4450;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b586b0();
int FUN_142936bcc(void (*function)());

// Builds the global "SoundAnimationEnd" string and schedules its release.  src: STRING "SoundAnimationEnd"
int FUN_1429ad240()
{
    FUN_141b41d40(&DAT_1458d4450, "SoundAnimationEnd");
    return FUN_142936bcc(FUN_142b586b0);
}
}   // namespace f4m_1429ad240

// @f4 0x1429ad270
namespace f4m_1429ad270 {
struct BSFixedString;
extern BSFixedString DAT_1458d4448;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b586c0();
int FUN_142936bcc(void (*function)());

// Builds the global "SoundRelease" string and schedules its release.  src: STRING "SoundRelease"
int FUN_1429ad270()
{
    FUN_141b41d40(&DAT_1458d4448, "SoundRelease");
    return FUN_142936bcc(FUN_142b586c0);
}
}   // namespace f4m_1429ad270

// @f4 0x1429ad2a0
namespace f4m_1429ad2a0 {
struct BSFixedString;
extern BSFixedString DAT_1458d4440;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b586d0();
int FUN_142936bcc(void (*function)());

// Builds the global "SoundStop" string and schedules its release.  src: STRING "SoundStop"
int FUN_1429ad2a0()
{
    FUN_141b41d40(&DAT_1458d4440, "SoundStop");
    return FUN_142936bcc(FUN_142b586d0);
}
}   // namespace f4m_1429ad2a0

// @f4 0x1429ad2d0
namespace f4m_1429ad2d0 {
extern float DAT_1436d7f8c;
extern float DAT_1458d441c;

// Derives one global setting from another at startup.
void FUN_1429ad2d0()
{
    DAT_1458d441c = 1.0f / DAT_1436d7f8c;
}
}   // namespace f4m_1429ad2d0

// @f4 0x1429ad2f0
namespace f4m_1429ad2f0 {
extern float DAT_1458d4414;
extern float DAT_1458d4418;

void FUN_1429ad2f0()
{
    DAT_1458d4418 = DAT_1458d4414;
}
}   // namespace f4m_1429ad2f0

// @f4 0x1429ad310
namespace f4m_1429ad310 {
extern float DAT_1458d4414;
extern float DAT_1458d4420;

void FUN_1429ad310()
{
    DAT_1458d4420 = DAT_1458d4414;
}
}   // namespace f4m_1429ad310

// @f4 0x1429ad330
namespace f4m_1429ad330 {
extern float DAT_1458d4408;
extern float DAT_1458d440c;

void FUN_1429ad330()
{
    DAT_1458d440c = DAT_1458d4408;
}
}   // namespace f4m_1429ad330

// @f4 0x1429ad350
namespace f4m_1429ad350 {
extern float DAT_1458d4408;
extern float DAT_1458d4410;

void FUN_1429ad350()
{
    DAT_1458d4410 = DAT_1458d4408;
}
}   // namespace f4m_1429ad350

// @f4 0x1429ad370
namespace f4m_1429ad370 {
extern "C" float DAT_1458d441c;
extern "C" float DAT_1458d4470;
extern "C" float DAT_1458d4474;
extern "C" float DAT_1458d4478;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ad370()
{
    float v = DAT_1458d441c;
    DAT_1458d4470 = v;
    DAT_1458d4474 = v;
    DAT_1458d4478 = v;
}
}   // namespace f4m_1429ad370

// @f4 0x1429ad3a0
namespace f4m_1429ad3a0 {
extern "C" float DAT_1436d7f8c;
extern "C" float DAT_1458d4460;
extern "C" float DAT_1458d4464;
extern "C" float DAT_1458d4468;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ad3a0()
{
    float v = DAT_1436d7f8c;
    DAT_1458d4460 = v;
    DAT_1458d4464 = v;
    DAT_1458d4468 = v;
}
}   // namespace f4m_1429ad3a0

// @f4 0x1429ad3d0
namespace f4m_1429ad3d0 {
extern unsigned char DAT_1458d44b0[];
extern unsigned char DAT_1458d44c0[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b586e0();

void FUN_1429ad3d0()
{
    FUN_141b10fd0(DAT_1458d44b0);
    FUN_141b10d00(DAT_1458d44c0);
    FUN_142936bcc(FUN_142b586e0);
}
}   // namespace f4m_1429ad3d0

// @f4 0x1429ad430
namespace f4m_1429ad430 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436d8038[];
void FUN_1400240b0();
void FUN_142b58780();
int FUN_142936bcc(void (*callback)());

// src: string sParticleArrayAttachExcludeList; registers the game setting and its exit handler.
int RegisterSParticleArrayAttachExcludeList() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436d8038);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b58780);
}
}   // namespace f4m_1429ad430

// @f4 0x1429ad490
namespace f4m_1429ad490 {
struct BSFixedString;
extern BSFixedString DAT_1458d44a8;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b587c0();
int FUN_142936bcc(void (*function)());

// Builds the global "AtT" string and schedules its release.  src: STRING "AtT"
int FUN_1429ad490()
{
    FUN_141b41d40(&DAT_1458d44a8, "AtT");
    return FUN_142936bcc(FUN_142b587c0);
}
}   // namespace f4m_1429ad490

// @f4 0x1429ad4c0
namespace f4m_1429ad4c0 {
extern uint8_t DAT_142b587d0;
void* FUN_142936bcc(void*);

void* FUN_1429ad4c0(void) {
    return FUN_142936bcc(&DAT_142b587d0);
}
}   // namespace f4m_1429ad4c0

// @f4 0x1429ad4d0
namespace f4m_1429ad4d0 {
extern float DAT_1458d4484;
extern float DAT_1458d4498;

// Derives one global setting from another at startup.
void FUN_1429ad4d0()
{
    DAT_1458d4498 = DAT_1458d4484 * 15.0f;
}
}   // namespace f4m_1429ad4d0

// @f4 0x1429ad4f0
namespace f4m_1429ad4f0 {
extern float DAT_1436d7fc8;
extern float DAT_1458d4484;

void FUN_1429ad4f0()
{
    DAT_1458d4484 = DAT_1436d7fc8;
}
}   // namespace f4m_1429ad4f0

// @f4 0x1429ad510
namespace f4m_1429ad510 {
extern unsigned char DAT_1458d4488[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429ad510()
{
	FUN_1414a5bf0(DAT_1458d4488, 0);
}
}   // namespace f4m_1429ad510

// @f4 0x1429ad520
namespace f4m_1429ad520 {
struct BSFixedString;
extern BSFixedString DAT_1458d44a0;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b587e0();
int FUN_142936bcc(void (*function)());

// Builds the global "AttachT" string and schedules its release.  src: STRING "AttachT"
int FUN_1429ad520()
{
    FUN_141b41d40(&DAT_1458d44a0, "AttachT");
    return FUN_142936bcc(FUN_142b587e0);
}
}   // namespace f4m_1429ad520

// @f4 0x1429ad550
namespace f4m_1429ad550 {
extern float DAT_1436d8000;
extern float DAT_1458d4480;

// Derives one global setting from another at startup.
void FUN_1429ad550()
{
    DAT_1458d4480 = 1.0f / DAT_1436d8000;
}
}   // namespace f4m_1429ad550

// @f4 0x1429ad570
namespace f4m_1429ad570 {
extern float DAT_1458d4498;
extern float DAT_1458d449c;

void FUN_1429ad570()
{
    DAT_1458d449c = DAT_1458d4498;
}
}   // namespace f4m_1429ad570

// @f4 0x1429ad590
namespace f4m_1429ad590 {
extern float DAT_1458d4484;
extern float DAT_1458d4490;

void FUN_1429ad590()
{
    DAT_1458d4490 = DAT_1458d4484;
}
}   // namespace f4m_1429ad590

// @f4 0x1429ad5b0
namespace f4m_1429ad5b0 {
extern float DAT_1458d4484;
extern float DAT_1458d4494;

void FUN_1429ad5b0()
{
    DAT_1458d4494 = DAT_1458d4484;
}
}   // namespace f4m_1429ad5b0

// @f4 0x1429ad5d0
namespace f4m_1429ad5d0 {
struct BSFixedString;
extern BSFixedString DAT_1458d44c8;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b587f0();
int FUN_142936bcc(void (*function)());

// Builds the global "MultiTechnique" string and schedules its release.  src: STRING "MultiTechnique"
int FUN_1429ad5d0()
{
    FUN_141b41d40(&DAT_1458d44c8, "MultiTechnique");
    return FUN_142936bcc(FUN_142b587f0);
}
}   // namespace f4m_1429ad5d0

// @f4 0x1429ad600
namespace f4m_1429ad600 {
extern "C" float DAT_1458d4480;
extern "C" float DAT_1458d44e0;
extern "C" float DAT_1458d44e4;
extern "C" float DAT_1458d44e8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ad600()
{
    float v = DAT_1458d4480;
    DAT_1458d44e0 = v;
    DAT_1458d44e4 = v;
    DAT_1458d44e8 = v;
}
}   // namespace f4m_1429ad600

// @f4 0x1429ad630
namespace f4m_1429ad630 {
extern "C" float DAT_1436d8000;
extern "C" float DAT_1458d44d0;
extern "C" float DAT_1458d44d4;
extern "C" float DAT_1458d44d8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ad630()
{
    float v = DAT_1436d8000;
    DAT_1458d44d0 = v;
    DAT_1458d44d4 = v;
    DAT_1458d44d8 = v;
}
}   // namespace f4m_1429ad630

// @f4 0x1429ad660
namespace f4m_1429ad660 {
extern unsigned char DAT_1438cd038[];
void FUN_142b58880();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429ad660() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b58880);
}
}   // namespace f4m_1429ad660

// @f4 0x1429ad690
namespace f4m_1429ad690 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429ad690(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429ad690

// @f4 0x1429ad6a0
namespace f4m_1429ad6a0 {
extern uint8_t DAT_142b588e0;
void* FUN_142936bcc(void*);

void* FUN_1429ad6a0(void) {
    return FUN_142936bcc(&DAT_142b588e0);
}
}   // namespace f4m_1429ad6a0

// @f4 0x1429ad6b0
namespace f4m_1429ad6b0 {
extern uint8_t DAT_142b588f0;
void* FUN_142936bcc(void*);

void* FUN_1429ad6b0(void) {
    return FUN_142936bcc(&DAT_142b588f0);
}
}   // namespace f4m_1429ad6b0

// @f4 0x1429ad6c0
namespace f4m_1429ad6c0 {
extern uint8_t DAT_142b58900;
void* FUN_142936bcc(void*);

void* FUN_1429ad6c0(void) {
    return FUN_142936bcc(&DAT_142b58900);
}
}   // namespace f4m_1429ad6c0

// @f4 0x1429ad6d0
namespace f4m_1429ad6d0 {
extern uint8_t DAT_142b58910;
void* FUN_142936bcc(void*);

void* FUN_1429ad6d0(void) {
    return FUN_142936bcc(&DAT_142b58910);
}
}   // namespace f4m_1429ad6d0

// @f4 0x1429ad6e0
namespace f4m_1429ad6e0 {
extern uint8_t DAT_142b58920;
void* FUN_142936bcc(void*);

void* FUN_1429ad6e0(void) {
    return FUN_142936bcc(&DAT_142b58920);
}
}   // namespace f4m_1429ad6e0

// @f4 0x1429ad6f0
namespace f4m_1429ad6f0 {
extern uint8_t DAT_142b58930;
void* FUN_142936bcc(void*);

void* FUN_1429ad6f0(void) {
    return FUN_142936bcc(&DAT_142b58930);
}
}   // namespace f4m_1429ad6f0

// @f4 0x1429ad700
namespace f4m_1429ad700 {
extern float DAT_1458d4588;
extern float DAT_1458d4594;

// Derives one global setting from another at startup.
void FUN_1429ad700()
{
    DAT_1458d4594 = DAT_1458d4588 * 15.0f;
}
}   // namespace f4m_1429ad700

// @f4 0x1429ad720
namespace f4m_1429ad720 {
extern float DAT_1436d8548;
extern float DAT_1458d4588;

void FUN_1429ad720()
{
    DAT_1458d4588 = DAT_1436d8548;
}
}   // namespace f4m_1429ad720

// @f4 0x1429ad740
namespace f4m_1429ad740 {
extern unsigned char DAT_1458d4580[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429ad740()
{
	FUN_1414a5bf0(DAT_1458d4580, 0);
}
}   // namespace f4m_1429ad740

// @f4 0x1429ad750
namespace f4m_1429ad750 {
extern float DAT_1436d8584;
extern float DAT_1458d459c;

// Derives one global setting from another at startup.
void FUN_1429ad750()
{
    DAT_1458d459c = 1.0f / DAT_1436d8584;
}
}   // namespace f4m_1429ad750

// @f4 0x1429ad770
namespace f4m_1429ad770 {
extern float DAT_1458d4594;
extern float DAT_1458d4598;

void FUN_1429ad770()
{
    DAT_1458d4598 = DAT_1458d4594;
}
}   // namespace f4m_1429ad770

// @f4 0x1429ad790
namespace f4m_1429ad790 {
extern float DAT_1458d4594;
extern float DAT_1458d45a0;

void FUN_1429ad790()
{
    DAT_1458d45a0 = DAT_1458d4594;
}
}   // namespace f4m_1429ad790

// @f4 0x1429ad7b0
namespace f4m_1429ad7b0 {
extern float DAT_1458d4588;
extern float DAT_1458d458c;

void FUN_1429ad7b0()
{
    DAT_1458d458c = DAT_1458d4588;
}
}   // namespace f4m_1429ad7b0

// @f4 0x1429ad7d0
namespace f4m_1429ad7d0 {
extern float DAT_1458d4588;
extern float DAT_1458d4590;

void FUN_1429ad7d0()
{
    DAT_1458d4590 = DAT_1458d4588;
}
}   // namespace f4m_1429ad7d0

// @f4 0x1429ad7f0
namespace f4m_1429ad7f0 {
extern "C" float DAT_1458d459c;
extern "C" float DAT_1458d45c0;
extern "C" float DAT_1458d45c4;
extern "C" float DAT_1458d45c8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ad7f0()
{
    float v = DAT_1458d459c;
    DAT_1458d45c0 = v;
    DAT_1458d45c4 = v;
    DAT_1458d45c8 = v;
}
}   // namespace f4m_1429ad7f0

// @f4 0x1429ad820
namespace f4m_1429ad820 {
extern "C" float DAT_1436d8584;
extern "C" float DAT_1458d45b0;
extern "C" float DAT_1458d45b4;
extern "C" float DAT_1458d45b8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ad820()
{
    float v = DAT_1436d8584;
    DAT_1458d45b0 = v;
    DAT_1458d45b4 = v;
    DAT_1458d45b8 = v;
}
}   // namespace f4m_1429ad820

// @f4 0x1429ad850
namespace f4m_1429ad850 {
extern unsigned char DAT_1438cd038[];
void FUN_142b58940();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429ad850() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b58940);
}
}   // namespace f4m_1429ad850

// @f4 0x1429ad880
namespace f4m_1429ad880 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429ad880(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429ad880

// @f4 0x1429ad890
namespace f4m_1429ad890 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429ad890()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_1429ad890

// @f4 0x1429ad8e0
namespace f4m_1429ad8e0 {
extern uint8_t DAT_142b589a0;
void* FUN_142936bcc(void*);

void* FUN_1429ad8e0(void) {
    return FUN_142936bcc(&DAT_142b589a0);
}
}   // namespace f4m_1429ad8e0

// @f4 0x1429ad8f0
namespace f4m_1429ad8f0 {
extern uint8_t DAT_142b589b0;
void* FUN_142936bcc(void*);

void* FUN_1429ad8f0(void) {
    return FUN_142936bcc(&DAT_142b589b0);
}
}   // namespace f4m_1429ad8f0

// @f4 0x1429ad900
namespace f4m_1429ad900 {
extern uint8_t DAT_142b589c0;
void* FUN_142936bcc(void*);

void* FUN_1429ad900(void) {
    return FUN_142936bcc(&DAT_142b589c0);
}
}   // namespace f4m_1429ad900

// @f4 0x1429ad910
namespace f4m_1429ad910 {
extern uint8_t DAT_142b589d0;
void* FUN_142936bcc(void*);

void* FUN_1429ad910(void) {
    return FUN_142936bcc(&DAT_142b589d0);
}
}   // namespace f4m_1429ad910

// @f4 0x1429ad920
namespace f4m_1429ad920 {
extern uint8_t DAT_142b589e0;
void* FUN_142936bcc(void*);

void* FUN_1429ad920(void) {
    return FUN_142936bcc(&DAT_142b589e0);
}
}   // namespace f4m_1429ad920

// @f4 0x1429ad930
namespace f4m_1429ad930 {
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
extern Setting DAT_1436d86b0;   // INISetting "bAllowDecalsOnAlpha:Decals"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b589f0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bAllowDecalsOnAlpha:Decals": registers it with the INISettingCollection.
// src: STRING "bAllowDecalsOnAlpha:Decals" (the key of the setting at DAT_1436d86b0)
void InitINISetting_bAllowDecalsOnAlpha_Decals()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436d86b0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b589f0);
}
}   // namespace f4m_1429ad930

// @f4 0x1429ad990
namespace f4m_1429ad990 {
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
extern Setting DAT_1436d8650;   // INISetting "bDecalMultithreaded:Decals"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b58a30();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDecalMultithreaded:Decals": registers it with the INISettingCollection.
// src: STRING "bDecalMultithreaded:Decals" (the key of the setting at DAT_1436d8650)
void InitINISetting_bDecalMultithreaded_Decals()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436d8650);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b58a30);
}
}   // namespace f4m_1429ad990

// @f4 0x1429ad9f0
namespace f4m_1429ad9f0 {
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
extern Setting DAT_1436d8668;   // INISetting "bDecals:Decals"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b58a70();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDecals:Decals": registers it with the INISettingCollection.
// src: STRING "bDecals:Decals" (the key of the setting at DAT_1436d8668)
void InitINISetting_bDecals_Decals()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436d8668);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b58a70);
}
}   // namespace f4m_1429ad9f0

// @f4 0x1429ada50
namespace f4m_1429ada50 {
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
extern Setting DAT_1436d8698;   // INISetting "bForceAllDecals:Decals"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b58ab0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bForceAllDecals:Decals": registers it with the INISettingCollection.
// src: STRING "bForceAllDecals:Decals" (the key of the setting at DAT_1436d8698)
void InitINISetting_bForceAllDecals_Decals()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436d8698);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b58ab0);
}
}   // namespace f4m_1429ada50

// @f4 0x1429adab0
namespace f4m_1429adab0 {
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
extern Setting DAT_1436d8680;   // INISetting "bSkinnedDecals:Decals"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b58af0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bSkinnedDecals:Decals": registers it with the INISettingCollection.
// src: STRING "bSkinnedDecals:Decals" (the key of the setting at DAT_1436d8680)
void InitINISetting_bSkinnedDecals_Decals()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436d8680);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b58af0);
}
}   // namespace f4m_1429adab0

// @f4 0x1429adb10
namespace f4m_1429adb10 {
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

extern Setting DAT_1436d8638;
void DestroyINISetting_fDecalLifetime_Display();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fDecalLifetime:Display"
void InitINISetting_fDecalLifetime_Display()
{
    INISettingCollection::Register(&DAT_1436d8638, 30.0f);
    FUN_142936bcc(DestroyINISetting_fDecalLifetime_Display);
}
}   // namespace f4m_1429adb10

// @f4 0x1429adb80
namespace f4m_1429adb80 {
struct Setting;

struct INIPrefSettingCollection
{
    virtual ~INIPrefSettingCollection();
    virtual void Register(Setting& setting);
};

extern INIPrefSettingCollection* DAT_145b5be58;
extern Setting DAT_1436d85f0;
extern __declspec(thread) int32_t DAT_146a8c9c0;

void FUN_14010a0a0();
void FUN_142b58b70();
int32_t FUN_142936bcc(void (*cleanup)());

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

int32_t FUN_1429adb80()
{
    AllocationContext context;
    context.Enter(0x63);
    FUN_14010a0a0();
    DAT_145b5be58->Register(DAT_1436d85f0);
    context.Leave();
    return FUN_142936bcc(FUN_142b58b70);
}
}   // namespace f4m_1429adb80

// @f4 0x1429adbe0
namespace f4m_1429adbe0 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INIPrefSettingCollection* DAT_145b5be58;   // the INIPrefSettingCollection singleton
extern Setting DAT_1436d85c0;   // INIPrefSetting "iMaxDecalsPerFrame:Display"
void FUN_14010a0a0();   // creates the INIPrefSettingCollection singleton on first use
void FUN_142b58bb0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "iMaxDecalsPerFrame:Display": registers it with the INIPrefSettingCollection.
// src: STRING "iMaxDecalsPerFrame:Display" (the key of the setting at DAT_1436d85c0)
void InitINIPrefSetting_iMaxDecalsPerFrame_Display()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    DAT_145b5be58->Add(&DAT_1436d85c0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b58bb0);
}
}   // namespace f4m_1429adbe0

// @f4 0x1429adc40
namespace f4m_1429adc40 {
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
extern Setting DAT_1436d8608;   // INISetting "uMaxSkinDecalPerActor:Decals"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b58bf0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uMaxSkinDecalPerActor:Decals": registers it with the INISettingCollection.
// src: STRING "uMaxSkinDecalPerActor:Decals" (the key of the setting at DAT_1436d8608)
void InitINISetting_uMaxSkinDecalPerActor_Decals()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436d8608);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b58bf0);
}
}   // namespace f4m_1429adc40

// @f4 0x1429adca0
namespace f4m_1429adca0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;
struct RegistryEntry;
extern RegistryEntry DAT_1436d8620;

struct Registry
{
    virtual void Clear() = 0;
    virtual void Register(RegistryEntry* entry) = 0;
};
extern Registry* DAT_145edb528;

void FUN_140024120();
void FUN_142b58c30();
int FUN_142936bcc(void (*cleanup)());

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

int FUN_1429adca0()
{
    AllocationContextScope context;
    context.Enter(0x63);
    FUN_140024120();
    DAT_145edb528->Register(&DAT_1436d8620);
    context.Leave();
    return FUN_142936bcc(FUN_142b58c30);
}
}   // namespace f4m_1429adca0

// @f4 0x1429add00
namespace f4m_1429add00 {
struct IniSetting;
struct IniSettingCollection
{
    virtual void Open();
    virtual void Insert(IniSetting* setting);
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern IniSetting DAT_1436d85d8;
extern IniSettingCollection* DAT_145b5be58;

void FUN_14010a0a0();
void FUN_142b58c70();
int FUN_142936bcc(void (*cleanup)());

struct AllocationContextScope
{
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

int FUN_1429add00()
{
    AllocationContextScope allocation;
    allocation.Enter(0x63);
    FUN_14010a0a0();
    DAT_145b5be58->Insert(&DAT_1436d85d8);
    allocation.Leave();
    return FUN_142936bcc(FUN_142b58c70);
}
}   // namespace f4m_1429add00

// @f4 0x1429add60
namespace f4m_1429add60 {
extern "C" {
void FUN_141ba6400(void* a, const char* name, void* c);
extern uint8_t DAT_1458d45f0;
extern uint8_t DAT_145a05dd8;
}

// src: string BSTempEffectScreenSpaceDecal; registers this Gamebryo type.
void RegisterType_BSTempEffectScreenSpaceDecal()
{
    FUN_141ba6400(&DAT_1458d45f0, "BSTempEffectScreenSpaceDecal", &DAT_145a05dd8);
}
}   // namespace f4m_1429add60

// @f4 0x1429add80
namespace f4m_1429add80 {
extern float DAT_1458d45d4;
extern float DAT_1458d45e8;

// Derives one global setting from another at startup.
void FUN_1429add80()
{
    DAT_1458d45e8 = DAT_1458d45d4 * 15.0f;
}
}   // namespace f4m_1429add80

// @f4 0x1429adda0
namespace f4m_1429adda0 {
extern float DAT_1436d85b8;
extern float DAT_1458d45d4;

void FUN_1429adda0()
{
    DAT_1458d45d4 = DAT_1436d85b8;
}
}   // namespace f4m_1429adda0

// @f4 0x1429addc0
namespace f4m_1429addc0 {
extern unsigned char DAT_1458d4600[];
extern unsigned char DAT_142b58cb0[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void FUN_142936bcc(void (*)());

void FUN_1429addc0()
{
    InitializeCriticalSection(&DAT_1458d4600);
    FUN_142936bcc((void (*)())&DAT_142b58cb0);
}
}   // namespace f4m_1429addc0

// @f4 0x1429addf0
namespace f4m_1429addf0 {
extern unsigned char DAT_1458d45d8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429addf0()
{
	FUN_1414a5bf0(DAT_1458d45d8, 0);
}
}   // namespace f4m_1429addf0

// @f4 0x1429ade00
namespace f4m_1429ade00 {
extern float DAT_1436d86c8;
extern float DAT_1458d45d0;

// Derives one global setting from another at startup.
void FUN_1429ade00()
{
    DAT_1458d45d0 = 1.0f / DAT_1436d86c8;
}
}   // namespace f4m_1429ade00

// @f4 0x1429ade20
namespace f4m_1429ade20 {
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

extern Setting DAT_1436d8708;
void DestroyINISetting_fDecalLOD0_Display();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fDecalLOD0:Display"
void InitINISetting_fDecalLOD0_Display()
{
    INISettingCollection::Register(&DAT_1436d8708, 800.0f);
    FUN_142936bcc(DestroyINISetting_fDecalLOD0_Display);
}
}   // namespace f4m_1429ade20

// @f4 0x1429ade90
namespace f4m_1429ade90 {
extern float DAT_1458d45e8;
extern float DAT_1458d45ec;

void FUN_1429ade90()
{
    DAT_1458d45ec = DAT_1458d45e8;
}
}   // namespace f4m_1429ade90

// @f4 0x1429adeb0
namespace f4m_1429adeb0 {
extern float DAT_1458d45d4;
extern float DAT_1458d45e0;

void FUN_1429adeb0()
{
    DAT_1458d45e0 = DAT_1458d45d4;
}
}   // namespace f4m_1429adeb0

// @f4 0x1429aded0
namespace f4m_1429aded0 {
extern float DAT_1458d45d4;
extern float DAT_1458d45e4;

void FUN_1429aded0()
{
    DAT_1458d45e4 = DAT_1458d45d4;
}
}   // namespace f4m_1429aded0
