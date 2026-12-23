// src/f4staging/f4blk_142a70000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a74040
namespace f4m_142a74040 {
extern float DAT_145a5f45c;
extern float DAT_145a5f480;
extern float DAT_145a5f484;
extern float DAT_145a5f488;

void FUN_142a74040()
{
	DAT_145a5f480 = DAT_145a5f45c;
	DAT_145a5f484 = DAT_145a5f45c;
	DAT_145a5f488 = DAT_145a5f45c;
}
}   // namespace f4m_142a74040

// @f4 0x142a74070
namespace f4m_142a74070 {
extern float DAT_14375855c;
extern float DAT_145a5f470;
extern float DAT_145a5f474;
extern float DAT_145a5f478;

void FUN_142a74070()
{
	DAT_145a5f470 = DAT_14375855c;
	DAT_145a5f474 = DAT_14375855c;
	DAT_145a5f478 = DAT_14375855c;
}
}   // namespace f4m_142a74070

// @f4 0x142a740a0
namespace f4m_142a740a0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc6330();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a740a0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc6330);
}
}   // namespace f4m_142a740a0

// @f4 0x142a740d0
namespace f4m_142a740d0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a740d0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a740d0

// @f4 0x142a740e0
namespace f4m_142a740e0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc6390;

void FUN_142a740e0()
{
    FUN_142936bcc(&DAT_142bc6390);
}
}   // namespace f4m_142a740e0

// @f4 0x142a740f0
namespace f4m_142a740f0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc63a0;

void FUN_142a740f0()
{
    FUN_142936bcc(&DAT_142bc63a0);
}
}   // namespace f4m_142a740f0

// @f4 0x142a74100
namespace f4m_142a74100 {
void FUN_142936bcc(void* object);
extern char DAT_142bc63b0;

void FUN_142a74100()
{
    FUN_142936bcc(&DAT_142bc63b0);
}
}   // namespace f4m_142a74100

// @f4 0x142a74110
namespace f4m_142a74110 {
extern float DAT_145a5f598;
extern float DAT_142c494e8;
extern float DAT_145a5f5a4;

void FUN_142a74110()
{
	DAT_145a5f5a4 = DAT_142c494e8 * DAT_145a5f598;
}
}   // namespace f4m_142a74110

// @f4 0x142a74130
namespace f4m_142a74130 {
extern float DAT_1437587e0;
extern float DAT_145a5f598;

void FUN_142a74130()
{
    DAT_145a5f598 = DAT_1437587e0;
}
}   // namespace f4m_142a74130

// @f4 0x142a74150
namespace f4m_142a74150 {
extern unsigned char DAT_145a5f590[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a74150()
{
	FUN_1414a5bf0(DAT_145a5f590, 0);
}
}   // namespace f4m_142a74150

// @f4 0x142a74160
namespace f4m_142a74160 {
extern float DAT_143758814;
extern float DAT_145a5f5ac;

float FUN_142a74160()
{
    DAT_145a5f5ac = 1.0f / DAT_143758814;
    return 1.0f / DAT_143758814;
}
}   // namespace f4m_142a74160

// @f4 0x142a74180
namespace f4m_142a74180 {
extern float DAT_145a5f5a4;
extern float DAT_145a5f5a8;

void FUN_142a74180()
{
    DAT_145a5f5a8 = DAT_145a5f5a4;
}
}   // namespace f4m_142a74180

// @f4 0x142a741a0
namespace f4m_142a741a0 {
extern float DAT_145a5f598;
extern float DAT_145a5f59c;

void FUN_142a741a0()
{
    DAT_145a5f59c = DAT_145a5f598;
}
}   // namespace f4m_142a741a0

// @f4 0x142a741c0
namespace f4m_142a741c0 {
extern float DAT_145a5f598;
extern float DAT_145a5f5a0;

void FUN_142a741c0()
{
    DAT_145a5f5a0 = DAT_145a5f598;
}
}   // namespace f4m_142a741c0

// @f4 0x142a741e0
namespace f4m_142a741e0 {
extern float DAT_145a5f5ac;
extern float DAT_145a5f5c0;
extern float DAT_145a5f5c4;
extern float DAT_145a5f5c8;

void FUN_142a741e0()
{
	DAT_145a5f5c0 = DAT_145a5f5ac;
	DAT_145a5f5c4 = DAT_145a5f5ac;
	DAT_145a5f5c8 = DAT_145a5f5ac;
}
}   // namespace f4m_142a741e0

// @f4 0x142a74210
namespace f4m_142a74210 {
extern float DAT_143758814;
extern float DAT_145a5f5b0;
extern float DAT_145a5f5b4;
extern float DAT_145a5f5b8;

void FUN_142a74210()
{
	DAT_145a5f5b0 = DAT_143758814;
	DAT_145a5f5b4 = DAT_143758814;
	DAT_145a5f5b8 = DAT_143758814;
}
}   // namespace f4m_142a74210

// @f4 0x142a74240
namespace f4m_142a74240 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc63c0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a74240() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc63c0);
}
}   // namespace f4m_142a74240

