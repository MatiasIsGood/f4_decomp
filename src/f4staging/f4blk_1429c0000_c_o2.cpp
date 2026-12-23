// src/f4staging/f4blk_1429c0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429cc000
namespace f4m_1429cc000 {
void FUN_142b69060();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cc000()
{
    FUN_142936bcc(FUN_142b69060);
}
}   // namespace f4m_1429cc000

// @f4 0x1429cc010
namespace f4m_1429cc010 {
void FUN_142b69070();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cc010()
{
    FUN_142936bcc(FUN_142b69070);
}
}   // namespace f4m_1429cc010

// @f4 0x1429cc020
namespace f4m_1429cc020 {
void FUN_142b69080();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cc020()
{
    FUN_142936bcc(FUN_142b69080);
}
}   // namespace f4m_1429cc020

// @f4 0x1429cc030
namespace f4m_1429cc030 {
void FUN_142b69090();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cc030()
{
    FUN_142936bcc(FUN_142b69090);
}
}   // namespace f4m_1429cc030

// @f4 0x1429cc040
namespace f4m_1429cc040 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1400240b0();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* DAT_1458e1030;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436e9b20;
void SettingDestructor_fSeenDataUpdateRadius();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fSeenDataUpdateRadius"
void InitGameSetting_fSeenDataUpdateRadius()
{
    GameSettingCollection::Register(&DAT_1436e9b20, 1024.0f);
    FUN_142936bcc(SettingDestructor_fSeenDataUpdateRadius);
}
}   // namespace f4m_1429cc040

// @f4 0x1429cc0b0
namespace f4m_1429cc0b0 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1400240b0();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* DAT_1458e1030;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436e9b80;
void SettingDestructor_fSkyCellRefProcessDistanceMult();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fSkyCellRefProcessDistanceMult"
void InitGameSetting_fSkyCellRefProcessDistanceMult()
{
    GameSettingCollection::Register(&DAT_1436e9b80, 10.0f);
    FUN_142936bcc(SettingDestructor_fSkyCellRefProcessDistanceMult);
}
}   // namespace f4m_1429cc0b0

// @f4 0x1429cc120
namespace f4m_1429cc120 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e9b38[];
void FUN_1400240b0();
void FUN_142b69120();
int FUN_142936bcc(void (*callback)());

// src: string iHoursToClearCorpses; registers the game setting and its exit handler.
int RegisterIHoursToClearCorpses() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e9b38);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b69120);
}
}   // namespace f4m_1429cc120

// @f4 0x1429cc180
namespace f4m_1429cc180 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e9b50[];
void FUN_1400240b0();
void FUN_142b69160();
int FUN_142936bcc(void (*callback)());

// src: string iHoursToRespawnCell; registers the game setting and its exit handler.
int RegisterIHoursToRespawnCell() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e9b50);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b69160);
}
}   // namespace f4m_1429cc180

// @f4 0x1429cc1e0
namespace f4m_1429cc1e0 {
struct GameSetting;

struct GameSettings
{
    virtual void Destroy();
    virtual void Add(GameSetting* setting);
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern GameSettings* DAT_1458e1030;
extern GameSetting DAT_1436e9b68;

void FUN_1400240b0();
void FUN_142b691a0();
int FUN_142936bcc(void (*cleanup)());

int FUN_1429cc1e0()
{
    int32_t* context = &DAT_146a8c9c0;
    int32_t previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(&DAT_1436e9b68);
    *context = previous;

    return FUN_142936bcc(FUN_142b691a0);
}
}   // namespace f4m_1429cc1e0

// @f4 0x1429cc240
namespace f4m_1429cc240 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e9b08[];
void FUN_1400240b0();
void FUN_142b691e0();
int FUN_142936bcc(void (*callback)());

// src: string sDefaultCellName; registers the game setting and its exit handler.
int RegisterSDefaultCellName() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e9b08);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b691e0);
}
}   // namespace f4m_1429cc240

// @f4 0x1429cc2a0
namespace f4m_1429cc2a0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e9b98[];
void FUN_1400240b0();
void FUN_142b69220();
int FUN_142936bcc(void (*callback)());

// src: string sDefaultCubeMap; registers the game setting and its exit handler.
int RegisterSDefaultCubeMap() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e9b98);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b69220);
}
}   // namespace f4m_1429cc2a0

