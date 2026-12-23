// src/f4staging/f4blk_142a90000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a9d400
namespace f4m_142a9d400 {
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
extern Setting DAT_143789bf8;   // INISetting "bOutputSaveGameScreenshot:SaveGame"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bd8750();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bOutputSaveGameScreenshot:SaveGame": registers it with the INISettingCollection.
// src: STRING "bOutputSaveGameScreenshot:SaveGame" (the key of the setting at DAT_143789bf8)
void InitINISetting_bOutputSaveGameScreenshot_SaveGame()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143789bf8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bd8750);
}
}   // namespace f4m_142a9d400

// @f4 0x142a9d4d0
namespace f4m_142a9d4d0 {
extern float DAT_143789b70;
extern float DAT_145a735ec;

float FUN_142a9d4d0()
{
    DAT_145a735ec = 1.0f / DAT_143789b70;
    return 1.0f / DAT_143789b70;
}
}   // namespace f4m_142a9d4d0

// @f4 0x142a9d4f0
namespace f4m_142a9d4f0 {
extern float DAT_145a735e4;
extern float DAT_145a735e8;

void FUN_142a9d4f0()
{
    DAT_145a735e8 = DAT_145a735e4;
}
}   // namespace f4m_142a9d4f0

// @f4 0x142a9d580
namespace f4m_142a9d580 {
extern float DAT_145a735d8;
extern float DAT_145a735dc;

void FUN_142a9d580()
{
    DAT_145a735dc = DAT_145a735d8;
}
}   // namespace f4m_142a9d580

// @f4 0x142a9d5a0
namespace f4m_142a9d5a0 {
extern float DAT_145a735d8;
extern float DAT_145a735e0;

void FUN_142a9d5a0()
{
    DAT_145a735e0 = DAT_145a735d8;
}
}   // namespace f4m_142a9d5a0

// @f4 0x142a9d680
namespace f4m_142a9d680 {
class BSFixedString;

extern BSFixedString DAT_145a73610;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd8890();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a9d680()
{
    FUN_141b41d40(&DAT_145a73610, "ScriptObject");
    FUN_142936bcc(FUN_142bd8890);
}
}   // namespace f4m_142a9d680

// @f4 0x142a9d6b0
namespace f4m_142a9d6b0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145a735f0[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bd88a0();

void FUN_142a9d6b0()
{
    FUN_141b41d40(DAT_145a735f0, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bd88a0);
}
}   // namespace f4m_142a9d6b0

// @f4 0x142a9d7a0
namespace f4m_142a9d7a0 {
class BSFixedString;

extern BSFixedString DAT_145a73608;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd8930();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a9d7a0()
{
    FUN_141b41d40(&DAT_145a73608, "self");
    FUN_142936bcc(FUN_142bd8930);
}
}   // namespace f4m_142a9d7a0

// @f4 0x142a9d7d0
namespace f4m_142a9d7d0 {
class BSFixedString;

extern BSFixedString DAT_145a73600;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd8940();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a9d7d0()
{
    FUN_141b41d40(&DAT_145a73600, "::State");
    FUN_142936bcc(FUN_142bd8940);
}
}   // namespace f4m_142a9d7d0

// @f4 0x142a9d800
namespace f4m_142a9d800 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145a735f8[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bd8950();

void FUN_142a9d800()
{
    FUN_141b41d40(DAT_145a735f8, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bd8950);
}
}   // namespace f4m_142a9d800

// @f4 0x142a9d830
namespace f4m_142a9d830 {
extern float DAT_145a735ec;
extern float DAT_145a73630;
extern float DAT_145a73634;
extern float DAT_145a73638;

void FUN_142a9d830()
{
	DAT_145a73630 = DAT_145a735ec;
	DAT_145a73634 = DAT_145a735ec;
	DAT_145a73638 = DAT_145a735ec;
}
}   // namespace f4m_142a9d830

// @f4 0x142a9d860
namespace f4m_142a9d860 {
extern float DAT_143789b70;
extern float DAT_145a73620;
extern float DAT_145a73624;
extern float DAT_145a73628;

void FUN_142a9d860()
{
	DAT_145a73620 = DAT_143789b70;
	DAT_145a73624 = DAT_143789b70;
	DAT_145a73628 = DAT_143789b70;
}
}   // namespace f4m_142a9d860

