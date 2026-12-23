// src/f4staging/f4blk_1429d0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1429da010
namespace f4m_1429da010 {
extern float DAT_1459db840;
extern float DAT_1459db890;
extern float DAT_1459db894;
extern float DAT_1459db898;

void FUN_1429da010()
{
	DAT_1459db890 = DAT_1459db840;
	DAT_1459db894 = DAT_1459db840;
	DAT_1459db898 = DAT_1459db840;
}
}   // namespace f4m_1429da010

// @f4 0x1429da040
namespace f4m_1429da040 {
extern float DAT_143718918;
extern float DAT_1459db880;
extern float DAT_1459db884;
extern float DAT_1459db888;

void FUN_1429da040()
{
	DAT_1459db880 = DAT_143718918;
	DAT_1459db884 = DAT_143718918;
	DAT_1459db888 = DAT_143718918;
}
}   // namespace f4m_1429da040

// @f4 0x1429da070
namespace f4m_1429da070 {
class RefObject;

struct Entry
{
    RefObject* object;
    uint64_t unk08;
};

extern Entry DAT_1438cd038[0x200000];

void FUN_142b707e0();
int FUN_142936bcc(void (*func)());

// Static initializer: clears the object pointer of every entry in a 0x200000-entry
// table (count-down construction loop), then registers the table's destructor at exit.
void FUN_1429da070()
{
    int remaining = 0x1fffff;
    Entry* entry = DAT_1438cd038;
    do
    {
        entry->object = 0;
        ++entry;
    } while (--remaining >= 0);
    FUN_142936bcc(FUN_142b707e0);
}
}   // namespace f4m_1429da070

// @f4 0x1429da0a0
namespace f4m_1429da0a0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429da0a0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429da0a0

// @f4 0x1429da0b0
namespace f4m_1429da0b0 {
extern uint8_t DAT_142b70840;
void* FUN_142936bcc(void*);

void* FUN_1429da0b0(void) {
    return FUN_142936bcc(&DAT_142b70840);
}
}   // namespace f4m_1429da0b0

// @f4 0x1429da0c0
namespace f4m_1429da0c0 {
extern uint8_t DAT_142b70850;
void* FUN_142936bcc(void*);

void* FUN_1429da0c0(void) {
    return FUN_142936bcc(&DAT_142b70850);
}
}   // namespace f4m_1429da0c0

// @f4 0x1429da0d0
namespace f4m_1429da0d0 {
extern uint8_t DAT_142b70860;
void* FUN_142936bcc(void*);

void* FUN_1429da0d0(void) {
    return FUN_142936bcc(&DAT_142b70860);
}
}   // namespace f4m_1429da0d0

// @f4 0x1429da0e0
namespace f4m_1429da0e0 {
extern uint8_t DAT_142b70870;
void* FUN_142936bcc(void*);

void* FUN_1429da0e0(void) {
    return FUN_142936bcc(&DAT_142b70870);
}
}   // namespace f4m_1429da0e0

// @f4 0x1429da0f0
namespace f4m_1429da0f0 {
extern uint8_t DAT_142b70880;
void* FUN_142936bcc(void*);

void* FUN_1429da0f0(void) {
    return FUN_142936bcc(&DAT_142b70880);
}
}   // namespace f4m_1429da0f0

// @f4 0x1429da100
namespace f4m_1429da100 {
extern float DAT_1459db8b0;
extern float DAT_142c494e8;
extern float DAT_1459db8bc;

void FUN_1429da100()
{
	DAT_1459db8bc = DAT_142c494e8 * DAT_1459db8b0;
}
}   // namespace f4m_1429da100

// @f4 0x1429da120
namespace f4m_1429da120 {
extern float DAT_143718a80;
extern float DAT_1459db8b0;

void FUN_1429da120()
{
    DAT_1459db8b0 = DAT_143718a80;
}
}   // namespace f4m_1429da120

// @f4 0x1429da140
namespace f4m_1429da140 {
extern unsigned char DAT_1459db8a8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429da140()
{
	FUN_1414a5bf0(DAT_1459db8a8, 0);
}
}   // namespace f4m_1429da140

// @f4 0x1429da150
namespace f4m_1429da150 {
extern float DAT_143718ab4;
extern float DAT_1459db8c4;

void FUN_1429da150()
{
    DAT_1459db8c4 = 1.0f / DAT_143718ab4;
}
}   // namespace f4m_1429da150