// @f4 0x142a74270
namespace f4m_142a74270 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a74270()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a74270

// @f4 0x142a74280
namespace f4m_142a74280 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a74280()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a74280

// @f4 0x142a742d0
namespace f4m_142a742d0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc6420;

void FUN_142a742d0()
{
    FUN_142936bcc(&DAT_142bc6420);
}
}   // namespace f4m_142a742d0

// @f4 0x142a742e0
namespace f4m_142a742e0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc6430;

void FUN_142a742e0()
{
    FUN_142936bcc(&DAT_142bc6430);
}
}   // namespace f4m_142a742e0

// @f4 0x142a742f0
namespace f4m_142a742f0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc6440;

void FUN_142a742f0()
{
    FUN_142936bcc(&DAT_142bc6440);
}
}   // namespace f4m_142a742f0

// @f4 0x142a74300
namespace f4m_142a74300 {
void FUN_142936bcc(void* object);
extern char DAT_142bc6450;

void FUN_142a74300()
{
    FUN_142936bcc(&DAT_142bc6450);
}
}   // namespace f4m_142a74300

// @f4 0x142a74310
namespace f4m_142a74310 {
void FUN_142936bcc(void* object);
extern char DAT_142bc6460;

void FUN_142a74310()
{
    FUN_142936bcc(&DAT_142bc6460);
}
}   // namespace f4m_142a74310

// @f4 0x142a74320
namespace f4m_142a74320 {
void FUN_142936bcc(void* object);
extern char DAT_142bc6470;

void FUN_142a74320()
{
    FUN_142936bcc(&DAT_142bc6470);
}
}   // namespace f4m_142a74320

// @f4 0x142a74330
namespace f4m_142a74330 {
extern float DAT_145a5f604;
extern float DAT_142c494e8;
extern float DAT_145a5f600;

void FUN_142a74330()
{
	DAT_145a5f600 = DAT_142c494e8 * DAT_145a5f604;
}
}   // namespace f4m_142a74330

// @f4 0x142a74350
namespace f4m_142a74350 {
extern float DAT_1437588c8;
extern float DAT_145a5f604;

void FUN_142a74350()
{
    DAT_145a5f604 = DAT_1437588c8;
}
}   // namespace f4m_142a74350

// @f4 0x142a74370
namespace f4m_142a74370 {
extern unsigned char DAT_145a5f610[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a74370()
{
	FUN_1414a5bf0(DAT_145a5f610, 0);
}
}   // namespace f4m_142a74370

// @f4 0x142a74380
namespace f4m_142a74380 {
extern volatile uint32_t DAT_143758a0c;
extern volatile uint64_t DAT_143758a08;
extern uint32_t DAT_143758a10;
extern "C" void __cdecl FUN_142bc6480();
extern "C" int __cdecl atexit(void (__cdecl* callback)());

// src: PC_PDB_2019 0x142a74380
// Initializes the PowerArmor event handler instance.
void FUN_142a74380()
{
    DAT_143758a0c = 0;
    (void)DAT_143758a08;
    DAT_143758a10 = 0;
    atexit(FUN_142bc6480);
}
}   // namespace f4m_142a74380

// @f4 0x142a743b0
namespace f4m_142a743b0 {
extern unsigned char DAT_143758940[];
void FUN_140d3e560(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc64b0();

void FUN_142a743b0()
{
    FUN_140d3e560(DAT_143758940);
    FUN_142936bcc(FUN_142bc64b0);
}
}   // namespace f4m_142a743b0

// @f4 0x142a743d0
namespace f4m_142a743d0 {
extern unsigned DAT_1467347b4;                        // _tls_index
extern unsigned __int64 DAT_145edb528;                // game-settings collection pointer
extern unsigned char DAT_143758910[];                 // bPreloadPAEnter setting
extern "C" __declspec(thread) int DAT_146a8c9c0;      // dynamic-initialization guard

void FUN_140024120();                    // initialize the game-settings collection
__int64 FUN_142936bcc(__int64);          // register an atexit callback
void FUN_142bc64f0();                    // atexit destructor for the setting

typedef void (*AddSettingFn)(void* collection, void* setting);

// Registers the power-armor preload-enter setting with the INI collection. // src: PDB 1.10.155
__int64 FUN_142a743d0()
{
    int savedGuard = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;

    FUN_140024120();

    void* collection = (void*)DAT_145edb528;
    AddSettingFn* vtable = *(AddSettingFn**)collection;
    vtable[1](collection, DAT_143758910);

    DAT_146a8c9c0 = savedGuard;

    return FUN_142936bcc((__int64)FUN_142bc64f0);
}
}   // namespace f4m_142a743d0

// @f4 0x142a74430
namespace f4m_142a74430 {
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
extern Setting DAT_143758928;   // INISetting "bPreloadPAExit:GamePlay"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bc6530();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bPreloadPAExit:GamePlay": registers it with the INISettingCollection.
// src: STRING "bPreloadPAExit:GamePlay" (the key of the setting at DAT_143758928)
void InitINISetting_bPreloadPAExit_GamePlay()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143758928);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bc6530);
}
}   // namespace f4m_142a74430