// @f4 0x1429cc300
namespace f4m_1429cc300 {
extern unsigned char DAT_1459d6d28[];
extern unsigned char DAT_1459d6d38[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b69260();

void FUN_1429cc300()
{
    FUN_141b10fd0(DAT_1459d6d28);
    FUN_141b10d00(DAT_1459d6d38);
    FUN_142936bcc(FUN_142b69260);
}
}   // namespace f4m_1429cc300

// @f4 0x1429cc330
namespace f4m_1429cc330 {
void FUN_140434f60(void* object);
void FUN_142936bcc(void (*callback)());
void FUN_142b692e0();
extern uint64_t DAT_1436e9d10;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429cc330() {
    FUN_140434f60(&DAT_1436e9d10);
    FUN_142936bcc(FUN_142b692e0);
}
}   // namespace f4m_1429cc330

// @f4 0x1429cc350
namespace f4m_1429cc350 {
extern float DAT_1459d6c04;
extern float DAT_142c494e8;
extern float DAT_1459d6c10;

void FUN_1429cc350()
{
	DAT_1459d6c10 = DAT_142c494e8 * DAT_1459d6c04;
}
}   // namespace f4m_1429cc350

// @f4 0x1429cc370
namespace f4m_1429cc370 {
extern float DAT_1436e9b00;
extern float DAT_1459d6c04;

void FUN_1429cc370()
{
    DAT_1459d6c04 = DAT_1436e9b00;
}
}   // namespace f4m_1429cc370

// @f4 0x1429cc390
namespace f4m_1429cc390 {
extern unsigned char DAT_1459d6c50[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b69320();

void FUN_1429cc390()
{
    FUN_1402d1b70(DAT_1459d6c50, "EMSystemTurfLink", 4, "This is the keyword used to link EMS actors to their turf.");
    FUN_142936bcc(FUN_142b69320);
}
}   // namespace f4m_1429cc390

// @f4 0x1429cc3d0
namespace f4m_1429cc3d0 {
extern unsigned char DAT_1459d6bf8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429cc3d0()
{
	FUN_1414a5bf0(DAT_1459d6bf8, 0);
}
}   // namespace f4m_1429cc3d0

// @f4 0x1429cc3e0
namespace f4m_1429cc3e0 {
extern unsigned char DAT_1459d6cc0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b69330();

void FUN_1429cc3e0()
{
    FUN_1402d1b70(DAT_1459d6cc0, "HoursToRespawnCellClearedMult_DO", 0xb, "Global multiplier for the iHoursToRespawnCellCleared GameSetting");
    FUN_142936bcc(FUN_142b69330);
}
}   // namespace f4m_1429cc3e0

// @f4 0x1429cc420
namespace f4m_1429cc420 {
extern unsigned char DAT_1459d6c88[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b69340();

void FUN_1429cc420()
{
    FUN_1402d1b70(DAT_1459d6c88, "HoursToRespawnCellMult_DO", 0xb, "Global multiplier for the iHoursToRespawnCell GameSetting");
    FUN_142936bcc(FUN_142b69340);
}
}   // namespace f4m_1429cc420

// @f4 0x1429cc460
namespace f4m_1429cc460 {
extern int DAT_1459d6d44;

void FUN_1429cc460()
{
    DAT_1459d6d44 = 0;
}
}   // namespace f4m_1429cc460

// @f4 0x1429cc470
namespace f4m_1429cc470 {
extern unsigned char DAT_1459d6c18[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b69350();

void FUN_1429cc470()
{
    FUN_1402d1b70(DAT_1459d6c18, "Skip3DLoadOnVertibird", 4, "Put this keyword on an object to have it skip 3D load during vertibird flights.");
    FUN_142936bcc(FUN_142b69350);
}
}   // namespace f4m_1429cc470

// @f4 0x1429cc630
namespace f4m_1429cc630 {
extern float DAT_1436e9bbc;
extern float DAT_1459d6c00;

void FUN_1429cc630()
{
    DAT_1459d6c00 = 1.0f / DAT_1436e9bbc;
}
}   // namespace f4m_1429cc630

// @f4 0x1429cc6c0
namespace f4m_1429cc6c0 {
extern float DAT_1436e9bbc;
extern float DAT_142c87540;
extern float DAT_1459d6d0c;

void FUN_1429cc6c0()
{
	DAT_1459d6d0c = DAT_142c87540 * DAT_1436e9bbc;
}
}   // namespace f4m_1429cc6c0

// @f4 0x1429cc6e0
namespace f4m_1429cc6e0 {
extern float DAT_1459d6c10;
extern float DAT_1459d6c14;

void FUN_1429cc6e0()
{
    DAT_1459d6c14 = DAT_1459d6c10;
}
}   // namespace f4m_1429cc6e0

// @f4 0x1429cc700
namespace f4m_1429cc700 {
extern float DAT_1459d6c04;
extern float DAT_1459d6c08;

void FUN_1429cc700()
{
    DAT_1459d6c08 = DAT_1459d6c04;
}
}   // namespace f4m_1429cc700

// @f4 0x1429cc720
namespace f4m_1429cc720 {
extern float DAT_1459d6c04;
extern float DAT_1459d6c0c;

void FUN_1429cc720()
{
    DAT_1459d6c0c = DAT_1459d6c04;
}
}   // namespace f4m_1429cc720

// @f4 0x1429cc930
namespace f4m_1429cc930 {
class BSFixedString;

extern BSFixedString DAT_1459d6d10;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b696a0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429cc930()
{
    FUN_141b41d40(&DAT_1459d6d10, "MaxHeightNode");
    FUN_142936bcc(FUN_142b696a0);
}
}   // namespace f4m_1429cc930

// @f4 0x1429cc960
namespace f4m_1429cc960 {
extern unsigned char DAT_1459d6d18[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b696b0();

void FUN_1429cc960()
{
    FUN_141b41d40(DAT_1459d6d18, "Data\\MaxHeights");
    FUN_142936bcc(FUN_142b696b0);
}
}   // namespace f4m_1429cc960

// @f4 0x1429cc990
namespace f4m_1429cc990 {
extern unsigned char DAT_1459d6d20[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b696c0();

void FUN_1429cc990()
{
    FUN_141b41d40(DAT_1459d6d20, "Data\\Vis");
    FUN_142936bcc(FUN_142b696c0);
}
}   // namespace f4m_1429cc990

// @f4 0x1429cc9c0
namespace f4m_1429cc9c0 {
extern unsigned char DAT_1436e9d00[];
void FUN_140151bd0(unsigned char, void*);
void FUN_142936bcc(void (*)());
void FUN_142b696d0();

void FUN_1429cc9c0()
{
    FUN_140151bd0(0x3f, DAT_1436e9d00);
    FUN_142936bcc(FUN_142b696d0);
}
}   // namespace f4m_1429cc9c0

// @f4 0x1429ccb10
namespace f4m_1429ccb10 {
extern "C" float DAT_1459d6c00;
extern "C" float DAT_1459d6d60;
extern "C" float DAT_1459d6d64;
extern "C" float DAT_1459d6d68;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ccb10()
{
    float v = DAT_1459d6c00;
    DAT_1459d6d60 = v;
    DAT_1459d6d64 = v;
    DAT_1459d6d68 = v;
}
}   // namespace f4m_1429ccb10

// @f4 0x1429ccb40
namespace f4m_1429ccb40 {
extern "C" float DAT_1436e9bbc;
extern "C" float DAT_1459d6d50;
extern "C" float DAT_1459d6d54;
extern "C" float DAT_1459d6d58;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ccb40()
{
    float v = DAT_1436e9bbc;
    DAT_1459d6d50 = v;
    DAT_1459d6d54 = v;
    DAT_1459d6d58 = v;
}
}   // namespace f4m_1429ccb40

// @f4 0x1429ccb70
namespace f4m_1429ccb70 {
extern unsigned char DAT_1438cd038[];
void FUN_142b697c0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429ccb70() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b697c0);
}
}   // namespace f4m_1429ccb70

// @f4 0x1429ccba0
namespace f4m_1429ccba0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_1429ccba0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_1429ccba0

// @f4 0x1429ccbb0
namespace f4m_1429ccbb0 {
void FUN_142b69820();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ccbb0()
{
    FUN_142936bcc(FUN_142b69820);
}
}   // namespace f4m_1429ccbb0

// @f4 0x1429ccbc0
namespace f4m_1429ccbc0 {
void FUN_142b69830();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ccbc0()
{
    FUN_142936bcc(FUN_142b69830);
}
}   // namespace f4m_1429ccbc0

// @f4 0x1429ccbd0
namespace f4m_1429ccbd0 {
void FUN_142b69840();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ccbd0()
{
    FUN_142936bcc(FUN_142b69840);
}
}   // namespace f4m_1429ccbd0

// @f4 0x1429ccbe0
namespace f4m_1429ccbe0 {
void FUN_142b69850();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ccbe0()
{
    FUN_142936bcc(FUN_142b69850);
}
}   // namespace f4m_1429ccbe0

// @f4 0x1429ccbf0
namespace f4m_1429ccbf0 {
void FUN_142b69860();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ccbf0()
{
    FUN_142936bcc(FUN_142b69860);
}
}   // namespace f4m_1429ccbf0

// @f4 0x1429ccc00
namespace f4m_1429ccc00 {
void FUN_142b69870();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ccc00()
{
    FUN_142936bcc(FUN_142b69870);
}
}   // namespace f4m_1429ccc00

// @f4 0x1429ccc10
namespace f4m_1429ccc10 {
void FUN_142b69880();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ccc10()
{
    FUN_142936bcc(FUN_142b69880);
}
}   // namespace f4m_1429ccc10

// @f4 0x1429ccc20
namespace f4m_1429ccc20 {
void FUN_142b69890();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ccc20()
{
    FUN_142936bcc(FUN_142b69890);
}
}   // namespace f4m_1429ccc20

// @f4 0x1429ccc30
namespace f4m_1429ccc30 {
extern int DAT_1459d6e44;

void FUN_1429ccc30()
{
    DAT_1459d6e44 = 0;
}
}   // namespace f4m_1429ccc30

// @f4 0x1429ccc40
namespace f4m_1429ccc40 {
extern int DAT_1459d6e3c;

void FUN_1429ccc40()
{
    DAT_1459d6e3c = 0;
}
}   // namespace f4m_1429ccc40

// @f4 0x1429ccc50
namespace f4m_1429ccc50 {
extern float DAT_1459d6e14;
extern float DAT_142c494e8;
extern float DAT_1459d6e28;

void FUN_1429ccc50()
{
	DAT_1459d6e28 = DAT_142c494e8 * DAT_1459d6e14;
}
}   // namespace f4m_1429ccc50

// @f4 0x1429ccc70
namespace f4m_1429ccc70 {
extern float DAT_1436e9fd8;
extern float DAT_1459d6e14;

void FUN_1429ccc70()
{
    DAT_1459d6e14 = DAT_1436e9fd8;
}
}   // namespace f4m_1429ccc70

// @f4 0x1429ccc90
namespace f4m_1429ccc90 {
extern unsigned char DAT_1459d6e18[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429ccc90()
{
	FUN_1414a5bf0(DAT_1459d6e18, 0);
}
}   // namespace f4m_1429ccc90

// @f4 0x1429ccca0
namespace f4m_1429ccca0 {
void FUN_142b698a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ccca0()
{
    FUN_142936bcc(FUN_142b698a0);
}
}   // namespace f4m_1429ccca0

// @f4 0x1429cccb0
namespace f4m_1429cccb0 {
void FUN_142b698b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cccb0()
{
    FUN_142936bcc(FUN_142b698b0);
}
}   // namespace f4m_1429cccb0

// @f4 0x1429cccc0
namespace f4m_1429cccc0 {
extern unsigned char DAT_1459d6e30[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b698c0();

void FUN_1429cccc0()
{
    FUN_141b41d40(DAT_1459d6e30, "NCL");
    FUN_142936bcc(FUN_142b698c0);
}
}   // namespace f4m_1429cccc0

// @f4 0x1429cccf0
namespace f4m_1429cccf0 {
extern float DAT_1436e9fe0;
extern float DAT_1459d6e10;

float FUN_1429cccf0()
{
    DAT_1459d6e10 = 1.0f / DAT_1436e9fe0;
    return 1.0f / DAT_1436e9fe0;
}
}   // namespace f4m_1429cccf0

// @f4 0x1429ccd10
namespace f4m_1429ccd10 {
extern float DAT_1459d6e28;
extern float DAT_1459d6e2c;

void FUN_1429ccd10()
{
    DAT_1459d6e2c = DAT_1459d6e28;
}
}   // namespace f4m_1429ccd10

// @f4 0x1429ccd30
namespace f4m_1429ccd30 {
extern float DAT_1459d6e14;
extern float DAT_1459d6e20;

void FUN_1429ccd30()
{
    DAT_1459d6e20 = DAT_1459d6e14;
}
}   // namespace f4m_1429ccd30

// @f4 0x1429ccd50
namespace f4m_1429ccd50 {
extern float DAT_1459d6e14;
extern float DAT_1459d6e24;

void FUN_1429ccd50()
{
    DAT_1459d6e24 = DAT_1459d6e14;
}
}   // namespace f4m_1429ccd50

// @f4 0x1429ccd70
namespace f4m_1429ccd70 {
extern "C" float DAT_1459d6e10;
extern "C" float DAT_1459d6e60;
extern "C" float DAT_1459d6e64;
extern "C" float DAT_1459d6e68;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ccd70()
{
    float v = DAT_1459d6e10;
    DAT_1459d6e60 = v;
    DAT_1459d6e64 = v;
    DAT_1459d6e68 = v;
}
}   // namespace f4m_1429ccd70

// @f4 0x1429ccda0
namespace f4m_1429ccda0 {
extern "C" float DAT_1436e9fe0;
extern "C" float DAT_1459d6e50;
extern "C" float DAT_1459d6e54;
extern "C" float DAT_1459d6e58;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ccda0()
{
    float v = DAT_1436e9fe0;
    DAT_1459d6e50 = v;
    DAT_1459d6e54 = v;
    DAT_1459d6e58 = v;
}
}   // namespace f4m_1429ccda0

// @f4 0x1429ccdd0
namespace f4m_1429ccdd0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b698d0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429ccdd0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b698d0);
}
}   // namespace f4m_1429ccdd0

// @f4 0x1429cce00
namespace f4m_1429cce00 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_1429cce00()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_1429cce00

// @f4 0x1429cce10
namespace f4m_1429cce10 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429cce10()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_1429cce10

// @f4 0x1429cce60
namespace f4m_1429cce60 {
void FUN_142b69930();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cce60()
{
    FUN_142936bcc(FUN_142b69930);
}
}   // namespace f4m_1429cce60

// @f4 0x1429cce70
namespace f4m_1429cce70 {
void FUN_142b69940();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cce70()
{
    FUN_142936bcc(FUN_142b69940);
}
}   // namespace f4m_1429cce70

// @f4 0x1429cce80
namespace f4m_1429cce80 {
void FUN_142b69950();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cce80()
{
    FUN_142936bcc(FUN_142b69950);
}
}   // namespace f4m_1429cce80

// @f4 0x1429cce90
namespace f4m_1429cce90 {
void FUN_142b69960();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cce90()
{
    FUN_142936bcc(FUN_142b69960);
}
}   // namespace f4m_1429cce90

// @f4 0x1429ccea0
namespace f4m_1429ccea0 {
void FUN_142b69970();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ccea0()
{
    FUN_142936bcc(FUN_142b69970);
}
}   // namespace f4m_1429ccea0

// @f4 0x1429cceb0
namespace f4m_1429cceb0 {
void FUN_142b69980();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cceb0()
{
    FUN_142936bcc(FUN_142b69980);
}
}   // namespace f4m_1429cceb0

// @f4 0x1429ccec0
namespace f4m_1429ccec0 {
void FUN_142b69990();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ccec0()
{
    FUN_142936bcc(FUN_142b69990);
}
}   // namespace f4m_1429ccec0

// @f4 0x1429cced0
namespace f4m_1429cced0 {
void FUN_142b699a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cced0()
{
    FUN_142936bcc(FUN_142b699a0);
}
}   // namespace f4m_1429cced0

// @f4 0x1429ccee0
namespace f4m_1429ccee0 {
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
extern Setting DAT_1436ea130;   // INISetting "bPrimitivesOn"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b699b0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bPrimitivesOn": registers it with the INISettingCollection.
// src: STRING "bPrimitivesOn" (the key of the setting at DAT_1436ea130)
void InitINISetting_bPrimitivesOn()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436ea130);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b699b0);
}
}   // namespace f4m_1429ccee0

