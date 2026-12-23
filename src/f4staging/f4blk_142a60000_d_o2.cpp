// src/f4staging/f4blk_142a60000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142a6d000
namespace f4m_142a6d000 {
extern float DAT_145a58970;
extern float DAT_145a589c0;
extern float DAT_145a589c4;
extern float DAT_145a589c8;

// Fills three global settings from one at startup.
void FUN_142a6d000()
{
    DAT_145a589c0 = DAT_145a58970;
    DAT_145a589c4 = DAT_145a58970;
    DAT_145a589c8 = DAT_145a58970;
}
}   // namespace f4m_142a6d000

// @f4 0x142a6d030
namespace f4m_142a6d030 {
extern float DAT_14374c508;
extern float DAT_145a589b0;
extern float DAT_145a589b4;
extern float DAT_145a589b8;

// Fills three global settings from one at startup.
void FUN_142a6d030()
{
    DAT_145a589b0 = DAT_14374c508;
    DAT_145a589b4 = DAT_14374c508;
    DAT_145a589b8 = DAT_14374c508;
}
}   // namespace f4m_142a6d030

// @f4 0x142a6d060
namespace f4m_142a6d060 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc2de0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a6d060() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc2de0);
}
}   // namespace f4m_142a6d060

// @f4 0x142a6d090
namespace f4m_142a6d090 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_142a6d090(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a6d090

// @f4 0x142a6d0a0
namespace f4m_142a6d0a0 {
extern uint8_t DAT_142bc2e40;
void* FUN_142936bcc(void*);

void* FUN_142a6d0a0(void) {
    return FUN_142936bcc(&DAT_142bc2e40);
}
}   // namespace f4m_142a6d0a0

// @f4 0x142a6d0b0
namespace f4m_142a6d0b0 {
extern uint8_t DAT_142bc2e50;
void* FUN_142936bcc(void*);

void* FUN_142a6d0b0(void) {
    return FUN_142936bcc(&DAT_142bc2e50);
}
}   // namespace f4m_142a6d0b0

// @f4 0x142a6d0c0
namespace f4m_142a6d0c0 {
extern uint8_t DAT_142bc2e60;
void* FUN_142936bcc(void*);

void* FUN_142a6d0c0(void) {
    return FUN_142936bcc(&DAT_142bc2e60);
}
}   // namespace f4m_142a6d0c0

// @f4 0x142a6d0d0
namespace f4m_142a6d0d0 {
extern unsigned char DAT_145a589d8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a6d0d0()
{
	FUN_1414a5bf0(DAT_145a589d8, 0);
}
}   // namespace f4m_142a6d0d0

// @f4 0x142a6d150
namespace f4m_142a6d150 {
extern unsigned char DAT_145a58c78[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2ec0();

void FUN_142a6d150()
{
    FUN_1402d1b70(DAT_145a58c78, "DefaultCategorySnapshot_DO", 0x98, "The SoundCategorySnapshot to use when no others are set.");
    FUN_142936bcc(FUN_142bc2ec0);
}
}   // namespace f4m_142a6d150

// @f4 0x142a6d190
namespace f4m_142a6d190 {
extern unsigned char DAT_145a58bd0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2ed0();

void FUN_142a6d190()
{
    FUN_1402d1b70(DAT_145a58bd0, "HolotapeSoundCategory_DO", 0x86, "The SoundCategory to use for holotape voice sounds.");
    FUN_142936bcc(FUN_142bc2ed0);
}
}   // namespace f4m_142a6d190

// @f4 0x142a6d1d0
namespace f4m_142a6d1d0 {
extern unsigned char DAT_145a58c08[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2ee0();

void FUN_142a6d1d0()
{
    FUN_1402d1b70(DAT_145a58c08, "MainMenuSoundCategory_DO", 0x86, "The SoundCategory to use for UI SFX in the Main Menu. (Category on the Descriptor used elsewhere.)");
    FUN_142936bcc(FUN_142bc2ee0);
}
}   // namespace f4m_142a6d1d0

// @f4 0x142a6d210
namespace f4m_142a6d210 {
extern unsigned char DAT_145a58e38[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2ef0();

void FUN_142a6d210()
{
    FUN_1402d1b70(DAT_145a58e38, "PipboyHolotapeOutputModel_DO", 0x87, "The output model to apply to sounds coming out of the Pipboy holotape player.");
    FUN_142936bcc(FUN_142bc2ef0);
}
}   // namespace f4m_142a6d210

// @f4 0x142a6d250
namespace f4m_142a6d250 {
extern unsigned char DAT_145a58dc8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2f00();

void FUN_142a6d250()
{
    FUN_1402d1b70(DAT_145a58dc8, "PipboyMusicOutputModel_DO", 0x87, "The output model to apply to music coming out of the Pipboy radio.");
    FUN_142936bcc(FUN_142bc2f00);
}
}   // namespace f4m_142a6d250

// @f4 0x142a6d290
namespace f4m_142a6d290 {
extern unsigned char DAT_145a58b28[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2f10();

void FUN_142a6d290()
{
    FUN_1402d1b70(DAT_145a58b28, "PipboyRadioCategory_DO", 0x86, "The SoundCategory to use for radio sounds that come from the Pipboy radio.");
    FUN_142936bcc(FUN_142bc2f10);
}
}   // namespace f4m_142a6d290

// @f4 0x142a6d2d0
namespace f4m_142a6d2d0 {
extern unsigned char DAT_145a58e00[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2f20();

void FUN_142a6d2d0()
{
    FUN_1402d1b70(DAT_145a58e00, "PipboyVoiceOutputModel_DO", 0x87, "The output model to apply to voices coming out of the Pipboy radio.");
    FUN_142936bcc(FUN_142bc2f20);
}
}   // namespace f4m_142a6d2d0

// @f4 0x142a6d310
namespace f4m_142a6d310 {
extern unsigned char DAT_145a58ee0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2f30();

void FUN_142a6d310()
{
    FUN_1402d1b70(DAT_145a58ee0, "Player1stOtherOutputModel_DO", 0x87, "The output model to apply to player-emitted sound effects (footsteps, weapon sounds, etc...) when in 1st person.");
    FUN_142936bcc(FUN_142bc2f30);
}
}   // namespace f4m_142a6d310

// @f4 0x142a6d350
namespace f4m_142a6d350 {
extern unsigned char DAT_145a58e70[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2f40();

void FUN_142a6d350()
{
    FUN_1402d1b70(DAT_145a58e70, "Player1stVoiceOutputModel_DO", 0x87, "The output model to apply to the player's voice lines when in 1st person.");
    FUN_142936bcc(FUN_142bc2f40);
}
}   // namespace f4m_142a6d350

// @f4 0x142a6d390
namespace f4m_142a6d390 {
extern unsigned char DAT_145a58f18[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2f50();

void FUN_142a6d390()
{
    FUN_1402d1b70(DAT_145a58f18, "Player3rdOtherOutputModel_DO", 0x87, "The output model to apply to player-emitted sound effects (footsteps, weapon sounds, etc...) when in 3rd person.");
    FUN_142936bcc(FUN_142bc2f50);
}
}   // namespace f4m_142a6d390

// @f4 0x142a6d3d0
namespace f4m_142a6d3d0 {
extern unsigned char DAT_145a58ea8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2f60();

void FUN_142a6d3d0()
{
    FUN_1402d1b70(DAT_145a58ea8, "Player3rdVoiceOutputModel_DO", 0x87, "The output model to apply to the player's voice lines when in 3rd person.");
    FUN_142936bcc(FUN_142bc2f60);
}
}   // namespace f4m_142a6d3d0

// @f4 0x142a6d410
namespace f4m_142a6d410 {
extern unsigned char DAT_145a58ce8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2f70();

void FUN_142a6d410()
{
    FUN_1402d1b70(DAT_145a58ce8, "PlayerSoundKeyword_DO", 4, "The sound-type keyword associated with player-fired weapons (used for determining audio).");
    FUN_142936bcc(FUN_142bc2f70);
}
}   // namespace f4m_142a6d410

// @f4 0x142a6d450
namespace f4m_142a6d450 {
extern unsigned char DAT_145a58f50[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2f80();

void FUN_142a6d450()
{
    FUN_1402d1b70(DAT_145a58f50, "PlayerVoiceHelmetReverb_DO", 0x8a, "The reverb type to apply to the player's voice when wearing Power Armor in 1st person.");
    FUN_142936bcc(FUN_142bc2f80);
}
}   // namespace f4m_142a6d450

// @f4 0x142a6d490
namespace f4m_142a6d490 {
struct DefaultObjectDefinition;

extern DefaultObjectDefinition DAT_145a58b98;
extern const char DAT_142d06838[];
extern void DAT_142bc2f90();

void FUN_1402d1b70(DefaultObjectDefinition* definition, const char* key,
                   uint8_t formType, const char* description);
int FUN_142936bcc(void (*cleanup)());

int FUN_142a6d490()
{
    FUN_1402d1b70(&DAT_145a58b98, "PlayerVoiceSoundCategory_DO", 0x86, DAT_142d06838);
    return FUN_142936bcc(DAT_142bc2f90);
}
}   // namespace f4m_142a6d490

// @f4 0x142a6d4d0
namespace f4m_142a6d4d0 {
extern unsigned char DAT_145a58d20[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2fa0();

void FUN_142a6d4d0()
{
    FUN_1402d1b70(DAT_145a58d20, "PowerArmorHelmetEffect_DO", 0x95, "The audio effect chain to apply to voices coming out of a power armor helmet.");
    FUN_142936bcc(FUN_142bc2fa0);
}
}   // namespace f4m_142a6d4d0

// @f4 0x142a6d510
namespace f4m_142a6d510 {
extern unsigned char DAT_145a58d58[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2fb0();

void FUN_142a6d510()
{
    FUN_1402d1b70(DAT_145a58d58, "PowerArmorHelmetEffectFP_DO", 0x95, "The audio effect chain to apply to the player's voice when in 1st person with a PA helmet.");
    FUN_142936bcc(FUN_142bc2fb0);
}
}   // namespace f4m_142a6d510

// @f4 0x142a6d550
namespace f4m_142a6d550 {
extern unsigned char DAT_145a58cb0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2fc0();

void FUN_142a6d550()
{
    FUN_1402d1b70(DAT_145a58cb0, "RadioMusicOverride_DO", 0x71, "The (probably silent) MusicType that is pushed to the Music Stack when the Pipboy radio is enabled.");
    FUN_142936bcc(FUN_142bc2fc0);
}
}   // namespace f4m_142a6d550

// @f4 0x142a6d590
namespace f4m_142a6d590 {
extern unsigned char DAT_145a58ab8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2fd0();

void FUN_142a6d590()
{
    FUN_1402d1b70(DAT_145a58ab8, "RadioOffSD_DO", 0x84, "The sound to play when turning a radio off.");
    FUN_142936bcc(FUN_142bc2fd0);
}
}   // namespace f4m_142a6d590

// @f4 0x142a6d5d0
namespace f4m_142a6d5d0 {
extern unsigned char DAT_145a58a80[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2fe0();

void FUN_142a6d5d0()
{
    FUN_1402d1b70(DAT_145a58a80, "RadioOnSD_DO", 0x84, "The sound to play when turning a radio on.");
    FUN_142936bcc(FUN_142bc2fe0);
}
}   // namespace f4m_142a6d5d0

// @f4 0x142a6d610
namespace f4m_142a6d610 {
extern unsigned char DAT_145a58a48[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2ff0();

void FUN_142a6d610()
{
    FUN_1402d1b70(DAT_145a58a48, "RadioStaticSD_DO", 0x84, "The sound to use for radio static.");
    FUN_142936bcc(FUN_142bc2ff0);
}
}   // namespace f4m_142a6d610

// @f4 0x142a6d650
namespace f4m_142a6d650 {
extern unsigned char DAT_145a58a20[];
extern unsigned char DAT_145a58a30[];
extern void* DAT_145a58a38;
extern void* DAT_145a58a40;
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc3000();

void FUN_142a6d650()
{
    FUN_141b10fd0(DAT_145a58a20);
    FUN_141b10d00(DAT_145a58a30);
    DAT_145a58a38 = 0;
    DAT_145a58a40 = 0;
    FUN_142936bcc(FUN_142bc3000);
}
}   // namespace f4m_142a6d650

// @f4 0x142a6d690
namespace f4m_142a6d690 {
struct MemoryManager;

// One slot of a scatter table: a 16-byte key/value pair and the chain link.
struct ScatterTableEntry {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

// Open-addressed hash table with chained collisions.  src: modding community (BSTScatterTable layout)
struct ScatterTable {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
    uint64_t unk20;
    ScatterTableEntry* entries;
};

extern ScatterTable DAT_14374c608;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
int FUN_142936bcc(void (*function)());
void FUN_142bc30b0();

// Start-up construction of a global scatter table: rounds the initial capacity of 0x1000 up to a power of two,
// allocates the slots, clears their chain links and registers the table's destructor to run at exit.
void FUN_142a6d690()
{
    uint32_t capacity = 1;
    uint32_t shifts = 31;
    while (capacity < 0x1000 && shifts-- != 0) {
        capacity *= 2;
    }

    DAT_14374c608.capacity = capacity;
    DAT_14374c608.free = capacity;
    DAT_14374c608.good = capacity;

    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    ScatterTableEntry* entries =
        static_cast<ScatterTableEntry*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(ScatterTableEntry) * capacity, 0, false));
    DAT_14374c608.entries = entries;

    if (entries) {
        ScatterTableEntry* entry = entries;
        for (uint32_t remaining = DAT_14374c608.capacity; remaining != 0; --remaining) {
            entry->next = 0;
            ++entry;
        }
    }

    FUN_142936bcc(FUN_142bc30b0);
}
}   // namespace f4m_142a6d690

// @f4 0x142a6d740
namespace f4m_142a6d740 {
extern unsigned char DAT_145a58af0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc30c0();

void FUN_142a6d740()
{
    FUN_1402d1b70(DAT_145a58af0, "TerminalLoopSD_DO", 0x84, "The default sound to play for Terminals in the world, if not overridden by the Terminal form's Looping Sound.");
    FUN_142936bcc(FUN_142bc30c0);
}
}   // namespace f4m_142a6d740

// @f4 0x142a6d780
namespace f4m_142a6d780 {
extern unsigned char DAT_145a58c40[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc30d0();

void FUN_142a6d780()
{
    FUN_1402d1b70(DAT_145a58c40, "WeatherSoundCategory_DO", 0x86, "The SoundCategory for weather sounds. Acoustic Spaces can attenuate this category if desired.");
    FUN_142936bcc(FUN_142bc30d0);
}
}   // namespace f4m_142a6d780

// @f4 0x142a6d7c0
namespace f4m_142a6d7c0 {
extern unsigned char DAT_145a58d90[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc30e0();

void FUN_142a6d7c0()
{
    FUN_1402d1b70(DAT_145a58d90, "WorldRadioOutputModel_DO", 0x87, "The output model to apply to sounds coming out of world radios.");
    FUN_142936bcc(FUN_142bc30e0);
}
}   // namespace f4m_142a6d7c0

// @f4 0x142a6d800
namespace f4m_142a6d800 {
extern unsigned char DAT_145a58b60[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc30f0();

void FUN_142a6d800()
{
    FUN_1402d1b70(DAT_145a58b60, "WorldRadioCategory_DO", 0x86, "The SoundCategory to use for radio sounds that come from radios in the world.");
    FUN_142936bcc(FUN_142bc30f0);
}
}   // namespace f4m_142a6d800

// @f4 0x142a6db50
namespace f4m_142a6db50 {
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

extern Setting DAT_14374c698;
void DestroyGameSetting_fSpeedOfSoundDefault();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fSpeedOfSoundDefault"
void InitGameSetting_fSpeedOfSoundDefault()
{
    GameSettingCollection::Register(&DAT_14374c698, 10000.0f);
    FUN_142936bcc(DestroyGameSetting_fSpeedOfSoundDefault);
}
}   // namespace f4m_142a6db50

// @f4 0x142a6dbc0
namespace f4m_142a6dbc0 {
class Setting;

// src: RTTI (GameSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern GameSettingCollection* DAT_1458e1030;   // the GameSettingCollection singleton
extern Setting DAT_14374c6c8;   // GameSetting "uiRadioStaticAttackTimeMS"
void FUN_1400240b0();   // creates the GameSettingCollection singleton on first use
void FUN_142bc3300();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the GameSetting "uiRadioStaticAttackTimeMS": registers it with the GameSettingCollection.
// src: STRING "uiRadioStaticAttackTimeMS" (the key of the setting at DAT_14374c6c8)
void InitGameSetting_uiRadioStaticAttackTimeMS()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(&DAT_14374c6c8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bc3300);
}
}   // namespace f4m_142a6dbc0

// @f4 0x142a6dc20
namespace f4m_142a6dc20 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern uint64_t DAT_1438423e8;
extern uint64_t DAT_145a58fb8;

void FUN_142a6dc20()
{
    DAT_145a58fb8 = DAT_1438423e8;
}
}   // namespace f4m_142a6dc20

// @f4 0x142a6dc30
namespace f4m_142a6dc30 {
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
extern Setting DAT_14374c9e8;   // INISetting "bAudioRumbleEnabled:Audio"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bc3340();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bAudioRumbleEnabled:Audio": registers it with the INISettingCollection.
// src: STRING "bAudioRumbleEnabled:Audio" (the key of the setting at DAT_14374c9e8)
void InitINISetting_bAudioRumbleEnabled_Audio()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14374c9e8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bc3340);
}
}   // namespace f4m_142a6dc30

// @f4 0x142a6dc90
namespace f4m_142a6dc90 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern void* DAT_1438423e8;
extern void* DAT_145a58fb0;

void FUN_142a6dc90()
{
    DAT_145a58fb0 = DAT_1438423e8;
}
}   // namespace f4m_142a6dc90

// @f4 0x142a6ded0
namespace f4m_142a6ded0 {
extern uint64_t DAT_1438423e8;
extern uint64_t DAT_145a58fa8;

void FUN_142a6ded0()
{
    DAT_145a58fa8 = DAT_1438423e8;
}
}   // namespace f4m_142a6ded0

// @f4 0x142a6dee0
namespace f4m_142a6dee0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc34c0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a6dee0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc34c0);
}
}   // namespace f4m_142a6dee0

// @f4 0x142a6df10
namespace f4m_142a6df10 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_142a6df10(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a6df10

// @f4 0x142a6df20
namespace f4m_142a6df20 {
struct Matrix34_142a6df20
{
    float entry[3][4];
};

extern Matrix34_142a6df20 DAT_1458d0810;

// Sets DAT_1458d0810 to the identity rotation.
void FUN_142a6df20()
{
    for (int row = 0; row < 3; ++row)
        for (int column = 0; column < 4; ++column)
            DAT_1458d0810.entry[row][column] = 0.0f;
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142a6df20

// @f4 0x142a6df70
namespace f4m_142a6df70 {
extern uint8_t DAT_142bc3520;
void* FUN_142936bcc(void*);

void* FUN_142a6df70(void) {
    return FUN_142936bcc(&DAT_142bc3520);
}
}   // namespace f4m_142a6df70

// @f4 0x142a6df80
namespace f4m_142a6df80 {
extern uint8_t DAT_142bc3530;
void* FUN_142936bcc(void*);

void* FUN_142a6df80(void) {
    return FUN_142936bcc(&DAT_142bc3530);
}
}   // namespace f4m_142a6df80

// @f4 0x142a6df90
namespace f4m_142a6df90 {
extern uint8_t DAT_142bc3540;
void* FUN_142936bcc(void*);

void* FUN_142a6df90(void) {
    return FUN_142936bcc(&DAT_142bc3540);
}
}   // namespace f4m_142a6df90

// @f4 0x142a6dfa0
namespace f4m_142a6dfa0 {
extern float DAT_145a58fc8;
extern float DAT_145a58fd4;

// Derives one global setting from another at startup.
void FUN_142a6dfa0()
{
    DAT_145a58fd4 = DAT_145a58fc8 * 15.0f;
}
}   // namespace f4m_142a6dfa0

// @f4 0x142a6dfc0
namespace f4m_142a6dfc0 {
extern float DAT_14374ca60;
extern float DAT_145a58fc8;

void FUN_142a6dfc0()
{
    DAT_145a58fc8 = DAT_14374ca60;
}
}   // namespace f4m_142a6dfc0

// @f4 0x142a6dfe0
namespace f4m_142a6dfe0 {
extern unsigned char DAT_145a58fc0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a6dfe0()
{
	FUN_1414a5bf0(DAT_145a58fc0, 0);
}
}   // namespace f4m_142a6dfe0

// @f4 0x142a6dff0
namespace f4m_142a6dff0 {
extern float DAT_14374ca94;
extern float DAT_145a58fdc;

// Derives one global setting from another at startup.
void FUN_142a6dff0()
{
    DAT_145a58fdc = 1.0f / DAT_14374ca94;
}
}   // namespace f4m_142a6dff0