// @f4 0x142a74490
namespace f4m_142a74490 {
extern float DAT_1437588fc;
extern float DAT_145a5f620;

float FUN_142a74490()
{
    DAT_145a5f620 = 1.0f / DAT_1437588fc;
    return 1.0f / DAT_1437588fc;
}
}   // namespace f4m_142a74490

// @f4 0x142a744b0
namespace f4m_142a744b0 {
extern float DAT_145a5f600;
extern float DAT_145a5f61c;

void FUN_142a744b0()
{
    DAT_145a5f61c = DAT_145a5f600;
}
}   // namespace f4m_142a744b0

// @f4 0x142a744d0
namespace f4m_142a744d0 {
extern float DAT_145a5f600;
extern float DAT_145a5f608;

void FUN_142a744d0()
{
    DAT_145a5f608 = DAT_145a5f600;
}
}   // namespace f4m_142a744d0

// @f4 0x142a74800
namespace f4m_142a74800 {
extern float DAT_145a5f604;
extern float DAT_145a5f60c;

void FUN_142a74800()
{
    DAT_145a5f60c = DAT_145a5f604;
}
}   // namespace f4m_142a74800

// @f4 0x142a74820
namespace f4m_142a74820 {
extern float DAT_145a5f604;
extern float DAT_145a5f618;

void FUN_142a74820()
{
    DAT_145a5f618 = DAT_145a5f604;
}
}   // namespace f4m_142a74820

// @f4 0x142a74840
namespace f4m_142a74840 {
extern float DAT_145a5f620;
extern float DAT_145a5f640;
extern float DAT_145a5f644;
extern float DAT_145a5f648;

void FUN_142a74840()
{
	DAT_145a5f640 = DAT_145a5f620;
	DAT_145a5f644 = DAT_145a5f620;
	DAT_145a5f648 = DAT_145a5f620;
}
}   // namespace f4m_142a74840

// @f4 0x142a74870
namespace f4m_142a74870 {
extern float DAT_1437588fc;
extern float DAT_145a5f630;
extern float DAT_145a5f634;
extern float DAT_145a5f638;

void FUN_142a74870()
{
	DAT_145a5f630 = DAT_1437588fc;
	DAT_145a5f634 = DAT_1437588fc;
	DAT_145a5f638 = DAT_1437588fc;
}
}   // namespace f4m_142a74870

// @f4 0x142a748a0
namespace f4m_142a748a0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc6750();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a748a0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc6750);
}
}   // namespace f4m_142a748a0

// @f4 0x142a748d0
namespace f4m_142a748d0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a748d0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a748d0

// @f4 0x142a748e0
namespace f4m_142a748e0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc67b0;

void FUN_142a748e0()
{
    FUN_142936bcc(&DAT_142bc67b0);
}
}   // namespace f4m_142a748e0

// @f4 0x142a748f0
namespace f4m_142a748f0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc67c0;

void FUN_142a748f0()
{
    FUN_142936bcc(&DAT_142bc67c0);
}
}   // namespace f4m_142a748f0

// @f4 0x142a74900
namespace f4m_142a74900 {
void FUN_142936bcc(void* object);
extern char DAT_142bc67d0;

void FUN_142a74900()
{
    FUN_142936bcc(&DAT_142bc67d0);
}
}   // namespace f4m_142a74900

// @f4 0x142a74910
namespace f4m_142a74910 {
void FUN_142936bcc(void* object);
extern char DAT_142bc67e0;

void FUN_142a74910()
{
    FUN_142936bcc(&DAT_142bc67e0);
}
}   // namespace f4m_142a74910

