// src/f4staging/f4blk_142a90000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include <string.h>
#include <stdlib.h>

// @f4 0x142a9b010
namespace f4m_142a9b010 {
extern float DAT_143788bb0;
extern float DAT_145a6bc00;
extern float DAT_145a6bc04;
extern float DAT_145a6bc08;

void FUN_142a9b010()
{
	DAT_145a6bc00 = DAT_143788bb0;
	DAT_145a6bc04 = DAT_143788bb0;
	DAT_145a6bc08 = DAT_143788bb0;
}
}   // namespace f4m_142a9b010

// @f4 0x142a9b040
namespace f4m_142a9b040 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a9b040()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a9b040

// @f4 0x142a9b090
namespace f4m_142a9b090 {
void DAT_142bd7540();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143788c40 is statically initialised with the BGSGameWarningsHandler::GameWarningsSink vtable)
// Registers the exit-time destructor of that BGSGameWarningsHandler::GameWarningsSink object.
int RegisterExitDestructor_BGSGameWarningsHandler_GameWarningsSink()
{
    return FUN_142936bcc(DAT_142bd7540);
}
}   // namespace f4m_142a9b090

// @f4 0x142a9b0a0
namespace f4m_142a9b0a0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd7550();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a9b0a0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd7550);
}
}   // namespace f4m_142a9b0a0

// @f4 0x142a9b0d0
namespace f4m_142a9b0d0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a9b0d0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a9b0d0

// @f4 0x142a9b0e0
namespace f4m_142a9b0e0 {
void FUN_142bd75b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9b0e0()
{
    FUN_142936bcc(FUN_142bd75b0);
}
}   // namespace f4m_142a9b0e0

// @f4 0x142a9b0f0
namespace f4m_142a9b0f0 {
void FUN_142bd75c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9b0f0()
{
    FUN_142936bcc(FUN_142bd75c0);
}
}   // namespace f4m_142a9b0f0

// @f4 0x142a9b100
namespace f4m_142a9b100 {
void FUN_142bd75d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9b100()
{
    FUN_142936bcc(FUN_142bd75d0);
}
}   // namespace f4m_142a9b100

// @f4 0x142a9b110
namespace f4m_142a9b110 {
void FUN_142bd75e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9b110()
{
    FUN_142936bcc(FUN_142bd75e0);
}
}   // namespace f4m_142a9b110

// @f4 0x142a9b120
namespace f4m_142a9b120 {
extern float DAT_145a6bc28;
extern float DAT_142c494e8;
extern float DAT_145a6bc34;

void FUN_142a9b120()
{
	DAT_145a6bc34 = DAT_142c494e8 * DAT_145a6bc28;
}
}   // namespace f4m_142a9b120

// @f4 0x142a9b140
namespace f4m_142a9b140 {
extern float DAT_143788d10;
extern float DAT_145a6bc28;

void FUN_142a9b140()
{
    DAT_145a6bc28 = DAT_143788d10;
}
}   // namespace f4m_142a9b140

// @f4 0x142a9b160
namespace f4m_142a9b160 {
extern unsigned char DAT_145a6bc20[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a9b160()
{
	FUN_1414a5bf0(DAT_145a6bc20, 0);
}
}   // namespace f4m_142a9b160

// @f4 0x142a9b170
namespace f4m_142a9b170 {
extern float DAT_143788d44;
extern float DAT_145a6bc3c;

float FUN_142a9b170()
{
    DAT_145a6bc3c = 1.0f / DAT_143788d44;
    return 1.0f / DAT_143788d44;
}
}   // namespace f4m_142a9b170

// @f4 0x142a9b190
namespace f4m_142a9b190 {
extern float DAT_145a6bc34;
extern float DAT_145a6bc38;

void FUN_142a9b190()
{
    DAT_145a6bc38 = DAT_145a6bc34;
}
}   // namespace f4m_142a9b190

// @f4 0x142a9b1b0
namespace f4m_142a9b1b0 {
extern float DAT_145a6bc34;
extern float DAT_145a6bc40;

void FUN_142a9b1b0()
{
    DAT_145a6bc40 = DAT_145a6bc34;
}
}   // namespace f4m_142a9b1b0

// @f4 0x142a9b1d0
namespace f4m_142a9b1d0 {
extern float DAT_145a6bc28;
extern float DAT_145a6bc2c;

void FUN_142a9b1d0()
{
    DAT_145a6bc2c = DAT_145a6bc28;
}
}   // namespace f4m_142a9b1d0

// @f4 0x142a9b1f0
namespace f4m_142a9b1f0 {
extern float DAT_145a6bc28;
extern float DAT_145a6bc30;

void FUN_142a9b1f0()
{
    DAT_145a6bc30 = DAT_145a6bc28;
}
}   // namespace f4m_142a9b1f0

// @f4 0x142a9b270
namespace f4m_142a9b270 {
extern float DAT_145a6bc3c;
extern float DAT_145a6bc60;
extern float DAT_145a6bc64;
extern float DAT_145a6bc68;

void FUN_142a9b270()
{
	DAT_145a6bc60 = DAT_145a6bc3c;
	DAT_145a6bc64 = DAT_145a6bc3c;
	DAT_145a6bc68 = DAT_145a6bc3c;
}
}   // namespace f4m_142a9b270

// @f4 0x142a9b2a0
namespace f4m_142a9b2a0 {
extern float DAT_143788d44;
extern float DAT_145a6bc50;
extern float DAT_145a6bc54;
extern float DAT_145a6bc58;

void FUN_142a9b2a0()
{
	DAT_145a6bc50 = DAT_143788d44;
	DAT_145a6bc54 = DAT_143788d44;
	DAT_145a6bc58 = DAT_143788d44;
}
}   // namespace f4m_142a9b2a0

// @f4 0x142a9b2d0
namespace f4m_142a9b2d0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd7630();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a9b2d0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd7630);
}
}   // namespace f4m_142a9b2d0