// @f4 0x1429ccf40
namespace f4m_1429ccf40 {
class BSFixedString;

extern BSFixedString DAT_1459d7480;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b699f0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429ccf40()
{
    FUN_141b41d40(&DAT_1459d7480, "CurrentPlane");
    FUN_142936bcc(FUN_142b699f0);
}
}   // namespace f4m_1429ccf40

// @f4 0x1429ccf70
namespace f4m_1429ccf70 {
extern unsigned char DAT_1459d7498[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b69a00();

void FUN_1429ccf70()
{
    FUN_1402d1b70(DAT_1459d7498, "ActivationBlockedKeywordObject", 4, "Activation is blocked if the reference has this keyword.");
    FUN_142936bcc(FUN_142b69a00);
}
}   // namespace f4m_1429ccf70

// @f4 0x1429ccfb0
namespace f4m_1429ccfb0 {
extern unsigned char DAT_1459d7050[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b69a60();

void FUN_1429ccfb0()
{
    FUN_1402d1b70(DAT_1459d7050, "BobbleheadKeyword_DO", 4, "Keyword designating a bobblehead");
    FUN_142936bcc(FUN_142b69a60);
}
}   // namespace f4m_1429ccfb0

// @f4 0x1429ccff0
namespace f4m_1429ccff0 {
extern float DAT_1459d6ffc;
extern float DAT_142c494e8;
extern float DAT_1459d7008;

void FUN_1429ccff0()
{
	DAT_1459d7008 = DAT_142c494e8 * DAT_1459d6ffc;
}
}   // namespace f4m_1429ccff0