// @f4 0x142a74920
namespace f4m_142a74920 {
extern float DAT_145a5f674;
extern float DAT_142c494e8;
extern float DAT_145a5f688;

void FUN_142a74920()
{
	DAT_145a5f688 = DAT_142c494e8 * DAT_145a5f674;
}
}   // namespace f4m_142a74920

// @f4 0x142a74940
namespace f4m_142a74940 {
extern float DAT_143758be8;
extern float DAT_145a5f674;

void FUN_142a74940()
{
    DAT_145a5f674 = DAT_143758be8;
}
}   // namespace f4m_142a74940

// @f4 0x142a74960
namespace f4m_142a74960 {
extern unsigned char DAT_145a5f678[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a74960()
{
	FUN_1414a5bf0(DAT_145a5f678, 0);
}
}   // namespace f4m_142a74960

// @f4 0x142a74970
namespace f4m_142a74970 {
extern float DAT_143758bf0;
extern float DAT_145a5f670;

float FUN_142a74970()
{
    DAT_145a5f670 = 1.0f / DAT_143758bf0;
    return 1.0f / DAT_143758bf0;
}
}   // namespace f4m_142a74970

// @f4 0x142a74990
namespace f4m_142a74990 {
extern float DAT_145a5f688;
extern float DAT_145a5f68c;

void FUN_142a74990()
{
    DAT_145a5f68c = DAT_145a5f688;
}
}   // namespace f4m_142a74990

// @f4 0x142a749b0
namespace f4m_142a749b0 {
extern float DAT_145a5f688;
extern float DAT_145a5f690;

void FUN_142a749b0()
{
    DAT_145a5f690 = DAT_145a5f688;
}
}   // namespace f4m_142a749b0

// @f4 0x142a749d0
namespace f4m_142a749d0 {
extern float DAT_145a5f674;
extern float DAT_145a5f680;

void FUN_142a749d0()
{
    DAT_145a5f680 = DAT_145a5f674;
}
}   // namespace f4m_142a749d0

// @f4 0x142a749f0
namespace f4m_142a749f0 {
extern float DAT_145a5f674;
extern float DAT_145a5f684;

void FUN_142a749f0()
{
    DAT_145a5f684 = DAT_145a5f674;
}
}   // namespace f4m_142a749f0

// @f4 0x142a74a10
namespace f4m_142a74a10 {
void DAT_142bc67f0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143758c28 is statically initialised with the `anonymous namespace'::VATSFaceEmotionManager vtable)
// Registers the exit-time destructor of that `anonymous namespace'::VATSFaceEmotionManager object.
int RegisterExitDestructor_VATSFaceEmotionManager()
{
    return FUN_142936bcc(DAT_142bc67f0);
}
}   // namespace f4m_142a74a10

// @f4 0x142a74a20
namespace f4m_142a74a20 {
class BSFixedString;

extern BSFixedString DAT_145a5f6a0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bc6810();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a74a20()
{
    FUN_141b41d40(&DAT_145a5f6a0, "CombatShooting");
    FUN_142936bcc(FUN_142bc6810);
}
}   // namespace f4m_142a74a20

// @f4 0x142a74a50
namespace f4m_142a74a50 {
class BSFixedString;

extern BSFixedString DAT_145a5f698;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bc6820();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a74a50()
{
    FUN_141b41d40(&DAT_145a5f698, "CombatSighting");
    FUN_142936bcc(FUN_142bc6820);
}
}   // namespace f4m_142a74a50

// @f4 0x142a74a80
namespace f4m_142a74a80 {
extern float DAT_145a5f670;
extern float DAT_145a5f6c0;
extern float DAT_145a5f6c4;
extern float DAT_145a5f6c8;

void FUN_142a74a80()
{
	DAT_145a5f6c0 = DAT_145a5f670;
	DAT_145a5f6c4 = DAT_145a5f670;
	DAT_145a5f6c8 = DAT_145a5f670;
}
}   // namespace f4m_142a74a80

// @f4 0x142a74ab0
namespace f4m_142a74ab0 {
extern float DAT_143758bf0;
extern float DAT_145a5f6b0;
extern float DAT_145a5f6b4;
extern float DAT_145a5f6b8;

void FUN_142a74ab0()
{
	DAT_145a5f6b0 = DAT_143758bf0;
	DAT_145a5f6b4 = DAT_143758bf0;
	DAT_145a5f6b8 = DAT_143758bf0;
}
}   // namespace f4m_142a74ab0

// @f4 0x142a74ae0
namespace f4m_142a74ae0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc6830();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a74ae0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc6830);
}
}   // namespace f4m_142a74ae0