// @f4 0x142a9b300
namespace f4m_142a9b300 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a9b300()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a9b300

// @f4 0x142a9b310
namespace f4m_142a9b310 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a9b310()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a9b310

// @f4 0x142a9b360
namespace f4m_142a9b360 {
void FUN_142bd7690();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9b360()
{
    FUN_142936bcc(FUN_142bd7690);
}
}   // namespace f4m_142a9b360

// @f4 0x142a9b370
namespace f4m_142a9b370 {
void FUN_142bd76a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9b370()
{
    FUN_142936bcc(FUN_142bd76a0);
}
}   // namespace f4m_142a9b370

// @f4 0x142a9b380
namespace f4m_142a9b380 {
void FUN_142bd76b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9b380()
{
    FUN_142936bcc(FUN_142bd76b0);
}
}   // namespace f4m_142a9b380

// @f4 0x142a9b390
namespace f4m_142a9b390 {
void FUN_142bd76c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9b390()
{
    FUN_142936bcc(FUN_142bd76c0);
}
}   // namespace f4m_142a9b390

// @f4 0x142a9b3a0
namespace f4m_142a9b3a0 {
void FUN_142bd76d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9b3a0()
{
    FUN_142936bcc(FUN_142bd76d0);
}
}   // namespace f4m_142a9b3a0

// @f4 0x142a9b3b0
namespace f4m_142a9b3b0 {
void FUN_142bd76e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9b3b0()
{
    FUN_142936bcc(FUN_142bd76e0);
}
}   // namespace f4m_142a9b3b0

// @f4 0x142a9b3c0
namespace f4m_142a9b3c0 {
void FUN_142bd76f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9b3c0()
{
    FUN_142936bcc(FUN_142bd76f0);
}
}   // namespace f4m_142a9b3c0

// @f4 0x142a9b3d0
namespace f4m_142a9b3d0 {
void FUN_142bd7700();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9b3d0()
{
    FUN_142936bcc(FUN_142bd7700);
}
}   // namespace f4m_142a9b3d0

// @f4 0x142a9b3e0
namespace f4m_142a9b3e0 {
void FUN_142bd7710();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9b3e0()
{
    FUN_142936bcc(FUN_142bd7710);
}
}   // namespace f4m_142a9b3e0

// @f4 0x142a9b3f0
namespace f4m_142a9b3f0 {
void FUN_142bd7720();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9b3f0()
{
    FUN_142936bcc(FUN_142bd7720);
}
}   // namespace f4m_142a9b3f0

// @f4 0x142a9b400
namespace f4m_142a9b400 {
void FUN_142bd7730();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9b400()
{
    FUN_142936bcc(FUN_142bd7730);
}
}   // namespace f4m_142a9b400

// @f4 0x142a9b410
namespace f4m_142a9b410 {
void FUN_142bd7740();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9b410()
{
    FUN_142936bcc(FUN_142bd7740);
}
}   // namespace f4m_142a9b410

// @f4 0x142a9b420
namespace f4m_142a9b420 {
void FUN_142bd7750();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9b420()
{
    FUN_142936bcc(FUN_142bd7750);
}
}   // namespace f4m_142a9b420

// @f4 0x142a9b430
namespace f4m_142a9b430 {
void FUN_142bd7760();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9b430()
{
    FUN_142936bcc(FUN_142bd7760);
}
}   // namespace f4m_142a9b430

// @f4 0x142a9b440
namespace f4m_142a9b440 {
void FUN_142bd7770();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9b440()
{
    FUN_142936bcc(FUN_142bd7770);
}
}   // namespace f4m_142a9b440