// @f4 0x1429da170
namespace f4m_1429da170 {
extern float DAT_1459db8bc;
extern float DAT_1459db8c0;

void FUN_1429da170()
{
    DAT_1459db8c0 = DAT_1459db8bc;
}
}   // namespace f4m_1429da170

// @f4 0x1429da190
namespace f4m_1429da190 {
extern float DAT_1459db8b0;
extern float DAT_1459db8b4;

void FUN_1429da190()
{
    DAT_1459db8b4 = DAT_1459db8b0;
}
}   // namespace f4m_1429da190

// @f4 0x1429da1b0
namespace f4m_1429da1b0 {
extern float DAT_1459db8b0;
extern float DAT_1459db8b8;

void FUN_1429da1b0()
{
    DAT_1459db8b8 = DAT_1459db8b0;
}
}   // namespace f4m_1429da1b0

// @f4 0x1429da1d0
namespace f4m_1429da1d0 {
extern float DAT_1459db8c4;
extern float DAT_1459db8e0;
extern float DAT_1459db8e4;
extern float DAT_1459db8e8;

void FUN_1429da1d0()
{
	DAT_1459db8e0 = DAT_1459db8c4;
	DAT_1459db8e4 = DAT_1459db8c4;
	DAT_1459db8e8 = DAT_1459db8c4;
}
}   // namespace f4m_1429da1d0

// @f4 0x1429da200
namespace f4m_1429da200 {
extern float DAT_143718ab4;
extern float DAT_1459db8d0;
extern float DAT_1459db8d4;
extern float DAT_1459db8d8;

void FUN_1429da200()
{
	DAT_1459db8d0 = DAT_143718ab4;
	DAT_1459db8d4 = DAT_143718ab4;
	DAT_1459db8d8 = DAT_143718ab4;
}
}   // namespace f4m_1429da200

// @f4 0x1429da230
namespace f4m_1429da230 {
extern unsigned char DAT_1438cd038[];
void FUN_142b70890();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429da230() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b70890);
}
}   // namespace f4m_1429da230

// @f4 0x1429da260
namespace f4m_1429da260 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429da260(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429da260

// @f4 0x1429da270
namespace f4m_1429da270 {
extern uint8_t DAT_142b708f0;
void* FUN_142936bcc(void*);

void* FUN_1429da270(void) {
    return FUN_142936bcc(&DAT_142b708f0);
}
}   // namespace f4m_1429da270

// @f4 0x1429da280
namespace f4m_1429da280 {
extern uint8_t DAT_142b70900;
void* FUN_142936bcc(void*);

void* FUN_1429da280(void) {
    return FUN_142936bcc(&DAT_142b70900);
}
}   // namespace f4m_1429da280

// @f4 0x1429da290
namespace f4m_1429da290 {
extern unsigned char DAT_1459db8f0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429da290()
{
	FUN_1414a5bf0(DAT_1459db8f0, 0);
}
}   // namespace f4m_1429da290

// @f4 0x1429da370
namespace f4m_1429da370 {
extern unsigned char DAT_1459db900[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429da370()
{
	FUN_1414a5bf0(DAT_1459db900, 0);
}
}   // namespace f4m_1429da370

// @f4 0x1429da380
namespace f4m_1429da380 {
extern unsigned char DAT_1438cd038[];
void FUN_142b709d0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429da380() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b709d0);
}
}   // namespace f4m_1429da380

// @f4 0x1429da3b0
namespace f4m_1429da3b0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429da3b0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429da3b0

// @f4 0x1429da3c0
namespace f4m_1429da3c0 {
extern uint8_t DAT_142b70a30;
void* FUN_142936bcc(void*);

void* FUN_1429da3c0(void) {
    return FUN_142936bcc(&DAT_142b70a30);
}
}   // namespace f4m_1429da3c0

// @f4 0x1429da3d0
namespace f4m_1429da3d0 {
extern uint8_t DAT_142b70a40;
void* FUN_142936bcc(void*);

void* FUN_1429da3d0(void) {
    return FUN_142936bcc(&DAT_142b70a40);
}
}   // namespace f4m_1429da3d0

// @f4 0x1429da3e0
namespace f4m_1429da3e0 {
extern uint8_t DAT_142b70a50;
void* FUN_142936bcc(void*);

void* FUN_1429da3e0(void) {
    return FUN_142936bcc(&DAT_142b70a50);
}
}   // namespace f4m_1429da3e0

