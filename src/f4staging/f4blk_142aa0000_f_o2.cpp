// src/f4staging/f4blk_142aa0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142aaf100
namespace f4m_142aaf100 {
extern float DAT_1437992b4;
extern float DAT_145ad3a54;

float FUN_142aaf100()
{
    DAT_145ad3a54 = 1.0f / DAT_1437992b4;
    return 1.0f / DAT_1437992b4;
}
}   // namespace f4m_142aaf100

// @f4 0x142aaf120
namespace f4m_142aaf120 {
extern float DAT_145ad3a4c;
extern float DAT_145ad3a50;

void FUN_142aaf120()
{
    DAT_145ad3a50 = DAT_145ad3a4c;
}
}   // namespace f4m_142aaf120

// @f4 0x142aaf140
namespace f4m_142aaf140 {
extern float DAT_145ad3a40;
extern float DAT_145ad3a44;

void FUN_142aaf140()
{
    DAT_145ad3a44 = DAT_145ad3a40;
}
}   // namespace f4m_142aaf140

// @f4 0x142aaf160
namespace f4m_142aaf160 {
extern float DAT_145ad3a40;
extern float DAT_145ad3a48;

void FUN_142aaf160()
{
    DAT_145ad3a48 = DAT_145ad3a40;
}
}   // namespace f4m_142aaf160

// @f4 0x142aaf2d0
namespace f4m_142aaf2d0 {
extern float DAT_145ad3a54;
extern float DAT_145ad3a80;
extern float DAT_145ad3a84;
extern float DAT_145ad3a88;

void FUN_142aaf2d0()
{
	DAT_145ad3a80 = DAT_145ad3a54;
	DAT_145ad3a84 = DAT_145ad3a54;
	DAT_145ad3a88 = DAT_145ad3a54;
}
}   // namespace f4m_142aaf2d0

// @f4 0x142aaf300
namespace f4m_142aaf300 {
extern float DAT_1437992b4;
extern float DAT_145ad3a70;
extern float DAT_145ad3a74;
extern float DAT_145ad3a78;

void FUN_142aaf300()
{
	DAT_145ad3a70 = DAT_1437992b4;
	DAT_145ad3a74 = DAT_1437992b4;
	DAT_145ad3a78 = DAT_1437992b4;
}
}   // namespace f4m_142aaf300

// @f4 0x142aaf330
namespace f4m_142aaf330 {
extern unsigned char DAT_1438cd038[];
void FUN_142be53c0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aaf330() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be53c0);
}
}   // namespace f4m_142aaf330

// @f4 0x142aaf360
namespace f4m_142aaf360 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aaf360()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aaf360

// @f4 0x142aaf370
namespace f4m_142aaf370 {
void FUN_142936bcc(void (*)());
void FUN_142be5420();

void FUN_142aaf370()
{
    FUN_142936bcc(FUN_142be5420);
}
}   // namespace f4m_142aaf370

// @f4 0x142aaf380
namespace f4m_142aaf380 {
void FUN_142936bcc(void (*)());
void FUN_142be5430();

void FUN_142aaf380()
{
    FUN_142936bcc(FUN_142be5430);
}
}   // namespace f4m_142aaf380

// @f4 0x142aaf390
namespace f4m_142aaf390 {
void FUN_142936bcc(void (*)());
void FUN_142be5440();

void FUN_142aaf390()
{
    FUN_142936bcc(FUN_142be5440);
}
}   // namespace f4m_142aaf390

// @f4 0x142aaf3a0
namespace f4m_142aaf3a0 {
extern float DAT_145ad3aa8;
extern float DAT_142c494e8;
extern float DAT_145ad3ab4;

void FUN_142aaf3a0()
{
	DAT_145ad3ab4 = DAT_142c494e8 * DAT_145ad3aa8;
}
}   // namespace f4m_142aaf3a0

// @f4 0x142aaf3c0
namespace f4m_142aaf3c0 {
extern float DAT_1437995a8;
extern float DAT_145ad3aa8;

void FUN_142aaf3c0()
{
    DAT_145ad3aa8 = DAT_1437995a8;
}
}   // namespace f4m_142aaf3c0

// @f4 0x142aaf3e0
namespace f4m_142aaf3e0 {
extern unsigned char DAT_145ad3aa0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aaf3e0()
{
	FUN_1414a5bf0(DAT_145ad3aa0, 0);
}
}   // namespace f4m_142aaf3e0