// @f4 0x142a9b450
namespace f4m_142a9b450 {
extern unsigned char DAT_1458cd128[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd7780();

void FUN_142a9b450()
{
    FUN_141b41ca0(DAT_1458cd128);
    FUN_142936bcc(FUN_142bd7780);
}
}   // namespace f4m_142a9b450

// @f4 0x142a9b470
namespace f4m_142a9b470 {
extern unsigned char DAT_1458ceae0[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd7790();

void FUN_142a9b470()
{
    FUN_141b41ca0(DAT_1458ceae0);
    FUN_142936bcc(FUN_142bd7790);
}
}   // namespace f4m_142a9b470

// @f4 0x142a9b490
namespace f4m_142a9b490 {
extern unsigned char DAT_1458cd120[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd77a0();

void FUN_142a9b490()
{
    FUN_141b41ca0(DAT_1458cd120);
    FUN_142936bcc(FUN_142bd77a0);
}
}   // namespace f4m_142a9b490

// @f4 0x142a9b4b0
namespace f4m_142a9b4b0 {
extern unsigned char DAT_1458ceae8[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd77b0();

void FUN_142a9b4b0()
{
    FUN_141b41ca0(DAT_1458ceae8);
    FUN_142936bcc(FUN_142bd77b0);
}
}   // namespace f4m_142a9b4b0

// @f4 0x142a9b4d0
namespace f4m_142a9b4d0 {
extern unsigned char DAT_1458cd130[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd77c0();

void FUN_142a9b4d0()
{
    FUN_141b41ca0(DAT_1458cd130);
    FUN_142936bcc(FUN_142bd77c0);
}
}   // namespace f4m_142a9b4d0

// @f4 0x142a9b4f0
namespace f4m_142a9b4f0 {
extern unsigned char DAT_1458cd168[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd77d0();

void FUN_142a9b4f0()
{
    FUN_141b41ca0(DAT_1458cd168);
    FUN_142936bcc(FUN_142bd77d0);
}
}   // namespace f4m_142a9b4f0

// @f4 0x142a9b510
namespace f4m_142a9b510 {
extern unsigned char DAT_1458cd170[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd77e0();

void FUN_142a9b510()
{
    FUN_141b41ca0(DAT_1458cd170);
    FUN_142936bcc(FUN_142bd77e0);
}
}   // namespace f4m_142a9b510

// @f4 0x142a9b530
namespace f4m_142a9b530 {
extern unsigned char DAT_1458cd138[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd77f0();

void FUN_142a9b530()
{
    FUN_141b41ca0(DAT_1458cd138);
    FUN_142936bcc(FUN_142bd77f0);
}
}   // namespace f4m_142a9b530

// @f4 0x142a9b550
namespace f4m_142a9b550 {
extern unsigned char DAT_1458cd140[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd7800();

void FUN_142a9b550()
{
    FUN_141b41ca0(DAT_1458cd140);
    FUN_142936bcc(FUN_142bd7800);
}
}   // namespace f4m_142a9b550

// @f4 0x142a9b570
namespace f4m_142a9b570 {
extern unsigned char DAT_1458cd158[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd7810();

void FUN_142a9b570()
{
    FUN_141b41ca0(DAT_1458cd158);
    FUN_142936bcc(FUN_142bd7810);
}
}   // namespace f4m_142a9b570

// @f4 0x142a9b590
namespace f4m_142a9b590 {
extern unsigned char DAT_1458cd160[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd7820();

void FUN_142a9b590()
{
    FUN_141b41ca0(DAT_1458cd160);
    FUN_142936bcc(FUN_142bd7820);
}
}   // namespace f4m_142a9b590

// @f4 0x142a9b5b0
namespace f4m_142a9b5b0 {
extern unsigned char DAT_1458cd148[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd7830();

void FUN_142a9b5b0()
{
    FUN_141b41ca0(DAT_1458cd148);
    FUN_142936bcc(FUN_142bd7830);
}
}   // namespace f4m_142a9b5b0

// @f4 0x142a9b5d0
namespace f4m_142a9b5d0 {
extern unsigned char DAT_1458cd150[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd7840();

void FUN_142a9b5d0()
{
    FUN_141b41ca0(DAT_1458cd150);
    FUN_142936bcc(FUN_142bd7840);
}
}   // namespace f4m_142a9b5d0

// @f4 0x142a9b5f0
namespace f4m_142a9b5f0 {
extern float DAT_145a6bcf0;
extern float DAT_142c494e8;
extern float DAT_145a6bcfc;

void FUN_142a9b5f0()
{
	DAT_145a6bcfc = DAT_142c494e8 * DAT_145a6bcf0;
}
}   // namespace f4m_142a9b5f0

// @f4 0x142a9b610
namespace f4m_142a9b610 {
extern float DAT_14378920c;
extern float DAT_145a6bcf0;

void FUN_142a9b610()
{
    DAT_145a6bcf0 = DAT_14378920c;
}
}   // namespace f4m_142a9b610

// @f4 0x142a9b630
namespace f4m_142a9b630 {
extern unsigned char DAT_145a6bce8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a9b630()
{
	FUN_1414a5bf0(DAT_145a6bce8, 0);
}
}   // namespace f4m_142a9b630

// @f4 0x142a9b640
namespace f4m_142a9b640 {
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
extern Setting DAT_143789250;   // INISetting "bMultiThreadMovement:General"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bd7850();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bMultiThreadMovement:General": registers it with the INISettingCollection.
// src: STRING "bMultiThreadMovement:General" (the key of the setting at DAT_143789250)
void InitINISetting_bMultiThreadMovement_General()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143789250);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bd7850);
}
}   // namespace f4m_142a9b640

// @f4 0x142a9b6a0
namespace f4m_142a9b6a0 {
extern float DAT_143789214;
extern float DAT_145a6bce4;

float FUN_142a9b6a0()
{
    DAT_145a6bce4 = 1.0f / DAT_143789214;
    return 1.0f / DAT_143789214;
}
}   // namespace f4m_142a9b6a0

// @f4 0x142a9b6c0
namespace f4m_142a9b6c0 {
extern float DAT_145a6bcfc;
extern float DAT_145a6bd00;

void FUN_142a9b6c0()
{
    DAT_145a6bd00 = DAT_145a6bcfc;
}
}   // namespace f4m_142a9b6c0

// @f4 0x142a9b6e0
namespace f4m_142a9b6e0 {
extern float DAT_145a6bcf0;
extern float DAT_145a6bcf4;

void FUN_142a9b6e0()
{
    DAT_145a6bcf4 = DAT_145a6bcf0;
}
}   // namespace f4m_142a9b6e0

// @f4 0x142a9b700
namespace f4m_142a9b700 {
extern float DAT_145a6bcf0;
extern float DAT_145a6bcf8;

void FUN_142a9b700()
{
    DAT_145a6bcf8 = DAT_145a6bcf0;
}
}   // namespace f4m_142a9b700

// @f4 0x142a9b720
namespace f4m_142a9b720 {
extern unsigned char DAT_145a6bd40[];
extern unsigned char DAT_145a6bd50[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd7890();

void FUN_142a9b720()
{
    FUN_141b10fd0(DAT_145a6bd40);
    FUN_141b10d00(DAT_145a6bd50);
    FUN_142936bcc(FUN_142bd7890);
}
}   // namespace f4m_142a9b720

// @f4 0x142a9b750
namespace f4m_142a9b750 {
void FUN_142bd78f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9b750()
{
    FUN_142936bcc(FUN_142bd78f0);
}
}   // namespace f4m_142a9b750

// @f4 0x142a9b760
namespace f4m_142a9b760 {
void FUN_142bd7950();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9b760()
{
    FUN_142936bcc(FUN_142bd7950);
}
}   // namespace f4m_142a9b760

// @f4 0x142a9b770
namespace f4m_142a9b770 {
class BSFixedString;

extern BSFixedString DAT_145a6bd28;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd79b0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a9b770()
{
    FUN_141b41d40(&DAT_145a6bd28, "ScriptObject");
    FUN_142936bcc(FUN_142bd79b0);
}
}   // namespace f4m_142a9b770

// @f4 0x142a9b7a0
namespace f4m_142a9b7a0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145a6bd08[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bd79c0();

void FUN_142a9b7a0()
{
    FUN_141b41d40(DAT_145a6bd08, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bd79c0);
}
}   // namespace f4m_142a9b7a0

// @f4 0x142a9b7d0
namespace f4m_142a9b7d0 {
class BSFixedString;

extern BSFixedString DAT_145a6bd20;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd79d0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a9b7d0()
{
    FUN_141b41d40(&DAT_145a6bd20, "self");
    FUN_142936bcc(FUN_142bd79d0);
}
}   // namespace f4m_142a9b7d0

// @f4 0x142a9b800
namespace f4m_142a9b800 {
class BSFixedString;

extern BSFixedString DAT_145a6bd18;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd79e0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a9b800()
{
    FUN_141b41d40(&DAT_145a6bd18, "::State");
    FUN_142936bcc(FUN_142bd79e0);
}
}   // namespace f4m_142a9b800

// @f4 0x142a9b830
namespace f4m_142a9b830 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145a6bd10[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bd79f0();

void FUN_142a9b830()
{
    FUN_141b41d40(DAT_145a6bd10, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bd79f0);
}
}   // namespace f4m_142a9b830

// @f4 0x142a9b860
namespace f4m_142a9b860 {
extern float DAT_145a6bce4;
extern float DAT_145a6bd70;
extern float DAT_145a6bd74;
extern float DAT_145a6bd78;

void FUN_142a9b860()
{
	DAT_145a6bd70 = DAT_145a6bce4;
	DAT_145a6bd74 = DAT_145a6bce4;
	DAT_145a6bd78 = DAT_145a6bce4;
}
}   // namespace f4m_142a9b860

// @f4 0x142a9b890
namespace f4m_142a9b890 {
struct Point142a9b890 {
    float x, y, z;
};

extern Point142a9b890 DAT_145a6bd60;
// 69.99125
extern const float DAT_143789214;

// Static initializer: set every component of the global point at DAT_145a6bd60 to DAT_143789214 (69.99125).
void FUN_142a9b890()
{
    const float value = DAT_143789214;
    DAT_145a6bd60.x = value;
    DAT_145a6bd60.y = value;
    DAT_145a6bd60.z = value;
}
}   // namespace f4m_142a9b890

// @f4 0x142a9b8c0
namespace f4m_142a9b8c0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd7a00();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a9b8c0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd7a00);
}
}   // namespace f4m_142a9b8c0

// @f4 0x142a9b8f0
namespace f4m_142a9b8f0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a9b8f0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a9b8f0

// @f4 0x142a9b900
namespace f4m_142a9b900 {
void FUN_142bd7a60();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9b900()
{
    FUN_142936bcc(FUN_142bd7a60);
}
}   // namespace f4m_142a9b900

// @f4 0x142a9b910
namespace f4m_142a9b910 {
void FUN_142bd7a70();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9b910()
{
    FUN_142936bcc(FUN_142bd7a70);
}
}   // namespace f4m_142a9b910

// @f4 0x142a9b920
namespace f4m_142a9b920 {
void FUN_142bd7a80();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9b920()
{
    FUN_142936bcc(FUN_142bd7a80);
}
}   // namespace f4m_142a9b920

// @f4 0x142a9b930
namespace f4m_142a9b930 {
void FUN_142bd7a90();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9b930()
{
    FUN_142936bcc(FUN_142bd7a90);
}
}   // namespace f4m_142a9b930

// @f4 0x142a9b940
namespace f4m_142a9b940 {
void FUN_142bd7aa0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9b940()
{
    FUN_142936bcc(FUN_142bd7aa0);
}
}   // namespace f4m_142a9b940

// @f4 0x142a9b950
namespace f4m_142a9b950 {
void FUN_142bd7ab0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9b950()
{
    FUN_142936bcc(FUN_142bd7ab0);
}
}   // namespace f4m_142a9b950

// @f4 0x142a9b960
namespace f4m_142a9b960 {
extern float DAT_145a6be48;
extern float DAT_142c494e8;
extern float DAT_145a6be54;

void FUN_142a9b960()
{
	DAT_145a6be54 = DAT_142c494e8 * DAT_145a6be48;
}
}   // namespace f4m_142a9b960

// @f4 0x142a9b980
namespace f4m_142a9b980 {
extern float DAT_1437894f0;
extern float DAT_145a6be48;

void FUN_142a9b980()
{
    DAT_145a6be48 = DAT_1437894f0;
}
}   // namespace f4m_142a9b980

// @f4 0x142a9b9a0
namespace f4m_142a9b9a0 {
void FUN_142bd7ac0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9b9a0()
{
    FUN_142936bcc(FUN_142bd7ac0);
}
}   // namespace f4m_142a9b9a0

// @f4 0x142a9b9b0
namespace f4m_142a9b9b0 {
extern unsigned char DAT_145a6be40[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a9b9b0()
{
	FUN_1414a5bf0(DAT_145a6be40, 0);
}
}   // namespace f4m_142a9b9b0

// @f4 0x142a9b9c0
namespace f4m_142a9b9c0 {
extern void *volatile DAT_145a731d0;
extern volatile uint32_t DAT_145a731d4;
extern char DAT_145a731d8;
extern char DAT_145a731e8;
extern char DAT_145a731f0;
extern char DAT_145a73200;
extern char DAT_145a73208;
extern char DAT_145a73218;
extern bool DAT_145a73220;
extern char DAT_142bd7ad0;

void FUN_141b10fd0(void *object);
void FUN_141b10d00(void *object);
void FUN_142936bcc(void *object);

// src: reasoned name: initializes a group of global engine objects.
void InitializeGlobalObjects() {
  DAT_145a731d4 = 0;
  (void)DAT_145a731d0;
  FUN_141b10fd0(&DAT_145a731d8);
  FUN_141b10d00(&DAT_145a731e8);
  FUN_141b10fd0(&DAT_145a731f0);
  FUN_141b10d00(&DAT_145a73200);
  FUN_141b10fd0(&DAT_145a73208);
  FUN_141b10d00(&DAT_145a73218);
  DAT_145a73220 = false;
  FUN_142936bcc(&DAT_142bd7ad0);
}
}   // namespace f4m_142a9b9c0

// @f4 0x142a9ba40
namespace f4m_142a9ba40 {
extern void *volatile DAT_145a73290;
extern volatile uint32_t DAT_145a73294;
extern char DAT_145a73298;
extern char DAT_145a732a8;
extern char DAT_145a732b0;
extern char DAT_145a732c0;
extern char DAT_145a732c8;
extern char DAT_145a732d8;
extern bool DAT_145a732e0;
extern char DAT_142bd7ae0;

void FUN_141b10fd0(void *object);
void FUN_141b10d00(void *object);
void FUN_142936bcc(void *object);

// src: reasoned name: initializes a group of global engine objects.
void FUN_142a9ba40() {
  DAT_145a73294 = 0;
  (void)DAT_145a73290;
  FUN_141b10fd0(&DAT_145a73298);
  FUN_141b10d00(&DAT_145a732a8);
  FUN_141b10fd0(&DAT_145a732b0);
  FUN_141b10d00(&DAT_145a732c0);
  FUN_141b10fd0(&DAT_145a732c8);
  FUN_141b10d00(&DAT_145a732d8);
  DAT_145a732e0 = false;
  FUN_142936bcc(&DAT_142bd7ae0);
}
}   // namespace f4m_142a9ba40

// @f4 0x142a9bac0
namespace f4m_142a9bac0 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

struct ArrayPair_142a9bac0
{
    BSTArrayHeapAllocator_FUN_141b10fd0 allocator;
    BSTArrayBase_FUN_141b10d00 base;
};

struct Container_142a9bac0
{
    union {
        volatile uint64_t word;
        BSSpinLock lock;        // 0x00
    };
    ArrayPair_142a9bac0 a;      // 0x08
    ArrayPair_142a9bac0 b;      // 0x20
    ArrayPair_142a9bac0 c;      // 0x38
    bool flag;                  // 0x50
};

extern Container_142a9bac0 DAT_145a73230;
void FUN_142bd7af0();
int FUN_142936bcc(void (*function)());

void FUN_142a9bac0()
{
    Container_142a9bac0* p = &DAT_145a73230;
    p->lock.lockCount = 0;
    (void)p->word;
    new (&p->a) ArrayPair_142a9bac0();
    new (&p->b) ArrayPair_142a9bac0();
    new (&p->c) ArrayPair_142a9bac0();
    p->flag = false;
    FUN_142936bcc(FUN_142bd7af0);
}
}   // namespace f4m_142a9bac0

// @f4 0x142a9bb40
namespace f4m_142a9bb40 {
void FUN_142bd7b00();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9bb40()
{
    FUN_142936bcc(FUN_142bd7b00);
}
}   // namespace f4m_142a9bb40

// @f4 0x142a9bb50
namespace f4m_142a9bb50 {
extern unsigned char DAT_145a6d678[];
void FUN_141b10910(void*);

void FUN_142a9bb50()
{
    FUN_141b10910(DAT_145a6d678);
}
}   // namespace f4m_142a9bb50

// @f4 0x142a9bb60
namespace f4m_142a9bb60 {
extern unsigned char DAT_145a6d680[];
void FUN_140ccdfb0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd7b10();

void FUN_142a9bb60()
{
    FUN_140ccdfb0(DAT_145a6d680);
    FUN_142936bcc(FUN_142bd7b10);
}
}   // namespace f4m_142a9bb60

// @f4 0x142a9bb80
namespace f4m_142a9bb80 {
// src: PC_PDB_2019 0x142a9bb80
// `anonymous namespace'::`dynamic initializer for 'ReceiverDataCache'' (RadioManager.cpp)

extern const unsigned int DAT_1437896e8;   // deadbeef
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;   // the player's reference handle
extern "C" int atexit(void (*)(void));
extern void FUN_142bd7b20();   // `dynamic atexit destructor for 'ReceiverDataCache''

namespace
{
    // A handle that is copy-constructed from another handle
    struct RefHandle
    {
        unsigned int iBits;