// @f4 0x1429da3f0
namespace f4m_1429da3f0 {
extern uint8_t DAT_142b70a60;
void* FUN_142936bcc(void*);

void* FUN_1429da3f0(void) {
    return FUN_142936bcc(&DAT_142b70a60);
}
}   // namespace f4m_1429da3f0

// @f4 0x1429da400
namespace f4m_1429da400 {
struct Vector_1429da400 {
    float x;
    float y;
    float z;
};
extern Vector_1429da400 DAT_1438487c0;
extern Vector_1429da400 DAT_1459db948;

// Stores the negation of the vector at 0x1438487c0 at 0x1459db948.
void FUN_1429da400()
{
    DAT_1459db948.x = -DAT_1438487c0.x;
    DAT_1459db948.y = -DAT_1438487c0.y;
    DAT_1459db948.z = -DAT_1438487c0.z;
}
}   // namespace f4m_1429da400

// @f4 0x1429da450
namespace f4m_1429da450 {
extern unsigned char DAT_1459db928[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429da450()
{
	FUN_1414a5bf0(DAT_1459db928, 0);
}
}   // namespace f4m_1429da450

// @f4 0x1429da460
namespace f4m_1429da460 {
extern unsigned char DAT_1459db940;
void FUN_142936bcc(void (*)());
void FUN_142b70a70();

void FUN_1429da460()
{
    DAT_1459db940 = (DAT_1459db940 & 0xec) | 0x2c;
    FUN_142936bcc(FUN_142b70a70);
}
}   // namespace f4m_1429da460

// @f4 0x1429da480
namespace f4m_1429da480 {
extern float DAT_143718b88;
extern float DAT_1459db930;

float FUN_1429da480()
{
    DAT_1459db930 = 1.0f / DAT_143718b88;
    return 1.0f / DAT_143718b88;
}
}   // namespace f4m_1429da480

// @f4 0x1429da510
namespace f4m_1429da510 {
extern float DAT_1459db930;
extern float DAT_1459db970;
extern float DAT_1459db974;
extern float DAT_1459db978;

void FUN_1429da510()
{
	DAT_1459db970 = DAT_1459db930;
	DAT_1459db974 = DAT_1459db930;
	DAT_1459db978 = DAT_1459db930;
}
}   // namespace f4m_1429da510

// @f4 0x1429da540
namespace f4m_1429da540 {
extern float DAT_143718b88;
extern float DAT_1459db960;
extern float DAT_1459db964;
extern float DAT_1459db968;

void FUN_1429da540()
{
	DAT_1459db960 = DAT_143718b88;
	DAT_1459db964 = DAT_143718b88;
	DAT_1459db968 = DAT_143718b88;
}
}   // namespace f4m_1429da540

// @f4 0x1429da570
namespace f4m_1429da570 {
extern unsigned char DAT_1438cd038[];
void FUN_142b70ac0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429da570() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b70ac0);
}
}   // namespace f4m_1429da570

// @f4 0x1429da5a0
namespace f4m_1429da5a0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429da5a0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429da5a0

// @f4 0x1429da5b0
namespace f4m_1429da5b0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429da5b0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_1429da5b0

// @f4 0x1429da600
namespace f4m_1429da600 {
extern uint8_t DAT_142b70b20;
void* FUN_142936bcc(void*);

void* FUN_1429da600(void) {
    return FUN_142936bcc(&DAT_142b70b20);
}
}   // namespace f4m_1429da600

// @f4 0x1429da610
namespace f4m_1429da610 {
extern uint8_t DAT_142b70b30;
void* FUN_142936bcc(void*);

void* FUN_1429da610(void) {
    return FUN_142936bcc(&DAT_142b70b30);
}
}   // namespace f4m_1429da610

// @f4 0x1429da620
namespace f4m_1429da620 {
extern uint8_t DAT_142b70b40;
void* FUN_142936bcc(void*);

void* FUN_1429da620(void) {
    return FUN_142936bcc(&DAT_142b70b40);
}
}   // namespace f4m_1429da620

// @f4 0x1429da630
namespace f4m_1429da630 {
extern uint8_t DAT_142b70b50;
void* FUN_142936bcc(void*);

void* FUN_1429da630(void) {
    return FUN_142936bcc(&DAT_142b70b50);
}
}   // namespace f4m_1429da630