// @f4 0x142a9d890
namespace f4m_142a9d890 {
void FUN_142bd8960();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9d890()
{
    FUN_142936bcc(FUN_142bd8960);
}
}   // namespace f4m_142a9d890

// @f4 0x142a9d8a0
namespace f4m_142a9d8a0 {
void FUN_142bd8970();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9d8a0()
{
    FUN_142936bcc(FUN_142bd8970);
}
}   // namespace f4m_142a9d8a0

// @f4 0x142a9d8b0
namespace f4m_142a9d8b0 {
void FUN_142bd8980();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9d8b0()
{
    FUN_142936bcc(FUN_142bd8980);
}
}   // namespace f4m_142a9d8b0

// @f4 0x142a9d8c0
namespace f4m_142a9d8c0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd8990();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a9d8c0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd8990);
}
}   // namespace f4m_142a9d8c0

// @f4 0x142a9d8f0
namespace f4m_142a9d8f0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a9d8f0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a9d8f0

// @f4 0x142a9d900
namespace f4m_142a9d900 {
void FUN_142bd89f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9d900()
{
    FUN_142936bcc(FUN_142bd89f0);
}
}   // namespace f4m_142a9d900

// @f4 0x142a9d910
namespace f4m_142a9d910 {
void FUN_142bd8a00();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9d910()
{
    FUN_142936bcc(FUN_142bd8a00);
}
}   // namespace f4m_142a9d910

// @f4 0x142a9d920
namespace f4m_142a9d920 {
void FUN_142bd8a10();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9d920()
{
    FUN_142936bcc(FUN_142bd8a10);
}
}   // namespace f4m_142a9d920

// @f4 0x142a9d930
namespace f4m_142a9d930 {
void FUN_142bd8a20();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9d930()
{
    FUN_142936bcc(FUN_142bd8a20);
}
}   // namespace f4m_142a9d930

// @f4 0x142a9d940
namespace f4m_142a9d940 {
void FUN_142bd8a30();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9d940()
{
    FUN_142936bcc(FUN_142bd8a30);
}
}   // namespace f4m_142a9d940

// @f4 0x142a9d950
namespace f4m_142a9d950 {
extern float DAT_145a73694;
extern float DAT_142c494e8;
extern float DAT_145a736a8;

void FUN_142a9d950()
{
	DAT_145a736a8 = DAT_142c494e8 * DAT_145a73694;
}
}   // namespace f4m_142a9d950

// @f4 0x142a9d970
namespace f4m_142a9d970 {
extern float DAT_143789fd8;
extern float DAT_145a73694;

void FUN_142a9d970()
{
    DAT_145a73694 = DAT_143789fd8;
}
}   // namespace f4m_142a9d970