        RefHandle(unsigned int a_bits) : iBits(a_bits) {}
        RefHandle(const RefHandle& a_other) : iBits(a_other.iBits) {}
        RefHandle& operator=(const RefHandle& a_other)
        {
            iBits = a_other.iBits;
            return *this;
        }
    };

    // The table of sound handles that belong to an object (layout only)
    struct HandleTable
    {
        unsigned int field000;               // 0x08
        unsigned int uiSize;                 // 0x0c
        unsigned int uiPadPow2;              // 0x10
        unsigned int uiGarbageLength;        // 0x14
        const unsigned int* pDeadBeef;       // 0x18 (points at DAT_1437896e8, "deadbeef")
        unsigned char unused020[0x8];
        void** ppEntries;                    // 0x28
    };

    // A radio receiver of the radio system
    struct ReceiverData
    {
        RefHandle handle;                    // 0x00
        unsigned int unused004;
        HandleTable table;                   // 0x08
        int unk030;                          // 0x30 (-1)
        unsigned short unk034;               // 0x34
        RefHandle playerHandle;              // 0x38
        void* unk040;                        // 0x40
        void* unk048;                        // 0x48
        float unk050;                        // 0x50 (1.0)
        float unk054;                        // 0x54 (1.0)
        float unk058;                        // 0x58 (1.0)
        bool unk05c;                         // 0x5c
        unsigned char unused05d[0x3];
    };

