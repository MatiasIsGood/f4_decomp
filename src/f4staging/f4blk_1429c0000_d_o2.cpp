// src/f4staging/f4blk_1429c0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1429cd010
namespace f4m_1429cd010 {
extern float DAT_1436ea12c;
extern float DAT_1459d6ffc;

void FUN_1429cd010()
{
    DAT_1459d6ffc = DAT_1436ea12c;
}
}   // namespace f4m_1429cd010

// @f4 0x1429cd030
namespace f4m_1429cd030 {
extern float DAT_1459d6ffc;
extern float DAT_142c66a6c;
extern float DAT_1459d7014;

void FUN_1429cd030()
{
	DAT_1459d7014 = DAT_142c66a6c * DAT_1459d6ffc;
}
}   // namespace f4m_1429cd030

// @f4 0x1429cd050
namespace f4m_1429cd050 {
extern unsigned char DAT_1459d71a8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b69a70();

void FUN_1429cd050()
{
    FUN_1402d1b70(DAT_1459d71a8, "DogmeatCanNotCarryKeyword_DO", 4, "Don't let Dogmeat carry this object.");
    FUN_142936bcc(FUN_142b69a70);
}
}   // namespace f4m_1429cd050

// @f4 0x1429cd090
namespace f4m_1429cd090 {
extern unsigned char DAT_1459d71e0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b69a80();

void FUN_1429cd090()
{
    FUN_1402d1b70(DAT_1459d71e0, "DogmeatCanNotRetrieveKeyword_DO", 4, "Don't let Dogmeat retrieve this object.");
    FUN_142936bcc(FUN_142b69a80);
}
}   // namespace f4m_1429cd090