// @f4 0x142a9d990
namespace f4m_142a9d990 {
extern unsigned char DAT_145a73698[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a9d990()
{
	FUN_1414a5bf0(DAT_145a73698, 0);
}
}   // namespace f4m_142a9d990

// @f4 0x142a9d9a0
namespace f4m_142a9d9a0 {
extern float DAT_14378a00c;
extern float DAT_145a736b0;

float FUN_142a9d9a0()
{
    DAT_145a736b0 = 1.0f / DAT_14378a00c;
    return 1.0f / DAT_14378a00c;
}
}   // namespace f4m_142a9d9a0

// @f4 0x142a9d9c0
namespace f4m_142a9d9c0 {
extern float DAT_145a736a8;
extern float DAT_145a736ac;

void FUN_142a9d9c0()
{
    DAT_145a736ac = DAT_145a736a8;
}
}   // namespace f4m_142a9d9c0

// @f4 0x142a9d9e0
namespace f4m_142a9d9e0 {
extern float DAT_145a73694;
extern float DAT_145a736a0;

void FUN_142a9d9e0()
{
    DAT_145a736a0 = DAT_145a73694;
}
}   // namespace f4m_142a9d9e0

// @f4 0x142a9da00
namespace f4m_142a9da00 {
extern float DAT_145a73694;
extern float DAT_145a736a4;

void FUN_142a9da00()
{
    DAT_145a736a4 = DAT_145a73694;
}
}   // namespace f4m_142a9da00

// @f4 0x142a9da20
namespace f4m_142a9da20 {
extern float DAT_145a736b0;
extern float DAT_145a736d0;
extern float DAT_145a736d4;
extern float DAT_145a736d8;

void FUN_142a9da20()
{
	DAT_145a736d0 = DAT_145a736b0;
	DAT_145a736d4 = DAT_145a736b0;
	DAT_145a736d8 = DAT_145a736b0;
}
}   // namespace f4m_142a9da20

// @f4 0x142a9da50
namespace f4m_142a9da50 {
extern float DAT_14378a00c;
extern float DAT_145a736c0;
extern float DAT_145a736c4;
extern float DAT_145a736c8;

void FUN_142a9da50()
{
	DAT_145a736c0 = DAT_14378a00c;
	DAT_145a736c4 = DAT_14378a00c;
	DAT_145a736c8 = DAT_14378a00c;
}
}   // namespace f4m_142a9da50

// @f4 0x142a9da80
namespace f4m_142a9da80 {
void FUN_142bd8a40();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9da80()
{
    FUN_142936bcc(FUN_142bd8a40);
}
}   // namespace f4m_142a9da80

// @f4 0x142a9da90
namespace f4m_142a9da90 {
void FUN_142bd8a50();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9da90()
{
    FUN_142936bcc(FUN_142bd8a50);
}
}   // namespace f4m_142a9da90

// @f4 0x142a9daa0
namespace f4m_142a9daa0 {
extern unsigned char DAT_145a73780[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a9daa0()
{
	FUN_1414a5bf0(DAT_145a73780, 0);
}
}   // namespace f4m_142a9daa0

// @f4 0x142a9dab0
namespace f4m_142a9dab0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd8a60();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a9dab0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd8a60);
}
}   // namespace f4m_142a9dab0

// @f4 0x142a9dae0
namespace f4m_142a9dae0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a9dae0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a9dae0

// @f4 0x142a9daf0
namespace f4m_142a9daf0 {
void FUN_142bd8ac0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9daf0()
{
    FUN_142936bcc(FUN_142bd8ac0);
}
}   // namespace f4m_142a9daf0

// @f4 0x142a9db00
namespace f4m_142a9db00 {
void FUN_142bd8ad0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9db00()
{
    FUN_142936bcc(FUN_142bd8ad0);
}
}   // namespace f4m_142a9db00

// @f4 0x142a9db10
namespace f4m_142a9db10 {
void FUN_142bd8ae0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9db10()
{
    FUN_142936bcc(FUN_142bd8ae0);
}
}   // namespace f4m_142a9db10

// @f4 0x142a9db20
namespace f4m_142a9db20 {
void FUN_142bd8af0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9db20()
{
    FUN_142936bcc(FUN_142bd8af0);
}
}   // namespace f4m_142a9db20

// @f4 0x142a9db30
namespace f4m_142a9db30 {
extern float DAT_145a73794;
extern float DAT_142c494e8;
extern float DAT_145a73790;

void FUN_142a9db30()
{
	DAT_145a73790 = DAT_142c494e8 * DAT_145a73794;
}
}   // namespace f4m_142a9db30

// @f4 0x142a9db50
namespace f4m_142a9db50 {
extern float DAT_14378a160;
extern float DAT_145a73794;

void FUN_142a9db50()
{
    DAT_145a73794 = DAT_14378a160;
}
}   // namespace f4m_142a9db50

// @f4 0x142a9db70
namespace f4m_142a9db70 {
extern unsigned char DAT_145a737a0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a9db70()
{
	FUN_1414a5bf0(DAT_145a737a0, 0);
}
}   // namespace f4m_142a9db70

// @f4 0x142a9db80
namespace f4m_142a9db80 {
extern float DAT_14378a194;
extern float DAT_145a737b0;

float FUN_142a9db80()
{
    DAT_145a737b0 = 1.0f / DAT_14378a194;
    return 1.0f / DAT_14378a194;
}
}   // namespace f4m_142a9db80

// @f4 0x142a9dba0
namespace f4m_142a9dba0 {
extern float DAT_145a73790;
extern float DAT_145a737ac;

void FUN_142a9dba0()
{
    DAT_145a737ac = DAT_145a73790;
}
}   // namespace f4m_142a9dba0