    // Fixed pool of radio objects
    template <class T, unsigned int N>
    class StaticObjectCache
    {
    public:
        ~StaticObjectCache()
        {
        }

        T m_entries[N];
        unsigned char m_byInUse[N / 8];      // one bit per entry
        unsigned int m_uiOverflowCount;      // entries allocated beyond the pool
    };
}

extern StaticObjectCache<ReceiverData, 64> DAT_145a716b0;

// Q14: compiler-generated initialization written by hand
void FUN_142a9bb80()
{
    ReceiverData* pData = DAT_145a716b0.m_entries;
    for (int iIndex = 0x3f; iIndex-- >= 0; )
    {
        pData->table.uiSize = 0;
        pData->table.uiPadPow2 = 0;
        pData->table.uiGarbageLength = 0;
        pData->table.pDeadBeef = &DAT_1437896e8;
        pData->table.ppEntries = nullptr;
        pData->unk030 = -1;
        pData->unk034 = 0;
        pData->playerHandle = RefHandle(DAT_1438cce04.iBits);
        pData->unk040 = nullptr;
        pData->unk048 = nullptr;
        pData->unk050 = 1.0f;
        pData->unk054 = 1.0f;
        pData->unk058 = 1.0f;
        pData->unk05c = false;
        ++pData;
    }
    memset(DAT_145a716b0.m_byInUse, 0, sizeof(DAT_145a716b0.m_byInUse));
    DAT_145a716b0.m_uiOverflowCount = 0;
    atexit(&FUN_142bd7b20);
}
}   // namespace f4m_142a9bb80

// @f4 0x142a9bc10
namespace f4m_142a9bc10 {
void FUN_142bd7b70();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9bc10()
{
    FUN_142936bcc(FUN_142bd7b70);
}
}   // namespace f4m_142a9bc10

// @f4 0x142a9bc20
namespace f4m_142a9bc20 {
struct RepeaterDataCacheEntry {
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    const char* field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
};

extern RepeaterDataCacheEntry DAT_145a72ec8[16];
extern const char DAT_143784f0c[];
struct RepeaterFlags {
    uint8_t first;
    uint8_t second;
};
extern RepeaterFlags DAT_145a731c0;
extern uint32_t DAT_145a731c4;
extern void FUN_142bd7b80();

// src: PC_PDB_2019 0x142a9bc20
int InitializeRepeaterDataCache()
{
    RepeaterDataCacheEntry* entry = DAT_145a72ec8;
    int count = 15;
    do {
        --count;
        entry->field04 = 0;
        entry->field08 = 0;
        entry->field0c = 0;
        entry->field10 = DAT_143784f0c;
        entry->field20 = 0;
        ++entry;
    } while (count >= 0);
    DAT_145a731c4 = 0;
    DAT_145a731c0 = RepeaterFlags();
    return atexit(FUN_142bd7b80);
}
}   // namespace f4m_142a9bc20

// @f4 0x142a9bc80
namespace f4m_142a9bc80 {
void FUN_142bd7bc0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9bc80()
{
    FUN_142936bcc(FUN_142bd7bc0);
}
}   // namespace f4m_142a9bc80

// @f4 0x142a9bc90
namespace f4m_142a9bc90 {
// src: PC_PDB_2019 0x142a9bc90
// `anonymous namespace'::`dynamic initializer for 'SceneChannelCache'' (RadioManager.cpp)

extern const unsigned int DAT_1437896e0;   // deadbeef
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;   // the player's reference handle
extern "C" int atexit(void (*)(void));
extern void FUN_142bd7bd0();   // `dynamic atexit destructor for 'SceneChannelCache''

namespace
{
    // A handle that is copy-constructed from another handle
    struct RefHandle
    {
        unsigned int iBits;