// @f4 0x142aaf510
namespace f4m_142aaf510 {
extern float DAT_1437995dc;
extern float DAT_145ad3abc;

float FUN_142aaf510()
{
    DAT_145ad3abc = 1.0f / DAT_1437995dc;
    return 1.0f / DAT_1437995dc;
}
}   // namespace f4m_142aaf510

// @f4 0x142aaf530
namespace f4m_142aaf530 {
extern float DAT_145ad3ab4;
extern float DAT_145ad3ab8;

void FUN_142aaf530()
{
    DAT_145ad3ab8 = DAT_145ad3ab4;
}
}   // namespace f4m_142aaf530

// @f4 0x142aaf5c0
namespace f4m_142aaf5c0 {
extern float DAT_145ad3aa8;
extern float DAT_145ad3aac;

void FUN_142aaf5c0()
{
    DAT_145ad3aac = DAT_145ad3aa8;
}
}   // namespace f4m_142aaf5c0

// @f4 0x142aaf5e0
namespace f4m_142aaf5e0 {
extern float DAT_145ad3aa8;
extern float DAT_145ad3ab0;

void FUN_142aaf5e0()
{
    DAT_145ad3ab0 = DAT_145ad3aa8;
}
}   // namespace f4m_142aaf5e0

// @f4 0x142aaf600
namespace f4m_142aaf600 {
extern float DAT_145ad3abc;
extern float DAT_145ad3ae0;
extern float DAT_145ad3ae4;
extern float DAT_145ad3ae8;

void FUN_142aaf600()
{
	DAT_145ad3ae0 = DAT_145ad3abc;
	DAT_145ad3ae4 = DAT_145ad3abc;
	DAT_145ad3ae8 = DAT_145ad3abc;
}
}   // namespace f4m_142aaf600

// @f4 0x142aaf630
namespace f4m_142aaf630 {
extern float DAT_1437995dc;
extern float DAT_145ad3ad0;
extern float DAT_145ad3ad4;
extern float DAT_145ad3ad8;

void FUN_142aaf630()
{
	DAT_145ad3ad0 = DAT_1437995dc;
	DAT_145ad3ad4 = DAT_1437995dc;
	DAT_145ad3ad8 = DAT_1437995dc;
}
}   // namespace f4m_142aaf630

// @f4 0x142aaf660
namespace f4m_142aaf660 {
extern unsigned char DAT_145ad3b00[];
extern uint32_t DAT_145ad3b08;
extern uint32_t DAT_145ad3b0c;

void FUN_140f3b520(void*, uint32_t);
uint32_t FUN_141b10470(void*, const char*, int, int);
void FUN_142936bcc(void (*)());
void FUN_142be54b0();

void FUN_142aaf660()
{
    if ((DAT_145ad3b0c & 1) == 0) {
        DAT_145ad3b0c |= 1;
        DAT_145ad3b08 = FUN_141b10470(&DAT_145ad3b08, "MovementMessageActorCollision", 0, 0);
    }
    FUN_140f3b520(DAT_145ad3b00, DAT_145ad3b08);
    FUN_142936bcc(FUN_142be54b0);
}
}   // namespace f4m_142aaf660

// @f4 0x142aaf6c0
namespace f4m_142aaf6c0 {
extern float DAT_145ad3b10;
extern float DAT_142c494e8;
extern float DAT_145ad3b1c;

void FUN_142aaf6c0()
{
	DAT_145ad3b1c = DAT_142c494e8 * DAT_145ad3b10;
}
}   // namespace f4m_142aaf6c0

// @f4 0x142aaf6e0
namespace f4m_142aaf6e0 {
extern float DAT_143799b30;
extern float DAT_145ad3b10;

void FUN_142aaf6e0()
{
    DAT_145ad3b10 = DAT_143799b30;
}
}   // namespace f4m_142aaf6e0

// @f4 0x142aaf820
namespace f4m_142aaf820 {
extern float DAT_145ad3b1c;
extern float DAT_145ad3b20;

void FUN_142aaf820()
{
    DAT_145ad3b20 = DAT_145ad3b1c;
}
}   // namespace f4m_142aaf820

// @f4 0x142aaf840
namespace f4m_142aaf840 {
extern float DAT_145ad3b10;
extern float DAT_145ad3b14;

void FUN_142aaf840()
{
    DAT_145ad3b14 = DAT_145ad3b10;
}
}   // namespace f4m_142aaf840

// @f4 0x142aaf860
namespace f4m_142aaf860 {
extern float DAT_145ad3b10;
extern float DAT_145ad3b18;

void FUN_142aaf860()
{
    DAT_145ad3b18 = DAT_145ad3b10;
}
}   // namespace f4m_142aaf860