// @f4 0x142a9dbc0
namespace f4m_142a9dbc0 {
extern float DAT_145a73790;
extern float DAT_145a73798;

void FUN_142a9dbc0()
{
    DAT_145a73798 = DAT_145a73790;
}
}   // namespace f4m_142a9dbc0

// @f4 0x142a9dbe0
namespace f4m_142a9dbe0 {
extern float DAT_145a73794;
extern float DAT_145a7379c;

void FUN_142a9dbe0()
{
    DAT_145a7379c = DAT_145a73794;
}
}   // namespace f4m_142a9dbe0

// @f4 0x142a9dc00
namespace f4m_142a9dc00 {
extern float DAT_145a73794;
extern float DAT_145a737a8;

void FUN_142a9dc00()
{
    DAT_145a737a8 = DAT_145a73794;
}
}   // namespace f4m_142a9dc00

// @f4 0x142a9dc20
namespace f4m_142a9dc20 {
extern float DAT_145a737b0;
extern float DAT_145a737d0;
extern float DAT_145a737d4;
extern float DAT_145a737d8;

void FUN_142a9dc20()
{
	DAT_145a737d0 = DAT_145a737b0;
	DAT_145a737d4 = DAT_145a737b0;
	DAT_145a737d8 = DAT_145a737b0;
}
}   // namespace f4m_142a9dc20

// @f4 0x142a9dc50
namespace f4m_142a9dc50 {
struct Vector3
{
    float x;
    float y;
    float z;
};

extern float DAT_14378a194;
extern Vector3 DAT_145a737c0;

void FUN_142a9dc50()
{
    const float value = DAT_14378a194;
    DAT_145a737c0.x = value;
    DAT_145a737c0.y = value;
    DAT_145a737c0.z = value;
}
}   // namespace f4m_142a9dc50

// @f4 0x142a9dc80
namespace f4m_142a9dc80 {
void FUN_142bd8b00();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9dc80()
{
    FUN_142936bcc(FUN_142bd8b00);
}
}   // namespace f4m_142a9dc80

// @f4 0x142a9dc90
namespace f4m_142a9dc90 {
void FUN_142bd8b10();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9dc90()
{
    FUN_142936bcc(FUN_142bd8b10);
}
}   // namespace f4m_142a9dc90

// @f4 0x142a9dca0
namespace f4m_142a9dca0 {
extern unsigned char DAT_145a737e0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a9dca0()
{
	FUN_1414a5bf0(DAT_145a737e0, 0);
}
}   // namespace f4m_142a9dca0

// @f4 0x142a9dcb0
namespace f4m_142a9dcb0 {
void FUN_142bd8b20();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9dcb0()
{
    FUN_142936bcc(FUN_142bd8b20);
}
}   // namespace f4m_142a9dcb0

// @f4 0x142a9dcc0
namespace f4m_142a9dcc0 {
void FUN_142bd8b30();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9dcc0()
{
    FUN_142936bcc(FUN_142bd8b30);
}
}   // namespace f4m_142a9dcc0

// @f4 0x142a9dcd0
namespace f4m_142a9dcd0 {
void FUN_142bd8b40();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9dcd0()
{
    FUN_142936bcc(FUN_142bd8b40);
}
}   // namespace f4m_142a9dcd0

// @f4 0x142a9dce0
namespace f4m_142a9dce0 {
void FUN_142bd8b50();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9dce0()
{
    FUN_142936bcc(FUN_142bd8b50);
}
}   // namespace f4m_142a9dce0

// @f4 0x142a9dcf0
namespace f4m_142a9dcf0 {
void FUN_142bd8b60();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9dcf0()
{
    FUN_142936bcc(FUN_142bd8b60);
}
}   // namespace f4m_142a9dcf0

// @f4 0x142a9dd00
namespace f4m_142a9dd00 {
void FUN_142bd8b70();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9dd00()
{
    FUN_142936bcc(FUN_142bd8b70);
}
}   // namespace f4m_142a9dd00

// @f4 0x142a9dd10
namespace f4m_142a9dd10 {
void FUN_142bd8b80();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9dd10()
{
    FUN_142936bcc(FUN_142bd8b80);
}
}   // namespace f4m_142a9dd10