        RefHandle(unsigned int a_bits) : iBits(a_bits) {}
        RefHandle(const RefHandle& a_other) : iBits(a_other.iBits) {}
        RefHandle& operator=(const RefHandle& a_other)
        {
            iBits = a_other.iBits;
            return *this;
        }
    };

    // The table of sound handles that belong to a channel (layout only)
    struct HandleTable
    {
        unsigned int field000;               // 0x08
        unsigned int uiSize;                 // 0x0c
        unsigned int uiPadPow2;              // 0x10
        unsigned int uiGarbageLength;        // 0x14
        const unsigned int* pDeadBeef;       // 0x18 (points at DAT_1437896e0, "deadbeef")
        unsigned char unused020[0x8];
        void** ppEntries;                    // 0x28
    };

    // A scene channel of the radio system
    struct SceneChannel
    {
        RefHandle handle;                    // 0x00
        unsigned int unused004;
        HandleTable table;                   // 0x08
        RefHandle playerHandle;              // 0x30
        int iLastIndex;                      // 0x34
        unsigned int uiState;                // 0x38
        bool bActive;                        // 0x3c
        unsigned char unused03d[0x3];
    };

    // Fixed pool of radio objects
    template <class T, unsigned int N>
    class StaticObjectCache
    {
    public:
        ~StaticObjectCache()
        {
        }