// @f4 0x142a74b10
namespace f4m_142a74b10 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a74b10()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a74b10

// @f4 0x142a74b20
namespace f4m_142a74b20 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a74b20()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a74b20

// @f4 0x142a74b70
namespace f4m_142a74b70 {
void FUN_142936bcc(void* object);
extern char DAT_142bc6890;

void FUN_142a74b70()
{
    FUN_142936bcc(&DAT_142bc6890);
}
}   // namespace f4m_142a74b70

// @f4 0x142a74b80
namespace f4m_142a74b80 {
void FUN_142936bcc(void* object);
extern char DAT_142bc68a0;

void FUN_142a74b80()
{
    FUN_142936bcc(&DAT_142bc68a0);
}
}   // namespace f4m_142a74b80

// @f4 0x142a74b90
namespace f4m_142a74b90 {
void FUN_142936bcc(void* object);
extern char DAT_142bc68b0;

void FUN_142a74b90()
{
    FUN_142936bcc(&DAT_142bc68b0);
}
}   // namespace f4m_142a74b90

// @f4 0x142a74ba0
namespace f4m_142a74ba0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc68c0;

void FUN_142a74ba0()
{
    FUN_142936bcc(&DAT_142bc68c0);
}
}   // namespace f4m_142a74ba0

// @f4 0x142a74bb0
namespace f4m_142a74bb0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc68d0;

void FUN_142a74bb0()
{
    FUN_142936bcc(&DAT_142bc68d0);
}
}   // namespace f4m_142a74bb0

// @f4 0x142a74bc0
namespace f4m_142a74bc0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc68e0;

void FUN_142a74bc0()
{
    FUN_142936bcc(&DAT_142bc68e0);
}
}   // namespace f4m_142a74bc0

// @f4 0x142a74bd0
namespace f4m_142a74bd0 {
extern float DAT_145a5f6d4;
extern float DAT_142c494e8;
extern float DAT_145a5f6e8;

void FUN_142a74bd0()
{
	DAT_145a5f6e8 = DAT_142c494e8 * DAT_145a5f6d4;
}
}   // namespace f4m_142a74bd0

// @f4 0x142a74bf0
namespace f4m_142a74bf0 {
extern float DAT_145a5f6d4;
extern float DAT_142c54434;
extern float DAT_145a5f6f4;

void FUN_142a74bf0()
{
	DAT_145a5f6f4 = DAT_142c54434 * DAT_145a5f6d4;
}
}   // namespace f4m_142a74bf0

// @f4 0x142a74c10
namespace f4m_142a74c10 {
extern float DAT_143758d0c;
extern float DAT_145a5f6d4;

void FUN_142a74c10()
{
    DAT_145a5f6d4 = DAT_143758d0c;
}
}   // namespace f4m_142a74c10

// @f4 0x142a74c30
namespace f4m_142a74c30 {
extern unsigned char DAT_145a5f6d8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a74c30()
{
	FUN_1414a5bf0(DAT_145a5f6d8, 0);
}
}   // namespace f4m_142a74c30

// @f4 0x142a74e60
namespace f4m_142a74e60 {
extern float DAT_143758d14;
extern float DAT_145a5f6d0;

float FUN_142a74e60()
{
    DAT_145a5f6d0 = 1.0f / DAT_143758d14;
    return 1.0f / DAT_143758d14;
}
}   // namespace f4m_142a74e60

// @f4 0x142a74f60
namespace f4m_142a74f60 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1(void*);
};

extern Object* DAT_145edb528;
extern __declspec(thread) int DAT_146a8c9c0;
extern float DAT_143758e38;
extern float DAT_145a5f6f4;
extern unsigned char DAT_143758e30[];
void FUN_140024120(float);
void FUN_142936bcc(void (*)());
void FUN_142bc6ab0();

void FUN_142a74f60()
{
    DAT_143758e38 = DAT_145a5f6f4;
    int value = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120(DAT_145a5f6f4);
    DAT_145edb528->vf1(DAT_143758e30);
    DAT_146a8c9c0 = value;
    FUN_142936bcc(FUN_142bc6ab0);
}
}   // namespace f4m_142a74f60

// @f4 0x142a74fe0
namespace f4m_142a74fe0 {
extern float DAT_145a5f6e8;
extern float DAT_145a5f6ec;

void FUN_142a74fe0()
{
    DAT_145a5f6ec = DAT_145a5f6e8;
}
}   // namespace f4m_142a74fe0