// @f4 0x1429da640
namespace f4m_1429da640 {
extern uint8_t DAT_142b70b60;
void* FUN_142936bcc(void*);

void* FUN_1429da640(void) {
    return FUN_142936bcc(&DAT_142b70b60);
}
}   // namespace f4m_1429da640

// @f4 0x1429da650
namespace f4m_1429da650 {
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

extern Setting DAT_143718bf8;
void SettingDestructor_fDaytimeColorExtension();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fDaytimeColorExtension"
void InitGameSetting_fDaytimeColorExtension()
{
    GameSettingCollection::Register(&DAT_143718bf8, 0.5f);
    FUN_142936bcc(SettingDestructor_fDaytimeColorExtension);
}
}   // namespace f4m_1429da650

// @f4 0x1429da6c0
namespace f4m_1429da6c0 {
extern uint8_t DAT_142b70bb0;
void* FUN_142936bcc(void*);

void* FUN_1429da6c0(void) {
    return FUN_142936bcc(&DAT_142b70bb0);
}
}   // namespace f4m_1429da6c0

// @f4 0x1429da6d0
namespace f4m_1429da6d0 {
extern float DAT_1459db99c;
extern float DAT_142c494e8;
extern float DAT_1459db9a8;

void FUN_1429da6d0()
{
	DAT_1459db9a8 = DAT_142c494e8 * DAT_1459db99c;
}
}   // namespace f4m_1429da6d0

// @f4 0x1429da6f0
namespace f4m_1429da6f0 {
extern float DAT_143718bf4;
extern float DAT_1459db99c;

void FUN_1429da6f0()
{
    DAT_1459db99c = DAT_143718bf4;
}
}   // namespace f4m_1429da6f0

// @f4 0x1429da710
namespace f4m_1429da710 {
extern unsigned char DAT_1459db990[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429da710()
{
	FUN_1414a5bf0(DAT_1459db990, 0);
}
}   // namespace f4m_1429da710

// @f4 0x1429da720
namespace f4m_1429da720 {
extern unsigned char DAT_1459db9b0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b70bc0();

void FUN_1429da720()
{
    FUN_1402d1b70(DAT_1459db9b0, "VertibirdWeather_DO", 0x39, "Weather override for when the player is riding a Vertibird.");
    FUN_142936bcc(FUN_142b70bc0);
}
}   // namespace f4m_1429da720

// @f4 0x1429da820
namespace f4m_1429da820 {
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
extern Setting DAT_143718f40;   // INIPrefSetting "bPrecipitationOcclusion:Display"
void FUN_14010a0a0();   // creates the INIPrefSettingCollection singleton on first use
void FUN_142b70c50();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "bPrecipitationOcclusion:Display": registers it with the INIPrefSettingCollection.
// src: STRING "bPrecipitationOcclusion:Display" (the key of the setting at DAT_143718f40)
void InitINIPrefSetting_bPrecipitationOcclusion_Display()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    DAT_145b5be58->Add(&DAT_143718f40);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b70c50);
}
}   // namespace f4m_1429da820

// @f4 0x1429daa40
namespace f4m_1429daa40 {
extern float DAT_143718c1c;
extern float DAT_1459db998;

float FUN_1429daa40()
{
    DAT_1459db998 = 1.0f / DAT_143718c1c;
    return 1.0f / DAT_143718c1c;
}
}   // namespace f4m_1429daa40

// @f4 0x1429daa60
namespace f4m_1429daa60 {
extern float DAT_143718e58;
extern float DAT_1459db9e8;

float FUN_1429daa60()
{
    DAT_1459db9e8 = 1.0f / DAT_143718e58;
    return 1.0f / DAT_143718e58;
}
}   // namespace f4m_1429daa60

// @f4 0x1429dad20
namespace f4m_1429dad20 {
extern float DAT_1459db9a8;
extern float DAT_1459db9ac;

void FUN_1429dad20()
{
    DAT_1459db9ac = DAT_1459db9a8;
}
}   // namespace f4m_1429dad20

// @f4 0x1429daf70
namespace f4m_1429daf70 {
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

extern Setting DAT_143718d78;
void SettingDestructor_fSecundaZOffset();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fSecundaZOffset"
void InitGameSetting_fSecundaZOffset()
{
    GameSettingCollection::Register(&DAT_143718d78, 50.0f);
    FUN_142936bcc(SettingDestructor_fSecundaZOffset);
}
}   // namespace f4m_1429daf70