        T m_entries[N];
        unsigned __int64 m_uiInUseMask;
    };
}

extern StaticObjectCache<SceneChannel, 32> DAT_145a6ce70;

// Q14: compiler-generated initialization written by hand
void FUN_142a9bc90()
{
    SceneChannel* pChannel = DAT_145a6ce70.m_entries;
    for (int iIndex = 0x1f; iIndex-- >= 0; )
    {
        pChannel->table.uiSize = 0;
        pChannel->table.uiPadPow2 = 0;
        pChannel->table.uiGarbageLength = 0;
        pChannel->table.pDeadBeef = &DAT_1437896e0;
        pChannel->table.ppEntries = nullptr;
        pChannel->playerHandle = RefHandle(DAT_1438cce04.iBits);
        pChannel->iLastIndex = -1;
        pChannel->uiState = 0;
        pChannel->bActive = false;
        ++pChannel;
    }
    DAT_145a6ce70.m_uiInUseMask = 0;
    atexit(&FUN_142bd7bd0);
}
}   // namespace f4m_142a9bc90

// @f4 0x142a9bcf0
namespace f4m_142a9bcf0 {
void DAT_142bd7be0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1437896d8 is statically initialised with the `anonymous namespace'::InitialLoadListener vtable)
// Registers the exit-time destructor of that `anonymous namespace'::InitialLoadListener object.
int RegisterExitDestructor_InitialLoadListener()
{
    return FUN_142936bcc(DAT_142bd7be0);
}
}   // namespace f4m_142a9bcf0

// @f4 0x142a9bd00
namespace f4m_142a9bd00 {
void DAT_142bd7bf0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1437896c8 is statically initialised with the `anonymous namespace'::LoadGameListener vtable)
// Registers the exit-time destructor of that `anonymous namespace'::LoadGameListener object.
int RegisterExitDestructor_LoadGameListener()
{
    return FUN_142936bcc(DAT_142bd7bf0);
}
}   // namespace f4m_142a9bd00

// @f4 0x142a9bd10
namespace f4m_142a9bd10 {
void DAT_142bd7c00();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1437896c0 is statically initialised with the `anonymous namespace'::PlayerCellListener vtable)
// Registers the exit-time destructor of that `anonymous namespace'::PlayerCellListener object.
int RegisterExitDestructor_PlayerCellListener()
{
    return FUN_142936bcc(DAT_142bd7c00);
}
}   // namespace f4m_142a9bd10

// @f4 0x142a9bd20
namespace f4m_142a9bd20 {
void DAT_142bd7c10();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1437896d0 is statically initialised with the `anonymous namespace'::WorkshopListener vtable)
// Registers the exit-time destructor of that `anonymous namespace'::WorkshopListener object.
int RegisterExitDestructor_WorkshopListener()
{
    return FUN_142936bcc(DAT_142bd7c10);
}
}   // namespace f4m_142a9bd20

// @f4 0x142a9bd30
namespace f4m_142a9bd30 {
// src: PC_PDB_2019 0x142a9bd30
// `anonymous namespace'::`dynamic initializer for 'TransmitterDataCache'' (RadioManager.cpp)

extern const unsigned int DAT_1437896e4;   // deadbeef
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;   // the player's reference handle
extern "C" int atexit(void (*)(void));
extern void FUN_142bd7c20();   // `dynamic atexit destructor for 'TransmitterDataCache''

namespace
{
    // A handle that is copy-constructed from another handle
    struct RefHandle
    {
        unsigned int iBits;