// @f4 0x1429cd0d0
namespace f4m_1429cd0d0 {
extern unsigned char DAT_1459d7170[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b69a90();

void FUN_1429cd0d0()
{
    FUN_1402d1b70(DAT_1459d7170, "DogmeatKeyword_DO", 4, "This actor is Dogmeat.");
    FUN_142936bcc(FUN_142b69a90);
}
}   // namespace f4m_1429cd0d0

// @f4 0x1429cd110
namespace f4m_1429cd110 {
extern unsigned char DAT_1459d6ff0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429cd110()
{
	FUN_1414a5bf0(DAT_1459d6ff0, 0);
}
}   // namespace f4m_1429cd110

// @f4 0x1429cd120
namespace f4m_1429cd120 {
extern unsigned char DAT_1459d7410[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b69aa0();

void FUN_1429cd120()
{
    FUN_1402d1b70(DAT_1459d7410, "FeaturedItem_DO", 4, "Keyword to indicate a reference is a featured item, triggering the inspect menu the first time the player activates it.");
    FUN_142936bcc(FUN_142b69aa0);
}
}   // namespace f4m_1429cd120

// @f4 0x1429cd160
namespace f4m_1429cd160 {
extern unsigned char DAT_1459d7088[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b69ab0();

void FUN_1429cd160()
{
    FUN_1402d1b70(DAT_1459d7088, "FlightAvoidAreaObj_DO", 0x1b, "Activator whose primitive should be used as a flight avoidance area.");
    FUN_142936bcc(FUN_142b69ab0);
}
}   // namespace f4m_1429cd160

// @f4 0x1429cd1a0
namespace f4m_1429cd1a0 {
extern unsigned char DAT_1459d7448[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b69ad0();

void FUN_1429cd1a0()
{
    FUN_1402d1b70(DAT_1459d7448, "IsAshPile_DO", 4, "Keyword on base object to indicate a reference is an AshPile.");
    FUN_142936bcc(FUN_142b69ad0);
}
}   // namespace f4m_1429cd1a0

// @f4 0x1429cd1e0
namespace f4m_1429cd1e0 {
extern unsigned char DAT_1459d7018[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b69ae0();

void FUN_1429cd1e0()
{
    FUN_1402d1b70(DAT_1459d7018, "LODLinkDO", 4, "Multiref LOD Object");
    FUN_142936bcc(FUN_142b69ae0);
}
}   // namespace f4m_1429cd1e0

// @f4 0x1429cd220
namespace f4m_1429cd220 {
extern unsigned char DAT_1459d70c8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b69af0();

void FUN_1429cd220()
{
    FUN_1402d1b70(DAT_1459d70c8, "LegendaryNPCKeyword_DO", 4, "This NPC is Legendary.");
    FUN_142936bcc(FUN_142b69af0);
}
}   // namespace f4m_1429cd220

// @f4 0x1429cd260
namespace f4m_1429cd260 {
extern unsigned char DAT_1459d7218[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b69b00();

void FUN_1429cd260()
{
    FUN_1402d1b70(DAT_1459d7218, "MustPersistKeyword_DO", 4, "Refs to base objects with this keyword will be forced to persist.");
    FUN_142936bcc(FUN_142b69b00);
}
}   // namespace f4m_1429cd260

// @f4 0x1429cd2a0
namespace f4m_1429cd2a0 {
extern unsigned char DAT_1459d7250[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b69b10();

void FUN_1429cd2a0()
{
    FUN_1402d1b70(DAT_1459d7250, "NoLiveDismemberKeyword_DO", 4, "This actor cannot be dismembered while alive regardless of race setting.");
    FUN_142936bcc(FUN_142b69b10);
}
}   // namespace f4m_1429cd2a0

// @f4 0x1429cd2e0
namespace f4m_1429cd2e0 {
extern unsigned char DAT_1459d7100[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b69b20();

void FUN_1429cd2e0()
{
    FUN_1402d1b70(DAT_1459d7100, "PersistAllLocation_DO", 0x6b, "All actors tagged to persist in this location will be flagged as persistent and thus persist in all locations. Should be used only for actors that travle from one location to another.");
    FUN_142936bcc(FUN_142b69b20);
}
}   // namespace f4m_1429cd2e0

// @f4 0x1429cd320
namespace f4m_1429cd320 {
extern int DAT_1459d748c;

void FUN_1429cd320()
{
    DAT_1459d748c = 0;
}
}   // namespace f4m_1429cd320

// @f4 0x1429cd330
namespace f4m_1429cd330 {
extern int DAT_1459d7494;

void FUN_1429cd330()
{
    DAT_1459d7494 = 0;
}
}   // namespace f4m_1429cd330

// @f4 0x1429cd340
namespace f4m_1429cd340 {
void FUN_142b69b30();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cd340()
{
    FUN_142936bcc(FUN_142b69b30);
}
}   // namespace f4m_1429cd340

// @f4 0x1429cd350
namespace f4m_1429cd350 {
extern unsigned char DAT_1459d7138[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b69b60();

void FUN_1429cd350()
{
    FUN_1402d1b70(DAT_1459d7138, "VirtualLocation_DO", 0x6b, "Actors tagged to this location do not need to actually be inside it in the editor. Should be used for actors we need to be able to find for radiant story but which do not otherwise have a specific location.");
    FUN_142936bcc(FUN_142b69b60);
}
}   // namespace f4m_1429cd350

// @f4 0x1429cd390
namespace f4m_1429cd390 {
extern unsigned char DAT_1459d72f8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b69b70();

void FUN_1429cd390()
{
    FUN_1402d1b70(DAT_1459d72f8, "WNPC_Caravan_KW", 4, "This actor is may be told to lead a caravan during workshop mode.");
    FUN_142936bcc(FUN_142b69b70);
}
}   // namespace f4m_1429cd390

// @f4 0x1429cd3d0
namespace f4m_1429cd3d0 {
extern unsigned char DAT_1459d72c0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b69b80();

void FUN_1429cd3d0()
{
    FUN_1402d1b70(DAT_1459d72c0, "WNPC_Command_DO", 4, "This actor is may be commanded during workshop mode.");
    FUN_142936bcc(FUN_142b69b80);
}
}   // namespace f4m_1429cd3d0

// @f4 0x1429cd410
namespace f4m_1429cd410 {
extern unsigned char DAT_1459d7330[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b69b90();

void FUN_1429cd410()
{
    FUN_1402d1b70(DAT_1459d7330, "WNPC_Move_KW", 4, "This actor is may be told to move between settlements during workshop mode.");
    FUN_142936bcc(FUN_142b69b90);
}
}   // namespace f4m_1429cd410

// @f4 0x1429cd450
namespace f4m_1429cd450 {
extern unsigned char DAT_1459d7288[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b69ba0();

void FUN_1429cd450()
{
    FUN_1402d1b70(DAT_1459d7288, "WorkShopObject_DO", 4, "Keyword used to flag a ref that an actor can use in workshop command mode");
    FUN_142936bcc(FUN_142b69ba0);
}
}   // namespace f4m_1429cd450

// @f4 0x1429cd490
namespace f4m_1429cd490 {
extern unsigned char DAT_1459d7368[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b69bb0();

void FUN_1429cd490()
{
    FUN_1402d1b70(DAT_1459d7368, "WorkshopAssignCaravan_DO", 4, "Keyword passed to script to signify that we want to assign a caravan to a location.");
    FUN_142936bcc(FUN_142b69bb0);
}
}   // namespace f4m_1429cd490

// @f4 0x1429cd4d0
namespace f4m_1429cd4d0 {
extern unsigned char DAT_1459d73a0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b69bc0();

void FUN_1429cd4d0()
{
    FUN_1402d1b70(DAT_1459d73a0, "WorkshopAssignHome_DO", 4, "Keyword passed to script to signify that we want to set a new home for a WNPC to a location.");
    FUN_142936bcc(FUN_142b69bc0);
}
}   // namespace f4m_1429cd4d0

// @f4 0x1429cd510
namespace f4m_1429cd510 {
extern unsigned char DAT_1459d73d8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b69bd0();

void FUN_1429cd510()
{
    FUN_1402d1b70(DAT_1459d73d8, "WorkshopLocalLeaderPerk_DO", 0x5f, "Perk that enables/disables certain workshop functionalities.");
    FUN_142936bcc(FUN_142b69bd0);
}
}   // namespace f4m_1429cd510

// @f4 0x1429cd550
namespace f4m_1429cd550 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436ea3d0[];
void FUN_1400240b0();
void FUN_142b69be0();
int FUN_142936bcc(void (*callback)());

// src: string bDogmeatDropNonCarryItem; registers the game setting and its exit handler.
int RegisterBDogmeatDropNonCarryItem() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436ea3d0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b69be0);
}
}   // namespace f4m_1429cd550

// @f4 0x1429cd6d0
namespace f4m_1429cd6d0 {
class BSFixedString;

extern BSFixedString DAT_1459d70c0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b69ce0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429cd6d0()
{
    FUN_141b41d40(&DAT_1459d70c0, "WaterfallCollisionNode");
    FUN_142936bcc(FUN_142b69ce0);
}
}   // namespace f4m_1429cd6d0

// @f4 0x1429cd700
namespace f4m_1429cd700 {
extern float DAT_1436ea150;
extern float DAT_1459d6ff8;

float FUN_1429cd700()
{
    DAT_1459d6ff8 = 1.0f / DAT_1436ea150;
    return 1.0f / DAT_1436ea150;
}
}   // namespace f4m_1429cd700

// @f4 0x1429cd720
namespace f4m_1429cd720 {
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

extern Setting DAT_1436ea370;
void DestroyINISetting_fDefaultWaterfallCurrentVelocity_HAVOK();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fDefaultWaterfallCurrentVelocity:HAVOK"
void InitINISetting_fDefaultWaterfallCurrentVelocity_HAVOK()
{
    INISettingCollection::Register(&DAT_1436ea370, 6.0f);
    FUN_142936bcc(DestroyINISetting_fDefaultWaterfallCurrentVelocity_HAVOK);
}
}   // namespace f4m_1429cd720

// @f4 0x1429cd8e0
namespace f4m_1429cd8e0 {
extern float DAT_1459d7008;
extern float DAT_1459d700c;

void FUN_1429cd8e0()
{
    DAT_1459d700c = DAT_1459d7008;
}
}   // namespace f4m_1429cd8e0

// @f4 0x1429cd900
namespace f4m_1429cd900 {
extern float DAT_1459d7008;
extern float DAT_1459d7010;

void FUN_1429cd900()
{
    DAT_1459d7010 = DAT_1459d7008;
}
}   // namespace f4m_1429cd900

// @f4 0x1429cded0
namespace f4m_1429cded0 {
extern float DAT_1459d6ffc;
extern float DAT_1459d7000;

void FUN_1429cded0()
{
    DAT_1459d7000 = DAT_1459d6ffc;
}
}   // namespace f4m_1429cded0

// @f4 0x1429cdef0
namespace f4m_1429cdef0 {
extern float DAT_1459d6ffc;
extern float DAT_1459d7004;

void FUN_1429cdef0()
{
    DAT_1459d7004 = DAT_1459d6ffc;
}
}   // namespace f4m_1429cdef0

// @f4 0x1429cdf10
namespace f4m_1429cdf10 {
class TESObjectREFRFactory;
extern TESObjectREFRFactory DAT_1436ea190;

void FUN_140151bd0(uint8_t formType, TESObjectREFRFactory* factory);
void FUN_142b6a220();
int FUN_142936bcc(void (*callback)());

// src: RTTI (factory type identified by its cleanup routine); reasoned registration name.
void RegisterReferenceFormFactory()
{
    const uint8_t referenceFormType = 0x40;
    FUN_140151bd0(referenceFormType, &DAT_1436ea190);
    FUN_142936bcc(FUN_142b6a220);
}
}   // namespace f4m_1429cdf10

// @f4 0x1429cdf40
namespace f4m_1429cdf40 {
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
extern Setting DAT_1436ea198;   // INISetting "uiDefaultReferenceSoundFadeTimeMS:Audio"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b6a2c0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uiDefaultReferenceSoundFadeTimeMS:Audio": registers it with the INISettingCollection.
// src: STRING "uiDefaultReferenceSoundFadeTimeMS:Audio" (the key of the setting at DAT_1436ea198)
void InitINISetting_uiDefaultReferenceSoundFadeTimeMS_Audio()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436ea198);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b6a2c0);
}
}   // namespace f4m_1429cdf40

// @f4 0x1429cdfa0
namespace f4m_1429cdfa0 {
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
extern Setting DAT_1436ea1b0;   // INISetting "uiParentedMarkerSoundFadeTimeMS:Audio"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b6a300();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uiParentedMarkerSoundFadeTimeMS:Audio": registers it with the INISettingCollection.
// src: STRING "uiParentedMarkerSoundFadeTimeMS:Audio" (the key of the setting at DAT_1436ea1b0)
void InitINISetting_uiParentedMarkerSoundFadeTimeMS_Audio()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436ea1b0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b6a300);
}
}   // namespace f4m_1429cdfa0