// @f4 0x142aaf880
namespace f4m_142aaf880 {
extern unsigned char DAT_1438cd038[];
void FUN_142be54e0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aaf880() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be54e0);
}
}   // namespace f4m_142aaf880

// @f4 0x142aaf8b0
namespace f4m_142aaf8b0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aaf8b0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aaf8b0

// @f4 0x142aaf8c0
namespace f4m_142aaf8c0 {
void FUN_142936bcc(void (*)());
void FUN_142be5540();

void FUN_142aaf8c0()
{
    FUN_142936bcc(FUN_142be5540);
}
}   // namespace f4m_142aaf8c0

// @f4 0x142aaf8d0
namespace f4m_142aaf8d0 {
void FUN_142936bcc(void (*)());
void FUN_142be5550();

void FUN_142aaf8d0()
{
    FUN_142936bcc(FUN_142be5550);
}
}   // namespace f4m_142aaf8d0

// @f4 0x142aaf8e0
namespace f4m_142aaf8e0 {
void FUN_142936bcc(void (*)());
void FUN_142be5560();

void FUN_142aaf8e0()
{
    FUN_142936bcc(FUN_142be5560);
}
}   // namespace f4m_142aaf8e0

// @f4 0x142aaf8f0
namespace f4m_142aaf8f0 {
class BSFixedString;

extern BSFixedString DAT_145ad3b60;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142be5570();

// src: The initializer's string literal supplies the name.
void InitializeIMovementSetWarpFixedString()
{
    FUN_141b41d40(&DAT_145ad3b60, "IMovementSetWarp");
    FUN_142936bcc(FUN_142be5570);
}
}   // namespace f4m_142aaf8f0

// @f4 0x142aaf920
namespace f4m_142aaf920 {
extern float DAT_145ad3b40;
extern float DAT_142c494e8;
extern float DAT_145ad3b4c;

void FUN_142aaf920()
{
	DAT_145ad3b4c = DAT_142c494e8 * DAT_145ad3b40;
}
}   // namespace f4m_142aaf920

// @f4 0x142aaf940
namespace f4m_142aaf940 {
extern float DAT_143799e54;
extern float DAT_145ad3b40;

void FUN_142aaf940()
{
    DAT_145ad3b40 = DAT_143799e54;
}
}   // namespace f4m_142aaf940

// @f4 0x142aaf960
namespace f4m_142aaf960 {
extern unsigned char DAT_145ad3b58[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aaf960()
{
	FUN_1414a5bf0(DAT_145ad3b58, 0);
}
}   // namespace f4m_142aaf960

// @f4 0x142aafa90
namespace f4m_142aafa90 {
// dynamic initializer for 'bWarpOnConsecutiveFailuresSC'  // src: PDB 1.10.155

extern unsigned int DAT_1467347b4;            // thread-local guard index
extern __declspec(thread) int DAT_146a8c9c0;  // dynamic-initialization guard
extern void* DAT_145edb528;                   // INISettingCollection instance
extern unsigned char DAT_143799e98[];         // bWarpOnConsecutiveFailuresSC

void FUN_140024120();                 // initialize the settings collection
__int64 FUN_142936bcc(__int64);       // register an atexit callback
void FUN_142be5590();                 // atexit destructor for the setting

typedef void (*AddSettingFn)(void* collection, void* setting);

__int64 FUN_142aafa90()
{
    int savedGuard = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;

    FUN_140024120();
    void* collection = DAT_145edb528;
    AddSettingFn* vtable = *(AddSettingFn**)collection;
    vtable[1](collection, DAT_143799e98);

    __int64 destructor = (__int64)&FUN_142be5590;
    DAT_146a8c9c0 = savedGuard;
    return FUN_142936bcc(destructor);
}
}   // namespace f4m_142aafa90

// @f4 0x142aafaf0
namespace f4m_142aafaf0 {
extern float DAT_143799e88;
extern float DAT_145ad3b54;

void FUN_142aafaf0()
{
    DAT_145ad3b54 = 1.0f / DAT_143799e88;
}
}   // namespace f4m_142aafaf0

// @f4 0x142aafb10
namespace f4m_142aafb10 {
extern float DAT_145ad3b4c;
extern float DAT_145ad3b50;

void FUN_142aafb10()
{
    DAT_145ad3b50 = DAT_145ad3b4c;
}
}   // namespace f4m_142aafb10

// @f4 0x142aafba0
namespace f4m_142aafba0 {
extern float DAT_145ad3b40;
extern float DAT_145ad3b44;

void FUN_142aafba0()
{
    DAT_145ad3b44 = DAT_145ad3b40;
}
}   // namespace f4m_142aafba0

// @f4 0x142aafbc0
namespace f4m_142aafbc0 {
extern float DAT_145ad3b40;
extern float DAT_145ad3b48;

void FUN_142aafbc0()
{
    DAT_145ad3b48 = DAT_145ad3b40;
}
}   // namespace f4m_142aafbc0

// @f4 0x142aafd30
namespace f4m_142aafd30 {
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
extern Setting DAT_143799eb0;   // INISetting "iWarpMaxPathFailureCount:Pathfinding"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142be56d0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iWarpMaxPathFailureCount:Pathfinding": registers it with the INISettingCollection.
// src: STRING "iWarpMaxPathFailureCount:Pathfinding" (the key of the setting at DAT_143799eb0)
void InitINISetting_iWarpMaxPathFailureCount_Pathfinding()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143799eb0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142be56d0);
}
}   // namespace f4m_142aafd30