// @f4 0x142a9dd20
namespace f4m_142a9dd20 {
void FUN_142bd8b90();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9dd20()
{
    FUN_142936bcc(FUN_142bd8b90);
}
}   // namespace f4m_142a9dd20

// @f4 0x142a9dd30
namespace f4m_142a9dd30 {
void FUN_142bd8ba0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9dd30()
{
    FUN_142936bcc(FUN_142bd8ba0);
}
}   // namespace f4m_142a9dd30

// @f4 0x142a9dd40
namespace f4m_142a9dd40 {
void FUN_142bd8bb0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9dd40()
{
    FUN_142936bcc(FUN_142bd8bb0);
}
}   // namespace f4m_142a9dd40

// @f4 0x142a9dd50
namespace f4m_142a9dd50 {
void FUN_142bd8bc0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9dd50()
{
    FUN_142936bcc(FUN_142bd8bc0);
}
}   // namespace f4m_142a9dd50

// @f4 0x142a9dd60
namespace f4m_142a9dd60 {
void FUN_142bd8bd0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9dd60()
{
    FUN_142936bcc(FUN_142bd8bd0);
}
}   // namespace f4m_142a9dd60

// @f4 0x142a9dd70
namespace f4m_142a9dd70 {
extern unsigned char DAT_145a737f0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a9dd70()
{
	FUN_1414a5bf0(DAT_145a737f0, 0);
}
}   // namespace f4m_142a9dd70

// @f4 0x142a9dd80
namespace f4m_142a9dd80 {
extern float DAT_14378a250;
extern float DAT_145a737f8;

float FUN_142a9dd80()
{
    DAT_145a737f8 = 1.0f / DAT_14378a250;
    return 1.0f / DAT_14378a250;
}
}   // namespace f4m_142a9dd80

// @f4 0x142a9dda0
namespace f4m_142a9dda0 {
extern float DAT_145a737f8;
extern float DAT_145a73810;
extern float DAT_145a73814;
extern float DAT_145a73818;

void FUN_142a9dda0()
{
	DAT_145a73810 = DAT_145a737f8;
	DAT_145a73814 = DAT_145a737f8;
	DAT_145a73818 = DAT_145a737f8;
}
}   // namespace f4m_142a9dda0

// @f4 0x142a9ddd0
namespace f4m_142a9ddd0 {
extern float DAT_14378a250;
extern float DAT_145a73800;
extern float DAT_145a73804;
extern float DAT_145a73808;

void FUN_142a9ddd0()
{
	DAT_145a73800 = DAT_14378a250;
	DAT_145a73804 = DAT_14378a250;
	DAT_145a73808 = DAT_14378a250;
}
}   // namespace f4m_142a9ddd0

// @f4 0x142a9de00
namespace f4m_142a9de00 {
void FUN_142bd8be0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9de00()
{
    FUN_142936bcc(FUN_142bd8be0);
}
}   // namespace f4m_142a9de00

// @f4 0x142a9de10
namespace f4m_142a9de10 {
void FUN_142bd8bf0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9de10()
{
    FUN_142936bcc(FUN_142bd8bf0);
}
}   // namespace f4m_142a9de10

// @f4 0x142a9de20
namespace f4m_142a9de20 {
void FUN_142bd8c00();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9de20()
{
    FUN_142936bcc(FUN_142bd8c00);
}
}   // namespace f4m_142a9de20

// @f4 0x142a9de30
namespace f4m_142a9de30 {
void DAT_142bd8c10();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142a9de30()
{
    return FUN_142936bcc(DAT_142bd8c10);
}
}   // namespace f4m_142a9de30

// @f4 0x142a9de40
namespace f4m_142a9de40 {
void DAT_142bd8c20();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142a9de40()
{
    return FUN_142936bcc(DAT_142bd8c20);
}
}   // namespace f4m_142a9de40

// @f4 0x142a9de50
namespace f4m_142a9de50 {
void DAT_142bd8c30();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142a9de50()
{
    return FUN_142936bcc(DAT_142bd8c30);
}
}   // namespace f4m_142a9de50

// @f4 0x142a9de60
namespace f4m_142a9de60 {
// Calls the function pointer at DAT_142c17798 with the global object at DAT_145a73890 and a zero
// second argument, then returns its result.
// src: reasoned name

extern "C" char DAT_145a73890;
extern "C" void (*DAT_142c17798)(void*, int);

void FUN_142a9de60()
{
    DAT_142c17798(&DAT_145a73890, 0);
}
}   // namespace f4m_142a9de60