        RefHandle(unsigned int a_bits) : iBits(a_bits) {}
        RefHandle(const RefHandle& a_other) : iBits(a_other.iBits) {}
        RefHandle& operator=(const RefHandle& a_other)
        {
            iBits = a_other.iBits;
            return *this;
        }
    };

    // The table of sound handles that belong to an object (layout only)
    struct HandleTable
    {
        unsigned int field000;               // 0x08
        unsigned int uiSize;                 // 0x0c
        unsigned int uiPadPow2;              // 0x10
        unsigned int uiGarbageLength;        // 0x14
        const unsigned int* pDeadBeef;       // 0x18 (points at DAT_1437896e4, "deadbeef")
        unsigned char unused020[0x8];
        void** ppEntries;                    // 0x28
    };

    // A radio transmitter of the radio system
    struct TransmitterData
    {
        RefHandle handle;                    // 0x00
        unsigned int unused004;
        HandleTable table;                   // 0x08
        RefHandle transmitterHandle;         // 0x30
        RefHandle listenerHandle;            // 0x34
        unsigned int uiFlags;                // 0x38
        unsigned short usFlags;              // 0x3c
        bool bActive;                        // 0x3e
        unsigned char unused03f;
    };

    // Fixed pool of radio objects
    template <class T, unsigned int N>
    class StaticObjectCache
    {
    public:
        ~StaticObjectCache()
        {
        }

        T m_entries[N];
        unsigned char m_byInUse[N / 8];      // one bit per entry
        unsigned int m_uiOverflowCount;      // entries allocated beyond the pool
    };
}

extern StaticObjectCache<TransmitterData, 64> DAT_145a6be60;

// Q14: compiler-generated initialization written by hand
void FUN_142a9bd30()
{
    TransmitterData* pData = DAT_145a6be60.m_entries;
    for (int iIndex = 0x3f; iIndex-- >= 0; )
    {
        pData->table.uiSize = 0;
        pData->table.uiPadPow2 = 0;
        pData->table.uiGarbageLength = 0;
        pData->table.pDeadBeef = &DAT_1437896e4;
        pData->table.ppEntries = nullptr;
        pData->transmitterHandle = RefHandle(DAT_1438cce04.iBits);
        pData->listenerHandle = RefHandle(DAT_1438cce04.iBits);
        pData->uiFlags = 0;
        pData->usFlags = 0;
        pData->bActive = false;
        ++pData;
    }
    memset(DAT_145a6be60.m_byInUse, 0, sizeof(DAT_145a6be60.m_byInUse));
    DAT_145a6be60.m_uiOverflowCount = 0;
    atexit(&FUN_142bd7c20);
}
}   // namespace f4m_142a9bd30

// @f4 0x142a9bda0
namespace f4m_142a9bda0 {
void FUN_142bd7c60();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9bda0()
{
    FUN_142936bcc(FUN_142bd7c60);
}
}   // namespace f4m_142a9bda0

// @f4 0x142a9bdb0
namespace f4m_142a9bdb0 {
extern float DAT_143789524;
extern float DAT_145a6be5c;

float FUN_142a9bdb0()
{
    DAT_145a6be5c = 1.0f / DAT_143789524;
    return 1.0f / DAT_143789524;
}
}   // namespace f4m_142a9bdb0

// @f4 0x142a9bdd0
namespace f4m_142a9bdd0 {
extern float DAT_145a6be54;
extern float DAT_145a6be58;

void FUN_142a9bdd0()
{
    DAT_145a6be58 = DAT_145a6be54;
}
}   // namespace f4m_142a9bdd0