// @f4 0x142aafd90
namespace f4m_142aafd90 {
extern float DAT_145ad3b54;
extern float DAT_145ad3b80;
extern float DAT_145ad3b84;
extern float DAT_145ad3b88;

void FUN_142aafd90()
{
	DAT_145ad3b80 = DAT_145ad3b54;
	DAT_145ad3b84 = DAT_145ad3b54;
	DAT_145ad3b88 = DAT_145ad3b54;
}
}   // namespace f4m_142aafd90

// @f4 0x142aafdc0
namespace f4m_142aafdc0 {
extern float DAT_143799e88;
extern float DAT_145ad3b70;
extern float DAT_145ad3b74;
extern float DAT_145ad3b78;

void FUN_142aafdc0()
{
	DAT_145ad3b70 = DAT_143799e88;
	DAT_145ad3b74 = DAT_143799e88;
	DAT_145ad3b78 = DAT_143799e88;
}
}   // namespace f4m_142aafdc0

// @f4 0x142aafdf0
namespace f4m_142aafdf0 {
extern unsigned char DAT_1438cd038[];
void FUN_142be5720();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aafdf0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be5720);
}
}   // namespace f4m_142aafdf0

// @f4 0x142aafe20
namespace f4m_142aafe20 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aafe20()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aafe20

// @f4 0x142aafe30
namespace f4m_142aafe30 {
void FUN_142936bcc(void (*)());
void FUN_142be5780();

void FUN_142aafe30()
{
    FUN_142936bcc(FUN_142be5780);
}
}   // namespace f4m_142aafe30

// @f4 0x142aafe40
namespace f4m_142aafe40 {
void FUN_142936bcc(void (*)());
void FUN_142be5790();

void FUN_142aafe40()
{
    FUN_142936bcc(FUN_142be5790);
}
}   // namespace f4m_142aafe40

// @f4 0x142aafe50
namespace f4m_142aafe50 {
void FUN_142936bcc(void (*)());
void FUN_142be57a0();

void FUN_142aafe50()
{
    FUN_142936bcc(FUN_142be57a0);
}
}   // namespace f4m_142aafe50

// @f4 0x142aafe60
namespace f4m_142aafe60 {
class BSFixedString;

extern BSFixedString DAT_145ad3bc0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142be57b0();

// src: The initializer's string literal supplies the name.
void InitializeITweenerNodeFollowerSetupFixedString()
{
    FUN_141b41d40(&DAT_145ad3bc0, "ITweenerNodeFollowerSetup");
    FUN_142936bcc(FUN_142be57b0);
}
}   // namespace f4m_142aafe60

// @f4 0x142aafe90
namespace f4m_142aafe90 {
extern float DAT_145ad3ba8;
extern float DAT_142c494e8;
extern float DAT_145ad3bb4;

void FUN_142aafe90()
{
	DAT_145ad3bb4 = DAT_142c494e8 * DAT_145ad3ba8;
}
}   // namespace f4m_142aafe90

// @f4 0x142aafeb0
namespace f4m_142aafeb0 {
extern float DAT_14379a188;
extern float DAT_145ad3ba8;

void FUN_142aafeb0()
{
    DAT_145ad3ba8 = DAT_14379a188;
}
}   // namespace f4m_142aafeb0

// @f4 0x142aafed0
namespace f4m_142aafed0 {
extern unsigned char DAT_145ad3ba0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aafed0()
{
	FUN_1414a5bf0(DAT_145ad3ba0, 0);
}
}   // namespace f4m_142aafed0