// @f4 0x142a9de80
namespace f4m_142a9de80 {
extern float DAT_145a7388c;
extern float DAT_142c52e94;
extern float DAT_145a73850;

void FUN_142a9de80()
{
	DAT_145a73850 = DAT_142c52e94 * DAT_145a7388c;
}
}   // namespace f4m_142a9de80

// @f4 0x142a9dea0
namespace f4m_142a9dea0 {
extern float DAT_145a7388c;
extern float DAT_142c5617c;
extern float DAT_145a73834;

void FUN_142a9dea0()
{
	DAT_145a73834 = DAT_142c5617c * DAT_145a7388c;
}
}   // namespace f4m_142a9dea0

// @f4 0x142a9dec0
namespace f4m_142a9dec0 {
extern float DAT_145a7388c;
extern float DAT_142d39f80;
extern float DAT_145a73868;

void FUN_142a9dec0()
{
	DAT_145a73868 = DAT_142d39f80 * DAT_145a7388c;
}
}   // namespace f4m_142a9dec0

// @f4 0x142a9dee0
namespace f4m_142a9dee0 {
extern float DAT_145a7388c;
extern float DAT_142d2bb88;
extern float DAT_145a7386c;

void FUN_142a9dee0()
{
	DAT_145a7386c = DAT_142d2bb88 * DAT_145a7388c;
}
}   // namespace f4m_142a9dee0

// @f4 0x142a9df00
namespace f4m_142a9df00 {
extern float DAT_145a7388c;
extern float DAT_142c494e8;
extern float DAT_145a73844;

void FUN_142a9df00()
{
	DAT_145a73844 = DAT_142c494e8 * DAT_145a7388c;
}
}   // namespace f4m_142a9df00

// @f4 0x142a9df20
namespace f4m_142a9df20 {
extern float DAT_145a7388c;
extern float DAT_142c54434;
extern float DAT_145a73848;

void FUN_142a9df20()
{
	DAT_145a73848 = DAT_142c54434 * DAT_145a7388c;
}
}   // namespace f4m_142a9df20

// @f4 0x142a9df40
namespace f4m_142a9df40 {
extern float DAT_14378a2b8;
extern float DAT_145a7388c;

void FUN_142a9df40()
{
    DAT_145a7388c = DAT_14378a2b8;
}
}   // namespace f4m_142a9df40

// @f4 0x142a9df60
namespace f4m_142a9df60 {
extern float DAT_145a7388c;
extern float DAT_142c97380;
extern float DAT_145a7384c;

void FUN_142a9df60()
{
	DAT_145a7384c = DAT_142c97380 * DAT_145a7388c;
}
}   // namespace f4m_142a9df60

// @f4 0x142a9df80
namespace f4m_142a9df80 {
extern float DAT_145a7388c;
extern float DAT_142c6756c;
extern float DAT_145a7382c;

void FUN_142a9df80()
{
	DAT_145a7382c = DAT_142c6756c * DAT_145a7388c;
}
}   // namespace f4m_142a9df80

// @f4 0x142a9dfa0
namespace f4m_142a9dfa0 {
extern float DAT_145a7388c;
extern float DAT_142c66a6c;
extern float DAT_145a73860;

void FUN_142a9dfa0()
{
	DAT_145a73860 = DAT_142c66a6c * DAT_145a7388c;
}
}   // namespace f4m_142a9dfa0

// @f4 0x142a9dfc0
namespace f4m_142a9dfc0 {
extern float DAT_145a7388c;
extern float DAT_142c9737c;
extern float DAT_145a73838;

void FUN_142a9dfc0()
{
	DAT_145a73838 = DAT_142c9737c * DAT_145a7388c;
}
}   // namespace f4m_142a9dfc0

// @f4 0x142a9dfe0
namespace f4m_142a9dfe0 {
extern float DAT_145a7388c;
extern float DAT_142c4b1b8;
extern float DAT_145a73830;

void FUN_142a9dfe0()
{
	DAT_145a73830 = DAT_142c4b1b8 * DAT_145a7388c;
}
}   // namespace f4m_142a9dfe0
